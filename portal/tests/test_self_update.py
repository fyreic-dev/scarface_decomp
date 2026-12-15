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

def free_port():
    import socket
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        return s.getsockname()[1]


def run_script(folder, *args, port=None):
    import os
    env = dict(os.environ, SCARFACE_PORT=str(port or free_port()))     # no portal running, unless a test says so
    return subprocess.run([sys.executable, str(conftest.PORTAL / "scripts" / "update_portal.py"), "--root",
                           str(folder), *args], capture_output=True, text=True, env=env)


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


# --------------------------------------------------------------------------- #
# An update that fails partway (#422): nothing saved here may go missing
# --------------------------------------------------------------------------- #

class Locked:
    """Files another program holds open, as Windows refuses them while the portal has them open: writing one,
    or renaming or deleting onto it, fails (Errno 22 / 13). `times`: refusals before the lock clears (None:
    never). Only this process is affected: git, run as its own program, still sees the files."""

    def __init__(self, monkeypatch, folder, *names, times=None, reads=False):
        import io
        import os
        self.names = {os.path.normcase(os.path.realpath(folder / n)) for n in names}
        self.left, self.refused = times, 0
        real_open, real_replace, real_unlink = io.open, os.replace, os.unlink

        def fake_open(file, mode="r", *a, **k):
            if (reads or any(c in mode for c in "wa+x")) and self.hit(file):
                raise OSError(22, "Invalid argument", str(file))
            return real_open(file, mode, *a, **k)

        def fake_replace(src, dst, *a, **k):
            if self.hit(dst):
                raise PermissionError(13, "Access is denied", str(dst))
            return real_replace(src, dst, *a, **k)

        def fake_unlink(path, *a, **k):
            if self.hit(path):
                raise PermissionError(13, "Access is denied", str(path))
            return real_unlink(path, *a, **k)

        monkeypatch.setattr(io, "open", fake_open)
        monkeypatch.setattr(os, "replace", fake_replace)
        monkeypatch.setattr(os, "unlink", fake_unlink)

    def hit(self, file) -> bool:
        import os
        if isinstance(file, int) or os.path.normcase(os.path.realpath(file)) not in self.names:
            return False
        if self.left is not None:
            if self.left <= 0:
                return False
            self.left -= 1
        self.refused += 1
        return True

    def clear(self):
        self.left = 0


@pytest.fixture()
def quick(monkeypatch):
    monkeypatch.setattr(SU, "RESTORE_WAIT", 0.0, raising=False)
    monkeypatch.setattr(SU, "LOCK_WAIT", 0.0, raising=False)


def unsent_work(me, up, n=32):
    """The contributor's 32 matches not on GitHub yet (as in #422), the generated files the portal wrote from
    them, and a GitHub that moved on, also writing docs/functions.json (identical here: a "same" file, which an
    update restores before the registry)."""
    reg = read(me, REG)
    for i in range(n):
        reg["entries"][f"pc:0x{0x100 + i:x}"] = entry(hex(0x100 + i), "xRostro")
    write(me, REG, reg)
    write(me, "reconstructed_src/pc/A.cpp", "// 1 match + 32 mine\n")
    write(me, AUDIT, [{"time": "2026-12-14 23:40:00", "action": "VERIFIED", "symbol": "mine"}] + read(me, AUDIT))
    write(me, "docs/functions.json", '{"shared": 1}\n')
    write(up, "docs/functions.json", '{"shared": 1}\n')
    maintainer_adds_a_match(up)
    return {k for k in reg["entries"] if k != "pc:0x1"}


def failing_merge(monkeypatch, then=None):
    """`git merge --ff-only` fails (git wrote ORIG_HEAD and stopped on a file it couldn't replace)."""
    real = SU._git

    def fake(base, *args, **kw):
        if args and args[0] == "merge":
            if then:
                then()
            return 128, "error: unable to unlink old 'docs/functions.json': Invalid argument"
        return real(base, *args, **kw)
    monkeypatch.setattr(SU, "_git", fake)
    return real


