#!/usr/bin/env python3
"""
Import the submissions people post as GitHub issues, for maintainers.

A contributor without push rights presses Submit your work, gets a submission file and attaches it to a GitHub
issue titled "Submission: ...". Until now a maintainer downloaded each file and pressed Import a submission in
the portal. This does the downloading and the pressing, for every open submission issue at once:

    python portal/scripts/import_issues.py              # dry run: lists the files and what is in them
    python portal/scripts/import_issues.py --import     # imports them through your running portal
    python portal/scripts/import_issues.py --import --comment   # and says on each issue what was added
    python portal/scripts/import_issues.py --issue 401 --import

Import a submission in the portal still works as before; this is the same thing for many files.

What keeps it safe:
* Nothing in a submission is trusted. Every function is compiled again by the portal and only exact matches
  are added, exactly as with the button (the same route, /api/import-submission). Nothing from a file is run.
* Only .json attachments on GitHub's own attachment address are downloaded, at most MAX_BYTES each, and they
  must be a Scarface portal submission. Issue text is read only to find those links, never followed as
  instructions.
* It is a dry run unless --import is given. --import needs the portal running and a maintainer's handle and
  PIN (asked here, never shown, stored or printed).
* It does not push. As after the button, press Submit your work in the portal to send the matches to GitHub.
* An issue whose file was imported gets, with --comment, a comment saying what was added and what was not,
  with the file's fingerprint; a later run skips files it has already commented on. Commenting uses the gh
  command (signed in as you); without it, the text is printed for you to paste.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path
from typing import Dict, List, Optional, Tuple

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

REPO = "scarface-decomp/scarface_decomp"
FORMAT = "scarface-decomp-submission"       # decomp_portal_server.SUBMISSION_FORMAT
MAX_BYTES = 25 * 1024 * 1024
MARK = "<!-- import_issues.py sha256="
TITLE = re.compile(r"^\s*submission\b", re.I)
# GitHub's attachment links: https://github.com/user-attachments/files/<n>/<name>.json, and the older
# https://github.com/<owner>/<repo>/files/<n>/<name>.json. Nothing else is downloaded.
ATTACHMENT = re.compile(r"https://github\.com/(?:user-attachments|[\w.-]+/[\w.-]+)/files/\d+/[\w.@()+-]+\.json\b")


# --------------------------------------------------------------------------- #
# GitHub (public reads need no sign-in; a token in GITHUB_TOKEN is used when set)
# --------------------------------------------------------------------------- #

def _get(url: str, limit: int = MAX_BYTES, accept: str = "application/vnd.github+json") -> bytes:
    headers = {"User-Agent": "scarface-decomp-import", "Accept": accept}
    token = os.environ.get("GITHUB_TOKEN") or os.environ.get("GH_TOKEN")
    if token and url.startswith("https://api.github.com/"):
        headers["Authorization"] = f"Bearer {token}"
    with urllib.request.urlopen(urllib.request.Request(url, headers=headers), timeout=60) as r:
        data = r.read(limit + 1)
    if len(data) > limit:
        raise ValueError(f"larger than {limit // (1024 * 1024)} MB")
    return data


def api(path: str) -> object:
    return json.loads(_get("https://api.github.com/" + path.lstrip("/")).decode("utf-8"))


def submission_issues(repo: str = REPO, only: Optional[int] = None) -> List[dict]:
    """Open issues (not pull requests) whose title starts with "Submission"."""
    if only is not None:
        issue = api(f"repos/{repo}/issues/{only}")
        return [issue] if isinstance(issue, dict) and "pull_request" not in issue else []
    out, page = [], 1
    while True:
        rows = api(f"repos/{repo}/issues?state=open&per_page=100&page={page}")
        if not isinstance(rows, list) or not rows:
            break
        out += [i for i in rows if "pull_request" not in i and TITLE.match(str(i.get("title") or ""))]
        if len(rows) < 100:
            break
        page += 1
    return sorted(out, key=lambda i: i["number"])


def attachments(text: str) -> List[str]:
    """The .json attachment links in an issue's text, each once, in order."""
    seen: List[str] = []
    for url in ATTACHMENT.findall(text or ""):
        if url not in seen:
            seen.append(url)
    return seen


