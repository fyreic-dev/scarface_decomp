#!/usr/bin/env python3
"""
The starter census: how far the starter `agent.py packet` writes gets on each open PC function, and what
stops it first. Every starter fix is judged by its numbers (issue #435, section 2).

    python portal/scripts/starter_census.py --sample 300 --seed 1 --out work/census.tsv   # the fixed sample
    python portal/scripts/starter_census.py --out work/census_all.tsv                     # every open function
    python portal/scripts/starter_census.py --list addrs.txt --out work/census.tsv        # your own list
    python portal/scripts/starter_census.py work/census.tsv --summary                     # bytes blocked by class
    python portal/scripts/starter_census.py work/census.tsv --compare reports/census/starter_census_sample300_2026-12-15.tsv

For each function it builds the starter the way `agent.py packet` does (every reading of
disasm_synth.synthesize_all, each checked on every flag row the function has, the best kept), but in one
process and with the readings of many functions compiled together through agent.check_many, the code
`agent.py check-many` uses (about 2 s a function instead of 13). It then compares the rebuild's instructions
with the game's and names the first block that differs, in the classes of the census table in
docs/COMPILER_NOTES.md ("The research swarm (15 December 2026)"):

    frame       stack layout: frame size, a frame against none, slot offsets, saved registers, aligned frame
    eh          exception frame: the game has one and the rebuild none, or another set-up or table
    float       float/x87
    missing     a missing or extra instruction
    compile     the starter does not compile
    structural  another branch shape or layout
    order       instruction order
    register    register choice
    other       width, setcc against a jump, call against jump, a wrong constant or callee
    switch      switch or jump table
    matched     the starter matches

`class_beyond_frame` is the class of the first difference once stack offsets, the frame size and the
frame's own pushes and pops are masked: what a frame fix would expose next (`none` when nothing would).

The default list is every open function below 0x00650000 in docs/map.json that the registry does not have.
--sample N takes N of them by a hash of the seed and the address, so a function keeps its place in the
sample while others are matched; --list FILE takes the first column of any file (a TSV this script wrote
included), which repeats a sample exactly. --out is written as it goes, and --resume carries on from it.
--raw FILE keeps each check's bytes (JSON lines) so --from-raw FILE can class them again without compiling.

The TSV columns: addr, size, matched (bytes in place), total, class, first_diff (offset in the game's
function), class_beyond_frame, flags (the row that won), subclass, detail (the first instructions of the
differing block, game | rebuild). "Bytes blocked" in the summary is size less matched.

It needs the compiler and binaries/Scarface.exe to build; --summary and --compare need neither. Nothing is
written outside --out, --raw and --starters, and nothing is recorded.
"""
from __future__ import annotations

import argparse
import collections
import difflib
import hashlib
import importlib.util
import json
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
for _p in (ROOT / "portal", ROOT / "portal" / "tools", HERE):
    if str(_p) not in sys.path:
        sys.path.insert(0, str(_p))

LIMIT = 0x00650000
BATCH = 12                    # functions per check_many call (their readings go through cl together)
COLUMNS = ["addr", "size", "matched", "total", "class", "first_diff", "class_beyond_frame", "flags",
           "subclass", "detail"]
CLASSES = [   # (key, the census table's label), in the table's order
    ("frame", "stack layout: frame size, a frame against none, slot offsets, saved registers, aligned frame"),
    ("eh", "exception frame: missing, or a different set-up or table"),
    ("float", "float/x87"),
    ("missing", "a missing or extra instruction"),
    ("compile", "the starter does not compile"),
    ("structural", "structural (branch shape or layout)"),
    ("order", "instruction order"),
    ("register", "register choice"),
    ("other", "other (width, setcc against jcc, call against jump, wrong constant or callee)"),
    ("switch", "switch or jump table"),
    ("matched", "matched by the starter"),
    ("none", "nothing beyond the frame (only in class_beyond_frame)"),
    ("error", "no starter (the tool failed; see detail)"),
]
LABEL = dict(CLASSES)


def doctor():
    """portal/scripts/doctor.py, the diff doctor (portal/doctor.py is the setup check): its disassembler,
    instruction tokens and mine_bytes are the ones this census uses."""
    if "diff_doctor" not in sys.modules:
        spec = importlib.util.spec_from_file_location("diff_doctor", HERE / "doctor.py")
        mod = importlib.util.module_from_spec(spec)
        sys.modules["diff_doctor"] = mod
        spec.loader.exec_module(mod)
    return sys.modules["diff_doctor"]


