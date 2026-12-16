"""A queue can know a slot or a real method name before a submission does."""
import sys
from types import SimpleNamespace

import pytest

import conftest
import msvc_verify as MV
import reverify_all as RV

sys.path.insert(0, str(conftest.PORTAL))
import agent
import decomp_portal_server as server


SLOT = dict(symbol="renderer::ZonePkgLoader::vfunc_06", fva_int=0x00472680,
            match_substr="vfunc_06@ZonePkgLoader@renderer@@|vfunc_06@ZonePkgLoader@renderer@")
NAMED = dict(symbol="core::String::vfunc_05", fva_int=0x006E0020, match_substr="?Equals@radString@")
CODE = "void ZonePkgLoader::sub_00472680() {}"
PLACEHOLDER = "bool Class_006E0020::sub_006E0020(const char* s) { return false; }"


def fn(name):
    return MV.ObjFunction(name, 1, 0, 1, b"\xC3", [])


@pytest.mark.parametrize("task,code,primary,alias", [
    (SLOT, CODE, "?vfunc_06@ZonePkgLoader@renderer@@UAEXXZ", "?sub_00472680@ZonePkgLoader@renderer@@QAEXXZ"),
    (NAMED, PLACEHOLDER, "?Equals@radString@@QAE_NPBD@Z", "?sub_006E0020@Class_006E0020@@QAE_NPBD@Z"),
])
def test_slot_selection(task, code, primary, alias):
    pick, _ = agent.selection(task, code)
    submitted, error = server.submission_task(task, {"cpp_code": code})
    assert not error and submitted["match_substr"] == pick and submitted is not task
    target, helper, named = fn(alias), fn("_helper"), fn(primary)
    assert MV.select_function([target, helper, fn("__ehhandler$" + alias)], pick) == (target, "")
    assert MV.select_function([target, helper, named], pick) == (named, "")
    for funcs in ([target, fn(alias + "2")], [named, fn(primary + "2"), target]):
        selected, why = MV.select_function(funcs, pick)
        assert selected is None and "Several" in why
    assert MV.select_function([fn(alias.replace("sub_00", "sub_10"))], pick)[0] is None


@pytest.mark.parametrize("name", [
    "?sub_00472680@Other@renderer@@QAEXXZ", "?sub_00472680@ZonePkgLoader@other@@QAEXXZ",
    "?sub_00472680@ZonePkgLoader@renderer@outer@@QAEXXZ", "?sub_00472680@ZonePkgLoader@renderer@@YAXXZ",
    "?sub_00472680@ZonePkgLoader@renderer@@W3AEXXZ", "?vfunc_06@Other@@UAEXXZ",
])
def test_address_requires_an_exact_member_even_if_alone(name):
    assert MV.select_function([fn(name)], MV.slot_address_match(SLOT, CODE))[0] is None


def test_explicit_selectors_and_unrelated_tasks_are_unchanged():
    text = "// verify: python portal/verify.py --match other\n" + CODE
    assert agent.selection(SLOT, text, "requested")[0] == "requested"
    assert agent.selection(SLOT, text)[0] == "other"
    assert server.submission_task(SLOT, {"cpp_code": text, "match": "requested"})[0]["match_substr"] == "requested"
    assert server.submission_task(SLOT, {"cpp_code": text})[0]["match_substr"] == "other"
    assert not MV.slot_address_match(SLOT, text.replace("other", '"broken'))
    assert not MV.slot_address_match(dict(SLOT, match_substr="custom"), CODE)
    assert not MV.slot_address_match(dict(SLOT, symbol="renderer::ZonePkgLoader::Load"), CODE)
    assert not MV.slot_address_match(NAMED, PLACEHOLDER.replace("Class_006E0020", "Class_006E0021"))
    assert not MV.slot_address_match(SLOT, CODE.replace("472680", "472681"))


def test_registry_recheck_cannot_choose_an_alias_over_the_queue_target(monkeypatch):
    pick = MV.slot_address_match(SLOT, CODE)
    monkeypatch.setattr(RV, "CoffObject", lambda obj: None)
    monkeypatch.setattr(RV, "known_names", lambda b: {})
    seen = []

    def judge_one(coff, match, *args):
        seen.append(match)
        return "MISMATCH", 0, ""

    monkeypatch.setattr(RV, "judge_one", judge_one)
    RV.judge(SimpleNamespace(match=pick, va=SLOT["fva_int"], bin="pc"), b"", b"", "", None)
    assert seen == [pick]
