"""The diff doctor (portal/scripts/doctor.py) and its moves in portal/scripts/permute.py.

No compiler is needed. Each detector is given the two instruction listings of a real near miss (the game's
and the rebuild's, read with the doctor's own disassembler and cut to the part that matters) and must name the
shape that docs/COMPILER_NOTES.md has a fix for. Each move is given the near miss's own C++ (trimmed to what
the move reads) and must write the documented fix; where that fix later matched, the test says so and checks
the spelling the match has.

    python3 -m pytest portal/tests/test_diff_doctor.py -q -p no:cacheprovider
"""
import importlib.util
import random
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SCRIPTS = HERE.parent / "scripts"
if str(SCRIPTS) not in sys.path:
    sys.path.insert(0, str(SCRIPTS))

import permute as P  # noqa: E402

_spec = importlib.util.spec_from_file_location("diff_doctor", SCRIPTS / "doctor.py")   # portal/doctor.py is
D = importlib.util.module_from_spec(_spec)                                               # the setup check
sys.modules["diff_doctor"] = D
_spec.loader.exec_module(D)


def outs(move, src, focus=None, seeds=40):
    P.FOCUS[:] = [focus] if focus else []
    res = []
    for seed in range(seeds):
        new = move(src, P.mask_strings(src), random.Random(seed))
        if new and new != src and new not in res:
            res.append(new)
    P.FOCUS[:] = []
    return [re.sub(r"\s+", " ", x).strip() for x in res]


def shapes(target, mine, src=""):
    return [f.shape for f in D.diagnose(target, mine, src)]


# ---------------------------------------------------------------- 1. bool kept in BL: one result, one return

# 0x0056C900, the tail of the function (game / rebuild of the near miss below; 96 of 106 bytes)
T_56C900 = """
mov eax, dword ptr [ecx + 0x30]; cmp eax, 2; push ebx; mov bl, 1; jne 0x10; mov al, byte ptr [ecx + 0x3c]; pop ebx; ret
cmp eax, 1; jne 0x31
cmp byte ptr [eax + 0xe6], 0; je 0x66; xor al, al; pop ebx; ret
mov al, bl; pop ebx; ret"""
M_56C900 = """
mov eax, dword ptr [ecx + 0x30]; cmp eax, 2; push ebx; mov bl, 1; jne 0x10; mov al, byte ptr [ecx + 0x3c]; pop ebx; ret
cmp eax, 1; jne 0x31
cmp byte ptr [eax + 0xe6], 0; je 0x66; xor bl, bl
mov al, bl; pop ebx; ret"""

NEAR_56C900 = """
bool Class_0056C900::sub_0056C900()
{
    bool result = true;
    if (m_Field30 == 2)
        return m_Field3C;
    if (m_Field30 == 1) {
        Class_0056C900_Target* target = DAT_00825914.sub_004BF5D0(DAT_00825918);
        if (target)
            return target->sub_0056C700();
    } else if (DAT_00825A78 && !DAT_00825A78->sub_005729B0()) {
        Class_0056C900_Target* target = DAT_00825914.sub_004BF5D0(DAT_00825918);
        if (target && target->m_FieldE6)
            result = false;
    }
    return result;
}
"""


def test_bool_result_is_seen_in_0x0056C900():
    f = D.diagnose(T_56C900, M_56C900, NEAR_56C900)
    assert [x.shape for x in f] == [1]
    assert f[0].moves[0] == "r_result_local"


def test_result_local_writes_every_arm_as_an_assignment_0x0056C900():
    """The fix that matched (106 of 106): `result = m_Field3C;` in the first arm, `result = target->..` in the
    second, one `return result;`. The doctor finds it in one check."""
    o = outs(P.r_result_local, NEAR_56C900)
    assert len(o) == 1
    x = o[0]
    assert x.count("return") == 1 and x.endswith("return result; }")
    assert "if (m_Field30 == 2) { result = m_Field3C; } else { if (m_Field30 == 1) {" in x
    assert "if (target) { result = target->sub_0056C700(); }" in x
    assert "if (target && target->m_FieldE6) result = false;" in x


NEAR_534A50 = """
bool AITask_Cower::vfunc_45()
{
    bool result = false;
    Class_00534A50_Ped* ped = sub_0050D6B0();
    if (m_Field5C.sub_005292E0(3000)) {
        if (ped->sub_00573200() || sub_0050F040() || !sub_004207F0(ped->sub_005731C0()->m_FieldB8))
            result = true;
        else
            return m_Field64.sub_0051EBA0()->m_Kind == 10;
    }
    return result;
}
"""
INFO_534A50 = "struct Class_00534A50_Info\n{\n    char m_Pad00[0xB8];\n    int m_FieldB8;\n};\n"


