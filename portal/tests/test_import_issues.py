"""portal/scripts/import_issues.py: submission files attached to GitHub issues, imported through the portal's
own route. No network: GitHub and the portal are stood in for."""
import json

import pytest

import import_issues as II

BUNDLE = {"format": II.FORMAT, "submitted_by": "xRostro",
          "entries": {"pc:0x00401000": {"code": "int f(){return 0;}"}, "pc:0x00402000": {"code": "x"}},
          "descriptions": {"pc:0x00403000": {"what": "A thing."}}}
DATA = json.dumps(BUNDLE).encode()
URL = "https://github.com/user-attachments/files/36296551/scarface-submission-xRostro-2026-12-13-1755.json"
ISSUE = {"number": 401, "title": "Submission: 39 new matches from xRostro", "user": {"login": "xRostro"},
         "body": f"**Includes the 10 from earlier**\n[scarface-submission.json]({URL})\nAttach the file here."}


def test_only_json_attachments_on_githubs_own_address_are_taken():
    text = (f"[a]({URL}) and again {URL}\n"
            "https://github.com/scarface-decomp/scarface_decomp/files/123/old-form.json\n"
            "https://evil.example/files/1/x.json https://github.com/user-attachments/files/9/run.exe "
            "https://github.com/user-attachments/assets/abc/picture.png")
    assert II.attachments(text) == [URL, "https://github.com/scarface-decomp/scarface_decomp/files/123/old-form.json"]
    assert II.attachments("") == [] and II.attachments(None) == []


def test_a_file_must_be_a_portal_submission():
    assert II.read_bundle(DATA) == (BUNDLE, "")
    assert II.read_bundle(b"\xff\xfe")[0] is None
    assert II.read_bundle(b"[1, 2]")[1] == "not a submission from the Scarface portal"
    assert II.read_bundle(json.dumps({"format": "other"}).encode())[0] is None
    assert II.read_bundle(json.dumps({"format": II.FORMAT, "entries": [1]}).encode())[0] is None


def test_the_summary_counts_what_is_new_here():
    info = II.summary(BUNDLE, {"pc:0x00401000": {}})
    assert info == {"submitted_by": "xRostro", "matches": 2, "already": 1, "new": 1, "descriptions": 1, "names": 0,
                    "revisions": 0}


def test_a_download_larger_than_the_cap_is_refused(monkeypatch):
    class R:
        def __init__(self, data):
            self.data = data
        def __enter__(self):
            return self
        def __exit__(self, *a):
            return False
        def read(self, n):
            return self.data[:n]
    monkeypatch.setattr(II.urllib.request, "urlopen", lambda req, timeout: R(b"x" * 20))
    assert II._get("https://example.invalid/a", limit=20) == b"x" * 20
    with pytest.raises(ValueError):
        II._get("https://example.invalid/a", limit=10)


def fake_github(monkeypatch, comments=()):
    def api(path):
        if path.startswith(f"repos/{II.REPO}/issues?"):
            return [ISSUE, {"number": 398, "title": "Descriptions", "pull_request": {}},
                    {"number": 399, "title": "Ideas to speed up matching", "body": URL}] if "page=1" in path else []
        if path.endswith("/comments?per_page=100&page=1"):
            return [{"body": b} for b in comments]
        if path == f"repos/{II.REPO}/issues/401":
            return ISSUE
        return []
    monkeypatch.setattr(II, "api", api)
    got = []
    monkeypatch.setattr(II, "_get", lambda url, limit=II.MAX_BYTES, accept="": got.append(url) or DATA)
    return got


def test_only_open_submission_issues_are_read(monkeypatch):
    fake_github(monkeypatch)
    assert [i["number"] for i in II.submission_issues()] == [401]
    assert [i["number"] for i in II.submission_issues(only=401)] == [401]


def test_a_dry_run_downloads_and_lists_but_imports_nothing(monkeypatch, capsys):
    got = fake_github(monkeypatch)
    monkeypatch.setattr(II, "local_registry", lambda: {})
    monkeypatch.setattr(II, "run_import", lambda *a, **k: pytest.fail("a dry run must not import"))
    assert II.main([]) == 0
    out = capsys.readouterr().out
    assert got == [URL] and "from xRostro, 2 matches (2 not matched here yet)" in out and "Dry run: 1 file(s)" in out


def test_a_file_already_reported_on_is_skipped(monkeypatch, capsys):
    import hashlib
    fake_github(monkeypatch, comments=[f"done\n{II.MARK}{hashlib.sha256(DATA).hexdigest()} -->"])
    monkeypatch.setattr(II, "local_registry", lambda: {})
    assert II.main([]) == 0
    assert "imported already" in capsys.readouterr().out


