#!/usr/bin/env python3
"""A permuter for near misses: tries small rewrites of a work file's C++ and keeps whatever compiles closer.

    python portal/scripts/permute.py work/pc_004F1DF0.cpp              # 300 tries
    python portal/scripts/permute.py work/pc_004F1DF0.cpp -n 1000 --seed 7
    python portal/scripts/permute.py work/pc_004F1DF0.cpp --match "?sub_004F1DF0@"

Like the N64 projects' decomp-permuter, but scored by this project's own check (portal/agent.py check, the
same compiler, flags and address checks). Each try applies one or two random rewrites to the best C++ so far:

  * swap two neighbouring statements             * flip a comparison (a < b  ->  b > a)
  * swap the two sides of + * & | ^ == != && ||  * change a type (int / unsigned / char / bool / short ...)
  * rewrite an increment (x++ / ++x / x += 1)    * invert an if/return pair or a ?: (if (!a) X else Y)
  * pull an expression into a local first        * add or drop "const"
  * return c ? x : y  <->  if (c) return x; ...  * a = 0; b = 0;  <->  a = b = 0;
  * regroup a + b + c as a + (b + c)             * take the left side of an if's comparison into a local
  * turn a __stdcall function into a member function of its own class, or back, often together with the
    __stdcall functions it calls (then 'this' stays in ecx through the call, and the compiler leaves ecx
    alone: when the game loads its arguments into eax and edx and never sets ecx before a call, that is
    what it is)

Moves added on 13 December 2026, each from a compiler experiment in docs/COMPILER_NOTES.md. They work on the
function under test (the one --match names, else sub_<the address>, else the last one in the file):

  * braces round a run of statements, or off again (two locals share a stack slot only in sibling blocks)
  * a run of statements into a __forceinline helper, or two runs into two helpers (their locals are laid
    out apart from the function's own)
  * T* o = f(a); g(o);  <->  g(f(a));           (where the stack is cleaned up after the calls)
  * a < b  <->  b > a  <->  !(a >= b)            (each is its own bytes on x87)
  * x = c ? f(a) : g(b); y = h(x);  ->  two inline helpers that each end in h, chosen with ?:
  * an argument of a later call read into a local before an earlier statement, or back
  * a value stored in a global or member kept in a local too
  * static on a __declspec(noinline) helper, or off (a file-local function gets register arguments)
  * extern "C" float DAT_xxxxxxxx  <->  static float DAT_xxxxxxxx   (a read moves above a store to it)
  * x * 0.125f  ->  x * PERM_CONST_1 with "extern const float PERM_CONST_1;" (a constant the compiler cannot
    see is costed differently from a literal); it is renamed DAT_<address> once the check gives the address
  * the tail of a bool function (an allocation or test that ends `return true;` / `return false;`) into an
    inline bool helper, the work done on success after it: `if (!Buy(n)) return false; Fill(..); return true;`
    (14 December 2026; values are weighed before the helper's bool is threaded away, so ESI/EDI/EBX change)

With --doctor (15 December 2026) the diff doctor (portal/scripts/doctor.py) reads the byte diff first, names the
shapes docs/COMPILER_NOTES.md has a fix for (a bool kept in BL, exits in another order, a run of 0/-1 stores,
_ftol2 against fistp, a global read moved, a load hoisted above a store, a vector search, two registers
swapped, constants folded, setcc against jumps), tries the moves that write each fix (DOCTOR_REWRITES below:
one result local, an || chain split, a store run as a member struct / memset / loop, a conversion in a named
local, a member reference, a vector member, an inline getter, a split product, two arms storing, ...) and goes
one step further from the closest results, then walks with half its picks among those moves. --seconds stops
a run after that long.

Two steering moves (15 December 2026, from the research swarm; in the plain pool too, and the doctor's shapes 11
and 12). Neither changes an instruction, only the order the compiler picks:

  * T* self = this; first and every member reached as self->..., or such a self taken out again (r_self_this):
    the hidden count of temporaries sets which register of an [index + base] address comes first and which of
    two added members goes into the accumulator
  * one member store through a named reference or pointer local, int& ref1 = m_Field48; ref1 = 7;
    (r_store_via_ref): nothing is moved across it, so a constructor's stores keep their source order
portal/scripts/autosteer.py writes every variant of the two for one file and checks them in one batch.

A try is kept when it scores at least as well: first the bytes that match in place, then how alike the two
byte strings are overall (so an instruction added or removed still counts as progress), then the size.
Nothing checks that a rewrite means the same thing: only a byte-for-byte MATCH counts, and that is the
game's own code whatever the source looked like. Read the result before you keep it: a permuter's C++ can be
odd, and the names and the "what it does" line are still yours to write.

To run it over many files (a night's worth of near misses), loop in the shell:

    for f in work/pc_*.cpp; do python portal/scripts/permute.py $f -n 500 --quiet; done      # bash
    Get-ChildItem work/pc_*.cpp | % { python portal/scripts/permute.py $_ -n 500 --quiet }   # PowerShell

The search is a walk: two tries in three start from where the walk stands, which moves to anything scoring as
well and now and then a little worse, and goes back to the best so far after 60 tries without progress. One
try in three starts from the best so far itself, or from the file as it was given, so the moves that reshape
a function still meet it whole.

Each round's variants (--batch, default 8) are checked together with agent.check_many: one cl.exe start per
flag set compiles them all, in --jobs groups at once, and a text already scored is not compiled again. The
verdict and score of each are the ones `agent.py check` gives for it alone.

The best file goes to work/<name>.perm.cpp. A MATCH is reported; `python portal/agent.py keep` it as usual.
Only the work file is read and written: nothing here records a match.
"""
from __future__ import annotations

import argparse
import difflib
import functools
import hashlib
import random
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def add_project_paths(start: Path) -> bool:
    """Puts the project's portal/ and portal/tools/ on the import path, looking upwards from 'start'. The
    script normally sits in portal/scripts/; a copy elsewhere finds the project from the work file instead."""
    for base in [start] + list(start.parents):
        if (base / "portal" / "agent.py").exists():
            for p in (base / "portal", base / "portal" / "tools"):
                if str(p) not in sys.path:
                    sys.path.insert(0, str(p))
            return True
    return False


add_project_paths(ROOT)

TYPE_FAMILIES = [
    ["int", "unsigned int", "unsigned", "long", "unsigned long"],
    ["char", "unsigned char", "signed char", "bool"],
    ["short", "unsigned short"],
    ["float", "double"],
]
COMMUTATIVE = r"\+|\*|&(?!&)|\|(?!\|)|\^|==|!=|&&|\|\|"


# ---------------------------------------------------------------- the source, split into header and body

def split_header(text: str) -> tuple:
    """The '// key: value' lines at the top stay as they are; only the code after them is rewritten."""
    lines = text.splitlines(keepends=True)
    i = 0
    while i < len(lines) and (lines[i].startswith("//") or not lines[i].strip()):
        i += 1
    return "".join(lines[:i]), "".join(lines[i:])


