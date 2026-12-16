"""Issue #435 section 3.3: the starter uses the class_map_pc.json class for a constructor,
destructor or vtable-store function whose queue symbol carries no real class, so the checker
can tie its vtable store against the game's RTTI name."""
import pytest

from conftest import needs_compiler, needs_pc
import disasm_synth as DS
import starter_synth as S

TABLE = {
    0x00488200: ("CScript::RegisteredFunction", "vtable store"),
    0x00401B40: ("MountedWeaponStateProp", "callers"),
    0x0040F340: ("UpperBodyAnimStateCondition", "constructor"),
    0x00410410: ("fight::ParamEnumConstList<WeaponGroupCondition>", "vtable store"),
}


def test_bare_sub_symbol_gets_the_mapped_class():
    assert S._apply_class_map("sub_00488200", "pc", 0x00488200, TABLE) == \
        "CScript::RegisteredFunction::sub_00488200"


def test_class_addr_symbol_gets_the_mapped_class():
    assert S._apply_class_map("Class_00488200::vfunc_00", "pc", 0x00488200, TABLE) == \
        "CScript::RegisteredFunction::vfunc_00"


def test_constructor_row_is_trusted():
    assert S._apply_class_map("sub_0040F340", "pc", 0x0040F340, TABLE) == \
        "UpperBodyAnimStateCondition::sub_0040F340"


def test_callers_row_is_not_trusted():
    # "every caller is a method of the class" may only mean a helper: leave it alone.
    assert S._apply_class_map("sub_00401B40", "pc", 0x00401B40, TABLE) == "sub_00401B40"


def test_symbol_that_already_names_a_class_is_unchanged():
    sym = "CScript::RegisteredFunction::vfunc_00"
    assert S._apply_class_map(sym, "pc", 0x00488200, TABLE) == sym


def test_non_pc_and_unmapped_addresses_are_unchanged():
    assert S._apply_class_map("sub_00488200", "xb", 0x00488200, TABLE) == "sub_00488200"
    assert S._apply_class_map("sub_00488200", "pc", 0x00488201, TABLE) == "sub_00488200"


def test_template_class_applies_when_renderable():
    got = S._apply_class_map("sub_00410410", "pc", 0x00410410, TABLE)
    assert got.startswith("fight::ParamEnumConstList<WeaponGroupCondition>::")


@needs_pc
@needs_compiler
def test_starter_for_a_vtable_store_function_uses_the_real_class(monkeypatch):
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    import agent
    import decompme

    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)
    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("needs the optional PC reference copy (the function is in the encrypted region)")
    va = 0x00488200
    task = agent.find("pc", va)
    code = img.read(va, int(task["size"]))
    variants = DS.synthesize_all(task.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}",
                                 code, DS.disassemble(code),
                                 relocs=decompme.find_relocations(code, va, img))
    assert variants, "no starter variants"
    first = variants[0]
    assert "RegisteredFunction" in first
    assert "class Class_00488200" not in first
    assert "--match" in first
    # and it still compiles (the starter's standing promise)
    [(ok, result, _t, _text)] = agent.check_many(
        [(f"{va:08X}", f"// bin: pc\n// va: 0x{va:08X}\n\n{first.rstrip()}\n")])
    assert result.get("ok"), result.get("compiler_error") or result.get("error")


@needs_pc
@needs_compiler
def test_mapped_ctor_is_pickable_when_the_object_holds_other_ctors(monkeypatch):
    # 0x0050CDA0's starter declares member classes whose constructors also land in the object file;
    # without the --match line the checker cannot tell its own (mapped) constructor from theirs.
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    import agent
    import decompme

    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)
    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("needs the optional PC reference copy")
    va = 0x0050CDA0
    task = agent.find("pc", va)
    code = img.read(va, int(task["size"]))
    variants = DS.synthesize_all(task.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}",
                                 code, DS.disassemble(code),
                                 relocs=decompme.find_relocations(code, va, img))
    assert variants and "--match" in variants[0]
    [(ok, result, _t, _text)] = agent.check_many(
        [(f"{va:08X}", f"// bin: pc\n// va: 0x{va:08X}\n\n{variants[0].rstrip()}\n")])
    assert result.get("ok"), result.get("compiler_error") or result.get("error")


@needs_pc
@needs_compiler
def test_mapped_method_is_pickable_beside_its_getter(monkeypatch):
    # 0x004A3600's getter reading emits an out-of-line Get184 beside the target method: the
    # --match fragment must name the method, not just the class, or the pick is ambiguous.
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    import agent
    import decompme

    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)
    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("needs the optional PC reference copy")
    va = 0x004A3600
    task = agent.find("pc", va)
    code = img.read(va, int(task["size"]))
    variants = DS.synthesize_all(task.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}",
                                 code, DS.disassemble(code),
                                 relocs=decompme.find_relocations(code, va, img))
    assert variants and "--match" in variants[0]
    for i, cpp in enumerate(variants):
        [(ok, result, _t, _text)] = agent.check_many(
            [(f"{va:08X}.r{i}", f"// bin: pc\n// va: 0x{va:08X}\n\n{cpp.rstrip()}\n")])
        assert result.get("ok"), (i, result.get("compiler_error") or result.get("error"))
