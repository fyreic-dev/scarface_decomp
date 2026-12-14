"""Bring this folder up to date with GitHub without losing anything saved here.

`git pull` alone stops as soon as a file was changed both here and on GitHub, and the portal changes the
same files every match does: reports/verified_registry.json, the files made from it, reports/names.json and
the audit log. So a contributor with matches not on GitHub yet could not update at all. This does what a
careful person would do by hand:

  1. fetch, and go on only when this folder can simply move forward (no commits here that GitHub lacks);
  2. for every file changed both here and on GitHub:
       - the same change on both sides (a submitted file deleted here and on GitHub): nothing to keep;
       - the registry, the names file and the audit log: merged entry by entry, so matches, names and
         descriptions saved here stay and GitHub's new ones come in. Where both sides changed the same
         entry differently, GitHub's is kept (it is the published one) and the one from here is in the
         backup folder;
       - files the portal makes from the registry (reconstructed_src/, the progress files, the website's
         data files, the status block of README.md): GitHub's are taken and the portal writes them again;
       - anything else (a file the person edited themselves): nothing is changed, and they are told which
         file to sort out;
  3. copy every file it is about to replace to portal/private/update_backups/<time>/ first, move forward
     with `git merge --ff-only`, and put everything back as it was if that fails.

It never merges histories, never rebases, never resets, never touches a file GitHub didn't change, and
never pushes. Standard library only: the launchers run it before the portal's own packages are installed.

    python portal/scripts/update_portal.py            # check and update, saying what it did
    python portal/scripts/update_portal.py --check    # only say whether there is anything new

Set SCARFACE_NO_AUTO_UPDATE=1 to turn the automatic update off (the launchers and the portal's banner).
"""

from __future__ import annotations

import json
import os
import re
import shutil
import subprocess
import time
from pathlib import Path
from typing import Callable, Dict, List, Optional, Tuple

REGISTRY = "reports/verified_registry.json"
NAMES = "reports/names.json"
AUDIT = "reports/decomp_audit_log.json"
AUDIT_KEEP = 250                       # the portal keeps the newest 250 entries (append_audit)

# Made from the registry by the portal (portal/tools/registry_outputs.py) or by reverify_all.py: GitHub's
# copy is taken and the portal writes them again from the merged registry.
GENERATED_PREFIXES = ("reconstructed_src/",)
GENERATED_FILES = ("reports/progress.json", "reports/reverify_report.md", "docs/feed.xml", "docs/functions.json",
                   "docs/sitemap.xml", "docs/map.json", "docs/badge.svg")
README = "README.md"
# The block of README.md the portal writes (portal/tools/registry_outputs.py: STATUS_START, STATUS_END). Matched
# by pattern, not by the exact text, so a reworded comment there cannot stop every contributor's update again:
# any case, and anything after "status:start" inside the comment.
STATUS_START = re.compile(r"<!--\s*status:start\b[^>]*-->", re.I)
STATUS_END = re.compile(r"<!--\s*status:end\s*-->", re.I)
# Files whose change means the running portal is out of date (it must be started again to use them).
PORTAL_PREFIXES = ("portal/",)
PORTAL_FILES = ("START_PORTAL.bat", "start_portal.sh")

BACKUPS_KEPT = 5
FETCH_TIMEOUT = 90


def disabled() -> bool:
    return os.environ.get("SCARFACE_NO_AUTO_UPDATE", "").strip() == "1"


# --------------------------------------------------------------------------- #
# git
# --------------------------------------------------------------------------- #

def _git(base: Path, *args: str, timeout: int = 120, text: bool = True) -> Tuple[int, object]:
    env = dict(os.environ, GIT_TERMINAL_PROMPT="0", GIT_ASKPASS="echo", LC_ALL="C")
    try:
        p = subprocess.run(["git", "-c", "core.quotepath=off", *args], cwd=base, capture_output=True,
                           timeout=timeout, env=env)
    except FileNotFoundError:
        return 127, "git is not installed or not on PATH."
    except subprocess.TimeoutExpired:
        return 124, "git took too long (" + " ".join(args[:2]) + ")."
    if not text:
        return p.returncode, p.stdout
    return p.returncode, (p.stdout + p.stderr).decode("utf-8", "replace").strip()


