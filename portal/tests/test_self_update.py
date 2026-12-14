"""Updating from GitHub without losing anything saved here (portal/tools/self_update.py)."""
import json
import shutil
import subprocess
import sys

import pytest

import conftest  # noqa: F401  (puts tools/ and scripts/ on the path)
import self_update as SU

needs_git = pytest.mark.skipif(shutil.which("git") is None, reason="git is not installed")

REG = "reports/verified_registry.json"
NAMES = "reports/names.json"
AUDIT = "reports/decomp_audit_log.json"


def entry(va, by="someone", code="int f(){return 0;}"):
    return {"bin": "pc", "va": va, "size": 4, "verified_by": by, "code": code}


# --------------------------------------------------------------------------- #
# Merging
# --------------------------------------------------------------------------- #

def test_registry_merge_keeps_both_sides_new_matches():
    base = {"schema": "s", "entries": {"pc:0x1": entry("0x1")}}
    ours = {"schema": "s", "entries": {"pc:0x1": entry("0x1"), "pc:0x2": entry("0x2", "me")}}
    theirs = {"schema": "s", "entries": {"pc:0x1": entry("0x1"), "pc:0x3": entry("0x3", "them")}}
    c = []
    out = SU.merge_registry(base, ours, theirs, c)
    assert set(out["entries"]) == {"pc:0x1", "pc:0x2", "pc:0x3"} and c == []


def test_registry_merge_takes_one_sided_changes_and_githubs_on_a_clash():
    base = {"entries": {"a": entry("0xA"), "b": entry("0xB"), "c": entry("0xC")}}
    ours = {"entries": {"a": dict(entry("0xA"), what="mine"), "b": entry("0xB"), "c": dict(entry("0xC"), what="here")}}
    theirs = {"entries": {"a": entry("0xA"), "b": dict(entry("0xB"), what="theirs"), "c": dict(entry("0xC"), what="there")}}
    c = []
    out = SU.merge_registry(base, ours, theirs, c)
    assert out["entries"]["a"]["what"] == "mine"            # changed here only
    assert out["entries"]["b"]["what"] == "theirs"          # changed on GitHub only
    assert out["entries"]["c"]["what"] == "there"           # both: GitHub's, and listed
    assert c == ["entries/c"]


def test_an_entry_is_taken_whole_not_field_by_field():
    base = {"entries": {"a": {"x": 1, "y": 1}}}
    ours = {"entries": {"a": {"x": 2, "y": 1}}}
    theirs = {"entries": {"a": {"x": 1, "y": 2}}}
    c = []
    assert SU.merge_registry(base, ours, theirs, c)["entries"]["a"] == {"x": 1, "y": 2} and c == ["entries/a"]


def test_deletions_follow_the_side_that_deleted():
    base = {"entries": {"a": 1, "b": 2}}
    ours = {"entries": {"b": 2}}                 # a removed here
    theirs = {"entries": {"a": 1}}               # b removed on GitHub
    assert SU.merge_registry(base, ours, theirs, [])["entries"] == {}


def test_names_merge_by_name():
    base = {"schema": "n", "names": {"pc:0x1": {"name": "A"}}, "members": {}}
    ours = {"schema": "n", "names": {"pc:0x1": {"name": "A"}, "pc:0x2": {"name": "Mine"}}, "members": {}}
    theirs = {"schema": "n", "names": {"pc:0x1": {"name": "A"}, "pc:0x3": {"name": "Theirs"}}, "members": {"K": {}}}
    out = SU.merge_names(base, ours, theirs, [])
    assert set(out["names"]) == {"pc:0x1", "pc:0x2", "pc:0x3"} and out["members"] == {"K": {}}


def test_audit_log_keeps_entries_from_here_newest_first():
    old = {"time": "2026-12-01 10:00:00", "action": "VERIFIED", "symbol": "old"}
    mine = {"time": "2026-12-03 10:00:00", "action": "VERIFIED", "symbol": "mine"}
    theirs_new = {"time": "2026-12-02 10:00:00", "action": "VERIFIED", "symbol": "theirs"}
    out = SU.merge_audit([old], [mine, old], [theirs_new, old], [])
    assert [e["symbol"] for e in out] == ["mine", "theirs", "old"]
    assert len(SU.merge_audit([], [dict(mine, n=i) for i in range(300)], [], [])) == SU.AUDIT_KEEP


