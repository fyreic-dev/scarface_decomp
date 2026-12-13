"""Float (x87) expressions: the facts in docs/COMPILER_NOTES.md ("Float math: reading the expression off the bytes"), checked by compiling.

Same pattern as portal/tests/test_compiler_facts.py: each test is one rule of the notes. They need the real
compiler (cl.exe 13.10.3052) and are skipped without it. If one fails, the notes are wrong for this compiler:
fix the notes, not the test.
"""
import re
import pytest
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

import msvc_verify as MV
from conftest import needs_compiler

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
G6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
MD = Cs(CS_ARCH_X86, CS_MODE_32)
_DONE = {}


def build(src: str, flags: str = G7) -> dict:
    """Every function of one source: {name in the object file: ['mnemonic operands', ...]}.
    An address the linker fills in is shown by the name it stands for: [?G1@@3MA], [__real@40200000], call _floor."""
    key = (src, flags)
    if key not in _DONE:
        r = MV.compile_cpp(src, flags)
        assert r.ok, r.error
        obj = MV.CoffObject(r.obj)
        out = {}
        for fn in obj.functions():
            names = {o: obj.symbols[s].name for (o, s, _t) in fn.relocs if s in obj.symbols}
            body = []
            for i in MD.disasm(fn.code, 0):
                text = f"{i.mnemonic} {i.op_str}".strip()
                sym = [names[o] for o in range(i.address, i.address + i.size) if o in names]
                if sym and "[0]" in text:
                    text = text.replace("[0]", f"[{sym[0]}]")
                elif sym and re.search(r"\[0x[0-9a-f]+\]|\[\d+\]", text):
                    text = re.sub(r"\[(0x[0-9a-f]+|\d+)\]", lambda m: f"[{sym[0]}+{m.group(1)}]", text)
                elif sym and text.startswith(("call", "jmp")):
                    text = f"{text.split()[0]} {sym[0]}"
                body.append(text)
            out[fn.name] = body
        _DONE[key] = out
    return _DONE[key]


HEAD = """#include <math.h>
struct S { float a, b, c, d; int n; unsigned u; short s; double dd; };
struct V { float x, y, z; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} };
extern float G1, G2; extern int GI;
static const float KS = 2.5f;
float g(); double gd(); void h(float); void use(V*); void get(V*);
"""
SIG = "(S* p, S* q, float x, float y)"          # p in ecx, q in edx, x at [esp+4], y at [esp+8]


def fpu(body: str, ret: str = "float", flags: str = G7, sig: str = SIG, every: bool = False) -> list:
    """The x87 instructions (or every instruction) of one small __fastcall function with that body, without 'dword ptr'."""
    src = HEAD + f"{ret} __fastcall f{sig} {{ {body} }}\n"
    body_ = next(v for k, v in build(src, flags).items() if k.startswith("?f@"))
    keep = body_ if every else [x for x in body_ if x.startswith("f")]
    return [x.replace("dword ptr ", "") for x in keep]


A, B, C_, D = "[ecx]", "[ecx + 4]", "[ecx + 8]", "[ecx + 0xc]"
X, Y = "[esp + 4]", "[esp + 8]"


# ---------------------------------------------------------------- 1. minus and divide keep the order of the source

@needs_compiler
@pytest.mark.parametrize("op,ins", [("-", "fsub"), ("/", "fdiv")])
def test_minus_and_divide_load_the_left_side(op, ins):
    assert fpu(f"return p->a {op} p->b;") == [f"fld {A}", f"{ins} {B}"]
    assert fpu(f"return p->b {op} p->a;") == [f"fld {B}", f"{ins} {A}"]
    assert fpu(f"return x {op} p->a;") == [f"fld {X}", f"{ins} {A}"]
    assert fpu(f"return p->a {op} x;") == [f"fld {A}", f"{ins} {X}"]
    assert fpu(f"return G1 {op} p->a;") == ["fld [?G1@@3MA]", f"{ins} {A}"]
    assert fpu(f"return 3.0f {op} p->a;") == ["fld [__real@40400000]", f"{ins} {A}"]      # a literal on the left IS loaded


