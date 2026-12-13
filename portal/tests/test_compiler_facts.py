"""The compiler facts docs/COMPILER_NOTES.md and the AI helper's instructions rely on, checked by compiling.

Each test is one section of the notes. They need the real compiler (cl.exe 13.10.3052) and are skipped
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


def lines(src: str, name: str, flags: str = G7) -> list:
    """One function's instructions as 'mnemonic operands'."""
    r = MV.compile_cpp(src, flags)
    assert r.ok, r.error
    fn = next(f for f in MV.CoffObject(r.obj).functions() if name in f.name)
    return [f"{i.mnemonic} {i.op_str}".strip() for i in MD.disasm(fn.code, 0)]


def after_compare(ins: list) -> tuple:
    """(the compare, the mask of `test ah`, the jump) of the first float compare."""
    k = next(i for i, x in enumerate(ins) if x.startswith("fnstsw"))
    test = next(x for x in ins[k + 1:k + 4] if x.startswith("test"))
    jump = next(x for x in ins[k + 1:k + 5] if x.startswith("j"))
    return ins[k - 1].split()[0], int(test.split(",")[1], 0), jump.split()[0]


S = "struct S { float a, b, c; int r; };\nvoid g(S*);\n"
# operator: (mask, jump over the body when false, jump away when true)
FLOAT_TABLE = {"<": (5, "jp", "jnp"), "<=": (0x41, "jp", "jnp"), ">": (0x41, "jne", "je"), ">=": (1, "jne", "je"),
               "==": (0x44, "jp", "jnp"), "!=": (0x44, "jnp", "jp")}


@needs_compiler
@pytest.mark.parametrize("op", sorted(FLOAT_TABLE))
def test_a_float_comparison_says_its_operator(op):
    mask, when_false, when_true = FLOAT_TABLE[op]
    body = lines(S + f"void __fastcall f(S* p) {{ if (p->a {op} p->b) p->r = 1; }}", "f@")
    assert after_compare(body)[1:] == (mask, when_false)
    early = lines(S + f"void __fastcall f(S* p) {{ if (p->a {op} p->b) return; g(p); }}", "f@")
    assert after_compare(early)[1:] == (mask, when_true)
    if op in ("==", "!="):                                   # both sides are loaded, the right one first
        assert body[:3] == ["fld dword ptr [ecx + 4]", "fld dword ptr [ecx]", "fucompp"]
    else:
        assert body[:2] == ["fld dword ptr [ecx]", "fcomp dword ptr [ecx + 4]"]      # the left side is loaded


@needs_compiler
def test_equal_to_a_constant_is_not_a_float_compare():
    body = lines(S + "void __fastcall f(S* p) { if (p->a == 10.0f) p->r = 1; }", "f@")
    assert body[0] == "cmp dword ptr [ecx], 0x41200000" and not [x for x in body if x.startswith("fnstsw")]


V = ("struct Vec { float x, y, z; Vec() {} };\nvoid use(Vec* v);\n")


def frame(src: str) -> int:
    first = next(x for x in lines(V + src, "f") if x.startswith("sub esp"))
    return int(first.split(",")[1], 0)


@needs_compiler
def test_two_locals_share_a_stack_slot_only_out_of_the_functions_own_block():
    assert frame("void __cdecl f() { Vec a; use(&a); Vec b; use(&b); }") == 24            # the same block
    assert frame("void __cdecl f() { { Vec a; use(&a); } { Vec b; use(&b); } }") == 12    # sibling blocks
    assert frame("void __cdecl f() { Vec a; use(&a); { Vec b; use(&b); } }") == 24        # nested
    assert frame("void __cdecl f() { { Vec a; use(&a); } Vec b; use(&b); }") == 24
    two = "inline void i1() { Vec a; use(&a); } inline void i2() { Vec b; use(&b); }\n"
    assert frame(two + "void __cdecl f() { i1(); i2(); }") == 12                          # two expanded functions
    assert frame("inline void i1() { Vec a; use(&a); }\nvoid __cdecl f() { i1(); Vec b; use(&b); }") == 24