# --------------------------------------------------------------------------- #
# The first difference
# --------------------------------------------------------------------------- #

SAVED = ("ebx", "esi", "edi", "ebp")
_STACK = re.compile(r"\[([^\]]*\b(?:esp|ebp)\b[^\]]*)\]")
_NUM = re.compile(r"(?<![*\w])(0x[0-9a-f]+|\d+)(?![\w*])")
_ESP_SIZE = re.compile(r"^(sub|add) esp, (0x[0-9a-f]+|\d+)$")


def mask_stack(tok: str) -> str:
    """A token with the numbers inside [esp..]/[ebp..] and the size of `sub/add esp, N` left out."""
    tok = _STACK.sub(lambda m: "[" + _NUM.sub("N", m.group(1)) + "]", tok)
    return _ESP_SIZE.sub(r"\1 esp, N", tok)


def mask_numbers(tok: str) -> str:
    return re.sub(r"0x[0-9a-f]+|\b\d+\b", "N", tok)


def width_free(tok: str) -> str:
    """byte/word/dword and al/ax/eax alike: two tokens equal here differ only in width."""
    tok = re.sub(r"\b(byte|word|dword) ptr", "P", tok)
    tok = re.sub(r"\b(movzx|movsx)\b", "mov", tok)
    tok = re.sub(r"\b(?:e?([abcd])x|([abcd])l)\b", lambda m: "r" + (m.group(1) or m.group(2)), tok)
    return re.sub(r"\be?(si|di|bp)\b", r"r\1", tok)


def has_fs(insns) -> bool:
    return any("fs:" in i.ops for i in insns)


def framed(insns) -> bool:
    """A C++ exception frame: fs:[0] read in the prologue."""
    return has_fs(insns[:16])


def is_branch(D, i) -> bool:
    return i.mn in D.JCC or i.mn in ("jecxz", "loop") or \
        (i.mn == "jmp" and not i.ops.startswith(("dword", "[")) and not re.fullmatch(r"e[a-z]{2}", i.ops))


def is_x87(i) -> bool:
    return (i.mn.startswith("f") and i.mn != "fs") or "st(" in i.ops


def _prologue_insn(i) -> bool:
    return i.mn == "push" or "fs:" in i.ops or _ESP_SIZE.match(f"{i.mn} {i.ops}") is not None or \
        (i.mn, i.ops) == ("mov", "ebp, esp") or (i.mn == "and" and i.ops.startswith("esp,"))


def _epilogue_insn(i) -> bool:
    return i.mn == "pop" or (i.mn == "add" and i.ops.startswith("esp,")) or (i.mn, i.ops) == ("mov", "esp, ebp")


def frame_insn(insns, k: int) -> bool:
    """Part of the stack frame rather than the body. In the first block (up to the first jump, call or
    return): a saved register's first push when the function pops it again, the frame reserved (`sub esp, N`)
    or aligned, and a `push ecx` slot among the opening pushes. In an epilogue (pops and `add esp, N` up to a
    `ret` or a final jump): the same undone. An argument pushed from ESI in the body is not one."""
    i = insns[k]
    text = f"{i.mn} {i.ops}"
    if not (i.mn in ("push", "pop") and i.ops in SAVED + ("ecx",) or _ESP_SIZE.match(text)
            or text in ("mov ebp, esp", "mov esp, ebp") or text.startswith("and esp,")):
        return False
    if i.mn in ("push", "sub", "and") or text == "mov ebp, esp":
        if any(x.mn in ("call", "jmp") or x.mn.startswith(("j", "ret", "loop")) for x in insns[:k]):
            return False                                # past the first block
        if i.mn == "push" and i.ops == "ecx":
            return all(_prologue_insn(x) for x in insns[:k])
        if i.mn == "push":
            return not any(x.mn == "push" and x.ops == i.ops for x in insns[:k]) and \
                any(x.mn == "pop" and x.ops == i.ops for x in insns[k + 1:])
        return True
    for x in insns[k + 1:]:
        if x.mn.startswith("ret") or x.mn == "jmp":
            return True
        if not _epilogue_insn(x):
            return False
    return True


