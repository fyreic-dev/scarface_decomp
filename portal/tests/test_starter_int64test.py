"""Issue #435 section 3.7: a __int64 tested against zero in halves (and/and, test/jne/test/je)
comes only from `0 != (x & m)` with the constant on the left. The starter's lift lost the high
half at the cdq (1/55, 35-byte function); folding the halves back into one __int64 test matches
0x004444E0 55/55 exactly and infers the bool return."""
from conftest import needs_compiler, needs_pc
from starter_checks import check_pc_variants


@needs_pc
@needs_compiler
def test_int64_zero_test_matches_0x004444E0(monkeypatch):
    results, variants = check_pc_variants(0x004444E0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("__int64" in cpp for cpp in variants)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_int64_zero_test_leaves_controls_compiling(monkeypatch):
    # Controls from the EH-local work: no int64 pair test, every reading still compiles.
    results, _variants_out = check_pc_variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 62


@needs_pc
@needs_compiler
def test_int64_zero_test_does_not_fold_independent_tests(monkeypatch):
    # Loose-hit control: two call results tested separately are not one __int64 value.
    results, variants = check_pc_variants(0x00421940, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert not any("__int64" in cpp for cpp in variants)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 154
