"""Personal credits and the optional local queue, without GitHub, a compiler or real claims."""
import hashlib
import importlib
import json
from types import SimpleNamespace
from unittest.mock import Mock

import pytest

import conftest


class H:
    def __init__(self, user):
        self.user, self.answers = user, []

    def _auth(self, body):
        if body.get("pin") != "1234":
            self._json({"ok": False, "error": "Invalid PIN"}, 403)
            return None
        return self.user

    def _json(self, obj, code=200):
        self.answers.append((obj, code))


def post(handler, user="Maint", **fields):
    h = H(user)
    handler(h, {"user": user, "pin": "1234", **fields})
    assert len(h.answers) == 1
    return h.answers[0]


def task(va, status="UNCLAIMED"):
    return dict(id=f"pc_{va:08X}", bin="pc", fva_int=va, va=f"PC 0x{va:08X}", size=12, flags="/O2",
                symbol=f"sub_{va:08X}", status=status, claimed_by="", claim_expires_at=0)


def proposal(t):
    return (f"// bin: pc\n// va: 0x{t['fva_int']:08X}\n"
            "// verify: python portal/verify.py file.cpp --match FromDisk\n\nint FromDisk() { return 7; }\n")


@pytest.fixture
def portal(tmp_path, monkeypatch):
    monkeypatch.syspath_prepend(str(conftest.PORTAL))
    S = importlib.import_module("decomp_portal_server")
    current, done = task(0x00401000), task(0x00402000, "VERIFIED")
    other = [task(0x00403000), task(0x00404000)]
    tasks = [current, done] + other
    monkeypatch.setattr(S, "TASK_BY_ID", {t["id"]: t for t in tasks})
    monkeypatch.setattr(S, "ALL_TASKS", tasks)
    monkeypatch.setattr(S, "REGISTRY", {"entries": {
        S.task_key(done): dict(verified_by="Maint", bin="pc", size=12, symbol="MyFunction", code="private"),
        "xb:0x00010000": dict(verified_by="Guest", bin="xb", size=21, symbol="OtherFunction")}})
    monkeypatch.setattr(S, "published_keys", lambda: frozenset([S.task_key(done)]))
    monkeypatch.setattr(S, "community_names", lambda: {})
    monkeypatch.setattr(S, "MAINTAINERS", {"Maint"})
    monkeypatch.setattr(S, "HOST", "127.0.0.1")
    monkeypatch.setenv("SCARFACE_READY_FOLDER", str(tmp_path))
    path = tmp_path / (current["id"] + ".cpp")
    path.write_bytes(proposal(current).encode())

    # Let post_verify handle promotion and release. Replace the compiler and every persistent write.
    monkeypatch.setattr(S, "run_verify", Mock(return_value=dict(ok=True, verified=True, matched_bytes=12,
                                                               total_bytes=12, match_percent=100, diff_details=[])))
    for name in ("record_verified", "save_overlay", "append_audit", "queue_port", "target_bytes"):
        monkeypatch.setattr(S, name, Mock(return_value=None))
    monkeypatch.setattr(S.CLAIMS, "release", Mock())
    monkeypatch.setattr(S, "live_task", lambda t: {"id": t["id"], "status": t["status"]})
    monkeypatch.setattr(S, "progress", lambda: {})
    return SimpleNamespace(server=S, current=current, done=done, other=other, path=path)


def test_my_work_sign_in_and_private_credits(portal):
    handler = portal.server.Handler.post_my_work
    assert post(handler, pin="wrong")[1] == 403
    result, status = post(handler, user="Guest")
    assert status == 200 and result["ok"] and result["ready"] is None
    assert result["count"] == 1 and result["bytes"] == 21 and result["pc_count"] == 0
    assert result["rows"][0]["title"] == "OtherFunction"
    assert "MyFunction" not in json.dumps(result)


def test_my_work_forwards_search_and_offset_without_hiding_credits(portal):
    handler = portal.server.Handler.post_my_work
    filtered, _ = post(handler, query="unrelated")
    assert not filtered["rows"] and filtered["total"] == 0 and filtered["count"] == 1
    second, _ = post(handler, query="myfunction", offset=1)
    assert not second["rows"] and second["total"] == 1 and second["offset"] == 1
    assert second["recent"] == filtered["recent"] and second["recent"][0]["title"] == "MyFunction"


