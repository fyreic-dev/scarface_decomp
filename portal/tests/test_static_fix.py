"""portal/scripts/static_fix.py: a starter's hand-written once-only guards rewritten into function-local statics.

No compiler and no game files: each fixture is a starter trimmed to what the rewrite reads (the guard blocks
are the starter's own text for the function named), and the test checks the C++ that comes out. Where the
rewrite was proved with the compiler, the comment says what it gave.

    python3 -m pytest portal/tests/test_static_fix.py -q -p no:cacheprovider
"""
import json
import re
import struct
import sys
from pathlib import Path

import pytest

SCRIPTS = Path(__file__).resolve().parent.parent / "scripts"
if str(SCRIPTS) not in sys.path:
    sys.path.insert(0, str(SCRIPTS))

import static_fix as S  # noqa: E402


def flat(text):
    return re.sub(r"\s+", " ", text).strip()


# 0x005C8C00: four statics on one guard, the exception state stored after each (local_4 = r_edi), the bit-4
# block with the state set first (local_4 = r_ebx). The rewrite took the starter from 6 to 335 of 369 bytes.
FOUR_STATICS = """\
// bin: pc
// va: 0x005C8C00

extern "C" int DAT_0072F1F0;
extern "C" char DAT_00754524[];
extern "C" char DAT_00754548[];
extern "C" int DAT_008288DC;
extern "C" int DAT_008288E0;
extern "C" int DAT_008288E4;
extern "C" int DAT_008288E8;
extern "C" unsigned char DAT_008288EC;
int __cdecl sub_00491F50(int);

void __cdecl sub_005C8C00(void)
{
    int local_4, r_ebx, r_edi, r_esi, t13;

    r_edi = 0;
    r_esi = DAT_0072F1F0;
    r_edi |= -1;
    if (!(DAT_008288EC & 1)) {
        *(int*)&DAT_008288EC |= 1;
        DAT_008288E8 = ((int (__cdecl*)(int))r_esi)(sub_00491F50((int)DAT_00754524));
        local_4 = r_edi;
    }
    r_ebx = 2;
    if (!(DAT_008288EC & 2)) {
        *(int*)&DAT_008288EC |= 2;
        DAT_008288E4 = ((int (__cdecl*)(int))r_esi)(sub_00491F50((int)DAT_00754548));
        local_4 = r_edi;
    }
    if (!(DAT_008288EC & 4)) {
        *(int*)&DAT_008288EC |= 4;
        local_4 = r_ebx;
        DAT_008288E0 = ((int (__cdecl*)(int))r_esi)(sub_00491F50((int)DAT_00754548));
        local_4 = r_edi;
    }
    if (!(DAT_008288EC & 8)) {
        *(int*)&DAT_008288EC |= 8;
        DAT_008288DC = ((int (__cdecl*)(int))r_esi)(sub_00491F50((int)DAT_00754524));
        local_4 = r_edi;
    }
    if (t13 == DAT_008288E4) return;
    if (t13 != DAT_008288DC) return;
}
"""


def test_four_statics_on_one_guard():
    out, done = S.rewrite(FOUR_STATICS)
    statics = re.findall(r"static int (s_[0-9A-F]{8}) = ", out)
    assert statics == ["s_008288E8", "s_008288E4", "s_008288E0", "s_008288DC"]     # the guard's bit order
    assert "static int s_008288E8 = ((int (__cdecl*)(int))r_esi)(sub_00491F50((int)DAT_00754524));" in out
    assert "local_4 =" not in out                     # the exception state is the compiler's to write now
    assert "DAT_008288EC" not in out                  # the guard: its bit tests and its declaration
    assert not re.search(r"extern \"C\" int DAT_0082888[0-9A-F]", out)
    assert "if (t13 == s_008288E4) return;" in out and "if (t13 != s_008288DC) return;" in out
    assert "r_ebx = 2;" in out and "r_edi |= -1;" in out          # the rest of the starter as it was
    assert len(done) == 4 and done[0].startswith("DAT_008288EC bit 1: static int s_008288E8")


