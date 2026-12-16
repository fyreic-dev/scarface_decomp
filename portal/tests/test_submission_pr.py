"""Batch pull requests use one immutable JSON blob and the usual maintainer import route."""
import hashlib
import json

import pytest

import import_issues as II

ENTRIES = {f"pc:{va}": {"bin": "pc", "va": va, "code": "int f() { return 0; }"}
           for va in ("0x00402000", "0x00401000")}
BUNDLE = {"format": II.FORMAT, "version": 1, "count": 2, "entries": ENTRIES, "submitted_by": "Cy"}
DATA = (json.dumps(BUNDLE, indent=2) + "\n").encode()
SHA = hashlib.sha256(DATA).hexdigest()
BODY = f"```text\nSHA-256: {SHA}\nMatches: 2\npc:0x00401000\npc:0x00402000\n```"
BLOB = "b" * 40


@pytest.fixture
def github(monkeypatch):
    pr = {"number": 123, "title": "Submission: Cy", "state": "open", "draft": False, "changed_files": 1,
          "base": {"ref": "main"}, "head": {"sha": "a" * 40}, "body": BODY.replace("\n", "\r\n") +
          "\r\n\r\nNotes and a link to https://example.invalid/not-a-bundle.json"}
    files = [{"filename": "submissions/batch.json", "status": "added", "sha": BLOB,
              "raw_url": "https://example.invalid/untrusted"}]
    state = {"pr": pr, "files": files, "comments": [], "downloads": [], "reads": 0}

    def api(path):
        if path == f"repos/{II.REPO}/pulls/123":
            state["reads"] += 1
            return state.get("updated", pr) if state["reads"] > 1 else pr
        if path == f"repos/{II.REPO}/pulls/123/files?per_page=2":
            return files
        if path == f"repos/{II.REPO}/issues/123/comments?per_page=100&page=1":
            return state["comments"]
        pytest.fail(path)

    def get(url, accept):
        assert url == f"https://api.github.com/repos/{II.REPO}/git/blobs/{BLOB}"
        assert accept == "application/vnd.github.raw+json"
        state["downloads"].append(url)
        return DATA

    monkeypatch.setattr(II, "api", api)
    monkeypatch.setattr(II, "_get", get)
    monkeypatch.setattr(II, "local_registry", lambda: {"pc:0x00401000": {}})
    monkeypatch.setattr(II, "api_write", lambda *a: pytest.fail("unexpected GitHub write"))
    monkeypatch.setattr("builtins.input", lambda *a: pytest.fail("unexpected maintainer prompt"))
    return state


def test_prepare_local_batch_offline(tmp_path, capsys, monkeypatch):
    monkeypatch.setattr(II, "_get", lambda *a, **kw: pytest.fail("unexpected network request"))
    f = tmp_path / "batch.json"
    f.write_bytes(DATA)
    assert II.main(["--pr-body", str(f)]) == 0
    assert capsys.readouterr().out == BODY + "\n"
    f.write_bytes(b"{}")
    assert II.main(["--pr-body", str(f)]) == 1
    assert capsys.readouterr().out == ""


@pytest.mark.parametrize("changes", [
    {"format": "other"}, {"version": 2}, {"count": 3}, {"entries": {}, "count": 0},
    {"entries": {"pc:0x00401000": {"bin": "pc", "va": "0x00402000", "code": "x"}}, "count": 1},
    {"entries": {"pc:0x00401000": {"bin": "pc", "va": "0x00401000", "code": " "}}, "count": 1},
    {"entries": {"bad\nkey": {}}, "count": 1}, {"revisions": ENTRIES}, {"names": {"x": {}}},
    {"descriptions": {"pc:0x00401000": {}}},
])
def test_invalid_or_mixed_batches_are_refused(changes):
    with pytest.raises(ValueError):
        II.batch_manifest(json.dumps({**BUNDLE, **changes}).encode())


def test_duplicate_keys_and_oversized_files_are_refused(monkeypatch):
    with pytest.raises(ValueError, match="duplicate"):
        II.batch_manifest(b'{"count":1,' + DATA[1:])
    monkeypatch.setattr(II, "MAX_BYTES", len(DATA) - 1)
    with pytest.raises(ValueError, match="size"):
        II.batch_manifest(DATA)


@pytest.mark.parametrize("changes", [
    {"state": "closed"}, {"draft": True}, {"title": "Fix a tool"}, {"base": {"ref": "other"}},
    {"changed_files": 2}, {"head": {"sha": "main"}},
])
def test_wrong_pr_is_rejected_before_downloading(github, changes):
    github["pr"].update(changes)
    assert II.main(["--pr", "123"]) == 1
    assert not github["downloads"]


