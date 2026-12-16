"""The dashboard's Import of the submissions waiting in the GitHub issues (decomp_portal_server.github_import,
reusing portal/scripts/import_issues.py). No network: GitHub, the compiler and the disk are stood in for."""
import hashlib
import importlib
import json
import sys

import pytest

import conftest
import import_issues as II

REPO = "example-org/scarface_decomp"


@pytest.fixture(scope="module")
def S():
    sys.path.insert(0, str(conftest.PORTAL))
    return importlib.import_module("decomp_portal_server")


def task(va, status="UNCLAIMED"):
    return {"id": f"xb_{va:08X}", "bin": "xb", "fva_int": va, "va": f"0x{va:08X}", "symbol": f"sub_{va:08X}",
            "status": status, "size": 4, "flags": "/O2", "lookalike_group": ""}


def url(n):
    return f"https://github.com/user-attachments/files/{n}/scarface-submission-{n}.json"


class GitHub:
    """Issues, their comments and their attachments, as GitHub's API gives them; records what is written."""

    def __init__(self, issues, files, comments=None):
        self.issues, self.files, self.comments = issues, files, comments or {}
        self.reads, self.writes = [], []

    def api(self, path):
        self.reads.append(path)
        if path.startswith(f"repos/{REPO}/issues?"):
            return list(self.issues) if "page=1" in path else []
        if "/comments?" in path:
            n = int(path.split("/issues/")[1].split("/")[0])
            return [{"body": b} for b in self.comments.get(n, [])] if "page=1" in path else []
        raise AssertionError(path)

    def get(self, u, limit=II.MAX_BYTES, accept=""):
        if u not in self.files:
            raise OSError("404")
        return self.files[u]

    def write(self, method, path, body, token):
        assert token == "tok"
        self.writes.append((method, path, body))
        return {}


def issue(n, links, comments=0, title=None):
    return {"number": n, "title": title or f"Submission: from Cy {n}", "user": {"login": "Cy"},
            "html_url": f"https://github.com/{REPO}/issues/{n}", "comments": comments,
            "body": "\n".join(f"[file]({u})" for u in links)}


@pytest.fixture
def portal(S, monkeypatch):
    """A maintainer's portal with one matched and two open functions; the compiler matches code saying "good"."""
    a, c, d = task(0x1000, "VERIFIED"), task(0x3000), task(0x4000)
    reg = {"entries": {S.task_key(a): {"bin": "xb", "va": a["va"], "size": 4, "symbol": a["symbol"], "code": "int a();",
                                       "verified_by": "Bo"}}}
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "ALL_TASKS", [a, c, d])
    for name in ("save_overlay", "save_registry", "append_audit"):
        monkeypatch.setattr(S, name, lambda *a, **k: None)
    monkeypatch.setattr(S, "queue_port", lambda *a, **k: 0)
    monkeypatch.setattr(S, "run_verify", lambda t, code: {"ok": True, "verified": "good" in code, "total_bytes": 4,
                                                          "matched_bytes": 4 if "good" in code else 2, "flags": "/O2"})
    monkeypatch.setattr(S.MV, "find_msvc71_bin", lambda: "cl")
    monkeypatch.setattr(S, "REPO_URL", f"https://github.com/{REPO}")
    monkeypatch.setattr(S, "MAINTAINERS", {"Maint"})
    monkeypatch.setattr(S, "GH_IMPORT", {"running": False})
    monkeypatch.setattr(S, "IMPORT_STATUS", {"running": False})
    monkeypatch.setitem(S.UPDATE, "running", False)
    return reg, (a, c, d)


def bundle(S, entries):
    return json.dumps({"format": S.SUBMISSION_FORMAT, "submitted_by": "Cy", "entries": entries}).encode()


def use(monkeypatch, gh, token="tok"):
    monkeypatch.setattr(II, "api", gh.api)
    monkeypatch.setattr(II, "_get", gh.get)
    monkeypatch.setattr(II, "api_write", gh.write)
    monkeypatch.setattr(II, "github_token", lambda: token)


# --------------------------------------------------------------------------- the count on the dashboard

def test_waiting_counts_issues_with_a_file_not_reported_on(monkeypatch):
    sha = "ab" * 32
    gh = GitHub([issue(401, [url(1)]),                                       # no comments: not even asked
                 issue(402, [url(2)], comments=1),                             # reported on: not waiting
                 issue(403, [url(3), url(4)], comments=1),                     # one of two reported on
                 issue(404, []),                                               # no file
                 issue(405, [url(5)], title="Ideas to speed up matching"),     # not a submission
                 dict(issue(406, [url(6)]), pull_request={})],
                {}, comments={402: [f"done {II.MARK}{sha} -->"], 403: [f"{II.MARK}{sha} -->"]})
    use(monkeypatch, gh)
    got = II.waiting(REPO)
    assert [(i["number"], i["files"], i["user"]) for i in got] == [(401, 1, "Cy"), (403, 1, "Cy")]
    assert not any("/401/comments" in r for r in gh.reads)


