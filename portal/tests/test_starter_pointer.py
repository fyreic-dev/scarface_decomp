"""Issue #435 section 3.1 (pointer kind): a variant reading declares EH pointer members
that no construction call reaches (inline constructors), so the rebuild gains the frame
state for them (0x004BB420: 7 -> 34 bytes in place, frame present where it was frameless).
The default reading is unchanged."""
from conftest import needs_compiler, needs_pc
from starter_checks import check_pc_variants


@needs_pc
@needs_compiler
def test_pointer_member_declaration_gains_a_frame_on_0x004BB420(monkeypatch):
    results, variants = check_pc_variants(0x004BB420, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("Class_004BB1B0" in cpp for cpp in variants)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 34


@needs_pc
@needs_compiler
def test_pointer_member_declaration_is_present_on_0x0051F010(monkeypatch):
    results, variants = check_pc_variants(0x0051F010, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("Class_0051EFF0 m_Field44" in cpp for cpp in variants)