def test_result_local_and_getter_give_the_spelling_of_0x00534A50():
    """92 of 113 as written; the doctor's two moves give the matched text (113 of 113): the else arm assigns,
    and the argument is read through an inline getter (the side rule of "A bool kept in BL")."""
    o = outs(P.r_result_local, NEAR_534A50, focus="vfunc_45")
    assert any("else { result = m_Field64.sub_0051EBA0()->m_Kind == 10; } } return result; }" in x for x in o)
    g = outs(P.r_getter, INFO_534A50 + NEAR_534A50, focus="vfunc_45")
    assert any("int PermGetFieldB8() const { return m_FieldB8; }" in x
               and "ped->sub_005731C0()->PermGetFieldB8()" in x for x in g)


NEAR_534FD0 = """
bool AITask_WatchDangerSource::vfunc_45()
{
    bool result = false;
    if (m_Field5C.sub_005292E0(3000)) {
        if (!m_Field64.sub_0050C1F0() || m_Field64.sub_0050C2A0()) {
            if (!sub_0050F040()) {
                result = true;
                const char* text = m_Field64.sub_0051EBA0()->m_Text;
                if (*text)
                    m_FieldE8 = atoi(text);
                else
                    m_FieldE8 = 5000;
            }
        }
    }
    return result;
}
"""


def test_result_and_chain_writes_the_matched_text_of_0x00534FD0():
    """16 of 118 as written, 118 of 118 with this one move (the registry's text, word for word)."""
    o = outs(P.r_result_and_chain, NEAR_534FD0, focus="vfunc_45")
    assert o == ["bool AITask_WatchDangerSource::vfunc_45() { bool result = m_Field5C.sub_005292E0(3000) && "
                 "(!m_Field64.sub_0050C1F0() || m_Field64.sub_0050C2A0()) && !sub_0050F040(); if (result) { "
                 "const char* text = m_Field64.sub_0051EBA0()->m_Text; if (*text) m_FieldE8 = atoi(text); "
                 "else m_FieldE8 = 5000; } return result; }"]


def test_early_return_is_the_way_back():
    src = "bool f(int a) { bool r = false; if (a > 2) { g(); r = h(); } else r = true; return r; }"
    o = outs(P.r_early_return, src)
    assert o == ["bool f(int a) { bool r = false; if (a > 2) { g(); return h(); } else return true; return r; }"]


# ---------------------------------------------------------------- 2. exits: || chains and guards

# 0x006487C0 (open, 96 of 165): the count test. The game jumps `jl` past a false exit laid out right after it;
# the rebuild jumps `jge` to a false exit laid out last.
T_6487C0 = "test eax, eax; je 0x60; mov ecx, dword ptr [eax + 8]; test ecx, ecx; je 0x60; " \
           "mov ecx, dword ptr [0x830000]; cmp ecx, 0x80; jl 0x71; xor al, al; ret"
M_6487C0 = "test eax, eax; je 0x8f; mov ecx, dword ptr [eax + 8]; test ecx, ecx; je 0x8f; " \
           "mov ecx, dword ptr [0x830000]; cmp ecx, 0x80; jge 0x8f; mov al, 1; ret"
NEAR_6487C0 = """
bool __cdecl sub_006487C0(int a1)
{
    Class_00648660* item = new Class_00648660(a1);
    if (!item || !item->m_Field08 || DAT_00830000.m_Count >= 0x80)
        return false;
    DAT_00830000.m_Items[DAT_00830000.m_Count] = item;
    DAT_00830000.m_Items[DAT_00830000.m_Count]->vfunc_00();
    DAT_00830000.m_Count = DAT_00830000.m_Count + 1;
    return true;
}
"""


def test_exit_order_is_seen_in_0x006487C0():
    f = D.diagnose(T_6487C0, M_6487C0, NEAR_6487C0)
    assert f[0].shape == 2 and "inverted" in f[0].evidence
    assert f[0].moves[:3] == ["r_split_or_return", "r_join_or_return", "r_guard_exit"]