C = 'extern "C" { int __cdecl a2(int, int); void __cdecl v2(int, int); }\nstruct O { void m(int, int); };\n'


def calls_and_cleanup(src: str) -> list:
    out = []
    for x in lines(C + src, "?f@"):
        if x.startswith("call"):
            out.append("call")
        elif x.startswith("add esp"):
            out.append(x)
    return out


@needs_compiler
def test_stack_cleanup_says_whether_a_result_went_through_a_local():
    assert calls_and_cleanup("void __cdecl f(int x) { v2(x, 1); v2(x, 2); v2(x, 3); }") == \
        ["call", "call", "call", "add esp, 0x18"]
    assert calls_and_cleanup("void __cdecl f(int x) { int r = a2(x, 1); v2(r, 2); }") == ["call", "call", "add esp, 0x10"]
    assert calls_and_cleanup("void __cdecl f(int x) { v2(a2(x, 1), 2); }") == ["call", "add esp, 8", "call", "add esp, 8"]
    assert calls_and_cleanup("void __cdecl f(O* o, int x) { int r = a2(x, 1); o->m(r, 0); }") == ["call", "add esp, 8", "call"]


HELPER = '''
extern "C" int __cdecl sub_00402000(int, int, int);
%s __declspec(noinline) int helper(int a, int b, const char* text)
{
    int n = sub_00402000(a, b, (int)text);
    if (n == 0)
        return 0;
    return sub_00402000(n, n, n) + 1;
}
extern "C" const char DAT_00800000[];
extern "C" int __cdecl caller(int a, int b) { return helper(a, b, DAT_00800000); }
'''


@needs_compiler
def test_a_static_function_is_handed_an_argument_in_a_register():
    def pushes(storage: str) -> int:
        body = lines(HELPER % storage, "_caller")
        leave = next(i for i, x in enumerate(body) if x.startswith(("call", "jmp")))
        return len([x for x in body[:leave] if x.startswith("push")])
    assert pushes("") == 3                       # an ordinary function: all three on the stack
    assert pushes("static") < 3                  # file-local: the compiler picks registers (here for all three)
    static = lines(HELPER % "static", "_caller")
    assert len([x for x in static if re.match(r"mov e[a-d]x, ", x)]) >= 3 - pushes("static")


TAILS = '''
extern "C" { void* __cdecl byNumber(int, int); void* __cdecl byName(const char*, int); int __cdecl cast(void*, int, int, int, int); }
struct O { void m(int, int); };
inline int NumberCast(int n) { void* o = byNumber(n, 0); return cast(o, 0, 1, 2, 0); }
inline int NameCast(const char* s) { void* o = byName(s, 0); return cast(o, 0, 1, 2, 0); }
extern "C" void __cdecl f(O* obj, int id, const char* name) { int g = id > 0 ? NumberCast(id) : NameCast(name); obj->m(g, 0); }
'''


@needs_compiler
def test_two_arms_that_end_the_same_way_get_one_ending():
    body = lines(TAILS, "_f")
    calls = [x for x in body if x.startswith("call")]
    assert len(calls) == 4                                   # two lookups, ONE cast, the member call
    assert [x for x in body if x.startswith("add esp")] == ["add esp, 0x1c"]      # 8 and 0x14 cleaned up together


@needs_compiler
def test_g7_pops_both_float_values_in_the_compare_and_g6_does_not():
    src = S + ("template<class T> inline T Min(const T& a, const T& b) { return a < b ? a : b; }\n"
               "void __fastcall f(S* p) { float x = p->a; float lim = Min(10.0f, p->b * 0.125f); "
               "if (x < lim) p->c += 1.0f; else p->c = 0.0f; }")
    assert "fcompp" in [x.split()[0] for x in lines(src, "f@", G7)]
    assert "fcompp" not in [x.split()[0] for x in lines(src, "f@", G6)]


