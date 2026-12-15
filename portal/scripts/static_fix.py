#!/usr/bin/env python3
"""Rewrite a starter's hand-written once-only guards into C++ function-local statics.

    python portal/scripts/static_fix.py work/pc_005C8C00.cpp              # writes work/pc_005C8C00.static.cpp
    python portal/scripts/static_fix.py work/pc_005C8C00.cpp -o out.cpp
    python portal/scripts/static_fix.py work/pc_005C8C00.cpp --check      # and compiles both, before and after
    python portal/scripts/static_fix.py --sweep --below 0x00650000        # every open function with statics

The game's function-local statics (`static int s = f();`) compile to a guard: a global whose bits say which
statics are built, a test of the bit, `or` to set it, the initialiser, and an exception frame that clears the
bit again when the initialiser throws. The starter (portal/tools/starter_synth.py) reads simple ones back
into statics, but it leaves the rest as hand-written blocks:

    if (!(DAT_008288EC & 1)) {                       static int s_008288E8 =
        *(int*)&DAT_008288EC |= 1;              ->       ((int (__cdecl*)(int))r_esi)(sub_00491F50(..));
        DAT_008288E8 = ((int (__cdecl*)(int))r_esi)(sub_00491F50(..));
        local_4 = r_edi;                                 (the exception state store goes)
    }

A hand-written block gives neither the guard nor the frame, so such a starter stays far from the game's bytes
(docs/COMPILER_NOTES.md, "The research swarm (15 December 2026)": rewriting the guard blocks of 23 starters
raised 18, 0x00535380 from 4 to 249 of 258 bytes). This rewrites them:

  * one value, through a register or temporary or not (`r_eax = f(); DAT_S = r_eax;`): `static T s = f();`,
    T the global's declared type;
  * a float: `static float s = f();` where the starter wrote `static int s = (int)f();` and read
    `*(float*)&s` (11 open functions had that shape; 0x00533630 went from 153 to 243 of 243 bytes), or where
    the game stores the static with `fstp dword ptr [s]`;
  * two dwords, the low one from EAX and the high one from EDX or 0: a `static __int64` (unsigned for 0);
  * an object whose constructor the block calls (`DAT_S.sub_C(..)`, or through ECX), with `atexit` for its
    destructor or not: `static Class_C s(..);`, the class named for its constructor (and destructor) so the
    checker ties both calls (portal/tools/msvc_verify.py);
  * several stores into one small run of globals (`DAT_A = 0; DAT_A4 = 0; DAT_A4 = f(..);`), or one
    constant: a static struct whose inline constructor makes those stores (a constant initialiser would get
    no guard);
  * a call that returns a class by value straight into the static (`sub_F((int)&DAT_S, 0x3F5F66F3);`):
    `static Class_F s = sub_F(0.87266463f);` (0x004F8CA0).

A function's guard blocks are rewritten all together or not at all: the compiler numbers the bits of its own
guard in the order the statics are declared, so a block left hand-written beside real statics would hold a
bit the compiler gives to another static. When one block of a function can't be read (other work inside it,
a TODO line, a store it does not recognise, a static used outside the block it is built in), the file is
left as it is and the reason is printed. A static followed by another `case` of its switch gets braces of
its own (C2360). When the new classes are not the function's only code and its name does not carry its
address, the file gets a `// verify: ... --match` line, so the checker picks the function.

It writes C++ only; `python portal/agent.py check` gives the verdict. --sweep reads the starters in work/
(writing a missing one with `agent.py packet`), compiles each before and after with `agent.py check-many`'s
code, writes work/pc_<ADDR>.static.cpp for every one that came out better, and prints a table: the bytes in
place before and after, and the share of the game's instructions the rebuild has with the stack offsets
masked (portal/scripts/side_by_side.py), which shows a frame that got closer when the bytes don't. It never
records anything: keep a match with `python portal/agent.py keep`. Fixes the starter itself should take
over are issue #435's (portal/tools/starter_synth.py is not changed here).
"""
from __future__ import annotations

import argparse
import contextlib
import io
import json
import re
import struct
import sys
from dataclasses import dataclass, field
from pathlib import Path
from typing import Callable, Dict, List, Optional, Tuple

ROOT = Path(__file__).resolve().parents[2]
for _p in (ROOT / "portal", ROOT / "portal" / "tools"):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

WORK = ROOT / "work"
EH_FRAMES = ROOT / "reports" / "eh_frames_pc.json"
MAP = ROOT / "docs" / "map.json"
STRUCT_SPAN = 0x40          # stores this close together are one static object

_DAT = r"DAT_[0-9A-F]{8}"
_GUARD_IF = re.compile(r"^(?P<ind>[ \t]*)if \(!\((?:(?P<g1>" + _DAT + r") & (?P<b1>\d+|r_\w+)|(?P<b2>\d+|r_\w+) & (?P<g2>"
                       + _DAT + r"))\)\) \{$")