def test_split_or_return_gives_one_test_per_check():
    o = outs(P.r_split_or_return, NEAR_6487C0)
    assert any("if (!item) return false; if (!item->m_Field08) return false; "
               "if (DAT_00830000.m_Count >= 0x80) return false;" in x for x in o)
    back = outs(P.r_join_or_return, o and ("bool __cdecl sub_006487C0(int a1) { Class_00648660* item = 0; "
                                         "if (!item) return false; if (!item->m_Field08) return false; return true; }"))
    assert any("if (!item || !item->m_Field08) return false;" in x for x in back)


def test_guard_exit_turns_the_test_round():
    src = "bool f(T* t) { if (t->n < 0x80) { t->a[t->n] = 1; t->n++; return true; } return false; }"
    o = outs(P.r_guard_exit, src)
    assert "bool f(T* t) { if (t->n >= 0x80) return false; t->a[t->n] = 1; t->n++; return true; }" in o
    back = outs(P.r_guard_exit, o[0])
    assert any("if (t->n < 0x80) { t->a[t->n] = 1; t->n++; return true; } return false;" in x for x in back)


def test_explicit_else_after_an_early_return():
    src = "int f(O* o) { if (!o) { return 0; } E* e = o->Find(); if (!e) return 0; return e->v; }"
    assert "int f(O* o) { if (!o) { return 0; } else { E* e = o->Find(); if (!e) return 0; return e->v; } }" in \
        outs(P.r_explicit_else, src)


# ---------------------------------------------------------------- 3. runs of 0 / -1 stores

# 0x0044D820 (open, 76 of 117): the game stores the four zeros (+4, +C, +E, +12) before the -1 run (+20..+2C);
# the rebuild sinks them below it.
T_44D820 = """mov dword ptr [esi + 4], edi; mov word ptr [esi + 0xc], di; mov word ptr [esi + 0xe], di
mov word ptr [esi + 0x12], di; or eax, 0xffffffff; mov dword ptr [esi + 0x20], eax; mov dword ptr [esi + 0x24], eax
mov dword ptr [esi + 0x28], eax; mov dword ptr [esi + 0x2c], eax; mov eax, dword ptr [esi + 0x44]; and ecx, 3"""
M_44D820 = """or eax, 0xffffffff; add esp, 4; mov dword ptr [esi + 0x20], eax; mov dword ptr [esi + 0x24], eax
mov dword ptr [esi + 0x28], eax; mov dword ptr [esi + 0x2c], eax; mov eax, dword ptr [esi + 0x44]
mov dword ptr [esi + 4], edi; and ecx, 3; cmp eax, edi; mov word ptr [esi + 0xc], di; mov word ptr [esi + 0xe], di
mov word ptr [esi + 0x12], di"""
NEAR_44D820 = """
class Class_0044D820
{
public:
    void sub_0044D820(bool flag);
    void* m_Field04;
    short m_Field0C;
    short m_Field0E;
    int m_Field20[4];
    int m_Field40;
    void* m_Field44;
};

void Class_0044D820::sub_0044D820(bool flag)
{
    m_Field04 = 0;
    m_Field0C = 0;
    m_Field0E = 0;
    m_Field20[0] = -1;
    m_Field20[1] = -1;
    m_Field20[2] = -1;
    m_Field20[3] = -1;
    m_Field1C = 0;
}
"""


def test_store_run_is_seen_in_0x0044D820():
    f = D.diagnose(T_44D820, M_44D820, NEAR_44D820)
    assert f[0].shape == 3 and "another order" in f[0].evidence
    assert set(f[0].moves[:3]) == {"r_store_struct", "r_store_memset", "r_store_loop"}


def test_store_loop_writes_the_run_as_one_loop():
    """"Matched with this: 0x005A7C00": a run written as one loop keeps its constant out of the way."""
    o = outs(P.r_store_loop, NEAR_44D820, focus="sub_0044D820")
    assert any("m_Field0E = 0; for (int i1 = 0; i1 < 4; i1++) m_Field20[i1] = -1; m_Field1C = 0;" in x for x in o)
    assert any("for (int i1 = 0; i1 < 2; i1++) (&m_Field0C)[i1] = 0;" in x for x in o)


def test_store_memset_covers_members_side_by_side():
    o = outs(P.r_store_memset, NEAR_44D820, focus="sub_0044D820")
    assert any("memset(&m_Field20[0], -1, 16);" in x and x.startswith('extern "C" void* __cdecl memset') for x in o)
    assert any("memset(&m_Field0C, 0, 4);" in x for x in o)
    assert not any("memset(&m_Field04" in x for x in o)        # +4 and +C are not side by side