def test_the_count_is_cached_and_hidden_when_github_does_not_answer(S, monkeypatch):
    monkeypatch.setattr(S, "GH_WATCH", dict(S.GH_WATCH))
    monkeypatch.setattr(II, "github_token", lambda: "")
    monkeypatch.setattr(II, "waiting", lambda repo: [{"number": 7, "title": "Submission", "user": "Cy", "url": "u",
                                                     "files": 1}])
    st = S.check_github_submissions()
    assert (st["available"], st["waiting"], st["can_comment"], st["checking"]) == (True, 1, False, False)
    assert st["checked"] > 0 and S.github_submissions()["waiting"] == 1

    def down(repo):
        raise OSError("Network is unreachable")
    monkeypatch.setattr(II, "waiting", down)
    st = S.check_github_submissions()
    assert (st["available"], st["waiting"], st["issues"]) == (False, 0, [])


def test_the_checker_is_not_started_while_turned_off(S, monkeypatch):
    monkeypatch.setattr(S, "_GH_WATCHER", [])
    monkeypatch.setenv("SCARFACE_GITHUB_ISSUES", "off")
    S.watch_github_submissions()
    assert S._GH_WATCHER == []


# --------------------------------------------------------------------------- who may press Import

class H:
    def __init__(self, user):
        self.user, self.answers = user, []

    def _auth(self, body):
        if body.get("pin") != "1234":
            self.answers.append(({"ok": False, "error": "locked with a different PIN"}, 403))
            return None
        return self.user

    def _json(self, obj, code=200):
        self.answers.append((obj, code))


def test_only_a_signed_in_maintainer_can_import(S, portal, monkeypatch):
    started = []
    monkeypatch.setattr(S, "start_github_import", lambda user, report: started.append((user, report)) or {"ok": True, "started": True})
    h = H("Bob")
    S.Handler.post_github_import(h, {"user": "Bob", "pin": "1234"})
    assert h.answers[-1] == ({"ok": False, "error": "Only maintainers can import submissions."}, 403)
    h = H("Maint")
    S.Handler.post_github_import(h, {"user": "Maint", "pin": "nope"})
    assert h.answers[-1][1] == 403
    assert not started
    S.Handler.post_github_import(h, {"user": "Maint", "pin": "1234"})       # the page's own session: no new PIN
    assert h.answers[-1] == ({"ok": True, "started": True}, 200) and started == [("Maint", False)]
    S.Handler.post_github_import(h, {"pin": "1234", "report": True})
    assert started[-1] == ("Maint", True)


def test_no_import_while_the_portal_updates_itself_and_no_update_while_importing(S, portal, monkeypatch):
    monkeypatch.setattr(S.threading, "Thread", lambda **kw: pytest.fail("nothing may start"))
    monkeypatch.setitem(S.UPDATE, "running", True)
    res = S.start_github_import("Maint")
    assert not res["ok"] and "updating from GitHub" in res["error"] and not S.GH_IMPORT["running"]
    h = H("Maint")
    S.Handler.post_import(h, {"pin": "1234", "bundle": {"format": S.SUBMISSION_FORMAT, "entries": {}}})
    assert h.answers[-1][1] == 409 and "updating" in h.answers[-1][0]["error"]
    monkeypatch.setitem(S.UPDATE, "running", False)

    S.GH_IMPORT["running"] = True
    monkeypatch.setattr(S, "BASE_DIR", S.BASE_DIR)
    monkeypatch.setattr(S.SU, "update", lambda *a, **k: pytest.fail("no update during an import"))
    res = S.apply_update()
    assert not res["ok"] and "submission is being imported" in res["message"]
    assert "already being imported" in S.start_github_import("Maint")["error"]


# --------------------------------------------------------------------------- the import itself

def test_import_compiles_comments_closes_and_skips_what_was_reported(S, portal, monkeypatch):
    reg, (a, c, d) = portal
    new = bundle(S, {S.task_key(a): {"code": "good a"}, S.task_key(c): {"code": "good c", "verified_by": "Cy"},
                     S.task_key(d): {"code": "bad d"}})
    old = bundle(S, {S.task_key(c): {"code": "good c"}})
    gh = GitHub([issue(401, [url(1)]), issue(402, [url(2)], comments=1), issue(403, [url(3)])],
                {url(1): new, url(2): old, url(3): b"<html>not json</html>"},
                comments={402: [f"{II.MARK}{hashlib.sha256(old).hexdigest()} -->"]})
    use(monkeypatch, gh)
    imported = []
    real = S.import_submission
    monkeypatch.setattr(S, "import_submission", lambda b, user: imported.append(user) or real(b, user))
    st = S.github_import("Maint", report=True)
    assert not st["running"] and not st["error"] and st["added"] == 1 and imported == ["Maint"]
    assert reg["entries"][S.task_key(c)]["verified_by"] == "Cy" and S.task_key(d) not in reg["entries"]
    r401, r402, r403 = st["results"]
    f = r401["files"][0]
    assert (f["status"], f["added"], f["already"], f["failed"], f["finished"]) == ("imported", 1, 1, 1, False)
    assert f["failures"][0]["symbol"] == "sub_00004000" and f["failures"][0]["reason"]
    assert not gh.writes and not r401["closed"] and r402["files"][0]["status"] == "done" and not r402["closed"]
    assert r403["files"][0]["status"] == "bad" and not r403["closed"]        # a person looks at that one
    # Retry the corrected file. Preserve Cy's successful contribution from the first run.
    new = bundle(S, {S.task_key(c): {"code": "good c"}, S.task_key(d): {"code": "good d"}})
    gh.files[url(1)] = new
    S.GH_IMPORT.clear()
    assert S.github_import("Maint", report=True)["results"][0]["closed"]
    assert reg["entries"][S.task_key(c)]["verified_by"] == "Cy"
    (m1, p1, body), (m2, p2, close) = gh.writes
    assert (m1, p1) == ("POST", f"repos/{REPO}/issues/401/comments")
    assert "**1** of 2 matches added" in body["body"] and "1 were already matched" in body["body"]
    assert body["body"].endswith(f"{II.MARK}{hashlib.sha256(new).hexdigest()} -->")
    assert (m2, p2, close["state"]) == ("PATCH", f"repos/{REPO}/issues/401", "closed")


