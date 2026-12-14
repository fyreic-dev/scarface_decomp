"""The permuter's moves of 13 December 2026 (portal/scripts/permute.py), on small source strings.

No compiler is needed: each test gives a move a few lines of C++ and looks at the text that comes back.
A move picks its target at random, so a test tries a range of seeds and asks that the wanted rewrite is
among the results (and, where it matters, that an unwanted one never is).

    python3 -m pytest test_permute_moves.py -q -p no:cacheprovider
"""
import random
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
for p in (HERE, HERE.parent / "scripts"):           # beside the script, or in portal/tests/ next to scripts/
    if (p / "permute.py").exists() and str(p) not in sys.path:
        sys.path.insert(0, str(p))

import permute as P  # noqa: E402


def results(move, src, seeds=60, focus=None):
    """Every different text the move makes of src over a range of seeds (None when it changes nothing)."""
    P.FOCUS[:] = [focus] if focus else []
    out = []
    for seed in range(seeds):
        new = move(src, P.mask_strings(src), random.Random(seed))
        if new not in out:
            out.append(new)
    P.FOCUS[:] = []
    return out


def flat(text):
    return re.sub(r"\s+", " ", text).strip() if text else text


def flats(move, src, **kw):
    return [flat(x) for x in results(move, src, **kw) if x]


# ---------------------------------------------------------------- reading the source

def test_statements_of_a_block_are_split_with_their_bodies():
    src = "void f() { int a = 1; if (a) { g(); } else h(); for (;;) { k(); } { int b; } return; }"
    m = P.mask_strings(src)
    fn = P.functions(src, m)[0]
    kinds = [(s.kind, src[s.s:s.e]) for s in P.body_of(m, fn).subs]
    assert kinds == [("simple", "int a = 1;"), ("ctl", "if (a) { g(); } else h();"), ("ctl", "for (;;) { k(); }"),
                     ("block", "{ int b; }"), ("simple", "return;")]


def test_functions_are_found_with_class_and_const():
    src = ("struct V { float x; V(float a) : x(a) {} float Len() const { return x; } };\n"
           "namespace n { inline int twice(int a) { return a + a; } }\n"
           "void C::run(int a) { if (a) { stop(); } }\n")
    fns = {f.name: f for f in P.functions(src, P.mask_strings(src))}
    assert set(fns) == {"V", "Len", "twice", "C::run"}
    assert fns["Len"].is_const and fns["Len"].in_class and not fns["twice"].in_class
    assert fns["C::run"].cls == "C" and fns["C::run"].short == "run"


def test_the_function_under_test_is_the_named_one_else_the_last_free_one():
    src = "int sub_00401000(int a) { return a; }\nint other(int a) { return a; }\n"
    m = P.mask_strings(src)
    assert P.focus_function(src, m).name == "other"
    P.FOCUS[:] = ["sub_00401000"]
    try:
        assert P.focus_function(src, m).name == "sub_00401000"
    finally:
        P.FOCUS[:] = []


def test_declarations_are_told_from_other_statements():
    def names(stmt):
        return [(d.type, d.name) for d in P.parse_decl(stmt, 0, len(stmt))]
    assert names("const char* t2 = argv[2];") == [("const char*", "t2")]
    assert names("float distance, distanceAlong;") == [("float", "distance"), ("float", "distanceAlong")]
    assert names("math::Vector steerAt = a - b;") == [("math::Vector", "steerAt")]
    assert names("const State& state = e->Get();") == [("const State&", "state")]
    assert names("unsigned int n = 3, *p = 0;") == [("unsigned int", "n"), ("unsigned int*", "p")]
    for not_one in ("m_Stuck = false;", "return x;", "f(a, b);", "a->b = 3;", "delete p;", "x.y();"):
        assert names(not_one) == []


def test_signature_reads_a_declared_function():
    src = ('extern "C" __declspec(dllimport) int __cdecl atoi(const char*);\n'
           'extern "C" ScriptObject* __cdecl sub_00443A30(int handle, int flags);\n'
           "void f() { int x = atoi(s); return sub_00443A30(x, 0); }\n")
    m = P.mask_strings(src)
    assert P.signature(src, m, "atoi") == ("int", [("const char*", "")])
    assert P.signature(src, m, "sub_00443A30") == ("ScriptObject*", [("int", "handle"), ("int", "flags")])
    assert P.signature(src, m, "missing") is None