@needs_compiler
def test_a_computed_right_side_gives_the_reversed_instruction():
    assert fpu("return p->a - p->b * p->c;")[-1] == f"fsubr {A}"         # plain - computed
    assert fpu("return p->b * p->c - p->a;")[-1] == f"fsub {A}"          # computed - plain
    assert fpu("return 1.0f - p->b * p->c;")[-1] == "fsubr [__real@3f800000]"
    assert fpu("return p->a / (p->b + p->c);")[-1] == f"fdivr {A}"
    assert fpu("return 1.0f / sqrtf(p->a);") == [f"fld {A}", "fsqrt", "fdivr [__real@3f800000]"]
    # both sides computed: the left one first, then the right one, then a popping subtract
    assert fpu("return (p->a - p->b) - (p->c - p->d);") == [f"fld {A}", f"fsub {B}", f"fld {C_}", f"fsub {D}", "fsubp st(1)"]
    assert fpu("return (p->c - p->d) / (p->a - p->b);") == [f"fld {C_}", f"fsub {D}", f"fld {A}", f"fsub {B}", "fdivp st(1)"]


@needs_compiler
def test_the_side_that_must_be_converted_is_the_one_loaded():
    n = "[ecx + 0x10]"
    assert fpu("return p->a / p->n;") == [f"fild {n}", f"fdivr {A}"]      # the int is on the right: reversed divide
    assert fpu("return p->n / p->a;") == [f"fild {n}", f"fdiv {A}"]
    assert fpu("return p->a - p->n;") == [f"fild {n}", f"fsubr {A}"]
    assert fpu("return p->a * p->n;") == [f"fild {n}", f"fmul {A}"]
    # a float against a double literal: the float is loaded, the literal is an 8-byte memory operand
    assert fpu("return (float)(1.0 / x);") == [f"fld {X}", "fdivr qword ptr [__real@3ff0000000000000]"]
    assert fpu("return 1.0f / x;") == ["fld [__real@3f800000]", f"fdiv {X}"]
    # a comparison too: 'x < n' loads the int and tests it the other way round (the mask and jump of '>')
    cmp_ = fpu("if (x < p->n) p->n = 0;", "void", every=True)
    assert cmp_[:2] == [f"fild {n}", f"fcomp {X}"] and "test ah, 0x41" in cmp_ and [j for j in cmp_ if j.startswith("jne")]


# ---------------------------------------------------------------- 2. plus and times: the source order mostly does not show

SAME_WHEN_SWAPPED = [("p->a", "p->b"), ("p->a", "q->b"), ("x", "y"), ("x", "p->a"), ("p->a", "2.5f"), ("G1", "p->a"),
                     ("G1", "x"), ("(p->a - p->b)", "(q->a - q->b)"), ("(p->a - p->b)", "p->d")]


@needs_compiler
@pytest.mark.parametrize("left,right", SAME_WHEN_SWAPPED)
def test_swapping_the_sides_of_plus_or_times_changes_nothing(left, right):
    for op in "+*":
        assert fpu(f"return {left} {op} {right};") == fpu(f"return {right} {op} {left};")


@needs_compiler
def test_which_operand_of_plus_or_times_is_loaded():
    assert fpu("return p->a * p->b;") == [f"fld {B}", f"fmul {A}"]        # two members of one object: the higher offset
    assert fpu("return p->a * q->b;") == ["fld [edx + 4]", f"fmul {A}"]
    assert fpu("return p->a + x;") == [f"fld {X}", f"fadd {A}"]           # an argument before a member
    assert fpu("return x * y;") == [f"fld {X}", f"fmul {Y}"]              # two arguments: the first
    assert fpu("return p->a * G1;") == ["fld [?G1@@3MA]", f"fmul {A}"]    # a global variable before anything
    assert fpu("return x + G1;") == ["fld [?G1@@3MA]", f"fadd {X}"]
    # a member already used earlier in the function becomes the memory operand
    assert fpu("p->c = p->b * x; return p->a + p->b;")[-2:] == [f"fld {A}", f"fadd {B}"]
    assert fpu("p->c = p->a * x; return p->a + p->b;")[-2:] == [f"fld {B}", f"fadd {A}"]


