#!/usr/bin/env python3
"""
Import submissions from GitHub issues or a selected batch pull request.

A contributor without push rights presses Submit your work, gets a submission file and attaches it to a GitHub
issue titled "Submission: ...". Until now a maintainer downloaded each file and pressed Import a submission in
the portal. This does the downloading and the pressing, for every open submission issue at once:

    python portal/scripts/import_issues.py              # dry run: lists the files and what is in them
    python portal/scripts/import_issues.py --import     # imports them through your running portal
    python portal/scripts/import_issues.py --import --comment   # and says on each issue what was added
    python portal/scripts/import_issues.py --issue 401 --import

For automated PC batches (docs/CONTRIBUTING.md), the contributor can generate the PR description with
--pr-body submissions/batch.json. A maintainer previews one PR with --pr NUMBER and imports the reviewed
file with --pr NUMBER --sha256 DIGEST --import. The issue queue never picks up PRs.

Import a submission in the portal still works as before; this is the same thing for many files. The portal's
dashboard does the same with one button for a signed-in maintainer (decomp_portal_server.github_import, which
uses the functions here), commenting and closing each issue when a GitHub token is at hand (gh auth login or
GITHUB_TOKEN).

What keeps it safe:
* Nothing in a submission is trusted. Every function is compiled again by the portal and only exact matches
  are added, exactly as with the button (the same route, /api/import-submission). Nothing from a file is run.
* Only GitHub .json attachments or the single added batch blob on the selected PR are downloaded, at most
  MAX_BYTES each. No PR branch is checked out. PR text supplies no URLs or commands.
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
BATCH_PATH = "submissions/batch.json"
# GitHub's attachment links: https://github.com/user-attachments/files/<n>/<name>.json, and the older
# https://github.com/<owner>/<repo>/files/<n>/<name>.json. Nothing else is downloaded.
ATTACHMENT = re.compile(r"https://github\.com/(?:user-attachments|[\w.-]+/[\w.-]+)/files/\d+/[\w.@()+-]+\.json\b")


# --------------------------------------------------------------------------- #
# GitHub (public reads need no sign-in; a token from GITHUB_TOKEN, GH_TOKEN or gh is used when there is one)
# --------------------------------------------------------------------------- #

_TOKEN: Dict[str, object] = {"value": None, "at": 0.0}
TOKEN_TTL = 600


def github_token() -> str:
    """A GitHub token for this computer's maintainer: GITHUB_TOKEN or GH_TOKEN, else the gh command's own
    sign-in (`gh auth token`), else "". Asked of gh at most every TOKEN_TTL seconds; never printed or stored."""
    env = (os.environ.get("GITHUB_TOKEN") or os.environ.get("GH_TOKEN") or "").strip()
    if env:
        return env
    if _TOKEN["value"] is not None and time.time() - float(_TOKEN["at"]) < TOKEN_TTL:
        return str(_TOKEN["value"])
    token = ""
    gh = shutil.which("gh")
    if gh:
        try:
            p = subprocess.run([gh, "auth", "token"], capture_output=True, text=True, timeout=15)
            token = p.stdout.strip() if p.returncode == 0 else ""
        except (OSError, subprocess.SubprocessError):
            token = ""
    _TOKEN.update(value=token, at=time.time())
    return token


def _get(url: str, limit: int = MAX_BYTES, accept: str = "application/vnd.github+json") -> bytes:
    headers = {"User-Agent": "scarface-decomp-import", "Accept": accept}
    token = github_token() if url.startswith("https://api.github.com/") else ""
    if token:                                  # only ever sent to GitHub's API, never to an attachment address
        headers["Authorization"] = f"Bearer {token}"
    try:
        with urllib.request.urlopen(urllib.request.Request(url, headers=headers), timeout=60) as r:
            data = r.read(limit + 1)
    except urllib.error.HTTPError as e:
        if not token or e.code != 401:
            raise
        headers.pop("Authorization")           # a stale sign-in: public reads work without one
        with urllib.request.urlopen(urllib.request.Request(url, headers=headers), timeout=60) as r:
            data = r.read(limit + 1)
    if len(data) > limit:
        raise ValueError(f"larger than {limit // (1024 * 1024)} MB")
    return data


def api(path: str) -> object:
    return json.loads(_get("https://api.github.com/" + path.lstrip("/")).decode("utf-8"))


def api_write(method: str, path: str, body: dict, token: str) -> object:
    """A signed-in change on GitHub (a comment, closing an issue). Needs a token; raises OSError on failure."""
    req = urllib.request.Request("https://api.github.com/" + path.lstrip("/"), data=json.dumps(body).encode(),
                                 method=method, headers={"User-Agent": "scarface-decomp-import",
                                                         "Accept": "application/vnd.github+json",
                                                         "Content-Type": "application/json",
                                                         "Authorization": f"Bearer {token}"})
    with urllib.request.urlopen(req, timeout=60) as r:
        return json.loads(r.read(MAX_BYTES).decode("utf-8") or "{}")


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


def done_already(repo: str, number: int, *, maintainers_only: bool = False) -> set:
    """Fingerprints of files this script has already reported on in the issue's comments."""
    out = set()
    page = 1
    while True:
        rows = api(f"repos/{repo}/issues/{number}/comments?per_page=100&page={page}")
        if not isinstance(rows, list) or not rows:
            break
        for c in rows:
            if maintainers_only and c.get("author_association") not in ("OWNER", "MEMBER", "COLLABORATOR"):
                continue
            out.update(re.findall(re.escape(MARK) + r"([0-9a-f]{64})", str(c.get("body") or "")))
        if len(rows) < 100:
            break
        page += 1
    return out