# 0x0042B950: the value through EAX, the state stored from ESI.
REGISTER_TEMP = """\
extern "C" char DAT_00732D4C[];
extern "C" int DAT_00806BB8;
extern "C" unsigned char DAT_00806BBC;
int __cdecl sub_006DC190(int, int);

int __cdecl sub_0042B950(int a1)
{
    int local_4, r_eax, r_esi;

    r_esi = -1;
    if (!(DAT_00806BBC & 1)) {
        *(int*)&DAT_00806BBC |= 1;
        r_eax = sub_006DC190((int)DAT_00732D4C, 0);
        DAT_00806BB8 = r_eax;
        local_4 = r_esi;
    }
    r_eax = a1;
    return DAT_00806BB8 + r_eax;
}
"""


def test_value_through_a_register():
    out, _ = S.rewrite(REGISTER_TEMP)
    assert "static int s_00806BB8 = sub_006DC190((int)DAT_00732D4C, 0);" in out
    assert "return s_00806BB8 + r_eax;" in out
    assert "DAT_00806BB8" not in out and "DAT_00806BBC" not in out
    assert "local_4 = r_esi" not in out


def test_a_register_read_after_the_block_is_set_from_the_static():
    src = REGISTER_TEMP.replace("    r_eax = a1;\n", "")
    out, _ = S.rewrite(src)
    assert flat("static int s_00806BB8 = sub_006DC190((int)DAT_00732D4C, 0); r_eax = s_00806BB8;") in flat(out)


# 0x00533630's shape: the starter's own `static int s = (int)f();` read as `*(float*)&s`. Rewritten, the
# function matched (153 to 243 of 243 bytes).
OWN_FLOAT = """\
float __cdecl sub_00492110(int, int);
extern "C" char DAT_00743A4C[];

bool __cdecl sub_00533630(float a1)
{
    int r_eax;
    static int s_00824AF4 = (int)sub_00492110((int)DAT_00743A4C, 0);
    if (a1 < *(float*)&s_00824AF4) {
        r_eax = s_00824AF4;
        return true;
    }
    return false;
}
"""


def test_the_starters_own_float_static():
    out, done = S.rewrite(OWN_FLOAT)
    assert "static float s_00824AF4 = sub_00492110((int)DAT_00743A4C, 0);" in out
    assert "if (a1 < s_00824AF4) {" in out
    assert "r_eax = *(int*)&s_00824AF4;" in out           # a read of its bits stays a read of its bits
    assert done == ["s_00824AF4: float"]


def test_an_integer_static_stays_an_integer():
    src = OWN_FLOAT.replace("*(float*)&s_00824AF4", "(float)s_00824AF4")
    out, done = S.rewrite(src)
    assert out == src and done == []


def test_a_float_static_typed_from_the_games_fstp():
    code = bytes.fromhex("E8 00000000 D91D 08A88200 C3")          # call ..; fstp dword ptr [0x0082A808]; ret
    stores = S.game_float_stores(code, 0x00500000)
    assert stores == {0x0082A808}
    src = """\
extern "C" int DAT_0082A808;
extern "C" unsigned char DAT_0082A80C;
float __cdecl sub_00492110(int, int);

void __cdecl sub_00500000(void)
{
    if (!(DAT_0082A80C & 1)) {
        *(int*)&DAT_0082A80C |= 1;
        DAT_0082A808 = (int)sub_00492110(0, 0);
    }
    sub_00500100(DAT_0082A808);
}
"""
    out, _ = S.rewrite(src, stores)
    assert "static float s_0082A808 = sub_00492110(0, 0);" in out
    assert "sub_00500100(*(int*)&s_0082A808);" in out
    plain, _ = S.rewrite(src)                                      # without the game's bytes: its declared type
    assert "static int s_0082A808 = (int)sub_00492110(0, 0);" in plain


def test_a_guard_block_it_cannot_read_leaves_the_whole_file():
    """One block with other work in it: no block of the function is rewritten (the compiler numbers the bits
    of its own guard, so half the statics real and half hand-written can't be right)."""
    src = FOUR_STATICS.replace("        DAT_008288E4 = ((int", "        // TODO: fcos\n        DAT_008288E4 = ((int")
    with pytest.raises(S.Unreadable, match="TODO"):
        S.rewrite(src)