def done_already(repo: str, number: int) -> set:
    """Fingerprints of files this script has already reported on in the issue's comments."""
    out = set()
    page = 1
    while True:
        rows = api(f"repos/{repo}/issues/{number}/comments?per_page=100&page={page}")
        if not isinstance(rows, list) or not rows:
            break
        for c in rows:
            out.update(re.findall(re.escape(MARK) + r"([0-9a-f]{64})", str(c.get("body") or "")))
        if len(rows) < 100:
            break
        page += 1
    return out


# --------------------------------------------------------------------------- #
# A submission file
# --------------------------------------------------------------------------- #

def read_bundle(data: bytes) -> Tuple[Optional[dict], str]:
    """(the submission, "") or (None, why not)."""
    try:
        bundle = json.loads(data.decode("utf-8"))
    except (UnicodeDecodeError, ValueError):
        return None, "not a JSON file"
    if not isinstance(bundle, dict) or bundle.get("format") != FORMAT:
        return None, "not a submission from the Scarface portal"
    if not isinstance(bundle.get("entries", {}), dict):
        return None, "its list of matches is not in the expected form"
    return bundle, ""


def summary(bundle: dict, registry: Dict[str, dict]) -> dict:
    entries = bundle.get("entries") if isinstance(bundle.get("entries"), dict) else {}
    count = lambda k: len(bundle[k]) if isinstance(bundle.get(k), dict) else 0       # noqa: E731
    already = sum(1 for k in entries if k in registry)
    return {"submitted_by": str(bundle.get("submitted_by") or "unknown")[:64], "matches": len(entries),
            "already": already, "new": len(entries) - already, "descriptions": count("descriptions"),
            "names": count("names"), "revisions": count("revisions")}


def local_registry() -> Dict[str, dict]:
    try:
        return json.loads((ROOT / "reports" / "verified_registry.json").read_text(encoding="utf-8")).get("entries", {})
    except (OSError, ValueError):
        return {}


# --------------------------------------------------------------------------- #
# The portal
# --------------------------------------------------------------------------- #

def run_import(base: str, user: str, pin: str, bundle: dict, wait: float = 2.0, give_up: float = 6 * 3600) -> dict:
    """The portal's own import (as the button), waited for. Returns the portal's final status."""
    from submit_matches import call
    start = call(base, "/api/import-submission", {"user": user, "pin": pin, "bundle": bundle})
    if not start.get("ok"):
        return {"error": str(start.get("error") or "the portal turned the file down")}
    t0 = time.time()
    last = -1
    while time.time() - t0 < give_up:
        time.sleep(wait)
        st = call(base, "/api/import-status")
        if st.get("done") != last and st.get("total"):
            last = st.get("done")
            print(f"      {st.get('done')} of {st.get('total')} compiled, {st.get('added', 0)} added", end="\r", flush=True)
        if not st.get("running"):
            print(" " * 60, end="\r")
            return st
    return {"error": "the import was still running after six hours"}


def report(st: dict, info: dict) -> str:
    if st.get("error"):
        return f"The file could not be imported: {st['error']}"
    lines = [f"Imported with `portal/scripts/import_issues.py`: every function was compiled again and only exact "
             f"matches were added, credited to whoever made them.", "",
             f"* **{st.get('added', 0)}** of {info['matches']} matches added"
             + (f", {st.get('already', 0)} were already matched" if st.get("already") else "")]
    for k, label in (("described", "descriptions kept"), ("named", "names kept"), ("revised", "better texts kept")):
        if st.get(k):
            lines.append(f"* {st[k]} {label}")
    failed = st.get("failed") or []
    if failed:
        lines += ["", f"<details><summary>{len(failed)} not added</summary>", ""]
        lines += [f"* `{f.get('symbol', '?')}`: {str(f.get('reason', ''))[:200]}" for f in failed[:100]]
        if len(failed) > 100:
            lines.append(f"* ... and {len(failed) - 100} more")
        lines += ["", "</details>"]
    refused = st.get("refused") or []
    if refused:
        lines += ["", f"{len(refused)} description(s) were turned down, for example: {refused[0].get('reason', '')}"]
    lines += ["", "They reach GitHub with the maintainer's next **Submit your work**."]
    return "\n".join(lines)


