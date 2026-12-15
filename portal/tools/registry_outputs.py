#!/usr/bin/env python3
"""
Generate the browsable source views from reports/verified_registry.json:

  reconstructed_src/Original_Binary_Order_PC_1002.cpp   every PC function, ascending address
  reconstructed_src/Original_Binary_Order_Xbox.cpp       every Xbox function, ascending address
  reconstructed_src/Original_Binary_Order_Proto.cpp      every function of the April 2006 prototype
  reconstructed_src/Original_Binary_Order_PS2.cpp        every function of the PS2 game (SLUS_211.11)
  reconstructed_src/pc/<subsystem>/<Class>.cpp           the matched code grouped by class
  reconstructed_src/xbox/<subsystem>/<Class>.cpp

With the function list (the portal's queue), the address-order files hold every function of the game file:
matched ones as their C++, the rest as one "// [TODO]" line each in their place, under a header that says
how complete the file is. Without it (no game files here), they hold the matched functions only.

Also docs/feed.xml (the newest matches), docs/sitemap.xml (for search engines), docs/functions.json (the website's list of rebuilt functions:
no code, which stays on GitHub; see site_functions), docs/map.json (every function, rebuilt or not, for the website's map
of the code; see site_map) and docs/badge.svg (the progress badge).

These files are generated. Every block compiles on its own (that is how it was verified), so a
whole file is NOT one translation unit. Edit the registry (via the portal or
portal/scripts/reverify_all.py), not these files.
"""

from __future__ import annotations

import json
import os
import time
import re
import urllib.parse
from collections import defaultdict
from pathlib import Path
from typing import Dict, List, Optional

import descriptions
import ps2_overlay
import registry_store

BIN_INFO = {
    "pc": ("Original_Binary_Order_PC_1002.cpp", "pc", "Retail PC Scarface.exe v1.00.2"),
    "xb": ("Original_Binary_Order_Xbox.cpp", "xbox", "Retail Xbox default.xbe"),
    "proto": ("Original_Binary_Order_Proto.cpp", "proto", "April 2006 prototype game.xbe"),
    "ps2": ("Original_Binary_Order_PS2.cpp", "ps2", "Retail PS2 SLUS_211.11"),
}
# The PS2 program's code overlays: one file each, as they all load at the same addresses.
for _o in ps2_overlay.OVERLAYS:
    _stem = _o.file[:-len("f.bin")].replace("Overlay", "")          # ModalsOverlay1f.bin -> Modals1
    BIN_INFO[_o.bin] = (f"Original_Binary_Order_PS2_{_stem}.cpp", _o.bin.replace("ps2", "ps2_", 1),
                        f"Retail PS2 overlay {_o.file} ({_o.label}), loaded at 0x845480")
# Without the flags: every function's own header line gives the ones it was compiled with (the lane's changed once).
PS2_BUILD = "mwcps2-3.0.1b103-040528"
PS2_CODEWARRIOR = (f"Metrowerks CodeWarrior for PS2 (decomp.me: {PS2_BUILD}, or the build a block names: "
                   "docs/PS2.md says why there are two)")
# The PS2 game has its own compiler; everything else was built with Visual C++ 2003.
BIN_COMPILER = {b: PS2_CODEWARRIOR for b in ("ps2",) + ps2_overlay.BINS}


def classify_subsystem_and_class(sym: str):
    s_low = sym.lower()
    parts = [p for p in sym.split("::") if p]
    ns = parts[0].lower() if len(parts) >= 3 else ""
    cls_raw = parts[-2] if len(parts) >= 2 else "GlobalFunctions"
    cls_clean = re.sub(r"[^A-Za-z0-9_]", "_", cls_raw) or "EngineUnit"
    if ns in ("core", "radcore") or "drivethread" in s_low or "platform" in s_low or "controller" in s_low or "memory" in s_low:
        return "core", cls_clean
    if ns in ("audio", "radmusic", "radsound") or "sound" in s_low or "stream" in s_low:
        return "audio", cls_clean
    if ns in ("pure3d", "p3d", "content", "render") or "shader" in s_low or "pddi" in s_low:
        return "pure3d", cls_clean
    if ns in ("fe", "frontend", "gui", "hud") or "hud" in s_low or "menu" in s_low:
        return "fe", cls_clean
    if "aiaction" in s_low or ns == "ai" or "npc" in s_low:
        return "ai", cls_clean
    if ns in ("om", "objectmodel"):
        return "om", cls_clean
    if ns in ("world", "sim", "physics") or "collision" in s_low:
        return "world", cls_clean
    return "engine", cls_clean


def entry_path(e: dict) -> str:
    """Where write_outputs puts this entry, relative to the repository root."""
    info = BIN_INFO.get(e.get("bin", ""))
    if not info:
        return ""
    sub, cls = classify_subsystem_and_class(e.get("symbol", ""))
    return f"reconstructed_src/{info[1]}/{sub}/{cls}.cpp"


# reports/names.json's names, set by write_outputs: the source files show a function's name next to an
# address-only symbol (the code keeps the symbol it was matched with until someone re-checks it renamed).
_NAMES: Dict[str, dict] = {}
_ADDRESS_ONLY = re.compile(r"(sub|func|FUN|thunk)_[0-9A-Fa-f]+\Z")


def _name_note(key: str, symbol: str) -> str:
    name = (_NAMES.get(key) or {}).get("name") if _ADDRESS_ONLY.match(symbol or "") else None
    return f" = {name}" if isinstance(name, str) and name and name != symbol else ""


def _block(key: str, e: dict) -> str:
    by = e.get("verified_by") or "unattributed"
    if e.get("revised_by"):
        by += f" | Cleaned up by: {e['revised_by']}"
    note = f" | {e['note']}" if e.get("note") else ""
    if str(e.get("compiler") or "").startswith("mwcps2-") and e["compiler"] != PS2_BUILD:
        note += f" | Build: {e['compiler']}"               # the PS2 lane's second build made this one
    if e.get("excerpt"):
        note += f" | excerpt from reconstructed_src/{e.get('source', '')}"
    what = " ".join(str(e.get("what") or "").split())
    return (
        "// ============================================================================\n"
        f"// [VERIFIED] {e['symbol']}{_name_note(key, e['symbol'])} ({e['va']}, {e['size']} B)\n"
        f"// By: {by} | Flags: {e.get('flags', '')}{note}\n"
        + (f"// What it does: {what}\n" if what else "") +
        "// ============================================================================\n"
        f"{(e.get('code') or '').strip()}\n\n"
    )


def _todo(va: int, t: dict) -> str:
    return f"// [TODO] 0x{va:08X} {t.get('symbol', '')} ({int(t.get('size', 0))} B)\n"