@pytest.mark.parametrize("changes", [
    {"filename": "../batch.json"}, {"filename": "portal/batch.json"}, {"status": "modified"},
    {"status": "renamed"}, {"sha": "../main"},
])
def test_only_one_added_blob_at_the_batch_path(github, changes):
    github["files"][0].update(changes)
    assert II.main(["--pr", "123"]) == 1
    assert not github["downloads"]


def test_multiple_files_even_if_pr_summary_is_stale(github):
    github["files"].append({"filename": "other"})
    assert II.main(["--pr", "123"]) == 1
    assert not github["downloads"]


@pytest.mark.parametrize("body", [
    "", BODY.replace(SHA, "0" * 64), BODY.replace("Matches: 2", "Matches: 1"),
    BODY.replace("00402000", "00403000"), BODY.replace("00402000", "00401000"),
])
def test_every_manifest_field_is_checked(github, body):
    github["pr"]["body"] = body
    assert II.main(["--pr", "123", "--import", "--sha256", SHA]) == 1


def test_pr_change_during_download_stops_import(github):
    github["updated"] = {**github["pr"], "head": {"sha": "c" * 40}}
    assert II.main(["--pr", "123", "--import", "--sha256", SHA]) == 1


def test_preview_and_reviewed_digest_required(github, capsys):
    assert II.main(["--pr", "123"]) == 0
    out = capsys.readouterr().out
    assert f"--pr 123 --sha256 {SHA} --import" in out
    assert "2 matches (1 not matched here yet)" in out
    assert "pc:0x00401000 pc:0x00402000" in out
    assert II.main(["--pr", "123", "--import", "--sha256", "0" * 64]) == 1
    for args in (["--pr", "123", "--import"], ["--pr", "123", "--issue", "12"], ["--sha256", SHA]):
        with pytest.raises(SystemExit, match="2"):
            II.main(args)


def test_reported_batch_is_skipped_by_digest(github, capsys):
    github["comments"].append({"body": f"{II.MARK}{SHA} -->", "author_association": "CONTRIBUTOR"})
    assert II.main(["--pr", "123"]) == 0
    assert "Dry run" in capsys.readouterr().out
    github["comments"].append({"body": f"{II.MARK}{SHA} -->", "author_association": "MEMBER"})
    assert II.main(["--pr", "123", "--import", "--sha256", SHA]) == 0
    assert "imported already" in capsys.readouterr().out
    assert II.main(["--pr", "123", "--again"]) == 0
    assert "Dry run" in capsys.readouterr().out


@pytest.mark.parametrize("outcome", ["accepted", "failed", "incomplete", "error"])
def test_selected_bundle_goes_to_portal_and_reports_results(github, monkeypatch, outcome):
    import submit_matches as SM
    sent, posted = [], []

    def call(base, path, body=None):
        if path == "/api/import-submission":
            sent.append(body["bundle"])
            return {"ok": True, "started": True}
        if path == "/api/import-status":
            if outcome == "incomplete":
                return {"running": False, "added": 1}
            if outcome == "error":
                return {"running": False, "error": "could not verify"}
            failed = [{"symbol": "f", "reason": "relocation not verified"}] if outcome == "failed" else []
            return {"running": False, "added": 1 - len(failed), "already": 1, "failed": failed}
        assert path == "/api/queue?limit=1"
        return {"ok": True}

    monkeypatch.setattr(SM, "call", call)
    monkeypatch.setattr(SM, "check_name", lambda portal, user, pin: user)
    monkeypatch.setattr("builtins.input", lambda prompt: "Maint")
    monkeypatch.setattr("pin_prompt.ask_pin", lambda prompt: "test")
    monkeypatch.setattr(II.time, "sleep", lambda seconds: None)
    monkeypatch.setattr(II, "comment", lambda repo, n, msg: posted.append((n, msg)) or True)
    assert II.main(["--pr", "123", "--import", "--sha256", SHA, "--comment"]) == int(outcome != "accepted")
    assert sent == [BUNDLE]
    if outcome in ("incomplete", "error"):
        assert not posted
        return
    assert len(posted) == 1 and posted[0][0] == 123
    assert f"{II.MARK}{SHA} -->" in posted[0][1]
    assert ("relocation not verified" in posted[0][1]) == (outcome == "failed")
