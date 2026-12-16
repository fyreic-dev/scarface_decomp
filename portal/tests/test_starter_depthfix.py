"""Issue #435 section 3.1: stack-depth drift. Pushes an inner __cdecl call borrowed (kept for a
merged caller clean-up) were invisible to later clean-up accounting: a following ret-N call pops
the top slots physically, and an unknown-pop callee shared one merged add esp with kept pushes.
Counting kept pushes in both places (variant reading only: branched code can carry a pre-existing
depth error the old cap accidentally re-synced) recognises the EH state stores
(0x00587F80: 5 -> 30 bytes in place; 0x00533B50: 67 -> 71). Default readings are unchanged."""
from conftest import needs_compiler, needs_pc
from starter_checks import check_pc_variants


@needs_pc
@needs_compiler
def test_depth_fix_0x00587F80(monkeypatch):
    results, _variants_out = check_pc_variants(0x00587F80, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 30


@needs_pc
@needs_compiler
def test_depth_fix_0x00533B50(monkeypatch):
    results, _variants_out = check_pc_variants(0x00533B50, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 71


@needs_pc
@needs_compiler
def test_depth_fix_0x00535B70(monkeypatch):
    results, _variants_out = check_pc_variants(0x00535B70, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 9


@needs_pc
@needs_compiler
def test_depth_fix_leaves_controls_compiling(monkeypatch):
    # Control from the EH-local work: no kept-push shape, every reading still compiles.
    results, _variants_out = check_pc_variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 66