def mask_strings(code: str) -> str:
    """The same length, with string and character literals and comments blanked, so the rewrites never
    touch them (positions still line up with the real text)."""
    out = list(code)
    for m in re.finditer(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|/\*.*?\*/', code, re.S):
        for k in range(m.start(), m.end()):
            if out[k] != "\n":
                out[k] = " "
    return "".join(out)


# ---------------------------------------------------------------- rewrites (each returns new code or None)

def statements(code: str, masked: str) -> list:
    """(start, end) of simple statements inside braces: no braces of their own, ending in ';'."""
    res, depth, paren, start = [], 0, 0, None
    for i, ch in enumerate(masked):
        if ch == "{":
            depth += 1
            start = i + 1
        elif ch == "}":
            depth -= 1
            start = i + 1
        elif ch == "(":
            paren += 1
        elif ch == ")":
            paren -= 1
        elif ch == ";" and depth >= 1 and paren == 0:
            if start is not None:
                s = start
                while s < i and code[s].isspace():
                    s += 1
                body = masked[s:i]
                if body.strip() and not re.match(r"\s*(case\b|default\b|public:|private:|protected:)", body):
                    res.append((s, i + 1))
            start = i + 1
    return res


def r_swap_statements(code, masked, rng):
    st = statements(code, masked)
    pairs = [(a, b) for a, b in zip(st, st[1:]) if masked[a[1]:b[0]].strip() == ""]
    if not pairs:
        return None
    (a0, a1), (b0, b1) = rng.choice(pairs)
    return code[:a0] + code[b0:b1] + code[a1:b0] + code[a0:a1] + code[b1:]


OPERAND = r"[A-Za-z_][\w]*(?:(?:\.|->)[A-Za-z_]\w*|\[[^\[\]]*\]|\(\))*|\d+(?:\.\d*)?f?"


def r_swap_operands(code, masked, rng):
    ms = list(re.finditer(r"(?<![\w.>\]])(%s)\s*(%s)\s*(%s)(?![\w(\[])" % (OPERAND, COMMUTATIVE, OPERAND), masked))
    if not ms:
        return None
    typeish = {w for fam in TYPE_FAMILIES for w in fam} | {"void", "const", "struct", "class", "signed"}
    ms = [m for m in ms if not (m.group(2) in ("*", "&") and (m.group(1) in typeish or m.group(1)[0].isupper()
                                                               or re.match(r"\s*[=;,)\[]", masked[m.end():])))]
    if not ms:
        return None
    m = rng.choice(ms)
    a, op, b = code[m.start(1):m.end(1)], code[m.start(2):m.end(2)], code[m.start(3):m.end(3)]
    return code[:m.start()] + f"{b} {op} {a}" + code[m.end():]


def r_flip_compare(code, masked, rng):
    flip = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
    ms = list(re.finditer(r"(?<![\w.>\]])(%s)\s*(<=|>=|<(?!<)|>(?!>))\s*(%s)(?![\w(\[])" % (OPERAND, OPERAND), masked))
    if not ms:
        return None
    m = rng.choice(ms)
    a, op, b = code[m.start(1):m.end(1)], code[m.start(2):m.end(2)], code[m.start(3):m.end(3)]
    return code[:m.start()] + f"{b} {flip[op]} {a}" + code[m.end():]


def r_change_type(code, masked, rng):
    words = [w for fam in TYPE_FAMILIES for w in fam]
    pat = r"\b(%s)\b(?=\s*[\w*&])" % "|".join(sorted((re.escape(w) for w in words), key=len, reverse=True))
    ms = [m for m in re.finditer(pat, masked)
          if not re.search(r"(unsigned|signed)\s*$", masked[max(0, m.start() - 10):m.start()])]
    if not ms:
        return None
    m = rng.choice(ms)
    fam = next(f for f in TYPE_FAMILIES if m.group(1) in f)
    other = rng.choice([w for w in fam if w != m.group(1)])
    return code[:m.start()] + other + code[m.end():]


def r_increment(code, masked, rng):
    ms = list(re.finditer(r"(?<![\w.>\]+-])(%s)\s*(\+\+|--)\s*;|(\+\+|--)\s*(%s)\s*;" % (OPERAND, OPERAND), masked))
    if not ms:
        return None
    m = rng.choice(ms)
    var = code[m.start(1):m.end(1)] if m.group(1) else code[m.start(4):m.end(4)]
    op = m.group(2) or m.group(3)
    forms = [f"{var}{op};", f"{op}{var};", f"{var} {op[0]}= 1;", f"{var} = {var} {op[0]} 1;"]
    return code[:m.start()] + rng.choice(forms) + code[m.end():]


def r_invert_ternary(code, masked, rng):
    ms = list(re.finditer(r"\(([^()?:;]+)\)\s*\?\s*([^?:;]+?)\s*:\s*([^?:;)]+)", masked))
    if not ms:
        return None
    m = rng.choice(ms)
    c, x, y = (code[m.start(k):m.end(k)].strip() for k in (1, 2, 3))
    return code[:m.start()] + f"(!({c})) ? {y} : {x}" + code[m.end():]


def r_invert_if_return(code, masked, rng):
    """if (c) return X; return Y;  <->  if (!(c)) return Y; return X;"""
    ms = list(re.finditer(r"if\s*\(([^;{}]+)\)\s*return\s+([^;{}]+);\s*return\s+([^;{}]+);", masked))
    if not ms:
        return None
    m = rng.choice(ms)
    c, x, y = (code[m.start(k):m.end(k)].strip() for k in (1, 2, 3))
    nc = c[1:].strip() if c.startswith("!") and not c.startswith("!=") else f"!({c})"
    if nc.startswith("(") and nc.endswith(")") and nc.count("(") == 1:
        nc = nc[1:-1]
    return code[:m.start()] + f"if ({nc}) return {y}; return {x};" + code[m.end():]


def r_pull_local(code, masked, rng):
    """return EXPR;  ->  auto-typed local first, using the function's own return type when it is simple."""
    ms = list(re.finditer(r"\breturn\s+([^;]{3,});", masked))
    if not ms:
        return None
    m = rng.choice(ms)
    before = masked[:m.start()]
    fn = list(re.finditer(r"\b((?:unsigned\s+)?(?:int|char|short|long|bool|float|double|void\s*\*|[A-Z]\w*\s*\*))\s+"
                          r"(?:[A-Za-z_]\w*::)*[A-Za-z_]\w*\s*\([^;{}]*\)\s*(?:const\s*)?\{", before))
    if not fn:
        return None
    t = fn[-1].group(1)
    expr = code[m.start(1):m.end(1)]
    return code[:m.start()] + f"{{ {t} r = {expr}; return r; }}" + code[m.end():]


def r_toggle_qualifier(code, masked, rng):
    ms = list(re.finditer(r"\bconst\s+(?=[\w:]+\s*[*&]?\s*\w+\s*[=;,)])", masked))
    if ms and rng.random() < 0.5:
        m = rng.choice(ms)
        return code[:m.start()] + code[m.end():]
    ms = list(re.finditer(r"\(\s*(?=(?:unsigned\s+)?\w+\s*[*&]\s*\w+\s*[,)])", masked))
    if not ms:
        return None
    m = rng.choice(ms)
    return code[:m.end()] + "const " + code[m.end():]


def r_ternary_return(code, masked, rng):
    """return c ? x : y;  <->  if (c) return x; return y;"""
    ms = list(re.finditer(r"\breturn\s+([^?;{}]+?)\s*\?\s*([^:;{}]+?)\s*:\s*([^;{}]+);", masked))
    if ms and rng.random() < 0.6:
        m = rng.choice(ms)
        c, x, y = (code[m.start(k):m.end(k)].strip() for k in (1, 2, 3))
        return code[:m.start()] + f"if ({c}) return {x}; return {y};" + code[m.end():]
    ms = list(re.finditer(r"if\s*\(([^;{}]+)\)\s*return\s+([^;{}]+);\s*return\s+([^;{}]+);", masked))
    if not ms:
        return None
    m = rng.choice(ms)
    c, x, y = (code[m.start(k):m.end(k)].strip() for k in (1, 2, 3))
    return code[:m.start()] + f"return ({c}) ? {x} : {y};" + code[m.end():]


def r_chain_assign(code, masked, rng):
    """a = 0; b = 0;  <->  a = b = 0;  (a chain stores the rightmost first)"""
    ms = list(re.finditer(r"(?<![\w.>])(%s)\s*=\s*([^=;{}]+?);\s*(%s)\s*=\s*\2\s*;" % (OPERAND, OPERAND), masked))
    if ms and rng.random() < 0.6:
        m = rng.choice(ms)
        a, v, b = code[m.start(1):m.end(1)], code[m.start(2):m.end(2)].strip(), code[m.start(3):m.end(3)]
        first, second = (a, b) if rng.random() < 0.5 else (b, a)
        return code[:m.start()] + f"{first} = {second} = {v};" + code[m.end():]
    ms = list(re.finditer(r"(?<![\w.>])(%s)\s*=\s*(%s)\s*=\s*([^=;{}]+?);" % (OPERAND, OPERAND), masked))
    if not ms:
        return None
    m = rng.choice(ms)
    a, b, v = code[m.start(1):m.end(1)], code[m.start(2):m.end(2)], code[m.start(3):m.end(3)].strip()
    return code[:m.start()] + f"{b} = {v}; {a} = {v};" + code[m.end():]


def r_regroup(code, masked, rng):
    """a + b + c  ->  a + (b + c)   (and the same for *): the compiler keeps the order the source groups in"""
    ms = list(re.finditer(r"(?<![\w.>\])*+])(%s)\s*([+*])\s*(%s)\s*\2\s*(%s)(?![\w(\[])" % (OPERAND, OPERAND, OPERAND), masked))
    if not ms:
        return None
    m = rng.choice(ms)
    a, op, b, c = (code[m.start(k):m.end(k)] for k in (1, 2, 3, 4))
    form = rng.choice([f"{a} {op} ({b} {op} {c})", f"({a} {op} {c}) {op} {b}", f"{c} {op} {a} {op} {b}"])
    return code[:m.start()] + form + code[m.end():]


def r_local_for_condition(code, masked, rng):
    """if (EXPR op K)  ->  the left side taken into a local of its own first"""
    ms = list(re.finditer(r"\bif\s*\(\s*(%s)\s*(==|!=|<=|>=|<|>)\s*(%s)\s*\)" % (OPERAND, OPERAND), masked))
    ms = [m for m in ms if re.search(r"->|\.|\[", m.group(1))]
    if not ms:
        return None
    m = rng.choice(ms)
    a, op, b = code[m.start(1):m.end(1)], m.group(2), code[m.start(3):m.end(3)]
    t = rng.choice(["int", "unsigned", "char", "float"])
    name = "v%d" % rng.randrange(1000)
    return code[:m.start()] + f"{t} {name} = {a}; if ({name} {op} {b})" + code[m.end():]


def r_member_toggle(code, masked, rng):
    """A __stdcall free function  <->  a member function of a class of its own (same stack clean-up, but
    'this' in ecx changes which registers the compiler picks for the rest)."""
    m = re.search(r"^([^\n;{}()]*?)\b__stdcall\s+(sub_[0-9A-Fa-f]{8})\s*\(([^)]*)\)\s*\{", masked, re.M)
    if m and not re.search(r"\bclass\s+Class_%s\b" % m.group(2)[4:], masked):
        ret, name, params = code[m.start(1):m.end(1)].strip(), m.group(2), code[m.start(3):m.end(3)]
        cls = "Class_" + name[4:]
        members = [f"{ret} {name}({params});"]
        head = code[:m.start()]
        # Functions it calls that are declared as free __stdcall ones become members too, so 'this' stays in
        # ecx through the call: the game does this when it calls another method of the same object.
        if rng.random() < 0.7:
            for d in list(re.finditer(r'^extern\s+"C"\s+([^;\n]*?)\b__stdcall\s+(sub_[0-9A-Fa-f]{8})\s*\(([^)]*)\)\s*;[ \t]*\n?',
                                      head, re.M)):
                if re.search(r"\b%s\s*\(" % d.group(2), code[m.end():]):
                    members.append(f"{d.group(1).strip()} {d.group(2)}({d.group(3)});")
                    head = head.replace(d.group(0), "", 1)
        decl = f"class {cls} {{ public: {' '.join(members)} }};\n"
        return head + decl + f"{ret} {cls}::{name}({params}) {{" + code[m.end():]
    m = re.search(r"^class\s+(Class_([0-9A-Fa-f]{8}))\s*\{\s*public:\s*([^;{}()]+?)\s+(sub_\2)\s*\(([^)]*)\);\s*\};\s*\n", masked, re.M)
    if m:
        cls, ret, name, params = m.group(1), m.group(3), m.group(4), code[m.start(5):m.end(5)]
        rest = code[m.end():]
        rest2 = re.sub(r"\b%s::%s\s*\(" % (cls, name), f"__stdcall {name}(", rest, count=1)
        if rest2 != rest:
            return code[:m.start()] + rest2
    return None


# ---------------------------------------------------------------- a small reader of C++ structure
# The moves below need more than a pattern: which statements sit side by side in a block, what a
# statement declares, which function is the one under test. None of this is a C++ parser. Anything it
# cannot read raises, and the move then counts as "no change" (see `safe`).

FOCUS = []            # names of the function under test, set by main() from --match and the '// va:' line
SCALAR_WORDS = {"int", "unsigned", "signed", "char", "short", "long", "float", "double", "bool", "__int64",
                "wchar_t", "size_t", "BOOL", "DWORD", "WORD", "BYTE", "UINT", "HANDLE", "HRESULT"}
NOT_A_TYPE = {"return", "delete", "new", "goto", "throw", "else", "case", "typedef", "using", "do", "if", "for",
              "while", "switch", "break", "continue", "sizeof", "operator", "public", "private", "protected",
              "template", "namespace", "friend", "default", "try", "catch", "__asm"}
PAIRS = {"(": ")", "[": "]", "{": "}"}
ASSIGN_AFTER = re.compile(r"\s*(?:=(?!=)|\+\+|--|[-+*/%|&^]=|<<=|>>=)")
FREE_IDENT = r"(?<![\w.])(?<!->)(?<!::)"


def safe(f):
    """A move that cannot read the source is a move that changes nothing: the permuter never stops on odd C++."""
    def run(code, masked, rng):
        try:
            return f(code, masked, rng)
        except Exception:
            return None
    run.__name__, run.__doc__ = f.__name__, f.__doc__
    return run


def match_close(masked: str, i: int) -> int:
    op, cl, depth = masked[i], PAIRS[masked[i]], 0
    for k in range(i, len(masked)):
        if masked[k] == op:
            depth += 1
        elif masked[k] == cl:
            depth -= 1
            if depth == 0:
                return k
    raise ValueError("no closing bracket")


def match_open(masked: str, i: int) -> int:
    cl = masked[i]
    op = {v: k for k, v in PAIRS.items()}[cl]
    depth = 0
    for k in range(i, -1, -1):
        if masked[k] == cl:
            depth += 1
        elif masked[k] == op:
            depth -= 1
            if depth == 0:
                return k
    raise ValueError("no opening bracket")


def _ws(masked, i, end=None):
    end = len(masked) if end is None else end
    while i < end and masked[i].isspace():
        i += 1
    return i


def _ws_back(masked, i):
    while i >= 0 and masked[i].isspace():
        i -= 1
    return i


_WORD = re.compile(r"[A-Za-z_]\w*")


def _word_at(masked, i):
    m = _WORD.match(masked, i)
    return m.group(0) if m else ""


class Stmt:
    """One statement: where it is, what kind ('simple' ends in ';', 'block' is { }, 'ctl' is an if / loop /
    switch with its bodies, 'label' is case X: or default:), and the statements inside it."""
    __slots__ = ("s", "e", "kind", "subs", "word", "head_end")

    def __init__(self, s, e, kind, subs=(), word="", head_end=0):
        self.s, self.e, self.kind, self.subs, self.word, self.head_end = s, e, kind, list(subs), word, head_end


def parse_statement(masked: str, i: int, end: int) -> Stmt:
    i = _ws(masked, i, end)
    if i >= end:
        raise ValueError("no statement")
    if masked[i] == "{":
        c = match_close(masked, i)
        return Stmt(i, c + 1, "block", block_statements(masked, i, c))
    w = _word_at(masked, i)
    if w in ("if", "for", "while", "switch"):
        p = _ws(masked, i + len(w), end)
        if masked[p] != "(":
            raise ValueError("no condition")
        q = match_close(masked, p) + 1
        body = parse_statement(masked, q, end)
        subs, e = [body], body.e
        if w == "if":
            k = _ws(masked, e, end)
            if _word_at(masked, k) == "else":
                other = parse_statement(masked, k + 4, end)
                subs.append(other)
                e = other.e
        return Stmt(i, e, "ctl", subs, w, q)
    if w == "do":
        body = parse_statement(masked, i + 2, end)
        k = _ws(masked, body.e, end)
        if _word_at(masked, k) != "while":
            raise ValueError("do without while")
        return Stmt(i, masked.index(";", match_close(masked, masked.index("(", k))) + 1, "ctl", [body], w, i + 2)
    if w in ("try", "__try"):
        body = parse_statement(masked, i + len(w), end)
        subs, e = [body], body.e
        while True:
            k = _ws(masked, e, end)
            w2 = _word_at(masked, k)
            if w2 not in ("catch", "__except", "__finally"):
                break
            k = _ws(masked, k + len(w2), end)
            if masked[k] == "(":
                k = match_close(masked, k) + 1
            other = parse_statement(masked, k, end)
            subs.append(other)
            e = other.e
        return Stmt(i, e, "ctl", subs, w, i + len(w))
    if w in ("case", "default"):
        k = i
        while k < end:
            if masked[k] == ":" and masked[k + 1] != ":" and masked[k - 1] != ":":
                return Stmt(i, k + 1, "label", word=w)
            if masked[k] in ";{}":
                break
            k += 1
        raise ValueError("label without colon")
    if w == "else":
        raise ValueError("else without if")
    depth, k = 0, i
    while k < end:
        c = masked[k]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
            if depth < 0:
                raise ValueError("unbalanced")
        elif c == ";" and depth == 0:
            return Stmt(i, k + 1, "simple", word=w)
        k += 1
    raise ValueError("statement without end")


def block_statements(masked: str, open_idx: int, close_idx: int) -> list:
    out, i = [], open_idx + 1
    while _ws(masked, i, close_idx) < close_idx:
        st = parse_statement(masked, i, close_idx)
        out.append(st)
        i = st.e
    return out


def blocks_of(root: Stmt):
    """Every { } block under a statement, the statement itself included when it is one."""
    if root.kind == "block":
        yield root
    for sub in root.subs:
        yield from blocks_of(sub)


class Func:
    """A function definition: its name, the class it belongs to, and where its pieces are."""
    def __init__(self, **kw):
        self.__dict__.update(kw)


_FN_NAME = re.compile(r"((?:[A-Za-z_]\w*\s*::\s*)*(?:operator\s*[^\s\w(]{1,3}|~?[A-Za-z_]\w*))$")


def _fn_header(masked: str, k: int, tries: int = 0):
    """From the ')' that closes a parameter list: (name start, name, '(' index, ')' index). A constructor's
    initialiser list (': a(x), b(y)') is walked back over to the real parameter list."""
    p = match_open(masked, k)
    q = _ws_back(masked, p - 1)
    m = _FN_NAME.search(masked[max(0, q - 160):q + 1])
    if not m:
        return None
    name = re.sub(r"\s+", "", m.group(1))
    ns = q + 1 - len(m.group(1))
    b = _ws_back(masked, ns - 1)
    if b >= 1 and tries < 40 and (masked[b] == "," or (masked[b] == ":" and masked[b - 1] != ":")):
        k2 = _ws_back(masked, b - 1)
        if masked[b] == ":" and re.search(r"\b(public|private|protected)$", masked[max(0, k2 - 10):k2 + 1]):
            return ns, name, p, k
        if k2 >= 0 and masked[k2] == ")":
            return _fn_header(masked, k2, tries + 1)
        return None
    return ns, name, p, k


def _decl_start(masked: str, pos: int, colon: bool = True) -> int:
    """The start of the declaration that 'pos' is in: just after the ';', '{', '}' or 'public:' before it,
    and after any '#' line."""
    j = pos - 1
    while j >= 0:
        c = masked[j]
        if c in ";{}":
            break
        if colon and c == ":" and masked[j - 1:j] != ":" and masked[j + 1:j + 2] != ":":
            break
        j -= 1
    s = _ws(masked, j + 1, pos)
    while s < pos and masked[s] == "#":
        nl = masked.find("\n", s, pos)
        if nl < 0:
            break
        s = _ws(masked, nl + 1, pos)
    return s


def functions(code: str, masked: str) -> list:
    out, scopes, i = [], [], 0          # scopes: (kind, index of the closing brace)
    while True:
        i = masked.find("{", i)
        if i < 0:
            break
        while scopes and scopes[-1][1] < i:
            scopes.pop()
        j = _ws_back(masked, i - 1)
        k, is_const = j, False
        if j >= 4 and masked[j - 4:j + 1] == "const" and not (masked[j - 5].isalnum() or masked[j - 5] == "_"):
            k, is_const = _ws_back(masked, j - 5), True
        hdr = None
        if k >= 0 and masked[k] == ")":
            try:
                hdr = _fn_header(masked, k)
            except ValueError:
                hdr = None
        if hdr and hdr[1].split("::")[-1] not in ("if", "for", "while", "switch", "catch", "__declspec", "sizeof",
                                                   "__except", "return"):
            ns, name, po, pc = hdr
            try:
                close = match_close(masked, i)
            except ValueError:
                break
            out.append(Func(name=name, short=name.split("::")[-1],
                            cls="::".join(name.split("::")[:-1]) or None, head_start=_decl_start(masked, ns),
                            name_start=ns, popen=po, pclose=pc, body_open=i, body_close=close, is_const=is_const,
                            in_class=bool(scopes) and scopes[-1][0] == "class"))
            i = close + 1
            continue
        try:
            close = match_close(masked, i)
        except ValueError:
            break
        head = masked[_decl_start(masked, i, colon=False):i]
        scopes.append(("class" if re.search(r"\b(class|struct|union)\b", head) else "other", close))
        i += 1
    return out


def focus_function(code: str, masked: str):
    """The function under test: the one main() named, else the last one that is not inside a class."""
    fns = functions(code, masked)
    for want in FOCUS:
        hit = [f for f in fns if want and want in f.name]
        if hit:
            return hit[-1]
    free = [f for f in fns if not f.in_class] or fns
    return free[-1] if free else None


def pick_function(code: str, masked: str, rng):
    """Mostly the function under test; now and then any other function in the file."""
    f = focus_function(code, masked)
    if f is None:
        raise ValueError("no function")
    if rng.random() < 0.15:
        f = rng.choice(functions(code, masked))
    return f


def body_of(masked: str, fn: Func) -> Stmt:
    return Stmt(fn.body_open, fn.body_close + 1, "block", block_statements(masked, fn.body_open, fn.body_close))


def split_commas(masked: str, s: int, e: int) -> list:
    """(start, end) of the pieces of masked[s:e] between commas that are not inside brackets."""
    out, depth, a = [], 0, s
    for k in range(s, e):
        c = masked[k]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == "," and depth == 0:
            out.append((a, k))
            a = k + 1
    if masked[a:e].strip() or out:
        out.append((a, e))
    return out


_DECL = re.compile(
    r"\s*((?:(?:const|volatile|static|extern|register|mutable|unsigned|signed|struct|class|union|enum)\s+)*"
    r"[A-Za-z_]\w*\b(?:\s*::\s*[A-Za-z_]\w*\b)*(?:\s*<[^;(){}]*?>)?(?:\s+const\b)?)"
    r"\s*((?:[*&]\s*(?:const\b\s*)?)*)\s*\b([A-Za-z_]\w*)\b\s*(?=[=;,\[(])")
_DECL_MORE = re.compile(r"\s*((?:[*&]\s*(?:const\b\s*)?)*)\s*\b([A-Za-z_]\w*)\b\s*(?=[=;,\[(])")


class Decl:
    """One declared name: its type as text, where the name is, and its initialiser if it has one."""
    def __init__(self, **kw):
        self.__dict__.update(kw)


def parse_decl(masked: str, s: int, e: int) -> list:
    """The names a simple statement masked[s:e] declares (none when it is not a declaration)."""
    m = _DECL.match(masked, s, e)
    if not m:
        return []
    base = re.sub(r"\s+", " ", m.group(1).strip())
    words = re.findall(r"[A-Za-z_]\w*", base)
    if not words or any(w in NOT_A_TYPE for w in words) or m.group(3) in NOT_A_TYPE:
        return []
    out, stop = [], e - 1 if masked[e - 1:e] == ";" else e
    while True:
        ptr, name, pos = re.sub(r"\s+", "", m.group(m.lastindex - 1)), m.group(m.lastindex), m.start(m.lastindex)
        k, depth = m.end(), 0
        while k < stop and not (masked[k] == "," and depth == 0):
            if masked[k] in "([{":
                depth += 1
            elif masked[k] in ")]}":
                depth -= 1
            k += 1
        rest = masked[m.end():k]
        d = Decl(name=name, pos=pos, base=base, type=(base + ptr.replace("const", " const")).strip(),
                 array=rest.lstrip().startswith("["), init=None, ctor=rest.lstrip().startswith("("), count=0)
        r = _ws(masked, m.end(), k)
        if masked[r:r + 1] == "=":
            d.init = (_ws(masked, r + 1, k), k)
        out.append(d)
        if k >= stop:
            break
        m = _DECL_MORE.match(masked, k + 1, e)
        if not m:
            return []
    for d in out:
        d.count = len(out)
    return out


def split_params(masked: str, code: str, po: int, pc: int) -> list:
    """(type, name) for each parameter between the brackets at po and pc."""
    out = []
    for a, b in split_commas(masked, po + 1, pc):
        t = code[a:b]
        mt = masked[a:b]
        eq = mt.find("=")
        if eq >= 0:
            t = t[:eq]
        t = re.sub(r"\s+", " ", t.strip())
        if not t or t == "void":
            continue
        m = re.match(r"^(.*?[\s*&])([A-Za-z_]\w*)$", t)
        if m and m.group(2) not in SCALAR_WORDS and m.group(2) != "const" and \
                m.group(1).strip() not in ("const", "unsigned", "signed", "struct", "class", ""):
            out.append((m.group(1).strip(), m.group(2)))
        else:
            out.append((t, ""))
    return out


def function_decls(code: str, masked: str, fn: Func, root: Stmt) -> list:
    """Every local the function declares, parameters first, each with the position it is declared at."""
    out = [Decl(name=n, pos=fn.popen, base=t, type=t, array="[" in t, init=None, ctor=False, count=1)
           for t, n in split_params(masked, code, fn.popen, fn.pclose) if n]

    def walk(st):
        if st.kind == "simple":
            out.extend(parse_decl(masked, st.s, st.e))
        elif st.kind == "ctl" and st.word == "for":
            p = masked.index("(", st.s)
            semi = masked.find(";", p, st.head_end)
            if semi > 0:
                out.extend(parse_decl(masked, p + 1, semi + 1))
        for sub in st.subs:
            walk(sub)
    walk(root)
    return out


def uses(masked: str, s: int, e: int, name: str) -> list:
    """Positions in masked[s:e] where the plain name is used (not a member of something else)."""
    return [m.start() for m in re.compile(FREE_IDENT + re.escape(name) + r"\b").finditer(masked, s, e)]


def free_idents(masked: str, s: int, e: int) -> list:
    seen, out = set(), []
    for m in re.compile(FREE_IDENT + r"([A-Za-z_]\w*)").finditer(masked, s, e):
        if m.group(1) not in seen:
            seen.add(m.group(1))
            out.append(m.group(1))
    return out


def is_scalar(t: str) -> bool:
    return "*" in t or any(w in SCALAR_WORDS for w in re.findall(r"\w+", t))


def is_literal(masked_text: str, code_text: str) -> bool:
    t = masked_text.strip()
    return (not t and bool(code_text.strip())) or bool(re.match(r"^-?(?:0[xX][0-9A-Fa-f]+|\d+\.?\d*(?:[eE][-+]?\d+)?)[fFuUlL]*$", t)) \
        or t in ("true", "false", "NULL")


def is_modified(masked: str, s: int, e: int, name: str) -> bool:
    """Whether masked[s:e] assigns to the name, steps it, or takes its address (read loosely)."""
    for p in uses(masked, s, e, name):
        if ASSIGN_AFTER.match(masked, p + len(name)):
            return True
        b = masked[max(0, p - 3):p].rstrip()
        if b.endswith(("++", "--")) or (b.endswith("&") and not b.endswith("&&")):
            return True
    return False


def fresh_name(code: str, stem: str) -> str:
    n = 1
    while re.search(r"\b%s%d\b" % (stem, n), code):
        n += 1
    return "%s%d" % (stem, n)


def line_start(code: str, pos: int) -> tuple:
    """(where to insert so that the text lands on a line of its own before pos, that line's indentation)."""
    ls = code.rfind("\n", 0, pos) + 1
    if code[ls:pos].strip() == "":
        return ls, code[ls:pos]
    return pos, ""


def signature(code: str, masked: str, name: str):
    """(return type, [(type, name), ...]) of a function the file declares, or None. For a.b->f it is f."""
    short = re.split(r"::|->|\.", name)[-1].strip()
    for m in re.finditer(r"(?<![\w.>])(?:[A-Za-z_]\w*\s*::\s*)*%s\s*\(" % re.escape(short), masked):
        s = _decl_start(masked, m.start())
        head = masked[s:m.start()]
        if "template" in head or "=" in head:
            continue
        head = re.sub(r"__declspec\s*\([^()]*(?:\([^()]*\))?[^()]*\)", " ", head)
        head = re.sub(r"\b(?:extern|static|inline|__forceinline|__inline|virtual|friend|explicit|__cdecl|__stdcall|"
                      r"__fastcall|__thiscall)\b", " ", head)
        head = re.sub(r"\s+", " ", head).strip()
        if not re.match(r"^(?:const )?(?:(?:unsigned|signed|struct|class) )?[A-Za-z_][\w:]*(?: (?:int|char|long|short))?"
                        r"(?: const)?(?: ?[*&])*$", head) or head.split(" ")[0] in NOT_A_TYPE:
            continue
        try:
            pc = match_close(masked, m.end() - 1)
        except ValueError:
            continue
        return head, split_params(masked, code, m.end() - 1, pc)
    return None


def declared_type(code: str, masked: str, name: str):
    """The type the file declares a variable or member with ('float' for DAT_007B8FE8), or None."""
    for m in re.finditer(r"(?<![\w.>])%s\b" % re.escape(name), masked):
        s = _decl_start(masked, m.start())
        semi = masked.find(";", m.start())
        if semi < 0:
            continue
        for d in parse_decl(masked, s, semi + 1):
            if d.name == name and not d.array and not d.ctor:
                return re.sub(r"\b(?:extern|static|mutable|register)\s+", "", d.type)
    return None


def type_of_expr(code: str, masked_expr: str, decls: list):
    """A cheap guess at an expression's type from the locals: x, x[i] and nothing else."""
    t = masked_expr.strip()
    types = {d.name: d.type for d in decls if not d.array}
    if t in types:
        return types[t]
    m = re.match(r"^([A-Za-z_]\w*)\s*\[[^\[\]]*\]$", t)
    if m and m.group(1) in types and types[m.group(1)].rstrip().endswith("*"):
        return types[m.group(1)].rstrip()[:-1].rstrip()
    return None


# ---------------------------------------------------------------- moves found on 13 December 2026

def _runs(blk: Stmt):
    st = blk.subs
    for i in range(len(st)):
        for j in range(i, len(st)):
            if any(x.kind == "label" for x in st[i:j + 1]):
                break
            yield i, j


def _top_decls(masked: str, stmts: list) -> list:
    out = []
    for st in stmts:
        if st.kind == "simple":
            out.extend(parse_decl(masked, st.s, st.e))
    return out


@safe
def r_wrap_block(code, masked, rng):
    """a; b; c;  ->  a; { b; c; }   Two locals share a stack slot only when they sit in sibling blocks, so a
    frame that is one local too big may want braces around the statements that use one of them. Four times
    in ten a second run of the same block is wrapped in the same try, which gives the two siblings at once."""
    fn = pick_function(code, masked, rng)
    runs = []                                   # (start, end, weight, declares something, its block)
    for blk in blocks_of(body_of(masked, fn)):
        st = blk.subs
        for i, j in _runs(blk):
            if (i == 0 and j == len(st) - 1) or (i == j and st[i].kind == "block"):
                continue
            names = [d.name for d in _top_decls(masked, st[i:j + 1])]
            if any(uses(masked, st[j].e, blk.e, n) for n in names):
                continue                      # a declaration would be cut off from its later uses
            w = 1.0
            if names:                         # likeliest: from a declaration to the last use of what it declares
                starts = st[i].kind == "simple" and bool(parse_decl(masked, st[i].s, st[i].e))
                tight = any(uses(masked, st[j].s, st[j].e, n) for n in names)
                w = (3.0 if starts else 1.0) * (3.0 if tight else 1.0)
            runs.append((st[i].s, st[j].e, w, bool(names), blk))
    with_decl = [r for r in runs if r[3]]
    pool = with_decl or runs
    if not pool:
        return None
    first = _weighted(rng, pool, [r[2] for r in pool])
    chosen = [first]
    if first[3] and rng.random() < 0.4:
        others = [r for r in with_decl if r[4] is first[4] and (r[1] <= first[0] or r[0] >= first[1])]
        if others:
            chosen.append(_weighted(rng, others, [r[2] for r in others]))
    new = code
    for s, e in sorted(((r[0], r[1]) for r in chosen), reverse=True):
        new = new[:s] + "{ " + new[s:e] + " }" + new[e:]
    return new


@safe
def r_unwrap_block(code, masked, rng):
    """a; { b; c; }  ->  a; b; c;   when nothing the block declares would clash with or be seen by the rest."""
    fn = pick_function(code, masked, rng)
    pool = []
    for blk in blocks_of(body_of(masked, fn)):
        outer = {d.name for d in _top_decls(masked, blk.subs)}
        for st in blk.subs:
            if st.kind != "block":
                continue
            names = [d.name for d in _top_decls(masked, st.subs)]
            if any(n in outer or uses(masked, st.e, blk.e, n) for n in names):
                continue
            pool.append(st)
    if not pool:
        return None
    st = rng.choice(pool)
    return code[:st.s] + code[st.s + 1:st.e - 1].strip() + code[st.e:]


class _Run:
    def __init__(self, **kw):
        self.__dict__.update(kw)


def helper_runs(code: str, masked: str, fn: Func) -> list:
    """The runs of statements in a function that can become a helper: each declares locals of its own and
    hands at most one of them on, or ends by assigning one local of the function."""
    root = body_of(masked, fn)
    decls = function_decls(code, masked, fn, root)
    out = []
    for blk in blocks_of(root):
        st = blk.subs
        for i, j in _runs(blk):
            s, e = st[i].s, st[j].e
            if re.search(r"\b(return|break|continue|goto|__asm|va_start|va_arg|alloca|_alloca|__try)\b", masked[s:e]):
                continue
            top = _top_decls(masked, st[i:j + 1])
            inner = {d.name for d in decls if s <= d.pos < e}
            outs = [d for d in top if uses(masked, e, blk.e, d.name)]
            before = {}
            for d in decls:
                if d.pos < s and d.name not in inner:
                    before[d.name] = d
            mode, out_decl, ret_expr, body_end = None, None, None, e
            last = st[j]
            m = re.match(r"([A-Za-z_]\w*)\s*=(?!=)\s*", masked[last.s:last.e]) if last.kind == "simple" else None
            if not outs and m and m.group(1) in before and not before[m.group(1)].array:
                mode, out_decl = "assign", before[m.group(1)]
                ret_expr, body_end = code[last.s + m.end():last.e - 1].strip(), last.s
            elif len(outs) <= 1 and [d for d in top if d not in outs]:
                mode = "decl" if outs else "void"
                if outs:
                    out_decl = outs[0]
                    if out_decl.array:
                        continue
                    mine = parse_decl(masked, last.s, last.e) if last.kind == "simple" else []
                    if len(mine) == 1 and mine[0].name == out_decl.name and mine[0].init:
                        ret_expr, body_end = code[mine[0].init[0]:mine[0].init[1]].strip(), last.s
            if mode is None:
                continue
            inputs = [before[n] for n in free_idents(masked, s, body_end) + free_idents(masked, body_end, e)
                      if n in before and not (mode == "assign" and n == out_decl.name
                                              and not uses(masked, s, body_end, n)
                                              and len(uses(masked, body_end, e, n)) == 1)]
            inputs = list(dict.fromkeys(inputs))
            if any(d.array for d in inputs):
                continue
            natural = ret_expr is not None
            own = [d for d in top if d is not out_decl]
            weight = (4.0 if natural else 1.0) / (1 + len(inputs)) ** 2
            if any(x.kind != "simple" for x in st[i:j + 1]):
                weight *= 0.25
            out.append(_Run(s=s, e=e, mode=mode, out=out_decl, ret_expr=ret_expr, body_end=body_end,
                            inputs=inputs, natural=natural, weight=weight,
                            on_stack=any(d.array or not is_scalar(d.type) for d in own)))
    return out


def helper_site(code: str, masked: str, fn: Func) -> tuple:
    """Where a helper of this function goes: (position, indentation, whether it is a member). A member
    function's helper goes into its class, before the function's own declaration; any other above it."""
    if "template" in masked[fn.head_start:fn.name_start]:
        raise ValueError("a template's helper would need its parameters")
    if fn.cls and not fn.in_class:
        cls = fn.cls.split("::")[-1]
        for m in re.finditer(r"\b(?:class|struct)\s+%s\b[^;{}()]*\{" % re.escape(cls), masked):
            o = m.end() - 1
            c = match_close(masked, o)
            for mm in re.finditer(r"(?<![\w:~])%s\s*\(" % re.escape(fn.short), masked[o:c]):
                p = o + mm.start()
                if masked[o + 1:p].count("{") != masked[o + 1:p].count("}"):
                    continue
                pos, ind = line_start(code, _decl_start(masked, p))
                return pos, ind or "    ", True
        raise ValueError("the class does not declare the function")
    pos, ind = line_start(code, fn.head_start)
    return pos, ind, fn.in_class


def _dedent(text: str, ind: str) -> str:
    lines = text.strip().split("\n")
    rest = [ln for ln in lines[1:] if ln.strip()]
    cut = min((len(ln) - len(ln.lstrip()) for ln in rest), default=0)
    return ("\n" + ind).join([lines[0]] + [ln[cut:] if ln.strip() else "" for ln in lines[1:]])


def _param(d: Decl, modified: bool) -> str:
    t = re.sub(r"\b(?:static|register|extern)\s+", "", d.type)
    if "&" in t:
        return f"{t} {d.name}"
    if modified:
        return f"{t}& {d.name}"
    if is_scalar(t):
        return f"{t} {d.name}"
    return f"{t}& {d.name}" if t.startswith("const ") else f"const {t}& {d.name}"


def _apply_helpers(code: str, masked: str, fn: Func, runs: list) -> str:
    pos, ind, member = helper_site(code, masked, fn)
    is_static = bool(re.search(r"\bstatic\b", masked[fn.head_start:fn.name_start]))
    n = 1
    while re.search(r"\bPermHelper%d\b" % n, code):
        n += 1
    new, defs = code, []
    for k, r in enumerate(sorted(runs, key=lambda r: r.s)):
        r.name = "PermHelper%d" % (n + k)
    for r in sorted(runs, key=lambda r: -r.s):
        params = ", ".join(_param(d, is_modified(masked, r.s, r.e, d.name)) for d in r.inputs)
        call = "%s(%s)" % (r.name, ", ".join(d.name for d in r.inputs))
        body = _dedent(code[r.s:r.body_end], ind + "    ")
        if r.mode == "void":
            ret, repl = "void", call + ";"
        else:
            ret = re.sub(r"\b(?:static|register|extern)\s+", "", r.out.type)
            body += ("\n" + ind + "    " if body else "") + ("return %s;" % (r.ret_expr if r.ret_expr is not None else r.out.name))
            repl = (f"{r.out.name} = {call};" if r.mode == "assign" else f"{r.out.type} {r.out.name} = {call};")
        tail = " const" if member and fn.is_const and not is_static else ""
        lead = "static __forceinline" if member and is_static else "__forceinline"
        defs.append(f"{ind}{lead} {ret} {r.name}({params}){tail}\n{ind}{{\n{ind}    "
                    + body + f"\n{ind}}}\n")
        new = new[:r.s] + repl + new[r.e:]
    return new[:pos] + "".join(reversed(defs)) + new[pos:]


def _weighted(rng, items, weights):
    total = sum(weights)
    x = rng.random() * total
    for it, w in zip(items, weights):
        x -= w
        if x <= 0:
            return it
    return items[-1]


@safe
def r_extract_helper(code, masked, rng):
    """A run of statements becomes a __forceinline helper (a member when the function is one), given what it
    reads and returning what it makes. The locals of an expanded helper are laid out apart from the
    function's own: 0x0054EAD0 went from 406 to 417 of 417 with its closest-point search in a helper."""
    fn = pick_function(code, masked, rng)
    runs = helper_runs(code, masked, fn)
    if not runs:
        return None
    return _apply_helpers(code, masked, fn, [_weighted(rng, runs, [r.weight for r in runs])])


@safe
def r_extract_two_helpers(code, masked, rng):
    """Two runs that do not overlap become two __forceinline helpers at once. Locals of two different
    expanded helpers can share one stack slot, which two locals of the function itself never do."""
    fn = pick_function(code, masked, rng)
    runs = helper_runs(code, masked, fn)
    pairs = [(a, b) for a in runs for b in runs if a.e <= b.s]
    if not pairs:
        return None
    good = [(a, b) for a, b in pairs if a.natural and b.natural and a.on_stack and b.on_stack]
    pool = good if good and rng.random() < 0.8 else pairs
    a, b = _weighted(rng, pool, [a.weight * b.weight for a, b in pool])
    return _apply_helpers(code, masked, fn, [a, b])


def _remove_statement(code: str, s: int, e: int) -> str:
    ls = code.rfind("\n", 0, s) + 1
    if code[ls:s].strip() == "":
        nl = code.find("\n", e)
        if nl >= 0 and code[e:nl].strip() == "":
            return code[:ls] + code[nl + 1:]
    k = e
    while k < len(code) and code[k] in " \t":
        k += 1
    return code[:s] + code[k:]


def _inline_local(code, masked, rng, want):
    """T x = EXPR; ... x ...  ->  ... EXPR ...   for a local read exactly once later in its block. 'want'
    says which cases: 'next' is a call used by the very next statement, 'far' is everything else."""
    fn = pick_function(code, masked, rng)
    pool = []
    for blk in blocks_of(body_of(masked, fn)):
        st = blk.subs
        for i, a in enumerate(st):
            if a.kind != "simple":
                continue
            ds = parse_decl(masked, a.s, a.e)
            if len(ds) != 1 or not ds[0].init or ds[0].array:
                continue
            d = ds[0]
            us = uses(masked, a.e, blk.e, d.name)
            if len(us) != 1:
                continue
            p = us[0]
            k = next(x for x in range(i + 1, len(st)) if st[x].s <= p < st[x].e)
            b = st[k]
            if b.kind == "ctl" and not (b.word in ("if", "switch") and p < b.head_end):
                continue                       # inside a loop or a branch it would run at another time
            if b.kind not in ("simple", "ctl") or is_modified(masked, b.s, b.e, d.name):
                continue
            is_next_call = k == i + 1 and "(" in masked[d.init[0]:d.init[1]]
            if is_next_call != (want == "next"):
                continue
            pool.append((a, d, p))
    if not pool:
        return None
    a, d, p = rng.choice(pool)
    expr = code[d.init[0]:d.init[1]].strip()
    prev, nxt = masked[:p].rstrip()[-1:], masked[p + len(d.name):].lstrip()[:1]
    if not (prev in "(,=" and nxt in "),;"):
        expr = "(" + expr + ")"
    new = code[:p] + expr + code[p + len(d.name):]
    return _remove_statement(new, a.s, a.e)


@safe
def r_nest_call(code, masked, rng):
    """T* o = f(a); g(o);  ->  g(f(a));   The stack is then cleaned up after each call (add esp twice)
    instead of once after both."""
    return _inline_local(code, masked, rng, "next")


@safe
def r_inline_local(code, masked, rng):
    """const char* t = argv[2]; a(); b(t);  ->  a(); b(argv[2]);   The read moves down to where it is used."""
    return _inline_local(code, masked, rng, "far")


_CALL = re.compile(r"(?<![\w.>:])((?:[A-Za-z_]\w*\s*(?:::|\.|->)\s*)*[A-Za-z_]\w*)\s*(<[^<>()]*>)?\s*\(")
_NOT_CALLS = {"if", "for", "while", "switch", "return", "sizeof", "catch", "__declspec", "defined", "delete", "new"}


def _calls(masked: str, s: int, e: int):
    """(match, index of '(', index of ')') for each call in masked[s:e]."""
    for m in _CALL.finditer(masked, s, e):
        if m.group(1).split("::")[-1].strip() in _NOT_CALLS or m.group(1) in NOT_A_TYPE:
            continue
        try:
            c = match_close(masked, m.end() - 1)
        except ValueError:
            continue
        if c < e:
            yield m, m.end() - 1, c


def _statement_spans(masked: str, root: Stmt):
    """(block, index, statement, start, end) for the parts a local can be put in front of: simple statements
    that are not declarations of several names, and the condition of an if or a switch."""
    for blk in blocks_of(root):
        for k, st in enumerate(blk.subs):
            if st.kind == "simple":
                yield blk, k, st, st.s, st.e
            elif st.kind == "ctl" and st.word in ("if", "switch"):
                yield blk, k, st, st.s, st.head_end


def _call_type(code, masked, m):
    """The type a call gives: the cast's own type, else the declared return type."""
    name = m.group(1)
    if name in ("dynamic_cast", "static_cast", "reinterpret_cast", "const_cast") and m.group(2):
        return code[m.start(2) + 1:m.end(2) - 1].strip()
    if m.group(2):
        return None
    sig = signature(code, masked, name)
    return sig[0] if sig and sig[0] != "void" else None


@safe
def r_unnest_call(code, masked, rng):
    """g(f(a));  ->  T t = f(a); g(t);   The inner call's result gets a local in the statement before, and
    the two calls' arguments come off the stack together (one add esp)."""
    fn = pick_function(code, masked, rng)
    pool = []
    for blk, k, st, s, e in _statement_spans(masked, body_of(masked, fn)):
        declared = {d.name for d in parse_decl(masked, s, e)} if st.kind == "simple" else set()
        for m, po, pc in _calls(masked, s, e):
            outer = [x for x in _calls(masked, s, e) if x[1] < m.start() and x[2] > pc]
            if not outer or declared & set(free_idents(masked, m.start(), pc + 1)):
                continue
            t = _call_type(code, masked, m)
            if t:
                pool.append((st, m.start(), pc + 1, t))
    if not pool:
        return None
    st, a, b, t = rng.choice(pool)
    name = fresh_name(code, "t")
    pos, ind = line_start(code, st.s)
    new = code[:a] + name + code[b:]
    return new[:pos] + f"{ind}{t} {name} = {code[a:b]};" + ("\n" if ind or pos != st.s else " ") + new[pos:]


@safe
def r_hoist_arg(code, masked, rng):
    """a(); b(argv[2]);  ->  const char* t = argv[2]; a(); b(t);   An argument of a later call is read into a
    local before an earlier statement, so the read (and often the push) comes before that statement's code."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    decls = function_decls(code, masked, fn, root)
    pool = []
    for blk, k, st, s, e in _statement_spans(masked, root):
        declared = {d.name for d in parse_decl(masked, s, e)} if st.kind == "simple" else set()
        for m, po, pc in _calls(masked, s, e):
            sig = signature(code, masked, m.group(1)) if not m.group(2) else None
            for idx, (a, b) in enumerate(split_commas(masked, po + 1, pc)):
                mt = masked[a:b].strip()
                if not mt or is_literal(mt, code[a:b]) or re.match(r"^[A-Za-z_]\w*$", mt):
                    continue
                if declared & set(free_idents(masked, a, b)):
                    continue
                t = sig[1][idx][0] if sig and idx < len(sig[1]) and "..." not in sig[1][idx][0] else None
                t = t or type_of_expr(code, mt, [d for d in decls if d.pos < s])
                if not t:
                    continue
                lo = k
                names = set(free_idents(masked, a, b))
                while lo > 0 and k - lo < 4 and not any(d.name in names and d.pos >= blk.subs[lo - 1].s
                                                         for d in decls if d.pos < s):
                    lo -= 1
                pool.append((blk, k, lo, a, b, t))
    if not pool:
        return None
    blk, k, lo, a, b, t = rng.choice(pool)
    at = rng.randrange(lo, k) if lo < k and rng.random() < 0.85 else k
    while at < k and blk.subs[at].kind == "label":
        at += 1
    name = fresh_name(code, "t")
    lead = len(code[a:b]) - len(code[a:b].lstrip())
    new = code[:a + lead] + name + code[a + len(code[a:b].rstrip()):]
    pos, ind = line_start(code, blk.subs[at].s)
    return new[:pos] + f"{ind}{t} {name} = {code[a:b].strip()};" + ("\n" if ind or pos != blk.subs[at].s else " ") + new[pos:]


@safe
def r_local_for_store(code, masked, rng):
    """G = EXPR; f(G);  ->  T v = EXPR; G = v; f(v);   What is stored in a global or a member is kept in a
    local too, so later reads use the value in hand instead of loading it again."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    local = {d.name for d in function_decls(code, masked, fn, root)}
    pool = []
    for blk in blocks_of(root):
        for k, st in enumerate(blk.subs):
            if st.kind != "simple":
                continue
            m = re.match(r"((?:[A-Za-z_]\w*\s*(?:->|\.)\s*)*([A-Za-z_]\w*))\s*=(?!=)\s*", masked[st.s:st.e])
            if not m or m.group(1) in local or _word_at(masked, st.s) in NOT_A_TYPE:
                continue
            t = declared_type(code, masked, m.group(2))
            if t and "&" not in t:
                pool.append((blk, k, st, m, t))
    if not pool:
        return None
    blk, k, st, m, t = rng.choice(pool)
    lhs, name = code[st.s:st.s + m.end(1)], fresh_name(code, "v")
    expr = code[st.s + m.end():st.e - 1].strip()
    tail = code[st.e:blk.e]
    if rng.random() < 0.75:                      # later reads in the block use the local, up to the next store
        mt = masked[st.e:blk.e]
        pat = re.compile(r"(?<![\w.>])" + r"\s*".join(re.escape(x) for x in re.split(r"\s+", m.group(1))) + r"(?![\w(\[])")
        stop = next((x.start() for x in pat.finditer(mt) if ASSIGN_AFTER.match(mt, x.end())), len(mt))
        hits = [x for x in pat.finditer(mt) if x.end() <= stop and mt[:x.start()].rstrip()[-1:] != "&"]
        for x in reversed(hits):
            tail = tail[:x.start()] + name + tail[x.end():]
    pos, ind = line_start(code, st.s)
    sep = "\n" + ind if ind or pos != st.s else " "
    return code[:st.s] + f"{t} {name} = {expr};{sep}{lhs} = {name};" + tail + code[blk.e:]


_REL = re.compile(r"(?<![<>\-=!+*/%&|^])(<=|>=|<|>)(?![<>=])")
_SWAP = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
_NOT = {"<": ">=", ">=": "<", ">": "<=", "<=": ">"}
_FLOAT_LIT = re.compile(r"(?<![\w.])(?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?[fF]?(?!\w)|\(\s*(?:float|double)\s*\)")


def _operand_left(masked: str, i: int) -> int:
    depth, k = 0, i - 1
    while k >= 0:
        c = masked[k]
        if c in ")]":
            depth += 1
        elif c in "([":
            if depth == 0:
                break
            depth -= 1
        elif depth == 0:
            if c == ":" and (masked[k - 1:k] == ":" or masked[k + 1:k + 2] == ":"):
                pass
            elif c == ">" and masked[k - 1:k] == "-":
                pass
            elif c in "<>":
                raise ValueError("another comparison or a template")
            elif c in ",;?:{}=!&|^#":
                break
        k -= 1
    return k + 1


def _operand_right(masked: str, i: int) -> int:
    depth, k = 0, i
    while k < len(masked):
        c = masked[k]
        if c in "([":
            depth += 1
        elif c in ")]":
            if depth == 0:
                break
            depth -= 1
        elif depth == 0:
            if c == ":" and (masked[k - 1:k] == ":" or masked[k + 1:k + 2] == ":"):
                pass
            elif c == ">" and masked[k - 1:k] == "-":
                pass
            elif c in "<>":
                raise ValueError("another comparison or a template")
            elif c in ",;?:{}=!&|^#":
                break
        k += 1
    return k


def float_names(masked: str) -> set:
    out = set()
    for m in re.finditer(r"\b(?:float|double)\b\s*&?\s*([A-Za-z_]\w*(?:\s*,\s*[A-Za-z_]\w*)*)", masked):
        out.update(x.strip() for x in m.group(1).split(","))
    return out


def comparisons(code: str, masked: str) -> list:
    """Every a < b, a <= b, a > b, a >= b inside a function body, with its two operands in full:
    (start, end, a, op, b, negated, looks like floats). 'negated' means it stands as !(a op b)."""
    out, floats = [], float_names(masked)
    bodies = [(f.body_open, f.body_close) for f in functions(code, masked)]
    for m in _REL.finditer(masked):
        if not any(o < m.start() < c for o, c in bodies):
            continue
        try:
            ls, re_ = _operand_left(masked, m.start()), _operand_right(masked, m.end())
        except ValueError:
            continue
        w = _word_at(masked, _ws(masked, ls))
        if w in ("return", "case", "else", "throw"):
            ls = _ws(masked, ls) + len(w)
        a, b = masked[ls:m.start()].strip(), masked[m.end():re_].strip()
        if not a or not b or re.search(r"\b(template|class|typename|operator|struct)\b|_cast$", a) \
                or re.search(r"\b(template|class|typename|operator|struct)\b", b):
            continue
        ls = _ws(masked, ls)
        while re_ > m.end() and masked[re_ - 1].isspace():
            re_ -= 1
        s, e, neg = ls, re_, False
        p, q = _ws_back(masked, ls - 1), _ws(masked, re_)
        if p >= 1 and masked[p] == "(" and masked[q:q + 1] == ")" and masked[_ws_back(masked, p - 1)] == "!":
            s, e, neg = _ws_back(masked, p - 1), q + 1, True
        both = masked[ls:re_]
        fl = bool(_FLOAT_LIT.search(both)) or bool(floats & set(re.findall(r"[A-Za-z_]\w*", both)))
        out.append((s, e, code[ls:m.start()].strip(), m.group(1), code[m.end():re_].strip(), neg, fl))
    return out


@safe
def r_float_compare(code, masked, rng):
    """a < b  <->  b > a  <->  !(a >= b)  <->  !(b <= a), and the same for <=, > and >=. On x87 the left side is
    the one loaded and each operator has its own mask and jump, so the four spellings are four byte strings."""
    cs = comparisons(code, masked)
    fl = [c for c in cs if c[6]]
    pool = fl if fl and rng.random() < 0.85 else cs
    if not pool:
        return None
    s, e, a, op, b, neg, _fl = rng.choice(pool)
    now = (a, op, b, neg)
    true_op = _NOT[op] if neg else op            # the comparison that holds, read with a on the left
    forms = [(a, true_op, b, False), (b, _SWAP[true_op], a, False),
             (a, _NOT[true_op], b, True), (b, _SWAP[_NOT[true_op]], a, True)]
    x, o, y, n = rng.choice([f for f in forms if f != now])
    text = f"!({x} {o} {y})" if n else (f"({x} {o} {y})" if neg else f"{x} {o} {y}")
    return code[:s] + text + code[e:]


def _ternary(masked: str, s: int, e: int):
    """(end of the condition, start of the first arm, end of it, start of the second) of c ? x : y."""
    depth, q = 0, -1
    for k in range(s, e):
        c = masked[k]
        if c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif depth == 0 and c == "?":
            if q >= 0:
                return None
            q = k
        elif depth == 0 and c == ":" and q >= 0 and masked[k - 1] != ":" and masked[k + 1:k + 2] != ":":
            return q, q + 1, k, k + 1
    return None


def _single_call(masked: str, s: int, e: int):
    """masked[s:e] as one plain call f(args): (name, '(' index, ')' index), or None."""
    s = _ws(masked, s, e)
    m = re.compile(r"((?:[A-Za-z_]\w*\s*::\s*)*[A-Za-z_]\w*)\s*\(").match(masked, s, e)
    if not m or m.group(1) in _NOT_CALLS:
        return None
    c = match_close(masked, m.end() - 1)
    if masked[c + 1:e].strip():
        return None
    return m.group(1), m.end() - 1, c


@safe
def r_ternary_tails(code, masked, rng):
    """T x = c ? f(a) : g(b); U y = h(x);  ->  U y = c ? Fh(a) : Gh(b);   with two inline helpers that each
    make the call and then do the shared tail. The compiler folds the two tails into one after the join,
    which gives one stack clean-up for the lot: 0x0056A580 went from 52 to 78 of 78 this way."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    decls = function_decls(code, masked, fn, root)
    ltypes = {d.name: d for d in decls}
    pool = []
    for blk in blocks_of(root):
        st = blk.subs
        for i in range(len(st) - 1):
            a, b = st[i], st[i + 1]
            if a.kind != "simple" or b.kind != "simple":
                continue
            ds = parse_decl(masked, a.s, a.e)
            if len(ds) == 1 and ds[0].init and not ds[0].array:
                x, xt, (is_, ie) = ds[0].name, ds[0].type, ds[0].init
            else:
                m = re.match(r"([A-Za-z_]\w*)\s*=(?!=)\s*", masked[a.s:a.e])
                if not m or m.group(1) not in ltypes or ltypes[m.group(1)].array:
                    continue
                x, xt, is_, ie = m.group(1), ltypes[m.group(1)].type, a.s + m.end(), a.e - 1
            t = _ternary(masked, is_, ie)
            if not t:
                continue
            arms = [_single_call(masked, t[1], t[2]), _single_call(masked, t[3], ie)]
            if not all(arms):
                continue
            if len(uses(masked, b.s, b.e, x)) != 1 or uses(masked, b.e, blk.e, x) or is_modified(masked, b.s, b.e, x):
                continue
            db = parse_decl(masked, b.s, b.e)
            mb = re.match(r"([A-Za-z_]\w*)\s*=(?!=)\s*", masked[b.s:b.e])
            if len(db) == 1 and db[0].init and not db[0].array:
                ret, lead, ts, te = db[0].type, f"{db[0].type} {db[0].name} = ", db[0].init[0], db[0].init[1]
                skip = {db[0].name}
            elif db:
                continue
            elif mb and mb.group(1) in ltypes and mb.group(1) != x:
                ret, lead, ts, te, skip = ltypes[mb.group(1)].type, mb.group(1) + " = ", b.s + mb.end(), b.e - 1, {mb.group(1)}
            elif _word_at(masked, b.s) in NOT_A_TYPE:
                continue
            else:
                ret, lead, ts, te, skip = "void", "", b.s, b.e - 1, set()
            sub = False
            if any(n in ltypes and n != x for n in free_idents(masked, ts, te)):
                # The statement uses other locals too: the tail is then the widest call or cast round the
                # result that uses nothing else of the function's, and the rest of the statement stays.
                p = uses(masked, b.s, b.e, x)[0]
                found = None
                for mc, po, pc in sorted(_calls(masked, b.s, b.e), key=lambda c: c[2] - c[1]):
                    if not po < p < pc:
                        continue
                    if any(n in ltypes and n != x for n in free_idents(masked, mc.start(), pc + 1)):
                        break
                    ct = _call_type(code, masked, mc)
                    if ct:
                        found = (ct, mc.start(), pc + 1)
                if not found:
                    continue
                (ret, ts, te), lead, sub = found, "", True
            helpers = []
            for name, po, pc in arms:
                sig = signature(code, masked, name)
                params, inner, outer = [], [], []
                for idx, (p, q) in enumerate(split_commas(masked, po + 1, pc)):
                    text = code[p:q].strip()
                    if is_literal(masked[p:q], code[p:q]):
                        inner.append(text)
                        continue
                    pt = sig[1][idx][0] if sig and idx < len(sig[1]) and "..." not in sig[1][idx][0] else None
                    pt = pt or type_of_expr(code, masked[p:q], decls)
                    if not pt:
                        break
                    params.append(f"{pt} p{len(params)}")
                    inner.append(f"p{len(params) - 1}")
                    outer.append(text)
                else:
                    helpers.append((name, params, inner, outer))
            if len(helpers) == 2:
                pool.append((a, b, x, xt, t, is_, ret, lead, ts, te, helpers, sub))
    if not pool:
        return None
    a, b, x, xt, t, is_, ret, lead, ts, te, helpers, sub = rng.choice(pool)
    pos, ind, member = helper_site(code, masked, fn)
    is_static = bool(re.search(r"\bstatic\b", masked[fn.head_start:fn.name_start]))
    n = 1
    while re.search(r"\bPermTail%d\b" % n, code) or re.search(r"\bPermTail%d\b" % (n + 1), code):
        n += 1
    xl = x if not re.match(r"^p\d+$", x) else "r"
    tail = re.sub(r"(?<![\w.>])%s\b" % re.escape(x), xl, code[ts:te].strip()) if xl != x else code[ts:te].strip()
    xt = re.sub(r"\b(?:static|register|extern)\s+", "", xt)
    ret = re.sub(r"\b(?:static|register|extern)\s+", "", ret)
    defs, calls = "", []
    for k, (name, params, inner, outer) in enumerate(helpers):
        hn = "PermTail%d" % (n + k)
        end = f"{tail};" if ret == "void" else f"return {tail};"
        const = " const" if member and fn.is_const and not is_static else ""
        lead_kw = "static __forceinline" if member and is_static else "__forceinline"
        defs += (f"{ind}{lead_kw} {ret} {hn}({', '.join(params)}){const} "
                 f"{{ {xt} {xl} = {name}({', '.join(inner)}); {end} }}\n")
        calls.append(f"{hn}({', '.join(outer)})")
    cond = code[is_:t[0]].strip()
    if sub:
        repl = f"{cond} ? {calls[0]} : {calls[1]}"
        if not (masked[:ts].rstrip()[-1:] in "(,=" and masked[te:].lstrip()[:1] in "),;"):
            repl = "(" + repl + ")"
        new = _remove_statement(code[:ts] + repl + code[te:], a.s, a.e)
    elif ret == "void":
        new = _remove_statement(code[:b.s] + f"if ({cond}) {calls[0]}; else {calls[1]};" + code[b.e:], a.s, a.e)
    else:
        new = _remove_statement(code[:b.s] + f"{lead}{cond} ? {calls[0]} : {calls[1]};" + code[b.e:], a.s, a.e)
    return new[:pos] + defs + new[pos:]


@safe
def r_static_helper(code, masked, rng):
    """__declspec(noinline) T f(...)  <->  static __declspec(noinline) T f(...)   A function nothing outside
    the file can call has no calling convention to keep: the compiler hands it arguments in registers."""
    fns = [f for f in functions(code, masked)
           if "__declspec(noinline)" in re.sub(r"\s+", "", masked[f.head_start:f.name_start])]
    if not fns:
        return None
    f = rng.choice(fns)
    make_static = not re.search(r"\bstatic\b", masked[f.head_start:f.name_start])
    spots = [(f.head_start, f.name_start)]
    for m in re.finditer(r"(?<![\w.>:])%s\s*\(" % re.escape(f.short), masked):    # its earlier declarations too
        s = _decl_start(masked, m.start())
        if s != f.head_start and masked[match_close(masked, m.end() - 1) + 1:].lstrip()[:1] == ";" \
                and re.search(r"\b(extern|static)\b", masked[s:m.start()]) and "=" not in masked[s:m.start()]:
            spots.append((s, m.start()))
    new = code
    for s, e in sorted(spots, reverse=True):
        head = code[s:e]
        if make_static:
            head = "static " + re.sub(r'\bextern\s+(?:"C(?:\+\+)?"\s*)?', "", head, count=1)
        else:
            head = re.sub(r"\bstatic\s+", "", head, count=1)
        new = new[:s] + head + new[e:]
    return new


_DATA = re.compile(
    r'^([ \t]*)(extern[ \t]+"C"[ \t]+|extern[ \t]+|static[ \t]+)'
    r'((?:(?:const|volatile)[ \t]+)*(?:(?:unsigned|signed)[ \t]+)?[A-Za-z_][\w:]*(?:[ \t]+const)?(?:[ \t]*\*+)?)[ \t]*'
    r'((?:\**[ \t]*DAT_[0-9A-Fa-f]{8}[ \t]*,[ \t]*)*\**[ \t]*DAT_[0-9A-Fa-f]{8})[ \t]*;', re.M)


def data_declarations(code: str, masked: str) -> list:
    """Declarations of address-named data whose linkage can be toggled: (match, is it static now). Arrays
    and initialised data do not fit the pattern; a variable whose address the file takes is left alone."""
    out = []
    for m in _DATA.finditer(code):
        if masked[m.start(2):m.start(2) + 6].strip() == "" or re.match(r"^(?:return|typedef|struct|class|union|enum)\b", m.group(3)):
            continue
        names = re.findall(r"DAT_[0-9A-Fa-f]{8}", m.group(4))
        if any(re.search(r"(?<!&)&\s*%s\b" % n, masked) for n in names):
            continue
        out.append((m, m.group(2).startswith("static")))
    return out


@safe
def r_data_linkage(code, masked, rng):
    """extern "C" float DAT_007B8FE8;  <->  static float DAT_007B8FE8;   A store to an extern global holds
    back later reads through pointers; a file-static one whose address is never taken does not, so the
    compiler moves such a read above the store. 0x0040B2C0 went from 50 to 68 of 68 on this alone."""
    ds = data_declarations(code, masked)
    if not ds:
        return None
    m, was_static = rng.choice(ds)
    chosen = [m] if rng.random() < 0.5 else [x for x, st in ds if st == was_static]
    new = code
    for x in sorted(chosen, key=lambda x: -x.start()):
        rest = new[x.end(2):]
        if not was_static:                      # a static const without an initialiser does not compile
            rest = re.sub(r"^const\s+|(?<=\w)\s+const(?=\s)", "", rest, count=1)
        new = new[:x.start(2)] + ('extern "C" ' if was_static else "static ") + rest
    return new


_FLOAT_FACTOR = re.compile(r"([*/])(\s*)((?:\d+\.\d*|\.\d+)(?:[eE][-+]?\d+)?([fF]?))(?![\w.])")
_CONST_NOTE = "; to be named DAT_<the address the game reads there>"


def _ca_close(masked: str, i: int) -> int:
    """Index of the bracket that closes the one at masked[i] (or -1)."""
    depth = 0
    for j in range(i, len(masked)):
        if masked[j] in "([":
            depth += 1
        elif masked[j] in ")]":
            depth -= 1
            if depth == 0:
                return j
    return -1


def _ca_split(text: str, sep: str) -> list:
    """Split at sep characters that are outside brackets."""
    out, depth, last = [], 0, 0
    for j, ch in enumerate(text):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == sep and depth == 0:
            out.append(text[last:j])
            last = j + 1
    out.append(text[last:])
    return out


def _ca_call(stmt: str):
    """'f(a, b);' -> ('f', ['a', 'b']) for a statement that is one call (on an object or not), else None."""
    m = re.match(r"\s*([A-Za-z_][\w:]*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|\s*\(\s*\))*)\s*\(", stmt)
    if not m:
        return None
    o = m.end() - 1
    c = _ca_close(stmt, o)
    if c < 0 or stmt[c + 1:].strip() != ";":
        return None
    inner = stmt[o + 1:c]
    return m.group(1), ([a.strip() for a in _ca_split(inner, ",")] if inner.strip() else [])


@safe
def r_call_arms(code, masked, rng):
    """f(x, c ? a : b);  <->  if (c) f(x, a); else f(x, b);
    A value picked with ?: and passed to one call is worked out into one register (`mov eax, K; push eax`, or
    sbb arithmetic for two constants); two calls, one per arm, push in each arm and share the call
    (`push a; jmp L` ... `push b; L: call f`). ("Two arms that end the same way are given one ending".)"""
    st = statements(code, masked)
    fwd = []
    for a, b in st:
        parts = _ca_call(masked[a:b])
        if not parts:
            continue
        name, args = parts
        for k, arg in enumerate(args):
            q = _ca_split(arg, "?")
            if len(q) == 2 and len(_ca_split(q[1], ":")) == 2 and not re.match(r"\s*(return|if|while|for)\b", name):
                fwd.append((a, b, k))
    back = []
    for m in re.finditer(r"\bif\s*\(", masked):
        o = m.end() - 1
        c = _ca_close(masked, o)
        if c < 0:
            continue
        rest = masked[c + 1:]
        mm = (re.match(r"\s*(\{\s*)?([^;{}]+;)\s*(\}\s*)?else\s*(\{\s*)([^;{}]+;)(\s*\})", rest)
              or re.match(r"\s*(\{\s*)?([^;{}]+;)\s*(\}\s*)?else\s*()([^;{}]+;)()", rest))
        if not mm or bool(mm.group(1)) != bool(mm.group(3)):
            continue
        p1, p2 = _ca_call(mm.group(2)), _ca_call(mm.group(5))
        if not p1 or not p2 or p1[0].replace(" ", "") != p2[0].replace(" ", "") or len(p1[1]) != len(p2[1]):
            continue
        diff = [k for k in range(len(p1[1])) if p1[1][k] != p2[1][k]]
        if len(diff) == 1:
            back.append((m.start(), c + 1 + mm.end(), o, c, mm, diff[0]))
    if fwd and (not back or rng.random() < 0.5):
        a, b, k = rng.choice(fwd)
        name, args = _ca_call(code[a:b])
        cond, rest = _ca_split(args[k], "?")
        x, y = _ca_split(rest, ":")
        cond = cond.strip()
        if cond.startswith("(") and _ca_close(cond, 0) == len(cond) - 1:
            cond = cond[1:-1].strip()
        one = args[:k] + [x.strip()] + args[k + 1:]
        two = args[:k] + [y.strip()] + args[k + 1:]
        return (code[:a] + "if (%s)\n        %s(%s);\n    else\n        %s(%s);" % (
            cond, name, ", ".join(one), name, ", ".join(two)) + code[b:])
    if not back:
        return None
    s, e, o, c, mm, k = rng.choice(back)
    rest0 = c + 1
    stmt1 = code[rest0 + mm.start(2):rest0 + mm.end(2)]
    stmt2 = code[rest0 + mm.start(5):rest0 + mm.end(5)]
    name, a1 = _ca_call(stmt1)
    _n, a2 = _ca_call(stmt2)
    cond = code[o + 1:c].strip()
    args = a1[:k] + ["%s ? %s : %s" % (cond if re.fullmatch(r"[\w.\->\[\]]+", cond) else "(%s)" % cond, a1[k], a2[k])] + a1[k + 1:]
    return code[:s] + "%s(%s);" % (name, ", ".join(args)) + code[e:]


@safe
def r_named_constant(code, masked, rng):
    """desired * 0.125f  ->  desired * PERM_CONST_1   with 'extern const float PERM_CONST_1;' above. The
    compiler orders independent instructions by how slow it takes the float one before them to be, and a
    constant whose value it cannot see is costed differently from a literal. x / 8.0f also becomes a
    multiply by the reciprocal. The check says which address the game reads there, and the permuter then
    names the constant DAT_<that address> (see tie_constants)."""
    fn = pick_function(code, masked, rng)
    ms = [m for m in _FLOAT_FACTOR.finditer(masked, fn.body_open, fn.body_close)]
    if not ms:
        return None
    m = rng.choice(ms)
    name, lit = fresh_name(code, "PERM_CONST_"), m.group(3)
    op, was = m.group(1), lit
    if op == "/" and rng.random() < 0.5:
        op, was = "*", "1 / " + lit
    decl = "extern const %s %s;    // was %s%s\n" % ("float" if m.group(4) else "double", name, was, _CONST_NOTE)
    new = code[:m.start()] + op + m.group(2) + name + code[m.end():]
    at = 0
    for inc in re.finditer(r"^[ \t]*#[ \t]*include\b[^\n]*\n", masked[:fn.head_start], re.M):
        at = inc.end()                          # file level: after the last #include above the function
    if masked[:at].count("{") != masked[:at].count("}"):
        at = 0
    return new[:at] + decl + new[at:]


_RET_TRUE = re.compile(r"\breturn\s*(?:true|1|\(\s*true\s*\))\s*;")
_RET_FALSE = re.compile(r"\breturn\s*(?:false|0|\(\s*false\s*\))\s*;")


def _with_parents(st: Stmt, parent=None):
    yield st, parent
    for sub in st.subs:
        yield from _with_parents(sub, st)


@safe
def r_bool_helper(code, masked, rng):
    """The tail of a bool function (an allocation or a test, `return true;` on success, `return false;`
    otherwise) moves into an inline bool helper, and the work done on success comes out after it:

        if (n > 0) { p = New(n * 48); m_First = p; if (p) { m_End = p + n; Fill(p, n, v); return true; } }
        m_First = 0; m_End = 0; return false;
    ->  inline bool PermBool1(unsigned n) { if (n > 0) { ..; if (p) { m_End = p + n; return true; } } ..; return false; }
        if (!PermBool1(n)) { return false; } Fill(m_First, n, v); return true;

    Or, one try in four, a flag tested after the join (`ok = true; goto done; .. done: if (!ok) return false;`).
    The compiler weighs each value by its uses before the helper's bool is threaded away, so the values the
    two spellings keep in ESI/EDI/EBX come out in another order: 0x00474790 went from 66 to 94 of 94
    (docs/COMPILER_NOTES.md, "Why the game and a rebuild swap two values"). A local of the helper that the
    work after it reads is replaced by the member it was stored to (`p` -> `m_First`)."""
    fn = pick_function(code, masked, rng)
    if not re.search(r"\bbool\b", masked[fn.head_start:fn.name_start]):
        return None
    root = body_of(masked, fn)
    st = root.subs
    if not st or not _RET_FALSE.fullmatch(masked[st[-1].s:st[-1].e].strip()):
        return None
    body_text = masked[fn.body_open:fn.body_close]
    trues = list(_RET_TRUE.finditer(masked, fn.body_open, fn.body_close))
    if len(trues) != 1:
        return None
    if any(not (_RET_TRUE.fullmatch(x) or _RET_FALSE.fullmatch(x)) for x in re.findall(r"\breturn\b[^;]*;", body_text)):
        return None
    if re.search(r"\b(goto|__asm|va_start|alloca|_alloca|__try|try|switch|break|continue)\b", body_text):
        return None
    tpos = trues[0].start()
    ret_true = parent = None
    for s, p in _with_parents(root):
        if s.kind == "simple" and s.s <= tpos < s.e:
            ret_true, parent = s, p
    if ret_true is None or parent is None or parent.kind != "block":
        return None
    r = next(k for k, x in enumerate(parent.subs) if x is ret_true)

    def plain(x):
        return x.kind == "simple" and not parse_decl(masked, x.s, x.e) and not re.search(r"\breturn\b", masked[x.s:x.e])
    most = 0
    while most < r and plain(parent.subs[r - most - 1]):
        most += 1
    if most == 0:
        return None
    k = rng.randint(1, most) if rng.random() < 0.3 else 1
    moved = parent.subs[r - k:r]
    top = next(i for i, x in enumerate(st) if x.s <= tpos < x.e)
    starts = list(range(0, top + 1))
    i = _weighted(rng, starts, [4.0 if j == top else 1.0 for j in starts])
    s0, e0 = st[i].s, st[-1].e
    m0, m1 = moved[0].s, moved[-1].e
    decls = function_decls(code, masked, fn, root)
    before = {}
    for d in decls:
        if d.pos < s0:
            before[d.name] = d
    inside = {d.name for d in decls if s0 <= d.pos < e0}
    subst = {}                                  # the helper's locals the moved work reads -> where they were stored
    for name in free_idents(masked, m0, m1):
        if name not in inside:
            continue
        found = None
        for mm in re.finditer(r"(?:^|[;{}])\s*((?:this\s*->\s*)?[A-Za-z_]\w*(?:\s*(?:\.|->)\s*[A-Za-z_]\w*)*)\s*=(?!=)"
                              r"\s*(?:\([^()]*\)\s*)?%s\s*;" % re.escape(name), masked[s0:m0]):
            found = mm
        if not found:
            return None
        target = re.sub(r"\s+", "", found.group(1))
        base = re.match(r"(?:this->)?([A-Za-z_]\w*)", target).group(1)
        if base in inside or base in before:
            return None
        subst[name] = target
    work = []
    for x in moved:
        text = code[x.s:x.e]
        for a, b in subst.items():
            text = re.sub(FREE_IDENT + re.escape(a) + r"\b", b, text)
        work.append(text.strip())
    _ls, ind = line_start(code, s0)
    ind = ind or "    "
    rest = code[s0:m0] + code[ret_true.s:e0]       # the tail without the moved work
    mrest = mask_strings(rest)
    after = "".join(f"{ind}{w}\n" for w in work) + f"{ind}return true;"
    if rng.random() < 0.25:
        flag, label = fresh_name(code, "permOk"), fresh_name(code, "PermDone")
        out, last = [], 0
        for mm in re.finditer(r"\breturn\b[^;]*;", mrest):
            out.append(rest[last:mm.start()])
            out.append("{ %s = true; goto %s; }" % (flag, label) if _RET_TRUE.fullmatch(mm.group(0)) else "goto %s;" % label)
            last = mm.end()
        out.append(rest[last:])
        repl = (f"bool {flag} = false;\n{ind}" + "".join(out) + f"\n{label}:\n{ind}if (!{flag}) {{\n{ind}    return false;\n"
                f"{ind}}}\n" + after)
        return code[:s0] + repl + code[e0:]
    pos, hind, member = helper_site(code, masked, fn)
    is_static = bool(re.search(r"\bstatic\b", masked[fn.head_start:fn.name_start]))
    inputs = [before[n] for n in free_idents(mrest, 0, len(mrest)) if n in before]
    params = ", ".join(_param(d, is_modified(mrest, 0, len(mrest), d.name)) for d in inputs)
    name = fresh_name(code, "PermBool")
    const = " const" if member and fn.is_const and not is_static else ""
    lead = ("static " if member and is_static else "") + ("inline" if member and rng.random() < 0.6 else "__forceinline")
    helper = (f"{hind}{lead} bool {name}({params}){const}\n{hind}{{\n{hind}    " + _dedent(rest, hind + "    ")
              + f"\n{hind}}}\n")
    call = "%s(%s)" % (name, ", ".join(d.name for d in inputs))
    new = code[:s0] + f"if (!{call}) {{\n{ind}    return false;\n{ind}}}\n" + after + code[e0:]
    return new[:pos] + helper + new[pos:]


# ---------------------------------------------------------------- moves for the diff doctor (15 December 2026)
# Each writes one documented fix of docs/COMPILER_NOTES.md. portal/scripts/doctor.py reads the byte diff,
# names the shape, and the permuter (--doctor) tries these first. They are in DOCTOR_REWRITES, not in the
# plain random pool.

_FN_LEAD = re.compile(r"\b(?:virtual|inline|__forceinline|__inline|static|extern|explicit|friend|__cdecl|__stdcall|"
                      r"__fastcall|__thiscall)\b|__declspec\s*\([^()]*\)")


def return_type(masked: str, fn: Func) -> str:
    t = _FN_LEAD.sub(" ", masked[fn.head_start:fn.name_start])
    return re.sub(r"\s+", " ", t).strip()


def _has_return(masked: str, st: Stmt) -> bool:
    return bool(re.search(r"\breturn\b", masked[st.s:st.e]))


def _is_return(masked: str, st: Stmt) -> bool:
    return st.kind == "simple" and st.word == "return"


def _always_returns(masked: str, st: Stmt) -> bool:
    if _is_return(masked, st):
        return True
    if st.kind == "block":
        return bool(st.subs) and any(_always_returns(masked, x) for x in st.subs)
    if st.kind == "ctl" and st.word == "if" and len(st.subs) == 2:
        return _always_returns(masked, st.subs[0]) and _always_returns(masked, st.subs[1])
    return False


def _body_list(st: Stmt) -> list:
    return st.subs if st.kind == "block" else [st]


def _ret_expr(code: str, masked: str, st: Stmt) -> str:
    m = re.match(r"return\b\s*(.*?)\s*;$", masked[st.s:st.e], re.S)
    if not m or not m.group(1).strip():
        raise ValueError("a bare return")
    return code[st.s + m.start(1):st.s + m.end(1)].strip()


def _to_result(code: str, masked: str, stmts: list, res: str) -> str:
    """The statements, in tail position (what follows them is the function's one 'return res;'), with every
    'return x;' written as 'res = x;' and the code after an early return moved into an else."""
    out = []
    for k, st in enumerate(stmts):
        last = k == len(stmts) - 1
        if not _has_return(masked, st):
            out.append(code[st.s:st.e])
            continue
        if _is_return(masked, st):
            e = _ret_expr(code, masked, st)
            out.append("" if e == res else f"{res} = {e};")
            break
        if st.kind == "block":
            out.append("{ " + _to_result(code, masked, st.subs, res) + " }")
            if not last and not _always_returns(masked, st):
                raise ValueError("a block that returns on some paths only")
            if not last:
                break
            continue
        if st.kind == "ctl" and st.word == "if":
            head = code[st.s:st.subs[0].s].rstrip()
            then_, else_ = st.subs[0], (st.subs[1] if len(st.subs) > 1 else None)
            rest = stmts[k + 1:]
            arm = lambda lst: "{ " + _to_result(code, masked, lst, res) + " }"
            if last:
                out.append(head + " " + arm(_body_list(then_)) + (" else " + arm(_body_list(else_)) if else_ else ""))
                continue
            tr = _always_returns(masked, then_)
            er = else_ is not None and _always_returns(masked, else_)
            if else_ is None and tr:
                out.append(head + " " + arm(_body_list(then_)) + " else " + arm(rest))
            elif else_ is not None and tr:
                out.append(head + " " + arm(_body_list(then_)) + " else " + arm(_body_list(else_) + rest))
            elif else_ is not None and er:
                out.append(head + " " + arm(_body_list(then_) + rest) + " else " + arm(_body_list(else_)))
            else:
                raise ValueError("a return the rest of the function does not follow")
            break
        raise ValueError("a return inside a loop or switch")
    return "\n".join(x for x in out if x)


@safe
def r_result_local(code, masked, rng):
    """Early returns  ->  one result local, every arm assigns it, one 'return result;' at the end.

        bool result = true; if (a) return m_x; if (b) { if (t) return t->f(); } ... return result;
    ->  bool result = true; if (a) { result = m_x; } else { if (b) { if (t) { result = t->f(); } } ... } return result;

    The local stays in BL (`mov bl,1` .. `mov al,bl`) only on the paths where its value comes from more than
    one place; an early return folds it to a constant (docs/COMPILER_NOTES.md, "Which exits return `mov al,bl`
    and which return a constant": 0x0056C900 96 to 106 of 106, 0x00534A50 92 to 113 of 113)."""
    fn = pick_function(code, masked, rng)
    rt = return_type(masked, fn)
    if not rt or rt == "void" or "&" in rt:
        return None
    root = body_of(masked, fn)
    st = root.subs
    if len(re.findall(r"\breturn\b", masked[fn.body_open:fn.body_close])) < 2 or not st or not _is_return(masked, st[-1]):
        return None
    last = _ret_expr(code, masked, st[-1])
    decls = {d.name: d for d in _top_decls(masked, st)}
    if re.fullmatch(r"[A-Za-z_]\w*", last) and last in decls and decls[last].init is not None:
        res = last
        new = _to_result(code, masked, st[:-1], res) + f"\nreturn {res};"
    else:
        res = "result" if not re.search(r"\bresult\b", masked) else fresh_name(code, "result")
        if is_literal(masked[st[-1].s:st[-1].e].replace("return", "", 1).rstrip(";"), last) and rng.random() < 0.8:
            new = f"{rt} {res} = {last};\n" + _to_result(code, masked, st[:-1], res) + f"\nreturn {res};"
        else:
            new = f"{rt} {res};\n" + _to_result(code, masked, st, res) + f"\nreturn {res};"
    return code[:fn.body_open + 1] + "\n" + new + "\n" + code[fn.body_close:]


def _paren(c: str) -> str:
    c = c.strip()
    return c if re.fullmatch(r"!?[\w.\->\[\]()]*", c) and c.count("(") == c.count(")") and not re.search(r"\s", c) \
        else f"({c})"


def _cond_of(code: str, masked: str, st: Stmt) -> str:
    p = masked.index("(", st.s)
    return code[p + 1:match_close(masked, p)].strip()


@safe
def r_result_and_chain(code, masked, rng):
    """bool r = false; if (a) { if (b) { if (c) { r = true; X } } }  ->  bool r = a && b && c; if (r) { X }

    Testing the local itself gives the false paths their own `xor al,al` exits before the `push ebx`, and the
    true path keeps the bool in BL (0x00534FD0, 16 to 118 of 118)."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    for blk in blocks_of(root):
        st = blk.subs
        for k, s in enumerate(st[:-1]):
            if s.kind != "simple":
                continue
            ds = parse_decl(masked, s.s, s.e)
            if len(ds) != 1 or ds[0].init is None or code[ds[0].init[0]:ds[0].init[1]].strip() not in ("false", "0"):
                continue
            r = ds[0].name
            nxt = st[k + 1]
            conds, cur = [], nxt
            while cur.kind == "ctl" and cur.word == "if" and len(cur.subs) == 1:
                conds.append(_cond_of(code, masked, cur))
                body = _body_list(cur.subs[0])
                if len(body) == 1 and body[0].kind == "ctl" and body[0].word == "if" and len(body[0].subs) == 1:
                    cur = body[0]
                    continue
                first = body[0] if body else None
                if not first or not re.fullmatch(r"%s\s*=\s*(?:true|1)\s*;" % re.escape(r), masked[first.s:first.e].strip()):
                    conds = []
                    break
                rest = "\n".join(code[x.s:x.e] for x in body[1:])
                chain = " && ".join(_paren(c) for c in conds)
                if len(conds) < 2:
                    return None
                repl = (code[s.s:ds[0].init[0]] + chain + code[ds[0].init[1]:s.e] + "\n"
                        + f"if ({r}) {{\n{rest}\n}}")
                return code[:s.s] + repl + code[nxt.e:]
    return None


@safe
def r_early_return(code, masked, rng):
    """T r = K; .. r = x; .. return r;  ->  each assignment in tail position becomes 'return x;'.
    The other way from r_result_local: constant exits of their own where the game has them."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    st = root.subs
    if not st or not _is_return(masked, st[-1]):
        return None
    res = _ret_expr(code, masked, st[-1])
    decls = {d.name: d for d in _top_decls(masked, st)}
    if res not in decls or decls[res].init is None:
        return None
    tails = []

    def tail(lst):
        if not lst:
            return
        x = lst[-1]
        if x.kind == "simple":
            tails.append(x)
        elif x.kind == "block":
            tail(x.subs)
        elif x.kind == "ctl" and x.word == "if":
            for sub in x.subs:
                tail(_body_list(sub))
    tail(st[:-1])
    hits = [x for x in tails if re.fullmatch(r"%s\s*=(?!=)\s*[^;]+;" % re.escape(res), masked[x.s:x.e].strip())]
    if not hits:
        return None
    new = code
    for x in sorted(hits, key=lambda x: -x.s):
        val = code[x.s:x.e].split("=", 1)[1].strip()
        new = new[:x.s] + "return " + val + new[x.e:]
    return new


_CMP_TOP = re.compile(r"==|!=|<=|>=|(?<![<-])<(?!<)|(?<!-)>(?!>)|&&|\|\|")


def _top_level(masked_expr: str, pat) -> list:
    """Matches of pat in the expression at bracket depth 0."""
    out, depth = [], 0
    k = 0
    while k < len(masked_expr):
        c = masked_expr[k]
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif depth == 0:
            m = pat.match(masked_expr, k)
            if m:
                out.append(m)
                k = m.end()
                continue
        k += 1
    return out


@safe
def r_bool_return(code, masked, rng):
    """return a < b;  <->  if (a < b) return true; return false;
    `return a < b` gives `xor eax,eax; cmp; sbb; neg` (or setcc after a call), the if gives setb/seta
    ("Values and tests")."""
    fn = pick_function(code, masked, rng)
    if return_type(masked, fn) not in ("bool", "int", "char", "unsigned char", "BOOL"):
        return None
    ms = list(re.compile(r"\bif\s*\(").finditer(masked, fn.body_open, fn.body_close))
    pairs = []
    for m in ms:
        c = match_close(masked, m.end() - 1)
        tail = masked[c + 1:fn.body_close]
        mm = re.match(r"\s*(?:\{\s*)?return\s+(true|1|false|0)\s*;\s*(?:\}\s*)?return\s+(true|1|false|0)\s*;", tail)
        if mm and (mm.group(1) in ("true", "1")) != (mm.group(2) in ("true", "1")):
            pairs.append((m.start(), c, c + 1 + mm.end(), mm.group(1) in ("true", "1")))
    rets = [m for m in re.finditer(r"\breturn\s+([^;]+);", masked[:fn.body_close], ) if m.start() > fn.body_open
            and _top_level(masked[m.start(1):m.end(1)], _CMP_TOP) and "?" not in m.group(1)]
    if pairs and (not rets or rng.random() < 0.5):
        s, c, e, pos = rng.choice(pairs)
        cond = code[masked.index("(", s) + 1:c].strip()
        return code[:s] + ("return " + cond + ";" if pos else f"return !({cond});") + code[e:]
    if not rets:
        return None
    m = rng.choice(rets)
    cond = code[m.start(1):m.end(1)].strip()
    t, f = ("true", "false") if return_type(masked, fn) == "bool" else ("1", "0")
    return code[:m.start()] + f"if ({cond}) return {t}; return {f};" + code[m.end():]


def _if_return(code, masked, st):
    """(condition, returned text, kind) for 'if (c) return x;' / 'if (c) { return x; }', else None."""
    if st.kind != "ctl" or st.word != "if" or len(st.subs) != 1:
        return None
    body = _body_list(st.subs[0])
    if len(body) != 1 or not _is_return(masked, body[0]):
        return None
    return _cond_of(code, masked, st), code[body[0].s:body[0].e]


@safe
def r_split_or_return(code, masked, rng):
    """if (a || b) return false;  ->  if (a) return false; if (b) return false;   Each check then has its own
    jump to the exit; with the chain the compiler lays the shared exit elsewhere ("How many copies of the
    exit", the `jl ok` / `jge false` order)."""
    fn = pick_function(code, masked, rng)
    cands = []
    for blk in blocks_of(body_of(masked, fn)):
        for st in blk.subs:
            ir = _if_return(code, masked, st)
            if not ir:
                continue
            p = masked.index("(", st.s)
            inner = masked[p + 1:match_close(masked, p)]
            parts = [m for m in _top_level(inner, re.compile(r"\|\|"))]
            if parts and not _top_level(inner, re.compile(r"\?")):
                cands.append((st, p, parts, ir[1]))
    if not cands:
        return None
    st, p, parts, ret = rng.choice(cands)
    base = p + 1
    cuts = [base] + [base + m.start() for m in parts] + [match_close(masked, p)]
    pieces = []
    for k in range(len(cuts) - 1):
        a = cuts[k] + (2 if k else 0)
        pieces.append(code[a:cuts[k + 1]].strip())
    return code[:st.s] + " ".join(f"if ({x}) {ret}" for x in pieces) + code[st.e:]


@safe
def r_join_or_return(code, masked, rng):
    """if (a) return false; if (b) return false;  ->  if (a || b) return false;"""
    fn = pick_function(code, masked, rng)
    cands = []
    for blk in blocks_of(body_of(masked, fn)):
        st = blk.subs
        k = 0
        while k < len(st):
            ir = _if_return(code, masked, st[k])
            j = k
            while ir and j + 1 < len(st):
                nx = _if_return(code, masked, st[j + 1])
                if not nx or re.sub(r"\s+", "", nx[1]) != re.sub(r"\s+", "", ir[1]):
                    break
                j += 1
            if ir and j > k:
                cands.append(st[k:j + 1])
            k = j + 1
    if not cands:
        return None
    run = rng.choice(cands)
    if len(run) > 2 and rng.random() < 0.5:
        a = rng.randrange(0, len(run) - 1)
        run = run[a:a + 2]
    conds = [_if_return(code, masked, x)[0] for x in run]
    ret = _if_return(code, masked, run[0])[1]
    joined = " || ".join(f"({c})" if _top_level(mask_strings(c), re.compile(r"\?|=(?!=)")) else c for c in conds)
    return code[:run[0].s] + f"if ({joined}) {ret}" + code[run[-1].e:]


_NEG = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}


def negate(cond: str) -> str:
    c = cond.strip()
    mc = mask_strings(c)
    if mc.startswith("!") and not mc.startswith("!="):
        rest = c[1:].strip()
        if rest.startswith("(") and match_close(mask_strings(rest), 0) == len(rest) - 1:
            return rest[1:-1].strip()
        if re.fullmatch(r"[\w.\->\[\]()]+", rest):
            return rest
    ops = _top_level(mc, re.compile(r"==|!=|<=|>=|(?<![<-])<(?!<)|(?<!-)>(?!>)|&&|\|\||\?"))
    if len(ops) == 1 and ops[0].group(0) in _NEG:
        m = ops[0]
        return c[:m.start()].rstrip() + " " + _NEG[m.group(0)] + " " + c[m.end():].lstrip()
    if not ops and re.fullmatch(r"[\w.\->\[\]()]+", c):
        return "!" + c
    return f"!({c})"


@safe
def r_guard_exit(code, masked, rng):
    """if (c) { X; return t; } return f;  <->  if (!c) return f; X; return t;
    The exit right after the test (`jl ok` falling into `xor al,al; ret`) against the exit laid out last."""
    fn = pick_function(code, masked, rng)
    cands = []
    for blk in blocks_of(body_of(masked, fn)):
        st = blk.subs
        for k in range(len(st) - 1):
            a, b = st[k], st[k + 1]
            if k + 2 == len(st) and a.kind == "ctl" and a.word == "if" and len(a.subs) == 1 and _is_return(masked, b) \
                    and _always_returns(masked, a.subs[0]) and _body_list(a.subs[0]) and \
                    _is_return(masked, _body_list(a.subs[0])[-1]) and len(_body_list(a.subs[0])) > 1:
                cands.append(("in", a, b))
            ir = _if_return(code, masked, a)
            if ir and _is_return(masked, st[-1]) and k + 1 < len(st) - 0 and not any(
                    re.search(r"\breturn\b", masked[x.s:x.e]) for x in st[k + 1:-1]):
                cands.append(("out", a, st[k + 1:]))
    if not cands:
        return None
    kind, a, b = rng.choice(cands)
    if kind == "in":
        body = _body_list(a.subs[0])
        cond = _cond_of(code, masked, a)
        inner = "\n".join(code[x.s:x.e] for x in body)
        return code[:a.s] + f"if ({negate(cond)}) {code[b.s:b.e]}\n" + inner + code[b.e:]
    cond, ret = _if_return(code, masked, a)
    rest = b
    inner = "\n".join(code[x.s:x.e] for x in rest)
    return code[:a.s] + f"if ({negate(cond)}) {{\n{inner}\n}}\n{ret}" + code[rest[-1].e:]


@safe
def r_explicit_else(code, masked, rng):
    """if (!o) { return 0; } rest...  <->  if (!o) { return 0; } else { rest... }
    With the explicit else one copy of a return is laid out first and later identical returns jump back to
    it (0x00580470)."""
    fn = pick_function(code, masked, rng)
    cands = []
    for blk in blocks_of(body_of(masked, fn)):
        st = blk.subs
        for k, a in enumerate(st):
            if a.kind != "ctl" or a.word != "if":
                continue
            if len(a.subs) == 1 and k + 1 < len(st) and _always_returns(masked, a.subs[0]) and \
                    not any(x.kind == "label" for x in st[k + 1:]):
                names = [d.name for d in _top_decls(masked, st[k + 1:])]
                if not any(uses(masked, blk.e - 1, blk.e, n) for n in names):
                    cands.append(("add", a, st[k + 1:]))
            if len(a.subs) == 2 and k == len(st) - 1 and _always_returns(masked, a.subs[0]) and a.subs[1].kind == "block":
                cands.append(("drop", a, None))
    if not cands:
        return None
    kind, a, rest = rng.choice(cands)
    if kind == "add":
        inner = "\n".join(code[x.s:x.e] for x in rest)
        return code[:a.e] + f" else {{\n{inner}\n}}" + code[rest[-1].e:]
    els = a.subs[1]
    k = _ws_back(masked, els.s - 1)
    k = masked.rfind("else", 0, els.s)
    return code[:k] + "\n" + code[els.s + 1:els.e - 1].strip() + code[els.e:]


# ---- store runs (shape 3)

_SIZES = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "short": 2, "unsigned short": 2,
          "signed short": 2, "int": 4, "unsigned int": 4, "unsigned": 4, "long": 4, "unsigned long": 4,
          "float": 4, "signed int": 4, "DWORD": 4, "BYTE": 1, "WORD": 2}


def _size_of(t: str):
    t = re.sub(r"\b(?:const|volatile|mutable)\b", "", t).strip()
    t = re.sub(r"\s+", " ", t)
    if t.endswith("*"):
        return 4
    return _SIZES.get(t)


_MEMBER_STORE = re.compile(r"^((?:this\s*->\s*|[A-Za-z_]\w*\s*(?:->|\.)\s*)?)(m_[A-Za-z]*([0-9A-Fa-f]{2,4}))"
                           r"(?:\s*\[\s*(\d+)\s*\])?\s*=(?!=)\s*([^;=]+?)\s*;$")


def _array_type(masked: str, name: str):
    m = re.search(r"([A-Za-z_][\w ]*?[\w*])\s+%s\s*\[" % re.escape(name), masked)
    return re.sub(r"\s+", " ", m.group(1)).strip() if m else None


def _store_runs_src(code, masked, fn):
    """Runs of statements 'pfx m_FieldXX = literal;' in one block: [(stmt, prefix, name, offset, value)]."""
    out = []
    for blk in blocks_of(body_of(masked, fn)):
        cur = []
        for st in blk.subs:
            m = _MEMBER_STORE.match(masked[st.s:st.e].strip()) if st.kind == "simple" else None
            if m and is_literal(m.group(5), code[st.s:st.e].split("=", 1)[1].rstrip(";")):
                val = code[st.s:st.e].split("=", 1)[1].rstrip().rstrip(";").strip()
                off, name = int(m.group(3), 16), m.group(2)
                if m.group(4) is not None:              # an element of a member array: m_Field20[2]
                    sz = _size_of(_array_type(masked, name) or "")
                    if sz is None:
                        cur = []
                        continue
                    off, name = off + sz * int(m.group(4)), f"{name}[{m.group(4)}]"
                cur.append((st, re.sub(r"\s+", "", m.group(1)), name, off, val))
                continue
            if len(cur) >= 2:
                out.append(cur)
            cur = []
        if len(cur) >= 2:
            out.append(cur)
    return out


def _contiguous(code, masked, items):
    """The items sorted by offset when they cover one stretch of memory with no gap: (items, total size)."""
    items = sorted(items, key=lambda x: x[3])
    end = None
    for it in items:
        base = it[2].split("[")[0]
        sz = _size_of((_array_type(masked, base) if "[" in it[2] else declared_type(code, masked, it[2])) or "")
        if sz is None or (end is not None and it[3] != end):
            return None
        end = it[3] + sz
    return items, end - items[0][3]


def _memset_decl(code):
    if re.search(r"\bmemset\b", code):
        return ""
    return 'extern "C" void* __cdecl memset(void*, int, unsigned);\n'


def _uniform_stretches(run):
    """Every stretch of two or more neighbouring stores of one value through one object."""
    out = []
    for i in range(len(run)):
        for j in range(i + 2, len(run) + 1):
            if (run[j - 1][1], run[j - 1][4]) != (run[i][1], run[i][4]):
                break
            out.append(run[i:j])
    return out


def _sub_runs(rng, run):
    """A stretch of at least two of the run: mostly a longest stretch of one value, else any."""
    groups, cur = [], [run[0]]
    for x in run[1:]:
        if (x[1], x[4]) == (cur[-1][1], cur[-1][4]):
            cur.append(x)
        else:
            groups.append(cur)
            cur = [x]
    groups.append(cur)
    groups = [g for g in groups if len(g) >= 2]
    if groups and rng.random() < 0.7:
        return rng.choice(groups)
    n = len(run)
    a = rng.randrange(0, n - 1)
    b = rng.randrange(a + 2, n + 1)
    return run[a:b]


def _file_top(code: str, masked: str, fn: Func) -> int:
    at = 0
    for inc in re.finditer(r"^[ \t]*#[ \t]*include\b[^\n]*\n", masked[:fn.head_start], re.M):
        at = inc.end()
    return at if masked[:at].count("{") == masked[:at].count("}") else 0


@safe
def r_store_memset(code, masked, rng):
    """m_Field0C = -1; m_Field0D = -1; m_Field0E = -1;  ->  memset(&m_Field0C, -1, 3);   A run of the same
    value over members that sit side by side ("memset with -1 copying the fill into its own register",
    0x0051EBB0; "A zero that does not join the zero register")."""
    fn = pick_function(code, masked, rng)
    pool = []
    for run in _store_runs_src(code, masked, fn):
        for sub in _uniform_stretches(run):
            if sub[0][4] not in ("0", "-1", "0xFF", "0xff", "-1.0f", "0.0f", "false"):
                continue
            c = _contiguous(code, masked, sub)
            if c:
                pool.append((sub, c))
    if not pool:
        return None
    sub, (items, size) = _weighted(rng, pool, [len(p[0]) ** 2 for p in pool])
    val = "0" if sub[0][4] in ("0", "0.0f", "false") else "-1"
    first = items[0]
    call = f"memset(&{first[1]}{first[2]}, {val}, {size});"
    new = code
    for x in sorted(sub, key=lambda x: -x[0].s):
        if x is sub[0]:
            new = new[:x[0].s] + call + new[x[0].e:]
        else:
            new = _remove_statement(new, x[0].s, x[0].e)
    at = _file_top(code, masked, fn)
    return new[:at] + _memset_decl(code) + new[at:]


@safe
def r_store_loop(code, masked, rng):
    """m_A = 0; m_B = 0; .. (same type, side by side)  ->  for (int i = 0; i < n; i++) (&m_A)[i] = 0;
    A loop of 11 or more stores is unrolled after the zero register is chosen and gets a short-lived zero of
    its own (0x005E2DB0); a shorter one depends on the context (0x005B09A0)."""
    fn = pick_function(code, masked, rng)
    pool = []
    for run in _store_runs_src(code, masked, fn):
        for sub in _uniform_stretches(run):
            types = {re.sub(r"\s+", " ", (_array_type(masked, x[2].split("[")[0]) if "[" in x[2]
                                           else declared_type(code, masked, x[2])) or "") for x in sub}
            c = _contiguous(code, masked, sub)
            if c and len(types) == 1:
                pool.append((sub, c, types.pop()))
    if not pool:
        return None
    sub, (items, size), t = _weighted(rng, pool, [len(p[0]) ** 2 for p in pool])
    i = fresh_name(code, "i")
    n = len(items)
    first = items[0]
    arrays = {x[2].split("[")[0] for x in items}
    if all("[" in x[2] for x in items) and len(arrays) == 1:
        lo = int(first[2].split("[")[1].rstrip("]"))
        loop = f"for (int {i} = {lo}; {i} < {lo + n}; {i}++) {first[1]}{arrays.pop()}[{i}] = {sub[0][4]};"
    else:
        loop = f"for (int {i} = 0; {i} < {n}; {i}++) (&{first[1]}{first[2]})[{i}] = {sub[0][4]};"
    new = code
    for x in sorted(sub, key=lambda x: -x[0].s):
        if x is sub[0]:
            new = new[:x[0].s] + loop + new[x[0].e:]
        else:
            new = _remove_statement(new, x[0].s, x[0].e)
    return new


def class_body(code: str, masked: str, cls: str):
    """(open, close) of 'class/struct cls { ... }' in the file, or None."""
    for m in re.finditer(r"\b(?:class|struct)\s+(?:__declspec\s*\([^()]*\)\s*)?%s\b[^;{}()]*\{"
                         % re.escape(cls.split("::")[-1]), masked):
        o = m.end() - 1
        return o, match_close(masked, o)
    return None


def member_decls(code: str, masked: str, o: int, c: int) -> list:
    """The simple data members declared directly in a class body: Decl objects with .s/.e of the statement."""
    out, depth, start = [], 0, o + 1
    k = o + 1
    while k < c:
        ch = masked[k]
        if ch == "{":
            k = match_close(masked, k) + 1
            nx = _ws(masked, k, c)
            if masked[nx:nx + 1] == ";":
                k = nx + 1
            start = k
            continue
        if ch == ";":
            s = _ws(masked, start, k)
            text = masked[s:k + 1]
            if "(" not in text and not re.match(r"\s*(?:typedef|using|friend|enum|static)\b", text):
                ds = parse_decl(masked, s, k + 1)
                if len(ds) == 1 and not ds[0].array and ds[0].init is None:
                    ds[0].s, ds[0].e = s, k + 1
                    out.append(ds[0])
            start = k + 1
        elif ch == ":" and re.search(r"\b(public|private|protected)\s*$", masked[start:k]):
            start = k + 1
        k += 1
    return out


def _wrap_members(code, masked, cls_span, decls, sname, mname, extra):
    """The members (consecutive in the class) into 'struct sname { ...; extra } mname;', and every other use
    of their names in the file read through mname."""
    o, c = cls_span
    first, last = decls[0], decls[-1]
    names = [d.name for d in decls]
    fields = " ".join(code[d.s:d.e] for d in decls)
    struct = f"struct {sname} {{ {fields} {extra} }} {mname};"
    new = code[:first.s] + struct + code[last.e:]
    shift = len(struct) - (last.e - first.s)
    keep = (first.s, first.s + len(struct))
    out, pos = [], 0
    pat = re.compile(r"(?<![\w.])(?:(this\s*->\s*)|(?<=->)|(?<=\.))?\b(%s)\b" % "|".join(map(re.escape, names)))
    mnew = mask_strings(new)
    for m in pat.finditer(mnew):
        if keep[0] <= m.start() < keep[1]:
            continue
        out.append(new[pos:m.start(2)])
        out.append(f"{mname}.{m.group(2)}")
        pos = m.end(2)
    out.append(new[pos:])
    return "".join(out)


@safe
def r_store_struct(code, masked, rng):
    """A run of 0 / -1 stores to members that sit side by side  ->  those members as one member struct with
    its own inline constructor, the stores gone from the function:

        m_Field2C = 0; m_Field30 = 0; m_Field34 = -1;
    ->  struct PermRun1 { int m_Field2C; int m_Field30; int m_Field34; PermRun1() : m_Field2C(0), ... {} } m_Run2C;

    "A run of zero, -1 or call-result stores that a hoisted constant does not cross is one member struct with
    its own inline constructor" (0x00573870, 0x0051EBB0, 0x005D0160, 0x0044D360)."""
    fn = pick_function(code, masked, rng)
    if not fn.cls:
        return None
    span = class_body(code, masked, fn.cls)
    if not span:
        return None
    mem = member_decls(code, masked, *span)
    index = {d.name: k for k, d in enumerate(mem)}
    pool = []
    zeroish = ("0", "-1", "false", "0.0f", "NULL", "0xFFFFFFFF", "0xffffffff")
    stretches = []
    for run in _store_runs_src(code, masked, fn):
        cur = []
        for x in run + [None]:
            if x is not None and x[1] in ("", "this->") and x[2] in index and x[4] in zeroish:
                cur.append(x)
            else:
                if len(cur) >= 2:
                    stretches.append(cur)
                cur = []
    for run in stretches:
        for _ in range(6):
            if len(run) < 2:
                break
            sub = _sub_runs(rng, run) if rng.random() < 0.5 else run
            ks = sorted(index[x[2]] for x in sub)
            if ks == list(range(ks[0], ks[-1] + 1)):
                pool.append(sub)
    if not pool:
        return None
    sub = rng.choice(pool)
    ks = sorted(index[x[2]] for x in sub)
    decls = mem[ks[0]:ks[-1] + 1]
    vals = {x[2]: x[4] for x in sub}
    n = 1
    while re.search(r"\bPermRun%d\b" % n, code):
        n += 1
    sname = "PermRun%d" % n
    mname = "m_Run%d" % n
    if rng.random() < 0.5:
        ctor = f"{sname}() : " + ", ".join(f"{d.name}({vals[d.name]})" for d in decls) + " {}"
    else:
        ctor = f"{sname}() {{ " + " ".join(f"{x[2]} = {x[4]};" for x in sub) + " }"
    new = code
    for x in sorted(sub, key=lambda x: -x[0].s):
        new = _remove_statement(new, x[0].s, x[0].e)
    m2 = mask_strings(new)
    span2 = class_body(new, m2, fn.cls)
    mem2 = member_decls(new, m2, *span2)
    idx2 = {d.name: k for k, d in enumerate(mem2)}
    d2 = mem2[idx2[decls[0].name]:idx2[decls[-1].name] + 1]
    return _wrap_members(new, m2, span2, d2, sname, mname, ctor)


# ---- float to int (shape 4)

_CAST = re.compile(r"\(\s*(int|long|unsigned|unsigned int|short|unsigned short|unsigned char|char|__int64)\s*\)\s*")


def _cast_exprs(code, masked, s, e):
    """(start, end, text) of each '(int)x' / '(int)(expr)' / '(int)f(..)' in masked[s:e]."""
    out = []
    for m in _CAST.finditer(masked, s, e):
        k = m.end()
        if masked[k:k + 1] == "(":
            end = match_close(masked, k) + 1
        else:
            mm = re.match(r"[A-Za-z_]\w*(?:\s*(?:->|\.)\s*[A-Za-z_]\w*|\[[^\[\]]*\])*", masked[k:])
            if not mm:
                continue
            end = k + mm.end()
            if masked[end:end + 1] == "(":
                end = match_close(masked, end) + 1
        out.append((m.start(), end, code[m.start():end], m.group(1)))
    return out


@safe
def r_cast_local(code, masked, rng):
    """A conversion the compiler has to keep for a second use  ->  one named local:
        p->n += (int)x; q->m -= (int)x;            ->  int conv1 = (int)x; p->n += conv1; q->m -= conv1;
        m_H[4] = (int)(r + 0.5f); total += m_H[4];  ->  int conv1 = (int)(r + 0.5f); m_H[4] = conv1; total += conv1;
    Under /G7 a converted value with a second use the source does not name calls _ftol2; a named local
    converts inline with fistp ("Float to int: inline fistp or a call to _ftol2", 0x005C3050)."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    casts = _cast_exprs(code, masked, fn.body_open, fn.body_close)
    pool = []
    groups = {}
    for c in casts:
        groups.setdefault(re.sub(r"\s+", "", c[2]), []).append(c)
    for g in groups.values():
        if len(g) >= 2:
            pool.append(("twice", g, None))
    for blk in blocks_of(root):
        for k, st in enumerate(blk.subs):
            if st.kind != "simple":
                continue
            mm = re.match(r"\s*([A-Za-z_][\w.\->\[\]]*?)\s*=(?!=)\s*", masked[st.s:st.e])
            cs = [c for c in casts if st.s <= c[0] < st.e]
            if not mm or len(cs) != 1 or parse_decl(masked, st.s, st.e):
                continue
            lhs = re.sub(r"\s+", "", mm.group(1))
            reads = []
            for later in blk.subs[k + 1:]:
                seg = masked[later.s:later.e]
                for m2 in re.finditer(re.escape(mm.group(1).strip()) + r"(?![\w\[])", seg):
                    if not ASSIGN_AFTER.match(seg, m2.end()):
                        reads.append((later.s + m2.start(), later.s + m2.end()))
                if re.match(r"\s*" + re.escape(mm.group(1).strip()) + r"\s*=(?!=)", seg):
                    break
            if reads:
                pool.append(("store", cs, (st, reads, lhs)))
    if not pool:
        return None
    kind, g, extra = rng.choice(pool)
    first = min(g, key=lambda c: c[0])
    stmt = None
    for b in blocks_of(root):
        for x in b.subs:
            if x.s <= first[0] < x.e and (stmt is None or x.s >= stmt.s):
                stmt = x
    if stmt is None:
        return None
    t = {"long": "int", "unsigned int": "unsigned"}.get(g[0][3], g[0][3])
    name = fresh_name(code, "conv")
    spans = [(c[0], c[1]) for c in g] + (extra[1] if extra else [])
    new = code
    for s, e in sorted(spans, reverse=True):
        new = new[:s] + name + new[e:]
    ls, ind = line_start(new, stmt.s)
    return new[:ls] + f"{ind}{t} {name} = {first[2]};\n" + new[ls:]


@safe
def r_cast_twice(code, masked, rng):
    """int d = (int)x; a += d; b -= d;  ->  a += (int)x; b -= (int)x;   The other way from r_cast_local:
    the game calls _ftol2 where this build converts inline."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    pool = []
    for blk in blocks_of(root):
        for st in blk.subs:
            if st.kind != "simple":
                continue
            ds = parse_decl(masked, st.s, st.e)
            if len(ds) != 1 or ds[0].init is None:
                continue
            init = code[ds[0].init[0]:ds[0].init[1]].strip()
            if not _CAST.match(mask_strings(init)):
                continue
            us = uses(masked, st.e, blk.e, ds[0].name)
            if us and not is_modified(masked, st.e, blk.e, ds[0].name):
                pool.append((st, ds[0], init, us))
    if not pool:
        return None
    st, d, init, us = rng.choice(pool)
    new = code
    for p in sorted(us, reverse=True):
        new = new[:p] + f"({init})" + new[p + len(d.name):]
    return _remove_statement(new, st.s, st.e)


# ---- globals (shape 5)

def _globals_in(code, masked, fn):
    out = {}
    for name in set(re.findall(r"(?<![\w.>])((?:DAT_[0-9A-Fa-f]{8})|g_\w+|s_\w+)\b", masked[fn.body_open:fn.body_close])):
        t = declared_type(code, masked, name)
        if t and (is_scalar(t)):
            out[name] = t
    return out


@safe
def r_global_local(code, masked, rng):
    """A global read twice or more  ->  taken into a local at its first read:  Manager* m = g_manager;
    The game keeps it in a register (`mov edi,[global]` before the call that needs it) where a rebuild
    reads it again ("Calls and returns")."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    gs = _globals_in(code, masked, fn)
    pool = []
    for name, t in gs.items():
        us = uses(masked, fn.body_open, fn.body_close, name)
        if len(us) >= (2 if rng.random() < 0.8 else 1) and not is_modified(masked, fn.body_open, fn.body_close, name):
            pool.append((name, t, us))
    if not pool:
        return None
    name, t, us = rng.choice(pool)
    stmt = next(x for x in root.subs if x.s <= us[0] < x.e)
    local = fresh_name(code, "g")
    new = code
    for p in sorted([u for u in us if u >= stmt.s], reverse=True):
        new = new[:p] + local + new[p + len(name):]
    ls, ind = line_start(new, stmt.s)
    t = re.sub(r"\b(?:volatile)\b\s*", "", t)
    return new[:ls] + f"{ind}{t} {local} = {name};\n" + new[ls:]


# ---- loads and stores (shape 6)

_MEMBER_EXPR = re.compile(r"(?<![\w.>])((?:[A-Za-z_]\w*\s*->\s*|this\s*->\s*)?m_\w+)\b(?!\s*\()")


@safe
def r_member_ref(code, masked, rng):
    """A member read after a store to the same object  ->  read through a reference:
    f->m_Field14 = (f->m_Field14 & 0xFFFFFF) | (a << 24);  ->  T& r1 = f->m_Field14; r1 = (r1 & 0xFFFFFF) | (a << 24);
    A load through a member's address waits for the stores before it; a plain member load rises above them
    ("What cl 13.10 thinks may alias": 0x00438320, 0x004386C0)."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    pool = []
    for blk in blocks_of(root):
        stored_before = False
        for st in blk.subs:
            if st.kind == "simple":
                txt = masked[st.s:st.e]
                if stored_before:
                    for m in _MEMBER_EXPR.finditer(masked, st.s, st.e):
                        name = re.split(r"->", m.group(1))[-1].strip()
                        t = declared_type(code, masked, name)
                        if t and "&" not in t:
                            pool.append((st, m.group(1), t))
                if re.search(r"(?:->|\bm_\w+)\s*[^=!<>]?=(?!=)", txt):
                    stored_before = True
    if not pool:
        return None
    st, expr, t = rng.choice(pool)
    key = re.sub(r"\s+", "", expr)
    name = fresh_name(code, "ref")
    seg = code[st.s:st.e]
    mseg = masked[st.s:st.e]
    out, pos = [], 0
    for m in _MEMBER_EXPR.finditer(mseg):
        if re.sub(r"\s+", "", m.group(1)) == key:
            out.append(seg[pos:m.start(1)] + name)
            pos = m.end(1)
    out.append(seg[pos:])
    ls, ind = line_start(code, st.s)
    return code[:ls] + f"{ind}{t}& {name} = {code[st.s:st.e][0:0]}{expr};\n" + code[ls:st.s] + "".join(out) + code[st.e:]


@safe
def r_ref_helper(code, masked, rng):
    """X = f(X, ..);  on a member  ->  an inline helper taking it by reference:  SetTopByte(f->m_Field14, a);
    with  __forceinline void PermRef1(unsigned& x, unsigned a) { x = (x & 0xFFFFFF) | (a << 24); }"""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    decls = {d.name: d for d in function_decls(code, masked, fn, root)}
    pool = []
    for blk in blocks_of(root):
        for st in blk.subs:
            if st.kind != "simple":
                continue
            m = re.match(r"\s*((?:[A-Za-z_]\w*\s*->\s*|this\s*->\s*)?m_\w+)\s*(=|[-+*|&^]=|<<=|>>=)(?!=)\s*(.*);\s*$",
                         masked[st.s:st.e], re.S)
            if not m:
                continue
            name = re.split(r"->", m.group(1))[-1].strip()
            t = declared_type(code, masked, name)
            if not t:
                continue
            rhs_s = st.s + m.start(3)
            rhs_e = st.s + m.end(3)
            target = re.sub(r"\s+", "", m.group(1))
            if m.group(2) == "=" and target not in re.sub(r"\s+", "", masked[rhs_s:rhs_e]):
                continue
            pool.append((st, m, t, rhs_s, rhs_e, target))
    if not pool:
        return None
    st, m, t, rs, re_, target = rng.choice(pool)
    rhs = code[rs:re_]
    mrhs = masked[rs:re_]
    # the target inside the right side becomes x; other members of the object stay reached through the object
    out, pos = [], 0
    for mm in _MEMBER_EXPR.finditer(mrhs):
        if re.sub(r"\s+", "", mm.group(1)) == target:
            out.append(rhs[pos:mm.start(1)] + "x")
            pos = mm.end(1)
    out.append(rhs[pos:])
    body = "".join(out)
    params = []
    for n in free_idents(mask_strings(body), 0, len(body)):
        if n in decls and n != "x":
            params.append(decls[n])
        elif n not in ("x",) and re.fullmatch(r"m_\w+|this", n):
            return None
    name = fresh_name(code, "PermRef")
    plist = ", ".join([f"{t}& x"] + [_param(d, False) for d in params])
    helper = f"__forceinline void {name}({plist}) {{ x {m.group(2)} {body}; }}\n"
    call = f"{name}({code[st.s + m.start(1):st.s + m.end(1)]}" + "".join(", " + d.name for d in params) + ");"
    new = code[:st.s] + call + code[st.e:]
    pos, _ind = line_start(new, fn.head_start)
    return new[:pos] + helper + new[pos:]


# ---- vector-like members (shape 7)

@safe
def r_vector_member(code, masked, rng):
    """Two or three pointer members side by side (first, last[, end]) used as a vector  ->  one member struct
    with inline size() and operator[]. Each inline member call on the member sub-object reads the pointers
    afresh, as the game does inside its search loops ("Members read again inside a loop": 0x005C4BB0,
    0x005C5DF0; the compiler's own vector is {allocator, first, last, end})."""
    fn = pick_function(code, masked, rng)
    if not fn.cls:
        return None
    span = class_body(code, masked, fn.cls)
    if not span:
        return None
    mem = member_decls(code, masked, *span)
    pool = []
    for k in range(len(mem) - 1):
        a, b = mem[k], mem[k + 1]
        if not (a.type.endswith("*") and a.type == b.type):
            continue
        n = 3 if k + 2 < len(mem) and mem[k + 2].type == a.type else 2
        body = masked[fn.body_open:fn.body_close]
        if re.search(r"\b%s\b" % a.name, body) and re.search(r"\b%s\b" % b.name, body):
            pool.append(mem[k:k + n])
    if not pool:
        return None
    ds = rng.choice(pool)
    first, last = ds[0].name, ds[1].name
    elem = ds[0].type[:-1].strip()
    n = 1
    while re.search(r"\bPermVec%d\b" % n, code):
        n += 1
    sname, mname = "PermVec%d" % n, "m_Vec%d" % n
    extra = (f"int size() const {{ return {last} - {first}; }} "
             f"{elem}& operator[](int i) const {{ return {first}[i]; }}")
    # uses in the function first: (last - first) -> size(), first[i] -> [i]
    body = code[fn.body_open:fn.body_close + 1]
    pre = r"((?:[A-Za-z_]\w*\s*->\s*|this\s*->\s*)?)"
    body = re.sub(r"\(\s*" + pre + re.escape(last) + r"\s*-\s*\1" + re.escape(first) + r"\s*\)",
                  lambda m: f"{m.group(1)}PERMVEC.size()", body)
    body = re.sub(pre + re.escape(last) + r"\s*-\s*\1" + re.escape(first) + r"\b(?!\s*\[)",
                  lambda m: f"{m.group(1)}PERMVEC.size()", body)
    body = re.sub(pre + re.escape(first) + r"\s*\[", lambda m: f"{m.group(1)}PERMVEC[", body)
    if "PERMVEC" not in body:
        return None
    new = code[:fn.body_open] + body + code[fn.body_close + 1:]
    m2 = mask_strings(new)
    span2 = class_body(new, m2, fn.cls)
    mem2 = member_decls(new, m2, *span2)
    i2 = {d.name: k for k, d in enumerate(mem2)}
    d2 = mem2[i2[ds[0].name]:i2[ds[-1].name] + 1]
    return _wrap_members(new, m2, span2, d2, sname, mname, extra).replace("PERMVEC", mname)


# ---- use weights (shape 8)

@safe
def r_getter(code, masked, rng):
    """A member read  ->  read through an inline getter of its class:  push m_Field0C  ->  push GetField0C().
    An inline getter moves the count of short-lived registers and the use weights ("a member argument read
    through an inline getter", 0x006459A0, 0x005DCD30; 0x00534A50's GetFieldB8)."""
    fn = pick_function(code, masked, rng)
    owners = {}
    for cls_m in re.finditer(r"\b(?:class|struct)\s+([A-Za-z_]\w*)\b[^;{}()]*\{", masked):
        o = cls_m.end() - 1
        c = match_close(masked, o)
        for d in member_decls(code, masked, o, c):
            if is_scalar(d.type) and "&" not in d.type:
                owners.setdefault(d.name, (cls_m.group(1), o, d.type))
    pool = []
    for m in re.compile(r"(?:(->|\.)\s*|(?<![\w.>]))(m_\w+)\b(?!\s*(?:\(|=(?!=)|[-+*/|&^]=|\+\+|--|\.|->))").finditer(
            masked, fn.body_open, fn.body_close):
        if m.group(2) not in owners or re.search(r"(?:\+\+|--|&)\s*$", masked[max(0, m.start() - 3):m.start()]):
            continue
        pool.append(m)
    if not pool:
        return None
    m = rng.choice(pool)
    name = m.group(2)
    cls, o, t = owners[name]
    getter = "PermGet" + re.sub(r"^m_", "", name)
    new = code[:m.start(2)] + getter + "()" + code[m.end(2):]
    if re.search(r"\b%s\s*\(" % getter, code):
        return new
    return new[:o + 1] + f" {t} {getter}() const {{ return {name}; }}\n" + new[o + 1:]


# ---- constant folding (shape 9)

_FCONST = r"(?:\d+\.\d*(?:[eE][-+]?\d+)?[fF]?|\.\d+[fF]?|DAT_[0-9A-Fa-f]{8}|[A-Z_][A-Z0-9_]*)"


@safe
def r_split_fold(code, masked, rng):
    """x * k1 * k2  ->  float t = x * k1;  ...  t * k2   In one expression cl folds the two constants into
    one; split over two statements it keeps both fmul (0x0058AE70)."""
    fn = pick_function(code, masked, rng)
    root = body_of(masked, fn)
    pat = re.compile(r"(?<![\w.>\])])(%s)\s*([*/])\s*(%s)\s*([*/])\s*(%s)(?![\w(])" % (OPERAND, _FCONST, _FCONST))
    ms = [m for m in pat.finditer(masked, fn.body_open, fn.body_close)]
    if not ms:
        return None
    m = rng.choice(ms)
    stmt = None
    for b in blocks_of(root):
        for x in b.subs:
            if x.s <= m.start() < x.e and x.kind == "simple" and (stmt is None or x.s >= stmt.s):
                stmt = x
    if stmt is None:
        return None
    name = fresh_name(code, "f")
    a = code[m.start(1):m.end(5)]
    left = code[m.start(1):m.end(3)]
    new = code[:m.start()] + f"{name} {m.group(4)} {code[m.start(5):m.end(5)]}" + code[m.end():]
    ls, ind = line_start(new, stmt.s)
    return new[:ls] + f"{ind}float {name} = {left};\n" + new[ls:]


# ---- arms (shape 10)

@safe
def r_arms_store(code, masked, rng):
    """T v = a; if (c) v = b; X = v; Y = v;  ->  if (c) { X = b; Y = b; } else { X = a; Y = a; }
    Two arms that store the same targets are merged into one set of stores from al (`xor al,al; cmp bl,al;
    je; mov al,1`); one local stored once gives `test bl,bl` (0x00461DC0)."""
    fn = pick_function(code, masked, rng)
    for blk in blocks_of(body_of(masked, fn)):
        st = blk.subs
        for k in range(len(st) - 2):
            a = st[k]
            if a.kind != "simple":
                continue
            ds = parse_decl(masked, a.s, a.e)
            if len(ds) != 1 or ds[0].init is None:
                continue
            v = ds[0].name
            init = code[ds[0].init[0]:ds[0].init[1]].strip()
            b = st[k + 1]
            if b.kind != "ctl" or b.word != "if" or len(b.subs) != 1:
                continue
            body = _body_list(b.subs[0])
            mm = re.fullmatch(r"%s\s*=\s*([^;]+);" % re.escape(v), masked[body[0].s:body[0].e].strip()) if len(body) == 1 else None
            if not mm:
                continue
            other = code[body[0].s:body[0].e].split("=", 1)[1].strip().rstrip(";").strip()
            j = k + 2
            stores = []
            while j < len(st) and st[j].kind == "simple" and re.fullmatch(r"[^=;]+=\s*%s\s*;" % re.escape(v),
                                                                       masked[st[j].s:st[j].e].strip()):
                stores.append(st[j])
                j += 1
            if not stores or uses(masked, stores[-1].e, blk.e, v):
                continue
            lhs = [code[x.s:x.e].split("=", 1)[0].strip() for x in stores]
            cond = _cond_of(code, masked, b)
            arm1 = " ".join(f"{x} = {other};" for x in lhs)
            arm2 = " ".join(f"{x} = {init};" for x in lhs)
            return code[:a.s] + f"if ({cond}) {{ {arm1} }} else {{ {arm2} }}" + code[stores[-1].e:]
    return None


@safe
def r_ternary_value(code, masked, rng):
    """X = c ? a : b;  <->  if (c) X = a; else X = b;"""
    fn = pick_function(code, masked, rng)
    pool = []
    for blk in blocks_of(body_of(masked, fn)):
        for st in blk.subs:
            if st.kind == "simple":
                m = re.fullmatch(r"([^=;?]+?)\s*=(?!=)\s*([^?;]+?)\s*\?\s*([^:;]+?)\s*:\s*([^;]+?)\s*;", masked[st.s:st.e].strip())
                if m and not parse_decl(masked, st.s, st.e):
                    pool.append(("t", st, m))
            elif st.kind == "ctl" and st.word == "if" and len(st.subs) == 2:
                a, b = _body_list(st.subs[0]), _body_list(st.subs[1])
                if len(a) == 1 and len(b) == 1 and a[0].kind == b[0].kind == "simple":
                    la = masked[a[0].s:a[0].e].split("=", 1)
                    lb = masked[b[0].s:b[0].e].split("=", 1)
                    if len(la) == 2 and len(lb) == 2 and la[0].strip() == lb[0].strip() and la[1][:1] != "=":
                        pool.append(("i", st, (a[0], b[0])))
    if not pool:
        return None
    kind, st, m = rng.choice(pool)
    if kind == "t":
        off = st.s + (len(masked[st.s:st.e]) - len(masked[st.s:st.e].lstrip()))
        g = [code[off + m.start(k):off + m.end(k)].strip() for k in (1, 2, 3, 4)]
        return code[:st.s] + f"if ({g[1]}) {g[0]} = {g[2]}; else {g[0]} = {g[3]};" + code[st.e:]
    a, b = m
    lhs = code[a.s:a.e].split("=", 1)[0].strip()
    va = code[a.s:a.e].split("=", 1)[1].strip().rstrip(";")
    vb = code[b.s:b.e].split("=", 1)[1].strip().rstrip(";")
    return code[:st.s] + f"{lhs} = ({_cond_of(code, masked, st)}) ? {va} : {vb};" + code[st.e:]


# ---- steering moves (15 December 2026): code-neutral spellings that move the order the compiler picks

def _strip_access(text: str) -> str:
    return re.sub(r"^\s*(?:(?:public|private|protected)\s*:\s*)+", "", text)


def _base_names(masked: str, cls: str) -> list:
    """The base classes a class names in its header ('class D : public A, B {' -> ['A', 'B'])."""
    m = re.search(r"\b(?:class|struct)\s+(?:__declspec\s*\([^()]*\)\s*)?%s\b([^;{}()]*)\{"
                  % re.escape(cls.split("::")[-1]), masked)
    if not m or ":" not in m.group(1).replace("::", ""):
        return []
    head = re.sub(r"<[^<>]*>", "", m.group(1))
    head = head[re.search(r"(?<!:):(?!:)", head).end():]
    out = []
    for part in head.split(","):
        words = [w for w in re.findall(r"[A-Za-z_][\w:]*", part) if w not in ("public", "private", "protected", "virtual")]
        if words:
            out.append(words[-1])
    return out


class Members:
    """What a class declares (and inherits from the bases the file defines): data members with their types,
    member functions, static ones, and the names of nested types."""
    def __init__(self):
        self.data, self.methods, self.statics, self.types = {}, set(), set(), set()

    @property
    def names(self) -> set:
        return set(self.data) | self.methods


def class_members(code: str, masked: str, cls: str, _depth: int = 0) -> Members:
    out = Members()
    span = class_body(code, masked, cls)
    if not span:
        return out
    o, c = span
    short = cls.split("::")[-1]

    def statement(s: int, e: int, body: bool):
        text = _strip_access(masked[s:e])
        lead = len(masked[s:e]) - len(text)
        if not text.strip() or re.match(r"\s*(?:typedef|using|friend|template|enum)\b", text):
            m = re.search(r"\btypedef\b.*?\b([A-Za-z_]\w*)\s*;?\s*$", text, re.S)
            if m:
                out.types.add(m.group(1))
            return
        static = re.match(r"\s*(?:inline\s+|virtual\s+)*static\b", text) is not None
        fp = re.search(r"\(\s*(?:__\w+\s+)?\*\s*([A-Za-z_]\w*)\s*\)\s*\(", text)
        if fp and not body:
            if static:
                out.statics.add(fp.group(1))
            else:
                out.data.setdefault(fp.group(1), None)
            return
        if "(" in text:
            m = re.search(r"(~\s*)?\b([A-Za-z_]\w*)\s*\(", text)
            if m and not m.group(1) and m.group(2) not in ("operator", short):
                (out.statics if static else out.methods).add(m.group(2))
            return
        if body:
            return
        if static:
            for w in re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:=[^,]*)?(?=,|$)", text.strip()):
                out.statics.add(w)
            return
        ds = parse_decl(masked, s + lead, e + 1) if masked[e:e + 1] == ";" else []
        if ds:
            for d in ds:
                out.data[d.name] = None if "&" in d.type else (d.type, d.array)
            return
        for piece in text.split(","):                  # bit-fields and what parse_decl cannot read: name only
            words = re.findall(r"[A-Za-z_]\w*", re.split(r"[\[:=]", piece.replace("::", "\0"))[0].replace("\0", "::"))
            if words:
                out.data.setdefault(words[-1], None)

    k, start = o + 1, o + 1
    while k < c:
        ch = masked[k]
        if ch == "{":
            close = match_close(masked, k)
            head = _strip_access(masked[start:k])
            if "(" in head:                             # an inline member function
                statement(start, k, True)
                k = close + 1
                nx = _ws(masked, k, c)
                if masked[nx:nx + 1] == ";":
                    k = nx + 1
                start = k
                continue
            end = masked.find(";", close)
            m = re.search(r"\b(?:struct|class|union|enum)\s+([A-Za-z_]\w*)", head)
            if m:
                out.types.add(m.group(1))
            after = re.findall(r"[A-Za-z_]\w*", masked[close + 1:end])
            for w in after:                             # struct { .. } m_Pos;
                out.data.setdefault(w, None)
            if not after and re.match(r"\s*(?:struct|union)\s*$", head):    # an anonymous union: its members
                inner = re.findall(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)?;", masked[k + 1:close])
                for w in inner:
                    out.data.setdefault(w, None)
            k = end + 1
            start = k
            continue
        if ch == ";":
            statement(start, k, False)
            start = k + 1
        elif ch == ":" and masked[k + 1:k + 2] != ":" and masked[k - 1:k] != ":" and \
                re.search(r"\b(public|private|protected)\s*$", masked[start:k]):
            start = k + 1
        k += 1
    if _depth < 6:
        for base in _base_names(masked, cls):
            b = class_members(code, masked, base, _depth + 1)
            for n, t in b.data.items():
                out.data.setdefault(n, t)
            out.methods |= b.methods - set(out.data)
            out.statics |= b.statics
            out.types |= b.types
    out.methods -= out.types
    for n in list(out.data):
        if n in out.types:
            del out.data[n]
    return out