def _frame_sub(ins, ts, ms) -> str:
    """Which kind of stack-layout difference a block shows."""
    text = [f"{i.mn} {i.ops}" for i in ins]
    if any(t in ("mov ebp, esp", "mov esp, ebp") or t.startswith("and esp,") for t in text):
        return "aligned frame"
    ta = [f"{i.mn} {i.ops}" for i in ts if i.mn == "sub" and i.ops.startswith("esp,")]
    ma = [f"{i.mn} {i.ops}" for i in ms if i.mn == "sub" and i.ops.startswith("esp,")]
    tp = [i for i in ts if i.mn == "push" and i.ops == "ecx"]
    mp = [i for i in ms if i.mn == "push" and i.ops == "ecx"]
    if ta and ma:
        return "frame size" if ta[0] != ma[0] else "slot offsets"
    if bool(ta or tp) != bool(ma or mp):
        return "frame against none" if not (ta and mp or ma and tp) else "frame size"
    if all(i.mn in ("push", "pop") and i.ops in SAVED for i in ins):
        return "saved registers"
    return "slot offsets"


def _block(D, tag, i1, i2, j1, j2, T, M, ops, n):
    """(class, subclass) of the first differing block T[i1:i2] / M[j1:j2]."""
    ts, ms = T[i1:i2], M[j1:j2]
    ins = ts + ms
    head = T[i1:i1 + 3] + M[j1:j1 + 3]                  # where the block starts: what differs first
    tf, mf = framed(T), framed(M)
    if has_fs(head) or (tf != mf and i1 < 12):
        if tf and not mf:
            return "eh", "game has a frame, rebuild none"
        if mf and not tf:
            return "eh", "rebuild has a frame, game none"
        return "eh", "both framed, set-up differs"
    if any(i.mn == "jmp" and "*4" in i.ops for i in head) or any(i.mn == "db" for i in ts[:3]):
        return "switch", ""
    a, b = [D.norm(i) for i in ts], [D.norm(i) for i in ms]
    an, bn = [D.norm(i, False) for i in ts], [D.norm(i, False) for i in ms]
    # the stack frame: only slot offsets or the frame size differ, or frame instructions are what differs
    if tag == "replace" and len(a) == len(b) and [mask_stack(x) for x in a] == [mask_stack(x) for x in b]:
        return "frame", _frame_sub(ins, ts, ms)
    in_t = [frame_insn(T, k) for k in range(i1, i2)]
    in_m = [frame_insn(M, k) for k in range(j1, j2)]
    if any(in_t + in_m) and [mask_stack(x) for x, f in zip(a, in_t) if not f] == \
            [mask_stack(x) for x, f in zip(b, in_m) if not f]:      # all that differs is the frame's own
        return "frame", _frame_sub(ins, ts, ms)
    if tag == "replace" and an == bn:
        return "register", ""
    if tag == "replace" and (in_t[:1] == [True] or in_m[:1] == [True]):   # the block opens with the frame
        ft, fm = ts[:1] if in_t[:1] == [True] else [], ms[:1] if in_m[:1] == [True] else []
        return "frame", _frame_sub(ft + fm, ft, fm)
    if any(is_x87(i) for i in head) or \
            (any(i.mn == "call" for i in head) and any(is_x87(x) for x in T[max(0, i1 - 2):i1 + 2])):
        return "float", ""
    tm, mm = {i.mn for i in ts}, {i.mn for i in ms}
    tj = any(i.mn == "jmp" and not i.ops.startswith(("dword", "[")) for i in ts)
    mj = any(i.mn == "jmp" and not i.ops.startswith(("dword", "[")) for i in ms)
    if (tj and "call" in mm and not mj) or (mj and "call" in tm and not tj):
        return "other", "call against jump"
    strip = [width_free(x) for x in a]
    if tag == "replace" and strip == [width_free(x) for x in b] and a != b:
        return "other", "width"
    conds = [i for i in ins if i.mn in D.JCC or i.mn.startswith("set") or i.mn in ("sbb", "neg")]
    if tag == "replace" and conds and len(ts) <= 4 and len(ms) <= 4 and \
            any(i.mn.startswith("set") or i.mn == "sbb" for i in ins) and \
            all(i.mn in D.JCC or i.mn.startswith("set") or i.mn in ("test", "cmp", "jmp", "xor", "mov", "movzx",
                                                                     "sbb", "neg", "and", "dec", "inc")
                for i in ins):
        return "other", "setcc against a jump"
    if tag == "replace" and sorted(a) == sorted(b):
        return "order", ""
    for k in range(2, 16):                              # the same instructions a little further on
        if i1 + k > len(T) or j1 + k > len(M):
            break
        if collections.Counter(D.norm(x) for x in T[i1:i1 + k]) == collections.Counter(D.norm(x) for x in M[j1:j1 + k]):
            return "order", ""
    if tag in ("delete", "insert"):                     # what is missing here turns up just after
        moved = a if tag == "delete" else b
        for t2, x1, x2, y1, y2 in ops[n + 1:n + 5]:
            if t2 == "equal":
                continue
            other = [D.norm(i) for i in (M[y1:y2] if tag == "delete" else T[x1:x2])]
            if moved and all(m in other for m in moved):
                return "order", ""
    if tag == "replace" and sorted(an) == sorted(bn):
        return "register", ""
    if tag == "replace" and len(a) == len(b) and [mask_numbers(x) for x in an] == [mask_numbers(x) for x in bn]:
        return "other", "constant"
    if tag in ("delete", "insert") and max(i2 - i1, j2 - j1) <= 3:
        return "missing", ""
    if tag == "replace" and len(ts) <= 3 and len(ms) <= 3 and len(ts) != len(ms):
        return "missing", ""
    return "structural", ""