def _lines(base: Path, *args: str) -> List[str]:
    rc, out = _git(base, *args, text=False)
    if rc:
        return []
    return [x.decode("utf-8", "replace") for x in out.split(b"\0") if x]     # type: ignore[union-attr]


def _blob(base: Path, rev: str, path: str) -> Optional[bytes]:
    rc, out = _git(base, "show", f"{rev}:{path}", text=False, timeout=180)
    return out if rc == 0 else None      # type: ignore[return-value]


def _same_folder(a: str, b: Path) -> bool:
    return os.path.normcase(os.path.realpath(a)) == os.path.normcase(os.path.realpath(str(b)))


def _lf(data: Optional[bytes]) -> Optional[bytes]:
    return None if data is None else data.replace(b"\r\n", b"\n")


def _read(path: Path) -> Optional[bytes]:
    try:
        return path.read_bytes()
    except (FileNotFoundError, NotADirectoryError):
        return None


# --------------------------------------------------------------------------- #
# Where the folder stands
# --------------------------------------------------------------------------- #

def status(base: Path, fetch: bool = True) -> dict:
    """{"state": ..., "behind": n, "ahead": n, "upstream": "origin/main", "portal_changed": bool,
    "new_matches": n, "message": "..."}. state is one of: off, not_a_clone, no_git, no_upstream, offline,
    current, ahead, behind, diverged."""
    base = Path(base)
    st: dict = {"state": "current", "behind": 0, "ahead": 0, "upstream": "", "portal_changed": False,
                "launcher_changed": False, "new_matches": 0, "message": "", "checked": time.time()}
    if disabled():
        return dict(st, state="off", message="Automatic updates are off (SCARFACE_NO_AUTO_UPDATE=1).")
    if not (base / ".git").exists():
        return dict(st, state="not_a_clone", message="This folder was downloaded as a ZIP, so it can't update "
                    "itself. Connect it to GitHub once (docs/CONTRIBUTING.md, \"Downloaded the ZIP?\").")
    rc, top = _git(base, "rev-parse", "--show-toplevel")
    if rc == 127:
        return dict(st, state="no_git", message=str(top))
    if rc or not _same_folder(str(top), base):
        return dict(st, state="not_a_clone", message="This folder isn't a git clone of the project.")
    rc, up = _git(base, "rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{u}")
    if rc or not up:
        return dict(st, state="no_upstream", message="This branch isn't linked to a branch on GitHub, so there "
                    "is nothing to update it from.")
    st["upstream"] = str(up)
    if fetch:
        remote = str(up).split("/", 1)[0]
        rc, out = _git(base, "fetch", "--quiet", "--no-tags", remote, timeout=FETCH_TIMEOUT)
        if rc:
            return dict(st, state="offline", message="Couldn't reach GitHub to check for updates: " + str(out)[-200:])
    rc, counts = _git(base, "rev-list", "--left-right", "--count", "HEAD...@{u}")
    if rc:
        return dict(st, state="offline", message=str(counts)[-200:])
    ahead, behind = (int(x) for x in str(counts).split())
    st.update(ahead=ahead, behind=behind)
    if behind == 0:
        st["state"] = "ahead" if ahead else "current"
        return st
    changed = _lines(base, "diff", "--name-only", "-z", "HEAD", "@{u}")
    st["portal_changed"] = any(_is_portal(p) for p in changed)
    st["launcher_changed"] = any(p in PORTAL_FILES for p in changed)
    if REGISTRY in changed:
        st["new_matches"] = _new_matches(base)
    if ahead:
        st["state"] = "diverged"
        st["message"] = (f"GitHub has {behind} new commit(s), and this folder has {ahead} commit(s) GitHub doesn't "
                         "have, so it can't simply move forward. Push yours first (Submit your work), or ask a "
                         "maintainer for help.")
        return st
    st["state"] = "behind"
    return st