_SELF_DECL = re.compile(r"\s*(?:const\s+)?[A-Za-z_][\w:]*\s*\*\s*(?:const\s+)?([A-Za-z_]\w*)\s*=\s*this\s*;")


def _member_fn(code: str, masked: str, fn: Func):
    """A member function defined outside its class, with what its class declares; None for anything else
    (a free function, a static member, one defined inside the class)."""
    if fn is None or not fn.cls:
        return None
    mem = class_members(code, masked, fn.cls)
    if fn.short in mem.statics:
        return None
    return mem


def selfify(code: str, masked: str, fn: Func):
    """The member function with 'T* self = this;' first and every member reached through self->, or with
    such a self taken out again (its uses back to plain members). None when it has no member to reach."""
    mem = _member_fn(code, masked, fn)
    if mem is None:
        return None
    root = body_of(masked, fn)
    for st in root.subs:                                # already there: take it out
        m = _SELF_DECL.fullmatch(masked[st.s:st.e])
        if st.kind == "simple" and m:
            name = m.group(1)
            local = {d.name for d in function_decls(code, masked, fn, root)} - {name}
            new_body, pos = [], fn.body_open
            use = re.compile(r"(?<![\w.>])%s\b(\s*->\s*([A-Za-z_]\w*))?" % re.escape(name))
            for u in use.finditer(masked, st.e, fn.body_close):
                new_body.append(code[pos:u.start()])
                if u.group(1) and u.group(2) not in local:
                    new_body.append(u.group(2))
                elif u.group(1):
                    new_body.append("this->" + u.group(2))
                else:
                    new_body.append("this")
                pos = u.end()
            new_body.append(code[pos:fn.body_close])
            text = "".join(new_body)
            cut_s, cut_e = st.s - fn.body_open, st.e - fn.body_open
            ls = text.rfind("\n", 0, cut_s) + 1
            if text[ls:cut_s].strip() == "":
                cut_s = ls
                if text[cut_e:cut_e + 1] == "\n":
                    cut_e += 1
            text = text[:cut_s] + text[cut_e:]
            return code[:fn.body_open] + text + code[fn.body_close:]
    if not root.subs:
        return None
    local = {d.name for d in function_decls(code, masked, fn, root)}
    names = mem.names | {n for n in free_idents(masked, fn.body_open, fn.body_close) if n.startswith("m_")}
    names -= local | mem.types | {"this"}
    name = "self" if not re.search(r"\bself\b", masked) else fresh_name(code, "self")
    alts = "|".join(["this"] + [re.escape(n) for n in sorted(names, key=len, reverse=True)])
    pat = re.compile(r"(?<![\w.~])(?<!->)(?<!::)\b(%s)\b(?!\s*::)" % alts)
    out, pos, hits = [], fn.body_open + 1, 0
    for m in pat.finditer(masked, fn.body_open + 1, fn.body_close):
        before = masked[:m.start()].rstrip()
        if before.endswith(("->", ".", "::", "goto")) or re.search(r"\b(?:struct|class|enum|union|new)$", before):
            continue
        out.append(code[pos:m.start()])
        if m.group(1) == "this":
            nx = _ws(masked, m.end())
            if masked[nx:nx + 2] == "->":
                hits += 1
            out.append(name)
        else:
            hits += 1
            out.append(f"{name}->{m.group(1)}")
        pos = m.end()
    if not hits:
        return None
    out.append(code[pos:fn.body_close])
    first = root.subs[0]
    ls, ind = line_start(code, first.s)
    const = "const " if fn.is_const else ""
    decl = f"{const}{fn.cls}* {name} = this;"
    body = "".join(out)
    if ls != first.s or ind:                            # the first statement is on a line of its own
        k = ls - (fn.body_open + 1)
        body = body[:k] + f"{ind}{decl}\n" + body[k:]
    else:
        body = f" {decl}" + body
    return code[:fn.body_open + 1] + body + code[fn.body_close:]