def test_readme_status_block_only():
    a = b"# Title\n<!-- STATUS:START -->\n1 match\n<!-- STATUS:END -->\nMore text\n"
    assert SU._readme_only_status(a, a.replace(b"1 match", b"9 matches"))
    assert not SU._readme_only_status(a, a.replace(b"More text", b"My own edit"))


def test_readme_status_block_is_found_as_the_portal_really_writes_it():
    """The updater once looked for <!-- STATUS:START --> while the portal writes a lower-case marker with a
    note inside it, so a README changed only by recording a match stopped the update (issue #399)."""
    import registry_outputs as RO
    a = f"# Title\n{RO.STATUS_START}\n19,146 of 23,819\n{RO.STATUS_END}\nMore text\n".encode()
    assert SU._readme_only_status(a, a.replace(b"19,146", b"19,152"))
    assert not SU._readme_only_status(a, a.replace(b"More text", b"My own edit"))
    assert not SU._readme_only_status(a, a.replace(b"# Title", b"# My title").replace(b"19,146", b"19,152"))
    assert not SU._readme_only_status(b"# Title\nno block here\n", b"# Title\nno block at all\n")


def test_the_repository_readme_has_a_status_block_the_updater_recognises():
    from conftest import ROOT
    text = (ROOT / "README.md").read_text(encoding="utf-8")
    start = SU.STATUS_START.search(text)
    assert start and SU.STATUS_END.search(text, start.end())


# --------------------------------------------------------------------------- #
# A folder that updates from another
# --------------------------------------------------------------------------- #

def git(cwd, *args):
    return subprocess.run(["git", *args], cwd=cwd, capture_output=True, text=True, check=True).stdout


def write(folder, rel, obj):
    p = folder / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(obj if isinstance(obj, str) else json.dumps(obj, indent=2), encoding="utf-8")


def read(folder, rel):
    return json.loads((folder / rel).read_text(encoding="utf-8"))


def commit_push(folder, msg):
    git(folder, "add", "-A")
    git(folder, "commit", "-q", "-m", msg)
    git(folder, "push", "-q")


def clone(tmp_path, hub, name):
    work = tmp_path / name
    git(tmp_path, "clone", "-q", str(hub), str(work))
    git(work, "config", "user.email", f"{name}@example.invalid")
    git(work, "config", "user.name", name)
    return work


@pytest.fixture()
def pair(tmp_path, monkeypatch):
    """GitHub (a bare repository), the maintainer's folder that pushes to it, and a contributor's folder."""
    monkeypatch.delenv("SCARFACE_NO_AUTO_UPDATE", raising=False)
    hub = tmp_path / "hub.git"
    git(tmp_path, "init", "-q", "--bare", "-b", "main", str(hub))
    up = clone(tmp_path, hub, "maintainer")
    write(up, REG, {"schema": "s", "entries": {"pc:0x1": entry("0x1")}})
    write(up, NAMES, {"schema": "n", "names": {}, "members": {}, "data": {}})
    write(up, AUDIT, [{"time": "2026-12-01 10:00:00", "action": "VERIFIED", "symbol": "sub_1"}])
    write(up, "reconstructed_src/pc/A.cpp", "// 1 match\n")
    write(up, "README.md", "# Project\n<!-- STATUS:START -->\n1 match\n<!-- STATUS:END -->\nAbout.\n")
    write(up, "docs/notes.md", "notes\n")
    write(up, "reports/to_submit/pc_00000002.cpp", "// waiting\n")
    write(up, ".gitignore", "portal/private/\n")
    git(up, "add", "-A")
    git(up, "commit", "-q", "-m", "start")
    git(up, "push", "-q", "-u", "origin", "main")
    me = clone(tmp_path, hub, "contributor")
    return hub, up, me


def maintainer_adds_a_match(up, key="pc:0x3", portal_change=False):
    reg = read(up, REG)
    reg["entries"][key] = entry(key.split(":")[1], "them")
    write(up, REG, reg)
    write(up, "reconstructed_src/pc/A.cpp", "// 2 matches\n")
    write(up, "README.md", "# Project\n<!-- STATUS:START -->\n2 matches\n<!-- STATUS:END -->\nAbout.\n")
    if portal_change:
        write(up, "portal/tools/thing.py", "X = 2\n")
    commit_push(up, "new match")