def test_store_struct_gives_the_run_its_own_inline_constructor():
    """The swarm's rule (0x00573870, 0x0051EBB0): the run becomes a member struct, every use reads through it."""
    src = ("class C\n{\npublic:\n    C();\n    int m_Field28;\n    int m_Field2C;\n    int m_Field30;\n    int m_Field34;\n};\n"
           "C::C()\n{\n    m_Field28 = 5;\n    m_Field2C = 0;\n    m_Field30 = 0;\n    m_Field34 = -1;\n    Go(m_Field30);\n}\n")
    o = outs(P.r_store_struct, src, focus="C::C")
    want = ("struct PermRun1 { int m_Field2C; int m_Field30; int m_Field34; PermRun1() : m_Field2C(0), "
            "m_Field30(0), m_Field34(-1) {} } m_Run1; }; C::C() { m_Field28 = 5; Go(m_Run1.m_Field30); }")
    assert any(x.endswith(want) for x in o)


# ---------------------------------------------------------------- 4. float to int: _ftol2 or fistp

# 0x005C3050 (open, 32 of 155): the game converts both values inline (two fistp), the rebuild calls _ftol2
# for the first, whose stored value is read back.
T_5C3050 = """fnstcw word ptr [esp + 0xc]; movzx eax, word ptr [esp + 0xc]; or ah, 0xc; fmul dword ptr [0x73cba8]
fadd dword ptr [0x7644ec]; fldcw word ptr [esp]; fistp dword ptr [esp]; mov edx, dword ptr [esp]; add eax, edx
mov dword ptr [ecx + 0x78], edx; fldcw word ptr [esp + 8]; fild dword ptr [esp + 8]; fnstcw word ptr [esp + 8]
fmul dword ptr [0x753444]; movzx eax, word ptr [esp + 8]; or ah, 0xc; fadd dword ptr [0x7644ec]
mov dword ptr [esp], eax; fldcw word ptr [esp]; fistp dword ptr [ecx + 0x7c]; fldcw word ptr [esp + 8]; ret 4"""
M_5C3050 = """fmul dword ptr [0xb70f0c24]; fadd dword ptr [0x7644ec]; call 0x44; mov dword ptr [esi + 0x78], eax; add eax, edi
mov dword ptr [esp + 0x14], eax; fild dword ptr [esp + 0x14]; fnstcw word ptr [esp + 0x10]
movzx eax, word ptr [esp + 0x10]; fmul dword ptr [0x753444]; or ah, 0xc; fadd dword ptr [0x7644ec]
mov dword ptr [esp + 8], eax; fldcw word ptr [esp + 8]; fistp dword ptr [esi + 0x7c]; fldcw word ptr [esp + 8]; ret 4"""
NEAR_5C3050 = """
void Class_005C3050::sub_005C3050(int microseconds)
{
    int total = m_History[0] + m_History[1] + m_History[2] + m_History[3] + m_History[4];
    m_History[0] = m_History[1];
    m_History[4] = (int)(1.0f / (microseconds * 0.000001f) + 0.5f);
    total += m_History[4];
    m_Field7C = (int)(total * 0.16666667f + 0.5f);
}
"""


def test_ftol_is_seen_in_0x005C3050():
    f = D.diagnose(T_5C3050, M_5C3050, NEAR_5C3050)
    assert [x.shape for x in f] == [4] and "converts inline" in f[0].evidence
    assert f[0].moves[0] == "r_cast_local"


def test_cast_local_names_the_rate_before_its_second_use():
    """The spelling round 3 found for 0x005C3050's first conversion ("a local for the rate")."""
    o = outs(P.r_cast_local, NEAR_5C3050)
    assert any("int conv1 = (int)(1.0f / (microseconds * 0.000001f) + 0.5f); m_History[4] = conv1; total += conv1;"
               in x for x in o)


def test_cast_local_and_cast_twice_on_the_rule_table():
    src = "void f(P* p, Q* q, float x) { p->n += (int)x; q->m -= (int)x; }"
    o = outs(P.r_cast_local, src)
    assert "void f(P* p, Q* q, float x) { int conv1 = (int)x; p->n += conv1; q->m -= conv1; }" in o
    assert outs(P.r_cast_twice, o[0] if o[0].startswith("void f(P* p, Q* q, float x) { int") else
                "void f(P* p, Q* q, float x) { int conv1 = (int)x; p->n += conv1; q->m -= conv1; }") == \
        ["void f(P* p, Q* q, float x) { p->n += ((int)x); q->m -= ((int)x); }"]


# ---------------------------------------------------------------- 5. globals: static, or taken into a local

