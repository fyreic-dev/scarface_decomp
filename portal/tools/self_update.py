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

Nothing saved here may be lost on the way (#422): it doesn't start while a file it would replace is held open
(it waits a moment first), nor when the merge would drop a match saved here that isn't on GitHub yet; putting
back writes the registry first, retries a file held open, never stops at one file, and checks the registry
against its copy. A file it still can't write is named with its copy and listed in update_backups/
PENDING_RESTORE.json; finish_pending() puts it in place at the next update or portal start (merging, should
the portal have written the file again meanwhile).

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
                 "local": bool({REGISTRY, NAMES} & mine), "changed": sorted(changed)}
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


def _backup_root(base: Path, backup_root: Optional[Path]) -> Path:
    return Path(backup_root) if backup_root else base / "portal" / "private" / "update_backups"


def update(base: Path, backup_root: Optional[Path] = None, fetch: bool = True) -> dict:
    """Bring the folder up to date with its branch on GitHub. Returns
    {"ok", "updated", "commits", "message", "merged": {...}, "regenerate", "portal_changed", "backup",
     "failed": [files that couldn't be written], "pending": {file: the copy still to be put in place}, ...}.
    Never raises for a file another program holds open: it waits a little, then stops or puts back what it can,
    names what it couldn't and where its copy is, and finishes putting it back the next time (finish_pending)."""
    base = Path(base)
    root = _backup_root(base, backup_root)
    res: dict = {"ok": True, "updated": False, "commits": 0, "message": "", "merged": {}, "conflicts": [],
                 "regenerate": False, "portal_changed": False, "launcher_changed": False, "backup": "",
                 "new_matches": 0, "state": "", "failed": [], "pending": {}}
    # An earlier update that couldn't put everything back: finish that first, and update only once it is done.
    pend = finish_pending(base, root)
    if pend["failed"]:
        return dict(res, ok=False, state="pending", failed=pend["failed"], message=pend["message"])
    st = status(base, fetch=fetch)
    res.update(portal_changed=st.get("portal_changed", False), launcher_changed=st.get("launcher_changed", False),
               new_matches=st.get("new_matches", 0), state=st["state"])
    if pend["message"]:
        res["message"] = pend["message"] + " "
    if st["state"] in ("current", "ahead"):
        return dict(res, message=res["message"] + "Already up to date.")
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
    merged = {k: merged[k] for k in _first_things_first(merged)}

    touched = _first_things_first(p["same"] + p["merge"] + p["regenerate"])
    # The matches saved here that the last commit doesn't have: none of them may be lost, whatever happens.
    unsent: set = set()
    if REGISTRY in touched:
        unsent = _entry_keys(_read(base / REGISTRY)) - _entry_keys(_blob(base, "HEAD", REGISTRY))
    if REGISTRY in merged:
        dropped = unsent - _entry_keys(merged[REGISTRY])
        if dropped:
            return dict(res, ok=False, message=(
                f"Not updated: merging GitHub's registry would lose {len(dropped)} of your matches that aren't on "
                f"GitHub yet ({', '.join(sorted(dropped)[:5])}). Nothing was changed. Submit your work first, "
                "or ask in #help on Discord."))

    # Files another program has open (the portal writing its generated files, an editor, a virus scanner)
    # can't be replaced, and git would stop halfway on them. Wait a moment for them; else don't start.
    busy = _held_open(base, sorted(set(touched) | set(p["changed"])))
    if busy:
        files = ", ".join(busy[:5]) + (f" and {len(busy) - 5} more" if len(busy) > 5 else "")
        return dict(res, ok=False, message=(
            f"Not updated: {files} is open in another program (the portal, an editor or a virus scanner?). "
            "Nothing was changed. Close the portal and start it again to update, or press Update in the "
            "portal when it isn't busy."))

    # Keep a copy of everything about to be replaced (and of the merged files), then make those files as they
    # were in the last commit so git can move forward.
    backup: Optional[Path] = None
    saved: Dict[str, Optional[bytes]] = {}
    if touched:
        backup = root / time.strftime("%Y%m%d-%H%M%S")
        n = 1
        while backup.exists():
            backup = root / (time.strftime("%Y%m%d-%H%M%S") + f"-{n}")
            n += 1
        try:
            for path in touched:
                data = _read(base / path)
                saved[path] = data
                if data is not None:
                    _save_copy(backup / path, data)
            for path, data in merged.items():
                _save_copy(backup / "merged" / path, data)
            (backup / "UPDATE.txt").write_text(
                "Your copies of these files, from just before the portal updated the folder from GitHub.\n"
                "Nothing here is needed unless something went missing. merged/ holds the files as the update\n"
                "merged them (your work and GitHub's together).\n\n" + "\n".join(touched) + "\n",
                encoding="utf-8")
        except OSError as e:
            return dict(res, ok=False, message=f"Not updated: couldn't save a copy of your files first ({e}). "
                        "Nothing was changed.")
    res["backup"] = str(backup) if backup else ""

    def undo(why: str) -> dict:
        failed = _put_back(base, saved)
        return _after_undo(base, root, backup, saved, failed, unsent, why, res)

    try:
        tracked = [x for x in touched if x not in p["untracked"]]
        if tracked:
            rc, out = _git(base, "checkout", "HEAD", "--", *tracked)
            if rc:
                return undo("git couldn't set the files aside: " + str(out)[-300:])
        for path in p["untracked"]:
            err = _remove_file(base / path)
            if err:
                return undo(f"{path} couldn't be set aside ({err}).")
        rc, out = _git(base, "merge", "--ff-only", "--quiet", "@{u}", timeout=300)
        if rc:
            return undo("git said: " + str(out)[-400:])
    except Exception as e:  # noqa: BLE001 - whatever stopped it, put everything back first
        return undo(f"The update stopped: {e}")

    # Moved forward: write the merged files (the registry first) and check the registry holds every match.
    failed: Dict[str, str] = {}
    for path, data in merged.items():
        err = _write_file(base / path, data)
        if err:
            failed[path] = err
    if REGISTRY in merged and REGISTRY not in failed and _read_quiet(base / REGISTRY) != merged[REGISTRY]:
        failed[REGISTRY] = "it reads back differently"
    if failed:
        pending = {path: backup / "merged" / path for path in failed}       # type: ignore[operator]
        _add_pending(root, base, pending)
        lost = unsent - _entry_keys(_read_quiet(base / REGISTRY)) if REGISTRY in failed else set()
        return dict(res, ok=False, updated=True, commits=st["behind"], merged={k: k not in failed for k in merged},
                    conflicts=conflicts, regenerate=True, failed=list(failed),
                    pending={k: str(v) for k, v in pending.items()},
                    message=_loud(failed, lost, backup, "The folder was updated from GitHub, but ") +
                    " The portal puts them in place itself the next time it starts or updates.")
    if backup:
        _prune_backups(backup.parent)
    regen = bool(p["merge"] or p["regenerate"] or p["local"])
    msg = res["message"] + f"Updated from GitHub ({st['behind']} new commit{'s' if st['behind'] != 1 else ''}"
    msg += f", {st['new_matches']:,} new match{'es' if st['new_matches'] != 1 else ''})." if st["new_matches"] else ")."
    if p["merge"]:
        msg += " Your own unsent work was kept."
    if conflicts:
        msg += (f" {len(conflicts)} entr{'ies were' if len(conflicts) != 1 else 'y was'} changed both here and on "
                "GitHub; GitHub's version was kept and yours is in the backup folder.")
    return dict(res, updated=True, commits=st["behind"], message=msg, merged={k: True for k in merged},
                conflicts=conflicts, regenerate=regen, backup=str(backup) if backup else "")


