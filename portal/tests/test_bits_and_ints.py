"""Bit fields, flags and integer arithmetic: the facts in docs/COMPILER_NOTES.md ("Bit fields, flags and integer arithmetic"),
checked by compiling.

Each test is one rule of the notes. They need the real compiler (cl.exe 13.10.3052) and are skipped without it.
If one fails, the notes are wrong for this compiler: fix the notes, not the test.
"""
import pytest
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

import msvc_verify as MV
from conftest import needs_compiler

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
G6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
MD = Cs(CS_ARCH_X86, CS_MODE_32)
_UNITS = {}


def unit(src: str, flags: str = G7) -> dict:
    """Every function of the file: {name: (instructions as 'mnemonic operands', bytes, names it refers to)}."""
    key = (src, flags)
    if key not in _UNITS:
        r = MV.compile_cpp(src, flags)
        assert r.ok, r.error
        co = MV.CoffObject(r.obj)
        _UNITS[key] = {f.name: ([f"{i.mnemonic} {i.op_str}".strip() for i in MD.disasm(f.code, 0)], f.code,
                                [co.symbols[s].name for (_o, s, _t) in f.relocs if s in co.symbols])
                       for f in co.functions()}
    return _UNITS[key]


def lines(src: str, name: str, flags: str = G7) -> list:
    """One function's instructions, without the final `ret` and with jump targets dropped."""
    ins = next(v[0] for k, v in unit(src, flags).items() if name in k)
    out = []
    for x in ins:
        if x.startswith("ret"):
            continue
        out.append(x.split()[0] if x[0] == "j" and not x.startswith("jmp") else x)
    return out


def text(src: str, name: str, flags: str = G7) -> str:
    return "; ".join(lines(src, name, flags)).replace("dword ptr ", "")


def refers(src: str, name: str, flags: str = G7) -> list:
    return next(v[2] for k, v in unit(src, flags).items() if name in k)


def code(src: str, name: str, flags: str = G7) -> bytes:
    return next(v[1] for k, v in unit(src, flags).items() if name in k)


# ---- one-bit flags --------------------------------------------------------------------------------------------

def bit_struct(base: str, bit: int) -> str:
    pad = f"{base} pad : {bit}; " if bit else ""
    return f"struct S {{ int x; {pad}{base} f : 1; {base} h : 1; }};\nvoid g();\n"


TEST_OPS = ("void __fastcall t(S* p) { if (p->f) g(); }\n"
            "void __fastcall s1(S* p) { p->f = 1; }\nvoid __fastcall s0(S* p) { p->f = 0; }\n"
            "void __fastcall sv(S* p, int v) { p->f = v; }\nvoid __fastcall tg(S* p) { p->f = !p->f; }\n"
            "void __fastcall cp(S* p, S* q) { p->f = q->f; }\n")


@needs_compiler
@pytest.mark.parametrize("bit", [0, 2, 7, 9, 15, 17, 30])
def test_g7_tests_one_bit_with_a_byte_test_whatever_the_declaration(bit):
    want = f"test byte ptr [ecx + {4 + bit // 8}], {hex(1 << bit % 8) if (1 << bit % 8) > 9 else 1 << bit % 8}"
    for base in ("unsigned", "int"):
        assert lines(bit_struct(base, bit) + TEST_OPS, "?t@")[:2] == [want, "je"]
    word = f"struct S {{ int x; unsigned f; }};\nvoid g();\nvoid __fastcall t(S* p) {{ if (p->f & {hex(1 << bit)}) g(); }}"
    assert lines(word, "?t@")[:2] == [want, "je"]
    if bit < 8:
        assert lines(bit_struct("bool", bit) + TEST_OPS.replace("int v", "bool v"), "?t@")[:2] == [want, "je"]


@needs_compiler
def test_g6_tests_one_bit_of_a_dword_in_five_ways():
    def first(bit):
        return lines(bit_struct("unsigned", bit) + TEST_OPS, "?t@", G6)[:3]
    assert first(2) == ["test byte ptr [ecx + 4], 4", "je", "jmp 0xb"]
    assert first(7) == ["mov al, byte ptr [ecx + 4]", "test al, al", "jns"]              # the byte's sign
    assert first(9) == ["mov eax, dword ptr [ecx + 4]", "test ah, 2", "je"]
    assert first(15) == ["mov eax, dword ptr [ecx + 4]", "test ah, ah", "jns"]
    assert first(17) == ["test dword ptr [ecx + 4], 0x20000", "je", "jmp 0xe"]            # the only dword test
    assert first(31) == ["mov eax, dword ptr [ecx + 4]", "test eax, eax", "jns"]


@needs_compiler
def test_setting_one_bit_the_operand_size_says_the_type_and_the_flag():
    def s(base, bit, fn, flags=G7):
        return lines(bit_struct(base, bit) + TEST_OPS.replace("int v", "bool v") if base == "bool" else bit_struct(base, bit) + TEST_OPS,
                     fn, flags)[0]
    assert s("unsigned", 2, "?s1@") == "or dword ptr [ecx + 4], 4"             # a dword field, bit 0..6
    assert s("unsigned", 2, "?s0@") == "and dword ptr [ecx + 4], 0xfffffffb"
    assert s("bool", 2, "?s1@") == "or byte ptr [ecx + 4], 4"                  # a byte field
    assert s("bool", 2, "?s0@") == "and byte ptr [ecx + 4], 0xfb"
    assert s("unsigned", 9, "?s1@") == "or byte ptr [ecx + 5], 2"              # /G7 goes to the bit's own byte
    assert s("unsigned", 9, "?s0@") == "and byte ptr [ecx + 5], 0xfd"
    assert s("unsigned", 7, "?s1@") == "or byte ptr [ecx + 4], 0x80"
    assert s("unsigned", 9, "?s1@", G6) == "or dword ptr [ecx + 4], 0x200"     # /G6 keeps the dword
    assert s("unsigned", 9, "?s0@", G6) == "and dword ptr [ecx + 4], 0xfffffdff"
    assert s("unsigned", 7, "?s1@", G6) == "or dword ptr [ecx + 4], 0x80"
    word = "struct S { int x; unsigned f; };\nvoid __fastcall s1(S* p) { p->f |= 4; }\nvoid __fastcall s9(S* p) { p->f |= 0x200; }"
    assert lines(word, "?s1@") == ["or dword ptr [ecx + 4], 4"]                # a flag word gives the same bytes
    assert lines(word, "?s9@") == ["or byte ptr [ecx + 5], 2"]