def _new_matches(base: Path) -> int:
    try:
        old = json.loads((_blob(base, "HEAD", REGISTRY) or b"{}").decode("utf-8")).get("entries", {})
        new = json.loads((_blob(base, "@{u}", REGISTRY) or b"{}").decode("utf-8")).get("entries", {})
    except ValueError:
        return 0
    return sum(1 for k in new if k not in old)


_UPSTREAM_MATCHED: Dict[str, object] = {"rev": "", "by": {}}


def matched_upstream(base: Path) -> Dict[str, str]:
    """{registry key: who matched it} for every function GitHub's copy (as last fetched) has matched and this
    folder's last commit has not. Read once per upstream commit: the registry is large."""
    base = Path(base)
    rc, rev = _git(base, "rev-parse", "@{u}")
    if rc or not rev:
        return {}
    key = f"{base}|{rev}|{_git(base, 'rev-parse', 'HEAD')[1]}"
    if _UPSTREAM_MATCHED["rev"] != key:
        try:
            old = json.loads((_blob(base, "HEAD", REGISTRY) or b"{}").decode("utf-8")).get("entries", {})
            new = json.loads((_blob(base, "@{u}", REGISTRY) or b"{}").decode("utf-8")).get("entries", {})
        except ValueError:
            return {}
        by = {k: str(v.get("verified_by") or "Someone") for k, v in new.items()
              if k not in old and isinstance(v, dict)}
        _UPSTREAM_MATCHED.update(rev=key, by=by)
    return dict(_UPSTREAM_MATCHED["by"])       # type: ignore[arg-type]


def _is_portal(path: str) -> bool:
    return path.startswith(PORTAL_PREFIXES) or path in PORTAL_FILES


def _is_generated(path: str) -> bool:
    return path.startswith(GENERATED_PREFIXES) or path in GENERATED_FILES


# --------------------------------------------------------------------------- #
# Merging the portal's data files
# --------------------------------------------------------------------------- #

_MISSING = object()


def merge3(base, ours, theirs, depth: int, conflicts: List[str], where: str = ""):
    """Three-way merge of JSON values. Dicts are merged key by key down to `depth` levels; below that a value
    is taken whole. A value changed on one side only takes that side's change; changed on both sides to
    different things, GitHub's (`theirs`) is kept and the place is listed in `conflicts`."""
    if ours == base:
        return theirs
    if theirs == base or theirs == ours:
        return ours
    if depth > 0 and all(isinstance(x, dict) or x is _MISSING for x in (base, ours, theirs)) \
            and ours is not _MISSING and theirs is not _MISSING:
        b = base if isinstance(base, dict) else {}
        out: dict = {}
        for k in list(theirs) + [k for k in ours if k not in theirs]:
            v = merge3(b.get(k, _MISSING), ours.get(k, _MISSING), theirs.get(k, _MISSING), depth - 1, conflicts,
                       f"{where}/{k}" if where else str(k))
            if v is not _MISSING:
                out[k] = v
        return out
    conflicts.append(where or "(whole file)")
    return theirs


def merge_registry(base: dict, ours: dict, theirs: dict, conflicts: List[str]) -> dict:
    """Top level, then each section (entries, reset, binaries) key by key; one function's entry is whole."""
    return merge3(base, ours, theirs, 2, conflicts)


def merge_names(base: dict, ours: dict, theirs: dict, conflicts: List[str]) -> dict:
    """names, members and data key by key; one name's record is whole."""
    return merge3(base, ours, theirs, 2, conflicts)


def merge_audit(base: list, ours: list, theirs: list, conflicts: List[str]) -> list:
    """GitHub's log plus the entries written here since, newest first, as the portal keeps it."""
    def key(e) -> str:
        return json.dumps(e, sort_keys=True)
    seen = {key(e) for e in theirs}
    old = {key(e) for e in base}
    mine = [e for e in ours if key(e) not in old and key(e) not in seen]
    both = mine + list(theirs)
    both.sort(key=lambda e: str(e.get("time", "")) if isinstance(e, dict) else "", reverse=True)
    return both[:AUDIT_KEEP]