# ---------------------------------------------------------------- 1. sibling blocks

BLOCKS = """void f(float x, float y)
{
    Vec a;
    a.x = x;
    use(&a);
    Vec b;
    b.y = y;
    use(&b);
}
"""


def test_wrap_block_makes_a_block_of_a_run():
    got = flats(P.r_wrap_block, BLOCKS)
    assert flat(BLOCKS.replace("    Vec a;", "    { Vec a;").replace("use(&a);", "use(&a); }")) in got


def test_wrap_block_can_make_two_sibling_blocks_in_one_try():
    want = BLOCKS.replace("    Vec a;", "    { Vec a;").replace("use(&a);", "use(&a); }")
    want = want.replace("    Vec b;", "    { Vec b;").replace("use(&b);", "use(&b); }")
    assert flat(want) in flats(P.r_wrap_block, BLOCKS, seeds=200)


def test_wrap_block_never_cuts_a_declaration_off_from_its_uses():
    for new in flats(P.r_wrap_block, BLOCKS, seeds=200):
        assert "{ Vec a; }" not in new and "{ Vec a; a.x = x; }" not in new
        assert "{ Vec b; }" not in new and "{ Vec b; b.y = y; }" not in new


def test_unwrap_block_removes_braces_when_nothing_escapes():
    src = "void f(float x)\n{\n    { Vec a; a.x = x; use(&a); }\n    { Vec b; use(&b); }\n    done();\n}\n"
    got = flats(P.r_unwrap_block, src)
    assert flat(src.replace("{ Vec a; a.x = x; use(&a); }", "Vec a; a.x = x; use(&a);")) in got
    assert flat(src.replace("{ Vec b; use(&b); }", "Vec b; use(&b);")) in got


def test_unwrap_block_keeps_braces_when_a_name_would_clash_or_be_seen():
    clash = "void f()\n{\n    int a = 1;\n    { int a = 2; use(a); }\n}\n"
    seen = "void f()\n{\n    { int k = 2; use(k); }\n    use(k);\n}\n"
    assert results(P.r_unwrap_block, clash) == [None]
    assert results(P.r_unwrap_block, seen) == [None]


# ---------------------------------------------------------------- 2. helpers

MEMBER = """struct Vec { float x, y, z; };
class Car
{
public:
    void sub_0054EAD0(float t);
    bool Find(Vec& out, float& d);
    Vec m_Pos;
    Vec m_Heading;
    float m_Steer;
};

void Car::sub_0054EAD0(float t)
{
    float distance;
    Vec closest;
    Find(closest, distance);
    Vec steerAt = closest - m_Pos;
    steerAt.Normalise();
    Vec test = m_Heading;
    test.Cross(steerAt);
    float side = test.y;
    m_Steer = side * t;
}
"""


def test_extract_helper_makes_a_forceinline_member_in_the_class():
    got = flats(P.r_extract_helper, MEMBER, seeds=200, focus="sub_0054EAD0")
    want = [g for g in got if "__forceinline Vec PermHelper1() { float distance; Vec closest; Find(closest, distance); "
            "return closest - m_Pos; } void sub_0054EAD0(float t);" in g]
    assert want, "the closest-point run as a member helper, placed before the function's declaration"
    assert "{ Vec steerAt = PermHelper1(); steerAt.Normalise();" in want[0]


def test_extract_helper_passes_what_the_run_reads():
    got = flats(P.r_extract_helper, MEMBER, seeds=300, focus="sub_0054EAD0")
    assert any("__forceinline float PermHelper1(const Vec& steerAt) { Vec test = m_Heading; test.Cross(steerAt); "
               "return test.y; }" in g and "float side = PermHelper1(steerAt);" in g for g in got)


def test_extract_helper_never_hands_on_two_values_or_takes_a_return():
    for g in flats(P.r_extract_helper, MEMBER, seeds=300, focus="sub_0054EAD0"):
        body = g[g.index("PermHelper1("):g.index("void sub_0054EAD0(float t);")]
        assert not ("float distance;" in body and "Find(closest, distance)" not in body)
    src = "int f(int a)\n{\n    int b = a + 1;\n    if (b) return 2;\n    int c = b;\n    use(c);\n    return c;\n}\n"
    for g in flats(P.r_extract_helper, src, seeds=100):
        helper = g[:g.index("int f(int a)")]
        assert "return 2" not in helper


