#!/usr/bin/env python3
"""
Command-line verifier: same rules as the portal, for people who work in their own editor.

    python portal/verify.py --status
    python portal/verify.py my_func.cpp --va 0x006DE620 --bin pc
    python portal/verify.py my_func.cpp --va 0x00011F20 --bin xb --match vfunc_03@Collidable@ --show-diff
    python portal/verify.py my_func.cpp --va 0x003DD090 --bin ps2 [--scratch SLUG]
    python portal/verify.py my_func.cpp --va 0x00845500 --bin ps2pause      (a PS2 overlay: ps2pause, ps2exotics, ...)

PS2 functions are compiled on decomp.me (the PS2 compiler can't be installed here) and compared here;
--scratch names any PS2 scratch to compile through, otherwise one is created for the function.

The function size is taken from the work queue when the address is in it, otherwise from
disassembling the original (override with --size).
"""

from __future__ import annotations

import argparse
import json
import sys
from collections import Counter
from pathlib import Path

PORTAL = Path(__file__).resolve().parent
ROOT = PORTAL.parent                      # the project folder
sys.path.insert(0, str(PORTAL / "tools"))

import ps2_overlay as PO  # noqa: E402

BINARIES = {"pc": ROOT / "binaries" / "Scarface.exe", "xb": ROOT / "binaries" / "default.xbe",
            "proto": ROOT / "binaries" / "game.xbe", "ps2": ROOT / "binaries" / "SLUS_211.11",
            **{o.bin: PO.path_for(ROOT / "binaries", o.bin) for o in PO.OVERLAYS}}
REGISTRY = ROOT / "reports" / "verified_registry.json"
QUEUE = ROOT / "reports" / "full_remaining_queue.json"
DEFAULT_FLAGS = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"


def status() -> int:
    import registry_store as RS
    reg = RS.read(REGISTRY)                       # the live registry (PC) and the archived builds
    entries = reg.get("entries", {})
    queue = json.loads(QUEUE.read_text(encoding="utf-8")) if QUEUE.exists() else []
    open_tasks = [t for t in queue if f"{t.get('bin')}:0x{t.get('fva_int', 0):08X}" not in entries]
    remaining = sum(1 for t in open_tasks if t.get("bin") in ("pc", "xb"))   # the released game on PC + Xbox
    proto_left = sum(1 for t in open_tasks if t.get("bin") == "proto")
    ps2_left = sum(1 for t in open_tasks if PO.is_ps2(t.get("bin")))
    by_bin = Counter("ps2" if PO.is_ps2(e["bin"]) else e["bin"] for e in entries.values())
    retail = by_bin.get("pc", 0) + by_bin.get("xb", 0)
    total = remaining + retail
    archived = RS.archived_groups(REGISTRY)
    print("=" * 72)
    print(" SCARFACE: THE WORLD IS YOURS — MATCHING DECOMP STATUS")
    print("=" * 72)
    print(f" Compiler           : {reg.get('compiler', 'unknown')}")
    if archived:                                  # the PC game only, for now; the others are said apart
        pc_done = by_bin.get("pc", 0)
        pc_left = sum(1 for t in open_tasks if t.get("bin") == "pc")
        print(f" PC (the project)   : {pc_done:,} verified, {pc_left:,} in the work queue"
              + (f" ({pc_done / (pc_done + pc_left) * 100:.2f}%)" if pc_left else ""))
        print(f" PC verified bytes  : {sum(int(e.get('size', 0)) for e in entries.values() if e['bin'] == 'pc'):,}")
        label = {"xb": "Xbox", "proto": "Xbox prototype", "ps2": "PS2"}
        print(" Archived           : " + ", ".join(f"{label[g]} {by_bin.get(g, 0):,}" for g in ("xb", "proto", "ps2")
                                                   if g in archived) + " (reports/archive/, not worked on for now)")
        print("-" * 72)
        board = Counter((e.get("verified_by") or "Imported (unattributed)") for e in entries.values() if e["bin"] == "pc")
        for i, (u, n) in enumerate(board.most_common(10), 1):
            print(f"   #{i:<2} {u:<34} {n:,}")
        print("=" * 72)
        return 0
    print(f" Verified functions : {retail:,}  (PC {by_bin.get('pc', 0):,}, Xbox {by_bin.get('xb', 0):,})")
    print(f" Work queue         : {remaining:,} functions")
    if total:
        print(f" Progress           : {retail / total * 100:.2f}% of {total:,} indexed functions")
    if by_bin.get("ps2", 0) or ps2_left:
        print(f" PS2                : {by_bin.get('ps2', 0):,} of {by_bin.get('ps2', 0) + ps2_left:,} (own compiler, checked on decomp.me)")
    if by_bin.get("proto", 0) or proto_left:
        print(f" Xbox prototype     : {by_bin.get('proto', 0):,} of {by_bin.get('proto', 0) + proto_left:,} (unreleased code, counted on its own)")
    print(f" Verified bytes     : {sum(int(e.get('size', 0)) for e in entries.values() if not PO.is_ps2(e['bin'])):,}")
    print("-" * 72)
    board = Counter((e.get("verified_by") or "Imported (unattributed)") for e in entries.values())
    for i, (u, n) in enumerate(board.most_common(10), 1):
        print(f"   #{i:<2} {u:<34} {n:,}")
    print("=" * 72)
    return 0