def _progress_lines(done: int, total: int, fname: str = "") -> str:
    pct = done / total * 100 if total else 0.0
    if total and done >= total:
        return f"// PROGRESS: COMPLETE. All {total:,} functions are matched.\n"
    where = f"in {fname}" if fname else "below"
    return (f"// PROGRESS: {done:,} of {total:,} functions matched ({pct:.2f}%). NOT COMPLETE YET.\n"
            f"// The {total - done:,} still to do are listed in their place {where} as \"// [TODO] address name (size)\"\n"
            "// lines, so you can see what is missing and where; matched ones are the C++ itself.\n")


def _header(title: str, compiler: str, progress: str = "") -> str:
    return (
        "// ============================================================================\n"
        f"// SCARFACE: THE WORLD IS YOURS — {title}\n"
        "// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.\n"
        f"{progress}"
        f"// Every [VERIFIED] block compiled byte-for-byte with {compiler}.\n"
        "// Blocks marked 'excerpt' are cut from the named source file and are built from that file;\n"
        "// every other block compiles on its own. The file as a whole is not one translation unit.\n"
        "// ============================================================================\n\n"
    )


def replace_file(tmp: Path, path: Path, tries: int = 20, wait: float = 0.25) -> None:
    """Put a finished temporary file in place of `path`. On Windows this is refused for as long as another
    program has `path` open (git while it adds the file, a virus scanner, an editor), so it is tried again
    for a few seconds before giving up."""
    for left in range(tries - 1, -1, -1):
        try:
            os.replace(tmp, path)
            return
        except PermissionError:
            if not left:
                raise
            time.sleep(wait)


def temporary_for(path: Path) -> Path:
    """Where to write `path`'s new text before it replaces the old. The name carries this program's process
    number: the portal and a `registry_outputs.py` run next to it write the same files, and with one shared
    name each could move the other's half-written file into place."""
    return path.with_name(f"{path.name}.{os.getpid()}.tmp")


def _write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = temporary_for(path)
    tmp.write_text(text, encoding="utf-8", newline="\n")
    replace_file(tmp, path)


def drop_excluded(queue: Optional[list], reports_dir: Path) -> Optional[list]:
    """The queue without the starts reports/queue_exclusions.json lists as not function starts (kind
    `nonstart`: bytes inside another function that were read as a call target). The queue file on a computer
    is built from the game files once and can be older than that list; the address-order files already leave
    those starts out, so counting them as open work would give numbers that depend on when a computer last
    built its queue. Other kinds stay: a function the copy protection touches is still a function."""
    if not queue:
        return queue
    import json
    try:
        rows = json.loads((reports_dir / "queue_exclusions.json").read_text(encoding="utf-8")).get("starts", {})
    except (OSError, ValueError):
        return queue
    gone = set()
    for b, items in rows.items():
        for r in items if isinstance(items, list) else []:
            try:
                if r.get("kind") == "nonstart":
                    gone.add((b, int(str(r.get("va")), 16)))
            except (AttributeError, TypeError, ValueError):
                pass
    if not gone:
        return queue
    return [t for t in queue if (t.get("bin"), t.get("fva_int")) not in gone]


def settle_queue(queue: Optional[list], reports_dir: Path, verified=()) -> Optional[list]:
    """The queue as the portal works from it: drop_excluded, and also the library and Bink code listed in
    reports/queue_exclusions.json after the queue was built (unless matched), and a non-start's bytes given back
    to the function it was cut off from, when that one ends right there and isn't matched. The portal
    (drop_listed_nonstarts) and this file's own runs both use it, so the generated files come out the same
    whoever writes them. Changes the tasks it is given."""
    kept = drop_excluded(queue, reports_dir)
    if not queue or kept is None:
        return queue
    verified = set(verified)
    key = lambda t: f"{t.get('bin')}:0x{int(t.get('fva_int') or 0):08X}"  # noqa: E731
    lib = set()
    try:
        rows = json.loads((reports_dir / "queue_exclusions.json").read_text(encoding="utf-8")).get("starts", {})
    except (OSError, ValueError):
        rows = {}
    for b, items in rows.items():
        for r in items if isinstance(items, list) else []:
            try:
                if r.get("kind") in ("library", "bink"):
                    lib.add((b, int(str(r.get("va")), 16)))
            except (AttributeError, TypeError, ValueError):
                pass
    if lib:
        kept = [t for t in kept if (t.get("bin"), t.get("fva_int")) not in lib or key(t) in verified]
    if len(kept) == len(queue):
        return queue
    ids = {id(t) for t in kept}
    gone = [t for t in queue if id(t) not in ids]
    back = [t for t in gone if key(t) in verified]
    nonstart = {(t.get("bin"), t.get("fva_int")) for t in gone} - lib
    by_end = {(t.get("bin"), t["fva_int"] + int(t.get("size") or 0)): t for t in kept if "fva_int" in t}
    from queue_builder import tier
    for t in gone:
        if t in back or (t.get("bin"), t.get("fva_int")) not in nonstart:
            continue
        prev = by_end.get((t.get("bin"), t.get("fva_int")))
        if prev and key(prev) not in verified:
            n = int(prev["size"]) + int(t.get("size") or 0)
            prev["hint"] = re.sub(r"\b%d bytes" % int(prev["size"]), f"{n} bytes", prev.get("hint", ""))
            prev["size"] = n
            prev.update(tier(n))
    return kept + back


STATUS_START = "<!-- status:start (generated by portal/tools/registry_outputs.py from reports/verified_registry.json) -->"
STATUS_END = "<!-- status:end -->"


def pc_totals(registry: dict, recon_dir: Path) -> dict:
    """The PC game, the project's main target: how many of its listed functions are verified, by count and
    by size. The list is the PC address-order file (every function of the PC game it knows, done or not), so
    this needs no game file and gives the same numbers everywhere. {} when that list is not there."""
    listed = known_from_files(recon_dir).get("pc") or {}
    if not listed:
        return {}
    done = {int(e["va"], 16): int(e.get("size") or 0) for e in registry.get("entries", {}).values()
            if e.get("bin") == "pc"}
    sizes = {va: int(t.get("size") or 0) for va, t in listed.items()}
    sizes.update(done)
    out = {"verified": len(done), "functions": len(sizes),
           "verified_bytes": sum(done.values()), "bytes": sum(sizes.values())}
    # Matching is half the work; the other half is reading like source. How many of the PC matches say in
    # plain words what they do, and how many have no stand-in names left (tools/readability.py).
    pc_entries = [e for e in registry.get("entries", {}).values() if e.get("bin") == "pc"]
    out["described"] = sum(1 for e in pc_entries if (e.get("what") or "").strip())
    names_path = recon_dir.parent / "reports" / "names.json"
    try:
        names = json.loads(names_path.read_text(encoding="utf-8")).get("names", {}) if names_path.is_file() else {}
    except (OSError, ValueError):
        names = {}
    out["readable"] = _readable_counts(pc_entries, names)["pc"]
    return out