@needs_compiler
def test_a_run_time_value_goes_into_a_bit_field_with_xor_and_xor():
    assert lines(bit_struct("unsigned", 9) + TEST_OPS, "?sv@") == \
        ["shl edx, 9", "xor edx, dword ptr [ecx + 4]", "and edx, 0x200", "xor dword ptr [ecx + 4], edx"]
    assert lines(bit_struct("unsigned", 0) + TEST_OPS, "?sv@") == \
        ["mov eax, dword ptr [ecx + 4]", "xor eax, edx", "and eax, 1", "xor dword ptr [ecx + 4], eax"]
    b = bit_struct("bool", 2) + "void __fastcall sv(S* p, bool v) { p->f = v; }"
    assert lines(b, "?sv@") == ["add dl, dl", "add dl, dl", "xor dl, byte ptr [ecx + 4]", "and dl, 4", "xor byte ptr [ecx + 4], dl"]
    top = "struct S { int x; unsigned pad : 31; unsigned f : 1; };\nvoid __fastcall sv(S* p, int v) { p->f = v; }"
    assert lines(top, "?sv@") == ["mov eax, dword ptr [ecx + 4]", "shl edx, 0x1f", "and eax, 0x7fffffff", "or edx, eax",
                                  "mov dword ptr [ecx + 4], edx"]                  # the unit's top field: and, shl, or
    flag = ("struct S { int x; unsigned f; };\nvoid __fastcall a(S* p, bool v) { if (v) p->f |= 4; else p->f &= ~4; }\n"
            "void __fastcall b(S* p, int v) { p->f = (p->f & ~4) | (v ? 4 : 0); }")
    assert lines(flag, "?a@") == ["test dl, dl", "je", "or dword ptr [ecx + 4], 4", "and dword ptr [ecx + 4], 0xfffffffb"]
    assert "sbb edx, edx" in lines(flag, "?b@")


@needs_compiler
def test_toggling_a_bit_field_is_not_an_xor_and_toggling_a_flag_word_is():
    bf = lines(bit_struct("unsigned", 9) + TEST_OPS, "?tg@")
    assert bf == ["mov eax, dword ptr [ecx + 4]", "mov edx, eax", "not edx", "xor edx, eax", "and edx, 0x200", "xor edx, eax",
                  "mov dword ptr [ecx + 4], edx"]
    word = "struct S { int x; unsigned f; };\nvoid __fastcall tg(S* p) { p->f ^= 0x200; }"
    assert lines(word, "?tg@") == ["xor dword ptr [ecx + 4], 0x200"]          # not narrowed to a byte, even under /G7
    assert lines(word, "?tg@", G6) == ["xor dword ptr [ecx + 4], 0x200"]


@needs_compiler
def test_copying_a_signed_bit_field_shows_a_shift_pair():
    assert lines(bit_struct("unsigned", 2) + TEST_OPS, "?cp@") == \
        ["mov eax, dword ptr [edx + 4]", "xor eax, dword ptr [ecx + 4]", "and eax, 4", "xor dword ptr [ecx + 4], eax"]
    assert lines(bit_struct("int", 2) + TEST_OPS, "?cp@") == \
        ["mov eax, dword ptr [edx + 4]", "shl eax, 0x1d", "sar eax, 0x1d", "xor eax, dword ptr [ecx + 4]", "and eax, 4",
         "xor dword ptr [ecx + 4], eax"]


@needs_compiler
def test_a_one_bit_field_returned_as_a_value():
    b = bit_struct("bool", 2) + ("bool __fastcall r(S* p) { return p->f; }\nbool __fastcall n(S* p) { if (p->f) return false; return true; }\n"
                                 "int __fastcall i(S* p) { return p->f; }")
    assert lines(b, "?r@") == ["mov al, byte ptr [ecx + 4]", "shr al, 2", "and al, 1"]
    assert lines(b, "?n@") == ["mov al, byte ptr [ecx + 4]", "shr al, 2", "not al", "and al, 1"]
    assert lines(b, "?i@", G6)[0] == "xor eax, eax" and lines(b, "?i@")[0] == "mov al, byte ptr [ecx + 4]"   # /G6 clears first
    s = bit_struct("int", 2) + "int __fastcall i(S* p) { return p->f; }"
    assert lines(s, "?i@") == ["mov eax, dword ptr [ecx + 4]", "shl eax, 0x1d", "sar eax, 0x1f"]     # 0 or -1
    u = bit_struct("unsigned", 2) + "int __fastcall i(S* p) { return p->f; }"
    assert lines(u, "?i@") == ["mov eax, dword ptr [ecx + 4]", "shr eax, 2", "and eax, 1"]


TESTSET = ("struct S { int x; bool a:1; bool b:1; int y; unsigned ua:1; unsigned ub:1; };\nvoid g();\n"
           "void __fastcall once(S* p) { if (!p->b) { p->b = true; g(); } }\nvoid __fastcall plain(S* p) { p->b = true; }\n"
           "void __fastcall other(S* p) { if (p->ua) p->ub = 1; }\nvoid __fastcall rt(S* p, bool v) { p->b = v; }\n")


@needs_compiler
def test_a_bit_set_right_after_a_test_of_the_same_unit_is_done_in_the_register():
    assert lines(TESTSET, "?plain@") == ["or byte ptr [ecx + 4], 2"]
    assert lines(TESTSET, "?once@")[:5] == ["mov al, byte ptr [ecx + 4]", "test al, 2", "jne", "or al, 2", "mov byte ptr [ecx + 4], al"]
    assert lines(TESTSET, "?other@")[:5] == ["mov eax, dword ptr [ecx + 0xc]", "test al, 1", "je", "or al, 2", "mov dword ptr [ecx + 0xc], eax"]
    assert lines(TESTSET, "?other@", G6)[3] == "or eax, 2"                               # /G6 works on the whole register


@needs_compiler
def test_g6_stores_a_run_time_bit_through_a_register_and_g7_in_memory():
    assert lines(TESTSET, "?rt@") == ["add dl, dl", "xor dl, byte ptr [ecx + 4]", "and dl, 2", "xor byte ptr [ecx + 4], dl"]
    assert lines(TESTSET, "?rt@", G6) == ["mov al, byte ptr [ecx + 4]", "shl dl, 1", "xor dl, al", "and dl, 2", "xor al, dl",
                                         "mov byte ptr [ecx + 4], al"]