def test_refresh_requires_a_maintainer_and_returns_every_waiting_issue(S, portal, monkeypatch):
    monkeypatch.setattr(S, "GH_WATCH", dict(S.GH_WATCH, checking=False))
    monkeypatch.setattr(II, "github_token", lambda: "")
    calls = []
    monkeypatch.setattr(II, "waiting", lambda repo: calls.append(repo) or [{"number": i} for i in range(75)])
    h = H("Bob")
    S.Handler.post_github_refresh(h, {"pin": "1234"})
    assert h.answers[-1][1] == 403 and not calls
    h = H("Maint")
    monkeypatch.setenv("SCARFACE_GITHUB_ISSUES", "off")
    S.Handler.post_github_refresh(h, {"pin": "1234"})
    assert h.answers[-1][0]["off"] and not calls
    monkeypatch.setenv("SCARFACE_GITHUB_ISSUES", "on")
    S.Handler.post_github_refresh(h, {"pin": "1234"})
    out = h.answers[-1][0]
    assert calls == [REPO] and out["waiting"] == len(out["issues"]) == 75 and out["ok"]


@pytest.mark.parametrize("token", ["", "tok"])
def test_local_import_never_posts_and_gives_the_comment_to_paste(S, portal, monkeypatch, token):
    reg, (a, c, d) = portal
    data = bundle(S, {S.task_key(c): {"code": "good c"}})
    gh = GitHub([issue(401, [url(1)])], {url(1): data})
    use(monkeypatch, gh, token=token)
    st = S.github_import("Maint")
    f = st["results"][0]["files"][0]
    assert not st["can_comment"] and not gh.writes and not st["results"][0]["closed"]
    assert f["comment"].endswith(f"{II.MARK}{hashlib.sha256(data).hexdigest()} -->") and S.task_key(c) in reg["entries"]


def test_a_comment_github_refuses_is_kept_and_the_issue_stays_open(S, portal, monkeypatch):
    reg, (a, c, d) = portal
    gh = GitHub([issue(401, [url(1)])], {url(1): bundle(S, {S.task_key(c): {"code": "good c"}})})
    use(monkeypatch, gh)

    def refuse(method, path, body, token):
        raise OSError("HTTP Error 403: Resource not accessible by integration")
    monkeypatch.setattr(II, "api_write", refuse)
    r = S.github_import("Maint", report=True)["results"][0]
    assert "didn't take the comment" in r["files"][0]["comment_error"] and r["files"][0]["comment"] and not r["closed"]


def test_no_compiler_means_nothing_is_imported_or_closed(S, portal, monkeypatch):
    reg, (a, c, d) = portal
    monkeypatch.setattr(S.MV, "find_msvc71_bin", lambda: None)
    gh = GitHub([issue(401, [url(1)])], {url(1): bundle(S, {S.task_key(c): {"code": "good c"}})})
    use(monkeypatch, gh)
    monkeypatch.setattr(S, "import_submission", lambda *a: pytest.fail("nothing to compile with"))
    r = S.github_import("Maint")["results"][0]
    assert r["files"][0]["status"] == "error" and "compiler" in r["files"][0]["why"] and not gh.writes


def test_github_going_away_mid_import_is_reported(S, portal, monkeypatch):
    def down(path):
        raise OSError("Network is unreachable")
    use(monkeypatch, GitHub([], {}))
    monkeypatch.setattr(II, "api", down)
    st = S.github_import("Maint")
    assert not st["running"] and "unreachable" in st["error"]


def test_the_page_sees_the_import_and_the_file_being_compiled(S, portal, monkeypatch):
    S.GH_IMPORT.update(running=True, phase="Compiling", issues_total=2, issues_done=0)
    S.IMPORT_STATUS.update(running=True, done=3, total=9, added=2, already=1)
    st = S.github_import_status()
    assert st["file"] == {"done": 3, "total": 9, "added": 2, "already": 1} and st["issues_total"] == 2
