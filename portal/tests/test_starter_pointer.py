"""Issue #435 section 3.1 (pointer kind): a variant reading declares EH pointer members
that no construction call reaches (inline constructors), so the rebuild gains the frame
state for them (0x004BB420: 7 -> 34 bytes in place, frame present where it was frameless).
The default reading is unchanged."""
import pytest

from conftest import needs_compiler, needs_pc
import disasm_synth as DS


def _variants(va, monkeypatch):
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    import agent
    import decompme

    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)
    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("needs the optional PC reference copy")
    task = agent.find("pc", va)
    code = img.read(va, int(task["size"]))
    variants = DS.synthesize_all(task.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}",
                                 code, DS.disassemble(code),
                                 relocs=decompme.find_relocations(code, va, img))
    assert variants
    items = [(f"{va:08X}.r{i}", f"// bin: pc\n// va: 0x{va:08X}\n\n{cpp.rstrip()}\n")
             for i, cpp in enumerate(variants)]
    return agent.check_many(items), variants


@needs_pc
@needs_compiler
def test_pointer_member_declaration_gains_a_frame_on_0x004BB420(monkeypatch):
    results, variants = _variants(0x004BB420, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("Class_004BB1B0" in cpp for cpp in variants)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 34


@needs_pc
@needs_compiler
def test_pointer_member_declaration_is_present_on_0x0051F010(monkeypatch):
    results, variants = _variants(0x0051F010, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("Class_0051EFF0 m_Field44" in cpp for cpp in variants)