def test_fix_file_says_why_and_writes_nothing(tmp_path, monkeypatch):
    monkeypatch.setattr(S, "_game", lambda text: (frozenset(), None))      # the same with or without binaries/
    p = tmp_path / "pc_005C8C00.cpp"
    p.write_text(FOUR_STATICS.replace("        DAT_008288DC = ((int", "        sub_00401000();\n        DAT_008288DC = ((int"))
    out, why = S.fix_file(p)
    assert out is None and why[0].startswith("left as it is:")
    assert S.main([str(p)]) == 1 and not (tmp_path / "pc_005C8C00.static.cpp").exists()


def test_main_writes_the_static_file(tmp_path, capsys):
    p = tmp_path / "pc_0042B950.cpp"
    p.write_text(REGISTER_TEMP)
    assert S.main([str(p)]) == 0
    assert "static int s_00806BB8" in (tmp_path / "pc_0042B950.static.cpp").read_text()
    assert "written:" in capsys.readouterr().out


def test_a_flag_test_that_sets_no_bit_is_not_a_guard():
    src = """\
extern "C" unsigned char DAT_00806BBC;
void __cdecl sub_00401000(void)
{
    if (!(DAT_00806BBC & 1)) {
        sub_00401100();
    }
}
"""
    assert S.rewrite(src) == (src, [])


# 0x00427B90: EAX to the low dword, 0 to the high one: an unsigned 64-bit static.
INT64 = """\
extern "C" char DAT_00732DD0[];
extern "C" int DAT_00806930;
extern "C" int DAT_00806934;
extern "C" unsigned char DAT_00806938;
int __cdecl sub_004216C0(int);

int __cdecl sub_00427B90(int a1)
{
    int local_4, r_eax, r_edx;

    if (!(DAT_00806938 & 1)) {
        *(int*)&DAT_00806938 |= 1;
        r_eax = sub_004216C0((int)DAT_00732DD0);
        DAT_00806930 = r_eax;
        DAT_00806934 = 0;
    }
    r_eax = DAT_00806930;
    r_edx = DAT_00806934;
    return r_eax;
}
"""


def test_a_64_bit_static():
    out, _ = S.rewrite(INT64)
    assert "static unsigned __int64 s_00806930 = sub_004216C0((int)DAT_00732DD0);" in out
    assert "unsigned int __cdecl sub_004216C0(int);" in out
    assert "r_eax = *(int*)&s_00806930;" in out and "r_edx = *((int*)&s_00806930 + 1);" in out
    signed, _ = S.rewrite(INT64.replace("DAT_00806934 = 0;", "DAT_00806934 = r_edx;").replace(
        "    r_edx = DAT_00806934;\n", ""))
    assert "static __int64 s_00806930 = sub_004216C0((int)DAT_00732DD0);" in signed
    assert "__int64 __cdecl sub_004216C0(int);" in signed


# 0x0058C670: an object built through ECX, its destructor registered with atexit; the else part sets the
# register the block set (`r_edi |= -1`).
OBJECT = """\
extern "C" char DAT_008272E0[];
extern "C" unsigned char DAT_008272E4;
extern "C" char DAT_00749C58[];
int __cdecl sub_006683B0(int);
int __cdecl sub_0070276E(int);
int __cdecl sub_0072D6F0(void);

int __cdecl sub_0058C670(int a1)
{
    int local_4, r_eax, r_ecx, r_edi;

    if (!(DAT_008272E4 & 1)) {
        *(int*)&DAT_008272E4 |= 1;
        r_eax = sub_006683B0((int)DAT_00749C58);
        r_ecx = (int)DAT_008272E0;
        ((Object*)r_ecx)->sub_006ECD80(r_eax);
        sub_0070276E((int)sub_0072D6F0);
        r_edi |= -1;
        local_4 = r_edi;
    } else {
        r_edi |= -1;
    }
    r_eax = ((Object*)a1)->sub_005721A0((int)DAT_008272E0);
    return r_eax;
}
"""


