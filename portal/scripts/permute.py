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
        new = new[:x.start(2)] + ('extern "C" ' if was_static else "static ") + new[x.end(2):]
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


def mutate(body: str, rng: random.Random) -> str:
    for _ in range(rng.choice([1, 1, 1, 2])):
        for _attempt in range(12):
            f = rng.choice(REWRITES)
            try:
                new = f(body, mask_strings(body), rng)
            except Exception:                   # a rewrite that cannot read the source changes nothing
                new = None
            if new and new != body:
                body = new
                break
    return body


# ---------------------------------------------------------------- scoring through the project's own check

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
        self.ties = {}                          # slot -> {PERM_CONST_n: the address the game reads there}
        self.seen = {}                          # sha1 of a text -> (score, ok, ties)

    def score(self, text: str, slot: int) -> tuple:
        (s, ok, ties), = self.score_many([text])
        self.ties[slot] = ties
        return s, ok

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
        alike = difflib.SequenceMatcher(None, self.target, mine, autojunk=False).ratio()
        return (int(r.get("matched_bytes", 0)), round(alike, 4), -abs(len(mine) - len(self.target))), ok, ties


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
    a = ap.parse_args()

    path = Path(a.file).resolve()
    rng = random.Random(a.seed)
    sc = Scorer(path, a.match, a.flags, jobs=max(1, a.jobs))
    # The new moves work on the function under test: the one --match names, else sub_<the address>.
    FOCUS[:] = [x for x in (re.sub(r"^[?_]+|@.*$", "", a.match), "sub_%08X" % sc.va) if x]
    head, body = split_header(path.read_text(encoding="utf-8"))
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
    cur_body, cur_score, stale = body, best_score, 0
    out = path.with_name(path.stem + ".perm.cpp")
    done = 0
    while done < a.tries:
        # One try in three starts again from the best so far, or (half of those) from the file as it was
        # given. The moves that reshape a function (a helper, sibling blocks, two arms given one ending)
        # need its statements as they stood: a walk that takes every equal score drifts away from that
        # within a few tries, and a better score can be a shape those moves no longer fit.
        batch = []
        for _ in range(max(1, min(a.batch, a.tries - done))):
            x = rng.random()
            batch.append(mutate(body if x < 0.17 else best_body if x < 0.34 else cur_body, rng))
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