# ---- wider bit-fields -----------------------------------------------------------------------------------------

WIDE = ("struct S {{ int x; {t} pad : 2; {t} f : 3; {t} h : 1; }};\nvoid g();\n"
        "int __fastcall rd(S* p) {{ return p->f; }}\n"
        "void __fastcall eq(S* p) {{ if (p->f == 2) g(); }}\nvoid __fastcall qe(S* p) {{ if (2 == p->f) g(); }}\n"
        "void __fastcall z(S* p) {{ if (p->f == 0) g(); }}\nvoid __fastcall gt(S* p) {{ if (p->f > 2) g(); }}\n"
        "void __fastcall ev(S* p, int v) {{ if (p->f == v) g(); }}\n"
        "void __fastcall s3(S* p) {{ p->f = 3; }}\nvoid __fastcall s0(S* p) {{ p->f = 0; }}\nvoid __fastcall s7(S* p) {{ p->f = 7; }}\n"
        "void __fastcall sv(S* p, int v) {{ p->f = v; }}\n")


@needs_compiler
def test_a_wide_bit_field_is_read_with_shr_and_when_unsigned_and_shl_sar_when_signed():
    assert lines(WIDE.format(t="unsigned"), "?rd@") == ["mov eax, dword ptr [ecx + 4]", "shr eax, 2", "and eax, 7"]
    assert lines(WIDE.format(t="int"), "?rd@") == ["mov eax, dword ptr [ecx + 4]", "shl eax, 0x1b", "sar eax, 0x1d"]


@needs_compiler
def test_a_wide_bit_field_is_compared_with_a_constant_in_place():
    for t in ("unsigned", "int"):                       # equality does not show the sign
        assert lines(WIDE.format(t=t), "?eq@")[:4] == ["mov eax, dword ptr [ecx + 4]", "and al, 0x1c", "cmp al, 8", "jne"]
        assert lines(WIDE.format(t=t), "?qe@")[:4] == ["mov eax, dword ptr [ecx + 4]", "and eax, 0x1c", "cmp al, 8", "jne"]
        assert lines(WIDE.format(t=t), "?z@")[:2] == ["test byte ptr [ecx + 4], 0x1c", "jne"]
    assert lines(WIDE.format(t="unsigned"), "?gt@")[:4] == ["mov eax, dword ptr [ecx + 4]", "and al, 0x1c", "cmp al, 8", "jbe"]
    assert lines(WIDE.format(t="int"), "?gt@")[:5] == ["mov eax, dword ptr [ecx + 4]", "and al, 0xfc", "shl eax, 0x1b",
                                                       "cmp eax, 0x40000000", "jle"]
    assert lines(WIDE.format(t="unsigned"), "?ev@")[:4] == ["mov eax, dword ptr [ecx + 4]", "shr eax, 2", "and eax, 7", "cmp eax, edx"]


@needs_compiler
def test_storing_a_constant_in_a_wide_bit_field():
    u = WIDE.format(t="unsigned")
    assert lines(u, "?s0@") == ["and dword ptr [ecx + 4], 0xffffffe3"]                                   # zero: one and
    assert lines(u, "?s7@") == ["or dword ptr [ecx + 4], 0x1c"]                                          # all ones: one or
    assert lines(u, "?s3@") == ["mov eax, dword ptr [ecx + 4]", "and al, 0xef", "or al, 0xc", "mov dword ptr [ecx + 4], eax"]
    assert lines(u, "?s3@", G6) == ["mov eax, dword ptr [ecx + 4]", "and eax, 0xffffffef", "or eax, 0xc", "mov dword ptr [ecx + 4], eax"]
    assert lines(u, "?sv@") == ["lea eax, [edx*4]", "xor eax, dword ptr [ecx + 4]", "and eax, 0x1c", "xor dword ptr [ecx + 4], eax"]


MERGE = ("struct S {{ int x; {t} a:1; {t} b:1; {t} c:1; {t} d:1; {t} e:4; {t} k:1; int y; }};\nvoid g();\n"
         "void __fastcall tt(S* p) {{ p->a = 1; p->b = 1; }}\nvoid __fastcall rv(S* p) {{ p->b = 1; p->a = 1; }}\n"
         "void __fastcall ff(S* p) {{ p->a = 0; p->c = 0; }}\nvoid __fastcall tf(S* p) {{ p->a = 1; p->b = 0; }}\n"
         "void __fastcall ot(S* p) {{ p->a = 1; p->x = 5; p->b = 1; }}\nvoid __fastcall ca(S* p) {{ p->a = 1; g(); p->b = 1; }}\n"
         "void __fastcall by(S* p) {{ p->a = 1; p->k = 1; }}\n"
         "int __fastcall either(S* p) {{ if (p->a || p->b) return 1; return 0; }}\n"
         "int __fastcall both(S* p) {{ if (p->a && p->b) return 1; return 0; }}\n")


@needs_compiler
def test_neighbouring_constant_stores_to_bit_fields_become_one_instruction():
    u, b = MERGE.format(t="unsigned"), MERGE.format(t="bool")
    assert lines(u, "?tt@") == lines(u, "?rv@") == ["or dword ptr [ecx + 4], 3"]            # in either order
    assert lines(b, "?tt@") == ["or byte ptr [ecx + 4], 3"]
    assert lines(u, "?ff@") == ["and dword ptr [ecx + 4], 0xfffffffa"]
    assert lines(u, "?tf@") == ["mov eax, dword ptr [ecx + 4]", "and al, 0xfd", "or al, 1", "mov dword ptr [ecx + 4], eax"]
    assert lines(u, "?tf@", G6) == ["mov eax, dword ptr [ecx + 4]", "and eax, 0xfffffffd", "or eax, 1", "mov dword ptr [ecx + 4], eax"]
    assert lines(u, "?ot@") == ["or dword ptr [ecx + 4], 3", "mov dword ptr [ecx], 5"]      # across another store
    assert lines(u, "?ot@", G6) == ["mov eax, dword ptr [ecx + 4]", "or eax, 3", "mov dword ptr [ecx], 5", "mov dword ptr [ecx + 4], eax"]
    assert [x for x in lines(u, "?ca@") if x.startswith("or ")] == ["or dword ptr [esi + 4], 1", "or dword ptr [esi + 4], 2"]  # not across a call
    assert lines(u, "?by@") == ["or dword ptr [ecx + 4], 0x101"]                            # one dword unit
    assert lines(b, "?by@") == ["mov al, 1", "or byte ptr [ecx + 4], al", "or byte ptr [ecx + 5], al"]   # bool fields: one byte each


