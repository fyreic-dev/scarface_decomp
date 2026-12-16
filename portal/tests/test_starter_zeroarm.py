"""Issue #435 section 3.7: the zero arm laid out first. `v = 0; if (c) v = lookup; v = !v ? 0 : *v;`
compiles to test/jne/xor/jmp/mov, where the goto diamond lays the dereference arm first
(je instead of jne; 0x005C31B0: 290 -> 296/296 exact from a generated variant)."""
from conftest import needs_compiler, needs_pc
from starter_checks import check_pc_variants


@needs_pc
@needs_compiler
def test_zero_arm_fold_matches_0x005C31B0(monkeypatch):
    results, variants = check_pc_variants(0x005C31B0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("? 0 :" in cpp for cpp in variants)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_zero_arm_leaves_controls_compiling(monkeypatch):
    # Control from the EH-local work: no zero-arm shape, every reading still compiles.
    results, _variants_out = check_pc_variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 62