@needs_compiler
def test_swapping_does_show_for_two_globals_and_for_two_fields_of_one_object():
    assert fpu("return G1 * G2;") == ["fld [?G2@@3MA]", "fmul [?G1@@3MA]"]             # the RIGHT side is loaded
    assert fpu("return G2 * G1;") == ["fld [?G1@@3MA]", "fmul [?G2@@3MA]"]
    one = fpu("V a; get(&a); return a.x * a.y;")
    other = fpu("V a; get(&a); return a.y * a.x;")
    assert one != other and one[0].startswith("fld [esp") and other[0].startswith("fld [esp")
    # two vectors passed by value: a at [esp+4], b at [esp+0x10]
    src = HEAD + "float __cdecl f(V a, V b) { return a.x * b.x + a.y * b.y + a.z * b.z; }\n"
    body = [x.replace("dword ptr ", "") for x in next(v for k, v in build(src).items() if k.startswith("?f@")) if x.startswith("f")]
    # right to left: the z term first, and in each product b (the right side) is loaded
    assert body == ["fld [esp + 0x18]", "fmul [esp + 0xc]", "fld [esp + 0x14]", "fmul [esp + 8]", "faddp st(1)",
                    "fld [esp + 0x10]", "fmul [esp + 4]", "faddp st(1)"]


@needs_compiler
def test_the_order_of_the_terms_of_a_sum_does_not_show_through_pointers_but_parentheses_do():
    sig = "(V* a, V* b)"
    x, y, z = "a->x*b->x", "a->y*b->y", "a->z*b->z"
    plain = fpu(f"return {x} + {y} + {z};", sig=sig)
    assert plain == ["fld [ecx + 8]", "fmul [edx + 8]", "fld [ecx + 4]", "fmul [edx + 4]", "faddp st(1)",
                     "fld [ecx]", "fmul [edx]", "faddp st(1)"]
    assert fpu(f"return {z} + {x} + {y};", sig=sig) == plain
    assert fpu(f"return {y} + {z} + {x};", sig=sig) == plain
    assert fpu("return b->x*a->x + b->y*a->y + b->z*a->z;", sig=sig) == plain
    assert fpu(f"return ({x} + {y}) + {z};", sig=sig) != plain            # grouping survives
    # split into three statements, the term of the LAST statement is added last; the first two can still change places
    for order in ((x, y, z), (z, x, y), (y, z, x)):
        split = fpu(f"float d = {order[0]}; d += {order[1]}; d += {order[2]}; return d;", sig=sig)
        last = [i for i in split if i.startswith("fld")][-1]
        assert last == {x: "fld [ecx]", y: "fld [ecx + 4]", z: "fld [ecx + 8]"}[order[2]]


@needs_compiler
def test_operands_at_fixed_places_are_evaluated_right_to_left_and_statements_in_their_order():
    head = "extern V GA, GB;\n"
    def loads(body):
        src = HEAD + head + f"float __fastcall f() {{ {body} }}\n"
        code = next(v for k, v in build(src).items() if k.startswith("?f@"))
        return [re.sub(r".*\[\?G([AB])@@3UV@@A(?:\+(\w+))?\]", lambda m: m.group(1) + (m.group(2) or "0"), i) for i in code if i.startswith("fld")]
    # one expression: the last term first, and in each product the right side is the one loaded
    assert loads("return GA.x*GB.x + GA.y*GB.y + GA.z*GB.z;") == ["B8", "B4", "B0"]
    assert loads("return GA.y*GB.y + GA.x*GB.x + GA.z*GB.z;") == ["B8", "B0", "B4"]      # bytes z, x, y <- source y, x, z
    assert loads("return GB.x*GA.x + GB.y*GA.y + GB.z*GA.z;") == ["A8", "A4", "A0"]
    # statements: in the order written
    assert loads("float d = GA.x*GB.x; d += GA.y*GB.y; d += GA.z*GB.z; return d;") == ["B0", "B4", "B8"]


# ---------------------------------------------------------------- 3. literal or variable

@needs_compiler
def test_a_literal_is_the_memory_operand_and_a_variable_is_loaded():
    assert fpu("return p->a * 2.5f;") == [f"fld {A}", "fmul [__real@40200000]"]
    assert fpu("return 2.5f * p->a;") == [f"fld {A}", "fmul [__real@40200000]"]
    assert fpu("return x + 2.5f;") == [f"fld {X}", "fadd [__real@40200000]"]
    assert fpu("return p->a * G1;") == ["fld [?G1@@3MA]", f"fmul {A}"]
    # a const float whose value the file can see behaves like a literal but keeps its own address
    assert fpu("return x * KS;") == [f"fld {X}", "fmul [_KS]"]
    assert fpu("const float k = 2.5f; return x * k;") == [f"fld {X}", "fmul [__real@40200000]"]