@needs_git
def test_matched_upstream_lists_what_github_has_and_this_folder_has_not(pair):
    hub, up, me = pair
    assert SU.matched_upstream(me) == {}
    maintainer_adds_a_match(up, "pc:0x3")
    assert SU.status(me)["state"] == "behind"                 # the fetch
    assert SU.matched_upstream(me) == {"pc:0x3": "them"}
    assert SU.update(me)["ok"]
    assert SU.matched_upstream(me) == {}                      # brought in: nothing is ahead any more


@needs_git
def test_up_to_date_does_nothing(pair):
    hub, up, me = pair
    assert SU.status(me)["state"] == "current"
    res = SU.update(me)
    assert res["ok"] and not res["updated"]


@needs_git
def test_clean_folder_moves_forward(pair):
    hub, up, me = pair
    maintainer_adds_a_match(up)
    st = SU.status(me)
    assert st["state"] == "behind" and st["behind"] == 1 and st["new_matches"] == 1
    res = SU.update(me)
    assert res["ok"] and res["updated"], res
    assert "pc:0x3" in read(me, REG)["entries"]
    assert git(me, "rev-parse", "HEAD") == git(up, "rev-parse", "HEAD")


@needs_git
def test_work_saved_here_survives_the_update(pair):
    hub, up, me = pair
    # the contributor matched a function, named one, and the portal rewrote its files: none of it on GitHub yet
    reg = read(me, REG)
    reg["entries"]["pc:0x2"] = entry("0x2", "me")
    write(me, REG, reg)
    write(me, NAMES, {"schema": "n", "names": {"pc:0x9": {"name": "Mine"}}, "members": {}, "data": {}})
    log = read(me, AUDIT)
    write(me, AUDIT, [{"time": "2026-12-05 10:00:00", "action": "VERIFIED", "symbol": "sub_2"}] + log)
    write(me, "reconstructed_src/pc/A.cpp", "// 1 match + mine\n")
    write(me, "reconstructed_src/pc/New.cpp", "// a file the portal made here\n")     # untracked
    write(me, "README.md", "# Project\n<!-- STATUS:START -->\n2 matches (mine)\n<!-- STATUS:END -->\nAbout.\n")
    (me / "reports/to_submit/pc_00000002.cpp").unlink()                               # recorded and removed

    maintainer_adds_a_match(up)
    write(up, "reconstructed_src/pc/New.cpp", "// GitHub's\n")
    (up / "reports/to_submit/pc_00000002.cpp").unlink()
    write(up, AUDIT, [{"time": "2026-12-04 10:00:00", "action": "VERIFIED", "symbol": "sub_3"}] + read(up, AUDIT))
    commit_push(up, "more")

    res = SU.update(me)
    assert res["ok"] and res["updated"], res
    assert res["regenerate"] and res["backup"]
    entries = read(me, REG)["entries"]
    assert {"pc:0x1", "pc:0x2", "pc:0x3"} <= set(entries) and entries["pc:0x2"]["verified_by"] == "me"
    assert "pc:0x9" in read(me, NAMES)["names"]
    assert [e["symbol"] for e in read(me, AUDIT)] == ["sub_2", "sub_3", "sub_1"]
    assert (me / "reconstructed_src/pc/A.cpp").read_text() == "// 2 matches\n"      # GitHub's, written again later
    assert (me / "reconstructed_src/pc/New.cpp").read_text() == "// GitHub's\n"
    assert not (me / "reports/to_submit/pc_00000002.cpp").exists()
    assert git(me, "rev-parse", "HEAD") == git(up, "rev-parse", "HEAD")
    # the replaced copies are kept
    from pathlib import Path
    backup = Path(res["backup"])
    assert "1 match + mine" in (backup / "reconstructed_src/pc/A.cpp").read_text()
    assert "pc:0x2" in json.loads((backup / REG).read_text())["entries"]
    # what is left changed here is exactly the merged work, ready to submit
    left = set(git(me, "diff", "--name-only", "HEAD").split())
    assert left == {REG, NAMES, AUDIT}


