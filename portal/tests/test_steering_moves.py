"""The two steering moves of 15 December 2026: `T* self = this;` and a member store through a named reference
(portal/scripts/permute.py r_self_this / r_store_via_ref, the diff doctor's shapes 11 and 12 in
portal/scripts/doctor.py, and portal/scripts/autosteer.py).

No compiler is needed: the moves are given C++ and must write the documented spelling (the fixtures are the
near misses the research swarm closed with it, cut to what the move reads), and the doctor is given the two
instruction listings of those near misses.

    python3 -m pytest portal/tests/test_steering_moves.py -q -p no:cacheprovider
"""
import importlib.util
import random
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
SCRIPTS = HERE.parent / "scripts"
if str(SCRIPTS) not in sys.path:
    sys.path.insert(0, str(SCRIPTS))

import permute as P  # noqa: E402
import autosteer as A  # noqa: E402

_spec = importlib.util.spec_from_file_location("diff_doctor", SCRIPTS / "doctor.py")   # portal/doctor.py is
D = importlib.util.module_from_spec(_spec)                                               # the setup check
sys.modules["diff_doctor"] = D
_spec.loader.exec_module(D)


def flat(s):
    return re.sub(r"\s+", " ", s).strip()


def selfify(src):
    m = P.mask_strings(src)
    return P.selfify(src, m, P.focus_function(src, m))


# ---------------------------------------------------------------- self = this

# 0x0044CE50: 107 of 111 as written; with self (the kept text) 111 of 111
CLASS_44CE50 = """
class Class_0044A910
{
public:
    void sub_0044A910(short id);
};

extern bool __cdecl sub_0044ED80(Class_0044A910* o);

struct Entry_0044CE50
{
    char m_pad00[0xC];
    Class_0044A910* m_Field0C; // +0x0C
    short m_Field10;           // +0x10
    char m_pad12[2];
};

class Class_0044CE50
{
public:
    void sub_0044CE50();
    Entry_0044CE50* Get(short i) { return &m_Field04[i]; }
    char m_pad00[4];
    Entry_0044CE50* m_Field04; // +0x04
    char m_pad08[4];
    short m_Field0C;           // +0x0C
    char m_pad0E[7];
    bool m_Field15;            // +0x15
};
"""
NEAR_44CE50 = CLASS_44CE50 + """
void Class_0044CE50::sub_0044CE50()
{
    if (m_Field15 == true)
        return;
    int n = m_Field0C;
    m_Field15 = true;
    for (int i = 0; i < n; i++) {
        if (Get(i)->m_Field0C) {
            if (sub_0044ED80(Get(i)->m_Field0C))
                Get(i)->m_Field0C->sub_0044A910(Get(i)->m_Field10);
            else
                Get(i)->m_Field0C = 0;
        }
    }
}
"""
MATCH_44CE50 = CLASS_44CE50 + """
void Class_0044CE50::sub_0044CE50()
{
    Class_0044CE50* self = this;
    if (self->m_Field15 == true)
        return;
    int n = self->m_Field0C;
    self->m_Field15 = true;
    for (int i = 0; i < n; i++) {
        if (self->Get(i)->m_Field0C) {
            if (sub_0044ED80(self->Get(i)->m_Field0C))
                self->Get(i)->m_Field0C->sub_0044A910(self->Get(i)->m_Field10);
            else
                self->Get(i)->m_Field0C = 0;
        }
    }
}
"""


def test_self_writes_the_match_of_0x0044CE50_and_takes_it_out_again():
    assert selfify(NEAR_44CE50) == MATCH_44CE50
    assert selfify(MATCH_44CE50) == NEAR_44CE50