@needs_compiler
def test_a_double_literal_is_an_eight_byte_operand():
    assert fpu("return (float)(p->a * 0.5);") == [f"fld {A}", "fmul qword ptr [__real@3fe0000000000000]"]
    assert fpu("return p->a * 0.5f;") == [f"fld {A}", "fmul [__real@3f000000]"]
    assert "fcomp qword ptr [__real@3fb999999999999a]" in fpu("if (p->a > 0.1) p->n = 1;", "void")
    assert "fcomp [__real@3dcccccd]" in fpu("if (p->a > 0.1f) p->n = 1;", "void")


# ---------------------------------------------------------------- 4. constants, doubling, squares, minus

@needs_compiler
def test_times_two_and_x_plus_x_are_one_instruction():
    for body in ("return x * 2.0f;", "return 2.0f * x;", "return x + x;"):
        assert fpu(body) == [f"fld {X}", "fadd st(0), st(0)"]
    assert fpu("return (p->a - p->b) * 2.0f;")[-1] == "fadd st(0), st(0)"


@needs_compiler
def test_how_a_square_is_written():
    assert fpu("return p->a * p->a;") == [f"fld {A}", "fld st(0)", "fmulp st(1)"]      # through a pointer: copy and multiply
    assert fpu("return x * x;") == [f"fld {X}", f"fmul {X}"]                            # an argument: read twice
    assert fpu("return G1 * G1;") == ["fld [?G1@@3MA]", "fmul [?G1@@3MA]"]
    assert fpu("float d = p->a - p->b; return d * d;")[-2:] == ["fld st(0)", "fmulp st(1)"]
    # a squared length through a pointer: all three loaded first (z, y, x), squared with fld st(n); fmul st(n+1), three pops left over
    sig = "(V* a)"
    want = ["fld [ecx + 8]", "fld [ecx + 4]", "fld [ecx]", "fld st(0)", "fmul st(1)", "fld st(2)", "fmul st(3)", "faddp st(1)",
            "fld st(3)", "fmul st(4)", "faddp st(1)", "fstp st(3)", "fstp st(0)", "fstp st(0)"]
    assert fpu("return a->x*a->x + a->y*a->y + a->z*a->z;", sig=sig) == want
    assert fpu("return a->z*a->z + a->x*a->x + a->y*a->y;", sig=sig) == want


@needs_compiler
def test_constants_are_folded_and_a_division_by_one_becomes_a_multiplication():
    half = [f"fld {X}", "fmul [__real@3f000000]"]
    assert fpu("return x * 0.5f;") == half and fpu("return x / 2.0f;") == half and fpu("return x / 2;") == half
    assert fpu("return x / 3.0f;") == [f"fld {X}", "fmul [__real@3eaaaaab]"]
    assert fpu("return x * 2.5f * 4.0f;") == [f"fld {X}", "fmul [__real@41200000]"]     # one multiply by 10
    assert fpu("return 2.5f * x * 4.0f;") == [f"fld {X}", "fmul [__real@41200000]"]
    assert fpu("return x * 3.14159265f / 180.0f;") == fpu("return x * (3.14159265f / 180.0f);")
    assert fpu("return x + -1.0f;") == [f"fld {X}", "fsub [__real@3f800000]"]
    assert fpu("return x * 1.0f;") == [f"fld {X}"] and fpu("return x + 0.0f;") == [f"fld {X}"]
    assert fpu("return x * -1.0f;") == [f"fld {X}", "fmul [__real@bf800000]"]           # not fchs