def test_extract_helper_for_a_free_function_goes_above_it_and_can_end_in_an_assignment():
    src = ("extern int g(int);\n"
           "int f(int a)\n{\n    int total = 0;\n    int k = g(a);\n    total = k + a;\n    return total;\n}\n")
    got = flats(P.r_extract_helper, src, seeds=200)
    assert ("extern int g(int); __forceinline int PermHelper1(int a) { int k = g(a); return k + a; } "
            "int f(int a) { int total = 0; total = PermHelper1(a); return total; }") in got


def test_extract_two_helpers_takes_two_runs_at_once():
    got = flats(P.r_extract_two_helpers, MEMBER, seeds=200, focus="sub_0054EAD0")
    both = [g for g in got if "PermHelper1(" in g and "PermHelper2(" in g]
    assert both
    assert any("Vec steerAt = PermHelper1();" in g and "float side = PermHelper2(steerAt);" in g for g in both)
    for g in both:                                   # both definitions are there, in order
        assert g.index("__forceinline") < g.index("PermHelper2(") < g.index("void Car::sub_0054EAD0")


def test_extract_helper_names_do_not_collide():
    once = [r for r in results(P.r_extract_helper, MEMBER, seeds=50, focus="sub_0054EAD0") if r][0]
    for g in flats(P.r_extract_helper, once, seeds=100, focus="sub_0054EAD0"):
        assert len(re.findall(r"__forceinline \w[\w:&* ]* PermHelper1\(", g)) == 1


# ---------------------------------------------------------------- 3. call nesting

CALLS = ('extern "C" Obj* __cdecl find(int id);\nextern "C" void __cdecl use(Obj* o, int n);\n'
         "void f(int a)\n{\n    Obj* o = find(a);\n    use(o, 2);\n}\n")
NESTED = ('extern "C" Obj* __cdecl find(int id);\nextern "C" void __cdecl use(Obj* o, int n);\n'
          "void f(int a)\n{\n    use(find(a), 2);\n}\n")


def test_nest_call_puts_the_call_inside_the_next_one():
    assert flats(P.r_nest_call, CALLS) == [flat(NESTED)]


def test_nest_call_leaves_a_local_that_is_used_twice_or_assigned():
    twice = CALLS.replace("use(o, 2);", "use(o, 2);\n    use(o, 3);")
    assigned = CALLS.replace("use(o, 2);", "o = 0;")
    assert results(P.r_nest_call, twice) == [None]
    assert results(P.r_nest_call, assigned) == [None]


def test_unnest_call_gives_the_inner_call_a_local_of_its_return_type():
    got = flats(P.r_unnest_call, NESTED)
    assert got == [flat(NESTED.replace("    use(find(a), 2);", "    Obj* t1 = find(a);\n    use(t1, 2);"))]


def test_unnest_call_needs_to_know_the_type():
    src = "void f(int a)\n{\n    use(mystery(a), 2);\n}\n"
    assert results(P.r_unnest_call, src) == [None]
    cast = "void f(Base* a)\n{\n    use(dynamic_cast<Obj*>(a), 2);\n}\n"
    assert flat("void f(Base* a) { Obj* t1 = dynamic_cast<Obj*>(a); use(t1, 2); }") in flats(P.r_unnest_call, cast)


# ---------------------------------------------------------------- 4. float comparisons

def test_float_compare_gives_the_other_three_spellings():
    src = "int f(float a, float b)\n{\n    if (a < b) return 1;\n    return 0;\n}\n"
    got = flats(P.r_float_compare, src)
    for form in ("if (b > a)", "if (!(a >= b))", "if (!(b <= a))"):
        assert flat(src.replace("if (a < b)", form)) in got
    assert len(got) == 3


def test_float_compare_reads_a_negated_form_back():
    src = "int f(float a, float b)\n{\n    return !(a >= b) ? 1 : 0;\n}\n"
    got = flats(P.r_float_compare, src)
    assert flat(src.replace("!(a >= b)", "(a < b)")) in got
    assert flat(src.replace("!(a >= b)", "(b > a)")) in got
    assert flat(src.replace("!(a >= b)", "!(b <= a)")) in got