def first_difference(target: bytes, mine: bytes, beyond_frame: bool = False, notes=()) -> tuple:
    """(class, subclass, offset in the game's function or None, detail) for the first block of instructions
    that differs. `mine` has the addresses the check tied already taken as the game's (doctor.mine_bytes).
    beyond_frame: stack offsets, the frame size and the frame's own pushes and pops are not differences.
    notes: the check's notes; one that says the exception frame's table differs names an untied handler."""
    D = doctor()
    T, M = D.disasm(target), D.disasm(mine)
    tok = (lambda i: mask_stack(D.norm(i))) if beyond_frame else D.norm
    a, b = [tok(i) for i in T], [tok(i) for i in M]
    # the exception handler's address: the game's `push <stub>` against the rebuild's own, untied stub
    handler = set()                                     # indexes in T of addresses the check left untied
    if framed(T) and framed(M):
        for k in range(min(4, len(a), len(b))):
            if T[k].mn == "push" == M[k].mn and a[k] == "push ADDR" and re.fullmatch(r"push (0x[0-9a-f]+|\d+|ADDR)", b[k]):
                b[k] = a[k]
                handler.add(k)
    # an address inside the function (a switch's jump or index table) the check leaves untied: the
    # rebuild's operand has no displacement where the game's has the table's address
    ops = difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
    untied = 0
    for tag, i1, i2, j1, j2 in ops:
        if tag == "replace" and i2 - i1 == j2 - j1:
            for i, j in zip(range(i1, i2), range(j1, j2)):
                if " + ADDR]" in a[i] and a[i].replace(" + ADDR]", "]") == b[j]:
                    b[j] = a[i]
                    handler.add(i)
                    untied += 1
    if untied:
        ops = difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes()
    table = next((x for x in notes if "exception frame differs" in x or "unwind state" in x), "")

    def detail(ts, ms):
        return (" ; ".join(map(str, ts[:3])) or "-") + " | " + (" ; ".join(map(str, ms[:3])) or "-")

    for n, (tag, i1, i2, j1, j2) in enumerate(ops):
        if tag == "equal":
            for k, (x, y) in enumerate(zip(T[i1:i2], M[j1:j2])):
                if is_branch(D, x) or target[x.off:x.off + x.size] == mine[y.off:y.off + y.size]:
                    continue
                if i1 + k in handler:
                    if table and not beyond_frame and i1 + k < 4:
                        return "eh", "both framed, table differs", x.off, table[:140]
                    continue
                if beyond_frame and ("esp" in x.ops or "ebp" in x.ops):
                    continue
                if x.mn == "call" or "ADDR" in D.norm(x) or re.search(r"0x[0-9a-f]{5,}", x.ops):
                    return "other", "callee or address", x.off, detail([x], [y])
                if "esp" in x.ops or "ebp" in x.ops:
                    return "frame", "slot offsets", x.off, detail([x], [y])
                return "other", "encoding", x.off, detail([x], [y])
            continue
        ts, ms = T[i1:i2], M[j1:j2]
        if beyond_frame and all(frame_insn(T, k) for k in range(i1, i2)) and all(frame_insn(M, k) for k in range(j1, j2)):
            continue
        off = ts[0].off if ts else (T[i1].off if i1 < len(T) else len(target))
        cls, sub = _block(D, tag, i1, i2, j1, j2, T, M, ops, n)
        return cls, sub, off, detail(ts, ms)
    if len(target) != len(mine):
        return "other", "jump form", None, f"same instructions, {len(target)} bytes against {len(mine)}"
    if beyond_frame:
        return "none", "", None, "nothing differs beyond the frame"
    return "other", "addresses only", None, "same instructions; an address or a jump target differs"


