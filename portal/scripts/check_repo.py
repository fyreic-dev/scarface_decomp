#!/usr/bin/env python3
"""
Repository consistency check (runs in CI, needs neither the compiler nor the game files).

  1. reports/verified_registry.json is well formed, and every recorded function is plain C++ that
     passes the verifier's policy check.
  2. The generated files (reconstructed_src/Original_Binary_Order_*.cpp, reconstructed_src/pc/,
     reconstructed_src/xbox/ and the status block in README.md) match the registry.
  3. Nothing that must never be committed is tracked: game files, compiler files, credentials.

    python portal/scripts/check_repo.py
"""
from __future__ import annotations

import fnmatch
import json
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

PORTAL = Path(__file__).resolve().parent.parent      # portal/
ROOT = PORTAL.parent                                  # the project folder
sys.path.insert(0, str(PORTAL / "tools"))
import registry_store as RS  # noqa: E402  (the live registry plus the archive)

from cpp_policy import check_genuine_cpp  # noqa: E402
from registry_outputs import STATUS_END, STATUS_START, write_outputs  # noqa: E402
from game_files import EXPECTED as ACCEPTED_GAME_FILES, REFERENCE_COPIES  # noqa: E402
import names as NAMES  # noqa: E402
import ps2_overlay  # noqa: E402
from registry_outputs import BIN_INFO  # noqa: E402
from registry_outputs import known_from_files  # noqa: E402

FORBIDDEN = ["*.exe", "*.xbe", "*.rcf", "*.bik", "*.iso", "*.7z", "*.zip", "*.obj", "*.pdb", "*.cso", "*.dso",
             "*.dtr", "tools/msvc71/*", "portal/tools/msvc71/*", "binaries/*", "private/*", "portal/private/*", "*contributor_tokens.json",
             "source_archives/*"]
VA_RE = re.compile(r"^0x[0-9A-F]{8}$")


def withdrawn_matches() -> dict:
    """{registry key: kind} for the matches that must not be in the registry: the ones taken out again
    (reports/reopened_matches.json) and the functions the copy protection overwrote in the accepted PC file
    (reports/queue_exclusions.json, kind "protection"). Their bytes there are not the game's code."""
    out = {}
    try:
        for row in json.loads((ROOT / "reports" / "reopened_matches.json").read_text(encoding="utf-8")).get("matches", []):
            if row.get("kind") == "cleanroom":       # code with withdrawn names: the function may be matched again
                continue
            out[row["key"]] = row.get("kind", "withdrawn")
    except (OSError, ValueError, KeyError):
        pass
    try:
        ex = json.loads((ROOT / "reports" / "queue_exclusions.json").read_text(encoding="utf-8"))
        for b, rows in (ex.get("starts") or {}).items():
            for r in rows:
                if r.get("kind") == "protection":
                    out[f"{b}:0x{int(r['va'], 16):08X}"] = "protection"
    except (OSError, ValueError, KeyError):
        pass
    return out


