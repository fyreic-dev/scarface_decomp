"""Issue #435 section 3.1: inline-constructor extraction for EH pointer members.
The statement blocks between successive EH state transitions become synthetic inline
constructors of the member whose state they set, so the rebuild interleaves state
stores exactly as the game does (0x004BB420 matches 206/206 from a generated variant;
before this it was 7/206 from the starter)."""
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
def test_inline_ctor_extraction_matches_0x004BB420(monkeypatch):
    results, variants = _variants(0x004BB420, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_member_declaration_variant_still_gains_on_0x004BD820(monkeypatch):
    results, variants = _variants(0x004BD820, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 33


@needs_pc
@needs_compiler
def test_inline_ctor_leaves_register_copy_locals_compiling(monkeypatch):
    # Control from the earlier EH-local work: every reading still compiles.
    results, variants = _variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