def test_float_compare_takes_whole_operands_and_every_operator():
    src = "void f(float* p, float lo)\n{\n    if (p->x * 2.0f <= lo + 1.0f && p->y >= 0.5f) g();\n}\n"
    got = flats(P.r_float_compare, src)
    assert flat(src.replace("p->x * 2.0f <= lo + 1.0f", "lo + 1.0f >= p->x * 2.0f")) in got
    assert flat(src.replace("p->x * 2.0f <= lo + 1.0f", "!(p->x * 2.0f > lo + 1.0f)")) in got
    assert flat(src.replace("p->y >= 0.5f", "!(p->y < 0.5f)")) in got
    assert flat(src.replace("p->y >= 0.5f", "0.5f <= p->y")) in got


def test_float_compare_leaves_templates_arrows_and_shifts_alone():
    src = ("template <class T> inline T Min(const T& a, const T& b) { return a; }\n"
           "void f(Base* b, int n)\n{\n    Obj* o = dynamic_cast<Obj*>(b);\n    o->x = n << 2;\n    o->y = n >> 1;\n}\n")
    assert results(P.r_float_compare, src) == [None]


def test_float_compare_prefers_floats_but_takes_ints_too():
    src = "int f(float a, int n)\n{\n    if (n > 3) return 1;\n    if (a > 0.0f) return 2;\n    return 0;\n}\n"
    got = flats(P.r_float_compare, src, seeds=200)
    assert flat(src.replace("a > 0.0f", "0.0f < a")) in got and flat(src.replace("n > 3", "3 < n")) in got
    P.FOCUS[:] = []
    hits = [P.r_float_compare(src, P.mask_strings(src), random.Random(s)) for s in range(200)]
    assert sum("n > 3" in h for h in hits) > 140          # the int one is the rarer target


# ---------------------------------------------------------------- 5. ternary tails

TAILS = """extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
class ScriptObject { public: virtual ~ScriptObject(); };
class GameSimObject : public ScriptObject { public: virtual ~GameSimObject(); };
extern "C" ScriptObject* __cdecl sub_00443A30(int handle, int flags);
extern "C" ScriptObject* __cdecl sub_00444540(const char* name, int flags);
class Class_00561180 { public: void sub_00561180(GameSimObject* a1, int a2); };
extern "C" void __cdecl sub_0056A580(Class_00561180* obj, int argc, const char** argv)
{
    int id = atoi(argv[2]);
    ScriptObject* o = id > 0 ? sub_00443A30(id, 0) : sub_00444540(argv[2], 0);
    GameSimObject* g = dynamic_cast<GameSimObject*>(o);
    obj->sub_00561180(g, 0);
}
"""


def test_ternary_tails_makes_two_helpers_that_end_the_same_way():
    got = flats(P.r_ternary_tails, TAILS, focus="sub_0056A580")
    assert len(got) == 1
    g = got[0]
    assert ("__forceinline GameSimObject* PermTail1(int p0) { ScriptObject* o = sub_00443A30(p0, 0); "
            "return dynamic_cast<GameSimObject*>(o); }") in g
    assert ("__forceinline GameSimObject* PermTail2(const char* p0) { ScriptObject* o = sub_00444540(p0, 0); "
            "return dynamic_cast<GameSimObject*>(o); }") in g
    assert "int id = atoi(argv[2]); GameSimObject* g = id > 0 ? PermTail1(id) : PermTail2(argv[2]); obj->" in g
    assert g.index("PermTail2(const char* p0)") < g.index('extern "C" void __cdecl sub_0056A580')


def test_ternary_tails_takes_the_cast_out_of_a_statement_that_uses_other_locals():
    src = TAILS.replace("    GameSimObject* g = dynamic_cast<GameSimObject*>(o);\n    obj->sub_00561180(g, 0);",
                        "    obj->sub_00561180(dynamic_cast<GameSimObject*>(o), 0);")
    got = flats(P.r_ternary_tails, src, focus="sub_0056A580")
    assert len(got) == 1
    assert "return dynamic_cast<GameSimObject*>(o); }" in got[0] and "__forceinline GameSimObject* PermTail2(const char* p0)" in got[0]
    assert "int id = atoi(argv[2]); obj->sub_00561180(id > 0 ? PermTail1(id) : PermTail2(argv[2]), 0); }" in got[0]


