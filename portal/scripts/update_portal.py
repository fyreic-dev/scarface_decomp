#!/usr/bin/env python3
"""Update this folder from GitHub, keeping everything saved here (portal/tools/self_update.py says how).

    python portal/scripts/update_portal.py              update now, saying what it did
    python portal/scripts/update_portal.py --check      only say whether GitHub has anything new
    python portal/scripts/update_portal.py --startup    what the launchers run: quiet when there is nothing
                                                        to do, and never stops the portal from starting.
                                                        Exits 3 when the update changed the launcher itself,
                                                        so the launcher starts again from its new text.

SCARFACE_NO_AUTO_UPDATE=1 turns it off. Standard library only.
"""

from __future__ import annotations

import argparse
import json
import os
import socket
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "portal" / "tools"))

import self_update as SU  # noqa: E402

LAUNCHER_CHANGED = 3
# portal/private/update_regenerate.json: the portal reads it when it starts and writes the generated files
# again from the merged registry (decomp_portal_server.regenerate_after_update).


PORTAL_RUNNING = ("Not updated: the portal is running (something answers at port {port}). While it runs it holds "
                  "the files an update replaces open, and an update could stop halfway. Press Update in the portal, "
                  "or close it and run this again.")


def portal_running() -> int:
    """The port the portal answers at on this computer, or 0 when nothing does (SCARFACE_PORT, as the portal)."""
    try:
        port = int(os.environ.get("SCARFACE_PORT", "8085"))
    except ValueError:
        return 0
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=0.5):
            return port
    except OSError:
        return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--check", action="store_true", help="only say whether there is anything new")
    ap.add_argument("--root", type=Path, default=ROOT, help=argparse.SUPPRESS)    # another folder (the tests)
    ap.add_argument("--startup", action="store_true", help="for the launchers: quiet, and never stops the portal from starting")
    args = ap.parse_args(argv)
    try:
        return run(args)
    except Exception as e:  # noqa: BLE001 - an update problem must never keep the portal from starting
        print(f"  [!] Couldn't check GitHub for updates: {e}")
        return 0 if args.startup else 1


def run(args) -> int:
    root = args.root
    mark = root / "portal" / "private" / "update_regenerate.json"
    if args.check:
        st = SU.status(root)
        if st["state"] == "behind":
            print(f"GitHub has {st['behind']} new commit(s)"
                  + (f" with {st['new_matches']:,} new matches" if st["new_matches"] else "")
                  + ". Run this without --check to update.")
        elif st["state"] in ("current", "ahead"):
            print("Up to date with GitHub.")
        else:
            print(st["message"])
        return 0
    if args.startup:
        if SU.disabled():
            return 0
        print("  Checking GitHub for updates...")
    port = portal_running()
    if port:
        print("  [!] " + PORTAL_RUNNING.format(port=port))
        return 0 if args.startup else 1
    res = SU.update(root)
    if res["updated"]:
        print(("  " if res["ok"] else "  [!] ") + res["message"])
        if res.get("backup"):
            print(f"  Your copies of the files it replaced: {res['backup']}")
        if res["regenerate"]:
            mark.parent.mkdir(parents=True, exist_ok=True)
            mark.write_text(json.dumps({"regenerate": True}), encoding="utf-8")
        if args.startup and res.get("launcher_changed"):
            print("  The launcher itself was updated: starting it again.")
            return LAUNCHER_CHANGED
        return 0 if res["ok"] or args.startup else 1
    if res["ok"]:
        if not args.startup:
            print(res["message"])
        return 0
    if args.startup and res["state"] in ("not_a_clone", "no_upstream", "off"):
        return 0                       # said elsewhere (the portal warns about a ZIP download) or nothing to say
    print("  [!] " + res["message"])
    return 0 if args.startup else 1


if __name__ == "__main__":
    sys.exit(main())