@pytest.mark.parametrize("failed", [True, False])
def test_import_comments_with_fingerprint_only_for_complete_files(monkeypatch, capsys, failed):
    import hashlib
    import submit_matches as SM
    fake_github(monkeypatch)
    monkeypatch.setattr(II, "local_registry", lambda: {})
    sent, statuses = [], iter([{"running": True, "done": 1, "total": 2},
                               {"running": False, "done": 2, "total": 2, "added": 1, "already": int(not failed),
                                "failed": [{"symbol": "sub_00402000", "reason": "40 of 60 bytes match"}] if failed else []}])

    def call(base, path, body=None):
        if path == "/api/import-submission":
            sent.append(body)
            return {"ok": True, "started": True}
        if path == "/api/import-status":
            return next(statuses)
        return {"ok": True}
    monkeypatch.setattr(SM, "call", call)
    monkeypatch.setattr(SM, "check_name", lambda portal, user, pin: user)
    monkeypatch.setattr("pin_prompt.ask_pin", lambda prompt="": "secret-pin")
    monkeypatch.setattr("builtins.input", lambda prompt="": "RRutherrfordd (Founder)")
    monkeypatch.setattr(II.time, "sleep", lambda s: None)
    posted = []
    monkeypatch.setattr(II, "comment", lambda repo, n, body: posted.append((n, body)) or True)
    assert II.main(["--import", "--comment"]) == int(failed)
    assert sent == [{"user": "RRutherrfordd (Founder)", "pin": "secret-pin", "bundle": BUNDLE}]
    out = capsys.readouterr().out
    if failed:
        assert not posted and "40 of 60 bytes match" in out and II.MARK not in out
    else:
        n, body = posted[0]
        assert n == 401 and "**1** of 2 matches added" in body
        assert body.endswith(f"{II.MARK}{hashlib.sha256(DATA).hexdigest()} -->")
    assert "secret-pin" not in out and "1 match(es) added. Press Submit your work" in out


def test_the_report_says_when_the_portal_turned_the_file_down():
    assert II.report({"error": "Only maintainers can import submissions."}, {"matches": 3}).startswith(
        "The file could not be imported: Only maintainers")


class _Reply:
    def __init__(self, data=b"[]"):
        self.data = data

    def __enter__(self):
        return self

    def __exit__(self, *a):
        return False

    def read(self, n):
        return self.data[:n]


def test_the_token_goes_to_githubs_api_only_and_a_stale_one_is_dropped(monkeypatch):
    import urllib.error
    monkeypatch.setattr(II, "github_token", lambda: "tok")
    seen = []

    def urlopen(req, timeout):
        auth = req.headers.get("Authorization")
        seen.append((req.full_url, auth))
        if auth and "stale" in req.full_url:
            raise urllib.error.HTTPError(req.full_url, 401, "Bad credentials", {}, None)
        return _Reply()
    monkeypatch.setattr(II.urllib.request, "urlopen", urlopen)
    II._get(URL)
    II._get("https://api.github.com/repos/x/y/issues")
    assert II._get("https://api.github.com/stale") == b"[]"
    assert seen == [(URL, None), ("https://api.github.com/repos/x/y/issues", "Bearer tok"),
                    ("https://api.github.com/stale", "Bearer tok"), ("https://api.github.com/stale", None)]


def test_the_token_comes_from_the_environment_or_the_gh_sign_in(monkeypatch):
    monkeypatch.delenv("GITHUB_TOKEN", raising=False)
    monkeypatch.setenv("GH_TOKEN", "from-env")
    assert II.github_token() == "from-env"
    monkeypatch.delenv("GH_TOKEN")
    monkeypatch.setattr(II, "_TOKEN", {"value": None, "at": 0.0})
    monkeypatch.setattr(II.shutil, "which", lambda name: "/usr/bin/gh")
    ran = []
    monkeypatch.setattr(II.subprocess, "run", lambda cmd, **kw: ran.append(cmd) or
                        type("P", (), {"returncode": 0, "stdout": "gho_abc\n"})())
    assert II.github_token() == "gho_abc" and II.github_token() == "gho_abc" and len(ran) == 1   # asked once
    assert ran[0][1:] == ["auth", "token"]
    monkeypatch.setattr(II, "_TOKEN", {"value": None, "at": 0.0})
    monkeypatch.setattr(II.shutil, "which", lambda name: None)
    assert II.github_token() == ""


def test_comment_and_close_are_signed_in_writes(monkeypatch):
    sent = []

    def urlopen(req, timeout):
        sent.append((req.get_method(), req.full_url, req.headers.get("Authorization"), json.loads(req.data)))
        return _Reply(b"{}")
    monkeypatch.setattr(II.urllib.request, "urlopen", urlopen)
    II.post_comment("o/r", 401, "hello", "tok")
    II.close_issue("o/r", 401, "tok")
    assert sent == [("POST", "https://api.github.com/repos/o/r/issues/401/comments", "Bearer tok", {"body": "hello"}),
                    ("PATCH", "https://api.github.com/repos/o/r/issues/401", "Bearer tok",
                     {"state": "closed", "state_reason": "completed"})]