# 0x0040B2C0 (matched) with its four floats declared extern again: 50 of 68. The game reads argv[2] and pushes
# it above the first store to a global; the rebuild after.
T_40B2C0 = """push esi; mov esi, dword ptr [esp + 0x10]; mov eax, dword ptr [esi + 4]; push eax; call 0xb55c0
fmul dword ptr [0x72f3c8]; mov ecx, dword ptr [esi + 8]; push ecx; fst dword ptr [0x7b8fe8]; fcos
fstp dword ptr [0x7fd314]; call 0xb55c0"""
M_40B2C0 = """push esi; mov esi, dword ptr [esp + 0x10]; mov eax, dword ptr [esi + 4]; push eax; call 0xb55c0
fmul dword ptr [0x72f3c8]; fst dword ptr [0]; fcos; fstp dword ptr [0]; mov ecx, dword ptr [esi + 8]; push ecx
call 0xb55c0"""
NEAR_40B2C0 = """
extern "C" float DAT_007B8FE8, DAT_007FD314, DAT_007B8FE4, DAT_007FD310;

extern "C" void __cdecl sub_0040B2C0(int a1, int argc, const char** argv)
{
    float first = (float)sub_004C0880(argv[1]) * 0.017453292f;
    DAT_007B8FE8 = first;
    DAT_007FD314 = (float)cos((double)first);
}
"""


def test_global_is_seen_in_0x0040B2C0_and_data_linkage_restores_the_match():
    f = D.diagnose(T_40B2C0, M_40B2C0, NEAR_40B2C0)
    assert f[0].shape == 5 and f[0].moves[0] == "r_data_linkage"
    o = outs(P.r_data_linkage, NEAR_40B2C0)
    assert any(x.startswith("static float DAT_007B8FE8, DAT_007FD314, DAT_007B8FE4, DAT_007FD310;") for x in o)


# 0x00528870 (open; the plain permuter and the doctor both matched it during the measurement, the doctor's
# rule below was added after): the heap global is read into edx in the game, into eax here.
T_528870 = "test esi, esi; jl 0x2a; mov edx, dword ptr [0x7cb5f4]; mov ecx, dword ptr [esp + 0x10]; push edx; push 0x74"
M_528870 = "test esi, esi; jl 0x2a; mov eax, dword ptr [0]; mov ecx, dword ptr [esp + 0x10]; push eax; push 0x74"
NEAR_528870 = 'extern "C" const int DAT_007CB5F4;\nvoid f(int value) { int heap = DAT_007CB5F4; g(new (heap) T(0, 10)); }\n'


def test_global_read_into_another_register_0x00528870():
    f = D.diagnose(T_528870, M_528870, NEAR_528870)
    assert f[0].shape == 5 and f[0].moves[0] == "r_data_linkage"
    assert any(x.startswith("static int DAT_007CB5F4;") for x in outs(P.r_data_linkage, NEAR_528870))


def test_global_local_keeps_a_global_read_twice_in_hand():
    src = "extern Manager* g_manager;\nvoid f(int a) { g_manager->Tell(a); if (a) g_manager->Stop(); }"
    assert "extern Manager* g_manager; void f(int a) { Manager* g1 = g_manager; g1->Tell(a); if (a) g1->Stop(); }" \
        in outs(P.r_global_local, src)


# ---------------------------------------------------------------- 6. a load hoisted above a store

T_438320 = "mov eax, dword ptr [esi + 0x20]; mov byte ptr [eax + 0x10], bl; mov ecx, dword ptr [eax + 0x14]; " \
           "and ecx, 0xffffff; shl ebx, 0x18; or ecx, ebx; mov dword ptr [eax + 0x14], ecx"
M_438320 = "mov eax, dword ptr [esi + 0x20]; mov ecx, dword ptr [eax + 0x14]; mov byte ptr [eax + 0x10], bl; " \
           "and ecx, 0xffffff; shl ebx, 0x18; or ecx, ebx; mov dword ptr [eax + 0x14], ecx"
NEAR_438320 = """
struct Field20
{
    char m_pad00[0x10];
    unsigned char m_Field10;
    char m_pad11[3];
    unsigned int m_Field14;
};

void FEObject::vfunc_29(unsigned char a1)
{
    unsigned int a = a1;
    if (m_Field20->vfunc_10() != a) {
        Field20* f = m_Field20;
        f->m_Field10 = (unsigned char)a;
        f->m_Field14 = (f->m_Field14 & 0xFFFFFF) | (a << 24);
        if (m_Field24)
            m_Field20->vfunc_08();
    }
}
"""