_TEMP = re.compile(r"^(r_\w+|t\d+|local_\w+(?:\[\d+\])?) = (.+);$")
_STORE = re.compile(r"^(" + _DAT + r") = (.+);$")
_REG_CONST = re.compile(r"^(r_\w+) (?:=|\|=) (-?(?:0x[0-9A-Fa-f]+|\d+));$")
_CALL_ON = re.compile(r"^(" + _DAT + r")\.(sub_[0-9A-F]{8})\((.*)\);$")
_CALL_THROUGH = re.compile(r"^\(\(\w+\*\)\(\(int\)(&?)(" + _DAT + r")\)\)->(sub_[0-9A-F]{8})\((.*)\);$")
_ATEXIT = re.compile(r"^(?:r_eax = )?(sub_[0-9A-F]{8})\(\(int\)(sub_[0-9A-F]{8})\);$")
_DECL_LINE = re.compile(r"^[ \t]*(?:unsigned |signed |const )*[A-Za-z_][\w:]*[ \t*]+[\w\[\]]+(?:, \**[\w\[\]]+)*;[ \t]*$")
_EXTERN = r'^(?:extern "C"|static) (?P<t>[^;=\n]*?)\s*\b{name}\b(?P<arr>\[\])?;[^\n]*\n'
_NUMBER = re.compile(r"^-?(?:0x[0-9A-Fa-f]+|\d+)$")
_GOTO_LABEL = re.compile(r"^\s*(?!default:)\w+:\s*$")
_OWN_STATIC = re.compile(r"^(?P<ind>[ \t]*)static int (?P<n>s_[0-9A-F]{8}) = \(int\)(?P<e>.+);$", re.M)


class Unreadable(Exception):
    """A guard block this can't turn into a static: the file is left as it is."""


@dataclass
class Block:
    first: int                      # the `if` line
    last: int                       # the closing `}` line (of the else part, when there is one)
    ind: str
    guard: str
    bit: int
    body: List[str]
    other: List[str] = field(default_factory=list)       # the else part's statements
    text: List[str] = field(default_factory=list)        # the lines that replace the block
    renames: List[tuple] = field(default_factory=list)   # (DAT name, how a read of it is written now)
    classes: List[str] = field(default_factory=list)     # class definitions the statics need
    retype: Dict[str, str] = field(default_factory=dict)  # callee -> its new return type
    drop_decls: List[str] = field(default_factory=list)   # callees declared again with the classes


# ---------------------------------------------------------------- reading the file

def _strip(line: str) -> str:
    """A line's statement without its comment; a TODO comment (an instruction the starter couldn't write)
    stays, so the block it is in is not taken for a simple one."""
    if "TODO" in line:
        return line.strip()
    return line.split("//", 1)[0].strip()


def find_blocks(lines: List[str]) -> List[Block]:
    """The hand-written guard blocks: `if (!(G & bit)) {` whose first statements set the bit."""
    out = []
    for i, line in enumerate(lines):
        m = _GUARD_IF.match(line)
        if not m:
            continue
        ind, g, bit = m["ind"], m["g1"] or m["g2"], m["b1"] or m["b2"]
        body, j, other, depth = [], i + 1, [], 0
        while j < len(lines):
            s = _strip(lines[j])
            if lines[j].startswith(ind + "}") and depth == 0:
                break
            depth += s.count("{") - s.count("}")
            body.append(s)
            j += 1
        else:
            continue
        last = j
        if _strip(lines[j]) == "} else {":
            k, depth = j + 1, 0
            while k < len(lines) and not (lines[k].startswith(ind + "}") and depth == 0):
                s = _strip(lines[k])
                depth += s.count("{") - s.count("}")
                other.append(s)
                k += 1
            last = k
        if bit.startswith("r_"):
            bit = _register_value(lines, i, bit) or ""
        if not bit or not _sets_bit(body, g, bit):
            continue                     # a flag test, not a guard
        out.append(Block(i, last, ind, g, int(bit, 0), [s for s in body if s], [s for s in other if s]))
    return out


def _register_value(lines: List[str], at: int, reg: str) -> Optional[str]:
    for k in range(at - 1, -1, -1):
        m = re.match(r"^\s*" + reg + r" = (-?\d+|0x[0-9A-Fa-f]+);", lines[k])
        if m:
            return m.group(1)
        if re.match(r"^\s*" + reg + r"\b.*=", lines[k]) or re.match(r"^[A-Za-z_].*\)$", lines[k]):
            return None
    return None


def _sets_bit(body: List[str], g: str, bit: str) -> bool:
    for s in body:
        m = re.match(r"^(?:\*\(int\*\)&)?" + g + r" \|= (\d+|r_\w+);$", s)
        if m:
            return m.group(1) == bit or m.group(1).startswith("r_")
    return False


def write_only(cpp: str) -> set:
    """Locals and parameters the function only ever assigns: the exception state (local_4 = r_edi;)."""
    names = set(re.findall(r"\b(local_\w+|a\d+)\b", cpp))
    out = set()
    for n in names:
        reads = 0
        for line in cpp.splitlines():
            if n not in line or _DECL_LINE.match(line) or re.match(r"^[A-Za-z_].*\(.*\)\s*$", line):
                continue
            uses = len(re.findall(r"\b" + n + r"\b", line))
            uses -= len(re.findall(r"\b(?:int|float|bool|char|short|double|\w+\*) " + n + r"\b", line))   # a parameter
            writes = len(re.findall(r"(?<![\w.>&*])" + n + r" = (?!=)", line))
            reads += uses - writes
        if reads == 0:
            out.add(n)
    return out