def comment(repo: str, number: int, body: str) -> bool:
    gh = shutil.which("gh")
    if not gh:
        return False
    p = subprocess.run([gh, "api", f"repos/{repo}/issues/{number}/comments", "-f", f"body={body}"],
                       capture_output=True, text=True)
    return p.returncode == 0


# --------------------------------------------------------------------------- #

def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Import the submissions posted as GitHub issues (maintainers).")
    ap.add_argument("--import", dest="do_import", action="store_true", help="import them (default: dry run)")
    ap.add_argument("--comment", action="store_true", help="with --import: say on each issue what was added")
    ap.add_argument("--issue", type=int, help="only this issue number")
    ap.add_argument("--again", action="store_true", help="also files already reported on")
    ap.add_argument("--portal", default="http://127.0.0.1:8085", help="where your portal is running")
    ap.add_argument("--repo", default=REPO)
    args = ap.parse_args(argv)

    try:
        issues = submission_issues(args.repo, args.issue)
    except (OSError, ValueError) as e:
        print(f"Couldn't read the issues on GitHub: {e}")
        return 1
    if not issues:
        print("No open submission issues.")
        return 0
    registry = local_registry()
    files: List[Tuple[dict, str, str, dict, dict]] = []
    for issue in issues:
        n, who = issue["number"], (issue.get("user") or {}).get("login", "?")
        links = attachments(issue.get("body") or "")
        print(f"#{n} {issue.get('title', '')!s:.70} (opened by {who})")
        if not links:
            print("    no submission file attached")
            continue
        try:
            seen = set() if args.again else done_already(args.repo, n)
        except (OSError, ValueError):
            seen = set()
        for url in links:
            name = url.rsplit("/", 1)[-1]
            try:
                data = _get(url, accept="application/octet-stream")
            except (OSError, ValueError) as e:
                print(f"    {name}: couldn't download it ({e}). Download it by hand and use Import a submission.")
                continue
            sha = hashlib.sha256(data).hexdigest()
            if sha in seen:
                print(f"    {name}: imported already (see the comment on the issue)")
                continue
            bundle, why = read_bundle(data)
            if bundle is None:
                print(f"    {name}: skipped, {why}")
                continue
            info = summary(bundle, registry)
            print(f"    {name}: from {info['submitted_by']}, {info['matches']} matches ({info['new']} not matched here "
                  f"yet), {info['descriptions']} descriptions, {info['names']} names, {info['revisions']} better texts")
            files.append((issue, name, sha, bundle, info))
    if not files:
        print("Nothing to import.")
        return 0
    if not args.do_import:
        print(f"\nDry run: {len(files)} file(s) to import. With the portal running: "
              "python portal/scripts/import_issues.py --import --comment")
        return 0

    from pin_prompt import ask_pin
    from submit_matches import call, check_name
    try:
        call(args.portal, "/api/queue?limit=1")
    except OSError:
        print("The portal isn't answering at", args.portal, "- start it (START_PORTAL.bat) and try again.")
        return 1
    user = input("Your handle (a maintainer's): ").strip()
    pin = ask_pin("Your PIN: ")
    user = check_name(args.portal, user, pin)
    if not user:
        return 1
    total = 0
    for issue, name, sha, bundle, info in files:
        print(f"#{issue['number']} {name}: importing {info['matches']} matches...", flush=True)
        st = run_import(args.portal, user, pin, bundle)
        if st.get("error") and "Only maintainers" in str(st["error"]):
            print("    " + st["error"])
            return 1
        total += int(st.get("added") or 0)
        print(f"    {st.get('added', 0)} added, {st.get('already', 0)} already matched, "
              f"{len(st.get('failed') or [])} not added" + (f" ({st['error']})" if st.get("error") else ""))
        if args.comment and not st.get("error"):
            body = report(st, info) + f"\n\n{MARK}{sha} -->"
            if not comment(args.repo, issue["number"], body):
                print("    (couldn't comment: the gh command isn't signed in here. The comment to paste:)\n" + body)
    print(f"\n{total} match(es) added. Press Submit your work in the portal to send them to GitHub.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