@safe
def r_self_this(code, masked, rng):
    """Every member of a member function reached through 'T* self = this;' (or that self taken out again).
    Code-neutral, but it changes how many temporaries the compiler makes before each access: it steers which
    register of an '[index + base]' address is written first (period 4) and which of two added members goes
    into the accumulator, and nothing else ("The research swarm": 0x0044CE50, 0x00472680, 0x005A7330)."""
    fn = pick_function(code, masked, rng)
    return selfify(code, masked, fn) or selfify(code, masked, focus_function(code, masked))


_STORE_STMT = re.compile(r"\s*(this\s*->\s*)?([A-Za-z_]\w*)((?:\s*\[[^\[\]=;]+\])?)\s*=(?!=)\s*(.+?)\s*;\s*", re.S)


def member_stores(code: str, masked: str, fn: Func) -> list:
    """Every plain store to a member of the function's own object: [(stmt, name, index text, element type,
    in_switch)], in source order. Bit-fields, references and members of unknown type are left out."""
    mem = _member_fn(code, masked, fn)
    if mem is None:
        return []
    root = body_of(masked, fn)
    local = {d.name for d in function_decls(code, masked, fn, root)}
    out = []
    for blk in blocks_of(root):
        j = _ws_back(masked, blk.s - 1)
        in_switch = j > 0 and masked[j] == ")" and _word_at(masked, _ws_back(masked, match_open(masked, j) - 1) - 5) == "switch"
        for st in blk.subs:
            if st.kind != "simple":
                continue
            m = _STORE_STMT.fullmatch(masked[st.s:st.e])
            if not m or m.group(2) in local or not mem.data.get(m.group(2)) or parse_decl(masked, st.s, st.e):
                continue
            t, is_array = mem.data[m.group(2)]
            if bool(is_array) != bool(m.group(3)) or re.search(r"\bconst\b", t):
                continue
            idx = code[st.s + m.start(3):st.s + m.end(3)].strip()
            out.append((st, m.group(2), idx, t, in_switch))
    return out