def check_ps2(args) -> int:
    import ps2_binary as PB
    import ps2_verify as PV
    from cpp_policy import check_genuine_cpp, format_violations
    from game_files import refusal
    if not BINARIES["ps2"].exists():
        print("binaries/SLUS_211.11 is missing; see binaries/README.md.")
        return 2
    problem = refusal(BINARIES["ps2"])
    if problem:
        print(problem)
        return 2
    img = PB.Ps2Image(BINARIES["ps2"])
    b = args.bin
    if b != "ps2":                                  # an overlay: the program with it loaded
        path = BINARIES[b]
        if not path.exists():
            print(f"binaries/{PO.FOLDER}/{path.name} is missing: the portal copies it out of your PS2 disc when it starts.")
            return 2
        problem = PO.refusal(path, b)
        if problem:
            print(problem)
            return 2
        img = PB.Ps2Image.with_overlay(img, path.read_bytes(), path.name)
    va = int(args.va, 16)
    size = args.size
    if QUEUE.exists() and not size:
        for t in json.loads(QUEUE.read_text(encoding="utf-8")):
            if t.get("bin") == b and t.get("fva_int") == va:
                size = int(t["size"])
                break
    if not size:
        f = PB.find_functions(img).get(va)
        if not f:
            print(f"0x{va:08X} is not the start of a PS2 function. Pass --size.")
            return 2
        size = f.size
    target = img.read(va, size)
    code = Path(args.file).read_text(encoding="utf-8")
    bad = check_genuine_cpp(code)
    if bad:
        print(format_violations(bad))
        return 1
    slug = args.scratch
    local = PV.local_compiler() if not slug else None
    if local is None and not slug:
        made = PV.create_scratch(PV.scratch_fields(f"Scarface (PS2) func_{va:08X}", PB.function_asm(img, va, size), code))
        if not made.get("ok"):
            print(made.get("error"))
            return 2
        slug = made["slug"]
        print(f"Created {made['url']}")
    where = f"on this computer ({local})" if local is not None else "on decomp.me"
    print(f"{PV.COMPILER} {where}, flags {PV.FLAGS}\nTarget {b}:0x{va:08X}, {size} bytes")
    res = PV.compile_locally(code) if local is not None else PV.compile_on_decompme(slug, code)
    if local is not None and not res.get("ok") and res.get("compiler_error") is None:
        print(f"{res.get('error')}\nGoing through decomp.me instead.")      # it could not run here (no licence, say)
        made = PV.create_scratch(PV.scratch_fields(f"Scarface (PS2) func_{va:08X}", PB.function_asm(img, va, size), code))
        if not made.get("ok"):
            print(made.get("error"))
            return 2
        print(f"Created {made['url']}")
        res = PV.compile_on_decompme(made["slug"], code)
    if not res.get("ok"):
        print("\n" + (res.get("compiler_error") or res.get("error") or "compile failed"))
        return 1
    obj = PV.parse_object(res["object"])
    fn, r = PV.best_function(target, obj, va, img)
    if fn is None:
        print("The C++ compiled, but it has no function in it.")
        return 1
    verified = r["is_exact"] and not r["hardcoded_addresses"]
    print(f"Function : {obj.name_of(fn)} ({r['compiled_size']} bytes)")
    print(f"Result   : {r['matched_bytes']}/{r['total_bytes']} bytes ({r['match_percent']}%)"
          f" | relocations checked {r['reloc_checked']}, unchecked {r['reloc_unverified']}")
    for line in r["notes"] + r["reloc_mismatch"]:
        print("  - " + line)
    for line in r["hardcoded_addresses"]:
        print("  - hard-coded address: " + line)
    print("\nVERIFIED" if verified else "\nNOT VERIFIED")
    return 0 if verified else 1