def test_an_object_with_a_destructor():
    stub = 0x0072D6F0
    code = bytes([0xB9]) + struct.pack("<I", 0x008272E0) + bytes([0xE9]) + struct.pack("<i", 0x005E1BB0 - (stub + 10))
    out, _ = S.rewrite(OBJECT, read=lambda va, n: code[:n] if va == stub else b"")
    assert "static Class_006ECD80_and_005E1BB0 s_008272E0(sub_006683B0((int)DAT_00749C58));" in out
    assert flat("class Class_006ECD80_and_005E1BB0 { public: Class_006ECD80_and_005E1BB0(int); "
                "~Class_006ECD80_and_005E1BB0(); char m_pad00[0x4]; };") in flat(out)
    assert out.index("class Class_006ECD80") < out.index("int __cdecl sub_0058C670")
    assert "sub_005721A0((int)&s_008272E0)" in out
    assert out.count("r_edi |= -1;") == 1 and "} else {" not in out
    with pytest.raises(S.Unreadable, match="atexit"):              # no game bytes: no destructor to name
        S.rewrite(OBJECT)


def test_an_object_without_a_destructor():
    src = OBJECT.replace("        sub_0070276E((int)sub_0072D6F0);\n", "")
    out, _ = S.rewrite(src)
    assert "static Class_006ECD80 s_008272E0(sub_006683B0((int)DAT_00749C58));" in out
    assert "~Class_006ECD80" not in out


# 0x0042F8D0: two zeros, then the call's result into the second: an 8-byte static with its own constructor.
STRUCT = """\
extern "C" int DAT_0080A4A0;
extern "C" int DAT_0080A4A4;
extern "C" unsigned char DAT_0080A4A8;
extern "C" char DAT_007332F8[];
int __cdecl sub_006DC230(int, int);

int __cdecl sub_0042F8D0(void)
{
    int r_ebx;

    r_ebx = 0;
    if (!(DAT_0080A4A8 & 1)) {
        *(int*)&DAT_0080A4A8 |= 1;
        DAT_0080A4A0 = r_ebx;
        DAT_0080A4A4 = 0;
        DAT_0080A4A4 = sub_006DC230((int)DAT_007332F8, 0);
    }
    return ((Object*)&DAT_0080A4A0)->sub_004BF5D0(DAT_0080A4A4);
}
"""


def test_a_static_struct_built_by_its_constructor():
    out, _ = S.rewrite(STRUCT)
    assert flat("struct Static_0080A4A0 { __forceinline Static_0080A4A0() { m_00 = 0; m_04 = 0; "
                "m_04 = sub_006DC230((int)DAT_007332F8, 0); } int m_00; int m_04; };") in flat(out)
    assert "static Static_0080A4A0 s_0080A4A0;" in out
    assert "((Object*)&s_0080A4A0.m_00)->sub_004BF5D0(s_0080A4A0.m_04);" in out    # r_ebx is always 0 here
    with pytest.raises(S.Unreadable, match="reads the function's own values"):
        S.rewrite(STRUCT.replace("    r_ebx = 0;\n", "    r_ebx = sub_00401000();\n"))


def test_a_constant_keeps_its_guard_through_a_constructor():
    src = STRUCT.replace("        DAT_0080A4A4 = 0;\n        DAT_0080A4A4 = sub_006DC230((int)DAT_007332F8, 0);\n", "")
    out, _ = S.rewrite(src)
    assert "static Static_0080A4A0 s_0080A4A0;" in out and "Static_0080A4A0() { m_00 = 0; }" in out


# 0x004F8CA0: a function that returns a class by value straight into the static (`push 0x3F5F66F3; push &s`).
# Matched as `static Class_0050F090 s_00823690 = sub_0050F090(0.87266463f);`.
BY_VALUE = """\
extern "C" int DAT_00823690;
extern "C" unsigned char DAT_00823694;
int __cdecl sub_0050F090(int, int);

int __cdecl sub_004F8CA0(int a2)
{
    if (!(DAT_00823694 & 1)) {
        *(int*)&DAT_00823694 |= 1;
        sub_0050F090((int)&DAT_00823690, 0x3F5F66F3);
    }
    return sub_0050EE50(a2, DAT_00823690);
}
"""


