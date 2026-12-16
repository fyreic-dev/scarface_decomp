#!/usr/bin/env python3
"""
Starter C++ for one function, written from its disassembly.

This is a small "lifter", not a decompiler. It walks the instructions once, keeps track of what
each register holds (this, an argument, a field, a call's result...), and writes the side effects
(stores, calls, returns, branches) as C++. Branches become `if (...) goto L_xx;`, and the simple
shapes are then folded into `if { }`, `if { } else { }` and `do { } while ()`.

What makes it useful for matching:

* Calls and globals use the relocation names the project verifies against: `sub_XXXXXXXX` for a
  function, `DAT_XXXXXXXX` for data, declared `extern "C"`, so a correct guess scores 100% on
  decomp.me and passes the portal's address check. No address is ever written as a number.
* A call made with ECX set up becomes a method call (`m_Field18.sub_X()`, `m_Field54->sub_X()`),
  and `call [vtable+N]` a virtual call, so the generated calling convention matches.
* The output always compiles: anything it does not understand is left as a `// TODO:` comment
  instead of a guess that would not build.

The result is a starting point. Field names and types are placeholders to rename.
"""

from __future__ import annotations

import copy
import re
import struct
from typing import Dict, Iterable, List, Optional, Sequence, Set, Tuple

R32 = ["eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"]
SUBREG: Dict[str, Tuple[str, int, bool]] = {}
for _i, _r in enumerate(R32):
    SUBREG[_r] = (_r, 4, False)
for _i, _r in enumerate(["ax", "cx", "dx", "bx", "sp", "bp", "si", "di"]):
    SUBREG[_r] = (R32[_i], 2, False)
for _i, _r in enumerate(["al", "cl", "dl", "bl"]):
    SUBREG[_r] = (R32[_i], 1, False)
for _i, _r in enumerate(["ah", "ch", "dh", "bh"]):
    SUBREG[_r] = (R32[_i], 1, True)
SIZES = {"byte": 1, "word": 2, "dword": 4, "qword": 8, "tbyte": 10}
JCC = {"je": "==", "jz": "==", "jne": "!=", "jnz": "!=", "jl": "<", "jnge": "<", "jge": ">=", "jnl": ">=",
       "jle": "<=", "jng": "<=", "jg": ">", "jnle": ">", "jb": "u<", "jc": "u<", "jnae": "u<", "jae": "u>=",
       "jnb": "u>=", "jnc": "u>=", "jbe": "u<=", "jna": "u<=", "ja": "u>", "jnbe": "u>", "js": "s", "jns": "ns",
       "jp": "p", "jpe": "p", "jnp": "np", "jpo": "np"}
SETCC = {"set" + k[1:]: v for k, v in JCC.items()}
ARITH = {"add": "+", "sub": "-", "and": "&", "or": "|", "xor": "^", "shl": "<<", "sal": "<<", "shr": ">>",
         "sar": ">>", "imul": "*"}
SSE_MOVE = ("movss", "movaps", "movups")
SSE_ARITH = {"addss": "+", "subss": "-", "mulss": "*", "divss": "/"}
NEG = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
CTYPE = {"int": "int", "uint": "unsigned int", "bool": "bool", "char": "char", "uchar": "unsigned char",
         "short": "short", "ushort": "unsigned short", "float": "float", "double": "double", "void": "void"}


def ctype(t: str) -> str:
    if t.startswith("ptr:"):
        return ctype(t[4:]) + "*"
    if t.startswith("obj:"):
        return t[4:]
    return CTYPE.get(t, t)


def hexnum(v: int) -> str:
    if -0x10000 < v < 0x10000:
        return str(v)
    return f"-0x{-v:X}" if v < 0 else f"0x{v:X}"


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v & 0x80000000 else v


# --------------------------------------------------------------------------- #
# Operands and instructions
# --------------------------------------------------------------------------- #

class Reg:
    def __init__(self, name: str):
        self.name = name
        self.parent, self.size, self.high = SUBREG[name]


class Imm:
    def __init__(self, value: int):
        self.value = value & 0xFFFFFFFF
        self.sym: Optional[str] = None


class Mem:
    def __init__(self, base, index, scale, disp, size, seg):
        self.base, self.index, self.scale, self.disp, self.size, self.seg = base, index, scale, disp, size, seg
        self.sym: Optional[str] = None
        self.sized = size is not None


class FpuReg:
    def __init__(self, i: int):
        self.i = i


class XmmReg:
    """An SSE register (xmm0-xmm7). The game's Xbox code keeps single floats in them."""
    def __init__(self, name: str):
        self.name = name


_MEM_RE = re.compile(r"^(?:(byte|word|dword|qword|tbyte|xmmword) ptr )?(?:(\w\w):)?\[([^\]]*)\]$")


def parse_operand(s: str):
    s = s.strip()
    m = _MEM_RE.match(s)
    if m:
        base = index = None
        scale, disp = 1, 0
        for sign, term in re.findall(r"([+-]?)([^+-]+)", m.group(3).replace(" ", "")):
            if "*" in term:
                r, sc = term.split("*")
                if r in SUBREG:
                    index, scale = SUBREG[r][0], int(sc, 0)
                    continue
            if term in SUBREG:
                if base is None:
                    base = SUBREG[term][0]
                else:
                    index = SUBREG[term][0]
                continue
            try:
                v = int(term, 0)
            except ValueError:
                return None
            disp += -v if sign == "-" else v
        size = SIZES.get(m.group(1)) if m.group(1) else None
        return Mem(base, index, scale, disp, size, m.group(2))
    if s in SUBREG:
        return Reg(s)
    m = re.match(r"^st(?:\((\d)\))?$", s)
    if m:
        return FpuReg(int(m.group(1) or 0))
    if re.match(r"^xmm[0-7]$", s):
        return XmmReg(s)
    try:
        return Imm(int(s, 0))
    except ValueError:
        return None


class Insn:
    def __init__(self, off: int, size: int, text: str):
        self.off, self.size, self.text = off, size, text
        parts = text.split(None, 1)
        self.mn = parts[0] if parts else ""
        rest = parts[1] if len(parts) > 1 else ""
        if self.mn in ("rep", "repe", "repne", "lock") and rest:
            more = rest.split(None, 1)
            self.mn = self.mn + " " + more[0]
            rest = more[1] if len(more) > 1 else ""
        self.ops_text = [o.strip() for o in rest.split(",")] if rest else []
        self.ops = [parse_operand(o) for o in self.ops_text]
        self.ok = all(o is not None for o in self.ops)
        self.branch: Optional[int] = None      # internal target offset (jmp/jcc)
        self.ext: Optional[str] = None         # external call/jmp target symbol
        self.ext_va: Optional[int] = None
        sized = [o.size for o in self.ops if isinstance(o, Reg)]
        for o in self.ops:
            if isinstance(o, Mem) and o.size is None:
                o.size = sized[0] if sized and self.mn not in ("movzx", "movsx", "lea") else 4


def parse_disasm(disasm: Sequence[str]) -> List[Insn]:
    out = []
    for ln in disasm:
        if "|" not in ln:
            continue
        left, right = ln.split("|", 1)
        m = re.match(r"\s*\+([0-9A-Fa-f]+):\s*((?:[0-9A-Fa-f]{2}\s?)+)", left)
        if not m:
            continue
        out.append(Insn(int(m.group(1), 16), len(m.group(2).split()), right.strip()))
    return out


def attach_relocs(insns: List[Insn], target: bytes, va: Optional[int], relocs) -> None:
    """Give operands the names of the relocations that cover them (sub_/DAT_ symbols)."""
    by_off: Dict[int, str] = {}
    kinds: Dict[int, int] = {}
    for r in relocs or []:
        off, sym, kind = (r.offset, r.symbol, r.kind) if hasattr(r, "offset") else (r[0], r[1], r[2])
        by_off[off] = sym
        kinds[off] = kind
    n = len(target)
    for ins in insns:
        fields = [o for o in by_off if ins.off <= o < ins.off + ins.size]
        is_branch = ins.mn == "call" or ins.mn.startswith("j")
        if is_branch and len(ins.ops) == 1 and isinstance(ins.ops[0], Imm):
            dest = ins.ops[0].value
            rel_target = (ins.off + ins.size + s32(struct.unpack_from("<i", target, ins.off + ins.size - 4)[0])) \
                if ins.size >= 5 and ins.off + ins.size <= n else dest
            if 0 <= dest < n and ins.mn != "call":
                ins.branch = dest
            else:
                sym = next((by_off[f] for f in fields if kinds.get(f) == 0x14), None)
                if sym and sym.startswith("_"):
                    ins.ext = sym[1:]
                elif va is not None:
                    ins.ext_va = (va + (dest if dest < (1 << 31) else dest - (1 << 32))) & 0xFFFFFFFF
                    ins.ext = f"sub_{ins.ext_va:08X}"
                else:
                    ins.ext = f"sub_{rel_target & 0xFFFFFFFF:08X}"
            continue
        for f in fields:
            sym = by_off[f]
            if not sym.startswith("_"):
                continue          # a place inside this function (jump table) or the function itself
            if f + 4 > n:
                continue
            val = struct.unpack_from("<I", target, f)[0]
            for o in ins.ops:
                if isinstance(o, Mem) and o.sym is None and (o.disp & 0xFFFFFFFF) == val:
                    o.sym = sym[1:]
                    break
                if isinstance(o, Imm) and o.sym is None and o.value == val:
                    o.sym = sym[1:]
                    break


# --------------------------------------------------------------------------- #
# Expressions
# --------------------------------------------------------------------------- #

class E:
    atomic = True
    impure = False

    def t(self, cx) -> str:
        return "int"

    def r(self, cx) -> str:
        raise NotImplementedError

    def kids(self) -> Iterable["E"]:
        return ()


def par(cx, e: E) -> str:
    s = e.r(cx)
    return s if e.atomic else f"({s})"


def conv(cx, e: E, want: Optional[str]) -> str:
    t = e.t(cx)
    if isinstance(e, Cmp) and want not in (None, "void", "bool") and e.op == "!=" and not e.explicit \
            and isinstance(e.b, Num) and e.b.v == 0 and (e.a.t(cx).startswith("ptr:") or e.a.t(cx) in ("float", "double")):
        # The shorthand "if (p)" is not a boolean value in arithmetic or an assignment.
        return f"({par(cx, e.a)} != 0)"
    if want is None or want == t or want == "void":
        return e.r(cx)
    if (want.startswith("ptr:") and t in ("float", "double")) or \
            (t.startswith("ptr:") and want in ("float", "double")):
        # A reused 32-bit slot. C++ has no direct float/pointer conversion.
        return f"({ctype(want)})(int){par(cx, e)}"
    if want.startswith("ptr:"):
        if isinstance(e, Num) and e.v == 0:
            return "0"
        if t.startswith("ptr:") and want == "ptr:void":
            return e.r(cx)
        return f"({ctype(want)}){par(cx, e)}"
    if t.startswith("ptr:"):
        return e.r(cx) if want == "bool" else f"({ctype(want)}){par(cx, e)}"
    if t in ("float", "double") and want not in ("float", "double"):
        return f"({ctype(want)}){par(cx, e)}"
    return e.r(cx)


class Num(E):
    def __init__(self, v: int):
        self.v = v

    def r(self, cx):
        return hexnum(self.v)


class FNum(E):
    def __init__(self, v: float):
        self.v = v

    def t(self, cx):
        return "float"

    def r(self, cx):
        return f"{self.v:.1f}f"


class Unknown(E):
    """A register whose value the lifter could not follow; it renders as 0 and is flagged."""
    def __init__(self, what: str):
        self.what = what

    def r(self, cx):
        cx.note(f"{self.what} is not known here (left as 0)")
        return "0"


class This(E):
    def t(self, cx):
        return "ptr:" + cx.cls_ref

    def r(self, cx):
        return "this"


class Arg(E):
    def __init__(self, i: int):
        self.i = i

    def t(self, cx):
        t = cx.arg_types.get(self.i, "int")
        return "int" if t.startswith("obj:") else t      # a class passed by value: read as its first member

    def r(self, cx):
        if cx.arg_types.get(self.i, "").startswith("obj:"):
            return f"a{self.i}.m_Field00"
        return f"a{self.i}"


class Local(E):
    def __init__(self, name: str):
        self.name = name

    def t(self, cx):
        return cx.locals.get(self.name, "int")

    def r(self, cx):
        if self.name in getattr(cx, "local_direct", ()) and eh_object(cx, self.name):
            return self.name + ".m_Field00"
        return getattr(cx, "local_alias", {}).get(self.name, self.name)


class Var(E):
    def __init__(self, name: str, typ: str = "int"):
        self.name, self.typ = name, typ

    def t(self, cx):
        return self.typ

    def r(self, cx):
        return self.name


class Temp(E):
    def __init__(self, d: "SDef"):
        self.d = d

    @property
    def impure(self):
        return self.d.inline and self.d.value.impure

    def t(self, cx):
        return self.d.value.t(cx)

    def r(self, cx):
        return self.d.value.r(cx) if self.d.inline else self.d.name

    @property
    def atomic(self):
        return not self.d.inline or self.d.value.atomic

    def kids(self):
        return (self.d.value,) if self.d.inline else ()


class Field(E):
    impure = True

    def __init__(self, off: int, size: int, kind: str):
        self.off, self.size, self.kind = off, size, kind

    def t(self, cx):
        f = cx.field_ok(self.off, self.size, self.kind)
        return f if f else self.kind

    def r(self, cx):
        if cx.field_ok(self.off, self.size, self.kind):
            return f"m_Field{self.off:02X}"
        if not self.off:
            return f"*({ctype(self.kind)}*)this"
        sign = "-" if self.off < 0 else "+"
        return f"*({ctype(self.kind)}*)((char*)this {sign} 0x{abs(self.off):X})"

    @property
    def atomic(self):
        return True


class BitField(E):
    """One bit of a byte member, read as `(m_Field >> bit) & 1`: a one-bit bitfield member. It is
    written as one only when the byte is not also used whole (cx.whole_bytes), since the same
    byte can't be declared both ways."""
    def __init__(self, whole: E, off: int, bit: int):
        self.whole, self.off, self.bit = whole, off, bit

    def named(self, cx) -> bool:
        return self.off not in cx.whole_bytes and bool(cx.field_ok(self.off, 1))

    def t(self, cx):
        return "bool" if self.off not in cx.whole_bytes else "int"

    def r(self, cx):
        if self.named(cx):
            return f"m_Field{self.off:02X}_bit{self.bit}"
        return self.whole.r(cx)

    @property
    def atomic(self):
        return True

    def kids(self):
        return ()


class FieldAddr(E):
    def __init__(self, off: int):
        self.off = off

    def t(self, cx):
        f = cx.field_ok(self.off, None)
        return ("ptr:" + f[4:] if f.startswith("obj:") else "ptr:" + f) if f else "ptr:char"

    def r(self, cx):
        if cx.field_ok(self.off, None):
            return f"&m_Field{self.off:02X}"
        return f"((char*)this {'-' if self.off < 0 else '+'} 0x{abs(self.off):X})"

    @property
    def atomic(self):
        return False


class Glob(E):
    impure = True

    def __init__(self, sym: str, size: int, kind: str):
        self.sym, self.size, self.kind = sym, size, kind

    def _same(self, g) -> bool:
        return g["size"] == self.size and (g["type"] in ("float", "double")) == (self.kind in ("float", "double"))

    def t(self, cx):
        g = cx.globals[self.sym]
        return g["type"] if g["form"] == "scalar" and self._same(g) else self.kind

    def r(self, cx):
        g = cx.globals[self.sym]
        if g["form"] == "scalar" and self._same(g):
            return self.sym
        if g["form"] == "array" and self._same(g):
            return f"{self.sym}[0]"
        return f"*({ctype(self.kind)}*)&{self.sym}"


class GlobElem(E):
    impure = True

    def __init__(self, sym: str, idx: E, size: int, kind: str):
        self.sym, self.idx, self.size, self.kind = sym, idx, size, kind

    def t(self, cx):
        g = cx.globals[self.sym]
        return g["type"] if g["size"] == self.size else self.kind

    def r(self, cx):
        g = cx.globals[self.sym]
        if g["form"] == "array" and g["size"] == self.size:
            return f"{self.sym}[{conv(cx, self.idx, 'int')}]"
        return f"(({ctype(self.kind)}*)&{self.sym})[{conv(cx, self.idx, 'int')}]"

    def kids(self):
        return (self.idx,)


class GlobAddr(E):
    def __init__(self, sym: str):
        self.sym = sym

    def t(self, cx):
        g = cx.globals[self.sym]
        return "ptr:" + (g["type"] if g["form"] != "object" else "Object")

    def r(self, cx):
        g = cx.globals[self.sym]
        return self.sym if g["form"] in ("array", "address") else f"&{self.sym}"



class Deref(E):
    impure = True

    def __init__(self, addr: E, size: int, kind: str):
        self.addr, self.size, self.kind = addr, size, kind

    def t(self, cx):
        return self.kind

    def r(self, cx):
        at = self.addr.t(cx)
        if at == "ptr:" + self.kind:
            return f"*{par(cx, self.addr)}"
        if at in ("float", "double"):
            return f"*({ctype(self.kind)}*)(int){par(cx, self.addr)}"
        return f"*({ctype(self.kind)}*){par(cx, self.addr)}"

    def kids(self):
        return (self.addr,)


class AddrOf(E):
    def __init__(self, e: E):
        self.e = e

    def t(self, cx):
        return "ptr:" + self.e.t(cx)

    def r(self, cx):
        if isinstance(self.e, Arg) and cx.arg_types.get(self.e.i, "").startswith("obj:"):
            return f"&a{self.e.i}"
        if isinstance(self.e, Local) and eh_object(cx, self.e.name):
            return f"&{self.e.name}"
        return f"&{self.e.r(cx)}"

    def kids(self):
        return (self.e,)

    atomic = False


class Bin(E):
    atomic = False

    def __init__(self, op: str, a: E, b: E):
        self.op, self.a, self.b = op, a, b

    @property
    def impure(self):
        return self.a.impure or self.b.impure

    def t(self, cx):
        if self.op in ("&", "|", "^", "<<", ">>", "%"):
            return "int"
        ta, tb = self.a.t(cx), self.b.t(cx)
        return "float" if "float" in (ta, tb) or "double" in (ta, tb) else "int"

    def r(self, cx):
        want = None if self.t(cx) == "float" else "int"
        return f"{self._side(cx, self.a, want)} {self.op} {self._side(cx, self.b, want)}"

    def _side(self, cx, e, want):
        s = conv(cx, e, want)
        if isinstance(e, Bin) and e.op == self.op and self.op in ("+", "*", "&", "|", "^") and e is self.a:
            return s
        return s if e.atomic else f"({s})"

    def kids(self):
        return (self.a, self.b)


class Un(E):
    atomic = False

    def __init__(self, op: str, a: E):
        self.op, self.a = op, a

    @property
    def impure(self):
        return self.a.impure

    def t(self, cx):
        return self.a.t(cx) if self.a.t(cx) in ("float", "double") else "int"

    def r(self, cx):
        return f"{self.op}{par(cx, self.a)}"

    def kids(self):
        return (self.a,)


class BoolMask(E):
    """0 or -1 from a comparison: what `neg x; sbb eax, eax` leaves. The next instruction usually
    turns it into the comparison itself (neg) or its opposite (inc)."""
    atomic = False

    def __init__(self, c: "Cmp"):
        self.c = c

    @property
    def impure(self):
        return self.c.impure

    def r(self, cx):
        return f"-(int)({self.c.r(cx)})"

    def kids(self):
        return (self.c,)


class Cast(E):
    atomic = False

    def __init__(self, typ: str, a: E):
        self.typ, self.a = typ, a

    @property
    def impure(self):
        return self.a.impure

    def t(self, cx):
        return self.typ

    def r(self, cx):
        if self.typ == "bool" and isinstance(self.a, Var) and self.a.typ == "bool":
            return self.a.r(cx)                      # a bool result register read as a byte: the bool itself
        return f"({ctype(self.typ)}){par(cx, self.a)}"

    def kids(self):
        return (self.a,)


class Cmp(E):
    atomic = False

    def __init__(self, op: str, a: E, b: E, unsigned: bool = False):
        self.op, self.a, self.b, self.unsigned = op, a, b, unsigned
        self.explicit = False                # write `x != 0` out: the code turned x into 0 or 1 itself
        # An x87 compare. MSVC tests `a > b` with `test ah, 41h; je/jne` and `a <= b` with jp/jnp, so the two are
        # not each other's opposite in the bytes: the opposite of `a > b` is written `!(a > b)` (fnot).
        self.fpu = False
        self.fnot = False

    @property
    def impure(self):
        return self.a.impure or self.b.impure

    def t(self, cx):
        return "bool"

    def neg(self) -> "Cmp":
        if self.fpu:
            c = Cmp(self.op, self.a, self.b, self.unsigned)
            c.fpu, c.fnot = True, not self.fnot
            return c
        return Cmp(NEG[self.op], self.a, self.b, self.unsigned)

    def r(self, cx):
        if self.fnot:
            c = Cmp(self.op, self.a, self.b, self.unsigned)
            return f"!({c.r(cx)})"
        zero = isinstance(self.b, Num) and self.b.v == 0
        if zero and self.op in ("!=", "==") and not self.unsigned and not (self.explicit and self.op == "!="):
            return self.a.r(cx) if self.op == "!=" else f"!{par(cx, self.a)}"
        if self.unsigned:
            return f"(unsigned int){par(cx, self.a)} {self.op} (unsigned int){par(cx, self.b)}"
        sides = []
        for e in (self.a, self.b):
            s = conv(cx, e, "int") if e.t(cx).startswith("ptr:") else e.r(cx)
            sides.append(s if e.atomic or isinstance(e, Num) else f"({s})")
        return f"{sides[0]} {self.op} {sides[1]}"

    def kids(self):
        return (self.a, self.b)


class Cond(E):
    """`c ? a : b`: written by fold_zeroarm for the zero arm laid out first (issue #435 3.7)."""

    atomic = False

    def __init__(self, c: E, a: E, b: E):
        self.c, self.a, self.b = c, a, b

    @property
    def impure(self):
        return self.c.impure or self.a.impure or self.b.impure

    def t(self, cx):
        return self.a.t(cx)

    def r(self, cx):
        return f"{self.c.r(cx)} ? {par(cx, self.a)} : {par(cx, self.b)}"

    def kids(self):
        return (self.c, self.a, self.b)


class Callee:
    def __init__(self, name: str, kind: str, owner: Optional[str] = None, slot: Optional[int] = None):
        self.name, self.kind, self.owner, self.slot = name, kind, owner, slot
        self.conv = "cdecl"
        self.arg_types: Optional[List[str]] = None
        self.variadic = False
        self.ret_hint = "int"
        self.used = False

    def note_args(self, types: List[str]) -> None:
        if self.arg_types is None:
            self.arg_types = list(types)
            self.overloads = [list(types)]
        elif len(self.arg_types) != len(types):
            if self.kind == "func":
                self.variadic = True
                self.conv = "cdecl"
            elif all(len(o) != len(types) for o in self.overloads):
                self.overloads.append(list(types))   # same address, another C++ overload

    @property
    def ret(self) -> str:
        return self.ret_hint if self.used else "void"

    def params(self, ts: Optional[List[str]] = None) -> str:
        if ts is None and self.variadic and self.conv == "cdecl" and self.kind == "func":
            return "..."
        ts = self.arg_types or [] if ts is None else ts
        return ", ".join(ctype(t) for t in ts) if ts else ("void" if self.kind == "func" else "")

    def decls(self, virtual: bool = False) -> List[str]:
        kw = "virtual " if virtual else ""
        cc = "__stdcall " if virtual and getattr(self, "com", False) else ""
        return [f"    {kw}{ctype(self.ret)} {cc}{self.name}({self.params(o)});"
                for o in (getattr(self, "overloads", None) or [self.arg_types or []])][:1 if virtual else None]


def _same(cx, a: "E", b: "E") -> bool:
    """The same value: the same object, or written the same way."""
    if a is b:
        return True
    if type(a) is not type(b):
        return False
    try:
        return a.r(cx) == b.r(cx)
    except Exception:
        return False


class Call(E):
    impure = True
    atomic = True

    def __init__(self, callee: Callee, obj: Optional[E], args: List[E], fptr: Optional[E] = None):
        self.callee, self.obj, self.args, self.fptr = callee, obj, args, fptr

    def t(self, cx):
        return self.callee.ret

    def _args(self, cx):
        ts = self.callee.arg_types or []
        for o in getattr(self.callee, "overloads", None) or []:
            if len(o) == len(self.args):
                ts = o
        out = []
        for i, a in enumerate(self.args):
            if i < len(ts) and not self.callee.variadic:
                want = ts[i]
            else:
                want = "double" if a.t(cx) in ("float", "double") else "int"
            out.append(conv(cx, a, want))
        return ", ".join(out)

    def r(self, cx):
        c = self.callee
        args = self._args(cx)
        if c.kind == "fptr":
            conv_kw = "__stdcall" if c.conv == "stdcall" else "__cdecl"
            ft = f"{ctype(c.ret)} ({conv_kw}*)({c.params() or 'void'})"
            return f"(({ft}){conv(cx, self.fptr, 'int')})({args})"
        if c.kind == "func":
            clash = any(c.name in st["methods"] for st in cx.structs.values())
            return f"{'::' if clash else ''}{c.name}({args})"
        return f"{cx.obj_access(self.obj, c.owner)}{c.name}({args})"

    def kids(self):
        out = list(self.args)
        if self.obj is not None:
            out.append(self.obj)
        if self.fptr is not None:
            out.append(self.fptr)
        return out


class NewExpr(Call):
    """`new Class_<constructor>(args)`: an allocation, a null test and a constructor call in the code."""
    def __init__(self, cls: str, ctor: Call, extra: List[E], size_expr: Optional[E] = None):
        Call.__init__(self, ctor.callee, None, ctor.args)
        self.cls, self.extra = cls, extra
        # the lifted allocation's size expression, when it was not a literal: threaded through so the
        # fold can prove it constant (see _eh_const_size); the compiler computes sizeof(T) itself, so
        # the expression is not rendered and not counted as a use
        self.size_expr = size_expr

    def t(self, cx):
        return "ptr:" + self.cls

    def r(self, cx):
        place = f"({', '.join(conv(cx, a, 'int') for a in self.extra)}) " if self.extra else ""
        return f"new {place}{self.cls}({self._args(cx)})"

    def kids(self):
        return list(self.args) + list(self.extra)

    atomic = False


class DynCast(E):
    """`dynamic_cast<Target*>(src)`: the compiler's call to ___RTDynamicCast (0x007027CC) with the
    cast's own pushes, which only comes out in the game's order when the source object is a named
    local of its own statement before the cast (issue #435 section 3.4)."""
    impure = True
    atomic = True

    def __init__(self, src: E, source: str, target: str):
        self.src, self.source, self.target = src, source, target

    def t(self, cx):
        return "ptr:" + self.target

    def r(self, cx):
        return f"dynamic_cast<{self.target}*>({conv(cx, self.src, 'ptr:' + self.source)})"

    def kids(self):
        return (self.src,)


def _rtti_class(game: str, desc_va: Optional[int]) -> Optional[str]:
    """The qualified class name (`audio::SeqEvent`) a type descriptor at desc_va names, read from
    the descriptor's decorated name at desc_va+8 in the game file (`.?AVSeqEvent@audio@@`, or
    `.?AU` for a struct): the scopes after the first `@` are the namespaces, last one outermost.
    None when the name cannot be read or is a template (its mangling this cannot write safely)."""
    if game != "pc" or desc_va is None:
        return None
    raw = game_bytes(game, desc_va + 8, 256)
    if not raw:
        return None
    text = raw.split(b"\x00")[0].decode("ascii", "replace")
    if not (text.startswith(".?AV") or text.startswith(".?AU")) or not text.endswith("@@"):
        return None
    body = text[4:-2]
    if "$" in body or "<" in body:
        return None
    parts = body.split("@")
    if not parts or not all(_ID.match(p) for p in parts):
        return None
    if any(p in ("class", "struct", "union", "enum", "int", "void", "char", "bool", "float",
                 "double", "long", "short", "unsigned", "signed", "const") for p in parts):
        return None
    return "::".join(reversed(parts))


def _descriptor_va(e: E) -> Optional[int]:
    """The address a pushed type-descriptor argument names (DAT_XXXXXXXX, or the bare immediate),
    unwrapping a cast or a temporary that holds it."""
    while isinstance(e, Cast):
        e = e.a
    if isinstance(e, Temp) and not e.d.inline:
        return _descriptor_va(e.d.value)
    sym = getattr(e, "sym", None)
    if isinstance(sym, str):
        m = re.fullmatch(r"DAT_([0-9A-Fa-f]{8})", sym)
        if m:
            return int(m.group(1), 16)
    if isinstance(e, Num):
        return e.v & 0xFFFFFFFF
    return None


# --------------------------------------------------------------------------- #
# Statements
# --------------------------------------------------------------------------- #

class S:
    def exprs(self) -> List[E]:
        return []


class SDef(S):
    def __init__(self, name: str, value: E):
        self.name, self.value = name, value
        self.uses = 0
        self.inline = False

    def exprs(self):
        return [self.value]


class SAssign(S):
    def __init__(self, lhs: E, rhs: E, op: str = "="):
        self.lhs, self.rhs, self.op = lhs, rhs, op

    def exprs(self):
        return [self.lhs, self.rhs]


class SIf(S):
    def __init__(self, cond: E, label: str):
        self.cond, self.label = cond, label

    def exprs(self):
        return [self.cond]


class SGoto(S):
    def __init__(self, label: str):
        self.label = label


class SSwitch(S):
    """switch (expr) { case k: goto L; ... default: goto D; } from a jump table."""
    def __init__(self, expr: E, cases: List[Tuple[int, str]], default: Optional[str]):
        self.expr, self.cases, self.default = expr, cases, default

    def exprs(self):
        return [self.expr]


class SCase(S):
    """`case v:` lines (values) or `default:` (values is None) inside a switch block."""
    def __init__(self, values: Optional[List[int]]):
        self.values = values


class SLabel(S):
    def __init__(self, name: str):
        self.name = name


class SRet(S):
    def __init__(self, val: Optional[E], fval: Optional[E]):
        self.val, self.fval = val, fval

    def exprs(self):
        return [e for e in (self.val, self.fval) if e is not None]


class SComment(S):
    def __init__(self, text: str):
        self.text = text


class SFill(S):
    """`rep stosd` / `rep movsd` with a constant count: `memset(dst, byte, n)` or `memcpy(dst, src, n)`, which
    is what the compiler expands to these (docs/COMPILER_NOTES.md, "Block copies and fills")."""
    def __init__(self, dst: E, src: E, n: int, fill: bool):
        self.dst, self.src, self.n, self.fill = dst, src, n, fill

    def exprs(self):
        return [self.dst, self.src]


class SCtor(S):
    """A local object with a destructor comes to life here: `ScopedHeap local_10(6);`."""
    def __init__(self, obj: dict, name: str, args: List[E]):
        self.obj, self.name, self.args = obj, name, args

    def exprs(self):
        return list(self.args)


class SInit(S):
    """In a constructor: the base class (off None) or the member object at +off is constructed here, with
    these arguments. It becomes an entry of the constructor's initializer list."""
    def __init__(self, off: Optional[int], args: List[E]):
        self.off, self.args = off, args

    def exprs(self):
        return list(self.args)


class SScopeEnd(S):
    """The destructor call of a local object: where its scope ends in the source."""
    def __init__(self, obj: dict, name: str):
        self.obj, self.name = obj, name


class SBlock(S):
    def __init__(self, kind: str, cond: E, body: List[S], other: Optional[List[S]] = None):
        self.kind, self.cond, self.body, self.other = kind, cond, body, other or []

    def exprs(self):
        return [self.cond]


class SFor(SBlock):
    """`for (counter = 0; cond; counter++) { body }`, folded from the goto loop by fold_loopcounter:
    the game's `mov reg, 0` between the count's `sub`/`sar` and the guarding `je` is this loop's own
    init, hoisted above the guard where the flags are live (docs/COMPILER_NOTES.md, 0x004B9390)."""

    def __init__(self, counter: str, cond: E, body: List[S]):
        super().__init__("for", cond, body)
        self.counter = counter


def walk(e: E):
    yield e
    for k in e.kids():
        yield from walk(k)


def neg(c: E) -> E:
    if isinstance(c, Cmp):
        return c.neg()
    return Cmp("==", c, Num(0))


# --------------------------------------------------------------------------- #
# Names: class, namespaces, templates
# --------------------------------------------------------------------------- #

def split_scopes(q: str) -> List[str]:
    parts, depth, cur, i = [], 0, "", 0
    while i < len(q):
        ch = q[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        if depth == 0 and q.startswith("::", i):
            parts.append(cur)
            cur, i = "", i + 2
            continue
        cur += ch
        i += 1
    parts.append(cur)
    return [p.strip() for p in parts if p.strip()]


_ID = re.compile(r"^[A-Za-z_]\w*$")


def plan_names(symbol: str) -> dict:
    """{ns: [..], cls: str|None, meth: str, template: None|(name, [args])} with C++-safe names."""
    scopes = split_scopes(symbol or "")
    if not scopes:
        return {"ns": [], "cls": None, "meth": "fn", "template": None}
    meth = re.sub(r"\W", "_", scopes[-1])
    if not re.match(r"^[A-Za-z_~]", meth):
        meth = "fn_" + meth
    if len(scopes) == 1:
        return {"ns": [], "cls": None, "meth": meth, "template": None}
    cls, ns = scopes[-2], scopes[:-2]
    tmpl = None
    m = re.fullmatch(r"(\w+)<(.*)>", cls)
    if m and all(_ID.match(n) for n in ns):
        args = [a.strip() for a in _split_args(m.group(2))]
        if args and all(re.fullmatch(r"-?\d+", a) or all(_ID.match(p) for p in split_scopes(a)) for a in args):
            tmpl = (m.group(1), args)
    if tmpl is None:
        ns = [re.sub(r"\W", "_", n) for n in ns]
        cls = re.sub(r"\W", "_", cls)
        if not re.match(r"^[A-Za-z_]", cls):
            cls = "C_" + cls
    return {"ns": ns, "cls": cls if tmpl is None else tmpl[0], "meth": meth, "template": tmpl}


def _split_args(s: str) -> List[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
            continue
        cur += ch
    out.append(cur)
    return out


# --------------------------------------------------------------------------- #
# Register use (for liveness)
# --------------------------------------------------------------------------- #

def _regs_in(op) -> Set[str]:
    if isinstance(op, Reg):
        return {op.parent}
    if isinstance(op, Mem):
        return {r for r in (op.base, op.index) if r}
    return set()


def reads_writes(ins: Insn, has_value: bool) -> Tuple[Set[str], Set[str]]:
    if getattr(ins, "save", False) or getattr(ins, "eh", None):
        return set(), set()                  # prologue push / epilogue pop of a callee-saved register; the EH frame
    mn, ops = ins.mn, ins.ops
    rd: Set[str] = set()
    wr: Set[str] = set()
    for o in ops:
        if isinstance(o, Mem):
            rd |= _regs_in(o)
    dst = ops[0] if ops else None
    if mn in ("mov", "movzx", "movsx", "lea") or mn in SETCC:
        if isinstance(dst, Reg):
            wr.add(dst.parent)
        for o in ops[1:]:
            if isinstance(o, Reg):
                rd.add(o.parent)
    elif mn in ("xor", "sub") and len(ops) == 2 and isinstance(ops[0], Reg) and isinstance(ops[1], Reg) \
            and ops[0].parent == ops[1].parent:
        wr.add(ops[0].parent)
    elif mn in ("cmp", "test"):
        for o in ops:
            rd |= _regs_in(o)
    elif mn == "push":
        rd |= _regs_in(dst)
    elif mn == "pop":
        if isinstance(dst, Reg):
            wr.add(dst.parent)
    elif mn == "call":
        rd |= _regs_in(dst)
        wr |= {"eax", "ecx", "edx"}
    elif mn in ("ret", "retn"):
        if has_value:
            rd.add("eax")
    elif mn == "jmp":
        if ins.branch is None:
            rd |= {"ecx", "eax"} | _regs_in(dst)
    elif mn.startswith("j"):
        pass
    elif mn == "cdq":
        rd.add("eax")
        wr.add("edx")
    elif mn in ("div", "idiv", "mul") or (mn == "imul" and len(ops) == 1):
        rd |= {"eax", "edx"} | _regs_in(dst)
        wr |= {"eax", "edx"}
    elif mn == "fnstsw":
        wr.add("eax")
    elif mn.startswith("rep") or mn in ("movsd", "movsb", "stosd", "stosb"):
        rd |= {"ecx", "esi", "edi", "eax"}
        wr |= {"ecx", "esi", "edi"}
    elif mn.startswith("f"):
        pass
    else:
        for o in ops:
            if isinstance(o, Reg):
                rd.add(o.parent)
        if isinstance(dst, Reg):
            wr.add(dst.parent)
    rd.discard("esp")
    wr.discard("esp")
    return rd, wr


# --------------------------------------------------------------------------- #
# C++ exception frames (the PC build)
# --------------------------------------------------------------------------- #

_REPORTS: Dict[str, dict] = {}


def _report(name: str) -> dict:
    """A file of reports/, read once; {} when it is not there."""
    if name not in _REPORTS:
        try:
            import json
            from pathlib import Path
            f = Path(__file__).resolve().parents[2] / "reports" / name
            _REPORTS[name] = json.loads(f.read_text(encoding="utf-8")) if f.exists() else {}
        except Exception:
            _REPORTS[name] = {}
    return _REPORTS[name]


def eh_frame_for(game: str, va: Optional[int]) -> Optional[dict]:
    """The function's record in reports/eh_frames_pc.json: the objects with destructors it holds."""
    if game != "pc" or va is None:
        return None
    return (_report("eh_frames_pc.json").get("functions") or {}).get(f"0x{va:08X}")


def name_at(game: str, va: Optional[int]) -> str:
    """The name reports/names.json gives the function at va, or ""."""
    if not game or va is None:
        return ""
    e = (_report("names.json").get("names") or {}).get(f"{game}:0x{va:08X}")
    return e.get("name", "") if isinstance(e, dict) else ""


_CLASS_MAP_PC: Optional[Dict[int, Tuple[str, str]]] = None
_CLASS_MAP_TRUSTED = {"constructor", "destructor", "vtable store"}


def _class_map_pc() -> Dict[int, Tuple[str, str]]:
    """{va: (class, how)} from reports/class_map_pc.json (issue #435 section 3.3), read once."""
    global _CLASS_MAP_PC
    if _CLASS_MAP_PC is None:
        _CLASS_MAP_PC = {}
        for r in (_report("class_map_pc.json").get("functions") or []):
            try:
                _CLASS_MAP_PC[int(r[0], 16)] = (r[1], r[2])
            except (TypeError, ValueError, IndexError):
                continue
    return _CLASS_MAP_PC


def _apply_class_map(symbol: str, game: str, va: Optional[int],
                     table: Optional[Dict[int, Tuple[str, str]]] = None) -> str:
    """`symbol` with the class from reports/class_map_pc.json substituted, when the queue symbol
    carries no real class (a bare `sub_XXXXXXXX`, or the `Class_XXXXXXXX` the queue invents) and
    the map's evidence is direct: a constructor, a destructor, or a vtable store. Weaker rows
    (`callers`, `virtual`) and symbols that already name a class are left alone. The real name is
    what lets the checker tie the function's vtable store to the game's (msvc_verify compares the
    compiled `??_7<Class>@@6B@` symbol against the game's RTTI name); `Class_<address>` never ties.
    A mapped template class the renderer cannot write safely also leaves the symbol unchanged."""
    if game != "pc" or va is None:
        return symbol
    scopes = split_scopes(symbol or "")
    if len(scopes) >= 2:
        cls = scopes[-2]
        if not (re.fullmatch(r"Class_[0-9A-Fa-f]{8}", cls or "") or cls == f"sub_{va:08X}"):
            return symbol
        meth = scopes[-1]
    elif len(scopes) == 1:
        meth = scopes[0]
    else:
        return symbol
    hit = (_class_map_pc() if table is None else table).get(va)
    if not hit:
        return symbol
    mapped, how = hit
    if how not in _CLASS_MAP_TRUSTED or not mapped:
        return symbol
    candidate = f"{mapped}::{meth}"
    plan = plan_names(candidate)
    if not plan["cls"] or ("<" in mapped and plan["template"] is None):
        return symbol
    return candidate


def eh_class(game: str, ctor: Optional[int], dtor: int, real: bool = False) -> Tuple[List[str], str, bool, str]:
    """(namespaces, class, named, known as) for a class known by its destructor's address. It is written
    Class_<destructor's address>: the one name from which the checker can read where the destructor is (a
    destructor cannot carry a sub_ name, and names.json's `X::~X` names the deleting destructor, not this
    one). Its constructor is written as an inline one that calls sub_<address>, which compiles to the same
    call and is checked like any other. `known as` is the class's name in names.json, for a comment."""
    m = re.fullmatch(r"((?:\w+::)*)(\w+)::~(\w+)", name_at(game, dtor))
    aka = (m.group(1) + m.group(2)) if m and m.group(2) == m.group(3) else ""
    if real and ctor is not None:
        # the other reading: the constructor is called as a real function, so the class is named for both
        return [], f"Class_{ctor:08X}_and_{dtor:08X}", True, aka
    return [], f"Class_{dtor:08X}", False, aka


def mark_ftol(insns: List[Insn]) -> int:
    """Marks (x.skip) the control-word dance `/G7` writes round an inline float-to-int conversion:
        fnstcw [a]; movzx r, word ptr [a]; or rh, 0xC; mov [b], r; fldcw [b]; fistp [c]; .. fldcw [a]
    leaving the `fistp` (a store of `(int)x`) and what reads its slot afterwards. Read that way the
    conversion becomes a named local, which is the spelling that gives the inline form rather than a
    call to `_ftol2` (docs/COMPILER_NOTES.md, "Float to int"). Returns how many dances were marked."""
    done = 0
    for i, x in enumerate(insns):
        if x.mn != "fnstcw":
            continue
        part: List[Insn] = [x]
        reg = None
        loads = fistp = 0
        for y in insns[i + 1:i + 16]:
            if y.mn == "movzx" and reg is None and len(y.ops) == 2 and isinstance(y.ops[0], Reg) \
                    and isinstance(y.ops[1], Mem) and y.ops[1].size == 2:
                reg = y.ops[0].parent
                part.append(y)
            elif y.mn == "or" and reg and len(y.ops) == 2 and isinstance(y.ops[0], Reg) \
                    and y.ops[0].parent == reg and y.ops[0].high and isinstance(y.ops[1], Imm) and y.ops[1].value == 0xC:
                part.append(y)
            elif y.mn == "mov" and reg and len(y.ops) == 2 and isinstance(y.ops[0], Mem) and isinstance(y.ops[1], Reg) \
                    and y.ops[1].name == reg and len(part) == 3:
                part.append(y)
            elif y.mn == "fldcw":
                part.append(y)
                loads += 1
                if loads == 2:
                    break
            elif y.mn in ("fistp", "fist") and loads == 1:
                fistp += 1
            elif y.mn in ("call", "ret", "jmp") or y.mn in JCC or y.mn == "fnstcw":
                break
        if len(part) == 6 and loads == 2 and fistp == 1:
            for y in part:
                y.skip = True
            done += 1
    return done


def _is_fs0(o) -> bool:
    return isinstance(o, Mem) and o.seg == "fs" and o.base is None and o.index is None and o.disp == 0


def mark_eh(insns: List[Insn]) -> Optional[int]:
    """Marks the instructions that set up and take down a C++ exception frame (x.eh) and returns the index of
    the first instruction after the set-up, or None when the function has no frame:
        push -1; push handler; mov eax, fs:[0]; push eax; mov fs:[0], esp      (the load may come first)
        ... mov ecx, [esp+n]; ...; mov fs:[0], ecx
    The three pushes are the frame (the state at the top); the rest is not code the source has."""
    idx: Dict[str, int] = {}
    for k, x in enumerate(insns[:10]):
        ops = x.ops
        if not x.ok:
            break
        if x.mn == "push" and isinstance(ops[0], Imm) and ops[0].value == 0xFFFFFFFF and "state" not in idx:
            idx["state"] = k
        elif x.mn == "push" and isinstance(ops[0], Imm) and idx.get("state") == k - 1:
            idx["handler"] = k
        elif x.mn == "mov" and len(ops) == 2 and isinstance(ops[0], Reg) and ops[0].name == "eax" and _is_fs0(ops[1]) \
                and "load" not in idx:
            idx["load"] = k
        elif x.mn == "push" and isinstance(ops[0], Reg) and ops[0].name == "eax" and "load" in idx \
                and "handler" in idx and "prev" not in idx:
            idx["prev"] = k
        elif x.mn == "mov" and len(ops) == 2 and _is_fs0(ops[0]) and isinstance(ops[1], Reg) and ops[1].name == "esp" \
                and "prev" in idx:
            idx["set"] = k
            break
        elif x.mn.startswith("j") or x.mn in ("call", "ret", "retn"):
            break
    if len(idx) != 5:
        return None
    for tag, k in idx.items():
        insns[k].eh = tag
    for k, x in enumerate(insns):
        if x.mn == "mov" and len(x.ops) == 2 and _is_fs0(x.ops[0]) and isinstance(x.ops[1], Reg) \
                and x.ops[1].name != "esp":
            x.eh = "restore"
            for j in range(k - 1, max(-1, k - 8), -1):
                y = insns[j]
                if y.mn == "mov" and len(y.ops) == 2 and isinstance(y.ops[0], Reg) and y.ops[0].parent == x.ops[1].parent:
                    if isinstance(y.ops[1], Mem) and y.ops[1].base in ("esp", "ebp") and y.ops[1].index is None:
                        y.eh = "restore_load"
                    break
                if y.mn in ("call", "ret", "retn") or y.mn.startswith("j"):
                    break
    return max(idx.values()) + 1


# --------------------------------------------------------------------------- #
# The lifter
# --------------------------------------------------------------------------- #

class Lifter:
    def __init__(self, symbol: str, va: Optional[int], target: bytes, insns: List[Insn]):
        self.symbol, self.va, self.target, self.insns = symbol, va, target, insns
        self.ret_width = 0
        self.bits: Dict[int, Set[int]] = {}          # byte member offset -> bits read one at a time
        self.whole_bytes: Set[int] = set()           # of those, the ones also used as a whole byte
        self.flip_value = False
        self.names = plan_names(symbol)
        self.notes: List[str] = []
        self.fields: Dict[int, dict] = {}
        self.globals: Dict[str, dict] = {}
        self.funcs: Dict[str, Callee] = {}
        self.structs: Dict[str, dict] = {}
        self.locals: Dict[str, str] = {}
        self.local_addr: Set[str] = set()       # locals whose address is taken (lea)
        self.local_direct: Set[str] = set()     # locals read or written as values
        self.indexed_slots: Set[int] = set()    # slots reached only indexed ([esp+reg*4+N])
        self.frame_layout = False              # optional reading with holes between members and bounded buffers
        self.frame_top: Optional[int] = None   # depth before the first frame allocation, below saved registers
        self.temp_esp = False
        self.temp_bases: List[int] = []        # depths after live mid-function allocations, innermost last
        self.arg_types: Dict[int, str] = {}
        self.max_arg = 0
        self.temps = 0
        self.stmts: List[S] = []
        self.labels: Set[str] = set()
        self.layout: Dict[int, str] = {}
        self.own_slot: Optional[int] = None
        m = re.fullmatch(r"vfunc_(\d+)", self.names["meth"])
        if self.names["cls"] and m:
            self.own_slot = int(m.group(1))
        self.is_method = bool(self.names["cls"])
        self.cls_ref = "Object"
        self.eh: Optional[dict] = None          # the function's record in reports/eh_frames_pc.json
        self.eh_first: Optional[int] = None     # index of the first instruction after the frame's set-up
        self.eh_state_slot: Optional[int] = None
        self.eh_state = -1
        self.eh_local: Dict[str, dict] = {}     # slot name (plus state when reused) -> frame object
        self.eh_new_layout = False
        self.eh_free_at: Dict[Tuple[int, int], Set[int]] = {}
        self.eh_slot_reuse = False
        self.eh_depth_fix = False
        self.eh_hints: Optional[Set[str]] = None  # alternative readings worth trying for this function
        self.eh_types: Dict[str, dict] = {}     # class name -> what is known of it
        self.eh_new_slots: Dict[int, int] = {}  # where memory from `new` waits while its constructor runs -> what frees it
        self.eh_deletes: Dict[int, List[dict]] = {}  # kind=delete records by stack slot (issue #435 3.1): one slot may hold several (states 0, 1, ...)
        self.eh_news: Dict[str, dict] = {}      # class name -> its new-expression's allocator and size
        self.eh_args: Dict[int, dict] = {}      # argument number -> a class object passed by value
        self.cdtor: Optional[str] = None        # "ctor" / "dtor": a constructor or destructor with a frame
        self.eh_ptr_slot: Optional[int] = None  # where it keeps `this` for the clean-up code
        self.eh_alias: Dict[int, E] = {}
        self.eh_base: Optional[dict] = None     # the frame's object for the base class
        self.eh_members: Dict[int, dict] = {}   # member offset -> the frame's object for it
        self.eh_declared: Set[int] = set()      # members declared from the frame's record alone (eh_member_decl reading)
        self.eh_member_decl = False             # reading: declare unbuilt pointer members from the record
        self.eh_inline_ctor = False             # reading: move the block since the previous state change into
                                                # a synthetic inline constructor of the member it builds
        self.eh_inline: List[dict] = []         # blocks extracted by that reading (validated again in render)
        self.eh_seg_prefix: List[S] = []        # statements before the current state segment (identity snapshot)
        self.eh_base_record = False             # the base class declared from the record alone (no ctor call seen)
        self.base: Optional[dict] = None        # the base class, once its constructor or destructor is seen
        self.own_vt = False                     # it stored its own class's vtable
        self.base_vt_inline = False             # a destructor that ends by storing the base's vtable
        self.sub_calls = 0                      # constructor / destructor calls of bases and members so far
        self.ctor_members: Set[int] = set()     # members read as constructed in the initializer list
        self.dynamic_casts = False
        self.dyn_types: Dict[str, Optional[str]] = {}   # dynamic_cast classes: qualified name -> its base, or None

    # ---- bookkeeping used while rendering ----
    def note(self, text: str) -> None:
        if text not in self.notes:
            self.notes.append(text)

    def field_ok(self, off: int, size: Optional[int], kind: Optional[str] = None) -> str:
        f = self.layout.get(off)
        if not f:
            return ""
        if kind is not None and (kind in ("float", "double")) != (f in ("float", "double")):
            return ""
        if size is not None and (f.startswith("obj:") or self.fields[off]["size"] != size):
            return ""
        return f

    def struct(self, name: str) -> dict:
        return self.structs.setdefault(name, {"methods": {}, "virtuals": {}})

    def obj_access(self, obj: Optional[E], owner: str) -> str:
        if obj is None or (isinstance(obj, This) and owner == "@self"):
            return ""
        if isinstance(obj, FieldAddr) and self.field_ok(obj.off, None) == "obj:" + owner:
            return f"m_Field{obj.off:02X}."
        if isinstance(obj, Field) and self.field_ok(obj.off, 4) == "ptr:" + owner:
            return f"m_Field{obj.off:02X}->"
        if isinstance(obj, GlobAddr) and owner == "Object" and self.globals[obj.sym]["form"] == "object":
            return f"{obj.sym}."
        if isinstance(obj, AddrOf) and self.eh_local_name(obj):
            o = self.eh_local[self.eh_local_name(obj)]
            if o.get("type") == owner:
                return f"a{obj.e.i}." if o.get("by_value") else f"{o.get('var', '')}."
        if obj.t(self) == "ptr:" + owner:
            return f"{par(self, obj)}->"
        inner = conv(self, obj, 'int')
        if not obj.atomic:
            inner = f"({inner})"                # (Object*)(r_eax + 168), not (Object*)r_eax + 168
        return f"(({owner}*){inner})->"

    def use_field(self, off: int, size: int, kind: str) -> None:
        f = self.fields.get(off)
        if f is None:
            self.fields[off] = {"size": size, "kind": kind}
        elif f["size"] == size and kind.startswith(("ptr:", "obj:")) and not f["kind"].startswith(("ptr:", "obj:")):
            f["kind"] = kind
        elif f["size"] == size and f["kind"] == "bool" and kind in ("char", "uchar"):
            f["kind"] = kind
        elif f["size"] == size and (f["kind"], kind) in (("ushort", "short"), ("uchar", "char")):
            f["kind"] = kind                      # read with movsx somewhere: the member is signed

    def use_global(self, sym: str, form: str, size: int = 4, kind: str = "int") -> None:
        """form: address (only its address is used), object (used as `this`), scalar or array."""
        g = self.globals.get(sym)
        if form == "address":
            kind = "char"
        if g is None:
            self.globals[sym] = {"form": form, "size": size, "type": kind}
        elif form == "object":
            if g["form"] == "address":
                g["form"] = "object"
        elif form in ("scalar", "array"):
            if g["form"] in ("address", "object") or (form == "array" and g["form"] == "scalar"):
                g.update({"form": form, "size": size, "type": kind})

    def callee(self, name: str, kind: str = "func", owner: Optional[str] = None, slot: Optional[int] = None) -> Callee:
        if kind == "func":
            if name not in self.funcs:
                self.funcs[name] = Callee(name, "func")
            return self.funcs[name]
        st = self.struct(owner)
        if kind == "virtual":
            if slot not in st["virtuals"]:
                st["virtuals"][slot] = Callee(name, "virtual", owner, slot)
            return st["virtuals"][slot]
        if name not in st["methods"]:
            st["methods"][name] = Callee(name, "method", owner)
        return st["methods"][name]

    # ---- control flow / liveness ----
    def analyse(self) -> None:
        ins = self.insns
        self.eh_first = mark_eh(ins)
        if self.eh_first is not None:
            objs = (self.eh or {}).get("objects") or []
            self.note("it has a C++ exception frame" + (
                f" for {len(objs)} object(s) with destructors (reports/eh_frames_pc.json)" if objs else
                ": something in it has a destructor, and the code must build the same things in the same order"))
            ptr = [o for o in objs if o.get("kind") == "pointer" and "at" in o and not o.get("then")]
            if ptr and len(ptr) == len(objs) and len({o["at"] for o in ptr}) == 1 and not self.names["template"] \
                    and not getattr(self, "no_cdtor", False):
                # every object is `this` or a member of it: a constructor (it only builds them) or a destructor
                # (it calls their destructors itself)
                ends = {int(o["calls"], 16) for o in ptr if "calls" in o}
                called = {int(x.ext[4:], 16) for x in ins if x.mn == "call" and x.ext
                          and re.fullmatch(r"sub_[0-9A-Fa-f]{8}", x.ext)}
                self.cdtor = "dtor" if ends & called else "?"
        written: Set[str] = set()
        saved: Set[str] = set()
        for x in ins:                        # mark register saves/restores so they are not uses
            if x.mn == "push" and x.ops and isinstance(x.ops[0], Reg) and x.ops[0].size == 4 \
                    and x.ops[0].parent in ("ebx", "ebp", "esi", "edi") and x.ops[0].parent not in written \
                    and x.ops[0].parent not in saved:
                x.save = True
                saved.add(x.ops[0].parent)
            elif x.mn == "pop" and x.ops and isinstance(x.ops[0], Reg) and x.ops[0].parent in saved:
                x.save = True
            else:
                written |= reads_writes(x, False)[1]
        self.index = {x.off: i for i, x in enumerate(ins)}
        leaders = {0}
        for i, x in enumerate(ins):
            if x.branch is not None and x.branch in self.index:
                leaders.add(self.index[x.branch])
            for t in getattr(x, "table", None) or []:
                if t in self.index:
                    leaders.add(self.index[t])
            if x.mn.startswith("j") or x.mn in ("ret", "retn"):
                if i + 1 < len(ins):
                    leaders.add(i + 1)
        self.leaders = sorted(leaders)
        self.block_of = {}
        blocks = []
        for bi, start in enumerate(self.leaders):
            end = self.leaders[bi + 1] if bi + 1 < len(self.leaders) else len(ins)
            blocks.append((start, end))
            for k in range(start, end):
                self.block_of[k] = bi
        self.blocks = blocks
        succ: List[List[int]] = []
        for bi, (s, e) in enumerate(blocks):
            last = ins[e - 1]
            out = []
            if getattr(last, "table", None):
                out = sorted({self.block_of[self.index[t]] for t in last.table if t in self.index})
            elif last.mn in ("ret", "retn") or (last.mn == "jmp" and last.branch is None):
                pass
            elif last.mn == "jmp":
                if last.branch in self.index:
                    out.append(self.block_of[self.index[last.branch]])
            else:
                if last.mn.startswith("j") and last.branch in self.index:
                    out.append(self.block_of[self.index[last.branch]])
                if bi + 1 < len(blocks):
                    out.append(bi + 1)
            succ.append(out)
        self.succ = succ
        self.preds = [[p for p in range(len(blocks)) if b in succ[p]] for b in range(len(blocks))]
        self.has_value = self._has_value()
        if self.cdtor == "?":
            # names.json may say which it is; else a constructor hands `this` back in eax and a destructor
            # hands back nothing
            m = re.fullmatch(r"(?:.*::)?(\w+)::(~?)(\w+)", name_at(getattr(self, "game", ""), self.va))
            first = self._first_state_store()
            states = int((self.eh or {}).get("states") or 0)
            if m and m.group(1) == m.group(3):
                self.cdtor = "dtor" if m.group(2) else "ctor"
            elif states > 1 and first is not None and first[0] > 0:
                self.cdtor = "dtor"           # all alive at the start, the last built destroyed first
            elif first is not None and first[1]:
                self.cdtor = "dtor"           # its own vtable before anything is destroyed
            else:
                self.cdtor = "ctor" if self._value_guess() else "dtor"
        rw = [reads_writes(x, self.has_value) for x in ins]
        live_in = [set() for _ in blocks]
        changed = True
        while changed:
            changed = False
            for bi in reversed(range(len(blocks))):
                s, e = blocks[bi]
                live = set().union(*[live_in[x] for x in succ[bi]]) if succ[bi] else set()
                for k in reversed(range(s, e)):
                    r, w = rw[k]
                    live = (live - w) | r
                if live != live_in[bi]:
                    live_in[bi] = live
                    changed = True
        self.live_after: List[Set[str]] = [set() for _ in ins]
        for bi, (s, e) in enumerate(blocks):
            live = set().union(*[live_in[x] for x in succ[bi]]) if succ[bi] else set()
            for k in reversed(range(s, e)):
                self.live_after[k] = set(live)
                r, w = rw[k]
                live = (live - w) | r
        writes: Dict[str, List[int]] = {}
        for k, (_r, w) in enumerate(rw):
            for reg in w:
                writes.setdefault(reg, []).append(k)
        self.writes = writes
        self.ecx_explicit = any(ins[k].mn != "call" for k in writes.get("ecx", []))
        self.ecx_explicit_at = sorted(k for k in writes.get("ecx", []) if ins[k].mn != "call")
        self.entry_live = live_in[0] if blocks else set()
        self.thiscall = self.is_method or ("ecx" in self.entry_live and "ecx" in self._read_before_write())
        if getattr(self, "pass_this", False) and not self.thiscall:
            self.thiscall = True        # a member function that hands its own `this` on (see synthesize_variants)
        if getattr(self, "use_shapes", False) and not self.thiscall:
            for k, x in enumerate(ins):     # it calls a function known to be a member, with ecx as it came in
                if x.mn in ("call", "jmp") and x.ext and not any(j < k for j in self.ecx_explicit_at) \
                        and not any(ins[j].mn == "call" for j in range(k)):
                    sh = callee_shape(getattr(self, "game", ""), x.ext)
                    if sh and sh["member"]:
                        self.thiscall = True
                        break
        if self.thiscall and not self.is_method:
            self.names["cls"] = "Class_" + (f"{self.va:08X}" if self.va is not None else "Unknown")
            self.is_method = True
        stable = set()
        for reg in R32:
            ws = writes.get(reg, [])
            if not ws:
                stable.add(reg)
            elif len(ws) == 1 and self.block_of.get(ws[0]) == 0 and self._stable_def(ins[ws[0]], ws[0]):
                stable.add(reg)
        self.targets = {x.branch for x in ins if x.branch is not None and x.branch in self.index}
        for x in ins:
            self.targets |= {t for t in (getattr(x, "table", None) or []) if t in self.index}
        self.vars = set()
        for bi in range(0, len(blocks)):
            if ins[blocks[bi][0]].off in self.targets:
                self.vars |= live_in[bi]
        if any(x.mn == "mov" and len(x.ops) == 2 and isinstance(x.ops[0], Reg) and x.ops[0].name == "ebp"
               and isinstance(x.ops[1], Reg) and x.ops[1].name == "esp" for x in ins):
            stable.add("ebp")
        self.stable = stable
        self.vars -= stable
        self.vars -= {"esp"}

    def _first_state_store(self) -> Optional[Tuple[int, bool]]:
        """(the first value the frame's state takes, whether a vtable went into the object before that), read
        off the instructions: `mov dword ptr [esp+n], 2` after `mov dword ptr [esi], offset vtable`."""
        vt = False
        for x in self.insns[self.eh_first or 0:]:
            if x.mn == "call" or x.mn.startswith("j") or x.mn in ("ret", "retn"):
                return None
            if x.mn != "mov" or len(x.ops) != 2 or not isinstance(x.ops[0], Mem):
                continue
            d, v = x.ops
            if d.base == "esp" and d.index is None and isinstance(v, Imm) and not v.sym and d.size == 4 \
                    and s32(v.value) >= 0 and d.disp >= 4:
                return s32(v.value), vt
            if d.base not in ("esp", "ebp", None) and d.index is None and d.disp == 0 and isinstance(v, Imm) and v.sym:
                vt = True
        return None

    def _read_before_write(self) -> Set[str]:
        seen_w: Set[str] = set()
        out: Set[str] = set()
        s, e = self.blocks[0] if self.blocks else (0, 0)
        for k in range(s, e):
            x = self.insns[k]
            if x.mn == "push" and isinstance(x.ops[0], Reg) and x.ops[0].parent == "ecx" \
                    and k in (s, self.eh_first):
                continue
            r, w = reads_writes(x, False)
            if x.mn == "call":
                r = r - {"ecx"}
            out |= r - seen_w
            seen_w |= w
        return out

    def _stable_def(self, x: Insn, k: int) -> bool:
        if x.mn in ("xor", "sub") and len(x.ops) == 2 and isinstance(x.ops[1], Reg) and x.ops[0].parent == x.ops[1].parent:
            return True
        if x.mn == "mov" and isinstance(x.ops[1], Imm):
            return True
        if x.mn == "mov" and isinstance(x.ops[1], Reg) and x.ops[1].parent == "ecx" and "ecx" not in \
                {w for kk in range(0, k) for w in reads_writes(self.insns[kk], False)[1]}:
            return True
        if x.mn == "mov" and isinstance(x.ops[1], Mem) and x.ops[1].base == "esp" and x.ops[1].index is None:
            return True
        return False

    def _has_value(self) -> bool:
        guess = self._value_guess()
        return (not guess) if self.flip_value else guess

    def _value_guess(self) -> bool:
        """Whether eax holds a result at the end. A guess: a void function may use eax as a scratch
        register, and a call's result may or may not be passed on (synthesize_variants tries both)."""
        ins = self.insns
        for bi, (s, e) in enumerate(self.blocks):
            if ins[e - 1].mn not in ("ret", "retn"):
                continue
            todo, seen = [(bi, e - 1)], set()
            while todo:
                b, k = todo.pop()
                if (b, k) in seen:
                    continue
                seen.add((b, k))
                found = None
                bs = self.blocks[b][0]
                while k >= bs:
                    x = ins[k]
                    _r, w = reads_writes(x, False)
                    if x.mn.startswith("f") and x.mn not in ("fnstsw",):
                        pass
                    if "eax" in w:
                        found = x
                        break
                    k -= 1
                if found is not None:
                    if found.mn != "call" and not (found.mn == "pop") and found.mn != "fnstsw":
                        return True
                    continue
                for p in self.preds[b]:
                    todo.append((p, self.blocks[p][1] - 1))
        return False

    # ---- simulation ----
    def run(self) -> None:
        ins = self.insns
        self.analyse()
        reg: Dict[str, Optional[E]] = {r: None for r in R32}
        if self.is_method:
            reg["ecx"] = This()
        self.var_val: Dict[str, Optional[E]] = {}
        for r in sorted(self.vars):
            if r in self.entry_live:
                self.stmts.append(SAssign(Var("r_" + r), reg[r] if reg[r] is not None else Num(0)))
                self.var_val[r] = reg[r]
            reg[r] = Var("r_" + r)
        self.reg = reg
        self.fpu: List[E] = []
        self.xmm: Dict[str, E] = {}
        self.negated: Optional[Tuple[str, E]] = None
        self.flags = None
        self.depth = 0
        self.frame: Optional[int] = None
        self.pushes: List[Tuple[int, E]] = []
        self.prologue = True
        self.saved: Set[str] = set()
        self.written: Set[str] = set()
        self.ecx_set = False
        self.last_call: Optional[SDef] = None
        self.stack_ok = True
        self.ret_pop: Optional[int] = None
        self.calls_made = 0
        self.local_size = 0
        saved_state: Dict[int, Tuple[int, List[E]]] = {}
        self.narrow_push: Dict[int, Tuple[E, str]] = {}
        # ecx on each edge into a label: `mov ecx, esi; je L` with a member call at L on either side keeps this
        ecx_in: Dict[int, List[Tuple[bool, Optional[E]]]] = {}
        push_in: Dict[int, list] = {}
        backward = {y.branch for y in ins if y.branch is not None and y.branch <= y.off}
        dead = False
        for i, x in enumerate(ins):
            if x.off in self.targets:
                edges = ecx_in.get(x.off, []) + ([] if dead else [(self.ecx_set, self.reg.get("ecx"))])
                keep_ecx = None
                if x.off not in backward and edges and all(e[0] and e[1] is not None for e in edges) \
                        and all(_same(self, e[1], edges[0][1]) for e in edges) \
                        and isinstance(edges[0][1], (This, Temp, Arg, FieldAddr, GlobAddr, Field)):
                    keep_ecx = edges[0][1]
                if dead and x.off in saved_state:
                    self.depth, self.fpu = saved_state[x.off][0], list(saved_state[x.off][1])
                if dead:
                    # arguments pushed before the jump are still on the stack here (`push edi; je L` with a call
                    # taking edi on both sides)
                    self.pushes = list(push_in.get(x.off, []))
                self.stmts.append(SLabel(f"L_{x.off:02X}"))
                self.var_val = {}
                for r in R32:
                    if r in self.vars:
                        reg[r] = Var("r_" + r)
                    elif r not in self.stable:
                        reg[r] = None
                self.flags = self.flags if not dead else None
                self.last_call = None
                if keep_ecx is not None and "ecx" not in self.vars:
                    reg["ecx"] = keep_ecx
                    self.ecx_set = True
                dead = False
            if dead:
                continue
            while self.temp_bases and self.depth < self.temp_bases[-1]:
                self.temp_bases.pop()           # add esp, pop, callee cleanup or restored frame pointer
            self.i = i
            try:
                handled = self.step(x)
            except Exception as e:      # never let one odd instruction break the starter
                handled = False
                self.note(f"could not follow '{x.text}' ({type(e).__name__})")
            if not handled:
                self.stmts.append(SComment(f"TODO: {x.text}"))
                for w in reads_writes(x, False)[1]:
                    self.set_reg(w, Unknown(w))
            self.written |= reads_writes(x, False)[1]
            if x.branch is not None:
                saved_state.setdefault(x.branch, (self.depth, list(self.fpu)))
                ecx_in.setdefault(x.branch, []).append((self.ecx_set, self.reg.get("ecx")))
                if x.mn != "jmp" and x.branch > x.off:
                    push_in.setdefault(x.branch, list(self.pushes))
            if x.mn in ("ret", "retn") or x.mn == "jmp":
                dead = True

    # ---- register helpers ----
    def do_fill(self, x: Insn) -> bool:
        """`mov ecx, N; rep stosd` (eax a constant) or `mov ecx, N; rep movsd`, with the `stosw` / `stosb`
        (`movsw` / `movsb`) tail that follows: one memset / memcpy of the whole size."""
        fill = x.mn == "rep stosd"
        cnt = self.get_reg(Reg("ecx"))
        if not isinstance(cnt, Num) or cnt.v <= 0:
            return False
        val = self.get_reg(Reg("eax")) if fill else self.get_reg(Reg("esi"))
        if fill and isinstance(val, Bin) and val.op == "|" and isinstance(val.b, Num) and val.b.v & 0xFFFFFFFF == 0xFFFFFFFF:
            val = Num(-1)                        # `or eax, -1`: the compiler's way of loading -1
        if fill and not isinstance(val, Num):
            return False
        dst = self.get_reg(Reg("edi"))
        if isinstance(dst, Unknown) or isinstance(val, Unknown):
            return False
        n = 4 * cnt.v
        k = self.insns.index(x) + 1
        for tail, size in (("stosw" if fill else "movsw", 2), ("stosb" if fill else "movsb", 1)):
            if k < len(self.insns) and self.insns[k].mn == tail:
                self.insns[k].skip = True
                n += size
                k += 1
        if fill:
            v = val.v & 0xFFFFFFFF
            if v != (v & 0xFF) * 0x01010101:
                return False                     # not one byte spread over the dword: no memset gives it
            val = Num(v & 0xFF)
        self.stmts.append(SFill(dst, val, n, fill))
        self.uses_string_h = True
        for r in ("ecx", "edi") + (() if fill else ("esi",)):
            if r not in self.vars:
                self.reg[r] = None
        return True

    def _defer_offset(self, reg: str, delta: int) -> bool:
        """In this variant render an updated register as a use of its original value plus a constant.
        Never elide an update live into a successor block (including a loop back-edge). Keep the
        expression on the register itself so memory addresses and pushed arguments agree."""
        if not getattr(self, "reg_update", False) or reg not in self.vars:
            return False
        end = self.blocks[self.block_of[self.i]][1]
        if reg in self.live_after[end - 1]:
            return False
        old = self.reg.get(reg)
        if isinstance(old, Bin) and old.op == "+" and isinstance(old.b, Num):
            delta += old.b.v
            old = old.a
        if not isinstance(old, Var) or old.name != "r_" + reg:
            return False
        self.var_val.pop(reg, None)
        self.reg[reg] = Bin("+", old, Num(s32(delta))) if delta else old
        if reg == "ecx":
            self.ecx_set = True
        return True

    def set_reg(self, r: str, val: E) -> None:
        if r == "esp":
            return
        if getattr(self, "reg_update", False) and r in self.vars and isinstance(val, Bin) \
                and val.op in ("+", "-") and isinstance(val.b, Num) and val.a is self.reg.get(r):
            if self._defer_offset(r, val.b.v if val.op == "+" else -val.b.v):
                return
        if r in self.vars:
            v = Var("r_" + r)
            # An argument pushed from this register before (push eax; mov eax, [eax+0Ch]; call) keeps the old
            # value: take it into a temporary first.
            self.snap_pushes(v.name)
            self.stmts.append(SAssign(v, val))
            self.reg[r] = v
            self.var_val[r] = val if isinstance(val, (This, Arg, Num, GlobAddr, FieldAddr)) else None
        else:
            self.reg[r] = val
        if r == "ecx":
            self.ecx_set = True

    def var_source(self, name: str) -> Optional[E]:
        """What a register variable was last set to in straight-line code, when nothing it reads has been
        set since (`r_ecx = *(int*)r_esi; r_eax = *(int*)r_ecx; call [eax+48h]` is a virtual call on r_ecx)."""
        changed = set()
        for st in reversed(self.stmts):
            if isinstance(st, (SLabel, SBlock, SIf, SGoto, SRet)):
                return None
            if isinstance(st, SAssign) and isinstance(st.lhs, Var):
                if st.lhs.name == name:
                    if st.op != "=" or not isinstance(st.rhs, Deref):
                        return None
                    if any(isinstance(e, Var) and e.name in changed for e in walk(st.rhs)):
                        return None
                    return st.rhs
                changed.add(st.lhs.name)
        return None

    def drop_dead_load(self, name: str, src: E) -> None:
        """`r_eax = *(int*)r_edi;` that only fetched the vtable for the call being written: the call clobbers eax,
        so nothing else reads it. Left in, it makes the compiler pick other registers."""
        if name not in ("r_eax", "r_edx"):
            return
        for k in range(len(self.stmts) - 1, -1, -1):
            st = self.stmts[k]
            if isinstance(st, SAssign) and isinstance(st.lhs, Var) and st.lhs.name == name and st.rhs is src:
                later = self.stmts[k + 1:]
                if any(isinstance(e, Var) and e.name == name for t in later for x in t.exprs() for e in walk(x)):
                    return
                if any(isinstance(e, Var) and e.name == name for _s, pe in self.pushes for e in walk(pe)):
                    return
                del self.stmts[k]
                return

    def snap_pushes(self, name: str) -> None:
        # the flags of an earlier test of this register stay with the old value (test al, al; lea eax, [x]; jne)
        f = self.flags
        if f is not None and f[0] in ("res", "cmp", "subv", "cmpf") and any(
                isinstance(x, E) and any(isinstance(e, Var) and e.name == name for e in walk(x)) for x in f[1:]):
            if f[0] == "subv":
                f = ("cmp", Bin("+", f[1], f[2]), f[2])
            self.flush()
            self.flags = (f[0],) + tuple(self.define(x) if isinstance(x, E) and not isinstance(x, Num) else x
                                         for x in f[1:])
        used = {id(p) for p in getattr(self, "used_pushes", [])}
        for k, (ps, pe) in enumerate(self.pushes):
            if id(self.pushes[k]) in used:
                continue                      # an earlier call's argument, already taken
            if any(isinstance(e, Var) and e.name == name for e in walk(pe)):
                self.flush()
                self.pushes[k] = (ps, self.define(pe))

    def get_reg(self, op: Reg) -> E:
        if self.temp_esp and op.parent == "esp" and op.size == 4 and self.stack_ok \
                and self.temp_bases and self.depth == self.temp_bases[-1]:
            # A register copy or a store of esp sees the temporary's address only while esp
            # actually points at it. Pushing an argument changes that until it is popped.
            name = f"local_{self.depth:X}"
            self.locals.setdefault(name, "int")
            return AddrOf(Local(name))
        v = self.reg.get(op.parent)
        if isinstance(v, Var) and op.parent in self.var_val and self.var_val[op.parent] is not None:
            v = self.var_val[op.parent]
        if v is None:
            v = Unknown(op.name)
        if op.size == 4:
            return v
        if op.high:
            return Unknown(op.name)
        t = v.t(self) if not isinstance(v, Unknown) else "int"
        if op.size == 1:
            if isinstance(v, Temp) and isinstance(v.d.value, Call):
                v.d.value.callee.ret_hint = "bool"
                return v
            if t in ("bool", "char", "uchar") or isinstance(v, Num):
                return v
            return Cast("uchar", v)
        if t in ("short", "ushort") or isinstance(v, Num):
            return v
        return Cast("ushort", v)

    def flush(self) -> None:
        """Before a side effect: give live register values that read memory a temporary."""
        live = self.live_after[self.i]
        for r in R32:
            v = self.reg.get(r)
            if v is None or r in self.vars or r not in live:
                continue
            if v.impure and not isinstance(v, (Temp, Var)):
                self.reg[r] = self.define(v)

    def define(self, val: E) -> Temp:
        self.temps += 1
        d = SDef(f"t{self.temps}", val)
        self.stmts.append(d)
        return Temp(d)

    def kind_for(self, size: int, signed: Optional[bool] = None, fl: bool = False) -> str:
        if fl:
            return "double" if size == 8 else "float"
        if size == 1:
            return "char" if signed else "uchar"
        if size == 2:
            return "short" if signed else "ushort"
        return "int"

    # ---- memory ----
    def stack_slot(self, m: Mem) -> Optional[int]:
        if m.index is not None:
            # An indexed access still names a frame slot (its base): record it so grouping and buffer
            # room can see the slot exists (issue #435 3.2). Rendering goes through mem_indexed.
            slot = None
            if m.base == "esp" and self.stack_ok:
                slot = m.disp - self.depth
            elif m.base == "ebp" and self.frame is not None:
                slot = m.disp - self.frame
            if slot is not None and slot < 0:
                self.indexed_slots.add(slot)
            return None
        if m.base == "esp":
            return m.disp - self.depth if self.stack_ok else None
        if m.base == "ebp" and self.frame is not None:
            return m.disp - self.frame
        return None

    def mem(self, m: Mem, kind: str, field_kind: Optional[str] = None) -> Optional[E]:
        if m.seg:
            return None
        if m.base in ("esp", "ebp") and (m.base == "esp" or self.frame is not None):
            if m.index is not None:
                return self.mem_indexed(m, kind, field_kind)
            slot = self.stack_slot(m)
            if slot is None:
                return None
            if slot >= 4 and slot % 4 == 0:
                n = slot // 4
                self.max_arg = max(self.max_arg, n)
                if kind in ("float", "double"):
                    self.arg_types[n] = kind
                return Arg(n)
            if slot in self.eh_alias:
                return self.eh_alias[slot]
            if slot < 0:
                name = f"local_{-slot:X}"
                self.locals.setdefault(name, kind if m.size != 1 else "uchar")
                if not getattr(self, "_taking_address", False):
                    self.local_direct.add(name)
                return Local(name)
            return None
        size = m.size
        if m.sym and m.base is None and m.index is None:
            self.use_global(m.sym, "scalar", size, kind)
            return Glob(m.sym, size, kind)
        if m.sym and m.base is None and m.index is not None:
            self.use_global(m.sym, "array" if m.scale == size else "scalar", size, kind)
            idx = self.reg_val(m.index)
            if m.scale == size:
                return GlobElem(m.sym, idx, size, kind)
            return Deref(Bin("+", Cast("int", GlobAddr(m.sym)), Bin("*", idx, Num(m.scale))), size, kind)
        base = self.reg_val(m.base) if m.base else None
        if isinstance(base, This) and m.index is None and not m.sym:
            self.use_field(m.disp, size, field_kind or kind)
            return Field(m.disp, size, field_kind or kind)
        if isinstance(base, FieldAddr) and m.index is None and not m.sym:
            off = base.off + m.disp
            self.use_field(off, size, field_kind or kind)
            return Field(off, size, field_kind or kind)
        addr = self.addr_expr(m, base)
        return Deref(addr, size, kind) if addr is not None else None

    def mem_indexed(self, m: Mem, kind: str, field_kind: Optional[str] = None) -> Optional[E]:
        """An indexed access to a frame slot (`[esp+ecx*4]`, `[ebp+eax*4+8]`): an element of the local
        at the base slot (issue #435 3.2). Recorded as an array object through its address, so the
        declaration reserves the elements; unaligned bases keep the old TODO behaviour."""
        if m.base == "esp" and self.stack_ok:
            slot = m.disp - self.depth
        elif m.base == "ebp" and self.frame is not None:
            slot = m.disp - self.frame
        else:
            return None
        if slot >= 0 or slot % 4:
            return None
        self.indexed_slots.add(slot)
        name = f"local_{-slot:X}"
        self.locals.setdefault(name, kind if m.size != 1 else "uchar")
        self.local_addr.add(name)
        idx = self.reg_val(m.index)
        if m.scale != 1:
            idx = Bin("*", idx, Num(m.scale))
        return Deref(Bin("+", Cast("int", AddrOf(Local(name))), idx), m.size, kind)

    def addr_expr(self, m: Mem, base: Optional[E] = None) -> Optional[E]:
        if m.seg:
            return None
        if m.base in ("esp", "ebp") and (m.base == "esp" or self.frame is not None):
            self._taking_address = True
            try:
                v = self.mem(Mem(m.base, None, 1, m.disp, 4, None), "int")
            finally:
                self._taking_address = False
            if isinstance(v, Local):
                self.local_addr.add(v.name)
            return AddrOf(v) if v is not None else None
        parts: List[E] = []
        if m.base:
            b = base if base is not None else self.reg_val(m.base)
            if isinstance(b, This) and m.index is None and not m.sym:
                if m.disp == 0:
                    return b
                self.use_field(m.disp, 4, "int") if m.disp not in self.fields else None
                return FieldAddr(m.disp)
            parts.append(b)
        if m.index:
            idx = self.reg_val(m.index)
            parts.append(Bin("*", idx, Num(m.scale)) if m.scale != 1 else idx)
        if m.sym:
            self.use_global(m.sym, "address")
            g = GlobAddr(m.sym)
            if not parts:
                return g
            parts.insert(0, Cast("int", g))
        elif m.disp or not parts:
            parts.append(Num(s32(m.disp)))
        e = parts[0]
        for p in parts[1:]:
            e = Bin("+", e, p)
        return e

    def reg_val(self, r: str) -> E:
        v = self.reg.get(r)
        return v if v is not None else Unknown(r)

    def value(self, op, kind: str = "int", field_kind: Optional[str] = None) -> Optional[E]:
        if isinstance(op, Reg):
            return self.get_reg(op)
        if isinstance(op, Imm):
            if op.sym:
                self.use_global(op.sym, "address")
                return GlobAddr(op.sym)
            return Num(s32(op.value))
        if isinstance(op, Mem):
            return self.mem(op, kind, field_kind)
        return None

    def store(self, op, val: E) -> bool:
        if isinstance(op, Reg):
            if op.size == 4 or not op.high:
                self.set_reg(op.parent, val)
                return True
            return False
        if isinstance(op, Mem):
            slot = self.stack_slot(op) if op.base in ("esp", "ebp") else None
            if slot is not None and slot < 0:
                for k, (ps, _pe) in enumerate(self.pushes):
                    if ps == slot:                       # filling in an argument pushed earlier (push ecx / fstp [esp])
                        self.pushes[k] = (ps, val)
                        if op.size == 8:
                            self.pushes = [p for p in self.pushes if p[0] != slot + 4]
                        return True
            if self.cdtor and isinstance(val, GlobAddr) and op.base and op.index is None and op.disp == 0 \
                    and not op.sym and op.size == 4 and isinstance(self.reg_val(op.base), This):
                # the class's vtable going into the object: the compiler's own doing, not a statement
                if self.cdtor == "dtor" and (self.sub_calls or self.own_vt):
                    self.base_vt_inline = True       # at the end: the base's destructor, written in its class
                    if self.base is None and self.eh_base and "calls" in self.eh_base:
                        self.base = {"ctor": None, "dtor": int(self.eh_base["calls"], 16), "types": []}
                else:
                    self.own_vt = True
                self.has_vptr = True
                if self.fields.get(0, {}).get("size") == 4:
                    self.fields.pop(0)
                self.globals.pop(val.sym, None)
                return True
            t = val.t(self)
            kind = t if t in ("float", "double") else self.kind_for(op.size, None)
            if op.size == 1 and (t == "bool" or (isinstance(val, Num) and val.v in (0, 1))):
                kind = "bool"
            lhs = self.mem(op, kind, kind)
            if lhs is None:
                return False
            self.flush()
            self.stmts.append(SAssign(lhs, val))
            return True
        return False

    # ---- one instruction ----
    def step(self, x: Insn) -> bool:
        mn, ops = x.mn, x.ops
        if getattr(x, "skip", False):
            return True
        if mn in ("rep stosd", "rep movsd"):
            return self.do_fill(x)
        if not x.ok:
            return False
        if mn in ("nop", "int3", "align", "fnop"):
            return True
        tag = getattr(x, "eh", None)
        if tag:
            return self.do_eh(x, tag)
        if self.eh_state_slot is not None and mn == "mov" and isinstance(ops[0], Mem) and isinstance(ops[1], Imm) \
                and ops[0].base in ("esp", "ebp") and ops[0].index is None \
                and self.stack_slot(ops[0]) == self.eh_state_slot:
            v = ops[1].value
            if ops[0].size == 1:                 # `mov byte ptr [state], 2`: only the low byte changes
                v = (self.eh_state & ~0xFF) | (v & 0xFF)
            self.eh_set_state(s32(v))
            return True
        if self.eh_state_slot is not None and mn == "mov" and isinstance(ops[0], Mem) and isinstance(ops[1], Reg) \
                and ops[0].base in ("esp", "ebp") and ops[0].index is None:
            slot = self.stack_slot(ops[0])
            if slot == self.eh_state_slot:
                v = self.get_reg(ops[1])         # `xor eax, eax; mov [state], eax`: the zero does for both
                if isinstance(v, Var):           # `xor ebp, ebp` where ebp is already a register variable:
                    resolved = self.var_val.get(v.name[2:])   # its known value is the state (0x00422320)
                    if isinstance(resolved, Num):
                        v = resolved
                if isinstance(v, Num):
                    val = (self.eh_state & ~0xFF) | (v.v & 0xFF) if ops[0].size == 1 else v.v
                    self.eh_set_state(s32(val))
                    return True
            elif slot is not None and slot in self.eh_new_slots:
                v = self.get_reg(ops[1])
                d = v.d if isinstance(v, Temp) else None
                if d is None and isinstance(v, Var) and isinstance(self.var_val.get(v.name[2:]), Temp):
                    d = self.var_val[v.name[2:]].d
                if d is None and isinstance(v, Var) and self.stmts and isinstance(self.stmts[-1], SAssign) \
                        and self.stmts[-1].lhs is not None and isinstance(self.stmts[-1].lhs, Var) \
                        and self.stmts[-1].lhs.name == v.name and isinstance(self.stmts[-1].rhs, Temp):
                    d = self.stmts[-1].rhs.d
                if d is not None and isinstance(d.value, Call):
                    d.eh_new = self.eh_cleanup_for(slot)   # memory from operator new, kept for the clean-up code
                    return True
                if d is None and isinstance(v, Var):
                    # `r_eax = Alloc(n); r_esi = r_eax; [slot] = r_esi`: mark the allocation for the
                    # new-expression fold, but keep the slot store in the body for now. eh_new_fold
                    # drops it only when the fold proves out; anything unproved stays the raw call.
                    ast = self._eh_var_alloc_stmt(v.name)
                    if ast is not None and ((isinstance(ast, SAssign) and isinstance(ast.rhs, Call)) or
                                            (isinstance(ast, SDef) and isinstance(ast.value, Call))):
                        ast.eh_new = self.eh_cleanup_for(slot)
            elif slot is not None and slot == self.eh_ptr_slot and self.cdtor:
                v = self.get_reg(ops[1])
                if isinstance(v, This):          # `this`, kept where the clean-up code looks for it
                    self.eh_alias[slot] = v
                    return True
                self.eh_alias.pop(slot, None)
                self.cdtor = None                # something else lives there: not a constructor after all
        if mn == "lea" and isinstance(ops[0], Reg) and isinstance(ops[1], Mem) and ops[1].base == ops[0].parent \
                and ops[1].index is None and ops[1].disp == 0:
            return True                                      # lea esp,[esp] / lea ecx,[ecx]: padding
        if mn == "mov" and isinstance(ops[0], Reg) and isinstance(ops[1], Reg) and ops[0].name == ops[1].name:
            return True
        if not (mn == "push" or (mn == "sub" and isinstance(ops[0], Reg) and ops[0].parent == "esp")
                or (mn == "mov" and isinstance(ops[0], Reg) and ops[0].parent == "ebp")):
            self.prologue = False
        if mn == "push":
            return self.do_push(x)
        if mn == "pop":
            if isinstance(ops[0], Reg):
                popped = self.pushes and self.pushes[-1][0] == -self.depth
                self.depth -= 4
                if popped:
                    self.pushes.pop()
                if ops[0].parent in self.saved and not popped:
                    pass                                     # restoring a saved register (epilogue)
                elif ops[0].parent not in self.vars:
                    self.reg[ops[0].parent] = None
                if ops[0].parent == "ebp":
                    self.frame = None
                return True
            return False
        if isinstance(ops[0], Reg) if ops else False:
            if ops[0].parent == "esp":
                return self.do_esp(x)
            if ops[0].parent == "ebp" and mn == "mov" and isinstance(ops[1], Reg) and ops[1].parent == "esp":
                self.frame = self.depth
                return True
        if mn in SSE_MOVE or mn in SSE_ARITH or mn in ("xorps", "comiss", "ucomiss", "cvtsi2ss", "cvttss2si"):
            return self.do_sse(x)
        if mn in ("mov", "movzx", "movsx"):
            src = ops[1]
            signed = True if mn == "movsx" else (False if mn == "movzx" else None)
            if isinstance(src, Mem):
                size = src.size
                kind = self.kind_for(size, signed)
                fk = kind
                if size == 1 and mn == "mov":
                    fk = "bool"
                if size == 1 and mn == "movzx":
                    fk = "uchar"
                if mn == "mov" and size == 1:
                    slot = self.stack_slot(src) if src.base in ("esp", "ebp") else None
                    if slot is not None and slot >= 4:
                        self.arg_types.setdefault(slot // 4, "bool")
                if mn in ("movzx", "movsx") and size in (1, 2) and src.base in ("esp", "ebp"):
                    slot = self.stack_slot(src)          # an argument read as a byte or a word is that narrow
                    if slot is not None and slot >= 4 and slot % 4 == 0:
                        self.arg_types.setdefault(slot // 4, {(1, False): "uchar", (1, True): "char",
                                                               (2, False): "ushort", (2, True): "short"}[(size, mn == "movsx")])
                val = self.mem(src, fk if size == 1 else kind, fk)
            else:
                val = self.value(src)
                if mn in ("movzx", "movsx") and isinstance(src, Reg) and src.size < 4:
                    val = Cast(self.kind_for(src.size, signed), val) if not isinstance(val, Num) else val
            if val is None:
                return False
            return self.store(ops[0], val)
        if mn == "lea":
            a = self.addr_expr(ops[1])
            if a is None:
                return False
            return self.store(ops[0], a)
        if mn in ("xor", "sub") and isinstance(ops[0], Reg) and isinstance(ops[1], Reg) and ops[0].parent == ops[1].parent:
            self.flags = ("res", Num(0))
            return self.store(ops[0], Num(0) if ops[0].size != 1 else Num(0))
        if mn in ("cmp", "test"):
            def width(op) -> str:                            # cmp byte ptr [edx], 0 compares one byte
                return {1: "uchar", 2: "ushort"}.get(op.size, "int") if isinstance(op, Mem) else "int"
            op0 = ops[0]
            if mn == "cmp" and isinstance(op0, Mem) and op0.size == 1 and op0.base in ("esp", "ebp") \
                    and isinstance(ops[1], Imm) and ops[1].value == 0:
                # cmp byte ptr [esp+8], 0: an argument only tested as a byte is a bool
                slot = self.stack_slot(op0)
                if slot is not None and slot >= 4 and slot % 4 == 0:
                    self.arg_types.setdefault(slot // 4, "bool")
            a = self.value(ops[0], width(ops[0]), field_kind=None)
            b = self.value(ops[1], width(ops[1]))
            if a is None or b is None:
                return False
            if mn == "test" and isinstance(ops[0], Reg) and isinstance(ops[1], Reg) and ops[0].name == ops[1].name:
                self.flags = ("res", a)
            elif mn == "test" and isinstance(ops[0], Reg) and ops[0].name == "ah" and isinstance(self.reg.get("eax"), FSW):
                self.flags = ("fpu", b.v if isinstance(b, Num) else 0, self.reg["eax"])
            elif mn == "test":
                self.flags = ("res", Bin("&", a, b))
            else:
                self.flags = ("cmp", a, b)
            return True
        if mn in ARITH or mn in ("inc", "dec", "neg", "not", "adc", "sbb"):
            return self.do_arith(x)
        if mn.startswith("j") and mn != "jmp":
            return self.do_jcc(x)
        if mn == "jmp":
            if x.branch is not None:
                if x.branch not in self.index:
                    return False
                self.flush()
                self.stmts.append(SGoto(f"L_{x.branch:02X}"))
                return True
            if getattr(x, "table", None) and isinstance(ops[0], Mem) and ops[0].index:
                idx = self.get_reg(Reg(ops[0].index))
                default = None
                if self.stmts and isinstance(self.stmts[-1], SIf):
                    default = self.stmts.pop().label        # the range check (cmp idx, N; ja default) is the switch's own
                self.flush()
                base = 0
                if isinstance(idx, Bin) and idx.op == "+" and isinstance(idx.b, Num) and not isinstance(idx.a, Var):
                    base, idx = -s32(idx.b.v), idx.a      # switch (c) { case 32: ... }: the compiler took 32 off
                # cases in the order of the code they go to: the compiler lays the bodies out in source order
                cases = sorted(((k + base, t) for k, t in enumerate(x.table)), key=lambda c: (c[1], c[0]))
                self.stmts.append(SSwitch(idx, [(k, f"L_{t:02X}") for k, t in cases], default))
                return True
            if isinstance(ops[0], Mem) and ops[0].index is not None and not ops[0].sym:
                self.stmts.append(SComment(f"TODO: switch statement ({x.text}, a jump table)"))
                self.note("it ends in a switch (jump table) that is not written out")
                return True
            return self.do_call(x, tail=True)
        if mn == "call":
            return self.do_call(x)
        if mn in ("ret", "retn"):
            val = self.reg.get("eax") if self.has_value else None
            fval = self.fpu[-1] if self.fpu else None
            self.flush()
            self.stmts.append(SRet(val, fval))
            if ops and isinstance(ops[0], Imm):
                self.ret_pop = max(self.ret_pop or 0, ops[0].value)
            return True
        if mn == "leave" and self.frame is not None:
            self.depth = self.frame - 4
            self.frame = None
            return True
        if mn in SETCC:
            c = self.cond(JCC["j" + mn[3:]])
            if c is None:
                return False
            return self.store(ops[0], c)
        if mn == "cdq":
            self.set_reg("edx", Unknown("edx (sign of eax)"))
            return False
        if mn.startswith("f"):
            return self.do_fpu(x)
        return False

    def do_sse(self, x: Insn) -> bool:
        """Single-float SSE code: the registers hold float values, so it reads as plain float C++."""
        mn, ops = x.mn, x.ops
        if len(ops) != 2:
            return False
        dst, src = ops

        def val(op) -> Optional[E]:
            if isinstance(op, XmmReg):
                return self.xmm.get(op.name)
            if isinstance(op, Mem):
                return self.mem(op, "float", "float")
            return None

        if mn == "xorps":
            if isinstance(dst, XmmReg) and isinstance(src, XmmReg) and dst.name == src.name:
                self.xmm[dst.name] = FNum(0.0)
                return True
            return False
        if mn == "cvtsi2ss" and isinstance(dst, XmmReg):
            v = self.value(src)
            if v is None:
                return False
            self.xmm[dst.name] = Cast("float", v)
            return True
        if mn == "cvttss2si" and isinstance(dst, Reg):
            v = val(src)
            return v is not None and self.store(dst, Cast("int", v))
        if mn in ("comiss", "ucomiss"):
            a, b = val(dst), val(src)
            if a is None or b is None:
                return False
            self.flags = ("cmpf", a, b)
            return True
        if mn in SSE_MOVE:
            if isinstance(dst, XmmReg):
                if mn != "movss" and not isinstance(src, XmmReg):
                    return False                             # a whole 16-byte load, not one float
                v = val(src)
                if v is None:
                    return False
                if v.impure and not isinstance(v, Temp):
                    v = self.define(v)                       # read it now, before anything is stored
                self.xmm[dst.name] = v
                return True
            if mn == "movss" and isinstance(dst, Mem) and isinstance(src, XmmReg):
                v = self.xmm.get(src.name)
                return v is not None and self.store(dst, v)
            return False
        if mn in SSE_ARITH and isinstance(dst, XmmReg):
            a, b = self.xmm.get(dst.name), val(src)
            if a is None or b is None:
                return False
            self.xmm[dst.name] = Bin(SSE_ARITH[mn], a, b)
            return True
        return False

    def _eh_record_local(self, name: str, slot: int, obj: dict) -> None:
        """Preserve the ordinary key for lookups by address. In the reuse reading, distinguish
        successive objects at that address by state, but give them the same C++ name."""
        if name in getattr(self, "skip_locals", ()):
            return
        key = name
        if name in self.eh_local and self.eh_local[name].get("state") != obj.get("state"):
            if self.eh_hints is not None:
                self.eh_hints.add("slots")
            if self.eh_slot_reuse:
                key = f"{name}#{obj['state']}"
        self.eh_local[key] = dict(obj, built=False, slot=slot, varname=name)

    def eh_cleanup_for(self, slot: int) -> int:
        """For an allocation saved before entering the constructor's state, its unwind edge
        returns to the current state. A reused slot alone need not identify its deallocator."""
        if self.eh_new_layout:
            targets = self.eh_free_at.get((slot, self.eh_state))
            if targets and len(targets) == 1:
                return next(iter(targets))
        return self.eh_new_slots[slot]

    def do_eh(self, x: Insn, tag: str) -> bool:
        """The exception frame's own instructions: three pushes that are the frame, the rest nothing."""
        if tag in ("state", "handler", "prev"):
            self.depth += 4
            self.local_size += 4
            if tag == "state":
                self.eh_state_slot = -self.depth
                for o in (self.eh or {}).get("objects") or []:
                    # `at` counts from where ebp would be: the state is at ebp-4
                    if o.get("kind") == "local" and "member" not in o and "calls" in o and "at" in o:
                        slot = self.eh_state_slot + 4 + int(o["at"], 16)
                        if slot < 0:
                            self._eh_record_local(f"local_{-slot:X}", slot, o)
                        elif slot >= 4 and slot % 4 == 0:
                            # A class passed by value, or a local in a parameter slot the compiler could reuse.
                            self._eh_record_local(f"a{slot // 4}", slot, o)
                    if o.get("then") == "call" and "at" in o and "member" not in o and "calls" in o:
                        # the clean-up hands the pointer kept there to a function: memory from `new`, freed
                        # when the constructor throws (the game's operator delete or a library's own)
                        slot = self.eh_state_slot + 4 + int(o["at"], 16)
                        free = int(o["calls"], 16)
                        if self.eh_hints is not None and slot in self.eh_new_slots and self.eh_new_slots[slot] != free:
                            self.eh_hints.add("new_layout")
                        if self.eh_new_layout and isinstance(o.get("back_to"), int):
                            self.eh_free_at.setdefault((slot, o["back_to"]), set()).add(free)
                        self.eh_new_slots[slot] = free
                    if o.get("kind") == "delete" and "at" in o and "member" not in o and "calls" in o:
                        # `x = new T(args)` whose constructor may throw: the pointer waits in this slot
                        # while the constructor runs, and the clean-up frees it with `calls` (operator
                        # delete). No class operator new/delete is declared for these (issue #435 3.1).
                        slot = self.eh_state_slot + 4 + int(o["at"], 16)
                        self.eh_deletes.setdefault(slot, []).append(o)
                    if self.cdtor and o.get("kind") == "pointer" and not o.get("then"):
                        self.eh_ptr_slot = self.eh_state_slot + 4 + int(o["at"], 16)
                        if "member" in o:
                            self.eh_members[int(o["member"])] = dict(o, built=False)
                        else:
                            self.eh_base = dict(o)
        elif tag == "restore_load":
            self.set_reg(x.ops[0].parent, Unknown(x.ops[0].parent))
        return True

    def eh_set_state(self, new: int) -> None:
        """The frame's state changes. A local object that comes to life here without a constructor call on
        it has an inline constructor: the call just made is that constructor's body, and its destructor,
        whose own copy in the game only jumps on, is a call of that function (a scope guard:
        `Guard g(5);` for `Push(5); ... Pop();`)."""
        prev = self.eh_state
        self.eh_state = new
        if self.cdtor == "ctor" and getattr(self, "base_stores", False) and self.base is not None \
                and "stores" not in self.base:
            # plain stores between the base constructor's call and the moment the base counts as built are
            # the base constructor's own: an inline constructor that calls on and then sets its members
            self.flush()
            k = next((i for i, st in enumerate(self.stmts) if isinstance(st, SInit) and st.off is None), None)
            tail = self.stmts[k + 1:] if k is not None else []
            if tail and all(isinstance(st, SAssign) and st.op == "=" and type(st.lhs) is Field for st in tail):
                self.base["stores"] = [(st.lhs, st.rhs) for st in tail]
                del self.stmts[k + 1:]
                self.stmts[k].args = list(self.stmts[k].args) + [rhs for _l, rhs in self.base["stores"]]
            else:
                self.base["stores"] = []
        if getattr(self, "eh_inline_ctor", False) and self.cdtor == "ctor":
            # the block since the previous state change built the member whose state this is, with no
            # construction call on it: its constructor is inline, and the block is that constructor's body
            self._eh_extract_member_ctor(new, prev)
        if (getattr(self, "eh_member_decl", False) or getattr(self, "eh_inline_ctor", False)) \
                and self.cdtor == "ctor":
            # a pointer member coming to life at this state without a construction call on it reaching
            # cdtor_call (its constructor is inline, or the call was through a register): the record
            # declares it, so the layout holds it as an object with a destructor and the compiler
            # writes the state. Body stores to its first word stay stores (see cdtor_inits).
            for off, o in self.eh_members.items():
                if not o.get("built") and o.get("state") == new and "calls" in o:
                    o["built"] = True
                    self.eh_declared.add(off)
                    self._member_class(off, int(o["calls"], 16), None, [])
        for name, o in self.eh_local.items():
            if o["built"] or o.get("state") != new or o["slot"] >= 0 or o["varname"] in self.local_addr:
                continue
            code = game_bytes(getattr(self, "game", ""), int(o["calls"], 16), 5)
            if not code or code[0] != 0xE9:
                continue
            tail = (int(o["calls"], 16) + 5 + struct.unpack_from("<i", code, 1)[0]) & 0xFFFFFFFF
            idx = None
            for k in range(len(self.stmts) - 1, -1, -1):
                st = self.stmts[k]
                if isinstance(st, SComment) or (isinstance(st, SAssign) and isinstance(st.lhs, Var)):
                    continue
                idx = k
                break
            if idx is None:
                continue
            last = self.stmts[idx]
            if not (isinstance(last, SDef) and isinstance(last.value, Call) and last.value.callee.kind == "func"
                    and last.value.obj is None):
                continue
            if any(isinstance(e, Temp) and e.d is last
                   for st in self.stmts[idx + 1:] if isinstance(st, SAssign)
                   for e0 in st.exprs() for e in walk(e0)):
                continue
            self.flush()
            self.stmts.remove(last)
            call = last.value
            o["built"] = True
            o["tail"] = f"sub_{tail:08X}"
            dtor = int(o["calls"], 16)
            cls = f"Class_{dtor:08X}"
            t = self.eh_types.setdefault(cls, {"ns": [], "named": False, "dtor": dtor, "ctors": {}, "size": 0, "aka": ""})
            t["guard"] = (call.callee.name, o["tail"])
            t["ctors"].setdefault(len(call.args), (None, ["double" if a.t(self) in ("float", "double") else "int"
                                                           for a in call.args]))
            self.callee(o["tail"], "func").note_args([])
            o["type"] = cls
            o["var"] = o["varname"]
            self.stmts.append(SCtor(o, o["var"], call.args))
            if self.reg.get("eax") is not None and isinstance(self.reg["eax"], Temp) and self.reg["eax"].d is last:
                self.reg["eax"] = None
        if getattr(self, "eh_inline_ctor", False):
            self.eh_seg_prefix = list(self.stmts)   # the next segment starts after everything so far

    def _eh_segment(self):
        """(prefix, segment): the statements since the previous state change, when the statements before
        them are still exactly those the snapshot at that change recorded (identity-wise)."""
        pre = getattr(self, "eh_seg_prefix", [])
        if len(self.stmts) < len(pre) or any(a is not b for a, b in zip(self.stmts, pre)):
            return None
        return pre, self.stmts[len(pre):]

    def _eh_extract_member_ctor(self, new: int, prev: int) -> None:
        """Move the block since the previous state change into a synthetic inline constructor of the
        member whose state the change sets (the eh_inline_ctor reading). Only a block that provably
        builds that one member moves: plain stores and free calls on its fields, temporaries defined
        and used inside the block, and jumps that stay inside it. Anything else is left exactly as it
        was (the caller then applies the eh_member_decl marking)."""
        cands = [off for off, o in self.eh_members.items()
                 if not o.get("built") and o.get("state") == new and "calls" in o]
        if len(cands) != 1:
            return
        off = cands[0]
        o = self.eh_members[off]
        dtor = int(o["calls"], 16)
        _ns, cls, _named, _aka = eh_class(getattr(self, "game", ""), None, dtor,
                                          getattr(self, "real_ctors", False))
        existing = self.eh_types.get(cls)
        if existing and (existing.get("ctors") or existing.get("inline_body_raw") is not None
                         or existing.get("guard") or existing.get("inner")):
            return                      # the class is already written some other way; do not rewrite it
        self.flush()
        got = self._eh_segment()
        if not got:
            return
        pre, seg = got
        if not seg:
            return
        bound = min([x for x in self.eh_members if x > off], default=None)
        defs = {id(st) for st in seg if isinstance(st, SDef)}
        labels = {st.name for st in seg if isinstance(st, SLabel)}
        for st in pre:                  # nothing before the block may jump into it
            if isinstance(st, (SIf, SGoto)) and st.label in labels:
                return

        def nodes():
            for st in seg:
                for e0 in st.exprs():
                    stack = [e0]
                    while stack:
                        e = stack.pop()
                        yield e
                        if isinstance(e, BitField):
                            stack.append(e.whole)
                        stack.extend(e.kids())

        builds = False
        fields_abs: Dict[int, Tuple[str, int]] = {}
        for st in seg:
            if not isinstance(st, (SDef, SAssign, SIf, SGoto, SLabel, SComment)):
                return
            if isinstance(st, SAssign):
                if type(st.lhs) is not Field:
                    return
                builds = True
            if isinstance(st, (SIf, SGoto)) and st.label not in labels:
                return
        for e in nodes():
            if isinstance(e, (Field, FieldAddr)):
                if e.off < off or (bound is not None and e.off >= bound):
                    return
                if isinstance(e, Field):
                    f = self.fields.get(e.off)
                    if f and f["kind"].startswith("obj:"):
                        return
                    fields_abs[e.off] = (f["kind"], f["size"]) if f else (e.kind, e.size)
            elif isinstance(e, Temp):
                if id(e.d) not in defs:
                    return
            elif isinstance(e, Call):
                if isinstance(e, NewExpr):
                    return
                if e.obj is not None and not (isinstance(e.obj, Temp) and id(e.obj.d) in defs):
                    return
            elif isinstance(e, (Var, Arg, Local, This, Unknown, FSW, Deref, AddrOf)):
                return                  # the block reads the outer function, not just the member
        if not builds or not fields_abs:
            return
        orig_field = self.fields.get(off)
        block = copy.deepcopy(seg)
        for st in block:                # the member's fields, relative to the member
            for e0 in st.exprs():
                stack = [e0]
                while stack:
                    e = stack.pop()
                    if isinstance(e, (Field, FieldAddr)):
                        e.off -= off
                    if isinstance(e, BitField):
                        stack.append(e.whole)
                    stack.extend(e.kids())
        del self.stmts[len(pre):]
        o["built"] = True
        self.eh_declared.add(off)
        self._member_class(off, dtor, None, [])
        t = self.eh_types[cls]
        t["size"] = 0                   # finalized in finish_eh_inline_ctors, when every field is known
        t["member_off"] = off
        t["inline_fields"] = {a - off: ks for a, ks in fields_abs.items()}
        t["inline_abs_fields"] = set(fields_abs)
        t["inline_body_raw"] = block
        set_base = False
        if self.base is None and self.eh_base and "calls" in self.eh_base \
                and self.eh_base.get("state") == prev and self.has_vptr:
            # the frame's base object came to life at the previous state and no call constructed it:
            # it is declared from the record alone, as a class with only a virtual destructor
            self.base = {"ctor": None, "dtor": int(self.eh_base["calls"], 16), "types": []}
            self.eh_base_record = True
            set_base = True
        self.eh_inline.append({"off": off, "cls": cls, "member": o, "orig": list(seg),
                               "defs": [st for st in seg if isinstance(st, SDef)], "labels": labels,
                               "anchor": pre[-1] if pre else None, "orig_field": orig_field,
                               "set_base": set_base})

    def finish_eh_inline_ctors(self) -> None:
        """At the end of the lift: an extracted block moves only if nothing outside it uses its
        temporaries or jumps to its labels. One that fails is put back where it was, and the member
        falls back to the record-driven declaration (declare_eh_members). Sizes are finalized here:
        a member runs to the next EH member or outer field that is not inside an extracted block."""
        if not getattr(self, "eh_inline", None):
            return
        ext_temps: Set[int] = set()
        ext_jumps: Set[str] = set()
        for st in self.stmts:
            for e0 in st.exprs():
                for e in walk(e0):
                    if isinstance(e, Temp):
                        ext_temps.add(id(e.d))
            if isinstance(st, (SIf, SGoto)):
                ext_jumps.add(st.label)
        for rec in list(reversed(self.eh_inline)):
            if any(id(d) in ext_temps for d in rec["defs"]) or (rec["labels"] & ext_jumps):
                at = 0
                if rec["anchor"] is not None:
                    for k, st in enumerate(self.stmts):
                        if st is rec["anchor"]:
                            at = k + 1
                            break
                self.stmts[at:at] = rec["orig"]
                rec["member"]["built"] = False
                self.eh_declared.discard(rec["off"])
                if rec["orig_field"] is not None:
                    self.fields[rec["off"]] = rec["orig_field"]
                else:
                    self.fields.pop(rec["off"], None)
                t = self.eh_types.get(rec["cls"])
                if t is not None:
                    for kk in ("inline_fields", "inline_abs_fields", "inline_body_raw",
                               "inline_body", "member_off"):
                        t.pop(kk, None)
                    t["size"] = 0
                if rec.get("set_base") and self.eh_base_record and not any(
                        r is not rec and r.get("set_base") for r in self.eh_inline):
                    self.base = None
                    self.eh_base_record = False
                self.eh_inline.remove(rec)
                continue
            t = self.eh_types[rec["cls"]]
            block = t.pop("inline_body_raw")
            inline_temps(block)
            t["inline_body"] = structure(block)
        captured: Set[int] = set()
        for rec in self.eh_inline:
            captured |= self.eh_types[rec["cls"]].get("inline_abs_fields", set())
        for rec in self.eh_inline:
            t = self.eh_types[rec["cls"]]
            cand = [x for x in self.eh_members if x > rec["off"]]
            cand += [x for x in self.fields if x > rec["off"] and x not in captured]
            if cand:
                size = min(cand) - rec["off"]
            else:
                end = max((rel + sz for rel, (_k, sz) in t["inline_fields"].items()), default=4)
                size = max(4, end)
            t["size"] = size
            self.fields[rec["off"]] = {"size": size, "kind": "obj:" + rec["cls"]}

    def eh_guard_end(self, x: Insn) -> bool:
        """Whether this call is the inline destructor of a scope guard: the function its destructor jumps to,
        called once the frame's state has left the guard's."""
        for name, o in self.eh_local.items():
            if o.get("tail") and x.ext == o["tail"] and self.eh_state < o["state"] and not o.get("ended"):
                if self.eh_slot_reuse:
                    o["ended"] = True
                self.stmts.append(SScopeEnd(o, o["varname"]))
                self._after_hidden_call()
                return True
        return False

    def _eh_addr_key(self, e: E) -> str:
        """The eh_local key for `&local` / `&arg` ("" when e is not the address of one)."""
        if isinstance(e, AddrOf) and isinstance(e.e, Local) and e.e.name in self.eh_local:
            return e.e.name
        if isinstance(e, AddrOf) and isinstance(e.e, Arg) and f"a{e.e.i}" in self.eh_local:
            return f"a{e.e.i}"
        return ""

    def _eh_var_local(self, var_name: str) -> Tuple[str, Optional[int]]:
        """(eh_local key, stmt index) when `var_name` was last set to `&eh_local` with nothing that
        could clobber it since (issue #435 3.1 prototype): `r_ecx = (int)&local_10; call Ctor`.
        The scan stops at labels/blocks/branches and at any earlier call, and at a reassignment of
        the same variable to anything else."""
        for k in range(len(self.stmts) - 1, -1, -1):
            st = self.stmts[k]
            if isinstance(st, SAssign) and isinstance(st.lhs, Var) and st.lhs.name == var_name:
                if st.op == "=":
                    return self._eh_addr_key(st.rhs), k
                return "", None
            if isinstance(st, (SLabel, SCase, SBlock, SIf, SGoto, SRet, SCtor, SScopeEnd, SInit)):
                return "", None
            if isinstance(st, SDef) and isinstance(st.value, Call):
                return "", None
        return "", None

    def eh_local_name(self, obj: E, to: Optional[int] = None) -> str:
        """Resolve the argument's address to its live frame object. A destructor identifies its
        own object. Between lifetimes a constructor belongs to the next unbuilt state."""
        base = self._eh_addr_key(obj)
        if not base and isinstance(obj, Var):
            base = self._eh_var_local(obj.name)[0]
        if not base or not self.eh_slot_reuse:
            return base
        entries = [(k, o) for k, o in self.eh_local.items() if o["varname"] == base]
        live = [(k, o) for k, o in entries if o["built"] and not o.get("ended")]
        if to is not None:
            unbuilt = [(k, o) for k, o in entries if not o["built"]]
            for k, o in live + unbuilt:
                if int(o["calls"], 16) == to:
                    return k
            if not live and unbuilt:
                return next((k for k, o in unbuilt if o["state"] == self.eh_state), unbuilt[0][0])
        if live:
            return live[-1][0]
        return next((k for k, o in reversed(entries) if o["built"]), base)

    def _eh_var_foldable(self, obj: E) -> bool:
        """Whether a call on Var obj may fold: its `&local` assignment is the last thing that set it
        and nothing since has read the variable (so dropping the assignment cannot strand a use, and
        leaving it would read the object before its declaration)."""
        if not isinstance(obj, Var):
            return True
        _key, k = self._eh_var_local(obj.name)
        if k is None:
            return False
        for st in self.stmts[k + 1:]:
            for e0 in st.exprs():
                if any(isinstance(e, Var) and e.name == obj.name for e in walk(e0)):
                    return False
        return True

    def _eh_var_alloc_stmt(self, var_name: str) -> Optional[S]:
        """The statement that allocated the value a register variable now holds, when it is
        `r_x = Alloc(n)` possibly through `r_y = r_x` copies with no barrier since (issue #435 3.1):
        the allocation result stored into a delete object's slot to feed the exception clean-up.
        None: the variable was set to anything else, or a label/block/call intervenes."""
        cur = var_name
        for k in range(len(self.stmts) - 1, -1, -1):
            st = self.stmts[k]
            if isinstance(st, SAssign) and isinstance(st.lhs, Var) and st.lhs.name == cur:
                if st.op != "=":
                    return None
                if isinstance(st.rhs, Call):
                    return st
                if isinstance(st.rhs, Var):
                    cur = st.rhs.name
                    continue
                if isinstance(st.rhs, Temp) and isinstance(st.rhs.d, SDef):
                    # `r_eax = t1` where t1 is the allocation: the SDef is the allocation statement
                    if isinstance(st.rhs.d.value, Call):
                        return st.rhs.d
                    if isinstance(st.rhs.d.value, Var):
                        cur = st.rhs.d.value.name
                        continue
                return None
            if isinstance(st, (SLabel, SCase, SBlock, SIf, SGoto, SRet, SCtor, SScopeEnd, SInit)):
                return None
            if isinstance(st, SDef) and isinstance(st.value, Call):
                return None
        return None

    def _eh_drop_var_addr(self, obj: E) -> None:
        """Drop the `r_ecx = (int)&local_10;` behind a folded constructor/destructor call on r_ecx."""
        if isinstance(obj, Var):
            _key, k = self._eh_var_local(obj.name)
            if k is not None:
                del self.stmts[k]

    def eh_by_value(self, o: dict, n: int) -> None:
        if o.get("built"):
            return
        o["built"] = True
        o["by_value"] = True
        dtor = int(o["calls"], 16)
        _ns, cls, _named, aka = eh_class(getattr(self, "game", ""), None, dtor)
        self.eh_types.setdefault(cls, {"ns": [], "named": False, "dtor": dtor, "ctors": {}, "size": 0, "aka": aka})
        self.eh_types[cls]["by_value"] = True
        o["type"] = cls
        self.eh_args[n] = o
        self.arg_types[n] = "obj:" + cls

    def eh_local_call(self, x: Insn, obj: E, args: List[E], free: bool = False) -> Optional[bool]:
        """A local's constructor introduces its declaration, its destructor ends the scope.
        The slot-reuse reading also accepts an explicit address as the first argument of a
        construction call. Ordinary free calls on a live object stay visible."""
        m = re.fullmatch(r"sub_([0-9A-Fa-f]{8})", x.ext or "")
        to = int(m.group(1), 16) if m else None
        name = self.eh_local_name(obj, to)
        if not name:
            return None
        o = self.eh_local[name]
        vn = o["varname"]
        dtor = int(o["calls"], 16)
        if free and (not vn.startswith("local_") or o["built"] or to in (None, dtor)):
            return None
        if o["built"] and (to != dtor or o.get("ended")):
            return None
        if not self._eh_var_foldable(obj):
            return None
        self.flush()
        if not o["built"] and not vn.startswith("local_") and (to == dtor or self.eh_state >= o["state"]):
            # Alive before any constructor ran here: the caller built it. A class passed by value.
            self.eh_by_value(o, int(vn[1:]))
            if to != dtor:
                return None
        if not o["built"]:
            if to == dtor or to is None:
                return None
            o["built"] = True
            ns, cls, named, aka = eh_class(getattr(self, "game", ""), to, dtor, getattr(self, "real_ctors", False))
            t = self.eh_types.setdefault(cls, {"ns": ns, "named": named, "dtor": dtor, "ctors": {}, "size": 0,
                                               "aka": aka})
            t["ctors"].setdefault(len(args), (to, ["double" if a.t(self) in ("float", "double") else "int" for a in args]))
            o["type"] = cls
            o["var"] = vn if vn.startswith("local_") else f"local_{vn}"
            self._eh_drop_var_addr(obj)
            self.stmts.append(SCtor(o, o["var"], args))
        else:
            self._eh_drop_var_addr(obj)
            if self.eh_slot_reuse:
                o["ended"] = True
            self.stmts.append(SScopeEnd(o, vn))
        self._after_hidden_call()
        return True

    def _after_hidden_call(self) -> None:
        self.calls_made += 1
        self.last_call = None
        self.ecx_set = False
        for r in ("eax", "ecx", "edx"):
            if r not in self.vars:
                self.reg[r] = None
            else:
                self.var_val[r] = None

    def _member_class(self, off: int, dtor: int, ctor: Optional[int], args: List[E]) -> str:
        _ns, cls, named, aka = eh_class(getattr(self, "game", ""), ctor, dtor, getattr(self, "real_ctors", False))
        t = self.eh_types.setdefault(cls, {"ns": [], "named": named, "dtor": dtor, "ctors": {}, "size": 0, "aka": aka})
        if ctor is not None:
            t["ctors"].setdefault(len(args), (ctor, ["double" if a.t(self) in ("float", "double") else "int" for a in args]))
        self.fields[off] = {"size": 1, "kind": "obj:" + cls}
        return cls

    def declare_eh_members(self) -> None:
        """The eh_member_decl reading, record-driven part: members the frame lists that no construction
        call reached and no state store announced (0x0051F010: the state is never stored to) are declared
        anyway, as objects with a destructor at their offset."""
        if not (getattr(self, "eh_member_decl", False) or getattr(self, "eh_inline_ctor", False)) \
                or self.cdtor != "ctor":
            return
        for off, o in list(self.eh_members.items()):
            if not o.get("built") and "calls" in o:
                o["built"] = True
                self.eh_declared.add(off)
                self._member_class(off, int(o["calls"], 16), None, [])

    def cdtor_call(self, x: Insn, obj: E, args: List[E]) -> bool:
        """In a constructor or destructor with an exception frame: the calls that build or destroy the base
        class and the members with destructors are the compiler's, made from the class's declaration."""
        m = re.fullmatch(r"sub_([0-9A-Fa-f]{8})", x.ext or "")
        if not m:
            return False
        to = int(m.group(1), 16)
        ends = {int(o["calls"], 16) for o in list(self.eh_members.values()) + ([self.eh_base] if self.eh_base else [])
                if "calls" in o}
        if self.cdtor == "ctor":
            if isinstance(obj, This) and self.base is None and not self.own_vt and not self.sub_calls \
                    and not self.stmts_real():
                # the first thing a constructor does: its base class's constructor
                self.flush()
                bd = int(self.eh_base["calls"], 16) if self.eh_base and "calls" in self.eh_base else None
                self.base = {"ctor": to, "dtor": bd,
                             "types": ["double" if a.t(self) in ("float", "double") else "int" for a in args]}
                self.stmts.append(SInit(None, args))
                self.sub_calls += 1
                self._after_hidden_call()
                return True
            if getattr(self, "ctor_inits", False) and isinstance(obj, FieldAddr) and obj.off not in self.eh_members \
                    and obj.off not in self.ctor_members and not self.body_started():
                # read as a member's constructor (the member has no destructor the frame knows of): an entry
                # of the initializer list, so the plain stores before it are entries too
                self.flush()
                cls = f"Class_{to:08X}"
                t = self.eh_types.setdefault(cls, {"ns": [], "named": True, "dtor": None, "ctors": {}, "size": 0, "aka": ""})
                t["ctors"].setdefault(len(args), (to, ["double" if a.t(self) in ("float", "double") else "int" for a in args]))
                self.fields[obj.off] = {"size": 1, "kind": "obj:" + cls}
                self.ctor_members.add(obj.off)
                self.stmts.append(SInit(obj.off, args))
                self._after_hidden_call()
                return True
            if isinstance(obj, FieldAddr) and obj.off in self.eh_members and not self.eh_members[obj.off]["built"]:
                o = self.eh_members[obj.off]
                if to == int(o["calls"], 16):
                    return False
                self.flush()
                o["built"] = True
                self._member_class(obj.off, int(o["calls"], 16), to, args)
                self.stmts.append(SInit(obj.off, args))
                self.sub_calls += 1
                self._after_hidden_call()
                return True
            return False
        if args:
            return False
        if isinstance(obj, FieldAddr) and (to in ends or not self.own_vt) and obj.off > 0:
            self.flush()
            known = self.eh_members.get(obj.off)
            outer = int(known["calls"], 16) if known and "calls" in known else to
            if outer != to:
                # the frame destroys this member through another function than the one called here: the
                # member's destructor is written in its class (the frame calls its own copy of it), and what
                # is called here destroys the member's first member
                self._member_class(obj.off, to, None, [])
                cls = self._member_class(obj.off, outer, None, [])
                self.eh_types[cls]["inner"] = f"Class_{to:08X}"
            else:
                self._member_class(obj.off, to, None, [])
            self.sub_calls += 1
            self._after_hidden_call()
            return True
        if isinstance(obj, This) and self.eh_base and to == int(self.eh_base.get("calls", "0"), 16):
            self.flush()
            self.base = {"ctor": None, "dtor": to, "types": []}
            self.sub_calls += 1
            self._after_hidden_call()
            return True
        return False

    def body_started(self) -> bool:
        """Whether something that cannot be an initializer has been written: not a construction, not a plain
        member store."""
        return any(not isinstance(st, (SInit, SComment)) and not (isinstance(st, SAssign) and st.op == "=" and type(st.lhs) is Field)
                   and not (isinstance(st, SDef) and not isinstance(st.value, Call)) for st in self.stmts)

    def stmts_real(self) -> bool:
        """Whether anything but an initializer has been written so far."""
        return any(not isinstance(st, (SInit, SComment)) and not (isinstance(st, SDef) and not isinstance(st.value, Call))
                   for st in self.stmts)

    def do_push(self, x: Insn) -> bool:
        op = x.ops[0]
        # Saving a callee-saved register it has not touched yet is the prologue, not an argument.
        if isinstance(op, Reg) and op.size == 4 and op.parent in ("ebx", "ebp", "esi", "edi") \
                and op.parent not in self.written and op.parent not in self.saved:
            self.saved.add(op.parent)
            self.depth += 4
            return True
        if isinstance(op, Reg) and op.parent == "ecx" and self.i in (0, self.eh_first):
            self.depth += 4                                  # push ecx first thing: room for a 4-byte local
            if -self.depth != self.eh_ptr_slot and -self.depth not in self.eh_new_slots:
                self.locals.setdefault(f"local_{self.depth:X}", "int")
            return True
        if isinstance(op, Imm) and not op.sym:
            v: E = Num(s32(op.value))
        else:
            v = self.value(op)
        if v is None:
            return False
        if isinstance(op, Reg) and op.size == 4:
            # mov cx, word ptr [x]; push ecx: only the low part was loaded, so the parameter is that narrow
            # (a short or a char argument; one taken as int would be loaded with movsx / movzx)
            for k in range(self.i - 1, max(-1, self.i - 12), -1):
                y = self.insns[k]
                if op.parent in reads_writes(y, False)[1]:
                    if y.mn == "mov" and isinstance(y.ops[0], Reg) and y.ops[0].size in (1, 2) \
                            and not y.ops[0].high and isinstance(y.ops[1], Mem):
                        t = v.t(self)
                        if t in ("short", "ushort", "char", "uchar", "bool"):
                            self.narrow_push[id(v)] = (v, t)
                    break
        if isinstance(op, Reg) and op.parent == "ecx":
            self.ecx_set = False
        self.depth += 4
        self.pushes.append((-self.depth, v))
        return True

    def do_esp(self, x: Insn) -> bool:
        mn, ops = x.mn, x.ops
        if mn in ("sub", "add") and isinstance(ops[1], Imm):
            n = s32(ops[1].value)
            if mn == "sub":
                if not self.prologue and (self.pushes or self.calls_made or (self.temp_esp and self.locals)):
                    if self.temp_esp and n >= 4 and self.depth + n > 0:
                        self.temp_bases.append(self.depth + n)
                    for _ in range(n // 4):
                        self.depth += 4
                        self.pushes.append((-self.depth, Num(0)))
                    self.depth += n % 4
                else:
                    if self.frame_layout and self.frame_top is None and n > 0:
                        self.frame_top = self.depth
                    self.depth += n
                    self.local_size += n
                return True
            self.depth -= n
            while self.pushes and self.pushes[-1][0] < -self.depth:
                self.pushes.pop()
            return True
        if mn == "and":
            self.stack_ok = False
            self.note("the stack is realigned (and esp); stack variables are left as TODOs")
            return True
        if mn == "mov" and isinstance(ops[1], Reg) and ops[1].parent == "ebp" and self.frame is not None:
            self.depth = self.frame
            return True
        return False

    def do_arith(self, x: Insn) -> bool:
        mn, ops = x.mn, x.ops
        dst = ops[0]
        negated, self.negated = self.negated, None
        if mn == "sbb":
            # neg x; sbb r, r  ->  r = (x != 0) ? -1 : 0
            if negated and isinstance(dst, Reg) and isinstance(ops[1], Reg) and dst.name == ops[1].name \
                    and dst.size == 4 and negated[0] == dst.parent:
                v = negated[1]
                c = Cmp("!=", v.a, v.b) if isinstance(v, Bin) and v.op == "-" else Cmp("!=", v, Num(0))
                self.flags = None
                return self.store(dst, BoolMask(c))
            return False
        if mn == "adc":
            return False
        if mn in ("inc", "neg") and isinstance(dst, Reg) and dst.size == 4 and isinstance(self.reg.get(dst.parent), BoolMask):
            c = self.reg[dst.parent].c
            c.explicit = True
            self.flags = None
            return self.store(dst, c.neg() if mn == "inc" else c)
        if mn in ("inc", "dec"):
            src: E = Num(1)
            op = "+" if mn == "inc" else "-"
        elif mn in ("neg", "not"):
            cur = self.value(dst)
            if cur is None:
                return False
            if mn == "neg" and isinstance(dst, Reg) and not dst.high:
                self.negated = (dst.parent, cur)
            new: E = Un("-" if mn == "neg" else "~", cur)
            self.flags = ("res", new)
            if isinstance(dst, Mem):
                return self.store(dst, new)
            return self.store(dst, new)
        else:
            if mn == "imul" and len(ops) == 3:
                a, b = self.value(ops[1]), self.value(ops[2])
                if a is None or b is None:
                    return False
                return self.store(dst, Bin("*", a, b))
            if mn == "imul" and len(ops) == 1:
                return False
            s = self.value(ops[1]) if len(ops) > 1 else None
            if s is None:
                return False
            src, op = s, ARITH[mn]
        if isinstance(dst, Mem):
            lhs = self.mem(dst, self.kind_for(dst.size, mn == "sar"))
            if lhs is None:
                return False
            self.flush()
            if mn in ("and",) and isinstance(src, Num) and src.v == 0:
                self.stmts.append(SAssign(lhs, Num(0)))
            else:
                self.stmts.append(SAssign(lhs, src, op + "="))
            self.flags = ("res", lhs)
            return True
        cur = self.value(dst)
        if cur is None:
            return False
        if mn == "sub":
            self.flags = ("cmp", cur, src)
        if mn == "shr" and not isinstance(cur, Num):
            cur = Cast("uint", cur) if cur.t(self) == "int" else cur
        new = Bin(op, cur, src)
        if mn == "and" and isinstance(src, Num) and src.v == 0:
            new = Num(0)
        if mn == "and" and isinstance(src, Num) and src.v == 1 and isinstance(dst, Reg) and dst.size == 1:
            inner, bit = cur, 0
            while isinstance(inner, Cast):
                inner = inner.a
            if isinstance(inner, Bin) and inner.op == ">>" and isinstance(inner.b, Num) and 0 < inner.b.v < 8:
                inner, bit = inner.a, inner.b.v
            while isinstance(inner, Cast):
                inner = inner.a
            if isinstance(inner, Temp) and isinstance(inner.d.value, Field):
                inner = inner.d.value
            if isinstance(inner, Field) and inner.size == 1:
                self.bits.setdefault(inner.off, set()).add(bit)
                new = BitField(new, inner.off, bit)
        if mn != "sub":
            self.flags = ("res", new)
        if isinstance(dst, Reg) and dst.parent in self.vars:
            if getattr(self, "reg_update", False) and dst.size == 4:
                if mn in ("add", "sub", "inc", "dec") and isinstance(src, Num) \
                        and self._defer_offset(dst.parent, src.v if op == "+" else -src.v):
                    value = self.reg[dst.parent]
                    self.flags = ("subv", value, src) if mn == "sub" else ("res", value)
                    return True
                if isinstance(self.reg.get(dst.parent), Bin):
                    self.flush()
                    return self.store(dst, new)
            self.flush()
            self.snap_pushes("r_" + dst.parent)
            self.stmts.append(SAssign(Var("r_" + dst.parent), src, op + "="))
            if mn != "sub":
                self.flags = ("res", Var("r_" + dst.parent))
            else:
                # The register now holds the difference: `sub ebx, 1; jne` tests the new value against 0,
                # and a signed jump compares the old one (the new plus what was taken off) with src.
                self.flags = ("subv", Var("r_" + dst.parent), src)
            return True
        return self.store(dst, new)

    def cond(self, op: str) -> Optional[E]:
        f = self.flags
        if f is None:
            return None
        if f[0] == "fpu":
            return self.fpu_cond(op, f[1], f[2])
        if f[0] == "subv":
            if op in ("==", "!="):
                return Cmp(op, f[1], Num(0))
            f = ("cmp", Bin("+", f[1], f[2]), f[2])
        if op in ("p", "np"):
            return None
        if f[0] == "cmpf":                                   # comiss sets the flags an unsigned compare does
            if op in ("s", "ns"):
                return None
            return Cmp(op[1:] if op.startswith("u") else op, f[1], f[2])
        if f[0] == "cmp":
            a, b = f[1], f[2]
        else:
            a, b = f[1], Num(0)
        if op == "s":
            return Cmp("<", a, Num(0))
        if op == "ns":
            return Cmp(">=", a, Num(0))
        uns = op.startswith("u")
        o = op[1:] if uns else op
        if not uns and o in ("<", "<=", ">", ">="):
            # A signed test of a byte or word member (cmp word ptr [ecx+8], 0; jle): the member is signed.
            for e in (a, b):
                if isinstance(e, Field) and e.kind in ("ushort", "uchar") and e.off in self.fields \
                        and self.fields[e.off].get("kind") == e.kind:
                    e.kind = self.fields[e.off]["kind"] = {"ushort": "short", "uchar": "char"}[e.kind]
        # An unsigned `> 0` / `<= 0` (test eax, eax; ja / jbe) stays one: the compiler writes `!= 0` as
        # jne / je, so the source had `n > 0` with n unsigned (a count, a size).
        return Cmp(o, a, b, uns and o not in ("==", "!="))

    def fpu_cond(self, op: str, mask: int, fsw: "FSW") -> Optional[E]:
        a, b = fsw.a, fsw.b
        # (operator, written negated): je/jne go with `>` / `>=`, jp/jnp with `<=` / `<` (see Cmp.fnot).
        pair = {0x41: {"==": (">", False), "!=": (">", True), "np": ("<=", False), "p": ("<=", True)},
                0x45: {"==": (">", False), "!=": (">", True), "np": ("<=", False), "p": ("<=", True)},
                0x05: {"==": (">=", False), "!=": (">=", True), "np": ("<", False), "p": ("<", True)}}
        if mask in pair:
            got = pair[mask].get(op)
            if not got:
                return None
            c = Cmp(got[0], a, b)
            c.fpu, c.fnot = True, got[1]
            return c
        table = {0x01: {"==": ">=", "!=": "<"},
                 0x40: {"==": "!=", "!=": "==", "np": "!=", "p": "=="},
                 0x44: {"==": "!=", "p": "!=", "!=": "==", "np": "=="}}
        o = table.get(mask, {}).get(op)
        return Cmp(o, a, b) if o else None

    def do_jcc(self, x: Insn) -> bool:
        if x.branch is None or x.branch not in self.index:
            return False
        c = self.cond(JCC.get(x.mn, ""))
        if c is None:
            return False
        self.flush()
        self.stmts.append(SIf(c, f"L_{x.branch:02X}"))
        return True

    def _args_for_next(self, i: int, avail: int) -> bool:
        """Whether the pushes pending at the call at i are all the next call's: that call is followed by an
        `add esp` that takes off exactly them and the ones pushed between the two calls."""
        p = 0
        nx = self.insns[i + 1] if i + 1 < len(self.insns) else None
        if nx is None or nx.mn != "push" or not (isinstance(nx.ops[0], Reg) and nx.ops[0].name == "eax"):
            return False                          # the call's own result is what is pushed next
        for k in range(i + 1, min(i + 24, len(self.insns))):
            y = self.insns[k]
            if y.off in getattr(self, "targets", ()) or y.mn in ("ret", "retn", "pop") or y.mn.startswith("j"):
                return False
            if y.mn == "push":
                p += 1
            elif y.mn == "call":
                z = self.insns[k + 1] if k + 1 < len(self.insns) else None
                return (z is not None and z.mn == "add" and isinstance(z.ops[0], Reg) and z.ops[0].parent == "esp"
                        and isinstance(z.ops[1], Imm) and s32(z.ops[1].value) == 4 * (p + avail) and p > 0)
            elif any(isinstance(o, Reg) and o.parent == "esp" for o in y.ops[:1]):
                return False
        return False

    def _ecx_loaded_here(self) -> bool:
        """Whether ecx is loaded right before the call (`mov ecx, esi; call f`): a member function, whose plain
        `ret` says it takes no arguments, not a cdecl call that finds an object left in ecx (0x004B9980)."""
        i = self.i
        if i < 1:
            return False
        y = self.insns[i - 1]
        return y.mn in ("mov", "lea") and len(y.ops) == 2 and isinstance(y.ops[0], Reg) and y.ops[0].name == "ecx"

    def _feeds_next_this(self) -> bool:
        """Whether the call just made has its result read only by `mov ecx, eax` before another call."""
        i = self.i
        if i + 2 >= len(self.insns):
            return False
        mv, nx = self.insns[i + 1], self.insns[i + 2]
        targets = getattr(self, "targets", ())
        if (mv.mn == "mov" and len(mv.ops) == 2 and isinstance(mv.ops[0], Reg) and mv.ops[0].name == "ecx"
                and isinstance(mv.ops[1], Reg) and mv.ops[1].name == "eax" and nx.mn == "call"
                and mv.off not in targets and nx.off not in targets):
            return True
        # `call f; push eax; [push x; mov ecx, y;] call g`: f() is only an argument of g, `g(f(), ...)`
        # (0x005DEB50); a statement of its own would make the compiler push g's other arguments after it
        if not (mv.mn == "push" and isinstance(mv.ops[0], Reg) and mv.ops[0].name == "eax") or mv.off in targets:
            return False
        for y in self.insns[i + 2:i + 8]:
            if y.off in targets:
                return False
            if y.mn == "call":
                return True
            reads, writes = reads_writes(y, False)
            if "eax" in reads or "eax" in writes or y.mn not in ("push", "mov", "lea"):
                return False
        return False

    def _getter_then_method(self, i: int, avail: int) -> bool:
        """Whether the call at i takes none of the pending pushes because they are the arguments of the method
        called next on its result: `push 0; push 79h; call Get; mov ecx, eax; call Put` with Put's own
        `ret 8` taking exactly them (0x004F2A30, `Get()->Put(121, 0)`)."""
        if i + 2 >= len(self.insns):
            return False
        mv, nx = self.insns[i + 1], self.insns[i + 2]
        if not (mv.mn == "mov" and len(mv.ops) == 2 and isinstance(mv.ops[0], Reg) and mv.ops[0].name == "ecx"
                and isinstance(mv.ops[1], Reg) and mv.ops[1].name == "eax"):
            return False
        if nx.mn != "call" or nx.off in getattr(self, "targets", ()) or mv.off in getattr(self, "targets", ()):
            return False
        return callee_pops(getattr(self, "game", ""), nx.ext) == 4 * avail

    def _cleanup_covers(self, i: int, avail: int) -> bool:
        """Whether the next `add esp, K` takes off exactly the pushes pending now and the ones pushed before it:
        two cdecl calls sharing one clean-up, even with an object in ecx (0x004F22F0)."""
        p = 0
        for k, y in enumerate(self.insns[i + 1:], i + 1):
            if y.mn in ("ret", "retn", "pop") or y.mn.startswith("j"):
                return False
            if y.mn == "push":
                p += 1
            if y.mn == "add" and isinstance(y.ops[0], Reg) and y.ops[0].parent == "esp" and isinstance(y.ops[1], Imm):
                want = 4 * (avail + p)
                rest = [z.mn for z in self.insns[k + 1:k + 6]]
                if self.local_size and rest and all(m == "pop" for m in rest[:-1]) and rest[-1] in ("ret", "retn") \
                        or self.local_size and rest[:1] in (["ret"], ["retn"]):
                    want += self.local_size           # the frame goes with them (0x00671ED0: only the frame)
                return s32(y.ops[1].value) == want and p > 0
        return False

    def _later_cleanup(self, i: int) -> bool:
        """Whether an `add esp, N` that takes off at least the pushes now pending comes before the next ret."""
        need = 4 * len(self.pushes)
        for y in self.insns[i + 1:]:
            if y.mn in ("ret", "retn"):
                return False
            if y.mn == "add" and isinstance(y.ops[0], Reg) and y.ops[0].parent == "esp" and isinstance(y.ops[1], Imm):
                return s32(y.ops[1].value) >= need
        return False

    def args_for_call(self, x: Insn) -> Tuple[List[E], bool]:
        """The pushed arguments (first argument first) and whether the caller pops them (cdecl)."""
        i = self.i
        nxt = None
        for k in range(i + 1, min(i + 48, len(self.insns))):   # the clean-up can come after other work
            y = self.insns[k]
            if y.off in getattr(self, "targets", ()):
                break
            touches = y.mn in ("push", "pop", "call", "ret", "retn", "leave") or y.mn.startswith("j") or any(
                isinstance(o, Reg) and o.parent == "esp" for o in y.ops[:1])
            if touches:
                nxt = y
                i = k - 1
                break
        cleanup = None
        if nxt is not None and nxt.mn == "add" and isinstance(nxt.ops[0], Reg) and nxt.ops[0].parent == "esp" \
                and isinstance(nxt.ops[1], Imm):
            nbytes = s32(nxt.ops[1].value)
            if self.local_size and nbytes == self.local_size:
                cleanup = None                               # that is the frame going away, not arguments
            elif self.local_size and nbytes == self.local_size + 4 * len(self.pushes):
                cleanup = len(self.pushes)
            else:
                cleanup = nbytes // 4
        elif nxt is not None and nxt.mn == "pop" and isinstance(nxt.ops[0], Reg) and nxt.ops[0].parent in ("ecx", "edx", "eax"):
            k, cleanup = self.insns.index(nxt), 0
            while k < len(self.insns) and self.insns[k].mn == "pop" and isinstance(self.insns[k].ops[0], Reg) \
                    and self.insns[k].ops[0].parent in ("ecx", "edx", "eax") and cleanup < len(self.pushes):
                cleanup += 1
                k += 1
        # pushes an earlier cdecl call already took as its arguments stay on the stack until a later
        # `add esp` takes them off; they are not this call's
        kept = getattr(self, "used_pushes", [])          # kept alive, so their ids stay theirs
        used = {id(p) for p in kept}
        free = [p for p in self.pushes if id(p) not in used]
        avail = len(free)
        n = avail if cleanup is None else min(cleanup, avail)
        takes_kept = False
        if cleanup is None and avail:
            popped = callee_pops(getattr(self, "game", ""), x.ext)
            ecx = self.reg.get("ecx")
            method = self.ecx_set and ecx is not None and not isinstance(ecx, (Unknown, Num))
            if popped == 0 and self._getter_then_method(self.i, avail):
                pass                          # a getter: the pushes are the next method's (n = 0 below)
            elif popped == 0 and (not method or (self._cleanup_covers(self.i, avail) and not self._ecx_loaded_here())) \
                    and self._later_cleanup(self.i):
                # (a member function with a plain ret takes no arguments: it would pop them itself)
                cleanup = n = avail           # cdecl, its clean-up merged into a later `add esp`
                popped = None
            if popped is None and cleanup is None and self._args_for_next(self.i, avail):
                popped = 0                    # `push 0.5; push 1000.0; call [eax+9Ch]; push eax; call f; add esp, 0Ch`
            elif popped is None and cleanup is None:
                covers = self._cleanup_covers(self.i, avail)
                # A merged caller clean-up can cover arguments borrowed by a previous cdecl
                # call too. These slots count towards depth, but are not arguments here.
                if not covers and len(self.pushes) > avail and (self.eh_depth_fix or self.eh_hints is not None) \
                        and self._cleanup_covers(self.i, len(self.pushes)):
                    if self.eh_hints is not None:
                        self.eh_hints.add("depth")
                    covers = self.eh_depth_fix
                if covers and self._later_cleanup(self.i):
                    cleanup = n = avail
            if popped is not None:
                # The callee's ret N pops the top N bytes. When that exceeds the unused
                # pushes, try taking the remaining arguments from the kept slots too.
                if popped // 4 > avail and len(self.pushes) > avail:
                    if self.eh_hints is not None:
                        self.eh_hints.add("depth")
                    takes_kept = self.eh_depth_fix
                n = min(popped // 4, len(self.pushes) if takes_kept else avail)
        source = self.pushes if takes_kept else free
        taken = source[-n:] if n else []
        args = [e for _s, e in reversed(taken)]
        # a value pushed for a later call and read from memory was read before this call: give it a
        # temporary here, or the compiler reads it after the call (`push [esi+10h]; ... call Get; mov ecx, eax;
        # call Put`, 0x00510990)
        mine = {id(p) for p in taken} | used
        nx = self.insns[self.i + 1] if self.i + 1 < len(self.insns) else None
        if (nx is not None and nx.mn == "push" and isinstance(nx.ops[0], Reg) and nx.ops[0].parent == "eax") \
                or not taken or any(isinstance(e, Temp) and isinstance(e.d.value, Call) for _s, e in taken):
            if taken and any(id(p) not in mine and getattr(p[1], "impure", False) for p in self.pushes):
                # `t = A(); B(t)->M(m_x)`: m_x was read after A was called, so A stays a statement of its own
                # (0x0052CCB0); written in one expression the compiler reads m_x first
                for _s, e in taken:
                    if isinstance(e, Temp) and isinstance(e.d.value, Call):
                        e.d.keep = True
            # `f(g(), this, m_x)`: g() is an argument, read in order; and `Get()->Put(m_x)` with Get taking
            # nothing, or only a call's result, compiles with m_x read first anyway (0x0046A1C0, 0x0052CCB0)
            mine = {id(p) for p in self.pushes}
        for k, p in enumerate(self.pushes):
            s_, v = p
            if id(p) in mine or not getattr(v, "impure", False) or isinstance(v, (Temp, Var)):
                continue
            t = self.define(v)
            if id(v) in self.narrow_push:
                self.narrow_push[id(t)] = (t, self.narrow_push[id(v)][1])
            self.pushes[k] = (s_, t)
        if cleanup is None:                                  # the callee pops them
            gone = {id(p) for p in taken}
            self.pushes = [p for p in self.pushes if id(p) not in gone]
            if takes_kept:
                self.used_pushes = [p for p in kept if id(p) not in gone]
            self.depth -= 4 * n
        else:
            self.used_pushes = kept + list(taken)
        return args, cleanup is not None and n > 0

    def ecx_written_before(self, x: Insn) -> bool:
        """True when an instruction other than a call sets ecx above this call. A write below it (the
        `xor ecx, ecx` of a `setg`, the `mov ecx, eax` for a later method call) says nothing about what ecx
        holds here: 0x0055BDB0, 0x004950C0 and 0x005185C0 hand `this` on in their first call and use ecx
        afterwards."""
        at = self.index.get(x.off, 0)
        return any(k < at for k in self.ecx_explicit_at)

    def _known_zero(self, e: E) -> bool:
        """Prove zero along a straight-line copy chain, stopping at any branch or unknown write."""
        before = len(self.stmts)
        while True:
            while isinstance(e, Cast):
                e = e.a
            if isinstance(e, Num):
                return e.v == 0
            if isinstance(e, Temp):
                # A temporary captures a value at definition, before later writes to its inputs.
                for i in range(before - 1, -1, -1):
                    if self.stmts[i] is e.d:
                        e, before = e.d.value, i
                        break
                else:
                    return False
                continue
            if not isinstance(e, Var):
                return False
            for i in range(before - 1, -1, -1):
                st = self.stmts[i]
                if isinstance(st, (SLabel, SIf, SBlock, SGoto, SSwitch, SCase, SRet)):
                    return False
                if isinstance(st, SAssign) and isinstance(st.lhs, Var) and st.lhs.name == e.name:
                    if st.op != "=":
                        return False
                    e, before = st.rhs, i
                    break
            else:
                return False

    def _fresh_found(self) -> str:
        used = set(self.locals) | {s.name for s in self.stmts if isinstance(s, SDef)} \
            | {"r_" + r for r in self.vars} | {f"a{k}" for k in self.arg_types} | set(self.globals)
        name, n = "found", 2
        while name in used:
            name, n = f"found{n}", n + 1
        return name

    def _dyn_cast(self, args: List[E]) -> Optional[DynCast]:
        """A call to ___RTDynamicCast (0x007027CC) as `dynamic_cast<Target*>(source)`, or None to leave
        the raw call: the five arguments are (ptr, vfdelta 0, source descriptor, target descriptor,
        isReference 0), the class names read from the descriptors the pushes name. The source object
        is made a named local of its own statement before the cast (the look-up that produced it
        keeps its own statement too), which is what makes the compiler push the cast's arguments
        after the look-up, as the game does, instead of before it (issue #435 section 3.4)."""
        if getattr(self, "game", "") != "pc" or len(args) != 5:
            return None
        # A pointer cast with a nonzero subobject adjustment or reference flag would
        # change the call. Both values must be known, even when passed in registers.
        if not self._known_zero(args[1]) or not self._known_zero(args[4]):
            return None
        source = _rtti_class("pc", _descriptor_va(args[2]))
        target = _rtti_class("pc", _descriptor_va(args[3]))
        if source is None or target is None or source == target:
            return None
        own = "::".join(self.names["ns"] + [self.names["cls"]]) if self.is_method and self.names["cls"] else ""
        if own and (source == own or target == own):
            return None                          # the function's own class is declared elsewhere, without this base
        for q in (source, target):
            leaf = q.split("::")[-1]
            if leaf in self.structs or leaf in self.eh_types \
                    or re.fullmatch(r"Object\d*|Field[0-9A-F]{2}", leaf):
                return None                      # already declared another way (or a name the lifter itself
                                                 # invents for a helper struct): a second declaration would not compile
        if target in self.dyn_types and self.dyn_types[target] != source:
            return None                          # one target class, one base to declare it by
        if self.dyn_types.get(source) == target:
            return None                          # a cycle: A cast to B and B cast to A in one function
        src = args[0]
        if isinstance(src, Temp):
            src.d.keep = True                    # its own statement, before the cast: not inlined into it
            if isinstance(src.d.value, Call):
                src.d.name = self._fresh_found()
        elif isinstance(src, (Var, Arg, This, Local, FieldAddr, GlobAddr)):
            pass                                 # already a named value of its own statement
        else:
            src = self.define(src)               # a loaded element, a sum: give it its own statement first
            src.d.keep = True
            src.d.name = self._fresh_found()
        self.dyn_types.setdefault(source, None)
        self.dyn_types.setdefault(target, source)
        return DynCast(src, source, target)

    def do_call(self, x: Insn, tail: bool = False) -> bool:
        op = x.ops[0] if x.ops else None
        shape = callee_shape(getattr(self, "game", ""), x.ext) if getattr(self, "use_shapes", False) and x.ext else None
        if tail:
            # a jump to a matched function hands on as many arguments as that function takes (0x004EF680 jumps
            # to a function without any); otherwise all of this function's own
            n_tail = shape["nargs"] if shape else self.max_arg_for_tail()
            args: List[E] = [Arg(k) for k in range(1, n_tail + 1)]
            caller_pops = False
        else:
            args, caller_pops = self.args_for_call(x)
        expr: Optional[E] = None
        if self.dynamic_casts and not tail and x.ext and isinstance(op, Imm) \
                and (x.ext == "sub_007027CC" or x.ext.lstrip("_") == "RTDynamicCast"):
            expr = self._dyn_cast(args)          # section 3.4: a dynamic_cast, not a raw call
        convn = "cdecl" if caller_pops or not args else "stdcall"
        if shape and not shape["member"] and tail:
            convn = shape["conv"]
        ecx = self.reg.get("ecx")
        method_obj = ecx if (self.ecx_set and not caller_pops and ecx is not None
                             and not isinstance(ecx, (Unknown, Num))) else None
        if (method_obj is None and getattr(self, "pass_this", False) and not self.ecx_set and not caller_pops
                and x.ext and not self.ecx_written_before(x)):
            method_obj = This()         # ecx still holds this function's own `this`: a call to another method
        if (method_obj is None and shape and shape["member"] and self.thiscall and not self.ecx_set
                and not caller_pops and x.ext and not self.ecx_written_before(x)):
            method_obj = This()         # the callee is matched as a member function: the same, known not guessed
        call: Optional[Call] = None
        eh_owner = None
        if x.ext and isinstance(op, Imm) and not args and not tail and any(o.get("tail") for o in self.eh_local.values()) \
                and self.eh_guard_end(x):
            return True
        if self.cdtor and method_obj is None and not self.ecx_set and not caller_pops and x.ext \
                and isinstance(self.reg.get("ecx"), This):
            method_obj = This()         # ecx is still `this`: the base class's constructor or destructor
        if expr is None and self.cdtor and x.ext and isinstance(op, Imm) and not tail and method_obj is not None \
                and self.cdtor_call(x, method_obj, args):
            return True
        if expr is None and self.eh_slot_reuse and method_obj is None and x.ext and isinstance(op, Imm) and args and not tail:
            if self.eh_local_call(x, args[0], args[1:], free=True):
                return True
        if expr is None and x.ext and isinstance(op, Imm) and method_obj is not None and self.eh_local_name(method_obj) and not tail:
            done = self.eh_local_call(x, method_obj, args)
            if done is not None:
                return done
            eh_owner = self.eh_local[self.eh_local_name(method_obj)].get("type")
        if expr is None and x.ext and isinstance(op, Imm):
            if method_obj is not None and eh_owner:
                call = Call(self.callee(x.ext, "method", eh_owner), method_obj, args)
            elif method_obj is not None:
                # The same function called on two objects means they share a class: reuse its type.
                known = next((n for n, st in self.structs.items() if x.ext in st["methods"]
                              and n not in ("@self", "Object") and not n.startswith("Object")), None)
                owner = self.owner_of(method_obj, as_type=known)
                call = Call(self.callee(x.ext, "method", owner), method_obj, args)
            else:
                c = self.callee(x.ext, "func")
                c.conv = "stdcall" if (c.conv == "stdcall" or convn == "stdcall") and not c.variadic else "cdecl"
                call = Call(c, None, args)
        elif isinstance(op, Mem) and op.sym and op.base is None and op.index is None:
            self.use_global(op.sym, "scalar", 4, "int")
            c = Callee(op.sym, "fptr")
            c.conv = convn
            call = Call(c, None, args, Glob(op.sym, 4, "int"))
        elif isinstance(op, Mem) and op.base and op.index is None and not op.sym:
            vt = self.reg_val(op.base)
            if isinstance(vt, Var):
                src = self.var_source(vt.name)
                if src is not None:
                    self.drop_dead_load(vt.name, src)
                    vt = src
            if isinstance(vt, Temp) and not vt.d.inline:
                vt = vt.d.value
            obj: Optional[E] = None
            if isinstance(vt, Field) and vt.off == 0:
                obj = This()
            elif isinstance(vt, Deref):
                obj = vt.addr
            if obj is not None and op.disp % 4 == 0 and not isinstance(obj, (Unknown, Num)):
                if isinstance(obj, This):
                    self.has_vptr = True
                    if self.fields.get(0, {}).get("size") == 4:
                        self.fields.pop(0)
                slot = op.disp // 4
                owner = self.owner_of(obj, virtual=True)
                com = (not caller_pops and args and not (self.ecx_set and ecx is not None and _same(self, ecx, obj))
                       and _same(self, args[0], obj))
                if com:
                    # COM: `this` goes on the stack as the first argument and the method cleans up
                    # (__stdcall), as Direct3D's interfaces do: `dev->SetTexture(i, 0)`.
                    args = args[1:]
                # Compare arities after removing the COM receiver. Overloading a virtual
                # would move every later slot, so use a separate view of the receiver.
                view = 1
                while True:
                    prev = self.struct(owner)["virtuals"].get(slot)
                    if prev is None or (len(prev.arg_types or []) == len(args)
                                        and bool(getattr(prev, "com", False)) == bool(com)
                                        and not (com and owner == "Object" and not _same(self, prev.receiver, obj))):
                        break
                    view += 1
                    owner = f"Object{view}"
                callee = self.callee(f"vfunc_{slot:02d}", "virtual", owner, slot)
                if com:
                    callee.com = True
                    callee.receiver = obj
                call = Call(callee, obj, args)
            else:
                f = self.value(op)
                if f is None:
                    return False
                c = Callee("fptr", "fptr")
                c.conv = convn
                call = Call(c, None, args, f)
        elif isinstance(op, Reg):
            c = Callee("fptr", "fptr")
            c.conv = convn
            call = Call(c, None, args, self.get_reg(op))
        if call is None and expr is None:
            return False
        if call is not None:
            call.callee.note_args([a.t(self) if a.t(self) in ("float", "double") else
                                   (self.narrow_push[id(a)][1] if id(a) in self.narrow_push else "int") for a in args])
        self.flush()
        self.calls_made += 1
        d = self.define(expr if expr is not None else call).d
        self.last_call = d
        self.ecx_set = False
        for r in ("ecx", "edx"):
            if r not in self.vars:
                self.reg[r] = None
        if "eax" in self.vars:
            self.var_val["eax"] = None
            if self._feeds_next_this():
                # `call Get; mov ecx, eax; call Put`: Get() is only Put's object. Written `Get()->Put(x)` the
                # compiler pushes x before calling Get, as the game does (0x004F1590); through r_eax it would not
                self.var_val["eax"] = Temp(d)
            elif "eax" in self.live_after[self.i]:
                self.stmts.append(SAssign(Var("r_eax"), Temp(d)))
        else:
            self.reg["eax"] = Temp(d)
        if tail:
            self.stmts.append(SRet(Temp(d) if self.has_value else None, None))
        return True

    def max_arg_for_tail(self) -> int:
        n = 0
        for y in self.insns:
            if y.mn in ("ret", "retn") and y.ops and isinstance(y.ops[0], Imm):
                n = max(n, y.ops[0].value // 4)
        n = max(n, self.max_arg)
        if not n and has_frame_pointer(self.target):
            # A frame pointer in a function that only jumps on means it names a parameter: it hands
            # its own arguments to the function it jumps to. One is enough to show that.
            n = 1
        return n

    def owner_of(self, obj: E, virtual: bool = False, as_type: Optional[str] = None) -> str:
        if isinstance(obj, This):
            return "@self"
        if isinstance(obj, FieldAddr) and not virtual:
            name = as_type or (f"Field{obj.off:02X}" if obj.off >= 0 else f"FieldM{-obj.off:02X}")
            f = self.fields.get(obj.off)
            if f and f["kind"].startswith("obj:"):
                return f["kind"][4:]  # keep the type that declares the member's earlier calls
            if f is None or not f["kind"].startswith("ptr:"):
                self.fields[obj.off] = {"size": 1, "kind": "obj:" + name}
            return name
        if isinstance(obj, Field):
            name = as_type or (f"Field{obj.off:02X}" if obj.off >= 0 else f"FieldM{-obj.off:02X}")
            self.use_field(obj.off, 4, "ptr:" + name)
            return name
        if isinstance(obj, GlobAddr):
            self.use_global(obj.sym, "object")
            return "Object"
        return "Object"

    # ---- x87 ----
    def st(self, i: int) -> Optional[E]:
        if len(self.fpu) > i:
            return self.fpu[-1 - i]
        if i == 0 and not self.fpu and self.last_call is not None and isinstance(self.last_call.value, Call):
            self.last_call.value.callee.ret_hint = "float"
            return Temp(self.last_call)
        return None

    def fpop(self) -> None:
        if self.fpu:
            self.fpu.pop()

    def do_fpu(self, x: Insn) -> bool:
        mn, ops = x.mn, x.ops
        if mn in ("fld", "fild"):
            if isinstance(ops[0], FpuReg):
                v = self.st(ops[0].i)
                if v is None:
                    return False
                self.fpu.append(v)
                return True
            m = ops[0]
            fl = mn == "fld"
            v = self.mem(m, self.kind_for(m.size, True, fl=fl))
            if v is None:
                return False
            self.fpu.append(v if fl else Cast("float", v))
            return True
        if mn in ("fldz", "fld1"):
            self.fpu.append(FNum(0.0 if mn == "fldz" else 1.0))
            return True
        if mn in ("fst", "fstp", "fistp", "fist"):
            top = self.st(0)
            if top is None:
                return False
            if ops and isinstance(ops[0], FpuReg):
                if ops[0].i and len(self.fpu) > ops[0].i:
                    self.fpu[-1 - ops[0].i] = top
                if mn == "fstp":
                    self.fpop()
                return True
            m = ops[0]
            val = top if mn in ("fst", "fstp") else Cast("int", top)
            if mn in ("fst", "fstp") and m.size == 8:
                val = Cast("double", top) if top.t(self) != "double" else top
            ok = self.store(m, val)
            if mn in ("fstp", "fistp"):
                self.fpop()
            return ok
        base = mn[:-1] if mn.endswith("p") else mn
        ops_map = {"fadd": "+", "fsub": "-", "fmul": "*", "fdiv": "/", "fsubr": "-r", "fdivr": "/r"}
        if base in ops_map:
            op = ops_map[base]
            rev = op.endswith("r")
            op = op[0]
            if ops and isinstance(ops[0], Mem):
                top = self.st(0)
                other = self.mem(ops[0], self.kind_for(ops[0].size, True, fl=True))
                if top is None or other is None:
                    return False
                if self.fpu:
                    self.fpu[-1] = Bin(op, other, top) if rev else Bin(op, top, other)
                else:
                    self.fpu.append(Bin(op, other, top) if rev else Bin(op, top, other))
                return True
            popping = mn.endswith("p")
            if popping:                                     # faddp st(1): st1 = st1 op st0, pop
                i = ops[0].i if ops else 1
                a, b = self.st(i), self.st(0)
                if a is None or b is None or len(self.fpu) <= i:
                    return False
                res = Bin(op, b, a) if rev else Bin(op, a, b)
                self.fpu[-1 - i] = res
                self.fpop()
                return True
            if (len(ops) == 2 and isinstance(ops[0], FpuReg) and isinstance(ops[1], FpuReg)) \
                    or (len(ops) == 1 and isinstance(ops[0], FpuReg)):
                # fmul st(1) is fmul st(0), st(1)
                d, s_ = (ops[0].i, ops[1].i) if len(ops) == 2 else (0, ops[0].i)
                a, b = self.st(d), self.st(s_)
                if a is None or b is None or len(self.fpu) <= max(d, s_):
                    return False
                self.fpu[-1 - d] = Bin(op, b, a) if rev else Bin(op, a, b)
                return True
            return False
        if mn == "fchs":
            top = self.st(0)
            if top is None:
                return False
            self.fpu[-1] = Un("-", top)
            return True
        if mn == "fxch":
            i = ops[0].i if ops else 1
            if len(self.fpu) <= i:
                return False
            self.fpu[-1], self.fpu[-1 - i] = self.fpu[-1 - i], self.fpu[-1]
            return True
        if mn in ("fcom", "fcomp", "fcompp", "fucom", "fucomp", "fucompp"):
            a = self.st(0)
            if a is None:
                return False
            if mn.endswith("pp"):
                b = self.st(1)
            elif ops and isinstance(ops[0], Mem):
                b = self.mem(ops[0], self.kind_for(ops[0].size, True, fl=True))
            else:
                b = self.st(ops[0].i if ops else 1)
            if b is None:
                return False
            self.pending_fcmp = (a, b)
            for _ in range(2 if mn.endswith("pp") else 1 if mn.endswith("p") else 0):
                self.fpop()
            return True
        if mn == "fnstsw":
            pf = getattr(self, "pending_fcmp", None)
            if pf is None:
                return False
            self.reg["eax"] = FSW(*pf)
            return True
        return False


class FSW(E):
    """The FPU status word after a compare (fnstsw ax); only `test ah, mask` reads it."""
    def __init__(self, a: E, b: E):
        self.a, self.b = a, b

    def r(self, cx):
        return "0"


# --------------------------------------------------------------------------- #
# Clean-up and rendering
# --------------------------------------------------------------------------- #

def _count_uses(stmts: List[S]) -> None:
    for st in stmts:
        for e in st.exprs():
            for n in walk(e):
                if isinstance(n, Temp):
                    n.d.uses += 1
        if isinstance(st, SBlock):
            _count_uses(st.body)
            _count_uses(st.other)


def _uses_in(st: S, d: SDef) -> int:
    n = 0
    for e in st.exprs():
        for node in walk(e):
            if isinstance(node, Temp) and node.d is d:
                n += 1
    return n


def inline_temps(stmts: List[S]) -> None:
    _count_uses(stmts)
    for st in stmts:
        if isinstance(st, SDef) and st.uses and isinstance(st.value, Call):
            st.value.callee.used = True
    for i, st in enumerate(stmts):
        if getattr(st, "keep", False):
            continue
        if isinstance(st, SDef) and st.uses == 1 and i + 1 < len(stmts) and _uses_in(stmts[i + 1], st) == 1:
            st.inline = True
        elif (isinstance(st, SDef) and st.uses == 1 and isinstance(st.value, Call) and i + 2 < len(stmts)
              and isinstance(stmts[i + 1], SDef) and isinstance(stmts[i + 1].value, Call) and stmts[i + 1].uses == 1
              and _uses_in(stmts[i + 2], st) == 1 and _uses_in(stmts[i + 2], stmts[i + 1]) == 1):
            # `obj()->f(g())`: the compiler works out the arguments (g) first, then the object (obj), then calls.
            # The argument's call came first in the code, so both go into the one call.
            for e0 in stmts[i + 2].exprs():
                for node in walk(e0):
                    if isinstance(node, Call) and isinstance(node.obj, Temp) and node.obj.d is stmts[i + 1] \
                            and any(isinstance(a, Temp) and a.d is st for a in node.args):
                        st.inline = True


def label_refs(stmts: List[S], out: Optional[Dict[str, int]] = None) -> Dict[str, int]:
    out = out if out is not None else {}
    for st in stmts:
        if isinstance(st, (SIf, SGoto)):
            out[st.label] = out.get(st.label, 0) + 1
        if isinstance(st, SSwitch):
            for lab in [c[1] for c in st.cases] + ([st.default] if st.default else []):
                out[lab] = out.get(lab, 0) + 1
        if isinstance(st, SBlock):
            label_refs(st.body, out)
            label_refs(st.other, out)
    return out


def _lc_name(e: E) -> Optional[str]:
    return e.name if isinstance(e, (Var, Local)) else None


def _lc_refs(st: S, name: str) -> bool:
    return any(isinstance(n, (Var, Local)) and n.name == name
               for e in st.exprs() for n in walk(e))


def _lc_guard_count(lf, cond: E) -> Optional[E]:
    """The expression a guard tests against zero (`count == 0`), or None when the condition is not
    that shape. The lifter also writes the count's own arithmetic: `(count + k) == k` from a temporary
    that still held the count before it was zeroed is the same test."""
    if isinstance(cond, Un) and cond.op == "!":
        return cond.a
    if not (isinstance(cond, Cmp) and cond.op == "=="):
        return None
    if isinstance(cond.b, Num) and cond.b.v == 0:
        return cond.a
    if isinstance(cond.a, Num) and cond.a.v == 0:
        return cond.b

    def resolve(e: E) -> E:
        while isinstance(e, Temp) and not e.d.inline:
            e = e.d.value
        return e

    ra, rb = resolve(cond.a), resolve(cond.b)
    for x, y in ((ra, rb), (rb, ra)):
        if isinstance(x, Bin) and x.op == "+":
            if _same(lf, x.a, y):
                return x.b
            if _same(lf, x.b, y):
                return x.a
    return None


def _lc_count_match(lf, gc: E, count: E, stmts: List[S], guard: int) -> bool:
    """The guard's zero test is about the back-edge's count: the same variable, or a variable the
    count was assigned from / assigned the tested expression before the guard (`local_4 = (..) >> 2`
    then `if (!(.. >> 2)) goto end`)."""
    if _lc_name(gc) is not None and _lc_name(gc) == _lc_name(count) and type(gc) is type(count):
        return True
    for st in reversed(stmts[:guard]):
        if isinstance(st, (SLabel, SGoto, SIf, SBlock)):
            break
        if isinstance(st, SAssign) and type(st.lhs) is type(count) and _lc_name(st.lhs) == _lc_name(count):
            return st.op == "=" and _same(lf, st.rhs, gc)
    return False


def _lc_walkptr(counter: str, pre: List[S], body: List[S], pos: Dict[str, int],
                bodypos: List[int]) -> Tuple[List[S], List[S]]:
    """A pointer set up between the guard and the loop and stepped once per turn (`p = base + 12; ..
    p += 3` at the end) is written in the game as the address recomputed from the counter inside the
    loop: left before the `for`, the compiler lifts the lea above the count's `sar` and the hoisted
    `mov reg, 0` is no longer between `sub` and `sar` (0x004B9390). Narrowly: one such assignment, one
    unconditional step, the pointer otherwise only read."""
    for pi, ps in enumerate(pre):
        if not (isinstance(ps, SAssign) and ps.op == "=" and isinstance(ps.lhs, (Var, Local))):
            continue
        p = _lc_name(ps.lhs)
        if p is None or any(isinstance(n, (Var, Local)) and n.name in (counter, p)
                            for n in walk(ps.rhs)):
            continue
        steps = [k for k, s in enumerate(body) if isinstance(s, SAssign) and s.op == "+="
                 and _lc_name(s.lhs) == p and isinstance(s.rhs, Num) and s.rhs.v > 0]
        if len(steps) != 1:
            continue
        if any(isinstance(s, SAssign) and _lc_name(s.lhs) == p and k != steps[0]
               for k, s in enumerate(body)):
            continue
        if any(_lc_refs(s, p) for s in body[steps[0] + 1:]):
            continue
        inputs = {n.name for n in walk(ps.rhs) if isinstance(n, (Var, Local))}
        if any(isinstance(s, SAssign) and _lc_name(s.lhs) in inputs for s in pre[pi + 1:] + body):
            continue
        if any(_lc_refs(s, p) for k, s in enumerate(pre) if k != pi):
            continue
        step_stmt = body[steps[0]]
        step_at = bodypos[steps[0]]
        if any(isinstance(s, (SIf, SGoto)) and pos.get(s.label, -1) > step_at for s in body):
            continue                    # a branch may skip the step: recomputing would move it
        body = [s for k, s in enumerate(body) if k != steps[0]]
        pre = [s for k, s in enumerate(pre) if k != pi]
        step = Bin("*", Var(counter), Num(step_stmt.rhs.v))
        recompute = SAssign(ps.lhs, step if isinstance(ps.rhs, Num) and ps.rhs.v == 0
                            else Bin("+", ps.rhs, step))
        return pre, [recompute] + body
    return pre, body


def fold_loopcounter(stmts: List[S], lf) -> List[S]:
    """`i = 0; <count>; if (!count) goto end; <pre> L: body; i += 1; if ((unsigned)i < (unsigned)count)
    goto L; end:` becomes `for (i = 0; (unsigned)i < (unsigned)count; i++) { body }` (issue #435 §3.7).
    Only the unsigned back-edge against a variable count folds: written as a `for`, the compiler sets
    the counter with `mov reg, 0` (5 bytes) above the guard's `sar`/`shr` and `je`, where a plain
    `i = 0;` before the count computation comes out as `xor` and every later byte shifts. The counter
    stays the register variable declared at the top, assigned in the init, so a use after the loop
    (a returned count) still compiles."""
    for _ in range(50):
        folded = _lc_fold_once(stmts, lf)
        if folded is None:
            break
        stmts = folded
    return [_lc_recurse(s, lf) for s in stmts]


def _lc_recurse(st: S, lf) -> S:
    if isinstance(st, SBlock):
        st.body = fold_loopcounter(st.body, lf)
        st.other = fold_loopcounter(st.other, lf)
    return st


def _lc_fold_once(stmts: List[S], lf) -> Optional[List[S]]:
    pos = {}
    for i, st in enumerate(stmts):
        if isinstance(st, SLabel):
            pos.setdefault(st.name, i)
    for a, st in enumerate(stmts):
        if not (isinstance(st, SAssign) and st.op == "=" and isinstance(st.lhs, Var)
                and st.lhs.typ == "int" and isinstance(st.rhs, Num) and st.rhs.v == 0):
            continue
        counter = st.lhs.name
        guard = gcount = None
        for g in range(a + 1, min(a + 11, len(stmts))):
            s = stmts[g]
            if isinstance(s, (SRet, SLabel, SGoto, SBlock, SSwitch)) or _lc_refs(s, counter):
                break
            if isinstance(s, SIf):
                gcount = _lc_guard_count(lf, s.cond)
                if gcount is not None:
                    guard = g
                break
        if guard is None:
            continue
        lend = stmts[guard].label
        lab = None
        for l in range(guard + 1, min(guard + 11, len(stmts))):
            s = stmts[l]
            if isinstance(s, SRet):
                break
            if isinstance(s, SLabel) and s.name != lend:
                lab = l
                break
        if lab is None or lend not in pos:
            continue
        lloop = stmts[lab].name
        inc = back = None
        for i in range(lab + 1, len(stmts)):
            s = stmts[i]
            if isinstance(s, SRet):
                break
            if inc is None and isinstance(s, SAssign) and s.op == "+=" \
                    and isinstance(s.lhs, Var) and s.lhs.name == counter \
                    and isinstance(s.rhs, Num) and s.rhs.v == 1:
                inc = i
                continue
            if inc is not None and i > inc + 8:
                break
            if inc is not None and isinstance(s, SIf) and isinstance(s.cond, Cmp) \
                    and s.cond.op == "<" and s.cond.unsigned and isinstance(s.cond.a, Var) \
                    and s.cond.a.name == counter and isinstance(s.cond.b, (Var, Local)) \
                    and s.label == lloop:
                back = i
                break
            if inc is not None and isinstance(s, (SIf, SGoto, SLabel, SSwitch)):
                break
        if inc is None or back is None or pos[lend] != back + 1:
            continue
        if any(_lc_refs(stmts[k], counter) for k in range(inc + 1, back)):
            continue
        # Moving setup ahead of the guard is valid only for pure assignments to
        # locals dead on exit. The setup must not change the count or read i.
        pre = stmts[guard + 1:lab]
        count_name = _lc_name(stmts[back].cond.b)
        if any(not isinstance(x, SAssign) or x.op != "=" or _lc_name(x.lhs) in (None, count_name)
               or x.rhs.impure or _lc_refs(x, counter) or
               any(_lc_refs(t, _lc_name(x.lhs)) for t in stmts[back + 1:]) for x in pre):
            continue
        if not _lc_count_match(lf, gcount, stmts[back].cond.b, stmts, guard):
            continue
        body_idx = list(range(lab + 1, inc)) + list(range(inc + 1, back))
        if not body_idx or any(isinstance(stmts[i], SRet) for i in body_idx):
            continue
        if any(isinstance(stmts[i], SAssign) and _lc_name(stmts[i].lhs) == counter
               for i in body_idx):
            continue                    # the counter is set inside the loop: not this loop's counter
        outside = stmts[:lab] + stmts[back + 1:]
        inside = {s.name for s in stmts[lab:back] if isinstance(s, SLabel)}
        if inside.intersection(label_refs(outside)) or label_refs(stmts).get(lloop) != 1:
            continue
        body = [stmts[i] for i in body_idx]
        pre, body = _lc_walkptr(counter, pre, body, pos, body_idx)
        loop = SFor(counter, stmts[back].cond, body)
        return stmts[:a] + stmts[a + 1:guard] + pre + [loop] + stmts[back + 1:]
    return None


def _za_name(e: E) -> Optional[str]:
    return e.name if isinstance(e, (Var, Local)) else None


def _za_refs(e: E, name: str, typ: type) -> bool:
    return any(isinstance(n, typ) and n.name == name for n in walk(e))


def fold_zeroarm(stmts: List[S], lf) -> List[S]:
    """The zero arm laid out first (issue #435 3.7): `if (c) { ..lookup..; if (v) goto D; } v = 0;
    goto E; Z: v = 0; D: v = *v; E:` is `v = 0; if (c) { ..lookup.. } v = !v ? 0 : *v;` — the game's
    test/jne/xor/jmp/mov layout. Written as gotos the compiler lays the dereference arm first
    (je instead of jne, every later byte shifted; 0x005C31B0: 290/296 -> exact). Only the narrow
    shape folds: the pointer is written before it is read in the body, the condition never reads
    it (the `v = 0` moves above it), and the three labels have no other references."""
    for st in stmts:
        if isinstance(st, SBlock):
            st.body = fold_zeroarm(st.body, lf)
            st.other = fold_zeroarm(st.other, lf)
    for _ in range(20):
        refs = label_refs(stmts)
        hit = None
        for i, st in enumerate(stmts):
            if not isinstance(st, SIf):
                continue
            for j in range(i + 1, min(i + 13, len(stmts) - 6)):
                sj = stmts[j]
                if not (isinstance(sj, SIf) and isinstance(sj.cond, Cmp) and sj.cond.op == "!="
                        and isinstance(sj.cond.b, Num) and sj.cond.b.v == 0):
                    continue
                v = _za_name(sj.cond.a)
                if v is None or refs.get(st.label, 0) != 1 or refs.get(sj.label, 0) != 1:
                    continue
                zlab, dl = stmts[j + 1], stmts[j + 4]
                zst, gst, dst, elab = stmts[j + 2], stmts[j + 3], stmts[j + 5], stmts[j + 6]
                if not (isinstance(zlab, SLabel) and zlab.name == st.label
                        and isinstance(dl, SLabel) and dl.name == sj.label
                        and isinstance(elab, SLabel) and refs.get(elab.name, 0) == 1
                        and isinstance(zst, SAssign) and zst.op == "=" and _za_name(zst.lhs) == v
                        and type(zst.lhs) is type(sj.cond.a)
                        and isinstance(zst.rhs, Num) and zst.rhs.v == 0
                        and isinstance(gst, SGoto) and gst.label == elab.name
                        and isinstance(dst, SAssign) and dst.op == "=" and _za_name(dst.lhs) == v
                        and type(dst.lhs) is type(sj.cond.a)
                        and isinstance(dst.rhs, Deref) and _za_name(dst.rhs.addr) == v
                        and type(dst.rhs.addr) is type(sj.cond.a)):
                    continue
                body = stmts[i + 1:j]
                if _za_refs(st.cond, v, type(sj.cond.a)):
                    continue
                assigned, ok = False, bool(body)
                for bs in body:
                    if isinstance(bs, SAssign):
                        if _za_refs(bs.rhs, v, type(sj.cond.a)) and not assigned:
                            ok = False
                            break
                        if _za_name(bs.lhs) == v and type(bs.lhs) is type(sj.cond.a):
                            if bs.op != "=" and not assigned:
                                ok = False
                                break
                            assigned = True
                        elif _za_refs(bs.lhs, v, type(sj.cond.a)) and not assigned:
                            ok = False
                            break
                    elif isinstance(bs, SDef):
                        if _za_refs(bs.value, v, type(sj.cond.a)) and not assigned:
                            ok = False
                            break
                    elif isinstance(bs, SComment):
                        continue
                    else:
                        ok = False
                        break
                if ok and assigned:
                    hit = (i, j, elab.name, dst.rhs)
                    break
            if hit:
                break
        if not hit:
            return stmts
        i, j, end, deref = hit
        zero = SAssign(stmts[j + 2].lhs, Num(0))
        cond = Cond(Cmp("==", deref.addr, Num(0)), Num(0), deref)
        stmts = (stmts[:i] + [zero, SIf(stmts[i].cond, end)] + stmts[i + 1:j]
                 + [SLabel(end), SAssign(zero.lhs, cond)] + stmts[j + 7:])
    return stmts


def _i64_key(e: E):
    if isinstance(e, Temp):
        return ("Temp", id(e.d))
    if isinstance(e, Var):
        return ("Var", e.name)
    if isinstance(e, Local):
        return ("Local", e.name)
    if isinstance(e, Arg):
        return ("Arg", e.i)
    if isinstance(e, Num):
        return ("Num", e.v)
    if isinstance(e, Field):
        return ("Field", e.off)
    if isinstance(e, This):
        return ("This",)
    if isinstance(e, Bin):
        return ("Bin", e.op, _i64_key(e.a), _i64_key(e.b))
    if isinstance(e, Cast):
        return ("Cast", e.typ, _i64_key(e.a))
    return ("node", id(e))


def _i64_half(e: E):
    """(tag, base key, offset, node) for one 32-bit half of a pair, else None."""
    if isinstance(e, Deref) and e.size == 4:
        if isinstance(e.addr, Bin) and e.addr.op == "+" and isinstance(e.addr.b, Num):
            return ("deref", _i64_key(e.addr.a), e.addr.b.v, e)
        return ("deref", _i64_key(e.addr), 0, e)
    if isinstance(e, Field) and e.size == 4:
        return ("field", None, e.off, e)
    return None


def _i64_wide(node: E) -> E:
    if isinstance(node, Deref):
        return Deref(node.addr, 8, "__int64")
    return Field(node.off, 8, "__int64")


def _i64_pair(h1, h2) -> bool:
    return h1 is not None and h2 is not None and h1[0] == h2[0] and h1[1] == h2[1] and h2[2] == h1[2] + 4


def _i64_unwrap_shift(e: E) -> E:
    """`1 << (unsigned char)x` as the lifter writes a shift count: the cast is the `cl` read, not source."""
    if isinstance(e, Bin) and e.op == "<<" and isinstance(e.b, Cast) and e.b.typ == "uchar":
        return Bin("<<", e.a, e.b.a)
    if isinstance(e, Cast) and e.typ == "uchar":
        return e.a
    return e


def _i64_zero_test(cond: E):
    """(op, expr) for `expr op 0`, or None. op is "==" or "!="."""
    if isinstance(cond, Cmp) and cond.op in ("==", "!="):
        if isinstance(cond.b, Num) and cond.b.v == 0:
            return cond.op, cond.a
        if isinstance(cond.a, Num) and cond.a.v == 0:
            return cond.op, cond.b
    if isinstance(cond, Un) and cond.op == "!":
        return "==", cond.a
    if isinstance(cond, Bin):
        return "!=", cond
    return None


def _i64_and_sides(e: E):
    if not (isinstance(e, Bin) and e.op == "&"):
        return None
    halves = [s for s in (e.a, e.b) if _i64_half(s) is not None]
    others = [s for s in (e.a, e.b) if _i64_half(s) is None]
    return halves, others


def _i64_fold_once(stmts: List[S]):
    """One `0 != (x & m)` fold (issue #435 3.7): a `__int64` ANDed in halves, then tested low-then-high
    against zero (`test eax,eax; jne T; test edx,edx; je F`, docs/COMPILER_NOTES.md 0x004444E0). Every other
    spelling of a 64-bit zero test compiles to `or eax,edx; je`, so the saved pair of tests is rewritten as
    the one spelling, constant on the left, that reproduces them. Returns (stmts, fired)."""
    refs = label_refs(stmts)
    for i, st in enumerate(stmts):
        if not isinstance(st, SDef) or getattr(st, "uses", 0) != 1:
            continue
        hi_sides = _i64_and_sides(st.value)
        if hi_sides is None or not hi_sides[0]:
            continue
        half_hi = _i64_half(hi_sides[0][0])
        other_hi = (hi_sides[1] or hi_sides[0][1:])[0]
        lo_i = i + 1
        while lo_i < len(stmts) and isinstance(stmts[lo_i], SComment):
            lo_i += 1
        if lo_i >= len(stmts) or not isinstance(stmts[lo_i], SIf):
            continue
        zt = _i64_zero_test(stmts[lo_i].cond)
        if zt is None:
            continue
        lo_op, lo_expr = zt
        lo_sides = _i64_and_sides(lo_expr)
        if lo_op != "!=" or lo_sides is None:
            continue
        lo_halves, lo_others = lo_sides
        x_wide = mask_expr = None
        if len(lo_halves) == 1 and len(lo_others) == 1:
            half_lo = _i64_half(lo_halves[0])
            if not _i64_pair(half_lo, half_hi):
                continue
            x_wide = _i64_wide(lo_halves[0])
            if (isinstance(other_hi, Unknown) and other_hi.what == "edx" and i > 0
                    and isinstance(stmts[i - 1], SComment) and stmts[i - 1].text.endswith("cdq")):
                # the high mask half is the `cdq` sign extension of the low one: the mask is the
                # 32-bit expression promoted to __int64 (how `1 << bit` reaches the AND)
                mask_expr = _i64_unwrap_shift(lo_others[0])
            else:
                continue
        elif len(lo_halves) == 2 and len(lo_others) == 0:
            # both operands are memory pairs: one base is x, the other is the mask
            h0, h1 = _i64_half(lo_halves[0]), _i64_half(lo_halves[1])
            other_hi_half = _i64_half(other_hi)
            if _i64_pair(h0, half_hi) and _i64_pair(h1, other_hi_half):
                x_wide, mask_expr = _i64_wide(lo_halves[0]), _i64_wide(lo_halves[1])
            elif _i64_pair(h1, half_hi) and _i64_pair(h0, other_hi_half):
                x_wide, mask_expr = _i64_wide(lo_halves[1]), _i64_wide(lo_halves[0])
            else:
                continue
        else:
            continue
        hi_i = lo_i + 1
        if hi_i >= len(stmts) or not isinstance(stmts[hi_i], SIf):
            continue
        zt2 = _i64_zero_test(stmts[hi_i].cond)
        if zt2 is None:
            continue
        hi_op, hi_expr = zt2
        if not ((isinstance(hi_expr, Temp) and hi_expr.d is st) or hi_expr is st.value):
            continue
        if hi_i + 1 >= len(stmts) or not isinstance(stmts[hi_i + 1], SLabel):
            continue
        # A nonzero low half must take exactly the same path as a nonzero high half.
        fall = stmts[hi_i + 1].name
        true_label = stmts[lo_i].label
        if hi_op == "!=":
            if stmts[hi_i].label != true_label:
                continue
            false_label, exp_true, exp_false = fall, 2, 0
        else:
            if fall != true_label:
                continue
            false_label, exp_true, exp_false = stmts[hi_i].label, 1, 1
        if true_label == false_label:
            continue
        if refs.get(true_label, 0) != exp_true or refs.get(false_label, 0) != exp_false:
            continue
        comb_bin = Bin("&", x_wide, mask_expr)
        comb = Cmp("!=", Num(0), comb_bin)
        comb.explicit = True
        start = i
        if isinstance(other_hi, Unknown):
            start -= 1                      # the `cdq` the fold has now taken over
        # return shape: fallthrough block and the other block are `return 1;` / `return 0;`
        j = hi_i + 1
        if (j + 3 < len(stmts)
                and isinstance(stmts[j + 1], SRet) and isinstance(stmts[j + 2], SLabel)
                and isinstance(stmts[j + 3], SRet)
                and {stmts[j].name, stmts[j + 2].name} == {true_label, false_label}):
            def ret_num(s):
                return s.val.v if isinstance(s, SRet) and isinstance(s.val, Num) else None
            v_fall, v_other = ret_num(stmts[j + 1]), ret_num(stmts[j + 3])
            v_true = v_fall if fall == true_label else v_other
            v_false = v_fall if fall == false_label else v_other
            if v_true == 1 and v_false == 0:
                out = stmts[:start] + [SRet(comb, None)] + stmts[j + 4:]
                # `t1 = m_Field14; if (!m_Field14) goto ...` written as the guard on t1 itself
                k = start - 1
                while k >= 0 and isinstance(out[k], SComment):
                    k -= 1
                if k >= 1 and isinstance(out[k], SIf) and isinstance(out[k - 1], SDef):
                    zt0 = _i64_zero_test(out[k].cond)
                    if zt0 is not None and zt0[0] == "==" and _i64_key(zt0[1]) == _i64_key(out[k - 1].value):
                        out[k].cond = Cmp("==", Temp(out[k - 1]), Num(0))
                return out, True
        # guard shape: one combined test, falling through to whichever block is next
        if fall == true_label:
            neg_comb = Cmp("==", Num(0), comb_bin)
            neg_comb.explicit = True
            new = [SIf(neg_comb, false_label)]
        else:
            new = [SIf(comb, true_label)]
        return stmts[:start] + new + stmts[hi_i + 1:], True
    return stmts, False


def fold_int64_zero(stmts: List[S]) -> List[S]:
    for _ in range(20):
        stmts, fired = _i64_fold_once(stmts)
        if not fired:
            return stmts
    return stmts


def structure(stmts: List[S]) -> List[S]:
    for _ in range(200):
        refs = label_refs(stmts)
        changed = False
        out: List[S] = []
        dead = False
        for st in stmts:                                    # unreachable code, unused labels, goto next
            if isinstance(st, SLabel):
                if refs.get(st.name, 0) == 0:
                    changed = True
                    continue
                dead = False
            if dead:
                changed = True
                continue
            out.append(st)
            if isinstance(st, (SRet, SGoto)) or (isinstance(st, SSwitch) and st.default):
                dead = True
        stmts = out
        for i, st in enumerate(stmts):
            if isinstance(st, SGoto) and i + 1 < len(stmts) and isinstance(stmts[i + 1], SLabel) \
                    and stmts[i + 1].name == st.label:
                stmts = stmts[:i] + stmts[i + 1:]
                changed = True
                break
        if changed:
            continue
        refs = label_refs(stmts)
        for i, st in enumerate(stmts):
            if isinstance(st, SIf):
                j = next((k for k in range(i + 1, len(stmts)) if isinstance(stmts[k], SLabel)), None)
                if j is not None and stmts[j].name == st.label:
                    body = stmts[i + 1:j]
                    if body and isinstance(body[-1], SGoto) and refs.get(st.label) == 1:
                        l2 = body[-1].label
                        k = next((q for q in range(j + 1, len(stmts)) if isinstance(stmts[q], SLabel)), None)
                        if k is not None and stmts[k].name == l2 and refs.get(l2) == 1:
                            blk = SBlock("ifelse", neg(st.cond), body[:-1], stmts[j + 1:k])
                            stmts = stmts[:i] + [blk] + stmts[k:]
                            changed = True
                            break
                    blk = SBlock("if", neg(st.cond), body)
                    stmts = stmts[:i] + [blk] + stmts[j:]
                    changed = True
                    break
                k = next((q for q in range(i - 1, -1, -1) if isinstance(stmts[q], SLabel)), None)
                if k is not None and stmts[k].name == st.label and refs.get(st.label) == 1:
                    blk = SBlock("do", st.cond, stmts[k + 1:i])
                    stmts = stmts[:k] + [blk] + stmts[i + 1:]
                    changed = True
                    break
        if not changed:
            return stmts
    return stmts


def scope_locals(lf, stmts: List[S]) -> None:
    """Keep a constructed local out of paths that skip its construction.

    A goto may leave a block (running a destructor), but cannot enter one past
    a declaration. Stop before the first label reached from outside. Recheck
    after shortening: a backward edge may now enter from outside too.
    """
    refs = label_refs(stmts)
    objects = {o.get("varname", key) for key, o in lf.eh_local.items()
               if o.get("built") and not o.get("by_value")}
    lf.plain_locals = set()

    def visit(ss, live):
        live = set(live)
        for i, st in enumerate(ss):
            for expr in st.exprs():
                for e in walk(expr):
                    if isinstance(e, Local) and e.name in objects and e.name not in live:
                        lf.plain_locals.add(e.name)
                    if isinstance(e, Call) and e.obj is not None:
                        name = lf.eh_local_name(e.obj)
                        if name:
                            slot = lf.eh_local[name].get("varname", name)
                            if slot in objects and slot not in live:
                                lf.plain_locals.add(slot)
            if isinstance(st, SBlock):
                visit(st.body, live)
                visit(st.other, live)
            if not isinstance(st, SCtor):
                continue
            end = len(ss)
            if getattr(lf, "eh_slot_reuse", False):
                # A later declaration reusing this slot needs a sibling scope. Check incoming
                # jumps against that boundary too, before deciding which statements to enclose.
                end = next((j for j in range(i + 1, end) if isinstance(ss[j], SCtor)
                            and ss[j].name == st.name), end)
            while True:
                inside = label_refs(ss[i:end])
                stop = next((j for j in range(i + 1, end)
                             if isinstance(ss[j], SCase) or (isinstance(ss[j], SLabel)
                             and inside.get(ss[j].name, 0) < refs.get(ss[j].name, 0))), end)
                if stop == end:
                    break
                end = stop
            if end < len(ss):
                # Prefer the observed cleanup if it occurs before the join.
                end = next((j + 1 for j in range(i + 1, end)
                            if isinstance(ss[j], SScopeEnd) and ss[j].obj is st.obj), end)
                block = SBlock("scope", Num(1), ss[i:end])
                ss[i:end] = [block]
                visit(block.body, live)
            else:
                live.add(st.obj.get("varname", st.name))

    visit(stmts, set())
    for name in (objects & lf.local_direct) - lf.plain_locals:
        # Access at offset zero of a live object reads its first field, not
        # the whole class. An access before construction means slot reuse.
        types = [lf.eh_types[o["type"]] for key, o in lf.eh_local.items()
                 if o.get("varname", key) == name and o.get("built") and not o.get("by_value")]
        if lf.locals[name] == "int" and all(not t.get("inner") for t in types):
            for t in types:
                t["first_word"] = True
        else:
            lf.plain_locals.add(name)


def eh_object(lf, name: str) -> Optional[dict]:
    """The exception frame's object a local is, once its constructor has been seen."""
    o = lf.eh_local.get(name)
    if o and not o.get("built") and getattr(lf, "eh_slot_reuse", False):
        return next((v for v in lf.eh_local.values() if v["varname"] == name and v.get("built")), None)
    return o if o and o.get("built") else None


def eh_sizes(lf) -> None:
    """The size of each class of a local object: the room from it up to the next local or the frame."""
    if lf.eh_state_slot is None:
        return
    used = sorted({-int(n[6:], 16) for n in lf.locals if re.fullmatch(r"local_[0-9A-F]+", n)}
                  | {o["slot"] for o in lf.eh_local.values()} | {lf.eh_state_slot - 8})
    for name, o in lf.eh_local.items():
        if not o.get("built") or o.get("by_value"):
            continue
        if o["slot"] > 0:
            lf.eh_types[o["type"]]["size"] = max(lf.eh_types[o["type"]]["size"], 4)
            continue
        above = [u for u in used if u > o["slot"]]
        end = min(above) if above else 0
        # A saved allocation pointer can occupy a word between a local object and the
        # next visible slot. Only try this reading as an alternative as lifetimes may overlap.
        if lf.eh_new_layout or lf.eh_hints is not None:
            boundary = min((s for s in lf.eh_new_slots if o["slot"] + 4 <= s <= end - 4), default=end)
            if lf.eh_hints is not None and boundary != end:
                lf.eh_hints.add("new_layout")
            if lf.eh_new_layout:
                end = boundary
        room = end - o["slot"]
        t = lf.eh_types[o["type"]]
        t["size"] = max(t["size"], room)


def eh_inline_body_lines(lf, t: dict) -> List[str]:
    """The extracted block as the body of the member's synthetic inline constructor, rendered against
    the member's own fields (relative offsets) instead of the outer class's layout."""
    saved_layout, saved_fields = lf.layout, lf.fields
    lf.layout = {rel: kind for rel, (kind, _sz) in t["inline_fields"].items()}
    lf.fields = {rel: {"size": sz, "kind": kind} for rel, (kind, sz) in t["inline_fields"].items()}
    decl_types: Dict[str, List[str]] = {}

    def add_decl(ty: str, name: str):
        decl_types.setdefault(ctype(ty), [])
        if name not in decl_types[ctype(ty)]:
            decl_types[ctype(ty)].append(name)

    def collect(ss):
        for s in ss:
            if isinstance(s, SDef) and not s.inline and (s.uses or not isinstance(s.value, Call)):
                if s.uses:
                    ty = s.value.t(lf)
                    add_decl(ty if ty != "void" else "int", s.name)
            if isinstance(s, SBlock):
                collect(s.body)
                collect(s.other)

    collect(t["inline_body"])
    lines: List[str] = []

    def emit(ss: List[S], ind: str):
        for s in ss:
            if isinstance(s, SDef):
                if s.inline:
                    continue
                if s.uses:
                    lines.append(f"{ind}{s.name} = {s.value.r(lf)};")
                elif isinstance(s.value, Call):
                    lines.append(f"{ind}{s.value.r(lf)};")
            elif isinstance(s, SAssign):
                lt = s.lhs.t(lf)
                want = lt if s.op == "=" else (None if lt in ("float", "double") else "int")
                if s.op == "=" and lt == "bool" and isinstance(s.rhs, Num):
                    rhs = "true" if s.rhs.v else "false"
                else:
                    rhs = conv(lf, s.rhs, want)
                lines.append(f"{ind}{s.lhs.r(lf)} {s.op} {rhs};")
            elif isinstance(s, SIf):
                lines.append(f"{ind}if ({s.cond.r(lf)}) goto {s.label};")
            elif isinstance(s, SGoto):
                lines.append(f"{ind}goto {s.label};")
            elif isinstance(s, SLabel):
                lines.append(f"{s.name}:")
            elif isinstance(s, SComment):
                lines.append(f"{ind}// {s.text}")
            elif isinstance(s, SBlock) and s.kind == "do":
                lines.append(f"{ind}do {{")
                emit(s.body, ind + "    ")
                lines.append(f"{ind}}} while ({s.cond.r(lf)});")
            elif isinstance(s, SBlock) and s.kind == "ifelse":
                lines.append(f"{ind}if ({s.cond.r(lf)}) {{")
                emit(s.body, ind + "    ")
                lines.append(f"{ind}}} else {{")
                emit(s.other, ind + "    ")
                lines.append(f"{ind}}}")
            elif isinstance(s, SBlock):
                lines.append(f"{ind}if ({s.cond.r(lf)}) {{")
                emit(s.body, ind + "    ")
                lines.append(f"{ind}}}")

    try:
        emit(t["inline_body"], "        ")
    finally:
        lf.layout, lf.fields = saved_layout, saved_fields
    head = []
    for ty, ns in decl_types.items():
        head.append(f"        {ty} {', '.join(ns)};")
    return head + ([""] if head and lines else []) + lines


def eh_class_decl(lf, cls: str, t: dict) -> List[str]:
    if t.get("inline_body") is not None:
        # a member whose inline constructor is the extracted block: the class is written with that
        # constructor, its destructor declared, and its fields sized to the next EH member or field
        lines = [f"class {cls}", "{", "public:"]
        if t.get("aka"):
            lines.insert(0, f"// {t['aka']}, written under the name that carries its destructor's address")
        lines.append(f"    {cls}()")
        lines.append("    {")
        lines += eh_inline_body_lines(lf, t)
        lines.append("    }")
        if t.get("dtor") is not None:
            lines.append(f"    ~{cls}();")
        pos = 0
        for rel in sorted(t["inline_fields"]):
            kind, sz = t["inline_fields"][rel]
            if rel > pos:
                lines.append(f"    char m_pad{pos:02X}[0x{rel - pos:X}];")
            lines.append(f"    {ctype(kind)} m_Field{rel:02X}; // +0x{rel:02X}")
            pos = rel + sz
        if t["size"] > pos:
            lines.append(f"    char m_pad{pos:02X}[0x{t['size'] - pos:X}];")
        lines.append("};")
        if t["ns"]:
            lines = [" ".join(f"namespace {p} {{" for p in t["ns"])] + lines + [" ".join("}" for _ in t["ns"])]
        return lines
    st = lf.structs.get(cls) or {"methods": {}, "virtuals": {}}
    lines = [f"class {cls}", "{", "public:"]
    if t.get("aka"):
        lines.insert(0, f"// {t['aka']}, written under the name that carries its destructor's address")
    for n in sorted(t["ctors"]):
        to, types = t["ctors"][n]
        if t.get("guard"):
            params = ", ".join(f"{ctype(x)} a{k + 1}" for k, x in enumerate(types))
            lines.append(f"    {cls}({params}) {{ {t['guard'][0]}({', '.join(f'a{k + 1}' for k in range(len(types)))}); }}")
        elif t["named"]:
            lines.append(f"    {cls}({', '.join(ctype(x) for x in types)});")
        else:
            params = ", ".join(f"{ctype(x)} a{k + 1}" for k, x in enumerate(types))
            lines.append(f"    {cls}({params}) {{ sub_{to:08X}({', '.join(f'a{k + 1}' for k in range(len(types)))}); }}")
            lines.append(f"    void sub_{to:08X}({', '.join(ctype(x) for x in types)});")
    if t.get("guard"):
        lines.append(f"    ~{cls}() {{ {t['guard'][1]}(); }}")
    elif t.get("inner"):
        lines += [f"    ~{cls}() {{}}", f"    {t['inner']} m_Field00; // +0x00", "};"]
        return lines
    elif t.get("dtor") is not None:
        lines.append(f"    ~{cls}();")
    for mname in sorted(st["methods"]):
        lines.extend(d for d in st["methods"][mname].decls() if d not in lines)
    if t.get("by_value") or t.get("first_word"):
        lines.append("    int m_Field00; // +0x00")
        if t["size"] > 4:
            lines.append(f"    char m_pad04[0x{t['size'] - 4:X}];")
    else:
        lines.append(f"    char m_pad00[0x{max(1, t['size']):X}];")
    lines.append("};")
    if t["ns"]:
        lines = [" ".join(f"namespace {p} {{" for p in t["ns"])] + lines + [" ".join("}" for _ in t["ns"])]
    return lines


def local_groups(lf) -> Dict[str, Tuple[str, int]]:
    """{local: (array element text, count)}: a local whose address is taken, with the locals right above it
    (whose addresses are not) read or written one by one, is one object in the source: a vector the callee
    fills (`Vec3 v; Get(&v); Use(v.x, v.y, v.z)`). Kept as separate ints, the compiler puts the ones it can in
    registers and the frame comes out smaller. Written as `int local_C[3]` and `local_C[1]`, it stays whole.
    The frame-layout reading includes holes between members, stopping at the last touched one."""
    slots = {int(n[6:], 16): n for n in lf.locals if re.fullmatch(r"local_[0-9A-F]+", n)}
    span = getattr(lf, "frame_layout", False)
    if span:
        top = lf.frame_top or 0
        indexed = {-s for s in lf.indexed_slots}
        offsets = sorted(slots.keys() | indexed, reverse=True)
    out: Dict[str, Tuple[str, int]] = {}
    for n in sorted(lf.local_addr):
        if n not in lf.locals or not re.fullmatch(r"local_[0-9A-F]+", n) or eh_object(lf, n):
            continue
        off = int(n[6:], 16)
        members = {n: 0}
        # Walk known offsets rather than every word of a potentially large buffer.
        for o in (offsets if span else range(off - 4, 0, -4)):
            if span:
                if o >= off:
                    continue
                if o <= top or o in indexed or (off - o) % 4:
                    break
            m = slots.get(o)
            if m is None or m in lf.local_addr or m in out or (span and eh_object(lf, m)):
                break
            members[m] = (off - o) // 4
        if len(members) < 2:
            continue
        kinds = {lf.locals[m] for m in members}
        if len(kinds) != 1 or next(iter(kinds)) not in ("int", "float"):
            continue
        count = max(members.values()) + 1
        for m, i in members.items():
            out[m] = (f"{n}[{i}]", count)
    return out


def local_arrays(lf) -> Dict[str, int]:
    """{local: bytes} for locals only ever used by address (passed to a function that fills them) with room
    above them up to the next local or the top of the frame: a buffer (`char buf[32]`), not an int. Declared
    as an int, the frame comes out smaller and every offset in it differs."""
    slots = sorted(int(n[6:], 16) for n in lf.locals if re.fullmatch(r"local_[0-9A-F]+", n))
    top = 0
    if getattr(lf, "frame_layout", False):
        top = lf.frame_top or 0
        slots.extend(-s for s in lf.indexed_slots)
    out: Dict[str, int] = {}
    for n in lf.local_addr - lf.local_direct:
        if not re.fullmatch(r"local_[0-9A-F]+", n) or eh_object(lf, n):
            continue
        off = int(n[6:], 16)                  # the local sits at -off
        above = [o for o in slots if o < off]
        room = off - max([top] + above)
        if room > 4:
            out[n] = room
    return out


def register_widths(insns) -> Dict[str, int]:
    """{register: the one width it is written with}, for registers every write of which has the same width.
    Calls (which change eax, ecx and edx) are not writes here."""
    seen: Dict[str, Set[int]] = {}
    for x in insns:
        if x.mn in ("call", "push", "pop", "cmp", "test") or x.mn.startswith("j") or not x.ops:
            continue
        d = x.ops[0]
        if isinstance(d, Reg) and d.parent not in ("esp", "ebp", "eax"):   # eax: the result's own rules
            seen.setdefault(d.parent, set()).add(d.size)
    return {r: next(iter(w)) for r, w in seen.items() if len(w) == 1}


def fold_result_returns(stmts: List[S]) -> List[S]:
    """`r_eax = 1; return r_eax;` and `r_eax = f(); return r_eax;` become `return 1;` / `return f();` when
    only al is the result: eax is often a loop's pointer too, so the register variable is an int and the
    result came out as `mov eax, 1` instead of `mov al, 1`. Returned directly, the result's own type
    (bool, and a bool from the call) decides."""
    out: List[S] = []
    for st in stmts:
        if isinstance(st, SRet) and st.fval is None and isinstance(st.val, Var) and st.val.name == "r_eax" \
                and out and isinstance(out[-1], SAssign) and out[-1].op == "=" \
                and isinstance(out[-1].lhs, Var) and out[-1].lhs.name == "r_eax" \
                and (isinstance(out[-1].rhs, Num) and out[-1].rhs.v in (0, 1)
                     or isinstance(out[-1].rhs, Temp) and isinstance(out[-1].rhs.d.value, Call)):
            val = out.pop().rhs
            out.append(SRet(val, None))
            continue
        out.append(st)
    return out


_GAME_FILES = {"pc": "Scarface.exe"}
_IMAGES: Dict[str, object] = {}
_POPS: Dict[Tuple[str, int], Optional[int]] = {}


_SHAPES: Dict[Tuple[str, int], Optional[dict]] = {}
_SHAPE_DEF = re.compile(
    r'^(?:extern\s+"C"\s+)?(?:(?:static|inline|__declspec\([^)]*\))\s+)*'
    r'(?P<ret>[A-Za-z_][\w:<>, ]*?[\s*&]+)(?P<cc>__cdecl|__stdcall|__fastcall|__thiscall)?\s*'
    r'(?P<name>(?:[A-Za-z_]\w*::)*[A-Za-z_]\w*)\s*\((?P<params>[^(){};]*)\)\s*(?:const\s*)?(?:throw\(\)\s*)?\{', re.M)
_SHAPE_WORD = {"int", "unsigned", "signed", "char", "short", "long", "bool", "float", "const", "void"}


def own_definition(code: str, symbol: str, va: int):
    """The regex match of the function's own definition in its verified C++, or None when it cannot be told
    apart from the helpers beside it: the one named for the symbol's last part or for the address, else the
    only definition there is. Groups: ret, cc, name, params."""
    code = re.sub(r"/\*.*?\*/|//[^\n]*", "", code or "", flags=re.S)
    defs = [d for d in _SHAPE_DEF.finditer(code)
            if d.group("ret").split()[0] not in ("return", "else", "new", "delete", "typedef", "struct", "class")]
    last = (symbol or "").split("::")[-1]
    own = [d for d in defs if d.group("name").split("::")[-1] in (last, f"sub_{va:08X}")]
    return own[-1] if own else defs[0] if len(defs) == 1 else None


def callee_decl(code: str, symbol: str, va: int) -> str:
    """How a matched function is declared, on one line, for someone about to call it:
    `int Class_004310C0::sub_004310C0(int a1, int a2, int a3)`; "" when own_definition cannot tell."""
    d = own_definition(code, symbol, va)
    if d is None:
        return ""
    params = " ".join(d.group("params").split())
    return " ".join((d.group("ret").strip() + " " + (d.group("cc") or "")).split()) + f" {d.group('name')}({params})"


def callee_shape(game: str, ext: Optional[str]) -> Optional[dict]:
    """What the verified C++ of an already matched function says about how it is called:
    {"member": bool, "conv": "cdecl" | "stdcall" | "thiscall", "nargs": int, "void": bool}, read from its
    definition in reports/verified_registry.json; None when the function is not matched, its definition
    cannot be told apart from the helpers beside it, it is variadic, or a parameter may take more than one
    stack slot (a double, an __int64, an object passed by value). The registry is only read when a starter
    asks (synthesize(use_shapes=True))."""
    m = re.match(r"sub_([0-9A-Fa-f]{8})$", ext or "")
    if not game or not m:
        return None
    va = int(m.group(1), 16)
    if (game, va) in _SHAPES:
        return _SHAPES[(game, va)]
    out: Optional[dict] = None
    try:
        e = (_report("verified_registry.json").get("entries") or {}).get(f"{game}:0x{va:08X}")
        pick = own_definition(e.get("code", ""), e.get("symbol", ""), va) if isinstance(e, dict) else None
        if pick is not None:
            params = pick.group("params").strip()
            parts = [] if params in ("", "void") else [q.strip() for q in params.split(",")]
            simple = all(("*" in q or "&" in q or all(w in _SHAPE_WORD for w in re.findall(r"[A-Za-z_]\w*", q)[:-1] or [q]))
                         and "..." not in q and "double" not in q and "__int64" not in q for q in parts)
            member = "::" in pick.group("name")
            cc = (pick.group("cc") or "").lstrip("_")
            if simple and cc != "fastcall":
                out = {"member": member, "conv": "thiscall" if member else (cc or "cdecl"), "nargs": len(parts),
                       "void": pick.group("ret").strip() == "void"}
    except Exception:
        out = None
    _SHAPES[(game, va)] = out
    return out


def callee_pops(game: str, ext: Optional[str]) -> Optional[int]:
    """How many bytes of arguments a function of the game takes off the stack itself (its `ret N`), read
    from the game's own file; None when the game file is not here or it cannot be told."""
    if game not in _GAME_FILES or not ext:
        return None
    m = re.match(r"sub_([0-9A-Fa-f]{8})$", ext)
    if not m:
        return None
    va = int(m.group(1), 16)
    if (game, va) in _POPS:
        return _POPS[(game, va)]
    out: Optional[int] = None
    try:
        if game not in _IMAGES:
            from pathlib import Path
            import sys as _sys
            here = Path(__file__).resolve().parent
            _sys.path.insert(0, str(here))
            from sf_binaries import BinaryImage
            f = here.parents[1] / "binaries" / _GAME_FILES[game]
            _IMAGES[game] = BinaryImage(f) if f.exists() else None
        img = _IMAGES[game]
        span = 0x2000
        code = img.read(va, span) if img is not None else None
        if code:
            out = _first_ret(code, va, span)
            if out is None:
                # a thunk that adjusts ecx and jumps on (`mov ecx, [ecx+14h]; jmp f`) leaves the stack to f:
                # it pops what f pops (0x00430580)
                tgt = _thunk_target(code, va)
                if tgt is not None:
                    _POPS[(game, va)] = None       # a loop of thunks ends here
                    out = callee_pops(game, f"sub_{tgt:08X}")
    except Exception:
        out = None
    _POPS[(game, va)] = out
    return out


def game_bytes(game: str, va: int, n: int) -> Optional[bytes]:
    """n bytes of the game's own file at va; None when the file is not here."""
    if game not in _GAME_FILES:
        return None
    try:
        if game not in _IMAGES:
            callee_pops(game, f"sub_{va:08X}")        # opens the file
        img = _IMAGES.get(game)
        return img.read(va, n) if img is not None else None
    except Exception:
        return None


def _thunk_target(code: bytes, va: int) -> Optional[int]:
    """The function a short thunk jumps to: straight-line code that leaves esp alone (at most 6 instructions)
    ending in `jmp target`. None for anything else."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    for k, ins in enumerate(md.disasm(code[:64], va)):
        if k >= 6:
            return None
        mn, op = ins.mnemonic, ins.op_str
        if mn == "jmp":
            return int(op, 16) if op.startswith("0x") else None
        if mn.startswith("j") or mn in ("push", "pop", "call", "ret", "leave", "int3") or op.startswith("esp") \
                or op.startswith("ebp"):
            return None
    return None


def _first_ret(code: bytes, va: int, span: int) -> Optional[int]:
    """The `ret N` of the function at va, found by following its jumps (a function often jumps over a block
    before it returns). A jump out of [va, va + span) is a tail call or a thunk: that path is left."""
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    todo, seen, steps = [va], set(), 0
    while todo and steps < 600:
        at = todo.pop(0)
        while va <= at < va + span and at not in seen and steps < 600:
            seen.add(at)
            ins = next(md.disasm(code[at - va:at - va + 16], at), None)
            if ins is None:
                break
            steps += 1
            mn, op = ins.mnemonic, ins.op_str
            if mn == "ret":
                return int(op, 16) if op else 0
            if mn in ("int3", "hlt") or (mn == "call" and op == "0x0"):
                break
            if mn == "jmp":
                if op.startswith("0x"):
                    at = int(op, 16)       # leaves the range for a tail call, so the loop stops
                    continue
                break                      # jmp [table] or jmp reg
            if mn.startswith("j") and op.startswith("0x"):
                todo.append(int(op, 16))
            at += ins.size
    return None


def switch_bodies(stmts: List[S]) -> List[S]:
    """A switch whose case labels are only the switch's: the code at each label goes into the switch as that
    case's body, in the order of the code (the compiler lays case bodies out in source order). The default
    stays a label after the switch."""
    for i, st in enumerate(stmts):
        if not isinstance(st, SSwitch):
            continue
        refs = label_refs(stmts)
        pos = {s.name: k for k, s in enumerate(stmts) if isinstance(s, SLabel)}
        labs: Dict[str, List[int]] = {}
        for v, lab in st.cases:
            if lab != st.default:
                labs.setdefault(lab, []).append(v)
        if not labs or any(lab not in pos or pos[lab] <= i or refs.get(lab, 0) != len(vs) for lab, vs in labs.items()):
            continue
        order = sorted(labs, key=lambda lab: pos[lab])
        if pos[order[0]] != i + 1:
            continue
        dpos = pos.get(st.default) if st.default else None
        if st.default and (dpos is None or dpos < pos[order[-1]]):
            continue
        body: List[S] = []
        for k, lab in enumerate(order):
            end = pos[order[k + 1]] if k + 1 < len(order) else (dpos if dpos is not None else len(stmts))
            body.append(SCase(sorted(labs[lab])))
            body.extend(stmts[pos[lab] + 1:end])
        rest = stmts[dpos:] if dpos is not None else []
        if st.default:
            body.extend([SCase(None), SGoto(st.default)])
        blk = SBlock("switch", st.expr, body)
        return stmts[:i] + [blk] + switch_bodies(rest)
    return stmts


def jump_tables(insns: List[Insn], target: bytes, va: Optional[int]) -> List[Insn]:
    """`cmp eax, N; ja D; jmp [eax*4+table]` with the table inside the function's own bytes: the jump gets
    its N+1 targets (x.table) and the table's bytes, which follow the code, are not read as instructions."""
    if va is None:
        return insns
    cut = len(target)
    for i, x in enumerate(insns):
        if x.mn != "jmp" or not x.ops or not isinstance(x.ops[0], Mem):
            continue
        m = x.ops[0]
        if m.index is None or m.base is not None or getattr(m, "scale", 4) != 4 or x.size < 7:
            continue
        table = struct.unpack_from("<I", target, x.off + x.size - 4)[0] - va
        if not (x.off < table < len(target)):
            continue
        n = None
        for y in insns[max(0, i - 4):i]:
            if y.mn == "cmp" and len(y.ops) == 2 and isinstance(y.ops[1], Imm):
                n = y.ops[1].value + 1
        if n is None or n > 256:
            continue
        # a sparse switch: movzx eax, byte ptr [eax+bytes]; jmp [eax*4+table] (each case value picks a target)
        prev = insns[i - 1] if i else None
        bytes_at = None
        if prev is not None and prev.mn == "movzx" and len(prev.ops) == 2 and isinstance(prev.ops[1], Mem) \
                and prev.ops[1].size == 1 and prev.ops[1].index is None and prev.ops[1].base is not None:
            b = struct.unpack_from("<I", target, prev.off + prev.size - 4)[0] - va
            if x.off < b < len(target) and b + n <= len(target):
                bytes_at = b
        if bytes_at is not None:
            idx = list(target[bytes_at:bytes_at + n])
            if table + 4 * (max(idx) + 1) > len(target):
                continue
            offs = [struct.unpack_from("<I", target, table + 4 * k)[0] - va for k in idx]
            prev.skip = True                    # the switch reads the case value itself
        else:
            if table + 4 * n > len(target):
                continue
            offs = [struct.unpack_from("<I", target, table + 4 * k)[0] - va for k in range(n)]
        if not all(0 <= o < table for o in offs):
            continue
        x.table = offs
        cut = min(cut, table, bytes_at if bytes_at is not None else table)
    if cut == len(target):
        return insns
    return [x for x in insns if x.off < cut]


def merge_store_returns(stmts: List[S], cx) -> List[S]:
    """`if (c) { ...; G = t; return t; } G = 0; return 0;` becomes `if (c) { ... } else { t = 0; } G = t;
    return t;`: two returns that store and return the same thing are one store in the source (a
    `Create()` that keeps what it made in a global). Written as two, the 0 is stored as a constant
    (`mov [G], 0`) instead of through eax (`xor eax, eax; mov [G], eax`)."""
    for i in range(len(stmts) - 2):
        blk, st, ret = stmts[i], stmts[i + 1], stmts[i + 2]
        if not (isinstance(blk, SBlock) and blk.kind == "if" and not blk.other and len(blk.body) >= 2
                and isinstance(st, SAssign) and st.op == "=" and isinstance(ret, SRet) and ret.fval is None):
            continue
        st1, ret1 = blk.body[-2], blk.body[-1]
        if not (isinstance(st1, SAssign) and st1.op == "=" and isinstance(ret1, SRet) and ret1.fval is None
                and isinstance(ret1.val, Temp) and ret1.val is st1.rhs and not ret1.val.d.inline):
            continue
        if not (_same(cx, st1.lhs, st.lhs) and ret.val is not None and _same(cx, ret.val, st.rhs)):
            continue
        t = ret1.val
        merged = SBlock("ifelse", blk.cond, blk.body[:-2], [SAssign(t, st.rhs)])
        return stmts[:i] + [merged, SAssign(st.lhs, t), SRet(t, None)] + stmts[i + 3:]
    return stmts


class Renderer:
    def __init__(self, lf: Lifter):
        self.lf = lf

    def ret_type(self) -> Tuple[str, bool]:
        lf = self.lf
        rets: List[SRet] = []

        def collect(ss):
            for s in ss:
                if isinstance(s, SRet):
                    rets.append(s)
                if isinstance(s, SBlock):
                    collect(s.body)
                    collect(s.other)
        collect(lf.stmts)
        if any(r.fval is not None for r in rets):               # something left on the x87 stack is the result
            vals = [r.fval for r in rets if r.fval is not None]
            return ("double" if any(v.t(lf) == "double" for v in vals) else "float"), True
        if not lf.has_value:
            return "void", False
        vals = [r.val for r in rets if r.val is not None and not isinstance(r.val, Unknown)]
        for v in vals:
            if isinstance(v, Temp) and isinstance(v.d.value, Call):
                v.d.value.callee.used = True
        ts = {v.t(lf) for v in vals if not (isinstance(v, Num) and v.v == 0)}
        ones = all(isinstance(v, Num) and v.v in (0, 1) for v in vals if isinstance(v, Num))
        others = {v.t(lf) for v in vals if not isinstance(v, Num)}
        if ts and all(t == "ptr:" + lf.cls_ref for t in ts):
            return "ptr:" + lf.cls_ref, False
        if lf.ret_width == 1:                                    # al is the result, so a call passed on returns bool too
            for v in vals:
                if isinstance(v, Temp) and isinstance(v.d.value, Call) and v.d.value.callee.ret_hint == "int":
                    v.d.value.callee.ret_hint = "bool"
            ts = {v.t(lf) for v in vals if not (isinstance(v, Num) and v.v == 0)}
            others = {v.t(lf) for v in vals if not isinstance(v, Num)}
        if lf.ret_width == 1 and ones and any(isinstance(v, Var) and v.name == "r_eax" for v in vals) \
                and others <= {"int", "bool"}:
            # al is the result and it is kept in a register across blocks: a bool all the way, and a call
            # whose result is passed on returns a bool too (`mov al, 1` / `xor al, al`, not eax)
            sets: List[SAssign] = []

            def find(ss):
                for st in ss:
                    if isinstance(st, SAssign) and isinstance(st.lhs, Var) and st.lhs.name == "r_eax":
                        sets.append(st)
                    if isinstance(st, SBlock):
                        find(st.body)
                        find(st.other)
            find(lf.stmts)
            calls = [st for st in sets if st.op == "=" and isinstance(st.rhs, Temp) and isinstance(st.rhs.d.value, Call)]
            flags = [st for st in sets if st.op == "=" and isinstance(st.rhs, Num) and st.rhs.v in (0, 1)]
            if sets and len(calls) + len(flags) == len(sets):     # eax holds nothing but the result
                lf.eax_bool = True
                for st in calls:
                    st.rhs.d.value.callee.ret_hint = "bool"
                return "bool", False
        flag_regs = bool_result_registers(lf, vals) if lf.ret_width == 1 and ones else {}
        if flag_regs:
            # `mov al, bl` beside `xor al, al` / `mov al, 1` exits: a `bool result` local kept in a
            # callee-saved register (docs/COMPILER_NOTES.md, "Which exits return `mov al,bl`")
            lf.bool_regs = flag_regs
            return "bool", False
        if lf.ret_width == 4 and vals and all(isinstance(v, Cmp) for v in vals):
            for v in vals:                                       # xor eax, eax; setcc al: an int, 0 or 1
                v.explicit = True
            return "int", False
        if lf.ret_width == 2 and ts <= {"ushort", "short", "int"}:
            return "ushort", False
        if ones and others <= {"bool"} and (others or lf.byte_ret) and lf.ret_width != 4:
            return "bool", False
        if ts and all(t.startswith("ptr:") for t in ts):
            return "ptr:void", False
        if ts and ts <= {"float"}:
            return "float", False
        return "int", False


def bool_result_registers(lf, vals) -> Dict[str, str]:
    """The callee-saved registers (as `r_ebx` names) that a bool function returns through `mov al, bl`, when
    every value the register is given is 0 or 1 (or a comparison) and every other returned value is a 0/1
    constant: the game's `bool result = false; .. result = true; .. return result;`. Empty when that is not so.
    Each register maps to the name it is written under (`result` when there is one); its uses are renamed and
    retyped bool here."""
    def reg_of(v):
        if isinstance(v, Cast) and v.typ in ("uchar", "char", "bool"):
            v = v.a
        return v.name if isinstance(v, Var) else None
    regs = {reg_of(v) for v in vals if not isinstance(v, Num)}
    if not regs or None in regs or not regs <= {"r_ebx", "r_esi", "r_edi", "r_ebp"}:
        return {}
    sets: Dict[str, List[S]] = {r: [] for r in regs}

    def find(ss):
        for st in ss:
            if isinstance(st, SAssign) and isinstance(st.lhs, Var) and st.lhs.name in sets:
                sets[st.lhs.name].append(st)
            if isinstance(st, SBlock):
                find(st.body)
                find(st.other)
    find(lf.stmts)
    for ss in sets.values():
        if not ss or any(st.op != "=" or not (isinstance(st.rhs, Num) and st.rhs.v in (0, 1) or isinstance(st.rhs, Cmp))
                         for st in ss):
            return {}

    names = {r: ("result" if len(regs) == 1 else r) for r in regs}

    def retype(ss):
        for st in ss:
            for e0 in st.exprs():
                for e in walk(e0):
                    if isinstance(e, Var) and e.name in regs:
                        e.typ = "bool"
                        e.name = names[e.name]
                    if isinstance(e, Cast) and e.typ in ("uchar", "char") and reg_of(e) in regs:
                        e.typ = "bool"
            if isinstance(st, SBlock):
                retype(st.body)
                retype(st.other)
    retype(lf.stmts)
    return names


def result_width(insns) -> int:
    """How much of eax the function's result fills, from the last instruction that writes it before
    each ret: 1 (al only: bool or char), 2 (ax: a short), 4 (all of eax), or 0 when the rets differ
    or it can't be told. `xor eax, eax` then `setcc al` fills all of eax: an int that is 0 or 1."""
    widths = set()
    for k, x in enumerate(insns):
        if x.mn != "ret":
            continue
        w = 0
        for j in range(k - 1, -1, -1):
            y = insns[j]
            if y.mn == "call":
                w = -1                                       # a call's result: as wide as the other rets say
                break
            if y.mn in ("jmp", "ret") or y.mn in JCC:
                break
            d = y.ops[0] if y.ops else None
            if y.mn in ("push", "pop", "cmp", "test") or not isinstance(d, Reg) or d.parent != "eax":
                continue
            w = d.size
            if y.mn in SETCC and d.name == "al":
                for i in range(j - 1, -1, -1):
                    z = insns[i]
                    if z.mn == "xor" and len(z.ops) == 2 and all(isinstance(o, Reg) and o.name == "eax" for o in z.ops):
                        w = 4
                    if z.mn in ("call", "jmp", "ret") or z.mn in JCC or \
                            (z.ops and isinstance(z.ops[0], Reg) and z.ops[0].parent == "eax"):
                        break
            break
        widths.add(w)
    if widths == {-1}:
        return 0
    widths.discard(-1)
    return widths.pop() if len(widths) == 1 else 0


def adjustor_thunk(target: bytes, va: Optional[int]):
    """(how far `this` moves back, where it jumps) when these bytes are `sub ecx, N; jmp method`, else None."""
    if va is None:
        return None
    if len(target) == 8 and target[:2] == b"\x83\xE9" and target[3] == 0xE9 and 4 <= target[2] < 0x80:
        back, at = target[2], 4
    elif len(target) == 11 and target[:2] == b"\x81\xE9" and target[6] == 0xE9:
        back, at = int.from_bytes(target[2:6], "little"), 7
    else:
        return None
    if back % 4 or not 4 <= back <= 0x10000:
        return None
    return back, (va + len(target) + int.from_bytes(target[at:at + 4], "little", signed=True)) & 0xFFFFFFFF


def render_thunk(symbol: str, va_label: str, va: int, n: int, back: int, dest: int) -> str:
    """The class shape that makes the compiler write this thunk. A thunk has no source of its own: it
    appears when a class has two bases that both declare a virtual function and the class overrides it."""
    parts = [p for p in re.sub(r"[^A-Za-z0-9_:]", "_", symbol).split("::") if p]
    plain = "<" not in symbol and len(parts) >= 2 and re.match(r"[A-Za-z_]", parts[-2])
    cls = parts[-2] if plain else f"Class_{va:08X}"
    spaces = parts[:-2] if plain else []
    method = f"sub_{dest:08X}"
    pad = f" char m_pad04[0x{back - 4:X}];" if back > 4 else ""
    lines = [
        f"// {symbol} ({va_label}, {n} bytes)",
        "// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base",
        "// classes that both declare the same virtual function. Called through the second base's table, it",
        f"// moves `this` back {back} bytes to the start of the object and jumps to the real function at",
        f"// 0x{dest:08X}. So it is matched by declaring the class that way, not by writing a body.",
        "// The two bases and their names are guesses; the first base is the part of the object in front",
        f"// of the second base ({back} bytes).",
        "",
    ]
    lines += [f"namespace {ns} {{" for ns in spaces]
    lines += [
        f"class {cls}_Base0 {{ public: virtual void {method}();{pad} }};",
        f"class {cls}_Base1 {{ public: virtual void {method}(); }};",
        "",
        f"class {cls} : public {cls}_Base0, public {cls}_Base1",
        "{",
        "public:",
        f"    {cls}();",
        f"    virtual void {method}();          // the real function; the thunk jumps here",
        "};",
        "",
        f"{cls}::{cls}() {{}}                  // building one is what makes the compiler write its tables and the thunk",
    ]
    lines += ["}" for _ in spaces]
    return "\n".join(lines) + "\n"


def _select_static_method(cpp: str, symbol: str) -> str:
    """Static initializers can add helper functions to a named virtual method's object file."""
    if "// verify:" in cpp or not re.fullmatch(r"(?:[A-Za-z_]\w*::)+vfunc_\d+", symbol or ""):
        return cpp
    if symbol + "(" not in cpp:
        return cpp
    # Use the exact MSVC member fragment, as for methods named by the class map.
    fragment = "?" + "@".join(reversed(symbol.split("::"))) + "@@"
    return f"// verify: python portal/verify.py x --match '{fragment}'\n" + cpp


def _expression_readings(disasm: Sequence[str]):
    """Cheap necessary conditions before attempting another full lift (issue #435 section 3.7)."""
    ops = [ln.partition("|")[2].strip().partition(" ")[0] for ln in disasm]
    branches = set(ops)
    if branches.intersection(("add", "sub", "inc", "dec", "lea")):
        yield "reg_update"
    if "jb" in branches and "je" in branches:
        yield "loopcounter"
    if {"jmp", "jne"} <= branches:
        yield "zero_arm"
    if ops.count("and") >= 2 and "jne" in branches:
        yield "int64test"


def synthesize_variants(symbol: str, va_label: str, target: bytes, disasm: Sequence[str], relocs=None) -> List[str]:
    """The starter code and the other readings of the same instructions, for a tool that can compile
    each and keep the one that matches. Today the second reading differs in whether the function
    returns what is in eax: the instructions alone do not always say. The third reads the function as a
    member function that never touches ecx and calls other members with the same `this`: such a
    function looks like a plain one, but the compiler keeps ecx free, which changes its registers. Then the
    readings that look up the functions it calls: one already matched says in its verified C++ how many
    arguments it takes and whether it is a member function (callee_shape)."""
    out: List[str] = []
    eh_hints: Set[str] = set()

    def add_reading(**options) -> None:
        """An unsupported optional lift must not discard the other candidates."""
        try:
            code = synthesize(symbol, va_label, target, disasm, relocs, **options)
        except Exception:
            return
        if code not in out:
            out.append(code)

    ordinary = ({}, {"flip_value": True}, {"pass_this": True})
    with_shapes = ({"use_shapes": True}, {"use_shapes": True, "flip_value": True})
    for kw in ordinary:
        add_reading(_eh_hints=eh_hints, **kw)
    for kw in with_shapes:
        add_reading(**kw)
    if out and re.search(r"^Class_\w+::Class_\w+\(|^\w+::\w+\(.*\)\n(?:    : .*\n)?\{", out[0], re.M) \
            and "exception frame" in out[0]:
        k = 1
        for inits, stores, decl, inl in ((True, False, False, False), (False, True, False, False),
                                         (True, True, False, False), (False, False, True, False),
                                         (True, True, True, False), (False, False, False, True),
                                         (True, True, False, True)):
            try:                            # a constructor: the first calls on members as their constructors;
                code = synthesize(symbol, va_label, target, disasm, relocs, ctor_inits=inits,
                                  base_stores=stores, eh_member_decl=decl, eh_inline_ctor=inl)
                if code not in out:         # stores right after the base's constructor as that constructor's;
                    out.insert(k, code)     # decl: pointer members the record lists but no call constructs;
                    k += 1                  # inl: the block building such a member is its inline constructor
            except Exception:
                pass
    if out and "exception frame" in out[0]:
        # an object with a destructor, built by a real call to its constructor instead of an inline
        # constructor that forwards: the arguments are pushed before the object's address is worked out
        for kw in ({}, {"flip_value": True}, {"ctor_inits": True}, {"base_stores": True},
                   {"ctor_inits": True, "base_stores": True}, {"eh_member_decl": True},
                   {"ctor_inits": True, "base_stores": True, "eh_member_decl": True},
                   {"eh_inline_ctor": True},
                   {"ctor_inits": True, "base_stores": True, "eh_inline_ctor": True}):
            try:
                code = synthesize(symbol, va_label, target, disasm, relocs, real_ctors=True, **kw)
                if code not in out:
                    out.append(code)
            except Exception:
                pass
    for reading in _expression_readings(disasm):
        for kw in (ordinary[:2] if reading == "reg_update" else ordinary):
            add_reading(**{reading: True}, **kw)
    if out and "    switch (" in out[0]:
        try:                                # the switch with its cases as gotos, as before
            code = synthesize(symbol, va_label, target, disasm, relocs, switch_goto=True)
            if code not in out:
                out.append(code)
        except Exception:
            pass
    if out:
        ordered = member_order(out[0])
        if ordered not in out:
            out.append(ordered)       # stores written in member order: the compiler schedules them
        released = release_reading(out[0])
        if released and released not in out:
            out.append(released)
        # issue #435 s3.1: statics whose guard block the narrow main rewrite misses (EH state
        # stores in the block, several statics under one packed guard byte, an indirect-call
        # initializer, a first-use return) and float statics read as int. Variant readings only.
        _game = "pc" if (va_label or "").startswith("PC ") else "proto" if (va_label or "").startswith("Proto ") else "xb"
        try:
            multi = static_locals_general(out[0], _game)
        except Exception:
            multi = out[0]
        if multi != out[0]:
            multi = _select_static_method(multi, symbol)
            if multi not in out:
                out.append(multi)
        for base in list(out):
            try:
                floated = float_static_reading(base)
            except Exception:
                floated = base
            if floated != base and floated not in out:
                out.append(floated)
        if any(re.search(r"\| call 0x[0-9a-f]+$", a) and re.search(r"\| mov eax, ecx$", b)
               for a, b in zip(disasm, list(disasm)[1:])):
            for base in list(out):          # each reading, the member-order one too (0x004E5030)
                kept = standin_reading(base)
                if kept and kept not in out:
                    out.append(kept)
        key = "pc" if (va_label or "").startswith("PC ") else "proto" if (va_label or "").startswith("Proto ") else "xb"
        for base in list(out):              # `delete p` where the game's operator delete is called
            freed = delete_reading(base, key)
            if freed and freed not in out:
                out.append(freed)
        for base in list(out[:2]):          # float globals holding a common literal, written as the literal
            lit = float_literals(base, key)
            if lit and lit not in out:
                out.append(lit)
        for base in list(out[:2]):          # a member passed on, read through the class's inline getter
            got = getter_reading(base)
            if got and got not in out:
                out.append(got)
        vector = vector_return_reading(out[0], disasm)
        if vector and vector not in out:
            out.append(vector)
        # Keep the raw call as the default, even if a class declaration is plausible.
        if "sub_007027CC" in out[0] or "RTDynamicCast" in out[0]:
            start = len(out)
            for kw in ordinary + with_shapes:
                add_reading(dynamic_casts=True, **kw)
            # The lookup feeding the cast can itself be an inline getter (0x004FAEC0).
            for base in out[start:start + 2]:
                got = getter_reading(base)
                if got and got not in out:
                    out.append(got)
        # Only repeat the lift where the first pass saw competing object lifetimes
        # or a clean-up that included kept pushes. Try both on a shared slot.
        if eh_hints and "exception frame" in out[0]:
            for reuse, depth in ((True, False), (False, True), (True, True)):
                if (reuse and "slots" not in eh_hints) or (depth and "depth" not in eh_hints):
                    continue
                for kw in ({}, {"real_ctors": True}, {"flip_value": True}):
                    add_reading(eh_slot_reuse=reuse, eh_depth_fix=depth, **kw)
        # Keep the original contiguous locals and stack treatment first. Only try each extra
        # reading when it can change something, and avoid taking a product of both options.
        stack_options = []
        if "&local_" in out[0]:
            stack_options.append({"frame_layout": True})
        if any("| sub esp," in line for line in disasm) and any(
                line.endswith("| push esp") or (line.endswith(", esp") and not line.endswith("| mov ebp, esp"))
                for line in disasm):
            stack_options.append({"temp_esp": True})
        for kw in stack_options:
            for flip in (False, True):
                add_reading(flip_value=flip, **kw)
        if "new_layout" in eh_hints:
            for kw in ({}, {"real_ctors": True}, {"flip_value": True}):
                add_reading(eh_new_layout=True, **kw)
    return out


def forward_float_returns(lf: Lifter) -> None:
    """A call immediately followed by ret can leave the result on the x87 stack.
    Require an independent float exit and a single direct use of the callee."""
    stmts = lf.stmts
    # The separate use_shapes readings trust the matched callee's declaration.
    if getattr(lf, "use_shapes", False):
        return
    floats = [s.fval for s in stmts if isinstance(s, SRet) and s.fval is not None]
    if not floats or any(v.t(lf) != "float" for v in floats):
        return
    calls = [s.value.callee for s in stmts if isinstance(s, SDef) and isinstance(s.value, Call)]
    for st, ret in zip(stmts, stmts[1:]):
        if not (isinstance(st, SDef) and isinstance(st.value, Call)
                and isinstance(ret, SRet) and ret.fval is None):
            continue
        if ret.val is not None:
            continue
        call = st.value
        callee = call.callee
        if (callee.kind != "func" or callee.variadic or calls.count(callee) != 1
                or len(callee.arg_types or []) != len(call.args) or callee.ret_hint != "int"):
            continue
        # A pushed argument can be identified as float by a later fld on a different path.
        types = ["float" if isinstance(a, Arg) and a.t(lf) == "float" else t
                 for a, t in zip(call.args, callee.arg_types or [])]
        callee.arg_types = types
        callee.overloads = [types]
        callee.ret_hint = "float"
        ret.val, ret.fval = None, Temp(st)


def vector_return_reading(cpp: str, disasm: Sequence[str]) -> Optional[str]:
    """Try an inlined three-float constructor when the final x87 stores fill
    a hidden return slot. Keep the explicit output-pointer reading too."""
    if "*(float*)a1 = " not in cpp or not cpp.endswith("    return a1;\n}\n"):
        return None
    ops = [line.split("|")[-1].strip() for line in disasm]
    if ops[-4:-1] != ["fstp dword ptr [eax]", "fstp dword ptr [eax+0x4]", "fstp dword ptr [eax+0x8]"]:
        return None
    sig = re.search(r"^int (__cdecl |\w+::)(\w+)\(int a1, (int a2|int a2, float a3|float a2, int a3)\)\n\{\n",
                    cpp, re.M)
    if not sig:
        return None
    scope, name, args = sig.groups()
    member = scope != "__cdecl "
    if member != (args == "int a2") or ops[-1] != ("ret 8" if member else "ret"):
        return None
    vec, scalar = ("a2", "a3") if args.startswith("int") else ("a3", "a2")
    body = cpp[sig.end():].splitlines()[:-2]
    setup = ""
    if len(body) == 4 and not member:
        # fst preserves the quotient on the x87 stack for z, then x and y
        # reload the new scalar. Do not divide by the updated scalar again.
        div = re.fullmatch(rf"    {scalar} = (DAT_[0-9A-F]+ / {scalar});", body[0])
        slot = "0xc" if scalar == "a3" else "0x8"
        if not div or f"fst dword ptr [esp+{slot}]" not in ops or sum(op.startswith("fdiv") for op in ops) != 1:
            return None
        setup = body.pop(0) + "\n"
        body[2] = body[2].replace("(" + div[1] + ")", scalar)
    if len(body) != 3:
        return None
    exprs = []
    for line, component, offset in zip(body, "xyz", (0, 4, 8)):
        addr = f"*(float*)({{}} + {offset})" if offset else "*(float*){}"
        lhs = "    " + addr.format("a1") + " = "
        if not line.startswith(lhs) or not line.endswith(";"):
            return None
        rhs = line[len(lhs):-1].replace(addr.format(vec), "v." + component)
        other = f"m_Field{offset:02X}" if member else scalar
        terms = rhs.split()
        if (len(terms) != 3 or terms[1] not in ("+", "-", "*", "/")
                or {terms[0], terms[2]} != {other, "v." + component}):
            return None
        exprs.append(rhs)
    params = args.replace("int " + vec, "const Vector3& v")
    prefix = cpp[:sig.start()]
    if member:
        decl = f"int {name}(int a1, {args});"
        if prefix.count(decl) != 1:
            return None
        prefix = prefix.replace(decl, f"Vector3 {name}({params});")
    struct = ("struct Vector3\n{\n    float x, y, z;\n"
              "    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}\n};\n\n")
    pos = prefix.find("class " + scope[:-2] + "\n") if member else len(prefix)
    if pos < 0 or "Vector3" in cpp:
        return None
    return (prefix[:pos] + struct + prefix[pos:] + f"Vector3 {scope}{name}({params})\n{{\n"
            + setup + "    return Vector3(" + ", ".join(exprs) + ");\n}\n")


def getter_reading(cpp: str) -> Optional[str]:
    """The same code with each member that is a whole argument of a call read through an inline getter of
    its class: `new Class_0052D450(m_Field00, a1)` becomes `new Class_0052D450(Get00(), a1)` with
    `int Get00() { return m_Field00; }` in the class. The value is the same; the order in which the compiler
    takes the registers is not (0x00529E40: `mov edx,[esp+0x18]; mov ecx,[esi]` against
    `mov ecx,[esp+0x18]; mov edx,[esi]`). Only members declared in the starter's own class are rewritten."""
    head, sep, body = cpp.rpartition("\n{\n")
    if not sep:
        return None
    used = set()

    def swap(m):
        if not re.search(r"^    \w[\w ]*\*? " + m.group(2) + r";", head, re.M):
            return m.group(0)
        used.add(m.group(2))
        return m.group(1) + "Get" + m.group(2)[7:] + "()"

    body = re.sub(r"([(,] ?)(m_Field[0-9A-F]+)(?=[,)])", swap, body)
    for f in sorted(used):
        head = re.sub(r"^(    (\w[\w ]*\*?) " + f + r";.*)$",
                      lambda m: m.group(1) + f"\n    {m.group(2)} Get{f[7:]}() {{ return {f}; }}", head, count=1, flags=re.M)
    if not used:
        return None
    # cl can emit even a tiny getter out of line. Select the original method.
    if "// verify:" not in head:
        method = re.search(r"^(?:template <> )?[\w:* ]+ (?:\w+::)*(\w+)(<.*>)?::(vfunc_\d+)\(", head, re.M)
        if method:
            owner = ("?$" if method[2] else "") + method[1]
            head = f"// verify: python portal/verify.py x --match '?{method[3]}@{owner}@'\n" + head
    return head + sep + body


_FLOAT32_LITERALS = {struct.unpack("<f", struct.pack("<f", v))[0] for v in (0.3, 1.0, 5.0, 25.0, 30.0)}


def float_literals(cpp: str, game: str) -> Optional[str]:
    """The same code with a float global whose .rdata value is one of the common literals
    (0.3f, 1.0f, 5.0f, 25.0f, 30.0f) written as the literal instead of DAT_<address>: that is
    how the source wrote it, and the compiler then loads the constant instead of the global
    (issue #435 3.7; 0x0062FFD0 goes 224 to 263/263). Only globals declared float are touched,
    and only when the game's own bytes hold exactly one of those values."""
    if game != "pc" or 'extern "C" float DAT_' not in cpp:
        return None
    changed = cpp
    for name in re.findall(r'^extern "C" float (DAT_[0-9A-F]{8});$', cpp, re.M):
        va = int(name[4:], 16)
        raw = game_bytes(game, va, 4)
        img = _IMAGES.get(game)
        section = img.section_of(va) if img is not None else None
        if not section or section.name != ".rdata" or section.chars & 0x80000000 or not raw or len(raw) != 4:
            continue
        v = struct.unpack("<f", raw)[0]
        if v not in _FLOAT32_LITERALS:
            continue
        # Only a right operand in the starter's arithmetic spelling. Never substitute
        # a store destination, increment, address, or reference argument.
        read = rf"(?<=[+*/-] ){name}(?=\s*(?:[;),]|[+*/-] ))"
        lit = f"{v:g}"
        lit = (lit if "." in lit else lit + ".0") + "f"
        changed = re.sub(read, lit, changed)
    return changed if changed != cpp else None


def delete_reading(cpp: str, game: str) -> Optional[str]:
    """The same code with each plain call to the game's operator delete written as a delete-expression:
    `sub_0043CE70(m_Field6C);` becomes `delete (char*)(m_Field6C);`. Both call the same function, but the
    compiler takes the pointer of a delete-expression through eax, and the argument of a call through the
    next free register (0x0043D730: `mov eax,[esi+0x6c]; push eax` against `mov ecx,..; push ecx`). The
    deleting destructor's `OperatorDelete(this)` is left as it is."""
    names = _report("names.json").get("names") or {}
    at = [k.split(":0x")[1].upper() for k, e in names.items()
          if k.startswith(game + ":0x") and isinstance(e, dict) and e.get("name") == "OperatorDelete"]
    if len(at) != 1:
        return None
    out, n = re.subn(r"^([ \t]+)sub_" + at[0] + r"\((?!\(int\)this\))(.+)\);$", r"\1delete (char*)(\2);", cpp, flags=re.M)
    return out if n else None


_REL_T = re.compile(r"(?P<i>[ \t]*)(?P<t>t\d+) = (?P<X>[^;\n]+);\n(?P=i)if \((?P=X)\) \{\n"
                    r"[ \t]*(?:r_eax = )?\(\((?P<T>\w+)\*\)(?:\(int\))?(?P=t)\)->vfunc_(?P<n>\d+)\(\);\n"
                    r"[ \t]*(?P=X) = 0;\n(?P=i)\}\n")
_REL_P = re.compile(r"(?P<i>[ \t]*)if \((?P<X>[^;\n]+)\) \{\n[ \t]*(?:r_eax = )?(?P=X)->vfunc_(?P<n>\d+)\(\);\n"
                    r"[ \t]*(?P=X) = 0;\n(?P=i)\}\n")


def release_reading(cpp: str) -> Optional[str]:
    """`if (p) { p->vfunc_01(); p = 0; }`, the game's release-and-clear, written through an inline template as
    its source does: in a destructor the vtable store then stays first and the registers fall as the game's do
    (0x0069ED30, 0x0067C470, 0x0066E5F0, 0x0066AD80)."""
    slots = set()

    def one(m, typed):
        slots.add(m["n"])
        x = m["X"]
        arg = f"*({m['T']}**)&({x})" if typed else x
        return f"{m['i']}Release_{m['n']}({arg});\n"
    out = _REL_T.sub(lambda m: one(m, True), cpp)
    out = _REL_P.sub(lambda m: one(m, False), out)
    if not slots:
        return None
    helpers = "".join(f"template <class T> inline void Release_{n}(T*& p)\n{{\n    if (p) {{\n        p->vfunc_{n}();\n"
                      f"        p = 0;\n    }}\n}}\n\n" for n in sorted(slots))
    m = list(re.finditer(r"\n(?=[A-Za-z_][\w:<>\* ]* [\w:~]+\([^;{\n]*\)\n\{)", out))
    if not m:
        return None
    at = m[-1].start() + 1
    return out[:at] + helpers + out[at:]


def standin_reading(cpp: str) -> Optional[str]:
    """`call f; mov eax, ecx; ret`: a member that returns this after calling another member that leaves ecx
    alone, which the compiler only knew because f's body was in the same file, above. The reading gives f a
    stand-in body that touches no register but its own store (see docs/COMPILER_NOTES.md, Solved)."""
    m = re.search(r"\nclass (\w+)\s*\{", cpp)
    if not m:
        return None
    cls = m.group(1)
    me = re.search(r"\n(?:int|void|bool) %s::(\w+)\(\)\n\{" % cls, cpp)
    if not me:
        return None
    meth = me.group(1)
    for c in re.findall(r'extern "C" \w+ __cdecl (sub_[0-9A-F]{8})\(void\);\n', cpp):
        if not re.search(r"\n    %s\(\);\n    return [^;]*;\n\}" % c, cpp):
            continue
        field = re.search(r"\n    (?:int|float|char|short|bool|unsigned char|unsigned short) (m_Field\w+);", cpp)
        if not field:
            return None
        s = re.sub(r'extern "C" \w+ __cdecl %s\(void\);\n' % c, "", cpp)
        s = re.sub(r"(\n    )(?:int|void|bool) %s\(\);" % meth, r"\1%s* %s();\1void %s();" % (cls, meth, c), s, count=1)
        stand = (f"// Stand-in for {c}, not its real code: the game's source has the callee's body above this\n"
                 f"// function, so the compiler knew it leaves ecx alone (`call; mov eax, ecx`). Any body that does the\n"
                 f"// same will do until {c} itself is matched.\n"
                 f"__declspec(noinline) void {cls}::{c}()\n{{\n    {field.group(1)} = 0;\n}}\n\n")
        s = re.sub(r"\n(?:int|void|bool) %s::%s\(\)\n" % (cls, meth), lambda _m: "\n" + stand + f"{cls}* {cls}::{meth}()\n", s, count=1)
        s = re.sub(r"    return [^;]+;\n\}\s*$", "    return this;\n}\n", s)
        return s
    return None


_STORE = re.compile(r"^([ \t]+)(?:m_Field(?P<off>[0-9A-F]+)|(?P<arr>local_[0-9A-F]+)\[(?P<idx>\d+)\]) = ([^;]*);$")


def member_order(cpp: str) -> str:
    """Runs of plain stores to this object's members, put in member order. The compiler reorders
    independent stores (loads first, a zero register reused), so the order in the game's bytes is often
    not the order of the source, which is usually the class's own order (0x006E7390)."""
    lines = cpp.split("\n")
    out, run = [], []

    def close():
        if len(run) > 1:
            out.extend(l for _k, l in sorted(run, key=lambda r: r[0]))
        else:
            out.extend(l for _k, l in run)
        run.clear()

    group = None
    for line in lines:
        m = _STORE.match(line)
        rhs = m.group(5) if m else ""
        g = (m.group(1), m.group("arr")) if m else None
        if m and not re.search(r"[\w\]]\s*\(", rhs) and "this" not in rhs \
                and not (m.group("off") and "m_Field" in rhs) and not (m.group("arr") and m.group("arr") in rhs):
            if run and g != group:
                close()
            group = g
            run.append((int(m.group("off"), 16) if m.group("off") else int(m.group("idx")), line))
            continue
        close()
        out.append(line)
    close()
    return "\n".join(out)


def synthesize(symbol: str, va_label: str, target: bytes, disasm: Sequence[str], relocs=None,
               flip_value: bool = False, pass_this: bool = False, switch_goto: bool = False,
               ctor_inits: bool = False, base_stores: bool = False, real_ctors: bool = False,
               use_shapes: bool = False, eh_member_decl: bool = False,
               eh_inline_ctor: bool = False, dynamic_casts: bool = False,
               eh_slot_reuse: bool = False, eh_depth_fix: bool = False,
               reg_update: bool = False, loopcounter: bool = False,
               zero_arm: bool = False, int64test: bool = False,
               frame_layout: bool = False, temp_esp: bool = False,
               _eh_hints: Optional[Set[str]] = None, eh_new_layout: bool = False) -> str:
    m = re.search(r"0x([0-9A-Fa-f]+)", va_label or "")
    va = int(m.group(1), 16) if m else None
    thunk = adjustor_thunk(target, va)
    if thunk:
        return render_thunk(symbol, va_label, va, len(target), *thunk)
    game = (va_label or "").split(" 0x")[0].strip().lower() if " 0x" in (va_label or "") else ""
    mapped_symbol = _apply_class_map(symbol, game, va)
    class_mapped = mapped_symbol != symbol
    symbol = mapped_symbol
    plain_locals = set()
    no_cdtor = False
    while True:
        insns = parse_disasm(disasm)
        insns = jump_tables(insns, target, va)
        attach_relocs(insns, target, va, relocs)
        mark_ftol(insns)
        lf = Lifter(symbol, va, target, insns)
        lf.flip_value = flip_value
        lf.pass_this = pass_this
        lf.switch_goto = switch_goto
        lf.ctor_inits = ctor_inits
        lf.base_stores = base_stores
        lf.real_ctors = real_ctors
        lf.use_shapes = use_shapes
        lf.reg_update = reg_update
        lf.loopcounter = loopcounter
        lf.zeroarm = zero_arm
        lf.int64test = int64test
        lf.eh_member_decl = eh_member_decl
        lf.eh_inline_ctor = eh_inline_ctor
        lf.dynamic_casts = dynamic_casts
        lf.frame_layout = frame_layout
        lf.temp_esp = temp_esp
        lf.game = game
        lf.eh = eh_frame_for(lf.game, va)
        lf.eh_new_layout = eh_new_layout
        lf.eh_slot_reuse = eh_slot_reuse
        lf.eh_depth_fix = eh_depth_fix
        lf.eh_hints = _eh_hints if lf.eh else None
        lf.has_vptr = lf.own_slot is not None
        lf.byte_ret = any(x.mn == "mov" and x.ops and isinstance(x.ops[0], Reg) and x.ops[0].name == "al" for x in insns)
        lf.ret_width = result_width(insns)
        if lf.ret_width == 1:
            lf.byte_ret = True
        if insns:
            lf.no_cdtor = no_cdtor
            lf.skip_locals = plain_locals
            lf.run()
        else:
            lf.has_value = False
            lf.thiscall = lf.is_method
        text = render(lf, symbol, va_label, len(target))
        # If a stack slot had incompatible lifetimes, lift it as ordinary
        # storage with explicit calls. Each retry drops a specific inference.
        retry = getattr(lf, "plain_locals", set()) - plain_locals
        if not retry and not getattr(lf, "retry_cdtor", False):
            break
        plain_locals.update(retry)
        no_cdtor |= getattr(lf, "retry_cdtor", False)
    if class_mapped and "// verify:" not in text:
        # The function's own symbol no longer contains sub_<VA>: member/base constructors in the same
        # object file can hide it from the checker's pick, so name it (the dtor path in render() does
        # the same for the compiler-written destructor).
        plan = plan_names(symbol)
        core = f"?${plan['cls']}@" if plan["template"] \
            else "@".join([plan["cls"]] + list(reversed(plan["ns"]))) + "@@"
        if getattr(lf, "cdtor", None) == "ctor":
            frag = "??0" + core
        elif getattr(lf, "cdtor", None) == "dtor":
            frag = "??1" + core
        else:
            frag = f"?{plan['meth']}@" + core
        text = f"// verify: python portal/verify.py x --match '{frag}'\n" + text
    if getattr(lf, "uses_string_h", False) and "#include <string.h>" not in text:
        text = with_include(text, "#include <string.h>")
    if any(o.get("kind") == "static" for o in (lf.eh or {}).get("objects") or []):
        text = static_locals(text, lf.game)
    return frame_pointer(target, string_calls(new_expressions(zero_constants(erase_loops(text)))))


def zero_constants(cpp: str) -> str:
    """A register that holds 0 for the whole function (`xor ebx, ebx`, then only stores and compares through
    it) is written as the literal 0 at each use: `m_Field10 = 0;`, `if (t != 0)`, `f(0, 0)`. That is how the
    game's source wrote it; the compiler makes the register from the count of stores and the `= 0` locals
    (docs/COMPILER_NOTES.md, "The register that holds 0"). A register variable assigned anything else stays."""
    for r in ("r_ebx", "r_esi", "r_edi", "r_ebp"):
        if len(re.findall(r"\b%s\s*(?:[-+|&^*/%%]?=(?!=)|<<=|>>=|\+\+|--)|(?:\+\+|--|&)\s*%s\b" % (r, r), cpp)) != 1:
            continue
        one = re.search(r"^[ \t]*%s = 0;\n" % r, cpp, re.M)
        if not one:
            continue
        cpp = cpp[:one.start()] + cpp[one.end():]
        cpp = re.sub(r"^([ \t]*%s [^;\n]*)\b%s\b(, )?" % (_DECL_TYPE, r), lambda m: m.group(1) if m.group(2) else
                     m.group(1).rstrip(", "), cpp, count=1, flags=re.M)
        cpp = re.sub(r"\(+\s*(?:unsigned\s+)?(?:char|short|int)\s*\)\s*%s\b\)?" % r,
                     lambda m: "0" if m.group(0).count("(") == m.group(0).count(")") else "0)", cpp)
        cpp = re.sub(r"\b%s\b" % r, "0", cpp)
        cpp = re.sub(r"^[ \t]*%s\s*;\n\n?" % _DECL_TYPE, "", cpp, flags=re.M)
    return cpp


_DECL_TYPE = r"(?:unsigned (?:char|short)|int|bool)"   # the types the starter declares register variables with


_ERASE = re.compile(
    r"(?P<i>[ \t]*)(?P<D>r_\w+) -= (?P<X>r_\w+);\n"
    r"(?P<j>[ \t]*)do \{\n"
    r"(?P<k>[ \t]*)(?P<T>r_\w+) = \*\(int\*\)(?P<S>r_\w+);\n"
    r"[ \t]*\*\(int\*\)\((?P=D) \+ (?P=S)\) = (?P=T);\n"
    r"[ \t]*(?P=S) \+= 4;\n"
    r"(?P<end>[ \t]*\} while \((?P=S) != r_\w+\);\n)")


_NEWCTOR = re.compile(
    r"(?P<i>[ \t]*)(?P<v>r_eax|t\d+) = (?P<alloc>\w+\([^;\n]*\));\n"
    r"[ \t]*if \((?P=v)\) \{\n"
    r"[ \t]*(?:r_eax|(?P<Y0>r_\w+)) = \(\((?P<T>\w+)\*\)(?P=v)\)->(?P<ctor>\w+\([^;\n]*\));\n"
    r"(?:[ \t]*(?P<Y>r_\w+) = r_eax;\n)?"
    r"[ \t]*\} else \{\n"
    r"[ \t]*(?P<Z>r_\w+) = 0;\n"
    r"[ \t]*\}\n")


def new_expressions(cpp: str) -> str:
    """`p = operator new(n); if (p) p = p->Ctor(...); else p = 0;`: the game's `new T(...)`. Written with one
    register variable for both, the compiler keeps the allocation and the object in one register and picks
    the others around it; a separate temporary and a conditional expression compile as the game's code does."""
    n = [0]
    # r_eax = DAT_007D43EC; r_eax = sub_0043CE20(72, r_eax); if (r_eax) ...: the first value only feeds the call
    eax = re.compile(r"\br_eax\b")

    def feed(m):
        if len(eax.findall(m[4])) != 1:
            return m.group(0)
        return m[1] + "r_eax = " + m[3] + "(" + eax.sub(m[2], m[4], count=1) + ");\n"
    cpp = re.sub(r"([ \t]*)r_eax = ([^;\n()]+);\n[ \t]*r_eax = (\w+)\(([^;\n]*)\);\n(?=[ \t]*if \(r_eax\) \{\n)",
                 feed, cpp)

    def fix(m):
        y = m["Y"] or m["Y0"] or "r_eax"
        if m["Z"] != y:
            return m.group(0)
        n[0] += 1
        mem = f"mem{n[0]}"
        return (f"{m['i']}int {mem} = {m['alloc']};\n"
                f"{m['i']}{y} = {mem} ? ((({m['T']}*){mem})->{m['ctor']}) : 0;\n")
    return _NEWCTOR.sub(fix, cpp)


_STATIC = re.compile(
    r"(?P<i>[ \t]*)if \(!\((?P<G>DAT_[0-9A-F]{8}) & (?P<bit>\d+)\)\) \{\n"
    r"(?P=i)    \*\(int\*\)&(?P=G) \|= (?P=bit);\n"
    r"(?P<body>(?:(?P=i)    [^\n{}]*;\n){1,2})"
    r"(?P=i)\}\n")


def static_locals(cpp: str, game: str = "") -> str:
    """`if (!(guard & 1)) { guard |= 1; x = f(); }`, with an exception frame that clears the guard's bit again
    when f throws, is a function-local static: `static int x = f();` (or `static T x(args);` for an object
    whose constructor the block calls, with `atexit` for its destructor when it has one). The compiler keeps
    the guard, sets its bits in the order the statics are declared, and writes the frame."""
    renames: List[Tuple[str, str, str]] = []          # (DAT_ name, static's name, "" or the object's type)
    classes: List[str] = []
    guards: Set[str] = set()

    def fix(m):
        lines = [ln.strip() for ln in m["body"].splitlines()]
        ind = m["i"]
        a = re.fullmatch(r"(DAT_[0-9A-F]{8}) = ([^;]+);", lines[-1])
        if a and len(lines) == 2:
            b = re.fullmatch(r"(r_\w+|t\d+) = ([^;]+);", lines[0])
            if not b or b.group(1) != a.group(2):
                return m.group(0)
            a = re.fullmatch(r"(DAT_[0-9A-F]{8}) = ([^;]+);", f"{a.group(1)} = {b.group(2)};")
        if a:
            name = "s_" + a.group(1)[4:]
            t = re.search(r'^extern "C" ([\w ]+?) ' + a.group(1) + r";$", cpp, re.M)
            if not t:
                return m.group(0)
            renames.append((a.group(1), name, ""))
            guards.add(m["G"])
            return f"{ind}static {t.group(1)} {name} = {a.group(2)};\n"
        c = re.fullmatch(r"(DAT_[0-9A-F]{8})\.sub_([0-9A-F]{8})\(([^;]*)\);", lines[0])
        if not c:
            return m.group(0)
        t = re.search(r'^extern "C" (\w+) ' + c.group(1) + r";$", cpp, re.M)
        if not t:
            return m.group(0)
        args = [x for x in _split_args(c.group(3)) if x.strip()]
        ctor = int(c.group(2), 16)
        name = "s_" + c.group(1)[4:]
        if len(lines) == 1:
            cls = f"Class_{ctor:08X}"                 # no destructor: the class is named for its constructor
            classes.append("\n".join([f"class {cls}", "{", "public:", f"    {cls}({', '.join('int' for _ in args)});",
                                      "    char m_pad00[0x4];", "};"]))
        else:
            reg = re.fullmatch(r"(?:r_eax = )?(sub_[0-9A-F]{8})\(\(int\)(sub_[0-9A-F]{8})\);", lines[1])
            code = game_bytes(game, int(reg.group(2)[4:], 16), 10) if reg else None
            if not code or code[0] != 0xB9 or code[5] != 0xE9:
                return m.group(0)                     # not `mov ecx, offset x; jmp destructor`
            dtor = (int(reg.group(2)[4:], 16) + 10 + struct.unpack_from("<i", code, 6)[0]) & 0xFFFFFFFF
            cls = f"Class_{dtor:08X}"                 # registered with atexit: named for its destructor
            params = ", ".join(f"int a{k + 1}" for k in range(len(args)))
            classes.append("\n".join([f"class {cls}", "{", "public:",
                                      f"    {cls}({params}) {{ sub_{ctor:08X}({', '.join(f'a{k + 1}' for k in range(len(args)))}); }}",
                                      f"    void sub_{ctor:08X}({', '.join('int' for _ in args)});",
                                      f"    ~{cls}();", "    char m_pad00[0x4];", "};"]))
        renames.append((c.group(1), name, t.group(1)))
        guards.add(m["G"])
        return f"{ind}static {cls} {name}({', '.join(args)});\n" if args else f"{ind}static {cls} {name};\n"

    out = _STATIC.sub(fix, cpp)
    if out == cpp:
        return cpp
    for dat, name, typ in renames:
        out = re.sub(r'^extern "C" [\w ]+ ' + dat + r";\n", "", out, flags=re.M)
        if typ:
            out = re.sub(r"\b" + dat + r"\.", f"(({typ}*)&{name})->", out)
            out = re.sub(r"&" + dat + r"\b", f"({typ}*)&{name}", out)
        out = re.sub(r"\b" + dat + r"\b", name, out)
    for g in guards:
        if len(re.findall(r"\b" + g + r"\b", out)) == 1:
            out = re.sub(r'^extern "C" [\w ]+ ' + g + r";\n", "", out, flags=re.M)
    if classes:
        heads = list(re.finditer(r"^[A-Za-z_][^\n;{}]*\)\n(?:    : [^\n]*\n)?\{\n", out, re.M))
        if not heads:
            return cpp
        at = heads[-1].start()
        out = out[:at] + "\n\n".join(dict.fromkeys(classes)) + "\n\n" + out[at:]
    return out


# --- issue #435 s3.1 (prototype, variant-gated): statics the narrow rewrite above misses. ---
# Census (work/issue435/s31static/census.py): of 288 guard blocks in the static slice, the commonest
# failing body is `<temp> = f(...); DAT_S = <temp>; local_4 = r_edi;` (58) and `DAT_S = f(...);
# local_4 = r_edi;` (24): the EH state stores (`local_4 = <state-on-entry>; ... local_4 = -1;`) that
# the compiler writes round a throwing initializer. Dropping a store whose variable nothing in the
# block reads (and, for a register, nothing after the block reads either) leaves the shapes
# static_locals already handles. A trailing `return <same value>;` is dropped only when the next
# line returns the static itself (the compiler's first-use inline return, e.g. 0x005117C0).
# s31static2 additions: the lifter also writes the guard as `!(*(int*)&G & bit)` (20 blocks in the
# slice, census2.py), and some guard blocks end in an `} else {` whose body is only a load of the
# static (`r_eax = DAT_S;`) or a repeat of a state-store line from the if-body. The else group is
# optional; fix() only accepts an else body made of those two shapes (else_loads / identical-line).
_STATIC_MULTI = re.compile(
    r"(?P<i>[ \t]*)if \(!\(?(?:\*\(int\*\)&(?P<Ga>DAT_[0-9A-F]{8})|(?P<G>DAT_[0-9A-F]{8})) & (?P<bit>\d+)\)\) \{\n"
    r"(?P=i)    \*\(int\*\)&(?P<Gs>DAT_[0-9A-F]{8}) \|= (?P=bit);\n"
    r"(?P<body>(?:(?P=i)    [^\n{}]*;\n){1,6})"
    r"(?:(?P=i)\} else \{\n(?P<elsebody>(?:(?P=i)    [^\n{}]*;\n){1,3}))?"
    r"(?P=i)\}\n")

_DEAD_STORE = re.compile(r"^(?P<v>(?:local_\w+|a\d+|r_\w+|t\d+)(?:\[\d+\])?) = (?P<rhs>r_\w+|-?\d+);$")
_TEMPDEF = re.compile(r"^(?P<v>r_\w+|t\d+) = (?P<rhs>[^;]+);$")


def _static_cleanup(lines: List[str], tail: str) -> List[str]:
    """Drop EH state stores and dead guard-bit temps from a guard block's body: an assignment of a
    register or a number to a variable no other line in the block reads. A register/temp is kept
    when the text after the block reads it; a `local_N`/`aNN` slot is kept when any later line reads
    it for anything but another such store."""
    lines = list(lines)
    changed = True
    while changed:
        changed = False
        by_var: Dict[str, List[int]] = {}
        for i, ln in enumerate(lines):
            m = _DEAD_STORE.match(ln)
            if m:
                by_var.setdefault(m.group("v"), []).append(i)
        for var, idxs in by_var.items():
            needle = re.escape(var)
            rest = "\n".join(ln for i, ln in enumerate(lines) if i not in idxs)
            if re.search(r"\b" + needle + r"\b(?!\s*=(?!=))", rest):
                continue            # read in the block: data, not a state store
            if re.search(r"\b" + needle + r"\b(?!\s*=(?!=))", tail):
                continue            # read after the block
            lines = [ln for i, ln in enumerate(lines) if i not in idxs]
            changed = True
            break
    return lines


def _wrap_case_statics(text: str, names: Set[str]) -> str:
    """Braces around a switch-case segment holding a converted static (s31static2).

    MSVC rejects a static with an initializer declared directly in a switch body
    (`error C2360: initialization ... is skipped by 'case' label`, measured exp4.py CASE2);
    the same declaration inside its own braces compiles and emits the same guard code
    (CASE3). The lifter drops the braces the original source had, so put one pair around
    the segment from the first converted declaration to the next case/default label (or
    the switch's closing brace). Only insertions are new lines; a declaration already
    inside a nested block needs nothing. Brace depth is counted per line -- the guard
    blocks handled here contain no braces in strings/comments."""
    if not names:
        return text
    lines = text.splitlines()
    depth_before = []
    depth = 0
    for ln in lines:
        depth_before.append(depth)
        depth += ln.count("{") - ln.count("}")
    switches = []          # (header line, closing line, body depth)
    for i, ln in enumerate(lines):
        if re.search(r"\bswitch\s*\(", ln) and "{" in ln:
            # body depth: braces before the header's opening brace, plus that brace
            body_depth = depth_before[i] + ln[:ln.index("{")].count("{") - ln[:ln.index("{")].count("}") + 1
            end = next((j for j in range(i + 1, len(lines)) if depth_before[j] < body_depth), len(lines))
            switches.append((i, end, body_depth))
    inserts: List[Tuple[int, str]] = []      # (line index to insert before, text)
    wrapped = set()
    for d, ln in enumerate(lines):
        dm = re.match(r"^(?P<i>[ \t]*)static\b.*\b(?P<n>s_[0-9A-F]{8})\b\s*(?:[=;(])", ln)
        if not dm or dm.group("n") not in names:
            continue
        span = None
        for sw in switches:
            if sw[0] < d < sw[1] and depth_before[d] == sw[2] and (span is None or sw[2] > span[2]):
                span = sw
        if not span:
            continue
        _hdr, _end, _bd = span
        # segment: from the case/default label above the declaration to the next one (or the
        # switch's closing line); wrap once per segment, from its first converted declaration
        seg_label = _hdr
        seg_end = _end
        for j in range(_hdr + 1, _end):
            if depth_before[j] == _bd and re.match(r"[ \t]*(?:case\b|default\b)", lines[j]):
                if j < d:
                    seg_label = j
                elif j > d:
                    seg_end = j
                    break
        if (span, seg_label) in wrapped:
            continue
        wrapped.add((span, seg_label))
        inserts.append((d, dm.group("i") + "{"))
        inserts.append((seg_end, dm.group("i") + "}"))
    for at, txt in sorted(inserts, key=lambda x: -x[0]):
        lines.insert(at, txt)
    return "\n".join(lines) + ("\n" if text.endswith("\n") else "")


def _subst_temps(expr: str, tempdefs: Dict[str, str], cpp: str, block: str) -> Optional[str]:
    """`expr` with each block-local temp replaced by its definition (parenthesised unless it is a
    call or a plain name/number). A temp read anywhere outside this block keeps the block as it is."""
    for var, rhs in tempdefs.items():
        if not re.search(r"\b" + var + r"\b", expr):
            continue
        expr = re.sub(r"\b" + var + r"\b", rhs if re.fullmatch(r"[\w:.]+(\([^;]*\))?", rhs)
                      or re.fullmatch(r"-?\d+", rhs) else f"({rhs})", expr)
    return expr


def static_locals_general(cpp: str, game: str = "") -> str:
    """static_locals for the shapes it misses (variant reading only, issue #435 s3.1): guard bodies
    carrying EH state stores, a temp-def feeding the initializer (`DAT_S = t + 1;`), an indirect
    call through a register/global function pointer as the initializer, and several statics under
    one packed guard byte. MSVC 7.1 keeps one guard symbol per function and sets its bits in
    declaration order (measured: work/issue435/s31static/exp.py E1/E2/E4/E6), and the checker ties
    each compiled static/guard by agreement to one data address, so the four spellings must stay
    distinct statics under one guard. Anything not recognised is left exactly as it was.
    s31static2 extensions (same variant gate): address-only object DATs (`extern "C" char DAT_S[]`
    with `r_ecx = (int)DAT_S; ((Object*)r_ecx)->sub_ctor(…);`), multi-store int-field blocks
    replayed by a synthetic inline-constructor struct, `} else {` guard continuations whose else
    body is only static loads or a repeated state-store line, and the `!(*(int*)&G & bit)` guard
    spelling. Worked examples and compile experiments: work/issue435/s31static2/."""
    renames: List[Tuple[str, str, str]] = []
    classes: List[str] = []
    guards: Set[str] = set()
    field_renames: List[Tuple[str, List[Tuple[str, int]]]] = []   # multi-store: (static name, [(DAT_, offset)])

    def fix(m):
        ind = m["i"]
        block = m.group(0)
        guard_dat = m["Gs"]
        if guard_dat != (m["Ga"] or m["G"]):
            return m.group(0)
        raw_lines = [ln.strip() for ln in m["body"].splitlines()]
        # `} else {` continuation (s31static2): only loads of a DAT (emitted after the static
        # declaration, validated per-branch) or a verbatim repeat of an if-body assignment (a
        # dead EH-state reset, dropped with the else) are accepted; anything else stays.
        else_loads: List[str] = []
        if m.group("elsebody"):
            for ln in [x.strip() for x in m["elsebody"].splitlines()]:
                if re.fullmatch(r"(?:r_\w+|t\d+|local_\w+|a\d+) = DAT_[0-9A-F]{8};", ln):
                    else_loads.append(ln)
                elif ln in raw_lines and re.fullmatch(
                        r"(?:r_\w+|t\d+|local_\w+|a\d+)(?:\[\d+\])? (?:=|\|=) [^;]+;", ln):
                    pass
                else:
                    return m.group(0)
        else_suffix = "".join(f"{ind}{ln}\n" for ln in else_loads)
        lines = _static_cleanup(raw_lines, cpp[m.end():])
        # `r_edi |= -1;` (all-ones) between the initializer call and its store is the lifter's
        # EH-state restore in register form (census2: only 4FE060/58C670 guard bodies, in both
        # branches); _static_cleanup's `v = ...` dead-store pattern cannot see `|=`.
        lines = [ln for ln in lines if not re.fullmatch(r"r_\w+ \|= -1;", ln)]
        # a trailing return of the stored value, with the static returned right after the block
        a = re.fullmatch(r"(DAT_[0-9A-F]{8}) = ([^;]+);", lines[-1]) if lines else None
        ret = re.fullmatch(r"return ([^;]+);", lines[-1]) if len(lines) >= 2 else None
        if ret and a is None:
            prev = re.fullmatch(r"(DAT_[0-9A-F]{8}) = ([^;]+);", lines[-2])
            if prev and ret.group(1) == prev.group(2) and re.match(
                    r"[ \t]*return " + prev.group(1) + r";", cpp[m.end():]):
                lines = lines[:-1]
                a = prev
        if a is None and lines:
            a = re.fullmatch(r"(DAT_[0-9A-F]{8}) = ([^;]+);", lines[-1])
        tempdefs = {}
        for ln in lines[:-1] if a else lines:
            tm = _TEMPDEF.match(ln)
            if tm:
                if tm.group("v") in tempdefs:
                    return m.group(0)          # defined twice in the block: not a plain feed
                tempdefs[tm.group("v")] = tm.group("rhs")
        if a and all(_TEMPDEF.match(ln) for ln in lines[:-1]):
            if any("(" in rhs and not re.search(r"\b" + v + r"\b", a.group(2))
                   for v, rhs in tempdefs.items()):
                return m.group(0)              # a call whose result the static does not take
            expr = _subst_temps(a.group(2), tempdefs, cpp, block)
            if expr is None or (len(lines) > 1 and not tempdefs):
                return m.group(0)
            t = re.search(r'^extern "C" ([\w ]+?) ' + a.group(1) + r";$", cpp, re.M)
            if not t:
                return m.group(0)
            if any(re.search(r"\b(DAT_[0-9A-F]{8})\b", ln).group(1) != a.group(1) for ln in else_loads):
                return m.group(0)
            renames.append((a.group(1), "s_" + a.group(1)[4:], ""))
            guards.add(guard_dat)
            return f"{ind}static {t.group(1)} {renames[-1][1]} = {expr};\n" + else_suffix
        # multi-store static (s31static2): several int fields of one static, stored in one guard
        # block with no reads between (`A=0; B=0; B=call(…);`, `A=call(…); B=0;`, all-zero triples).
        # Measured (exp3.py): `static int s[2] = {0, f()}` emits no zero stores and a constant
        # triple emits no guard at all, but a synthetic struct whose inline constructor replays
        # the block's stores in order emits exactly the game's guard + stores (EB2/EB3/EB4).
        # Narrow: fields are int DATs at consecutive +4 addresses, every RHS is a constant, a
        # block temp-def, or a call over globals/constants after substitution (a live-in
        # register/local RHS cannot be replayed in a constructor body and bails), and no field
        # DAT is read in any RHS.
        _da = [re.fullmatch(r"(DAT_[0-9A-F]{8}) = ([^;]+);", ln) for ln in lines]
        if sum(x is not None for x in _da) >= 2 and all(
                x is not None or _TEMPDEF.match(ln) for x, ln in zip(_da, lines)):
            _distinct = sorted({x.group(1) for x in _da if x}, key=lambda d: int(d[4:], 16))
            _addrs = [int(d[4:], 16) for d in _distinct]
            _cast_words = {"int", "unsigned", "char", "short", "float", "bool", "void",
                           "Object", "__cdecl", "__stdcall"}
            if _addrs == [_addrs[0] + 4 * k for k in range(len(_addrs))] and all(
                    re.search(r'^extern "C" int ' + d + r";$", cpp, re.M) for d in _distinct) and not any(
                    re.search(r"\b(?:" + "|".join(_distinct) + r")\b", x.group(2)) for x in _da if x):
                _used_temps: Set[str] = set()
                _assigns: List[Tuple[int, str]] = []
                _ok = True
                for x in _da:
                    if not x:
                        continue
                    _rhs0 = re.sub(r"0x[0-9A-Fa-f]+", "", x.group(2))
                    for _tok in re.findall(r"[A-Za-z_]\w*", _rhs0):
                        if _tok in tempdefs:
                            _used_temps.add(_tok)
                        elif _tok.startswith("DAT_") or _tok.startswith("sub_") or _tok in _cast_words:
                            pass
                        else:
                            _ok = False
                    _rhs = _subst_temps(x.group(2), tempdefs, cpp, block)
                    if _rhs is None:
                        _ok = False
                    else:
                        _assigns.append((int(x.group(1)[4:], 16) - _addrs[0], _rhs))
                for _v, _rhs in tempdefs.items():
                    if _v in _used_temps:
                        continue
                    if "(" in _rhs or re.search(r"\b" + re.escape(_v) + r"\b(?!\s*=(?!=))", cpp[m.end():]):
                        _ok = False       # a dropped call, or a temp the tail still reads
                if _ok and not any(re.search(r"\b(DAT_[0-9A-F]{8})\b", ln).group(1) not in _distinct
                                   for ln in else_loads):
                    _base = _distinct[0]
                    _name = "s_" + _base[4:]
                    _cls = f"StaticFields_{_base[4:]}"
                    _body = "; ".join(f"m_Field{_off:02X} = {_rhs}" for _off, _rhs in _assigns)
                    if not re.search(r"^(?:class|struct) " + _cls + r"\b", cpp, re.M):
                        classes.append("\n".join(
                            [f"class {_cls}", "{", "public:",
                             f"    {_cls}() {{ {_body}; }}",
                             *[f"    int m_Field{int(d[4:], 16) - _addrs[0]:02X};" for d in _distinct],
                             "};"]))
                    field_renames.append((_name, [(d, int(d[4:], 16) - _addrs[0]) for d in _distinct]))
                    guards.add(guard_dat)
                    return f"{ind}static {_cls} {_name};\n" + else_suffix
        # object static: [temp-defs feeding the ctor args,] DAT_S.sub_ctor(args); [atexit line]
        # or the member-call spelling ((Object*)r_ecx)->sub_ctor(args); with r_ecx = (int)DAT_S;
        info = None        # (DAT_S, ctor hex, args text, ctor line index, owner line index or -1, extern type or "char[]")
        for j, ln in enumerate(lines):
            cm = re.fullmatch(r"(DAT_[0-9A-F]{8})\.sub_([0-9A-F]{8})\(([^;]*)\);", ln)
            if cm:
                info = (cm.group(1), cm.group(2), cm.group(3), j, -1, "")
                break
            mm = re.fullmatch(r"\(\(Object\*\)(?P<v>r_\w+)\)->sub_(?P<ctor>[0-9A-F]{8})\((?P<args>[^;]*)\);", ln)
            if mm and j > 0:
                owner = _TEMPDEF.match(lines[j - 1])
                om = re.fullmatch(r"\(int\)(&?)(DAT_[0-9A-F]{8})", owner.group("rhs")) if owner else None
                if om and owner.group("v") == mm.group("v"):
                    _dat0 = om.group(2)
                    # Address-only DAT (extern "C" char DAT_S[]): the lifter only ever takes its
                    # address (`(int)DAT_S`, `(int)&DAT_S`, `&DAT_S`); census2 counted 20 such
                    # blocks. The receiver cast is the lifter's generic `Object`, which has no
                    # constructor to initialise a static with, so the class synthesis below
                    # (Class_<ctor>, or Class_<dtor> with an atexit line) is reused unchanged --
                    # it is what the typed cases already compile to (exp2.py EA1/EA2). The
                    # `(int)&DAT_S` owner form is accepted only here: with a scalar-typed DAT
                    # (e.g. 0x004A4210's int fields) a bare DAT_ read is a value, not an object.
                    if re.search(r'^extern "C" char ' + _dat0 + r"\[\];$", cpp, re.M):
                        _rest = re.sub(r'^extern "C" char ' + _dat0 + r"\[\];\n", "", cpp, flags=re.M)
                        _n_all = len(re.findall(r"\b" + _dat0 + r"\b", _rest))
                        _n_addr = len(re.findall(
                            r"\(int\)\(&" + _dat0 + r"\)|\(int\)&?" + _dat0 + r"\b|&" + _dat0 + r"\b", _rest))
                        if _n_all == _n_addr:
                            info = (_dat0, mm.group("ctor"), mm.group("args"), j, j - 1, "char[]")
                    elif not om.group(1):
                        _tm = re.search(r'^extern "C" (\w+) ' + _dat0 + r";$", cpp, re.M)
                        if _tm:
                            info = (_dat0, mm.group("ctor"), mm.group("args"), j, j - 1, _tm.group(1))
                    if info:
                        break
        if not info:
            return m.group(0)
        _dat_s, _ctor_hex, _args0, cj, owner_i, _ext_typ = info
        pre = lines[:owner_i] if owner_i >= 0 else lines[:cj]
        post = lines[cj + 1:]
        if not all(_TEMPDEF.match(ln) for ln in pre):
            return m.group(0)
        tempdefs = { _TEMPDEF.match(ln).group("v"): _TEMPDEF.match(ln).group("rhs") for ln in pre }
        if any("(" in rhs and not re.search(r"\b" + v + r"\b", _args0)
               for v, rhs in tempdefs.items()):
            return m.group(0)
        args_s = _subst_temps(_args0, tempdefs, cpp, block) if _args0.strip() else ""
        if args_s is None:
            return m.group(0)
        c = re.fullmatch(r"(DAT_[0-9A-F]{8})\.sub_([0-9A-F]{8})\(([^;]*)\);",
                         f"{_dat_s}.sub_{_ctor_hex}({args_s});")
        if not c or len(post) > 1:
            return m.group(0)
        t = re.search(r'^extern "C" (\w+) ' + c.group(1) + r";$", cpp, re.M) if not _ext_typ else None
        if not _ext_typ and not t:
            return m.group(0)
        if any(re.search(r"\b(DAT_[0-9A-F]{8})\b", ln).group(1) != c.group(1) for ln in else_loads):
            return m.group(0)
        args = [x for x in _split_args(c.group(3)) if x.strip()]
        ctor = int(c.group(2), 16)
        name = "s_" + c.group(1)[4:]
        if not post:
            cls = f"Class_{ctor:08X}"
            if not re.search(r"^class " + cls + r"\b", cpp, re.M):
                classes.append("\n".join([f"class {cls}", "{", "public:", f"    {cls}({', '.join('int' for _ in args)});",
                                          "    char m_pad00[0x4];", "};"]))
        else:
            reg = re.fullmatch(r"(?:r_\w+ = )?(sub_[0-9A-F]{8})\(\(int\)(sub_[0-9A-F]{8})\);", post[0])
            # an atexit line whose argument was a temp-def, already substituted, still matches above
            code = game_bytes(game, int(reg.group(2)[4:], 16), 10) if reg else None
            if not reg or not code or code[0] != 0xB9 or code[5] != 0xE9:
                return m.group(0)
            dtor = (int(reg.group(2)[4:], 16) + 10 + struct.unpack_from("<i", code, 6)[0]) & 0xFFFFFFFF
            cls = f"Class_{dtor:08X}"
            params = ", ".join(f"int a{k + 1}" for k in range(len(args)))
            calls = ", ".join(f"a{k + 1}" for k in range(len(args)))
            if not re.search(r"^class " + cls + r"\b", cpp, re.M):
                classes.append("\n".join([f"class {cls}", "{", "public:",
                                          f"    {cls}({params}) {{ sub_{ctor:08X}({calls}); }}",
                                          f"    void sub_{ctor:08X}({', '.join('int' for _ in args)});",
                                          f"    ~{cls}();", "    char m_pad00[0x4];", "};"]))
        renames.append((c.group(1), name, _ext_typ or t.group(1)))
        guards.add(guard_dat)
        return (f"{ind}static {cls} {name}({', '.join(args)});\n" if args
                else f"{ind}static {cls} {name};\n") + else_suffix

    out = _STATIC_MULTI.sub(fix, cpp)
    if out == cpp:
        return cpp
    for dat, name, typ in renames:
        out = re.sub(r'^extern "C" [\w ]+ ' + dat + r"(\[\])?;\n", "", out, flags=re.M)
        if typ == "char[]":
            # address-only object static (see above): every surviving use was checked to be an
            # address form, so `(int)DAT_S`/`&DAT_S` become `(int)&s_S`/`&s_S` -- one compiled
            # static symbol, tied by agreement to the old DAT_ address (msvc_verify.tie_static).
            out = re.sub(r"\(int\)\(&" + dat + r"\)", f"(int)&{name}", out)
            out = re.sub(r"\(int\)&?" + dat + r"\b", f"(int)&{name}", out)
            out = re.sub(r"&" + dat + r"\b", f"&{name}", out)
            out = re.sub(r"\b" + dat + r"\b", name, out)
        elif typ:
            out = re.sub(r"\b" + dat + r"\.", f"(({typ}*)&{name})->", out)
            out = re.sub(r"&" + dat + r"\b", f"({typ}*)&{name}", out)
            out = re.sub(r"\b" + dat + r"\b", name, out)
        else:
            out = re.sub(r"\b" + dat + r"\b", name, out)
    for _base_name, _fields in field_renames:
        for _dat, _off in _fields:
            out = re.sub(r'^extern "C" [\w ]+ ' + _dat + r"(\[\])?;\n", "", out, flags=re.M)
            out = re.sub(r"&" + _dat + r"\b", f"&{_base_name}.m_Field{_off:02X}", out)
            out = re.sub(r"\b" + _dat + r"\b", f"{_base_name}.m_Field{_off:02X}", out)
    for g in guards:
        if len(re.findall(r"\b" + g + r"\b", out)) == 1:
            out = re.sub(r'^extern "C" [\w ]+ ' + g + r";\n", "", out, flags=re.M)
    if classes:
        heads = list(re.finditer(r"^[A-Za-z_][^\n;{}]*\)\n(?:    : [^\n]*\n)?\{\n", out, re.M))
        if not heads:
            return cpp
        at = heads[-1].start()
        out = out[:at] + "\n\n".join(dict.fromkeys(classes)) + "\n\n" + out[at:]
    return _wrap_case_statics(out, {n for _d, n, _t in renames} | {b for b, _f in field_renames})


def float_static_reading(cpp: str) -> str:
    """`static int s_X = (int)f(...);` where f is declared to return float is the lifter's int
    reading of a float static (`static float s_X = f(...);`): the int spelling compiles to a
    __ftol2 call and a mov store, the game does `fstp dword ptr [s]` (measured E3a/E3b). Plain
    reads of the int slot become `*(int*)&s_X` (the bit copy, E5a); a `*(float*)&s_X` read stays
    a float read. Variant reading only: the main reading is unchanged."""
    out = cpp
    todo = [(m.group(1), m.group(2)) for m in
            re.finditer(r"static int (s_[0-9A-F]{8}) = \(int\)(\w+)\(", out)]
    for name, callee0 in todo:
        # find this name's own declaration (earlier names may already have been rewritten)
        m = re.search(r"^(?P<i>[ \t]*)static int " + re.escape(name) + r" = \(int\)(?P<callee>\w+)\((?P<args>[^;]*)\);\n", out, re.M)
        if not m:
            continue
        if not re.search(r"float[ \t\*]+(?:__cdecl[ \t]+)?" + m.group("callee") + r"\s*\(", out):
            continue
        dcl, hold, hold_addr = "\x00DCL\x00", "\x00FLOAT\x00", "\x00ADDR\x00"
        out = out[:m.start()] + f"{m.group('i')}static float {dcl} = {m.group('callee')}({m.group('args')});\n" + out[m.end():]
        out = out.replace(f"*(float*)&{name}", hold)
        out = out.replace(f"(float*)&{name}", hold)
        out = out.replace(f"&{name}", hold_addr)
        out = re.sub(r"\b" + re.escape(name) + r"\b", f"*(int*)&{name}", out)
        out = out.replace(hold, f"*(float*)&{name}")
        out = out.replace(hold_addr, f"&{name}")
        out = out.replace(dcl, name)
    return out


_STRLEN = re.compile(
    r"(?P<i>[ \t]*)(?P<P>r_\w+) = (?P<S>[^;\n]+);\n"
    r"[ \t]*(?P<Q>r_\w+) = (?P=P) \+ 1;\n"
    r"[ \t]*do \{\n[ \t]*(?P<T>t\d+) = \*\(bool\*\)(?P=P);\n[ \t]*(?P=P) \+= 1;\n[ \t]*\} while \((?P=T)\);\n"
    r"[ \t]*(?P=P) -= (?P=Q);\n")
_STRCPY = re.compile(
    r"(?P<i>[ \t]*)do \{\n[ \t]*(?P<T>t\d+) = \*\(bool\*\)(?P<S>r_\w+);\n"
    r"[ \t]*\*\(bool\*\)(?P<D>r_\w+) = \*\(bool\*\)(?P=S);\n"
    r"[ \t]*(?P=S) \+= 1;\n[ \t]*(?P=D) \+= 1;\n[ \t]*\} while \((?P=T)\);\n")


def with_include(cpp: str, line: str) -> str:
    """cpp with an #include line put after its leading comment block."""
    return line + "\n\n" + cpp if not cpp.startswith("//") else re.sub(
        r"\A((?://[^\n]*\n)+\n?)", lambda m: m.group(1) + line + "\n\n", cpp, count=1)


def string_calls(cpp: str) -> str:
    """The compiler's own strlen / strcpy loops (it expands the <string.h> functions itself): written as the
    calls, they compile to the same loops; written as loops, to other code (0x0048AAE0)."""
    out = _STRLEN.sub(lambda m: f"{m['i']}{m['P']} = strlen((const char*)({m['S']}));\n", cpp)
    out = _STRCPY.sub(lambda m: f"{m['i']}strcpy((char*){m['D']}, (const char*){m['S']});\n", out)
    if out != cpp and "#include <string.h>" not in out:
        out = with_include(out, "#include <string.h>")
    return out


def erase_loops(cpp: str) -> str:
    """The copy loop of an inlined vector erase (`sub edx, edi; mov ebx, [eax]; mov [edx+eax], ebx; add eax, 4`)
    is a second pointer walking with the first in the source (`*d++ = *s++`): the compiler turned it into
    one offset. Written with the offset, the loop compiles to other registers."""
    def fix(m):
        if m["X"] != m["S"] and f"{m['S']} = {m['X']};" not in cpp[max(0, m.start() - 300):m.start()]:
            return m.group(0)                  # the walk must start where the offset was taken
        rest = cpp[m.end():]
        nxt = re.search(r"\b%s\b(\s*[-+*/&|^]?=(?!=))?" % m["D"], rest)
        if nxt and not (nxt.group(1) and nxt.group(1).strip() == "="):
            return m.group(0)                  # the offset is read after the loop: leave it
        k = m["k"]
        return (f"{m['j']}do {{\n{k}{m['T']} = *(int*){m['S']};\n{k}*(int*){m['D']} = {m['T']};\n"
                f"{k}{m['D']} += 4;\n{k}{m['S']} += 4;\n{m['end']}")
    return _ERASE.sub(fix, cpp)


FRAME_PRAGMA = '#pragma optimize("y", off)'


def has_frame_pointer(target: bytes) -> bool:
    """True when the function sets up ebp as a frame pointer (push ebp; mov ebp, esp). The game's
    usual flags leave that out, so such a function was built with frame pointers kept."""
    return target[:3] in (b"\x55\x8B\xEC", b"\x55\x89\xE5")


def frame_pointer(target: bytes, code: str) -> str:
    """code with frame pointers kept, when the target function keeps one."""
    if not has_frame_pointer(target) or FRAME_PRAGMA in code:
        return code
    lines = code.split("\n")
    k = 0
    while k < len(lines) and lines[k].startswith("//"):
        k += 1
    lines[k:k] = ["// This function keeps a frame pointer (push ebp; mov ebp, esp), so it is built with them on.",
                  FRAME_PRAGMA]
    return "\n".join(lines)


def bit_decls(off: int, bits: Set[int]) -> List[str]:
    """Member lines for a byte whose bits are used one at a time: the used bits by name, the bits
    below them as unnamed filler."""
    out: List[str] = []
    at = 0
    for bit in sorted(bits):
        if bit > at:
            out.append(f"    unsigned char : {bit - at};")
        out.append(f"    unsigned char m_Field{off:02X}_bit{bit} : 1; // +0x{off:02X}, bit {bit}")
        at = bit + 1
    return out


def render(lf: Lifter, symbol: str, va_label: str, n: int) -> str:
    names = lf.names
    is_method = lf.is_method
    cls = names["cls"]
    tmpl = names["template"]
    if is_method:
        lf.cls_ref = (cls if not tmpl else f"{cls}<{', '.join(tmpl[1])}>")
    stmts = lf.stmts
    lf.finish_eh_inline_ctors()
    forward_float_returns(lf)
    inline_temps(stmts)
    if getattr(lf, "int64test", False):
        stmts = lf.stmts = fold_int64_zero(stmts)

    def note_whole(ss):
        for st in ss:
            for e0 in st.exprs():
                for e in walk(e0):
                    if isinstance(e, Field) and e.off in lf.bits:
                        lf.whole_bytes.add(e.off)
            if isinstance(st, SBlock):
                note_whole(st.body)
                note_whole(st.other)
    note_whole(stmts)
    if lf.ret_width == 1:
        stmts = lf.stmts = fold_result_returns(stmts)
    lf.local_groups = local_groups(lf)
    lf.local_alias = {m: txt for m, (txt, _n) in lf.local_groups.items()}
    rt, _fl = Renderer(lf).ret_type()
    if lf.cdtor:
        rt = "void"
    elif rt == "void":
        # The flip-value reading cannot discard a result used by recursion.
        own_calls = lf.struct("@self")["methods"] if is_method else lf.funcs
        recursive = own_calls.get(names["meth"])
        if recursive and recursive.used:
            rt = recursive.ret
    if getattr(lf, "loopcounter", False):
        stmts = fold_loopcounter(stmts, lf)
    if getattr(lf, "zeroarm", False):
        stmts = fold_zeroarm(stmts, lf)
    stmts = structure(stmts)
    if not getattr(lf, "switch_goto", False):
        stmts = switch_bodies(stmts)
    if lf.eh_new_slots or lf.eh_deletes:
        stmts = eh_new_fold(lf, stmts)
        if rt == "int" and any(isinstance(st, SRet) and isinstance(st.val, NewExpr) for st in stmts):
            rt = "ptr:void"
    stmts = merge_store_returns(stmts, lf)
    if lf.eh_local:
        scope_locals(lf, stmts)
    inits: List[S] = []
    if lf.cdtor == "ctor":
        lf.declare_eh_members()
        stmts, inits = cdtor_inits(stmts, getattr(lf, "eh_declared", ()) or ())
        # A call interleaved with body statements cannot always move to an
        # initializer list. Keep the calls instead of inventing a default ctor.
        if not inits and any(isinstance(st, SInit) and st.args for st in stmts):
            lf.retry_cdtor = True
    # Fields: lay out the class (offsets are what matter; types are guesses).
    if lf.cdtor == "dtor" and lf.base is not None and not any(off < 4 for off in lf.fields):
        lf.has_vptr = True                    # its base is written with a virtual function
    has_vptr = is_method and (lf.has_vptr or bool(lf.struct("@self")["virtuals"]))
    pos = 4 if has_vptr else 0
    layout: Dict[int, str] = {}
    decls: List[str] = []
    base_offs = {l.off for l, _r in ((lf.base or {}).get("stores") or [])}
    if base_offs:
        pos = max(pos, (max(l.off + l.size for l, _r in lf.base["stores"]) + 3) & ~3)
    if is_method:
        for off in sorted(lf.fields):
            if off in base_offs:
                layout[off] = lf.fields[off]["kind"]
                continue                      # the base class's member
            f = lf.fields[off]
            if f["kind"].startswith("obj:") and lf.eh_types.get(f["kind"][4:], {}).get("inline_body") is not None:
                size = f["size"]            # an extracted inline-constructor member: its true size
            else:
                size = f["size"] if not f["kind"].startswith("obj:") else 1
            align = 1 if f["kind"].startswith("obj:") else min(size, 4)
            if off < pos or off % align:
                continue
            if off > pos:
                decls.append(f"    char m_pad{pos:02X}[0x{off - pos:X}];")
            layout[off] = f["kind"]
            if off in lf.bits and off not in lf.whole_bytes and size == 1:
                decls += bit_decls(off, lf.bits[off])
                pos = off + 1
                continue
            decls.append(f"    {ctype(f['kind'])} m_Field{off:02X}; // +0x{off:02X}")
            pos = off + size
    lf.layout = layout

    # Types of things the code uses, now that every use is known.
    argc = lf.max_arg_for_tail() if lf.insns else 0
    if getattr(lf, "ret_pop", None) is not None:
        argc = max(argc, lf.ret_pop // 4)
    params = ", ".join(f"{ctype(lf.arg_types.get(k, 'int'))} a{k}" for k in range(1, argc + 1))
    body = render_body(lf, stmts, rt)

    out: List[str] = []
    out.append(f"// {symbol} ({va_label}, {n} bytes)")
    out.append("// Starter code written from the disassembly. Names and types are guesses; rename and")
    out.append("// retype them as you work it out. Calls and globals already use their real addresses.")
    if lf.notes:
        for t in lf.notes[:6]:
            out.append(f"// Note: {t}.")
    out.append("")

    # helper structs (objects this function calls methods on)
    eh_sizes(lf)
    for st in lf.structs.values():
        for method, callee in list(st["methods"].items()):
            if getattr(callee, "folded", False) and not any(method + "(" in line for line in body):
                del st["methods"][method]
    for name in sorted(k for k in lf.structs if k != "@self" and k not in lf.eh_types):
        st = lf.structs[name]
        if not st["methods"] and not st["virtuals"] and lf.eh_news \
                and not re.search(rf"\b{re.escape(name)}\b", "\n".join(body + decls)):
            continue                              # nothing left that uses it (its one call became a `new`)
        out += struct_decl(lf, name, st) + [""]
    for name in sorted((n for n in lf.eh_types if not lf.eh_types[n].get("guard")
                        and lf.eh_types[n].get("inline_body") is None),
                       key=lambda n: (bool(lf.eh_types[n].get("inner")), n)):
        out += eh_class_decl(lf, name, lf.eh_types[name]) + [""]
    out += dyn_cast_decls(lf)
    # extern "C" globals and functions
    ext: List[str] = []
    for sym in sorted(lf.globals):
        if sym in lf.funcs and lf.globals[sym]["form"] == "address":
            continue  # taking the address of a function needs only its prototype
        g = lf.globals[sym]
        if g["form"] == "scalar":
            ext.append(f'extern "C" {ctype(g["type"])} {sym};')
        elif g["form"] == "array":
            ext.append(f'extern "C" {ctype(g["type"])} {sym}[];')
        elif g["form"] == "object":
            ext.append(f'extern "C" Object {sym};')
        else:
            ext.append(f'extern "C" char {sym}[];')
    for name in sorted(lf.funcs):
        c = lf.funcs[name]
        if not is_method and name == names["meth"]:
            continue  # the definition itself declares a recursive function
        if name == "sub_0043CE00" and getattr(c, "new_only", False) and f"{name}(" not in "\n".join(body):
            continue                          # the global operator new, only ever reached through `new`
        kw = "__stdcall" if c.conv == "stdcall" else "__cdecl"
        # extern "C" says "cannot throw" to this compiler: with only such calls it leaves the exception frame
        # out. A function with a frame calls C++ functions (the name still carries the address).
        lang = "" if lf.eh_first is not None else 'extern "C" '
        ext.append(f'{lang}{ctype(c.ret)} {kw} {name}({c.params()});')
    if ext:
        out += ext + [""]
    for name in sorted(n for n in lf.eh_types
                       if lf.eh_types[n].get("guard") or lf.eh_types[n].get("inline_body") is not None):
        out += eh_class_decl(lf, name, lf.eh_types[name]) + [""]     # its inline bodies call the functions above
    bases_done: Set[int] = set()
    for name in sorted(lf.eh_news):
        out += eh_new_decl(name, lf.eh_news[name], bases_done) + [""]

    sig_ret = ctype(rt)
    if not is_method:
        kw = "__stdcall" if getattr(lf, "ret_pop", 0) else "__cdecl"
        out.append(f"{sig_ret} {kw} {names['meth']}({params or 'void'})")
        out.append("{")
        out += body
        out.append("}")
        return "\n".join(out) + "\n"

    own = lf.struct("@self")
    members: List[str] = []
    virt = dict(own["virtuals"])
    own_decl = f"{sig_ret} {names['meth']}({', '.join(ctype(lf.arg_types.get(k, 'int')) + f' a{k}' for k in range(1, argc + 1))})"
    written_dtor = lf.cdtor == "dtor" and (lf.own_vt or lf.base is None or bool(body))
    base_cls = ""
    if lf.cdtor:
        plist = ', '.join(ctype(lf.arg_types.get(k, 'int')) + f' a{k}' for k in range(1, argc + 1))
        own_decl = f"{cls}({plist})" if lf.cdtor == "ctor" else (f"~{cls}()" if written_dtor else f"{cls}()")
        if lf.base is not None:
            base_cls = f"Class_{lf.base['dtor'] if lf.base['dtor'] is not None else lf.base['ctor']:08X}"
            if getattr(lf, "real_ctors", False) and lf.cdtor == "ctor" and lf.base["dtor"] is not None \
                    and lf.base["ctor"] is not None and not lf.base.get("stores"):
                base_cls = f"Class_{lf.base['ctor']:08X}_and_{lf.base['dtor']:08X}"
            if base_cls not in lf.eh_types:  # a member can have the base's type
                out += cdtor_base_decl(lf, base_cls, written_dtor) + [""]
        elif lf.has_vptr and not virt and lf.own_slot is None:
            members.append("    virtual void vfunc_00();")
    if lf.own_slot is not None:
        virt[lf.own_slot] = "@own"
    if virt:
        for s in range(0, max(virt) + 1):
            c = virt.get(s)
            if c == "@own":
                members.append(f"    virtual {own_decl};")
            elif c is None:
                members.append(f"    virtual void vfunc_{s:02d}();")
            else:
                members += c.decls(virtual=True)
    if lf.own_slot is None:
        members.append(f"    {own_decl};")
    for mname in sorted(own["methods"]):
        if mname == names["meth"]:
            continue                          # it calls itself
        members += own["methods"][mname].decls()
    cbody = [f"class {cls}", "{", "public:"] + members + decls + ["};"]
    defn = [f"{sig_ret} {lf.cls_ref if tmpl else cls}::{names['meth']}({params})", "{"] + body + ["}"]
    ns = names["ns"]
    if lf.cdtor:
        if base_cls:
            cbody[0] += f" : public {base_cls}"
        if lf.cdtor == "ctor":
            ilist = cdtor_init_list(lf, inits, base_cls)
            defn = [f"{cls}::{cls}({params})"] + ([f"    : {', '.join(ilist)}"] if ilist else []) + ["{"] + body + ["}"]
        elif written_dtor:
            defn = [f"{cls}::~{cls}()", "{"] + body + ["}"]
        else:
            # the class declares no destructor: the compiler writes the one at this address itself (it does not
            # store the vtable). This constructor is only here to make the compiler write it out.
            defn = ["// The class declares no destructor, so the compiler writes the one here itself. This constructor",
                    "// is not the game's: it only makes the compiler write that destructor out.",
                    f"{cls}::{cls}()", "{", "}"]
            out.insert(0, "// verify: python portal/verify.py x --match '??1" + "@".join([cls] + list(reversed(ns))) + "@@'")
    if tmpl:
        fwd = []
        tparams = []
        for k, a in enumerate(tmpl[1]):
            if re.fullmatch(r"-?\d+", a):
                tparams.append(f"int N{k}")
                continue
            tparams.append(f"class T{k}")
            if not re.fullmatch(r"[A-Za-z_][\w:]*", a) or \
                    a in ("void", "bool", "char", "short", "int", "long", "float", "double", "unsigned", "signed"):
                continue                                         # a built-in type, a pointer, ...: nothing to declare
            parts = split_scopes(a)
            fwd.append("".join(f"namespace {p} {{ " for p in parts[:-1]) + f"class {parts[-1]};" + " }" * (len(parts) - 1))
        out += fwd + ([""] if fwd else [])
        cbody[0] = f"template <{', '.join(tparams)}> class {cls}"
        full = "::".join(ns + [lf.cls_ref])
        defn[0] = f"template <> {sig_ret if not rt.startswith('ptr:') else ctype(rt).replace(lf.cls_ref, full)} " \
                  f"{full}::{names['meth']}({params})"
        if ns:
            out.append("".join(f"namespace {p} {{ " for p in ns))
            out += cbody
            out.append(" ".join("}" for _ in ns))
        else:
            out += cbody
        out += [""] + defn
        return "\n".join(out) + "\n"
    if not lf.cdtor and not names["meth"].startswith("sub_") and (lf.eh_news or lf.eh_types):
        # A constructor or allocation helper can emit other functions alongside a named method.
        match = "@".join([names["meth"], cls] + list(reversed(ns))) + "@@"
        out.insert(0, f"// verify: python portal/verify.py x --match '?{match}'")
    if ns:
        out.append(" ".join(f"namespace {p} {{" for p in ns))
        out.append("")
    out += cbody + [""] + defn
    if ns:
        out += ["", " ".join("}" for _ in ns)]
    return "\n".join(out) + "\n"


def _tests(cond: E, d: SDef) -> bool:
    if isinstance(cond, Temp):
        return cond.d is d
    return isinstance(cond, Cmp) and cond.op == "!=" and isinstance(cond.a, Temp) and cond.a.d is d \
        and isinstance(cond.b, Num) and cond.b.v == 0


def _eh_const_size(lf, stmts: List[S], k: int, e: E, depth: int = 0) -> Optional[int]:
    """The constant an allocation size expression proves to be, or None (issue #435 3.1 delete).

    A literal proves itself. A register variable or temporary proves itself only when the statements
    before the block define it from constants alone (`r_ecx = 16 * 4`): the scan stops at a label or
    block (a value could arrive from another path) and at any reassignment to a non-constant. A size
    that depends on a parameter is an array allocation, not a plain `new T`, and stays raw."""
    if depth > 8 or e is None:
        return None
    if isinstance(e, Num):
        return e.v & 0xFFFFFFFF
    if isinstance(e, Cast):
        return _eh_const_size(lf, stmts, k, e.a, depth + 1)
    if isinstance(e, Un) and e.op == "-":
        v = _eh_const_size(lf, stmts, k, e.a, depth + 1)
        return None if v is None else (-v) & 0xFFFFFFFF
    if isinstance(e, Bin) and e.op in ("+", "-", "*", "<<", ">>", "&", "|", "^"):
        a = _eh_const_size(lf, stmts, k, e.a, depth + 1)
        b = _eh_const_size(lf, stmts, k, e.b, depth + 1)
        if a is None or b is None:
            return None
        r = {"+" : a + b, "-": a - b, "*": a * b, "<<": a << b, ">>": a >> b,
             "&": a & b, "|": a | b, "^": a ^ b}[e.op]
        return r & 0xFFFFFFFF
    if isinstance(e, Temp):
        d = e.d
        return _eh_const_size(lf, stmts, k, d.value, depth + 1) if isinstance(d, SDef) else None
    if isinstance(e, Var):
        for j in range(min(k, len(stmts)) - 1, -1, -1):
            st = stmts[j]
            if isinstance(st, SAssign) and isinstance(st.lhs, Var) and st.lhs.name == e.name:
                if st.op != "=":
                    return None
                return _eh_const_size(lf, stmts, j, st.rhs, depth + 1)
            if isinstance(st, (SLabel, SCase, SBlock, SIf, SGoto, SRet, SCtor, SScopeEnd, SInit)):
                return None
        return None
    return None


def eh_new_fold(lf, stmts: List[S]) -> List[S]:
    """`p = Alloc(n); if (p) x = p->Ctor(args); else x = 0;` with the memory kept for the exception frame's
    clean-up code is the game's `x = new T(args)`: one expression, whose class says how it allocates."""
    out: List[S] = []
    i = 0
    while i < len(stmts):
        st = stmts[i]
        if isinstance(st, SBlock):
            st.body = eh_new_fold(lf, st.body)
            if st.other:
                st.other = eh_new_fold(lf, st.other)
        got = None
        if isinstance(st, (SDef, SAssign)) and getattr(st, "eh_new", None) and i + 1 < len(stmts):
            # the allocation, then the copies of it into registers and into the exception frame's
            # slot for the delete object (`r_esi = r_eax; local_10 = r_esi;`), then the block that
            # tests it. The slot store is dropped only if the fold below proves out.
            alias: Set[str] = {st.lhs.name} if isinstance(st, SAssign) and isinstance(st.lhs, Var) else set()
            between: List[S] = []
            k = i + 1
            while k < len(stmts) and isinstance(stmts[k], SAssign) and stmts[k].op == "=":
                nx = stmts[k]
                rhs = nx.rhs
                is_copy = (isinstance(rhs, Temp) and isinstance(st, SDef) and rhs.d is st) \
                    or (isinstance(rhs, Var) and rhs.name in alias)
                is_slot = isinstance(nx.lhs, Local) and re.fullmatch(r"local_[0-9A-F]+", nx.lhs.name) \
                    and (-int(nx.lhs.name[6:], 16)) in getattr(lf, "eh_deletes", {}) and is_copy
                if is_copy or is_slot:
                    if isinstance(nx.lhs, Var):
                        alias.add(nx.lhs.name)
                    k += 1
                    continue
                # an unrelated plain assignment between the allocation and its test (`r_edi = 0`):
                # it is not part of the new-expression, but it must stay in the body, before it
                if isinstance(nx.lhs, Var) and nx.lhs.name not in alias \
                        and not any(isinstance(n2, Call) for n2 in walk(rhs)) \
                        and not any((isinstance(n2, Var) and n2.name in alias) or
                                    (isinstance(n2, Temp) and isinstance(st, SDef) and n2.d is st)
                                    for n2 in walk(rhs)):
                    between.append(nx)
                    k += 1
                    continue
                break
            if k < len(stmts):
                got = _new_at(lf, st, stmts, k)
        if got:
            new_stmts, upto = got
            new_stmts = between + list(new_stmts)
            drop = getattr(lf, "eh_new_drop", None)
            if drop is not None:
                out[:] = [x for x in out if x is not drop]
                lf.eh_new_drop = None
            out += new_stmts
            i = upto
            continue
        out.append(st)
        i += 1
    return out


def _new_at(lf, d, stmts: List[S], k: int):
    blk = stmts[k]
    alloc = d.value if isinstance(d, SDef) else d.rhs
    if not (isinstance(blk, SBlock) and blk.kind in ("if", "ifelse") and isinstance(alloc, Call)
            and alloc.callee.kind == "func" and alloc.args and len(alloc.args) == 1):
        return None
    # The allocation size need not be a literal in the lifted body (issue #435 3.1 delete): thread
    # the size expression through and fold only when it proves constant from the statements above
    # (`r_ecx = 64` then `Alloc(r_ecx)`). A parameter-dependent size is an array allocation, never a
    # plain `new T`, so it stays the raw call.
    size_expr = alloc.args[0]
    size_val = _eh_const_size(lf, stmts, k, size_expr)
    if size_val is None:
        return None
    cond = blk.cond
    if isinstance(cond, Cmp) and cond.op == "!=" and isinstance(cond.a, Var) and isinstance(cond.b, Num) and cond.b.v == 0:
        cond = cond.a
    if isinstance(cond, Var):                # if (r_eax): the copy
        di = next((j for j, s in enumerate(stmts) if s is d), k - 1)
        if not any(isinstance(s, SAssign) and isinstance(s.lhs, Var) and s.lhs.name == cond.name
                   for s in stmts[di:k]):
            return None
    elif not (isinstance(d, SDef) and _tests(cond, d)):
        return None

    alias: Set[str] = {cond.name} if isinstance(cond, Var) else set()

    def is_obj(e):
        return (isinstance(e, Temp) and e.d is d) or (isinstance(e, Var) and e.name in alias)
    # register moves before the constructor's call (`r_ecx = a1; r_ecx = r_eax;`) are the compiler passing
    # the arguments and the object: not statements of the source
    body = list(blk.body)
    while body and isinstance(body[0], SAssign) and body[0].op == "=" and isinstance(body[0].lhs, Var) \
            and not any(isinstance(n, Call) for n in walk(body[0].rhs)):
        if is_obj(body[0].rhs):
            alias.add(body[0].lhs.name)
        else:
            alias.discard(body[0].lhs.name)
        body.pop(0)
    c = body[0] if body and isinstance(body[0], SDef) and isinstance(body[0].value, Call) \
        and body[0].value.callee.kind == "method" and body[0].value.obj is not None and is_obj(body[0].value.obj) else None
    if c is None:
        # Inline constructor (issue #435 3.1 delete): no call on the new object; the block only stores
        # constants into it. Only that plain-stores shape folds, to a class with an inline constructor
        # holding those stores, named for the clean-up's free function as eh_new_decl names its bases.
        # Anything else (an inner allocation, a call, a branch) stays the raw allocation.
        def inline_of(e):
            if not isinstance(e, Deref):
                return None
            if is_obj(e.addr):
                return 0, e.size
            if isinstance(e.addr, Bin) and e.addr.op == "+" and is_obj(e.addr.a) and isinstance(e.addr.b, Num):
                return e.addr.b.v, e.size
            return None
        oth = (blk.other or [None])[0] if blk.kind == "ifelse" and len(blk.other or []) == 1 else None
        if body and oth is not None and isinstance(oth, SAssign) and oth.op == "=" \
                and _eh_const_size(lf, stmts, k, oth.rhs) == 0 \
                and all(isinstance(x, SAssign) and x.op == "=" and inline_of(x.lhs) \
                        and isinstance(x.rhs, (Num, GlobAddr)) for x in body):
            free = getattr(d, "eh_new", None)
            if free:
                cls2 = f"Class_{free:08X}"
                sets2 = [(inline_of(x.lhs)[0], "int", conv(lf, x.rhs, "int")) for x in body]
                if len({o for o, _t, _e in sets2}) != len(sets2):
                    return None
                prev2 = lf.eh_news.get(cls2)
                if prev2 is not None and prev2.get("inline_sets") != sets2:
                    return None
                lf.eh_news[cls2] = {"ctor": None, "types": [], "alloc": alloc.callee.name,
                                    "size": size_val, "free": free, "derived": {},
                                    "inline_sets": sets2, "size_expr": size_expr}
                alloc.callee.used = True
                alloc.callee.new_only = True
                return [SAssign(oth.lhs, NewExpr(cls2, Call(alloc.callee, None, []), [], size_expr))], k + 1
        if body and blk.kind == "if" and len(body) >= 2 and isinstance(body[-1], SRet) \
                and isinstance(body[-1].val, E) and is_obj(body[-1].val) \
                and k + 1 < len(stmts) and isinstance(stmts[k + 1], SRet) \
                and isinstance(stmts[k + 1].val, Num) and stmts[k + 1].val.v == 0 \
                and all(isinstance(x, SAssign) and x.op == "=" and inline_of(x.lhs) \
                        and isinstance(x.rhs, (Num, GlobAddr)) for x in body[:-1]):
            # if (p) { stores; return p; } return 0; : the same inline constructor, returned
            free = getattr(d, "eh_new", None)
            if free:
                cls2 = f"Class_{free:08X}"
                sets2 = [(inline_of(x.lhs)[0], "int", conv(lf, x.rhs, "int")) for x in body[:-1]]
                if len({o for o, _t, _e in sets2}) != len(sets2):
                    return None
                prev2 = lf.eh_news.get(cls2)
                if prev2 is not None and prev2.get("inline_sets") != sets2:
                    return None
                lf.eh_news[cls2] = {"ctor": None, "types": [], "alloc": alloc.callee.name,
                                    "size": size_val, "free": free, "derived": {},
                                    "inline_sets": sets2, "size_expr": size_expr}
                alloc.callee.used = True
                alloc.callee.new_only = True
                return [SRet(NewExpr(cls2, Call(alloc.callee, None, []), [], size_expr), None)], k + 2
        return None
    m = re.fullmatch(r"sub_([0-9A-Fa-f]{8})", c.value.callee.name)
    if not m:
        return None
    cls = f"Class_{m.group(1).upper()}"
    rest = body[1:]
    other = [x for x in (blk.other or [])]
    made = cls
    vt = None
    sets: List[Tuple[int, str, E]] = []

    def member_of(e):
        """(offset, size) when e is a place inside the new object, else None."""
        if not isinstance(e, Deref):
            return None
        if is_obj(e.addr):
            return 0, e.size
        if isinstance(e.addr, Bin) and e.addr.op == "+" and is_obj(e.addr.a) and isinstance(e.addr.b, Num):
            return e.addr.b.v, e.size
        return None
    if rest and isinstance(rest[0], SAssign) and rest[0].op == "=" and member_of(rest[0].lhs) == (0, 4) \
            and isinstance(rest[0].rhs, GlobAddr) and not c.uses:
        # the constructor's call, then a vtable into the object: the constructor of a class derived from
        # that one, written in its class (`Derived() {}`), so the compiler put it here; constants stored
        # into the object after it are that constructor's body
        vt = rest[0].rhs.sym
        rest = rest[1:]
        while rest and isinstance(rest[0], SAssign) and rest[0].op == "=" and member_of(rest[0].lhs) \
                and member_of(rest[0].lhs)[1] == 4 and isinstance(rest[0].rhs, (Num, GlobAddr)):
            sets.append((member_of(rest[0].lhs)[0], "int", rest[0].rhs))
            rest = rest[1:]
        made = f"Derived_{m.group(1).upper()}" + ("".join(f"_{(a.sym[-8:] if isinstance(a, GlobAddr) else '%X' % (a.v & 0xFFFFFFFF))}"
                                                           for _o, _t, a in sets) if sets else "")
    expr = NewExpr(made, c.value, [], size_expr)

    def zero(x, lhs=None):
        return isinstance(x, SAssign) and x.op == "=" and isinstance(x.rhs, Num) and x.rhs.v == 0 \
            and (lhs is None or _same(lf, x.lhs, lhs))
    res: Optional[List[S]] = None
    upto = k + 1
    if not rest and blk.kind == "if" and not c.uses and vt is None:
        nd = SDef(c.name, expr)
        res = [nd]
    elif not rest and vt is not None and isinstance(cond, Var) and blk.kind == "ifelse" and len(other) == 1 \
            and zero(other[0], cond):
        res = [SAssign(cond, expr)]
        k0 = k - 1                           # r = Alloc(n) before it: the same variable
        if isinstance(stmts[k0], SAssign) and isinstance(stmts[k0].lhs, Var) and stmts[k0].lhs.name == cond.name:
            lf.eh_new_drop = stmts[k0]
    elif not rest and blk.kind == "ifelse" and len(other) == 1 and vt is None and not c.uses \
            and isinstance(other[0], SAssign) and other[0].op == "=" \
            and _eh_const_size(lf, stmts, k, other[0].rhs) == 0:
        # if (p) { p->Ctor(args); } else { x = 0; }: the result lands in x (the exception slot's
        # variable), not in the tested copy (issue #435 3.1 delete); the zero may be a variable
        # holding 0 (`r_edi = 0` above), which _eh_const_size proves
        res = [SAssign(other[0].lhs, expr)]
    elif blk.kind == "ifelse" and len(other) == 1 and vt is None and rest and all(
            isinstance(x, SAssign) and x.op == "=" and isinstance(x.lhs, Var) for x in rest) \
            and isinstance(rest[0].rhs, Temp) and rest[0].rhs.d is c \
            and all(isinstance(rest[j].rhs, Var) and _same(lf, rest[j].rhs, rest[j - 1].lhs)
                    for j in range(1, len(rest))) and zero(other[0], rest[-1].lhs):
        # if (p) { x = p->Ctor(args); y = x; } else { y = 0; }: the constructor's result copied
        # through a register on its way to y (issue #435 3.1 delete)
        res = [SAssign(rest[-1].lhs, expr)]
    elif len(rest) == 1 and isinstance(rest[0], SAssign) and rest[0].op == "=" and isinstance(rest[0].rhs, Temp) \
            and rest[0].rhs.d is c and blk.kind == "ifelse" and len(other) == 1 and zero(other[0], rest[0].lhs):
        res = [SAssign(rest[0].lhs, expr)]
    elif len(rest) == 2 and isinstance(rest[0], SAssign) and rest[0].op == "=" and isinstance(rest[0].rhs, Temp) \
            and rest[0].rhs.d is c and isinstance(rest[1], SRet) and rest[1].fval is None and blk.kind == "if" \
            and k + 1 < len(stmts) and zero(stmts[k + 1], rest[0].lhs) \
            and all(isinstance(x, (SRet, SComment)) for x in stmts[k + 2:]) and getattr(lf, "cdtor", None) is None \
            and not isinstance(rest[1].val, (Temp, Var)):
        # if (p) { x = p->Ctor(); return; } x = 0; [return;]
        res = [SAssign(rest[0].lhs, expr)]
        upto = k + 2
    elif len(rest) == 1 and isinstance(rest[0], SRet) and isinstance(rest[0].val, Temp) and rest[0].val.d is c:
        nxt = other[0] if blk.kind == "ifelse" and len(other) == 1 else (stmts[k + 1] if blk.kind == "if" and k + 1 < len(stmts) else None)
        if isinstance(nxt, SRet) and isinstance(nxt.val, Num) and nxt.val.v == 0:
            res = [SRet(expr, None)]
            upto = k + 1 if blk.kind == "ifelse" else k + 2
    if res is None:
        return None
    types = list(c.value.callee.arg_types or [])
    n = lf.eh_news.setdefault(cls, {"ctor": int(m.group(1), 16), "types": types, "alloc": alloc.callee.name,
                                    "size": size_val, "free": d.eh_new, "derived": {}, "size_expr": size_expr})
    if vt is not None:
        n["derived"][made] = [(o, t, conv(lf, a, "int")) for o, t, a in sets]
        n["size"] = max(n["size"], size_val)
    # Another call to this method may survive the fold. Prune only after rendering.
    c.value.callee.folded = True
    alloc.callee.used = True
    alloc.callee.new_only = True         # written `new`: no call by name is left (unless another one is)
    return res, upto


def eh_new_decl(cls: str, n: dict, done: Set[int]) -> List[str]:
    """The class a new-expression makes, named for its constructor's address. The game's own operator new
    (0x0043CE00) and operator delete (0x0043CE70) are the global ones, which need no declaration. Another
    pair is a class's own: a base class named for where its operator delete is (the clean-up code calls it
    as a function, and that name is how the checker finds it), with an inline operator new that calls on."""
    lines: List[str] = []
    if n.get("inline_sets") is not None:
        # an inline constructor made only of stores into the object (issue #435 3.1 delete): the
        # class is named for the clean-up's free function and declares no allocator of its own
        sets = n["inline_sets"]
        body = " ".join(f"m_Field{o:02X} = {e};" for o, _t, e in sets)
        lines += [f"class {cls}", "{", "public:", f"    {cls}() {{ {body} }}" if body else f"    {cls}();"]
        pos = 0
        for o, _t, _e in sorted(sets):
            if o > pos:
                lines.append(f"    char m_pad{pos:02X}[0x{o - pos:X}];")
            lines.append(f"    int m_Field{o:02X}; // +0x{o:02X}")
            pos = o + 4
        if n["size"] > pos:
            lines.append(f"    char m_pad{pos:02X}[0x{n['size'] - pos:X}];")
        lines.append("};")
        return lines
    base = ""
    if (n["alloc"], n["free"]) != ("sub_0043CE00", 0x0043CE70):
        base = f"Class_{n['free']:08X}"
        if n["free"] not in done:
            done.add(n["free"])
            lines += [f"class {base}", "{", "public:",
                      f"    static void* operator new(unsigned int n) {{ return (void*){n['alloc']}(n); }}",
                      "    static void operator delete(void* p);", "};", ""]
    lines += [f"class {cls}" + (f" : public {base}" if base else ""), "{", "public:",
              f"    {cls}({', '.join(ctype(t) for t in n['types'])});"]
    if not n["derived"]:
        lines += [f"    char m_pad00[0x{max(1, n['size']):X}];", "};"]
        return lines
    # the class the derived ones add to: its vtable pointer, and room up to the first thing they add
    first = min([o for sets in n["derived"].values() for o, _t, _e in sets] + [n["size"]])
    lines += ["    virtual void vfunc_00();"] + ([f"    char m_pad04[0x{first - 4:X}];"] if first > 4 else []) + ["};"]
    params = ", ".join(f"{ctype(t)} a{k + 1}" for k, t in enumerate(n["types"]))
    pass_on = ", ".join(f"a{k + 1}" for k in range(len(n["types"])))
    for made, sets in n["derived"].items():
        body = " ".join(f"m_Field{o:02X} = {e};" for o, _t, e in sets)
        lines += ["", f"class {made} : public {cls}", "{", "public:",
                  f"    {made}({params}) : {cls}({pass_on}) {{{' ' + body + ' ' if body else ''}}}"]
        pos = first
        for o, t, _e in sorted(sets):
            if o > pos:
                lines.append(f"    char m_pad{pos:02X}[0x{o - pos:X}];")
            lines.append(f"    {ctype(t)} m_Field{o:02X}; // +0x{o:02X}")
            pos = o + 4
        if n["size"] > pos:
            lines.append(f"    char m_pad{pos:02X}[0x{n['size'] - pos:X}];")
        lines.append("};")
    return lines


def cdtor_inits(stmts: List[S], declared=()) -> Tuple[List[S], List[S]]:
    """(the body, the initializers) of a constructor: everything up to the last base or member constructed
    belongs to the initializer list, when it is all constructions and plain member stores (`m_x(0)`).
    Stores to a member declared from the record alone (eh_declared) stay in the body: written as
    `m_FieldXX(0)` they would call a constructor that member does not have."""
    last = max((k for k, st in enumerate(stmts) if isinstance(st, SInit)), default=-1)
    inits: List[S] = []
    keep: List[S] = []
    for st in stmts[:last + 1]:
        if isinstance(st, SAssign) and st.op == "=" and type(st.lhs) is Field and st.lhs.off in declared:
            keep.append(st)
        elif isinstance(st, SInit) or (isinstance(st, SAssign) and st.op == "=" and type(st.lhs) is Field):
            inits.append(st)
        elif isinstance(st, SDef) and (st.inline or (not st.uses and not isinstance(st.value, Call))):
            keep.append(st)
        else:
            return stmts, []
    return keep + stmts[last + 1:], inits


def cdtor_init_list(lf, inits: List[S], base_cls: str) -> List[str]:
    out: List[Tuple[int, str]] = []
    for st in inits:
        if isinstance(st, SInit):
            if not st.args:
                continue                         # its default constructor: nothing to write
            ts = ((lf.base or {}).get("types", []) + [l.t(lf) for l, _r in (lf.base or {}).get("stores") or []]) \
                if st.off is None else []
            args = ", ".join(conv(lf, a, ts[i] if i < len(ts) else "int") for i, a in enumerate(st.args))
            out.append((-1, f"{base_cls}({args})") if st.off is None else (st.off, f"m_Field{st.off:02X}({args})"))
        else:
            lt = st.lhs.t(lf)
            rhs = ("true" if st.rhs.v else "false") if lt == "bool" and isinstance(st.rhs, Num) else conv(lf, st.rhs, lt)
            out.append((st.lhs.off, f"{st.lhs.r(lf)}({rhs})"))
    return [t for _o, t in sorted(out, key=lambda x: x[0])]


def cdtor_base_decl(lf, base_cls: str, written_dtor: bool) -> List[str]:
    """The base class of a constructor or destructor with an exception frame. Its destructor is known by its
    address, so the class is named for it; its constructor is then an inline one that calls sub_<address>,
    and __declspec(novtable) keeps that inline constructor from storing a vtable of its own (the game's
    base constructor does that itself, inside the call)."""
    b = lf.base
    virt = "    virtual void vfunc_00();"
    if lf.cdtor == "ctor":
        types = b["types"]
        if b.get("ctor") is None:            # the base the record lists but no call constructs
            return [f"class {base_cls}", "{", "public:", f"    virtual ~{base_cls}();", "};"]
        if b["dtor"] is None:                # no destructor to name: the class is named for its constructor
            return [f"class {base_cls}", "{", "public:", f"    {base_cls}({', '.join(ctype(t) for t in types)});"] \
                + ([virt] if lf.has_vptr else []) + ["};"]
        stores = b.get("stores") or []
        if "_and_" in base_cls:              # the base's constructor called as the real function it is
            return [f"class {base_cls}", "{", "public:", f"    {base_cls}({', '.join(ctype(t) for t in types)});",
                    f"    ~{base_cls}();"] + ([virt] if lf.has_vptr else []) + ["};"]
        params = ", ".join([f"{ctype(t)} a{k + 1}" for k, t in enumerate(types)]
                           + [f"{ctype(l.t(lf))} b{k + 1}" for k, (l, _r) in enumerate(stores)])
        sets = "".join(f" m_Field{l.off:02X} = b{k + 1};" for k, (l, _r) in enumerate(stores))
        fields: List[str] = []
        pos = 4 if lf.has_vptr else 0
        for l, _r in sorted(stores, key=lambda x: x[0].off):
            if l.off < pos:
                continue
            if l.off > pos:
                fields.append(f"    char m_pad{pos:02X}[0x{l.off - pos:X}];")
            fields.append(f"    {ctype(l.t(lf))} m_Field{l.off:02X}; // +0x{l.off:02X}")
            pos = l.off + l.size
        b["end"] = (pos + 3) & ~3 if stores else 0
        return [f"class {'__declspec(novtable) ' if lf.has_vptr else ''}{base_cls}", "{", "public:",
                f"    {base_cls}({params}) {{ sub_{b['ctor']:08X}({', '.join(f'a{k + 1}' for k in range(len(types)))});{sets} }}",
                f"    void sub_{b['ctor']:08X}({', '.join(ctype(t) for t in types)});",
                f"    ~{base_cls}();"] + ([virt] if lf.has_vptr else []) + fields + ["};"]
    if lf.base_vt_inline:
        return [f"class {base_cls}", "{", "public:", f"    virtual ~{base_cls}() {{}}", "};"]
    if not written_dtor:
        return [f"class {base_cls}", "{", "public:", f"    virtual ~{base_cls}();", "};"]
    return [f"class {base_cls}", "{", "public:", f"    ~{base_cls}();"] + ([virt] if lf.has_vptr else []) + ["};"]


def struct_decl(lf: Lifter, name: str, st: dict) -> List[str]:
    lines = [f"struct {name}", "{"]
    if st["virtuals"]:
        for s in range(0, max(st["virtuals"]) + 1):
            c = st["virtuals"].get(s)
            if c is None:
                lines.append(f"    virtual void vfunc_{s:02d}();")
            else:
                lines += c.decls(virtual=True)
    for mname in sorted(st["methods"]):
        lines += st["methods"][mname].decls()
    lines.append("};")
    return lines


def dyn_cast_decls(lf: Lifter) -> List[str]:
    """The classes a dynamic_cast needs, from the type descriptors its pushes named: the source class
    with a vtable (a virtual destructor is enough) and each target declared from it, as in the matched
    casts (`class TapeTrack : public ScriptObject`); bases first, each in its own namespace."""
    types = getattr(lf, "dyn_types", {}) or {}
    out: List[str] = []
    done: Set[str] = set()
    pending = list(types.items())
    while pending:
        progressed = False
        for q, base in list(pending):
            if base is not None and base in types and base not in done:
                continue
            parts = q.split("::")
            ns, leaf = parts[:-1], parts[-1]
            if base is not None and base in types:
                bparts = base.split("::")
                spec = bparts[-1] if bparts[:-1] == ns else base
                header = f"class {leaf} : public {spec}"
                body = ["{", "};"]
            else:
                header = f"class {leaf}"
                body = ["{", "public:", f"    virtual ~{leaf}();", "};"]
            lines = [header] + body
            if ns:
                lines = [" ".join(f"namespace {p} {{" for p in ns)] + lines + [" ".join("}" for _ in ns)]
            out += lines + [""]
            done.add(q)
            pending.remove((q, base))
            progressed = True
        if not progressed:                     # unreachable: _dyn_cast refuses a cycle
            break
    return out


def render_body(lf: Lifter, stmts: List[S], rt: str) -> List[str]:
    lines: List[str] = []
    decl_types: Dict[str, List[str]] = {}

    def add_decl(t: str, name: str):
        decl_types.setdefault(ctype(t), [])
        if name not in decl_types[ctype(t)]:
            decl_types[ctype(t)].append(name)

    arrays = local_arrays(lf)
    groups = getattr(lf, "local_groups", {})
    for name in sorted(lf.locals):
        if eh_object(lf, name):
            continue                              # declared where its constructor runs
        if name in groups:
            txt, cnt = groups[name]
            if txt.endswith("[0]"):
                add_decl(lf.locals[name], f"{name}[{cnt}]")
            continue
        if name in arrays:
            add_decl("char", f"{name}[{arrays[name]}]")
            continue
        add_decl(lf.locals[name], name)
    narrow = register_widths(lf.insns)
    for r in sorted(lf.vars):
        # a register only ever written 16 or 8 bits wide (mov bx, [esi+0x110]) held a short or a char
        if r == "eax" and getattr(lf, "eax_bool", False):
            add_decl("bool", "r_eax")
            continue
        if "r_" + r in getattr(lf, "bool_regs", {}):
            add_decl("bool", lf.bool_regs["r_" + r])
            continue
        add_decl({2: "ushort", 1: "uchar"}.get(narrow.get(r, 4), "int"), "r_" + r)

    def collect_defs(ss):
        for s in ss:
            if isinstance(s, SDef) and not s.inline and (s.uses or not isinstance(s.value, Call)):
                if s.uses:
                    t = s.value.t(lf)
                    add_decl(t if t != "void" else "int", s.name)
            if isinstance(s, SBlock):
                collect_defs(s.body)
                collect_defs(s.other)
    collect_defs(stmts)

    def emit(ss: List[S], ind: str, last_level: bool):
        for k, s in enumerate(ss):
            if isinstance(s, SDef):
                if s.inline:
                    continue
                if s.uses:
                    lines.append(f"{ind}{s.name} = {s.value.r(lf)};")
                elif isinstance(s.value, Call):
                    lines.append(f"{ind}{s.value.r(lf)};")
            elif isinstance(s, SAssign):
                lt = s.lhs.t(lf)
                want = lt if s.op == "=" else (None if lt in ("float", "double") else "int")
                if s.op == "=" and lt == "bool" and isinstance(s.rhs, Num):
                    rhs = "true" if s.rhs.v else "false"
                else:
                    rhs = conv(lf, s.rhs, want)
                lhs = s.lhs.r(lf)
                if s.op in ("&=", "|=", "^=", "<<=", ">>=") and lt in ("float", "double"):
                    lhs = f"*(int*)&{lhs}"                   # bit operations on a float (fabs and friends)
                lines.append(f"{ind}{lhs} {s.op} {rhs};")
            elif isinstance(s, SCtor):
                t = lf.eh_types[s.obj["type"]]
                full = "::".join(t["ns"] + [s.obj["type"]])
                ts = t["ctors"].get(len(s.args), (0, []))[1]
                args = ", ".join(conv(lf, a, ts[i] if i < len(ts) else "int") for i, a in enumerate(s.args))
                lines.append(f"{ind}{full} {s.name}({args});" if args else f"{ind}{full} {s.name};")
            elif isinstance(s, SScopeEnd):
                pass
            elif isinstance(s, SInit):
                lines.append(f"{ind}// TODO: the {'base class' if s.off is None else f'member at +0x{s.off:X}'} is constructed here")
            elif isinstance(s, SIf):
                lines.append(f"{ind}if ({s.cond.r(lf)}) goto {s.label};")
            elif isinstance(s, SGoto):
                lines.append(f"{ind}goto {s.label};")
            elif isinstance(s, SSwitch):
                lines.append(f"{ind}switch ({s.expr.r(lf)}) {{")
                for v, lab in s.cases:
                    lines.append(f"{ind}case {v}:")
                    lines.append(f"{ind}    goto {lab};")
                if s.default:
                    lines.append(f"{ind}default:")
                    lines.append(f"{ind}    goto {s.default};")
                lines.append(f"{ind}}}")
            elif isinstance(s, SLabel):
                lines.append(f"{s.name}:")
                # A label needs a statement after it: comments are none, and neither is the closing return of
                # a void function, which is left out (MSVC: "missing ';' before '}'").
                if all(isinstance(x, SComment) or (isinstance(x, SRet) and last_level and rt == "void" and x is ss[-1])
                       for x in ss[k + 1:]):
                    lines.append(f"{ind};")
            elif isinstance(s, SRet):
                if last_level and k + 1 == len(ss) and rt == "void":
                    continue
                if rt == "void":
                    lines.append(f"{ind}return;")
                    continue
                v = s.fval if rt in ("float", "double") and s.fval is not None else s.val
                if v is None or isinstance(v, (Unknown, FSW)):
                    lines.append(f"{ind}return 0;")
                elif rt == "bool" and isinstance(v, Num):
                    lines.append(f"{ind}return {'true' if v.v else 'false'};")
                else:
                    lines.append(f"{ind}return {conv(lf, v, rt)};")
            elif isinstance(s, SComment):
                lines.append(f"{ind}// {s.text}")
            elif isinstance(s, SFill):
                def pointer(e):                  # a value typed float elsewhere still converts
                    return f"(void*)(int){par(lf, e)}" if e.t(lf) in ("float", "double") else conv(lf, e, "ptr:void")
                if s.fill:
                    v = s.src.v & 0xFF
                    lines.append(f"{ind}memset({pointer(s.dst)}, {'-1' if v == 0xFF else hexnum(v)}, {s.n});")
                else:
                    lines.append(f"{ind}memcpy({pointer(s.dst)}, {pointer(s.src)}, {s.n});")
            elif isinstance(s, SCase):
                if s.values is None:
                    lines.append(f"{ind[:-4]}default:")
                for v in s.values or []:
                    lines.append(f"{ind[:-4]}case {v}:")
            elif isinstance(s, SFor):
                lines.append(f"{ind}for ({s.counter} = 0; {s.cond.r(lf)}; {s.counter}++) {{")
                emit(s.body, ind + "    ", False)
                lines.append(f"{ind}}}")
            elif isinstance(s, SBlock) and s.kind == "scope":
                lines.append(ind + "{")
                emit(s.body, ind + "    ", False)
                lines.append(ind + "}")
            elif isinstance(s, SBlock) and s.kind == "switch":
                lines.append(f"{ind}switch ({s.cond.r(lf)}) {{")
                emit(s.body, ind + "    ", False)
                lines.append(f"{ind}}}")
            elif isinstance(s, SBlock):
                if s.kind == "do":
                    lines.append(f"{ind}do {{")
                    emit(s.body, ind + "    ", False)
                    lines.append(f"{ind}}} while ({s.cond.r(lf)});")
                else:
                    lines.append(f"{ind}if ({s.cond.r(lf)}) {{")
                    emit(s.body, ind + "    ", False)
                    if s.kind == "ifelse":
                        lines.append(f"{ind}}} else {{")
                        emit(s.other, ind + "    ", False)
                    lines.append(f"{ind}}}")

    emit(stmts, "    ", True)
    body_lines = lines
    fixed: List[str] = []
    for k, ln in enumerate(body_lines):
        fixed.append(ln)
        if ln.endswith(":") and not ln.startswith(" ") and (k + 1 == len(body_lines) or body_lines[k + 1].strip() == "}"):
            fixed.append("    ;")
    body_lines = fixed
    head = []
    for t, ns in decl_types.items():
        if t.endswith("*"):
            head += [f"    {t} {n};" for n in ns]
        else:
            head.append(f"    {t} {', '.join(ns)};")
    out = head + ([""] if head and body_lines else []) + body_lines
    return out
