"""
The game's usual forms in the first starter (portal/tools/starter_synth.py, December 2026, round 3):

* a `bool result` local for a bool function that returns `mov al, bl` beside constant exits;
* `memset` / `memcpy` for `rep stosd` / `rep movsd` with a constant count (and their `stosw` / `stosb` tail);
* the `/G7` control-word dance round `fistp` read as one conversion into a named local;
* zero_constants no longer leaves `unsigned char 0;` behind; file_local_data leaves objects extern.

Measured on 150 matched PC functions below 0x00650000 and 60 open ones with near-miss files (first starter
only): 7,372 -> 7,628 bytes in place and 44 -> 48 exact on the matched ones, none worse.
"""
import os

import pytest

from conftest import ROOT, needs_compiler, needs_pc

import decompme as D
import disasm_synth as DS
import msvc_verify as MV
import starter_synth as SS
from sf_binaries import BinaryImage


def starter(symbol: str, hexcode: str) -> str:
    code = bytes.fromhex(hexcode)
    return DS.synthesize_cpp(symbol, "0x00011000", code, DS.disassemble(code))


def body(cpp: str) -> str:
    return cpp[cpp.rfind("};"):]


# push ebx; xor bl,bl; cmp [ecx+8],0; je; mov bl,1; cmp [ecx+0Ch],0; jne F; mov al,bl; pop ebx; ret;
# F: xor al,al; pop ebx; ret
BOOL_RESULT = "53 32 DB 83 79 08 00 74 02 B3 01 83 79 0C 00 75 04 8A C3 5B C3 32 C0 5B C3"


def test_a_bool_kept_in_bl_is_a_bool_result_local():
    cpp = starter("Flag::vfunc_01", BOOL_RESULT)
    out = body(cpp)
    assert "bool Flag::vfunc_01()" in out and "    bool result;\n" in out, out
    assert "result = false;" in out and "result = true;" in out and "return result;" in out, out
    assert "r_ebx" not in out and "unsigned char" not in out, out


def test_a_register_that_holds_more_than_a_flag_stays_as_it_was():
    # the same, but bl is given a byte of a member (mov bl,[ecx+10h]) instead of 1: not a bool result
    cpp = starter("Flag::vfunc_01", BOOL_RESULT.replace("B3 01", "8A 59 10").replace("74 02", "74 03")
                  .replace("75 04", "75 04"))
    assert "bool result" not in cpp


def test_rep_stosd_with_a_constant_count_is_a_memset_with_its_tail():
    # push edi; lea edi,[ecx+21h]; xor eax,eax; mov ecx,40h; rep stosd; stosw; stosb; pop edi; ret
    cpp = starter("Fill::vfunc_02", "57 8D 79 21 33 C0 B9 40 00 00 00 F3 AB 66 AB AA 5F C3")
    assert "#include <string.h>" in cpp
    assert "memset(((char*)this + 0x21), 0, 259);" in cpp, cpp
    assert "TODO" not in cpp


def test_a_fill_with_minus_one_and_one_that_is_no_byte():
    # or eax,-1 (a byte spread over the dword): memset(.., -1, ..); mov eax,12345678h: no memset gives it
    cpp = starter("Fill::vfunc_02", "57 8D 79 08 83 C8 FF B9 10 00 00 00 F3 AB 5F C3")
    assert "memset(&m_Field08, -1, 64);" in cpp or "memset(((char*)this + 0x8), -1, 64);" in cpp, cpp
    cpp = starter("Fill::vfunc_02", "57 8D 79 08 B8 78 56 34 12 B9 10 00 00 00 F3 AB 5F C3")
    assert "memset" not in cpp and "TODO: rep stosd" in cpp