@needs_compiler
def test_two_flags_tested_together():
    u = MERGE.format(t="unsigned")
    assert lines(u, "?either@")[:2] == ["test byte ptr [ecx + 4], 3", "jne"]
    assert lines(u, "?both@")[:5] == ["mov eax, dword ptr [ecx + 4]", "test al, 1", "je", "test al, 2", "je"]


MASKS = ("struct S { int x; unsigned f; };\nvoid g();\nenum { A = 1, B = 2, C = 0x100, D = 0x8000, E = 0x10000 };\n"
         "void __fastcall any(S* p) { if (p->f & (A | B)) g(); }\nvoid __fastcall isa(S* p) { if ((p->f & (A | B)) == A) g(); }\n"
         "void __fastcall all(S* p) { if ((p->f & (A | B)) == (A | B)) g(); }\n"
         "void __fastcall span(S* p) { if (p->f & (A | C)) g(); }\nvoid __fastcall hi(S* p) { if (p->f & (C | D)) g(); }\n"
         "void __fastcall sspan(S* p) { p->f |= A | C; }\nvoid __fastcall shi(S* p) { p->f |= C | D; }\n"
         "void __fastcall two(S* p) { p->f &= ~A; p->f |= B; }\n"
         "bool __fastcall r1(S* p) { return (p->f & C) != 0; }\nbool __fastcall r2(S* p) { if (p->f & C) return true; return false; }\n"
         "bool __fastcall r3(S* p) { if (p->f & C) return false; return true; }\nint __fastcall r4(S* p) { return p->f & C; }\n"
         "bool __fastcall r5(S* p) { return (p->f & C) == C; }\n")


@needs_compiler
def test_a_mask_that_spans_two_bytes_is_the_only_dword_test_under_g7():
    assert lines(MASKS, "?any@")[:2] == ["test byte ptr [ecx + 4], 3", "je"]
    assert lines(MASKS, "?span@")[:2] == ["test dword ptr [ecx + 4], 0x101", "je"]
    assert lines(MASKS, "?hi@")[:2] == ["test byte ptr [ecx + 5], 0x81", "je"]
    assert lines(MASKS, "?hi@", G6)[:3] == ["mov eax, dword ptr [ecx + 4]", "test ah, 0x81", "je"]
    assert lines(MASKS, "?isa@")[:4] == ["mov eax, dword ptr [ecx + 4]", "and al, 3", "cmp al, 1", "jne"]
    assert lines(MASKS, "?all@")[:4] == ["mov eax, dword ptr [ecx + 4]", "and eax, 3", "cmp al, 3", "jne"]
    assert lines(MASKS, "?sspan@") == ["or dword ptr [ecx + 4], 0x101"]
    assert lines(MASKS, "?shi@") == ["or byte ptr [ecx + 5], 0x81"]
    assert lines(MASKS, "?shi@", G6) == ["or dword ptr [ecx + 4], 0x8100"]
    assert lines(MASKS, "?two@") == ["mov eax, dword ptr [ecx + 4]", "and al, 0xfe", "or al, 2", "mov dword ptr [ecx + 4], eax"]


@needs_compiler
def test_a_flag_returned_as_bool_says_how_the_return_was_written():
    assert lines(MASKS, "?r1@") == ["mov eax, dword ptr [ecx + 4]", "shr eax, 8", "and eax, 1"]     # return (f & C) != 0;
    assert lines(MASKS, "?r2@") == ["mov eax, dword ptr [ecx + 4]", "shr eax, 8", "and al, 1"]      # if (..) return true; return false;
    assert lines(MASKS, "?r3@") == ["mov eax, dword ptr [ecx + 4]", "shr eax, 8", "not al", "and al, 1"]
    assert lines(MASKS, "?r4@") == ["mov eax, dword ptr [ecx + 4]", "and eax, 0x100"]
    assert lines(MASKS, "?r5@")[-2:] == ["sete cl", "mov al, cl"]
    assert lines(MASKS, "?r5@", G6)[-4:] == ["sub eax, 0x100", "neg eax", "sbb eax, eax", "inc eax"]


# ---- 0 or 1 from a comparison ---------------------------------------------------------------------------------

BOOLS = ("struct S { int a; int b; unsigned ua; unsigned ub; bool f; bool g; };\nint u(); bool t(); void gb(bool);\n"
         "bool __fastcall b1(S* p) { return p->b != 0; }\nbool __fastcall b2(S* p) { if (p->b != 0) return true; return false; }\n"
         "bool __fastcall b3(S* p) { return p->b ? true : false; }\nint __fastcall i1(S* p) { return p->b != 0; }\n"
         "bool __fastcall e1(S* p) { return p->a == p->b; }\nint __fastcall e2(S* p) { return p->a == p->b; }\n"
         "bool __fastcall u1(S* p) { return p->ua < p->ub; }\nbool __fastcall u2(S* p) { if (p->ua < p->ub) return true; return false; }\n"
         "bool __fastcall u3(S* p) { return p->ua >= p->ub; }\n"
         "bool __fastcall yes() { return true; }\nint __fastcall one() { return 1; }\nbool __fastcall no() { return false; }\n"
         "bool __fastcall a1(S* p) { return p->f && p->g; }\nbool __fastcall a2(S* p) { if (p->f && p->g) return true; return false; }\n"
         "bool __fastcall m1(S* p) { return p->f; }\nint __fastcall m2(S* p) { return p->f; }\n"
         "int __fastcall c1() { return u() != 0; }\nint __fastcall c2() { return u() == 0; }\n"
         "bool __fastcall c3() { if (u()) return true; return false; }\nvoid __fastcall c4() { gb(u() != 0); }\n"
         "bool __fastcall c5() { return !t(); }\n")


