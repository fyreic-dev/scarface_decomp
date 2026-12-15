#!/usr/bin/env python3
"""Steering variants of a near miss: writes every code-neutral spelling that is known to move the compiler's
order, checks them all in one batch, and keeps the best.

    python portal/scripts/autosteer.py work/pc_006397D0.cpp
    python portal/scripts/autosteer.py work/pc_006397D0.cpp --match "??0VehicleObject@@" --pointer
    python portal/scripts/autosteer.py work/pc_0044CE50.cpp --only self

Two moves, both from the research swarm of 15 December 2026 (docs/COMPILER_NOTES.md, "Instruction order and
registers"); they change no instruction but the order the compiler picks:

  * self      the function under test with `T* self = this;` first and every member reached as `self->...`.
              It moves the compiler's hidden count of temporaries: which register of an `[index + base]`
              address comes first, and which of two added members is loaded into the accumulator
              (0x0044CE50, 0x00472680, 0x005A7330 matched this way). Run again on a file that has a self,
              it takes it out.
  * ref_<m>   one variant per member store, that store through a named reference local
              (`int& ref1 = m_Field48; ref1 = 7;`, or a pointer with --pointer). A store through a member's
              address may alias every member, so nothing is moved across it: the run of register stores of a
              constructor keeps its source order around it (0x0054BB40, 0x004BEA90, 0x006397D0, 0x00630D00).

The variants go to work/<name>.steer/ (one file each), the best one to work/<name>.steer.cpp. With --rounds 2
(the default) the best variant, if it is closer than the file, gets the same treatment once more (self on top
of a store, or a second store). The diff doctor (portal/scripts/doctor.py) and the permuter (permute.py) have
the same two moves (r_self_this, r_store_via_ref) and suggest them when the byte diff shows the shape.

Nothing is recorded: a MATCH is reported, and `python portal/agent.py keep` keeps it as usual.
"""
from __future__ import annotations

import argparse
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

import permute as P  # noqa: E402


def variants(body: str, only: str = "", form: str = "ref", prefer=()) -> list:
    """[(label, text)]: the self variant (or the self taken out) and one variant per member store of the
    function under test (permute.FOCUS, else the last function defined outside a class)."""
    out = []
    masked = P.mask_strings(body)
    fn = P.focus_function(body, masked)
    if fn is None:
        return out
    if only in ("", "self"):
        new = P.selfify(body, masked, fn)
        if new and new != body:
            out.append(("unself" if re.search(r"\*\s*\w+\s*=\s*this\s*;", masked[fn.body_open:fn.body_close])
                        else "self", new))
    if only in ("", "ref"):
        out += P.store_variants(body, masked, fn, form, prefer)
    return out


def hints(sc, text: str, body: str) -> tuple:
    """The member offsets the diff doctor says the store order first differs at (stores there go first)."""
    try:
        doc = P.load_doctor()
        r = sc.result_for(text)
        for f in doc.diagnose(sc.target, doc.mine_bytes(r, sc.target), body):
            if f.hint:
                return f.hint
    except Exception:
        pass
    return ()


def set_focus(head: str, match: str, va: int) -> None:
    """The function the moves work on: the one --match (or the file's own '// verify:' line) names, else
    sub_<the address>; constructors fall back to the last function defined outside a class."""
    said = match or "".join(re.findall(r"--match\s+'([^']+)'", head)[:1])
    P.FOCUS[:] = [x for x in (re.sub(r"^[?_]+|@.*$", "", said), "sub_%08X" % va) if x]


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("file", help="a work file with '// bin:' and '// va:' lines (from agent.py packet)")
    ap.add_argument("--match", default="", help="which compiled function is the target, as for agent.py check")
    ap.add_argument("--flags", default="", help="compiler flags, as for agent.py check")
    ap.add_argument("--only", choices=("self", "ref"), default="", help="only one of the two moves")
    ap.add_argument("--pointer", action="store_true", help="stores through a named pointer, not a reference")
    ap.add_argument("--rounds", type=int, default=2, help="steps on from the best variant (default 2)")
    ap.add_argument("--most", type=int, default=40, help="variants checked per round at most (default 40)")
    ap.add_argument("--jobs", type=int, default=2, help="compilers run at once (default 2)")
    ap.add_argument("--quiet", action="store_true", help="print only the last line")
    a = ap.parse_args()

    path = Path(a.file).resolve()
    start = time.time()
    sc = P.Scorer(path, a.match, a.flags, jobs=max(1, a.jobs))
    head, body = P.split_header(path.read_text(encoding="utf-8"))
    set_focus(head, a.match, sc.va)
    (best, ok, _t), = sc.score_many([head + body])
    total = len(sc.target)
    if best[0] < 0:
        print("The file doesn't compile or check; fix that first (python portal/agent.py check).")
        return 1
    print(f"{path.name}: start {best[0]}/{total} bytes in place, {best[1]:.0%} alike")
    if ok:
        print("Already a MATCH.")
        return 0
    prefer = hints(sc, head + body, body)
    if prefer and not a.quiet:
        print("the store order first differs near +" + ", +".join("%X" % o for o in prefer) + ": those stores first")
    folder = path.with_name(path.stem + ".steer")
    best_body, best_label, cur = body, "", body
    for rnd in range(1, max(1, a.rounds) + 1):
        vs = [(lab, t) for lab, t in variants(cur, a.only, "ptr" if a.pointer else "ref", prefer) if t != body][:a.most]
        if not vs:
            if rnd == 1:
                print("No variant: the function under test is not a member function, or it stores no member.")
            break
        folder.mkdir(exist_ok=True)
        for lab, t in vs:
            (folder / f"r{rnd}_{lab}.cpp").write_text(head + t, encoding="utf-8")
        scored = sc.score_many([head + t for _l, t in vs])
        rows = sorted(zip(scored, vs), key=lambda x: x[0][0], reverse=True)
        if not a.quiet:
            print(f"round {rnd}: {len(vs)} variants checked")
            for (s, good, _t), (lab, _x) in rows[:8]:
                print(f"  {s[0]:>5}/{total}  {s[1]:.0%} alike  {(best_label + ' + ' if best_label and rnd > 1 else '') + lab}"
                      + ("  MATCH" if good else "" if s[0] >= 0 else "  (does not compile)"))
        (s, good, _t), (lab, t) = rows[0]
        label = (best_label + " + " if rnd > 1 and best_label else "") + lab
        if good:
            out = path.with_name(path.stem + ".steer.cpp")
            out.write_text(head + t, encoding="utf-8")
            print(f"MATCH ({label}, {sc.n} checks, {time.time() - start:.0f}s): {out}")
            print("Read it, tidy it, then: python portal/agent.py check / keep as usual.")
            return 0
        if s <= best:
            break
        best, best_body, best_label, cur = s, t, label, t
    if best_body != body:
        out = path.with_name(path.stem + ".steer.cpp")
        out.write_text(head + best_body, encoding="utf-8")
        print(f"{path.name}: no match in {sc.n} checks ({time.time() - start:.0f}s). Best: {best[0]}/{total} "
              f"bytes in place ({best_label}), saved in {out.name}")
    else:
        print(f"{path.name}: no match in {sc.n} checks ({time.time() - start:.0f}s); no variant came closer "
              f"than {best[0]}/{total}")
    return 2


if __name__ == "__main__":
    sys.exit(main())
