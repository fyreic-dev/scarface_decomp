"""Issue #435 section 3.1 (delete kind): an allocation whose result reaches its EH slot
through a register copy, with an else-zero to another lhs or a ctor result copied through
a register, folds to `new` (0x0062C640: 26 -> 242 bytes in place; 0x00486930: 6 -> 80).
Unproved shapes keep the raw allocation call."""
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
def test_delete_fold_else_zero_to_another_lhs_0x0062C640(monkeypatch):
    results, variants = _variants(0x0062C640, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any("new Class_" in cpp for cpp in variants)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 242


@needs_pc
@needs_compiler
def test_delete_fold_copy_chain_0x00486930(monkeypatch):
    results, variants = _variants(0x00486930, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 80


@needs_pc
@needs_compiler
def test_delete_fold_leaves_register_copy_locals_unchanged(monkeypatch):
    # Control from the earlier EH-local work: still folds the same way (66/411 best).
    results, variants = _variants(0x0049AA10, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert max(result.get("matched_bytes", 0) for _ok, result, _t, _text in results) >= 66