def _offset_of(name: str):
    m = re.match(r"m_Field([0-9A-Fa-f]{1,4})$", name) or re.match(r"m_[A-Za-z]*([0-9A-Fa-f]{2,4})$", name)
    return int(m.group(1), 16) if m else None


def store_variants(code: str, masked: str = None, fn: Func = None, form: str = "ref", prefer=()) -> list:
    """One variant per member store of the function under test, that store written through a named
    reference ('int& ref1 = m_Field48; ref1 = 7;') or, with form='ptr', a named pointer
    ('int* ptr1 = &m_Field48; *ptr1 = 7;'): [(label, code)]. Stores whose member offset (m_FieldXX) is in
    'prefer' come first, in that order; the rest follow in source order."""
    masked = mask_strings(code) if masked is None else masked
    fn = focus_function(code, masked) if fn is None else fn
    stores = member_stores(code, masked, fn)
    if not stores:
        return []
    jumps = re.search(r"\bgoto\b", masked[fn.body_open:fn.body_close]) is not None
    name = fresh_name(code, "ref" if form == "ref" else "ptr")
    out = []
    for st, member, idx, t, in_switch in stores:
        mm = _STORE_STMT.fullmatch(masked[st.s:st.e])
        this = "this->" if mm.group(1) else ""
        value = code[st.s + mm.start(4):st.s + mm.end(4)].strip()
        if form == "ref":
            text = f"{t}& {name} = {this}{member}{idx}; {name} = {value};"
        else:
            text = f"{t}* {name} = &{this}{member}{idx}; *{name} = {value};"
        if in_switch or jumps:
            text = "{ " + text + " }"
        else:
            ls, ind = line_start(code, st.s)
            if ind or ls != st.s:
                text = text.replace("; ", f";\n{ind}", 1)
        out.append((f"{form}_{member}{re.sub(r'[^0-9A-Za-z]+', '_', idx).strip('_')}", code[:st.s] + text + code[st.e:],
                    _offset_of(member)))
    order = {o: k for k, o in enumerate(prefer)}
    out.sort(key=lambda x: order.get(x[2], len(order)))     # stable: source order after the preferred ones
    return [(label, text) for label, text, _o in out]