def test_ternary_tails_wants_the_tail_to_use_only_the_result():
    other_local = TAILS.replace("dynamic_cast<GameSimObject*>(o);", "pick(o, id);")
    used_later = TAILS.replace("obj->sub_00561180(g, 0);", "obj->sub_00561180(g, o != 0);")
    not_calls = TAILS.replace("sub_00444540(argv[2], 0);", "0;")
    for src in (other_local, used_later, not_calls):
        assert results(P.r_ternary_tails, src, focus="sub_0056A580") == [None]


def test_ternary_tails_with_a_tail_that_returns_nothing_uses_if_else():
    src = ('extern "C" Obj* __cdecl a(int n);\nextern "C" Obj* __cdecl b(int n);\n'
           "void f(int n)\n{\n    Obj* o = n ? a(n) : b(3);\n    Release(o);\n}\n")
    got = flats(P.r_ternary_tails, src)
    assert len(got) == 1
    assert "__forceinline void PermTail1(int p0) { Obj* o = a(p0); Release(o); }" in got[0]
    assert "__forceinline void PermTail2() { Obj* o = b(3); Release(o); }" in got[0]
    assert "{ if (n) PermTail1(n); else PermTail2(); }" in got[0]


# ---------------------------------------------------------------- 6. a local between two calls

HOIST = ('#include <math.h>\nextern "C" double __cdecl sub_004C0880(const char* text);\n'
         'extern "C" float DAT_007B8FE8, DAT_007FD314, DAT_007B8FE4;\n'
         'extern "C" void __cdecl sub_0040B2C0(int a1, int argc, const char** argv)\n{\n'
         "    DAT_007B8FE8 = (float)sub_004C0880(argv[1]) * 0.017453292f;\n"
         "    DAT_007FD314 = (float)cos(DAT_007B8FE8);\n"
         "    DAT_007B8FE4 = (float)sub_004C0880(argv[2]) * 0.017453292f;\n}\n")


def test_hoist_arg_reads_a_later_argument_before_an_earlier_statement():
    got = flats(P.r_hoist_arg, HOIST, seeds=200, focus="sub_0040B2C0")
    moved = HOIST.replace("sub_004C0880(argv[2])", "sub_004C0880(t1)")
    for before in ("    DAT_007B8FE8 =", "    DAT_007FD314 =", "    DAT_007B8FE4 ="):
        assert flat(moved.replace(before, "    const char* t1 = argv[2];\n" + before)) in got


def test_hoist_arg_never_goes_above_the_declaration_of_what_it_reads():
    src = ('extern "C" void __cdecl use(int n);\n'
           "void f(int* p)\n{\n    start();\n    int k = p[0];\n    middle();\n    use(k + 1);\n}\n")
    got = flats(P.r_hoist_arg, src, seeds=200)
    assert flat(src.replace("    middle();\n    use(k + 1);", "    int t1 = k + 1;\n    middle();\n    use(t1);")) in got
    for g in got:
        assert g.index("int k = p[0];") < g.index("int t1 = k + 1;")


def test_inline_local_is_the_way_back():
    src = HOIST.replace("sub_004C0880(argv[2])", "sub_004C0880(t2)").replace(
        "    DAT_007B8FE8 =", "    const char* t2 = argv[2];\n    DAT_007B8FE8 =")
    assert flats(P.r_inline_local, src, focus="sub_0040B2C0") == [flat(HOIST)]


def test_inline_local_puts_brackets_round_what_needs_them():
    src = "int f(int a, int b)\n{\n    int s = a + b;\n    g();\n    return s * 2;\n}\n"
    assert flats(P.r_inline_local, src) == [flat("int f(int a, int b) { g(); return (a + b) * 2; }")]


def test_inline_local_does_not_move_a_read_into_a_loop_or_a_branch():
    loop = "void f(int a)\n{\n    int s = g(a);\n    h();\n    while (a--) use(s);\n}\n"
    branch = "void f(int a)\n{\n    int s = g(a);\n    h();\n    if (a) use(s);\n}\n"
    assert results(P.r_inline_local, loop) == [None]
    assert results(P.r_inline_local, branch) == [None]


