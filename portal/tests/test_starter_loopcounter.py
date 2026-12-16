"""Issue #435 section 3.7: a loop counter the game sets with `mov reg, 0` between the count's
sub/sar and the guarding je is a `for` loop's init, hoisted above the guard where the flags are
live. Folding the goto loop back into a `for` reproduces it (0x004B9390: 135 -> 162 bytes in
place; 0x006680D0: xor eaxeax -> mov eax,0). Signed/constant-bound loops are deliberately not
folded: the game's own spelling there is xor."""
from conftest import needs_compiler, needs_pc
from starter_checks import check_pc_variants


@needs_pc
@needs_compiler
def test_loopcounter_fold_0x004B9390(monkeypatch):
    results, variants = check_pc_variants(0x004B9390, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("for (" in cpp for cpp in variants)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 162


@needs_pc
@needs_compiler
def test_loopcounter_fold_0x006680D0(monkeypatch):
    results, variants = check_pc_variants(0x006680D0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 18


@needs_pc
@needs_compiler
def test_loopcounter_fold_no_regression_0x006ADA40(monkeypatch):
    # Baseline already emits mov edi,0 from its if-spelling; the for variant must not lose bytes.
    results, variants = check_pc_variants(0x006ADA40, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 159


@needs_pc
@needs_compiler
def test_loopcounter_leaves_controls_compiling(monkeypatch):
    # Controls from the EH-local work: no loop-counter shape, every reading still compiles.
    results, _variants_out = check_pc_variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 62