@safe
def r_store_via_ref(code, masked, rng):
    """One member store written through a named reference or pointer local:  m_Field48 = 7;  ->
    int& ref1 = m_Field48; ref1 = 7;  (or  int* ptr1 = &m_Field48; *ptr1 = 7;). A store through a pointer made
    from a member's address may alias every member, so the compiler moves no other store across it: the
    run of register stores (zeros in EDI, a value in ECX needed for the next 'this') stays in source order
    around it ("The store barrier": 0x0054BB40, 0x004BEA90, 0x006397D0, 0x00630D00, 0x00470D70)."""
    form = "ptr" if rng.random() < 0.3 else "ref"
    vs = store_variants(code, masked, pick_function(code, masked, rng), form) or store_variants(code, masked, None, form)
    return rng.choice(vs)[1] if vs else None


def _self_variants(code: str, prefer=()) -> list:
    masked = mask_strings(code)
    new = selfify(code, masked, focus_function(code, masked))
    return [new] if new else []


def _ref_variants(code: str, prefer=()) -> list:
    return [t for _l, t in store_variants(code, prefer=prefer)]


# the doctor tries every variant of these (not a few random ones): the steering moves are deterministic
r_self_this.variants = _self_variants
r_store_via_ref.variants = _ref_variants


DOCTOR_REWRITES = [r_result_local, r_result_and_chain, r_early_return, r_bool_return, r_split_or_return,
                   r_join_or_return, r_guard_exit, r_explicit_else, r_store_memset, r_store_loop, r_store_struct,
                   r_cast_local, r_cast_twice, r_global_local, r_member_ref, r_ref_helper, r_vector_member,
                   r_getter, r_split_fold, r_arms_store, r_ternary_value]


