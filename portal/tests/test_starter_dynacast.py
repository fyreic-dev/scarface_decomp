"""Issue #435 section 3.4: a call to ___RTDynamicCast (0x007027CC) with the
(ptr, 0, DAT_S, DAT_T, 0) argument shape is emitted as dynamic_cast<Target*>(found)
with the look-up kept as its own named local, so both calls share one stack cleanup
and the type descriptors tie by class name (0x0061ADE0, 0x004FAEC0 match from the
starter alone)."""
from conftest import needs_compiler, needs_pc
from starter_checks import check_pc_variants
import starter_synth as SS


def test_cast_requires_proven_zero_adjustment_and_reference_flag(monkeypatch):
    lf = object.__new__(SS.Lifter)
    lf.game, lf.is_method = "pc", False
    lf.structs, lf.eh_types, lf.dyn_types = {}, {}, {}
    monkeypatch.setattr(SS, "_rtti_class", lambda game, va: {100: "Source", 200: "Target"}[va])
    flag, other = SS.Var("r_eax"), SS.Var("r_edx")
    args = [SS.Var("obj"), SS.Num(0), SS.Num(100), SS.Num(200), flag]
    for writes in ([], [SS.SAssign(flag, SS.Num(1))], [SS.SAssign(flag, flag)],
                   [SS.SAssign(flag, SS.Num(0)), SS.SLabel("branch")],
                   [SS.SAssign(flag, other), SS.SAssign(other, SS.Num(0))]):
        lf.stmts = writes
        assert lf._dyn_cast(args) is None
    lf.stmts = [SS.SAssign(other, SS.Num(0)), SS.SAssign(flag, other), SS.SAssign(other, SS.Num(1))]
    args[1] = SS.Num(4)
    assert lf._dyn_cast(args) is None
    args[1] = SS.Num(0)
    assert isinstance(lf._dyn_cast(args), SS.DynCast)


@needs_pc
@needs_compiler
def test_dynamic_cast_starter_matches_0x0061ADE0(monkeypatch):
    results, variants = check_pc_variants(0x0061ADE0, monkeypatch)
    assert "dynamic_cast<" not in variants[0]
    assert any("dynamic_cast<" in cpp for cpp in variants), variants[0]
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_dynamic_cast_starter_matches_0x004FAEC0(monkeypatch):
    results, variants = check_pc_variants(0x004FAEC0, monkeypatch)
    assert "dynamic_cast<" not in variants[0]
    assert any("dynamic_cast<" in cpp for cpp in variants), variants[0]
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


@needs_pc
@needs_compiler
def test_an_unprovable_second_cast_stays_raw_and_still_compiles(monkeypatch):
    # 0x00559010's second cast has no provable constant vfdelta here: it stays a raw
    # sub_007027CC call beside the converted first cast, and every reading compiles.
    results, variants = check_pc_variants(0x00559010, monkeypatch)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