def test_hoisted_load_is_seen_in_0x00438320():
    f = D.diagnose(T_438320, M_438320, NEAR_438320)
    assert [x.shape for x in f] == [6] and "+0x10 before it loads +0x14" in f[0].evidence


def test_member_ref_and_ref_helper_write_the_fix_of_0x00438320():
    """57 of 63 as written; r_member_ref matched at the first check (63 of 63). The registry's text does
    the same through an inline helper taking the member by reference (SetTopByte), which r_ref_helper writes."""
    o = outs(P.r_member_ref, NEAR_438320, focus="vfunc_29")
    assert any("unsigned int& ref1 = f->m_Field14; ref1 = (ref1 & 0xFFFFFF) | (a << 24);" in x for x in o)
    h = outs(P.r_ref_helper, NEAR_438320, focus="vfunc_29")
    assert any("__forceinline void PermRef1(unsigned int& x, unsigned int a) { x = (x & 0xFFFFFF) | (a << 24); }" in x
               and "PermRef1(f->m_Field14, a);" in x for x in h)


# ---------------------------------------------------------------- 7. a search over a vector member

# 0x005C5DF0 (matched since with a vector member; this near miss 1 of 98): the game compares with
# [esi+14h] at every pass of the loop, the rebuild keeps m_Current in a register.
T_5C5DF0 = """0x31: mov eax, dword ptr [edi + edx*4]; cmp byte ptr [eax + 5], 0; jne 0x52; cmp byte ptr [eax + 4], 0
jne 0x52; sub edx, 1; jns 0x48; lea edx, [ecx - 1]; 0x48: mov eax, edx; cdq; idiv ecx
cmp edx, dword ptr [esi + 0x14]; jne 0x31; 0x52: pop edi"""
M_5C5DF0 = """0x32: mov eax, dword ptr [edi + edx*4]; cmp byte ptr [eax + 5], 0; jne 0x50; cmp byte ptr [eax + 4], 0
jne 0x50; dec edx; jns 0x47; lea edx, [ecx - 1]; 0x47: mov eax, edx; cdq; idiv ecx; cmp edx, ebx; jne 0x32
0x50: mov dword ptr [esi + 0x14], edx"""
NEAR_5C5DF0 = """
class GenericMenu
{
public:
    virtual void vfunc_01();
    MenuItem** m_First; // +0x04
    MenuItem** m_Last; // +0x08
    char m_pad0C[0x8];
    int m_Current; // +0x14
};

void GenericMenu::vfunc_01()
{
    m_First[m_Current]->vfunc_02();
    int count = m_Last - m_First;
    int index = m_Current - 1;
    m_Current = index;
    m_First[index]->vfunc_01();
}
"""


def test_list_search_is_seen_in_0x005C5DF0():
    f = D.diagnose(T_5C5DF0, M_5C5DF0, NEAR_5C5DF0)
    assert f[0].shape == 7 and f[0].moves[0] == "r_vector_member"


def test_vector_member_gives_the_members_size_and_index():
    """The matched 0x005C5DF0 / 0x005C4BB0 read the items through a vector member with inline size() and
    operator[] (Vector_005C4BB0 in the registry)."""
    o = outs(P.r_vector_member, NEAR_5C5DF0, focus="vfunc_01")
    assert len(o) == 1
    x = o[0]
    assert ("struct PermVec1 { MenuItem** m_First; MenuItem** m_Last; int size() const { return m_Last - m_First; } "
            "MenuItem*& operator[](int i) const { return m_First[i]; } } m_Vec1;") in x
    assert "m_Vec1[m_Current]->vfunc_02(); int count = m_Vec1.size();" in x and "m_Vec1[index]->vfunc_01();" in x


# ---------------------------------------------------------------- 8. two callee-saved registers exchanged

