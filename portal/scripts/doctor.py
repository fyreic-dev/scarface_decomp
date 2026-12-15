#!/usr/bin/env python3
"""The diff doctor: reads a near miss's byte diff, names the known shape behind it, and tries the documented
rewrite first.

    python portal/scripts/doctor.py work/pc_00534A50.cpp                 # say what the diff looks like
    python portal/scripts/doctor.py work/pc_00534A50.cpp --apply         # and try the rewrites it suggests
    python portal/scripts/permute.py work/pc_00534A50.cpp --doctor       # the permuter, doctor's moves first

A near miss that is "every instruction there but ..." is nearly always one of a dozen shapes that
docs/COMPILER_NOTES.md already has a spelling for. The permuter finds those spellings by chance; the doctor
reads the two disassemblies side by side, recognises the shape, and hands the permuter the move that writes
the documented fix. The shapes (each with the section of the notes that measured it):

   1 bool-result   `mov al,bl` exits against constant exits, or the reverse: one `bool result` and one
                   `return` against early returns ("A bool kept in BL, and how long a zero lives")
   2 exit-order    the same tests, the jumps inverted (`jge` to a false exit laid out last against `jl` to an
                   exit right after the test): an `||` chain against one `if (...) return false;` per check
                   ("How many copies of the exit", "Comparisons")
   3 store-run     a run of 0 / -1 stores in another order or through another register: a member struct with
                   its own inline constructor, memset, or a loop ("Rules found by the matching swarm",
                   "A zero that does not join the zero register")
   4 ftol          `call _ftol2` where the game converts inline (`fistp`), or the reverse: a named local for
                   the second use ("Float to int: inline fistp or a call to _ftol2")
   5 global        a global read moved against the stores, or read again where the game keeps it: a
                   file-local `static`, or the global taken into a local ("A store to a global holds later
                   reads back")
   6 hoisted-load  the game stores, then loads; the rebuild loads above the store: the load through a member
                   reference (`T& x = m_...`) or an inline member ("What cl 13.10 thinks may alias")
   7 list-search   the game reloads a vector's first/last pointers (or recomputes the size) inside the loop;
                   the rebuild keeps them: an inline method on a vector-like member struct ("Members read
                   again inside a loop")
   8 reg-swap      the same code with callee-saved registers exchanged: use weights (an inline bool helper,
                   a named local for a call's argument) ("Which value gets ESI, EDI, EBX or EBP")
   9 const-fold    two `fmul` by constants against one folded constant, or the reverse: a local between the
                   two products, or a constant the compiler cannot see ("Constant folding")
  10 setcc         `setcc` / `sbb; neg` against jumps: `?:` against `if`/`else`, `return a < b` against
                   `if (a < b) return true; return false;`, two arms storing against one value
                   ("Values and tests", "f(c ? a : b) or one call per arm")
  11 operand-order the same address with its two registers the other way round (`[esi + eax + 0xc]` against
                   `[eax + esi + 0xc]`), or two member loads exchanged between the same two registers: the
                   compiler's hidden count of temporaries, moved by `T* self = this;` with every member reached
                   through self ("The research swarm": instruction order and registers)
  12 store-order   the same member stores in another order, most of all in a constructor (the rebuild groups
                   the stores of one register value first): one store through a named reference or pointer
                   local (`int& r = m_Field48; r = 7;`), which nothing is moved across ("The store barrier")

Nothing is recorded: the best try goes to work/<name>.doctor.cpp, and only a MATCH from agent.py check counts.
"""
from __future__ import annotations

import argparse
import difflib
import random
import re
import sys
from dataclasses import dataclass, field
from pathlib import Path

HERE = Path(__file__).resolve().parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

import permute as P  # noqa: E402

# ---------------------------------------------------------------- instructions

REGS32 = ("eax", "ecx", "edx", "ebx", "esi", "edi", "ebp", "esp")
SAVED = ("ebx", "esi", "edi", "ebp")
_SUB = {"al": "eax", "ah": "eax", "ax": "eax", "cl": "ecx", "ch": "ecx", "cx": "ecx", "dl": "edx", "dh": "edx",
        "dx": "edx", "bl": "ebx", "bh": "ebx", "bx": "ebx", "si": "esi", "di": "edi", "bp": "ebp", "sp": "esp"}
JCC = {"je", "jne", "jl", "jle", "jg", "jge", "jb", "jbe", "ja", "jae", "js", "jns", "jp", "jnp", "jo", "jno"}
SETCC = re.compile(r"^set(n?[a-z]+)$")


@dataclass
class Insn:
    mn: str                 # mnemonic
    ops: str                # operands as text ("eax, dword ptr [esi + 0x10]")
    off: int = 0            # offset in the function
    size: int = 0

    def __str__(self):
        return f"{self.mn} {self.ops}".strip()

    @property
    def text(self):
        return str(self)


