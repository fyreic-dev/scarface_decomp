"""Personal match summaries use the same credit rules as the two leaderboards."""
import json

import pytest

import contributors
from maintainer_work import matches


@pytest.fixture(autouse=True)
def aliases(monkeypatch):
    monkeypatch.setattr(contributors, "aliases", lambda: {"Early": "Old", "Old": "Owner"})


def test_all_versions_and_pending_matches_only():
    entries = {
        "pc:0x00401110": dict(verified_by="Owner", size=10, code="old", revised_by="Someone"),
        "pc:0x00401120": dict(verified_by="Old", size="21", code="private source", note="private note",
                              verified_at="2026-12-15 16:12:01", symbol="CreateWidget", bin="pc"),
        "pc:0x00401130": dict(verified_by="Early", size=1, code=" ", what_by="Someone"),
        "pc:0x00401140": dict(verified_by="Owner", size=2, code="cut", excerpt=True),
        "pc:0x00401150": dict(verified_by="Owner", size=None),
        "pc:0x00401160": dict(verified_by="Someone", size=99, revised_by="Owner", what_by="Owner"),
        "xb:0x00010000": dict(verified_by="Early", size=4, code="archived", verified_at="2026-12-16 00:01:00"),
        "proto:0x00010000": dict(verified_by="Old", size=5),
        "ps2pause:0x00010000": dict(verified_by="Old", size=6, code="overlay"),
    }
    result = matches(entries, {"pc:0x00401110"}, "Early")
    assert result["user"] == "Owner"
    assert result["count"] == contributors.count(entries.values())["Owner"] == 8
    assert result["bytes"] == contributors.bytes_by(entries.values())["Owner"] == 49
    assert (result["pc_count"], result["pc_bytes"]) == (5, 34)
    assert (result["pending_count"], result["pending_bytes"]) == (1, 21)
    assert result["recent"][0]["bin"] == "xb" and result["recent"][0]["id"] is None
    assert result["rows"][0] == {"key": "pc:0x00401120", "bin": "pc", "id": "pc_00401120", "va": "0x00401120",
                                 "title": "CreateWidget", "size": 21, "verified_at": "2026-12-15 16:12:01",
                                 "status": "pending"}
    assert [r["status"] for r in result["rows"]] == ["pending", "local", "local", "local", "published"] + ["archived"] * 3
    assert "private" not in json.dumps(result)


def test_search_by_name_symbol_and_address_preserves_totals_and_recent():
    key = "pc:0x0040ABC0"
    entries = {key: dict(verified_by="Owner", size=20, symbol="sub_0040ABC0", code="body"),
               "pc:0x0040AB10": dict(verified_by="Old", size=12, symbol="SaveData"),
               "pc:0x0040AB20": dict(verified_by="Someone", size=32, symbol="Widget::Reset")}
    names = {key: {"name": "Widget::Reset"}, "pc:0x0040AB10": {"name": "WriteData"}}
    for query in ("  widGET:: ", "sub_0040aBc0", "40ABC0", "0x40abc0", "pc:0X0040Abc0", "pc_0040ABC0"):
        result = matches(entries, set(), "Owner", query, names=names)
        assert (result["total"], result["count"], result["bytes"]) == (1, 2, 32)
        assert result["rows"][0]["title"] == "Widget::Reset"
        assert len(result["recent"]) == 2 and result["pending_count"] == 1
    assert matches(entries, set(), "Owner", "WriteData", names=names)["rows"][0]["title"] == "SaveData"
    assert matches(entries, set(), "Owner", "body")["total"] == 0


def test_recent_and_pages_are_stable_across_batch_ties():
    entries = {f"pc:0x{addr:08X}": dict(verified_by="Owner", size=2, verified_at="2026-12-13 12:00:00")
               for addr in range(30)}
    entries["proto:0x00000001"] = dict(verified_by="Owner", size=1, verified_at="2026-12-14 12:00:00")
    first = matches(entries, set(), "Owner", offset=-1)
    assert first["limit"] == len(first["rows"]) == 25 and first["offset"] == 0
    assert len(first["recent"]) == 10 and first["recent"][0]["bin"] == "proto"
    second = matches(dict(reversed(list(entries.items()))), set(), "Owner", offset="25")
    assert second["total"] == 31 and second["recent"] == first["recent"]
    rows = first["rows"] + second["rows"]
    assert len(rows) == len({row["key"] for row in rows}) == len(entries)
    assert rows[-1]["bin"] == "proto"
    assert matches(entries, set(), "Owner", offset=500)["rows"] == []


@pytest.mark.parametrize("user", ["", None, "Newcomer"])
def test_unattributed_entries_never_become_personal_credit(user):
    entries = {"pc:0x00401230": {}, "pc:0x00402340": {"verified_by": ""}}
    result = matches(entries, set(), user)
    assert result["count"] == result["total"] == result["pending_count"] == 0
    assert result["recent"] == result["rows"] == []