def classify(rec: dict, target: bytes) -> dict:
    """One TSV row from one check record (see build): the class of the first difference and beyond the frame."""
    size = int(rec.get("size") or len(target))
    row = {"addr": rec["addr"], "size": size, "matched": int(rec.get("matched") or 0),
           "total": int(rec.get("total") or size), "flags": rec.get("flags") or "", "first_diff": "",
           "subclass": "", "detail": ""}
    if rec.get("error"):
        row.update({"class": "error", "class_beyond_frame": "error", "detail": rec["error"][:140]})
    elif not rec.get("ok"):
        row.update({"class": "compile", "class_beyond_frame": "compile",
                    "detail": (rec.get("compiler_error") or "")[:140]})
    elif rec.get("verdict"):
        row.update({"class": "matched", "class_beyond_frame": "matched", "matched": size})
    elif rec.get("exact"):
        row.update({"class": "other", "class_beyond_frame": "other", "subclass": "bytes match, not accepted",
                    "detail": "; ".join(rec.get("notes") or [])[:140]})
    else:
        mine = bytes.fromhex(rec.get("mine_hex") or "")
        cls, sub, off, det = first_difference(target, mine, notes=rec.get("notes") or ())
        cls2, _sub2, _off2, _det2 = first_difference(target, mine, beyond_frame=True, notes=rec.get("notes") or ())
        row.update({"class": cls, "subclass": sub, "class_beyond_frame": cls2, "detail": det,
                    "first_diff": "" if off is None else f"+0x{off:X}"})
    row["detail"] = re.sub(r"\s+", " ", row["detail"]).strip()
    return row


# --------------------------------------------------------------------------- #
# The list, and building the starters
# --------------------------------------------------------------------------- #

def open_functions(map_path: Path = ROOT / "docs" / "map.json", limit: int = LIMIT, done=()) -> list:
    """[(va, size)] of every PC function below `limit` that docs/map.json marks open and `done` lacks."""
    pc = json.loads(map_path.read_text(encoding="utf-8"))["bins"]["pc"]
    va, out = pc["start"], []
    for d, s, m in zip(pc["d"], pc["s"], pc["m"]):
        va += d
        if va < limit and m == "0" and f"pc:0x{va:08X}" not in done:
            out.append((va, s))
    return out


def sample(funcs: list, n: int, seed: int) -> list:
    """n of them, by a hash of the seed and the address (a function's rank does not depend on the others),
    in address order."""
    ranked = sorted(funcs, key=lambda f: hashlib.sha1(f"{seed}:{f[0]:08X}".encode()).hexdigest())
    return sorted(ranked[:n])


def read_list(path: Path) -> list:
    """The addresses in the first column of a file: a plain list, or a TSV this script wrote."""
    out = []
    for line in path.read_text(encoding="utf-8").splitlines():
        m = re.match(r"\s*(?:pc:)?(0x[0-9A-Fa-f]{1,8}|[0-9A-Fa-f]{8})\b", line)
        if m:
            out.append(int(m.group(1), 16))
    return out


def readings(agent, va: int) -> list:
    """The starter's readings, as agent.best_starter makes them (disasm_synth.synthesize_all, else the one)."""
    import decompme as DME
    from disasm_synth import disassemble, synthesize_all, synthesize_cpp
    t = agent.find("pc", va)
    img = agent.image("pc")
    tb = img.read(va, int(t["size"]))
    try:
        relocs = DME.find_relocations(tb, va, img)
    except Exception:
        relocs = None
    lines = disassemble(tb)
    symbol, label = t.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}"
    try:
        rd = synthesize_all(symbol, label, tb, lines, relocs=relocs)
    except Exception:
        rd = []
    return (rd or [synthesize_cpp(symbol, label, tb, lines, relocs=relocs)]), tb