@needs_compiler
def test_a_comparison_returned_directly_clears_the_register_first():
    assert text(BOOLS, "?b1@") == "xor eax, eax; cmp [ecx + 4], eax; setne al"
    assert text(BOOLS, "?i1@") == "xor eax, eax; cmp [ecx + 4], eax; setne al"              # the same in an int function
    assert text(BOOLS, "?b2@") == "cmp [ecx + 4], 0; setne al"                              # if (..) return true; return false;
    assert text(BOOLS, "?b3@") == "cmp [ecx + 4], 0; setne al"                              # ? true : false
    assert text(BOOLS, "?b1@", G6) == "mov edx, [ecx + 4]; xor eax, eax; test edx, edx; setne al"
    assert text(BOOLS, "?b2@", G6) == "mov eax, [ecx + 4]; test eax, eax; setne al"


@needs_compiler
def test_two_values_compared_as_a_value():
    assert text(BOOLS, "?e1@") == "mov eax, [ecx]; xor edx, edx; cmp eax, [ecx + 4]; sete dl; mov al, dl"
    assert text(BOOLS, "?e2@") == "mov eax, [ecx]; xor edx, edx; cmp eax, [ecx + 4]; sete dl; mov eax, edx"
    assert text(BOOLS, "?e1@", G6) == "mov eax, [ecx]; sub eax, [ecx + 4]; neg eax; sbb eax, eax; inc eax"
    assert text(BOOLS, "?u1@") == "mov eax, [ecx + 8]; cmp eax, [ecx + 0xc]; sbb eax, eax; neg eax"       # unsigned <: borrow
    assert text(BOOLS, "?u2@") == "mov eax, [ecx + 8]; cmp eax, [ecx + 0xc]; setb al"
    assert text(BOOLS, "?u3@") == "mov eax, [ecx + 8]; cmp eax, [ecx + 0xc]; sbb eax, eax; add eax, 1"
    assert text(BOOLS, "?u3@", G6).endswith("sbb eax, eax; inc eax")


@needs_compiler
def test_true_and_false_show_the_return_type():
    assert lines(BOOLS, "?yes@") == ["mov al, 1"] and lines(BOOLS, "?no@") == ["xor al, al"]
    assert lines(BOOLS, "?one@") == ["mov eax, 1"]
    assert lines(BOOLS, "?m1@") == ["mov al, byte ptr [ecx + 0x10]"]
    assert lines(BOOLS, "?m2@") == ["movzx eax, byte ptr [ecx + 0x10]"]
    assert [x for x in lines(BOOLS, "?a1@") if "eax" in x or "al" in x][-2:] == ["mov eax, 1", "xor eax, eax"]   # && returned directly
    assert lines(BOOLS, "?a2@")[-2:] == ["mov al, 1", "xor al, al"]


@needs_compiler
def test_a_call_result_turned_into_0_or_1():
    assert lines(BOOLS, "?c1@")[1:] == ["neg eax", "sbb eax, eax", "neg eax"]               # return f() != 0;
    assert lines(BOOLS, "?c2@")[1:] == ["neg eax", "sbb eax, eax", "add eax, 1"]            # return f() == 0;
    assert lines(BOOLS, "?c2@", G6)[1:] == ["neg eax", "sbb eax, eax", "inc eax"]
    assert lines(BOOLS, "?c3@")[1:] == ["test eax, eax", "setne al"]                        # if (f()) return true; return false;
    assert lines(BOOLS, "?c4@")[1:3] == ["test eax, eax", "setne al"]                       # passed on as a bool
    assert lines(BOOLS, "?c5@")[1:] == ["neg al", "sbb eax, eax", "add eax, 1"]


# ---- multiply, divide, remainder ------------------------------------------------------------------------------

def arith(expr: str, t: str = "int") -> str:
    return f"{t} __fastcall f({t} x) {{ return {expr}; }}"


@needs_compiler
def test_g7_multiplies_by_a_small_constant_without_imul_and_g6_with():
    small = [3, 5, 6, 7, 10, 11, 12, 13, 14, 15, 24, 25, 28, 60, 100, 255, 1000, 3600]
    src = "\n".join(f"int __fastcall m{c}(int x) {{ return x * {c}; }}" for c in small + [6000, 10000])
    for c in small:
        assert not [x for x in lines(src, f"?m{c}@") if x.startswith("imul")], c
    assert lines(src, "?m6000@") == ["mov eax, ecx", "imul eax, eax, 0x1770"]              # too long a chain: imul again
    assert lines(src, "?m10000@") == ["mov eax, ecx", "imul eax, eax, 0x2710"]
    assert lines(src, "?m7@") == ["lea eax, [ecx*8]", "sub eax, ecx"]
    assert lines(src, "?m7@", G6) == ["mov eax, ecx", "imul eax, eax, 7"]
    assert lines(src, "?m10@") == ["lea eax, [ecx + ecx*4]", "add eax, eax"]
    assert lines(src, "?m10@", G6) == ["lea eax, [ecx + ecx*4]", "shl eax, 1"]            # shl by one is /G6, add is /G7
    assert lines(src, "?m100@") == ["lea eax, [ecx + ecx*2]", "lea eax, [ecx + eax*8]", "add eax, eax", "add eax, eax"]
    assert lines(src, "?m100@", G6) == ["mov eax, ecx", "imul eax, eax, 0x64"]
    assert lines(src, "?m12@", G6) == ["lea eax, [ecx + ecx*2]", "shl eax, 2"]


@needs_compiler
def test_division_by_a_power_of_two_shows_the_sign():
    assert lines(arith("x / 2"), "?f@") == ["mov eax, ecx", "cdq", "sub eax, edx", "sar eax, 1"]
    assert lines(arith("x / 8"), "?f@") == ["mov eax, ecx", "cdq", "and edx, 7", "add eax, edx", "sar eax, 3"]
    assert lines(arith("x / 8", "unsigned"), "?f@") == ["mov eax, ecx", "shr eax, 3"]
    assert lines(arith("x >> 3"), "?f@") == ["mov eax, ecx", "sar eax, 3"]
    assert lines(arith("x >> 3", "unsigned"), "?f@") == ["mov eax, ecx", "shr eax, 3"]
    assert lines(arith("x % 8"), "?f@") == ["mov eax, ecx", "and eax, 0x80000007", "jns", "dec eax", "or eax, 0xfffffff8", "inc eax"]
    assert lines(arith("x % 8", "unsigned"), "?f@") == ["mov eax, ecx", "and eax, 7"]