READS = '''
#include <math.h>
extern "C" double __cdecl parse(const char* text);
%s
extern "C" void __cdecl f(int a1, int argc, const char** argv)
{
    float first = (float)parse(argv[1]) * 0.5f;
    A1 = first;
    C1 = (float)cos((double)first);
    float second = (float)parse(argv[2]) * 0.5f;
    A2 = second;
    C2 = (float)cos((double)second);
}
'''


def read_then_store(decl: str) -> tuple:
    """Where the read of argv[2] and the first store come in the function."""
    body = lines(READS % decl, "_f")
    read = next(i for i, x in enumerate(body) if "[esi + 8]" in x)
    store = next(i for i, x in enumerate(body) if x.startswith("fst"))
    return read, store, body[read].split()[1].rstrip(",")


@needs_compiler
def test_a_read_moves_above_a_store_only_when_the_stored_global_is_file_local():
    read, store, reg = read_then_store("static float A1, C1, A2, C2;")
    assert read < store and reg == "ecx"                         # read and pushed first, in a scratch register
    read, store, _reg = read_then_store('extern "C" float A1, C1, A2, C2;')
    assert read > store                                          # an extern global holds the read back
    taken = "static float A1, C1, A2, C2;\nfloat* where() { return &A1; }"
    read, store, _reg = read_then_store(taken)
    assert read > store                                          # so does a static whose address is taken


@needs_compiler
def test_a_value_read_inside_the_call_goes_in_a_scratch_register_and_a_local_takes_the_dead_one():
    inside = lines(READS % "static float A1, C1, A2, C2;", "_f")
    assert "mov ecx, dword ptr [esi + 8]" in inside
    local = READS.replace("float second = (float)parse(argv[2]) * 0.5f;", "float second = (float)parse(t2) * 0.5f;") \
                 .replace("    A1 = first;", "    const char* t2 = argv[2];\n    A1 = first;")
    assert "mov esi, dword ptr [esi + 8]" in lines(local % 'extern "C" float A1, C1, A2, C2;', "_f")


ORDER = '''
template <class T> inline T Min(const T& a, const T& b) { return a < b ? a : b; }
inline float Abs(float value) { float copy = value; *(unsigned int*)&copy &= 0x7FFFFFFF; return copy; }
struct Engine { char pad[0x70]; float z; };
%s
struct Car {
    Engine* e; float kmh; float last; float timer; bool stuck;
    void Check(float dt);
};
void Car::Check(float dt)
{
    if (stuck) return;
    float desired = Min(last, kmh / 3.6f);
    const float mySpeed = Abs(e->z);
    float lowest = Min(10.0f, %s);
    if (mySpeed < lowest) timer += dt; else timer = 0.0f;
    if (timer > 0.7f) { stuck = true; timer = 1.25f; }
}
'''


def mask_before_compare(decl: str, expr: str, flags: str = G7) -> bool:
    """True when the integer `and` that takes the absolute value comes before the float compare."""
    ins = lines(ORDER % (decl, expr), "Check", flags)
    mask = next(i for i, x in enumerate(ins) if x.startswith("and") and "0x7fffffff" in x)
    compare = next(i for i, x in enumerate(ins) if x.startswith("fcomp"))
    return mask < compare


@needs_compiler
@pytest.mark.parametrize("flags", [G7, G6])
def test_a_constant_the_compiler_cannot_see_changes_the_order_of_independent_instructions(flags):
    assert mask_before_compare("", "desired * 0.125f", flags)                       # a literal
    assert mask_before_compare("", "desired / 8.0f", flags)                         # the same literal, by division
    assert mask_before_compare("static const float k = 0.125f;", "desired * k", flags)
    assert not mask_before_compare("extern const float k;", "desired * k", flags)   # the game's order at 0x0054CD70
    assert not mask_before_compare("extern float k;", "desired * k", flags)
