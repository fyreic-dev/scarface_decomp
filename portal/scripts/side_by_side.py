#!/usr/bin/env python3
"""The game's instructions next to a rebuild's, aligned, with the first difference marked.

    python portal/scripts/side_by_side.py work/pc_005C8C00.cpp
    python portal/scripts/side_by_side.py work/pc_005C8C00.cpp --mask-stack       # [esp+N] slots alike
    python portal/scripts/side_by_side.py work/pc_005C8C00.cpp --match "?Get@C@@" --flags "/O2 /Ot /Oy /G7 ..."
    python portal/scripts/side_by_side.py work/pc_005C8C00.cpp --all --bytes      # every row, with its bytes

The work file is compiled and compared exactly as `python portal/agent.py check` does (the same flag sets,
the same --match), then both functions are disassembled and lined up instruction by instruction. The game is
on the left, the rebuild on the right. `>` marks the first row that differs, `*` every other one; long runs
that agree are cut to a few rows of context (--all prints them).

What counts as "the same": jump and call targets never compare (they are layout), absolute addresses are
read as ADDR, and so is a 0 where the rebuild left an address unlinked (`[0]`, and the 32-bit `push 0` or
`mov reg, 0` the compiler writes only for an address, such as the exception handler's in the prologue), so
a row differs only when the instruction does. --mask-stack
also reads every esp/ebp offset (`[esp + 0x1c]`, `sub esp, 0x20`) as N: a frame of another size puts every
later slot off, and this shows what else differs once the frame is set aside. --no-regs reads every register
as R, for a near miss that is only a register choice.

It prints and nothing else: no file is written, and only `agent.py check` gives the verdict.
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
for _p in (ROOT / "portal", ROOT / "portal" / "tools"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

CONTEXT = 2                 # rows of agreement kept around each difference
JCC = {"je", "jne", "jl", "jle", "jg", "jge", "jb", "jbe", "ja", "jae", "js", "jns", "jp", "jnp", "jo", "jno",
       "jecxz", "loop"}
_HEX = re.compile(r"\b0x([0-9a-f]+)\b")
_STACK = re.compile(r"\[(esp|ebp)(?: ([+-]) (0x[0-9a-f]+|\d+))?\]")
_FRAME = re.compile(r"^(esp), (0x[0-9a-f]+|\d+)$")
_REG = re.compile(r"\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp|[sd]il|e?sp)\b")


@dataclass
class Insn:
    off: int                # offset in the function
    raw: bytes              # its bytes
    mn: str                 # mnemonic
    ops: str                # operands as capstone writes them

    def __str__(self):
        return f"{self.mn} {self.ops}".strip()


def disasm(code: bytes) -> list:
    """The instructions of one function, from offset 0. A byte capstone cannot read is a `db` row of its own."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out, off = [], 0
    while off < len(code):
        got = False
        for ins in md.disasm(code[off:], off):
            out.append(Insn(ins.address, bytes(ins.bytes), ins.mnemonic, ins.op_str))
            off = ins.address + ins.size
            got = True
        if not got or off < len(code):
            out.append(Insn(off, code[off:off + 1], "db", "0x%02x" % code[off]))
            off += 1
    return out


def token(i: Insn, mask_stack: bool = False, regs: bool = True) -> str:
    """One instruction as the text the two sides are compared by."""
    mn = i.mn
    if mn in JCC or mn in ("jmp", "call") and not i.ops.startswith(("dword", "e")):
        return mn
    ops = _HEX.sub(lambda m: "ADDR" if int(m.group(1), 16) >= 0x10000 else m.group(0), i.ops)
    ops = re.sub(r"ptr \[0\]", "ptr [ADDR]", ops)        # an absolute address the rebuild has not linked
    if i.raw[:1] == b"\x68" or 0xB8 <= i.raw[0] <= 0xBF and len(i.raw) == 5:
        ops = re.sub(r"(^|, )0$", r"\1ADDR", ops)          # `push imm32` / `mov reg, imm32` of 0: the same
    if mask_stack:
        ops = _STACK.sub(lambda m: "[%s + N]" % m.group(1), ops)
        if mn in ("sub", "add"):
            ops = _FRAME.sub(r"\1, N", ops)
    if not regs:
        ops = _REG.sub("R", ops)
    return f"{mn} {ops}".strip()


@dataclass
class Row:
    mark: str               # " " the same, ">" the first difference, "*" another difference
    game: Insn = None
    mine: Insn = None


def align(game: list, mine: list, mask_stack: bool = False, regs: bool = True) -> list:
    """Every row of the two listings lined up: [Row], the first one that differs marked '>'."""
    a = [token(x, mask_stack, regs) for x in game]
    b = [token(x, mask_stack, regs) for x in mine]
    rows = []
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        for k in range(max(i2 - i1, j2 - j1)):
            g = game[i1 + k] if i1 + k < i2 else None
            m = mine[j1 + k] if j1 + k < j2 else None
            rows.append(Row(" " if tag == "equal" else "*", g, m))
    for r in rows:
        if r.mark == "*":
            r.mark = ">"
            break
    return rows


