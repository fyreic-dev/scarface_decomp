"""Regression cases for the compile failures in the 15 December starter census (#435)."""
from types import SimpleNamespace

import pytest

from conftest import needs_compiler, needs_pc
import disasm_synth as DS
import msvc_verify as MV
import starter_synth as S


def test_object_scope_excludes_a_join_but_keeps_internal_jumps():
    obj = {"built": True}
    lf = SimpleNamespace(eh_local={"local_10": obj}, local_direct=set())
    ctor = S.SCtor(obj, "local_10", [])
    end = S.SScopeEnd(obj, "local_10")
    stmts = [S.SIf(S.Num(1), "join"), ctor, S.SIf(S.Num(1), "inside"),
             S.SLabel("inside"), end, S.SLabel("join")]
    S.scope_locals(lf, stmts)
    jump, block, join = stmts
    assert block.kind == "scope" and block.body[0] is ctor and block.body[-1] is end
    assert jump.label == join.name and not lf.plain_locals


def test_scope_cannot_be_entered_from_a_later_case():
    obj = {"built": True}
    lf = SimpleNamespace(eh_local={"local_10": obj}, local_direct=set())
    ctor = S.SCtor(obj, "local_10", [])
    stmts = [S.SCase([0]), ctor, S.SLabel("back"), S.SCase([1]), S.SGoto("back")]
    S.scope_locals(lf, stmts)
    assert stmts[1].body == [ctor]
    assert stmts[2].name == "back"


def test_scalar_reused_as_object_keeps_explicit_calls():
    obj = {"built": True}
    lf = SimpleNamespace(eh_local={"local_10": obj}, local_direct={"local_10"})
    stmts = [S.SAssign(S.Local("local_10"), S.Num(1)), S.SCtor(obj, "local_10", [])]
    S.scope_locals(lf, stmts)
    assert lf.plain_locals == {"local_10"}


def test_first_word_and_object_address_are_distinct():
    lf = SimpleNamespace(eh_local={"local_10": {"built": True}}, local_direct={"local_10"})
    local = S.Local("local_10")
    assert local.r(lf) == "local_10.m_Field00"
    assert S.AddrOf(local).r(lf) == "&local_10"


def test_truth_test_in_arithmetic_has_a_boolean_value():
    for typ in ("float", "ptr:Object"):
        expr = S.Cmp("!=", S.Var("x", typ), S.Num(0))
        assert expr.r(None) == "x"
        assert "x != 0" in S.Bin("&", expr, S.Num(1)).r(None)


def test_getter_reading_names_the_virtual_target():
    cpp = ("class C\n{\npublic:\n    int vfunc_01();\n    int m_Field04;\n};\n\n"
           "int C::vfunc_01()\n{\n    return f(m_Field04);\n}\n")
    assert MV.verify_line_options(S.getter_reading(cpp))["match"] == "?vfunc_01@C@"
    template = cpp.replace("int C::", "template <> int ns::C<Item>::")
    assert MV.verify_line_options(S.getter_reading(template))["match"] == "?vfunc_01@?$C@"


# Fixed even after these functions leave the open list. No retail bytes in the fixture.
FAILED = (
    0x004035E0, 0x0040D400, 0x0040D8E0, 0x004158B0, 0x004230F0, 0x004252E0, 0x004401C0,
    0x004405C0, 0x0044BF20, 0x0044C8B0, 0x00450190, 0x004504A0, 0x004603D0, 0x00465590,
    0x004661B0, 0x00468490, 0x0047A180, 0x00480250, 0x00480540, 0x004811F0, 0x0049B310,
    0x0049B6A0, 0x0049BF00, 0x004A3600, 0x004A64D0, 0x004AFB50, 0x004BA700, 0x004BB0F0,
    0x004BD820, 0x004DA5F0, 0x004E1290, 0x004E1DC0, 0x004E3770, 0x004E9A70, 0x004EB610,
    0x004F6DD0, 0x0050CDA0, 0x0050E230, 0x00517550, 0x0052D9A0, 0x005305F0, 0x00533B50,
    0x00536FB0, 0x0054EC80, 0x00550E10, 0x00553450, 0x00556A30, 0x0055F9B0, 0x00560350,
    0x00576480, 0x005772D0, 0x00580C70, 0x00581F40, 0x00583FC0, 0x00588370, 0x0058D0A0,
    0x00592B80, 0x00592D50, 0x0059CFD0, 0x005BE6D0, 0x005EE6F0, 0x005F7740, 0x005F98D0,
    0x005FE0F0, 0x00611190, 0x006162A0, 0x00639120, 0x0063B740, 0x0064A260, 0x0064BC30,
)


@needs_pc
@needs_compiler
def test_every_reading_of_the_70_failed_starters_compiles(monkeypatch):
    import agent
    import decompme

    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)
    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("the fixed sample needs the optional PC reference copy")
    items = []
    for va in FAILED:
        task = agent.find("pc", va)
        code = img.read(va, int(task["size"]))
        variants = DS.synthesize_all(task.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}",
                                     code, DS.disassemble(code), relocs=decompme.find_relocations(code, va, img))
        assert variants and "The starter generator could not follow" not in variants[0], hex(va)
        for i, cpp in enumerate(variants):
            items.append((f"{va:08X}.r{i}", f"// bin: pc\n// va: 0x{va:08X}\n\n{cpp.rstrip()}\n"))
    failures = []
    for start in range(0, len(items), 64):
        batch = items[start:start + 64]
        results = agent.check_many(batch)
        assert len(results) == len(batch)
        for (name, _), (_, result, _, _) in zip(batch, results):
            if not result.get("ok"):
                failures.append((name, result.get("compiler_error") or result.get("error")))
    assert not failures, failures