@needs_compiler
def test_divisions_are_regrouped():
    assert fpu("return p->a * p->b / p->c;") == [f"fld {B}", f"fdiv {C_}", f"fmul {A}"]
    assert fpu("return p->a / p->c * p->b;") == [f"fld {B}", f"fdiv {C_}", f"fmul {A}"]
    assert fpu("return p->a / p->b / p->c;") == ["fld [__real@3f800000]", f"fdiv {B}", f"fdiv {C_}", f"fmul {A}"]
    # three divisions by the same value: one division, three multiplications; the same as writing the reciprocal
    three = fpu("p->a /= x; p->b /= x; p->c /= x;", "void")
    assert three[:2] == ["fld [__real@3f800000]", f"fdiv {X}"] and len([i for i in three if i.startswith("fdiv")]) == 1
    assert three == fpu("float inv = 1.0f / x; p->a *= inv; p->b *= inv; p->c *= inv;", "void")


@needs_compiler
def test_a_minus_sign_is_fchs_after_the_product():
    assert fpu("return -x;") == [f"fld {X}", "fchs"]
    assert fpu("return 0.0f - x;") == [f"fld {X}", "fchs"]
    want = [f"fld {X}", f"fmul {A}", "fchs"]
    assert fpu("return -(p->a * x);") == want and fpu("return -p->a * x;") == want and fpu("return p->a * -x;") == want
    assert fpu("return -p->a - p->b;") == [f"fld {A}", "fchs", f"fsub {B}"]


# ---------------------------------------------------------------- 5. three-component vectors

VSIG = "(const V* a, const V* b)"


@needs_compiler
def test_a_vector_built_through_its_constructor_into_the_result_computes_z_y_x_and_stores_x_y_z():
    code = fpu("return V(a->x - b->x, a->y - b->y, a->z - b->z);", "V", sig=VSIG)
    assert code == ["fld [edx + 8]", "fsub [ecx + 8]", "fld [edx + 4]", "fsub [ecx + 4]", "fld [edx]", "fsub [ecx]",
                    "fstp [eax]", "fstp [eax + 4]", "fstp [eax + 8]"]
    op = "inline V operator-(const V& a, const V& b) { return V(a.x - b.x, a.y - b.y, a.z - b.z); }\n"
    src = HEAD + op + "V __fastcall f(const V* a, const V* b) { return *a - *b; }\n"
    through = [x.replace("dword ptr ", "") for x in next(v for k, v in build(src).items() if k.startswith("?f@")) if x.startswith("f")]
    assert through == code                                               # the inline operator- gives the same


@needs_compiler
def test_a_vector_assigned_member_by_member_computes_and_stores_one_at_a_time():
    sig = "(V* o, const V* a, const V* b)"
    code = fpu("o->x = a->x - b->x; o->y = a->y - b->y; o->z = a->z - b->z;", "void", sig=sig)
    assert code == ["fld [edx]", "fsub [eax]", "fstp [ecx]", "fld [edx + 4]", "fsub [eax + 4]", "fstp [ecx + 4]",
                    "fld [edx + 8]", "fsub [eax + 8]", "fstp [ecx + 8]"]
    back = fpu("o->z = a->z - b->z; o->y = a->y - b->y; o->x = a->x - b->x;", "void", sig=sig)
    assert [i for i in back if i.startswith("fstp")] == ["fstp [ecx + 8]", "fstp [ecx + 4]", "fstp [ecx]"]


@needs_compiler
def test_a_vector_made_as_a_temporary_and_assigned_is_copied_with_integer_moves():
    sig = "(V* o, const V* a, const V* b)"
    code = fpu("*o = V(a->x - b->x, a->y - b->y, a->z - b->z);", "void", sig=sig, every=True)
    assert code[0] == "sub esp, 0xc"                                       # the temporary
    assert [i for i in code if i.startswith("fstp")] == ["fstp [esp]", "fstp [esp + 4]", "fstp [esp + 8]"]
    assert [i for i in code if re.match(r"mov \[ecx", i)] == ["mov [ecx], eax", "mov [ecx + 4], edx", "mov [ecx + 8], eax"]


# ---------------------------------------------------------------- 6. stores and copies

@needs_compiler
def test_a_chain_stores_the_rightmost_first_and_two_statements_store_in_their_order():
    assert fpu("p->c = p->d = p->a * x;", "void")[-2:] == [f"fst {D}", f"fstp {C_}"]
    assert fpu("p->c = p->a * x; p->d = p->a * x;", "void")[-2:] == [f"fst {C_}", f"fstp {D}"]
    assert fpu("float v = p->a * x; p->c = v; p->d = v;", "void")[-2:] == [f"fst {C_}", f"fstp {D}"]
    assert fpu("p->c = p->a * x; return p->c;") == [f"fld {X}", f"fmul {A}", f"fst {C_}"]       # stored and still needed: fst