# 0x0055D9D0 (open, 164 of 181): esi and edi swapped through the whole function.
T_55D9D0 = """sub esp, 8; push esi; mov esi, ecx; call 0xffffe4e0; cmp byte ptr [esi + 0xa0], 2; jae 0x93
mov eax, dword ptr [esp + 0x24]; push ebx; push edi; push eax; mov ecx, esi; call 0xffffdc00
cmp byte ptr [esi + 0xa0], 0; mov ebx, dword ptr [esp + 0x18]; jne 0x35; push ebx; call 0xffffe1e0
mov edi, dword ptr [esp + 0x24]; fld dword ptr [edi]; fsub dword ptr [ebx]; fld dword ptr [edi + 4]"""
M_55D9D0 = """sub esp, 8; push edi; mov edi, ecx; call 0xffffe4e0; cmp byte ptr [edi + 0xa0], 2; jae 0x93
mov eax, dword ptr [esp + 0x24]; push ebx; push esi; push eax; mov ecx, edi; call 0xffffdc00
cmp byte ptr [edi + 0xa0], 0; mov ebx, dword ptr [esp + 0x18]; jne 0x35; push ebx; call 0xffffe1e0
mov esi, dword ptr [esp + 0x24]; fld dword ptr [esi]; fsub dword ptr [ebx]; fld dword ptr [esi + 4]"""


def test_reg_swap_is_seen_in_0x0055D9D0():
    f = D.diagnose(T_55D9D0, M_55D9D0, "")
    assert [x.shape for x in f] == [8]
    assert "esi and edi exchanged" in f[0].evidence and f[0].moves[0] == "r_bool_helper"


# ---------------------------------------------------------------- 9. constants folded

T_58AE70 = "fld dword ptr [ecx + 0x40]; fmul dword ptr [0x73c728]; fptan; fstp st(0); fld st(1); " \
           "fmul dword ptr [0x72f3c8]; fmul dword ptr [0x7644ec]; fptan"
M_58AE70 = "fld dword ptr [ecx + 0x40]; fmul dword ptr [0x73c728]; fptan; fstp st(0); fld dword ptr [0]; " \
           "fmul st(2); fmul dword ptr [0x7644ec]; fptan"
NEAR_58AE70 = """
extern "C" const float DAT_0072F3C8;   // degrees to radians

void SniperState::sub_0058AE70(float fov, bool notify)
{
    float clamped = Clamp(fov, m_Field3C, m_Field40);
    m_Field38 = clamped;
    m_Field48 = (float)tan(m_Field40 * 0.0087266462f) / (float)tan(clamped * DAT_0072F3C8 * 0.5f);
}
"""


def test_const_fold_is_seen_in_0x0058AE70():
    f = D.diagnose(T_58AE70, M_58AE70, NEAR_58AE70)
    assert [x.shape for x in f] == [9] and f[0].moves[0] == "r_split_fold"


def test_split_fold_and_the_literal_give_the_matched_text_of_0x0058AE70():
    """120 of 127 as written. The doctor splits the product and writes the constant as the literal the game
    holds at 0x0072F3C8: 127 of 127, the registry's own text (`float radians = clamped * 0.017453292f;`)."""
    split = outs(P.r_split_fold, NEAR_58AE70)
    assert split == ['extern "C" const float DAT_0072F3C8; // degrees to radians void SniperState::sub_0058AE70(float '
                     'fov, bool notify) { float clamped = Clamp(fov, m_Field3C, m_Field40); m_Field38 = clamped; '
                     'float f1 = clamped * DAT_0072F3C8; m_Field48 = (float)tan(m_Field40 * 0.0087266462f) / '
                     '(float)tan(f1 * 0.5f); }']
    pi_180 = struct.pack("<f", 0.017453292)
    lit = D.literal_move(lambda va, n: pi_180 if va == 0x0072F3C8 else b"\0" * n)
    o = outs(lit, NEAR_58AE70.replace("clamped * DAT_0072F3C8 * 0.5f", "f1 * 0.5f").replace(
        "m_Field38 = clamped;", "m_Field38 = clamped; float f1 = clamped * DAT_0072F3C8;"))
    assert o and "float f1 = clamped * 0.017453292f;" in o[0] and "DAT_0072F3C8" not in o[0]


# ---------------------------------------------------------------- 10. setcc, ?: and two arms

T_461DC0 = "push ebx; mov ebx, dword ptr [esp + 8]; push ebx; call 0xf790; add esp, 4; xor al, al; cmp bl, al; pop ebx; " \
           "je 0x17; mov al, 1; mov byte ptr [0x7c0d33], al; mov byte ptr [0x7c0c60], al; ret"
M_461DC0 = T_461DC0.replace("cmp bl, al", "test bl, bl")
NEAR_461DC0 = """
void __cdecl sub_00461DC0(unsigned char on) { sub_00471550(on); bool v = false; if (on != 0) v = true; DAT_007C0D33 = v; DAT_007C0C60 = v; DAT_007C0B46 = v; DAT_007C0AF4 = v; }
"""