def extern_type(cpp: str, name: str) -> Tuple[str, bool]:
    """(declared type, whether it is an array) of a global declared `extern "C"` (or `static`, the starter's
    file-local form), or ("", False)."""
    m = re.search(_EXTERN.format(name=name), cpp, re.M)
    return (m["t"].strip(), bool(m["arr"])) if m else ("", False)


def addr(name: str) -> int:
    return int(name[4:], 16)


# ---------------------------------------------------------------- one block

def _atomic(e: str) -> bool:
    return bool(re.fullmatch(r"[\w:]+", e) or re.fullmatch(r"[\w:]+\(.*\)", e) and _balanced_call(e))


def _balanced_call(e: str) -> bool:
    depth = 0
    for k, c in enumerate(e):
        depth += (c == "(") - (c == ")")
        if depth == 0 and c == ")" and k != len(e) - 1:
            return False
    return depth == 0


def _pure(e: str) -> bool:
    """An expression that reads no register, local or parameter (it can go inside a constructor)."""
    return not re.search(r"\b(r_\w+|t\d+|local_\w+|a\d+|this|m_\w+)\b", e)


def dead_after(x: str, rest: str) -> bool:
    """Whether the function, after the block, sets x before it reads it (or never mentions it again)."""
    for line in rest.split("\n"):
        if re.search(r"\b" + re.escape(x) + r"(?![\w\[])", line):
            m = re.match(r"^\s*" + re.escape(x) + r" = (.*);", line)
            return bool(m) and not re.search(r"\b" + re.escape(x) + r"(?![\w\[])", m.group(1))
    return True


def simplify(body: List[str], state: set, guard: str, rest: str = "") -> Tuple[List[str], List[str]]:
    """(statements that build the static, statements to keep after it): the bit store and the exception state
    stores taken out, each register or temporary put where it is used. A register the function reads after
    the block is set again after the static, from the static (`r_eax = s;`); register constants stay."""
    work, keep = [], []
    body = [s for s in body if not re.match(r"^(?:\*\(int\*\)&)?" + guard + r" \|= ", s)]
    _state = re.compile(r"^([\w\[\]]+) = (r_\w+|-?\d+|0x[0-9A-Fa-f]+);$")
    first, last = _state.match(body[0]) if body else None, _state.match(body[-1]) if body else None
    block_state = {first.group(1)} if first and last and first.group(1) == last.group(1) \
        and not first.group(1).startswith(("DAT_", "r_")) and len(body) > 1 else set()
    for s in body:
        m = _state.match(s)
        if m and (m.group(1) in state or m.group(1) in block_state):
            continue                       # the exception state: the compiler writes it for the static
        work.append(s)
    changed = True
    while changed:
        changed = False
        for k, s in enumerate(work):
            m = _TEMP.match(s) or _REG_CONST.match(s)
            if not m:
                continue
            x, e = m.groups()
            pat = r"\b" + re.escape(x) + r"(?![\w\[])"
            later = [j for j in range(k + 1, len(work)) if re.search(pat, work[j])]
            if later and re.match(r"^" + re.escape(x) + r" (?:=|\|=|\+=|-=) ", work[later[0]]) \
                    and not re.search(pat, work[later[0]].split("=", 1)[1]):
                later = []                 # set again before it is read
            if not later and (_REG_CONST.match(s) or x.startswith("r_") and not re.search(r"\w\(", e)
                                                               and not re.search(r"\b" + _DAT + r"\b", e)):
                keep.append(s)             # a register constant, or a load scheduled into the block
                del work[k]
                changed = True
                break
            if len(later) != 1 or " |= " in s or re.match(r"^" + re.escape(x) + r" ", work[later[0]]):
                continue
            j = later[0]
            store = re.match(r"^(" + _DAT + r") = " + re.escape(x) + r";$", work[j])
            if not dead_after(x, rest):
                if not store:
                    continue               # its value is still wanted after the block
                keep.append(f"{x} = {store.group(1)};")
            work[j] = re.sub(pat, lambda _m: e if _atomic(e) else f"({e})", work[j], count=1)
            del work[k]
            changed = True
            break
    return work, keep


