#!/usr/bin/env python3
"""What the PC game's C++ exception frames say about the functions that have one.

The PC game was built with C++ exceptions on (/EHsc; the Xbox game was not). Every function that has an
object with a destructor alive at some point gets a frame: its prologue pushes -1 and a small stub
(`mov eax, FuncInfo; jmp __CxxFrameHandler`), and the FuncInfo record lists one state per such object,
each with a tiny piece of clean-up code (an unwind funclet) that destroys it if something throws:

    lea ecx, [ebp-0x24]          ; a local object at ebp-0x24
    jmp Foo::~Foo

    mov ecx, [ebp-0x10]          ; `this` (kept at ebp-0x10)
    add ecx, 0x18                ; its member at offset 0x18
    jmp Bar::~Bar

    mov eax, [ebp-0x14]          ; memory from `new` whose constructor threw
    push eax
    call operator delete

So the game says, for 1,500-odd functions, which objects with destructors they hold, of which class (by
the destructor's name or class), where in the frame or in `this`, and in which order they come to life
(the state numbers). That is exact: a match must have the same objects in the same order, or its frame
comes out different. The try blocks and the types their catch clauses take are read too.

Everything comes from the game's own program file (binaries/Scarface.exe), with the names on record
(reports/names.json) and the project's class map (reports/class_map_pc.json) to say whose destructor
a funclet calls.

    python portal/tools/eh_frames.py            -> reports/eh_frames_pc.json
    python portal/tools/eh_frames.py --show 0x004019C0
"""
from __future__ import annotations

import argparse
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path
from typing import Dict, List, Optional, Tuple

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parents[1]
sys.path.insert(0, str(TOOLS))

OUT = ROOT / "reports" / "eh_frames_pc.json"
MAGIC = 0x19930520
GAME = (0x00401000, 0x0072F000)          # the game's own code (the protection's code is elsewhere)


def load():
    from sf_binaries import BinaryImage
    return BinaryImage(ROOT / "binaries" / "Scarface.exe")


def u32(img, va: int) -> int:
    b = img.read(va, 4)
    return struct.unpack("<I", b)[0] if b and len(b) == 4 else 0


def funcinfos(img) -> Dict[int, Tuple[int, int, int, int]]:
    """{FuncInfo address: (states, unwind map, try blocks, try map)} for every record that looks whole."""
    out = {}
    pat = struct.pack("<I", MAGIC)
    for sec in img.sections:
        data = img.read(sec.va, sec.vsize) or b""
        i = data.find(pat)
        while i >= 0:
            va = sec.va + i
            rec = data[i + 4:i + 20]
            if len(rec) == 16:
                states, unwind, ntry, ptry = struct.unpack("<4I", rec)
                if 0 < states < 1000 and img.read(unwind, 8) and (ntry == 0 or img.read(ptry, 20)):
                    out[va] = (states, unwind, ntry, ptry)
            i = data.find(pat, i + 4)
    return out


def stubs_and_owners(img, infos) -> Tuple[Dict[int, int], Dict[int, List[int]]]:
    """{stub: FuncInfo} for `mov eax, FuncInfo; jmp handler` in the game's code, and {stub: [the places
    that push it after push -1, with or without `mov eax, fs:[0]` between]} (the functions' prologues)."""
    lo, hi = GAME
    sec = img.section_of(lo)
    code = img.read(lo, min(hi, sec.va + sec.raw_size) - lo) or b""
    stubs = {}
    i = code.find(b"\xB8")
    while i >= 0 and i + 10 <= len(code):
        if code[i + 5] == 0xE9:
            v = struct.unpack_from("<I", code, i + 1)[0]
            if v in infos:
                stubs[lo + i] = v
        i = code.find(b"\xB8", i + 1)
    owners: Dict[int, List[int]] = defaultdict(list)
    for s in stubs:
        # Two prologue orders: `push -1; push stub`, and `push -1; mov eax, fs:[0]; push stub` (26
        # functions, 0x0050A3E0; docs/COMPILER_NOTES.md section 12 says which comes when). The place
        # recorded is the `push -1`.
        for pat in (b"\x6A\xFF\x68" + struct.pack("<I", s),
                    b"\x6A\xFF\x64\xA1\x00\x00\x00\x00\x68" + struct.pack("<I", s)):
            k = code.find(pat)
            while k >= 0:
                owners[s].append(lo + k)
                k = code.find(pat, k + 1)
        owners[s].sort()
    return stubs, owners


