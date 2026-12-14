"""The loop facts in docs/COMPILER_NOTES.md ("Reading a loop off the bytes"), checked by compiling.

Each test is one rule of that section. They need the real compiler (cl.exe 13.10.3052) and are skipped
without it. If one fails, the notes are wrong for this compiler: fix the notes, not the test.
"""
import re
import pytest
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

import msvc_verify as MV
from conftest import needs_compiler

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
G6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
MD = Cs(CS_ARCH_X86, CS_MODE_32)
BOTH = pytest.mark.parametrize("flags", [G7, G6], ids=["G7", "G6"])

H = ("void g(int); void g2(int, int); int h(); int h1(int);\n"
     "struct E { int a, b, c; };\n"
     "struct S { int n; int* a; int m; short sn; int w[16]; E e[16]; };\n"
     "extern int G; extern char GB; extern int T[]; extern E TE[];\n")

_CACHE = {}


def insns(src: str, name: str = "f@", flags: str = G7) -> list:
    """One function's instructions (capstone objects)."""
    key = (src, name, flags)
    if key not in _CACHE:
        r = MV.compile_cpp(H + src, flags)
        assert r.ok, r.error
        fn = next(f for f in MV.CoffObject(r.obj).functions() if name in f.name)
        _CACHE[key] = list(MD.disasm(fn.code, 0))
    return _CACHE[key]


def text(i) -> str:
    return f"{i.mnemonic} {i.op_str}".strip()


def lines(src: str, name: str = "f@", flags: str = G7) -> list:
    """One function's instructions as 'mnemonic operands'."""
    return [text(i) for i in insns(src, name, flags)]


FILLERS = {"90", "8bff", "8d4900", "8d642400", "8d9b00000000", "8da42400000000"}
JUMPS = {"jo", "jno", "jb", "jae", "je", "jne", "jbe", "ja", "js", "jns", "jp", "jnp", "jl", "jge", "jle", "jg", "jmp"}


def is_filler(i) -> bool:
    return bytes(i.bytes).hex() in FILLERS


def target(i):
    """Where a direct jump goes, else None."""
    return int(i.op_str, 0) if i.mnemonic in JUMPS and re.fullmatch(r"0x[0-9a-f]+|\d+", i.op_str) else None


def loops(ins: list) -> list:
    """The loops of a function: (top, end, [instructions]) for every address a backward jump goes to."""
    tops = {}
    for i in ins:
        t = target(i)
        if t is not None and t <= i.address:
            tops[t] = max(tops.get(t, 0), i.address + i.size)
    return [(t, e, [i for i in ins if t <= i.address < e]) for t, e in sorted(tops.items())]


def one_loop(src: str, name: str = "f@", flags: str = G7) -> tuple:
    """(instructions before the loop without the filler, the loop's instructions, instructions after)."""
    ins = insns(src, name, flags)
    found = loops(ins)
    assert len(found) == 1, [text(i) for i in ins]
    top, end, body = found[0]
    return [i for i in ins if i.address < top and not is_filler(i)], body, [i for i in ins if i.address >= end]


def shape(src: str, name: str = "f@", flags: str = G7) -> tuple:
    """(jump that skips the loop or '', the last two instructions of the loop)."""
    before, body, after = one_loop(src, name, flags)
    end = body[-1].address + body[-1].size
    skip = [i for i in before if target(i) is not None and target(i) >= end and i.mnemonic != "jmp"]
    return (skip[-1].mnemonic if skip else "", [text(i).split(" 0x")[0].split(" ")[0] if i.mnemonic in JUMPS else text(i)
                                                for i in body[-2:]])


def no_addr(ls: list) -> list:
    """Instructions with jump and call targets taken out, so two listings can be compared."""
    return [x.split(" ")[0] if x.split(" ")[0] in JUMPS | {"call"} else x for x in ls]


SUM = "int __fastcall f(int* a, int n) { int s = 0; %s return s; }"


# ---- for, while, do ... while -------------------------------------------------------------------------------

@needs_compiler
@BOTH
def test_for_and_while_are_the_same_bytes_and_copy_the_test_above_the_loop(flags):
    spellings = ["for (int i = 0; i < n; i++) s += a[i];",
                 "int i = 0; while (i < n) { s += a[i]; i++; }",
                 "int i = 0; for (;;) { if (i >= n) break; s += a[i]; i++; }",
                 "int i = 0; if (i < n) do { s += a[i]; i++; } while (i < n);",
                 "int i = 0; top: if (i < n) { s += a[i]; i++; goto top; }"]
    first = lines(SUM % spellings[0], flags=flags)
    for sp in spellings[1:]:
        assert lines(SUM % sp, flags=flags) == first, sp
    skip, tail = shape(SUM % spellings[0], flags=flags)
    assert skip == "jle" and tail[1] == "jl"              # the test twice: `test n, n / jle` above, `cmp i, n / jl` below