def status_block(registry: dict, pc: Optional[dict] = None, archived: Optional[set] = None) -> str:
    """archived: the groups of builds kept in reports/archive/ (registry_store.py); with any, the block is the
    PC game's alone and says what is archived."""
    if archived:
        return _status_block_pc(registry, pc, archived)
    entries = list(registry.get("entries", {}).values())
    is_stub = stub_test()
    by = defaultdict(int)
    for e in entries:
        by[e["bin"]] += 1
    ps2 = sum(n for b, n in by.items() if ps2_overlay.is_ps2(b))
    entries = [e for e in entries if not ps2_overlay.is_ps2(e["bin"])]        # the sizes below are x86 bytes
    small = sum(1 for e in entries if int(e.get("size", 0)) < 10)
    largest = max((int(e.get("size", 0)) for e in entries), default=0)
    headline = []
    if pc and pc.get("functions") and pc.get("bytes"):
        # By size first: small functions went first, so the count runs well ahead of the work done.
        headline = [f"**PC `Scarface.exe` 1.00.2, the main target: {100.0 * pc['verified_bytes'] / pc['bytes']:.1f}% "
                    f"of its code verified by size ({pc['verified']:,} of {pc['functions']:,} functions, "
                    f"{100.0 * pc['verified'] / pc['functions']:.1f}%).**", ""]
        if "described" in pc:
            headline += [f"Matching is half the work; reading like source is the other half. Of the PC matches, "
                         f"{pc['described']:,} say in plain words what they do and {pc.get('readable', 0):,} have no "
                         f"stand-in names left (`sub_…`, `m_Field08`).", ""]
    lines = [STATUS_START] + headline + [
        "| | PC `Scarface.exe` 1.00.2 | Xbox `default.xbe` | Both |",
        "| :--- | ---: | ---: | ---: |",
        f"| Verified functions | **{by['pc']:,}** | {by['xb']:,} | {by['pc'] + by['xb']:,} |",
        "",
    ] + ([f"Plus {by['proto']:,} in the April 2006 Xbox prototype (`game.xbe`), unreleased code, counted on its own.", ""]
         if by["proto"] else []) + ([f"Plus {ps2:,} in the PS2 game (`SLUS_211.11` and its overlays), built with its own "
                                     "compiler, counted on its own.", ""]
         if ps2 else []) + [
        (f"{small:,} of them are under 10 bytes and the largest is {largest:,} bytes, so the medium and large "
         "functions are where the work is." if entries else
         "Nothing is verified yet: the count was reset on 2026-11-08 so every function is rebuilt and checked "
         "again from scratch. Pick one in the portal and be the first."),
        STATUS_END,
    ]
    return "\n".join(lines)


def _status_block_pc(registry: dict, pc: Optional[dict], archived: set) -> str:
    """The status block while the project works on the PC game only."""
    entries = [e for e in registry.get("entries", {}).values() if e.get("bin") == "pc"]
    by = defaultdict(int)
    for e in registry.get("entries", {}).values():
        by[registry_store.group_of(e["bin"])] += 1
    small = sum(1 for e in entries if int(e.get("size", 0)) < 10)
    largest = max((int(e.get("size", 0)) for e in entries), default=0)
    lines = [STATUS_START]
    if pc and pc.get("functions") and pc.get("bytes"):
        lines += [f"**PC `Scarface.exe` 1.00.2, the project's goal: {100.0 * pc['verified_bytes'] / pc['bytes']:.1f}% "
                  f"of its code verified by size ({pc['verified']:,} of {pc['functions']:,} functions, "
                  f"{100.0 * pc['verified'] / pc['functions']:.1f}%).**", ""]
        if "described" in pc:
            lines += [f"Matching is half the work; reading like source is the other half. Of the PC matches, "
                      f"{pc['described']:,} say in plain words what they do and {pc.get('readable', 0):,} have no "
                      f"stand-in names left (`sub_…`, `m_Field08`).", ""]
    else:
        lines += [f"**PC `Scarface.exe` 1.00.2, the project's goal: {len(entries):,} functions verified.**", ""]
    label = {"xb": "Xbox game", "proto": "April 2006 Xbox prototype", "ps2": "PS2 game"}
    kept = [f"the {label.get(g, g)} ({by[g]:,})" for g in ("xb", "proto", "ps2") if g in archived]
    if kept:
        lines += ["The project works on the PC game only for now. The matches already made of "
                  + (", ".join(kept[:-1]) + " and " + kept[-1] if len(kept) > 1 else kept[0])
                  + " are archived in `reports/archive/`, unchanged, and still help the PC work.", ""]
    lines += [(f"{small:,} of the PC matches are under 10 bytes and the largest is {largest:,} bytes, so the medium "
               "and large functions are where the work is." if entries else
               "Nothing is verified yet. Pick a function in the portal and be the first."), STATUS_END]
    return "\n".join(lines)


def update_readme(readme: Path, registry: dict) -> bool:
    """Rewrite the status block in README.md. Returns True if the file changed."""
    if not readme.exists():
        return False
    text = readme.read_text(encoding="utf-8")
    i, j = text.find(STATUS_START), text.find(STATUS_END)
    if i == -1 or j == -1:
        return False
    archived = registry_store.archived_groups(readme.parent / "reports" / "verified_registry.json")
    new = text[:i] + status_block(registry, pc_totals(registry, readme.parent / "reconstructed_src"), archived) \
        + text[j + len(STATUS_END):]
    if new != text:
        _write(readme, new)
        return True
    return False


SIZE_BUCKETS = [("1-9 B", 1, 10), ("10-19 B", 10, 20), ("20-39 B", 20, 40), ("40-79 B", 40, 80), ("80+ B", 80, 1 << 30)]


def _readable_counts(entries: list, names: Optional[dict] = None) -> dict:
    """names: reports/names.json's names. A function named there doesn't have its own address name held against it."""
    import readability
    names = names or {}
    by = defaultdict(int)
    for e in entries:
        key = f"{e.get('bin')}:{e.get('va')}"
        own = readability.own_stand_ins(e.get("symbol", ""), e.get("va")) if key in names else []
        if readability.is_readable(e.get("code", ""), own):
            by["ps2" if ps2_overlay.is_ps2(e["bin"]) else e["bin"]] += 1
    return {"pc": by["pc"], "xb": by["xb"], "proto": by["proto"], "ps2": by["ps2"], "total": by["pc"] + by["xb"]}


