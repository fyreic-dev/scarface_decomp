#!/usr/bin/env python3
"""
Open functions that are the compiler's own standard library, instantiated for one of the game's types.

The game sorts and heaps its records with <algorithm>. Each use leaves a family of small functions in the
game (std::_Sort, _Median, _Insertion_sort, _Unguarded_partition, sort_heap, _Adjust_heap, _Make_heap ...),
one family per element type. Their source is the header that ships with the 2003 compiler, so the only
unknowns are the element: how big it is, what it is ordered by, and which /G flag the file had.

This tool compiles those templates for a grid of element types, looks for open functions with the same
instructions, and for each one found tries the element sizes and key offsets until the bytes are the game's.

    python portal/scripts/stdlib_sweep.py                  # dry run: says what would match, writes nothing
    python portal/scripts/stdlib_sweep.py --write          # also puts each match in reports/to_submit/
    python portal/scripts/stdlib_sweep.py --below 0x00650000

It never records a match and never touches the registry. With --write it leaves ordinary files in
reports/to_submit/ for portal/scripts/submit_matches.py; the portal compiles each one again before it records
anything. Suggested in issue #399 (item 4).
"""
from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Dict, List, Optional, Tuple

ROOT = Path(__file__).resolve().parents[2]
for _p in (ROOT / "portal", ROOT / "portal" / "tools", ROOT / "portal" / "scripts"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
G6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
TOOL = "portal/scripts/stdlib_sweep.py (no AI)"
SIZES = (4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 56, 64)
KEYS = ("float", "int", "unsigned int")
SCALARS = ("int", "unsigned int", "float", "short", "unsigned short", "char", "unsigned char", "double")
TWO = ("sort", "sort_heap", "make_heap", "push_heap", "pop_heap", "stable_sort", "reverse")   # (first, last)
THREE = ("partial_sort", "nth_element")                                                       # (first, mid, last)
MIN_BYTES = 24
# which public template brings a helper with it
OWNER = {"_Sort": "sort", "_Median": "sort", "_Med3": "sort", "_Insertion_sort": "sort",
         "_Unguarded_partition": "sort", "sort": "sort",
         "sort_heap": "sort_heap", "_Adjust_heap": "sort_heap", "_Pop_heap": "sort_heap", "_Pop_heap_0": "pop_heap",
         "pop_heap": "pop_heap", "_Make_heap": "make_heap", "make_heap": "make_heap",
         "_Push_heap": "push_heap", "_Push_heap_0": "push_heap", "push_heap": "push_heap",
         "_Partial_sort": "partial_sort", "partial_sort": "partial_sort", "nth_element": "nth_element",
         "_Reverse": "reverse", "reverse": "reverse"}


def helper_name(symbol: str) -> str:
    """??$_Sort@PAUR@@H@std@@... -> _Sort"""
    m = re.match(r"\?\?\$(\w+?)@", symbol)
    return m.group(1) if m else ""


def record(size: int, key_type: str, key_at: int, name: str) -> str:
    rows = [f"    {key_type} m_Key;" if off == key_at else f"    int m_Field{off:02X};" for off in range(0, size, 4)]
    return f"struct {name}\n{{\n" + "\n".join(rows) + "\n};\n"


def source(style: str, size: int, key_type: str, key_at: int, name: str = "R", only: Optional[str] = None) -> str:
    """A file that instantiates the sort and heap templates for one element type.
    style: "op" (the record has operator<), "pred" (a comparison function is passed), "scalar" (plain
    numbers), "ptrpred" (pointers to records, with a comparison function)."""
    out = "#include <algorithm>\n\n"
    if style in ("op", "pred"):
        out += record(size, key_type, key_at, name) + "\n"
        elem = name
    elif style == "scalar":
        elem = key_type
    else:
        out += f"struct {name};\n\n"
        elem = name + "*"
    if style == "op":
        out += (f"inline bool operator<(const {name}& left, const {name}& right)\n{{\n"
                f"    return left.m_Key < right.m_Key;\n}}\n\n")
    pred = ""
    if style == "pred":
        pred = f", bool (__cdecl*)(const {elem}&, const {elem}&)"
    elif style == "ptrpred":
        pred = f", bool (__cdecl*)({elem}, {elem})"
    for f in TWO:
        if (only and f != only) or (pred and f == "reverse"):
            continue
        out += f"template void std::{f}<{elem}*{pred}>({elem}*, {elem}*{pred});\n"
    for f in THREE:
        if only and f != only:
            continue
        out += f"template void std::{f}<{elem}*{pred}>({elem}*, {elem}*, {elem}*{pred});\n"
    return out


def grid() -> List[Tuple[str, int, str]]:
    rows = [("op", s, k) for s in SIZES for k in KEYS]
    rows += [("pred", s, "int") for s in SIZES]              # the key is never read: one type is enough
    rows += [("scalar", 0, k) for k in SCALARS]
    rows += [("ptrpred", 0, "")]
    return rows


def build_index(progress=None) -> Dict[str, List[dict]]:
    """{shape: [{"style", "size", "key", "flags", "symbol", "bytes"}]} for every helper the grid emits."""
    import msvc_verify as MV
    import near_lookalikes as NL
    index: Dict[str, List[dict]] = {}
    rows = grid()
    for n, (style, size, key) in enumerate(rows):
        for flags in (G7, G6):
            r = MV.compile_cpp(source(style, size, key, 0), flags)
            if not r.ok:
                continue
            for f in MV.CoffObject(r.obj).functions():
                if len(f.code) < MIN_BYTES or not f.name.startswith("??$"):
                    continue
                index.setdefault(NL.shape(f.code)[0], []).append(
                    {"style": style, "size": size, "key": key, "flags": flags, "symbol": f.name, "bytes": len(f.code)})
        if progress:
            progress(n + 1, len(rows))
    return index


def plans(cands: List[dict], target_size: int) -> List[Tuple[str, int, str, int, str, str]]:
    """(style, size, key type, key offset, flags, helper) to try for one open function, likeliest first:
    the grid entries whose helper already has the function's size, then the others, then every key offset."""
    seen, out = set(), []
    ordered = sorted(cands, key=lambda c: (c["bytes"] != target_size, c["flags"] != G7, c["size"]))
    for c in ordered:
        helper = helper_name(c["symbol"])
        offsets = range(0, c["size"], 4) if c["style"] == "op" else (0,)
        for at in offsets:
            key = (c["style"], c["size"], c["key"], at, c["flags"], helper)
            if key not in seen:
                seen.add(key)
                out.append(key)
    return out


def describe(style: str, size: int, key: str, at: int, helper: str) -> str:
    owner = OWNER.get(helper, "sort")
    which = f"std::{helper}" if helper == owner else f"{helper}, a helper of std::{owner},"
    if style == "op":
        what = f"{size}-byte records ordered by the {key} at +{at:#x}" if at else f"{size}-byte records ordered by their leading {key}"
    elif style == "pred":
        what = f"{size}-byte records, with the comparison function it is given"
    elif style == "scalar":
        what = f"{key} values"
    else:
        what = "pointers, with the comparison function it is given"
    return f"The standard library's {which} for {what}."


def try_function(t: dict, cands: List[dict], image, names: dict, tries: int) -> Optional[dict]:
    """{"code", "flags", "match", "what", "tried"} when some element type gives the game's bytes, else
    {"code": "", "tried": n}."""
    import msvc_verify as MV
    import near_lookalikes as NL
    va, size = t["fva_int"], int(t["size"])
    target = image.read(va, size)
    want = NL.shape(target)[0]
    name = f"Class_{va:08X}"
    tried = 0
    for style, esize, key, at, flags, helper in plans(cands, size)[:tries]:
        only = OWNER.get(helper)
        text = source(style, esize, key, at, name, only)
        r = MV.compile_cpp(text, flags)
        if not r.ok:
            continue
        for f in MV.CoffObject(r.obj).functions():
            if len(f.code) != size or helper_name(f.name) != helper or NL.shape(f.code)[0] != want:
                continue
            tried += 1
            v = MV.verify_submission(text, target, flags, f.name, fn_va=va, image=image,
                                     include_dirs=[ROOT / "reconstructed_src" / "include", ROOT / "reconstructed_src"],
                                     known_names=names)
            if v.get("ok") and v.get("is_exact") and not v.get("hardcoded_addresses") and not v.get("reloc_unverified") \
                    and not v.get("reloc_mismatch"):
                return {"code": text, "flags": flags, "match": f.name, "tried": tried,
                        "what": describe(style, esize, key, at, helper)}
    return {"code": "", "tried": tried}


def file_text(t: dict, got: dict) -> str:
    va = t["fva_int"]
    head = [f"// verify: python portal/verify.py reports/to_submit/{t['bin']}_{va:08X}.cpp --va 0x{va:08X} --bin {t['bin']} "
            f"--match '{got['match']}' --flags \"{got['flags']}\"",
            f"// bin: {t['bin']}", f"// va: 0x{va:08X}", f"// what: {got['what']}",
            "// how: the compiler's own <algorithm> header, instantiated for an element of this size and key; "
            "the other members of the element are not known",
            f"// tool: {TOOL}", ""]
    return "\n".join(head) + got["code"]


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Open functions that are the standard library's sort and heap helpers.")
    ap.add_argument("--bin", default="pc", choices=["pc"])
    ap.add_argument("--va", help="only this open function (0x........)")
    ap.add_argument("--below", default="0", help="only functions below this address")
    ap.add_argument("--tries", type=int, default=120, help="element types to compile per function (default 120)")
    ap.add_argument("--write", action="store_true", help="put each match in reports/to_submit/ (default: dry run)")
    ap.add_argument("--json", help="also write what was found to this file")
    args = ap.parse_args(argv)

    import agent as A
    import msvc_verify as MV
    import near_lookalikes as NL
    if not MV.find_msvc71_bin():
        sys.exit("The 2003 compiler is not installed here (python portal/scripts/setup_msvc71.py, see docs/CONTRIBUTING.md).")
    image = A.image(args.bin)
    registry = A.registry()
    names = A.known_names(args.bin)
    below = int(args.below, 16) if args.below != "0" else 0
    only = int(args.va, 16) if args.va else None
    print("Compiling the templates for the grid of element types (about a minute)...", flush=True)
    index = build_index()
    print(f"{sum(len(v) for v in index.values())} library functions in {len(index)} shapes.", flush=True)
    hits = []
    for t in A.functions():
        if t.get("bin") != args.bin or f"{args.bin}:0x{t['fva_int']:08X}" in registry or int(t["size"]) < MIN_BYTES:
            continue
        if (only is not None and t["fva_int"] != only) or (below and t["fva_int"] >= below):
            continue
        code = image.read(t["fva_int"], int(t["size"]))
        if code and NL.shape(code)[0] in index:
            hits.append((t, index[NL.shape(code)[0]]))
    print(f"{len(hits)} open {args.bin} function(s) have the instructions of one of them.")
    found, rows = 0, []
    out_dir = ROOT / "reports" / "to_submit"
    for t, cands in sorted(hits, key=lambda h: h[0]["fva_int"]):
        got = try_function(t, cands, image, names, args.tries)
        label = f"0x{t['fva_int']:08X} ({t['size']} bytes)"
        if got and got["code"]:
            found += 1
            where = ""
            if args.write:
                path = out_dir / f"{t['bin']}_{t['fva_int']:08X}.cpp"
                if path.exists():
                    where = f"  (left alone: {path.name} is already there)"
                else:
                    path.write_text(file_text(t, got), encoding="utf-8")
                    where = f"  -> reports/to_submit/{path.name}"
            print(f"  MATCH  {label}: {got['what']}{where}", flush=True)
        else:
            kinds = sorted({helper_name(c["symbol"]) for c in cands})
            print(f"  no     {label}: looks like {', '.join(kinds[:3])}; no element type matched in {got['tried']} tries", flush=True)
        rows.append({"va": f"0x{t['fva_int']:08X}", "size": int(t["size"]), "matched": bool(got and got["code"]),
                     "what": (got or {}).get("what", "")})
    print(f"{found} of {len(hits)} would match." + ("" if args.write else " Dry run: nothing was written (--write puts them in reports/to_submit/)."))
    if args.json:
        Path(args.json).write_text(json.dumps(rows, indent=1), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
