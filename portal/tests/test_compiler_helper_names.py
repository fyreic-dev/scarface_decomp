"""cl's own array helpers are tied to the game's copies through reports/names.json, by their exact compiled
names: `??_L` (eh vector constructor iterator) at 0x0070284D and `??_M` (eh vector destructor iterator) at
0x0070290D. A constructor that builds an array member (0x00645170, 0x00432AB0, 0x00602A50, 0x00494160)
calls ??_L, and its frame's clean-up calls ??_M. The tie is by the exact name only: nothing else gets looser."""
import json

import msvc_verify as MV
import names as NAMES

from conftest import ROOT, needs_compiler

EH_CTOR = "??_L@YGXPAXIHP6EX0@Z1@Z"
EH_DTOR = "??_M@YGXPAXIHP6EX0@Z@Z"


def test_names_json_ties_the_two_eh_array_helpers_by_their_compiled_names():
    data = NAMES.load(ROOT / "reports" / "names.json")
    known = NAMES.addresses(data, "pc")
    assert known[EH_CTOR] == 0x0070284D and known[EH_DTOR] == 0x0070290D
    # listed under the decorated name only, so no other symbol reaches them by a plain name
    assert "eh_vector_constructor_iterator" not in known and "eh_vector_destructor_iterator" not in known
    assert NAMES.problems({"schema": NAMES.SCHEMA, "names": {k: v for k, v in data["names"].items()
                                                              if k in ("pc:0x0070284D", "pc:0x0070290D")}}) == []


def test_operator_new_array_is_still_not_a_helper():
    # ??_U / ??_V can be replaced by a program: no names.json record and no registry rule stands for them
    known = NAMES.addresses(NAMES.load(ROOT / "reports" / "names.json"), "pc")
    assert not any(n.startswith(("??_U", "??_V")) for n in known)
    assert "??_U" not in MV.COMPILER_HELPERS and "??_V" not in MV.COMPILER_HELPERS


ARRAY = """
struct Class_00602000_and_00603000 { Class_00602000_and_00603000(); ~Class_00602000_and_00603000(); char m_pad[0x14]; };
void __cdecl sub_00604000(void* p);
class Pool { public: Pool(int a1); int m_Field00; Class_00602000_and_00603000 m_Field04[4]; };
Pool::Pool(int a1) { m_Field00 = a1; sub_00604000(this); }
"""
HELPER_CTOR, HELPER_DTOR = 0x00605000, 0x00605100


def _original(externs):
    from test_exception_frames import link, CXX
    ext = {"___CxxFrameHandler": CXX, "??0Class_00602000_and_00603000@@QAE@XZ": 0x00602000, "??1Class_00602000_and_00603000@@QAE@XZ": 0x00603000,
           "?sub_00604000@@YAXPAX@Z": 0x00604000}
    ext.update(externs)
    return link(ARRAY, "??0Pool@@", ext)


def _check(image, va, code, known):
    from test_exception_frames import FLAGS, CXX
    return MV.verify_submission(ARRAY, code, FLAGS, "??0Pool@@", fn_va=va, image=image,
                                known_names=dict({"__CxxFrameHandler": CXX}, **known))


@needs_compiler
def test_the_eh_vector_constructor_iterator_is_tied_by_its_compiled_name():
    image, va, code, _ = _original({EH_CTOR: HELPER_CTOR, EH_DTOR: HELPER_DTOR})
    r = _check(image, va, code, {EH_CTOR: HELPER_CTOR, EH_DTOR: HELPER_DTOR})
    assert r["ok"] and r["is_exact"] and r["reloc_unverified"] == 0 and not r["reloc_mismatch"]
    assert code[:2] == b"\x6A\xFF"                       # it has a frame: the array's state, cleaned up by ??_M


@needs_compiler
def test_without_the_record_the_helper_stays_unchecked():
    image, va, code, _ = _original({EH_CTOR: HELPER_CTOR, EH_DTOR: HELPER_DTOR})
    r = _check(image, va, code, {EH_DTOR: HELPER_DTOR})
    assert r["ok"] and r["is_exact"] and r["reloc_unverified"] == 1
    assert any(EH_CTOR in n for n in r["notes"])


@needs_compiler
def test_a_call_to_another_address_is_a_mismatch():
    image, va, code, _ = _original({EH_CTOR: HELPER_CTOR + 0x40, EH_DTOR: HELPER_DTOR})   # the original calls elsewhere
    r = _check(image, va, code, {EH_CTOR: HELPER_CTOR, EH_DTOR: HELPER_DTOR})
    assert r["ok"] and not r["is_exact"] and any(EH_CTOR in m for m in r["reloc_mismatch"])


@needs_compiler
def test_the_frames_clean_up_ties_eh_vector_destructor_iterator_the_same_way():
    image, va, code, _ = _original({EH_CTOR: HELPER_CTOR, EH_DTOR: HELPER_DTOR + 0x10})  # the funclet calls elsewhere
    r = _check(image, va, code, {EH_CTOR: HELPER_CTOR, EH_DTOR: HELPER_DTOR})
    assert r["ok"] and not r["is_exact"] and any(EH_DTOR in m for m in r["reloc_mismatch"])