def _source_counts(registry: dict, names: Optional[dict], classes: Optional[dict]) -> dict:
    """How far the matched code is from reading like source, beyond matching:
    shared_class: matched functions proven against their class's one merged declaration
                  (reports/classes.json, written by portal/scripts/merge_classes.py --verify);
    named:        matched functions that have a name in reports/names.json.
    "total" is the released game (PC + Xbox), as everywhere in this file."""
    entries = registry.get("entries", {})

    def counts(keys) -> dict:
        by = defaultdict(int)
        for key in keys:
            e = entries.get(key)
            if e:
                by["ps2" if ps2_overlay.is_ps2(e["bin"]) else e["bin"]] += 1
        return {"pc": by["pc"], "xb": by["xb"], "proto": by["proto"], "total": by["pc"] + by["xb"]}
    shared = []
    for ckey, row in ((classes or {}).get("by_class") or {}).items():
        b = ckey.split(":", 1)[0]
        shared += [f"{b}:{va}" for va in row.get("proven_functions") or []]
    return {"member_functions": counts(k for k, e in entries.items() if "::" in e.get("symbol", "")),
            "shared_class": counts(shared),
            "named": counts(k for k in (names or {}) if k in entries)}


def _tier_of(size: int) -> str:
    """The size tier's name, as queue_builder.tier gives it (kept here so this file needs no disassembler)."""
    return ("TIER_1_QUICK" if size < 20 else "TIER_2_SMALL" if size < 40 else
            "TIER_3_MEDIUM" if size < 80 else "TIER_4_LARGE")


def stub_test(path: Optional[Path] = None):
    """is_stub(bin, va): a compiler-made start-up or shutdown stub (reports/compiler_stubs.json)."""
    import json
    try:
        data = json.loads((path or Path(__file__).resolve().parents[2] / "reports" / "compiler_stubs.json")
                          .read_text(encoding="utf-8"))
    except (OSError, ValueError):
        data = {}
    spans = {b: [(int(r["first"], 16), int(r["last"], 16)) for r in rows]
             for b, rows in (data.get("versions") or {}).items()}

    def is_stub(b, va) -> bool:
        try:
            va = int(va, 16) if isinstance(va, str) else int(va)
        except (TypeError, ValueError):
            return False
        return any(lo <= va <= hi for lo, hi in spans.get(b, ()))
    return is_stub


def progress_summary(registry: dict, queue: Optional[list], previous: Optional[dict],
                     names: Optional[dict] = None, picks: bool = True, classes: Optional[dict] = None) -> dict:
    """Small summary for the website: verified counts from the registry, work-queue counts from the local
    queue file when there is one (otherwise the last known numbers are kept)."""
    entries = list(registry.get("entries", {}).values())
    is_stub = stub_test()
    by = defaultdict(int)
    for e in entries:
        by["ps2" if ps2_overlay.is_ps2(e["bin"]) else e["bin"]] += 1         # the PS2 overlays count as the PS2
    stamps = [e.get("verified_at") or e.get("reverified_at") or "" for e in entries]
    import contributors as people            # one name per person (reports/contributor_aliases.json)
    contributors = people.count(entries)
    out = {
        "schema": "scarface_progress_v1",
        "updated_at": max(stamps) if stamps else (registry.get("reset") or {}).get("at", ""),
        "compiler": registry.get("compiler", ""),
        # "total" and "bytes" are the released game on PC + Xbox (one compiler); the April 2006 prototype
        # (unreleased code) and the PS2 game (another compiler) are counted only under "proto" and "ps2".
        "verified": {"pc": by["pc"], "xb": by["xb"], "proto": by["proto"], "ps2": by["ps2"], "total": by["pc"] + by["xb"],
                     "bytes": sum(int(e.get("size", 0)) for e in entries if e["bin"] in ("pc", "xb")),
                     "ps2_bytes": sum(int(e.get("size", 0)) for e in entries if ps2_overlay.is_ps2(e["bin"])),
                     # of "total": the compiler-made start-up and shutdown stubs, counted apart on the site
                     "stubs": sum(1 for e in entries if e["bin"] in ("pc", "xb") and is_stub(e["bin"], e.get("va")))},
        # of the matched: the ones with no stand-in names or raw address work left (tools/readability.py)
        "readable": _readable_counts(entries, names),
        "source": _source_counts(registry, names, classes),
        # of the matched: the ones with a one-line description of what they do, and where it came from
        # (written by a person, read by someone, a rule on the code's shape, copied from a same-bytes twin)
        "described": descriptions.counts(entries, ps2_overlay.is_ps2),
        "size_buckets": {name: sum(1 for e in entries if e["bin"] in ("pc", "xb") and lo <= int(e.get("size", 0)) < hi)
                         for name, lo, hi in SIZE_BUCKETS},
        "contributors": dict(sorted(contributors.items(), key=lambda kv: (-kv[1], kv[0].lower()))),
        # the same people by the bytes of machine code they matched (each match's size), most first: the site
        # lists them in this order, since one 400-byte function is more work than forty 10-byte ones
        "contributor_bytes": dict(sorted(people.bytes_by(entries).items(), key=lambda kv: (-kv[1], kv[0].lower()))),
        "unattributed": sum(1 for e in entries if not e.get("verified_by")),
        "queue": (previous or {}).get("queue"),
    }
    if queue is not None:
        # Open means "not in the registry". The status in a queue file can't be trusted for this: matched
        # functions are kept in the file too, and their status is only set when the portal loads it.
        matched = set(registry.get("entries", {}))

        def is_open(t: dict) -> bool:
            if t.get("status") == "VERIFIED":
                return False
            try:
                return f"{t.get('bin')}:0x{int(t['fva_int']):08X}" not in matched
            except (KeyError, TypeError, ValueError):
                return True
        open_tasks = [t for t in queue if is_open(t)]
        q = defaultdict(int)
        tiers = defaultdict(int)
        for t in open_tasks:
            q["ps2" if ps2_overlay.is_ps2(t.get("bin")) else t.get("bin", "?")] += 1
            if t.get("bin") in ("pc", "xb"):
                tiers[t.get("tier") or _tier_of(int(t.get("size", 0)))] += 1
        released = [t for t in open_tasks if t.get("bin") in ("pc", "xb")]
        out["queue"] = {"pc": q["pc"], "xb": q["xb"], "proto": q["proto"], "ps2": q["ps2"], "total": q["pc"] + q["xb"],
                        "tiers": dict(sorted(tiers.items())),
                        # the released game's open bytes and open stubs, for the size-weighted share and the
                        # count without the stubs
                        "bytes": sum(int(t.get("size", 0)) for t in released),
                        "stubs": sum(1 for t in released if is_stub(t.get("bin"), t.get("fva_int")))}
    import good_first
    # picks=False: `queue` is only a list of functions to count (from the address-order files), not the real
    # queue the picks for newcomers are ranked from
    out["good_first"] = good_first.for_site(queue if picks else None, registry, (previous or {}).get("good_first"))
    return out


