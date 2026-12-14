#!/usr/bin/env python3
"""
Open functions that are an already-matched function with only numbers changed.

The portal already copies a match onto its exact look-alikes (portal/tools/lookalikes.py: the same bytes,
addresses aside). This goes one step further, for the pairs people were doing by hand: the same instructions
in the same order, where only plain numbers differ (a member's offset, a size, a count, a constant). For each
such pair it rewrites the matched function's C++ with the numbers changed, compiles it with the real compiler
and keeps the result only when it is the game's bytes exactly, with every address checked.

    python portal/scripts/near_lookalikes.py                 # dry run: says what would match, writes nothing
    python portal/scripts/near_lookalikes.py --write         # also puts each match in reports/to_submit/
    python portal/scripts/near_lookalikes.py --va 0x00434910 # one function
    python portal/scripts/near_lookalikes.py --below 0x00650000 --max-size 400

It never records a match and never touches the registry. With --write it leaves ordinary files in
reports/to_submit/, which a person sends with portal/scripts/submit_matches.py; the portal compiles each one
again before it records anything. Suggested in issue #399 (item 3).

How the numbers are changed (each try is compiled; at most --tries per pair):
  1. every literal equal to an old number becomes the new one (hex stays hex, decimal stays decimal);
  2. a size that changed by whole elements also changes array lengths (20 -> 16 bytes: `int d[5]` -> `int d[4]`);
  3. members that all moved by the same amount: one `char pad[N];` in a struct grows or shrinks by that amount.
"""
from __future__ import annotations

import argparse
import hashlib
import itertools
import json
import re
import sys
from pathlib import Path
from typing import Dict, Iterable, List, Optional, Sequence, Tuple