@needs_compiler
def test_a_plain_float_copy_goes_through_an_integer_register():
    assert fpu("p->c = p->a;", "void", every=True)[:2] == ["mov eax, [ecx]", "mov [ecx + 8], eax"]
    assert fpu("p->c = x;", "void", every=True)[:2] == ["mov eax, [esp + 4]", "mov [ecx + 8], eax"]
    assert fpu("p->c = 2.5f;", "void", every=True)[0] == "mov [ecx + 8], 0x40200000"
    assert fpu("h(p->a);", "void", every=True)[:2] == ["mov eax, [ecx]", "push eax"]
    assert fpu("p->c = -p->a;", "void") == [f"fld {A}", "fchs", f"fstp {C_}"]                   # anything computed: the FPU
    assert fpu("float v = p->a; p->c = v; p->d = v;", "void") == [f"fld {A}", f"fst {C_}", f"fstp {D}"]   # one local, two targets


@needs_compiler
def test_a_copy_into_an_array_element_goes_through_the_fpu():
    sig = "(float* arr, int i, float v)"
    assert fpu("arr[i] = v;", "void", sig=sig, every=True)[:2] == ["fld [esp + 4]", "fstp [ecx + edx*4]"]
    back = fpu("return arr[i];", sig=sig, every=True)
    assert back[0] == "fld [ecx + edx*4]"


@needs_compiler
def test_a_squared_length_of_a_local_object_reads_each_field_twice_right_to_left():
    code = fpu("V v; get(&v); return v.x*v.x + v.y*v.y + v.z*v.z;")
    assert code == ["fld [esp + 0xc]", "fmul [esp + 0xc]", "fld [esp + 8]", "fmul [esp + 8]", "faddp st(1)",
                    "fld [esp + 4]", "fmul [esp + 4]", "faddp st(1)"]


@needs_compiler
def test_a_value_alive_across_a_call_is_stored_on_the_stack_and_read_back():
    code = fpu("float v = p->a * p->b; h(0); p->c = v * x;", "void", every=True)
    call = next(i for i, t in enumerate(code) if t.startswith("call"))
    assert [t for t in code[:call] if t.startswith("fstp [esp")] and [t for t in code[call:] if t.startswith("fld [esp")]
    dbl = fpu("double v = p->a * p->b; h(0); p->c = (float)(v * x);", "void", every=True)
    assert [t for t in dbl if t.startswith("fstp qword ptr [esp")]         # a double local takes an 8-byte slot
    # without a call a float local and a double local, with or without casts, are the same code: no rounding store
    plain = fpu("p->c = (p->a * p->b) * x;", "void")
    assert plain == fpu("double v = p->a * p->b; p->c = (float)(v * x);", "void") == fpu("p->c = (float)(p->a * p->b) * x;", "void")


# ---------------------------------------------------------------- 7. conversions

@needs_compiler
def test_float_to_int_is_inline_under_g7_for_int_and_a_call_under_g6():
    g7 = fpu("return (int)x;", "int", G7, every=True)
    assert [t.split()[0] for t in g7 if t.startswith("f")] == ["fld", "fnstcw", "fldcw", "fistp", "fldcw"] and "or ah, 0xc" in g7
    assert fpu("return (int)x;", "int", G6, every=True)[:2] == [f"fld {X}", "call __ftol2"]
    assert "fistp [ecx + 0x10]" in fpu("p->n = (int)x;", "void", G7)       # stored straight into the int member
    assert [t for t in fpu("p->u = (unsigned)x;", "void", G7, every=True) if t.startswith("fistp")]
    for flags in (G7, G6):                                                 # short, char and __int64 call the helper in both
        assert "call __ftol2" in fpu("p->s = (short)x;", "void", flags, every=True)
        assert "call __ftol2" in fpu("return (__int64)x;", "__int64", flags, every=True)