def tie_constants(body: str, ties: dict) -> str:
    """Names each PERM_CONST_n for the address the check found the game reading in its place."""
    for name, va in ties.items():
        body = re.sub(r"\b%s\b" % re.escape(name), "DAT_%08X" % va, body)
    return re.sub(r"(\bextern const (?:float|double) DAT_[0-9A-F]{8};[^\n]*?)%s" % re.escape(_CONST_NOTE), r"\1", body)


NEW_REWRITES = [r_wrap_block, r_unwrap_block, r_extract_helper, r_extract_two_helpers, r_nest_call,
                r_unnest_call, r_float_compare, r_ternary_tails, r_hoist_arg, r_inline_local,
                r_local_for_store, r_static_helper, r_data_linkage, r_named_constant, r_call_arms,
                r_bool_helper]


REWRITES = [r_member_toggle, r_ternary_return, r_chain_assign, r_regroup, r_local_for_condition,
            r_swap_statements, r_swap_operands, r_flip_compare, r_change_type, r_increment,
            r_invert_ternary, r_invert_if_return, r_pull_local, r_toggle_qualifier]
REWRITES += NEW_REWRITES
STEER_REWRITES = [r_self_this, r_store_via_ref]       # 15 December 2026: in the plain pool too
REWRITES += STEER_REWRITES