@needs_compiler
@BOTH
def test_do_while_has_no_test_above_the_loop(flags):
    skip, tail = shape(SUM % "int i = 0; do { s += a[i]; i++; } while (i < n);", flags=flags)
    assert skip == "" and tail[1] == "jl"
    skip, tail = shape("void __fastcall f(int n) { do g(n); while (h()); }", flags=flags)
    assert skip == "" and tail[1] == "jne"
    # while (call): the call is made twice, once above the loop and once at the bottom
    before, body, _ = one_loop("void __fastcall f(int n) { while (h()) g(n); }", flags=flags)
    assert [i.mnemonic for i in before].count("call") == 1 and [i.mnemonic for i in body].count("call") == 2


@needs_compiler
def test_a_constant_count_needs_no_test_above_the_loop():
    for cond in ("i < 16", "i <= 15", "i != 16"):
        skip, _ = shape(f"void __fastcall f(int* a) {{ for (int i = 0; {cond}; i++) g(a[i]); }}")
        assert skip == "", cond


@needs_compiler
@BOTH
def test_a_condition_with_a_branch_of_its_own_stays_at_the_top(flags):
    o = ("struct L { L* first; }; struct O { int a; volatile unsigned char flag; int n; L* m;\n"
         " int busy() { if (flag) return 1; return 0; } bool more() { return n > 0; } };\n")
    top_tested = ["while (o->busy()) g(0);",                    # an inline function with an `if`
                  "while (o->m ? o->n : o->a) g(0);",           # ?:
                  "while (o->n || o->a) g(0);",                 # ||
                  "for (int i = 0; i < (o->m ? o->n : o->a); i++) g(i);"]
    for body in top_tested:
        _, loop, _ = one_loop(o + "void __fastcall f(O* o) { %s }" % body, flags=flags)
        assert loop[-1].mnemonic == "jmp", body                 # one copy of the test, `jmp top` at the bottom
    copied = ["while (o->more()) g(0);", "while (o->n && o->a) g(0);", "while (o->flag) g(0);", "while (h() && h1(1)) g(0);"]
    for body in copied:
        _, loop, _ = one_loop(o + "void __fastcall f(O* o) { %s }" % body, flags=flags)
        assert loop[-1].mnemonic != "jmp", body


# ---- spellings that leave no trace, and those that do ------------------------------------------------------

@needs_compiler
def test_how_the_increment_is_spelled_leaves_no_trace():
    spellings = ["for (int i = 0; i < n; i++) g(a[i]);", "for (int i = 0; i < n; ++i) g(a[i]);",
                 "for (int i = 0; i < n; i += 1) g(a[i]);", "for (int i = 0; i < n; i = i + 1) g(a[i]);",
                 "for (int i = 0; i < n; ) { g(a[i]); i++; }", "for (int i = 0; i < n; ) { g(a[i++]); }",
                 "int i = 0; while (i < n) g(a[i++]);", "int i = -1; while (++i < n) g(a[i]);",
                 "for (int i = 0; n > i; i++) g(a[i]);", "for (int i = 0; !(i >= n); i++) g(a[i]);"]
    first = lines("void __fastcall f(int* a, int n) { %s }" % spellings[0])
    for sp in spellings[1:]:
        assert lines("void __fastcall f(int* a, int n) { %s }" % sp) == first, sp


# (type of the index and bound, condition): (jump above the loop, jump at the bottom)
COMPARE = {("int", "i < n"): ("jle", "jl"), ("int", "i <= n"): ("jl", "jle"), ("int", "i != n"): ("je", "jne"),
           ("unsigned", "i < n"): ("jbe", "jb"), ("unsigned", "i != n"): ("je", "jne")}


@needs_compiler
@pytest.mark.parametrize("ty,cond", sorted(COMPARE))
def test_the_comparison_is_kept_as_written(ty, cond):
    above, below = COMPARE[(ty, cond)]
    skip, tail = shape(f"void __fastcall f(int* a, {ty} n) {{ for ({ty} i = 0; {cond}; i++) g(a[i]); }}")
    assert (skip, tail[1]) == (above, below)


@needs_compiler
def test_less_or_equal_is_not_turned_into_less_than():
    ls = lines("void __fastcall f(int* a, int n) { for (int i = 0; i <= n - 1; i++) g(a[i]); }")
    assert "lea edi, [edx - 1]" in ls and shape("void __fastcall f(int* a, int n) { for (int i = 0; i <= n - 1; i++) g(a[i]); }")[1][1] == "jle"
    _, tail = shape("void __fastcall f(int* a) { for (int i = 0; i <= 15; i++) g(a[i]); }")
    assert tail == ["cmp esi, 0xf", "jle"]
    _, tail = shape("void __fastcall f(int* a) { for (unsigned i = 0; i < 16; i++) g(a[i]); }")
    assert tail == ["cmp esi, 0x10", "jb"]