def test_rep_movsd_with_a_constant_count_is_a_memcpy():
    # push esi; push edi; mov esi,[esp+0Ch]; lea edi,[ecx+4]; mov ecx,10h; rep movsd; pop edi; pop esi; ret 4
    cpp = starter("Copy::vfunc_03", "56 57 8B 74 24 0C 8D 79 04 B9 10 00 00 00 F3 A5 5F 5E C2 04 00")
    assert "memcpy(&m_Field04, (void*)a1, 64);" in cpp, cpp
    # a count only known at run time stays as it was
    cpp = starter("Copy::vfunc_03", "56 57 8B 74 24 0C 8D 79 04 8B 4C 24 10 F3 A5 5F 5E C2 08 00")
    assert "memcpy" not in cpp


FTOL = ("83 EC 08 D9 44 24 0C D9 7C 24 02 0F B7 44 24 02 80 CC 0C 89 44 24 04 D9 6C 24 04 DB 5C 24 04"
        " 8B 44 24 04 D9 6C 24 02 89 41 08 83 C4 08 C2 04 00")


def test_the_g7_control_word_dance_is_one_conversion_into_a_local():
    code = bytes.fromhex(FTOL)
    insns = SS.parse_disasm(DS.disassemble(code))
    assert SS.mark_ftol(insns) == 1
    assert [x.mn for x in insns if getattr(x, "skip", False)] == ["fnstcw", "movzx", "or", "mov", "fldcw", "fldcw"]
    cpp = starter("Ftol::vfunc_04", FTOL)
    out = body(cpp)
    assert "TODO" not in cpp and "local_4 = (int)a1;" in out and "m_Field08 = local_4;" in out, out
    assert "unsigned short" not in cpp                  # the control word is not an argument


def test_zero_constants_removes_a_byte_register_declaration_too():
    cpp = ("int f()\n{\n    int r_eax;\n    unsigned char r_ebx;\n\n    r_ebx = 0;\n    m_a = r_ebx;\n"
           "    m_b = r_ebx;\n    return r_eax;\n}\n")
    out = SS.zero_constants(cpp)
    assert "unsigned char" not in out and "m_a = 0;" in out and " 0;\n\n" not in out, out


def test_file_local_data_leaves_objects_extern():
    code = ('extern "C" Object DAT_0082EA88;\nextern "C" int DAT_0082EA8C;\nextern "C" Object* DAT_0082EA90;\n'
            'int g() { return DAT_0082EA8C + DAT_0082EA88.f() + DAT_0082EA90->f(); }\n')
    local = DS.file_local_data(code)
    assert 'extern "C" Object DAT_0082EA88;' in local           # static, it would be constructed here
    assert "static int DAT_0082EA8C;" in local and "static Object* DAT_0082EA90;" in local


def pc_image():
    held = os.environ.pop("SCARFACE_PC_OFFICIAL_ONLY", None)     # these tests read the game's own code
    try:
        img = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    finally:
        if held is not None:
            os.environ["SCARFACE_PC_OFFICIAL_ONLY"] = held
    if img.reference is None:
        pytest.skip("the game's code is encrypted in the official file; this test needs the optional reference copy")
    return img


@needs_compiler
@needs_pc
@pytest.mark.parametrize("va,size,what", [
    (0x004DC8A0, 139, "bool result"),        # was 96/139 with an int result and `unsigned char r_ebx`
    (0x0041EFB0, 43, "memset"),              # was 2/43 with `// TODO: rep stosd`
    (0x004DB580, 75, "memcpy"),              # was 19/75
    (0x004FE4B0, 129, "(int)"),              # was 33/129 with the control-word dance as TODOs
])
def test_the_first_starter_now_matches(va, size, what):
    img = pc_image()
    code = img.read(va, size)
    cpp = DS.synthesize_cpp(f"sub_{va:08X}", f"PC 0x{va:08X}", code, DS.disassemble(code),
                            relocs=D.find_relocations(code, va, img))
    assert what in cpp
    flags = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
    res = MV.verify_submission(cpp, code, flags, f"sub_{va:08X}", fn_va=va, image=img)
    assert res.get("ok") and res.get("is_exact"), (res.get("matched_bytes"), cpp)