@needs_git
def test_issue_422_a_locked_file_during_put_back_does_not_lose_the_registry(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    before = git(me, "rev-parse", "HEAD")
    locks = []
    failing_merge(monkeypatch, then=lambda: locks.append(Locked(monkeypatch, me, "docs/functions.json")))
    res = SU.update(me)                                   # must not raise
    assert not res["ok"] and not res["updated"]
    assert mine <= set(read(me, REG)["entries"])          # every unsent match is back
    assert read(me, AUDIT)[0]["symbol"] == "mine"
    assert (me / "reconstructed_src/pc/A.cpp").read_text() == "// 1 match + 32 mine\n"
    assert git(me, "rev-parse", "HEAD") == before
    # the file it couldn't put back is named, with where its copy is
    assert "docs/functions.json" in res["message"] and res["backup"] and res["backup"] in res["message"]
    assert res["failed"] == ["docs/functions.json"]
    # once the portal lets go, the next update finishes putting it back, then updates
    locks[0].clear()
    monkeypatch.undo()
    res = SU.update(me)
    assert res["ok"] and res["updated"], res
    assert mine | {"pc:0x3"} <= set(read(me, REG)["entries"])


@needs_git
def test_the_registry_is_put_back_first_and_retried_while_locked(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    order = []
    real_write = getattr(SU, "_write_file", None)
    assert real_write is not None

    def spy(path, data, *a, **k):
        order.append(str(path).replace("\\", "/").split(str(me).replace("\\", "/") + "/")[-1])
        return real_write(path, data, *a, **k)
    monkeypatch.setattr(SU, "_write_file", spy)
    locks = []
    failing_merge(monkeypatch, then=lambda: locks.append(Locked(monkeypatch, me, REG, "docs/functions.json", times=6)))
    res = SU.update(me)
    assert order[0] == REG
    assert locks[0].refused == 6 and res["failed"] == []
    assert mine <= set(read(me, REG)["entries"])
    assert "everything is as it was" in res["message"]


@needs_git
def test_a_registry_that_cannot_be_put_back_is_said_loudly_and_restored_later(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    locks = []
    failing_merge(monkeypatch, then=lambda: locks.append(Locked(monkeypatch, me, REG)))
    res = SU.update(me)
    assert not res["ok"] and REG in res["failed"]
    assert "32 of your matches" in res["message"] and res["backup"] in res["message"]
    assert not (mine & set(read(me, REG)["entries"]))    # really missing on disk for now ...
    from pathlib import Path
    assert mine <= set(json.loads((Path(res["backup"]) / REG).read_text())["entries"])   # ... and safe here
    monkeypatch.undo()                                    # the portal closed
    assert SU.finish_pending(me)["done"] == [REG]
    assert mine <= set(read(me, REG)["entries"])


@needs_git
def test_a_restore_left_pending_merges_with_matches_recorded_since(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    failing_merge(monkeypatch, then=lambda: Locked(monkeypatch, me, REG))
    SU.update(me)
    monkeypatch.undo()
    reg = read(me, REG)                                   # the portal ran meanwhile and saved another match
    reg["entries"]["pc:0x999"] = entry("0x999", "xRostro")
    write(me, REG, reg)
    SU.finish_pending(me)
    assert mine | {"pc:0x999"} <= set(read(me, REG)["entries"])


@needs_git
def test_merged_registry_that_cannot_be_written_after_the_merge_is_kept(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    real = SU._git

    def merge_then_lock(base, *args, **kw):
        out = real(base, *args, **kw)
        if args and args[0] == "merge":
            Locked(monkeypatch, me, REG)                      # the portal opened the registry just then
        return out
    monkeypatch.setattr(SU, "_git", merge_then_lock)
    res = SU.update(me)
    assert res["updated"] and not res["ok"] and res["failed"] == [REG]
    assert "32 of your matches" in res["message"]
    pend = res["pending"][REG]
    assert mine | {"pc:0x3"} <= set(json.loads(open(pend, encoding="utf-8").read())["entries"])
    monkeypatch.undo()
    assert SU.update(me)["ok"]                            # finishes the restore first
    assert mine | {"pc:0x3"} <= set(read(me, REG)["entries"])


@needs_git
def test_files_held_open_skip_the_update_and_change_nothing(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    before = git(me, "rev-parse", "HEAD")
    Locked(monkeypatch, me, "reconstructed_src/pc/A.cpp")
    res = SU.update(me)
    assert not res["ok"] and not res["updated"] and "reconstructed_src/pc/A.cpp" in res["message"]
    assert "Nothing was changed" in res["message"]
    assert git(me, "rev-parse", "HEAD") == before and mine <= set(read(me, REG)["entries"])
    assert not (me / "portal/private/update_backups").exists()


@needs_git
def test_files_held_open_for_a_moment_are_waited_for(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    Locked(monkeypatch, me, "docs/functions.json", times=3)
    res = SU.update(me)
    assert res["ok"] and res["updated"], res
    assert mine | {"pc:0x3"} <= set(read(me, REG)["entries"])


@needs_git
def test_a_merge_that_would_drop_unsent_matches_is_refused(pair, monkeypatch):
    hub, up, me = pair
    mine = unsent_work(me, up)
    before = git(me, "rev-parse", "HEAD")

    def lossy(b, o, t, c):
        out = SU.merge_registry(b, o, t, c)
        out["entries"].pop(sorted(mine)[0])
        return out
    monkeypatch.setitem(SU.MERGERS, REG, (dict, lossy))
    res = SU.update(me)
    assert not res["ok"] and not res["updated"] and "1 of your matches" in res["message"]
    assert git(me, "rev-parse", "HEAD") == before and mine <= set(read(me, REG)["entries"])


@needs_git
def test_an_error_while_files_are_set_aside_puts_them_back(pair, monkeypatch, quick):
    hub, up, me = pair
    mine = unsent_work(me, up)
    real = SU._git

    def boom(base, *args, **kw):
        if args and args[0] == "merge":
            raise OSError(22, "Invalid argument")
        return real(base, *args, **kw)
    monkeypatch.setattr(SU, "_git", boom)
    res = SU.update(me)
    assert not res["ok"] and mine <= set(read(me, REG)["entries"])


@needs_git
def test_update_script_will_not_update_under_a_running_portal(pair):
    import socket
    hub, up, me = pair
    maintainer_adds_a_match(up)
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        s.listen()
        p = run_script(me, port=s.getsockname()[1])
        assert p.returncode == 1 and "portal is running" in p.stdout, p.stdout + p.stderr
        p = run_script(me, "--startup", port=s.getsockname()[1])
        assert p.returncode == 0 and "portal is running" in p.stdout
    assert "pc:0x3" not in read(me, REG)["entries"]


def test_portal_works_from_the_merged_registry_it_could_not_write(S, monkeypatch, tmp_path):
    copy = tmp_path / "merged.json"
    copy.write_text(json.dumps({"schema": "s", "entries": {"pc:0x2": entry("0x2", "me"), "pc:0x3": entry("0x3")}}))
    saved = []
    monkeypatch.setattr(S, "REGISTRY", {"entries": {"pc:0x3": entry("0x3")}})        # GitHub's, as read from disk
    monkeypatch.setattr(S, "save_registry", lambda: saved.append(set(S.REGISTRY["entries"])))
    monkeypatch.setattr(SU, "finish_pending", lambda *a, **k: {"done": [], "failed": [], "message": ""})
    assert not S.use_pending_registry({"pending": {}})
    assert S.use_pending_registry({"pending": {REG: str(copy)}})
    assert {"pc:0x2", "pc:0x3"} <= set(S.REGISTRY["entries"]) and saved == [{"pc:0x2", "pc:0x3"}]
