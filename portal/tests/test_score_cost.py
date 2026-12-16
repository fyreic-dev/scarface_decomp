"""Presentation and similarity optimizations must never change a verification verdict."""
import difflib
from types import SimpleNamespace

import msvc_verify as mv
import permute


def _two_slots(target):
    symbols = {i: mv.CoffSymbol(i, f"_word{i}", value, -1, 0, 2)
               for i, value in enumerate([0x44332211, 0x88776655])}
    fn = mv.ObjFunction("_f", 1, 0, 9, bytes(8) + b"\xC3", [(4, 1, mv.REL_DIR32), (0, 0, mv.REL_DIR32)])
    return mv.compare_function(target, fn, SimpleNamespace(symbols=symbols), fn_va=0x401000)


def test_adjacent_linked_slots_retain_exact_names_and_addresses():
    r = _two_slots(bytes.fromhex("11 22 33 44 55 66 77 88 C3"))
    assert r.is_exact and r.reloc_checked == 2
    for i, d in enumerate(r.diff_details[:8]):
        assert d == {"idx": i, "target": f"{(i + 1) * 0x11:02X}", "compiled": "00", "status": "linked",
                     "symbol": f"word{i // 4}", "address": "0x44332211" if i < 4 else "0x88776655"}
    assert r.diff_details[-1] == {"idx": 8, "target": "C3", "compiled": "C3", "status": "match"}


def test_bad_slot_and_truncation_do_not_inherit_neighbor_metadata():
    r = _two_slots(bytes.fromhex("11 22 33 44 55 66 77 89"))
    assert not r.is_exact and r.reloc_checked == 1 and r.reloc_mismatch
    assert r.diff_details[-1] == {"idx": 8, "target": "--", "compiled": "C3", "status": "diff"}
    for d in r.diff_details[4:]:
        assert d["status"] == "diff" and "symbol" not in d and "address" not in d


def test_unresolved_reference_does_not_count_as_verified():
    fn = mv.ObjFunction("_f", 1, 0, 5, bytes(4) + b"\xC3", [(0, 1, mv.REL_DIR32)])
    r = mv.compare_function(fn.code, fn, SimpleNamespace(symbols={}), fn_va=0x401000)
    assert r.reloc_unverified == 1 and r.reloc_checked == 0
    assert all(d["status"] == "reloc" and "address" not in d for d in r.diff_details[:4])
    verdict = {"ok": True, **r.as_dict()}
    mv.apply_pc_verdict(verdict, len(fn.code))
    assert not verdict["verified"]


def test_complete_hex_range_and_longer_target():
    fn = mv.ObjFunction("_f", 1, 0, 256, bytes(range(256)), [])
    r = mv.compare_function(fn.code + b"\xFE", fn, SimpleNamespace(symbols={}))
    assert [d["compiled"] for d in r.diff_details] == [f"{i:02X}" for i in range(256)] + ["--"]
    assert r.diff_details[-1]["status"] == "diff" and r.diff_details[-1]["target"] == "FE"


def test_similarity_reuses_only_linked_bytes_and_never_the_verdict():
    permute._byte_similarity.cache_clear()
    sc = permute.Scorer.__new__(permute.Scorer)
    sc.target = b"abc"
    report = {"ok": True, "compiled_hex": "00 62 00", "matched_bytes": 2,
              "diff_details": [{"idx": 0, "status": "linked"}]}
    (s1, ok1, _) = sc._score(False, report)
    (s2, ok2, _) = sc._score(True, dict(report, compiled_hex="61 62 00", matched_bytes=3))
    assert not ok1 and ok2 and s1[0] == 2 and s2[0] == 3
    assert s1[1] == s2[1] == round(difflib.SequenceMatcher(None, b"abc", b"ab\0", autojunk=False).ratio(), 4)
    assert permute._byte_similarity.cache_info().hits == 1
    assert sc._score(False, dict(report, diff_details=[]))[0][1] != s1[1]
    assert permute._byte_similarity(b"abd", b"ab\0") == permute._byte_similarity(b"abc", b"ab\0")
    assert permute._byte_similarity.cache_info().misses == 3
    assert permute._byte_similarity(b"", b"") == 1.0
    permute._byte_similarity.cache_clear()
