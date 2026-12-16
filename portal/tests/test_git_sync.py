"""Sync to GitHub: clear answers when the folder isn't a git clone or GitHub has moved on."""
import shutil
import subprocess

import pytest

import conftest  # noqa: F401  (puts tools/ on the path)

pytestmark = pytest.mark.skipif(shutil.which("git") is None, reason="git is not installed")


@pytest.fixture()
def S():
    import importlib, sys
    sys.path.insert(0, str(conftest.PORTAL))
    return importlib.import_module("decomp_portal_server")


def git(cwd, *args):
    return subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True, check=True).stdout


def make_clone(tmp_path):
    hub = tmp_path / "hub.git"
    git(tmp_path, "init", "-q", "--bare", "-b", "main", str(hub))
    work = tmp_path / "work"
    git(tmp_path, "clone", "-q", str(hub), str(work))
    git(work, "config", "user.email", "t@example.invalid")
    git(work, "config", "user.name", "t")
    (work / "reports").mkdir()
    (work / "reports" / "verified_registry.json").write_text("{}\n")
    git(work, "add", "-A")
    git(work, "commit", "-q", "-m", "start")
    git(work, "push", "-q", "-u", "origin", "main")
    return hub, work


def test_a_zip_download_gets_told_how_to_connect(S, tmp_path):
    folder = tmp_path / "scarface_decomp-main"
    (folder / "reports").mkdir(parents=True)
    (folder / "reports" / "verified_registry.json").write_text("{}\n")
    res = S.git_sync("someone", folder)
    assert not res["ok"] and "downloaded as a ZIP" in res["error"] and "CONTRIBUTING" in res["error"]


@pytest.fixture()
def local_main(tmp_path, monkeypatch):
    """Real index and tracking refs. These tests need no push access or local git transport."""
    git(tmp_path, "init", "-q", "-b", "main")
    git(tmp_path, "config", "user.email", "t@example.invalid")
    git(tmp_path, "config", "user.name", "t")
    (tmp_path / "reports").mkdir()
    (tmp_path / "reports/verified_registry.json").write_text('{"entries":{}}')
    git(tmp_path, "add", ".")
    git(tmp_path, "commit", "-qm", "start")
    git(tmp_path, "remote", "add", "origin", str(tmp_path / "offline.git"))
    git(tmp_path, "update-ref", "refs/remotes/origin/main", "HEAD")
    git(tmp_path, "branch", "-u", "origin/main")
    monkeypatch.setenv("SCARFACE_NO_AUTO_UPDATE", "1")
    return tmp_path


def test_feature_branch_or_unrelated_staging_offers_download(S, local_main):
    work = local_main
    (work / "reports/verified_registry.json").write_text('{"entries":{"one":{}}}')
    git(work, "switch", "-qc", "tools/changes")
    res = S.git_sync("owner", work)
    assert not res["ok"] and res["can_export"] and "tools/changes" in res["error"]
    assert not git(work, "diff", "--cached", "--name-only")
    git(work, "switch", "-q", "main")
    (work / "notes.txt").write_text("unfinished")
    git(work, "add", "notes.txt")
    res = S.git_sync("owner", work)
    assert not res["ok"] and "staged" in res["error"]
    assert git(work, "diff", "--cached", "--name-only").strip() == "notes.txt"
    assert git(work, "rev-parse", "HEAD") == git(work, "rev-parse", "origin/main")


def test_generation_failure_stops_before_staging(S, local_main, monkeypatch):
    monkeypatch.setattr(S, "BASE_DIR", local_main)
    monkeypatch.setattr(S, "REGISTRY", {"entries": {"one": {}}})
    monkeypatch.setitem(S.UPDATE, "restart", False)

    def fail():
        raise OSError("website file locked")

    monkeypatch.setattr(S, "save_registry", fail)
    res = S.git_sync("owner", local_main)
    assert not res["ok"] and "website file locked" in res["error"]
    assert not git(local_main, "diff", "--cached", "--name-only")