SITE = "https://scarface-decomp.pages.dev/"
REPO = "https://github.com/scarface-decomp/scarface_decomp"
FEED_ENTRIES = 50
BIN_WORD = {"pc": "PC", "xb": "Xbox", "proto": "Xbox prototype", "ps2": "PS2",
            **{o.bin: f"PS2 {o.label} overlay" for o in ps2_overlay.OVERLAYS}}


def feed_xml(registry: dict) -> str:
    """An Atom feed of the newest matches (docs/feed.xml), for feed readers and Discord feed bots."""
    from xml.sax.saxutils import escape

    def stamp(e: dict) -> str:
        t = (e.get("verified_at") or e.get("reverified_at") or "").strip()
        return (t.replace(" ", "T") + "Z") if re.match(r"^\d{4}-\d\d-\d\d \d\d:\d\d:\d\d$", t) else "2026-11-08T00:00:00Z"
    entries = sorted(registry.get("entries", {}).items(), key=lambda kv: (stamp(kv[1]), kv[0]), reverse=True)[:FEED_ENTRIES]
    updated = stamp(entries[0][1]) if entries else "2026-11-08T00:00:00Z"
    out = ['<?xml version="1.0" encoding="utf-8"?>',
           '<feed xmlns="http://www.w3.org/2005/Atom">',
           "  <title>Scarface decomp: new matches</title>",
           "  <subtitle>Functions of Scarface: The World Is Yours rebuilt in C++ that compiles to the exact same bytes.</subtitle>",
           f'  <link href="{SITE}feed.xml" rel="self"/>',
           f'  <link href="{SITE}"/>',
           "  <id>tag:scarface-decomp.pages.dev,2026:matches</id>",
           f"  <updated>{updated}</updated>",
           "  <author><name>Scarface decomp contributors</name></author>"]
    for key, e in entries:
        who = e.get("verified_by") or "unattributed"
        where = BIN_WORD.get(e["bin"], e["bin"])
        size = int(e.get("size", 0))
        title = f"{e['symbol']} ({where}, {size} byte{'' if size == 1 else 's'}) by {who}"
        what = " ".join(str(e.get("what") or "").split())
        summary = (what + " " if what else "") + f"{e['va']} in the {where} version, matched byte for byte with its original."
        link = f"{SITE}function.html?f={urllib.parse.quote(key, safe='')}"
        out += ["  <entry>",
                f"    <title>{escape(title)}</title>",
                f'    <link href="{escape(link)}"/>',
                f"    <id>tag:scarface-decomp.pages.dev,2026:{escape(key)}</id>",
                f"    <updated>{stamp(e)}</updated>",
                f"    <summary>{escape(summary)}</summary>",
                "  </entry>"]
    out.append("</feed>")
    return "\n".join(out) + "\n"


def write_feed(registry: dict, docs_dir: Path) -> bool:
    path = docs_dir / "feed.xml"
    text = feed_xml(registry)
    if path.exists() and path.read_text(encoding="utf-8").replace("\r\n", "\n") == text:
        return False
    _write(path, text)
    return True


def sitemap_xml(registry: dict) -> str:
    """docs/sitemap.xml, for search engines: the pages everyone starts from, then a page per rebuilt
    function (function.html?f=...), with the day it was matched. Sorted by address, so it only changes when
    the registry does."""
    from xml.sax.saxutils import escape

    out = ['<?xml version="1.0" encoding="UTF-8"?>',
           '<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">',
           "  <url>", f"    <loc>{SITE}</loc>", "    <changefreq>daily</changefreq>", "  </url>",
           "  <url>", f"    <loc>{SITE}join.html</loc>", "    <changefreq>weekly</changefreq>", "  </url>",
           "  <url>", f"    <loc>{SITE}game.html</loc>", "    <changefreq>weekly</changefreq>", "  </url>",
           "  <url>", f"    <loc>{SITE}explore.html</loc>", "    <changefreq>daily</changefreq>", "  </url>",
           "  <url>", f"    <loc>{SITE}versions.html</loc>", "    <changefreq>weekly</changefreq>", "  </url>"]
    for key, e in sorted(registry.get("entries", {}).items()):
        day = str(e.get("verified_at") or e.get("reverified_at") or "")[:10]
        out += ["  <url>", f"    <loc>{escape(SITE + 'function.html?f=' + urllib.parse.quote(key, safe=''))}</loc>"]
        if re.match(r"^\d{4}-\d\d-\d\d$", day):
            out.append(f"    <lastmod>{day}</lastmod>")
        out.append("  </url>")
    out.append("</urlset>")
    return "\n".join(out) + "\n"


def write_sitemap(registry: dict, docs_dir: Path) -> bool:
    path = docs_dir / "sitemap.xml"
    text = sitemap_xml(registry)
    if path.exists() and path.read_text(encoding="utf-8").replace("\r\n", "\n") == text:
        return False
    _write(path, text)
    return True


# --------------------------------------------------------------------------- the website's function list
# docs/functions.json is what the website reads for its list of rebuilt functions and their pages. It has no
# code: the code lives on GitHub, and each function links to its own lines there (in its class's file, which
# is far smaller than the address-order file). So the site stays quick however many functions are rebuilt.
_SITE_LEAVE_OUT = ("code", "match")
# Names made from an address (the same pattern as docs/js/function.js): another function or a global.
_ADDRESS_NAME = re.compile(r"^(?:sub|func|FUN|DAT|D|PTR|LAB|thunk)_[0-9A-Fa-f]{6,8}$")
_CODE_NOISE = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|^[ \t]*#[^\n]*', re.S | re.M)
_WORD = re.compile(r"[A-Za-z_]\w*(?:::[A-Za-z_~]\w*)*")      # a name, with its class if written Class::name


def code_refs(e: dict, same_bin_symbols: set) -> List[str]:
    """The other functions and data a function's code names: names made from an address, and the names of
    other rebuilt functions of its version. (What the website lists under "What it uses".)"""
    code = _CODE_NOISE.sub(" ", str(e.get("code") or ""))
    own = str(e.get("symbol") or "")
    own_va = str(e.get("va") or "").upper().replace("0X", "")[-8:]
    out = set()
    for name in _WORD.findall(code):
        for w in {name, name.rsplit("::", 1)[-1]}:
            if w == own or w == own.rsplit("::", 1)[-1]:
                continue
            if _ADDRESS_NAME.match(w):
                if ("00000000" + w.split("_", 1)[1].upper())[-8:] != own_va:
                    out.add(w)
            elif w in same_bin_symbols:
                out.add(w)
    return sorted(out)


