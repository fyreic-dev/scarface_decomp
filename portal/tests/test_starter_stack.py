"""Issue #435 section 3.2. The original local layout remains the first candidate."""
from types import SimpleNamespace

import pytest

from conftest import FLAGS, needs_compiler
import decompme as D
import disasm_synth as DS
import msvc_verify as MV
import starter_synth as S
from test_starter_synth import FN, OTHER, call, image_with, starter


CASES = [
    # Only the first and last slots of each group are touched. Keep the holes in between.
    pytest.param(bytes.fromhex("83 EC 0C 8B 44 24 10 89 44 24 08 8D 4C 24 00 51") + call(0x10, OTHER)
                 + bytes.fromhex("83 C4 04 8B 44 24 08 83 C4 0C C3"),
                 "int local_4;", "int local_C[3];", "local_C[2] = a1;", id="middle-slot"),
    pytest.param(bytes.fromhex("83 EC 18 8B 44 24 1C 89 44 24 04 8D 4C 24 04 51") + call(0x10, OTHER)
                 + bytes.fromhex("83 C4 04 89 44 24 14 8B 44 24 14 83 C4 18 C3"),
                 "int local_14, local_4;", "int local_14[5];", "local_14[4] = sub_", id="three-slots"),
    # Saved registers precede the 20-byte allocation and should not count as part of the buffer.
    pytest.param(bytes.fromhex("53 56 83 EC 14 8D 4C 24 00 51") + call(0xA, OTHER)
                 + bytes.fromhex("83 C4 04 83 C4 14 5E 5B C3"),
                 "char local_1C[28];", "char local_1C[20];", "&local_1C", id="frame-top"),
    # mov [esp+0x14], esp and mov ebx, esp after a mid-function sub esp, 0x10.
    pytest.param(bytes.fromhex("83 EC 08 8B 44 24 0C 50") + call(0x08, OTHER)
                 + bytes.fromhex("83 C4 04 53 83 EC 10 89 64 24 14 8B DC 6A 09 53") + call(0x1D, OTHER)
                 + bytes.fromhex("83 C4 08 83 C4 10 5B 83 C4 08 C3"),
                 "local_8 = 0;", "local_8 = (int)(&local_1C);", "sub_00011100((int)(&local_1C)", id="temp-esp"),
]


def _readings(img, code):
    return DS.synthesize_all("sub_00011000", f"0x{FN:08X}", code, DS.disassemble(code),
                             relocs=D.find_relocations(code, FN, img))


@pytest.mark.parametrize("code,original,declaration,use", CASES)
def test_stack_layout_is_an_extra_reading(tmp_path, code, original, declaration, use):
    img = image_with(tmp_path, code)
    variants = _readings(img, code)
    assert variants[0] == starter(img, code, "sub_00011000")
    assert original in variants[0] and declaration not in variants[0]
    assert any(declaration in cpp and use in cpp and original not in cpp for cpp in variants[1:])


@needs_compiler
@pytest.mark.parametrize("code,original,declaration,use", CASES)
def test_stack_layout_reading_compiles(tmp_path, code, original, declaration, use):
    img = image_with(tmp_path, code)
    cpp = next(v for v in _readings(img, code) if declaration in v and use in v)
    result = MV.verify_submission(cpp, code, FLAGS, "", fn_va=FN, image=img)
    assert result.get("ok"), result.get("compiler_error") or result.get("error")


def test_frame_and_indexed_slot_boundaries():
    lf = SimpleNamespace(locals={"local_1C": "int"}, local_addr={"local_1C"}, local_direct=set(),
                         eh_local={}, frame_layout=True, frame_top=8, indexed_slots=set())
    assert S.local_arrays(lf) == {"local_1C": 20}
    lf.indexed_slots = {-16}
    assert S.local_arrays(lf) == {"local_1C": 12}
    lf.locals["local_C"] = "int"
    assert S.local_groups(lf) == {}             # do not join across the indexed slot
    lf.indexed_slots.clear()
    assert S.local_groups(lf)["local_C"] == ("local_1C[4]", 5)


def test_temp_address_is_unknown_while_an_argument_is_on_top():
    lf = S.Lifter("sub_00011000", FN, b"", [])
    lf.reg = {}
    lf.temp_esp = lf.stack_ok = True
    lf.temp_bases = [28]
    lf.depth = 32
    assert isinstance(lf.get_reg(S.Reg("esp")), S.Unknown)
    lf.depth = 28
    assert isinstance(lf.get_reg(S.Reg("esp")), S.AddrOf)
    lf.stack_ok = False
    assert isinstance(lf.get_reg(S.Reg("esp")), S.Unknown)