@needs_git
def test_a_clash_keeps_githubs_and_says_so(pair):
    hub, up, me = pair
    reg = read(me, REG)
    reg["entries"]["pc:0x1"]["what"] = "mine"
    write(me, REG, reg)
    reg = read(up, REG)
    reg["entries"]["pc:0x1"]["what"] = "theirs"
    write(up, REG, reg)
    commit_push(up, "describe")
    res = SU.update(me)
    assert res["ok"] and res["updated"] and res["conflicts"] == [f"{REG}: entries/pc:0x1"]
    assert read(me, REG)["entries"]["pc:0x1"]["what"] == "theirs"
    assert "GitHub's version was kept" in res["message"]


@needs_git
def test_a_file_edited_by_hand_on_both_sides_stops_it_and_changes_nothing(pair):
    hub, up, me = pair
    write(me, "docs/notes.md", "my notes\n")
    reg = read(me, REG)
    reg["entries"]["pc:0x2"] = entry("0x2", "me")
    write(me, REG, reg)
    before_head = git(me, "rev-parse", "HEAD")
    before_reg = (me / REG).read_bytes()
    maintainer_adds_a_match(up)
    write(up, "docs/notes.md", "their notes\n")
    commit_push(up, "notes")
    res = SU.update(me)
    assert not res["ok"] and not res["updated"] and "docs/notes.md" in res["message"] and "git pull" in res["message"]
    assert git(me, "rev-parse", "HEAD") == before_head
    assert (me / REG).read_bytes() == before_reg
    assert (me / "docs/notes.md").read_text() == "my notes\n"


@needs_git
def test_own_readme_text_is_not_thrown_away(pair):
    hub, up, me = pair
    write(me, "README.md", "# Project\n<!-- STATUS:START -->\n1 match\n<!-- STATUS:END -->\nMy edit.\n")
    maintainer_adds_a_match(up)
    res = SU.update(me)
    assert not res["ok"] and "README.md" in res["message"]
    assert "My edit." in (me / "README.md").read_text()


@needs_git
def test_a_file_changed_here_that_github_left_alone_stays(pair):
    hub, up, me = pair
    write(me, "docs/notes.md", "my notes\n")
    maintainer_adds_a_match(up)
    res = SU.update(me)
    assert res["ok"] and res["updated"]
    assert (me / "docs/notes.md").read_text() == "my notes\n"


@needs_git
def test_commits_here_that_github_lacks_are_never_merged(pair):
    hub, up, me = pair
    write(me, "docs/mine.md", "x\n")
    git(me, "add", "-A")
    git(me, "commit", "-q", "-m", "local")
    maintainer_adds_a_match(up)
    st = SU.status(me)
    assert st["state"] == "diverged" and st["ahead"] == 1 and st["behind"] == 1
    head = git(me, "rev-parse", "HEAD")
    res = SU.update(me)
    assert not res["ok"] and git(me, "rev-parse", "HEAD") == head


@needs_git
def test_says_when_the_portal_itself_changed(pair):
    hub, up, me = pair
    maintainer_adds_a_match(up, portal_change=True)
    st = SU.status(me)
    assert st["portal_changed"] and not st["launcher_changed"]
    assert SU.update(me)["portal_changed"]


@needs_git
def test_turned_off_and_not_a_clone(pair, tmp_path, monkeypatch):
    hub, up, me = pair
    monkeypatch.setenv("SCARFACE_NO_AUTO_UPDATE", "1")
    assert SU.status(me)["state"] == "off"
    monkeypatch.delenv("SCARFACE_NO_AUTO_UPDATE")
    zip_folder = tmp_path / "zip"
    zip_folder.mkdir()
    assert SU.status(zip_folder)["state"] == "not_a_clone"
    git(me, "branch", "-q", "loose")
    git(me, "checkout", "-q", "loose")
    assert SU.status(me)["state"] == "no_upstream"


@needs_git
def test_unreachable_github_is_offline_not_an_error(pair):
    hub, up, me = pair
    git(me, "remote", "set-url", "origin", str(hub.parent / "gone.git"))
    st = SU.status(me)
    assert st["state"] == "offline"
    res = SU.update(me)
    assert not res["ok"] and not res["updated"]


# --------------------------------------------------------------------------- #
# The launcher's command
# --------------------------------------------------------------------------- #

def run_script(folder, *args):
    return subprocess.run([sys.executable, str(conftest.PORTAL / "scripts" / "update_portal.py"), "--root",
                           str(folder), *args], capture_output=True, text=True)