def build(addrs: list, jobs: int = 1, batch: int = BATCH, starters: Path = None, log=None):
    """Check every function's starter readings in batches; yield (record, target bytes) per function, in
    order. The record keeps what classify() and --from-raw need: the best reading's check result."""
    sys.path.insert(0, str(ROOT / "portal"))
    import agent
    D = doctor()
    for at in range(0, len(addrs), batch):
        chunk, items, owner, info = addrs[at:at + batch], [], [], {}
        t0 = time.time()
        for va in chunk:
            try:
                rd, tb = readings(agent, va)
            except BaseException as e:                  # agent exits on an unknown address
                info[va] = (None, None, f"starter: {e!r}")
                continue
            info[va] = (rd, tb, "")
            for k, code in enumerate(rd):
                items.append((f"pc_{va:08X}.r{k}", f"// bin: pc\n// va: 0x{va:08X}\n\n{code.rstrip()}\n"))
                owner.append((va, k))
        best = {}
        for (va, k), (ok, r, _t, _text) in zip(owner, agent.check_many(items, jobs=jobs) if items else []):
            score = 10 ** 9 if ok else (r.get("matched_bytes", -1) if r.get("ok") else -1)
            if va not in best or score > best[va][0]:   # ties go to the first reading, as in packet
                best[va] = (score, k, ok, r)
        for va in chunk:
            rd, tb, err = info[va]
            rec = {"addr": f"0x{va:08X}", "size": len(tb) if tb else 0}
            if err or va not in best:
                rec["error"] = err or "no reading was checked"
                yield rec, tb or b""
                continue
            _score, k, ok, r = best[va]
            rec.update(reading=k, readings=len(rd), ok=bool(r.get("ok")), verdict=bool(ok),
                       exact=bool(r.get("is_exact")), matched=r.get("matched_bytes") or 0,
                       total=r.get("total_bytes") or len(tb), flags=r.get("flags") or "",
                       notes=[x for x in (r.get("notes") or []) + (r.get("reloc_mismatch") or [])
                              if "exception frame" in x or "unwind" in x])
            if r.get("ok"):
                rec["mine_hex"] = D.mine_bytes(r, tb).hex()
            else:
                rec["compiler_error"] = _first_error(r)
            if starters:
                starters.mkdir(parents=True, exist_ok=True)
                (starters / f"pc_{va:08X}.cpp").write_text(
                    f"// bin: pc\n// va: 0x{va:08X}\n// what: \n// tool: \n\n{rd[k].rstrip()}\n", encoding="utf-8")
            yield rec, tb
        if log:
            log(f"{at + len(chunk)}/{len(addrs)}: {len(chunk)} functions, {len(items)} readings, "
                f"{time.time() - t0:.0f} s")


def _first_error(r: dict) -> str:
    text = str(r.get("compiler_error") or r.get("error") or "")
    for line in text.splitlines():
        if re.search(r"error C\d+", line):
            return re.sub(r"^.*?\((\d+)\)", r"line \1", line.strip())
    return text.strip().splitlines()[0] if text.strip() else "did not compile"


# --------------------------------------------------------------------------- #
# The TSV, the summary and comparing two runs
# --------------------------------------------------------------------------- #

def tsv_line(row: dict) -> str:
    return "\t".join(str(row.get(c, "")).replace("\t", " ") for c in COLUMNS)


def write_tsv(path: Path, rows: list) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\t".join(COLUMNS) + "\n" + "".join(tsv_line(r) + "\n" for r in rows), encoding="utf-8")


def read_tsv(path: Path) -> list:
    lines = path.read_text(encoding="utf-8").splitlines()
    head = lines[0].split("\t")
    rows = []
    for line in lines[1:]:
        if not line.strip():
            continue
        row = dict(zip(head, line.split("\t")))
        for k in ("size", "matched", "total"):
            row[k] = int(row.get(k) or 0)
        rows.append(row)
    return rows


def blocked(row: dict) -> int:
    return max(0, int(row["size"]) - int(row["matched"]))


def _table(rows: list, key: str) -> list:
    n, b = collections.Counter(), collections.Counter()
    for r in rows:
        n[r[key]] += 1
        b[r[key]] += blocked(r)
    total = sum(b.values()) or 1
    order = sorted(n, key=lambda c: (-b[c], c))
    out = ["| Class | Functions | Bytes blocked | Share |", "| :--- | ---: | ---: | ---: |"]
    for c in order:
        out.append(f"| {LABEL.get(c, c)} | {n[c]:,} | {b[c]:,} | {100.0 * b[c] / total:.1f}% |")
    out.append(f"| **total** | {sum(n.values()):,} | {sum(b.values()):,} | |")
    return out