@needs_compiler
def test_a_pointer_loop_compares_unsigned_and_an_index_loop_signed():
    _, tail = shape(SUM % "for (int* p = a; p < a + n; p++) s += *p;")
    assert tail == ["cmp ecx, edx", "jb"]
    _, tail = shape(SUM % "for (int* p = a; p != a + n; p++) s += *p;")
    assert tail == ["cmp ecx, edx", "jne"]
    # over a global array with a constant count both walk a pointer to an end address: only the jump differs
    _, tail = shape("void __fastcall f() { for (int i = 0; i < 16; i++) g(T[i]); }")
    assert tail[0].startswith("cmp esi, ") and tail[1] == "jl"
    _, tail = shape("void __fastcall f() { for (int* p = T; p < T + 16; p++) g(*p); }")
    assert tail[0].startswith("cmp esi, ") and tail[1] == "jb"


# ---- counting down ------------------------------------------------------------------------------------------

@needs_compiler
@BOTH
def test_an_index_the_body_does_not_use_is_counted_down(flags):
    step = "sub esi, 1" if flags == G7 else "dec esi"
    same = ["for (int i = 0; i < n; i++) h();", "for (int i = n; i > 0; i--) h();", "while (n-- > 0) h();"]
    for sp in same:
        skip, tail = shape("void __fastcall f(int n) { %s }" % sp, flags=flags)
        assert (skip, tail) == ("jle", [step, "jne"]), sp
    for sp in ("for (int i = 0; i != n; i++) h();", "for (int i = n; i != 0; i--) h();", "while (n--) h();"):
        skip, tail = shape("void __fastcall f(int n) { %s }" % sp, flags=flags)
        assert (skip, tail) == ("je", [step, "jne"]), sp
    for sp in ("for (int i = 0; i < 8; i++) h();", "for (int i = 8; i > 0; i--) h();", "for (int i = 7; i >= 0; i--) h();",
               "int i = 8; do h(); while (--i);"):
        ls = lines("void __fastcall f() { %s }" % sp, flags=flags)
        assert "mov esi, 8" in ls and no_addr(ls)[-4:-2] == [step, "jne"], sp


@needs_compiler
def test_a_bound_that_can_change_stops_the_count_down():
    # the bound is a member and the body calls: the index is not used, yet it counts up against the member
    _, tail = shape("void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) h(); }")
    assert tail == ["cmp esi, dword ptr [edi]", "jl"]


@needs_compiler
def test_counting_down_with_the_index_in_use():
    f = "void __fastcall f(int* a, int n) { %s }"
    assert shape(f % "for (int i = n - 1; i >= 0; i--) g(a[i]);") == ("jl", ["sub esi, 1", "jns"])
    assert shape(f % "for (int i = n; i >= 0; i--) g(a[i]);") == ("jl", ["sub esi, 1", "jns"])
    assert shape(f % "for (int i = n; i != 0; i--) g(a[i]);") == ("je", ["sub esi, 1", "jne"])
    assert shape(f % "for (int i = n; i > 0; i--) g(a[i]);") == ("jle", ["test esi, esi", "jg"])
    assert shape("void __fastcall f(int* a, unsigned n) { for (unsigned i = n; i > 0; i--) g(a[i]); }") == ("jbe", ["sub esi, 1", "jne"])


# ---- where the bound lives ----------------------------------------------------------------------------------

@needs_compiler
def test_a_member_or_global_bound_is_read_again_when_the_body_calls_or_stores():
    again = {"void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) g(s->a[i]); }": "cmp esi, dword ptr [edi]",
             "void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) s->a[i] = 0; }": "cmp eax, dword ptr [ecx]",
             "void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) s->m += i; }": "cmp eax, dword ptr [ecx]",
             "void __fastcall f(int* a) { for (int i = 0; i < G; i++) g(a[i]); }": "cmp esi, dword ptr [0]",
             "void __fastcall f(int* a) { for (int i = 0; i < G; i++) a[i] = 0; }": "cmp eax, dword ptr [0]"}
    for src, cmp_ in again.items():
        assert shape(src)[1] == [cmp_, "jl"], src
    once = ["void __fastcall f(S* s) { int n = s->n; for (int i = 0; i < n; i++) g(s->a[i]); }",       # a local copy
            "int __fastcall f(int* a) { int t = 0; for (int i = 0; i < G; i++) t += a[i]; return t; }"]  # nothing is stored
    for src in once:
        _, tail = shape(src)
        assert re.fullmatch(r"cmp e\w\w, e\w\w", tail[0]) and tail[1] == "jl", src
    # a member bound with nothing stored: loaded once, and here counted down
    assert shape("int __fastcall f(S* s) { int t = 0; for (int i = 0; i < s->n; i++) t += s->a[i]; return t; }")[1] == ["sub edx, 1", "jne"]