def funclet(img, va: int) -> dict:
    """Read one unwind funclet: what it hands to what."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    code = img.read(va, 48) or b""
    obj: Optional[str] = None
    base: Optional[str] = None
    add = 0
    ins_list = list(md.disasm(code, va))[:4]
    if (len(ins_list) == 4 and ins_list[0].mnemonic == "mov" and ins_list[1].mnemonic == "and"
            and ins_list[2].mnemonic == "mov" and ins_list[3].mnemonic == "ret"
            and ins_list[0].op_str.startswith("eax, dword ptr [0x")):
        # a function-local static whose constructor threw: its "done" bit in the guard word is cleared again
        guard = int(ins_list[0].op_str.split("[")[1].rstrip("]"), 16)
        reg, mask = [x.strip() for x in ins_list[1].op_str.split(",")]
        mask = int(mask, 0)
        width, shift = {"al": (8, 0), "ah": (8, 8), "eax": (32, 0)}.get(reg, (32, 0))
        cleared = ~mask & ((1 << width) - 1)
        bit = (cleared.bit_length() - 1 + shift) if cleared and cleared & (cleared - 1) == 0 else None
        return {"kind": "static", "guard": f"0x{guard:08X}", **({"bit": bit} if bit is not None else {})}
    for ins in md.disasm(code, va):
        op = ins.op_str.replace(" ", "")
        if ins.mnemonic == "lea" and op.startswith("ecx,[ebp"):
            obj, base, add = "local", op[8:-1], 0
        elif ins.mnemonic == "mov" and op.startswith("ecx,dwordptr[ebp"):
            obj, base, add = "pointer", op[16:-1], 0
        elif ins.mnemonic == "mov" and op.startswith("eax,dwordptr[ebp"):
            obj, base, add = "pointer", op[16:-1], 0
        elif ins.mnemonic == "mov" and op.startswith("ecx,eax") or op.startswith("ecx,dwordptr[eax"):
            pass
        elif ins.mnemonic == "add" and op.startswith("ecx,"):
            try:
                add += int(op[4:], 0)
            except ValueError:
                pass
        elif ins.mnemonic in ("jmp", "call"):
            try:
                target = int(ins.op_str, 16)
            except ValueError:
                return {"kind": "other"}
            out = {"kind": obj or "other", "calls": target}
            if base:
                out["at"] = base.replace("ebp", "") or "+0"
            if add:
                out["member"] = add
            if ins.mnemonic == "call":
                out["then"] = "call"
            return out
        elif ins.mnemonic == "ret":
            break
    return {"kind": "other"}


def owner_of(starts: List[int], va: int) -> Optional[int]:
    import bisect
    i = bisect.bisect_right(starts, va) - 1
    return starts[i] if i >= 0 else None


def build() -> dict:
    import pairing as P
    img = load()
    infos = funcinfos(img)
    stubs, owners = stubs_and_owners(img, infos)
    listed = P.listed(ROOT / "reconstructed_src" / "Original_Binary_Order_PC_1002.cpp")
    starts = sorted(listed)
    names = {int(k[3:], 16): v.get("name") for k, v in
             json.loads((ROOT / "reports" / "names.json").read_text(encoding="utf-8"))["names"].items()
             if k.startswith("pc:")}
    cmap = {}
    try:
        for pc, cls, how, _d in json.loads((ROOT / "reports" / "class_map_pc.json").read_text(encoding="utf-8"))["functions"]:
            cmap[int(pc, 16)] = (cls, how)
    except (OSError, ValueError):
        pass
    deletes = {va for va, n in names.items() if n and n.split("::")[-1] in ("OperatorDelete", "operator delete")}

    def what(target: int) -> str:
        n = names.get(target)
        if n:
            return n
        c = cmap.get(target)
        if c and c[1] in ("destructor", "vtable store"):
            return f"{c[0]}::~{c[0].split('::')[-1].split('<')[0]} (class map: {c[1]})"
        if c:
            return f"a function of {c[0]} (class map: {c[1]})"
        return f"sub_{target:08X}"

    functions = {}
    stats = Counter()
    for stub, fi in sorted(stubs.items()):
        states, unwind, ntry, ptry = infos[fi]
        rows = []
        for s in range(states):
            to, act = struct.unpack("<iI", img.read(unwind + 8 * s, 8))
            if not act:
                rows.append({"state": s, "back_to": to, "kind": "none"})
                continue
            f = funclet(img, act)
            f.update({"state": s, "back_to": to, "funclet": f"0x{act:08X}"})
            t = f.pop("calls", None)
            if t is not None:
                if t in deletes:
                    f["kind"] = "delete"
                f["calls"] = f"0x{t:08X}"
                f["what"] = what(t)
                stats["named" if not f["what"].startswith("sub_") else "unnamed"] += 1
            stats[f["kind"]] += 1
            rows.append(f)
        catches = []
        for t in range(ntry):
            lo_s, hi_s, catch_s, ncatch, pcatch = struct.unpack("<iiiII", img.read(ptry + 20 * t, 20))
            types = []
            for c in range(ncatch):
                _adj, ptd, _disp, handler = struct.unpack("<IIiI", img.read(pcatch + 16 * c, 16))
                if ptd:
                    raw = (img.read(ptd + 8, 200) or b"").split(b"\0")[0].decode("latin-1")
                    types.append(raw)
                else:
                    types.append("...")
            catches.append({"states": [lo_s, hi_s], "catch": types})
            stats["try blocks"] += 1
        for at in owners.get(stub, []):
            fn = owner_of(starts, at)
            if fn is None:
                continue
            key = f"0x{fn:08X}"
            functions[key] = {"frame": f"0x{fi:08X}", "states": states, "objects": rows}
            if catches:
                functions[key]["try"] = catches
            if len(owners[stub]) > 1:
                functions[key]["shared_with"] = len(owners[stub]) - 1
            stats["functions"] += 1
    return {
        "what": "The PC game's C++ exception frames (portal/tools/eh_frames.py): per function, the objects with "
                "destructors it holds, in the order they come to life (state 0 first), whose destructor cleans each "
                "up, and where the object is (a local at an ebp offset, or a member at +n of an object whose address "
                "is kept at an ebp offset, `this` usually at -0x10), with the function's try blocks and the types "
                "they catch. The ebp offsets are the ones the clean-up code uses, counted from the exception frame (a function "
                "built with /Oy addresses the same places from esp). A match must hold the same objects in the same "
                "order, or its frame comes out different.",
        "stats": dict(stats),
        "functions": dict(sorted(functions.items())),
    }


def lead(entry: dict) -> str:
    """One line for the packet."""
    parts = []
    for o in entry.get("objects", []):
        k = o.get("kind")
        w = o.get("what", "")
        if k == "local":
            parts.append(f"{o['state']}: a local at ebp{o.get('at', '')} destroyed by {w}")
        elif k == "pointer" and "member" in o:
            parts.append(f"{o['state']}: the member at +0x{o['member']:X} of [ebp{o.get('at', '')}] destroyed by {w}")
        elif k == "pointer":
            parts.append(f"{o['state']}: the object whose address is kept at [ebp{o.get('at', '')}] (in a constructor, "
                         f"`this`: a base class already built) destroyed by {w}")
        elif k == "static":
            parts.append(f"{o['state']}: a function-local static object (guard DAT_{o['guard'][2:]}"
                         + (f", bit {o['bit']}" if "bit" in o else "") + ")")
        elif k == "delete":
            parts.append(f"{o['state']}: memory from new at [ebp{o.get('at', '')}] freed by {w} (its constructor threw)")
        else:
            parts.append(f"{o['state']}: other clean-up ({o.get('funclet', '?')})")
    s = (f"its C++ exception frame (reports/eh_frames_pc.json) has {entry['states']} clean-up state(s): a match "
         f"must build the same things, in this order (state 0 first): " + "; ".join(parts[:8]))
    if len(parts) > 8:
        s += f"; and {len(parts) - 8} more"
    for t in entry.get("try", []):
        s += f". A try block (states {t['states'][0]}-{t['states'][1]}) catches " + ", ".join(t["catch"])
    return s + "."


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--show", help="print what one function's frame says")
    args = ap.parse_args(argv)
    if args.show:
        d = json.loads(OUT.read_text(encoding="utf-8"))
        e = d["functions"].get(f"0x{int(args.show, 16):08X}")
        print(lead(e) if e else "no C++ exception frame on record for that function")
        return 0
    d = build()
    OUT.write_text(json.dumps(d, indent=1) + "\n", encoding="utf-8")
    print(f"{OUT.relative_to(ROOT)}: {d['stats']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