@needs_compiler
def test_division_by_another_constant_is_a_multiplication_and_remainder_a_real_divide():
    assert lines(arith("x / 10"), "?f@") == ["mov eax, 0x66666667", "imul ecx", "sar edx, 2", "mov eax, edx", "shr eax, 0x1f", "add eax, edx"]
    assert lines(arith("x / 10", "unsigned"), "?f@") == ["mov eax, 0xcccccccd", "mul ecx", "mov eax, edx", "shr eax, 3"]
    assert lines(arith("x / 3"), "?f@") == ["mov eax, 0x55555556", "imul ecx", "mov eax, edx", "shr eax, 0x1f", "add eax, edx"]
    assert lines(arith("x / 7"), "?f@")[:4] == ["mov eax, 0x92492493", "imul ecx", "add edx, ecx", "sar edx, 2"]
    assert lines(arith("x / 100"), "?f@")[:3] == ["mov eax, 0x51eb851f", "imul ecx", "sar edx, 5"]
    assert lines(arith("x % 10"), "?f@") == ["mov eax, ecx", "cdq", "mov ecx, 0xa", "idiv ecx", "mov eax, edx"]
    assert lines(arith("x % 10", "unsigned"), "?f@") == ["mov eax, ecx", "xor edx, edx", "mov ecx, 0xa", "div ecx", "mov eax, edx"]
    both = "int __fastcall f(int x) { int q = x / 10; int r = x % 10; return q * 4 + r; }"
    assert lines(both, "?f@") == ["mov eax, ecx", "cdq", "mov ecx, 0xa", "idiv ecx", "lea eax, [edx + eax*4]"]   # both wanted: one idiv
    var = "int __fastcall s(int x, int y) { return x / y; }\nunsigned __fastcall u(unsigned x, unsigned y) { return x / y; }"
    assert "cdq" in lines(var, "?s@") and "idiv esi" in lines(var, "?s@")
    assert "xor edx, edx" in lines(var, "?u@") and "div esi" in lines(var, "?u@")


# ---- comparisons ----------------------------------------------------------------------------------------------

CMP = ("struct S { int a; int b; unsigned ua; unsigned ub; short s; unsigned short us; char c; unsigned char uc; };\nvoid g();\n"
       "void __fastcall f(S* p, int x, int y) { if (%s) g(); }")


def cmp_(expr: str, flags: str = G7) -> str:
    return "; ".join(x for x in lines(CMP % expr, "?f@", flags) if not x.startswith(("jmp", "call"))).replace("dword ptr ", "")


@needs_compiler
def test_the_jump_is_the_opposite_of_the_operator_and_shows_the_sign():
    for op, signed, unsigned in (("<", "jge", "jae"), ("<=", "jg", "ja"), (">", "jle", "jbe"), (">=", "jl", "jb")):
        assert cmp_(f"p->a {op} p->b") == f"mov eax, [ecx]; cmp eax, [ecx + 4]; {signed}"
        assert cmp_(f"p->ua {op} p->ub") == f"mov eax, [ecx + 8]; cmp eax, [ecx + 0xc]; {unsigned}"
    assert cmp_("p->b > p->a") == "mov eax, [ecx + 4]; cmp eax, [ecx]; jle"           # the left side is the one loaded
    assert cmp_("5 < p->b") == cmp_("p->b > 5") == "cmp [ecx + 4], 5; jle"            # a constant always goes right


@needs_compiler
def test_the_constant_in_the_bytes_is_the_constant_in_the_source():
    assert cmp_("x >= 1") == "cmp edx, 1; jl" and cmp_("x > 0") == "test edx, edx; jle"
    assert cmp_("x < 1") == "cmp edx, 1; jge" and cmp_("x <= 0") == "test edx, edx; jg"
    assert cmp_("x > -1") == "cmp edx, -1; jle" and cmp_("x >= 0") == "test edx, edx; jl"
    assert cmp_("p->ua > 0") == "cmp [ecx + 8], 0; jbe" and cmp_("p->ua != 0") == "cmp [ecx + 8], 0; je"


@needs_compiler
def test_g6_loads_before_comparing_with_zero_and_g7_compares_in_memory():
    assert cmp_("p->b == 0") == "cmp [ecx + 4], 0; jne"
    assert cmp_("p->b == 0", G6) == "mov eax, [ecx + 4]; test eax, eax; jne"
    assert cmp_("p->b < 0", G6) == "mov eax, [ecx + 4]; test eax, eax; jge"
    assert cmp_("p->a == 0", G6) == "cmp [ecx], 0; jne"                               # a bare register address: both compare in memory
    assert cmp_("p->s == 0", G6) == "cmp word ptr [ecx + 0x10], 0; jne"                # and so does every 16-bit compare
    assert cmp_("p->b == 5", G6) == "cmp [ecx + 4], 5; jne"


@needs_compiler
def test_a_range_test_is_written_the_way_it_reads():
    assert cmp_("x >= 3 && x <= 7") == "cmp edx, 3; jl; cmp edx, 7; jg"
    assert cmp_("x < 3 || x > 7") == "cmp edx, 3; jl; cmp edx, 7; jle"
    assert cmp_("(unsigned)(x - 3) <= 4") == "add edx, -3; cmp edx, 4; ja"
    assert cmp_("(unsigned)(p->b - 3) <= 4") == "mov eax, [ecx + 4]; sub eax, 3; cmp eax, 4; ja"


@needs_compiler
def test_short_and_char_compares():
    assert cmp_("p->s < 5") == "cmp word ptr [ecx + 0x10], 5; jge"
    assert cmp_("p->us < 5") == "cmp word ptr [ecx + 0x12], 5; jae"
    assert cmp_("p->uc > 5") == "cmp byte ptr [ecx + 0x15], 5; jbe"
    assert cmp_("p->s < x") == "movsx eax, word ptr [ecx + 0x10]; cmp eax, edx; jge"
    assert cmp_("p->us < x") == "movzx eax, word ptr [ecx + 0x12]; cmp eax, edx; jge"      # against an int: a signed jump
    assert cmp_("p->us < p->ua") == "movzx eax, word ptr [ecx + 0x12]; cmp eax, [ecx + 8]; jae"
    assert cmp_("p->c == x") == "movsx eax, byte ptr [ecx + 0x14]; cmp eax, edx; jne"
    assert cmp_("(short)x == -1") == "cmp dx, -1; jne" and cmp_("(char)x == 0") == "test dl, dl; jne"
    minus_one = code(CMP % "p->s == -1", "?f@")
    ffff = code(CMP % "p->us == 0xFFFF", "?f@")
    assert minus_one[:5] == bytes.fromhex("668379 10 ff")              # cmp word ptr [ecx+10h], -1: one-byte constant
    assert ffff[:6] == bytes.fromhex("668179 12 ffff")                 # cmp word ptr [ecx+12h], 0FFFFh: two-byte constant


