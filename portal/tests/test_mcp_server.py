"""portal/mcp_server.py: the MCP conversation, and its tools against a stand-in for the portal."""
import json
import subprocess
import sys
from pathlib import Path

import pytest

PORTAL = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(PORTAL))
import mcp_server as M  # noqa: E402


def test_the_conversation_follows_mcp():
    p = subprocess.Popen([sys.executable, str(PORTAL / "mcp_server.py")], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                         text=True, env={"SCARFACE_PORTAL": "http://127.0.0.1:9", "PATH": ""})
    msgs = [{"jsonrpc": "2.0", "id": 1, "method": "initialize",
             "params": {"protocolVersion": "2025-06-18", "capabilities": {}, "clientInfo": {"name": "t", "version": "1"}}},
            {"jsonrpc": "2.0", "method": "notifications/initialized"},
            {"jsonrpc": "2.0", "id": 2, "method": "tools/list"},
            {"jsonrpc": "2.0", "id": 3, "method": "tools/call", "params": {"name": "portal_status", "arguments": {}}},
            {"jsonrpc": "2.0", "id": 4, "method": "nope"}]
    out, _ = p.communicate("\n".join(json.dumps(m) for m in msgs) + "\n", timeout=60)
    answers = [json.loads(line) for line in out.splitlines()]
    assert [a["id"] for a in answers] == [1, 2, 3, 4]                 # the notification gets no answer
    assert answers[0]["result"]["protocolVersion"] == "2025-06-18" and "instructions" in answers[0]["result"]
    names = [t["name"] for t in answers[1]["result"]["tools"]]
    assert names == ["portal_status", "list_functions", "next_function", "get_function", "claim", "compile", "save_and_release"]
    assert answers[2]["result"]["isError"] and "Can't reach the portal" in answers[2]["result"]["content"][0]["text"]
    assert answers[3]["error"]["code"] == -32601


@pytest.fixture
def fake(monkeypatch):
    calls = []
    answers = {}

    def call(method, path, body=None, query=None):
        calls.append((method, path, body, query))
        return answers.get(path, {"ok": True})
    monkeypatch.setattr(M, "call", call)
    monkeypatch.setenv("SCARFACE_USER", "Alice")
    monkeypatch.setenv("SCARFACE_PIN", "pin-1234")
    return calls, answers


def test_next_function_skips_ones_someone_else_holds(fake):
    calls, answers = fake
    answers["/api/queue"] = {"total": 3, "items": [
        {"id": "pc_00000010", "status": "CLAIMED", "claimed_by": "Bob (elsewhere)", "size": 6},
        {"id": "pc_00000020", "status": "VERIFIED", "size": 6},
        {"id": "pc_00000030", "status": "UNCLAIMED", "size": 7, "symbol": "sub_00000030"}]}
    out = M.t_next({"size": "TIER_1_QUICK"})
    assert out["function"]["id"] == "pc_00000030"
    assert calls[0][3]["game"] == "pc" and calls[0][3]["tier"] == "TIER_1_QUICK"


def test_compile_reports_a_match_or_only_the_bytes_that_differ(fake):
    calls, answers = fake
    answers["/api/verify"] = {"ok": True, "verified": True, "is_exact": True, "matched_bytes": 6, "total_bytes": 6}
    out = M.t_compile({"id": "pc_00000030", "cpp": "void f(){}"})
    assert out["result"] == "MATCH" and out["recorded"] and calls[-1][2]["user"] == "Alice"
    assert calls[-1][2]["tool_used"].startswith("an AI agent")
    answers["/api/verify"] = {"ok": True, "matched_bytes": 4, "total_bytes": 6, "diff_details": [
        {"idx": 0, "status": "diff", "target": "E8", "compiled": "E9"},
        {"idx": 1, "status": "linked", "target": "EB", "compiled": "00"},
        {"idx": 5, "status": "missing", "target": "C3", "compiled": "--"}]}
    out = M.t_compile({"id": "pc_00000030", "cpp": "void f(){}"})
    assert out["result"] == "not yet" and len(out["differences"]) == 2       # the linked address isn't a difference


def test_compile_says_which_flag_set_gave_the_result(fake):
    """Issue #423: the portal tries /G6 and /G7; the reply names the winner so an agent stops adding /G7 by hand."""
    _, answers = fake
    g6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
    g7 = g6.replace("/G6", "/G7")
    answers["/api/verify"] = {"ok": True, "matched_bytes": 5, "total_bytes": 6, "flags": g7, "flags_tried": [g6, g7],
                              "diff_details": [{"idx": 2, "status": "diff", "target": "8B", "compiled": "89"}]}
    out = M.t_compile({"id": "pc_00000030", "cpp": "void f(){}"})
    assert out["flags"] == g7 and out["flags_tried"] == [g6, g7]
    assert "/G6 and /G7" in out["flags_note"] and "--flags" in out["flags_note"] and "// verify:" in out["flags_note"]
    answers["/api/verify"] = {"ok": True, "verified": True, "is_exact": True, "matched_bytes": 6, "total_bytes": 6,
                              "flags": g6, "flags_tried": [g6]}
    out = M.t_compile({"id": "pc_00000030", "cpp": "void f(){}"})
    assert out["result"] == "MATCH" and out["flags"] == g6 and "flags_tried" not in out and out["flags_note"]
    answers["/api/verify"] = {"ok": True, "matched_bytes": 6, "total_bytes": 6, "is_exact": True}   # an older portal
    assert "flags" not in M.t_compile({"id": "pc_00000030", "cpp": "void f(){}"})


def test_working_needs_the_persons_name_and_pin(monkeypatch):
    monkeypatch.delenv("SCARFACE_USER", raising=False)
    monkeypatch.delenv("SCARFACE_PIN", raising=False)
    with pytest.raises(M.PortalError):
        M.t_claim({"id": "pc_00000030"})