def test_local_for_store_keeps_the_stored_value_in_a_local():
    got = flats(P.r_local_for_store, HOIST, seeds=200, focus="sub_0040B2C0")
    want = HOIST.replace("    DAT_007B8FE8 = (float)sub_004C0880(argv[1]) * 0.017453292f;\n    DAT_007FD314 = (float)cos(DAT_007B8FE8);",
                         "    float v1 = (float)sub_004C0880(argv[1]) * 0.017453292f;\n    DAT_007B8FE8 = v1;\n"
                         "    DAT_007FD314 = (float)cos(v1);")
    assert flat(want) in got


# ---------------------------------------------------------------- 7. static on a helper

def test_static_helper_toggles_static_on_a_noinline_function():
    plain = ("__declspec(noinline) const char* sub_00493510(const char* s, int i) { return s + i; }\n"
             "const char* f(const char* s) { return sub_00493510(s, 1); }\n")
    made = flats(P.r_static_helper, plain)
    assert made == [flat("static " + plain)]
    assert flats(P.r_static_helper, "static " + plain) == [flat(plain)]


def test_static_helper_takes_extern_c_off_the_definition_and_its_declaration():
    src = ('extern "C" int __cdecl helper(int a);\n'
           'extern "C" __declspec(noinline) int __cdecl helper(int a) { return a; }\n'
           "int f(int a) { return helper(a); }\n")
    assert flats(P.r_static_helper, src) == [flat("static int __cdecl helper(int a);\n"
                                                  "static __declspec(noinline) int __cdecl helper(int a) { return a; }\n"
                                                  "int f(int a) { return helper(a); }\n")]


def test_static_helper_wants_a_noinline_function():
    assert results(P.r_static_helper, "int helper(int a) { return a; }\nint f(int a) { return helper(a); }\n") == [None]


# ---------------------------------------------------------------- 8. linkage of address-named data

DATA = ('extern "C" float DAT_007B8FE8, DAT_007FD314;\nextern int DAT_00700010;\nextern "C" int DAT_00700020[4];\n'
        'extern "C" int DAT_00700030;\n// extern "C" int DAT_00700040;\n'
        "void f(int a)\n{\n    DAT_007B8FE8 = DAT_007FD314;\n    use(&DAT_00700030);\n    DAT_00700010 = DAT_00700020[a];\n}\n")


def test_data_linkage_makes_extern_data_static():
    got = flats(P.r_data_linkage, DATA)
    one = DATA.replace('extern "C" float DAT_007B8FE8', "static float DAT_007B8FE8")
    two = DATA.replace("extern int DAT_00700010", "static int DAT_00700010")
    assert flat(one) in got and flat(two) in got
    assert flat(one.replace("extern int DAT_00700010", "static int DAT_00700010")) in got      # all at once


def test_data_linkage_leaves_arrays_comments_and_data_whose_address_is_taken():
    for g in flats(P.r_data_linkage, DATA, seeds=200):
        assert 'extern "C" int DAT_00700020[4];' in g
        assert 'extern "C" int DAT_00700030;' in g
        assert '// extern "C" int DAT_00700040;' in g


def test_data_linkage_goes_back_to_extern():
    src = "static float DAT_007B8FE8, DAT_007FD314;\nvoid f() { DAT_007B8FE8 = DAT_007FD314; }\n"
    assert flats(P.r_data_linkage, src) == [flat(src.replace("static float", 'extern "C" float'))]


def test_data_linkage_wants_address_named_data():
    assert results(P.r_data_linkage, "extern int counter;\nstatic int other;\nvoid f() { counter = other; }\n") == [None]


# ---------------------------------------------------------------- 9. a float literal given a name

CONSTANT = ("#include <math.h>\nstruct S { float m; };\n"
            "float sub_0054CD70(float desired, float k)\n{\n    float clamp = desired * 0.125f;\n"
            "    return clamp / 8.0f + k;\n}\n")
NOTE = "; to be named DAT_<the address the game reads there>"


def test_named_constant_replaces_a_literal_factor_by_an_extern_const():
    got = flats(P.r_named_constant, CONSTANT)
    decl = "#include <math.h> extern const float PERM_CONST_1; // was %s" + NOTE + " struct S"
    assert any(decl % "0.125f" in g and "float clamp = desired * PERM_CONST_1;" in g for g in got)
    assert any(decl % "8.0f" in g and "return clamp / PERM_CONST_1 + k;" in g for g in got)
    assert any(decl % "1 / 8.0f" in g and "return clamp * PERM_CONST_1 + k;" in g for g in got)
    assert len(got) == 3


