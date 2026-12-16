"""Issue #435 section 3.7: the zero arm laid out first. `v = 0; if (c) v = lookup; v = !v ? 0 : *v;`
compiles to test/jne/xor/jmp/mov, where the goto diamond lays the dereference arm first
(je instead of jne; 0x005C31B0: 290 -> 296/296 exact from a generated variant)."""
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
def test_zero_arm_fold_matches_0x005C31B0(monkeypatch):
    results, variants = _variants(0x005C31B0, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("? 0 :" in cpp for cpp in variants)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_zero_arm_leaves_controls_compiling(monkeypatch):
    # Control from the EH-local work: no zero-arm shape, every reading still compiles.
    results, _variants_out = _variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 62