@needs_compiler
def test_g6_loads_the_bound_into_a_register_first():
    src = "void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) g(i); }"
    _, body, _ = one_loop(src, flags=G6)
    t = [text(i) for i in body]
    assert "mov eax, dword ptr [edi]" in t and t[-2] == "cmp esi, eax"
    _, body, _ = one_loop(src, flags=G7)
    assert text(body[-2]) == "cmp esi, dword ptr [edi]"


# ---- /G6 against /G7 ----------------------------------------------------------------------------------------

@needs_compiler
def test_g7_steps_with_add_and_sub_and_g6_with_inc_and_dec():
    src = "void __fastcall f(int* a, int n) { for (int i = 0; i < n; i++) g(a[i]); }"
    g7 = [text(i) for i in one_loop(src, flags=G7)[1]]
    g6 = [text(i) for i in one_loop(src, flags=G6)[1]]
    assert "add esi, 1" in g7 and "inc esi" not in g7 and "inc esi" in g6 and "add esi, 1" not in g6
    # and the step sits on the other side of the stack clean-up
    assert g7.index("add esi, 1") < g7.index("add esp, 4") and g6.index("inc esi") > g6.index("add esp, 4")
    down = "void __fastcall f(int n) { do h(); while (--n); }"
    assert "sub esi, 1" in lines(down, flags=G7) and "dec esi" in lines(down, flags=G6)


# ---- index or walking pointer -------------------------------------------------------------------------------

# the access in the body and the bound: (what steps in the loop, the last two instructions)
WALK = [("void __fastcall f(int* a, int n) { for (int i = 0; i < n; i++) g(a[i]); }", None, ["cmp esi, edi", "jl"]),
        ("void __fastcall f(int* a) { for (int i = 0; i < 16; i++) g(a[i]); }", None, ["cmp esi, 0x10", "jl"]),
        ("void __fastcall f(E* a, int n) { for (int i = 0; i < n; i++) g(a[i].b); }", "add esi, 0xc", ["sub edi, 1", "jne"]),
        ("void __fastcall f(E* a) { for (int i = 0; i < 16; i++) g(a[i].b); }", "add esi, 0xc", ["sub edi, 1", "jne"]),
        ("void __fastcall f(E* a, int n) { for (int i = 0; i < n; i++) g2(a[i].b, i); }", "add edi, 0xc", ["cmp esi, ebx", "jl"]),
        ("void __fastcall f(S* s) { for (int i = 0; i < 16; i++) g(s->w[i]); }", "add esi, 4", ["sub edi, 1", "jne"]),
        ("void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) g(s->e[i].b); }", "add edi, 0xc", ["cmp esi, dword ptr [ebx]", "jl"]),
        ("void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) g(s->a[i]); }", None, ["cmp esi, dword ptr [edi]", "jl"]),
        ("void __fastcall f(int n) { for (int i = 0; i < n; i++) g(T[i]); }", None, ["cmp esi, edi", "jl"]),
        ("void __fastcall f(int n) { for (int i = 0; i < n; i++) g(TE[i].b); }", "add esi, 0xc", ["sub edi, 1", "jne"])]


@needs_compiler
@pytest.mark.parametrize("src,bump,tail", WALK, ids=[w[0][19:].split("{")[1].strip()[:60] + " / " + w[0][19:38] for w in WALK])
def test_an_element_that_is_not_1_2_4_or_8_bytes_is_reached_with_a_walking_pointer(src, bump, tail):
    _, body, _ = one_loop(src)
    t = [text(i) for i in body]
    assert shape(src)[1] == tail
    if bump:
        assert bump in t and not [x for x in t if "*4]" in x]
    else:
        assert [x for x in t if "*4]" in x] and not [x for x in t if re.fullmatch(r"add e(si|di|bx), (4|0xc)", x)]


@needs_compiler
def test_a_global_array_with_a_constant_count_is_walked_to_an_end_address():
    for src, step in (("void __fastcall f() { for (int i = 0; i < 16; i++) g(T[i]); }", "add esi, 4"),
                      ("void __fastcall f() { for (int i = 0; i < 16; i++) g(TE[i].b); }", "add esi, 0xc")):
        ins = insns(src)
        _, body, _ = one_loop(src)
        t = [text(i) for i in body]
        assert step in t and t[-2].startswith("cmp esi, ") and len(body[-2].bytes) == 6 and t[-1].startswith("jl")
        assert [text(i) for i in ins if i.mnemonic == "mov" and i.op_str.startswith("esi, ") and len(i.bytes) == 5]   # mov esi, offset