MERGERS: Dict[str, Tuple[type, Callable]] = {REGISTRY: (dict, merge_registry), NAMES: (dict, merge_names),
                                             AUDIT: (list, merge_audit)}


def _readme_only_status(base_text: bytes, mine: bytes) -> bool:
    """README.md changed here only inside the status block the portal writes."""
    def outside(b: bytes) -> Optional[str]:
        t = b.decode("utf-8", "replace").replace("\r\n", "\n")
        start = STATUS_START.search(t)
        end = STATUS_END.search(t, start.end()) if start else None
        return None if not end else t[:start.start()] + t[end.start():]
    a, b = outside(base_text), outside(mine)
    return a is not None and a == b


def _dump(obj) -> bytes:
    return json.dumps(obj, indent=2).encode("utf-8")      # as the portal's write_json writes them


# --------------------------------------------------------------------------- #
# The update
# --------------------------------------------------------------------------- #

def plan(base: Path) -> dict:
    """What an update would do with each file changed both here and on GitHub, without changing anything.
    {"same": [...], "merge": [...], "regenerate": [...], "blocked": [...], "local": bool}"""
    base = Path(base)
    changed = set(_lines(base, "diff", "--name-only", "-z", "HEAD", "@{u}"))
    mine = set(_lines(base, "diff", "--name-only", "-z", "HEAD"))                    # tracked, changed here
    untracked = set(_lines(base, "ls-files", "--others", "--exclude-standard", "-z"))
    out: dict = {"same": [], "merge": [], "regenerate": [], "blocked": [], "untracked": [],
                 "local": bool({REGISTRY, NAMES} & mine)}
    for path in sorted((mine | untracked) & changed):
        here = _lf(_read(base / path))
        there = _lf(_blob(base, "@{u}", path))
        if path in untracked:
            out["untracked"].append(path)
        if here == there:
            out["same"].append(path)
        elif path in MERGERS and path in mine and here is not None and there is not None:
            out["merge"].append(path)
        elif _is_generated(path):
            out["regenerate"].append(path)
        elif path == README and here is not None and path in mine \
                and _readme_only_status(_blob(base, "HEAD", path) or b"", here):
            out["regenerate"].append(path)
        else:
            out["blocked"].append(path)
    return out


def _prune_backups(root: Path) -> None:
    try:
        old = sorted((p for p in root.iterdir() if p.is_dir()), key=lambda p: p.name)
    except OSError:
        return
    for p in old[:-BACKUPS_KEPT]:
        shutil.rmtree(p, ignore_errors=True)


