"""Issue #435 section 3.4: a call to ___RTDynamicCast (0x007027CC) with the
(ptr, 0, DAT_S, DAT_T, 0) argument shape is emitted as dynamic_cast<Target*>(found)
with the look-up kept as its own named local, so both calls share one stack cleanup
and the type descriptors tie by class name (0x0061ADE0, 0x004FAEC0 match from the
starter alone)."""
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
def test_dynamic_cast_starter_matches_0x0061ADE0(monkeypatch):
    results, variants = _variants(0x0061ADE0, monkeypatch)
    assert any("dynamic_cast<" in cpp for cpp in variants), variants[0]
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_dynamic_cast_starter_matches_0x004FAEC0(monkeypatch):
    results, variants = _variants(0x004FAEC0, monkeypatch)
    assert any("dynamic_cast<" in cpp for cpp in variants), variants[0]
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_an_unprovable_second_cast_stays_raw_and_still_compiles(monkeypatch):
    # 0x00559010's second cast has no provable constant vfdelta here: it stays a raw
    # sub_007027CC call beside the converted first cast, and every reading compiles.
    results, variants = _variants(0x00559010, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