def test_named_constant_takes_only_factors_and_fresh_names():
    assert results(P.r_named_constant, "float f(float a) { return a + 1.5f; }\n") == [None]
    assert results(P.r_named_constant, "int f(int a) { return a * 2; }\n") == [None]
    once = [r for r in results(P.r_named_constant, CONSTANT) if "desired * PERM_CONST_1" in r][0]
    again = flats(P.r_named_constant, once)
    assert again and all("extern const float PERM_CONST_2;" in g and "extern const float PERM_CONST_1;" in g for g in again)
    double = flats(P.r_named_constant, "double f(double a) { return a * 2.5; }\n")
    assert double and all("extern const double PERM_CONST_1;" in g for g in double)


def test_tie_constants_names_the_constant_for_the_address_the_check_found():
    once = [r for r in results(P.r_named_constant, CONSTANT) if "desired * PERM_CONST_1" in r][0]
    tied = P.tie_constants(once, {"PERM_CONST_1": 0x00746134})
    assert "extern const float DAT_00746134;    // was 0.125f\n" in tied
    assert "float clamp = desired * DAT_00746134;" in tied and "PERM_CONST" not in tied
    assert P.tie_constants(once, {}) == once


# ---------------------------------------------------------------- nothing here may stop the permuter

ODD = ["", "}", "{", "((((", "void f( {", "int f() { return 1; ", "#include <a.h>\n", "void f() { if (a < b) }",
       "void f() { x = c ? g( : h(); }", "template <class T> struct S { T v; };", "void f() { do { } }",
       "class C { public: C() : a(1), b(2) {} int a, b; };", "void f() { case 1: default: ; }",
       'void f() { const char* s = "{ ( ? : < > ;"; }', "extern \"C\" float DAT_007B8FE8",
       "void f() { int a = 1; { int b = a; } } }", "int f(int a) { return a ? f(a - 1) : ; }",
       "void C::f() { int a = g(); h(a); }", "__declspec(noinline) int", "\x00\x01 void f() { ; ; ; }"]