def test_ready_lists_only_named_files_for_the_right_tasks(portal, tmp_path):
    wrong_bin, wrong_va = portal.other
    for t, text in [(portal.done, proposal(portal.done)),
                    (wrong_bin, proposal(wrong_bin).replace("bin: pc", "bin: xb")),
                    (wrong_va, proposal(wrong_va).replace("00404000", "00404100"))]:
        (tmp_path / (t["id"] + ".cpp")).write_bytes(text.encode())
    for filename in ("pc_00401000.backup.cpp", "xb_00401000.cpp", "pc_00401000.cpp.txt", "scratch.cpp"):
        (tmp_path / filename).write_bytes(proposal(portal.current).encode())
    result, status = post(portal.server.Handler.post_my_work)
    assert status == 200 and result["ok"] and result["count"] == 1 and result["bytes"] == 12
    assert result["pending_count"] == 0
    ready = result["ready"]
    item, = ready["items"]
    assert item == {"id": portal.current["id"], "size": portal.current["size"],
                    "digest": hashlib.sha256(portal.path.read_bytes()).hexdigest()}
    assert ready["skipped"] == 1
    assert {b["id"] for b in ready["blocked"] if b["error"]} == {t["id"] for t in portal.other}
    payload = json.dumps(result)
    assert "FromDisk" not in payload and "private" not in payload and tmp_path.name not in payload


def ready_request(portal, user="Maint"):
    result, _ = post(portal.server.Handler.post_my_work)
    item, = result["ready"]["items"]
    portal.current.update(status="CLAIMED", claimed_by=user, claim_expires_at=portal.server.now_ts() + 600)
    return dict(id=item["id"], ready_digest=item["digest"], cpp_code="int FromBrowser();")


def test_verify_uses_the_claimed_file_and_its_verify_options(portal):
    S = portal.server
    body = ready_request(portal)
    response, status = post(S.Handler.post_verify, **body, match="FromBrowser")
    assert status == 200 and response["ok"] and response["newly_promoted"]
    S.run_verify.assert_called_once()
    task_used, code = S.run_verify.call_args.args[:2]
    assert task_used["match_substr"] == "FromDisk"
    assert "int FromDisk()" in code and "FromBrowser" not in code
    assert S.record_verified.call_args.args[1:3] == (code, "Maint")
    assert portal.current["status"] == "VERIFIED"
    S.CLAIMS.release.assert_called_once()


@pytest.mark.parametrize("reason", ["guest", "shared", "disabled", "changed", "missing",
                                    "no_claim", "other_claim", "expired", "verified"])
def test_verify_checks_access_and_the_file_again_at_compile_time(portal, monkeypatch, reason):
    S = portal.server
    user = "Guest" if reason == "guest" else "Maint"
    body = ready_request(portal, user)
    if reason == "shared":
        monkeypatch.setattr(S, "HOST", "0.0.0.0")
    elif reason == "disabled":
        monkeypatch.delenv("SCARFACE_READY_FOLDER")
    elif reason == "changed":
        portal.path.write_bytes(proposal(portal.current).replace("return 7", "return 8").encode())
    elif reason == "missing":
        portal.path.unlink()
    elif reason == "no_claim":
        portal.current.update(status="UNCLAIMED", claimed_by="")
    elif reason == "other_claim":
        portal.current.update(claimed_by="Guest")
    elif reason == "expired":
        portal.current.update(claim_expires_at=S.now_ts() - 1)
    elif reason == "verified":
        portal.current.update(status="VERIFIED", claimed_by="", claim_expires_at=0)
    if reason in ("guest", "shared", "disabled"):
        assert post(S.Handler.post_my_work, user=user)[0]["ready"] is None
    response, status = post(S.Handler.post_verify, user=user, **body)
    assert 400 <= status < 500 and not response["ok"] and response["error"]
    S.run_verify.assert_not_called()
    S.record_verified.assert_not_called()


def test_ready_claim_expires_while_compiling(portal):
    S = portal.server
    body = ready_request(portal)

    def expire(*args):
        portal.current["claim_expires_at"] = S.now_ts() - 1
        return S.run_verify.return_value

    S.run_verify.side_effect = expire
    result, status = post(S.Handler.post_verify, **body)
    assert status == 409 and not result["ok"]
    S.run_verify.assert_called_once()
    S.record_verified.assert_not_called()
    S.save_overlay.assert_not_called()
    S.CLAIMS.release.assert_not_called()


def test_regular_verify_still_uses_the_editor(portal):
    S = portal.server
    body = ready_request(portal, "Guest")
    del body["ready_digest"]
    result, status = post(S.Handler.post_verify, user="Guest", **body)
    assert status == 200 and result["newly_promoted"]
    assert S.run_verify.call_args.args[1] == body["cpp_code"]
