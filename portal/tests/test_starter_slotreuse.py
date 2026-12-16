"""Issue #435 section 3.1: EH slot reuse. Two `local` objects sharing one stack slot in
successive states (different destructors) used to overwrite each other in `eh_local`, so only
the last was ever declared and no frame was emitted. Per-state entries plus a free-call
constructor fold declare both in successive scopes (0x00533850: 2 -> 67 bytes in place;
0x00534ED0: 9 -> 51). Default readings are unchanged."""
from conftest import needs_compiler, needs_pc
from starter_checks import check_pc_variants


@needs_pc
@needs_compiler
def test_slot_reuse_free_call_ctor_0x00533850(monkeypatch):
    results, variants = check_pc_variants(0x00533850, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 67


@needs_pc
@needs_compiler
def test_slot_reuse_twin_0x00534ED0(monkeypatch):
    results, variants = check_pc_variants(0x00534ED0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 51


@needs_pc
@needs_compiler
def test_slot_reuse_successive_scopes_0x004A4E90(monkeypatch):
    results, variants = check_pc_variants(0x004A4E90, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 35


@needs_pc
@needs_compiler
def test_slot_reuse_leaves_controls_compiling(monkeypatch):
    # Control from the EH-local work: no shared slot, every reading still compiles.
    results, _variants_out = check_pc_variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 66
