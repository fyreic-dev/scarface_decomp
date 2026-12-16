"""Issue #435 section 3.1: stack-depth drift. Pushes an inner __cdecl call borrowed (kept for a
merged caller clean-up) were invisible to later clean-up accounting: a following ret-N call pops
the top slots physically, and an unknown-pop callee shared one merged add esp with kept pushes.
Counting kept pushes in both places (variant reading only: branched code can carry a pre-existing
depth error the old cap accidentally re-synced) recognises the EH state stores
(0x00587F80: 5 -> 30 bytes in place; 0x00533B50: 67 -> 71). Default readings are unchanged."""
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
def test_depth_fix_0x00587F80(monkeypatch):
    results, _variants_out = _variants(0x00587F80, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 30


@needs_pc
@needs_compiler
def test_depth_fix_0x00533B50(monkeypatch):
    results, _variants_out = _variants(0x00533B50, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 71


@needs_pc
@needs_compiler
def test_depth_fix_0x00535B70(monkeypatch):
    results, _variants_out = _variants(0x00535B70, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 9


@needs_pc
@needs_compiler
def test_depth_fix_leaves_controls_compiling(monkeypatch):
    # Control from the EH-local work: no kept-push shape, every reading still compiles.
    results, _variants_out = _variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 66