def mutate(body: str, rng: random.Random, favoured: list = None) -> str:
    """One or two random rewrites. With 'favoured' ((move, weight) pairs from the diff doctor), half the picks
    are among those moves, by weight; the rest from the whole pool, the doctor's moves included."""
    pool = REWRITES + DOCTOR_REWRITES if favoured is not None else REWRITES
    for _ in range(rng.choice([1, 1, 1, 2])):
        for _attempt in range(12):
            if favoured and rng.random() < 0.5:
                f = _weighted(rng, [m for m, _w in favoured], [w for _m, w in favoured])
            else:
                f = rng.choice(pool)
            try:
                new = f(body, mask_strings(body), rng)
            except Exception:                   # a rewrite that cannot read the source changes nothing
                new = None
            if new and new != body:
                body = new
                break
    return body


# ---------------------------------------------------------------- scoring through the project's own check

@functools.lru_cache(maxsize=128)
def _byte_similarity(target: bytes, mine: bytes) -> float:
    """Distinct edits often produce the same linked bytes. Only the tie-breaker is reusable.
    Every new source still goes through compilation, policy and address verification."""
    if target == mine:
        return 1.0
    return difflib.SequenceMatcher(None, target, mine, autojunk=False).ratio()


class Scorer:
    """Scores sources through agent.check_many: the variants of one round go through the compiler together
    (two cl.exe starts per flag set, not two per variant), and a text seen before is not compiled again."""

    def __init__(self, path: Path, match: str, flags: str, jobs: int = 2):
        if not (ROOT / "portal" / "agent.py").exists():
            add_project_paths(path.resolve().parent)
        import agent
        self.agent = agent
        self.path, self.match, self.flags, self.jobs = path, match, flags, jobs
        text = path.read_text(encoding="utf-8")
        h = agent.header(text)
        self.bin, self.va = h["bin"], int(h["va"], 16)
        t = agent.find(self.bin, self.va)
        self.target = agent.image(self.bin).read(self.va, int(t["size"]))
        self.n = 0                              # compiles run (a text seen before costs none)
        self.last = {}                          # slot -> the check's result for the last text scored there
        self.results = {}                       # sha1 of a text -> the check's full result
        self.ties = {}                          # slot -> {PERM_CONST_n: the address the game reads there}
        self.seen = {}                          # sha1 of a text -> (score, ok, ties)

    def score(self, text: str, slot: int) -> tuple:
        (s, ok, ties), = self.score_many([text])
        self.ties[slot] = ties
        self.__dict__.setdefault("last", {})[slot] = self.result_for(text)
        return s, ok

    def result_for(self, text: str):
        """The check's full result for a text scored before (the doctor reads its diff), or None."""
        return self.__dict__.get("results", {}).get(hashlib.sha1(text.encode("utf-8")).hexdigest())

    def score_many(self, texts: list) -> list:
        """[(score, ok, ties)] for each text, in order."""
        keys = [hashlib.sha1(t.encode("utf-8")).hexdigest() for t in texts]
        fresh = {}
        for k, t in zip(keys, texts):
            if k not in self.seen and k not in fresh:
                fresh[k] = t
        if fresh:
            name = str(self.path.with_name(self.path.stem + ".perm.cpp"))
            try:
                got = self.agent.check_many([(name, t) for t in fresh.values()], self.match, self.flags, jobs=self.jobs)
            except Exception:                   # check them one by one, so one bad text costs only itself
                got = []
                for t in fresh.values():
                    try:
                        got += self.agent.check_many([(name, t)], self.match, self.flags, jobs=1)
                    except Exception:
                        got.append((False, {"ok": False}, None, t))
            for k, (ok, r, _t, _x) in zip(fresh, got):
                self.n += 1
                self.seen[k] = self._score(ok, r)
                self.__dict__.setdefault("results", {})[k] = r
        return [self.seen[k] for k in keys]

    def _score(self, ok: bool, r: dict) -> tuple:
        if not r.get("ok"):
            return (-1, 0.0, 0), False, {}
        ties = {m.group(1): int(m.group(2), 16) for note in r.get("notes") or []
                for m in [re.search(r"'[^']*?(PERM_CONST_\d+)[^']*' could not be tied to the original's "
                                    r"address 0x([0-9A-Fa-f]{8})", str(note))] if m}
        mine = bytearray(bytes.fromhex(r.get("compiled_hex") or ""))
        for d in r.get("diff_details") or []:          # addresses already checked count as alike
            if d.get("status") == "linked" and d["idx"] < len(mine):
                mine[d["idx"]] = self.target[d["idx"]]
        mine = bytes(mine)
        alike = _byte_similarity(bytes(self.target), mine)
        return (int(r.get("matched_bytes", 0)), round(alike, 4), -abs(len(mine) - len(self.target))), ok, ties


def load_doctor():
    """portal/scripts/doctor.py, loaded by path (portal/doctor.py, the setup check, has the same name)."""
    import importlib.util
    if "diff_doctor" in sys.modules:
        return sys.modules["diff_doctor"]
    spec = importlib.util.spec_from_file_location("diff_doctor", Path(__file__).resolve().with_name("doctor.py"))
    mod = importlib.util.module_from_spec(spec)
    sys.modules["diff_doctor"] = mod
    spec.loader.exec_module(mod)
    return mod


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("file", help="a work file with '// bin:' and '// va:' lines (from agent.py packet)")
    ap.add_argument("-n", "--tries", type=int, default=300)
    ap.add_argument("--seed", type=int, default=None)
    ap.add_argument("--match", default="", help="which compiled function is the target, as for agent.py check")
    ap.add_argument("--flags", default="", help="compiler flags, as for agent.py check")
    ap.add_argument("--jobs", type=int, default=2, help="compilers run at once (default 2)")
    ap.add_argument("--batch", type=int, default=8, help="variants compiled together each round (default 8)")
    ap.add_argument("--quiet", action="store_true", help="print only the last line (for runs over many files)")
    ap.add_argument("--doctor", action="store_true", help="read the byte diff first (portal/scripts/doctor.py): try "
                    "the documented fix for each shape it sees, then favour those moves in the walk")
    ap.add_argument("--doctor-budget", type=int, default=40, help="checks the doctor may spend before the walk")
    ap.add_argument("--seconds", type=float, default=0, help="stop after this many seconds (0: no limit)")
    a = ap.parse_args()

    path = Path(a.file).resolve()
    rng = random.Random(a.seed)
    sc = Scorer(path, a.match, a.flags, jobs=max(1, a.jobs))
    # The new moves work on the function under test: the one --match names, else sub_<the address>.
    head, body = split_header(path.read_text(encoding="utf-8"))
    said = a.match or "".join(re.findall(r"--match\s+'([^']+)'", head)[:1])     # or the file's own verify line
    FOCUS[:] = [x for x in (re.sub(r"^[?_]+|@.*$", "", said), "sub_%08X" % sc.va) if x]
    best_score, ok = sc.score(head + body, 0)
    if best_score[0] < 0:
        print("The starting file doesn't compile or check; fix that first (python portal/agent.py check).")
        return 1
    total = len(sc.target)
    if not a.quiet:
        print(f"start: {best_score[0]}/{total} bytes in place, {best_score[1]:.0%} alike")
    if ok:
        print("Already a MATCH.")
        return 0
    best_body, start = body, time.time()
    deadline = start + a.seconds if a.seconds else None
    out = path.with_name(path.stem + ".perm.cpp")
    favoured, doc, done = None, None, 0
    if a.doctor:
        doc = load_doctor()
        log = None if a.quiet else (lambda s: print(s, flush=True))
        s, cand, good, named, used, res = doc.treat(sc, head, body, sc.target, sc.last.get(0),
                                               extra=doc.extra_moves(sc), budget=a.doctor_budget,
                                               deadline=deadline, log=log)
        done += used
        if good:
            out.write_text(head + cand, encoding="utf-8")
            print(f"MATCH after {done} tries ({time.time() - start:.0f}s, doctor: {', '.join(named)}): {out}")
            return 0
        if s > best_score:
            best_score, best_body = s, cand
            out.write_text(head + best_body, encoding="utf-8")
        favoured = doc.favoured_for(sc.target, best_body, res, extra=doc.extra_moves(sc))
    cur_body, cur_score, stale = best_body, best_score, 0
    while done < a.tries and (deadline is None or time.time() < deadline):
        # One try in three starts again from the best so far, or (half of those) from the file as it was
        # given. The moves that reshape a function (a helper, sibling blocks, two arms given one ending)
        # need its statements as they stood: a walk that takes every equal score drifts away from that
        # within a few tries, and a better score can be a shape those moves no longer fit.
        batch = []
        for _ in range(max(1, min(a.batch, a.tries - done))):
            x = rng.random()
            batch.append(mutate(body if x < 0.17 else best_body if x < 0.34 else cur_body, rng, favoured))
        scored = sc.score_many([head + c for c in batch])
        results, ties = [(s, ok) for s, ok, _ in scored], [t for _, _, t in scored]
        done += len(batch)
        stale += len(batch)
        # A constant the last move introduced is named for the address the game reads in its place, when
        # the check could tell; that costs one more check, counted as a try.
        redo = [k for k, (cand, (s, ok)) in enumerate(zip(batch, results))
                if ties[k] and not ok and s[0] >= 0 and tie_constants(cand, ties[k]) != cand]
        if redo:
            tied = [tie_constants(batch[k], ties[k]) for k in redo]
            for k, t, (s2, ok2, _x) in zip(redo, tied, sc.score_many([head + t for t in tied])):
                done += 1
                if ok2 or s2 >= results[k][0]:
                    batch[k], results[k] = t, (s2, ok2)
        for cand, (s, ok) in zip(batch, results):
            if ok:
                out.write_text(head + cand, encoding="utf-8")
                print(f"MATCH after {done} tries ({time.time() - start:.0f}s): {out}")
                if not a.quiet:
                    print("Read it, tidy it, then: python portal/agent.py check / keep as usual.")
                return 0
            if s[0] < 0:
                continue
            # the walker takes anything as good as where it stands, and now and then a step down
            if s >= cur_score or (s[0] >= cur_score[0] - 2 and rng.random() < 0.05):
                cur_body, cur_score = cand, s
            if s > best_score:
                best_score, best_body, stale = s, cand, 0
                if doc is not None:             # the diff has changed: ask the doctor again
                    favoured = doc.favoured_for(sc.target, cand, sc.result_for(head + cand),
                                                extra=doc.extra_moves(sc)) or favoured
                out.write_text(head + best_body, encoding="utf-8")
                if not a.quiet:
                    print(f"[{done}] {s[0]}/{total} bytes in place, {s[1]:.0%} alike  -> {out.name}", flush=True)
                    if "PERM_CONST_" in cand:
                        print("    it reads a constant by name (PERM_CONST_n): rename it to DAT_<the address the "
                              "game's instruction reads at that place> before you keep it", flush=True)
        if stale >= 60:                         # nothing new for a while: back to the best so far
            cur_body, cur_score, stale = best_body, best_score, 0
    print(f"{path.name}: no match in {done} tries, {sc.n} compiled ({time.time() - start:.0f}s). Best: {best_score[0]}/{total} bytes in place"
          + (f", saved in {out.name}" if out.exists() else ""))
    return 2


if __name__ == "__main__":
    sys.exit(main())