def disasm(code: bytes, reloc: set = frozenset()) -> list:
    """The instructions of one function. Offsets that are relocations (the rebuild's unresolved addresses)
    are read as addresses whatever their value."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out, off = [], 0
    while off < len(code):
        got = False
        for ins in md.disasm(code[off:], off):
            out.append(Insn(ins.mnemonic, ins.op_str, ins.address, ins.size))
            off = ins.address + ins.size
            got = True
        if not got or off < len(code):
            out.append(Insn("db", "0x%02x" % code[off], off, 1))
            off += 1
    return out


def parse_listing(text: str) -> list:
    """Instructions written one per line (`mov eax, dword ptr [esi + 0x10]`), for tests and notes. A line may
    start with its offset (`0x31: cmp edx, ebx`), which jumps to it (`jne 0x31`) then find."""
    out, off = [], 0
    for line in (x.strip() for x in re.split(r"[\n;]", text)):
        if not line or line.startswith("#"):
            continue
        m = re.match(r"^(0x[0-9a-fA-F]+|\d+):\s*", line)          # an offset of its own: "0x31: cmp edx, ebx"
        if m:
            off = int(m.group(1), 0)
            line = line[m.end():]
        mn, _, ops = line.partition(" ")
        out.append(Insn(mn.strip().lower(), ops.strip().lower(), off, 1))
        off += 1
    return out


def as_insns(x) -> list:
    if isinstance(x, (bytes, bytearray)):
        return disasm(bytes(x))
    if isinstance(x, str):
        return parse_listing(x)
    return list(x)


_HEX = re.compile(r"\b0x([0-9a-f]+)\b")


def _addr(ops: str) -> str:
    """Absolute addresses (globals, calls, jump targets) become ADDR; small numbers stay."""
    def one(m):
        v = int(m.group(1), 16)
        return "ADDR" if v >= 0x10000 or v == 0 and "[" in ops and not re.search(r"[a-z]{2}[x ]", ops) else m.group(0)
    s = _HEX.sub(one, ops)
    return s


def norm(i: Insn, regs: bool = True) -> str:
    """One instruction as a comparable token. Jump and call targets never compare (they are layout);
    absolute addresses are ADDR (the rebuild's are unresolved). With regs=False every register is R."""
    mn = i.mn
    if mn in JCC or mn == "jmp" and not i.ops.startswith(("dword", "[")) or mn == "call" and not i.ops.startswith(("dword", "e")):
        return mn
    ops = _addr(i.ops)
    ops = re.sub(r"\[([a-z]+)\]", lambda m: "[%s]" % m.group(1), ops)
    ops = re.sub(r"(dword|word|byte|qword) ptr \[(0x[0-9a-f]+|ADDR|0)\]", r"\1 ptr [ADDR]", ops)
    if not regs:
        ops = re.sub(r"\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp|e?sp)\b", "R", ops)
    return f"{mn} {ops}".strip()


def reg_of(op: str) -> str:
    op = op.strip()
    return _SUB.get(op, op) if (op in _SUB or op in REGS32) else ""


def is_store(i: Insn) -> bool:
    return i.mn in ("mov", "and", "or", "add", "sub", "inc", "dec") and i.ops.split(",")[0].strip().endswith("]")


def is_load(i: Insn) -> bool:
    if i.mn not in ("mov", "movzx", "movsx", "cmp", "test", "push", "fld", "fild", "lea") or i.mn == "lea":
        return False
    parts = [p.strip() for p in i.ops.split(",")]
    return any("[" in p for p in parts[(1 if i.mn in ("mov", "movzx", "movsx") else 0):])


def mem_of(i: Insn) -> str:
    m = re.search(r"\[[^\]]*\]", i.ops)
    return _addr(m.group(0)) if m else ""


def fn_bounds_ret(insns: list) -> int:
    return sum(1 for i in insns if i.mn.startswith("ret"))


# ---------------------------------------------------------------- comparing the two

@dataclass
class Diff:
    target: list
    mine: list
    ops: list               # SequenceMatcher opcodes on the normalised tokens
    ratio: float            # with registers
    ratio_noreg: float      # with every register written R

    def changed(self):
        """(tag, target slice, mine slice) for each place that differs."""
        return [(tag, self.target[i1:i2], self.mine[j1:j2]) for tag, i1, i2, j1, j2 in self.ops if tag != "equal"]


def compare(target, mine) -> Diff:
    t, m = as_insns(target), as_insns(mine)
    a, b = [norm(x) for x in t], [norm(x) for x in m]
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    an, bn = [norm(x, False) for x in t], [norm(x, False) for x in m]
    return Diff(t, m, sm.get_opcodes(), sm.ratio(), difflib.SequenceMatcher(None, an, bn, autojunk=False).ratio())


def count(insns, pred) -> int:
    return sum(1 for i in insns if pred(i))


# ---------------------------------------------------------------- findings

@dataclass
class Finding:
    shape: int                  # 1..10, as listed at the top
    name: str
    evidence: str               # what in the bytes says so
    fix: str                    # the documented spelling
    moves: list = field(default_factory=list)   # names of permute.py moves that write it
    weight: float = 1.0         # how sure (more = surer)
    hint: tuple = ()            # member offsets the moves should try first (store-order: where it first differs)

    def __str__(self):
        return f"[{self.shape}] {self.name} ({self.weight:.1f}): {self.evidence}\n    fix: {self.fix}\n    moves: {', '.join(self.moves)}"


def _bl_exit(insns) -> int:
    """`mov al, bl`-style exits: a byte or dword result copied from a callee-saved register just before the
    pops and the ret."""
    n = 0
    for k, i in enumerate(insns):
        if i.mn == "mov" and re.match(r"^(al|eax), (bl|bh|cl|dl|ebx|esi|edi|ebp)$", i.ops):
            tail = insns[k + 1:k + 5]
            if any(x.mn.startswith("ret") for x in tail):
                n += 1
    return n


def _const_exit(insns) -> int:
    n = 0
    for k, i in enumerate(insns):
        if (i.mn == "xor" and i.ops in ("al, al", "eax, eax")) or (i.mn == "mov" and re.match(r"^(al|eax), 0?x?[01]$", i.ops)):
            tail = insns[k + 1:k + 5]
            if any(x.mn.startswith("ret") for x in tail) and not any(x.mn in JCC or x.mn == "call" for x in tail):
                n += 1
    return n


def _bool_reg_init(insns) -> int:
    return count(insns, lambda i: (i.mn == "xor" and i.ops in ("bl, bl",)) or (i.mn == "mov" and i.ops in ("bl, 1",)))


def d_bool_result(d: Diff, src: str):
    tb, mb = _bl_exit(d.target), _bl_exit(d.mine)
    tc, mc = _const_exit(d.target), _const_exit(d.mine)
    ti, mi = _bool_reg_init(d.target), _bool_reg_init(d.mine)
    if (tb, tc, ti) == (mb, mc, mi) or not re.search(r"\breturn\b", src):
        return None
    if tb or ti:
        return Finding(1, "bool-result", f"the game keeps a bool in BL (`mov al, bl` exits {tb}, `xor/mov bl` {ti}, "
                       f"constant exits {tc}); this build {mb}, {mi}, {mc}",
                       "one `bool result = ..;`, every arm assigns it, one `return result;` (or "
                       "`bool result = a && b && c; if (result) {..}`); an early return folds the bool to a constant",
                       ["r_result_local", "r_result_and_chain", "r_getter", "r_early_return"], 3.0)
    if mb or mi:
        return Finding(1, "bool-result", f"this build keeps a bool in BL (`mov al, bl` exits {mb}); the game returns "
                       f"constants ({tc} against {mc})",
                       "early `return false;` / `return x;` in the arms where the game has a constant exit",
                       ["r_early_return", "r_bool_return", "r_guard_exit"], 2.5)
    return None


def _jcc_seq(insns):
    return [i.mn for i in insns if i.mn in JCC]


_INV = {"je": "jne", "jne": "je", "jl": "jge", "jge": "jl", "jle": "jg", "jg": "jle", "jb": "jae", "jae": "jb",
        "jbe": "ja", "ja": "jbe", "js": "jns", "jns": "js", "jp": "jnp", "jnp": "jp"}


def d_exit_order(d: Diff, src: str):
    """Same multiset of work, but a conditional jump inverted at the same place in the sequence."""
    inverted = 0
    for tag, i1, i2, j1, j2 in d.ops:
        if tag != "replace":
            continue
        for a, b in zip(d.target[i1:i2], d.mine[j1:j2]):
            if a.mn in JCC and _INV.get(a.mn) == b.mn:
                inverted += 1
    tj, mj = _jcc_seq(d.target), _jcc_seq(d.mine)
    if not inverted and len(tj) == len(mj):
        inverted = sum(1 for a, b in zip(tj, mj) if _INV.get(a) == b)
    rets_t, rets_m = fn_bounds_ret(d.target), fn_bounds_ret(d.mine)
    chain = re.search(r"\|\||&&", src) or len(re.findall(r"\breturn\b", src)) >= 2
    if inverted and chain:
        return Finding(2, "exit-order", f"{inverted} conditional jump(s) inverted at the same place "
                       f"(game {' '.join(tj[:6])}; this build {' '.join(mj[:6])}); ret count {rets_t} against {rets_m}",
                       "an `||` chain into one `if (...) return false;` per check (or back), or the guard "
                       "turned round: `if (!c) return false; ...; return true;` against `if (c) {...} return false;`",
                       ["r_split_or_return", "r_join_or_return", "r_guard_exit", "r_invert_if_return",
                        "r_explicit_else"], 1.5 + 0.5 * min(inverted, 3))
    return None


_STORE_IMM = re.compile(r"^(dword|word|byte) ptr \[(e[a-z]{2})(?: \+ (0x[0-9a-f]+|\d+))?\], (0|0xffffffff|-1|0xffff|0xff|[a-z]{2,3})$")


def _store_runs(insns):
    """Runs (lists of (base, offset, value-kind)) of stores of 0 / -1 / a register into one base."""
    runs, cur = [], []
    for i in insns:
        m = _STORE_IMM.match(i.ops) if i.mn == "mov" else None
        if m:
            off = int(m.group(3), 0) if m.group(3) else 0
            v = m.group(4)
            kind = "0" if v == "0" else "-1" if v.startswith("0xff") or v == "-1" else "reg"
            cur.append((m.group(2), off, kind, v))
            continue
        if i.mn in ("push", "lea", "xor", "or") and cur:     # pushes and set-ups may sit between stores
            continue
        if len(cur) >= 3:
            runs.append(cur)
        cur = []
    if len(cur) >= 3:
        runs.append(cur)
    return runs


def d_store_run(d: Diff, src: str):
    tr, mr = _store_runs(d.target), _store_runs(d.mine)
    if not tr or not mr:
        return None
    toff = [s[1] for r in tr for s in r]
    moff = [s[1] for r in mr for s in r]
    if sorted(toff) == sorted(moff) and toff == moff:
        # same order: the register may differ (a fresh `xor ecx,ecx` against the zero register)
        tv = [s[3] for r in tr for s in r]
        mv = [s[3] for r in mr for s in r]
        if tv == mv:
            return None
        ev = f"the same {len(toff)} stores in the same order, through other registers/immediates ({' '.join(tv[:5])} against {' '.join(mv[:5])})"
    else:
        common = set(toff) & set(moff)
        if len(common) < 3:
            return None
        ev = (f"a run of {len(common)} 0/-1 stores in another order: game +" + ",+".join("%X" % o for o in toff if o in common)[:60]
              + "; this build +" + ",+".join("%X" % o for o in moff if o in common)[:60])
    return Finding(3, "store-run", ev, "the run as one member struct with its own inline constructor, a `memset`, "
                   "or a loop (11 or more stores get their own short-lived zero)",
                   ["r_store_struct", "r_store_memset", "r_store_loop", "r_chain_assign", "r_swap_statements"], 2.5)


def _ftol(insns):
    calls = 0
    for k, i in enumerate(insns):
        if i.mn == "call" and k > 0 and False:
            pass
    fist = count(insns, lambda i: i.mn.startswith("fistp"))
    cw = count(insns, lambda i: i.mn == "fnstcw")
    return fist, cw


def d_ftol(d: Diff, src: str, calls_t=None, calls_m=None):
    tf, _ = _ftol(d.target)
    mf, _ = _ftol(d.mine)
    casts = len(re.findall(r"\(\s*(?:int|long|unsigned|short|unsigned short|unsigned char|char)\s*\)\s*[\w(]", src))
    if tf == mf or not casts:
        return None
    tc = count(d.target, lambda i: i.mn == "call")
    mc = count(d.mine, lambda i: i.mn == "call")
    if tf > mf:
        return Finding(4, "ftol", f"the game converts inline ({tf} `fistp`, this build {mf}; calls {tc} against {mc}): "
                       "this build calls _ftol2", "the converted value in a named local before its second use "
                       "(`int d = (int)x; a += d; b -= d;`), or an `int` target where a narrow one is written",
                       ["r_cast_local", "r_local_for_store", "r_change_type"], 3.0)
    return Finding(4, "ftol", f"the game calls _ftol2 where this build converts inline ({tf} `fistp` against {mf})",
                   "the cast written at each use, or the value read back from its member (`p->n = (int)x; return p->n;`), "
                   "or a narrow type (`(short)`)", ["r_inline_local", "r_cast_twice", "r_change_type"], 3.0)


def _abs_loads(insns):
    return [k for k, i in enumerate(insns) if "[ADDR]" in norm(i) and not is_store(i)]


def _abs_stores(insns):
    return [k for k, i in enumerate(insns) if "[ADDR]" in norm(i) and is_store(i)]


def _first_after(insns, k, pred):
    for j in range(k + 1, len(insns)):
        if pred(insns[j]):
            return j
    return -1


def _order_pairs(insns, a_pred, b_pred):
    """Pairs (a before b): how many loads matching a_pred come before the first store matching b_pred."""
    stores = [k for k, i in enumerate(insns) if b_pred(i)]
    loads = [k for k, i in enumerate(insns) if a_pred(i)]
    if not stores or not loads:
        return None
    return sum(1 for l in loads if l < stores[0])


def d_global(d: Diff, src: str):
    tl, ml = _abs_loads(d.target), _abs_loads(d.mine)
    if not re.search(r"\b(?:extern|static)\b[^;()]*\b\w+\s*;", src) and "DAT_" not in src and not re.search(r"\bg_\w+", src):
        return None
    if len(ml) > len(tl) and len(tl) >= 1:
        return Finding(5, "global", f"this build reads globals {len(ml)} times, the game {len(tl)}: the game keeps one in a register",
                       "the global taken into a local first (`Manager* m = g_manager;`), or a file-local `static`",
                       ["r_global_local", "r_data_linkage"], 2.0)
    # a read above the first store to a global in the game and below it here: the global is file-local there
    abs_store = lambda i: (is_store(i) or i.mn.startswith(("fst", "fist"))) and "[ADDR]" in norm(i)
    other_load = lambda i: is_load(i) and "[ADDR]" not in norm(i)
    ta, ma = _order_pairs(d.target, other_load, abs_store), _order_pairs(d.mine, other_load, abs_store)
    if ta is not None and ma is not None and ta != ma:
        up = ta > ma
        return Finding(5, "global", f"{'more' if up else 'fewer'} reads above the first store to a global in the game "
                       f"({ta} against {ma})",
                       "a file-local `static` global whose address is never taken: a store to it holds nothing back"
                       if up else "an `extern` global: a store to it holds later reads back",
                       ["r_data_linkage", "r_hoist_arg", "r_global_local"], 2.5)
    # the same read of a global into another register (`mov edx, [g]` against `mov eax, [g]`): a file-local
    # static global changes what the compiler may keep where (0x00528870 matched with DAT_007CB5F4 static)
    for tag, i1, i2, j1, j2 in d.ops:
        if tag == "replace" and i2 - i1 == j2 - j1:
            for a, b in zip(d.target[i1:i2], d.mine[j1:j2]):
                if a.mn == b.mn == "mov" and "[ADDR]" in norm(a) and norm(a, False) == norm(b, False) and norm(a) != norm(b):
                    return Finding(5, "global", f"a global read into another register (game `{a}`, this build `{b}`)",
                                   "a file-local `static` global (or `extern` again), or the global taken into a local",
                                   ["r_data_linkage", "r_global_local", "r_hoist_arg"], 2.0)
    # a global load above member stores in the game and below them here (or the reverse)
    mem_store = lambda i: is_store(i) and "[ADDR]" not in norm(i)
    absl = lambda i: "[ADDR]" in norm(i) and not is_store(i) and i.mn != "call"
    ta, ma = _order_pairs(d.target, absl, mem_store), _order_pairs(d.mine, absl, mem_store)
    if ta is not None and ma is not None and ta != ma:
        up = ta > ma
        return Finding(5, "global", f"a global read {'above' if up else 'below'} the first store in the game "
                       f"({ta} reads before it; this build {ma})",
                       "a file-local `static` global (no call or store can change it, so its read rises)" if up else
                       "an `extern` global (stores hold its read back)", ["r_data_linkage", "r_global_local", "r_hoist_arg"],
                       2.0)
    return None


_BASE_OFF = re.compile(r"\[(e[a-z]{2})(?: \+ (0x[0-9a-f]+|\d+))?\]")


def _mem_key(i: Insn):
    m = _BASE_OFF.search(i.ops)
    if not m or m.group(1) == "esp":
        return None
    return m.group(2) and int(m.group(2), 0) or 0


def d_hoisted_load(d: Diff, src: str):
    """Within one changed window: the game stores [r+a] then loads [r+b]; this build loads [r+b] first."""
    hits = []
    for tag, i1, i2, j1, j2 in d.ops:
        if tag == "equal":
            continue
        lo_t, hi_t = max(0, i1 - 3), min(len(d.target), i2 + 3)
        lo_m, hi_m = max(0, j1 - 3), min(len(d.mine), j2 + 3)
        t, m = d.target[lo_t:hi_t], d.mine[lo_m:hi_m]
        for a, x in enumerate(t):
            if not is_store(x) or _mem_key(x) is None:
                continue
            for y in t[a + 1:]:
                if not is_load(y) or _mem_key(y) is None or _mem_key(y) == _mem_key(x):
                    continue
                # the same pair in mine, load first?
                sx = next((k for k, z in enumerate(m) if is_store(z) and _mem_key(z) == _mem_key(x)), None)
                ly = next((k for k, z in enumerate(m) if is_load(z) and _mem_key(z) == _mem_key(y) and z.mn == y.mn), None)
                if sx is not None and ly is not None and ly < sx:
                    hits.append((_mem_key(x), _mem_key(y), "down"))
                break
        for a, x in enumerate(m):
            if not is_store(x) or _mem_key(x) is None:
                continue
            for y in m[a + 1:]:
                if not is_load(y) or _mem_key(y) is None or _mem_key(y) == _mem_key(x):
                    continue
                sx = next((k for k, z in enumerate(t) if is_store(z) and _mem_key(z) == _mem_key(x)), None)
                ly = next((k for k, z in enumerate(t) if is_load(z) and _mem_key(z) == _mem_key(y) and z.mn == y.mn), None)
                if sx is not None and ly is not None and ly < sx:
                    hits.append((_mem_key(x), _mem_key(y), "up"))
                break
    if not hits:
        return None
    s, l, way = hits[0]
    if way == "down":
        return Finding(6, "hoisted-load", f"the game stores +0x{s:X} before it loads +0x{l:X}; this build loads first",
                       "the load (or the read-modify-write) through a member reference `T& x = o->m;` or an inline "
                       "member/helper taking `T&` (loads through a member's address wait for stores)",
                       ["r_member_ref", "r_ref_helper", "r_swap_statements"], 2.5)
    return Finding(6, "hoisted-load", f"the game loads +0x{l:X} above the store to +0x{s:X}; this build loads after it",
                   "plain member accesses (no reference or pointer local into the object), or the read in a local "
                   "before the store", ["r_inline_local", "r_hoist_arg", "r_local_for_store"], 2.0)


def _loops(insns):
    """(start, end) index ranges of backward jumps."""
    offs = {i.off: k for k, i in enumerate(insns)}
    out = []
    for k, i in enumerate(insns):
        if i.mn in JCC or i.mn == "jmp":
            try:
                tgt = int(i.ops, 16)
            except ValueError:
                continue
            if tgt <= i.off and tgt in offs:
                out.append((offs[tgt], k))
    return out


def _loads_in_loops(insns):
    n = 0
    for a, b in _loops(insns):
        n += count(insns[a:b + 1], lambda i: is_load(i) and _mem_key(i) is not None and "esp" not in i.ops)
    return n


def _divides(insns):
    return count(insns, lambda i: i.mn in ("sar", "idiv", "div") or (i.mn == "imul" and "0x" in i.ops and len(i.ops.split(",")) == 3 and False))


def d_list_search(d: Diff, src: str):
    tl, ml = _loads_in_loops(d.target), _loads_in_loops(d.mine)
    if not _loops(d.target) or tl <= ml:
        return None
    td, md = _divides(d.target), _divides(d.mine)
    return Finding(7, "list-search", f"the game reads members inside its loop {tl} times, this build {ml}"
                   + (f" (size computations {td} against {md})" if td != md else ""),
                   "the vector as a member struct (first, last, end) with inline `size()` and `operator[]`; a search "
                   "whose result is assigned straight to the member", ["r_vector_member", "r_member_ref", "r_extract_helper"],
                   2.0 + (0.5 if td > md else 0))


def _rename(insns, mapping):
    def sub(m):
        r = m.group(0)
        full = _SUB.get(r, r)
        if full in mapping:
            new = mapping[full]
            if r == full:
                return new
            # keep the part: bl -> the same part of the new register
            part = {"l": 0, "h": 1, "x": 2}
            if len(r) == 2 and r[1] in "lh" and new in ("eax", "ebx", "ecx", "edx"):
                return new[1] + r[1]
            if r in ("si", "di", "bp"):
                return new[1:]
            return r
        return r
    return [Insn(i.mn, re.sub(r"\b(e?[abcd]x|[abcd][lh]|e?[sd]i|e?bp)\b", sub, i.ops), i.off, i.size) for i in insns]


def d_reg_swap(d: Diff, src: str):
    if d.ratio >= 0.999 or d.ratio_noreg < 0.9 or d.ratio_noreg - d.ratio < 0.04:
        return None
    # which exchange of two callee-saved registers lifts the match most
    a = [norm(x) for x in d.target]
    best, pair = d.ratio, None
    regs = ("ebx", "esi", "edi", "ebp", "eax", "ecx", "edx")
    for x in range(len(regs)):
        for y in range(x + 1, len(regs)):
            if regs[x] not in SAVED and regs[y] not in SAVED:
                continue
            mine = _rename(d.mine, {regs[x]: regs[y], regs[y]: regs[x]})
            r = difflib.SequenceMatcher(None, a, [norm(i) for i in mine], autojunk=False).ratio()
            if r > best + 0.01:
                best, pair = r, (regs[x], regs[y])
    if not pair:
        return None
    return Finding(8, "reg-swap", f"{pair[0]} and {pair[1]} exchanged (match {d.ratio:.2f} -> {best:.2f} with them swapped)",
                   "change the use weights: an inline bool helper for the tail (`if (!Buy(n)) return false;`), a named "
                   "local for a call's argument, the value read through the object it belongs to",
                   ["r_bool_helper", "r_unnest_call", "r_nest_call", "r_hoist_arg", "r_inline_local", "r_pull_local",
                    "r_getter"], 2.0 + 4 * (best - d.ratio))


def _const_fmul(insns):
    return count(insns, lambda i: i.mn in ("fmul", "fdiv", "fadd", "fsub") and "[ADDR]" in norm(i))


def d_const_fold(d: Diff, src: str):
    tc, mc = _const_fmul(d.target), _const_fmul(d.mine)
    if tc == mc or not re.search(r"\d\.\d*f?|DAT_", src):
        return None
    if tc > mc:
        return Finding(9, "const-fold", f"the game multiplies by constants {tc} times, this build {mc}: two constants folded here",
                       "the first product in a local of its own (`float r = x * k1;` then `r * k2`), or a constant the "
                       "compiler cannot see", ["r_split_fold", "r_named_constant", "r_regroup"], 2.5)
    return Finding(9, "const-fold", f"this build multiplies by constants {mc} times, the game {tc}: the game folds them",
                   "both constants in one expression (`x * k1 * k2`), literals not `extern` constants",
                   ["r_join_fold", "r_inline_local", "r_literal_constant"], 2.5)


def _setcc(insns):
    s = count(insns, lambda i: bool(SETCC.match(i.mn)))
    sbb = count(insns, lambda i: i.mn == "sbb")
    return s, sbb


def d_setcc(d: Diff, src: str):
    ts, tsb = _setcc(d.target)
    ms, msb = _setcc(d.mine)
    if (ts, tsb) == (ms, msb):
        # two arms against one value: the same stores, from al in the game, as immediates here (or the reverse)
        tcmp = count(d.target, lambda i: i.mn == "cmp" and re.match(r"^[abcd]l, [abcd]l$", i.ops) is not None)
        mcmp = count(d.mine, lambda i: i.mn == "cmp" and re.match(r"^[abcd]l, [abcd]l$", i.ops) is not None)
        ttest = count(d.target, lambda i: i.mn == "test" and re.match(r"^([abcd]l), \1$", i.ops) is not None)
        mtest = count(d.mine, lambda i: i.mn == "test" and re.match(r"^([abcd]l), \1$", i.ops) is not None)
        if tcmp > mcmp and mtest > ttest:
            return Finding(10, "setcc", "the game compares two byte registers (`cmp bl, al`) where this build tests one "
                           "(`test bl, bl`): a value chosen by two arms", "two arms that each store the same targets "
                           "(`if (c) { a = 1; b = 1; } else { a = 0; b = 0; }`) against one local stored once",
                           ["r_arms_store", "r_ternary_value"], 2.5)
        return None
    if ts > ms:
        return Finding(10, "setcc", f"the game makes a 0/1 value with setcc ({ts} against {ms}; sbb {tsb} against {msb})",
                       "`if (a < b) return true; return false;` (setb/seta) or a bool kept in a local, not `return a < b;`"
                       " (sbb/neg) or jumps", ["r_bool_return", "r_ternary_return", "r_invert_ternary", "r_call_arms"], 2.0)
    if tsb > msb:
        return Finding(10, "setcc", f"the game computes the value branch-free with sbb/neg ({tsb} against {msb})",
                       "`return a < b;` / `f(c ? 2 : 1)` written as one expression", ["r_bool_return", "r_ternary_return",
                                                                                      "r_call_arms"], 2.0)
    return Finding(10, "setcc", f"this build makes a 0/1 value with setcc/sbb ({ms}/{msb}) where the game jumps ({ts}/{tsb})",
                   "`if`/`else` or one call per arm instead of `?:` or a compared value",
                   ["r_ternary_return", "r_call_arms", "r_bool_return", "r_invert_ternary"], 1.5)


_SIB = re.compile(r"\[(e[a-z]{2}) \+ (e[a-z]{2})((?: [+-] (?:0x[0-9a-f]+|\d+))?)\]")


def _loads_exchanged(t: list, m: list) -> int:
    """Pairs of loads in one window where the game and this build fill the same two registers from the same
    two places, the other way round (`mov ecx, [esi + 0xe0]; mov edi, [esi + 0xd4]` against the reverse)."""
    def dst(i):
        return i.ops.split(",")[0].strip() if i.mn in ("mov", "movzx", "movsx") and "," in i.ops else ""
    n = 0
    for k in range(len(t)):
        for l in range(k + 1, len(t)):
            a, b, x, y = t[k], t[l], m[k], m[l]
            if not (dst(a) and dst(b) and mem_of(a) and mem_of(b)) or mem_of(a) == mem_of(b):
                continue
            if (dst(a), dst(b)) == (dst(x), dst(y)) and (mem_of(a), mem_of(b)) == (mem_of(y), mem_of(x)):
                n += 1
    return n


def d_operand_order(d: Diff, src: str):
    """Same instructions, the operands taken in the other order: an `[r1 + r2]` address written `[r2 + r1]`,
    or two loads exchanged. Both follow the function's count of temporaries, not the expression."""
    sib, swapped, example = 0, 0, ""
    for tag, i1, i2, j1, j2 in d.ops:
        if tag != "replace" or i2 - i1 != j2 - j1:
            continue
        t, m = d.target[i1:i2], d.mine[j1:j2]
        for a, b in zip(t, m):
            ma, mb = _SIB.search(a.ops), _SIB.search(b.ops)
            if a.mn == b.mn and ma and mb and ma.group(1) != ma.group(2) and \
                    (ma.group(1), ma.group(2), ma.group(3)) == (mb.group(2), mb.group(1), mb.group(3)) and \
                    a.ops.replace(ma.group(0), "[]") == b.ops.replace(mb.group(0), "[]"):
                sib += 1
                example = example or f"game `{a}`, this build `{b}`"
        swapped += _loads_exchanged(t, m)
    if sib:
        return Finding(11, "operand-order", f"{sib} address(es) with base and index the other way round ({example})",
                       "`T* self = this;` first and every member reached as `self->` (steps the hidden temporary "
                       "count by 2 or 3), else the tested field in a local (`int a = e[i].a; if (a == 4)`) or a "
                       "non-const local for a constant (each steps it by 1), alone or in pairs",
                       ["r_self_this", "r_local_for_condition", "r_pull_local"], 3.5)
    if swapped:
        return Finding(11, "operand-order", f"{swapped} pair(s) of loads exchanged between the same two registers",
                       "`T* self = this;` with **every** member access through it (it re-ranks which member goes into "
                       "the accumulator; 0x005A7330), or the sum's operands the other way round",
                       ["r_self_this", "r_swap_operands", "r_regroup"], 2.5)
    return None


def _member_stores(insns) -> list:
    """(index, offset) of each store into an object (not the stack, not a global, not a vtable), in order."""
    return [(k, _mem_key(i)) for k, i in enumerate(insns)
            if is_store(i) and _mem_key(i) is not None and "[ADDR]" not in norm(i) and not norm(i).endswith(", ADDR")]


def _moved_across_stores(d: Diff):
    """A call's set-up (a block with a push, lea or call) that is in both, but with another number of member
    stores before it (`push ebx; lea ecx, [esi + 0x14c]` above stores the game makes first; a load moved
    across a store is shape 6): [(target index, mine index)]."""
    gone, came = [], []
    for tag, i1, i2, j1, j2 in d.ops:
        if tag in ("delete", "replace") and i2 > i1:
            gone.append((i1, sorted(norm(x) for x in d.target[i1:i2])))
        if tag in ("insert", "replace") and j2 > j1:
            came.append((j1, sorted(norm(x) for x in d.mine[j1:j2])))
    ts, ms = _member_stores(d.target), _member_stores(d.mine)
    out = []
    for i, a in gone:
        for j, b in came:
            if a == b and any(x.split(" ")[0] in ("push", "lea", "call") for x in a) and \
                    sum(1 for k, _o in ts if k < i) != sum(1 for k, _o in ms if k < j):
                out.append((i, j))
    return out


def _is_constructor(d: Diff, src: str) -> bool:
    """The function under test is Class::Class, or the game's code stores a vtable at [this]."""
    try:
        masked = P.mask_strings(src)
        fn = P.focus_function(src, masked)
        if fn is not None and fn.cls and fn.short == fn.cls.split("::")[-1]:
            return True
    except Exception:
        pass
    return any(i.mn == "mov" and re.fullmatch(r"dword ptr \[e(?:[sd]i|bx|bp|ax|cx|dx)\], ADDR", _addr(i.ops))
               for i in d.target)


def d_store_order(d: Diff, src: str):
    """The same member stores in another order, or a call's set-up moved across them. In a constructor the
    rebuild groups the stores of one register value (zeros in EDI, a value in ECX that is needed for the next
    call's `this`) ahead of the odd one, and sets up the next call above stores the game makes first."""
    ts, ms = _member_stores(d.target), _member_stores(d.mine)
    t, m = [o for _k, o in ts], [o for _k, o in ms]
    common = set(t) & set(m)
    tf, mf = [o for o in t if o in common], [o for o in m if o in common]
    hint = []

    def add(*offs):
        for o in offs:
            if o is not None and o not in hint:
                hint.append(o)
    ctor = _is_constructor(d, src)
    where = " in a constructor" if ctor else ""
    k = next((i for i, (a, b) in enumerate(zip(tf, mf)) if a != b), None)
    if len(common) >= 2 and k is not None:
        add(tf[k - 1] if k else None, tf[k], mf[k], tf[k + 1] if k + 1 < len(tf) else None, tf[k - 2] if k > 1 else None)
        ev = (f"the member stores in another order{where}: game +" + ",+".join("%X" % o for o in tf[max(0, k - 1):k + 4])
              + "; this build +" + ",+".join("%X" % o for o in mf[max(0, k - 1):k + 4]) + f" (from store {k + 1} of {len(tf)})")
    else:
        moved = _moved_across_stores(d)
        if not moved:
            return None
        i, j = moved[0]
        before_t = [o for k, o in ts if k < i]
        after_t = [o for k, o in ts if k >= i]
        before_m = [o for k, o in ms if k < j]
        add(before_t[-1] if before_t else None, after_t[0] if after_t else None,
            before_m[-1] if before_m else None, before_t[-2] if len(before_t) > 1 else None)
        ev = (f"`{d.target[i]}` .. set up after {len(before_t)} member stores in the game, after {len(before_m)} "
              f"here{where} (game: after +" + ("%X" % before_t[-1] if before_t else "none") + ")")
    return Finding(12, "store-order", ev, "one store through a named reference or pointer local "
                   "(`int& r = m_Field48; r = 7;`), at the first store out of place or the one before it; or "
                   "neighbouring members as one struct set through its own inline `Set()`",
                   ["r_store_via_ref", "r_store_struct", "r_swap_statements"], 3.0 if ctor else 1.5, tuple(hint))


DETECTORS = [d_bool_result, d_exit_order, d_store_run, d_ftol, d_global, d_hoisted_load, d_list_search, d_reg_swap,
             d_const_fold, d_setcc, d_operand_order, d_store_order]


def diagnose(target, mine, src: str = "") -> list:
    """Every shape the two disassemblies show, the surest first."""
    d = compare(target, mine)
    out = []
    for f in DETECTORS:
        try:
            r = f(d, src)
        except Exception:
            r = None
        if r:
            out.append(r)
    out.sort(key=lambda f: -f.weight)
    return out


# ---------------------------------------------------------------- the moves, and the permuter's use of them

_CONST_DECL = re.compile(r'^[ \t]*extern[ \t]+(?:"C"[ \t]+)?(?:const[ \t]+)?(float|double)[ \t]+(?:const[ \t]+)?'
                         r'(DAT_([0-9A-Fa-f]{8}))[ \t]*;[^\n]*\n?', re.M)


def literal_move(read):
    """A move that writes an address-named float constant as its literal, the value read from the game at that
    address (read(va, n) -> bytes). "A float constant loaded from data after the other operand: a literal, not
    an extern DAT_" (0x004B8B70), and a literal is what cl folds (0x0058AE70)."""
    import struct

    def r_literal_constant(code, masked, rng):
        try:
            ds = [m for m in _CONST_DECL.finditer(code) if masked[m.start():m.start() + 6] == code[m.start():m.start() + 6]]
            ds = [m for m in ds if re.search(r"(?<!&)\b%s\b" % m.group(2), masked[m.end():])]
            if not ds:
                return None
            m = rng.choice(ds)
            raw = read(int(m.group(3), 16), 4 if m.group(1) == "float" else 8)
            if m.group(1) == "float":
                v = struct.unpack("<f", raw)[0]
                lit = repr(float(struct.unpack("<f", struct.pack("<f", v))[0]))
                for digits in range(6, 10):
                    s = "%.*g" % (digits, v)
                    if struct.pack("<f", float(s)) == raw:
                        lit = s
                        break
                lit = (lit if ("." in lit or "e" in lit) else lit + ".0") + "f"
            else:
                lit = repr(struct.unpack("<d", raw)[0])
            new = code[:m.start()] + code[m.end():]
            return re.sub(r"(?<![\w&])%s\b" % m.group(2), lit, new)
        except Exception:
            return None
    return r_literal_constant


def move_table() -> dict:
    return {f.__name__: f for f in P.REWRITES + P.DOCTOR_REWRITES}


def suggested_moves(findings: list) -> list:
    """(move, weight) for every move the findings name, best first; a move named twice adds up."""
    table, w = move_table(), {}
    for f in findings:
        for k, name in enumerate(f.moves):
            if name in table:
                w[name] = w.get(name, 0.0) + f.weight / (1 + 0.5 * k)
    return sorted(((table[n], x) for n, x in w.items()), key=lambda p: -p[1])


def check_result(path: Path, match: str = "", flags: str = ""):
    """(target bytes, mine bytes with the checked addresses taken as the game's, result) through agent.check."""
    if not (P.ROOT / "portal" / "agent.py").exists():
        P.add_project_paths(path.resolve().parent)
    import agent
    ok, r, t, _text = agent.check(path, match, flags)
    target = agent.image(t["bin"]).read(t["fva_int"], int(t["size"]))
    return target, mine_bytes(r, target), r, ok


def mine_bytes(r: dict, target: bytes, kinds=("linked", "reloc")) -> bytes:
    """The rebuild's bytes with the addresses the check tied taken as the game's (so they compare alike)."""
    mine = bytearray(bytes.fromhex(r.get("compiled_hex") or ""))
    for dd in r.get("diff_details") or []:
        if dd.get("status") in kinds and dd["idx"] < len(mine) and dd["idx"] < len(target):
            mine[dd["idx"]] = target[dd["idx"]]
    return bytes(mine)


def treat(sc, head: str, body: str, target: bytes, first_result: dict, extra=(), seeds: int = 4, budget: int = 60,
          deadline: float = None, log=None):
    """The doctor's own search, before any random walk: diagnose, apply each suggested move (a few seeds),
    diagnose the best results again and go one step further, up to `budget` checks. Returns
    (best score, best body, matched, the moves that were suggested, checks used)."""
    import time
    if first_result is None:
        sc.score(head + body, 0)
        first_result = sc.last.get(0)
    results = {body: first_result}
    best_body = body
    best = _score_of(first_result, target)
    frontier, expanded, used, named = [body], set(), 0, []
    while frontier and used < budget and (deadline is None or time.time() < deadline):
        cur = frontier.pop(0)
        if cur in expanded:
            continue
        expanded.add(cur)
        r = results.get(cur)
        if not r or not r.get("ok"):
            continue
        findings = diagnose(target, mine_bytes(r, target), cur)
        moves = suggested_moves(findings)
        if any(f.shape == 9 for f in findings):
            moves = [(m, 3.0) for m in extra] + moves
        for f in findings:
            if f.name not in named:
                named.append(f.name)
                if log:
                    log(str(f))
        hints = {}
        for f in findings:
            for name in f.moves:
                hints.setdefault(name, []).extend(o for o in f.hint if o not in hints.get(name, []))
        tried = []
        for move, _w in moves:
            if used >= budget or (deadline is not None and time.time() > deadline):
                break
            cands = []
            for label, cand in candidates(move, cur, seeds, hints.get(move.__name__, ())):
                if cand and cand != cur and cand not in results and cand not in [c for _l, c in cands]:
                    cands.append((label, cand))
            cands = cands[:budget - used]
            if len(cands) > 1 and hasattr(sc, "score_many"):     # the variants of one move compile together
                got = [(s, good, sc.result_for(head + c)) for (s, good, _t), (_l, c)
                       in zip(sc.score_many([head + c for _l, c in cands]), cands)]
            else:
                got = []
                for _l, c in cands:
                    s, good = sc.score(head + c, 1)
                    got.append((s, good, sc.last.get(1)))
            for (label, cand), (s, good, r) in zip(cands, got):
                used += 1
                results[cand] = r
                if log:
                    log(f"  {move.__name__} ({label}): {s[0]} bytes in place, {s[1]:.0%} alike" + ("  MATCH" if good else ""))
                if good:
                    return s, cand, True, named, used, results[cand]
                if s[0] < 0:
                    continue
                tried.append((s, cand))
                if s > best:
                    best, best_body = s, cand
        # go on from the closest results: the surest by likeness (bytes in place jump about when code moves)
        tried.sort(key=lambda x: (x[0][1], x[0][0]), reverse=True)
        frontier = [c for _s, c in tried[:2]] + frontier
    return best, best_body, False, named, used, results.get(best_body)


def candidates(move, body: str, seeds: int = 4, prefer=(), most: int = 24) -> list:
    """[(label, text)]: every variant of a deterministic move (the steering moves: `self = this`, one per
    member store, those at the 'prefer' offsets first), else what 'seeds' random seeds of the move give."""
    if getattr(move, "variants", None):
        try:
            return [("variant %d" % (k + 1), v) for k, v in enumerate(move.variants(body, prefer)[:most])]
        except Exception:
            return []
    out = []
    for seed in range(seeds):
        try:
            out.append(("seed %d" % seed, move(body, P.mask_strings(body), random.Random(seed))))
        except Exception:
            pass
    return out


def favoured_for(target: bytes, body: str, result: dict, extra=()) -> list:
    """(move, weight) pairs for the permuter's walk from the diff of one checked text; [] when nothing is seen."""
    if not result or not result.get("ok"):
        return []
    findings = diagnose(target, mine_bytes(result, target), body)
    moves = suggested_moves(findings)
    if any(f.shape == 9 for f in findings):
        moves = [(m, 3.0) for m in extra] + moves
    return moves


def extra_moves(sc) -> list:
    """Moves that need the game's bytes (the value of a named constant)."""
    img = sc.agent.image(sc.bin)
    return [literal_move(img.read)]


def _score_of(r: dict, target: bytes) -> tuple:
    if not r or not r.get("ok"):
        return (-1, 0.0, 0)
    mine = mine_bytes(r, target, ("linked",))           # as permute.Scorer counts it
    alike = difflib.SequenceMatcher(None, target, mine, autojunk=False).ratio()
    return (int(r.get("matched_bytes", 0)), round(alike, 4), -abs(len(mine) - len(target)))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("file")
    ap.add_argument("--match", default="")
    ap.add_argument("--flags", default="")
    ap.add_argument("--apply", action="store_true", help="try the suggested moves (a few seeds each) and keep the best")
    ap.add_argument("--seeds", type=int, default=4, help="tries per suggested move with --apply")
    ap.add_argument("--budget", type=int, default=60, help="checks to spend with --apply")
    a = ap.parse_args()
    path = Path(a.file).resolve()
    target, mine, r, ok = check_result(path, a.match, a.flags)
    if not r.get("ok"):
        print("It does not compile; fix that first (python portal/agent.py check).")
        return 1
    print(f"{path.name}: {r.get('matched_bytes')}/{r.get('total_bytes')} bytes in place")
    if ok:
        print("Already a MATCH.")
        return 0
    head, body = P.split_header(path.read_text(encoding="utf-8"))
    findings = diagnose(target, mine, body)
    if not findings:
        print("No known shape in this diff; try the permuter.")
        return 2
    for f in findings:
        print(f)
    if not a.apply:
        return 2
    sc = P.Scorer(path, a.match, a.flags)
    P.FOCUS[:] = [x for x in (re.sub(r"^[?_]+|@.*$", "", a.match), "sub_%08X" % sc.va) if x]
    s, cand, good, _named, used, _r = treat(sc, head, body, target, r, extra=extra_moves(sc), seeds=a.seeds,
                                           budget=a.budget, log=print)
    out = path.with_name(path.stem + ".doctor.cpp")
    if cand != body:
        out.write_text(head + cand, encoding="utf-8")
    if good:
        print(f"MATCH after {used} checks: {out}")
        return 0
    print(f"best {s[0]}/{len(target)} after {used} checks" + (f": {out.name}" if cand != body else " (no move helped)"))
    return 2


if __name__ == "__main__":
    sys.exit(main())