@needs_compiler
def test_star_p_plus_plus_with_a_spare_counter_walks_and_counts_down():
    assert shape(SUM % "for (int i = 0; i < n; i++) s += *a++;") == ("jle", ["sub edx, 1", "jne"])
    assert shape(SUM % "while (n--) s += *a++;") == ("je", ["sub edx, 1", "jne"])
    assert shape(SUM % "for (int i = 0; i < n; i++) s += a[i];") == ("jle", ["cmp esi, edx", "jl"])


# ---- 16-bit and 8-bit loop variables ------------------------------------------------------------------------

@needs_compiler
def test_a_short_index_is_sign_extended_every_time_round():
    src = "void __fastcall f(S* s) { for (short i = 0; i < s->sn; i++) g(s->a[i]); }"
    _, body, _ = one_loop(src)
    t = [text(i) for i in body]
    assert "movsx eax, si" in t and t[-2] == "cmp si, word ptr [edi + 0xc]" and t[-1].startswith("jl")
    assert [text(i) for i in one_loop(src)[0]][-2:][0] == "cmp word ptr [edi + 0xc], si"
    # an int index against the same short member: the member is widened instead, each time round
    t = [text(i) for i in one_loop("void __fastcall f(S* s) { for (int i = 0; i < s->sn; i++) g(s->a[i]); }")[1]]
    assert "movsx edx, word ptr [edi + 0xc]" in t and t[-2] == "cmp esi, edx" and "movsx eax, si" not in t
    # a short index against an int: widened after the step, compared as 32 bits
    t = [text(i) for i in one_loop("void __fastcall f(int* a, int n) { for (short i = 0; i < n; i++) g(a[i]); }")[1]]
    assert t[-2] == "cmp eax, edi" and "movsx eax, si" in t


@needs_compiler
def test_a_short_index_is_multiplied_each_time_instead_of_a_pointer_walking():
    t = [text(i) for i in one_loop("void __fastcall f(S* s) { for (short i = 0; i < s->sn; i++) g(s->e[i].b); }")[1]]
    assert "movsx eax, si" in t and [x for x in t if x.startswith("lea") and "*2]" in x] and "add edi, 0xc" not in t
    t = [text(i) for i in one_loop("void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) g(s->e[i].b); }")[1]]
    assert "add edi, 0xc" in t and not [x for x in t if x.startswith("movsx")]


@needs_compiler
def test_an_unsigned_short_or_char_index_uses_movzx_and_jb():
    s2 = "struct U { int* a; unsigned short un; unsigned char bn; signed char cn; };\n"
    t = [text(i) for i in one_loop(s2 + "void __fastcall f(U* s) { for (unsigned short i = 0; i < s->un; i++) g(s->a[i]); }")[1]]
    assert "movzx eax, si" in t and t[-2] == "cmp si, word ptr [edi + 4]" and t[-1].startswith("jb")
    t = [text(i) for i in one_loop(s2 + "void __fastcall f(U* s) { for (unsigned char i = 0; i < s->bn; i++) g(s->a[i]); }")[1]]
    assert "movzx eax, bl" in t and "add bl, 1" in t and t[-2] == "cmp bl, byte ptr [esi + 6]" and t[-1].startswith("jb")
    t = [text(i) for i in one_loop(s2 + "void __fastcall f(U* s) { for (char i = 0; i < s->cn; i++) g(s->a[i]); }")[1]]
    assert "movsx eax, bl" in t and t[-1].startswith("jl")


# ---- break, continue, return --------------------------------------------------------------------------------

@needs_compiler
def test_continue_is_the_same_as_an_if_around_the_rest():
    f = "void __fastcall f(int* a, int n) { for (int i = 0; i < n; i++) { %s } }"
    assert lines(f % "if (a[i] == 0) continue; g(a[i]);") == lines(f % "if (a[i] != 0) g(a[i]);")
    assert lines(f % "if (a[i] == 0) continue; if (a[i] == 1) continue; g(a[i]);") == lines(f % "if (a[i] != 0 && a[i] != 1) g(a[i]);")
    assert lines(f % "if (a[i] == 0) { g(1); continue; } g(a[i]); g(2);") == lines(f % "if (a[i] == 0) { g(1); } else { g(a[i]); g(2); }")


@needs_compiler
def test_return_in_a_search_loop_against_break_and_a_result_variable():
    inside = "int __fastcall f(int* a, int n, int k) { for (int i = 0; i < n; i++) { if (a[i] == k) return i; } return -1; }"
    before, body, after = one_loop(inside)
    assert "or eax, 0xffffffff" not in [text(i) for i in before]
    assert text(body[0]) == "cmp dword ptr [ecx + eax*4], esi"          # the counter is the return register
    assert text(after[0]) == "or eax, 0xffffffff"                       # "not found" right after the loop
    outside = ("int __fastcall f(int* a, int n, int k) { int r = -1; for (int i = 0; i < n; i++) "
               "{ if (a[i] == k) { r = i; break; } } return r; }")
    before, body, after = one_loop(outside)
    assert "or eax, 0xffffffff" in [text(i) for i in before]            # set before the loop
    assert text(body[0]) == "cmp dword ptr [ecx + esi*4], edi"          # the counter is another register
    assert "mov eax, esi" in [text(i) for i in after] and [i.mnemonic for i in after].count("ret") == 2


