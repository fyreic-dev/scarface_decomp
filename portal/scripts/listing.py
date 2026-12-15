#!/usr/bin/env python3
"""Which line of your C++ became which instructions: the compiler's own listing for a work file.

    python portal/scripts/listing.py work/pc_004F1DF0.cpp
    python portal/scripts/listing.py work/pc_004F1DF0.cpp --match "?sub_004F1DF0@" --flags "/O2 /G7 ..."
    python portal/scripts/listing.py work/pc_004F1DF0.cpp --all        # every function in the file

cl's /FAcs switch writes an assembly listing with each source line printed above the instructions it
became, with their bytes. For a near miss this answers "which statement loads that register first?"
without guessing. The work file is compiled exactly as `agent.py check` compiles it (same flags, same
include folders); the first flag set check would try is used unless --flags says otherwise.

Lines that differ from the game are marked with '*' when the function's bytes line up instruction for
instruction far enough to tell (the same test check uses: the byte at that offset in the game differs).
This only prints. It checks nothing and records nothing: `agent.py check` is still the verdict.
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "portal"))
sys.path.insert(0, str(ROOT / "portal" / "tools"))


def compile_listing(text: str, flags: str, include_dirs) -> tuple:
    """(listing text, error text). Runs cl with /FAcs beside the usual flags."""
    import msvc_verify as MV
    bin_dir = MV.find_msvc71_bin()
    if not bin_dir:
        return "", "The 2003 compiler is not installed here (python portal/scripts/setup_msvc71.py)."
    with tempfile.TemporaryDirectory(prefix="sfl_") as tmp:
        t = Path(tmp)
        (t / "candidate.cpp").write_text(text, encoding="utf-8")
        cmd = MV._runner(bin_dir) + ["/nologo"] + flags.split() + ["/c", "/FAcs", "/Facandidate.cod",
                                                                    "/Focandidate.obj", "candidate.cpp"]
        try:
            p = subprocess.run(cmd, cwd=t, env=MV._env(bin_dir, list(include_dirs) + [bin_dir.parent / "include"]), capture_output=True,
                               timeout=MV.COMPILE_TIMEOUT_SEC)
        except subprocess.TimeoutExpired:
            return "", "cl.exe did not finish in time."
        cod = t / "candidate.cod"
        if p.returncode != 0 or not cod.exists():
            return "", (p.stdout + p.stderr).decode("latin-1", "replace").strip() or "cl.exe failed."
        return cod.read_text(encoding="latin-1"), ""


def functions(listing: str) -> list:
    """[(symbol, lines)] for each PROC ... ENDP block of the listing."""
    out, name, cur = [], None, []
    for line in listing.splitlines():
        m = re.match(r"^(\S+)\s+PROC\b", line)
        if m:
            name, cur = m.group(1), []
            continue
        if name and re.match(r"^%s\s+ENDP\b" % re.escape(name), line):
            out.append((name, cur))
            name = None
            continue
        if name is not None:
            cur.append(line)
    return out


def show(name: str, lines: list, target: bytes) -> None:
    print(f"== {name}")
    k = 0
    while k < len(lines):
        line = lines[k]
        k += 1
        m = re.match(r"^\s+([0-9a-f]{5})\t((?:[0-9a-f]{2} ?)+)\s*(.*)$", line)
        if m:
            off, hexes, rest = int(m.group(1), 16), m.group(2).strip(), m.group(3).strip()
            while not rest and k < len(lines):      # long instructions wrap: the bytes go on, then the text
                c = re.match(r"^\s+((?:[0-9a-f]{2} ?)+)\s*(.*)$", lines[k])
                if not c:
                    break
                hexes, rest = hexes + " " + c.group(1).strip(), c.group(2).strip()
                k += 1
            raw = bytes.fromhex(hexes.replace(" ", ""))
            # an address the linker fills in is all zeroes here: only the first (opcode) byte is compared
            differs = target and (off >= len(target) or target[off] != raw[0])
            print(f"{'*' if differs else ' '} {off:04X}  {hexes:<24} {' '.join(rest.split())}")
        elif re.match(r"^; \d+\s+:", line):
            print(f"\n{line[2:]}")
        elif re.match(r"^\$L\d+:", line):
            print(f"       {line.strip()}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("file")
    ap.add_argument("--match", default="", help="which compiled function to show, as for agent.py check")
    ap.add_argument("--flags", default="", help="compiler flags, as for agent.py check")
    ap.add_argument("--all", action="store_true", help="show every function in the file")
    a = ap.parse_args()

    import agent
    path = Path(a.file)
    text = path.read_text(encoding="utf-8")
    h = agent.header(text)
    if h.get("bin") not in agent.BINARIES or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", h.get("va", "")):
        sys.exit(f"{path}: it needs '// bin:' and '// va:' lines at the top (`agent.py packet` writes them).")
    b, va = h["bin"], int(h["va"], 16)
    t = agent.find(b, va)
    target = agent.image(b).read(va, int(t["size"]))
    pick, fixed = agent.selection(t, text, a.match, a.flags)
    flags = (fixed or agent.flags_for(t, target))[0]
    if not fixed:
        try:                                    # the flag set that check finds closest
            _ok, r, _t, _x = agent.check(path, a.match, a.flags)
            flags = r.get("flags") or flags
        except SystemExit:
            pass
    listing, err = compile_listing(text, flags, [ROOT / "reconstructed_src" / "include", ROOT / "reconstructed_src"])
    if err:
        print("DID NOT COMPILE\n" + err[:4000])
        return 1
    fns = functions(listing)
    chosen = fns if a.all else [f for f in fns if pick in f[0]] or [f for f in fns if f"{va:08X}" in f[0].upper()]
    if not chosen:
        print(f"No compiled function matches '{pick}'. The file compiles these: " + ", ".join(n for n, _ in fns))
        return 1
    print(f"flags: {flags}")
    for name, lines in chosen:
        show(name, lines, target if len(chosen) == 1 else b"")
    return 0


if __name__ == "__main__":
    sys.exit(main())