def test_every_new_move_takes_odd_source_without_raising():
    for src in ODD + [BLOCKS, MEMBER, CALLS, NESTED, TAILS, HOIST, DATA, CONSTANT]:
        for cut in (len(src), len(src) // 2, len(src) // 3):
            text = src[:cut]
            for move in P.NEW_REWRITES:
                for seed in range(4):
                    new = move(text, P.mask_strings(text), random.Random(seed))
                    assert new is None or isinstance(new, str)


def test_mutate_with_all_moves_never_raises_and_keeps_working_on_its_own_output():
    assert set(P.NEW_REWRITES) <= set(P.REWRITES)
    for src in (BLOCKS, MEMBER, CALLS, TAILS, HOIST, DATA, CONSTANT):
        rng = random.Random(7)
        body = src
        for _ in range(60):
            body = P.mutate(body, rng)
            assert isinstance(body, str) and body


def test_every_new_move_is_listed_and_documented():
    names = {f.__name__ for f in P.NEW_REWRITES}
    assert names == {"r_wrap_block", "r_unwrap_block", "r_extract_helper", "r_extract_two_helpers", "r_nest_call",
                     "r_unnest_call", "r_float_compare", "r_ternary_tails", "r_hoist_arg", "r_inline_local",
                     "r_local_for_store", "r_static_helper", "r_data_linkage", "r_named_constant",
                     "r_call_arms", "r_bool_helper"}
    assert all(f.__doc__ for f in P.NEW_REWRITES)


# ---------------------------------------------------------------- one call per arm (14 December 2026)

def test_call_arms_splits_a_picked_argument_into_two_calls():
    src = "void f(int argc, const char** argv)\n{\n    sub_006785B0(argc == 2 ? argv[1] : DAT_0072FC64);\n}\n"
    outs = flats(P.r_call_arms, src)
    assert "void f(int argc, const char** argv) { if (argc == 2) sub_006785B0(argv[1]); " \
           "else sub_006785B0(DAT_0072FC64); }" in outs


def test_call_arms_joins_two_calls_that_differ_in_one_argument():
    src = "void C::f()\n{\n    if (m_A == m_B)\n        g_Hud->Show(2, x);\n    else\n        g_Hud->Show(1, x);\n}\n"
    outs = flats(P.r_call_arms, src)
    assert "void C::f() { g_Hud->Show((m_A == m_B) ? 2 : 1, x); }" in outs
    src = "void f()\n{\n    if (a) { g(1, x); } else { g(1, y); }\n}\n"
    assert "void f() { g(1, a ? x : y); }" in flats(P.r_call_arms, src)


def test_call_arms_leaves_other_shapes_alone():
    for src in ("void f()\n{\n    if (a) g(1, x); else h(1, y);\n}\n",        # two callees
                "void f()\n{\n    if (a) g(1, x); else g(2, y);\n}\n",        # two arguments differ
                "int f()\n{\n    return a ? b : c;\n}\n",                      # no call
                "void f()\n{\n    if (a) { g(x); h(); } else { g(y); h(); }\n}\n"):
        assert flats(P.r_call_arms, src) == []


# ---------------------------------------------------------------- an inline bool helper (14 December 2026)

BUY = """class C {
public:
    bool Make(unsigned int n, int value);
    E* m_First;
    E* m_End;
};

bool C::Make(unsigned int n, int value)
{
    if (m_First) {
        return false;
    }
    if (n > 0) {
        E* p = (E*)OperatorNew(n * sizeof(E));
        m_First = p;
        if (p) {
            m_End = p + n;
            Fill(p, n, value);
            return true;
        }
    }
    m_First = 0;
    m_End = 0;
    return false;
}
"""


def test_bool_helper_moves_the_allocation_into_a_helper_and_the_fill_after_it():
    """0x00474790's spelling before and after (docs/COMPILER_NOTES.md, "Why the game and a rebuild swap two
    values"): 70 of 94 bytes as written above, 94 of 94 with the helper."""
    outs = flats(P.r_bool_helper, BUY, focus="Make")
    want = ("class C { public: inline bool PermBool1(unsigned int n) { if (n > 0) { E* p = (E*)OperatorNew(n * sizeof(E)); "
            "m_First = p; if (p) { m_End = p + n; return true; } } m_First = 0; m_End = 0; return false; } "
            "bool Make(unsigned int n, int value); E* m_First; E* m_End; }; "
            "bool C::Make(unsigned int n, int value) { if (m_First) { return false; } if (!PermBool1(n)) { return false; } "
            "Fill(m_First, n, value); return true; }")
    assert want in outs
    # the helper can also take the first test, or be __forceinline; `value` is never handed to it
    assert any("if (m_First) { return false; } if (n > 0)" in o.split("bool Make")[0] for o in outs)
    assert all("PermBool1(n, value)" not in o for o in outs)


def test_bool_helper_also_writes_the_flag_tested_after_the_join():
    outs = flats(P.r_bool_helper, BUY, focus="Make")
    flag = [o for o in outs if "permOk1" in o]
    assert flag
    f = flag[0]
    assert "bool permOk1 = false;" in f and "{ permOk1 = true; goto PermDone1; }" in f
    assert f.endswith("PermDone1: if (!permOk1) { return false; } Fill(m_First, n, value); return true; }")
    assert "return true; } }" not in f.split("PermDone1:")[0]


def test_bool_helper_in_a_free_function_takes_the_parameters_it_reads():
    src = ("bool Ready(Obj* o, int k)\n{\n    int t = Look(k);\n    if (t > 3) {\n        g_Count = t;\n"
           "        Note(o, k);\n        return true;\n    }\n    return false;\n}\n")
    outs = flats(P.r_bool_helper, src)
    assert ("__forceinline bool PermBool1(int k) { int t = Look(k); if (t > 3) { g_Count = t; return true; } "
            "return false; } bool Ready(Obj* o, int k) { if (!PermBool1(k)) { return false; } Note(o, k); return true; }") in outs


def test_bool_helper_leaves_other_shapes_alone():
    for src in (BUY.replace("bool C::Make", "int C::Make").replace("bool Make", "int Make"),   # not bool
                BUY.replace("m_End = p + n;\n            Fill(p, n, value);\n", ""),       # nothing to move out
                BUY.replace("return false;\n}\n", "return m_End != 0;\n}\n"),               # another return
                BUY.replace("        return false;\n    }\n    if (n", "        return true;\n    }\n    if (n"),
                BUY.replace("Fill(p, n, value);", "Fill(q, n, value);").replace("m_First = p;", "E* q = p;")):
        assert flats(P.r_bool_helper, src, focus="Make") == [], src
