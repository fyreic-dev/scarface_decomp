#!/usr/bin/env python3
"""Hints for `agent.py packet` from the compiler study of 14 December 2026 (docs/COMPILER_NOTES.md,
"Compiler study round 2"): what a function's own instructions say about how its source was written.

Each hint is read from the bytes alone and names the section of the notes it comes from:

  * a register that holds 0 (`xor ebx, ebx` then stores and compares through it): how many stores of 0 the
    game has, whether the register later takes a real value (a `T* p = 0;` local), whether the shared false
    exit is `bool result = false;`, why one compare is `cmp eax, ebx` and not `test eax, eax`;
  * a bool function that keeps two or more values in ESI/EDI/EBX/EBP: what to try when a build has two of
    them swapped (the use-weight rule; the inline bool helper of the allocate-and-fill family);
  * stores between a call's pushes and the call: they are statements written before the call, in the order
    the bytes give; stores out of offset order are body assignments, not an initialiser list;
  * `push a; jmp L` .. `push b; L: call f`: two calls, one per arm, not `f(c ? a : b)`.

    hints(code_bytes) -> [str, ...]
"""
from __future__ import annotations

import re
from typing import List

KEPT = ("ebx", "esi", "edi", "ebp")
LOW = {"ebx": "bl"}


def _insns(code: bytes):
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    return list(md.disasm(bytes(code), 0))


def _ops(i) -> List[str]:
    return [o.strip() for o in i.op_str.split(",")] if i.op_str else []


def _writes(i, r: str) -> bool:
    """Whether the instruction gives register r (or its low byte) a new value."""
    ops = _ops(i)
    if i.mnemonic in ("cmp", "test", "push", "call") or i.mnemonic.startswith("j"):
        return False
    if i.mnemonic == "pop":
        return bool(ops) and ops[0] == r
    return bool(ops) and ops[0] in (r, LOW.get(r, r)) and i.mnemonic not in ("ret",)


def zero_register(ins) -> List[str]:
    out = []
    for n, i in enumerate(ins):
        ops = _ops(i)
        if not (i.mnemonic == "xor" and len(ops) == 2 and ops[0] == ops[1] and ops[0] in KEPT):
            continue
        r = ops[0]
        lo = LOW.get(r)
        names = {r} | ({lo} if lo else set())
        stores = compares = pushes = 0
        byte_use = False
        later = None
        cmp_after_call = False
        false_exit = False
        for k in range(n + 1, len(ins)):
            j = ins[k]
            jo = _ops(j)
            if _writes(j, r):
                if j.mnemonic == "pop":
                    break
                later = f"{j.mnemonic} {j.op_str}"
                break
            if j.mnemonic == "mov" and len(jo) == 2 and jo[1] in names and "[" in jo[0] and "esp" not in jo[0]:
                stores += 1
                byte_use |= jo[1] == lo
            elif j.mnemonic == "mov" and len(jo) == 2 and jo[1] in names and "[esp" in jo[0]:
                stores += 1                       # the frame's state number 0 counts too
            elif j.mnemonic == "cmp" and any(o in names for o in jo):
                compares += 1
                byte_use |= lo in jo
                if k and ins[k - 1].mnemonic == "call" and jo[0] in ("eax", "al"):
                    cmp_after_call = True
            elif j.mnemonic == "push" and jo == [r]:
                pushes += 1
            elif j.mnemonic == "mov" and jo == ["al", lo]:
                false_exit = True
        if stores + compares + pushes < 2:
            continue
        reg = r.upper()
        s = (f"{reg} holds 0 (`xor {r}, {r}` at +0x{i.address:X}; {stores} store(s) of 0, {compares} compare(s), "
             f"{pushes} push(es) through it). A zero kept in a register that survives calls comes from several "
             "stores of 0 (4 or more; 2 at the end after `if (a) f(a);`; exactly 3 almost never) or from a local "
             "that is 0 on a path and read there (`T* p = 0;`, `bool result = false;`, a `new`); compares, pushes "
             "and `return 0` alone never make one (docs/COMPILER_NOTES.md, \"The register that holds 0\").")
        if stores == 3 and not later:
            s += (" Three stores is the hole where the compiler uses immediates: the game's source had one more 0 "
                  "(a store, or an `= 0` local read as 0).")
        if byte_use:
            s += " A byte use (`mov [x], bl` / `cmp al, bl`) is why it is EBX."
        if later and lo and later.startswith(f"mov {lo}, "):
            s += (f" It later takes a byte (`{later}`): one register, one life, so the source has a bool that "
                  "starts false: `bool result = false; .. result = f(..); .. return result;`.")
        elif later:
            s += (f" It later takes a value (`{later}`): one register, one life, so the source has a local that "
                  "starts at 0: `T* x = 0; if (..) x = ..;` (or a `new`), not a separate zero.")
        if false_exit:
            s += (f" The shared false exit `mov al, {lo}` is `bool result = false; .. result = ..; return result;` "
                  "(an early `return false;` gives `xor al, al`).")
        if cmp_after_call:
            s += (" `cmp eax, ZERO` right after a call means the call's result is used again after the test "
                  "(stored, passed, a `this`); a result used only by the `if` gives `test eax, eax`.")
        out.append(s)
        break
    return out