def test_a_static_returned_by_value():
    out, _ = S.rewrite(BY_VALUE)
    assert "static Class_0050F090 s_00823690 = sub_0050F090(0.87266463f);" in out
    assert "Class_0050F090 __cdecl sub_0050F090(float);" in out
    assert "int __cdecl sub_0050F090(int, int);" not in out
    assert "sub_0050EE50(a2, *(int*)&s_00823690)" in out


def test_float_literals():
    assert S._float_literal("0x3F5F66F3") == "0.87266463f"
    assert S._float_literal("0x3F800000") == "1.0f"
    assert S._float_literal("0x40000000") == "2.0f"
    assert S._float_literal("12") == "" and S._float_literal("0x00000010") == ""


# 0x004CB560: the block and its else part both zero EBX.
ELSE_PART = """\
extern "C" int DAT_00822410;
extern "C" int DAT_00822414;
extern "C" unsigned char DAT_00822418;
extern "C" char DAT_007332E0[];
int __cdecl sub_006DC230(int, int);

int __cdecl sub_004CB560(float a1)
{
    int r_eax, r_ebx;

    if (!(DAT_00822418 & 1)) {
        *(int*)&DAT_00822418 |= 1;
        r_ebx = 0;
        DAT_00822410 = 0;
        DAT_00822414 = 0;
        r_eax = sub_006DC230((int)DAT_007332E0, 0);
        DAT_00822414 = r_eax;
    } else {
        r_ebx = 0;
    }
    r_eax = DAT_00822414;
    return r_eax == r_ebx;
}
"""


def test_an_else_part_that_sets_the_same_register():
    out, _ = S.rewrite(ELSE_PART)
    assert flat("static Static_00822410 s_00822410; r_ebx = 0; r_eax = s_00822410.m_04;") in flat(out)
    assert "else" not in out
    with pytest.raises(S.Unreadable, match="else part"):
        S.rewrite(ELSE_PART.replace("    } else {\n        r_ebx = 0;\n", "    } else {\n        sub_00401000();\n"))


def test_an_early_return_at_the_end_of_the_function_goes():
    """0x004F7BA0: the starter copies the function's tail into the block (matched as
    `static int s_value = sub_00534800() + 1;`)."""
    src = """\
extern "C" int DAT_00823668;
extern "C" unsigned char DAT_0082366C;
int __cdecl sub_00534800(void);

void __cdecl sub_004F7BA0(void)
{
    if (!(DAT_0082366C & 1)) {
        *(int*)&DAT_0082366C |= 1;
        DAT_00823668 = sub_00534800() + 1;
        return;
    }
}
"""
    out, _ = S.rewrite(src)
    assert flat("void __cdecl sub_004F7BA0(void) { static int s_00823668 = sub_00534800() + 1; }") in flat(out)


def test_the_starters_file_local_globals_count_as_declarations():
    src = REGISTER_TEMP.replace('extern "C" int DAT_00806BB8;',
                                "static int DAT_00806BB8;    // file-local: the game's instruction order needs it")
    out, _ = S.rewrite(src)
    assert "static int s_00806BB8 = sub_006DC190" in out and "DAT_00806BB8" not in out


def test_static_functions_reads_the_frames_and_the_map(tmp_path, monkeypatch):
    frames = {"functions": {
        "0x00401010": {"objects": [{"kind": "static", "guard": "0x00800000", "bit": 0}]},
        "0x00401020": {"objects": [{"kind": "static", "guard": "0x00800004", "bit": 0}]},     # matched
        "0x00401030": {"objects": [{"kind": "local", "at": "-0x10"}]},                         # no static
        "0x00700000": {"objects": [{"kind": "static", "guard": "0x00800008", "bit": 0}]}}}    # too high
    site = {"bins": {"pc": {"start": 0x00401000, "d": [0, 16, 16, 16, 0x2FEFD0], "s": [5, 5, 5, 5, 5],
                            "m": "10101"[:4] + "0"}}}
    (tmp_path / "frames.json").write_text(json.dumps(frames))
    (tmp_path / "map.json").write_text(json.dumps(site))
    monkeypatch.setattr(S, "EH_FRAMES", tmp_path / "frames.json")
    monkeypatch.setattr(S, "MAP", tmp_path / "map.json")
    assert S.static_functions(0x00650000) == [0x00401010]
    assert S.static_functions(0x00800000) == [0x00401010, 0x00700000]