@needs_git
def test_startup_command_updates_and_marks_regeneration(pair):
    hub, up, me = pair
    reg = read(me, REG)
    reg["entries"]["pc:0x2"] = entry("0x2", "me")
    write(me, REG, reg)
    maintainer_adds_a_match(up)
    p = run_script(me, "--startup")
    assert p.returncode == 0 and "Updated from GitHub" in p.stdout, p.stdout + p.stderr
    assert (me / "portal/private/update_regenerate.json").exists()
    assert {"pc:0x2", "pc:0x3"} <= set(read(me, REG)["entries"])


@needs_git
def test_startup_command_asks_for_a_restart_when_the_launcher_changed(pair):
    hub, up, me = pair
    write(up, "START_PORTAL.bat", "@echo off\r\nrem new\r\n")
    commit_push(up, "launcher")
    p = run_script(me, "--startup")
    assert p.returncode == 3, p.stdout + p.stderr


@needs_git
def test_startup_command_never_fails_the_start(pair):
    hub, up, me = pair
    write(me, "docs/notes.md", "mine\n")
    write(up, "docs/notes.md", "theirs\n")
    commit_push(up, "notes")
    p = run_script(me, "--startup")
    assert p.returncode == 0 and "Not updated" in p.stdout
    assert run_script(me).returncode == 1
    assert "new commit" in run_script(me, "--check").stdout


# --------------------------------------------------------------------------- #
# The portal's side: the Update button, and what it waits for
# --------------------------------------------------------------------------- #

@pytest.fixture()
def S():
    import importlib
    sys.path.insert(0, str(conftest.PORTAL))
    return importlib.import_module("decomp_portal_server")


class _H:
    def __init__(self):
        self.answers = []

    def _json(self, obj, code=200):
        self.answers.append(obj)


def test_update_waits_for_work_that_writes_the_registry(S, monkeypatch):
    monkeypatch.setitem(S.IMPORT_STATUS, "running", True)
    res = S.apply_update()
    assert not res["ok"] and "submission is being imported" in res["message"]
    monkeypatch.setitem(S.IMPORT_STATUS, "running", False)
    monkeypatch.setitem(S.EASY, "running", True)
    assert "easy pass" in S.update_busy()


def test_update_button_reports_and_restart_blocks_it(S, monkeypatch):
    called = []
    monkeypatch.setattr(S, "apply_update", lambda base=None: called.append(1) or
                        {"ok": True, "updated": True, "message": "Updated from GitHub (1 new commit).",
                         "conflicts": [], "backup": "x"})
    monkeypatch.setattr(S, "check_for_update", lambda fetch=True: {})
    monkeypatch.setitem(S.UPDATE, "restart", False)
    h = _H()
    S.Handler.post_update(h, {})
    assert h.answers[-1]["ok"] and h.answers[-1]["updated"] and h.answers[-1]["backup"] and called
    S.Handler.post_update(h, {"check": True})
    assert h.answers[-1]["ok"] and len(called) == 1                      # a check changes nothing
    monkeypatch.setitem(S.UPDATE, "restart", True)
    S.Handler.post_update(h, {})
    assert not h.answers[-1]["ok"] and "start it again" in h.answers[-1]["message"] and len(called) == 1


@needs_git
def test_submit_after_the_portal_itself_changed_asks_for_a_restart(S, pair, monkeypatch):
    hub, up, me = pair
    maintainer_adds_a_match(up, portal_change=True)
    monkeypatch.setattr(S, "BASE_DIR", me)
    monkeypatch.setattr(S, "apply_update", lambda base=None: SU.update(me))
    monkeypatch.setitem(S.UPDATE, "restart", False)
    reg = read(me, REG)
    reg["entries"]["pc:0x2"] = entry("0x2", "me")
    write(me, REG, reg)
    res = S.git_sync("someone", me)
    assert not res["ok"] and "start it again" in res["error"]
    assert {"pc:0x2", "pc:0x3"} <= set(read(me, REG)["entries"])           # updated, work kept, nothing pushed
    assert git(hub, "log", "-1", "--format=%s").strip() == "new match"


def test_the_page_has_the_update_pill_and_button():
    html = (conftest.PORTAL / "website_kit" / "index.html").read_text(encoding="utf-8")
    assert 'id="update-pill"' in html and "function runUpdate" in html and "'/api/update'" in html
