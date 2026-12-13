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
  * turn a __stdcall function into a member function of its own class, or back, often together with the
    __stdcall functions it calls (then 'this' stays in ecx through the call, and the compiler leaves ecx
    alone: when the game loads its arguments into eax and edx and never sets ecx before a call, that is
    what it is)

A try is kept when it scores at least as well: first the bytes that match in place, then how alike the two
byte strings are overall (so an instruction added or removed still counts as progress), then the size.
Nothing checks that a rewrite means the same thing: only a byte-for-byte MATCH counts, and that is the
game's own code whatever the source looked like. Read the result before you keep it: a permuter's C++ can be
odd, and the names and the "what it does" line are still yours to write.

The best file goes to work/<name>.perm.cpp. A MATCH is reported; `python portal/agent.py keep` it as usual.
Only the work file is read and written: nothing here records a match.
"""
from __future__ import annotations

import argparse
import difflib
import random
import re
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "portal"))
sys.path.insert(0, str(ROOT / "portal" / "tools"))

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


REWRITES = [r_member_toggle, r_swap_statements, r_swap_operands, r_flip_compare, r_change_type, r_increment,
            r_invert_ternary, r_invert_if_return, r_pull_local, r_toggle_qualifier]


def mutate(body: str, rng: random.Random) -> str:
    for _ in range(rng.choice([1, 1, 1, 2])):
        for _attempt in range(12):
            f = rng.choice(REWRITES)
            new = f(body, mask_strings(body), rng)
            if new and new != body:
                body = new
                break
    return body


# ---------------------------------------------------------------- scoring through the project's own check

class Scorer:
    def __init__(self, path: Path, match: str, flags: str):
        import agent
        self.agent = agent
        self.path, self.match, self.flags = path, match, flags
        text = path.read_text(encoding="utf-8")
        h = agent.header(text)
        self.bin, self.va = h["bin"], int(h["va"], 16)
        t = agent.find(self.bin, self.va)
        self.target = agent.image(self.bin).read(self.va, int(t["size"]))
        self.n = 0

    def score(self, text: str, slot: int) -> tuple:
        trial = self.path.with_name(f"{self.path.stem}.perm{slot}.cpp")
        trial.write_text(text, encoding="utf-8")
        try:
            ok, r, _t, _x = self.agent.check(trial, self.match, self.flags)
        except SystemExit:
            return (-1, 0.0, 0), False
        except Exception:
            return (-1, 0.0, 0), False
        finally:
            if trial.exists():
                trial.unlink()
        self.n += 1
        if not r.get("ok"):
            return (-1, 0.0, 0), False
        mine = bytearray(bytes.fromhex(r.get("compiled_hex") or ""))
        for d in r.get("diff_details") or []:          # addresses already checked count as alike
            if d.get("status") == "linked" and d["idx"] < len(mine):
                mine[d["idx"]] = self.target[d["idx"]]
        mine = bytes(mine)
        alike = difflib.SequenceMatcher(None, self.target, mine, autojunk=False).ratio()
        return (int(r.get("matched_bytes", 0)), round(alike, 4), -abs(len(mine) - len(self.target))), ok


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("file", help="a work file with '// bin:' and '// va:' lines (from agent.py packet)")
    ap.add_argument("-n", "--tries", type=int, default=300)
    ap.add_argument("--seed", type=int, default=None)
    ap.add_argument("--match", default="", help="which compiled function is the target, as for agent.py check")
    ap.add_argument("--flags", default="", help="compiler flags, as for agent.py check")
    ap.add_argument("--jobs", type=int, default=2, help="checks run at once (default 2)")
    a = ap.parse_args()

    path = Path(a.file).resolve()
    rng = random.Random(a.seed)
    sc = Scorer(path, a.match, a.flags)
    head, body = split_header(path.read_text(encoding="utf-8"))
    best_score, ok = sc.score(head + body, 0)
    if best_score[0] < 0:
        print("The starting file doesn't compile or check; fix that first (python portal/agent.py check).")
        return 1
    total = len(sc.target)
    print(f"start: {best_score[0]}/{total} bytes in place, {best_score[1]:.0%} alike")
    if ok:
        print("Already a MATCH.")
        return 0
    best_body, start = body, time.time()
    out = path.with_name(path.stem + ".perm.cpp")
    with ThreadPoolExecutor(max(1, a.jobs)) as ex:
        done = 0
        while done < a.tries:
            batch = [mutate(best_body, rng) for _ in range(max(1, a.jobs))]
            results = list(ex.map(lambda p: sc.score(head + p[1], p[0] + 1), enumerate(batch)))
            done += len(batch)
            for cand, (s, ok) in zip(batch, results):
                if s >= best_score:
                    better = s > best_score
                    best_score, best_body = s, cand
                    if better:
                        out.write_text(head + best_body, encoding="utf-8")
                        print(f"[{done}] {s[0]}/{total} bytes in place, {s[1]:.0%} alike  -> {out.name}", flush=True)
                if ok:
                    out.write_text(head + cand, encoding="utf-8")
                    print(f"MATCH after {done} tries ({time.time() - start:.0f}s): {out}")
                    print("Read it, tidy it, then: python portal/agent.py check / keep as usual.")
                    return 0
    print(f"No match in {done} tries ({time.time() - start:.0f}s). Best: {best_score[0]}/{total} bytes in place"
          + (f", saved in {out.name}" if out.exists() else ""))
    return 2


if __name__ == "__main__":
    sys.exit(main())
