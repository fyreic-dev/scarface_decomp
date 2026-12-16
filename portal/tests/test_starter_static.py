"""Issue #435 section 3.1 (static kind, generalised): several statics under one bit-packed guard
byte, guard blocks carrying EH state stores, indirect-call initializers, and float statics
written through (int) casts. The generalised readings turn each guarded block into a plain
`static T s = ...;` in sequence (MSVC 7.1 packs the guards into one symbol, as the game has):
0x005C8C00 matches 369/369, 0x00533630 243/243 and 0x004F7BA0 91/91 from generated variants.
Main readings are unchanged."""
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
def test_multi_static_guard_matches_0x005C8C00(monkeypatch):
    results, _variants_out = _variants(0x005C8C00, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_float_static_matches_0x00533630(monkeypatch):
    results, _variants_out = _variants(0x00533630, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_static_first_use_return_matches_0x004F7BA0(monkeypatch):
    results, _variants_out = _variants(0x004F7BA0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_multi_static_gain_0x00535380(monkeypatch):
    results, _variants_out = _variants(0x00535380, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 249


@needs_pc
@needs_compiler
def test_static_leaves_controls_compiling(monkeypatch):
    # Control from the EH-local work: no statics, every reading still compiles.
    results, _variants_out = _variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 66