def site_functions(registry: dict, places: Optional[Dict[str, tuple]] = None) -> dict:
    """places: key -> (file, first line, last line) of each function's block on GitHub (write_outputs)."""
    entries = registry.get("entries", {})
    symbols: Dict[str, set] = defaultdict(set)
    for e in entries.values():
        symbols[e.get("bin", "")].add(str(e.get("symbol") or ""))
    out = {}
    for k in sorted(entries):
        e = entries[k]
        row = {f: v for f, v in e.items() if f not in _SITE_LEAVE_OUT and v not in ("", None)}
        if row.get("source") == "portal":
            row.pop("source")
        where = (places or {}).get(k)
        if where:
            row["file"], row["lines"] = where[0], [where[1], where[2]]
        refs = code_refs(e, symbols[e.get("bin", "")])
        if refs:
            row["refs"] = refs
        out[k] = row
    head = {"schema": "scarface_site_functions_v1",
            "about": "Every rebuilt function, for the website: no code (that is on GitHub, at file and lines). "
                     "Generated from reports/verified_registry.json by portal/tools/registry_outputs.py.",
            "repo": REPO}
    if registry.get("reset"):
        head["reset"] = registry["reset"]
    return dict(head, entries=out)


def site_functions_json(registry: dict, places: Optional[Dict[str, tuple]] = None) -> str:
    """Compact, with one function per line so changes read well in git."""
    import json
    data = site_functions(registry, places)
    entries = data.pop("entries")
    head = json.dumps(data, ensure_ascii=False, separators=(",", ":"))[:-1]
    rows = [json.dumps(k, ensure_ascii=False) + ":" + json.dumps(v, ensure_ascii=False, separators=(",", ":"))
            for k, v in entries.items()]
    return head + ',"entries":{' + ("\n" + ",\n".join(rows) + "\n" if rows else "") + "}}\n"


def write_site_functions(registry: dict, docs_dir: Path, places: Optional[Dict[str, tuple]] = None) -> bool:
    path = docs_dir / "functions.json"
    text = site_functions_json(registry, places)
    if path.exists() and path.read_text(encoding="utf-8").replace("\r\n", "\n") == text:
        return False
    _write(path, text)
    return True


MAP_BINS = ("xb", "pc", "proto", "ps2")       # the four programs the Explore page draws
_MAP_PLACEHOLDER = re.compile(r"^(?:sub|FUN|func)_0*([0-9A-Fa-f]+)$")


def site_map(registry: dict, known: Dict[str, Dict[int, dict]], names: Optional[dict] = None) -> dict:
    """Every function of each program, matched or not, in address order, for the website's Explore page
    (docs/explore.html): its map of the program and its search. Compact: per program the first address,
    then for each function its distance from the one before, its size and whether it is matched; names
    only where they are more than the address (sub_00123450 is rebuilt from the address on the page),
    and the one-line descriptions of matched functions."""
    entries = registry.get("entries", {})
    out = {}
    for b in MAP_BINS:
        fns = {va: (str(t.get("symbol") or ""), int(t.get("size") or 0)) for va, t in (known.get(b) or {}).items()}
        done = {}
        for k, e in entries.items():
            if e.get("bin") == b:
                va = int(e["va"], 16)
                done[va] = e
                fns[va] = (str(e.get("symbol") or ""), int(e.get("size") or 0))
        if not fns:
            continue
        vas = sorted(fns)
        deltas, sizes, state, nm, what, also = [], [], [], {}, {}, {}
        prev = vas[0]
        for i, va in enumerate(vas):
            sym, size = fns[va]
            deltas.append(va - prev)
            prev = va
            sizes.append(size)
            state.append("1" if va in done else "0")
            m = _MAP_PLACEHOLDER.match(sym)
            if sym and not (m and int(m.group(1), 16) == va):
                nm[str(i)] = sym
            if va in done and done[va].get("what"):
                what[str(i)] = str(done[va]["what"])
            better = ((names or {}).get(f"{b}:0x{va:08X}") or {}).get("name")
            if better and better != sym:
                also[str(i)] = better
        out[b] = {"label": BIN_INFO[b][2], "start": vas[0], "d": deltas, "s": sizes, "m": "".join(state),
                  "names": nm, "better": also, "what": what}
    stamps = [e.get("verified_at") or "" for e in entries.values()]
    return {"schema": "scarface_site_map_v1",
            "about": "Every function of each program, matched (m=1) or still open (m=0), in address order, for the "
                     "website's Explore page. Address i = start + d[0] + ... + d[i]; s[i] is its size in bytes; "
                     "names[i] where the name is more than the address; better[i] a name from reports/names.json; "
                     "what[i] what a matched function does. Generated by portal/tools/registry_outputs.py.",
            "updated_at": max(stamps) if stamps else "", "bins": out}


def write_site_map(registry: dict, docs_dir: Path, known: Dict[str, Dict[int, dict]],
                   shown: Optional[set] = None) -> bool:
    """shown: the programs the website shows (all of MAP_BINS when None); the others are left out of the map."""
    import json
    shown = set(MAP_BINS) if shown is None else set(shown)
    known = {b: fns for b, fns in known.items() if b in shown}
    if not any(known.get(b) for b in MAP_BINS):
        return False                       # no function list here: keep the map that is committed
    names = None
    try:
        names = json.loads((docs_dir.parent / "reports" / "names.json").read_text(encoding="utf-8")).get("names")
    except (OSError, ValueError, AttributeError):
        pass
    data = site_map(registry, known, names if isinstance(names, dict) else None)
    path = docs_dir / "map.json"
    try:
        old = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        old = None
    if old is not None:
        # a computer with only some of the game files keeps the committed map of the others
        for b, v in (old.get("bins") or {}).items():
            if b not in data["bins"] and b in MAP_BINS and b in shown:
                data["bins"][b] = v
    text = json.dumps(data, ensure_ascii=False, separators=(",", ":")) + "\n"
    if path.exists() and path.read_text(encoding="utf-8").replace("\r\n", "\n") == text:
        return False
    _write(path, text)
    return True