def test_setcc_is_seen_in_0x00461DC0_and_arms_store_writes_its_match():
    """42 of 44 as written; the two arms (the registry's text) match at the first check."""
    f = D.diagnose(T_461DC0, M_461DC0, NEAR_461DC0)
    assert [x.shape for x in f] == [10] and f[0].moves[0] == "r_arms_store"
    assert outs(P.r_arms_store, NEAR_461DC0) == [
        "void __cdecl sub_00461DC0(unsigned char on) { sub_00471550(on); if (on != 0) { DAT_007C0D33 = true; "
        "DAT_007C0C60 = true; DAT_007C0B46 = true; DAT_007C0AF4 = true; } else { DAT_007C0D33 = false; "
        "DAT_007C0C60 = false; DAT_007C0B46 = false; DAT_007C0AF4 = false; } }"]


def test_setcc_counts_and_bool_return():
    assert shapes("cmp eax, ecx; setb al; ret", "xor eax, eax; cmp ecx, edx; sbb eax, eax; neg eax; ret") == [10]
    src = "bool f(int a, int b) { return a < b; }"
    assert outs(P.r_bool_return, src) == ["bool f(int a, int b) { if (a < b) return true; return false; }"]
    assert outs(P.r_bool_return, outs(P.r_bool_return, src)[0]) == [src]


def test_ternary_value_both_ways():
    src = "void f(int c) { m_x = c ? 2 : 7; }"
    o = outs(P.r_ternary_value, src)
    assert o == ["void f(int c) { if (c) m_x = 2; else m_x = 7; }"]
    assert outs(P.r_ternary_value, o[0]) == ["void f(int c) { m_x = (c) ? 2 : 7; }"]


# ---------------------------------------------------------------- the doctor as a whole

def test_identical_code_has_no_finding():
    assert D.diagnose(T_438320, T_438320, NEAR_438320) == []


def test_suggested_moves_are_permute_moves_best_first():
    f = D.diagnose(T_56C900, M_56C900, NEAR_56C900)
    moves = D.suggested_moves(f)
    assert moves[0][0] is P.r_result_local
    assert all(callable(m) for m, _w in moves)


class FakeScorer:
    """Scores a text by how many of the wanted pieces it has (no compiler): the doctor's search on its own."""
    def __init__(self, want, target=b"\x90" * 8):
        self.want, self.target, self.last, self.n = want, target, {}, 0

    def score(self, text, slot):
        self.n += 1
        flat = re.sub(r"\s+", " ", text)
        hit = sum(1 for w in self.want if w in flat)
        ok = hit == len(self.want)
        # a result whose bytes say "bool kept in BL" until both pieces are there
        mine = bytes.fromhex("8ad8c3") if not ok else bytes.fromhex("32c0c3")
        self.last[slot] = {"ok": True, "compiled_hex": mine.hex(), "matched_bytes": hit, "diff_details": []}
        return (hit, hit / len(self.want), 0), ok


def test_treat_chains_two_moves_and_stops_at_the_match(monkeypatch):
    """0x00534A50 needs two moves (r_getter, then r_result_local, or the other way): the doctor's search
    re-diagnoses the best result and goes one step further."""
    src = INFO_534A50 + NEAR_534A50
    sc = FakeScorer(["result = m_Field64.sub_0051EBA0()->m_Kind == 10;", "PermGetFieldB8()"])
    found = D.Finding(1, "bool-result", "test", "test", ["r_result_local", "r_getter"], 3.0)
    monkeypatch.setattr(D, "diagnose", lambda t, m, s: [found])
    P.FOCUS[:] = ["vfunc_45"]
    s, body, good, named, used, _r = D.treat(sc, "", src, sc.target, None, budget=30)
    P.FOCUS[:] = []
    flat = re.sub(r"\s+", " ", body).strip()
    assert good and "PermGetFieldB8()" in flat and flat.endswith("return result; }") and used <= 12


def test_mutate_favours_the_doctors_moves():
    rng = random.Random(1)
    src = NEAR_534FD0
    P.FOCUS[:] = ["vfunc_45"]
    got = [P.mutate(src, rng, [(P.r_result_and_chain, 5.0)]) for _ in range(20)]
    P.FOCUS[:] = []
    assert sum("bool result = m_Field5C.sub_005292E0(3000) &&" in g for g in got) >= 6


def test_listing_offsets_and_loops():
    ins = D.parse_listing("0x10: mov eax, 1; 0x20: dec eax; jne 0x20; ret")
    assert [i.off for i in ins] == [0x10, 0x20, 0x21, 0x22]
    assert D._loops(ins) == [(1, 2)]
