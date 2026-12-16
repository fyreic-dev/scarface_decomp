"""Issue #435 section 3.7: a loop counter the game sets with `mov reg, 0` between the count's
sub/sar and the guarding je is a `for` loop's init, hoisted above the guard where the flags are
live. Folding the goto loop back into a `for` reproduces it (0x004B9390: 135 -> 162 bytes in
place; 0x006680D0: xor eaxeax -> mov eax,0). Signed/constant-bound loops are deliberately not
folded: the game's own spelling there is xor."""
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
def test_loopcounter_fold_0x004B9390(monkeypatch):
    results, variants = _variants(0x004B9390, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("for (" in cpp for cpp in variants)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 162


@needs_pc
@needs_compiler
def test_loopcounter_fold_0x006680D0(monkeypatch):
    results, variants = _variants(0x006680D0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 18


@needs_pc
@needs_compiler
def test_loopcounter_fold_no_regression_0x006ADA40(monkeypatch):
    # Baseline already emits mov edi,0 from its if-spelling; the for variant must not lose bytes.
    results, variants = _variants(0x006ADA40, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 159


@needs_pc
@needs_compiler
def test_loopcounter_leaves_controls_compiling(monkeypatch):
    # Controls from the EH-local work: no loop-counter shape, every reading still compiles.
    results, _variants_out = _variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 62