def summary(rows: list) -> str:
    """The census table (bytes blocked by the class of the first difference), the same beyond the frame,
    and the subclasses of the two biggest classes."""
    size = sum(r["size"] for r in rows)
    placed = sum(min(r["matched"], r["size"]) for r in rows)
    matched = sum(1 for r in rows if r["class"] == "matched")
    out = [f"{len(rows):,} functions, {size:,} bytes; the starters put {placed:,} in place "
           f"({100.0 * placed / (size or 1):.1f}%), {matched} match.", "",
           "First difference:", ""] + _table(rows, "class")
    out += ["", "First difference beyond the frame (stack offsets, frame size, saved registers masked):", ""]
    out += _table(rows, "class_beyond_frame")
    subs = [r for r in rows if r["class"] in ("frame", "eh", "other") and r.get("subclass")]
    if subs:
        n, b = collections.Counter(), collections.Counter()
        for r in subs:
            n[(r["class"], r["subclass"])] += 1
            b[(r["class"], r["subclass"])] += blocked(r)
        out += ["", "| Subclass | Functions | Bytes blocked |", "| :--- | ---: | ---: |"]
        for k in sorted(n, key=lambda k: (k[0], -b[k])):
            out.append(f"| {k[0]}: {k[1]} | {n[k]:,} | {b[k]:,} |")
    return "\n".join(out)


def compare(old: list, new: list) -> str:
    """What changed between two runs, over the functions both have: functions and bytes blocked per class,
    bytes in place, new matches, functions that got worse, and the commonest moves between classes."""
    o = {r["addr"]: r for r in old}
    n = {r["addr"]: r for r in new}
    common = [a for a in n if a in o]
    out = [f"{len(common):,} functions in both runs"
           + (f" ({len(set(o) - set(n))} only in the old, {len(set(n) - set(o))} only in the new: left out)"
              if set(o) ^ set(n) else "") + "."]
    po = sum(min(o[a]["matched"], o[a]["size"]) for a in common)
    pn = sum(min(n[a]["matched"], n[a]["size"]) for a in common)
    size = sum(n[a]["size"] for a in common) or 1
    out.append(f"bytes in place: {po:,} -> {pn:,} ({pn - po:+,}; {100.0 * po / size:.1f}% -> {100.0 * pn / size:.1f}%)")
    cn, cb = collections.Counter(), collections.Counter()
    for a in common:
        cn[("old", o[a]["class"])] += 1
        cb[("old", o[a]["class"])] += blocked(o[a])
        cn[("new", n[a]["class"])] += 1
        cb[("new", n[a]["class"])] += blocked(n[a])
    classes = sorted({c for _w, c in cn}, key=lambda c: -max(cb[("old", c)], cb[("new", c)]))
    out += ["", "| Class | Functions | Bytes blocked |", "| :--- | ---: | ---: |"]
    for c in classes:
        dn, db = cn[("new", c)] - cn[("old", c)], cb[("new", c)] - cb[("old", c)]
        out.append(f"| {LABEL.get(c, c)} | {cn[('old', c)]} -> {cn[('new', c)]} ({dn:+}) | "
                   f"{cb[('old', c)]:,} -> {cb[('new', c)]:,} ({db:+,}) |")
    moves = collections.Counter()
    moved_bytes = collections.Counter()
    for a in common:
        if o[a]["class"] != n[a]["class"]:
            moves[(o[a]["class"], n[a]["class"])] += 1
            moved_bytes[(o[a]["class"], n[a]["class"])] += n[a]["size"]
    if moves:
        out += ["", "Moved between classes (functions, their size):"]
        for (x, y), k in sorted(moves.items(), key=lambda kv: -moved_bytes[kv[0]]):
            out.append(f"  {x} -> {y}: {k} ({moved_bytes[(x, y)]:,} bytes)")
    won = [a for a in common if n[a]["class"] == "matched" and o[a]["class"] != "matched"]
    lost = [a for a in common if o[a]["class"] == "matched" and n[a]["class"] != "matched"]
    worse = [a for a in common if n[a]["matched"] < o[a]["matched"]]
    better = [a for a in common if n[a]["matched"] > o[a]["matched"]]
    out += ["", f"better: {len(better)}, worse: {len(worse)}, unchanged: {len(common) - len(better) - len(worse)}"]
    if won:
        out.append(f"new matches ({len(won)}): " + ", ".join(won))
    if lost:
        out.append(f"matched before, not now ({len(lost)}): " + ", ".join(lost))
    if worse:
        out.append(f"worse ({len(worse)}):")
        for a in sorted(worse, key=lambda a: n[a]["matched"] - o[a]["matched"]):
            out.append(f"  {a}  {o[a]['matched']} -> {n[a]['matched']} of {n[a]['size']}  "
                       f"({o[a]['class']} -> {n[a]['class']})")
    return "\n".join(out)