def test_failed_push_stays_pending_and_retries_without_a_second_commit(S, local_main, monkeypatch):
    work = local_main
    monkeypatch.setattr(S, "_PUBLISHED", {"head": None})
    monkeypatch.setattr(S, "announce_on_discord", lambda: None)
    (work / "reports/verified_registry.json").write_text('{"entries":{"one":{}}}')
    (work / "reports/progress.json").write_text("{}")
    (work / "docs").mkdir()
    (work / "docs/functions.json").write_text("{}")
    pushes = []
    run = subprocess.run

    def send(args, **kwargs):
        if args[:2] != ["git", "push"]:
            return run(args, **kwargs)
        pushes.append(args)
        if len(pushes) == 1:
            return subprocess.CompletedProcess(args, 1, "", "offline")
        git(work, "update-ref", "refs/remotes/origin/main", "HEAD")
        return subprocess.CompletedProcess(args, 0, "", "")

    monkeypatch.setattr(subprocess, "run", send)
    res = S.git_sync("owner", work)
    assert not res["ok"] and "offline" in res["error"]
    assert "one" not in S.published_keys(work)
    assert set(git(work, "diff", "--name-only", "origin/main", "HEAD").splitlines()) == {
        "reports/verified_registry.json", "reports/progress.json", "docs/functions.json"}
    assert S.git_sync("owner", work)["ok"]
    assert "one" in S.published_keys(work)
    assert len(pushes) == 2 and git(work, "rev-list", "--count", "HEAD").strip() == "2"


def test_a_folder_inside_another_repo_is_not_used(S, tmp_path):
    hub, work = make_clone(tmp_path)
    inner = work / "copy"
    inner.mkdir()
    res = S.git_sync("someone", inner)
    assert not res["ok"] and "downloaded as a ZIP" in res["error"]
    assert git(work, "rev-list", "--count", "HEAD").strip() == "1"     # nothing was committed to the outer repo


def test_pushes_new_verified_work(S, tmp_path):
    hub, work = make_clone(tmp_path)
    (work / "reports" / "verified_registry.json").write_text('{"entries": {}}\n')
    res = S.git_sync("someone", work)
    assert res["ok"], res
    assert "synced from portal by someone" in git(hub, "log", "-1", "--format=%s")
    assert S.git_sync("someone", work)["message"].startswith("Nothing new")


def test_github_ahead_is_brought_in_first_then_pushed(S, tmp_path, monkeypatch):
    """Submit updates from GitHub first (portal/tools/self_update.py), keeping what was saved here."""
    monkeypatch.delenv("SCARFACE_NO_AUTO_UPDATE", raising=False)
    hub, work = make_clone(tmp_path)
    other = tmp_path / "other"
    git(tmp_path, "clone", "-q", str(hub), str(other))
    git(other, "config", "user.email", "o@example.invalid")
    git(other, "config", "user.name", "o")
    (other / "README.md").write_text("someone else's change\n")
    (other / "reports" / "verified_registry.json").write_text('{"entries": {"theirs": 2}}\n')
    git(other, "add", "-A")
    git(other, "commit", "-q", "-m", "other")
    git(other, "push", "-q")
    (work / "reports" / "verified_registry.json").write_text('{"entries": {"x": 1}}\n')
    res = S.git_sync("someone", work)
    assert res["ok"], res
    import json
    pushed = json.loads(git(hub, "show", "HEAD:reports/verified_registry.json"))
    assert pushed["entries"] == {"theirs": 2, "x": 1}
    assert git(hub, "show", "HEAD:README.md") == "someone else's change\n"


def test_commits_github_lacks_still_say_pull_first(S, tmp_path, monkeypatch):
    monkeypatch.delenv("SCARFACE_NO_AUTO_UPDATE", raising=False)
    hub, work = make_clone(tmp_path)
    other = tmp_path / "other"
    git(tmp_path, "clone", "-q", str(hub), str(other))
    git(other, "config", "user.email", "o@example.invalid")
    git(other, "config", "user.name", "o")
    (other / "README.md").write_text("someone else's change\n")
    git(other, "add", "-A")
    git(other, "commit", "-q", "-m", "other")
    git(other, "push", "-q")
    (work / "notes.md").write_text("a commit of my own\n")
    git(work, "add", "-A")
    git(work, "commit", "-q", "-m", "mine")
    (work / "reports" / "verified_registry.json").write_text('{"entries": {"x": 1}}\n')
    res = S.git_sync("someone", work)
    assert not res["ok"] and "git pull" in res["error"]