@needs_compiler
def test_int_to_float():
    assert fpu("return (float)p->n;") == ["fild [ecx + 0x10]"]                          # an int in memory: read in place
    assert fpu("return (float)GI;") == ["fild [?GI@@3HA]"]
    reg = fpu("return (float)(p->n + 1);", every=True)                                  # a value in a register: through the stack
    assert "mov [esp], eax" in reg and "fild [esp]" in reg
    short = fpu("return (float)p->s;", every=True)                                      # a short: widened, then through the stack
    assert short[1].startswith("movsx eax, word ptr") and "fild [esp]" in short
    uns = fpu("return (float)p->u;", every=True)                                        # unsigned: add 2^32 when the top bit is set
    assert "fild [ecx + 0x14]" in uns and "fadd [__real@4f800000]" in uns and [t for t in uns if t.startswith("jge")]


@needs_compiler
def test_an_int_in_memory_is_an_operand_when_the_float_side_is_computed():
    n = "[ecx + 0x10]"
    assert fpu("return p->a * x + p->n;")[-1] == f"fiadd {n}"
    assert fpu("return p->a * x - p->n;")[-1] == f"fisub {n}"
    assert fpu("return p->a * x / p->n;")[-1] == f"fidiv {n}"
    assert fpu("return p->n * (p->a * x);")[-1] == f"fimul {n}"
    assert fpu("return (p->a - p->b) * GI;")[-1] == "fimul [?GI@@3HA]"


# ---------------------------------------------------------------- 8. library functions

INLINE = {"fabs": ["fabs"], "fabsf": ["fabs"], "sqrt": ["fsqrt"], "sqrtf": ["fsqrt"], "sin": ["fsin"], "sinf": ["fsin"],
          "cos": ["fcos"], "cosf": ["fcos"], "tan": ["fptan", "fstp st(0)"], "atan": ["fld1", "fpatan"]}
CALLS = {"floor": "_floor", "floorf": "_floor", "ceil": "_ceil", "acos": "__CIacos", "asin": "__CIasin"}


@needs_compiler
@pytest.mark.parametrize("name", sorted(INLINE))
def test_math_functions_that_become_instructions(name):
    assert fpu(f"return (float){name}(x);") == [f"fld {X}"] + INLINE[name]


@needs_compiler
@pytest.mark.parametrize("name", sorted(CALLS))
def test_math_functions_that_stay_calls(name):
    code = fpu(f"return (float){name}(x);", every=True)
    assert f"call {CALLS[name]}" in code


@needs_compiler
def test_two_argument_math_functions():
    assert fpu("return (float)atan2(x, y);") == [f"fld {X}", f"fld {Y}", "fpatan"]
    assert fpu("return (float)pow(x, y);", every=True)[:3] == [f"fld {X}", f"fld {Y}", "call __CIpow"]
    assert fpu("return (float)fmod(x, y);", every=True)[:3] == [f"fld {X}", f"fld {Y}", "call __CIfmod"]


# ---------------------------------------------------------------- 9. returning a float

@needs_compiler
def test_zero_and_one_are_loaded_from_memory_and_a_result_variable_shows():
    assert fpu("return 0.0f;") == ["fld [__real@00000000]"]               # never fldz
    assert fpu("return 1.0f;") == ["fld [__real@3f800000]"]               # never fld1
    two = fpu("if (p->n) return p->a * x; return 0.0f;")
    assert "fstp st(0)" not in two
    one = fpu("float r = 0.0f; if (p->n) r = p->a * x; return r;", every=True)
    k = one.index("fld [__real@00000000]")
    assert one[k + 1].startswith("je") and one[k + 2] == "fstp st(0)"      # loaded above the branch, thrown away in the arm
    assert fpu("g();", "void", every=True)[:2] == ["call ?g@@YAMXZ", "fstp st(0)"]      # a float result nobody uses


# ---------------------------------------------------------------- 10. /G6 against /G7

G_SAME = ["return p->a * p->b + p->c * p->d;", "return (p->a - q->a) * (p->b - q->b) / x;",
          "p->c = p->a + (p->b - p->a) * x; return sqrtf(p->c);", "if (p->a * x > p->b) return -y; return fabsf(y);",
          "return (float)p->u * 0.5f + p->n;"]


@needs_compiler
@pytest.mark.parametrize("body", G_SAME)
def test_g6_and_g7_write_the_same_float_instructions(body):
    assert fpu(body, flags=G7) == fpu(body, flags=G6)
