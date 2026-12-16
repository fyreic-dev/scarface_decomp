"""Issue #435 section 3.1 (static remainders, stacked on the generalised-statics slice):
address-only member-call statics (extern char DAT_S[], converted with (int)&s_S renames),
multi-store guard blocks (one synthetic-fields static whose inline ctor replays the stores),
else-continuation guard blocks, the paren-cast guard spelling, and switch-case statics wrapped
in braces (C2360). 0x00533CA0 matches 301/301 from a generated variant; 0x005C8C00 stays exact."""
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
def test_multi_store_static_matches_0x00533CA0(monkeypatch):
    results, _variants_out = _variants(0x00533CA0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_else_guard_gain_0x00534140(monkeypatch):
    results, _variants_out = _variants(0x00534140, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 172


@needs_pc
@needs_compiler
def test_address_only_static_gain_0x0058C290(monkeypatch):
    results, _variants_out = _variants(0x0058C290, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 68


@needs_pc
@needs_compiler
def test_static2_keeps_0x005C8C00_exact(monkeypatch):
    results, _variants_out = _variants(0x005C8C00, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_static2_leaves_controls_compiling(monkeypatch):
    results, _variants_out = _variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 66