def check_registry(problems: list) -> dict:
    p = ROOT / "reports" / "verified_registry.json"
    try:
        live = json.loads(p.read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        problems.append(f"registry: cannot read {p.name}: {e}")
        return {}
    # The archived builds (Xbox, prototype, PS2; portal/tools/registry_store.py) live in reports/archive/ only.
    for key, e in (live.get("entries") or {}).items():
        if RS.is_archived((e or {}).get("bin") or key.split(":", 1)[0], p):
            problems.append(f"registry {key}: its build is archived, so it belongs in reports/archive/, not the live registry")
    reg = RS.read(p)                                   # every match, the archived ones too, is checked below
    entries = reg.get("entries")
    if not isinstance(entries, dict):
        problems.append("registry: 'entries' is missing")
        return reg
    # The registry must have been verified against the accepted US game files (docs/GAME_VERSIONS.md).
    for lane, info in (reg.get("binaries") or {}).items():
        name, digest = (info or {}).get("file", ""), (info or {}).get("sha256", "")
        if name not in ACCEPTED_GAME_FILES or digest not in ACCEPTED_GAME_FILES[name][0]:
            problems.append(f"registry: verified against {name or lane} {digest[:12]}..., which is not an accepted "
                            "game version (docs/GAME_VERSIONS.md)")
        filled = (info or {}).get("filled_from")
        if filled is not None and (not isinstance(filled, dict) or filled.get("file") not in REFERENCE_COPIES
                                   or filled.get("sha256") not in REFERENCE_COPIES[filled["file"]][0]):
            problems.append(f"registry: {name or lane} was filled in from a copy that is not the accepted one "
                            "(docs/GAME_VERSIONS.md)")
    withdrawn = withdrawn_matches()
    for key, e in entries.items():
        where = f"registry {key}"
        if e.get("bin") not in NAMES.BINS:
            problems.append(f"{where}: unknown binary {e.get('bin')!r}")
        if not VA_RE.match(str(e.get("va", ""))) or key != f"{e.get('bin')}:{e.get('va')}":
            problems.append(f"{where}: key and address do not agree ({e.get('va')!r})")
        if not isinstance(e.get("size"), int) or e["size"] <= 0:
            problems.append(f"{where}: bad size {e.get('size')!r}")
        want = "-O3" if ps2_overlay.is_ps2(e.get("bin")) else "/O2"        # the PS2 game has its own compiler
        flags = str(e.get("flags", ""))
        if flags.startswith("/TC "):                       # a public C library, compiled as C (METHODOLOGY.md)
            flags = flags[4:]
        if not flags.startswith(want):
            problems.append(f"{where}: unexpected flags {e.get('flags')!r}")
        if "hnr-src-2003" in json.dumps(e):
            problems.append(f"{where}: holds a name from the withdrawn 2003 Hit & Run reference pack (hnr-src-2003)")
        if key in withdrawn and not (withdrawn[key] == "protection" and e.get("ref") == "unprotected"):
            problems.append(f"{where}: this match was withdrawn (reports/reopened_matches.json: {withdrawn[key]})")
        if "ref" in e and (e.get("bin") != "pc" or e["ref"] != "unprotected"):
            problems.append(f"{where}: 'ref' can only be \"unprotected\", on a PC function")
        what = e.get("what")
        if what is not None and (not isinstance(what, str) or len(what) > 160 or "\n" in what or what != what.strip()):
            problems.append(f"{where}: 'what' must be one line of at most 160 characters")
        code = e.get("code") or ""
        if not code.strip():
            problems.append(f"{where}: no code recorded")
        elif check_genuine_cpp(code):
            problems.append(f"{where}: code fails the C++ policy (inline assembly, _emit, section pragmas, ...)")
    return reg


def _norm(path: Path) -> str:
    return path.read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")


def check_generated(reg: dict, problems: list) -> None:
    if not reg:
        return
    with tempfile.TemporaryDirectory(prefix="sf_check_") as tmp:
        troot = Path(tmp)
        (troot / "reconstructed_src").mkdir()
        (troot / "reports").mkdir()
        shutil.copy2(ROOT / "README.md", troot / "README.md")
        if (ROOT / "reports" / "progress.json").exists():
            shutil.copy2(ROOT / "reports" / "progress.json", troot / "reports" / "progress.json")
        if (ROOT / "reports" / "names.json").exists():          # the count of finished functions follows the names
            shutil.copy2(ROOT / "reports" / "names.json", troot / "reports" / "names.json")
        if (ROOT / "reports" / "classes.json").exists():        # and the count of functions sharing a class
            shutil.copy2(ROOT / "reports" / "classes.json", troot / "reports" / "classes.json")
        if RS.archive_dir().exists():                           # which builds are archived (the website leaves them out)
            shutil.copytree(RS.archive_dir(), troot / "reports" / "archive")
        # the function list comes from the committed files (CI has no game files)
        written = write_outputs(reg, troot / "reconstructed_src", known_from=ROOT / "reconstructed_src")
        if not (ROOT / "reports" / "progress.json").exists():
            problems.append("reports/progress.json is missing (run: python portal/tools/registry_outputs.py)")
        for rel in written:
            got = troot / "reconstructed_src" / rel
            have = ROOT / "reconstructed_src" / rel
            if not have.exists():
                problems.append(f"generated file missing: {have.relative_to(ROOT).as_posix()} "
                                "(run: python portal/tools/registry_outputs.py)")
            elif _norm(have) != _norm(got):
                problems.append(f"generated file out of date: {have.relative_to(ROOT).as_posix()} "
                                "(run: python portal/tools/registry_outputs.py)")
        # README status block
        readme = _norm(ROOT / "README.md")
        if STATUS_START not in readme or STATUS_END not in readme:
            problems.append("README.md: status block markers are missing")
        # stale generated files that no longer correspond to any entry are blanked by write_outputs;
        # check that nothing generated exists in the repo that the registry would not write
        for folder in sorted({info[1] for info in BIN_INFO.values()}):
            for p in (ROOT / "reconstructed_src" / folder).rglob("*.cpp") if (ROOT / "reconstructed_src" / folder).exists() else []:
                rel = p.relative_to(ROOT / "reconstructed_src").as_posix()
                if "GENERATED from reports/verified_registry.json" in _norm(p)[:400] and rel not in written:
                    if "(0 verified)" not in _norm(p)[:400]:
                        problems.append(f"generated file has no registry entries: reconstructed_src/{rel}")


def check_names(problems: list) -> None:
    """reports/names.json: well-formed, and every name at an address where a function starts."""
    path = ROOT / "reports" / "names.json"
    if not path.exists():
        return
    known = {b: set(fns) for b, fns in known_from_files(ROOT / "reconstructed_src").items()}
    # Microsoft's library functions have names too, and the ones in the library's own sections are not
    # among the game's functions: reports/library_functions.json lists them
    try:
        lib = json.loads((ROOT / "reports" / "library_functions.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        lib = {}
    for part in ("functions", "in_library_sections"):
        for b, addresses in (lib.get(part) or {}).items():
            known.setdefault(b, set()).update(int(a, 16) for a in addresses)
    try:   # library and RAD Bink functions the queue leaves out by reports/queue_exclusions.json
        ex = json.loads((ROOT / "reports" / "queue_exclusions.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        ex = {}
    for b, rows in (ex.get("starts") or {}).items():
        known.setdefault(b, set()).update(int(r["va"], 16) for r in rows if r.get("kind") in ("library", "bink"))
    problems.extend(NAMES.problems(NAMES.load(path), known))
    if "hnr-src-2003" in path.read_text(encoding="utf-8"):     # withdrawn on 2026-12-15 (docs/CLEAN_ROOM.md)
        problems.append("reports/names.json: holds a name from the withdrawn 2003 Hit & Run reference pack (hnr-src-2003)")


def check_pending(reg: dict, problems: list) -> None:
    """A proposal for a function the registry already holds is work done twice: an "open" function is one with
    no registry entry and no waiting file, whatever its name in the listing says. (A better text for a
    recorded function goes through the portal.)"""
    entries = (reg or {}).get("entries", {})
    folder = ROOT / "reports" / "to_submit"
    if not entries or not folder.is_dir():
        return
    for f in sorted(folder.glob("*.cpp")):
        m = re.fullmatch(r"([a-z0-9]+)_([0-9A-Fa-f]{8})", f.stem)
        if m and f"{m.group(1)}:0x{m.group(2).upper()}" in entries:
            problems.append(f"reports/to_submit/{f.name}: already verified in the registry (not open); "
                            f"better text for it goes in reports/to_revise/")
    better = ROOT / "reports" / "to_revise"
    for f in sorted(better.glob("*.cpp")) if better.is_dir() else []:
        m = re.fullmatch(r"([a-z0-9]+)_([0-9A-Fa-f]{8})", f.stem)
        if not m:
            problems.append(f"reports/to_revise/{f.name}: name it <bin>_<8 hex digits>.cpp")
        elif f"{m.group(1)}:0x{m.group(2).upper()}" not in entries:
            problems.append(f"reports/to_revise/{f.name}: not matched yet; send it as a new match in reports/to_submit/")


def check_tracked(problems: list) -> None:
    try:
        out = subprocess.run(["git", "ls-files"], cwd=ROOT, capture_output=True, text=True, timeout=60)
    except (OSError, subprocess.SubprocessError):
        return                                      # not a git checkout: nothing to check
    if out.returncode != 0:
        return
    for f in out.stdout.splitlines():
        low = f.lower()
        if low == "binaries/readme.md":
            continue                                # the folder's instructions, not a game file
        if any(fnmatch.fnmatch(low, pat) for pat in FORBIDDEN):
            problems.append(f"tracked file must not be committed: {f}")


def main() -> int:
    problems: list = []
    reg = check_registry(problems)
    check_generated(reg, problems)
    check_names(problems)
    check_pending(reg, problems)
    check_tracked(problems)
    n = len(reg.get("entries", {})) if reg else 0
    if problems:
        print(f"{len(problems)} problem(s):")
        for p in problems[:200]:
            print("  - " + p)
        return 1
    print(f"OK: {n:,} verified functions in the registry; generated files and README are in sync; "
          "no forbidden files tracked.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