@needs_compiler
def test_a_sign_bit_test_says_mask_or_comparison():
    assert cmp_("p->uc & 0x80") == "test byte ptr [ecx + 0x15], 0x80; je"
    assert cmp_("p->uc & 0x80", G6) == "mov al, byte ptr [ecx + 0x15]; test al, al; jns"
    assert cmp_("p->c < 0") == "cmp byte ptr [ecx + 0x14], 0; jge"
    assert cmp_("p->c < 0", G6) == "mov al, byte ptr [ecx + 0x14]; test al, al; jge"


# ---- small statements -----------------------------------------------------------------------------------------

STMT = ("#include <stdlib.h>\nstruct S { int a; int b; short s; unsigned short us; unsigned char uc; bool f; };\nextern int G; void g(int*);\n"
        "template<class T> inline T Min(T a, T b) { return a < b ? a : b; }\ntemplate<class T> inline T Max(T a, T b) { return a > b ? a : b; }\n")


def stmt(body: str, flags: str = G7, ret: str = "void") -> str:
    return text(STMT + f"{ret} __fastcall f(S* p, int x, int y) {{ {body} }}", "?f@", flags)


@needs_compiler
def test_every_spelling_of_add_one_is_the_same_and_the_flag_picks_inc_or_add():
    for body in ("p->b++;", "++p->b;", "p->b += 1;", "p->b = p->b + 1;"):
        assert stmt(body) == "add [ecx + 4], 1" and stmt(body, G6) == "inc [ecx + 4]"
    assert stmt("p->s++;") == "add word ptr [ecx + 8], 1" and stmt("p->s++;", G6) == "inc word ptr [ecx + 8]"
    assert stmt("G++;") == "add [0], 1" and stmt("G++;", G6) == "inc [0]"
    assert stmt("return x + 1;", ret="int") == "lea eax, [edx + 1]"


@needs_compiler
def test_g7_takes_one_away_with_add_through_a_pointer_and_sub_from_a_global_or_local():
    for body in ("p->b--;", "--p->b;", "p->b -= 1;"):
        assert stmt(body) == "add [ecx + 4], -1" and stmt(body, G6) == "dec [ecx + 4]"
    assert stmt("G--;") == "sub [0], 1" and stmt("G--;", G6) == "dec [0]"
    assert stmt("p->us--;") == "add word ptr [ecx + 0xa], 0xffff"
    assert stmt("p->uc--;") == "add byte ptr [ecx + 0xc], 0xff"
    local = lines(STMT + "void __fastcall f(S* p, int x, int y) { int n = x; g(&n); n--; g(&n); }", "?f@")
    assert "sub dword ptr [esp + 4], 1" in local                                    # a local that lives on the stack


@needs_compiler
def test_negate_and_logical_not():
    assert stmt("p->b = -p->b;") == "mov eax, [ecx + 4]; neg eax; mov [ecx + 4], eax"
    assert stmt("p->b = !p->b;") == "xor eax, eax; cmp [ecx + 4], eax; sete al; mov [ecx + 4], eax"
    assert stmt("p->f = !p->f;") == "cmp byte ptr [ecx + 0xd], 0; sete al; mov byte ptr [ecx + 0xd], al"
    assert stmt("p->f = !p->f;", G6) == "mov al, byte ptr [ecx + 0xd]; test al, al; sete al; mov byte ptr [ecx + 0xd], al"
    assert stmt("p->f ^= 1;") == "xor byte ptr [ecx + 0xd], 1"


@needs_compiler
def test_the_library_abs_has_no_branch_and_a_hand_written_one_has():
    assert stmt("return abs(x);", ret="int") == "mov eax, edx; cdq; xor eax, edx; sub eax, edx"
    assert stmt("return x < 0 ? -x : x;", ret="int") == "mov eax, edx; test eax, eax; jge; neg eax"
    assert stmt("if (x < 0) x = -x; return x;", ret="int") == "mov eax, edx; test eax, eax; jge; neg eax"


@needs_compiler
def test_minimum_and_maximum_are_a_compare_and_a_jump_never_cmov():
    for body in ("return x < y ? x : y;", "return Min(x, y);", "return __min(x, y);", "if (x < y) return x; return y;"):
        assert stmt(body, ret="int") == "mov eax, [esp + 4]; cmp edx, eax; jge; mov eax, edx", body
    assert stmt("return Max(x, y);", ret="int") == "mov eax, [esp + 4]; cmp edx, eax; jle; mov eax, edx"
    assert stmt("if (p->a > 10) p->a = 10;") == "cmp [ecx], 0xa; jle; mov [ecx], 0xa"                    # stores on one path only
    assert stmt("p->a = Min(p->a, 10);") == "mov eax, [ecx]; cmp eax, 0xa; jl; mov eax, 0xa; mov [ecx], eax"   # always stores
    assert stmt("return x < 0 ? 0 : x;", ret="int") == "xor eax, eax; test edx, edx; setl al; sub eax, 1; and eax, edx"
    assert stmt("return x < 0 ? 0 : x;", G6, ret="int") == "xor eax, eax; test edx, edx; setl al; dec eax; and eax, edx"
    every = unit(STMT + "int __fastcall f(S* p, int x, int y) { return Min(x, y) + Max(p->a, p->b); }")
    assert not [x for v in every.values() for x in v[0] if x.startswith("cmov")]


@needs_compiler
def test_a_choice_between_two_constants_has_no_branch():
    def pick(body, flags=G7):
        return stmt(body, flags, ret="int")
    assert pick("return x ? 5 : 7;") == "xor eax, eax; test edx, edx; sete al; lea eax, [eax + eax + 5]"      # 1, 2, 4 or 8 apart
    assert pick("if (x) return 5; return 7;") == pick("return x ? 5 : 7;")
    assert pick("return x ? 4 : 8;") == "xor eax, eax; test edx, edx; sete al; lea eax, [eax*4 + 4]"
    assert pick("return x ? 5 : 0;") == "mov eax, edx; neg eax; sbb eax, eax; and eax, 5"                      # one side zero
    assert pick("return x ? -1 : 0;") == "mov eax, edx; neg eax; sbb eax, eax"
    assert pick("return x ? 12 : 30;") == "mov eax, edx; neg eax; sbb eax, eax; and al, 0xee; add eax, 0x1e"   # anything else
    assert pick("return x ? 12 : 30;", G6) == "mov eax, edx; neg eax; sbb eax, eax; and eax, 0xffffffee; add eax, 0x1e"
    assert pick("return x ? y : 0;") == "mov eax, edx; neg eax; sbb eax, eax; and eax, [esp + 4]"
    assert pick("return x < y ? 5 : 7;") == "xor eax, eax; cmp edx, [esp + 4]; setge al; lea eax, [eax + eax + 5]"
    assert pick("return (unsigned)x < (unsigned)y ? 5 : 7;") == "cmp edx, [esp + 4]; sbb eax, eax; and al, 0xfe; add eax, 7"