def update(base: Path, backup_root: Optional[Path] = None, fetch: bool = True) -> dict:
    """Bring the folder up to date with its branch on GitHub. Returns
    {"ok", "updated", "commits", "message", "merged": {...}, "regenerate", "portal_changed", "backup", ...}."""
    base = Path(base)
    st = status(base, fetch=fetch)
    res: dict = {"ok": True, "updated": False, "commits": 0, "message": "", "merged": {}, "conflicts": [],
                 "regenerate": False, "portal_changed": st.get("portal_changed", False),
                 "launcher_changed": st.get("launcher_changed", False), "backup": "",
                 "new_matches": st.get("new_matches", 0), "state": st["state"]}
    if st["state"] in ("current", "ahead"):
        return dict(res, message="Already up to date.")
    if st["state"] != "behind":
        return dict(res, ok=False, message=st["message"])
    p = plan(base)
    if p["blocked"]:
        files = ", ".join(p["blocked"][:5]) + (f" and {len(p['blocked']) - 5} more" if len(p["blocked"]) > 5 else "")
        return dict(res, ok=False, message=(
            f"Not updated: {files} changed both here and on GitHub, and isn't a file the portal can merge. "
            "Nothing was changed. Save a copy of your version, then run \"git pull\" in the project folder "
            "(or ask in #help on Discord)."))

    # Work out the merged data files before touching anything: a file that can't be read stops the update.
    merged: Dict[str, bytes] = {}
    conflicts: List[str] = []
    for path in p["merge"]:
        kind, fn = MERGERS[path]
        try:
            b = json.loads((_blob(base, "HEAD", path) or b"null").decode("utf-8"))
            o = json.loads((_read(base / path) or b"null").decode("utf-8"))
            t = json.loads((_blob(base, "@{u}", path) or b"null").decode("utf-8"))
        except ValueError as e:
            return dict(res, ok=False, message=f"Not updated: {path} couldn't be read ({e}). Nothing was changed.")
        b = b if isinstance(b, kind) else kind()
        if not isinstance(o, kind) or not isinstance(t, kind):
            return dict(res, ok=False, message=f"Not updated: {path} isn't in the expected form. Nothing was changed.")
        mine: List[str] = []
        merged[path] = _dump(fn(b, o, t, mine))
        conflicts += [f"{path}: {c}" for c in mine]

    # Keep a copy of everything about to be replaced, then make those files as they were in the last commit
    # so git can move forward.
    touched = p["same"] + p["merge"] + p["regenerate"]
    backup = None
    if touched:
        root = Path(backup_root) if backup_root else base / "portal" / "private" / "update_backups"
        backup = root / time.strftime("%Y%m%d-%H%M%S")
        n = 1
        while backup.exists():
            backup = root / (time.strftime("%Y%m%d-%H%M%S") + f"-{n}")
            n += 1
        saved: Dict[str, Optional[bytes]] = {}
        for path in touched:
            data = _read(base / path)
            saved[path] = data
            if data is not None:
                dst = backup / path
                dst.parent.mkdir(parents=True, exist_ok=True)
                dst.write_bytes(data)
        (backup / "UPDATE.txt").parent.mkdir(parents=True, exist_ok=True)
        (backup / "UPDATE.txt").write_text(
            "Your copies of these files, from just before the portal updated the folder from GitHub.\n"
            "Nothing here is needed unless something went missing.\n\n" + "\n".join(touched) + "\n",
            encoding="utf-8")

        def put_back() -> None:
            for path, data in saved.items():
                f = base / path
                if data is None:
                    if f.exists():
                        f.unlink()
                else:
                    f.parent.mkdir(parents=True, exist_ok=True)
                    f.write_bytes(data)

        tracked = [x for x in touched if x not in p["untracked"]]
        if tracked:
            rc, out = _git(base, "checkout", "HEAD", "--", *tracked)
            if rc:
                put_back()
                return dict(res, ok=False, message="Not updated: git couldn't set the files aside: " + str(out)[-300:])
        for path in p["untracked"]:
            try:
                (base / path).unlink()
            except FileNotFoundError:
                pass
    else:
        def put_back() -> None:
            return None

    rc, out = _git(base, "merge", "--ff-only", "--quiet", "@{u}", timeout=300)
    if rc:
        put_back()
        return dict(res, ok=False, message="Not updated; everything is as it was. git said: " + str(out)[-400:])

    for path, data in merged.items():
        f = base / path
        tmp = f.with_name(f.name + ".updating")
        tmp.write_bytes(data)
        os.replace(tmp, f)
    if backup:
        _prune_backups(backup.parent)
    regen = bool(p["merge"] or p["regenerate"] or p["local"])
    msg = f"Updated from GitHub ({st['behind']} new commit{'s' if st['behind'] != 1 else ''}"
    msg += f", {st['new_matches']:,} new match{'es' if st['new_matches'] != 1 else ''})." if st["new_matches"] else ")."
    if p["merge"]:
        msg += " Your own unsent work was kept."
    if conflicts:
        msg += (f" {len(conflicts)} entr{'ies were' if len(conflicts) != 1 else 'y was'} changed both here and on "
                "GitHub; GitHub's version was kept and yours is in the backup folder.")
    return dict(res, updated=True, commits=st["behind"], message=msg, merged={k: True for k in merged},
                conflicts=conflicts, regenerate=regen, backup=str(backup) if backup else "")