def waiting(repo: str = REPO) -> List[dict]:
    """The open submission issues with a file nobody has reported on yet (fewer fingerprint comments than
    attached files), each as {number, title, user, url, files}. A few requests: the list, and the comments of
    the issues that have any."""
    out = []
    for issue in submission_issues(repo):
        links = attachments(issue.get("body") or "")
        if not links:
            continue
        done = done_already(repo, issue["number"]) if issue.get("comments", 1) else set()
        if len(done) >= len(links):
            continue
        out.append({"number": issue["number"], "title": str(issue.get("title") or "")[:200],
                    "user": str((issue.get("user") or {}).get("login") or "?")[:64],
                    "url": str(issue.get("html_url") or f"https://github.com/{repo}/issues/{issue['number']}"),
                    "files": len(links) - len(done)})
    return out


def files_in(repo: str, issue: dict, again: bool = False) -> List[dict]:
    """Each .json attached to an issue, downloaded and read: {url, name, sha, status, why, bundle}. status is
    "new" (a submission to import), "done" (reported on already: the fingerprint is in a comment), "bad" (not
    a submission) or "download" (couldn't be downloaded)."""
    links = attachments(issue.get("body") or "")
    if not links:
        return []
    try:
        seen = set() if again else done_already(repo, issue["number"])
    except (OSError, ValueError):
        seen = set()
    rows = []
    for url in links:
        row = {"url": url, "name": url.rsplit("/", 1)[-1], "sha": "", "status": "new", "why": "", "bundle": None}
        rows.append(row)
        try:
            data = _get(url, accept="application/octet-stream")
        except (OSError, ValueError) as e:
            row.update(status="download", why=str(e))
            continue
        row["sha"] = hashlib.sha256(data).hexdigest()
        if row["sha"] in seen:
            row["status"] = "done"
            continue
        bundle, why = read_bundle(data)
        if bundle is None:
            row.update(status="bad", why=why)
        else:
            row["bundle"] = bundle
    return rows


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


def _unique_keys(pairs):
    obj = {}
    for key, value in pairs:
        if key in obj:
            raise ValueError("duplicate JSON key in batch")
        obj[key] = value
    return obj


def batch_manifest(data: bytes) -> Tuple[dict, str, str]:
    """Use the same checks when preparing a PR and reading one. Hash the exact bytes committed."""
    if len(data) > MAX_BYTES:
        raise ValueError("batch exceeds the file size limit")
    bundle = json.loads(data.decode("utf-8"), object_pairs_hook=_unique_keys)
    if (not isinstance(bundle, dict) or bundle.get("format") != FORMAT
            or type(bundle.get("version")) is not int or bundle["version"] != 1):
        raise ValueError("expected a version 1 portal submission")
    entries = bundle.get("entries")
    if not isinstance(entries, dict) or not entries:
        raise ValueError("expected a non-empty batch of PC matches")
    if any(bundle.get(k, {}) != {} for k in ("names", "descriptions", "revisions")):
        raise ValueError("use a submission issue for bundles with separate names, descriptions or revisions")
    if type(bundle.get("count")) is not int or bundle["count"] != len(entries):
        raise ValueError("batch count does not match its entries")
    for key, entry in entries.items():
        if (not re.fullmatch(r"pc:0x[0-9A-F]{8}", key) or not isinstance(entry, dict)
                or entry.get("bin") != "pc" or entry.get("va") != key[3:]
                or not isinstance(entry.get("code"), str) or not entry["code"].strip()):
            raise ValueError("expected PC address keys with matching bin, va and non-empty code")
    sha = hashlib.sha256(data).hexdigest()
    manifest = "\n".join(["```text", f"SHA-256: {sha}", f"Matches: {len(entries)}", *sorted(entries), "```"])
    if len(manifest) > 65000:
        raise ValueError("too many addresses for a PR description, split the batch")
    return bundle, sha, manifest