@needs_compiler
def test_break_goes_to_the_code_after_the_loop_and_return_to_the_way_out():
    f = "void __fastcall f(int* a, int n) { for (int i = 0; i < n; i++) { if (h1(a[i])) %s; } g(n); %s }"
    def leaves(word, label=""):
        before, body, after = one_loop(f % (word, label))
        end = body[-1].address + body[-1].size
        return [target(i) - end for i in body if target(i) is not None and target(i) >= end]
    assert leaves("break") == [0]                         # to the first instruction after the loop: g(n)
    assert leaves("return")[0] > 0                        # past g(n), to the pops
    assert lines(f % ("return", "")) == lines(f % ("goto out", "out: ;"))


@needs_compiler
def test_a_break_in_the_middle_makes_two_copies_of_the_first_half():
    ls = lines("void __fastcall f() { for (;;) { g(1); if (h() == 0) break; g(2); } }")
    assert ls.count("push 1") == 2 and ls.count("push 2") == 1
    ins = insns("void __fastcall f() { for (;;) { g(1); if (h() == 0) break; g(2); } }")
    (top, end, body), = loops(ins)
    assert text(body[0]) == "push 2" and body[-1].mnemonic == "jne"      # the loop starts at the second half
    # the test first, then the body: one copy above and one at the bottom, as for `while`
    assert lines("void __fastcall f() { for (;;) { int v = h(); if (v == 0) break; g(v); } }") == \
        lines("void __fastcall f() { int v; while ((v = h()) != 0) g(v); }")


# ---- nested loops, and a loop around a call -----------------------------------------------------------------

@needs_compiler
def test_registers_of_a_loop_around_a_call():
    t = lines("void __fastcall f(int* a, int n) { for (int i = 0; i < n; i++) g(a[i]); }")
    assert "mov edi, edx" in t and "xor esi, esi" in t and "mov ebx, ecx" in t          # bound edi, counter esi, array ebx
    assert "mov eax, dword ptr [ebx + esi*4]" in t
    t = lines("void __fastcall f(int* a, int n, int k) { for (int i = 0; i < n; i++) g2(a[i], k); }")
    assert [x for x in t if x.startswith("mov ebp, dword ptr [esp")] and "push ebp" in t   # the fourth value: ebp
    # the test above the loop comes before the registers it does not need are saved
    t = lines("void __fastcall f(int n) { for (int i = 0; i < n; i++) h(); }")
    assert t[:4] == ["test ecx, ecx", "jle 0x12", "push esi", "mov esi, ecx"]


@needs_compiler
def test_nested_loops():
    src = "void __fastcall f(int n, int m) { for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) g2(i, j); }"
    ins = insns(src)
    found = loops(ins)
    assert len(found) == 2
    (otop, oend, outer), (itop, iend, inner) = found
    assert otop < itop and iend <= oend
    t = [text(i) for i in outer]
    assert t[0] == "xor esi, esi" and t[1] == "test ebx, ebx" and t[2].startswith("jle")      # the inner test, every time round
    assert [text(i) for i in inner][-2:][0] == "cmp esi, ebx" and t[-2] == "cmp edi, ebp"       # inner esi/ebx, outer edi/ebp
    # an inner loop with a small constant count is written out; only the outer loop is left
    src = "void __fastcall f(int a[][4]) { for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) a[i][j] = i == j; }"
    (top, end, body), = loops(insns(src))
    assert [i.mnemonic for i in body].count("sete") == 4
    src = "void __fastcall f(float a[][4]) { for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) a[i][j] = 0.0f; }"
    assert not loops(insns(src)) and len([x for x in lines(src) if x.startswith("mov dword ptr [ecx")]) == 16


# ---- loops that are not there any more ----------------------------------------------------------------------

def gone(src: str, flags: str = G7) -> str:
    ins = insns(src, flags=flags)
    if [i for i in ins if i.mnemonic.startswith("rep stos")]:
        return "rep stos"
    if [i for i in ins if i.mnemonic.startswith("rep movs")]:
        return "rep movs"
    return "loop" if loops(ins) else "straight"