def test_self_reaches_members_and_methods_only():
    src = """
enum { KIND_A = 4 };
int g_count;
int Helper(int);
class Base { public: int m_Base; void Tick(); static int s_Count; };
class C : public Base
{
public:
    struct Item { int v; };
    enum Mode { MODE_A, MODE_B };
    typedef int Handle;
    int f(int m_Shadow);
    static int Make();
    int m_A, m_B;
    int m_Shadow;
    Item m_Item;
    Mode m_Mode;
    unsigned m_Flag : 1;
    C* m_Next;
};
int C::f(int m_Shadow)
{
    Item it;
    Handle h = 0;
    int k = KIND_A + g_count + Helper(m_A) + ::Helper(1) + s_Count + Make();
    m_B = m_Next->m_A + m_Item.v + m_Base + m_Shadow + it.v + h;
    this->m_A = MODE_B;
    Tick();
    m_Flag = 1;
    switch (m_Mode) { case MODE_A: return k; }
    return sizeof(Item);
}
"""
    out = flat(selfify(src)).split("int C::f(int m_Shadow) {")[1]
    assert out.startswith(" C* self = this; Item it; Handle h = 0;")
    assert "int k = KIND_A + g_count + Helper(self->m_A) + ::Helper(1) + s_Count + Make();" in out
    assert "self->m_B = self->m_Next->m_A + self->m_Item.v + self->m_Base + m_Shadow + it.v + h;" in out
    assert "self->m_A = MODE_B; self->Tick(); self->m_Flag = 1; switch (self->m_Mode) { case MODE_A: return k; }" in out
    assert out.endswith("return sizeof(Item); }")


def test_self_is_const_in_a_const_method_and_not_written_where_there_is_no_this():
    src = "class C { public: int Get() const; int m_A; static int S(); };\n" \
          "int C::Get() const\n{\n    return m_A;\n}\n"
    assert "    const C* self = this;\n    return self->m_A;" in selfify(src)
    assert selfify("int f(int a)\n{\n    return a;\n}\n") is None                  # a free function
    assert selfify("class C { public: static int S(); int m_A; };\nint C::S()\n{\n    return 1;\n}\n") is None
    assert selfify("class C { public: void f(); int m_A; };\nvoid C::f()\n{\n}\n") is None       # nothing to reach
    one_line = "class C { public: int f(); int m_A; }; int C::f() { return m_A; }"
    assert selfify(one_line) == "class C { public: int f(); int m_A; }; int C::f() { C* self = this; return self->m_A; }"


def test_self_through_a_namespace_qualified_class_and_with_a_name_taken():
    src = "namespace r { class Ren { public: void f(int self); int m_X; }; }\n" \
          "void r::Ren::f(int self)\n{\n    m_X = self;\n}\n"
    out = selfify(src)
    assert "    r::Ren* self1 = this;\n    self1->m_X = self;" in out


def test_r_self_this_is_a_toggle_and_listed():
    a = P.r_self_this(NEAR_44CE50, P.mask_strings(NEAR_44CE50), random.Random(0))
    P.FOCUS[:] = ["sub_0044CE50"]
    try:
        assert P.r_self_this(NEAR_44CE50, P.mask_strings(NEAR_44CE50), random.Random(0)) == MATCH_44CE50
        assert P.r_self_this(MATCH_44CE50, P.mask_strings(MATCH_44CE50), random.Random(0)) == NEAR_44CE50
    finally:
        P.FOCUS[:] = []
    assert a in (MATCH_44CE50, None)
    assert P.r_self_this in P.REWRITES and P.r_store_via_ref in P.REWRITES
    assert P.r_self_this.__doc__ and P.r_store_via_ref.__doc__
    assert "r_self_this" in D.move_table() and "r_store_via_ref" in D.move_table()


# ---------------------------------------------------------------- a store through a named reference

# 0x0054BB40: 122 of 138 as written; `int* mode = &m_Field48; *mode = 7;` matched it (138 of 138)
NEAR_54BB40 = """
struct Field38
{
    void sub_004BF590(int);
};

class __declspec(novtable) Class_0054B130
{
public:
    Class_0054B130(int a1, int a2) { sub_0054B0B0(a1, a2); }
    void sub_0054B0B0(int, int);
    ~Class_0054B130();
    virtual void vfunc_00();
    int m_Field04;
};

class Class_0054BB40 : public Class_0054B130
{
public:
    Class_0054BB40(int a1, int a2);
    char m_pad08[0x28];
    int m_Field30; // +0x30
    int m_Field34; // +0x34
    Field38 m_Field38; // +0x38
    char m_pad39[0x3];
    int m_Field3C; // +0x3C
    int m_Field40; // +0x40
    int m_Field44; // +0x44
    int m_Field48; // +0x48
    int m_Field4C; // +0x4C
    int m_Field50; // +0x50
    int m_Field54; // +0x54
    float m_Field58; // +0x58
    int m_Field5C; // +0x5C
};

Class_0054BB40::Class_0054BB40(int a1, int a2)
    : Class_0054B130(a1, a2)
{
    m_Field30 = 0;
    m_Field34 = 0;
    m_Field38.sub_004BF590(0);
    m_Field3C = 0;
    m_Field40 = 0;
    m_Field48 = 7;
    m_Field4C = 0;
    m_Field50 = 0;
    m_Field44 = 0;
    m_Field54 = -1;
    m_Field58 = 999.0f;
    m_Field5C = 1;
    m_Field04 = a1;
}
"""