# 0x0056D5D0's shape: a static built in one case of a switch. A later case label in its scope does not
# compile (C2360, even for a static), so the static gets braces up to that label.
SWITCH = """\
extern "C" Object DAT_008258F8;
extern "C" unsigned char DAT_008258FC;
extern "C" char DAT_007476A8[];

void __cdecl sub_0056D5D0(int a1)
{
    int r_eax;

    switch (a1) {
    case 0:
        if (!(DAT_008258FC & 1)) {
            *(int*)&DAT_008258FC |= 1;
            DAT_008258F8.sub_006ECD80((int)DAT_007476A8);
        }
        sub_00576FC0((int)&DAT_008258F8);
        break;
    case 1:
        r_eax = 3;
        break;
    }
L_10:
    return;
}
"""


def test_a_static_in_a_switch_gets_braces_up_to_the_next_case():
    out, _ = S.rewrite(SWITCH)
    assert flat("case 0: { static Class_006ECD80 s_008258F8((int)DAT_007476A8); sub_00576FC0((int)&s_008258F8); "
                "break; } case 1:") in flat(out)
    with pytest.raises(S.Unreadable, match="after a later case label"):
        S.rewrite(SWITCH.replace("        r_eax = 3;\n", "        sub_00576FC0((int)&DAT_008258F8);\n"))


def test_a_static_used_outside_its_block_is_left():
    src = SWITCH.replace("    switch (a1) {\n    case 0:\n", "    if (a1) {\n").replace(
        "        break;\n    case 1:\n        r_eax = 3;\n        break;\n    }\n", "    }\n    sub_00401000(&DAT_008258F8);\n")
    with pytest.raises(S.Unreadable, match="outside the block"):
        S.rewrite(src)
    assert S.rewrite(src.replace("    sub_00401000(&DAT_008258F8);\n", ""))[0].count("static Class_006ECD80") == 1


def test_an_objects_next_dwords_are_its_own_up_to_the_guard():
    """0x004A4210: the object at 0x0081CD70 is read again as DAT_0081CD74; its guard follows at +8."""
    src = """\
// bin: pc
// va: 0x004A4210
extern "C" Object DAT_0081CD70;
extern "C" int DAT_0081CD74;
extern "C" unsigned char DAT_0081CD78;
extern "C" char DAT_0073B0B0[];

bool Class_004A4210::vfunc_03(int* a1)
{
    if (!(DAT_0081CD78 & 1)) {
        *(int*)&DAT_0081CD78 |= 1;
        DAT_0081CD70.sub_0043FEE0((int)DAT_0073B0B0);
    }
    return a1[0] == DAT_0081CD70 && a1[1] == DAT_0081CD74;
}
"""
    out, _ = S.rewrite(src)
    assert "return a1[0] == *(int*)&s_0081CD70 && a1[1] == ((int*)&s_0081CD70)[1];" in out
    assert "char m_pad00[0x8];" in out
    assert out.startswith("// verify: python portal/verify.py work/pc_004A4210.cpp --va 0x004A4210 --bin pc "
                          "--match '?vfunc_03@Class_004A4210@@'\n")
    assert S.verify_line(out) == out                      # one line is enough


def test_no_verify_line_for_a_function_named_for_its_address():
    out, _ = S.rewrite("// bin: pc\n// va: 0x0058C670\n" + OBJECT.replace(
        "        sub_0070276E((int)sub_0072D6F0);\n", ""))
    assert "// verify:" not in out


def test_one_definition_per_class_the_largest():
    small = "class Class_0042C0C0\n{\npublic:\n    Class_0042C0C0(int);\n    char m_pad00[0x4];\n};"
    large = small.replace("0x4]", "0x8]")
    assert S.one_per_name([small, large, small]) == [large]


def test_register_constants():
    src = ("r_ebp = 0;\nr_ebx = 0;\nr_ebx >>= 1;\nr_ecx = 0;\n// TODO: imul ecx\nr_eax = 0;\nr_esi = 2;\n"
           "f(&r_esi);\nr_edi = 0;\nr_edi = 1;\n")
    assert S.register_constants(src) == {"r_ebp": "0"}