@needs_compiler
def test_a_choice_that_does_branch():
    assert stmt("int r = 7; if (x) r = 5; return r;", ret="int") == "test edx, edx; mov eax, 7; je; mov eax, 5"
    assert stmt("return x ? y : 5;", ret="int") == "test edx, edx; mov eax, [esp + 4]; jne; mov eax, 5"
    names = 'extern char A[]; extern char B[];\nstruct S { int a; bool f; };\nconst char* __fastcall f(S* p) { return p->f ? A : B; }'
    assert lines(names, "?f@") == ["cmp byte ptr [ecx + 4], 0", "mov eax, 0", "jne", "mov eax, 0"]            # two addresses


# ---- 64-bit integers ------------------------------------------------------------------------------------------

I64 = ("typedef __int64 i64; typedef unsigned __int64 u64;\nstruct S { i64 a; i64 b; u64 ua; u64 ub; int i; float f; };\nvoid g();\n")


def helper(ret: str, expr: str) -> list:
    return [x for x in refers(I64 + f"{ret} __fastcall f(S* p, int x, int y) {{ return {expr}; }}", "?f@") if x.startswith("__")]


@needs_compiler
def test_which_helper_a_64_bit_operation_calls():
    assert helper("i64", "p->a * p->b") == ["__allmul"] and helper("i64", "p->a * 10") == ["__allmul"]
    assert helper("i64", "p->a / p->b") == ["__alldiv"] and helper("u64", "p->ua / p->ub") == ["__aulldiv"]
    assert helper("i64", "p->a / 2") == ["__alldiv"]                                     # even by two, when signed
    assert helper("i64", "p->a % 10") == ["__allrem"] and helper("u64", "p->ua % 1000") == ["__aullrem"]
    assert helper("i64", "p->a << x") == ["__allshl"] and helper("i64", "p->a << 32") == ["__allshl"]
    assert helper("i64", "p->a >> 1") == ["__allshr"] and helper("i64", "p->a >> x") == ["__allshr"]   # signed: always the helper
    assert helper("u64", "p->ua >> x") == ["__aullshr"] and helper("u64", "p->ua >> 32") == ["__aullshr"]
    assert helper("i64", "(i64)p->f") == ["__ftol2"]
    assert helper("i64", "p->a << 4") == [] and helper("u64", "p->ua >> 4") == [] and helper("u64", "p->ua / 2") == []
    assert helper("i64", "(i64)x * y") == [] and helper("i64", "p->a + p->b") == []


def i64(ret: str, expr: str, flags: str = G7) -> str:
    return text(I64 + f"{ret} __fastcall f(S* p, int x, int y) {{ return {expr}; }}", "?f@", flags)


@needs_compiler
def test_64_bit_arithmetic_done_in_line():
    assert i64("i64", "p->a + p->b") == "mov eax, [ecx + 8]; add eax, [ecx]; mov edx, [ecx + 0xc]; adc edx, [ecx + 4]"
    assert i64("i64", "p->a - 1") == "mov eax, [ecx]; mov edx, [ecx + 4]; sub eax, 1; sbb edx, 0"
    assert i64("i64", "-p->a") == "mov eax, [ecx]; mov edx, [ecx + 4]; neg eax; adc edx, 0; neg edx"
    assert i64("i64", "p->a << 4") == "mov eax, [ecx]; mov edx, [ecx + 4]; shld edx, eax, 4; shl eax, 4"
    assert i64("u64", "p->ua >> 4") == "mov eax, [ecx + 0x10]; mov edx, [ecx + 0x14]; shrd eax, edx, 4; shr edx, 4"
    assert i64("i64", "(i64)x * y") == "mov eax, edx; imul [esp + 4]"                     # two 32-bit values: one imul
    assert i64("u64", "(u64)(unsigned)x * (unsigned)y") == "mov eax, edx; mul [esp + 4]"
    assert i64("i64", "x") == "mov eax, edx; cdq" and i64("u64", "(unsigned)x") == "mov eax, edx; xor edx, edx"
    assert i64("float", "(float)p->a") == "fild qword ptr [ecx]"
    assert i64("i64", "p->a << 32").startswith("mov eax, [ecx]; mov edx, [ecx + 4]; mov cl, 0x20; ")


def i64if(expr: str, flags: str = G7) -> str:
    out = lines(I64 + f"void __fastcall f(S* p, int x, int y) {{ if ({expr}) g(); }}", "?f@", flags)
    return "; ".join(x for x in out if not x.startswith(("jmp", "call"))).replace("dword ptr ", "")


@needs_compiler
def test_a_64_bit_comparison():
    assert i64if("p->a == p->b") == "mov eax, [ecx]; cmp eax, [ecx + 8]; jne; mov edx, [ecx + 4]; cmp edx, [ecx + 0xc]; jne"
    assert i64if("p->a == 0") == "mov eax, [ecx]; or eax, [ecx + 4]; jne"
    assert i64if("p->a == -1") == "mov eax, [ecx]; and eax, [ecx + 4]; cmp eax, -1; jne"
    assert i64if("p->a < p->b") == "mov eax, [ecx + 4]; cmp eax, [ecx + 0xc]; jg; jl; mov edx, [ecx]; cmp edx, [ecx + 8]; jae"
    assert i64if("p->ua < p->ub") == "mov eax, [ecx + 0x14]; cmp eax, [ecx + 0x1c]; ja; jb; mov edx, [ecx + 0x10]; cmp edx, [ecx + 0x18]; jae"
    assert i64if("p->a < 0") == "cmp [ecx + 4], 0; jg; jl; cmp [ecx], 0; jae"