def test_one_variant_per_member_store_in_source_order():
    vs = P.store_variants(NEAR_54BB40)
    assert [label for label, _t in vs] == ["ref_m_Field30", "ref_m_Field34", "ref_m_Field3C", "ref_m_Field40",
                                           "ref_m_Field48", "ref_m_Field4C", "ref_m_Field50", "ref_m_Field44",
                                           "ref_m_Field54", "ref_m_Field58", "ref_m_Field5C", "ref_m_Field04"]
    text = dict(vs)["ref_m_Field48"]
    assert "    m_Field40 = 0;\n    int& ref1 = m_Field48;\n    ref1 = 7;\n    m_Field4C = 0;" in text
    assert text.replace("    int& ref1 = m_Field48;\n    ref1 = 7;", "    m_Field48 = 7;") == NEAR_54BB40
    assert "float& ref1 = m_Field58;\n    ref1 = 999.0f;" in dict(vs)["ref_m_Field58"]
    assert "int& ref1 = m_Field04;\n    ref1 = a1;" in dict(vs)["ref_m_Field04"]     # a member of the base


def test_pointer_form_and_preferred_offsets_first():
    vs = P.store_variants(NEAR_54BB40, form="ptr", prefer=(0x40, 0x48))
    assert [label for label, _t in vs][:3] == ["ptr_m_Field40", "ptr_m_Field48", "ptr_m_Field30"]
    assert "    int* ptr1 = &m_Field48;\n    *ptr1 = 7;\n" in vs[1][1]


def test_stores_that_cannot_take_a_reference_are_left_alone():
    src = """
class C
{
public:
    C(int& r);
    int& m_Ref;
    const int m_Const;
    unsigned m_Bits : 3;
    int m_Arr[4];
    int m_Plain;
    static int s_Count;
};
C::C(int& r) : m_Ref(r), m_Const(1)
{
    int m_Local;
    m_Local = 1;
    m_Ref = 2;
    m_Bits = 3;
    s_Count = 4;
    m_Arr[2] = 5;
    this->m_Plain = 6;
    m_Plain == 7;
}
"""
    vs = P.store_variants(src)
    assert [label for label, _t in vs] == ["ref_m_Arr2", "ref_this->m_Plain".replace("this->", "")]
    assert "int& ref1 = m_Arr[2];\n    ref1 = 5;" in vs[0][1]
    assert "int& ref1 = this->m_Plain;\n    ref1 = 6;" in vs[1][1]


def test_a_store_in_a_switch_or_a_function_with_goto_gets_its_own_block():
    src = """
class C { public: void f(int k); int m_A; int m_B; };
void C::f(int k)
{
    switch (k) {
    case 1:
        m_A = 1;
        break;
    }
    if (k) {
        m_B = 2;
    }
}
"""
    a, b = [t for _l, t in P.store_variants(src)]
    assert "    case 1:\n        { int& ref1 = m_A; ref1 = 1; }\n        break;" in a
    assert "        int& ref1 = m_B;\n        ref1 = 2;\n" in b
    g = src.replace("    if (k) {", "    if (k) {\n        goto out;").replace("        m_B = 2;\n    }", "        m_B = 2;\n    }\nout:\n    ;")
    assert "{ int& ref1 = m_B; ref1 = 2; }" in P.store_variants(g)[1][1]