def register_swap(ins) -> List[str]:
    """A bool function that keeps two or more values in callee-saved registers across calls."""
    saved = []
    for i in ins[:12]:
        o = _ops(i)
        if i.mnemonic == "push" and o and o[0] in KEPT and o[0] not in saved:
            saved.append(o[0])
    calls = sum(1 for i in ins if i.mnemonic == "call")
    texts = [f"{i.mnemonic} {i.op_str}" for i in ins]
    ret_true = any(t == "mov al, 1" for t in texts)
    ret_false = any(t in ("xor al, al",) for t in texts)
    if len(saved) < 2 or not calls:
        return []
    out = []
    if ret_true and ret_false:
        scaled = any(i.mnemonic == "lea" and re.search(r"\[(\w+) \+ \1\*[248]\]", i.op_str) for i in ins)
        s = ("If your build swaps two of ESI/EDI/EBX/EBP: each value is weighed by its uses (a loop use counts about "
             "8), the heaviest gets ESI, then EDI, EBX, EBP, ties go to the value defined first, and a parameter "
             "weighs about one use less than a local. The weights are taken before late clean-ups, so a bool "
             "tail written as an inline helper still counts: `if (!Buy(n)) return false; Fill(m_First, n, v); "
             "return true;` (`permute.py`'s r_bool_helper tries it; docs/COMPILER_NOTES.md, \"Why the game and "
             "a rebuild swap two values\").")
        if scaled:
            s += (" `lea r, [n+n*k]` for the size adds a use of the count (element sizes 12, 20, 24, 48, 80, 96), "
                  "which is the allocate-and-fill family's swap.")
        out.append(s)
    return out


def store_order(ins) -> List[str]:
    """Stores of ready values between a call's pushes and the call."""
    for n, i in enumerate(ins):
        if i.mnemonic != "call":
            continue
        k = n - 1
        stores = pushes_above = 0
        while k >= 0 and ins[k].mnemonic in ("mov", "push", "lea"):
            o = _ops(ins[k])
            if ins[k].mnemonic == "mov" and "[" in o[0] and "esp" not in o[0]:
                stores += 1
            elif ins[k].mnemonic == "push" and stores:
                pushes_above += 1
            k -= 1
        if stores >= 2 and pushes_above:
            return [f"Stores sit between the pushes and the call at +0x{i.address:X}: stores keep the order the source "
                    "writes them in, while pushes, loads, `xor r, r` and constants rise above them. Write the stores "
                    "as statements before the call, in the order the bytes give; a store held above a push by a later "
                    "load means that load may read what the store wrote (docs/COMPILER_NOTES.md, \"The order of "
                    "stores, pushes and loads in a straight run\")."]
    return []


def shared_ending(ins) -> List[str]:
    """push X; jmp L where L is a call: one call per arm."""
    at = {i.address: i for i in ins}
    for n, i in enumerate(ins[:-1]):
        j = ins[n + 1]
        if i.mnemonic == "push" and j.mnemonic == "jmp":
            try:
                t = int(j.op_str, 16)
            except ValueError:
                continue
            if t in at and at[t].mnemonic == "call":
                return [f"`push; jmp` into a `call` at +0x{t:X}: two arms that each make the call with a different "
                        "argument (`if (c) f(a); else f(b);`), joined at their identical last instructions; "
                        "`f(c ? a : b)` gives one push of a register instead (docs/COMPILER_NOTES.md, \"Which arms "
                        "share an ending\"; `permute.py`'s r_call_arms)."]
    return []


def hints(code: bytes) -> List[str]:
    try:
        ins = _insns(code)
    except ImportError:
        return []
    out = []
    for f in (zero_register, register_swap, store_order, shared_ending):
        try:
            out += f(ins)
        except Exception:            # a hint must never break the packet
            pass
    return out