# --------------------------------------------------------------------------- #
# Writing safely: files held open, putting things back, restores left for later (#422)
# --------------------------------------------------------------------------- #

RESTORE_TRIES = 12           # a file another program holds open is tried again for a few seconds
RESTORE_WAIT = 0.25
LOCK_TRIES = 12
LOCK_WAIT = 0.25
PENDING = "PENDING_RESTORE.json"      # in the backups folder: copies still to be put in place


def _first_things_first(paths) -> List[str]:
    """The registry first, then the names and the audit log, then the rest: what matters most is written
    while the chance is best."""
    rank = {REGISTRY: 0, NAMES: 1, AUDIT: 2}
    return sorted(paths, key=lambda x: (rank.get(x, 3), x))


def _entry_keys(data: Optional[bytes]) -> set:
    try:
        reg = json.loads((data or b"{}").decode("utf-8"))
    except ValueError:
        return set()
    entries = reg.get("entries") if isinstance(reg, dict) else None
    return set(entries) if isinstance(entries, dict) else set()


def _read_quiet(path: Path) -> Optional[bytes]:
    try:
        return path.read_bytes()
    except OSError:
        return None


def _save_copy(dst: Path, data: bytes) -> None:
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_bytes(data)
    if dst.read_bytes() != data:
        raise OSError(f"the copy of {dst.name} reads back differently")