def test_r_store_via_ref_writes_one_of_the_variants():
    got = set()
    for seed in range(30):
        new = P.r_store_via_ref(NEAR_54BB40, P.mask_strings(NEAR_54BB40), random.Random(seed))
        assert new and new != NEAR_54BB40
        got.add(new)
    every = {t for _l, t in P.store_variants(NEAR_54BB40)} | {t for _l, t in P.store_variants(NEAR_54BB40, form="ptr")}
    assert got <= every and len(got) > 5


def test_the_moves_take_odd_source_without_raising():
    for src in (NEAR_54BB40, NEAR_44CE50, "int f() { return 0; }", "class C { void f(); }; void C::f() { m_",
                "void C::f() { m_A = 1; }", "", "class C {"):
        for cut in (len(src), len(src) // 2):
            text = src[:cut]
            for move in P.STEER_REWRITES:
                for seed in range(3):
                    new = move(text, P.mask_strings(text), random.Random(seed))
                    assert new is None or isinstance(new, str)
            assert isinstance(A.variants(text), list)


# ---------------------------------------------------------------- the doctor: shapes 11 and 12

T_44CE50 = "movsx eax, word ptr [esp + 4]; lea eax, [eax + eax*2]; shl eax, 2; mov ecx, dword ptr [esi + 4]; " \
           "mov eax, dword ptr [esi + eax + 0xc]; test eax, eax; je 0x40"
M_44CE50 = T_44CE50.replace("[esi + eax + 0xc]", "[eax + esi + 0xc]")

T_5A7330 = "push eax; call dword ptr [edx + 0x7c]; movsx ecx, word ptr [esi + 0xe0]; movsx edi, word ptr [esi + 0xd4]; " \
           "lea eax, [esp + 0x18]; push eax; add edi, ecx"
M_5A7330 = "push eax; call dword ptr [edx + 0x7c]; movsx ecx, word ptr [esi + 0xd4]; movsx edi, word ptr [esi + 0xe0]; " \
           "lea eax, [esp + 0x18]; push eax; add edi, ecx"

T_54BB40 = "call 0x10; mov ecx, dword ptr [esp + 0xc]; mov dword ptr [esi + 0x3c], edi; mov dword ptr [esi + 0x40], edi; " \
           "mov dword ptr [esi + 0x48], 7; mov dword ptr [esi + 0x4c], edi; mov dword ptr [esi + 0x50], edi; " \
           "mov dword ptr [esi + 0x44], edi; mov dword ptr [esi + 0x54], 0xffffffff"
M_54BB40 = "call 0x10; mov ecx, dword ptr [esp + 0xc]; mov dword ptr [esi + 0x3c], edi; mov dword ptr [esi + 0x40], edi; " \
           "mov dword ptr [esi + 0x4c], edi; mov dword ptr [esi + 0x50], edi; mov dword ptr [esi + 0x44], edi; " \
           "mov dword ptr [esi + 0x48], 7; mov dword ptr [esi + 0x54], 0xffffffff"

# 0x00630D00: the next call's `push ebx; lea ecx, [esi + 0x14c]` rises above the zero stores in the rebuild
T_630D00 = "call 0x10; mov dword ptr [esi + 0x12c], ebx; mov byte ptr [esi + 0x130], bl; mov dword ptr [esi + 0x134], ebx; " \
           "mov dword ptr [esi + 0x138], ebx; mov dword ptr [esi + 0x13c], ebx; mov dword ptr [esi + 0x140], ebx; " \
           "mov dword ptr [esi + 0x144], ebx; push ebx; lea ecx, [esi + 0x14c]; mov dword ptr [esi + 0x148], ebx; " \
           "call 0x20; push ebx"
M_630D00 = "call 0x10; push ebx; lea ecx, [esi + 0x14c]; mov dword ptr [esi + 0x12c], ebx; mov byte ptr [esi + 0x130], bl; " \
           "mov dword ptr [esi + 0x134], ebx; mov dword ptr [esi + 0x138], ebx; mov dword ptr [esi + 0x13c], ebx; " \
           "mov dword ptr [esi + 0x140], ebx; mov dword ptr [esi + 0x144], ebx; mov dword ptr [esi + 0x148], ebx; " \
           "call 0x20; push ebx"


def test_sib_order_names_self_first():
    f = D.diagnose(T_44CE50, M_44CE50, NEAR_44CE50)
    assert [x.shape for x in f] == [11] and f[0].moves[0] == "r_self_this"
    assert "`mov eax, dword ptr [esi + eax + 0xc]`" in f[0].evidence
    assert D.diagnose(T_44CE50, T_44CE50, NEAR_44CE50) == []


def test_two_loads_exchanged_name_self():
    f = D.diagnose(T_5A7330, M_5A7330)
    assert 11 in [x.shape for x in f]
    assert next(x for x in f if x.shape == 11).moves[0] == "r_self_this"


def test_store_order_in_a_constructor_names_the_reference_and_where():
    f = D.diagnose(T_54BB40, M_54BB40, NEAR_54BB40)
    assert f[0].shape == 12 and f[0].weight == 3.0 and "in a constructor" in f[0].evidence
    assert f[0].moves[0] == "r_store_via_ref" and f[0].hint[:2] == (0x40, 0x48)
    # outside a constructor the same shape is less sure
    g = D.diagnose(T_54BB40, M_54BB40, "void f() { }")
    assert next(x for x in g if x.shape == 12).weight < 3.0


def test_a_call_set_up_moved_across_the_stores_is_a_store_order():
    f = D.diagnose(T_630D00, M_630D00, "class C { public: C(); int m_X; }; C::C() { m_X = 0; }")
    s12 = next(x for x in f if x.shape == 12)
    assert "after 7 member stores in the game, after 0 here in a constructor" in s12.evidence
    assert s12.hint[:2] == (0x144, 0x148)


def test_candidates_enumerate_every_variant_preferred_first():
    P.FOCUS[:] = []
    c = D.candidates(P.r_store_via_ref, NEAR_54BB40, prefer=(0x48,))
    assert len(c) == 12 and "int& ref1 = m_Field48;" in c[0][1]
    assert D.candidates(P.r_self_this, MATCH_44CE50) == [("variant 1", NEAR_44CE50)]
    assert len(D.candidates(P.r_swap_statements, NEAR_54BB40, seeds=3)) == 3


class FakeScorer:
    """Scores a text by whether it has the wanted piece (no compiler)."""
    def __init__(self, want, target, mine):
        self.want, self.target, self.mine, self.last, self.n = want, target, mine, {}, 0

    def score(self, text, slot):
        self.n += 1
        ok = self.want in re.sub(r"\s+", " ", text)
        self.last[slot] = {"ok": True, "compiled_hex": (self.target if ok else self.mine).hex(),
                           "matched_bytes": 9 if ok else 1, "diff_details": []}
        return (9 if ok else 1, 1.0 if ok else 0.5, 0), ok


def test_treat_tries_the_store_the_doctor_points_at_first(monkeypatch):
    found = D.Finding(12, "store-order", "test", "test", ["r_store_via_ref"], 3.0, (0x48, 0x40))
    monkeypatch.setattr(D, "diagnose", lambda t, m, s: [found])
    sc = FakeScorer("int& ref1 = m_Field48; ref1 = 7;", b"\x90\xc3", b"\xcc\xc3")
    s, body, good, named, used, _r = D.treat(sc, "", NEAR_54BB40, sc.target, None, budget=20)
    assert good and used == 1 and "int& ref1 = m_Field48;" in body


# ---------------------------------------------------------------- autosteer

def test_autosteer_variants_and_focus():
    P.FOCUS[:] = []
    vs = A.variants(NEAR_44CE50)
    assert [label for label, _t in vs] == ["self", "ref_m_Field15"] and vs[0][1] == MATCH_44CE50
    assert [label for label, _t in A.variants(MATCH_44CE50)][0] == "unself"
    assert len(A.variants(NEAR_54BB40, only="ref", form="ptr")) == 12
    assert A.variants(NEAR_54BB40, only="self")[0][0] == "self"
    A.set_focus("// bin: pc\n// verify: python portal/verify.py x --match '??0Foo@@QAE@H@Z'\n", "", 0x0054BB40)
    assert P.FOCUS == ["0Foo", "sub_0054BB40"]
    A.set_focus("", "", 0x0054BB40)
    assert P.FOCUS == ["sub_0054BB40"]
    P.FOCUS[:] = []