def first_difference(rows: list):
    """The first row that differs, or None when the two agree everywhere."""
    return next((r for r in rows if r.mark == ">"), None)


def same_share(rows: list) -> float:
    """The share of rows that agree (1.0: the same instructions)."""
    return sum(r.mark == " " for r in rows) / len(rows) if rows else 1.0


def _cell(i: Insn, width: int, show_bytes: bool) -> str:
    if i is None:
        return " " * width
    text = f"{i.off:4X}  " + (f"{i.raw.hex(' '):<21} " if show_bytes else "") + str(i)
    return f"{text:<{width}}"


def render(rows: list, everything: bool = False, context: int = CONTEXT, show_bytes: bool = False) -> list:
    """The rows as printed lines; runs that agree are cut to `context` rows each side of a difference."""
    width = 72 if show_bytes else 48
    keep = set(range(len(rows))) if everything else set()
    if not everything:
        for k, r in enumerate(rows):
            if r.mark != " ":
                keep.update(range(max(0, k - context), min(len(rows), k + context + 1)))
        keep.update(range(min(context, len(rows))))                       # the start of the function
        keep.update(range(max(0, len(rows) - context), len(rows)))        # and its end
    out, skipped = [], 0
    for k, r in enumerate(rows):
        if k not in keep:
            skipped += 1
            continue
        if skipped:
            out.append(f"     ... {skipped} the same")
            skipped = 0
        out.append(f"{r.mark} {_cell(r.game, width, show_bytes)} | {_cell(r.mine, 0, show_bytes).rstrip()}".rstrip())
    if skipped:
        out.append(f"     ... {skipped} the same")
    return out


def mine_bytes(r: dict, target: bytes) -> bytes:
    """The rebuild's bytes, with the addresses the check tied to the game's taken as the game's."""
    mine = bytearray(bytes.fromhex(r.get("compiled_hex") or ""))
    for d in r.get("diff_details") or []:
        if d.get("status") in ("linked", "reloc") and d["idx"] < min(len(mine), len(target)):
            mine[d["idx"]] = target[d["idx"]]
    return bytes(mine)


def first_byte_difference(r: dict):
    """The offset of the first byte the check counts as different, or None."""
    return next((d["idx"] for d in r.get("diff_details") or [] if d.get("status") == "diff"), None)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", help="a work file with '// bin:' and '// va:' lines (agent.py packet writes them)")
    ap.add_argument("--match", default="", help="as for agent.py check: part of the compiled symbol")
    ap.add_argument("--flags", default="", help="as for agent.py check: the function's own flags")
    ap.add_argument("--mask-stack", action="store_true", help="read every esp/ebp offset as N")
    ap.add_argument("--no-regs", action="store_true", help="read every register as R")
    ap.add_argument("--all", action="store_true", help="every row, not only the differences")
    ap.add_argument("--context", type=int, default=CONTEXT, help=f"rows kept around a difference (default {CONTEXT})")
    ap.add_argument("--bytes", action="store_true", help="each instruction's bytes too")
    args = ap.parse_args(argv)

    import agent
    ok, r, t, _text = agent.check(Path(args.file), args.match, args.flags)
    if not r.get("ok"):
        print("DID NOT COMPILE\n" + str(r.get("compiler_error") or r.get("error") or "")[:4000])
        return 1
    target = agent.image(t["bin"]).read(t["fva_int"], int(t["size"]))
    mine = mine_bytes(r, target)
    rows = align(disasm(target), disasm(mine), args.mask_stack, not args.no_regs)
    first = first_byte_difference(r)
    print(f"{r.get('compiled_sym')}: {r['matched_bytes']}/{r['total_bytes']} bytes"
          + ("  MATCH" if ok else "") + f"  (rebuild {len(mine)} bytes, flags {r.get('flags')})")
    print(f"instructions the same: {sum(x.mark == ' ' for x in rows)} of {len(rows)} rows"
          + (", stack offsets masked" if args.mask_stack else "") + (", registers masked" if args.no_regs else "")
          + ("" if first is None else f"; first byte that differs: +0x{first:X}"))
    diff = first_difference(rows)
    if diff:
        g, m = diff.game, diff.mine
        print(f"first difference: game {('+0x%X %s' % (g.off, g)) if g else '(nothing)'}  /  "
              f"rebuild {('+0x%X %s' % (m.off, m)) if m else '(nothing)'}")
    print()
    print("\n".join(render(rows, args.all, args.context, args.bytes)))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