def badge_svg(progress: dict) -> str:
    """A progress badge for the README and for anyone linking the project, in the flat style shields.io made
    common (drawn here, so the site needs no outside service)."""
    v = progress.get("verified") or {}
    q = progress.get("queue") or {}
    pc = progress.get("pc_game") or {}
    if pc.get("bytes"):                 # the PC game is the main target: its share, by size
        pct = 100.0 * int(pc.get("verified_bytes") or 0) / int(pc["bytes"])
        left, right = "Scarface PC decomp", f"{pct:.1f}% of the code"
    else:
        done_b, open_b = int(v.get("bytes") or 0), int(q.get("bytes") or 0)
        pct = 100.0 * done_b / (done_b + open_b) if done_b + open_b else 0.0
        left, right = "Scarface decomp", f"{pct:.1f}% of the code"
    # widths from an average character width of the 11px sans-serif the badge uses
    lw, rw = 12 + int(len(left) * 6.4), 12 + int(len(right) * 6.4)
    w = lw + rw
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="20" role="img" '
            f'aria-label="{left}: {right}"><title>{left}: {right}</title>'
            f'<linearGradient id="s" x2="0" y2="100%"><stop offset="0" stop-color="#bbb" stop-opacity=".1"/>'
            f'<stop offset="1" stop-opacity=".1"/></linearGradient>'
            f'<clipPath id="r"><rect width="{w}" height="20" rx="3" fill="#fff"/></clipPath>'
            f'<g clip-path="url(#r)"><rect width="{lw}" height="20" fill="#0A0A0A"/>'
            f'<rect x="{lw}" width="{rw}" height="20" fill="#B5121B"/><rect width="{w}" height="20" fill="url(#s)"/></g>'
            f'<g fill="#fff" text-anchor="middle" font-family="Verdana,Geneva,DejaVu Sans,sans-serif" font-size="11">'
            f'<text x="{lw / 2:.1f}" y="15" fill="#010101" fill-opacity=".3">{left}</text>'
            f'<text x="{lw / 2:.1f}" y="14">{left}</text>'
            f'<text x="{lw + rw / 2:.1f}" y="15" fill="#010101" fill-opacity=".3">{right}</text>'
            f'<text x="{lw + rw / 2:.1f}" y="14">{right}</text></g></svg>\n')