@needs_compiler
def test_small_constant_counts_are_written_out():
    for n, want in ((2, "straight"), (10, "straight"), (11, "loop"), (13, "loop")):
        assert gone("int __fastcall f(int* a) { int s = 0; for (int i = 0; i < %d; i++) s += a[i]; return s; }" % n) == want, n
    for n, want in ((4, "straight"), (10, "straight"), (11, "loop")):
        assert gone("void __fastcall f(int* a, int* b) { for (int i = 0; i < %d; i++) a[i] = b[i]; }" % n) == want, n
    for n, want in ((4, "straight"), (33, "straight"), (40, "straight"), (48, "rep stos"), (64, "rep stos")):
        assert gone("void __fastcall f(int* a) { for (int i = 0; i < %d; i++) a[i] = 0; }" % n) == want, n
    # the spelling of the loop does not matter
    for sp in ("int i = 0; do { a[i] = 0; i++; } while (i < 4);", "for (int i = 3; i >= 0; i--) a[i] = 0;", "for (short i = 0; i < 4; i++) a[i] = 0;"):
        assert gone("void __fastcall f(int* a) { %s }" % sp) == "straight", sp


@needs_compiler
def test_a_call_or_a_branch_in_the_body_keeps_the_loop():
    for body in ("g(a[i]);", "g(i);", "h();", "if (a[i]) g(i);"):
        assert gone("void __fastcall f(int* a) { for (int i = 0; i < 2; i++) %s }" % body) == "loop", body
    # so does a byte array next to another array
    assert gone("void __fastcall f(S* s) { for (int i = 0; i < 3; i++) { s->w[i] = 0; ((char*)s)[i] = 0; } }") == "loop"
    assert gone("void __fastcall f(S* s) { for (int i = 0; i < 3; i++) { s->w[i] = 0; s->e[i].a = 0; } }") == "straight"


@needs_compiler
def test_a_count_with_a_small_factor_is_unrolled_by_that_factor():
    # 12 = 2 x 6, 16 = 4 x 4, 33 = 11 x 3: the body that many times, and a counter of the quotient
    for n, times, count in ((12, 6, "mov edx, 2"), (16, 4, "mov edx, 4"), (33, 3, "mov edx, 0xb")):
        src = "int __fastcall f(int* a) { int s = 0; for (int i = 0; i < %d; i++) s += a[i]; return s; }" % n
        before, body, _ = one_loop(src)
        assert count in [text(i) for i in before]
        assert len([i for i in body if "dword ptr [ecx" in i.op_str]) == times


@needs_compiler
def test_a_fill_becomes_rep_stos_when_pointer_and_count_are_in_registers():
    yes = ["void __fastcall f(int* a, int n) { for (int i = 0; i < n; i++) a[i] = 0; }",
           "void __fastcall f(int* a, int n) { for (int i = 0; i != n; i++) a[i] = 0; }",
           "void __fastcall f(int* a, int n, int k) { for (int i = 0; i < n; i++) a[i] = k; }",
           "void __fastcall f(int* a, int n) { while (n--) *a++ = 0; }",
           "void __fastcall f(S* s) { int n = s->n; int* a = s->a; for (int i = 0; i < n; i++) a[i] = 0; }",
           "void __fastcall f(int n) { for (int i = 0; i < n; i++) T[i] = 0; }"]
    for src in yes:
        assert gone(src) == "rep stos", src
    no = ["void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) s->a[i] = 0; }",      # the bound is a member
          "void __fastcall f(S* s) { for (int i = 0; i < s->n; i++) s->w[i] = 0; }",
          "void __fastcall f(int* a) { for (int i = 0; i < G; i++) a[i] = 0; }",          # the bound is a global
          "void __fastcall f(E* a, int n) { for (int i = 0; i < n; i++) a[i].b = 0; }",   # not every word is written
          "void __fastcall f(int* a, int n) { do *a++ = 0; while (--n); }",               # do ... while
          "void __fastcall f(int* a, int* e) { for (; a != e; ++a) *a = 0; }",            # != on pointers
          "void __fastcall f(int* a, int n) { for (int i = n - 1; i >= 0; i--) a[i] = 0; }"]
    for src in no:
        assert gone(src) == "loop", src
    # bytes: whole words first, then the odd bytes
    t = lines("void __fastcall f(char* a, int n) { for (int i = 0; i < n; i++) a[i] = 0; }")
    assert [x.split(" ")[1] for x in t if x.startswith("rep")] == ["stosd", "stosb"] and "shr ecx, 2" in t and "and ecx, 3" in t


@needs_compiler
def test_a_copy_loop_is_never_rep_movs():
    for src in ("void __fastcall f(int* a, int* b, int n) { for (int i = 0; i < n; i++) a[i] = b[i]; }",
                "void __fastcall f(int* a, int* b, int n) { while (n--) *a++ = *b++; }",
                "void __fastcall f(char* a, char* b, int n) { for (int i = 0; i < n; i++) a[i] = b[i]; }",
                "void __fastcall f(int* a, const int* b, int n) { for (int i = 0; i < n; i++) a[i] = b[i]; }",
                "void __fastcall f(int* a) { for (int i = 0; i < 64; i++) T[i] = a[i]; }"):
        assert gone(src) == "loop", src


# ---- padding before a loop ----------------------------------------------------------------------------------