ROOT = Path(__file__).resolve().parents[2]
for _p in (ROOT / "portal", ROOT / "portal" / "tools"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

DEFAULT_FLAGS = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
MIN_INSTRUCTIONS = 6          # shorter than this, "the same instructions" says too little
TOOL = "portal/scripts/near_lookalikes.py (no AI)"
_NUMBER = re.compile(r"(?<![\w.])(0[xX][0-9A-Fa-f]+|\d+)(?![\w.])")
_PAD = re.compile(r"(\bchar\s+\w+\s*\[\s*)(0[xX][0-9A-Fa-f]+|\d+)(\s*\]\s*;)")
_ARRAY = re.compile(r"(\w\s*\[\s*)(0[xX][0-9A-Fa-f]+|\d+)(\s*\])")
_HEADER = re.compile(r"^\s*//\s*(?:bin|va|what|how|spec|tool|verify|unit)\s*:.*\n?", re.I | re.M)


# --------------------------------------------------------------------------- #
# Reading two functions side by side
# --------------------------------------------------------------------------- #

def shape(code: bytes) -> Tuple[str, int]:
    """(a hash of the instructions with every number left out, how many instructions)."""
    import similar as SIM
    toks = SIM.tokens(code)
    return hashlib.sha1("|".join(toks).encode()).hexdigest(), len(toks)


def _fields(code: bytes, va: int, skip: Iterable[int]) -> List[Tuple[str, int, int]]:
    """One (kind, value, size) per number in the code, in order: kind 'd' a displacement, 'i' an immediate.
    Numbers the linker fills in (offsets in `skip`) and jump or call distances are left out."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    skip = set(skip)
    out = []
    for ins in md.disasm(bytes(code), va):
        off = ins.address - va
        enc = ins.bytes
        if ins.mnemonic in ("call", "jmp") or ins.mnemonic.startswith(("j", "loop")):
            out.append(("x", 0, 0))                           # keeps the two lists in step
            continue
        if ins.disp_size and (off + ins.disp_offset) not in skip:
            raw = enc[ins.disp_offset:ins.disp_offset + ins.disp_size]
            out.append(("d", int.from_bytes(raw, "little", signed=True), ins.disp_size))
        else:
            out.append(("x", 0, 0))
        if ins.imm_size and (off + ins.imm_offset) not in skip:
            raw = enc[ins.imm_offset:ins.imm_offset + ins.imm_size]
            out.append(("i", int.from_bytes(raw, "little", signed=True), ins.imm_size))
        else:
            out.append(("x", 0, 0))
    return out


def number_changes(src: bytes, src_va: int, src_relocs: Iterable[int], dst: bytes, dst_va: int,
                   dst_relocs: Iterable[int]) -> Optional[List[Tuple[str, int, int]]]:
    """[(kind, old, new)] for every plain number that differs between two functions of the same shape, in the
    order they come, or None when the two do not line up number for number."""
    a, b = _fields(src, src_va, src_relocs), _fields(dst, dst_va, dst_relocs)
    if len(a) != len(b) or any(x[0] != y[0] for x, y in zip(a, b)):
        return None
    return [(x[0], x[1], y[1]) for x, y in zip(a, b) if x[0] != "x" and x[1] != y[1]]


# --------------------------------------------------------------------------- #
# Changing the numbers in the C++
# --------------------------------------------------------------------------- #

def _same_style(old_text: str, value: int) -> str:
    if old_text[:2].lower() == "0x":
        digits = f"{value:X}" if any(c in "ABCDEF" for c in old_text[2:]) or not any(c in "abcdef" for c in old_text[2:]) \
            else f"{value:x}"
        return old_text[:2] + digits.rjust(len(old_text) - 2, "0") if len(digits) <= len(old_text) - 2 else old_text[:2] + digits
    return str(value)


def swap_literals(cpp: str, mapping: Dict[int, int]) -> str:
    """Every numeric literal whose value is a key becomes its new value. A negative number is written in C++
    as a minus sign and a positive literal, so -3 -> -2 changes the 3 after a '-'. Names are never touched
    (sub_004C9F40 and m_Field14 hold no literal)."""
    neg = {-o: -n for o, n in mapping.items() if o < 0 and n < 0}
    pos = {o: n for o, n in mapping.items() if o >= 0 and n >= 0}

    def one(m: re.Match) -> str:
        text = m.group(1)
        try:
            v = int(text, 0) if text[:2].lower() == "0x" else int(text)
        except ValueError:
            return text
        before = cpp[:m.start()].rstrip()
        minus = False
        if before.endswith("-") and not before.endswith("--"):
            lead = before[:-1].rstrip()                 # what the minus follows decides: a sign, or a subtraction
            minus = (not lead or lead[-1] in "(=,<>!&|?:+*/%[{;"
                     or bool(re.search(r"\b(?:return|case)$", lead)))
        if minus and v in neg:
            return _same_style(text, neg[v])
        if not minus and v in pos:
            return _same_style(text, pos[v])
        return text
    return _NUMBER.sub(one, cpp)


def _each(pattern: re.Pattern, cpp: str, change) -> List[str]:
    """cpp once for every place the pattern matches, with that one place changed (change(value) -> new or None)."""
    out = []
    for m in pattern.finditer(cpp):
        text = m.group(2)
        v = int(text, 0) if text[:2].lower() == "0x" else int(text)
        new = change(v)
        if new is None or new == v or new <= 0:
            continue
        out.append(cpp[:m.start(2)] + _same_style(text, new) + cpp[m.end(2):])
    return out


def candidates(cpp: str, changes: Sequence[Tuple[str, int, int]], cap: int = 24) -> List[str]:
    """The C++ rewritten every way this tool knows, most likely first, without repeats, at most `cap`."""
    out: List[str] = []

    def add(text: str) -> None:
        if text != cpp and text not in out:
            out.append(text)

    whole: Dict[int, int] = {}
    clash = set()
    for _k, old, new in changes:
        if whole.get(old, new) != new:
            clash.add(old)
        whole[old] = new
    plain = {o: n for o, n in whole.items() if o not in clash}
    direct = swap_literals(cpp, plain) if plain else cpp
    add(direct)
    # members that moved together: one pad in a struct changes by the same amount
    deltas = []
    for k, old, new in changes:
        if k == "d" and (new - old) not in deltas:
            deltas.append(new - old)
    for d in deltas[:3]:
        for text in _each(_PAD, cpp, lambda v, d=d: v + d):
            add(text)
        if direct != cpp:
            for text in _each(_PAD, direct, lambda v, d=d: v + d):
                add(text)
    # a size that changed by whole elements: the array holding them changes length
    for _k, old, new in changes:
        for unit in (4, 2, 8, 1):
            if old > 0 and new > 0 and old % unit == 0 and new % unit == 0 and old // unit != new // unit:
                for text in _each(_ARRAY, cpp, lambda v, a=old // unit, b=new // unit: b if v == a else None):
                    add(text)
                    add(swap_literals(text, plain))
    # numbers that stand for two things: each one changed alone
    for old in sorted(clash):
        for _k, o, new in changes:
            if o == old:
                add(swap_literals(cpp, {**plain, old: new}))
    # one literal changed and the others left alone
    for old, new in list(plain.items())[:6]:
        add(swap_literals(cpp, {old: new}))
    return out[:cap]


def tidy_names(cpp: str, changes: Sequence[Tuple[str, int, int]]) -> str:
    """Stand-in member names that carry their old offset (m_Field14, field_24) get the new one. Only for
    reading: the caller keeps it only when the code still matches."""
    moved = {old: new for k, old, new in changes if k == "d" and old >= 0 and new >= 0}

    def one(m: re.Match) -> str:
        try:
            v = int(m.group(2), 16)
        except ValueError:
            return m.group(0)
        if v not in moved:
            return m.group(0)
        digits = f"{moved[v]:X}".rjust(len(m.group(2)), "0")
        return m.group(1) + (digits if m.group(2).upper() == m.group(2) else digits.lower())
    return re.sub(r"\b((?:m_)?[Ff]ield_?)([0-9A-Fa-f]{1,4})\b", one, cpp)


# --------------------------------------------------------------------------- #
# The run
# --------------------------------------------------------------------------- #

def own_code(entry: dict) -> str:
    """A matched function's C++ without the header comment lines of the file it came from."""
    return _HEADER.sub("", entry.get("code") or "").lstrip("\n")


def find_pairs(registry: dict, functions: List[dict], image, b: str = "pc", below: int = 0, max_size: int = 0,
               only: Optional[int] = None) -> List[Tuple[dict, List[Tuple[str, dict]]]]:
    """[(open function, [(key, matched entry), ...])] where each matched entry has the same shape."""
    by: Dict[str, List[Tuple[str, dict]]] = {}
    for key, e in registry.items():
        if not key.startswith(b + ":") or not e.get("code") or not e.get("size"):
            continue
        code = image.read(int(e["va"], 16), int(e["size"]))
        if not code:
            continue
        h, n = shape(code)
        if n >= MIN_INSTRUCTIONS:
            by.setdefault(h, []).append((key, e))
    out = []
    for t in functions:
        if t.get("bin") != b or f"{b}:0x{t['fva_int']:08X}" in registry:
            continue
        if only is not None and t["fva_int"] != only:
            continue
        if (below and t["fva_int"] >= below) or (max_size and int(t["size"]) > max_size):
            continue
        code = image.read(t["fva_int"], int(t["size"]))
        if not code:
            continue
        h, n = shape(code)
        if n >= MIN_INSTRUCTIONS and h in by:
            out.append((t, by[h]))
    return out


def try_pair(t: dict, key: str, e: dict, image, names: dict, tries: int) -> Optional[dict]:
    """The matched entry's code rewritten for t and compiled. {"code", "flags", "changes", "tried"} or None."""
    import decompme as DME
    import lookalikes as LA
    import msvc_verify as MV
    src_va, dst_va = int(e["va"], 16), t["fva_int"]
    src_bytes, dst_bytes = image.read(src_va, int(e["size"])), image.read(dst_va, int(t["size"]))
    try:
        src_rel, dst_rel = DME.find_relocations(src_bytes, src_va, image), DME.find_relocations(dst_bytes, dst_va, image)
    except Exception:                                   # noqa: BLE001
        return None
    changes = number_changes(src_bytes, src_va, [r.offset for r in src_rel], dst_bytes, dst_va, [r.offset for r in dst_rel])
    if changes is None:
        return None
    src = {"bin": t["bin"], "fva_int": src_va, "va": e["va"], "symbol": e.get("symbol") or f"sub_{src_va:08X}"}
    ported = LA.port_code(own_code(e), src, src_rel, t, dst_rel)
    if not ported:
        return None
    texts = [ported] if not changes else candidates(ported, changes, tries)
    flag_sets = [e.get("flags") or DEFAULT_FLAGS]
    flag_sets += [f for f in MV.flag_options(t["bin"], t.get("flags") or DEFAULT_FLAGS, dst_bytes) if f not in flag_sets]
    match = (e.get("match") or "").replace(f"{src_va:08X}", f"{dst_va:08X}")
    tried = 0
    for text in texts:
        for flags in flag_sets[:2]:
            tried += 1
            r = MV.verify_submission(text, dst_bytes, flags, match, fn_va=dst_va, image=image,
                                     include_dirs=[ROOT / "reconstructed_src" / "include", ROOT / "reconstructed_src"],
                                     known_names=names)
            if r.get("ok") and r.get("is_exact") and not r.get("hardcoded_addresses") and not r.get("reloc_unverified") \
                    and not r.get("reloc_mismatch"):
                neat = tidy_names(text, changes)
                if neat != text:
                    r2 = MV.verify_submission(neat, dst_bytes, flags, match, fn_va=dst_va, image=image,
                                              include_dirs=[ROOT / "reconstructed_src" / "include", ROOT / "reconstructed_src"],
                                              known_names=names)
                    if r2.get("ok") and r2.get("is_exact") and not r2.get("reloc_unverified") and not r2.get("reloc_mismatch"):
                        text = neat
                return {"code": text, "flags": flags, "changes": changes, "tried": tried, "match": match}
            if not r.get("ok") and tried == 1 and "compiler" in str(r.get("error", "")).lower() and "not" in str(r.get("error", "")).lower():
                return None
    return {"code": "", "flags": "", "changes": changes, "tried": tried, "match": match}


def describe_changes(changes: Sequence[Tuple[str, int, int]], limit: int = 6) -> str:
    seen, parts = set(), []
    for k, old, new in changes:
        if (k, old, new) in seen:
            continue
        seen.add((k, old, new))
        fmt = (lambda v: f"{v:#x}" if abs(v) > 9 else str(v))
        parts.append(f"{'offset' if k == 'd' else 'number'} {fmt(old)} -> {fmt(new)}")
    more = f" and {len(parts) - limit} more" if len(parts) > limit else ""
    return ", ".join(parts[:limit]) + more


def file_text(t: dict, key: str, e: dict, got: dict) -> str:
    va = t["fva_int"]
    lines = []
    if got.get("match"):
        lines.append(f"// verify: python portal/verify.py reports/to_submit/{t['bin']}_{va:08X}.cpp --va 0x{va:08X} "
                     f"--bin {t['bin']} --match '{got['match']}' --flags \"{got['flags']}\"")
    lines += [f"// bin: {t['bin']}", f"// va: 0x{va:08X}",
              f"// how: the matched code of {e['va']} (matched by {e.get('verified_by') or 'someone'}) with its numbers "
              f"changed: {describe_changes(got['changes']) or 'none, only addresses'}",
              f"// tool: {TOOL}", ""]
    return "\n".join(lines) + got["code"].rstrip("\n") + "\n"


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Open functions that are a matched function with only numbers changed.")
    ap.add_argument("--bin", default="pc", choices=["pc", "xb", "proto"])
    ap.add_argument("--va", help="only this open function (0x........)")
    ap.add_argument("--below", default="0", help="only functions below this address")
    ap.add_argument("--max-size", type=int, default=0, help="only functions of at most this many bytes")
    ap.add_argument("--tries", type=int, default=24, help="rewrites to compile per pair (default 24)")
    ap.add_argument("--limit", type=int, default=0, help="stop after this many open functions")
    ap.add_argument("--write", action="store_true", help="put each match in reports/to_submit/ (default: dry run)")
    ap.add_argument("--json", help="also write what was found to this file")
    args = ap.parse_args(argv)

    import agent as A
    import msvc_verify as MV
    if not MV.find_msvc71_bin():
        sys.exit("The 2003 compiler is not installed here (python portal/scripts/setup_msvc71.py, see docs/CONTRIBUTING.md).")
    image = A.image(args.bin)
    registry = A.registry()
    names = A.known_names(args.bin)
    only = int(args.va, 16) if args.va else None
    pairs = find_pairs(registry, A.functions(), image, args.bin, int(args.below, 16) if args.below != "0" else 0,
                       args.max_size, only)
    if args.limit:
        pairs = pairs[:args.limit]
    print(f"{len(pairs)} open {args.bin} function(s) have the same instructions as a matched one, numbers aside.")
    found, rows = 0, []
    out_dir = ROOT / "reports" / "to_submit"
    for t, twins in sorted(pairs, key=lambda p: p[0]["fva_int"]):
        got, used = None, None
        for key, e in twins[:4]:
            got = try_pair(t, key, e, image, names, args.tries)
            used = (key, e)
            if got and got["code"]:
                break
        label = f"0x{t['fva_int']:08X} ({t['size']} bytes)"
        if got and got["code"]:
            found += 1
            where = ""
            if args.write:
                path = out_dir / f"{t['bin']}_{t['fva_int']:08X}.cpp"
                if path.exists():
                    where = f"  (left alone: {path.name} is already there)"
                else:
                    path.write_text(file_text(t, used[0], used[1], got), encoding="utf-8")
                    where = f"  -> reports/to_submit/{path.name}"
            print(f"  MATCH  {label} from {used[1]['va']}: {describe_changes(got['changes']) or 'addresses only'}{where}")
        else:
            why = "the two do not line up number for number" if got is None else f"no rewrite matched in {got['tried']} tries"
            print(f"  no     {label} from {used[1]['va'] if used else '?'}: {why}")
        rows.append({"va": f"0x{t['fva_int']:08X}", "size": int(t["size"]), "from": used[1]["va"] if used else "",
                     "matched": bool(got and got["code"]), "changes": describe_changes(got["changes"]) if got else ""})
    print(f"{found} of {len(pairs)} would match." + ("" if args.write else " Dry run: nothing was written (--write puts them in reports/to_submit/)."))
    if args.json:
        Path(args.json).write_text(json.dumps(rows, indent=1), encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