def rewrite_block(b: Block, cpp: str, state: set, rest: str, float_stores: set, guards=frozenset(),
                  read: Optional[Callable] = None) -> None:
    """Fill b.text (the static) and b.renames, or raise Unreadable. rest: the function after the block;
    guards: every guard of the function; read(va, n): the game's bytes, or None."""
    work, keep = simplify(b.body, state, b.guard, rest)
    after = rest.lstrip("\n").split("\n", 1)[0]
    if work and work[-1] == "return;" and after.strip() in ("}", "return;", ""):
        work.pop()
    for s in b.other:                                   # the else part: register loads of the static's value
        if not (_REG_CONST.match(s) or re.match(r"^r_\w+ = " + _DAT + r";$", s)) or "TODO" in s:
            raise Unreadable(f"an else part that does other work ({s})")
    for s in work:
        if "TODO" in s or "{" in s or "}" in s or "goto" in s or "return" in s:
            raise Unreadable(f"other work in the guard block ({s})")
    consts = register_constants(cpp)
    work = [re.sub(r"\b(r_\w+)\b", lambda m: consts.get(m.group(1), m.group(1)), s) for s in work]
    ind = b.ind
    stores = [_STORE.match(s) for s in work]
    keep_after = [ind + s for s in keep if s not in b.other] + [ind + s for s in b.other]

    # an object whose constructor the block calls, with atexit for its destructor or not
    obj = _object_static(work, cpp)
    if obj:
        dat, ctor, args, stub = obj
        cls = f"Class_{ctor[4:]}"
        if stub:
            dtor = _atexit_target(stub, read)
            if dtor is None:
                raise Unreadable(f"atexit({stub}): its destructor can't be read without the game's bytes")
            cls = f"Class_{ctor[4:]}_and_{dtor:08X}"
        t, arr = extern_type(cpp, dat)
        params = ", ".join("int" for _ in args)
        name = "s_" + dat[4:]
        size = 4
        for k in range(1, STRUCT_SPAN // 4):          # the object's next dwords, read by their own names
            part = f"DAT_{addr(dat) + 4 * k:08X}"
            if part in guards or not re.search(r"\b" + part + r"\b(?!\.)", cpp) \
                    or extern_type(cpp, part)[0] not in ("int", "unsigned int", "float"):
                break                                  # a gap, the guard or another object: the end of this one
            b.renames.append((part, f"((int*)&{name})[{k}]", "", "member"))
            size = 4 * (k + 1)
        b.classes.append("\n".join([f"class {cls}", "{", "public:", f"    {cls}({params});"]
                                   + ([f"    ~{cls}();"] if stub else []) + [f"    char m_pad00[0x{size:X}];", "};"]))
        b.text = [f"{ind}static {cls} {name}" + (f"({', '.join(args)})" if args else "") + ";"] + keep_after
        view = t if t and not arr and t not in ("int", "char", "unsigned char", "unsigned int", "float") else "Object"
        b.renames.append((dat, name, view, "object"))
        return
    made = _made_by_call(work, cpp)
    if made:
        dat, fn, args = made
        t, arr = extern_type(cpp, dat)
        cls, name = f"Class_{fn[4:]}", "s_" + dat[4:]
        values = [_float_literal(a) or a for a in args]
        types = ", ".join("float" if _float_literal(a) else "int" for a in args)
        b.classes.append("\n".join([f"struct {cls}", "{", f"    {cls}() {{}}", "    int m_Value;", "};",
                                    f"{cls} __cdecl {fn}({types});"]))
        b.drop_decls.append(fn)
        b.text = [f"{ind}static {cls} {name} = {fn}({', '.join(values)});"] + keep_after
        b.renames.append((dat, name, "Object" if arr or not t else t, "object"))
        return
    if not stores or not all(stores):
        raise Unreadable("a statement that is not a store: " + next(s for s, m in zip(work, stores) if not m)
                         if stores else "nothing stored")
    targets = [m.group(1) for m in stores]
    if len(stores) == 1:
        dat, e = targets[0], stores[0].group(2)
        name = "s_" + dat[4:]
        t, arr = extern_type(cpp, dat)
        if arr or not t or not re.fullmatch(r"(?:unsigned |signed )?(?:int|short|char|float|double|bool)|\w+\*", t):
            raise Unreadable(f"{dat} is declared '{t}'")
        if _NUMBER.match(e):
            _struct_static(b, [(dat, e)], keep_after, cpp)        # a constant keeps its guard only through a constructor
            return
        kind = "plain"
        if t != "float" and (addr(dat) in float_stores or re.search(r"\*\(float\*\)&" + dat + r"\b", cpp)):
            t, kind = "float", "float"
            e = re.sub(r"^\(int\)", "", e)
        b.text = [f"{ind}static {t} {name} = {e};"] + keep_after
        b.renames.append((dat, name, t, kind))
        return
    lo = min(targets, key=addr)
    if len(stores) == 2 and addr(targets[1]) == addr(targets[0]) + 4 and stores[1].group(2) in ("r_edx", "0"):
        unsigned = stores[1].group(2) == "0"
        e = stores[0].group(2)
        call = re.fullmatch(r"(sub_[0-9A-F]{8})\((.*)\)", e)
        if not call:
            raise Unreadable(f"a 64-bit static from '{e}'")
        t64 = "unsigned __int64" if unsigned else "__int64"
        b.retype[call.group(1)] = "unsigned int" if unsigned else "__int64"
        name = "s_" + targets[0][4:]
        b.text = [f"{ind}static {t64} {name} = {e};"] + keep_after
        b.renames.append((targets[0], name, "", "low"))
        b.renames.append((targets[1], name, "", "high"))
        return
    if all(0 <= addr(x) - addr(lo) < STRUCT_SPAN for x in targets):
        _struct_static(b, [(m.group(1), m.group(2)) for m in stores], keep_after, cpp)
        return
    raise Unreadable("stores to globals that are not one object: " + ", ".join(targets))


def _object_static(work: List[str], cpp: str):
    """(DAT, constructor, arguments, atexit stub or "") for `DAT.sub_C(..)`, or the same through ECX
    (`((Object*)((int)&DAT))->sub_C(..)` once the ECX temporary is put in place), then atexit or nothing."""
    if not work:
        return None
    c = _CALL_ON.match(work[0])
    if c:
        dat, ctor, args = c.groups()
    else:
        c = _CALL_THROUGH.match(work[0])
        if not c:
            return None
        amp, dat, ctor, args = c.groups()
        if not amp and not extern_type(cpp, dat)[1]:
            return None                    # (int)DAT of a plain global is its value, not its address
    rest = work[1:]
    stub = ""
    if rest:
        a = _ATEXIT.match(rest[0])
        if len(rest) != 1 or not a:
            return None
        stub = a.group(2)
    return dat, ctor, [x.strip() for x in split_args(args) if x.strip()], stub


def _made_by_call(work: List[str], cpp: str):
    """(DAT, function, other arguments) for `sub_F((int)&DAT, ..);`: a function that returns a class by value
    into the static (the static's address is the hidden first argument). 0x004F8CA0:
    `static C s = sub_0050F090(0.87266463f);`."""
    if len(work) != 1:
        return None
    m = re.match(r"^(sub_[0-9A-F]{8})\(\(int\)(&?)(" + _DAT + r")((?:, .*)?)\);$", work[0])
    if not m or not (m.group(2) or extern_type(cpp, m.group(3))[1]):
        return None
    if len(re.findall(r"\b" + m.group(1) + r"\(", cpp)) != 2:          # its declaration and this call
        return None
    return m.group(3), m.group(1), [x.strip() for x in split_args(m.group(4)[2:]) if x.strip()]


def _float_literal(a: str) -> str:
    """`0x3F5F66F3` -> `0.87266463f` when the hex number reads as an ordinary float; else ""."""
    if not re.fullmatch(r"-?0x[0-9A-Fa-f]{8}", a):
        return ""
    v = int(a, 16) & 0xFFFFFFFF
    f = struct.unpack("<f", struct.pack("<I", v))[0]
    if not (1e-6 < abs(f) < 1e7):
        return ""
    text = "%.9g" % f
    for digits in range(1, 10):                                        # the shortest that reads back the same
        short = "%.*g" % (digits, f)
        if struct.unpack("<f", struct.pack("<f", float(short)))[0] == f:
            text = short
            break
    return (text if any(c in text for c in ".e") else text + ".0") + "f"


def register_constants(cpp: str) -> Dict[str, str]:
    """Registers the starter sets to one constant only (`r_ebp = 0;` and nothing else): their value."""
    out = {}
    todo = " ".join(re.findall(r"// TODO:([^\n]*)", cpp))      # instructions the starter could not write
    if re.search(r"\b(?:i?mul|i?div|cdq)\b", todo):
        todo += " eax edx"
    for r in set(re.findall(r"\br_\w+\b", cpp)):
        sets = re.findall(r"\b" + r + r" ((?:[-+|&^*/%]|<<|>>)?=)(?!=) ([^;]+);", cpp)
        values = {v.strip() for op, v in sets}
        if sets and all(op == "=" for op, _v in sets) and len(values) == 1 and _NUMBER.match(next(iter(values))) \
                and not re.search(r"&" + r + r"\b|\b" + r + r"(?:\+\+|--)", cpp) and r[2:] not in todo:
            out[r] = next(iter(values))
    return out


def split_args(s: str) -> List[str]:
    out, depth, cur = [], 0, ""
    for c in s:
        if c == "," and depth == 0:
            out.append(cur)
            cur = ""
            continue
        depth += (c == "(") - (c == ")")
        cur += c
    return out + [cur] if cur.strip() else out


def _struct_static(b: Block, stores: List[tuple], keep_after: List[str], cpp: str) -> None:
    """Several stores into a run of globals: a struct whose inline constructor makes them."""
    for _dat, e in stores:
        if not _pure(e):
            raise Unreadable(f"a static object's store reads the function's own values ({e})")
    base = min((d for d, _ in stores), key=addr)
    size = max(addr(d) for d, _ in stores) - addr(base) + 4
    cls = f"Static_{base[4:]}"
    members, seen = [], {}
    for off in range(0, size, 4):
        dat = f"DAT_{addr(base) + off:08X}"
        t, arr = extern_type(cpp, dat)
        t = t if t in ("int", "float", "unsigned int") and not arr else "int"
        seen[dat] = f"m_{off:02X}"
        members.append(f"    {t} m_{off:02X};")
    body = " ".join(f"{seen[d]} = {e};" for d, e in stores)
    b.classes.append("\n".join([f"struct {cls}", "{", f"    __forceinline {cls}() {{ {body} }}"] + members + ["};"]))
    name = "s_" + base[4:]
    b.text = [f"{b.ind}static {cls} {name};"] + keep_after
    for dat, member in seen.items():
        b.renames.append((dat, f"{name}.{member}", "", "member"))


def _atexit_target(stub: str, read: Optional[Callable]) -> Optional[int]:
    """The destructor an atexit stub jumps to (`mov ecx, offset s; jmp dtor`), read from the game's bytes."""
    if read is None:
        return None
    va = int(stub[4:], 16)
    code = read(va, 10)
    if not code or len(code) < 10 or code[0] != 0xB9 or code[5] != 0xE9:
        return None
    return (va + 10 + int.from_bytes(code[6:10], "little", signed=True)) & 0xFFFFFFFF


# ---------------------------------------------------------------- the file

def float_statics(cpp: str, float_stores: set = frozenset()) -> Tuple[str, List[str]]:
    """The starter's own `static int s = (int)f();` read as `*(float*)&s` (or stored with fstp in the game):
    `static float s = f();`, read as `s`."""
    done = []

    def fix(m):
        n = m["n"]
        if not (re.search(r"\*\(float\*\)&" + n + r"\b", cpp) or int(n[2:], 16) in float_stores):
            return m.group(0)
        done.append(n)
        return f"{m['ind']}static float {n} = {m['e']};"

    out = _OWN_STATIC.sub(fix, cpp)
    for n in done:
        out = re.sub(r"\*\(float\*\)&" + n + r"\b", "\0", out)          # the float reads, for now out of the way
        out = out.replace(f"static float {n} = ", "\1")
        out = re.sub(r"\b" + n + r"\b", f"*(int*)&{n}", out)               # what is left reads its bits
        out = out.replace("\0", n).replace("\1", f"static float {n} = ")
    return out, done


def rewrite(cpp: str, float_stores: set = frozenset(), read=None) -> Tuple[str, List[str]]:
    """(the new text, what was done). Raises Unreadable when a guard block can't be read; the text is then
    unchanged. float_stores: addresses the game stores with `fstp dword ptr` (or nothing: the text decides).
    read(va, n): the game's bytes, for the destructor behind an atexit stub."""
    lines = cpp.split("\n")
    blocks = find_blocks(lines)
    state = write_only(cpp)
    done = []
    for b in blocks:
        rewrite_block(b, cpp, state, "\n".join(lines[b.last + 1:]), float_stores, {x.guard for x in blocks}, read)
        done.append(f"{b.guard} bit {b.bit}: " + b.text[0].strip())
    out_lines = list(lines)
    for b in sorted(blocks, key=lambda x: -x.first):
        out_lines[b.first:b.last + 1] = b.text
    out = "\n".join(out_lines)
    classes, retype = [], {}
    for b in blocks:
        classes += b.classes
        retype.update(b.retype)
        for fn in b.drop_decls:
            out = re.sub(r"^[^\n(]*\b" + fn + r"\([^\n]*\);[^\n]*\n", "", out, count=1, flags=re.M)
        for dat, name, t, kind in b.renames:
            out = _rename(out, dat, name, t, kind)
    for b in blocks:
        if not re.search(r"\b" + b.guard + r"\b", out.split("\n", 1)[-1].split("{", 1)[-1] if "{" in out else ""):
            out = re.sub(_EXTERN.format(name=b.guard), "", out, flags=re.M)
    for fn, t in retype.items():
        out, n = re.subn(r"^(?:int|unsigned int|unsigned) (__\w+ )?" + fn + r"\(", lambda m: f"{t} {m.group(1) or ''}{fn}(",
                         out, count=1, flags=re.M)
        if not n:
            raise Unreadable(f"{fn} is not declared returning int, so it can't be made to return {t}")
    if classes:
        out = _put_classes(out, one_per_name(classes))
        out = verify_line(out)
    out = scope_for_case_labels(out, [re.search(r"\b(s_[0-9A-F]{8})\b", b.text[0]).group(1) for b in blocks])
    out, floats = float_statics(out, float_stores)
    done += [f"{n}: float" for n in floats]
    return out, done


def _rename(out: str, dat: str, name: str, t: str, kind: str) -> str:
    out = re.sub(_EXTERN.format(name=dat), "", out, flags=re.M)
    if kind == "float":
        out = re.sub(r"\*\(float\*\)&" + dat + r"\b", name, out)
        out = re.sub(r"\b" + dat + r"\b", f"*(int*)&{name}", out)
    elif kind == "low":
        out = re.sub(r"&" + dat + r"\b", f"(int*)&{name}", out)
        out = re.sub(r"\b" + dat + r"\b", f"*(int*)&{name}", out)
    elif kind == "high":
        out = re.sub(r"&" + dat + r"\b", f"((int*)&{name} + 1)", out)
        out = re.sub(r"\b" + dat + r"\b", f"*((int*)&{name} + 1)", out)
    elif kind == "object":
        out = re.sub(r"\b" + dat + r"\.", f"(({t}*)&{name})->", out)
        out = re.sub(r"\(int\)&?" + dat + r"\b", f"(int)&{name}", out)
        out = re.sub(r"&" + dat + r"\b", f"({t}*)&{name}", out)
        out = re.sub(r"\b" + dat + r"\b", f"*(int*)&{name}", out)
    else:
        out = re.sub(r"\b" + dat + r"\b", name, out)
    return out


def one_per_name(classes: List[str]) -> List[str]:
    """The class definitions, one per name: of two objects of one class, the larger size is kept."""
    def size(text):
        m = re.search(r"m_pad00\[0x([0-9A-F]+)\]", text)
        return int(m.group(1), 16) if m else 0

    best: Dict[str, str] = {}
    for c in classes:
        name = re.match(r"^(?:class|struct) (\w+)", c).group(1)
        if name not in best or size(c) > size(best[name]):
            best[name] = c
    return list(best.values())


def verify_line(out: str) -> str:
    """The classes the statics need can leave an out-of-line copy of an inline constructor in the object
    file beside the function, and then the checker can't tell which one is the target unless the function's
    name has its address. A function named otherwise gets a `// verify:` line with --match (as `agent.py
    keep --match` writes it)."""
    va = re.search(r"^// va: 0x([0-9A-Fa-f]{8})", out, re.M)
    b = re.search(r"^// bin: (\w+)", out, re.M)
    if not va or not b or re.search(r"^//\s*verify:", out, re.M):
        return out
    heads = list(re.finditer(r"^[A-Za-z_][^\n;{}()]*?\b((?:\w+::)*~?\w+)\([^\n;{}]*\)[ \t]*\n(?:[ \t]*: [^\n]*\n)?\{",
                             out, re.M))
    if not heads:
        return out
    parts = heads[-1].group(1).split("::")
    if f"sub_{va.group(1).upper()}" in parts[-1] or parts[-1].startswith("~") or len(parts) > 1 and parts[-1] == parts[-2]:
        return out
    match = "?" + "@".join(reversed(parts)) + "@@"
    line = (f"// verify: python portal/verify.py work/{b.group(1)}_{va.group(1).upper()}.cpp --va 0x{va.group(1).upper()}"
            f" --bin {b.group(1)} --match '{match}'")
    return line + "\n" + out


def scope_for_case_labels(out: str, names: List[str]) -> str:
    """A static with an initialiser followed by another `case` of its switch does not compile (C2360, even
    for a static): such a static gets braces of its own, up to the next case label. A goto past a static is
    fine. When the static is used after that label it can't be scoped, and the file is left as it is."""
    lines = out.split("\n")
    for name in names:
        at = next((k for k, x in enumerate(lines) if re.match(r"^\s*static [^;=(]*\b" + name + r"\b", x)), None)
        if at is None:
            continue
        ind = len(lines[at]) - len(lines[at].lstrip())
        label = None
        for k in range(at + 1, len(lines)):
            x = lines[k]
            depth = len(x) - len(x.lstrip())
            if x.strip() and depth < ind and not _GOTO_LABEL.match(x):
                if re.match(r"^\s*(case [^:]+|default):", x):
                    label = k
                break
        if label is None:
            end = next((k for k in range(at + 1, len(lines)) if lines[k].strip() and not _GOTO_LABEL.match(lines[k])
                        and len(lines[k]) - len(lines[k].lstrip()) < ind), len(lines))
            if any(re.search(r"\b" + name + r"\b", x) for x in lines[end:]):
                raise Unreadable(f"{name} is used outside the block it is built in")
            continue
        if any(re.search(r"\b" + name + r"\b", x) for x in lines[label:]):
            raise Unreadable(f"{name} is used after a later case label of its switch")
        pad = lines[at][:ind]
        lines[label:label] = [pad + "}"]
        lines[at:at] = [pad + "{"]
    return "\n".join(lines)


def _put_classes(out: str, classes: List[str]) -> str:
    """The class definitions go before the function's first line."""
    heads = list(re.finditer(r"^[A-Za-z_][^\n;{}]*\)[ \t]*\n(?:[ \t]*: [^\n]*\n)?\{[ \t]*\n", out, re.M))
    if not heads:
        raise Unreadable("can't find where the function starts")
    at = heads[-1].start()
    return out[:at] + "\n\n".join(classes) + "\n\n" + out[at:]


def game_float_stores(code: bytes, va: int) -> set:
    """Addresses the game's code stores with `fstp dword ptr [address]`."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = set()
    for ins in md.disasm(code, va):
        m = re.fullmatch(r"dword ptr \[(0x[0-9a-f]+)\]", ins.op_str) if ins.mnemonic == "fstp" else None
        if m:
            out.add(int(m.group(1), 16))
    return out


# ---------------------------------------------------------------- command line

def _game(text: str):
    """(float_stores, read) for a work file's function, from binaries/ when they are there."""
    m = re.search(r"^// va: 0x([0-9A-Fa-f]{8})", text, re.M)
    b = re.search(r"^// bin: (\w+)", text, re.M)
    if not m or not b:
        return frozenset(), None
    try:
        import agent
        img = agent.image(b.group(1))
        va = int(m.group(1), 16)
        size = int(agent.find(b.group(1), va)["size"])
        return game_float_stores(img.read(va, size), va), img.read
    except (Exception, SystemExit):
        return frozenset(), None


def fix_file(path: Path) -> Tuple[Optional[str], List[str]]:
    """(the new text or None when nothing changed, what was done or why not)."""
    text = path.read_text(encoding="utf-8")
    floats, read = _game(text)
    try:
        out, done = rewrite(text, floats, read)
    except Unreadable as e:
        return None, [f"left as it is: {e}"]
    if out == text:
        return None, ["no hand-written guard block and no float static"]
    return out, done


def static_functions(below: int) -> List[int]:
    """Open functions below `below` whose exception frame record has a function-local static."""
    frames = json.loads(EH_FRAMES.read_text(encoding="utf-8"))["functions"]
    pc = json.loads(MAP.read_text(encoding="utf-8"))["bins"]["pc"]
    va, open_ = pc["start"], set()
    for d, m in zip(pc["d"], pc["m"]):
        va += d
        if m == "0":
            open_.add(va)
    return sorted(int(k, 16) for k, v in frames.items() if int(k, 16) < below and int(k, 16) in open_
                  and any(o.get("kind") == "static" for o in v.get("objects", [])))


def _score(res) -> int:
    ok, r = res[0], res[1]
    return r.get("total_bytes", 0) if ok else (r.get("matched_bytes", -1) if r.get("ok") else -1)


def _same(res, target: bytes) -> str:
    """The share of the game's instructions the rebuild has, stack offsets masked (side_by_side.py): a frame
    of another size puts every later byte off, so the bytes in place alone undersell a better frame."""
    import side_by_side as SBS
    if not res[1].get("ok"):
        return "-"
    rows = SBS.align(SBS.disasm(target), SBS.disasm(SBS.mine_bytes(res[1], target)), mask_stack=True)
    return f"{SBS.same_share(rows):.2f}"


def sweep(below: int, batch: int, only: List[int] = None) -> int:
    import agent
    vas = only or static_functions(below)
    rows = []
    print("addr\tsize\tbefore\tafter\tverdict\tsame_before\tsame_after\twhat", flush=True)
    for k in range(0, len(vas), batch):
        items, meta = [], []
        for va in vas[k:k + batch]:
            src = WORK / f"pc_{va:08X}.cpp"
            if not src.exists():
                with contextlib.redirect_stdout(io.StringIO()):
                    agent.main(["packet", "pc", f"0x{va:08X}"])
            out, done = fix_file(src)
            if out is None:
                rows.append((va, "", "", "", "unchanged", "; ".join(done)))
                print(f"0x{va:08X}\t\t\t\tunchanged\t\t\t{'; '.join(done)}", flush=True)
                continue
            items += [src, (str(src.with_suffix(".static.cpp")), out)]
            meta.append((va, src, out, done))
        res = agent.check_many(items) if items else []
        for n, (va, src, out, done) in enumerate(meta):
            before, after = res[2 * n], res[2 * n + 1]
            b, a = _score(before), _score(after)
            total = after[1].get("total_bytes") or before[1].get("total_bytes") or ""
            verdict = "MATCH" if after[0] else ("better" if a > b else "same" if a == b else "worse")
            if after[0] or a > b:
                src.with_suffix(".static.cpp").write_text(out, encoding="utf-8")
            rows.append((va, total, b, a, verdict, "; ".join(done)))
            target = agent.image("pc").read(va, int(agent.find("pc", va)["size"]))
            print(f"0x{va:08X}\t{total}\t{b}\t{a}\t{verdict}\t{_same(before, target)}\t{_same(after, target)}\t"
                  f"{'; '.join(done)}", flush=True)
    changed = [r for r in rows if r[4] != "unchanged"]
    gain = sum(max(0, r[3]) - max(0, r[2]) for r in changed)
    print(f"\n{len(rows)} functions; rewritten {len(changed)}; better {sum(r[4] == 'better' for r in rows)}, "
          f"matched {sum(r[4] == 'MATCH' for r in rows)}, worse {sum(r[4] == 'worse' for r in rows)}; "
          f"bytes in place {sum(max(0, r[2]) for r in changed)} -> {sum(max(0, r[3]) for r in changed)} ({gain:+d})")
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("file", nargs="?", help="a starter or work file")
    ap.add_argument("-o", "--out", help="where to write the result (default: FILE with .static.cpp)")
    ap.add_argument("--check", action="store_true", help="compile both versions and print the bytes in place")
    ap.add_argument("--sweep", action="store_true", help="every open function whose exception frame has a static")
    ap.add_argument("--below", default="0x00650000", help="--sweep: functions below this address")
    ap.add_argument("--va", action="append", default=[], help="--sweep: only these functions")
    ap.add_argument("--batch", type=int, default=12, help="--sweep: functions compiled together")
    args = ap.parse_args(argv)
    if args.sweep:
        return sweep(int(args.below, 16), args.batch, [int(v, 16) for v in args.va] or None)
    if not args.file:
        ap.error("give a file, or --sweep")
    src = Path(args.file)
    out, done = fix_file(src)
    for d in done:
        print("  " + d)
    if out is None:
        return 1
    dest = Path(args.out) if args.out else src.with_name(src.name.replace(".cpp", "") + ".static.cpp")
    dest.write_text(out, encoding="utf-8")
    print(f"written: {dest}")
    if args.check:
        import agent
        before, after = agent.check_many([src, dest])
        print(f"before {_score(before)}  after {_score(after)} of {after[1].get('total_bytes', '?')} bytes"
              + ("  MATCH" if after[0] else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