def _write_file(path: Path, data: bytes, tries: Optional[int] = None, wait: Optional[float] = None) -> str:
    """Write `data` to `path`, trying again for a while if another program holds it open. "" when done (and
    read back the same), else why not. A finished temporary file replaces the old one; where that is refused
    (Windows, a file held open without delete sharing) the file is written in place."""
    tries = RESTORE_TRIES if tries is None else tries
    wait = RESTORE_WAIT if wait is None else wait
    why = ""
    for left in range(tries - 1, -1, -1):
        try:
            path.parent.mkdir(parents=True, exist_ok=True)
            tmp = path.with_name(f"{path.name}.{os.getpid()}.restoring")
            try:
                with tmp.open("wb") as fh:
                    fh.write(data)
                os.replace(tmp, path)
            except OSError:
                try:
                    tmp.unlink()
                except OSError:
                    pass
                with path.open("wb") as fh:
                    fh.write(data)
            if _read_quiet(path) == data:
                return ""
            why = "it reads back differently"
        except OSError as e:
            why = str(e)
        if left:
            time.sleep(wait)
    return why or "it couldn't be written"


def _remove_file(path: Path, tries: Optional[int] = None, wait: Optional[float] = None) -> str:
    tries = RESTORE_TRIES if tries is None else tries
    wait = RESTORE_WAIT if wait is None else wait
    why = ""
    for left in range(tries - 1, -1, -1):
        try:
            path.unlink()
            return ""
        except FileNotFoundError:
            return ""
        except OSError as e:
            why = str(e)
        if left:
            time.sleep(wait)
    return why


def _held_open(base: Path, paths: List[str]) -> List[str]:
    """The files among `paths` that can't be opened for writing now (held open by another program), after
    waiting a little for them. Files that aren't there are fine."""
    left = [x for x in paths if (base / x).is_file()]
    for n in range(LOCK_TRIES):
        busy = []
        for x in left:
            try:
                with (base / x).open("r+b"):
                    pass
            except FileNotFoundError:
                pass
            except OSError:
                busy.append(x)
        if not busy:
            return []
        left = busy
        if n < LOCK_TRIES - 1:
            time.sleep(LOCK_WAIT)
    return left


def _put_back(base: Path, saved: Dict[str, Optional[bytes]]) -> Dict[str, str]:
    """Every file as it was before the update, the registry first. Never stops at a file that can't be
    written: returns {file: why} for those."""
    failed: Dict[str, str] = {}
    for path in _first_things_first(saved):
        data = saved[path]
        try:
            err = _remove_file(base / path) if data is None else _write_file(base / path, data)
        except Exception as e:  # noqa: BLE001 - one file must never stop the others being put back
            err = str(e) or type(e).__name__
        if err:
            failed[path] = err
    return failed


def _after_undo(base: Path, root: Path, backup: Optional[Path], saved: Dict[str, Optional[bytes]],
                failed: Dict[str, str], unsent: set, why: str, res: dict) -> dict:
    """The result of an update that was put back: checks the registry against the copy taken first."""
    if REGISTRY in saved and REGISTRY not in failed and _read_quiet(base / REGISTRY) != saved[REGISTRY]:
        failed[REGISTRY] = "it reads back differently from your copy"
    if not failed:
        return dict(res, ok=False, updated=False, message="Not updated; everything is as it was. " + why)
    pending = {path: (backup / path if saved.get(path) is not None else None)      # type: ignore[operator]
               for path in failed}
    _add_pending(root, base, pending)
    lost = unsent - _entry_keys(_read_quiet(base / REGISTRY)) if REGISTRY in failed else set()
    msg = _loud(failed, lost, backup, "The update failed, and ") + (
        " The portal puts them back itself the next time it starts or updates. Why it failed: " + why)
    return dict(res, ok=False, updated=False, failed=list(failed),
                pending={k: str(v) if v else "" for k, v in pending.items()}, message=msg)