def write_badge(docs_dir: Path) -> bool:
    import json
    try:
        progress = json.loads((docs_dir.parent / "reports" / "progress.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return False
    text = badge_svg(progress)
    path = docs_dir / "badge.svg"
    if path.exists() and path.read_text(encoding="utf-8").replace("\r\n", "\n") == text:
        return False
    _write(path, text)
    return True


def write_progress(registry: dict, reports_dir: Path) -> bool:
    import json
    path = reports_dir / "progress.json"
    previous = None
    try:
        previous = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        pass
    queue = None
    qpath = reports_dir / "full_remaining_queue.json"
    if qpath.exists():
        try:
            queue = settle_queue(json.loads(qpath.read_text(encoding="utf-8")), reports_dir, registry.get("entries", {}))
        except (OSError, ValueError):
            queue = None
    # A build that is not in the queue (no queue on this computer, or not all the game files) is counted from
    # its address-order list, which names every function of it; otherwise a computer with only some of the
    # game files would report 0 open functions for the others. (The picks for newcomers need the real queue.)
    # An archived build (registry_store.py) has nothing open: it isn't worked on, so it isn't counted as to do
    # and gives no picks for newcomers. Its matches still count, as matches, and are said apart ("archived").
    live = reports_dir / "verified_registry.json"
    if queue is not None:
        queue = [t for t in queue if registry_store.is_active(t.get("bin", ""), live)]
    in_queue = {t.get("bin") for t in queue or []}
    listed = [t for b, fns in known_from_files(reports_dir.parent / "reconstructed_src").items()
              if b not in in_queue and registry_store.is_active(b, live) for t in fns.values()]
    counted = (queue or []) + listed or None
    import good_first
    names = None
    try:
        names = json.loads((reports_dir / "names.json").read_text(encoding="utf-8")).get("names")
    except (OSError, ValueError, AttributeError):
        pass
    classes = None
    try:
        classes = json.loads((reports_dir / "classes.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        pass
    summary = progress_summary(registry, counted, previous, names if isinstance(names, dict) else None,
                               picks=bool(in_queue & set(good_first.MAIN_BINS)),
                               classes=classes if isinstance(classes, dict) else None)
    pc = pc_totals(registry, reports_dir.parent / "reconstructed_src")
    if pc:
        summary["pc_game"] = pc             # the main target, on its own: the site's headline and the badge
    archived = registry_store.archived_groups(live)
    if archived:                            # matches of the archived builds, by group, for the site to say so
        summary["archived"] = {g: sum(1 for e in registry.get("entries", {}).values()
                                      if registry_store.group_of(e.get("bin")) == g) for g in sorted(archived)}
    text = json.dumps(summary, indent=2) + "\n"
    if path.exists() and path.read_text(encoding="utf-8").replace("\r\n", "\n") == text:
        return False
    reports_dir.mkdir(parents=True, exist_ok=True)
    _write(path, text)
    return True


_TODO_RE = re.compile(r"^// \[TODO\] 0x([0-9A-Fa-f]{8}) (.*) \((\d+) B\)$")
_DONE_RE = re.compile(r"^// \[VERIFIED\] (.*) \((0x[0-9A-Fa-f]{8}), (\d+) B\)$")
FULL_LISTING = "every function in address order"


def known_from_files(recon_dir: Path, *, only: Optional[str] = None) -> Dict[str, Dict[int, dict]]:
    """The function list as the address-order files already have it (their [TODO] and [VERIFIED] lines), for
    when the game files are not here: the regenerated files then keep every function in its place."""
    out: Dict[str, Dict[int, dict]] = defaultdict(dict)
    for b, (fname, _f, _l) in BIN_INFO.items():
        if only is not None and b != only:
            continue
        path = recon_dir / fname
        if not path.exists():
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        if FULL_LISTING not in text[:600]:
            continue
        for line in text.splitlines():
            m = _TODO_RE.match(line)
            if m:
                va, sym, size = int(m.group(1), 16), m.group(2), int(m.group(3))
            else:
                m = _DONE_RE.match(line)
                if not m:
                    continue
                sym, va, size = m.group(1), int(m.group(2), 16), int(m.group(3))
            out[b][va] = {"bin": b, "fva_int": va, "symbol": sym, "size": size}
    return out


_LINE_BREAKS = "\n\r\x0b\x0c\x1c\x1d\x1e\x85\u2028\u2029"        # where str.splitlines() breaks a line
_BREAK_RE = re.compile("[%s]" % re.escape(_LINE_BREAKS))


def _line_start(text: str, pos: int) -> int:
    """Where the line holding text[pos] starts, as str.splitlines() cuts it."""
    width = 4096
    while True:
        lo = max(0, pos - width)
        last = None
        for last in _BREAK_RE.finditer(text, lo, pos):
            pass
        if last is not None:
            return last.end()
        if lo == 0:
            return 0
        width *= 4


def known_one(recon_dir: Path, b: str, va: int) -> Optional[dict]:
    """known_from_files(recon_dir)[b].get(va) without parsing every line: a check needs one function, and
    reading the whole list took most of a second. The same line wins (the last one for the address)."""
    info = BIN_INFO.get(b)
    path = recon_dir / info[0] if info else None
    if path is None or not path.exists():
        return None
    text = path.read_text(encoding="utf-8", errors="replace")
    if FULL_LISTING not in text[:600]:
        return None
    starts = []
    for m in re.finditer("%08X" % va, text, re.I):          # every line that spells the address
        s = _line_start(text, m.start())
        if not starts or starts[-1] != s:
            starts.append(s)
    found = None
    for s in starts:
        e = _BREAK_RE.search(text, s)
        line = text[s:e.start() if e else len(text)]
        t = _TODO_RE.match(line)
        if t:
            got, sym, size = int(t.group(1), 16), t.group(2), int(t.group(3))
        else:
            d = _DONE_RE.match(line)
            if not d:
                continue
            got, sym, size = int(d.group(2), 16), d.group(1), int(d.group(3))
        if got == va:
            found = {"bin": b, "fva_int": va, "symbol": sym, "size": size}
    return found


def write_outputs(registry: dict, recon_dir: Path, queue: Optional[list] = None,
                  known_from: Optional[Path] = None) -> List[str]:
    """(Re)write all generated files. Returns the relative paths written. `queue`: every function of the game
    files (the portal's tasks, matched or not); with it the address-order files list all of them. Without it,
    the list is read from the address-order files in `known_from` (default: recon_dir)."""
    entries: Dict[str, dict] = registry.get("entries", {})
    compiler = registry.get("compiler", "MSVC 7.10")
    try:
        _NAMES.clear()
        _NAMES.update(json.loads((recon_dir.parent / "reports" / "names.json").read_text(encoding="utf-8")).get("names") or {})
    except (OSError, ValueError):
        pass
    queue = settle_queue(queue, recon_dir.parent / "reports", entries)
    written: List[str] = []
    places: Dict[str, tuple] = {}          # key -> (file, first line, last line), for the website
    by_bin: Dict[str, List] = defaultdict(list)
    for k, e in entries.items():
        by_bin[e["bin"]].append((int(e["va"], 16), k, e))
    known: Dict[str, Dict[int, dict]] = defaultdict(dict)
    for t in queue or []:
        if t.get("bin") in BIN_INFO and "fva_int" in t:
            known[t["bin"]][int(t["fva_int"])] = t
    if any(b not in known for b in BIN_INFO):
        for b, fns in known_from_files(known_from or recon_dir).items():
            if b not in known:
                known[b] = fns
    # How many functions each class has. A matched function counts under the name it was matched with (the
    # one its class file is filed under), whether or not the queue still lists it: the count is then the
    # same from the queue (the portal) and from the committed files (check_repo.py, which has no game files).
    matched_as = {(b, va): e.get("symbol", "") for b, lst in by_bin.items() for va, _k, e in lst}
    class_total: Dict[tuple, int] = defaultdict(int)
    for b in set(known) | set(by_bin):
        fns = known.get(b) or {}
        if not fns:
            continue
        for va in set(fns) | {va for va, _k, _e in by_bin.get(b, [])}:
            symbol = matched_as.get((b, va)) or (fns.get(va) or {}).get("symbol", "")
            class_total[(b,) + classify_subsystem_and_class(symbol)] += 1
    for b, (fname, folder, label) in BIN_INFO.items():
        items = sorted(by_bin.get(b, []))
        allfn = known.get(b)
        if not items and not allfn and not (recon_dir / fname).exists():
            continue
        comp = BIN_COMPILER.get(b, compiler)
        if allfn:
            done = {va for va, _, _ in items}
            total = len(set(allfn) | done)
            text = _header(f"{label}, {FULL_LISTING}", comp, _progress_lines(len(items), total))
            rows = sorted([(va, 0, k, e) for va, k, e in items] + [(va, 1, "", t) for va, t in allfn.items() if va not in done],
                          key=lambda r: (r[0], r[1]))
            text += "".join(_block(k, x) if kind == 0 else _todo(va, x) for va, kind, k, x in rows)
        else:
            text = _header(f"{label}, verified functions in address order ({len(items)})", comp)
            text += "".join(_block(k, e) for _, k, e in items)
        _write(recon_dir / fname, text)
        written.append(fname)
        groups: Dict[tuple, List] = defaultdict(list)
        for va, k, e in items:
            groups[classify_subsystem_and_class(e["symbol"])].append((va, k, e))
        gen_root = recon_dir / folder
        keep = set()
        for (sub, cls), lst in groups.items():
            rel = Path(folder) / sub / f"{cls}.cpp"
            of = class_total.get((b, sub, cls), 0)
            body = _header(f"{label}, {sub}/{cls}.cpp ({len(lst)} verified)", comp,
                           _progress_lines(len(lst), max(of, len(lst)), fname) if of else "")
            line = body.count("\n") + 1
            for _, k, e in sorted(lst):
                block = _block(k, e)
                places[k] = ("reconstructed_src/" + str(rel).replace("\\", "/"), line, line + block.rstrip("\n").count("\n"))
                line += block.count("\n")
                body += block
            _write(recon_dir / rel, body)
            keep.add((recon_dir / rel).resolve())
            written.append(str(rel).replace("\\", "/"))
        # blank out generated files that no longer have entries (we never delete files)
        if gen_root.exists():
            for p in gen_root.rglob("*.cpp"):
                if p.resolve() not in keep and p.read_text(encoding="utf-8", errors="ignore").find("GENERATED from reports/verified_registry.json") != -1:
                    _write(p, _header(f"{label}, {p.relative_to(recon_dir)} (0 verified)", comp))
    if update_readme(recon_dir.parent / "README.md", registry):
        written.append("../README.md")
    if write_progress(registry, recon_dir.parent / "reports"):
        written.append("../reports/progress.json")
    # The website shows the builds that are worked on: the PC game alone while the others are archived
    # (registry_store.py). Their generated source files above stay as they are.
    live = recon_dir.parent / "reports" / "verified_registry.json"
    site = dict(registry, entries={k: e for k, e in entries.items() if registry_store.is_active(e["bin"], live)})
    site_known = {b: fns for b, fns in known.items() if registry_store.is_active(b, live)}
    if write_feed(site, recon_dir.parent / "docs"):
        written.append("../docs/feed.xml")
    if write_site_functions(site, recon_dir.parent / "docs", places):
        written.append("../docs/functions.json")
    if write_sitemap(site, recon_dir.parent / "docs"):
        written.append("../docs/sitemap.xml")
    if write_site_map(site, recon_dir.parent / "docs", site_known,
                      {b for b in MAP_BINS if registry_store.is_active(b, live)}):
        written.append("../docs/map.json")
    if write_badge(recon_dir.parent / "docs"):
        written.append("../docs/badge.svg")
    return written


if __name__ == "__main__":
    import json
    root = Path(__file__).resolve().parents[2]           # the project folder
    import registry_store as RS
    reg = RS.read()
    qfile = root / "reports" / "full_remaining_queue.json"          # every function; built from your game files
    queue = json.loads(qfile.read_text(encoding="utf-8")) if qfile.exists() else None
    for p in write_outputs(reg, root / "reconstructed_src", queue=queue):
        print("wrote reconstructed_src/" + p)