# --------------------------------------------------------------------------- #

def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("tsv", nargs="?", help="a census TSV to read instead of running one (with --summary, --compare)")
    ap.add_argument("--list", help="addresses to take, the first column of this file")
    ap.add_argument("--sample", type=int, help="take this many of the open functions (with --seed)")
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--below", default="0x00650000", help="the default list stops here (default 0x00650000)")
    ap.add_argument("--out", default=str(ROOT / "work" / "starter_census.tsv"), help="the TSV to write")
    ap.add_argument("--resume", action="store_true", help="keep the rows --out has and do the rest")
    ap.add_argument("--raw", help="also keep each check's bytes here (JSON lines), for --from-raw")
    ap.add_argument("--from-raw", help="class the records of this JSON-lines file again, compiling nothing")
    ap.add_argument("--starters", help="write each function's best starter to this folder")
    ap.add_argument("--batch", type=int, default=BATCH, help=f"functions per compiler batch (default {BATCH})")
    ap.add_argument("--jobs", type=int, default=1, help="compiler processes (default 1)")
    ap.add_argument("--summary", action="store_true", help="print bytes blocked by class")
    ap.add_argument("--compare", help="an older census TSV: print what changed")
    args = ap.parse_args(argv)

    if args.tsv:
        rows = read_tsv(Path(args.tsv))
    else:
        rows = run(args)
        args.summary = True
    if args.summary:
        print(summary(rows))
    if args.compare:
        print("\n" + compare(read_tsv(Path(args.compare)), rows))
    return 0


def run(args) -> list:
    out = Path(args.out)
    if args.from_raw:
        rows = []
        img = None
        for line in Path(args.from_raw).read_text(encoding="utf-8").splitlines():
            if not line.strip():
                continue
            rec = json.loads(line)
            if rec.get("target_hex"):
                target = bytes.fromhex(rec["target_hex"])
            else:
                if img is None:
                    sys.path.insert(0, str(ROOT / "portal"))
                    import agent
                    img = agent.image("pc")
                target = img.read(int(rec["addr"], 16), int(rec["size"]))
            rows.append(classify(rec, target))
        write_tsv(out, rows)
        print(f"{len(rows)} rows written to {out}", file=sys.stderr)
        return rows
    if args.list:
        addrs = read_list(Path(args.list))
    else:
        sys.path.insert(0, str(ROOT / "portal"))
        import agent
        funcs = open_functions(limit=int(args.below, 16), done=agent.registry())
        if args.sample:
            funcs = sample(funcs, args.sample, args.seed)
        addrs = [va for va, _s in funcs]
    have = {}
    if args.resume and out.exists():
        have = {r["addr"]: r for r in read_tsv(out)}
    todo = [va for va in addrs if f"0x{va:08X}" not in have]
    print(f"{len(addrs)} functions, {len(todo)} to build", file=sys.stderr)
    if not have:
        write_tsv(out, [])
    raw = Path(args.raw).open("a", encoding="utf-8") if args.raw else None
    try:
        with out.open("a", encoding="utf-8") as f:
            for rec, target in build(todo, jobs=args.jobs, batch=args.batch,
                                     starters=Path(args.starters) if args.starters else None,
                                     log=lambda s: print(s, file=sys.stderr, flush=True)):
                row = classify(rec, target)
                have[row["addr"]] = row
                f.write(tsv_line(row) + "\n")
                f.flush()
                if raw:
                    raw.write(json.dumps(dict(rec, target_hex=target.hex())) + "\n")
                    raw.flush()
    finally:
        if raw:
            raw.close()
    rows = [have[f"0x{va:08X}"] for va in addrs if f"0x{va:08X}" in have]
    write_tsv(out, rows)                                # in the list's order
    return rows


if __name__ == "__main__":
    raise SystemExit(main())
