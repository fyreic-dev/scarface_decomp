"""Return-type inference for issue #435. No retail code in the fixtures."""
from types import SimpleNamespace

import pytest

from conftest import needs_compiler, needs_pc
import disasm_synth as DS
import starter_synth as S


def make_call():
    callee = S.Callee("f", "func")
    callee.note_args(["int", "int"])
    call = S.SDef("result", S.Call(callee, None, [S.Arg(2), S.Arg(1)]))
    lf = SimpleNamespace(arg_types={2: "float"}, structs={},
                         stmts=[call, S.SRet(None, None), S.SLabel("other"), S.SRet(None, S.Arg(2))])
    return lf, callee


def test_forward_float_preserves_integer_arguments_and_inlines_once():
    lf, callee = make_call()
    S.forward_float_returns(lf)
    S.inline_temps(lf.stmts)
    call, ret = lf.stmts[:2]
    assert callee.ret == "float" and callee.params() == "float, int"
    assert ret.val is None and ret.fval.d is call
    assert call.inline and call.uses == 1
    assert call.value.r(lf) == "f(a2, a1)"


@pytest.mark.parametrize("case", ["no_float", "explicit", "known", "repeated", "intervening"])
def test_no_forwarding_without_a_unique_untyped_exit(case):
    lf, callee = make_call()
    ret = lf.stmts[1]
    if case == "no_float":
        lf.stmts.pop()
    elif case == "explicit":
        ret.val = S.Num(1)
    elif case == "known":
        lf.use_shapes = True
    elif case == "repeated":
        lf.stmts.append(S.SDef("again", S.Call(callee, None, [S.Num(1), S.Num(2)])))
    else:
        lf.stmts.insert(1, S.SLabel("join"))
    S.forward_float_returns(lf)
    assert ret.fval is None and callee.params() == "int, int"


OUTPUT = """int __cdecl scale(int a1, int a2, float a3)
{
    *(float*)a1 = a3 * *(float*)a2;
    *(float*)(a1 + 4) = a3 * *(float*)(a2 + 4);
    *(float*)(a1 + 8) = a3 * *(float*)(a2 + 8);
    return a1;
}
"""
STORES = ["| fstp dword ptr [eax]", "| fstp dword ptr [eax+0x4]", "| fstp dword ptr [eax+0x8]", "| ret"]


def test_vector_return_requires_three_corresponding_components_and_correct_cleanup():
    cpp = S.vector_return_reading(OUTPUT, STORES)
    assert "Vector3 __cdecl scale(const Vector3& v, float a3)" in cpp
    assert "return Vector3(a3 * v.x, a3 * v.y, a3 * v.z);" in cpp
    assert S.vector_return_reading(OUTPUT, STORES[:-1] + ["| ret 8"]) is None
    assert S.vector_return_reading(OUTPUT, STORES[1:]) is None
    assert S.vector_return_reading(OUTPUT.replace("a2 + 8", "a2 + 4"), STORES) is None
    assert S.vector_return_reading(OUTPUT.replace("return a1", "return a2"), STORES) is None


@needs_pc
@needs_compiler
@pytest.mark.parametrize("va", [0x4012A0, 0x4018E0, 0x4015A0, 0x402A70, 0x4496F0, 0x415240])
def test_signature_examples_match(va, monkeypatch):
    import agent
    import decompme

    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)
    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("the fixture uses the optional PC reference copy")
    task = agent.find("pc", va)
    code = img.read(va, int(task["size"]))
    variants = DS.synthesize_all(task.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}",
                                 code, DS.disassemble(code), relocs=decompme.find_relocations(code, va, img))
    items = [(f"pc_{va:08X}.r{i}", f"// bin: pc\n// va: 0x{va:08X}\n\n{cpp.rstrip()}\n")
             for i, cpp in enumerate(variants)]
    results = agent.check_many(items)
    assert any(ok for ok, _, _, _ in results), hex(va)