def batch_pr(repo: str, number: int, expected: Optional[str], again: bool) -> Tuple[dict, dict]:
    """Read one open submission PR through the base repo. Ignore all contributor-supplied URLs."""
    path = f"repos/{repo}/pulls/{number}"
    pr = api(path)
    if (not isinstance(pr, dict) or pr.get("number") != number or pr.get("state") != "open"
            or pr.get("draft") is not False or (pr.get("base") or {}).get("ref") != "main"
            or not str(pr.get("title") or "").lower().startswith("submission:")):
        raise ValueError("expected an open, ready PR to main titled 'Submission: ...'")
    head = (pr.get("head") or {}).get("sha")
    if not re.fullmatch(r"[0-9a-f]{40}", head or "") or pr.get("changed_files") != 1:
        raise ValueError(f"expected exactly one file, {BATCH_PATH}")
    files = api(f"{path}/files?per_page=2")
    if (not isinstance(files, list) or len(files) != 1 or not isinstance(files[0], dict)
            or files[0].get("status") != "added" or files[0].get("filename") != BATCH_PATH
            or not re.fullmatch(r"[0-9a-f]{40}", files[0].get("sha") or "")):
        raise ValueError(f"the PR must only add {BATCH_PATH}")
    blob = files[0]["sha"]
    data = _get(f"https://api.github.com/repos/{repo}/git/blobs/{blob}", accept="application/vnd.github.raw+json")
    bundle, sha, manifest = batch_manifest(data)
    if expected is not None and expected != sha:
        raise ValueError("the batch differs from the reviewed SHA-256, preview the PR again")
    body = (pr.get("body") or "").replace("\r\n", "\n")
    if body.split("\n\n", 1)[0].strip() != manifest:
        raise ValueError("the PR hash, count or addresses differ, regenerate the description with --pr-body")
    current = api(path)
    if (not isinstance(current, dict) or (current.get("head") or {}).get("sha") != head
            or (current.get("base") or {}).get("ref") != "main"
            or any(current.get(k) != pr.get(k) for k in ("state", "draft", "title", "body", "changed_files"))):
        raise ValueError("the PR changed during download, preview it again")
    done = not again and sha in done_already(repo, number, maintainers_only=True)
    return pr, {"name": BATCH_PATH, "sha": sha, "status": "done" if done else "new", "bundle": bundle}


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
        st = call(base, "/api/import-status", {"user": user, "pin": pin})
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
    lines = ["The portal recompiled new functions and credited each exact match to its contributor.", "",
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


def complete(st: dict, info: dict) -> bool:
    """Only a complete import may carry a fingerprint that suppresses future retries."""
    return (not any(st.get(k) for k in ("running", "error", "failed", "refused", "truncated"))
            and int(st.get("added") or 0) + int(st.get("already") or 0) == info["matches"]
            and st.get("done", info["matches"]) == info["matches"])


def comment_body(st: dict, info: dict, sha: str) -> str:
    """The comment for one imported file, ending with its fingerprint so a later run skips the file."""
    return report(st, info) + (f"\n\n{MARK}{sha} -->" if complete(st, info) else "")


def comment(repo: str, number: int, body: str) -> bool:
    gh = shutil.which("gh")
    if not gh:
        return False
    p = subprocess.run([gh, "api", f"repos/{repo}/issues/{number}/comments", "-f", f"body={body}"],
                       capture_output=True, text=True)
    return p.returncode == 0


def post_comment(repo: str, number: int, body: str, token: str) -> None:
    api_write("POST", f"repos/{repo}/issues/{number}/comments", {"body": body}, token)


def close_issue(repo: str, number: int, token: str) -> None:
    api_write("PATCH", f"repos/{repo}/issues/{number}", {"state": "closed", "state_reason": "completed"}, token)


# --------------------------------------------------------------------------- #

def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Import submission issues (default) or preview one batch PR.")
    ap.add_argument("--import", dest="do_import", action="store_true", help="import them (default: dry run)")
    ap.add_argument("--comment", action="store_true", help="with --import: report results on the issue or PR")
    source = ap.add_mutually_exclusive_group()
    source.add_argument("--issue", type=int, help="only this issue number")
    source.add_argument("--pr", type=int, help="one submission PR number, never merged or closed")
    source.add_argument("--pr-body", type=Path, metavar="FILE", help="print the PR description for a local batch")
    ap.add_argument("--sha256", help="reviewed batch digest (required for --pr with --import)")
    ap.add_argument("--again", action="store_true", help="also files already reported on")
    ap.add_argument("--portal", default="http://127.0.0.1:8085", help="where your portal is running")
    ap.add_argument("--repo", default=REPO)
    args = ap.parse_args(argv)

    if args.sha256 is not None and args.pr is None:
        ap.error("--sha256 requires --pr")
    if args.pr is not None and args.do_import and not args.sha256:
        ap.error("preview with --pr NUMBER first, then supply --sha256 DIGEST with --import")
    if args.pr_body is not None:
        if args.do_import or args.comment or args.again:
            ap.error("--pr-body only prepares a description")
        try:
            with args.pr_body.open("rb") as f:
                _, _, manifest = batch_manifest(f.read(MAX_BYTES + 1))
        except (OSError, ValueError, RecursionError) as e:
            print(f"Invalid batch: {e}", file=sys.stderr)
            return 1
        print(manifest)
        return 0

    batch = None
    try:
        if args.pr is not None:
            pr, batch = batch_pr(args.repo, args.pr, args.sha256, args.again)
            issues = [pr]
            print(f"PR #{args.pr} at {pr['head']['sha']}\nSHA-256: {batch['sha']}")
            print("Addresses:", " ".join(sorted(batch["bundle"]["entries"])))
        else:
            issues = submission_issues(args.repo, args.issue)
    except (OSError, ValueError, RecursionError) as e:
        print(f"Couldn't read the submission on GitHub: {e}")
        return 1
    if not issues:
        print("No open submission issues.")
        return 0
    registry = local_registry()
    files: List[Tuple[dict, str, str, dict, dict]] = []
    for issue in issues:
        n, who = issue["number"], (issue.get("user") or {}).get("login", "?")
        print(f"#{n} {issue.get('title', '')!s:.70} (opened by {who})")
        rows = [batch] if batch else files_in(args.repo, issue, again=args.again)
        if not rows:
            print("    no submission file attached")
            continue
        for row in rows:
            name = row["name"]
            if row["status"] == "download":
                print(f"    {name}: couldn't download it ({row['why']}). Download it by hand and use Import a submission.")
            elif row["status"] == "done":
                print(f"    {name}: imported already (see the comment on #{n})")
            elif row["status"] == "bad":
                print(f"    {name}: skipped, {row['why']}")
            else:
                info = summary(row["bundle"], registry)
                print(f"    {name}: from {info['submitted_by']}, {info['matches']} matches ({info['new']} not matched "
                      f"here yet), {info['descriptions']} descriptions, {info['names']} names, {info['revisions']} "
                      "better texts")
                files.append((issue, name, row["sha"], row["bundle"], info))
    if not files:
        print("Nothing to import.")
        return 0
    if not args.do_import:
        selector = f" --pr {args.pr} --sha256 {batch['sha']}" if batch else ""
        if args.issue is not None:
            selector = f" --issue {args.issue}"
        if args.repo != REPO:
            selector += f" --repo {args.repo}"
        if args.again:
            selector += " --again"
        print(f"\nDry run: {len(files)} file(s) to import. With the portal running: "
              f"python portal/scripts/import_issues.py{selector} --import --comment")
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
    incomplete = False
    for issue, name, sha, bundle, info in files:
        print(f"#{issue['number']} {name}: importing {info['matches']} matches...", flush=True)
        st = run_import(args.portal, user, pin, bundle)
        if batch and not st.get("error"):
            accounted = int(st.get("added") or 0) + int(st.get("already") or 0) + len(st.get("failed") or [])
            if accounted != info["matches"]:
                print("    Incomplete import status. Check the portal before reporting this batch.")
                return 1
        if st.get("error") and "Only maintainers" in str(st["error"]):
            print("    " + st["error"])
            return 1
        total += int(st.get("added") or 0)
        print(f"    {st.get('added', 0)} added, {st.get('already', 0)} already matched, "
              f"{len(st.get('failed') or [])} not added" + (f" ({st['error']})" if st.get("error") else ""))
        if not complete(st, info):
            incomplete = True
            print("    Import incomplete. Review these results before retrying. No completion comment was sent.")
            print(report(st, info))
            continue
        if args.comment:
            body = comment_body(st, info, sha)
            if not comment(args.repo, issue["number"], body):
                print("    (couldn't comment: the gh command isn't signed in here. The comment to paste:)\n" + body)
    print(f"\n{total} match(es) added. Press Submit your work in the portal to send them to GitHub.")
    if incomplete:
        return 1
    if batch:
        print("After publishing the accepted matches, close the batch PR without merging it.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