def _loud(failed: Dict[str, str], lost: set, backup: Optional[Path], start: str) -> str:
    names = "; ".join(f"{k} ({v})" for k, v in list(failed.items())[:5])
    msg = (f"{start}{len(failed)} file{'s' if len(failed) != 1 else ''} couldn't be put in place, probably "
           f"because another program (the portal?) has {'them' if len(failed) != 1 else 'it'} open: {names}. "
           f"Your copies are in {backup}.")
    if lost:
        msg = (f"!!! {REGISTRY} is missing {len(lost)} of your matches that aren't on GitHub yet. They are NOT "
               f"lost: they are in {backup}. Close the portal and run portal/scripts/update_portal.py (or start "
               "the portal again) to put them back, and don't submit until it has. !!! " + msg)
    return msg


def _pending_file(root: Path) -> Path:
    return root / PENDING


def _add_pending(root: Path, base: Path, files: Dict[str, Optional[Path]]) -> None:
    """Remember copies still to be put in place, with what the file held when that failed (to tell whether
    the portal wrote it again since)."""
    mark = _pending_file(root)
    try:
        cur = json.loads(mark.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        cur = {}
    todo = cur.get("files") if isinstance(cur.get("files"), dict) else {}
    for path, copy in files.items():
        now = _read_quiet(base / path)
        seen = None
        if now is not None and copy is not None:
            seen = copy.parent / (copy.name + ".at_failure")
            try:
                seen.write_bytes(now)
            except OSError:
                seen = None
        todo[path] = {"copy": str(copy) if copy else "", "at_failure": str(seen) if seen else "",
                      "absent": now is None}
    try:
        root.mkdir(parents=True, exist_ok=True)
        mark.write_text(json.dumps({"files": todo}, indent=2), encoding="utf-8")
    except OSError:
        pass                 # the message still names the backup folder


def finish_pending(base: Path, backup_root: Optional[Path] = None) -> dict:
    """Put in place the copies an earlier update couldn't (#422). A file written again since (the portal saved
    a match meanwhile) is merged with the copy, not overwritten: the registry, the names and the audit log entry
    by entry; any other file is left as it is now (the portal makes those again). {"done", "failed", "message"}."""
    base = Path(base)
    mark = _pending_file(_backup_root(base, backup_root))
    out: dict = {"done": [], "failed": [], "message": ""}
    try:
        todo = json.loads(mark.read_text(encoding="utf-8")).get("files") or {}
    except FileNotFoundError:
        return out
    except (OSError, ValueError) as e:
        out["message"] = f"(An earlier update's note {mark} couldn't be read: {e}.)"
        return out
    left: dict = {}
    for path in _first_things_first(todo):
        item = todo[path]
        f = base / path
        copy = Path(item["copy"]) if item.get("copy") else None
        at = _read_quiet(Path(item["at_failure"])) if item.get("at_failure") else None
        now = _read_quiet(f)
        untouched = (now is None and item.get("absent")) or (at is not None and now == at)
        err = ""
        if copy is None:
            err = _remove_file(f) if untouched else ""
        else:
            data = _read_quiet(copy)
            if data is None:
                err = f"its copy {copy} is missing"
            elif untouched or now is None:
                err = _write_file(f, data)
            elif path in MERGERS:
                kind, fn = MERGERS[path]
                try:
                    b = json.loads((at or b"null").decode("utf-8"))
                    o = json.loads(now.decode("utf-8"))
                    t = json.loads(data.decode("utf-8"))
                except ValueError as e:
                    b, o, t = None, None, None
                    err = f"it couldn't be read ({e})"
                if not err:
                    b = b if isinstance(b, kind) else kind()
                    if isinstance(o, kind) and isinstance(t, kind):
                        # the copy is "theirs": where both changed an entry, the copy's (the work kept) wins
                        err = _write_file(f, _dump(fn(b, o, t, [])))
                    else:
                        err = "it isn't in the expected form"
        if err:
            left[path] = item
            out["failed"].append(path)
        else:
            out["done"].append(path)
    try:
        if left:
            mark.write_text(json.dumps({"files": left}, indent=2), encoding="utf-8")
        else:
            mark.unlink()
    except OSError:
        pass
    if out["failed"]:
        out["message"] = (f"Not updated: an earlier update couldn't put back {', '.join(out['failed'][:5])}, and it "
                          f"still can't (another program has it open?). The copies are listed in {mark}. Close "
                          "the portal and try again.")
    elif out["done"]:
        out["message"] = f"Put back {len(out['done'])} file(s) an earlier update couldn't: {', '.join(out['done'][:5])}."
    return out