def check(args) -> int:
    if PO.is_ps2(args.bin):
        return check_ps2(args)
    from msvc_verify import (verify_submission, compiler_version, flag_options, slot_address_match,
                             verify_line_options, apply_pc_verdict, prefer_g6_tie)
    from sf_binaries import BinaryImage, collect_call_targets, function_extent
    b = args.bin
    if not BINARIES[b].exists():
        print(f"binaries/{BINARIES[b].name} is missing; see binaries/README.md.")
        return 2
    from game_files import refusal
    problem = refusal(BINARIES[b])
    if problem:
        print(problem)
        return 2
    img = BinaryImage(BINARIES[b])
    va = int(args.va, 16)
    size = args.size
    match = args.match or ""
    code = Path(args.file).read_text(encoding="utf-8")
    explicit = getattr(args, "flags_given", args.flags != DEFAULT_FLAGS)
    flags = args.flags
    if QUEUE.exists() and not size:
        for t in json.loads(QUEUE.read_text(encoding="utf-8")):
            if t.get("bin") == b and t.get("fva_int") == va:
                size = t["size"]
                match = (match or verify_line_options(code).get("match") or slot_address_match(t, code)
                         or t.get("match_substr", ""))
                flags = args.flags if explicit else t.get("flags", flags)
                break
    if not size:
        ext = function_extent(img, va, collect_call_targets(img))
        if not ext.ok:
            print(f"Could not size the function at 0x{va:08X}: {ext.reason}. Pass --size.")
            return 2
        size = ext.size
    target = img.read(va, size)
    if target is None or (b == "pc" and (not target or len(target) != size)):
        print(f"Could not read all {size} target bytes at 0x{va:08X}.")
        return 2
    import names as NAMES
    known = NAMES.addresses(NAMES.load(ROOT / "reports" / "names.json"), b)
    # Flags given on the command line are used as they are; otherwise the usual sets are tried in turn.
    options = [flags] if explicit else flag_options(b, flags, target, va=va, automatic=True)
    r = {}
    for flags in options:
        res = verify_submission(code, target, flags, match, fn_va=va, image=img, known_names=known,
                                include_dirs=[ROOT / "reconstructed_src" / "include", ROOT / "reconstructed_src", Path(args.file).resolve().parent])
        res["flags"] = flags
        if b == "pc":
            apply_pc_verdict(res, size)
        if (not r or res.get("verified") or (res.get("ok") and
                (res.get("matched_bytes", 0) > r.get("matched_bytes", -1) or prefer_g6_tie(r, res)))):
            r = res
        if res.get("ok") and res.get("is_exact"):
            break
    print(f"{compiler_version()}\nTarget {b}:0x{va:08X}, {size} bytes, flags {r['flags']}")
    if not r.get("ok"):
        print("\n" + r["compiler_error"])
        return 1
    verified = r["is_exact"] and not r["hardcoded_addresses"]
    print(f"Function : {r['compiled_sym']} ({r['compiled_size']} bytes)")
    print(f"Result   : {r['matched_bytes']}/{r['total_bytes']} bytes ({r['match_percent']}%)"
          f" | relocations checked {r['reloc_checked']}, unchecked {r['reloc_unverified']}")
    if r.get("verification_error"):
        print("  - " + r["verification_error"])
    for line in r["notes"] + r["reloc_mismatch"]:
        print("  - " + line)
    for line in r["hardcoded_addresses"]:
        print("  - hard-coded address: " + line)
    if args.show_diff or not verified:
        print("\n  off  target compiled")
        for d in r["diff_details"]:
            if d["status"] != "match" or args.show_diff:
                print(f"  {d['idx']:4X}   {d['target']:>2}    {d['compiled']:>2}   {d['status']}")
    print("\nVERIFIED" if verified else "\nNOT VERIFIED")
    return 0 if verified else 1


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", nargs="?", help="C++ file to verify")
    ap.add_argument("--status", action="store_true", help="print verified/queue totals")
    ap.add_argument("--va", help="original function address (hex)")
    ap.add_argument("--bin", choices=sorted(BINARIES), default="pc")
    ap.add_argument("--size", type=int, default=0)
    ap.add_argument("--match", help="substring of the compiled symbol name to compare")
    ap.add_argument("--flags")
    ap.add_argument("--show-diff", action="store_true")
    ap.add_argument("--scratch", help="PS2: a decomp.me scratch id to compile through")
    a = ap.parse_args()
    a.flags_given = a.flags is not None
    if not a.flags_given:
        a.flags = DEFAULT_FLAGS
    if a.status or not a.file:
        return status()
    if not a.va:
        ap.error("--va is required when verifying a file")
    return check(a)


if __name__ == "__main__":
    sys.exit(main())