PREAMBLES = ["", "G = n;", "GB = 1;", "G = 5;", "G = n; GB = 1;", "a[1] = n;", "a[1] = n; a[2] = n;", "a[1] = 7;",
             "*(char*)a = 1;", "*(char*)a = 1; a[2] = n;", "*(short*)a = 1;", "*(short*)a = 1; a[2] = n;",
             "a[0x100] = n;", "a[0x100] = n; a[1] = n;", "a[0x100] = n; *(char*)a = 1;", "G = n; a[1] = n;",
             "G = 5; GB = 1;", "a[0x100] = 9;", "a[0x100] = 9; a[1] = n;", "a[0x100] = 9; *(char*)a = 1; a[1] = n;"]
PADDED = {"for sum": "int __fastcall f(int* a, int n) { %s int s = 0; for (int i = 0; i < n; i++) s += a[i]; return s; }",
          "do call": "void __fastcall f(int* a, int n) { %s int i = 0; do { g(a[i]); i++; } while (i < n); }",
          "search": "int __fastcall f(int* a, int n) { %s int i = 0; do { int t = T[i]; if (t) { if (*(int*)(t + 8) == n) goto L; } "
                    "i++; } while (i < 4); return 0; L: return T[i]; }",
          "two stores": "void __fastcall f(int* a, int n) { %s int i = 0; do { T[i] = 0; a[i] = 1; i++; } while (i < n); }"}
FILL_FOR = {1: ["90"], 2: ["8bff"], 3: ["8d4900"], 4: ["8d642400"], 6: ["8d9b00000000"], 7: ["8da42400000000"],
            8: ["8da42400000000", "90"], 9: ["8da42400000000", "8bff"], 10: ["8da42400000000", "8d4900"],
            11: ["8da42400000000", "8d642400"], 13: ["8da42400000000", "8d9b00000000"]}


def whole_before_the_line(body: list, room: int) -> int:
    """How many of the loop's first instructions fit whole in `room` bytes: 3 is enough, and so is a jump or call."""
    used = n = 0
    for i in body:
        used += i.size
        if used > room:
            break
        n += 1
        if n == 3 or i.mnemonic in JUMPS or i.mnemonic == "call":
            return 3
    return n


def predicted(offset: int, body: list) -> tuple:
    """(bytes of filler, whether `jmp top` comes first) for a loop that would start at `offset` in its 16-byte line."""
    need = (16 - offset) % 16
    if need == 0:
        return 0, False
    if need == 5:
        return 3, True
    if need <= 7:
        return need, False
    if whole_before_the_line(body, need) < whole_before_the_line(body, 16):
        return need - 2, True
    return 0, False


@needs_compiler
@pytest.mark.parametrize("kind", sorted(PADDED))
@pytest.mark.parametrize("flags", [G7, G6], ids=["G7", "G6"])
def test_padding_before_a_loop(kind, flags):
    seen = set()
    for pre in PREAMBLES:
        ins = insns(PADDED[kind] % pre, flags=flags)
        (top, end, body), = loops(ins)
        above = [i for i in ins if i.address < top]
        fill = []
        while above and is_filler(above[-1]):
            fill.insert(0, above.pop())
        size = sum(i.size for i in fill)
        jumped = bool(fill) and bool(above) and above[-1].mnemonic == "jmp" and target(above[-1]) == top
        start = top - size - (2 if jumped else 0)                    # where the loop would have started
        assert (size, jumped) == predicted(start % 16, body), (pre, start % 16, [text(i) for i in body[:4]])
        if size:
            assert top % 16 == 0
            assert [bytes(i.bytes).hex() for i in fill] == FILL_FOR[size]
        seen.add((16 - start % 16) % 16)
    assert len(seen) >= 8                                             # enough different distances were tried


@needs_compiler
def test_five_bytes_short_of_a_line_is_a_jump_over_three():
    # no filler is 5 bytes long: `jmp top` (2 bytes) and the 3-byte filler
    hits = 0
    for kind in sorted(PADDED):
        for pre in PREAMBLES:
            ins = insns(PADDED[kind] % pre)
            (top, end, body), = loops(ins)
            above = [i for i in ins if i.address < top]
            if len(above) >= 2 and bytes(above[-1].bytes).hex() == "8d4900" and above[-2].mnemonic == "jmp":
                assert bytes(above[-2].bytes).hex() == "eb03" and top % 16 == 0
                hits += 1
    assert hits >= 3


@needs_compiler
def test_a_short_index_against_a_short_local_bound_walks_a_pointer_after_all():
    t = [text(i) for i in one_loop("void __fastcall f(E* e, short n) { for (short i = 0; i < n; i++) g(e[i].b); }")[1]]
    assert not any(x.startswith("movsx") for x in t)
    assert any(x.startswith("add") and x.endswith(", 0xc") for x in t)
