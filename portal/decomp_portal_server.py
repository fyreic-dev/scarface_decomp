#!/usr/bin/env python3
"""
Scarface: The World Is Yours — matching-decompilation portal server.

    python portal/decomp_portal_server.py      (Windows; opens http://127.0.0.1:8085)
    python3 portal/decomp_portal_server.py    (Linux/macOS; runs cl.exe under wibo or Wine)

Environment variables:
    SCARFACE_HOST         interface to listen on (default 127.0.0.1 — local only)
    SCARFACE_PORT         port (default 8085)
    SCARFACE_MAINTAINERS  comma-separated handles allowed to use "Sync to GitHub"
    SCARFACE_NO_BROWSER   set to 1 to not open a browser on start
    SCARFACE_DEFAULT_HANDLE  editable sign-in suggestion for a personal portal
    SCARFACE_READY_FOLDER    trusted local PC proposals for a maintainer on 127.0.0.1
    SCARFACE_REPO_URL     GitHub page linked from the site (default: this checkout's "origin" remote)

Verification rules live in portal/tools/msvc_verify.py and are shared with portal/verify.py and
portal/scripts/reverify_all.py. Progress and the leaderboard are computed from
reports/verified_registry.json — never from hard-coded numbers.
"""

from __future__ import annotations

import base64
import datetime as dt
import hashlib
import hmac
import json
import os
import queue as queue_mod
import re
import secrets
import stat
import struct
import subprocess
import sys
import threading
import time
import urllib.error
import urllib.parse
import urllib.request
from collections import Counter, defaultdict
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from typing import Dict, List, Optional, Tuple

PORTAL_DIR = Path(__file__).resolve().parent         # portal/: the server, its page and tools
BASE_DIR = PORTAL_DIR.parent                          # the project folder: binaries/, reports/, ...
sys.path.insert(0, str(PORTAL_DIR / "tools"))

import msvc_verify as MV  # noqa: E402
import descriptions as DESC  # noqa: E402
from disasm_synth import disassemble, synthesize_all, synthesize_cpp  # noqa: E402
import decompme as DME  # noqa: E402
import lookalikes as LA  # noqa: E402
import game_files as GF  # noqa: E402
import names as NAMES  # noqa: E402
import class_merge as CM  # noqa: E402
import error_reports as ER  # noqa: E402
import xb_to_pc as X2P  # noqa: E402
import claims_client as CLAIMS_CLIENT  # noqa: E402
import good_first as GOOD  # noqa: E402
import readability as READ  # noqa: E402
import discord_feed as DISCORD  # noqa: E402
import media as MEDIA  # noqa: E402
import p3d_gltf as P3G  # noqa: E402
import blender_export as BX  # noqa: E402
import movies as MOVIES  # noqa: E402
import textures as TEXTURES  # noqa: E402
import game_assets as GA  # noqa: E402
import web_security as WS  # noqa: E402
sys.path.insert(0, str(PORTAL_DIR / "scripts"))
import extract_scripts as ES  # noqa: E402
import import_issues as II  # noqa: E402
import submit_matches as SM  # noqa: E402
import maintainer_work as MW  # noqa: E402
import registry_outputs as RO  # noqa: E402
from registry_outputs import replace_file, temporary_for, write_outputs  # noqa: E402
from sf_binaries import BinaryImage  # noqa: E402
import ps2_binary as PB  # noqa: E402
import ps2_shapes as PSH  # noqa: E402
import ps2_overlay as PO  # noqa: E402
import registry_store as RS  # noqa: E402
import self_update as SU  # noqa: E402
import ps2_verify as PV  # noqa: E402
from cpp_policy import check_genuine_cpp, format_violations  # noqa: E402

BINARIES = {
    "pc": BASE_DIR / "binaries" / "Scarface.exe",
    "xb": BASE_DIR / "binaries" / "default.xbe",
    "proto": BASE_DIR / "binaries" / "game.xbe",
    "ps2": BASE_DIR / "binaries" / "SLUS_211.11",
    # the PS2 program's code overlays, copied out of the PS2 disc at start (portal/scripts/extract_scripts.py)
    **{o.bin: PO.path_for(BASE_DIR / "binaries", o.bin) for o in PO.OVERLAYS},
}
RECON_DIR = BASE_DIR / "reconstructed_src"
REPORTS_DIR = BASE_DIR / "reports"
PRIVATE_DIR = PORTAL_DIR / "private"                   # gitignored
AUTH_JSON = PRIVATE_DIR / "contributor_tokens.json"
LEGACY_AUTH_JSON = REPORTS_DIR / "contributor_tokens.json"
REGISTRY_JSON = REPORTS_DIR / "verified_registry.json"
QUEUE_JSON = REPORTS_DIR / "full_remaining_queue.json"
OVERLAY_JSON = REPORTS_DIR / "task_progress_state.json"
AUDIT_JSON = REPORTS_DIR / "decomp_audit_log.json"
CLAIMS = CLAIMS_CLIENT.Claims(PORTAL_DIR / "claims_service.json", PRIVATE_DIR / "claims_secret.json")
ERRORS_LOG = PRIVATE_DIR / "portal_errors.log"         # this computer's error reports (gitignored; never sent by the portal)
PARTIAL_CPP = RECON_DIR / "Partial_Proven_Checkpoints.cpp"
INDEX_HTML = PORTAL_DIR / "website_kit" / "index.html"
HANDOFF_MD = BASE_DIR / "docs" / "SCARFACE_DECOMP_AI_HANDOFF.md"
INCLUDE_DIR = RECON_DIR / "include"
SCRIPTS_DIR = BASE_DIR / "binaries" / "scripts_and_data"
# Sounds, textures, models, videos: copied out of the person's own game files, for their own use only
GAME_FILES = GA.Job(BASE_DIR / "binaries")
BLENDER = BX.CityJob(BASE_DIR / "binaries")


class _Kept:
    """The last few decoded sounds (or made movies), up to a size, the most recently used kept."""

    def __init__(self, limit: int):
        self.limit, self.size, self._items, self._lock = limit, 0, {}, threading.Lock()

    def get(self, key):
        with self._lock:
            hit = self._items.pop(key, None)
            if hit is not None:
                self._items[key] = hit                  # most recently used last
            return hit[0] if hit is not None else None

    def put(self, key, value, size: int) -> None:
        with self._lock:
            old = self._items.pop(key, None)
            if old is not None:
                self.size -= old[1]
            self._items[key] = (value, size)
            self.size += size
            while self.size > self.limit and len(self._items) > 1:
                _k, (_v, n) = next(iter(self._items.items()))
                del self._items[_k]
                self.size -= n


SOUNDS = _Kept(400 << 20)
MOVIES_JOB = MOVIES.MovieJob(BASE_DIR / "binaries")
TEXTURE_JOB = TEXTURES.TextureJob(BASE_DIR / "binaries")
SPEED_FILE = BASE_DIR / "binaries" / "portal_speed.json"


def _an_hour(h) -> bool:
    return isinstance(h, (int, float)) and not isinstance(h, bool) and 0 <= h <= 24


def speed_settings() -> dict:
    """The Speed switches (binaries/portal_speed.json): every processor core, and the graphics card; and the
    In Blender box's choices: the Xbox tones, frames a second, and the city's time of day (None: as stored) and weather."""
    try:
        d = json.loads(SPEED_FILE.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        d = {}
    return {"cores": d.get("cores") is not False, "gpu": d.get("gpu") is not False, "xbox_look": d.get("xbox_look") is True,
            "fps": d.get("fps") if d.get("fps") in BX.FRAME_RATES else 30,
            "city_hour": d.get("city_hour") if _an_hour(d.get("city_hour")) else None,
            "city_weather": "rain" if d.get("city_weather") == "rain" else "clear"}


def apply_texture_look(on: bool) -> None:
    """Exports for Blender give PC textures the Xbox's tones when on. Kept in the environment so the city
    export's helper processes, started from this one, do the same."""
    if on:
        os.environ[BX.P3G.LOOK_ENV] = "xbox"
    else:
        os.environ.pop(BX.P3G.LOOK_ENV, None)


GAME_FILES.use_cores = lambda: speed_settings()["cores"]
BLENDER.use_cores = lambda: speed_settings()["cores"]
MOVIES_JOB.use_gpu = lambda: speed_settings()["gpu"]
apply_texture_look(speed_settings()["xbox_look"])
# a copy moves the files the exports read: never at the same time
GAME_FILES.busy = lambda: ("The city is being exported for Blender from your copied files. Wait for it to "
                           "finish, or stop it, then copy." if BLENDER.running else
                           "The textures are being exported from your copied files. Wait for that to finish, "
                           "or stop it, then copy." if TEXTURE_JOB.running else "")
BLENDER.busy = lambda: ("Your game files are being copied. Export the city when that's done."
                        if GAME_FILES.running else "")
TEXTURE_JOB.busy = lambda: ("Your game files are being copied. Export the textures when that's done."
                            if GAME_FILES.running else "")

HOST = os.environ.get("SCARFACE_HOST", "127.0.0.1")
PORT = int(os.environ.get("SCARFACE_PORT", "8085"))
FOUNDER = "RRutherrfordd (Founder)"
# Local publishing is opt-in. A public install has no implicit administrator.
MAINTAINERS = {h.strip() for h in os.environ.get("SCARFACE_MAINTAINERS", "").split(",")
               if h.strip() and HOST == "127.0.0.1"}
MIN_NEW_PIN_LEN = 8
MAX_BODY = 48 * 1024 * 1024
OVERLAY_SCORER = "msvc_verify_v2"        # checkpoints scored by the old (truncating) verifier are reset

STATE_LOCK = threading.RLock()
AUTH_LOCK = threading.Lock()
_PROVEN_NAMES = {}   # login proof for repeated API calls, bound to the local verifier and service
ALL_TASKS: List[dict] = []
TASK_BY_ID: Dict[str, dict] = {}
REGISTRY: dict = {"entries": {}}
_IMAGES: Dict[str, Optional[BinaryImage]] = {}
_FAILS: Dict[str, List[float]] = {}
_COMPILER: Dict[str, str] = {}
GROUPS: Dict[str, List[dict]] = {}          # look-alike group id -> tasks (portal/tools/lookalikes.py)
BY_SYMBOL: Dict[str, List[dict]] = {}       # "Class::vfunc_NN" -> the same method in each build
PS2_BY_TWIN: Dict[int, List[dict]] = {}     # Xbox address -> PS2 functions paired with it
BUILD_NAMES = {"xb": "the retail Xbox game", "pc": "the PC game", "proto": "the April 2006 prototype",
               "ps2": "the PS2 game", **{b: PO.describe_bin(b) for b in PO.BINS}}
BIN_ORDER = ("xb", "pc", "proto", "ps2") + PO.BINS
PORT_STATUS: Dict[str, dict] = {}           # task id -> progress of carrying its match to its look-alikes
PORT_JOBS: "queue_mod.Queue" = queue_mod.Queue()
PORT_MAX = int(os.environ.get("SCARFACE_LOOKALIKE_MAX", "1000"))

if (BASE_DIR / "private").is_dir() and not PRIVATE_DIR.exists():   # older copies kept it at the top
    (BASE_DIR / "private").rename(PRIVATE_DIR)
for d in (RECON_DIR, REPORTS_DIR, PRIVATE_DIR):
    d.mkdir(parents=True, exist_ok=True)


# =========================================================================== #
# Small utilities
# =========================================================================== #

def now_ts() -> int:
    return int(time.time())


def stamp() -> str:
    return dt.datetime.now().strftime("%Y-%m-%d %H:%M:%S")


def read_json(path: Path, default):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except Exception:
        return default


def write_json(path: Path, obj) -> None:
    tmp = temporary_for(path)
    tmp.write_text(json.dumps(obj, indent=2), encoding="utf-8")
    replace_file(tmp, path)


BINARY_PROBLEMS: Dict[str, str] = {}    # lane -> why its file in binaries/ is refused


def image_for(b: str) -> Optional[BinaryImage]:
    """The game file for a lane, or None if it is missing or not the accepted US version
    (docs/GAME_VERSIONS.md): matches against any other copy would not count."""
    if b not in _IMAGES:
        p = BINARIES.get(b)
        img = None
        if b in PO.BY_BIN:                  # an overlay: the PS2 program with it loaded
            base = image_for("ps2")
            problem = PO.refusal(p, b) if p else None
            if problem:
                BINARY_PROBLEMS[b] = problem
            elif base is not None and p.exists():
                img = PB.Ps2Image.with_overlay(base, p.read_bytes(), p.name)
        elif p and p.exists():
            problem = GF.refusal(p)
            if problem:
                BINARY_PROBLEMS[b] = problem
            else:
                img = PB.Ps2Image(p) if b == "ps2" else BinaryImage(p)
        _IMAGES[b] = img
    return _IMAGES[b]


def accepted_binaries() -> Dict[str, Path]:
    return {b: p for b, p in BINARIES.items() if image_for(b)}


def compiler_version() -> str:
    if "v" not in _COMPILER:
        _COMPILER["v"] = MV.compiler_version()
    return _COMPILER["v"]


def compiler_build() -> str:
    """'13.10.3052' or '13.10.3077': stored with each match, so a match made with either Toolkit release
    can be told apart later."""
    m = re.search(r"Version (\d+\.\d+\.\d+)", compiler_version())
    return m.group(1) if m else ""


# =========================================================================== #
# Contributor handles + PINs (private/contributor_tokens.json, never committed)
# =========================================================================== #

def _kdf(pin: str, salt: bytes) -> Tuple[str, str]:
    try:
        from argon2.low_level import Type, hash_secret_raw
        raw = hash_secret_raw(secret=pin.encode(), salt=salt, time_cost=3, memory_cost=65536,
                              parallelism=2, hash_len=32, type=Type.ID)
        return "argon2id", raw.hex()
    except ImportError:
        return "pbkdf2", hashlib.pbkdf2_hmac("sha256", pin.encode(), salt, 300_000).hex()


def _make_token(pin: str) -> str:
    salt = secrets.token_bytes(16)
    scheme, h = _kdf(pin, salt)
    return f"{scheme}${salt.hex()}${h}"


def _check_token(stored: str, user: str, pin: str) -> Tuple[bool, bool]:
    """(matches, is_legacy_format)."""
    parts = stored.split("$")
    if len(parts) == 3:                                          # current: scheme$salt$hash
        scheme, salt_hex, want = parts
        salt = bytes.fromhex(salt_hex)
        if scheme == "argon2id":
            try:
                from argon2.low_level import Type, hash_secret_raw
            except ImportError:
                raise RuntimeError("This handle's PIN was stored with Argon2; run: pip install argon2-cffi")
            got = hash_secret_raw(secret=pin.encode(), salt=salt, time_cost=3, memory_cost=65536,
                                  parallelism=2, hash_len=32, type=Type.ID).hex()
        else:
            got = hashlib.pbkdf2_hmac("sha256", pin.encode(), salt, 300_000).hex()
        return hmac.compare_digest(got, want), False
    legacy_salt = ("scarface_decomp_salt_" + user.lower()).encode()
    if len(parts) == 2 and parts[0] == "argon2id":               # old: deterministic salt
        try:
            from argon2.low_level import Type, hash_secret_raw
        except ImportError:
            raise RuntimeError("This handle's PIN was stored with Argon2; run: pip install argon2-cffi")
        got = hash_secret_raw(secret=pin.encode(), salt=legacy_salt, time_cost=3, memory_cost=65536,
                              parallelism=2, hash_len=32, type=Type.ID).hex()
        return hmac.compare_digest(got, parts[1]), True
    if len(parts) == 2 and parts[0] == "pbkdf2":
        got = hashlib.pbkdf2_hmac("sha256", pin.encode(), legacy_salt, 200_000).hex()
        return hmac.compare_digest(got, parts[1]), True
    if len(stored) == 64:                                        # oldest: sha256(user:pin)
        got = hashlib.sha256((user.lower() + ":" + pin).encode()).hexdigest()
        return hmac.compare_digest(got, stored), True
    return False, False


def _migrate_legacy_auth() -> None:
    if LEGACY_AUTH_JSON.exists() and not AUTH_JSON.exists():
        os.replace(LEGACY_AUTH_JSON, AUTH_JSON)
        print(f"[*] Moved {LEGACY_AUTH_JSON.name} to private/ (it must not be committed).")


_HANDLE_RE = re.compile(r"^[A-Za-z0-9][A-Za-z0-9 _.\-()']{1,39}$")     # for new handles; old ones keep working


def _edits(a: str, b: str) -> int:
    """Letters to add, remove or change to turn a into b (Levenshtein distance)."""
    prev = list(range(len(b) + 1))
    for i, ca in enumerate(a, 1):
        cur = [i]
        for j, cb in enumerate(b, 1):
            cur.append(min(prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + (ca != cb)))
        prev = cur
    return prev[-1]


def known_contributors() -> set:
    """Every contributor name this computer knows: its own handles, everyone credited in the registry, and the
    names reports/contributor_aliases.json merges."""
    names = set(read_json(AUTH_JSON, {}) or {})
    for e in REGISTRY.get("entries", {}).values():
        for f in ("verified_by", "revised_by"):
            if e.get(f):
                names.add(str(e[f]))
    try:
        al = json.loads((REPORTS_DIR / "contributor_aliases.json").read_text(encoding="utf-8")).get("aliases", {})
        names |= set(al) | set(al.values())
    except (OSError, ValueError, AttributeError):
        pass
    return names


def similar_contributor(user: str) -> str:
    """For a new name one or two letters away from a contributor's (a typo, most likely): that contributor's
    name, as they write it. "" when there is none or the name is already someone's."""
    low = user.strip().lower()
    names = known_contributors()
    if any(n.lower() == low for n in names):
        return ""
    base = lambda n: re.sub(r"\s*\([^)]*\)\s*$", "", n).strip().lower()  # noqa: E731  "(Founder)" aside
    best, dist = "", 99
    for n in names:
        a, b = base(user), base(n)
        if min(len(a), len(b)) < 5:
            continue
        d = 0 if a == b else _edits(a, b)
        if d <= 2 and d < dist:
            best, dist = n, d
    return best


def _name_key(name: str) -> str:
    return name.casefold().replace(" ", "")


def _prove_name(user: str, pin: str, token: str, login: bool) -> Tuple[bool, str]:
    url = CLAIMS.url()
    proof = _PROVEN_NAMES.get(user)
    if token and not login and proof and proof[:3] == (AUTH_JSON, url, token) and proof[3] > time.monotonic():
        return True, ""
    _PROVEN_NAMES.pop(user, None)
    key = _name_key(user)
    reserved = key in {_name_key(FOUNDER), _name_key(FOUNDER.split()[0])} or bool(
        re.search(r"\((founder|owner|admin|maintainer)\)", key))
    if not token and any(_name_key(n) == key for n in known_contributors()):
        reserved = True
    if not url:
        # Explicit standalone mode is for isolated work and tests. Never reclaim a public identity.
        if (os.environ.get("SCARFACE_CLAIMS_URL", "").lower() == "off"
                and not reserved and user not in MAINTAINERS):
            return True, ""
        return False, "Connect to the shared name list to verify this account."
    return CLAIMS.identify(user, pin, register=not reserved and user not in MAINTAINERS,
                           local_verified=bool(token))


def authenticate(user: str, pin: str, allow_register: bool = True, confirm_new: bool = False,
                 login: bool = False) -> Tuple[bool, str]:
    if not isinstance(user, str) or not isinstance(pin, str):
        return False, "Enter a name and PIN."
    user = (user or "").strip()
    pin = (pin or "").strip()
    if not user or not pin:
        return False, "Sign in with a handle and PIN first."
    if len(user) > 64 or any(ord(c) < 32 for c in user):
        return False, "Handles are 1-64 printable characters."
    if len(pin) > 128:
        return False, "PIN is too long."
    with AUTH_LOCK:
        _migrate_legacy_auth()
        fails = [t for t in _FAILS.get(user.lower(), []) if t > time.time() - 600]
        if len(fails) >= 8:
            return False, "Too many failed attempts for this handle; wait 10 minutes."
        auth = read_json(AUTH_JSON, {})
        existing = next((k for k in auth if _name_key(k) == _name_key(user)), None)
        if existing is not None and existing != user:
            return False, f"Handle '{existing}' is already registered (handles are not case-sensitive)."
        if existing is not None:
            try:
                ok, legacy = _check_token(auth[existing], existing, pin)
            except RuntimeError as e:
                return False, str(e)
            if not ok:
                _FAILS[user.lower()] = fails + [time.time()]
                return False, "This name is locked with a different PIN. Use your original PIN or ask a maintainer for help."
            ok, why = _prove_name(user, pin, auth[existing], login)
            if not ok:
                _FAILS[user.lower()] = fails + [time.time()]
                return False, why
            if legacy:
                auth[existing] = _make_token(pin)
                write_json(AUTH_JSON, auth)
            if user not in _PROVEN_NAMES:
                _PROVEN_NAMES[user] = (AUTH_JSON, CLAIMS.url(), auth[existing], time.monotonic() + 900)
            _FAILS.pop(user.lower(), None)
            return True, "OK"
        if not allow_register:
            return False, "Unknown handle."
        if not _HANDLE_RE.match(user):
            return False, ("Handles use letters, numbers, spaces and _ . - ( ) ' and are 2-40 characters long, "
                           "starting with a letter or number.")
        if len(pin) < MIN_NEW_PIN_LEN:
            return False, f"New handles need a PIN/password of at least {MIN_NEW_PIN_LEN} characters."
        near = "" if confirm_new else similar_contributor(user)
        if near:
            return False, (f"Nobody is called '{user}' yet, but '{near}' is: did you mean '{near}'? A different spelling "
                           "starts a separate name on the leaderboard. To start the new name anyway, confirm it.")
        ok, why = _prove_name(user, pin, "", login)
        if not ok:
            _FAILS[user.lower()] = fails + [time.time()]
            return False, why
        auth[user] = _make_token(pin)
        write_json(AUTH_JSON, auth)
        _PROVEN_NAMES[user] = (AUTH_JSON, CLAIMS.url(), auth[user], time.monotonic() + 900)
        _FAILS.pop(user.lower(), None)
        return True, "Registered"


# =========================================================================== #
# Verified registry, progress, leaderboard
# =========================================================================== #

def load_registry() -> None:
    global REGISTRY
    # the live registry (the PC game) plus the archived builds (reports/archive/): those are read for help (an
    # Xbox twin's C++, look-alikes) and shown as matched, but never written again (portal/tools/registry_store.py)
    REGISTRY = RS.read(REGISTRY_JSON)
    REGISTRY.setdefault("entries", {})


ARCHIVED_HELP = ("The project works on the PC game only for now: the Xbox game, the April 2006 prototype and the "
                 "PS2 game are archived (reports/archive/), so their functions aren't queued or recorded. "
                 "Pick a PC function.")


def archived(t: dict) -> bool:
    """t's build is archived: read for help, never claimed, recorded or described."""
    return not RS.is_active(t.get("bin", ""), REGISTRY_JSON)


DEFAULT_REPO_URL = "https://github.com/scarface-decomp/scarface_decomp"


def repo_url() -> str:
    """The GitHub page for this checkout: SCARFACE_REPO_URL, else the "origin" remote, else the default."""
    env = os.environ.get("SCARFACE_REPO_URL", "").strip()
    if env:
        return env.rstrip("/")
    try:
        out = subprocess.run(["git", "remote", "get-url", "origin"], cwd=BASE_DIR, capture_output=True,
                             text=True, timeout=10).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        out = ""
    m = re.match(r"^(?:https://|git@)(github\.com)[/:]([^/\s]+)/([^/\s]+?)(?:\.git)?/?$", out)
    return f"https://github.com/{m.group(2)}/{m.group(3)}" if m else DEFAULT_REPO_URL


REPO_URL = repo_url()


def task_key(t: dict) -> str:
    return f"{t['bin']}:0x{t['fva_int']:08X}"


_LISTED: Dict[str, int] = {}


def listed_totals() -> Dict[str, int]:
    """How many functions each version has, from the project's own lists (reconstructed_src/). The count for a
    version whose game file isn't in binaries/: its functions aren't in the work queue then, and without
    this the matched ones would look like all there are ("1,590 of 1,590, 100%")."""
    if not _LISTED:
        try:
            _LISTED.update({b: len(fns) for b, fns in RO.known_from_files(RECON_DIR).items()})
        except Exception:  # noqa: BLE001 - the lists are a help, never a reason not to start
            pass
        _LISTED.setdefault("", 0)
    return _LISTED


def progress() -> dict:
    """The headline numbers are the released game on PC and Xbox (one compiler, one code base). The April 2006
    prototype (unreleased code) and the PS2 game (another compiler) are counted on their own rows,
    under "prototype" and "ps2"."""
    entries = REGISTRY.get("entries", {})
    by_bin = Counter(e["bin"] for e in entries.values())
    retail = [e for e in entries.values() if e["bin"] != "proto" and not PO.is_ps2(e["bin"])]
    left = Counter(t["bin"] for t in ALL_TASKS if t["status"] != "VERIFIED")
    have = set(accepted_binaries())
    missing = [b for b in ("xb", "pc") if b not in have]
    # a version whose game file isn't here still has all its functions: count them from the project's lists
    for b in ("xb", "pc", "proto"):
        if b not in have and not left.get(b):
            left[b] = max(0, listed_totals().get(b, 0) - by_bin.get(b, 0))
    remaining = sum(n for b, n in left.items() if b != "proto" and not PO.is_ps2(b))
    ps2_left = sum(1 for t in ALL_TASKS if t["status"] != "VERIFIED" and PO.is_ps2(t["bin"]))
    ps2_done = sum(n for b, n in by_bin.items() if PO.is_ps2(b))       # the program and its overlays
    total = remaining + len(retail)
    proto_left = left.get("proto", 0)
    proto_done = by_bin.get("proto", 0)
    # The PC game, the main target: functions and, the honest measure, bytes of its code.
    pc_done = [e for e in entries.values() if e["bin"] == "pc"]
    pc_open = [t for t in ALL_TASKS if t["bin"] == "pc" and t["status"] != "VERIFIED"]
    pc_bytes = sum(int(e.get("size", 0)) for e in pc_done)
    pc_total_bytes = pc_bytes + sum(int(t.get("size") or 0) for t in pc_open)
    pc_total = len(pc_done) + (len(pc_open) or left.get("pc", 0))
    return {
        "pc": {"matched": len(pc_done), "total": pc_total, "matched_bytes": pc_bytes, "total_bytes": pc_total_bytes,
               "percent_bytes": round(pc_bytes / pc_total_bytes * 100.0, 2) if pc_total_bytes else 0.0},
        "matched_functions": len(retail),
        "no_game": "pc" in missing,         # nothing to work on until the PC game is in binaries/
        "total_functions": total,
        "matched_percent": round(len(retail) / total * 100.0, 2) if total else 0.0,
        "matched_bytes": sum(int(e.get("size", 0)) for e in retail),
        "by_binary": {"pc": by_bin.get("pc", 0), "xbox": by_bin.get("xb", 0), "proto": proto_done, "ps2": ps2_done},
        "prototype": {"matched": proto_done, "total": proto_done + proto_left},
        "ps2": {"matched": ps2_done, "total": ps2_done + ps2_left,
                "matched_bytes": sum(int(e.get("size", 0)) for e in entries.values() if PO.is_ps2(e["bin"])),
                "compiler": PV.COMPILER},
        "total_label": "verified / (verified + functions in the work queue), retail PC and Xbox",
        "compiler": compiler_version(),
    }


def error_report(exc: BaseException, where: str) -> Optional[dict]:
    """Keep a report of something the server could not finish; what the page needs of it (tools/error_reports.py)."""
    try:
        head = _git_head()
        return ER.public(ER.record(exc, where, version=(head or "")[:8] or None, log=ERRORS_LOG, root=BASE_DIR))
    except Exception:  # noqa: BLE001 - reporting an error must never be the second error
        return None


def leaderboard() -> dict:
    import contributors as people            # one name per person (reports/contributor_aliases.json)
    c = people.count(REGISTRY.get("entries", {}).values(), unattributed="Imported (unattributed)")
    return dict(c.most_common())


def leaderboard_bytes() -> dict:
    """Bytes of machine code matched per person, largest first: the dashboard ranks people by this, since a
    long function is more work than a short one (the public site does the same)."""
    import contributors as people
    c = people.bytes_by(REGISTRY.get("entries", {}).values())
    return dict(sorted(c.items(), key=lambda kv: (-kv[1], kv[0].lower())))


def append_audit(entry: dict) -> None:
    log = read_json(AUDIT_JSON, [])
    log.insert(0, entry)
    write_json(AUDIT_JSON, log[:250])


# =========================================================================== #
# Work queue
# =========================================================================== #

def tier_meta(size: int) -> dict:
    from queue_builder import tier
    return tier(size)


def matched_tasks(tasks: List[dict], have) -> List[dict]:
    """A queue built on this computer starts with the functions still to do, so the ones matched before it
    was built (everything that came with the download) aren't in it. Without them a matched function can't
    be opened or tidied here, isn't shown to the AI as a classmate, and is never tried on its look-alikes.
    Returns a task for each of those, made from the registry."""
    from queue_builder import CODE_CHECK, LANES, tier
    there = {task_key(t) for t in tasks if "fva_int" in t and t.get("bin")}
    out = []
    for key, e in REGISTRY["entries"].items():
        b = e.get("bin")
        if key in there or b not in have or b not in LANES:
            continue
        try:
            va, size = int(str(e["va"]), 16), int(e["size"])
        except (KeyError, ValueError):
            continue
        t = {"id": LANES[b][0] + f"{va:08X}", "bin": b, "lane": LANES[b][1], "symbol": e.get("symbol") or f"sub_{va:08X}",
             "match_substr": e.get("match") or "", "va": f"{LANES[b][2]}0x{va:08X}", "fva_int": va, "size": size,
             "flags": e.get("flags") or "", "status": "UNCLAIMED", "claimed_by": "",     # load_tasks marks it matched
             "hint": f"Matched; {size} bytes.", "code_check": CODE_CHECK}
        t.update(tier(size))
        out.append(t)
    return out


def starts_not_queued(tasks: list, have) -> int:
    """How many function starts of reports/extra_function_starts.json, for the game files that are here, are
    neither in the queue nor matched: more than a handful means the queue was built before the list grew."""
    listed = read_json(BASE_DIR / "reports" / "extra_function_starts.json", {}) or {}
    there = {task_key(t) for t in tasks or [] if "fva_int" in t and t.get("bin")} | set(REGISTRY["entries"])
    there |= never_queued()             # listed later as library code or not a function start: not missing
    n = 0
    for b, starts in (listed.get("starts") or {}).items():
        if b in have:
            n += sum(1 for v in starts if f"{b}:0x{int(v, 16):08X}" not in there)
    return n


NEVER_QUEUED: set = set()      # filled by load_tasks


def never_queued() -> set:
    """Keys of the starts that are not functions to match: reports/queue_exclusions.json (library code, false
    starts, functions the copy protection cut into) and the matches withdrawn in reports/reopened_matches.json.
    A queue built before one was listed still holds it; left in, it could be matched again, or have a
    look-alike's code copied onto it."""
    out = set()
    from queue_builder import protection_lifted
    lifted = protection_lifted(BASE_DIR / "binaries")      # the game's own bytes are known for them here
    for b, rows in (read_json(REPORTS_DIR / "queue_exclusions.json", {}) or {}).get("starts", {}).items():
        for r in rows:
            if lifted and isinstance(r, dict) and r.get("kind") == "protection":
                continue
            try:
                out.add(f"{b}:0x{int(str(r['va']), 16):08X}")
            except (KeyError, TypeError, ValueError):
                pass
    for r in (read_json(REPORTS_DIR / "reopened_matches.json", {}) or {}).get("matches", []):
        if lifted and isinstance(r, dict) and r.get("kind") == "protection":
            continue
        if isinstance(r, dict) and r.get("kind") == "cleanroom":   # withdrawn for its names, to be matched again
            continue
        if isinstance(r, dict) and r.get("key"):
            out.add(r["key"])
    return out


def load_tasks() -> None:
    global ALL_TASKS, TASK_BY_ID
    tasks = read_json(QUEUE_JSON, None)
    have = accepted_binaries()
    missing_lanes = sorted(b for b in have if not any(t.get("bin") == b for t in tasks or []))
    # the PC game's encrypted code became readable (the protection-removed copy was put beside the
    # official file, portal/tools/pc_reference.py) after this queue was built: its functions are not in it
    from queue_builder import PC_PLAINTEXT
    pc_grew = bool(tasks) and "pc" in have and getattr(image_for("pc"), "reference", None) is not None \
        and not any(t.get("bin") == "pc" and t.get("fva_int", PC_PLAINTEXT[0]) < PC_PLAINTEXT[0] for t in tasks)
    # ... or the list of PC starts grew since (reports/extra_function_starts.json): matches of the new ones
    # would be turned away as "not a function of the queue"
    listed_more = False
    if tasks and "pc" in have and not pc_grew and os.environ.get("SCARFACE_KEEP_QUEUE") != "1":
        try:
            listed = {t.get("fva_int") for t in tasks if t.get("bin") == "pc"}
            listed |= {int(k.split(":")[1], 16) for k in REGISTRY.get("entries", {}) if k.startswith("pc:")}
            seeds = (read_json(REPORTS_DIR / "extra_function_starts.json", {}) or {}).get("starts", {}).get("pc", [])
            lo, hi = PC_PLAINTEXT if getattr(image_for("pc"), "reference", None) is None else (0x00401000, PC_PLAINTEXT[1])
            new = [s for s in seeds if lo <= int(s, 16) < hi and int(s, 16) not in listed]
            pc_grew = listed_more = len(new) > 50      # a few never become tasks (not compiler code, or inside another)
        except (ValueError, TypeError, AttributeError):
            pass
    if not tasks or missing_lanes or pc_grew:
        from queue_builder import build_queue, seed_data
        if not tasks:
            print("[*] Building the work queue from the game files (first run; takes a few minutes)...")
        elif listed_more and not missing_lanes:
            print("[*] The list of PC functions has grown since this work queue was built; rebuilding it "
                  "(several minutes)...")
        elif pc_grew and not missing_lanes:
            print("[*] All of the PC game's code can be read now; adding its functions to the work queue "
                  "(several minutes)...")
        else:
            names = ", ".join(BINARIES[b].name for b in missing_lanes)
            print(f"[*] New game files found ({names}); adding their functions to the work queue (a few minutes)...")
        sizes = {k: int(e.get("size") or 0) for k, e in REGISTRY["entries"].items()}
        tasks = build_queue(have, tasks, sizes, progress=print, **seed_data(BASE_DIR))
        write_json(QUEUE_JSON, tasks)
    missing = starts_not_queued(tasks, have)
    if missing > 50:
        print(f"[!] {missing:,} functions listed in reports/extra_function_starts.json are not in your work queue "
              "(the list grew since your queue was built). Close the portal and run:  "
              "python portal/tools/queue_builder.py  (a few minutes), then start it again.")
    done = matched_tasks(tasks, have)
    if done:
        print(f"[*] Adding {len(done):,} functions that are already matched, so they can be opened, tidied and "
              "tried on their look-alikes...")
        tasks += done
    verified = set(REGISTRY["entries"])
    tasks = drop_non_code(tasks, verified)
    tasks = drop_listed_nonstarts(tasks, verified)
    if any("lookalikes" not in t for t in tasks if "fva_int" in t):
        images = {b: image_for(b) for b in BIN_ORDER if image_for(b)}
        if images:
            print("[*] Grouping look-alike functions (once; about 15 seconds)...")
            LA.annotate([t for t in tasks if "fva_int" in t], images)
            write_json(QUEUE_JSON, tasks)
    NEVER_QUEUED.clear()
    NEVER_QUEUED.update(never_queued())
    left_out = NEVER_QUEUED
    out = []
    for t in tasks:
        if "fva_int" not in t or t.get("bin") not in BINARIES:
            continue
        if task_key(t) in left_out and task_key(t) not in verified:
            continue                                # in a queue built before it was listed as not a function
        t.update(tier_meta(int(t.get("size", 1))))
        if PO.is_ps2(t["bin"]):
            t["flags"] = recorded_flags(t)         # a queue built before the lane's flags changed says the old ones
        t.setdefault("status", "UNCLAIMED")
        t.setdefault("claimed_by", "")
        t.setdefault("claim_expires_at", 0)
        t.setdefault("best_matched_bytes", 0)
        t.setdefault("best_pct", 0.0)
        t.setdefault("best_by", "")
        t.setdefault("best_cpp", "")
        t.setdefault("best_diff_details", [])
        t.setdefault("match_substr", "")
        if task_key(t) in verified:
            t["status"] = "VERIFIED"
        out.append(t)
    ALL_TASKS = out
    TASK_BY_ID = {t["id"]: t for t in ALL_TASKS}
    GROUPS.clear()
    BY_SYMBOL.clear()
    PS2_BY_TWIN.clear()
    for t in ALL_TASKS:
        if t.get("xbox_twin"):
            PS2_BY_TWIN.setdefault(int(t["xbox_twin"], 16), []).append(t)
        if t.get("lookalike_group"):
            GROUPS.setdefault(t["lookalike_group"], []).append(t)
        if "::" in t["symbol"]:
            BY_SYMBOL.setdefault(t["symbol"], []).append(t)
    for same in BY_SYMBOL.values():
        same.sort(key=lambda m: BIN_ORDER.index(m["bin"]) if m["bin"] in BIN_ORDER else 99)
    for t in ALL_TASKS:
        t["in_retail"] = in_retail(t)
    overlay = read_json(OVERLAY_JSON, {})
    for tid, data in overlay.items():
        t = TASK_BY_ID.get(tid)
        if not t or t["status"] == "VERIFIED":
            continue
        for k in ("status", "claimed_by", "claim_expires_at", "best_by", "best_cpp", "starter_cpp", "decompme_slug"):
            if data.get(k) not in (None, ""):
                t[k] = data[k]
        if data.get("scorer") == OVERLAY_SCORER:
            t["best_matched_bytes"] = data.get("best_matched_bytes", 0)
            t["best_pct"] = data.get("best_pct", 0.0)
        if t["status"] not in ("UNCLAIMED", "CLAIMED", "PARTIAL"):
            t["status"] = "UNCLAIMED"
        if t["status"] == "PARTIAL" and not t.get("best_matched_bytes"):
            t["status"] = "UNCLAIMED"


def drop_listed_nonstarts(tasks: List[dict], verified: set) -> List[dict]:
    """Starts reports/queue_exclusions.json lists as not function starts leave a queue built before they were
    listed, unless matched; listed library and Bink code too; the function a non-start was cut off from gets
    its bytes back when it ends right there. The same rule as the generated files (registry_outputs.settle_queue)."""
    kept = RO.settle_queue(tasks, REPORTS_DIR, verified)
    if kept is None or kept is tasks:
        return tasks
    print(f"[*] {len(tasks) - len(kept):,} listed non-starts and library functions taken out of the work queue.")
    return kept


def drop_non_code(tasks: List[dict], verified: set) -> List[dict]:
    """Queues built before a check existed can hold data that looked like a function start (a single
    `retf`, the middle of an instruction). No C++ can match those, so they are taken out, once."""
    from queue_builder import CODE_CHECK, settle_queue
    todo = [t for t in tasks if "fva_int" in t and t.get("code_check", 0) < CODE_CHECK and not PO.is_ps2(t.get("bin"))]
    if not todo:
        return tasks
    # functions measured over the start of the next one, and false starts inside another function
    stale = {t.get("bin") for t in todo}
    images = {b: image_for(b) for b in BIN_ORDER if b in stale and image_for(b)}
    if images:
        print("[*] Checking the work queue for functions that run into each other (once; about a minute)...")
        tasks = settle_queue(tasks, images, verified, progress=print)
        todo = [t for t in tasks if "fva_int" in t and t.get("code_check", 0) < CODE_CHECK and not PO.is_ps2(t.get("bin"))]
    from sf_binaries import not_compiled_reason
    known = {f"{f['bin']}:0x{int(f['va'], 16):08X}"
             for f in (read_json(REPORTS_DIR / "known_functions.json", {}) or {}).get("functions", [])
             if isinstance(f, dict) and "va" in f and "bin" in f}
    drop = set()
    for t in todo:
        img = image_for(t.get("bin"))
        if img is None:
            continue
        key = task_key(t)
        if key not in verified and key not in known and not_compiled_reason(img, t["fva_int"], int(t["size"])):
            drop.add(id(t))
        t["code_check"] = CODE_CHECK
    kept = [t for t in tasks if id(t) not in drop]
    if drop:
        print(f"[*] Took {len(drop):,} non-functions (data the compiler could not have made) out of the work queue.")
    write_json(QUEUE_JSON, kept)
    return kept


def save_overlay(t: dict) -> None:
    overlay = read_json(OVERLAY_JSON, {})
    overlay[t["id"]] = {
        "status": t["status"], "claimed_by": t.get("claimed_by", ""), "claim_expires_at": t.get("claim_expires_at", 0),
        "best_matched_bytes": t.get("best_matched_bytes", 0), "best_pct": t.get("best_pct", 0.0),
        "best_by": t.get("best_by", ""), "best_cpp": t.get("best_cpp", ""), "scorer": OVERLAY_SCORER,
        "decompme_slug": t.get("decompme_slug", ""),
    }
    write_json(OVERLAY_JSON, overlay)


def expire_leases() -> None:
    n = now_ts()
    with STATE_LOCK:
        for t in ALL_TASKS:
            if t["status"] == "CLAIMED" and t.get("claim_expires_at", 0) and n >= t["claim_expires_at"]:
                t["claimed_by"] = ""
                t["claim_expires_at"] = 0
                t["status"] = "PARTIAL" if t.get("best_matched_bytes", 0) > 0 else "UNCLAIMED"
                save_overlay(t)


def target_bytes(t: dict) -> Optional[bytes]:
    img = image_for(t["bin"])
    return img.read(t["fva_int"], int(t["size"])) if img else None


def relocs_for(t: dict) -> Optional[list]:
    img = image_for(t["bin"])
    if PO.is_ps2(t["bin"]):
        return PB.as_relocs(img, t["fva_int"], int(t["size"])) if img else None
    code = img.read(t["fva_int"], int(t["size"])) if img else None
    return LA.signature(code, t["fva_int"], img)[1] if code else None


def starter_relocs(t: dict, tb: Optional[bytes]) -> Optional[list]:
    """The function's relocations, so the starter names calls and globals (sub_/DAT_) instead of numbers."""
    img = image_for(t["bin"])
    if img is None or not tb or PO.is_ps2(t["bin"]):
        return None
    try:
        return DME.find_relocations(tb, t["fva_int"], img)
    except Exception:            # Capstone missing or an odd function: the starter still works without them
        return None


def lookalike_starter(t: dict) -> Tuple[str, str]:
    """C++ from an already matched look-alike, rewritten for t: (code, id it came from) or ("", "")."""
    mine = None
    for m in LA.members(GROUPS, t):
        e = REGISTRY["entries"].get(task_key(m)) if m["status"] == "VERIFIED" else None
        if not e or not (e.get("code") or "").strip():
            continue
        if mine is None:
            mine = relocs_for(t)
            if mine is None:
                return "", ""
        theirs = relocs_for(m)
        ported = LA.port_code(e["code"], m, theirs, t, mine) if theirs is not None else None
        if ported:
            return ported, m["id"]
    return "", ""


_XB_PC_PAIRS: Optional[Tuple[Dict[int, int], Dict[int, int]]] = None


def xb_pc_pairs() -> Tuple[Dict[int, int], Dict[int, int]]:
    """({Xbox address: PC address}, {PC address: Xbox address}) from reports/pairing_xb_pc.json: the same
    function in the two builds, found by its code (portal/tools/pairing.py). Read once."""
    global _XB_PC_PAIRS
    if _XB_PC_PAIRS is None:
        x2p: Dict[int, int] = {}
        try:
            for row in json.loads((REPORTS_DIR / "pairing_xb_pc.json").read_text(encoding="utf-8")).get("pairs", []):
                x2p[int(row[0], 16)] = int(row[1], 16)
        except (OSError, ValueError, TypeError, IndexError):
            pass
        _XB_PC_PAIRS = (x2p, {v: k for k, v in x2p.items()})
    return _XB_PC_PAIRS


def owner_class(symbol: str) -> str:
    """The class a method belongs to ("pure3d::SimpleFrameController" for its vfunc_03), "" for a free function."""
    return symbol.rsplit("::", 1)[0] if "::" in symbol else ""


def counterparts(t: dict) -> List[dict]:
    """The same class method in the other builds (retail Xbox, PC, prototype, PS2), whatever its code. A PS2
    function paired with an Xbox one (portal/tools/ps2_pairing.py) has that one as its counterpart even
    when neither has a name."""
    out = [m for m in BY_SYMBOL.get(t["symbol"], []) if m is not t and m["bin"] != t["bin"]] if "::" in t["symbol"] else []
    twin = TASK_BY_ID.get("xb_" + t["xbox_twin"][2:]) if t.get("xbox_twin") else None
    if twin is None and t["bin"] == "pc":                 # the PC function's Xbox twin, found by its code
        xa = xb_pc_pairs()[1].get(t["fva_int"])
        twin = TASK_BY_ID.get(f"xb_{xa:08X}") if xa is not None else None
    if twin is not None and twin not in out:
        out.insert(0, twin)
    if t["bin"] == "xb":
        out += [m for m in PS2_BY_TWIN.get(t["fva_int"], []) if m not in out]
    return out


def in_retail(t: dict) -> str:
    """For a prototype function that is also in the released game: "code" when the machine code is the same
    (matching the retail one matches this one too, through its look-alike group), "method" when the same class
    method is in retail with different code (an older version of it). "" for everything else."""
    if t["bin"] != "proto":
        return ""
    if any(m["bin"] != "proto" for m in LA.members(GROUPS, t)):
        return "code"
    return "method" if counterparts(t) else ""


def in_default_queue(t: dict) -> bool:
    """The queue lists the released game plus the prototype's own code. Prototype functions that are also in
    retail are left out (lane PROTO_IN_RETAIL lists them), so nobody does the same function twice. PS2
    functions have their own lane (another compiler, checked through decomp.me)."""
    return not t.get("in_retail") and not PO.is_ps2(t.get("bin")) and not archived(t)


def counterpart_starter(t: dict) -> Tuple[str, str]:
    """When the same method is already matched in another build but its code differs here, its C++ is
    still the best place to start: (code, id it came from) or ("", ""). The nearest build's match is used
    first: the Xbox game's for the prototype, the PC and the PS2 (the same compiler setup as the prototype,
    and the PC's twin pairing), the prototype's for the Xbox game."""
    near = {"proto": ("xb", "pc"), "pc": ("xb", "proto"), "xb": ("proto", "pc")}.get(t["bin"], ("xb", "proto", "pc"))
    rank = lambda m: near.index(m["bin"]) if m["bin"] in near else len(near)  # noqa: E731
    for m in sorted(counterparts(t), key=rank):
        e = REGISTRY["entries"].get(task_key(m)) if m["status"] == "VERIFIED" else None
        if e and (e.get("code") or "").strip():
            head = (f"// {t['symbol']} is already matched in {BUILD_NAMES.get(m['bin'], m['bin'])} ({m['va']}); this is\n"
                    f"// that code. This build's machine code is different, so expect to change a few things.\n")
            if PO.is_ps2(t["bin"]) or PO.is_ps2(m["bin"]):
                head += ("// The PS2 game was built with another compiler (CodeWarrior, not Visual C++): the C++ is\n"
                         "// the same source, but names, calls and globals may need other declarations.\n")
            code = e["code"].strip() + "\n"
            code, head = own_class(t, m, code, head)
            if t["bin"] == "pc" and m["bin"] == "xb":
                code, head = xbox_to_pc(t, m, code, head)
            return head + code, m["id"]
    return "", ""


def own_class(t: dict, m: dict, code: str, head: str) -> Tuple[str, str]:
    """A twin found by its code can be a method of another class (the Xbox class of a PC one, or a class whose
    method compiled to the same code): its text, with that class renamed to this function's class and method."""
    mine, theirs = owner_class(t["symbol"]), owner_class(m["symbol"])
    if not (mine and theirs) or mine == theirs:
        return code, head
    old_ns, old = theirs.rsplit("::", 1) if "::" in theirs else ("", theirs)
    new_ns, new = mine.rsplit("::", 1) if "::" in mine else ("", mine)
    code = re.sub(rf"\b{re.escape(old)}\b", new, code)
    old_m, new_m = m["symbol"].rsplit("::", 1)[1], t["symbol"].rsplit("::", 1)[1]
    if old_m != new_m:
        code = re.sub(rf"\b{re.escape(old_m)}\b", new_m, code)
    if old_ns != new_ns:
        if old_ns and new_ns:
            code = re.sub(rf"\bnamespace {re.escape(old_ns)}\b", f"namespace {new_ns}", code)
        head += (f"// Its class was in namespace '{old_ns or '(none)'}'; this one is in '{new_ns or '(none)'}': "
                 "fix the namespace.\n")
    head += f"// That code is a method of {theirs}; its class is renamed {mine} here.\n"
    return code, head


def xbox_to_pc(t: dict, m: dict, code: str, head: str) -> Tuple[str, str]:
    """The Xbox match's text with its addresses renamed for the PC function (portal/tools/xb_to_pc.py), and a
    head that says what was renamed and what is left. The text as it was when the bytes are not there."""
    try:
        xb_img, pc_img = image_for("xb"), image_for("pc")
        xb_code, pc_code = target_bytes(m), target_bytes(t)
        if not (xb_img and pc_img and xb_code and pc_code):
            return code, head
        new, renamed, left = X2P.translate(code, xb_code, m["fva_int"], xb_img, pc_code, t["fva_int"], pc_img,
                                           xb_pc_pairs()[0])
    except Exception:  # noqa: BLE001 - the Xbox text as it is is still the best start
        return code, head
    head += (f"// Xbox addresses renamed for the PC: {renamed} name(s) now carry the PC address, found from the\n"
             f"// function pairing and the order of the calls and globals in the two functions' code.\n")
    if left:
        head += ("// Still Xbox addresses (find the PC one in the disassembly): " + ", ".join(left[:12])
                 + (f" and {len(left) - 12} more" if len(left) > 12 else "") + ".\n")
    head += ("// Usual PC differences: x87 floating point instead of SSE, an exception frame where objects with\n"
             "// destructors are live, and functions the Xbox build inlined or didn't (docs/COMPILER_NOTES.md).\n")
    return new, head


def ps2_starter(t: dict) -> str:
    """A first draft for a PS2 function: its address, how to build it, and declarations for what it uses,
    named after their addresses (func_XXXXXXXX, D_XXXXXXXX) so the verifier can check every one."""
    img = image_for(t["bin"])
    va, size = t["fva_int"], int(t["size"])
    calls, data = [], []
    for r in (PB.references(img, va, size) if img else []):
        if r.kind == "26" and r.address != va:
            n = PB.func_name(r.address)
            if n not in calls:
                calls.append(n)
        elif r.kind in ("lo", "gp"):
            n = (PB.func_name if img.is_code(r.address) else PB.data_name)(r.address)
            if n not in data and n not in calls:
                data.append(n)
    me = t["symbol"] if t["symbol"].startswith("func_") else PB.func_name(va)
    lines = [f"// {t['symbol']} ({t['va']}, {size} bytes) from {PO.describe_bin(t['bin'])}.",
             f"// Compiled on decomp.me with {PV.COMPILER}, flags {PV.FLAGS}.",
             "// Name what it uses after their addresses (func_XXXXXXXX, D_XXXXXXXX) so each one can be checked."]
    if "::" in t["symbol"]:
        lines.append(f"// The Xbox game calls it {t['symbol']}; once that one is matched, its C++ is a better start.")
    lines.append("")
    lines += [f'extern "C" void {n}();' for n in calls]
    lines += [f"extern int {n};" for n in data]
    if calls or data:
        lines.append("")
    lines += [f'extern "C" void {me}() {{', "}", ""]
    return "\n".join(lines)


_NAMES_CACHE: list = [None, {}, {}]


def community_names() -> dict:
    """reports/names.json's names, re-read when the file changes."""
    path = REPORTS_DIR / "names.json"
    try:
        mtime = path.stat().st_mtime
    except OSError:
        return {}
    if _NAMES_CACHE[0] != mtime:
        whole = NAMES.load(path)
        names, data = whole.get("names", {}), whole.get("data", {})
        _NAMES_CACHE[:] = [mtime, names if isinstance(names, dict) else {}, data if isinstance(data, dict) else {}]
        _KNOWN_NAMES.clear()
    return _NAMES_CACHE[1]


_MEMBERS_CACHE: list = [None, {}]


def member_names(t: dict) -> Dict[int, str]:
    """The names recorded for the members of t's class, by offset (reports/names.json "members")."""
    path = REPORTS_DIR / "names.json"
    try:
        mtime = path.stat().st_mtime
    except OSError:
        return {}
    if _MEMBERS_CACHE[0] != mtime:
        _MEMBERS_CACHE[:] = [mtime, NAMES.load(path)]
    try:
        return NAMES.members(_MEMBERS_CACHE[1], t["bin"], CM.class_key(t["symbol"]))
    except CM.Unreadable:
        return {}


def named_members(t: dict, code: str) -> str:
    """Starter code for t with its class's members called by their recorded names."""
    return CM.with_member_names(code, t["symbol"], member_names(t))


def community_name(t: dict) -> Optional[dict]:
    """A name people worked out for this function (reports/names.json)."""
    info = community_names().get(NAMES.key_for(t))
    return info if isinstance(info, dict) and isinstance(info.get("name"), str) else None


_KNOWN_NAMES: Dict[str, Dict[str, int]] = {}


def known_names(version: str) -> Dict[str, int]:
    """The names code for this version may call a function by, each with its address (reports/names.json)."""
    names = community_names()
    if version not in _KNOWN_NAMES:
        _KNOWN_NAMES[version] = NAMES.addresses({"names": names, "data": _NAMES_CACHE[2]}, version)
    return _KNOWN_NAMES[version]


_CALLED = re.compile(r"\b(?:sub|FUN|func)_([0-9A-Fa-f]{8})\b")


def names_to_use(t: dict, code: str) -> List[dict]:
    """Functions this code calls by address that have a name: [{"now": "sub_0011E4A0", "name": "Weapon::Reload"}]."""
    by_address = {a: n for n, a in known_names(t["bin"]).items()}
    out, seen = [], set()
    for m in _CALLED.finditer(READ.cpp_policy.strip_cpp_comments(code or "")):
        address = int(m.group(1), 16)
        if address in by_address and address != t["fva_int"] and m.group(0) not in seen:
            seen.add(m.group(0))
            out.append({"now": m.group(0), "name": by_address[address]})
    return out


_GUIDE: Optional[Dict[Tuple[str, int], dict]] = None


def guide_note(t: dict) -> Optional[dict]:
    """What the function guide (docs/function_guide.json, from the clean-room specs) says a function does:
    {"what_it_does", "spec", "low_confidence"}, or None when it isn't in the guide."""
    global _GUIDE
    if _GUIDE is None:
        _GUIDE = {}
        for e in (read_json(BASE_DIR / "docs" / "function_guide.json", {}) or {}).get("functions", []):
            try:
                _GUIDE[(str(e["bin"]), int(str(e["va"]), 16))] = e
            except (KeyError, ValueError, TypeError):
                continue
    try:
        e = _GUIDE.get((str(t.get("bin")), int(str(t.get("va")), 16)))
    except (ValueError, TypeError):
        return None
    if not e or not e.get("what_it_does"):
        return None
    return {"what_it_does": str(e["what_it_does"]), "spec": str(e.get("spec") or ""),
            "low_confidence": e.get("confidence") == "low"}


def pc_view() -> str:
    """How much of the PC game this computer can read: "whole" (the protection-removed copy is beside the official
    file), "protected" (the official Scarface.exe alone: about a tenth of the PC code) or "none" (no PC file)."""
    pc = image_for("pc")
    if pc is None:
        return "none"
    return "whole" if getattr(pc, "reference", None) is not None else "protected"


def setup_checklist() -> List[dict]:
    """What has to be in place before each part of the portal works, for the Dashboard's checklist:
    {"key", "title", "ok", "note", "fix", "needed"} rows. needed says what the row is for."""
    rows: List[dict] = []

    def row(key: str, title: str, ok: bool, note: str, fix: str, needed: str) -> None:
        rows.append({"key": key, "title": title, "ok": bool(ok), "note": note if ok else "", "fix": "" if ok else fix,
                     "needed": needed})

    # The PC game is the project, and the only version worked on for now (the others are archived)
    row("game", "The game's program file", image_for("pc") is not None, "PC Scarface.exe 1.00.2",
        "Put the official US 1.00.2 patch (or your Scarface.exe updated with it: PC, US version 1.00.2) in the "
        "binaries folder, then start the portal again.", "To check functions")
    pc = image_for("pc")
    if pc is not None:
        whole = getattr(pc, "reference", None) is not None
        row("pc_whole", "All of the PC game's code", whole, "Every PC function can be checked",
            "The official Scarface.exe keeps nine tenths of its code encrypted, so only its readable tenth (about "
            "1,500 functions) is in the queue. If you already have the same 1.00.2 build with its copy protection "
            "removed, put it in binaries/ as it is, with the official patch: the portal checks it, keeps it as "
            "Scarface_unprotected.exe and opens all of the PC code (docs/GAME_VERSIONS.md).", "To work on all of the game")
    build = compiler_build()
    row("compiler", "The compiler", bool(build), "Visual C++ Toolkit 2003, cl.exe " + build,
        "Get the Visual C++ Toolkit 2003 installer, VCToolkitSetup.exe (the Internet Archive keeps a copy: "
        "https://archive.org/details/microsoft-visual-c-toolkit-2003), and run: python portal/scripts/setup_msvc71.py VCToolkitSetup.exe "
        "(the README's section The compiler has the details).", "To check functions")
    row("copied", "Game files copied", GAME_FILES.index() is not None, "In the extracted folder",
        "Open Game files and press Copy everything, PC first.", "For sounds, textures, models and cutscenes")
    row("ffmpeg", "FFmpeg", MOVIES.find_ffmpeg(GAME_FILES.bin_dir) is not None, "Found",
        "Open Game files and press Install FFmpeg, or point the portal at your own copy there.",
        "To watch the game's movies")
    exe = BX.find_blender(GAME_FILES.bin_dir)
    row("blender", "Blender", exe is not None, str(exe) if exe else "",
        "Install Blender from blender.org; if the portal still can't find it, give it the path in Game files.",
        "To open models, the map and cutscenes")
    cs = CLAIMS.status()
    if cs["enabled"]:
        row("claims", "Shared claim list", not cs["error"], "Connected: claims are checked with everyone else's",
            "Can't reach " + cs["url"] + " (" + cs["error"] + "). Claims are made on this computer only until it is back.",
            "So two people don't work on the same function")
    return rows


_GRADES: Dict[str, Tuple[int, dict]] = {}
_CLASSMATES: Tuple[int, Dict[Tuple[str, str], List[str]]] = (-1, {})
NEIGHBOURS = 3                         # matched functions of the same class shown to the AI
NEIGHBOUR_CHARS = 5000                 # and how much of their C++ in all


def class_of(symbol: str) -> str:
    """The class a method belongs to (pure3d::Shader::vfunc_04 -> pure3d::Shader), or "" for a plain function."""
    return symbol.rsplit("::", 1)[0] if "::" in symbol else ""


CALLEES_SHOWN = 12


def matched_callees(t: dict, tb: Optional[bytes]) -> List[dict]:
    """The functions t calls or jumps to that are already matched, each with the line its verified C++ defines
    it by, for the AI's prompt: how many arguments it takes, whether it is a member function and what it
    returns are known there, and guessing them wrong was the commonest reason for a near miss (0x004EF680
    went from 4 of 30 bytes to a match once the function it jumps to was written without an argument)."""
    if not tb or PO.is_ps2(t["bin"]):
        return []
    import starter_synth as SS
    entries, va, out, seen = REGISTRY["entries"], t["fva_int"], [], set()
    for line in disassemble(tb):            # real instructions only: an E8 inside an operand is not a call
        m = re.match(r"\s*\+([0-9A-Fa-f]+):\s+(E[89](?: [0-9A-Fa-f]{2}){4})\s*\|", line)
        if not m:
            continue
        i = int(m.group(1), 16)
        target = (va + i + 5 + int.from_bytes(bytes.fromhex(m.group(2))[1:], "little", signed=True)) & 0xFFFFFFFF
        if va <= target < va + len(tb) or target in seen:
            continue
        e = entries.get(f"{t['bin']}:0x{target:08X}")
        if not e or not (e.get("code") or "").strip():
            continue
        decl = SS.callee_decl(e["code"], str(e.get("symbol") or ""), target)
        if not decl:
            continue
        seen.add(target)
        out.append({"va": f"0x{target:08X}", "symbol": str(e.get("symbol") or ""), "decl": decl,
                    "what": str(e.get("what") or "")[:200]})
        if len(out) >= CALLEES_SHOWN:
            break
    return out


def neighbours(t: dict) -> List[dict]:
    """Up to NEIGHBOURS matched functions of t's class, for the AI's prompt: the class's layout, member names
    and types are already worked out in them. This build's first, then the other builds'; the longest first
    (more of the class shows in them), within NEIGHBOUR_CHARS."""
    global _CLASSMATES
    cls = class_of(t.get("symbol", ""))
    if not cls:
        return []
    entries = REGISTRY["entries"]
    if _CLASSMATES[0] != len(entries):
        by: Dict[Tuple[str, str], List[str]] = {}
        for key, e in entries.items():
            c = class_of(str(e.get("symbol") or ""))
            if c and (e.get("code") or "").strip():
                by.setdefault((c, e["bin"]), []).append(key)
        _CLASSMATES = (len(entries), by)
    mine = task_key(t)
    order = [t["bin"]] + [b for b in BIN_ORDER if b != t["bin"]]
    out, room = [], NEIGHBOUR_CHARS
    for b in order:
        keys = [k for k in _CLASSMATES[1].get((cls, b), []) if k != mine]
        for k in sorted(keys, key=lambda k: -int(entries[k].get("size", 0))):
            code = entries[k]["code"].strip()
            if len(out) >= NEIGHBOURS or len(code) > room:
                continue
            out.append({"symbol": entries[k]["symbol"], "va": entries[k]["va"], "size": entries[k].get("size", 0),
                        "build": BUILD_NAMES.get(b, b), "code": code})
            room -= len(code)
        if len(out) >= NEIGHBOURS:
            break
    return out


def readable_grade(key: str, code: str) -> dict:
    """How much of a matched function is left to name (see tools/readability.py), kept until its text or its
    name changes. A function with a name in reports/names.json doesn't have its own address name held
    against it: the code has to keep that one so the portal can find the function."""
    info = community_names().get(key)
    name = info.get("name") if isinstance(info, dict) else None
    mark = (hash(code), name)
    got = _GRADES.get(key)
    if got is None or got[0] != mark:
        e = REGISTRY["entries"].get(key) or {}
        own = READ.own_stand_ins(e.get("symbol", ""), e.get("va") or key.split(":")[-1]) if name else []
        got = _GRADES[key] = (mark, READ.grade(code, own))
    return got[1]


NAME_WHY_MAX = 400
NAMES_ADDED_JSON = PRIVATE_DIR / "names_added.json"     # names given on this computer, until they are on GitHub


def add_name(t: dict, name: str, why: str, user: str, mine: bool = True) -> str:
    """Record a name someone worked out for a function in reports/names.json. Returns "" or what is wrong.
    A name already there is changed only by whoever gave it or by a maintainer."""
    name, why = str(name or "").strip(), " ".join(str(why or "").split())[:NAME_WHY_MAX]
    key = NAMES.key_for(t)
    path = REPORTS_DIR / "names.json"
    data = NAMES.load(path)
    names = data.setdefault("names", {})
    data.setdefault("schema", NAMES.SCHEMA)
    had = names.get(key)
    if isinstance(had, dict) and had.get("name") == name and had.get("why") == why:
        return ""
    if isinstance(had, dict) and had.get("by") not in (user, None) and user not in MAINTAINERS:
        return (f"This function is already named {had.get('name')} (by {had.get('by')}). If that is wrong, say so "
                "on Discord with what shows it.")
    names[key] = {"name": name, "by": user, "why": why}
    wrong = [p for p in NAMES.problems(data) if key in p]
    if wrong:
        return wrong[0].split(": ", 1)[-1]
    write_json(path, data)
    _NAMES_CACHE[0] = None
    if mine:
        try:
            added = read_json(NAMES_ADDED_JSON, []) if NAMES_ADDED_JSON.exists() else []
            if key not in added:
                write_json(NAMES_ADDED_JSON, added + [key])
        except OSError:
            pass
    return ""


PATCH_AREAS = {
    "controller": "the controller fixes (\"added additional safety checks for unknown controllers\")",
    "sound": "the sound-card crash fix",
    "renderer": "the renderer changes that likely fixed \"a DirectX resource crash with certain video card drivers\"",
    "hud_and_menus": "a change to a menu or the HUD",
    "cutscene_input_blocking": "the cut-scene input blocking, perhaps the tutorial keyboard lock-up fix (a lead, not proven)",
    "resources": "loading the patch's own archive, patch01.rcf",
    "other": "a change no patch note is tied to yet",
}
_PATCH_NOTES: Optional[Dict[int, str]] = None


def patch_note(t: dict) -> str:
    """For a PC function the official 1.00.2 patch changed or added (reports/patch_1002_changes.json,
    docs/PATCH_1002.md): one sentence saying so. "" for every other function."""
    global _PATCH_NOTES
    if t.get("bin") != "pc":
        return ""
    if _PATCH_NOTES is None:
        _PATCH_NOTES = {}
        try:
            rep = json.loads((REPORTS_DIR / "patch_1002_changes.json").read_text(encoding="utf-8"))
            cols = rep["columns"]
            for row in rep.get("changed", []):
                r = dict(zip(cols, row))
                _PATCH_NOTES[int(r["pc"], 16)] = (
                    f"Changed by the official 1.00.2 patch: {PATCH_AREAS.get(r['area'], r['area'])}. Its 1.00 version is at "
                    f"{r['v100']} ({r['size_100']} bytes, now {r['size_1002']}); docs/PATCH_1002.md.")
            for r in rep.get("new_in_1002", []):
                _PATCH_NOTES[int(r["pc"], 16)] = f"New in the official 1.00.2 patch: {r['what']} (docs/PATCH_1002.md)."
        except (OSError, ValueError, KeyError, TypeError):
            pass
    return _PATCH_NOTES.get(int(t.get("fva_int") or 0), "")


def live_task(t: dict) -> dict:
    out = {k: v for k, v in t.items() if k not in ("best_cpp",)}
    note = guide_note(t)
    if note:
        out["guide"] = note
    pn = patch_note(t)
    if pn:
        out["patch_note"] = pn
    entry = REGISTRY["entries"].get(task_key(t)) if t.get("status") == "VERIFIED" else None
    if entry:
        # Show the original match credit, even if a later contributor improved the description.
        import contributors
        out["verified_by"] = contributors.canonical(entry.get("verified_by") or "")
        if t["bin"] == "pc" and entry.get("flags"):
            out["flags"] = entry["flags"]  # display only, leave the queue's allowed flags intact
    if entry and entry.get("code"):
        out["readable"] = readable_grade(task_key(t), entry["code"])
        out["can_rename"] = entry.get("source") == "portal" and not entry.get("excerpt")
        named_calls = names_to_use(t, entry["code"])
        if named_calls:
            out["names_to_use"] = named_calls
    near = neighbours(t)
    if near:
        out["neighbours"] = near
    if entry and entry.get("what"):
        out["what"], out["what_by"] = entry["what"], entry.get("what_by") or entry.get("verified_by", "")
    named = community_name(t)
    if named:
        out["known_name"] = {"name": named["name"], "by": str(named.get("by", "")), "why": str(named.get("why", ""))}
    tb = target_bytes(t)
    out["target_hex"] = " ".join(f"{b:02X}" for b in tb) if tb else ""
    if PO.is_ps2(t["bin"]):
        img = image_for(t["bin"])
        missing = "SLUS_211.11" if t["bin"] == "ps2" else f"SLUS_211.11 or {PO.FOLDER}/{PO.BY_BIN[t['bin']].file}"
        out["disasm_lines"] = (PB.disassembly_lines(img, t["fva_int"], int(t["size"])) if tb
                               else [f"({missing} is not in binaries/)"])
        out["compiler_label"] = f"{PV.COMPILER} on decomp.me ({PV.FLAGS})"
    else:
        out["disasm_lines"] = disassemble(tb) if tb else ["(binary not present in binaries/)"]
        if (t["bin"] == "pc" and t["status"] != "VERIFIED" and not t.get("flags_asked")
                and t.get("flags") == MV.PC_G6):
            options = MV.flag_options("pc", t["flags"], tb, va=t.get("fva_int"), automatic=True)
            if options[:2] == [MV.PC_G7, MV.PC_G6]:
                retry = "tries /G6, then both without /EHsc" if len(options) == 4 else "tries /G6 on a miss"
                out["compiler_label"] = f"{options[0]} ({retry})"
        called = matched_callees(t, tb) if t["status"] != "VERIFIED" else []
        if called:
            out["callees"] = called
    others = LA.members(GROUPS, t)
    out["lookalikes"] = len(others)
    out["lookalike_done"] = sum(1 for m in others if m["status"] == "VERIFIED")
    out["lookalike_list"] = [{k: m[k] for k in ("id", "symbol", "va", "status")} for m in others[:12]]
    out["counterparts"] = [{"id": m["id"], "build": BUILD_NAMES.get(m["bin"], m["bin"]), "va": m["va"],
                            "status": m["status"]} for m in counterparts(t)]
    if entry and (entry.get("code") or "").strip() and not entry.get("excerpt"):
        out["starter_cpp"] = entry["code"]          # a matched function shows the text that matched
    elif (t.get("best_cpp") or "").strip():
        out["starter_cpp"] = t["best_cpp"]
    elif not (t.get("starter_cpp") or "").strip():
        code, src, kind = "", "", ""
        if t["status"] != "VERIFIED" and out["lookalike_done"]:
            code, src = lookalike_starter(t)
            kind = "lookalike" if code else ""
        if not code and t["status"] != "VERIFIED":
            code, src = counterpart_starter(t)
            kind = "counterpart" if code else ""
        if not code and PO.is_ps2(t["bin"]):
            code = ps2_starter(t)
        out["starter_cpp"] = code or named_members(t, synthesize_cpp(t["symbol"], t["va"], tb or b"", out["disasm_lines"],
                                                                     relocs=starter_relocs(t, tb)))
        out["starter_from"], out["starter_kind"] = src, kind
    out["server_now"] = now_ts()
    return show_elsewhere(out, t, out["server_now"])


_SLUG_RE = re.compile(r"^[A-Za-z0-9_-]{1,64}$")


def ps2_scratch_fields(t: dict, starter: str, compiler: str = "") -> dict:
    img = image_for(t["bin"])
    name = t["symbol"] if t["symbol"].startswith("func_") else PB.func_name(t["fva_int"])
    asm = PB.function_asm(img, t["fva_int"], int(t["size"]), name)
    src, ctx = DME._inline_project_includes(starter or "", [INCLUDE_DIR])
    where = "" if t["bin"] == "ps2" else f", {PO.BY_BIN[t['bin']].label} overlay"
    head = (f"// Scarface: The World Is Yours (PS2{where}), {t['symbol']} at {t['va']}, {t['size']} bytes.\n"
            f"// From {DME.PROJECT_SITE}: when this shows 100%, paste the C++ into the portal and press Compile & Verify.\n")
    if not compiler:                                   # a function matched by the second build gets that build
        compiler = (REGISTRY.get("entries", {}).get(f"{t['bin']}:0x{int(t['fva_int']):08X}") or {}).get("compiler", "")
        compiler = compiler if compiler == PV.SECOND_COMPILER else ""
    return PV.scratch_fields(f"Scarface (PS2) {t['symbol']}", asm, head + src, ctx, name, compiler=compiler)


def decompme_prepare(t: dict) -> dict:
    """Everything the page needs to create a decomp.me scratch for this function."""
    img = image_for(t["bin"])
    if img is None:
        return {"ok": False, "error": f"binaries/{BINARIES[t['bin']].name} is missing, so there is nothing to send."}
    if PO.is_ps2(t["bin"]):
        slug = t.get("decompme_slug", "")
        return {"ok": True, "api": PV.DECOMPME_URL, "json": ps2_scratch_fields(t, live_task(t).get("starter_cpp", "")),
                "existing_url": f"{PV.DECOMPME_URL}/scratch/{slug}" if slug else ""}
    starter = live_task(t).get("starter_cpp", "")
    obj, fields = DME.prepare(img, t["fva_int"], int(t["size"]), t["symbol"], t["flags"], starter,
                              [INCLUDE_DIR, RECON_DIR], build=t["bin"])
    slug = t.get("decompme_slug", "")
    return {"ok": True, "api": DME.DECOMPME_URL, "obj_b64": base64.b64encode(obj).decode("ascii"),
            "fields": fields, "existing_url": f"{DME.DECOMPME_URL}/scratch/{slug}" if slug else ""}


def held_elsewhere(t: dict) -> Optional[Tuple[str, int]]:
    """(name, seconds left) when the shared claim list (services/claims) says someone is working on t from
    another computer and nobody holds it here."""
    if t["status"] == "VERIFIED" or (t["status"] == "CLAIMED" and now_ts() < t.get("claim_expires_at", 0)):
        return None
    return CLAIMS.holder(t["id"])


def show_elsewhere(out: dict, t: dict, n: int) -> dict:
    """A function someone holds on the shared list shows as claimed by them, "(elsewhere)" so that it is never
    taken for this computer's own claim."""
    held = held_elsewhere(t)
    if held:
        out.update(status="CLAIMED", claimed_by=held[0] + " (elsewhere)", claimed_elsewhere=True,
                   claim_expires_at=n + held[1], claim_remaining_sec=held[1])
    return out


def queue_item(t: dict, n: int) -> dict:
    named = community_name(t)
    return show_elsewhere({k: t.get(k) for k in ("id", "lane", "symbol", "va", "size", "tier", "tier_label", "est_label",
                                                 "lease_minutes", "status", "claimed_by", "best_matched_bytes", "best_pct",
                                                 "best_by", "lookalikes")} | {
        "claim_remaining_sec": max(0, t.get("claim_expires_at", 0) - n) if t["status"] == "CLAIMED" else None,
        "name": named["name"] if named and named["name"] != t.get("symbol") else ""}, t, n)


def queue_matches(t: dict, q: str) -> bool:
    """The Workbench search: part of the function's symbol, its address, or its name in reports/names.json."""
    if not q or q in t["symbol"].lower() or q in t["va"].lower():
        return True
    named = community_name(t)
    return bool(named and q in named["name"].lower())


# =========================================================================== #
# Verification
# =========================================================================== #

def flag_options(t: dict) -> List[str]:
    """Use the preferred tuning only for automatic checks of open work."""
    automatic = t.get("status") != "VERIFIED" and not t.get("flags_asked")
    return MV.flag_options(t["bin"], t["flags"], target_bytes(t), va=t.get("fva_int"),
                           automatic=automatic)


NO_COMPILER_HELP = ("The 2003 compiler is not installed on this computer yet, so it can't verify here.\n"
                    "Install it once from your own VCToolkitSetup.exe (Microsoft no longer offers it; the Internet\n"
                    "Archive keeps a copy: https://archive.org/details/microsoft-visual-c-toolkit-2003): put it in the project folder, open a\n"
                    "terminal there (in File Explorer, type powershell in the folder's address bar and press\n"
                    "Enter) and run:\n"
                    "    python portal/scripts/setup_msvc71.py VCToolkitSetup.exe\n"
                    "Or, if your code scores 100% on decomp.me, post the decomp.me link in a GitHub issue "
                    "and a maintainer will verify it and credit you.")


PS2_UNREACHABLE = ("PS2 functions are compiled on decomp.me (the game's PS2 compiler can't be installed here), and "
                   "decomp.me turns away programs that aren't a browser, so this goes through your browser: "
                   "follow the steps that just opened. ({why})")


def ps2_job(t: dict, cpp_code: str, through: str = "", flags: str = "", compiler: str = "") -> dict:
    """What the page's decomp.me connection has to do for a PS2 compile: make the function's scratch if it
    has none, then compile the C++ there and send back the object. through: a scratch to compile in
    instead (compiling saves nothing there, so one scratch can serve any number of functions)."""
    src, ctx = DME._inline_project_includes(cpp_code, [INCLUDE_DIR])
    job = {"slug": through or t.get("decompme_slug", ""),
           "compile": {"compiler": compiler or PV.COMPILER, "compiler_flags": flags or PV.FLAGS, "source_code": src.replace("\r\n", "\n"),
                       "context": ctx.replace("\r\n", "\n"), "include_objects": True}}
    if not job["slug"]:
        job["create"] = {"json": ps2_scratch_fields(t, cpp_code, compiler)}
    return job


# Objects the PS2 compiler has made this session, by what was compiled: the same text gives the same object,
# so thousands of two-instruction functions of the same shape cost decomp.me one compile, not thousands.
PS2_OBJECTS: Dict[str, bytes] = {}
PS2_OBJECTS_MAX = 4000
PS2_DIRECT = {"blocked": False}          # decomp.me turned this program away once: go through the tab from then on


def _ps2_key(src: str, ctx: str, flags: str = "", compiler: str = "") -> str:
    return hashlib.sha256("\0".join((compiler or PV.COMPILER, flags or PV.FLAGS, ctx, src)).encode("utf-8", "replace")).hexdigest()


def ps2_compile(t: dict, cpp_code: str, through: str = "", bridge_only: bool = False, flags: str = "",
                compiler: str = "") -> dict:
    """Compile for the PS2 by whatever way works here: an object already made from the same text, the
    compiler on this computer, decomp.me directly, or the person's connected decomp.me tab.
    {ok, object, output, slug?, cached?} | {ok: False, compiler_error} | {ok: False, error, unreachable: True}."""
    src, ctx = DME._inline_project_includes(cpp_code, [INCLUDE_DIR])
    src, ctx = src.replace("\r\n", "\n"), ctx.replace("\r\n", "\n")
    key = _ps2_key(src, ctx, flags, compiler)
    if key in PS2_OBJECTS:
        return {"ok": True, "object": PS2_OBJECTS[key], "output": "", "cached": True}

    def keep(res: dict) -> dict:
        if res.get("ok") and res.get("object"):
            if len(PS2_OBJECTS) >= PS2_OBJECTS_MAX:
                PS2_OBJECTS.clear()
            PS2_OBJECTS[key] = res["object"]
        return res

    if PV.local_compiler() is not None and not bridge_only and compiler in ("", PV.COMPILER):
        res = PV.compile_locally(src, ctx, flags=flags)
        if res.get("ok") or res.get("compiler_error") is not None:
            return keep(res)                               # otherwise it could not run here (no licence, say)
    slug = through or t.get("decompme_slug", "")
    if not PS2_DIRECT["blocked"] and not bridge_only:
        if not slug:
            made = PV.create_scratch(ps2_scratch_fields(t, cpp_code, compiler))
            if made.get("ok"):
                slug = made["slug"]
            elif made.get("unreachable"):
                PS2_DIRECT["blocked"] = True
        if slug and not PS2_DIRECT["blocked"]:
            res = PV.compile_on_decompme(slug, src, ctx, flags=flags, compiler=compiler)
            if res.get("ok") or res.get("compiler_error") is not None:
                return keep(dict(res, slug=slug))
            if res.get("unreachable"):
                PS2_DIRECT["blocked"] = True
    if not BRIDGE.connected():
        return {"ok": False, "unreachable": True, "error": "decomp.me turns this program away, and no decomp.me tab is connected"}
    r = BRIDGE.run(ps2_job(t, cpp_code, through=slug, flags=flags, compiler=compiler))
    if not r.get("ok"):
        return {"ok": False, "unreachable": True, "error": r.get("error") or "the decomp.me tab could not do it"}
    if not r.get("success") or not r.get("right_object"):
        return {"ok": False, "compiler_error": r.get("compiler_output") or "The compiler did not produce an object.",
                "slug": r.get("slug", "")}
    try:
        obj = base64.b64decode(r["right_object"])
    except (ValueError, TypeError):
        return {"ok": False, "unreachable": True, "error": "the decomp.me tab sent an object that could not be read"}
    return keep({"ok": True, "object": obj, "output": r.get("compiler_output", ""), "slug": r.get("slug", "")})


def run_verify_ps2(t: dict, cpp_code: str, object_b64: str = "", slug: str = "", through: str = "",
                   flags: str = "", compiler: str = "") -> dict:
    """Compile for the PS2 and compare with the game. With no build or flags named, the lane's build is tried
    first and, when what it makes is not the game's bytes, the second build (PV.SECOND_COMPILER). The result
    says which build made it ("compiler") and whether the second was tried ("tried_second")."""
    first = _verify_ps2_once(t, cpp_code, object_b64, slug, through, flags, compiler)
    if first.get("ok"):
        first["compiler"] = compiler or PV.COMPILER
    if compiler or flags or object_b64 or not first.get("ok") or first.get("verified"):
        return first
    second = _verify_ps2_once(t, cpp_code, "", slug, through, "", PV.SECOND_COMPILER)
    first["tried_second"] = not second.get("compiler_unavailable")
    if second.get("ok") and second.get("verified") and not second.get("reloc_unverified"):
        return dict(second, compiler=PV.SECOND_COMPILER, tried_second=True)
    return first


def _verify_ps2_once(t: dict, cpp_code: str, object_b64: str = "", slug: str = "", through: str = "",
                     flags: str = "", compiler: str = "") -> dict:
    """Compile on decomp.me with one PS2 build, then compare the object with the game here. The object
    comes either from here (when this computer can reach decomp.me's API) or from the page, which compiled
    it through decomp.me in the browser (object_b64)."""
    violations = check_genuine_cpp(cpp_code)
    if violations:
        return {"ok": False, "compiler_error": format_violations(violations), "policy_violation": True}
    img, tb = image_for(t["bin"]), target_bytes(t)
    if img is None or tb is None:
        missing = "SLUS_211.11" if t["bin"] == "ps2" else f"SLUS_211.11 or {PO.FOLDER}/{PO.BY_BIN[t['bin']].file}"
        return {"ok": False, "compiler_unavailable": True,
                "compiler_error": f"binaries/{missing} is missing, so there is nothing to compare against."}
    if slug and _SLUG_RE.match(slug) and slug != t.get("decompme_slug"):
        with STATE_LOCK:
            t["decompme_slug"] = slug
            save_overlay(t)
    if object_b64:
        try:
            res = {"ok": True, "object": base64.b64decode(object_b64), "output": ""}
        except (ValueError, TypeError):
            return {"ok": False, "compiler_error": "The page sent an object that could not be read."}
    else:
        res = ps2_compile(t, cpp_code, through=through, flags=flags, compiler=compiler)
        got = res.get("slug", "")
        if got and not through and _SLUG_RE.match(got) and got != t.get("decompme_slug"):
            with STATE_LOCK:
                t["decompme_slug"] = got
                save_overlay(t)
    if not res.get("ok"):
        if res.get("compiler_error") is not None:
            return {"ok": False, "compiler_error": res["compiler_error"]}
        return {"ok": False, "compiler_unavailable": True, "need_browser": True, "job": ps2_job(t, cpp_code),
                "compiler_error": PS2_UNREACHABLE.format(why=res.get("error", ""))}
    try:
        obj = PV.parse_object(res["object"])
    except (ValueError, IndexError, struct.error) as e:
        return {"ok": False, "compiler_error": f"Could not read the object decomp.me sent back: {e}"}
    known = {e2["symbol"]: int(e2["va"], 16) for e2 in REGISTRY["entries"].values()
             if e2.get("bin") in ("ps2", t["bin"]) and e2.get("symbol")}     # the program's, and its own overlay's
    fn, cmp = PV.best_function(tb, obj, t["fva_int"], img, known)
    if fn is None:
        return {"ok": False, "compiler_error": "The C++ compiled, but it has no function in it."}
    out = {"ok": True, **cmp, "compiled_sym": obj.name_of(fn), "compiled_hex": " ".join(f"{b:02X}" for b in fn.data),
           "flags": flags or PV.FLAGS, "compiler_output": res.get("output", "")}
    out["verified"] = bool(out["is_exact"] and not out.get("hardcoded_addresses"))
    out["bytes_exact"] = out["is_exact"]
    out["is_exact"] = out["verified"]
    return out


def run_verify(t: dict, cpp_code: str, object_b64: str = "", slug: str = "") -> dict:
    if PO.is_ps2(t["bin"]):
        return run_verify_ps2(t, cpp_code, object_b64, slug)
    if not MV.find_msvc71_bin():
        return {"ok": False, "compiler_error": NO_COMPILER_HELP, "compiler_unavailable": True}
    tb = target_bytes(t)
    if tb is None:
        return {"ok": False, "compiler_unavailable": True,
                "compiler_error": f"binaries/{BINARIES[t['bin']].name} is missing, so there is nothing to compare against."}
    size = int(t["size"])
    if t["bin"] == "pc" and (not tb or len(tb) != size):
        return {"ok": False, "compiler_error": f"Expected {size} target bytes, read {len(tb)}. Check the function boundaries."}
    best: Optional[dict] = None
    tried: List[str] = []
    options = flag_options(t)
    for flags in options:
        res = MV.verify_submission(cpp_code, tb, flags, t.get("match_substr", ""), fn_va=t["fva_int"],
                                   image=image_for(t["bin"]), include_dirs=[INCLUDE_DIR, RECON_DIR],
                                   known_names=known_names(t["bin"]))
        res["flags"] = flags
        tried.append(flags)
        if not res.get("ok"):
            # An automatic profile may not emit the target symbol. Keep trying the
            # remaining profiles, including the library's two no-EH alternatives.
            if options[:2] == [MV.PC_G7, MV.PC_G6] and len(tried) < len(options):
                continue
            if best is None:
                res["flags_tried"] = tried
                return res
            break
        if t["bin"] == "pc":
            MV.apply_pc_verdict(res, size)
        else:
            res["verified"] = bool(res["is_exact"] and not res.get("hardcoded_addresses"))
            res["bytes_exact"] = res["is_exact"]
            res["is_exact"] = res["verified"]       # the page treats is_exact as "counts as verified"
        if (best is None or res["verified"] or res.get("matched_bytes", 0) > best.get("matched_bytes", 0)
                or MV.prefer_g6_tie(best, res)):
            best = res
        if res["verified"]:
            break
    best["flags_tried"] = tried                 # every flag set compiled, so a reply can say which one won
    return best


def submission_task(t: dict, body: dict) -> Tuple[dict, str]:
    """The task as one submission asks to check it: a "match" picks the compiled function by part of its
    symbol (a template instantiation or a compiler helper, which the file's own name cannot pick), and
    "flags" drops some of the task's flags or adds /arch:SSE (a unit built without /EHsc, say). Anything
    else is refused, so a submission can't hand the compiler options of its own. (task, error).
    A body without either takes them from the code's own '// verify: ... --match ... --flags ...' line, so
    a file that says which function it is checks the same from the Verify button as from the command line."""
    match = body.get("match")
    flags = body.get("flags")
    if not match:
        code = str(body.get("cpp_code") or "")
        line = MV.verify_line_options(code)
        match = line.get("match") or MV.slot_address_match(t, code)
        flags = flags or line.get("flags")
    if not match and not flags:
        return t, ""
    t2 = dict(t)
    if match:
        if not isinstance(match, str) or len(match) > 400 or not match.isprintable():
            return t, "match: part of a symbol, at most 400 printable characters."
        t2["match_substr"] = match
    if flags:
        bad = MV.allowed_flags(t.get("flags") or "", flags if isinstance(flags, str) else "")
        if bad:
            return t, bad
        t2["flags"] = " ".join(flags.split())
        t2["flags_asked"] = True
    return t2, ""


WHAT_MAX = 160


def one_line(text) -> str:
    """Text as one line of ordinary text (control characters and runs of spaces made one space)."""
    if not isinstance(text, str):
        return ""
    text = re.sub(r"[\x00-\x1f\x7f]+", " ", text)
    return re.sub(r"\s+", " ", text).strip()


def clean_what(text) -> str:
    """A function's one-line, plain-English description: one line of ordinary text, at most WHAT_MAX characters."""
    return one_line(text)[:WHAT_MAX]


def _recording_error(t: dict, res: dict) -> str:
    """Require evidence of a local PC comparison even if a caller supplies a success flag."""
    if t["bin"] == "pc":
        why = res.get("verification_error") or MV.verification_error(res, int(t["size"]))
        if why:
            return why
    if not res.get("ok") or not res.get("verified"):
        return (res.get("compiler_error") or res.get("error") or
                f"{res.get('matched_bytes', 0)} of {res.get('total_bytes', t['size'])} bytes match.")
    return ""


def record_verified(t: dict, cpp_code: str, user: str, tool: str, res: dict, ported_from: str = "",
                    write: bool = True, what: str = "", how: str = "") -> None:
    key = task_key(t)
    if archived(t):
        raise ValueError(f"{key}: {ARCHIVED_HELP}")
    if key in NEVER_QUEUED:
        raise ValueError(f"{key} is listed as not a function to match (reports/queue_exclusions.json or "
                         "reports/reopened_matches.json), so no match of it is recorded")
    if t["bin"] == "pc":
        why = _recording_error(t, res)
        if why:
            raise ValueError(f"{key}: {why}")
    REGISTRY["entries"][key] = {
        "bin": t["bin"], "va": f"0x{t['fva_int']:08X}", "size": int(t["size"]), "symbol": t["symbol"],
        "match": t.get("match_substr", ""),
        "flags": res.get("flags") or t["flags"], "source": "portal", "verified_by": user, "tool_used": tool,
        "verified_at": stamp(), "compiler": (res.get("compiler") or PV.COMPILER) if PO.is_ps2(t["bin"]) else compiler_build(),
        "code": cpp_code.strip(),
        "note": f"{res.get('reloc_unverified', 0)} external relocation(s) unchecked" if res.get("reloc_unverified") else "",
    }
    if res.get("ref"):
        REGISTRY["entries"][key]["ref"] = res["ref"]       # checked with the protection-removed PC copy
    if ported_from:
        REGISTRY["entries"][key]["ported_from"] = ported_from
    if clean_what(what):
        REGISTRY["entries"][key].update(what=clean_what(what), what_how=DESC.normal_how(how) if how else "human")
    if write:
        save_registry()


def describe_verified(t: dict, what: str, user: str) -> Optional[str]:
    """Set (or clear) what a verified function does. Returns an error, or None."""
    if archived(t):
        return ARCHIVED_HELP
    e = REGISTRY["entries"].get(task_key(t))
    if not e:
        return "Only rebuilt functions can be described here: write it when you verify the function."
    what = one_line(what)
    if what == (e.get("what") or ""):
        return None
    if what:
        why = DESC.problem(what)
        if why:
            return f"That description is {why}. One plain sentence of at most {WHAT_MAX} characters, please."
        e.update(what=what, what_by=user, what_at=stamp(), what_how="human")
    else:
        for k in ("what", "what_by", "what_at", "what_how"):
            e.pop(k, None)
    save_registry()
    return None


def _unchecked(e: dict) -> int:
    m = re.match(r"(\d+) external relocation", e.get("note") or "")
    return int(m.group(1)) if m else 0


def revise_verified(t: dict, cpp_code: str, user: str, res: dict, clearer: bool = False, write: bool = True) -> str:
    """A verified function compiled again, exactly, from different code (names cleaned up, comments
    added): keep the new text. Credit stays with whoever matched it first. Only for functions matched
    in the portal (the others are rebuilt from their source files) and never when more addresses
    would go unchecked. clearer: keep it only when it leaves fewer things to name than the stored text
    (a names pass that didn't name anything isn't worth a revision). write=False leaves saving the registry to
    the caller (an import saves once at the end: saving after each of 3,158 revisions took over a minute each).
    Returns "" when kept, otherwise why not."""
    e = REGISTRY["entries"].get(task_key(t))
    if not e or e.get("source") != "portal" or e.get("excerpt"):
        return "This function's text comes from a source file, so it is changed there."
    why = _recording_error(t, res)
    if why:
        return why
    new = cpp_code.strip()
    if not new or new == (e.get("code") or "").strip():
        return "Nothing changed."
    if res.get("reloc_unverified", 0) > _unchecked(e):
        return ("It calls or reads something by a name the portal can't tie to an address. Keep the sub_… or "
                "DAT_… name for anything that isn't in reports/names.json.")
    if clearer:
        was, now = READ.grade(e.get("code") or "")["left"], READ.grade(new)["left"]
        if now >= was:
            return f"It leaves {now} thing(s) to name; the stored text leaves {was}."
    e.update(code=new, revised_by=user, revised_at=stamp(),
             compiler=(res.get("compiler") or PV.COMPILER) if PO.is_ps2(t["bin"]) else compiler_build())
    if t["bin"] == "pc":
        e.update(flags=res.get("flags") or t["flags"], match=t.get("match_substr", ""))
        if _unchecked(e):
            e["note"] = ""
        if res.get("ref"):
            e["ref"] = res["ref"]
        else:
            e.pop("ref", None)
    if write:
        save_registry()
    return ""


# The generated files (the address-order lists, the per-class sources, the site's data) are rewritten from
# the whole registry. Doing that after every single match made a batch of matches take half a minute each:
# 4,589 files took a day and a half. The registry itself is still saved with every match; the generated
# files are rewritten at once when the last rewrite is long enough ago (ten times as long as it took: so a
# single match shows at once, and a burst spends a tenth of its time on them), else a moment after the
# last match of the burst.
OUTPUTS_SHARE = 10.0
OUTPUTS_SETTLE = 20.0
_OUTPUTS = {"written": 0.0, "took": 0.0, "stale": False, "timer": None}
_BATCH = threading.local()          # .on: this request is one match of a batch; anything else writes at once


def _write_outputs_now() -> None:
    with STATE_LOCK:
        timer = _OUTPUTS.get("timer")
        if timer is not None:
            timer.cancel()
        began = time.time()
        write_outputs(REGISTRY, RECON_DIR, queue=ALL_TASKS)
        _OUTPUTS.update(written=time.time(), took=time.time() - began, stale=False, timer=None)


def _write_outputs_later() -> None:
    try:
        if _OUTPUTS["stale"]:
            _write_outputs_now()
    except Exception as e:      # never from a timer thread into nowhere: the next save or push writes them
        print(f"[!] The generated files could not be rewritten yet: {e}")


def save_registry() -> None:
    REGISTRY["compiler"] = compiler_version()
    write_json(REGISTRY_JSON, RS.live_only(REGISTRY, REGISTRY_JSON))      # the archived builds stay in reports/archive/
    with STATE_LOCK:
        if not getattr(_BATCH, "on", False) or time.time() - _OUTPUTS["written"] >= OUTPUTS_SHARE * _OUTPUTS["took"]:
            return _write_outputs_now()
        _OUTPUTS["stale"] = True
        if _OUTPUTS.get("timer") is not None:
            _OUTPUTS["timer"].cancel()
        timer = threading.Timer(OUTPUTS_SETTLE, _write_outputs_later)
        timer.daemon = True
        _OUTPUTS["timer"] = timer
        timer.start()


def refresh_outputs() -> None:
    """Rewrite the generated files as this version of the portal writes them, before they are committed. They
    are otherwise written when a match is saved, so right after an update the ones on disk are still the
    older portal's: committing those failed the check on GitHub (a file the update added, such as
    docs/sitemap.xml, missing or out of date). Let a failure stop publication."""
    _write_outputs_now()


# =========================================================================== #
# Look-alikes: carry a new match over to functions with the same machine code
# =========================================================================== #

def lookalike_summary() -> dict:
    """How many functions are look-alikes of another one (so one match covers them)."""
    return {"groups": len(GROUPS), "extra": sum(len(v) - 1 for v in GROUPS.values()), "functions": len(ALL_TASKS)}


def _held_by_someone_else(m: dict, user: str) -> bool:
    """Claimed by another person here, or on the shared claim list (another computer). Batch runs (the
    starter-code pass, look-alike porting) skip those."""
    if (m["status"] == "CLAIMED" and m.get("claimed_by") not in ("", user)
            and now_ts() < m.get("claim_expires_at", 0)):
        return True
    held = CLAIMS.holder(m["id"]) if m["status"] != "VERIFIED" else None
    return bool(held and held[0] != user)


def lookalike_targets(t: dict, user: str) -> List[dict]:
    """Unmatched look-alikes of t that nobody else is working on right now."""
    with STATE_LOCK:
        return [m for m in LA.members(GROUPS, t)
                if m["status"] != "VERIFIED" and not archived(m) and not _held_by_someone_else(m, user)][:PORT_MAX]


CATCHUP_JSON = PRIVATE_DIR / "lookalike_catchup.json"   # this computer's earlier tries (gitignored)


def _catchup_sig(t: dict, cpp_code: str) -> str:
    """Which match was tried, and with which carry-over rules: a revised match (new code) is tried again,
    and so is every earlier failure once the rules can carry over more (LA.VERSION)."""
    rules = "" if LA.VERSION == 1 else f"\nrules {LA.VERSION}"
    return hashlib.sha1((task_key(t) + "\n" + cpp_code.strip() + rules).encode("utf-8")).hexdigest()[:16]


def catchup_targets(t: dict, cpp_code: str, user: str, tried: dict) -> List[dict]:
    sig = _catchup_sig(t, cpp_code)
    return [m for m in lookalike_targets(t, user) if tried.get(task_key(m)) != sig]


def recorded_flags(t: dict) -> str:
    """The flags t's own match was compiled with: a look-alike recorded without compiling is that same object."""
    return (REGISTRY["entries"].get(task_key(t)) or {}).get("flags") or (PV.FLAGS if PO.is_ps2(t["bin"]) else t["flags"])


def release_own_shared_claim(m: dict, user: str) -> bool:
    """A function this person claimed on the shared list was matched for them in the background (a look-alike
    of their match): give the claim back, so it is not held until it runs out. Only their own claim, and only
    when this computer kept the secret the claim was made with: a background run has no PIN, and must not make
    up a secret. Returns whether a release was sent."""
    try:
        if not CLAIMS.enabled():
            return False
        held = CLAIMS.holder(m["id"])
        if not held or held[0] != user or not CLAIMS.kept_secret(user):
            return False
        CLAIMS.release(m["id"], user)
        return True
    except Exception:                    # noqa: BLE001 - the match is recorded either way
        return False


def describe_if_missing(t: dict, what, user: str) -> bool:
    """A description sent with a compile of a function that is already matched and has none: keep it, credited
    as describe_verified credits it. One that is there already is never replaced this way. Look-alike ports are
    recorded without a description (the source's is often about another class), so the person who then compiles
    the function with one is how it gets it."""
    e = REGISTRY["entries"].get(task_key(t))
    what = clean_what(what)
    if not e or not what or e.get("what"):
        return False
    return describe_verified(t, what, user) is None and bool(e.get("what"))


def port_lookalikes(t: dict, cpp_code: str, user: str, tool: str, catchup: bool = False) -> dict:
    """Rewrite t's matched C++ for each look-alike, compile and verify it. Only exact matches whose
    every address is checked are recorded, credited to the same person. A catch-up run (an earlier match,
    see catch_up_lookalikes) skips look-alikes this computer already tried with the same code."""
    tried = read_json(CATCHUP_JSON, {}) if catchup and CATCHUP_JSON.exists() else {}
    sig = _catchup_sig(t, cpp_code) if catchup else ""
    targets = catchup_targets(t, cpp_code, user, tried) if catchup else lookalike_targets(t, user)
    st = PORT_STATUS.setdefault(t["id"], {})
    st.update(running=True, total=len(targets), tried=0, matched=0, matched_ids=[])
    src_relocs = relocs_for(t)
    unsaved = 0
    for m in targets:
        dst_relocs = relocs_for(m)
        ported = (LA.port_code(cpp_code, t, src_relocs, m, dst_relocs)
                  if src_relocs is not None and dst_relocs is not None else None)
        if ported and PO.is_ps2(m["bin"]) and not src_relocs and not dst_relocs:
            # No addresses in either: the two are the same bytes, and only the function's own name changed
            # in the C++, so the compiled code is the same too. Nothing to send to decomp.me.
            res = {"ok": True, "verified": True, "flags": recorded_flags(t), "reloc_unverified": 0}
        else:
            res = run_verify(m, ported) if ported else {"ok": False}
            if PO.is_ps2(m["bin"]):
                time.sleep(1.0)                      # decomp.me does the compiling: one a second
        st["tried"] += 1
        if not (res.get("ok") and res.get("verified") and not res.get("reloc_unverified")):
            if catchup and not res.get("compiler_unavailable"):
                tried[task_key(m)] = sig
            continue
        with STATE_LOCK:
            if m["status"] == "VERIFIED" or _held_by_someone_else(m, user):
                continue
            record_verified(m, ported, user, tool, res, ported_from=t["id"], write=False)
            m.update(status="VERIFIED", claimed_by="", claim_expires_at=0)
            save_overlay(m)
            release_own_shared_claim(m, user)
            st["matched"] += 1
            st["matched_ids"].append(m["id"])
            unsaved += 1
            if unsaved >= 50:
                save_registry()
                unsaved = 0
    with STATE_LOCK:
        if unsaved:
            save_registry()
        if catchup and tried:
            try:
                write_json(CATCHUP_JSON, tried)
            except OSError:
                pass
        if st["matched"]:
            append_audit({"time": stamp(), "user": user, "action": "VERIFIED",
                          "symbol": f"{st['matched']} look-alike(s) of {t['symbol']}", "va": t["va"],
                          "bytes": "same code, own addresses"})
            print(f"[+] {st['matched']} look-alike(s) of {t['symbol']} matched too -> {len(REGISTRY['entries'])} total")
        st["running"] = False
    return st


def _port_worker() -> None:
    # Carrying a match over to its look-alikes saves the registry too, from this thread, once per group and
    # right behind every match of a batch: its generated files follow as a batch's do (save_registry).
    _BATCH.on = True
    while True:
        job = PORT_JOBS.get()
        try:
            port_lookalikes(*job)
        except Exception:  # keep the worker alive
            import traceback
            traceback.print_exc()
            st = PORT_STATUS.get(job[0]["id"])
            if st:
                st["running"] = False
        finally:
            PORT_JOBS.task_done()


_PORT_THREAD: List[threading.Thread] = []


def porting_left() -> int:
    """How many look-alikes the background worker still has to try. While this is above zero the count of
    new matches can keep rising with nobody pressing anything: each one that matches is a new match."""
    return sum(max(0, int(st.get("total", 0)) - int(st.get("tried", 0)))
               for st in list(PORT_STATUS.values()) if st.get("running"))


def queue_port(t: dict, cpp_code: str, user: str, tool: str, catchup: bool = False, tried: Optional[dict] = None) -> int:
    """Start carrying t's match to its look-alikes in the background; returns how many will be tried."""
    n = len(catchup_targets(t, cpp_code, user, tried or {}) if catchup else lookalike_targets(t, user))
    if not n:
        return 0
    PORT_STATUS[t["id"]] = {"running": True, "total": n, "tried": 0, "matched": 0, "matched_ids": []}
    if not _PORT_THREAD:
        th = threading.Thread(target=_port_worker, name="lookalikes", daemon=True)
        th.start()
        _PORT_THREAD.append(th)
    PORT_JOBS.put((t, cpp_code, user, tool, catchup))
    return n


def catch_up_lookalikes() -> int:
    """A match only carries over to its look-alikes when it is made. Matches made before a look-alike was in
    the queue (a game file added later, such as the prototype, or matches pulled from GitHub) never did, so
    at startup each one is tried on its unmatched look-alikes in the background. That is how the
    prototype's copies of retail code fill in by themselves. Returns how many functions will be tried."""
    if not MV.find_msvc71_bin() or os.environ.get("SCARFACE_NO_CATCHUP") == "1":
        return 0
    tried = read_json(CATCHUP_JSON, {}) if CATCHUP_JSON.exists() else {}
    with STATE_LOCK:
        sources = []
        for members in GROUPS.values():
            if all(m["status"] == "VERIFIED" for m in members):
                continue
            src = next((m for m in members if m["status"] == "VERIFIED" and not PO.is_ps2(m["bin"])
                        and ((REGISTRY["entries"].get(task_key(m)) or {}).get("code") or "").strip()), None)
            if src:
                sources.append(src)
    total = 0
    for t in sources:
        e = REGISTRY["entries"][task_key(t)]
        total += queue_port(t, e["code"], e.get("verified_by") or "Imported (unattributed)",
                            e.get("tool_used") or "", catchup=True, tried=tried)
    return total


# =========================================================================== #
# The easy pass: the portal's own starter code, tried on every open function (no AI)
# =========================================================================== #
# The starter code the portal writes from the disassembly (and from a matched look-alike or the same
# method in another build) already compiles to the exact bytes for many small functions. Nobody finds
# out until someone opens the function and presses Compile. This tries them all, smallest first, in the
# background, and records the ones that match exactly with every address checked.

EASY_TOOL = "the portal's starter code (no AI)"
EASY_RELEASE = 5                                   # raise by hand for a change the files below don't show


def _easy_version() -> str:
    """Which starter code and compiler options a 'tried, no match' was recorded under. It changes by itself
    when any file that writes the starter code or picks the compiler options changes, so a better starter
    or a new flag option (say /arch:SSE for cmov) tries everything again. A plain number raised by hand was
    forgotten after Nov 17, and about 1,300 small functions that match today stayed marked as tried."""
    h = hashlib.sha256(str(EASY_RELEASE).encode())
    for name in ("disasm_synth.py", "starter_synth.py", "class_merge.py", "msvc_verify.py", "lookalikes.py", "decompme.py"):
        try:
            h.update((PORTAL_DIR / "tools" / name).read_bytes().replace(b"\r\n", b"\n"))
        except OSError:
            pass
    return f"{EASY_RELEASE}.{h.hexdigest()[:12]}"


EASY_VERSION = _easy_version()
EASY_MAX = int(os.environ.get("SCARFACE_EASY_MAX", "0"))    # at most this many a run (0: all of them)
EASY_JSON = PRIVATE_DIR / "easy_pass.json"         # which functions this computer already tried (gitignored)
EASY: dict = {"running": False, "stop": False, "total": 0, "tried": 0, "matched": 0, "by": "", "last": ""}
_EASY_START = threading.Lock()


def easy_status() -> dict:
    return {k: EASY[k] for k in ("running", "total", "tried", "matched", "by", "last")}


def easy_targets(user: str, tried: dict) -> List[dict]:
    """Open functions nobody else holds that haven't been tried with this starter code, smallest first."""
    with STATE_LOCK:
        out = [t for t in ALL_TASKS if t["status"] != "VERIFIED" and not PO.is_ps2(t["bin"]) and not archived(t)
               and not _held_by_someone_else(t, user) and tried.get(task_key(t)) != EASY_VERSION]
    out.sort(key=lambda t: (int(t["size"]), t["bin"] == "proto", t["fva_int"]))
    return out[:EASY_MAX] if EASY_MAX else out


def easy_codes(t: dict) -> List[str]:
    """What to try on t: its best checkpoint, a matched look-alike's or counterpart's code rewritten for
    it, and the code written from its disassembly (each reading of it: see synthesize_all)."""
    tb = target_bytes(t)
    if not tb:
        return []
    with STATE_LOCK:
        out = [t.get("best_cpp") or "", lookalike_starter(t)[0], counterpart_starter(t)[0]]
    out += [named_members(t, c) for c in
            synthesize_all(t["symbol"], t["va"], tb, disassemble(tb), relocs=starter_relocs(t, tb))]
    seen, codes = set(), []
    for code in out:
        if code.strip() and code.strip() not in seen:
            seen.add(code.strip())
            codes.append(code)
    return codes


def easy_pass(user: str) -> dict:
    tried = read_json(EASY_JSON, {}) if EASY_JSON.exists() else {}
    targets = easy_targets(user, tried)
    EASY.update(total=len(targets), tried=0, matched=0, by=user, last="")
    unsaved = 0

    def remember() -> None:
        try:
            write_json(EASY_JSON, tried)
        except OSError:
            pass

    try:
        for t in targets:
            if EASY["stop"]:
                break
            hit = None
            unavailable = False
            for code in easy_codes(t):
                res = run_verify(t, code)
                unavailable = bool(res.get("compiler_unavailable"))
                if res.get("ok") and res.get("verified") and not res.get("reloc_unverified"):
                    hit = (code, res)
                    break
                if unavailable:
                    break
            EASY["tried"] += 1
            if unavailable:
                EASY["last"] = "The compiler or the game file is missing, so the pass stopped."
                break
            if not hit:
                tried[task_key(t)] = EASY_VERSION
                continue
            with STATE_LOCK:
                if t["status"] == "VERIFIED" or _held_by_someone_else(t, user):
                    continue
                record_verified(t, hit[0], user, EASY_TOOL, hit[1], write=False)
                t.update(status="VERIFIED", claimed_by="", claim_expires_at=0)
                save_overlay(t)
                EASY["matched"] += 1
                EASY["last"] = f"{t['symbol']} ({t['va']}, {t['size']} bytes)"
                unsaved += 1
                if unsaved >= 25:
                    save_registry()
                    remember()
                    unsaved = 0
    finally:
        with STATE_LOCK:
            if unsaved:
                save_registry()
            remember()
            if EASY["matched"]:
                append_audit({"time": stamp(), "user": user, "action": "VERIFIED",
                              "symbol": f"{EASY['matched']} function(s) from the portal's starter code", "va": "",
                              "bytes": "easy pass, no AI"})
                print(f"[+] Easy pass by {user}: {EASY['matched']} matched of {EASY['tried']} tried "
                      f"-> {len(REGISTRY['entries'])} total")
            EASY.update(running=False, stop=False)
    return easy_status()


def start_easy_pass(user: str) -> dict:
    with _EASY_START:
        if EASY["running"]:
            return dict(easy_status(), ok=True)
        if not MV.find_msvc71_bin():
            return {"ok": False, "error": NO_COMPILER_HELP}
        EASY.update(running=True, stop=False, total=0, tried=0, matched=0, by=user, last="")
        threading.Thread(target=easy_pass, args=(user,), name="easy-pass", daemon=True).start()
    return dict(easy_status(), ok=True)


# --------------------------------------------------------------------------- the PS2 easy pass
# The same idea for the PS2 game, through decomp.me: the smallest functions get C++ written from their two
# or three instructions (tools/ps2_shapes.py), a function whose look-alike is matched gets that code with its
# own addresses, and a function paired with a matched Xbox one gets the Xbox C++ when it names no address.
# Every compile goes through one scratch on decomp.me (compiling saves nothing there), an object already
# made from the same text is reused, and real compiles are spaced out and capped: decomp.me is a shared,
# free service, and this must stay a light user of it.
PS2_EASY_TOOL = "the portal's starter code for PS2 (no AI)"
PS2_EASY_VERSION = 5          # 3: functions that end in a jump; 4: exceptions off; 5: the second build
PS2_EASY_JSON = PRIVATE_DIR / "ps2_easy_pass.json"        # the scratch compiled through, and what was tried (gitignored)
PS2_EASY_PAUSE = float(os.environ.get("SCARFACE_PS2_EASY_PAUSE", "2"))     # seconds between real compiles
PS2_EASY_MAX = int(os.environ.get("SCARFACE_PS2_EASY_MAX", "400"))         # real compiles a run
PS2_EASY_WAIT = float(os.environ.get("SCARFACE_PS2_EASY_WAIT", "75"))       # seconds to let the tab reconnect
PS2_PROBE_MAX = 12                 # compiles a probe may ask for at once
PS2_SHAPE_SIZES = (8, 12, 16, 20)
PS2_FAMILY_TRIES = 6             # a family of shapes on trial is dropped for the run after this many tries with no match
PS2EASY: dict = {"running": False, "stop": False, "total": 0, "tried": 0, "matched": 0, "compiles": 0, "by": "", "last": ""}
_ADDRESS_NAME = re.compile(r"\b(?:sub|DAT|func|D|g)_[0-9A-Fa-f]{8}\b")
# Visual C++ words in C++ that came from the Xbox game; CodeWarrior has no use for them.
PS2_PRELUDE = "#define __cdecl\n#define __stdcall\n#define __fastcall\n#define __thiscall\n"


def ps2_easy_status() -> dict:
    return dict({k: PS2EASY[k] for k in ("running", "total", "tried", "matched", "compiles", "by", "last")},
                connected=BRIDGE.connected())


def ps2_family(t: dict) -> str:
    """The family of shapes on trial that t belongs to ('' for none): see tools/ps2_shapes.py family()."""
    tb = target_bytes(t)
    if not tb or len(tb) not in PS2_SHAPE_SIZES:
        return ""
    return PSH.family(struct.unpack(f"<{len(tb) // 4}I", tb))


def ps2_easy_codes(t: dict) -> List[str]:
    """What to try on a PS2 function, the likeliest first."""
    img, tb = image_for(t["bin"]), target_bytes(t)
    if img is None or not tb:
        return []
    out: List[str] = []
    if len(tb) in PS2_SHAPE_SIZES:
        out += PSH.sources(struct.unpack(f"<{len(tb) // 4}I", tb), t["fva_int"], getattr(img, "gp", 0))
    with STATE_LOCK:
        out.append(lookalike_starter(t)[0])
        twin = counterpart_starter(t)[0]
    if twin and not _ADDRESS_NAME.search(twin):            # the Xbox addresses would be wrong here
        out.append(PS2_PRELUDE + twin)
    seen, codes = set(), []
    for code in out:
        if code.strip() and code.strip() not in seen:
            seen.add(code.strip())
            codes.append(code)
    return codes


def ps2_easy_pass(user: str) -> dict:
    state = read_json(PS2_EASY_JSON, {}) if PS2_EASY_JSON.exists() else {}
    tried = state.setdefault("tried", {})
    with STATE_LOCK:
        targets = [t for t in ALL_TASKS if PO.is_ps2(t["bin"]) and t["status"] != "VERIFIED" and not archived(t)
                   and not _held_by_someone_else(t, user) and tried.get(task_key(t)) != PS2_EASY_VERSION]
    targets.sort(key=lambda t: (int(t["size"]), t["fva_int"]))
    PS2EASY.update(total=len(targets), tried=0, matched=0, compiles=0, by=user, last="")
    unsaved = 0
    trial: Dict[str, List[int]] = defaultdict(lambda: [0, 0])          # family on trial -> [tried, matched] this run

    def remember() -> None:
        try:
            write_json(PS2_EASY_JSON, state)
        except OSError:
            pass

    try:
        for t in targets:
            if PS2EASY["stop"]:
                break
            if PS2EASY["compiles"] >= PS2_EASY_MAX:
                PS2EASY["last"] = (f"Stopped after {PS2_EASY_MAX} compiles on decomp.me, to stay a light user of it. "
                                   "Run it again later to go on.")
                break
            fam = ps2_family(t)
            if fam and trial[fam][0] >= PS2_FAMILY_TRIES and not trial[fam][1]:
                continue                                   # this family isn't matching: no more compiles on it this run
            codes = ps2_easy_codes(t)
            if not codes:
                continue                                   # nothing to try yet: not counted, not remembered
            hit, unavailable = None, False
            for code in codes:
                text = [x.replace("\r\n", "\n") for x in DME._inline_project_includes(code, [INCLUDE_DIR])]
                real = _ps2_key(*text) not in PS2_OBJECTS
                real_second = _ps2_key(*text, "", PV.SECOND_COMPILER) not in PS2_OBJECTS
                res = run_verify_ps2(t, code, through=state.get("slug", ""))
                if res.get("compiler_unavailable") and not PS2EASY["stop"] and BRIDGE.wait_connected(PS2_EASY_WAIT):
                    res = run_verify_ps2(t, code, through=state.get("slug", ""))     # the tab came back: once more
                if res.get("compiler_unavailable"):
                    unavailable = True
                    break
                if real_second and res.get("tried_second"):
                    PS2EASY["compiles"] += 1                   # the second build was asked too
                    time.sleep(PS2_EASY_PAUSE)
                if real:
                    PS2EASY["compiles"] += 1
                    if not state.get("slug") and _SLUG_RE.match(t.get("decompme_slug", "") or ""):
                        state["slug"] = t["decompme_slug"]         # every later compile goes through this scratch
                    time.sleep(PS2_EASY_PAUSE)
                if res.get("ok") and res.get("verified") and not res.get("reloc_unverified"):
                    hit = (code, res)
                    break
                if PS2EASY["stop"] or PS2EASY["compiles"] >= PS2_EASY_MAX:
                    break
            if unavailable:
                PS2EASY["last"] = ("Your decomp.me tab isn't connected, so the pass stopped. Open decomp.me, click the "
                                   "Scarface bookmark there, and start it again.")
                break
            PS2EASY["tried"] += 1
            if fam:
                trial[fam][0] += 1
                trial[fam][1] += 1 if hit else 0
            if not hit:
                if not PS2EASY["stop"] and PS2EASY["compiles"] < PS2_EASY_MAX:
                    tried[task_key(t)] = PS2_EASY_VERSION
                continue
            with STATE_LOCK:
                if t["status"] == "VERIFIED" or _held_by_someone_else(t, user):
                    continue
                record_verified(t, hit[0], user, PS2_EASY_TOOL, hit[1], write=False)
                t.update(status="VERIFIED", claimed_by="", claim_expires_at=0)
                save_overlay(t)
                PS2EASY["matched"] += 1
                PS2EASY["last"] = f"{t['symbol']} ({t['va']}, {t['size']} bytes)"
                unsaved += 1
                if unsaved >= 25:
                    save_registry()
                    remember()
                    unsaved = 0
    finally:
        with STATE_LOCK:
            if unsaved:
                save_registry()
            remember()
            if PS2EASY["matched"]:
                append_audit({"time": stamp(), "user": user, "action": "VERIFIED",
                              "symbol": f"{PS2EASY['matched']} PS2 function(s) from the portal's starter code", "va": "",
                              "bytes": "PS2 easy pass, no AI"})
                print(f"[+] PS2 easy pass by {user}: {PS2EASY['matched']} matched of {PS2EASY['tried']} tried, "
                      f"{PS2EASY['compiles']} compiles on decomp.me -> {len(REGISTRY['entries'])} total")
            dropped = sorted(f for f, (n, hits) in trial.items() if n >= PS2_FAMILY_TRIES and not hits)
            if dropped:
                PS2EASY["last"] = ((PS2EASY["last"] + " ") if PS2EASY["last"] else "") + (
                    f"Shapes on trial that did not match in {PS2_FAMILY_TRIES} tries and were left alone: {', '.join(dropped)}.")
            PS2EASY.update(running=False, stop=False)
    return ps2_easy_status()


def start_ps2_easy_pass(user: str) -> dict:
    with _EASY_START:
        if PS2EASY["running"]:
            return dict(ps2_easy_status(), ok=True)
        if image_for("ps2") is None:
            return {"ok": False, "error": "binaries/SLUS_211.11 is missing, so there is nothing to compare against."}
        if PV.local_compiler() is None and not BRIDGE.wait_connected(PS2_EASY_WAIT):
            return {"ok": False, "not_connected": True,
                    "error": "Your decomp.me tab isn't connected. Open decomp.me, click the Scarface bookmark in that "
                             "tab (docs/PS2.md has the steps), and start again."}
        PS2EASY.update(running=True, stop=False, total=0, tried=0, matched=0, compiles=0, by=user, last="")
        threading.Thread(target=ps2_easy_pass, args=(user,), name="ps2-easy-pass", daemon=True).start()
    return dict(ps2_easy_status(), ok=True)


# =========================================================================== #
# AI proxy (the contributor's own key; never logged or stored)
# =========================================================================== #

_BASE_PROMPT = ("You reconstruct C++ for Microsoft Visual C++ .NET 2003 (MSVC 7.1) so that it compiles to the exact "
                "target bytes. Write normal, readable C++ only: no inline assembly (except a debug breakpoint written "
                "exactly `__asm { int 3 }`), no __declspec(naked), no section pragmas, no byte arrays. Reply with one "
                "```cpp code block.")


def _load_system_prompt() -> str:
    """The base rules plus the measured code-generation facts from the AI handoff file."""
    try:
        text = HANDOFF_MD.read_text(encoding="utf-8")
        start = text.index("## Code generation facts")
        end = text.find("\n## ", start + 5)
        return _BASE_PROMPT + "\n\n" + text[start:end if end != -1 else None].strip()
    except (OSError, ValueError):
        return _BASE_PROMPT


SYSTEM_PROMPT = _load_system_prompt()


AI_TIMEOUT = 900           # seconds per request: at high reasoning a model can think for many minutes on a big function
OLLAMA_TIMEOUT = 1200      # a model running on this computer can be much slower
# Every provider is asked to reason at this level (the connection test is left at the model's default, to stay
# cheap). A model that doesn't take the setting gets the same request again without it.
REASONING = "high"
QUICK_BYTES = 8                    # the page's TINY_BYTES: functions this small are asked quickly, a few times at most
ANTHROPIC_MAX_TOKENS = 64000   # thinking counts toward max_tokens, so high effort needs room
# Anthropic API version. In 2026-10-21 temperature/top_p/top_k were removed (sending one is a 400 on every model).
ANTHROPIC_VERSION = "2026-10-21"
ANTHROPIC_OLD_VERSION = "2023-06-01"
TEST_PROMPT = "Reply with the single word OK."


def _http_json(url: str, body: Optional[dict], headers: dict, timeout: int = AI_TIMEOUT) -> Tuple[int, dict, str]:
    data = json.dumps(body).encode() if body is not None else None
    req = urllib.request.Request(url, data=data, headers={"Content-Type": "application/json", **headers},
                                 method="POST" if body is not None else "GET")
    try:
        with urllib.request.urlopen(req, timeout=timeout) as r:
            raw = r.read().decode("utf-8", "replace")
            return r.status, (json.loads(raw) if raw.strip() else {}), raw
    except urllib.error.HTTPError as e:
        raw = e.read().decode("utf-8", "replace")
        try:
            return e.code, json.loads(raw), raw
        except Exception:
            return e.code, {}, raw


_HTTP_HINTS = {
    401: "The API key was rejected. Check that you pasted the whole key.",
    403: "This key can't use that model (or billing isn't set up for it).",
    404: "Model not found. Check the model name.",
    429: "Rate limit or quota reached. Wait a minute, or check your plan and billing.",
    529: "The provider is overloaded right now. Try again in a minute.",
}


def _err(status: int, raw: str, key: str) -> str:
    text = raw[:300].replace(key, "***") if key else raw[:300]
    hint = _HTTP_HINTS.get(status) or (_HTTP_HINTS[401] if status == 400 and "api key not valid" in raw.lower() else "")
    if not hint and status >= 500:
        hint = "The provider had a problem. Try again in a minute."
    return f"{hint} (HTTP {status}: {text})" if hint else f"HTTP {status}: {text}"


def _rejects_temperature(st: int, raw: str) -> bool:
    """Newer reasoning models only accept their default temperature and answer 400 when one is set."""
    return st == 400 and "temperature" in raw.lower()


def _default_temperature_only(model: str) -> bool:
    """OpenAI reasoning models (o-series, GPT-5 and later) take only their default temperature; leaving it out
    saves a rejected request. Works for OpenRouter names too (openai/gpt-6.1-sol)."""
    m = model.lower().rsplit("/", 1)[-1].lstrip("~")
    return bool(re.match(r"^(o\d|gpt-([5-9]|\d\d))", m))


def _no_text(reason: str) -> str:
    reason = (reason or "").lower()
    if reason in ("length", "max_tokens", "max_output_tokens"):
        return "The model ran out of output space before it finished. Try again, or pick a model with more output."
    if reason in ("refusal", "safety", "content_filter", "prohibited_content", "blocklist", "recitation"):
        return f"The model declined to answer ({reason}). Try again or use another model."
    return f"The model sent back no text ({reason or 'no reason given'}). Try again."


def _openai_style(url: str, key: str, model: str, prompt: str, extra_headers: Optional[dict] = None,
                  system: str = "", timeout: int = AI_TIMEOUT, reasoning: Optional[dict] = None) -> Tuple[bool, str, str]:
    """reasoning: extra body fields that ask for more thinking ({"reasoning_effort": "high"} on OpenAI and
    compatible servers, {"reasoning": {"effort": "high"}} on OpenRouter). Dropped again if the server refuses them."""
    msgs = ([{"role": "system", "content": system}] if system else []) + [{"role": "user", "content": prompt}]
    body = {"model": model, "messages": msgs, **(reasoning or {})}
    if not _default_temperature_only(model):
        body["temperature"] = 0.2
    headers = {"Authorization": f"Bearer {key}"} if key else {}
    headers.update(extra_headers or {})
    st, j, raw = _http_json(url, body, headers, timeout)
    for _ in range(2):
        if "temperature" in body and _rejects_temperature(st, raw):
            body.pop("temperature")
        elif reasoning and st in (400, 422) and any(k in body for k in reasoning):
            for k in reasoning:               # an older or non-reasoning model that doesn't take the setting
                body.pop(k, None)
        else:
            break
        st, j, raw = _http_json(url, body, headers, timeout)
    if st != 200:
        return False, _err(st, raw, key), model
    try:
        choice = j["choices"][0]
        msg = choice["message"]
    except Exception:
        return False, "Unexpected answer from the provider: " + (raw[:200].replace(key, "***") if key else raw[:200]), model
    text = msg.get("content") or ""
    if isinstance(text, list):                   # some compatible servers send content parts
        text = "".join(part.get("text", "") for part in text if isinstance(part, dict))
    if not str(text).strip():
        return False, _no_text("refusal" if msg.get("refusal") else choice.get("finish_reason", "")), model
    return True, text, j.get("model", model)


def _gemini(key: str, model: str, prompt: str, system: str = "", reasoning: str = "") -> Tuple[bool, str, str]:
    """Gemini 3 and later are meant to run at their default temperature (lower can make them loop), so none
    is sent. reasoning sets the thinking level (dropped for a model that refuses it). A retired model name (404)
    is swapped for one the key can use."""
    base = "https://generativelanguage.googleapis.com/v1beta"
    body = {"contents": [{"role": "user", "parts": [{"text": prompt}]}]}
    if system:
        body["system_instruction"] = {"parts": [{"text": system}]}
    hdr = {"x-goog-api-key": key}

    def call(m: str):
        url = f"{base}/models/{urllib.parse.quote(m)}:generateContent"
        b = dict(body, generationConfig={"thinkingConfig": {"thinkingLevel": reasoning}}) if reasoning else body
        st, j, raw = _http_json(url, b, hdr)
        if reasoning and st == 400 and "think" in raw.lower():     # a model without thinking levels
            st, j, raw = _http_json(url, body, hdr)
        if st != 200:
            return False, _err(st, raw, key), m, st
        cand = (j.get("candidates") or [{}])[0]
        parts = (cand.get("content") or {}).get("parts") or []
        text = "".join(p.get("text", "") for p in parts if not p.get("thought"))
        if not text.strip():
            reason = cand.get("finishReason") or (j.get("promptFeedback") or {}).get("blockReason") or ""
            return False, _no_text(str(reason)), m, st
        return True, text, m, st

    m = model.replace("models/", "").strip()
    ok, text, used, st = call(m)
    if ok or st != 404:
        return ok, text, used
    st2, j2, raw2 = _http_json(f"{base}/models", None, hdr, timeout=30)       # model retired: pick one that exists
    if st2 == 200:
        names = [x["name"].replace("models/", "") for x in j2.get("models", [])
                 if "generateContent" in (x.get("supportedGenerationMethods") or []) and "gemini" in x.get("name", "")
                 and not any(k in x.get("name", "") for k in ("image", "tts", "embedding", "live", "audio"))]
        for alt in names[:3]:
            ok, alt_text, used, _ = call(alt)
            if ok:
                return True, alt_text, used
    return False, text + f" No replacement was found for '{m}'; pick another model.", m


def _anthropic(key: str, model: str, prompt: str, system: str = "", reasoning: str = "") -> Tuple[bool, str, str]:
    """reasoning: the effort level, with adaptive thinking (Claude 4.6 and later). An older model that doesn't take
    them gets the request again without."""
    body = {"model": model, "max_tokens": 16000, "messages": [{"role": "user", "content": prompt}]}
    if system:
        body["system"] = system
    if reasoning:
        body.update(max_tokens=ANTHROPIC_MAX_TOKENS, thinking={"type": "adaptive"}, output_config={"effort": reasoning})
    url = "https://api.anthropic.com/v1/messages"
    hdrs = {"x-api-key": key, "anthropic-version": ANTHROPIC_VERSION}
    st, j, raw = _http_json(url, body, hdrs)
    if st == 400 and "anthropic-version" in raw.lower():      # an older API that doesn't know the new version
        hdrs["anthropic-version"] = ANTHROPIC_OLD_VERSION
        st, j, raw = _http_json(url, body, hdrs)
    low = raw.lower()
    if reasoning and st == 400 and any(w in low for w in ("thinking", "effort", "output_config", "max_tokens")):
        for k in ("thinking", "output_config"):
            body.pop(k, None)
        body["max_tokens"] = 16000
        st, j, raw = _http_json(url, body, hdrs)
    if st != 200:
        return False, _err(st, raw, key), model
    text = "".join(b.get("text", "") for b in j.get("content", []) if b.get("type") == "text")
    if not text.strip():
        return False, _no_text(j.get("stop_reason", "")), model
    return True, text, j.get("model", model)


def _ollama(model: str, prompt: str, system: str = "", reasoning: str = "") -> Tuple[bool, str, str]:
    """reasoning turns thinking on: gpt-oss models take a level, the other thinking models only on/off. A model
    that can't think gets the request again without it."""
    msgs = ([{"role": "system", "content": system}] if system else []) + [{"role": "user", "content": prompt}]
    body = {"model": model, "stream": False, "options": {"temperature": 0.2}, "messages": msgs}
    if reasoning:
        body["think"] = reasoning if "gpt-oss" in model.lower() else True
    url = "http://127.0.0.1:11434/api/chat"
    st, j, raw = _http_json(url, body, {}, OLLAMA_TIMEOUT)
    if reasoning and st == 400 and "think" in raw.lower():
        body.pop("think")
        st, j, raw = _http_json(url, body, {}, OLLAMA_TIMEOUT)
    if st == 404:
        return False, f"Ollama doesn't have '{model}' yet. Download it first: ollama pull {model}", model
    if st != 200:
        return False, _err(st, raw, ""), model
    text = (j.get("message") or {}).get("content", "")
    if not text.strip():
        return False, _no_text(j.get("done_reason", "")), model
    return True, text, j.get("model", model)


def _chat_url(url: str) -> str:
    """An OpenAI-compatible base URL ('https://host/v1') gets '/chat/completions' added; a full URL is kept."""
    u = url.strip().rstrip("/")
    if re.search(r"/chat/completions$", u):
        return u
    return u + ("/chat/completions" if re.search(r"/v\d+[a-z]*$", u) else "/v1/chat/completions")


def ai_call(cfg: dict) -> dict:
    provider = (cfg.get("provider") or "").strip()
    model = (cfg.get("model") or "").strip()
    key = (cfg.get("api_key") or "").strip()
    test = bool(cfg.get("is_test"))
    prompt = TEST_PROMPT if test else (cfg.get("prompt") or "")
    system = "" if test else SYSTEM_PROMPT          # the test only checks the key and the model, cheaply
    if not prompt:
        return {"ok": False, "error": "Empty prompt."}
    if provider not in ("gemini", "openai", "argon", "custom_api", "anthropic", "ollama"):
        return {"ok": False, "error": f"Unknown provider '{provider}'."}
    if provider not in ("ollama", "custom_api") and not key:
        return {"ok": False, "error": "Paste an API key first."}
    if provider == "custom_api" and not re.match(r"^https?://", (cfg.get("custom_url") or "").strip()):
        return {"ok": False, "error": "Custom URL must start with http:// or https://"}
    if not model and provider != "gemini":
        return {"ok": False, "error": "Pick a model, or type its name."}
    label = {"argon": "OpenRouter", "custom_api": "the custom URL", "ollama": "Ollama"}.get(provider, provider.title())
    # a function of a few bytes doesn't need minutes of thinking: the page asks for a quick answer for those
    effort = "" if test else ("low" if cfg.get("quick") else REASONING)
    try:
        if provider == "gemini":
            ok, text, used = _gemini(key, model or "gemini-flash-latest", prompt, system, effort)
        elif provider == "openai":
            # Only reasoning models take reasoning_effort; an older one (gpt-4.1) would refuse the request.
            r = {"reasoning_effort": effort} if effort and _default_temperature_only(model) else None
            ok, text, used = _openai_style("https://api.openai.com/v1/chat/completions", key, model, prompt,
                                           system=system, reasoning=r)
        elif provider == "argon":
            ok, text, used = _openai_style("https://openrouter.ai/api/v1/chat/completions", key, model, prompt,
                                           {"X-Title": "Scarface Decomp Portal"}, system=system,
                                           reasoning={"reasoning": {"effort": effort}} if effort else None)
        elif provider == "custom_api":
            ok, text, used = _openai_style(_chat_url(cfg["custom_url"]), key, model, prompt, system=system,
                                           reasoning={"reasoning_effort": effort} if effort else None)
        elif provider == "anthropic":
            ok, text, used = _anthropic(key, model, prompt, system, effort)
        else:
            ok, text, used = _ollama(model, prompt, system, effort)
    except urllib.error.URLError as e:
        reason = getattr(e, "reason", e)
        if isinstance(reason, TimeoutError):
            return {"ok": False, "error": f"{label} took too long to answer. Try again, or pick a faster model."}
        if provider == "ollama":
            return {"ok": False, "error": "Could not reach Ollama on this computer (127.0.0.1:11434). "
                                          "Is it running? Start it with: ollama serve"}
        return {"ok": False, "error": f"Could not reach {label}: {reason}"}
    except TimeoutError:
        return {"ok": False, "error": f"{label} took too long to answer. Try again, or pick a faster model."}
    except Exception as e:  # never echo the key
        return {"ok": False, "error": f"{type(e).__name__}: {str(e).replace(key, '***') if key else e}"}
    return {"ok": True, "reply": text, "used_model": used} if ok else {"ok": False, "error": text}


# =========================================================================== #
# Git sync (maintainers only)
# =========================================================================== #

# docs/feed.xml, docs/functions.json, docs/map.json and docs/badge.svg are made from the registry too
# (registry_outputs.py): the website's feed, its list of rebuilt functions, its map of the code and the progress
# badge, so they go up with every sync.
GIT_PATHS = ["reconstructed_src", "reports/verified_registry.json", "reports/names.json", "reports/reverify_report.md",
             "reports/decomp_audit_log.json", "reports/progress.json", "README.md", "docs/feed.xml", "docs/functions.json",
             "docs/sitemap.xml", "docs/map.json", "docs/badge.svg"]


NOT_A_CLONE = ("This folder isn't connected to GitHub: it was downloaded as a ZIP, so it has no .git folder. "
               "Connect it once with the commands under \"Downloaded the ZIP?\" in docs/CONTRIBUTING.md, "
               "then press Sync again.")
PUSH_BEHIND = ("Saved here, but GitHub has newer changes than this folder. Run \"git pull\" in the project "
               "folder, then press Sync again.")


def _same_folder(a: str, b: Path) -> bool:
    return os.path.normcase(os.path.realpath(a)) == os.path.normcase(os.path.realpath(str(b)))


def announce_on_discord() -> dict:
    """After a push: post the new matches to the Discord webhook set up on this computer, if any
    (portal/tools/discord_feed.py). Never fails the push."""
    try:
        with STATE_LOCK:
            main = [t for t in ALL_TASKS if t["bin"] in ("pc", "xb") and not archived(t)]
            done = sum(1 for t in main if t["status"] == "VERIFIED")
            good = GOOD.rank(ALL_TASKS, 3)
            registry = {"entries": dict(REGISTRY.get("entries", {}))}
        res = DISCORD.announce_new(BASE_DIR, registry, done, len(main), good)
    except Exception as e:  # noqa: BLE001 - a Discord problem must not break syncing
        res = {"skipped": f"error: {e}"}
    if res.get("posted"):
        print(f"[discord] posted {res['posted']} new match(es)")
    return res


def git_sync(user: str, base: Path = BASE_DIR) -> dict:
    def run(args, timeout=120):
        p = subprocess.run(["git"] + args, cwd=base, capture_output=True, text=True, timeout=timeout)
        return p.returncode, (p.stdout + p.stderr).strip()
    try:
        rc, top = run(["rev-parse", "--show-toplevel"])
        if rc or not _same_folder(top, base):       # no .git here (a ZIP download), or a folder inside another repo
            return {"ok": False, "error": NOT_A_CLONE}
        if base == BASE_DIR and UPDATE.get("restart"):
            return {"ok": False, "error": RESTART_FIRST}
        # Never stage a maintainer's work on a development branch or push an unrelated index.
        rc, branch = run(["symbolic-ref", "--quiet", "--short", "HEAD"])
        linked, upstream = run(["rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{u}"])
        if rc or branch != "main" or linked or upstream != "origin/main":
            return {"ok": False, "can_export": True, "error":
                    "Publishing needs main tracking origin/main. This folder is on "
                    + (branch if not rc else "a detached commit") + ". Download JSON here, then use "
                    "Import a submission in your main checkout. Nothing was staged or pushed."}
        excluded = [":(exclude)" + path for path in GIT_PATHS]
        if run(["diff", "--cached", "--quiet", "--", "."] + excluded)[0]:
            return {"ok": False, "can_export": True, "error":
                    "Other files are staged for commit. Finish that work first or download JSON. Nothing was pushed."}
        # GitHub moved on since this folder was updated: bring its changes in first (keeping everything saved
        # here), so the push below goes straight on top instead of being turned away.
        state = SU.status(base, fetch=True)
        if state["state"] == "diverged":
            return {"ok": False, "error": PUSH_BEHIND, "can_export": True}
        if state["state"] not in ("current", "behind", "ahead", "off"):
            return {"ok": False, "error": state["message"], "can_export": True}
        if state["state"] == "behind":
            up = apply_update(base)
            if not up.get("ok"):
                return {"ok": False, "error": "GitHub has newer changes, and they couldn't be brought in first. "
                        + str(up.get("message", ""))}
            if up.get("portal_changed") and base == BASE_DIR:
                return {"ok": False, "error": UPDATED_RESTART}
        # A failed push leaves a local commit. Retry it even if no new files have changed.
        rc, ahead = run(["log", "--format=%s", "origin/main..HEAD"])
        if rc or any(not re.fullmatch(r"Verified functions: \d+ total \(synced from portal by .+\)", title)
                     for title in ahead.splitlines()):
            return {"ok": False, "error": "This copy has unpublished commits outside the portal. "
                    "Review them in Git before publishing.", "can_export": True}
        # Background runs (look-alikes, the easy pass) record matches in memory and save in batches. Write the
        # registry and everything generated from it together, and stage them before anything else is recorded,
        # or the commit can hold generated files that are one match ahead of the registry.
        with STATE_LOCK:
            if base == BASE_DIR and REGISTRY.get("entries"):
                try:
                    save_registry()   # also writes the website and portal totals, once, after updating
                    if _OUTPUTS["stale"]:
                        refresh_outputs()
                except Exception as exc:
                    return {"ok": False, "can_export": True, "error":
                            "Could not save the registry and website together. Nothing was pushed. " + str(exc)[:240]}
            rc, out = run(["add", "--"] + [p for p in GIT_PATHS if (base / p).exists()])
        if rc:
            return {"ok": False, "error": "git add failed: " + out[-400:]}
        rc, out = run(["diff", "--cached", "--quiet"])
        if rc not in (0, 1):
            return {"ok": False, "error": "Could not check staged changes. Nothing was pushed."}
        if rc == 0 and not ahead:
            return {"ok": True, "message": "Nothing new to commit. GitHub is up to date."}
        n = len(REGISTRY.get("entries", {}))
        if rc == 1:
            rc, out = run(["commit", "-m", f"Verified functions: {n} total (synced from portal by {user})"])
            if rc:
                return {"ok": False, "error": "git commit failed: " + out[-400:]}
        rc, out = run(["push", "origin", "HEAD:refs/heads/main"], timeout=300)
        if rc and ("fetch first" in out or "non-fast-forward" in out):
            return {"ok": False, "error": PUSH_BEHIND}
        if rc:
            return {"ok": False, "error": "Saved locally. Check Git access, then try Publish to GitHub again. "
                    + out[-400:], "can_export": True}
        threading.Thread(target=announce_on_discord, name="discord", daemon=True).start()
        return {"ok": True, "message": "Published the registry, reconstructed source and website data together."}
    except FileNotFoundError:
        return {"ok": False, "error": "git is not installed or not on PATH."}
    except subprocess.TimeoutExpired:
        return {"ok": False, "error": "git timed out."}


# =========================================================================== #
# Updating from GitHub (portal/tools/self_update.py): the launchers update before the portal starts; while it
# runs it checks every half hour and offers an Update button, and Submit updates first.
# =========================================================================== #

UPDATE_LOCK = threading.Lock()
UPDATE_CHECK_SECONDS = max(60, int(float(os.environ.get("SCARFACE_UPDATE_CHECK_MINUTES", "30")) * 60))
UPDATE: Dict[str, object] = {"state": "unknown", "behind": 0, "ahead": 0, "new_matches": 0, "portal_changed": False,
                             "message": "", "checked": 0.0, "running": False, "restart": False, "last": ""}
UPDATE_REGEN_MARK = PRIVATE_DIR / "update_regenerate.json"     # written by portal/scripts/update_portal.py
RESTART_FIRST = ("The portal was updated from GitHub while it was running. Close it and start it again "
                 "(START_PORTAL.bat), then press the button again. Everything you saved is kept.")
UPDATED_RESTART = ("This folder was brought up to date with GitHub first, and that updated the portal itself. Close "
                   "the portal and start it again, then press Submit your work again. Your matches were kept.")


CLAIM_CHECK_SECONDS = 600          # a claim asks GitHub again when the last check is older than this


def matched_on_github(t: dict) -> str:
    """Who matched this function on GitHub while this folder was behind, or "". A folder that is behind still
    lists such a function as free, and work on it is thrown away when it is sent in. Asks GitHub at most once
    every CLAIM_CHECK_SECONDS; offline, updates off or anything going wrong means "" (the claim goes ahead)."""
    try:
        if SU.disabled():
            return ""
        st = update_summary()
        if time.time() - float(st.get("checked") or 0) > CLAIM_CHECK_SECONDS and not st.get("running"):
            st = check_for_update()
        if st.get("state") not in ("behind", "diverged") or not st.get("new_matches"):
            return ""
        return str(SU.matched_upstream(BASE_DIR).get(task_key(t)) or "")
    except Exception:                    # noqa: BLE001 - never stop a claim because the check failed
        return ""


def update_summary() -> dict:
    with UPDATE_LOCK:
        return {k: UPDATE[k] for k in ("state", "behind", "ahead", "new_matches", "portal_changed", "message",
                                       "checked", "running", "restart", "last")}


def check_for_update(fetch: bool = True) -> dict:
    """Ask GitHub whether there is anything new (a fetch; nothing in the folder changes)."""
    st = SU.status(BASE_DIR, fetch=fetch)
    with UPDATE_LOCK:
        UPDATE.update({k: st.get(k, UPDATE[k]) for k in ("state", "behind", "ahead", "new_matches", "portal_changed",
                                                         "message", "checked")})
    return st


def _update_checker() -> None:
    time.sleep(30)                      # let the portal finish starting first
    while True:
        if not UPDATE["running"]:
            try:
                check_for_update()
            except Exception as e:  # noqa: BLE001 - a failed check is tried again next time
                print(f"[!] Couldn't check GitHub for updates: {e}")
        time.sleep(UPDATE_CHECK_SECONDS)


def update_busy() -> str:
    """Background work that is writing the registry: an update waits until it has finished."""
    if IMPORT_STATUS.get("running") or GH_IMPORT.get("running"):
        return "a submission is being imported"
    if EASY.get("running") or PS2EASY.get("running"):
        return "the easy pass is running"
    if porting_left():
        return "look-alikes of a new match are still being tried"
    return ""


def apply_update(base: Path = BASE_DIR) -> dict:
    """Update the folder from GitHub while the portal runs, then read the registry and the work list again so
    the new matches show at once. When the portal's own code changed, it asks to be started again."""
    if base != BASE_DIR:
        return SU.update(base)            # another folder (the tests): its own portal/private/update_backups
    busy = update_busy()
    if busy:
        return {"ok": False, "updated": False, "message": f"Not now: {busy}. Update when it has finished."}
    with UPDATE_LOCK:
        if UPDATE["running"]:
            return {"ok": False, "updated": False, "message": "An update is already running."}
        if GH_IMPORT.get("running"):            # started since update_busy() looked (start_github_import)
            return {"ok": False, "updated": False, "message": "Not now: a submission is being imported. Update "
                                                              "when it has finished."}
        UPDATE["running"] = True
    res: dict = {"ok": False, "updated": False, "message": ""}
    try:
        with STATE_LOCK:
            timer = _OUTPUTS.get("timer")
            if timer is not None:
                timer.cancel()
                _OUTPUTS["timer"] = None
            res = SU.update(BASE_DIR, PRIVATE_DIR / "update_backups")
            if res.get("updated"):
                load_registry()
                use_pending_registry(res)
                load_tasks()
                if res.get("portal_changed"):
                    # this process still runs the old code: the generated files are written by the new one
                    UPDATE["restart"] = True
                    UPDATE_REGEN_MARK.parent.mkdir(parents=True, exist_ok=True)
                    UPDATE_REGEN_MARK.write_text(json.dumps({"regenerate": True}), encoding="utf-8")
                    res["message"] = str(res.get("message", "")) + " The portal itself was updated: close it and " \
                        "start it again to finish."
                elif res.get("regenerate") or _OUTPUTS.get("stale"):
                    _write_outputs_now()
                print("[*] " + str(res.get("message", "")))
        return res
    except Exception as e:  # noqa: BLE001
        return {"ok": False, "updated": False, "message": f"The update stopped: {e}"}
    finally:
        with UPDATE_LOCK:
            UPDATE["running"] = False
            UPDATE["last"] = str(res.get("message", ""))
        try:
            check_for_update(fetch=False)
        except Exception:  # noqa: BLE001
            pass


def use_pending_registry(res: dict) -> bool:
    """The update moved the folder forward but couldn't write the merged registry (another program had it open,
    #422): the file on disk is GitHub's, without the matches saved here. Work from the merged copy instead, so
    nothing goes missing in the portal, and write it as soon as the file can be written."""
    global REGISTRY
    copy = (res.get("pending") or {}).get(SU.REGISTRY)
    if not copy:
        return False
    try:
        live = json.loads(Path(copy).read_text(encoding="utf-8"))
    except (OSError, ValueError) as e:
        print(f"[!] The merged registry {copy} couldn't be read: {e}")
        return False
    reg = dict(live)
    entries = dict(RS.read_archive(REGISTRY_JSON) or {})
    entries.update(live.get("entries") or {})
    reg["entries"] = entries
    REGISTRY = reg
    try:
        save_registry()
        SU.finish_pending(BASE_DIR, PRIVATE_DIR / "update_backups")
    except Exception as e:  # noqa: BLE001 - written with the next match, or by the next start
        print(f"[!] The merged registry couldn't be written yet ({e}); it is kept in memory and in {copy}.")
    return True


def finish_pending_restore() -> None:
    """Before the registry is read: put in place what an earlier update couldn't (portal/tools/self_update.py)."""
    try:
        res = SU.finish_pending(BASE_DIR, PRIVATE_DIR / "update_backups")
    except Exception as e:  # noqa: BLE001
        print(f"[!] Couldn't finish an earlier update's restore: {e}")
        return
    if res.get("message"):
        print(("[!] " if res.get("failed") else "[*] ") + res["message"])


def regenerate_after_update() -> None:
    """The launcher updated the folder and merged work saved here: write the generated files again."""
    if not UPDATE_REGEN_MARK.exists():
        return
    try:
        _write_outputs_now()
        print("[*] Wrote the generated files again after the update.")
    except Exception as e:  # noqa: BLE001 - written again with the next match anyway
        print(f"[!] Couldn't write the generated files after the update: {e}")
    try:
        UPDATE_REGEN_MARK.unlink()
    except OSError:
        pass


# =========================================================================== #
# Submitting work (everyone) and importing it (maintainers)
# =========================================================================== #
# Every match is saved in reports/verified_registry.json the moment it verifies, so closing the portal
# loses nothing. "Submit your work" gets the matches that are not on GitHub yet to the project: a maintainer's
# press commits and pushes them; anyone else's packs them into one file to post in the Discord or a GitHub
# issue. A maintainer imports that file, which compiles every function again before it is added under the
# name of whoever matched it.

SUBMISSION_FORMAT = "scarface-decomp-submission"
SUBMISSION_FIELDS = ("bin", "va", "size", "symbol", "flags", "verified_by", "tool_used", "verified_at", "code",
                     "ported_from", "revised_by", "note", "what", "what_by", "what_how")
IMPORT_MAX = 20000
_PUBLISHED: Dict[str, object] = {"head": None, "keys": frozenset(), "what": {}, "code": {}, "names": {}}
IMPORT_STATUS: Dict[str, object] = {"running": False}


def _git_head(base: Path = BASE_DIR, *, published: bool = False) -> Optional[str]:
    """The checked-out commit, read from .git without running git (cheap enough for every page refresh)."""
    g = base / ".git"
    try:
        head = (g / "HEAD").read_text(encoding="utf-8").strip()
        if not head.startswith("ref: "):
            return head or None
        refs = [head[5:]]
        if published and refs[0] == "refs/heads/main":
            # A failed push moves local main but leaves origin/main where it was.
            refs.insert(0, "refs/remotes/origin/main")
        for ref in refs:
            if (g / ref).exists():
                return (g / ref).read_text(encoding="utf-8").strip() or None
            if (g / "packed-refs").exists():
                for line in (g / "packed-refs").read_text(encoding="utf-8").splitlines():
                    if line.endswith(" " + ref):
                        return line.split(" ", 1)[0]
    except OSError:
        pass
    return None


def published_keys(base: Path = BASE_DIR) -> frozenset:
    """Use the last known published snapshot on main, or the checkout's base elsewhere."""
    head = _git_head(base)
    if head is None:
        return frozenset()
    remote = _git_head(base, published=True)
    snapshot = (head, remote)
    if _PUBLISHED["head"] != snapshot:
        # A fetch alone must not make upstream edits look like local revisions.
        if remote and remote != head and SU._git(base, "merge-base", "--is-ancestor", remote, head)[0] == 0:
            head = remote
        keys: frozenset = frozenset()
        what: Dict[str, str] = {}
        code: Dict[str, str] = {}
        names: Dict[str, dict] = {}
        try:
            p = subprocess.run(["git", "show", head + ":reports/verified_registry.json"], cwd=base,
                               capture_output=True, timeout=60)
            if p.returncode == 0:
                entries = json.loads(p.stdout.decode("utf-8")).get("entries", {})
                keys = frozenset(entries)
                what = {k: e.get("what", "") for k, e in entries.items() if isinstance(e, dict)}
                code = {k: _text_mark(e.get("code")) for k, e in entries.items() if isinstance(e, dict)}
        except (OSError, ValueError, subprocess.TimeoutExpired):
            pass
        try:
            p = subprocess.run(["git", "show", head + ":reports/names.json"], cwd=base, capture_output=True, timeout=60)
            got = json.loads(p.stdout.decode("utf-8")).get("names", {}) if p.returncode == 0 else {}
            names = got if isinstance(got, dict) else {}
        except (OSError, ValueError, subprocess.TimeoutExpired):
            pass
        _PUBLISHED.update(head=snapshot, keys=keys, what=what, code=code, names=names)
    return _PUBLISHED["keys"]  # type: ignore[return-value]


def pending_descriptions() -> Dict[str, dict]:
    """Descriptions written here for functions already on GitHub, not on GitHub yet."""
    pub = published_keys()
    old = _PUBLISHED.get("what") or {}
    with STATE_LOCK:
        return {k: {"what": e.get("what", ""), "what_by": e.get("what_by", ""), "how": DESC.how_of(e)}
                for k, e in REGISTRY.get("entries", {}).items()
                if k in pub and (e.get("what") or "") != (old.get(k) or "")}


def _text_mark(code) -> str:
    return hashlib.sha1(str(code or "").strip().encode("utf-8")).hexdigest()[:16]


def pending_revisions() -> List[str]:
    """Functions already on GitHub whose text was improved here (names, types, comments) since."""
    pub = published_keys()
    old = _PUBLISHED.get("code") or {}
    with STATE_LOCK:
        return [k for k, e in REGISTRY.get("entries", {}).items()
                if k in pub and e.get("revised_by") and not e.get("excerpt") and old.get(k) != _text_mark(e.get("code"))]


def pending_names() -> Dict[str, dict]:
    """Names given on this computer that are not on GitHub yet."""
    try:
        added = read_json(NAMES_ADDED_JSON, []) if NAMES_ADDED_JSON.exists() else []
    except (OSError, ValueError):
        added = []
    published_keys()
    old = _PUBLISHED.get("names") or {}
    names = community_names()
    return {k: names[k] for k in added if isinstance(names.get(k), dict) and old.get(k) != names[k]}


def pending_count() -> int:
    return len(pending_keys()) + len(pending_descriptions()) + len(pending_revisions()) + len(pending_names())


def pending_keys() -> List[str]:
    """Matches saved on this computer that are not on GitHub yet. The archived builds' matches (read from
    reports/archive/ beside the live registry) are on GitHub already and can't be added to: never pending."""
    pub = published_keys()
    with STATE_LOCK:
        return [k for k, e in REGISTRY.get("entries", {}).items()
                if k not in pub and RS.is_active(str((e or {}).get("bin") or k.split(":")[0]), REGISTRY_JSON)]


def make_submission(user: str) -> dict:
    with STATE_LOCK:
        entries = {k: {f: e[f] for f in SUBMISSION_FIELDS if f in e}
                   for k in pending_keys() for e in [REGISTRY["entries"][k]]
                   if (e.get("code") or "").strip() and not e.get("excerpt")}
    described = pending_descriptions()
    with STATE_LOCK:
        revised = {k: {f: e[f] for f in SUBMISSION_FIELDS if f in e}
                   for k in pending_revisions() for e in [REGISTRY["entries"][k]]}
    named = pending_names()
    return {"format": SUBMISSION_FORMAT, "version": 1, "submitted_by": user, "created": stamp(),
            "compiler": compiler_version(), "count": len(entries) + len(described) + len(revised) + len(named),
            "entries": entries, "descriptions": described, "revisions": revised, "names": named}


def submission_filename(user: str) -> str:
    slug = re.sub(r"[^A-Za-z0-9]+", "-", user).strip("-")[:40] or "contributor"
    return f"scarface-submission-{slug}-{dt.datetime.now().strftime('%Y-%m-%d-%H%M')}.json"


def import_submission(bundle: dict, importer: str) -> dict:
    """Compile every function of a submission again, exactly as a match made here is checked, and add the ones
    that match under the name of whoever matched them. Progress is in IMPORT_STATUS."""
    st = IMPORT_STATUS
    entries = bundle.get("entries") if isinstance(bundle, dict) else None
    who_sent = str((bundle or {}).get("submitted_by") or "unknown")[:64] if isinstance(bundle, dict) else "unknown"
    st.clear()
    st.update(running=True, submitted_by=who_sent, total=len(entries) if isinstance(entries, dict) else 0,
              done=0, added=0, already=0, failed=[], error="")
    try:
        if not isinstance(bundle, dict) or bundle.get("format") != SUBMISSION_FORMAT or not isinstance(entries, dict):
            st["error"] = "That file is not a submission from the Scarface portal."
            return st
        st["truncated"] = any(isinstance(bundle.get(k), dict) and len(bundle[k]) > IMPORT_MAX
                              for k in ("entries", "revisions", "names", "descriptions"))
        with STATE_LOCK:
            by_key = {task_key(t): t for t in ALL_TASKS}
        added = 0
        for key, e in list(entries.items())[:IMPORT_MAX]:
            st["done"] += 1
            e = e if isinstance(e, dict) else {}
            t = by_key.get(str(key))
            code = e.get("code") if isinstance(e.get("code"), str) else ""
            who = str(e.get("verified_by") or who_sent)[:64]
            tool = str(e.get("tool_used") or "")[:120]
            name = str(e.get("symbol") or key)[:120]
            if t is None:
                st["failed"].append({"symbol": name, "reason": "not in this portal's function list (is that game file here?)"})
                continue
            if archived(t):
                st["failed"].append({"symbol": t["symbol"], "reason": "its version is archived: the project works on "
                                                                      "the PC game only for now"})
                continue
            if t["status"] == "VERIFIED":
                st["already"] += 1
                continue
            if not code.strip() or len(code) > 200_000:
                st["failed"].append({"symbol": t["symbol"], "reason": "no code"})
                continue
            # the file's own '// verify: ... --match ... --flags ...' line picks the function and flags, as on
            # the Verify button (a destructor's file holds the base class's too)
            tv, bad = submission_task(t, {"cpp_code": code})
            if bad:
                st["failed"].append({"symbol": t["symbol"], "reason": bad[:200]})
                continue
            res = run_verify(tv, code)
            why = _recording_error(tv, res)
            if why:
                st["failed"].append({"symbol": t["symbol"], "reason": why.splitlines()[0][:200]})
                continue
            with STATE_LOCK:
                if t["status"] == "VERIFIED":
                    st["already"] += 1
                    continue
                record_verified(tv, code, who, tool, res, write=False, what=clean_what(e.get("what")))
                if tv is not t:
                    t["match_substr"] = tv.get("match_substr", "")
                REGISTRY["entries"][task_key(t)].update(imported_by=importer, imported_at=stamp())
                if REGISTRY["entries"][task_key(t)].get("what") and e.get("what_by"):
                    REGISTRY["entries"][task_key(t)]["what_by"] = str(e["what_by"])[:64]
                if REGISTRY["entries"][task_key(t)].get("what") and e.get("what_how"):
                    REGISTRY["entries"][task_key(t)]["what_how"] = DESC.normal_how(e["what_how"])
                t.update(status="VERIFIED", claimed_by="", claim_expires_at=0)
                save_overlay(t)
                added += 1
                st["added"] = added
            if not res.get("reloc_unverified"):
                queue_port(t, code, who, tool)
        # descriptions of functions that are rebuilt already: text only, nothing to compile
        # "how": where the sentence came from (descriptions.HOWS); one that is too long or only restates the
        # code is turned down with the reason, not cut short
        described, refused = 0, []
        notes = bundle.get("descriptions") if isinstance(bundle.get("descriptions"), dict) else {}
        with STATE_LOCK:
            for key, d in list(notes.items())[:IMPORT_MAX]:
                e = REGISTRY["entries"].get(str(key))
                what = one_line((d or {}).get("what")) if isinstance(d, dict) else ""
                if not e or not what or what == e.get("what"):
                    continue
                why = DESC.problem(what)
                if why:
                    refused.append({"key": str(key), "reason": why})
                    continue
                e.update(what=what, what_by=str(d.get("what_by") or who_sent)[:64], what_at=stamp(),
                         what_how=DESC.normal_how(d.get("how") or d.get("what_how")))
                described += 1
            st["described"] = described
            st["refused"] = refused
        # functions matched already, sent again with better names: compiled again, kept on the same terms as here
        revised = 0
        sent = bundle.get("revisions") if isinstance(bundle.get("revisions"), dict) else {}
        for key, e in list(sent.items())[:IMPORT_MAX]:
            t = by_key.get(str(key))
            code = e.get("code") if isinstance(e, dict) and isinstance(e.get("code"), str) else ""
            if t is None or t["status"] != "VERIFIED" or not code.strip() or len(code) > 200_000:
                continue
            tv, bad = submission_task(t, {"cpp_code": code})
            res = run_verify(tv, code) if not bad else {}
            with STATE_LOCK:
                why = bad or revise_verified(tv, code, str(e.get("revised_by") or who_sent)[:64], res, write=False)
                if why:
                    st["failed"].append({"kind": "revision", "symbol": t["symbol"], "reason": why.splitlines()[0][:200]})
                else:
                    if tv is not t:
                        t["match_substr"] = tv.get("match_substr", "")
                    revised += 1
                    st["revised"] = revised
                    if revised % 250 == 0:          # a crash part way loses at most a few minutes of compiles
                        save_registry()
        st["revised"] = revised
        named = 0
        new_names = bundle.get("names") if isinstance(bundle.get("names"), dict) else {}
        with STATE_LOCK:
            for key, info in list(new_names.items())[:IMPORT_MAX]:
                t = by_key.get(str(key))
                if t is None or not isinstance(info, dict):
                    continue
                by = str(info.get("by") or who_sent)[:64]
                had = community_names().get(str(key))
                if isinstance(had, dict) and had.get("by") != by:
                    continue                                     # someone else's name stays; that is settled by people
                if not add_name(t, info.get("name"), info.get("why"), by, mine=False):
                    named += 1
            st["named"] = named
        with STATE_LOCK:
            if added or described or revised:
                save_registry()
                append_audit({"time": stamp(), "user": importer, "action": "VERIFIED",
                              "symbol": f"{added} function(s) submitted by {who_sent}", "va": "",
                              "bytes": "checked again on import"})
                print(f"[+] Imported {added} function(s) submitted by {who_sent} -> {len(REGISTRY['entries'])} total")
    except Exception as ex:  # noqa: BLE001 - report it on the page instead of losing the thread
        st["error"] = f"{type(ex).__name__}: {ex}"
    finally:
        st["running"] = False
    return st


# =========================================================================== #
# Submissions waiting on GitHub (portal/scripts/import_issues.py, from the dashboard)
# =========================================================================== #
# Contributors attach their submission file to a GitHub issue titled "Submission: ...". A maintainer's dashboard
# shows how many are waiting and imports them all with one button: the same import as Import a submission (every
# function compiled again, only exact matches kept), then, with a GitHub sign-in on this computer (gh auth login,
# or GITHUB_TOKEN), a comment on each issue saying what was added, and the issue closed. Without one the page shows
# the comment to paste. Reading the issues needs no sign-in. GitHub not answering only hides the count.

GH_CHECK_SECONDS = max(60, int(float(os.environ.get("SCARFACE_ISSUE_CHECK_MINUTES", "10")) * 60))
GH_WATCH_LOCK = threading.Lock()
GH_WATCH: Dict[str, object] = {"available": False, "waiting": 0, "issues": [], "checked": 0.0, "checking": False,
                               "can_comment": False}
_GH_WATCHER: List[threading.Thread] = []
GH_IMPORT: Dict[str, object] = {"running": False}


def ready_folder(user: str) -> Optional[Path]:
    folder = os.environ.get("SCARFACE_READY_FOLDER")
    if HOST == "127.0.0.1" and folder and user in MAINTAINERS:
        return Path(folder)
    return None


def read_ready(folder: Path, tid: str) -> Tuple[dict, str]:
    """Only exact task filenames directly inside the operator's trusted proposal directory."""
    if not re.fullmatch(r"pc_[0-9A-F]{8}", tid):
        raise ValueError("Invalid PC task ID.")
    path = folder / (tid + ".cpp")
    meta = path.lstat()
    if (not stat.S_ISREG(meta.st_mode) or getattr(meta, "st_file_attributes", 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT
            or path.resolve().parent != folder.resolve() or meta.st_size > 200_000):
        raise ValueError("Expected a regular local file up to 200,000 bytes.")
    data = path.read_bytes()
    fields, code = SM.read_proposal(data.decode("utf-8-sig"))
    if SM.task_id(fields) != tid:
        raise ValueError("The bin and va headers must match the filename.")
    return SM.proposal_payload(fields, code), hashlib.sha256(data).hexdigest()


def ready_summary(user: str) -> Optional[dict]:
    folder = ready_folder(user)
    if folder is None:
        return None
    out = {"items": [], "skipped": 0, "blocked": []}
    try:
        ids = sorted(p.stem for p in folder.iterdir() if re.fullmatch(r"pc_[0-9A-F]{8}\.cpp", p.name))
    except OSError:
        return dict(out, error="Cannot read the configured proposal folder.")
    for tid in ids:
        with STATE_LOCK:
            t = TASK_BY_ID.get(tid)
            if t and t["status"] == "VERIFIED":
                out["skipped"] += 1
                continue
        try:
            if not t:
                raise ValueError("Missing from this PC queue. Check for updates.")
            _, digest = read_ready(folder, tid)
            out["items"].append({"id": tid, "size": t["size"], "digest": digest})
        except (OSError, ValueError) as e:
            message = str(e) if isinstance(e, ValueError) else "Cannot read this file."
            out["blocked"].append({"id": tid, "error": message})
    return out


def github_issues_off() -> bool:
    return os.environ.get("SCARFACE_GITHUB_ISSUES", "").strip().lower() in ("0", "off", "no")


def github_repo() -> str:
    """owner/name of this checkout's GitHub repository (the one Submit your work points people to)."""
    m = re.match(r"^https://github\.com/([\w.-]+/[\w.-]+)$", REPO_URL)
    return m.group(1) if m else II.REPO


def github_submissions() -> dict:
    with GH_WATCH_LOCK:
        return {k: (list(v) if isinstance(v, list) else v) for k, v in GH_WATCH.items()}


def check_github_submissions() -> dict:
    """Ask GitHub which submission issues are waiting. Anything going wrong hides the count (available False)."""
    with GH_WATCH_LOCK:
        if GH_WATCH.get("checking"):
            return dict(GH_WATCH)
        GH_WATCH["checking"] = True
    try:
        issues = II.waiting(github_repo())
        found = {"available": True, "waiting": len(issues), "issues": issues}
    except Exception as e:  # noqa: BLE001 - offline, rate-limited, GitHub down: say nothing on the page
        print(f"[!] Couldn't read the submission issues on GitHub: {type(e).__name__}: {e}")
        found = {"available": False, "waiting": 0, "issues": []}
    try:
        can = bool(II.github_token())
    except Exception:  # noqa: BLE001
        can = False
    with GH_WATCH_LOCK:
        GH_WATCH.update(found, checked=time.time(), checking=False, can_comment=can)
    return github_submissions()


def _github_watcher() -> None:
    while True:
        if not GH_IMPORT.get("running"):
            check_github_submissions()
        time.sleep(GH_CHECK_SECONDS)


def watch_github_submissions() -> None:
    """Start checking (now, then every GH_CHECK_SECONDS). Started by the first maintainer's page that asks, so a
    portal nobody imports with never asks GitHub."""
    if github_issues_off():
        return
    with GH_WATCH_LOCK:
        if _GH_WATCHER:
            return
        th = threading.Thread(target=_github_watcher, name="issue-check", daemon=True)
        _GH_WATCHER.append(th)
    th.start()


def github_import_status() -> dict:
    st = {k: (list(v) if isinstance(v, list) else v) for k, v in GH_IMPORT.items()}
    if st.get("running") and IMPORT_STATUS.get("running"):
        st["file"] = {k: IMPORT_STATUS.get(k, 0) for k in ("done", "total", "added", "already")}
    return st


def _github_import_fresh(user: str) -> dict:
    return {"running": True, "by": user, "phase": "Reading the issues on GitHub", "issues_total": 0, "issues_done": 0,
            "issue": 0, "added": 0, "results": [], "error": "", "can_comment": False, "started": time.time()}


def start_github_import(user: str, report: bool = False) -> dict:
    """Start importing every waiting submission issue, as `user` (a maintainer, already checked)."""
    with UPDATE_LOCK:                   # apply_update checks GH_IMPORT under the same lock: never both at once
        if UPDATE["running"]:
            return {"ok": False, "error": "The portal is updating from GitHub. Import when the update has finished."}
        if GH_IMPORT.get("running") or IMPORT_STATUS.get("running"):
            return {"ok": False, "error": "A submission is already being imported."}
        GH_IMPORT.clear()
        GH_IMPORT.update(_github_import_fresh(user))
    threading.Thread(target=github_import, args=(user, report), name="issue-import", daemon=True).start()
    return {"ok": True, "started": True}


def _needs_compiler(bundle: dict) -> bool:
    return any(isinstance(bundle.get(k), dict) and bundle.get(k) for k in ("entries", "revisions"))


def github_import(user: str, report: bool = False) -> dict:
    """Import the files attached to every open submission issue (import_issues.py's reading of GitHub, this
    portal's import_submission), then comment on each issue and close it, or keep the comment for the page.
    A file already reported on (its fingerprint is in a comment) is skipped. Progress is in GH_IMPORT."""
    st = GH_IMPORT
    if "results" not in st:             # called directly (not through start_github_import)
        st.update(_github_import_fresh(user))
    repo = github_repo()
    try:
        token = II.github_token() if report else ""
        st["can_comment"] = bool(token)
        issues = [i for i in II.submission_issues(repo) if II.attachments(i.get("body") or "")]
        st["issues_total"] = len(issues)
        for i, issue in enumerate(issues):
            n = int(issue["number"])
            res: Dict[str, object] = {"number": n, "title": str(issue.get("title") or "")[:200],
                                      "user": str((issue.get("user") or {}).get("login") or "?")[:64],
                                      "url": str(issue.get("html_url") or f"https://github.com/{repo}/issues/{n}"),
                                      "files": [], "closed": False, "close_error": ""}
            st["results"].append(res)
            st.update(issue=n, issues_done=i, phase=f"Downloading the files of #{n}")
            finished = True             # every file of the issue is imported and reported on
            imported = False
            for row in II.files_in(repo, issue):
                f: Dict[str, object] = {"name": row["name"], "status": row["status"], "why": str(row["why"])[:300]}
                res["files"].append(f)
                if row["status"] == "done":
                    continue
                if row["status"] != "new":
                    finished = False
                    continue
                bundle = row["bundle"]
                if _needs_compiler(bundle) and not MV.find_msvc71_bin():
                    f.update(status="error", why=NO_COMPILER_HELP.split("\n")[0])
                    finished = False
                    continue
                info = II.summary(bundle, REGISTRY.get("entries", {}))
                st["phase"] = f"Compiling {info['matches']:,} functions from {info['submitted_by']} (#{n})"
                out = dict(import_submission(bundle, user))
                if out.get("error"):
                    f.update(status="error", why=str(out["error"])[:300])
                    finished = False
                    continue
                imported = True
                f.update(status="imported", submitted_by=info["submitted_by"], matches=info["matches"],
                         added=int(out.get("added") or 0), already=int(out.get("already") or 0),
                         failed=len(out.get("failed") or []), described=int(out.get("described") or 0),
                         named=int(out.get("named") or 0), revised=int(out.get("revised") or 0))
                st["added"] = int(st.get("added") or 0) + int(f["added"])
                if not II.complete(out, info):
                    # Keep successes, but never stamp a partial file as done or close its issue.
                    finished = False
                    problems = (out.get("failed") or []) + (out.get("refused") or [])
                    f.update(finished=False, error="Incomplete. Review and retry this file.",
                             failures=[{"symbol": x.get("symbol") or x.get("key"), "reason": x.get("reason")}
                                       for x in problems[:100]])
                    continue
                body = II.comment_body(out, info, row["sha"])
                if token:
                    try:
                        II.post_comment(repo, n, body, token)
                        f["commented"] = True
                        continue
                    except (OSError, ValueError) as e:
                        f["comment_error"] = f"GitHub didn't take the comment: {e}"
                f["comment"] = body     # for the maintainer to paste
                finished = False
            if token and finished and imported:
                try:
                    II.close_issue(repo, n, token)
                    res["closed"] = True
                except (OSError, ValueError) as e:
                    res["close_error"] = f"GitHub didn't close it: {e}"
        st.update(issues_done=len(issues), issue=0)
    except Exception as e:  # noqa: BLE001 - say it on the page instead of losing the thread
        st["error"] = f"{type(e).__name__}: {e}"
    finally:
        st.update(running=False, phase="", finished=time.time())
        if not github_issues_off():
            try:
                check_github_submissions()
            except Exception:  # noqa: BLE001
                pass
    return st


# =========================================================================== #
# Scripts tab
# =========================================================================== #

SCRIPT_EXTS = (".cso", ".dso", ".dtr", ".cs")
# Folders under binaries/scripts_and_data/ and what they hold. Retail scripts are the same files on
# the Xbox and PS2 discs (docs/SCRIPTS.md), so either folder name means "retail".
SCRIPT_VERSIONS = {
    "xbox": "Retail game (Xbox; the PS2 disc has the same files)",
    "ps2": "Retail game (PS2 disc; the Xbox disc has the same files)",
    "pc": "PC game (installed copy)",
    "prototype": "Xbox prototype, April 2006",
    "uploads": "Files you loaded",
}
RETAIL_SCRIPT_DIRS = ("xbox", "ps2")
_SCRIPT_INDEX: Dict[str, object] = {"key": None, "items": [], "versions": []}


def _script_version(rel: Path) -> str:
    return rel.parts[0] if len(rel.parts) > 1 else "uploads"


def script_index() -> Tuple[List[dict], List[dict]]:
    """Every script file under binaries/scripts_and_data/, without reading their contents in detail.

    Files in a non-retail folder (the prototype) are compared with the retail copy at the same path:
    'same', 'changed', or 'only here' (scripts that never shipped)."""
    if not SCRIPTS_DIR.exists():
        return [], []
    paths = [p for p in SCRIPTS_DIR.rglob("*") if p.is_file() and p.suffix.lower() in SCRIPT_EXTS]
    key = tuple(sorted((str(p), p.stat().st_mtime_ns, p.stat().st_size) for p in paths))
    if _SCRIPT_INDEX["key"] == key:
        return _SCRIPT_INDEX["items"], _SCRIPT_INDEX["versions"]
    retail: Dict[str, str] = {}
    rows = []
    for p in paths:
        rel = p.relative_to(SCRIPTS_DIR)
        version = _script_version(rel)
        inner = "/".join(rel.parts[1:] if version != "uploads" or len(rel.parts) > 1 else rel.parts).lower()
        digest = hashlib.sha1(p.read_bytes()).hexdigest()
        if version in RETAIL_SCRIPT_DIRS:
            retail.setdefault(inner, digest)
        rows.append((p, rel, version, inner, digest))
    items = []
    counts: Counter = Counter()
    for p, rel, version, inner, digest in rows:
        compare = ""
        if retail and version not in RETAIL_SCRIPT_DIRS and version != "uploads":
            compare = "only here" if inner not in retail else ("same" if retail[inner] == digest else "changed")
        counts[version] += 1
        items.append({"path": rel.as_posix(), "name": p.name, "version": version, "ext": p.suffix[1:].upper(),
                      "size": p.stat().st_size, "compare": compare})
    order = list(SCRIPT_VERSIONS)
    items.sort(key=lambda x: (order.index(x["version"]) if x["version"] in order else 9, x["path"].lower()))
    versions = [{"id": v, "label": SCRIPT_VERSIONS.get(v, v), "count": counts[v]}
                for v in sorted(counts, key=lambda v: order.index(v) if v in order else 9)]
    _SCRIPT_INDEX.update(key=key, items=items, versions=versions)
    return items, versions


_SCRIPT_NAMES: Dict[str, Tuple[tuple, dict]] = {}


def script_names(version: str) -> dict:
    """Readable names for the hashed identifiers in one version folder's scripts, recovered from the
    user's own game files (torque_script.names_for); worked out once per folder."""
    import torque_script as TS
    if _SCRIPT_INDEX["key"] is None:
        script_index()
    key = _SCRIPT_INDEX["key"]                       # changes when script_index() sees the files change
    cached = _SCRIPT_NAMES.get(version)
    if cached and cached[0] == key:
        return cached[1]
    folder = SCRIPTS_DIR / version if version != "uploads" else SCRIPTS_DIR
    files = [p for p in folder.rglob("*") if p.is_file() and p.suffix.lower() in (".cso", ".dso", ".cs")] \
        if folder.is_dir() else []
    names = TS.names_for(files, BASE_DIR / "binaries")
    _SCRIPT_NAMES[version] = (key, names)
    return names


def script_text(rel: str) -> dict:
    """Just the readable TorqueScript of one file, for downloads (the 1:1 check result is already known)."""
    p = (SCRIPTS_DIR / rel).resolve()
    if not rel or SCRIPTS_DIR.resolve() not in p.parents or not p.is_file():
        return {"ok": False}
    ext = p.suffix.lower()
    if ext in (".cso", ".dso"):
        import torque_script as TS
        try:
            return {"ok": True, "format": "TorqueScript", "decompiled_code": TS.decompile(p.read_bytes(), script_names(_script_version(Path(rel))))}
        except Exception as e:  # noqa: BLE001 - one odd file shouldn't stop the download
            return {"ok": True, "format": "could not be read", "decompiled_code": f"// {p.name}: {e}"}
    return script_detail(rel)


def script_detail(rel: str) -> dict:
    """One script file: readable TorqueScript checked byte for byte, and its instruction listing."""
    from cso_dso_dtr_decompiler import verify_and_decompile_cso_dso, verify_and_decompile_dtr
    p = (SCRIPTS_DIR / rel).resolve()
    if not rel or SCRIPTS_DIR.resolve() not in p.parents or not p.is_file() or p.suffix.lower() not in SCRIPT_EXTS:
        return {"ok": False, "error": "No such script file."}
    raw = p.read_bytes()
    ext = p.suffix.lower()
    if ext == ".cs":
        text = raw.decode("latin-1")
        return {"ok": True, "path": rel, "format": "TorqueScript source (plain text, left in the game files)",
                "size": len(raw), "opcode_count": 0, "decompiled_code": text,
                "disasm": "(plain source: nothing to disassemble)"}
    try:
        if ext == ".dtr":
            res = verify_and_decompile_dtr(raw, p.name, BASE_DIR / "binaries")
        else:
            res = verify_and_decompile_cso_dso(raw, p.name, script_names(_script_version(Path(rel))))
    except Exception as e:  # noqa: BLE001 - one odd file shouldn't break the tab
        res = {"ok": False, "error": str(e)}
    if not res.get("ok"):
        return {"ok": True, "path": rel, "format": "could not be read", "size": len(raw), "opcode_count": 0,
                "decompiled_code": f"// {p.name}: {res.get('error')}", "disasm": ""}
    return {"ok": True, "path": rel, "format": res["format"], "size": res["size"],
            "opcode_count": res["opcode_count"], "disasm": res["disasm"], "decompiled_code": res["decompiled_code"]}


# ---------------------------------------------------------------------------
# Every script checked once: decompiled, compiled again, compared. Results are kept per file (size and
# modification time) in binaries/scripts_and_data/.decompile_check.json (never committed), so a file is
# only checked again when it changes.
SCRIPT_CHECK_FILE = SCRIPTS_DIR / ".decompile_check.json"
_SCRIPT_CHECK: Dict[str, object] = {"running": False, "results": {}}


def _check_key(p: Path) -> list:
    st = p.stat()
    return [st.st_size, st.st_mtime_ns]


def check_scripts(verbose: bool = True) -> dict:
    """Decompile and recompile every .cso/.dso under binaries/scripts_and_data/; {path: exact}."""
    import torque_script as TS
    cache = read_json(SCRIPT_CHECK_FILE, {}) if SCRIPT_CHECK_FILE.exists() else {}
    results: Dict[str, bool] = {}
    _SCRIPT_CHECK["running"] = True
    try:
        items, versions = script_index()
        for v in versions:
            files = [i for i in items if i["version"] == v["id"] and i["ext"] in ("CSO", "DSO")]
            todo = [i for i in files if (cache.get(i["path"]) or [None])[:2] != _check_key(SCRIPTS_DIR / i["path"])]
            names = script_names(v["id"]) if todo else {}
            for i in files:
                p = SCRIPTS_DIR / i["path"]
                hit = cache.get(i["path"])
                if hit and hit[:2] == _check_key(p):
                    results[i["path"]] = bool(hit[2])
                    continue
                try:
                    ok = TS.check(p.read_bytes(), names)[1]
                except Exception:  # noqa: BLE001 - one odd file is a "no", not a crash
                    ok = False
                results[i["path"]] = ok
                cache[i["path"]] = _check_key(p) + [ok]
                _SCRIPT_CHECK["results"] = dict(results)
            if verbose and files:
                n = sum(1 for i in files if results.get(i["path"]))
                print(f"[*] Game scripts, {v['label']}: {n:,} of {len(files):,} decompile to TorqueScript "
                      "that compiles back byte for byte")
        if SCRIPTS_DIR.is_dir():
            write_json(SCRIPT_CHECK_FILE, {k: v for k, v in cache.items() if k in results})
    finally:
        _SCRIPT_CHECK["results"] = results
        _SCRIPT_CHECK["running"] = False
    return results


# ---------------------------------------------------------------------------
# Searching inside the scripts (tools/script_search.py): "which scripts call SpawnVehicle, and how?" The
# readable text of every script is worked out once, in the background, and kept beside the scripts in
# binaries/scripts_and_data/.search_text.json (never committed), so only a changed file is read again.
_SCRIPT_TEXT: Dict[str, object] = {"key": None, "texts": {}, "first_line": {}, "running": False, "done": 0, "total": 0}
_SCRIPT_TEXT_LOCK = threading.Lock()
UNREAD_SCRIPT = "\x00"                                  # kept for a file that could not be read: never found
_SCRIPT_COMMANDS: List[object] = [None, None]          # the reports' modification times, the commands


def build_script_texts() -> Dict[str, str]:
    """The readable text of every script, for searching. Safe to call from any thread; one build at a time."""
    import script_search as SS
    with _SCRIPT_TEXT_LOCK:
        items, _ = script_index()
        key = _SCRIPT_INDEX["key"]
        if _SCRIPT_TEXT["key"] == key:
            return _SCRIPT_TEXT["texts"]
        _SCRIPT_TEXT.update(running=True, done=0, total=len(items))
        try:
            files = [{"path": i["path"], "version": i["version"], "key": _check_key(SCRIPTS_DIR / i["path"])}
                     for i in items]
            marks = {v: SS.names_mark(script_names(v)) for v in sorted({i["version"] for i in items})}

            def text_of(rel: str) -> str:
                res = script_text(rel)
                if not res.get("ok") or res.get("format") == "could not be read":
                    return UNREAD_SCRIPT                      # nothing of the game's to search in it
                return res.get("decompiled_code", "")

            def progress(n: int, total: int) -> None:
                _SCRIPT_TEXT["done"] = n

            texts = SS.build_texts(files, text_of, marks, SCRIPTS_DIR / SS.CACHE_NAME, progress)
            # The tab shows a compiled script under a note of its own (torque_script.header), which is not the
            # game's text and is not searched: count its lines, so a hit's line number is the one on screen.
            import torque_script as TS
            first = {i["path"]: TS.HEADER_LINES for i in items
                     if i["ext"] in ("CSO", "DSO") and not texts.get(i["path"], "").startswith(UNREAD_SCRIPT)}
            _SCRIPT_TEXT.update(key=key, texts=texts, first_line=first)
            return texts
        finally:
            _SCRIPT_TEXT["running"] = False


def script_commands() -> list:
    """The script commands the project knows, re-read when its reports change."""
    import script_search as SS
    stamp = tuple((REPORTS_DIR / n).stat().st_mtime_ns if (REPORTS_DIR / n).exists() else 0
                  for n in ("script_bindings.json", "script_typed_bindings.json", "names.json", "verified_registry.json"))
    if _SCRIPT_COMMANDS[0] != stamp:
        _SCRIPT_COMMANDS[:] = [stamp, SS.load_commands(REPORTS_DIR, REGISTRY.get("entries") or {})]
    return _SCRIPT_COMMANDS[1]


def script_search(q: str, version: str = "ALL") -> dict:
    """Files whose readable text holds q, with the lines; and, when q is a script command, what it is.
    While the scripts are still being read for the first search: {"ready": False, "done", "total"}."""
    import script_search as SS
    q = (q or "").strip()
    if len(q) < SS.SHORTEST:
        return {"ok": False, "error": f"Type at least {SS.SHORTEST} characters."}
    if len(q) > 200:
        return {"ok": False, "error": "That is too long to search for."}
    items, _ = script_index()
    commands = [dict(c, text=SS.describe(c)) for c in SS.command_help(q, script_commands())]
    if _SCRIPT_TEXT["key"] != _SCRIPT_INDEX["key"]:
        if not _SCRIPT_TEXT["running"]:
            _SCRIPT_TEXT.update(running=True, done=0, total=len(items))
            threading.Thread(target=build_script_texts, name="script-text", daemon=True).start()
        return {"ok": True, "ready": False, "q": q, "done": _SCRIPT_TEXT["done"],
                "total": _SCRIPT_TEXT["total"] or len(items), "commands": commands}
    paths = [i["path"] for i in items if version in ("", "ALL") or i["version"] == version]
    res = SS.find(_SCRIPT_TEXT["texts"], q, paths, _SCRIPT_TEXT["first_line"])
    return dict(res, ok=True, ready=True, q=q, commands=commands)


def script_check_summary() -> dict:
    """{"running": bool, "versions": [{id, label, compiled, checked, exact}]} for the dashboard."""
    items, versions = script_index()
    res = _SCRIPT_CHECK["results"]
    out = []
    for v in versions:
        files = [i["path"] for i in items if i["version"] == v["id"] and i["ext"] in ("CSO", "DSO")]
        if files:
            out.append({"id": v["id"], "label": v["label"], "compiled": len(files),
                        "checked": sum(1 for f in files if f in res), "exact": sum(1 for f in files if res.get(f))})
    return {"running": bool(_SCRIPT_CHECK["running"]), "versions": out}


def script_list_payload(selected: str = "") -> dict:
    items, versions = script_index()
    res = _SCRIPT_CHECK["results"]
    items = [dict(i, exact=res.get(i["path"])) for i in items]
    out = {"ok": True, "files": items, "versions": versions, "check": script_check_summary()}
    if selected:
        out["selected"] = selected
    return out


def list_sources(full: bool = False, names_only: bool = False) -> Dict[str, str]:
    """reconstructed_src's files. names_only: {name: ""} for /api/state, which the page asks for after every match:
    the files' text came to 23 MB and seconds of reading each time, and the page loads a file's text by itself
    (/api/source) when it is opened."""
    out = {}
    for p in sorted(list(RECON_DIR.rglob("*.cpp")) + list(RECON_DIR.rglob("*.h")) + list(RECON_DIR.rglob("*.hpp"))):
        rel = str(p.relative_to(RECON_DIR)).replace("\\", "/")
        if names_only:
            out[rel] = ""
            continue
        text = p.read_text(encoding="utf-8", errors="ignore")
        if not full:
            lines = text.splitlines()
            if len(lines) > 220:
                text = "\n".join(lines[:220]) + f"\n\n// ... ({len(lines) - 220} more lines; open the file for the rest) ..."
        out[rel] = text
    return out


# =========================================================================== #
# HTTP
# =========================================================================== #

# --------------------------------------------------------------------------- decomp.me through the browser
# decomp.me turns away programs that aren't a browser, and its pages cut the link to windows opened from other
# sites (Cross-Origin-Opener-Policy), so the person's own decomp.me tab does the calls: a bookmark clicked
# there asks this portal for jobs (/api/dme-bridge/next), makes scratches and compiles on decomp.me, and sends
# the results back (/api/dme-bridge/result). Only decomp.me's own pages may do that (CORS, by Origin).
DME_BRIDGE_ORIGIN = os.environ.get("SCARFACE_DECOMPME_ORIGIN", "https://decomp.me").rstrip("/")
BRIDGE_PATHS = ("/api/dme-bridge/next", "/api/dme-bridge/result")
# The page's Content-Security-Policy (see tools/web_security.py): it may call the portal and decomp.me only.
PAGE_CSP = WS.page_policy((DME.DECOMPME_URL, PV.DECOMPME_URL, DME_BRIDGE_ORIGIN))
# The site's fonts (docs/fonts/), served here too so the portal needs no font site.
FONTS_DIR = BASE_DIR / "docs" / "fonts"
FONT_FILE = re.compile(r"^/fonts/([a-z0-9-]+\.(?:css|woff2))$")
BRIDGE_POLL_SECONDS = 25
BRIDGE_JOB_SECONDS = 180


class Bridge:
    def __init__(self):
        self.cond = threading.Condition()
        self.jobs: List[dict] = []
        self.results: Dict[int, dict] = {}
        self.taken: Dict[int, float] = {}
        self.last_seen = 0.0
        self.seq = 0

    def connected(self) -> bool:
        return time.time() - self.last_seen < BRIDGE_POLL_SECONDS + 15

    def wait_connected(self, timeout: float) -> bool:
        """Give the decomp.me tab up to `timeout` seconds to check in. After the portal restarts, or while its
        tab is in the background, the browser can take a minute to let the tab ask again."""
        end = time.time() + timeout
        while not self.connected():
            if time.time() >= end:
                return False
            time.sleep(0.5)
        return True

    def run(self, job: dict, timeout: Optional[float] = None) -> dict:
        """Hand a job to the decomp.me tab and wait for its answer."""
        timeout = BRIDGE_JOB_SECONDS if timeout is None else timeout
        with self.cond:
            self.seq += 1
            jid = self.seq
            self.jobs.append(dict(job, id=jid))
            self.cond.notify_all()
            end = time.time() + timeout
            while jid not in self.results:
                left = end - time.time()
                if left <= 0:
                    self.jobs = [j for j in self.jobs if j["id"] != jid]
                    self.taken.pop(jid, None)
                    return {"ok": False, "error": "your decomp.me tab didn't answer in time (is it still open?)"}
                self.cond.wait(min(left, 1.0))
            self.taken.pop(jid, None)
            return self.results.pop(jid)

    def next(self, wait: Optional[float] = None) -> Optional[dict]:
        """The next job for the decomp.me tab, waiting up to `wait` seconds for one."""
        wait = BRIDGE_POLL_SECONDS if wait is None else wait
        with self.cond:
            self.last_seen = time.time()
            end = time.time() + wait
            while not self.jobs:
                left = end - time.time()
                if left <= 0:
                    return None
                self.cond.wait(left)
            job = self.jobs.pop(0)
            self.taken[job["id"]] = time.time()
            self.last_seen = time.time()
            return job

    def result(self, res: dict) -> bool:
        with self.cond:
            jid = res.get("id")
            if not isinstance(jid, int) or jid not in self.taken:
                return False
            self.results[jid] = res
            self.taken.pop(jid, None)
            self.cond.notify_all()
            return True


BRIDGE = Bridge()


class Handler(BaseHTTPRequestHandler):
    server_version = "ScarfaceDecomp/2"

    def log_message(self, fmt, *args):
        pass

    def send_header(self, keyword, value):
        if keyword.lower() == "content-type":
            self._ctype = value
        super().send_header(keyword, value)

    def end_headers(self):
        """Every answer gets the security headers (tools/web_security.py): no framing, and a policy that fits
        what it is."""
        path = urllib.parse.urlparse(getattr(self, "path", "")).path
        for k, v in WS.headers(getattr(self, "_ctype", ""), PAGE_CSP, shared=path in BRIDGE_PATHS):
            super().send_header(k, v)
        self._ctype = ""
        super().end_headers()

    def _download(self, kind: str, q1) -> None:
        """/download/functions|scripts|sources?format=zip|txt&only=verified (&build=xb|pc|proto, &version=...)"""
        import downloads as DL
        fmt = "txt" if q1("format") == "txt" else "zip"
        only = q1("only") == "verified"
        day = dt.datetime.now().strftime("%Y-%m-%d")
        tag = "verified-" if only else ""
        if kind == "functions":
            build = q1("build", "all")
            builds = [b for b in DL.BUILD_ORDER if build in ("all", b) or (build == "ps2" and PO.is_ps2(b))]
            if not builds:
                return self._json({"ok": False, "error": "Unknown game file."}, 400)
            with STATE_LOCK:
                reg = {"compiler": REGISTRY.get("compiler", ""), "entries": dict(REGISTRY.get("entries", {}))}
                queue = list(ALL_TASKS)
            counts = {b: (sum(1 for e in reg["entries"].values() if e.get("bin") == b),
                          sum(1 for t in queue if t.get("bin") == b)) for b in builds}
            if only and not any(c[0] for c in counts.values()):
                return self._json({"ok": False, "error": "Nothing verified yet in that game file."}, 404)
            files = DL.function_files(reg, queue, builds, only, write_outputs, RO.BIN_INFO, by_class=fmt == "zip")
            readme = DL.functions_readme(builds, only, counts)
            title = "SCARFACE: THE WORLD IS YOURS: DECOMPILED FUNCTIONS" + (" (VERIFIED ONLY)" if only else "")
            name = f"scarface-functions-{tag}{'all' if build == 'all' else RO.BIN_INFO[build][1]}-{day}"
        elif kind == "scripts":
            version = q1("version", "all")
            items, versions = script_index()
            if not items:
                return self._json({"ok": False, "error": "No game scripts here yet: they are copied out of your game files when the portal starts."}, 404)
            import dtr_format as DTR

            def dtr_exact(rel: str) -> bool:
                try:
                    return DTR.round_trip((SCRIPTS_DIR / rel).read_bytes())[0]
                except Exception:  # noqa: BLE001
                    return False
            files, stats = DL.script_files(items, script_text, dict(_SCRIPT_CHECK["results"]), only,
                                           None if version == "all" else [version], dtr_exact=dtr_exact)
            if not files:
                return self._json({"ok": False, "error": "No script files match that choice." +
                                   (" The 1:1 check is still running; try again in a minute." if _SCRIPT_CHECK["running"] else "")}, 404)
            readme = DL.scripts_readme(only, stats, [v["id"] for v in versions if version in ("all", v["id"])])
            title = "SCARFACE: THE WORLD IS YOURS: GAME SCRIPTS AS TORQUESCRIPT" + (" (1:1 ONLY)" if only else "")
            name = f"scarface-game-scripts-{tag}{version}-{day}"
        else:
            def regenerate() -> Dict[str, str]:
                with STATE_LOCK:
                    reg = {"compiler": REGISTRY.get("compiler", ""), "entries": dict(REGISTRY.get("entries", {}))}
                files = DL.function_files(reg, [], DL.BUILD_ORDER, True, write_outputs, RO.BIN_INFO)
                out = {}
                for rel, text in files.items():           # back to reconstructed_src/ layout
                    folder, rest = rel.split("/", 1)
                    out[rest if rest.startswith("Original_Binary_Order") else folder + "/" + rest.replace("by_class/", "", 1)] = text
                return out
            files = DL.source_files(RECON_DIR, only, regenerate)
            readme = ("Scarface: The World Is Yours: reconstructed_src/, the project's C++\n"
                      f"Downloaded from the local portal on {DL.stamp()}.\n\n"
                      "Original_Binary_Order_*.cpp: each game file's functions in address order (where they are in the game).\n"
                      + ("Verified functions only.\n" if only else
                         "Functions not matched yet are listed in their place as // [TODO] lines.\n")
                      + "pc/, xbox/, proto/: the verified code grouped by class. include/: shared headers.\n\n" + DL.ONE_TO_ONE + "\n")
            title = "SCARFACE: THE WORLD IS YOURS: SOURCE FILES (reconstructed_src)" + (" (VERIFIED ONLY)" if only else "")
            name = f"scarface-source-files-{tag}{day}"
        if fmt == "zip":
            data = DL.to_zip({"README.txt": readme, **files}, name)
            return self._send(200, data, "application/zip", {"Content-Disposition": f'attachment; filename="{name}.zip"'})
        text = DL.to_txt(files, title, readme.splitlines())
        return self._send(200, text.encode("utf-8"), "text/plain; charset=utf-8",
                          {"Content-Disposition": f'attachment; filename="{name}.txt"'})

    def _send(self, code: int, body: bytes, ctype: str, extra: Optional[dict] = None):
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Cache-Control", "no-store")
        if urllib.parse.urlparse(getattr(self, "path", "")).path in BRIDGE_PATHS and self._bridge_origin():
            self.send_header("Access-Control-Allow-Origin", DME_BRIDGE_ORIGIN)
            self.send_header("Vary", "Origin")
        for k, v in (extra or {}).items():
            self.send_header(k, v)
        self.send_header("Content-Length", str(len(body)))
        try:
            self.end_headers()
            self.wfile.write(body)
        except ConnectionError:
            # The page stopped waiting (Stop & Save, a closed tab, a timeout). Nothing to report.
            self.close_connection = True

    def _json(self, obj, code: int = 200):
        self._send(code, json.dumps(obj).encode(), "application/json; charset=utf-8")

    def _body(self) -> Optional[dict]:
        try:
            n = int(self.headers.get("Content-Length", "0"))
        except ValueError:
            n = -1
        if n < 0 or n > MAX_BODY:
            self._json({"ok": False, "error": "Request too large."}, 413)
            return None
        raw = self.rfile.read(n) if n else b"{}"
        try:
            body = json.loads(raw.decode("utf-8"))
            if not isinstance(body, dict):
                raise ValueError
            return body
        except Exception:
            self._json({"ok": False, "error": "Request body must be a JSON object."}, 400)
            return None

    def _allowed(self) -> bool:
        """The portal is for this computer's browser. Refuse requests that a web page on another site
        makes through the visitor's browser (cross-site POSTs), and requests whose Host header names
        some other site (DNS rebinding). Answers with 403 and returns False when refused."""
        local = HOST in ("127.0.0.1", "localhost", "::1")
        host = (self.headers.get("Host") or "").strip().lower()
        hostname = host.rsplit(":", 1)[0] if not host.startswith("[") else host.split("]")[0] + "]"
        if local and host and hostname not in ("127.0.0.1", "localhost", "[::1]"):
            self._json({"ok": False, "error": "This portal only answers on localhost."}, 403)
            return False
        path = urllib.parse.urlparse(self.path).path
        if WS.refuse_cross_site_get(self.command, path, self.headers.get("Sec-Fetch-Site", ""),
                                    self.headers.get("Sec-Fetch-Mode", ""), path in BRIDGE_PATHS and self._bridge_origin()):
            self._json({"ok": False, "error": "Requests from other websites are not accepted."}, 403)
            return False
        if self.command == "POST":
            origin = (self.headers.get("Origin") or "").strip().lower()
            site = (self.headers.get("Sec-Fetch-Site") or "").strip().lower()
            ok_origin = not origin or urllib.parse.urlparse(origin).netloc == host
            if urllib.parse.urlparse(self.path).path in BRIDGE_PATHS and origin == DME_BRIDGE_ORIGIN.lower():
                return True                       # decomp.me's own page, answering a job (see Bridge)
            if site == "cross-site" or not ok_origin:
                self._json({"ok": False, "error": "Requests from other websites are not accepted."}, 403)
                return False
        return True

    def _bridge_origin(self) -> bool:
        return (self.headers.get("Origin") or "").strip().rstrip("/").lower() == DME_BRIDGE_ORIGIN.lower()

    def do_OPTIONS(self):
        """CORS preflight, only for decomp.me asking about the bridge. Chrome also asks before a public site
        may reach this computer (Private Network Access): say yes to decomp.me only."""
        path = urllib.parse.urlparse(self.path).path
        if path not in BRIDGE_PATHS or not self._bridge_origin():
            self.send_response(403)
            self.send_header("Content-Length", "0")
            self.end_headers()
            return
        self.send_response(204)
        self.send_header("Access-Control-Allow-Origin", DME_BRIDGE_ORIGIN)
        self.send_header("Access-Control-Allow-Methods", "GET, POST")
        self.send_header("Access-Control-Allow-Headers", "Content-Type")
        self.send_header("Access-Control-Allow-Private-Network", "true")
        self.send_header("Access-Control-Max-Age", "600")
        self.send_header("Vary", "Origin")
        self.send_header("Content-Length", "0")
        self.end_headers()

    # ---------------------------------------------------------------- GET
    def do_GET(self):
        try:
            self._get()
        except ER.QUIET:
            raise
        except Exception as e:  # keep the server alive, say what happened, and offer a report
            import traceback
            traceback.print_exc()
            try:
                self._json({"ok": False, "error": f"Server error: {type(e).__name__}: {e}",
                            "report": error_report(e, "GET " + urllib.parse.urlparse(self.path).path)}, 500)
            except Exception:  # noqa: BLE001 - the answer had already started; the log has the report
                pass

    def _get(self):
        if not self._allowed():
            return
        expire_leases()
        u = urllib.parse.urlparse(self.path)
        qs = urllib.parse.parse_qs(u.query)
        q1 = lambda k, d="": (qs.get(k) or [d])[0]  # noqa: E731
        if u.path in ("/", "/index.html"):
            return self._send(200, INDEX_HTML.read_bytes(), "text/html; charset=utf-8")
        m = FONT_FILE.match(u.path)
        if m:
            f = FONTS_DIR / m.group(1)
            if not f.is_file():
                return self._send(404, b"", "text/plain")
            return self._send(200, f.read_bytes(), "text/css; charset=utf-8" if f.suffix == ".css" else "font/woff2")
        if u.path in ("/favicon.ico", "/favicon.svg"):     # browsers ask for it on their own
            icon = BASE_DIR / "docs" / "favicon.svg"
            if icon.exists():
                return self._send(200, icon.read_bytes(), "image/svg+xml")
            return self._send(204, b"", "image/svg+xml")
        if u.path in ("/download/functions", "/download/scripts", "/download/sources"):
            return self._download(u.path.rsplit("/", 1)[1], q1)
        if u.path == "/download/ai-handoff":
            data = HANDOFF_MD.read_bytes() if HANDOFF_MD.exists() else b"# AI handoff\n"
            return self._send(200, data, "text/markdown; charset=utf-8",
                              {"Content-Disposition": 'attachment; filename="SCARFACE_DECOMP_AI_HANDOFF.md"'})
        if u.path == "/api/health":
            return self._json({"ok": True, "compiler": compiler_version(),
                               "binaries": {k: bool(image_for(k)) for k in BINARIES}})
        if u.path == "/api/setup":
            return self._json({"ok": True, "items": setup_checklist()})
        if u.path == "/api/update":
            return self._json(dict(update_summary(), ok=True))
        if u.path == "/api/state":
            with STATE_LOCK:
                listed = [t for t in ALL_TASKS if in_default_queue(t)]
                tiers = Counter(t["tier"] for t in listed if t["status"] != "VERIFIED")
                tiers["PARTIAL"] = sum(1 for t in listed if t["status"] == "PARTIAL")
                tiers_pc = Counter(t["tier"] for t in listed if t["status"] != "VERIFIED" and t["bin"] == "pc")
                remaining = sum(1 for t in listed if t["status"] != "VERIFIED")
                remaining_pc = sum(1 for t in listed if t["status"] != "VERIFIED" and t["bin"] == "pc")
                copies = Counter(t["in_retail"] for t in ALL_TASKS if t.get("in_retail") and t["status"] != "VERIFIED")
                return self._json({"progress": progress(), "leaderboard": leaderboard(), "leaderboard_bytes": leaderboard_bytes(),
                                   "audit_log": read_json(AUDIT_JSON, []), "sources": list_sources(names_only=True),
                                   "tier_counts": dict(tiers), "tier_counts_pc": dict(tiers_pc), "total_remaining_indexed": remaining,
                                   "remaining_by_game": {"pc": remaining_pc, "other": remaining - remaining_pc},
                                   "repo_url": REPO_URL, "lookalikes": lookalike_summary(),
                                   "binary_problems": BINARY_PROBLEMS, "scripts": script_check_summary(), "pc_view": pc_view(),
                                   "archived": sorted(RS.archived_groups(REGISTRY_JSON)),
                                   "proto_in_retail": {"same_code": copies["code"], "same_method": copies["method"]},
                                   "pending": pending_count(), "porting": porting_left(),
                                   "export_available": True, "publish_main": True,
                                   "my_work_available": True, "default_handle": os.environ.get("SCARFACE_DEFAULT_HANDLE", ""),
                                   "update": update_summary()})
        if u.path == "/api/source":
            name = q1("name")
            p = (RECON_DIR / name).resolve()
            if not name or RECON_DIR.resolve() not in p.parents or not p.is_file():
                return self._json({"ok": False, "error": "No such file."}, 404)
            return self._json({"ok": True, "name": name, "content": p.read_text(encoding="utf-8", errors="ignore")})
        if u.path == "/api/scripts":
            return self._json(script_list_payload())
        if u.path == "/api/script":
            res = script_detail(q1("path"))
            return self._json(res, 200 if res["ok"] else 404)
        if u.path == "/api/script-search":
            res = script_search(q1("q"), q1("version", "ALL"))
            return self._json(res, 200 if res["ok"] else 400)
        if u.path == "/api/queue":
            try:
                page = max(1, int(q1("page", "1")))
                limit = max(10, min(200, int(q1("limit", "80"))))
            except ValueError:
                return self._json({"ok": False, "error": "page/limit must be numbers"}, 400)
            lane, tier, sort_by, q = q1("lane", "ALL"), q1("tier", "ALL"), q1("sort", "DEFAULT"), q1("q").strip().lower()
            # The Workbench is the PC game's (game=pc); the other versions have a page of their own (game=other).
            game = q1("game", "all")

            def in_game(t: dict) -> bool:
                # an archived build (the Xbox, prototype and PS2 games for now) isn't listed at all
                return (game == "all" or (t["bin"] == "pc") == (game == "pc")) and not archived(t)
            with STATE_LOCK:
                items = []
                if lane == "GOOD_FIRST":
                    picks = {p["id"]: p["why"] for p in GOOD.rank(ALL_TASKS)}
                    for t in ALL_TASKS:
                        if t["id"] in picks and in_game(t) and (tier == "ALL" or t.get("tier") == tier) and (
                                queue_matches(t, q)):
                            items.append(dict(t, good_first=picks[t["id"]]))
                    order = list(picks)
                    items.sort(key=lambda x: order.index(x["id"]))
                    n = now_ts()
                    start = (page - 1) * limit
                    return self._json({"total": len(items), "page": page, "limit": limit,
                                       "items": [dict(queue_item(t, n), good_first=t["good_first"]) for t in items[start:start + limit]]})
                for t in ALL_TASKS:
                    if not in_game(t):
                        continue
                    st = t["status"]
                    if lane in ("UNCLAIMED", "CLAIMED", "VERIFIED") and st != lane:
                        continue
                    if lane == "PARTIAL" and not (st == "PARTIAL" or (t.get("best_matched_bytes", 0) > 0 and st != "VERIFIED")):
                        continue
                    if lane == "IN_GUIDE" and guide_note(t) is None:
                        continue
                    if lane == "XB_TWIN_DONE":                # PC functions whose Xbox twin is matched: a head start
                        if t["bin"] != "pc" or st == "VERIFIED":
                            continue
                        xa = xb_pc_pairs()[1].get(t["fva_int"])
                        tw = TASK_BY_ID.get(f"xb_{xa:08X}") if xa is not None else None
                        if tw is None or tw["status"] != "VERIFIED":
                            continue
                    if lane == "NEEDS_NAMES":                # matched, with names or types still to work out
                        e = REGISTRY["entries"].get(task_key(t)) if st == "VERIFIED" else None
                        if not e or not readable_grade(task_key(t), e.get("code", ""))["left"]:
                            continue
                    if lane not in ("ALL", "UNCLAIMED", "CLAIMED", "PARTIAL", "VERIFIED", "PROTO_IN_RETAIL", "IN_GUIDE",
                                    "NEEDS_NAMES", "XB_TWIN_DONE") and lane not in t["lane"]:
                        continue
                    if lane not in ("VERIFIED", "NEEDS_NAMES") and st == "VERIFIED" and sort_by != "VERIFIED_FIRST":
                        continue
                    if tier != "ALL" and t.get("tier") != tier:
                        continue
                    if not queue_matches(t, q):
                        continue
                    if lane == "PROTO_IN_RETAIL":
                        if not t.get("in_retail"):
                            continue
                    elif not q and lane not in ("VERIFIED", "NEEDS_NAMES") and not in_default_queue(t) and not (
                            PO.is_ps2(t["bin"]) and lane != "ALL"):
                        continue
                    items.append(t)
                if lane == "NEEDS_NAMES" and sort_by == "DEFAULT":       # the nearest to finished first
                    items.sort(key=lambda x: (readable_grade(task_key(x), REGISTRY["entries"][task_key(x)].get("code", ""))["left"],
                                              -x["size"]))
                elif sort_by == "DEFAULT":
                    # The PC game, the main target, first. Within each game: one function of each
                    # look-alike group first, biggest group first (matching it also matches the rest).
                    items.sort(key=lambda x: (x["bin"] != "pc",
                                              -x.get("lookalikes", 0) if x.get("lookalike_rep") else 0))
                elif sort_by == "SIZE_ASC":
                    items.sort(key=lambda x: x["size"])
                elif sort_by == "SIZE_DESC":
                    items.sort(key=lambda x: -x["size"])
                elif sort_by == "PARTIAL_FIRST":
                    items.sort(key=lambda x: (-x.get("best_pct", 0.0), x["size"]))
                elif sort_by == "VERIFIED_FIRST":
                    items.sort(key=lambda x: x["status"] != "VERIFIED")
                n = now_ts()
                start = (page - 1) * limit
                return self._json({"total": len(items), "page": page, "limit": limit,
                                   "items": [queue_item(t, n) for t in items[start:start + limit]]})
        if u.path == "/api/errors":           # this session's error reports, newest first (nothing is sent anywhere)
            return self._json({"errors": [ER.public(r) for r in ER.recent()]})
        if u.path == "/api/decompme":
            with STATE_LOCK:
                t = TASK_BY_ID.get(q1("id"))
                if t and q1("fresh") == "1":
                    t["decompme_slug"] = ""
            if not t:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            try:
                return self._json(decompme_prepare(t))
            except (ValueError, RuntimeError) as e:
                return self._json({"ok": False, "error": str(e)}, 400)
        if u.path == "/api/names-queue":
            # matched functions with names still to work out, the nearest to finished first (for the names batch)
            with STATE_LOCK:
                rows = []
                for t in ALL_TASKS:
                    e = REGISTRY["entries"].get(task_key(t)) if t["status"] == "VERIFIED" else None
                    if not e or e.get("source") != "portal" or e.get("excerpt") or PO.is_ps2(t["bin"]) or archived(t):
                        continue
                    left = readable_grade(task_key(t), e.get("code", ""))["left"]
                    if left:
                        rows.append((left, int(t["size"]), t["id"]))
                rows.sort()
                return self._json({"ok": True, "total": len(rows), "ids": [r[2] for r in rows[:500]]})
        if u.path == "/api/easy-pass":
            with STATE_LOCK:
                return self._json(dict(easy_status(), ok=True, progress=progress(), leaderboard=leaderboard(), leaderboard_bytes=leaderboard_bytes()))
        if u.path == "/api/lookalikes":
            with STATE_LOCK:
                t = TASK_BY_ID.get(q1("id"))
                if not t:
                    return self._json({"ok": False, "error": "Function not found."}, 404)
                st = dict(PORT_STATUS.get(t["id"], {"running": False, "total": 0, "tried": 0, "matched": 0,
                                                     "matched_ids": []}))
                others = LA.members(GROUPS, t)
                st.update(ok=True, lookalikes=len(others),
                          done=sum(1 for m in others if m["status"] == "VERIFIED"),
                          progress=progress(), leaderboard=leaderboard(), leaderboard_bytes=leaderboard_bytes())
            return self._json(st)
        if u.path == "/api/game-files":
            return self._json(dict(GAME_FILES.overview(), ok=True))
        if u.path == "/api/game-files/areas":
            out = GA.out_dir(GAME_FILES.bin_dir)
            found = BX.areas(out, GAME_FILES.index(), q1("version"))
            listed = {q1("version"): found}

            def shown(a: dict) -> dict:
                # this version's own files for it weren't copied: the version whose copy is shown instead
                v = BX.area_source(out, GAME_FILES.index(), q1("version"), a["key"], listed)
                return dict(a, files=len(a["files"]), **({"shown_from": GA.LABELS[v]} if v != q1("version") else {}))
            return self._json({"ok": True, "areas": [shown(a) for a in found],
                               "city_by_version": BX.city_counts(out, GAME_FILES.index()),
                               "city": dict(BLENDER.status),
                               "city_files": len(list(BLENDER.folder(q1("version")).glob("*.glb")))
                               if q1("version") in GA.LABELS else 0,
                               "city_current": q1("version") in GA.LABELS and BX.city_current(BLENDER.folder(q1("version"))),
                               "city_made": BX.city_made(BLENDER.folder(q1("version"))) if q1("version") in GA.LABELS else None})
        if u.path == "/api/game-files/cutscenes":
            found = BX.cutscenes(GA.out_dir(GAME_FILES.bin_dir), GAME_FILES.index(), q1("version")) \
                if q1("version") in GA.LABELS else []
            return self._json({"ok": True, "cutscenes": found})
        if u.path == "/api/game-files/blender":
            return self._json(dict(BLENDER.status, ok=True))
        if u.path == "/api/game-files/textures":
            return self._json(dict(TEXTURE_JOB.status, ok=True, made=(TEXTURE_JOB.folder() / "INDEX.txt").is_file()))
        if u.path == "/api/game-files/speed":
            ffmpeg = MOVIES.find_ffmpeg(GAME_FILES.bin_dir)
            card = MOVIES.graphics_card(ffmpeg)
            st = speed_settings()
            return self._json({"ok": True, "use_cores": st["cores"], "use_gpu": st["gpu"], "xbox_look": st["xbox_look"],
                               "fps": st["fps"], "city_hour": st["city_hour"], "city_weather": st["city_weather"],
                               "cores": os.cpu_count() or 1,
                               "workers": BX.workers_wanted(True), "ffmpeg": ffmpeg is not None,
                               "gpu": card[1] if card else ""})
        if u.path == "/api/game-files/list":
            try:
                offset, limit = max(0, int(q1("offset", "0"))), min(500, max(1, int(q1("limit", "200"))))
            except ValueError:
                return self._json({"ok": False, "error": "offset/limit must be numbers"}, 400)
            res = GA.list_files(GAME_FILES.index(), q1("version"), q1("status"), q1("kind"), q1("q"), offset, limit)
            return self._json(dict(res, ok=True))
        if u.path == "/api/dme-bridge/next":
            if not self._bridge_origin():
                return self._json({"ok": False, "error": "Only decomp.me's own page may ask for jobs."}, 403)
            return self._json({"ok": True, "job": BRIDGE.next()})
        if u.path == "/api/dme-bridge/status":
            return self._json({"ok": True, "connected": BRIDGE.connected(), "origin": DME_BRIDGE_ORIGIN})
        if u.path == "/api/game-files/blender-app":
            exe = BX.find_blender(GAME_FILES.bin_dir)
            return self._json({"ok": True, "found": exe is not None, "path": str(exe) if exe else ""})
        if u.path in ("/api/game-files/sound", "/api/game-files/pictures", "/api/game-files/picture",
                      "/api/game-files/model", "/api/game-files/inspect", "/api/game-files/subtitles",
                      "/api/game-files/movie", "/api/game-files/movie-status"):
            return self.get_game_file_preview(u.path.rsplit("/", 1)[1], q1)
        if u.path == "/api/task":
            with STATE_LOCK:
                t = TASK_BY_ID.get(q1("id"))
                payload = live_task(t) if t else None
            if not payload:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            return self._json({"ok": True, "task": payload})
        self._json({"ok": False, "error": "Not found."}, 404)

    # --------------------------------------------------------------- POST
    def do_POST(self):
        if not self._allowed():
            return
        expire_leases()
        body = self._body()
        if body is None:
            return
        path = urllib.parse.urlparse(self.path).path
        route = {
            "/api/login": self.post_login, "/api/claim": self.post_claim, "/api/cancel": self.post_cancel,
            "/api/verify": self.post_verify, "/api/fast-synthesize": self.post_synth, "/api/ai-proxy": self.post_ai,
            "/api/git-sync": self.post_git, "/api/upload-script": self.post_upload,
            "/api/submit": self.post_submit, "/api/import-submission": self.post_import,
            "/api/export-submission": self.post_export,
            "/api/github-import": self.post_github_import,
            "/api/github-refresh": self.post_github_refresh, "/api/my-work": self.post_my_work,
            "/api/github-submissions": self.post_owner_status, "/api/import-status": self.post_owner_status,
            "/api/update": self.post_update,
            "/api/decompme": self.post_decompme, "/api/easy-pass": self.post_easy_pass, "/api/ps2-easy-pass": self.post_ps2_easy_pass, "/api/ps2-probe": self.post_ps2_probe, "/api/name": self.post_name,
            "/api/game-files/start": self.post_game_files_start, "/api/game-files/stop": self.post_game_files_stop,
            "/api/game-files/blender": self.post_game_files_blender,
            "/api/game-files/blender-stop": self.post_game_files_blender_stop,
            "/api/game-files/open-in-blender": self.post_game_files_open_in_blender,
            "/api/game-files/blender-path": self.post_game_files_blender_path,
            "/api/game-files/movie": self.post_game_files_movie,
            "/api/game-files/textures": self.post_game_files_textures,
            "/api/game-files/speed": self.post_game_files_speed,
            "/api/game-files/textures-stop": self.post_game_files_textures_stop,
            "/api/game-files/ffmpeg-path": self.post_game_files_ffmpeg_path,
            "/api/game-files/ffmpeg-install": self.post_game_files_ffmpeg_install,
            "/api/game-files/open": self.post_game_files_open,
            "/api/dme-bridge/run": self.post_bridge_run, "/api/dme-bridge/result": self.post_bridge_result,
            "/api/describe": self.post_describe, "/api/client-error": self.post_client_error,
        }.get(path)
        if not route:
            return self._json({"ok": False, "error": "Not found."}, 404)
        # a match sent as one of a batch (submit_matches.py): its generated files may follow a moment later
        _BATCH.on = isinstance(body, dict) and body.get("batch") is True
        try:
            route(body)
        except Exception as e:  # keep the server alive, say what happened, and offer a report
            import traceback
            traceback.print_exc()
            self._json({"ok": False, "error": f"Server error: {type(e).__name__}: {e}",
                        "report": error_report(e, "POST " + path)}, 500)

    def post_client_error(self, body):
        """A script error on the page: keep a report of it and hand back the ready-made issue."""
        if not isinstance(body, dict):
            return self._json({"ok": False, "error": "Not a report."}, 400)
        head = _git_head()
        rep = ER.record_page(body.get("message"), body.get("stack"), body.get("where"),
                             version=(head or "")[:8] or None, log=ERRORS_LOG, root=BASE_DIR)
        self._json({"ok": True, "report": ER.public(rep)})

    def _auth(self, body) -> Optional[str]:
        ok, msg = authenticate(body.get("user", ""), body.get("pin", ""))
        if not ok:
            self._json({"ok": False, "error": msg, "auth_required": True}, 403)
            return None
        return body["user"].strip()

    def post_my_work(self, body):
        user = self._auth(body)
        if not user:
            return
        with STATE_LOCK:
            entries = REGISTRY["entries"].copy()
        work = MW.matches(entries, published_keys(), user, str(body.get("query") or "")[:160],
                          body.get("offset", 0), names=community_names())
        return self._json(dict(work, ok=True, ready=ready_summary(user)))

    def post_owner_status(self, body):
        user = self._auth(body)
        if not user:
            return
        if user not in MAINTAINERS:
            return self._json({"ok": False, "error": "Maintainer sign-in required.", "auth_required": True}, 403)
        if self.path.split("?")[0] == "/api/import-status":
            return self._json(dict(IMPORT_STATUS, failed=list(IMPORT_STATUS.get("failed", []))[:200]))
        watch_github_submissions()
        return self._json(dict(github_submissions(), ok=True, off=github_issues_off(), repo=github_repo(),
                               **{"import": github_import_status()}))

    def post_github_refresh(self, body):
        user = self._auth(body)
        if not user:
            return
        if user not in MAINTAINERS:
            return self._json({"ok": False, "error": "Only maintainers can refresh submissions."}, 403)
        if not github_issues_off() and not GH_IMPORT.get("running"):
            check_github_submissions()
        return self._json(dict(github_submissions(), ok=True, off=github_issues_off(), repo=github_repo(),
                               **{"import": github_import_status()}))

    def post_name(self, body):
        """A name for a function, with what shows it: kept in reports/names.json under the contributor's handle."""
        user = self._auth(body)
        if not user:
            return
        with STATE_LOCK:
            t = TASK_BY_ID.get(str(body.get("id") or ""))
            if not t:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            err = add_name(t, body.get("name"), body.get("why"), user)
            if err:
                return self._json({"ok": False, "error": err}, 400)
            append_audit({"time": stamp(), "user": user, "action": "NAMED", "symbol": str(body.get("name"))[:120],
                          "va": t["va"], "bytes": t["symbol"]})
            if t["status"] == "VERIFIED":
                save_registry()                      # the counts of finished functions follow the names
            return self._json({"ok": True, "task": live_task(t), "pending": pending_count()})

    def post_easy_pass(self, body):
        """Start (or stop) trying the portal's own starter code on every open function, for this contributor."""
        user = self._auth(body)
        if not user:
            return
        if body.get("stop"):
            if EASY["running"]:
                EASY["stop"] = True
            return self._json(dict(easy_status(), ok=True))
        return self._json(start_easy_pass(user))

    def post_ps2_probe(self, body):
        """Compile one PS2 function's C++ with other builds of the compiler or other optimisation flags and say
        how close each gets. Nothing is recorded: this is for finding out how the game, or a part of it, was
        built (portal/scripts/ps2_flag_probe.py)."""
        user = self._auth(body)
        if not user:
            return
        with STATE_LOCK:
            t = TASK_BY_ID.get(body.get("id"))
        if not t or not PO.is_ps2(t["bin"]):
            return self._json({"ok": False, "error": "Not a PS2 function the portal knows."}, 404)
        code = body.get("cpp_code")
        tries = body.get("tries")
        if not isinstance(code, str) or not code.strip() or not isinstance(tries, list) or not 0 < len(tries) <= PS2_PROBE_MAX:
            return self._json({"ok": False, "error": f"Send cpp_code and 1 to {PS2_PROBE_MAX} tries."}, 400)
        for x in tries:
            if not isinstance(x, dict) or x.get("compiler", PV.COMPILER) not in PV.BUILDS \
                    or not PV.probe_flags_ok(x.get("flags", PV.FLAGS)):
                return self._json({"ok": False, "error": "A try names a compiler decomp.me doesn't have for the PS2, or a "
                                                         "flag that isn't an optimisation setting."}, 400)
        state = read_json(PS2_EASY_JSON, {}) if PS2_EASY_JSON.exists() else {}
        rows = []
        for x in tries:
            compiler, flags = x.get("compiler", PV.COMPILER), x.get("flags", PV.FLAGS)
            real = _ps2_key(*DME._inline_project_includes(code, [INCLUDE_DIR]), flags, compiler) not in PS2_OBJECTS
            res = run_verify_ps2(t, code, through=state.get("slug", "") or t.get("decompme_slug", ""), flags=flags,
                                 compiler=compiler)
            if res.get("compiler_unavailable"):
                return self._json({"ok": False, "not_connected": True, "rows": rows,
                                   "error": "Your decomp.me tab isn't connected (docs/PS2.md has the steps)."})
            rows.append({"compiler": compiler, "flags": flags, "compiled": bool(res.get("ok")),
                         "exact": bool(res.get("ok") and res.get("bytes_exact")),
                         "verified": bool(res.get("ok") and res.get("verified") and not res.get("reloc_unverified")),
                         "matched_bytes": res.get("matched_bytes", 0), "total_bytes": res.get("total_bytes", int(t["size"])),
                         "compiled_size": res.get("compiled_size", 0), "compiled_hex": res.get("compiled_hex", ""),
                         "error": (res.get("compiler_error") or "")[:300]})
            if real:
                time.sleep(PS2_EASY_PAUSE)
        self._json({"ok": True, "id": t["id"], "rows": rows})

    def post_ps2_easy_pass(self, body):
        """Start, stop or ask about the PS2 easy pass (the portal's own starter code, through decomp.me)."""
        user = self._auth(body)
        if not user:
            return
        if body.get("status"):
            return self._json(dict(ps2_easy_status(), ok=True))
        if body.get("stop"):
            if PS2EASY["running"]:
                PS2EASY["stop"] = True
            return self._json(dict(ps2_easy_status(), ok=True))
        return self._json(start_ps2_easy_pass(user))

    def post_login(self, body):
        user = body.get("user", "")
        user = user.strip() if isinstance(user, str) else ""
        ok, msg = authenticate(user, body.get("pin", ""), allow_register=not body.get("resume"),
                               confirm_new=bool(body.get("confirm_new")), login=True)
        if not ok and msg.startswith("Nobody is called"):
            # a likely typo: the page and submit_matches.py ask "did you mean ...?" and try again
            return self._json({"ok": False, "error": msg, "similar": similar_contributor(user.strip())})
        result = {"ok": True, "message": msg}
        if ok and user in MAINTAINERS:
            result["role"] = "owner" if user == FOUNDER else "maintainer"
        self._json(result if ok else {"ok": False, "error": msg}, 200 if ok else 403)

    def post_claim(self, body):
        user = self._auth(body)
        if not user:
            return
        # The shared claim list first (outside the lock: it is a network call). Down or not set up: claim here.
        t0 = TASK_BY_ID.get(body.get("id"))
        if t0 and archived(t0):
            return self._json({"ok": False, "archived": True, "error": ARCHIVED_HELP}, 403)
        if t0 and t0["status"] != "VERIFIED":
            who = matched_on_github(t0)              # outside the lock too: it may ask GitHub
            if who:
                return self._json({"ok": False, "behind": True, "task": live_task(t0),
                                   "error": f"{who} already matched this one, and the match is on GitHub. This "
                                            "folder is behind: update it (the Update button at the top, or close "
                                            "the portal and start it again), then pick another function."})
        if t0 and t0["status"] != "VERIFIED" and CLAIMS.enabled():
            got, info = CLAIMS.claim(t0["id"], user, int(t0.get("lease_minutes", 30)), str(body.get("pin") or ""))
            if got == "taken":
                left = max(1, (int(info.get("expires_at") or 0) - int(info.get("now") or now_ts())) // 60)
                return self._json({"ok": False, "elsewhere": True, "task": live_task(t0),
                                   "error": f"{info.get('holder') or 'Someone'} is working on this one on another computer "
                                            f"(the shared claim list), for up to {left} more minute{'s' if left != 1 else ''}."})
            if got == "refused":
                return self._json({"ok": False, "error": "The shared claim list turned this claim down: "
                                                         + str(info.get("error") or "no reason given.")})
        with STATE_LOCK:
            t = TASK_BY_ID.get(body.get("id"))
            if not t:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            if t["status"] == "VERIFIED":
                return self._json({"ok": False, "error": "Already verified.", "task": live_task(t)})
            if t["status"] == "CLAIMED" and t.get("claimed_by") != user and now_ts() < t.get("claim_expires_at", 0):
                return self._json({"ok": False, "error": f"Claimed by {t['claimed_by']}.", "task": live_task(t)})
            renewed = t["status"] == "CLAIMED" and t.get("claimed_by") == user
            t["status"] = "CLAIMED"
            t["claimed_by"] = user
            t["claim_expires_at"] = now_ts() + int(t.get("lease_minutes", 30)) * 60
            save_overlay(t)
            return self._json({"ok": True, "task": live_task(t), "renewed": renewed})

    def post_cancel(self, body):
        user = self._auth(body)
        if not user:
            return
        with STATE_LOCK:
            t = TASK_BY_ID.get(body.get("id"))
            if not t:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            if t["status"] != "CLAIMED" or t.get("claimed_by") != user:
                return self._json({"ok": False, "error": "You do not hold the claim on this function."}, 403)
        code = (body.get("cpp_code") or "").strip()
        res = run_verify(t, code) if code else {"ok": False}
        with STATE_LOCK:
            if t.get("claimed_by") != user:            # claim changed while we compiled
                return self._json({"ok": False, "error": "Your claim expired while saving."}, 409)
            if res.get("ok") and res["matched_bytes"] > t.get("best_matched_bytes", 0):
                t.update(best_matched_bytes=res["matched_bytes"], best_pct=res["match_percent"], best_by=user,
                         best_cpp=code, best_diff_details=res["diff_details"])
                with open(PARTIAL_CPP, "a", encoding="utf-8") as f:
                    f.write("// ============================================================================\n"
                            f"// [PARTIAL {res['matched_bytes']}/{res['total_bytes']} B] {t['symbol']} ({t['va']}) | {user} at {stamp()}\n"
                            "// ============================================================================\n"
                            f"{code}\n\n")
            t["claimed_by"] = ""
            t["claim_expires_at"] = 0
            t["status"] = "PARTIAL" if t.get("best_matched_bytes", 0) > 0 else "UNCLAIMED"
            save_overlay(t)
            CLAIMS.release(t["id"], user, str(body.get("pin") or ""))
            if t["status"] == "PARTIAL":
                append_audit({"time": stamp(), "user": user, "action": "PARTIAL", "symbol": t["symbol"], "va": t["va"],
                              "bytes": f"{t['best_matched_bytes']}/{t['size']} B"})
            return self._json({"ok": True, "task": live_task(t)})

    def post_verify(self, body):
        user = self._auth(body)
        if not user:
            return
        from_ready = "ready_digest" in body
        if from_ready:
            folder = ready_folder(user)
            if folder is None:
                return self._json({"ok": False, "error": "Local proposals are unavailable."}, 403)
            try:
                proposal, digest = read_ready(folder, str(body.get("id") or ""))
            except (OSError, ValueError):
                return self._json({"ok": False, "error": "Cannot read this proposal. Refresh the list."}, 400)
            if digest != body["ready_digest"]:
                return self._json({"ok": False, "error": "Proposal changed. Refresh before verifying."}, 409)
            body = dict(proposal, pin=body["pin"], user=user)
        code = body.get("cpp_code") or ""
        tool = (body.get("tool_used") or "").strip()[:120]
        with STATE_LOCK:
            t = TASK_BY_ID.get(body.get("id"))
            if not t:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            if archived(t):
                return self._json({"ok": False, "archived": True, "error": ARCHIVED_HELP}, 403)
            already = t["status"] == "VERIFIED"
            if from_ready and already:
                return self._json({"ok": False, "error": "Already verified. Refresh the list."}, 409)
            if from_ready and t.get("claim_expires_at", 0) <= now_ts():
                return self._json({"ok": False, "error": "Claim the function before compiling."}, 403)
            if not already and (t["status"] != "CLAIMED" or t.get("claimed_by") != user):
                return self._json({"ok": False, "error": "Claim the function before compiling."}, 403)
        tv, bad = submission_task(t, body)
        if bad:
            return self._json({"ok": False, "error": bad}, 400)
        res = run_verify(tv, code, str(body.get("object_b64") or ""), str(body.get("slug") or ""))   # outside the lock
        if not res.get("ok"):
            return self._json(res)
        newly = False
        with STATE_LOCK:
            if not already and (t["status"] != "CLAIMED" or t.get("claimed_by") != user
                                or (from_ready and t.get("claim_expires_at", 0) <= now_ts())):
                return self._json({"ok": False, "error": "Your claim expired or was released while compiling."}, 409)
            if not already and res["matched_bytes"] > t.get("best_matched_bytes", 0):
                t.update(best_matched_bytes=res["matched_bytes"], best_pct=res["match_percent"], best_by=user,
                         best_cpp=code, best_diff_details=res["diff_details"])
                save_overlay(t)
            if res["verified"] and not already:
                record_verified(tv, code, user, tool, res, what=clean_what(body.get("what")),
                                how=str(body.get("what_how") or ""))
                if tv is not t:
                    t["match_substr"] = tv.get("match_substr", "")
                t.update(status="VERIFIED", claimed_by="", claim_expires_at=0)
                save_overlay(t)
                CLAIMS.release(t["id"], user, str(body.get("pin") or ""))
                append_audit({"time": stamp(), "user": user, "action": "VERIFIED", "symbol": t["symbol"], "va": t["va"],
                              "bytes": f"{t['size']}/{t['size']} B"})
                newly = True
                print(f"[+] VERIFIED by {user}: {t['symbol']} ({t['va']}) -> {len(REGISTRY['entries'])} total")
            revised, not_kept = False, ""
            if already and body.get("keep_revision"):
                not_kept = revise_verified(tv, code, user, res, clearer=bool(body.get("only_if_clearer")))
                revised = not not_kept
                if revised and tv is not t:
                    t["match_substr"] = tv.get("match_substr", "")
            if revised:
                append_audit({"time": stamp(), "user": user, "action": "REVISED", "symbol": t["symbol"], "va": t["va"]})
            described = bool(already and res["verified"] and describe_if_missing(t, body.get("what"), user))
            out = dict(res)
            entry = REGISTRY["entries"].get(task_key(t))
            out.update(newly_promoted=newly, revised=revised, not_kept=not_kept, described=described,
                       saved_to=RO.entry_path(entry) if entry and t["status"] == "VERIFIED" else "",
                       progress=progress(), leaderboard=leaderboard(), leaderboard_bytes=leaderboard_bytes(), task=live_task(t),
                       target_hex=" ".join(f"{b:02X}" for b in (target_bytes(t) or b"")))
        # Same machine code elsewhere: try this code there too (in the background, verified one by one).
        out["lookalikes_queued"] = queue_port(t, code, user, tool) if newly and not res.get("reloc_unverified") else 0
        return self._json(out)

    def post_decompme(self, body):
        """Remember a scratch the page created ({id, slug}), or create one from here ({id, create: true})
        when the browser could not reach decomp.me itself."""
        with STATE_LOCK:
            t = TASK_BY_ID.get(body.get("id"))
        if not t:
            return self._json({"ok": False, "error": "Function not found."}, 404)
        if body.get("create"):
            prep = decompme_prepare(t)
            if not prep.get("ok"):
                return self._json(prep, 400)
            if PO.is_ps2(t["bin"]):
                res = PV.create_scratch(prep["json"])
            else:
                res = DME.create_scratch(base64.b64decode(prep["obj_b64"]), prep["fields"])
            if not res.get("ok"):
                return self._json(res, 502)
            slug = res["slug"]
        else:
            slug = str(body.get("slug", ""))
            res = {"ok": True}
        if not _SLUG_RE.match(slug):
            return self._json({"ok": False, "error": "That does not look like a decomp.me scratch id."}, 400)
        with STATE_LOCK:
            t["decompme_slug"] = slug
            save_overlay(t)
        return self._json(res)

    def post_synth(self, body):
        with STATE_LOCK:
            t = TASK_BY_ID.get(body.get("id"))
            if not t:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            tb = target_bytes(t) or b""
        return self._json({"ok": True, "cpp_code": named_members(t, synthesize_cpp(
            t["symbol"], t["va"], tb, disassemble(tb), relocs=starter_relocs(t, tb)))})

    def post_ai(self, body):
        self._json(ai_call(body))

    def post_git(self, body):
        user = self._auth(body)
        if not user:
            return
        if user not in MAINTAINERS:
            return self._json({"ok": False, "error": "Only maintainers can push to GitHub. To share your matches, open a pull request (docs/CONTRIBUTING.md) or post them in #help on Discord."}, 403)
        with STATE_LOCK:
            res = git_sync(user)
        self._json(res)

    def post_export(self, body):
        """Authenticated local download. This endpoint never invokes git_sync, even for maintainers."""
        user = self._auth(body)
        if user:
            self.send_submission_file(user)

    def post_submit(self, body):
        """Maintainers: commit and push. Everyone else: one file with the matches not on GitHub yet."""
        user = self._auth(body)
        if not user:
            return
        if user in MAINTAINERS and not body.get("export_only"):
            with STATE_LOCK:
                res = git_sync(user)
            return self._json(dict(res, mode="pushed", pending=pending_count()))
        self.send_submission_file(user)

    def send_submission_file(self, user):
        bundle = make_submission(user)
        if not bundle["count"]:
            return self._json({"ok": True, "mode": "nothing", "pending": 0,
                               "message": "Everything you matched is already on GitHub."})
        self._json({"ok": True, "mode": "file", "count": bundle["count"], "filename": submission_filename(user),
                    "bundle": bundle, "pending": bundle["count"]})

    # Game files (sounds, textures, models, videos) from the person's own copies. No sign-in: it is their
    # own computer and their own game; nothing is sent anywhere.
    def post_describe(self, body):
        """What a rebuilt function does, in one plain-English line (anyone signed in; credited to them)."""
        user = self._auth(body)
        if not user:
            return
        with STATE_LOCK:
            t = TASK_BY_ID.get(body.get("id"))
            if not t:
                return self._json({"ok": False, "error": "Function not found."}, 404)
            err = describe_verified(t, body.get("what"), user)
            if err:
                return self._json({"ok": False, "error": err}, 409)
            append_audit({"time": stamp(), "user": user, "action": "DESCRIBED", "symbol": t["symbol"], "va": t["va"]})
            task = live_task(t)
        self._json({"ok": True, "task": task, "pending": pending_count()})

    def post_bridge_run(self, body):
        """From the portal page: have the decomp.me tab make a scratch and/or compile, and wait for it."""
        if self._bridge_origin():
            return self._json({"ok": False, "error": "Not for decomp.me."}, 403)
        job = body.get("job")
        if not isinstance(job, dict) or not (job.get("create") or job.get("compile")):
            return self._json({"ok": False, "error": "Nothing to do."}, 400)
        if not BRIDGE.connected():
            return self._json({"ok": False, "not_connected": True, "error": "Your decomp.me tab isn't connected."})
        clean = {k: job[k] for k in ("slug", "create", "compile") if k in job}
        self._json(BRIDGE.run(clean))

    def post_bridge_result(self, body):
        if not self._bridge_origin():
            return self._json({"ok": False, "error": "Only decomp.me's own page may send results."}, 403)
        res = {k: body.get(k) for k in ("id", "ok", "slug", "claim_token", "success", "compiler_output", "right_object", "error")
               if k in body}
        res["ok"] = bool(res.get("ok"))
        for k in ("slug", "claim_token", "compiler_output", "right_object", "error"):
            if k in res and not isinstance(res[k], str):
                res[k] = ""
        if res.get("slug") and not _SLUG_RE.match(res["slug"]):
            res.update(ok=False, slug="", error="decomp.me sent back an odd scratch name")
        self._json({"ok": BRIDGE.result(res)})

    def get_game_file_preview(self, what: str, q1) -> None:
        """Play a sound, show a texture or hand over a model as a .glb for Blender, from the person's own copied
        game files. Only for a browser on this computer, and only for pages of the portal itself: the files are
        theirs, not something to serve on."""
        peer = (self.client_address[0] if self.client_address else "").split("%")[0]
        if peer not in ("127.0.0.1", "::1", "::ffff:127.0.0.1"):
            return self._json({"ok": False, "error": "Previews only work on the computer the portal runs on."}, 403)
        if (self.headers.get("Sec-Fetch-Site") or "").strip().lower() == "cross-site":
            return self._json({"ok": False, "error": "Requests from other websites are not accepted."}, 403)
        if what == "model" and q1("city"):
            return self._send_city(q1("version"))
        if what == "model" and q1("area"):
            return self._send_area(q1("version"), q1("area"))
        if what == "model" and q1("scene"):
            return self._send_cutscene(q1("version"), q1("scene"))
        if what == "subtitles":                       # what is said in a sound, from its subtitle file
            sub = GA.companion(GAME_FILES.index(), q1("version"), q1("path"))
            p = GAME_FILES.file_path(q1("version"), sub) if sub else None
            try:
                lines = MEDIA.subtitles(p.read_bytes()) if p is not None else []
            except OSError:
                lines = []
            return self._json({"ok": True, "lines": [{"language": a, "text": b} for a, b in lines]})
        path = GAME_FILES.file_path(q1("version"), q1("path"))
        if path is not None and what == "sound":
            return self._send_sound(path, q1("path"))
        if path is not None and what == "movie-status":
            return self._json(dict(MOVIES_JOB.status(path), ok=True))
        if path is not None and what == "movie":
            made = MOVIES_JOB.ready(path)
            if made is None:
                return self._json({"ok": False, "error": "That movie isn't made into a video yet."}, 404)
            return self._send_file_ranged(made, "video/mp4")
        if path is None:
            if GAME_FILES.running:
                return self._json({"ok": False, "error": "Your game files are being copied: that one isn't "
                                   "ready yet. Try again when the copy is done."}, 409)
            return self._json({"ok": False, "error": "That file isn't in your copied game files (copy them first)."}, 404)
        try:
            data = path.read_bytes()
            if what == "inspect":
                info = BX.inspect(data)
                if info["blender"]:            # only offer Blender what this copy can really show
                    why = BX.cant_show(GA.out_dir(GAME_FILES.bin_dir), GAME_FILES.index(), q1("version"), q1("path"), data)
                    if why:
                        info.update(blender=False, blender_why=why)
                if info["lines"]:
                    info["sound"] = GA.companion(GAME_FILES.index(), q1("version"), q1("path")) or ""
                return self._json(dict(info, ok=True))
            if what == "model":
                return self._send_model(q1("version"), q1("path"), path, data)
            if what == "pictures":
                return self._json({"ok": True, "pictures": [
                    {"i": i, "name": t.name, "width": t.width, "height": t.height, "kind": t.kind}
                    for i, t in enumerate(MEDIA.textures(data))]})
            try:
                i = int(q1("i", "0"))
            except ValueError:
                return self._json({"ok": False, "error": "i must be a number"}, 400)
            return self._send(200, MEDIA.texture_png(data, i), "image/png")
        except MEDIA.MediaError as e:
            return self._json({"ok": False, "error": str(e)}, 415)
        except OSError as e:
            return self._json({"ok": False, "error": f"Couldn't read the file: {e}"}, 500)

    def _send_sound(self, path: Path, game_path: str) -> None:
        """A sound the browser can play, from a part of it on when the player asks (so you can skip ahead).
        Decoded once and kept for a while: skipping asks for the same sound again from another point."""
        try:
            st = path.stat()
            key = (str(path), st.st_mtime_ns, st.st_size)
            hit = SOUNDS.get(key)
            if hit is None:
                hit = MEDIA.playable(path.read_bytes())
                SOUNDS.put(key, hit, len(hit[0]))
        except MEDIA.MediaError as e:
            return self._json({"ok": False, "error": f"Can't play it: {e}."}, 415)
        except OSError as e:
            return self._json({"ok": False, "error": f"Couldn't read the file: {e}"}, 500)
        body, mime, ext = hit
        name = re.sub(r'[^A-Za-z0-9._-]', "_", Path(game_path.replace("\\", "/")).stem) + ext
        self._send_ranged(body, mime, {"Content-Disposition": f'inline; filename="{name}"'})

    def _send_file_ranged(self, path: Path, ctype: str) -> None:
        """A file from disk, or the part a Range header asks for, read as it is sent (movies are big)."""
        try:
            total = path.stat().st_size
        except OSError:
            return self._json({"ok": False, "error": "That video went missing."}, 404)
        start, end, code = 0, total - 1, 200
        m = re.fullmatch(r"\s*bytes=(\d*)-(\d*)\s*", self.headers.get("Range") or "")
        if m and (m.group(1) or m.group(2)):
            if m.group(1):
                start = int(m.group(1))
                end = min(int(m.group(2)), total - 1) if m.group(2) else total - 1
            else:
                start = max(0, total - int(m.group(2)))
            if start >= total or end < start:
                return self._send(416, b"", ctype, {"Content-Range": f"bytes */{total}", "Accept-Ranges": "bytes"})
            code = 206
        self.send_response(code)
        self.send_header("Content-Type", ctype)
        self.send_header("Accept-Ranges", "bytes")
        self.send_header("Cache-Control", "no-store")
        if code == 206:
            self.send_header("Content-Range", f"bytes {start}-{end}/{total}")
        self.send_header("Content-Length", str(end - start + 1))
        try:
            self.end_headers()
            with open(path, "rb") as f:
                f.seek(start)
                left = end - start + 1
                while left > 0:
                    piece = f.read(min(1 << 20, left))
                    if not piece:
                        break
                    self.wfile.write(piece)
                    left -= len(piece)
        except (ConnectionError, OSError):
            self.close_connection = True

    def _send_ranged(self, body: bytes, ctype: str, extra: Optional[dict] = None) -> None:
        """The whole of body, or the part a Range header asks for (what media players need to seek)."""
        extra = dict(extra or {}, **{"Accept-Ranges": "bytes"})
        total = len(body)
        m = re.fullmatch(r"\s*bytes=(\d*)-(\d*)\s*", self.headers.get("Range") or "")
        if not m or not (m.group(1) or m.group(2)):
            return self._send(200, body, ctype, extra)
        if m.group(1):
            start = int(m.group(1))
            end = min(int(m.group(2)), total - 1) if m.group(2) else total - 1
        else:
            start, end = max(0, total - int(m.group(2))), total - 1
        if start >= total or end < start:
            return self._send(416, b"", ctype, dict(extra, **{"Content-Range": f"bytes */{total}"}))
        self._send(206, body[start:end + 1], ctype, dict(extra, **{"Content-Range": f"bytes {start}-{end}/{total}"}))

    def _send_model(self, version: str, game_path: str, path: Path, data: bytes) -> None:
        """A copied .p3d file as a glTF scene (.glb) for Blender. A map area also gets its region's and the city's
        shared files from the same folder; a character gets the game's animations."""
        try:
            glb, _report = BX.model_glb(GA.out_dir(GAME_FILES.bin_dir), GAME_FILES.index(), version, game_path, data)
        except P3G.p3d.P3dError as e:
            return self._json({"ok": False, "error": str(e)}, 415)
        except P3G.ExportError as e:
            return self._json({"ok": False, "error": f"Nothing to show in Blender: {e}."}, 415)
        name = re.sub(r'[^A-Za-z0-9._-]', "_", Path(game_path.replace("\\", "/")).stem) + ".glb"
        self._send(200, glb, "model/gltf-binary", {"Content-Disposition": f'attachment; filename="{name}"'})

    def _send_cutscene(self, version: str, scene: str) -> None:
        """A cutscene, with the ones the game plays straight after it, as one .glb."""
        try:
            glb, _report = BX.cutscene_glb(GA.out_dir(GAME_FILES.bin_dir), GAME_FILES.index(), version, scene)
        except P3G.ExportError as e:
            return self._json({"ok": False, "error": f"{str(e)[:1].upper()}{str(e)[1:]}."}, 404)
        except (OSError, P3G.p3d.P3dError) as e:
            return self._json({"ok": False, "error": f"Couldn't read the cutscene's files: {e}"}, 500)
        name = re.sub(r'[^A-Za-z0-9._-]', "_", scene) + ".glb"
        self._send(200, glb, "model/gltf-binary", {"Content-Disposition": f'attachment; filename="{name}"'})

    def _send_city(self, version: str) -> None:
        """The exported city as one .glb (BX.city_one_file), for the portal's own viewer."""
        if version not in GA.LABELS:
            return self._json({"ok": False, "error": "Pick a version."}, 400)
        try:
            one = BX.city_one_file(BLENDER.folder(version), GA.LABELS[version])
        except P3G.ExportError:
            return self._json({"ok": False, "error": "Export the city first: then it can be looked at here."}, 404)
        except (ValueError, KeyError, IndexError, struct.error, OSError) as e:
            return self._json({"ok": False, "error": f"Couldn't put the city's files together: {e}"}, 500)
        self._send_file_ranged(one, "model/gltf-binary")

    def _send_area(self, version: str, key: str) -> None:
        """A whole map area (its shell and detail files) as one .glb."""
        try:
            glb, _report = BX.area_glb(GA.out_dir(GAME_FILES.bin_dir), GAME_FILES.index(), version, key)
        except P3G.ExportError as e:
            return self._json({"ok": False, "error": f"{str(e)[:1].upper()}{str(e)[1:]}."}, 404)
        except (OSError, P3G.p3d.P3dError) as e:
            return self._json({"ok": False, "error": f"Couldn't read the area's files: {e}"}, 500)
        name = re.sub(r'[^A-Za-z0-9._-]', "_", key.rsplit("/", 1)[-1]) + ".glb"
        self._send(200, glb, "model/gltf-binary", {"Content-Disposition": f'attachment; filename="{name}"'})

    def post_game_files_blender(self, body):
        """Every map area of the city as .glb files in extracted/blender/<version>/, and the sky round them;
        optionally at an hour ("hour": 0 to 24, with its fog) and in a weather ("weather": clear or rain). The sea
        comes too (ocean.glb), unless "ocean" is false."""
        try:
            hour = float(body["hour"]) if body.get("hour") not in (None, "") else None
        except (TypeError, ValueError):
            return self._json({"ok": False, "error": "The hour is from 0 to 24."}, 400)
        sea = {"ocean": False} if body.get("ocean") is False else {}
        err = BLENDER.start(str(body.get("version", "")), GAME_FILES.index(), hour, str(body.get("weather") or "clear"),
                            **sea)
        if err:
            return self._json({"ok": False, "error": err}, 409 if "Already" in err or "being" in err else 400)
        self._json(dict(BLENDER.status, ok=True))

    def _local_only(self) -> bool:
        peer = (self.client_address[0] if self.client_address else "").split("%")[0]
        if HOST not in ("127.0.0.1", "localhost", "::1") or peer not in ("127.0.0.1", "::1", "::ffff:127.0.0.1"):
            self._json({"ok": False, "error": "That only works on the computer the portal runs on."}, 403)
            return False
        return True

    def post_game_files_open_in_blender(self, body):
        """Make the scene (a copied file, a map area, or the city exported before) and start the person's own
        Blender with it imported; Blender saves it as a .blend beside the .glb for next time."""
        if not self._local_only():
            return
        version = str(body.get("version", ""))
        if version not in GA.LABELS:
            return self._json({"ok": False, "error": "Pick a version."}, 400)
        cast: list = []
        exe = BX.find_blender(GAME_FILES.bin_dir)
        if exe is None:
            return self._json({"ok": False, "need_blender": True, "error": "Couldn't find Blender on this computer. "
                               "Install it from blender.org, or tell the portal where blender.exe is."}, 404)
        folder = BLENDER.folder(version)
        out = GA.out_dir(GAME_FILES.bin_dir)
        try:
            if body.get("city"):
                files = sorted(folder.glob("*.glb"))
                if not files:
                    return self._json({"ok": False, "error": "Export the city first: then it opens as one scene."}, 404)
                save = folder / f"{GA.LABELS[version]} city.blend"
                # every area in one file: Blender imports it in one go, not one import for every area
                glbs = files
                if not BX.saved_scene(save, files):
                    try:
                        glbs = [BX.city_one_file(folder, GA.LABELS[version])]
                    except (P3G.ExportError, ValueError, KeyError, IndexError, struct.error, OSError):
                        glbs = files                 # a file that won't join: one at a time, as before
            elif body.get("scene"):
                scene = str(body["scene"])
                glb, _r = BX.cutscene_glb(out, GAME_FILES.index(), version, scene)
                cast = list(getattr(_r, "cast", []) or [])
                name = re.sub(r'[^A-Za-z0-9._-]', "_", scene)
                glbs, save = [folder / BX.OPENED / f"{name}.glb"], folder / BX.OPENED / f"{name}.blend"
                glbs[0].parent.mkdir(parents=True, exist_ok=True)
                glbs[0].write_bytes(glb)
                # the scene and the ones joined on after it: each part's lines and sound start when it does
                parts = list(getattr(_r, "parts", []) or []) or [{"name": scene, "start": 0.0}]
                spoken, sounds = [], []
                for part in parts:
                    for cap in BX.cutscene_captions(out, GAME_FILES.index(), version, part["name"]):
                        spoken.append(dict(cap, start=cap["start"] + part["start"], end=cap["end"] + part["start"]))
                    found = BX.cutscene_sounds(out, GAME_FILES.index(), version, part["name"])
                    sounds.append(found[0] if found else None)
                if spoken:                               # the lines spoken in it, as subtitles beside the scene
                    glbs[0].with_suffix(".srt").write_text(BX.CUT.srt(spoken), encoding="utf-8")
                # its sound, beside it: the Blender script puts it in the sequencer, in step with the pictures
                BX.write_sounds(glbs[0], sounds)
            elif body.get("area"):
                key = str(body["area"])
                glb, _r = BX.area_glb(out, GAME_FILES.index(), version, key)
                name = re.sub(r'[^A-Za-z0-9._-]', "_", key.rsplit("/", 1)[-1])
                glbs, save = [folder / BX.OPENED / f"{name}.glb"], folder / BX.OPENED / f"{name}.blend"
                glbs[0].parent.mkdir(parents=True, exist_ok=True)
                glbs[0].write_bytes(glb)
            else:
                game_path = str(body.get("path", ""))
                path = GAME_FILES.file_path(version, game_path)
                if path is None:
                    return self._json({"ok": False, "error": "That file isn't in your copied game files."}, 404)
                glb, _r = BX.model_glb(out, GAME_FILES.index(), version, game_path, path.read_bytes())
                name = re.sub(r'[^A-Za-z0-9._-]', "_", Path(game_path.replace("\\", "/")).stem)
                glbs, save = [folder / BX.OPENED / f"{name}.glb"], folder / BX.OPENED / f"{name}.blend"
                glbs[0].parent.mkdir(parents=True, exist_ok=True)
                glbs[0].write_bytes(glb)
            reopened = bool(body.get("city")) and BX.saved_scene(save, glbs)
            if reopened:                       # the city was brought in and saved before: open that, at once
                BX.open_blend(exe, save)
            else:
                BX.open_in_blender(exe, glbs, save, GA.made_dir(GAME_FILES.bin_dir, BX.OUT_NAME) / "_scripts",
                                   speed_settings()["fps"])
        except P3G.ExportError as e:
            return self._json({"ok": False, "error": f"Nothing to show in Blender: {e}."}, 415)
        except (OSError, P3G.p3d.P3dError) as e:
            return self._json({"ok": False, "error": f"Couldn't open it in Blender: {e}"}, 500)
        one = body.get("city") and len(glbs) == 1 and not reopened
        self._json({"ok": True, "blender": str(exe), "saved": GA._show_path(save), "files": len(glbs),
                    "reopened": reopened, **({"one_file": GA._show_path(glbs[0])} if one else {}),
                    # a cutscene's people: who is in it, and whose face moves (the game gives extras no face animation)
                    **({"people": [c["name"] for c in cast if c.get("model")],
                        "faces": [c["name"] for c in cast if c.get("face") == "moves"]} if cast else {})})

    def post_game_files_movie(self, body):
        """Start making a movie into a video the browser plays (once; it is kept)."""
        if not self._local_only():
            return
        path = GAME_FILES.file_path(str(body.get("version", "")), str(body.get("path", "")))
        if path is None:
            return self._json({"ok": False, "error": "That file isn't in your copied game files."}, 404)
        st = MOVIES_JOB.start(path)
        self._json(dict(st, ok=st.get("state") != "error"), 200 if st.get("state") != "error" else 424)

    def post_game_files_textures(self, body):
        """Every texture as a .png, into extracted/textures/ (PC first; see portal/tools/textures.py)."""
        sources, _notes = GAME_FILES.sources()
        err = TEXTURE_JOB.start(GAME_FILES.index(), sources)
        if err:
            return self._json({"ok": False, "error": err}, 409 if "Already" in err or "being" in err else 400)
        self._json(dict(TEXTURE_JOB.status, ok=True))

    def post_game_files_speed(self, body):
        st = speed_settings()
        for k, field in (("cores", "use_cores"), ("gpu", "use_gpu"), ("xbox_look", "xbox_look")):
            if isinstance(body.get(field), bool):
                st[k] = body[field]
        if body.get("fps") in BX.FRAME_RATES:
            st["fps"] = body["fps"]
        if "city_hour" in body and (body["city_hour"] in (None, "") or _an_hour(body["city_hour"])):
            st["city_hour"] = body["city_hour"] if _an_hour(body["city_hour"]) else None     # None: as stored
        if body.get("city_weather") in P3G.WEATHERS:
            st["city_weather"] = body["city_weather"]
        try:
            SPEED_FILE.parent.mkdir(parents=True, exist_ok=True)
            SPEED_FILE.write_text(json.dumps(st), encoding="utf-8")
        except OSError as e:
            return self._json({"ok": False, "error": f"Couldn't keep the setting: {e}"}, 500)
        apply_texture_look(st["xbox_look"])
        self._json({"ok": True, "use_cores": st["cores"], "use_gpu": st["gpu"], "xbox_look": st["xbox_look"],
                    "fps": st["fps"], "city_hour": st["city_hour"], "city_weather": st["city_weather"]})

    def post_game_files_textures_stop(self, body):
        TEXTURE_JOB.stop()
        self._json({"ok": True})

    def post_game_files_ffmpeg_path(self, body):
        if not self._local_only():
            return
        err = MOVIES.remember_ffmpeg(GAME_FILES.bin_dir, str(body.get("path", "")))
        if err:
            return self._json({"ok": False, "error": err}, 400)
        self._json({"ok": True})

    def post_game_files_ffmpeg_install(self, body):
        if not self._local_only():
            return
        if MOVIES.find_ffmpeg(GAME_FILES.bin_dir):
            return self._json({"ok": True, "message": "FFmpeg is already installed. Press Try again."})
        ok, message = MOVIES.install_ffmpeg()
        self._json({"ok": ok, "message": message, "error": "" if ok else message}, 200 if ok else 400)

    def post_game_files_blender_path(self, body):
        if not self._local_only():
            return
        err = BX.remember_blender(GAME_FILES.bin_dir, str(body.get("path", "")))
        if err:
            return self._json({"ok": False, "error": err}, 400)
        self._json({"ok": True, "path": str(BX.find_blender(GAME_FILES.bin_dir) or "")})

    def post_game_files_blender_stop(self, body):
        BLENDER.stop()
        self._json({"ok": True})

    def post_game_files_start(self, body):
        versions = body.get("versions")
        if not isinstance(versions, list) or not all(isinstance(v, str) for v in versions):
            return self._json({"ok": False, "error": "Pick at least one version."}, 400)
        err = GAME_FILES.start(versions, str(body.get("mode", "")), str(body.get("folders") or "game"),
                               check=bool(body.get("check")))
        if err:
            return self._json({"ok": False, "error": err, "up_to_date": err.startswith("Already copied")},
                              409 if "Already" in err or "being" in err else 400)
        self._json({"ok": True, "status": dict(GAME_FILES.status)})

    def post_game_files_stop(self, body):
        GAME_FILES.stop()
        self._json({"ok": True})

    def post_game_files_open(self, body):
        if HOST not in ("127.0.0.1", "localhost", "::1"):
            return self._json({"ok": False, "error": "Folders can only be opened when the portal runs on this computer."}, 403)
        which = str(body.get("folder", ""))
        if which.startswith("blender:"):
            folder = BLENDER.folder(which[8:])
            folder = folder if folder.is_dir() else None
        elif which == "textures":
            folder = TEXTURE_JOB.folder() if TEXTURE_JOB.folder().is_dir() else None
        else:
            folder = GAME_FILES.folder_for(which)
        if folder is None:
            return self._json({"ok": False, "error": "That folder isn't there yet."}, 404)
        try:
            GA.open_folder(folder)
        except OSError as e:
            return self._json({"ok": False, "error": f"Couldn't open the folder: {e}"}, 500)
        self._json({"ok": True, "folder": GA._show_path(folder)})

    def post_update(self, body):
        """Check GitHub now ({"check": true}), or update from it. Anyone at this computer may: it is what
        `git pull` does, and nothing saved here is lost (portal/tools/self_update.py)."""
        if body.get("check"):
            check_for_update()
            return self._json(dict(update_summary(), ok=True))
        if UPDATE.get("restart"):
            return self._json(dict(update_summary(), ok=False, message=RESTART_FIRST))
        res = apply_update()
        self._json(dict(update_summary(), ok=bool(res.get("ok")), updated=bool(res.get("updated")),
                        message=str(res.get("message", "")), conflicts=len(res.get("conflicts") or []),
                        backup=bool(res.get("backup"))))

    def post_import(self, body):
        user = self._auth(body)
        if not user:
            return
        if user not in MAINTAINERS:
            return self._json({"ok": False, "error": "Only maintainers can import submissions."}, 403)
        bundle = body.get("bundle")
        # descriptions and names are text: only matches and revisions are compiled, so only they need the compiler
        to_compile = isinstance(bundle, dict) and any(isinstance(bundle.get(k), dict) and bundle.get(k)
                                                      for k in ("entries", "revisions"))
        if to_compile and not MV.find_msvc71_bin():
            return self._json({"ok": False, "error": NO_COMPILER_HELP})
        if IMPORT_STATUS.get("running") or GH_IMPORT.get("running"):
            return self._json({"ok": False, "error": "A submission is already being imported."}, 409)
        if UPDATE.get("running"):
            return self._json({"ok": False, "error": "The portal is updating from GitHub. Import when the update "
                                                     "has finished."}, 409)
        n = len(bundle.get("entries") or {}) if isinstance(bundle, dict) and isinstance(bundle.get("entries"), dict) else 0
        IMPORT_STATUS.clear()
        IMPORT_STATUS.update(running=True, total=n, done=0, added=0, already=0, failed=[], error="")
        threading.Thread(target=import_submission, args=(bundle, user), name="import", daemon=True).start()
        self._json({"ok": True, "started": True, "total": n})

    def post_github_import(self, body):
        """Import every submission waiting in the GitHub issues (maintainers; the signed-in page sends the
        handle and PIN it already has, so nothing is typed again)."""
        user = self._auth(body)
        if not user:
            return
        if user not in MAINTAINERS:
            return self._json({"ok": False, "error": "Only maintainers can import submissions."}, 403)
        res = start_github_import(user, report=body.get("report") is True)
        self._json(res, 200 if res.get("ok") else 409)

    def post_upload(self, body):
        from cso_dso_dtr_decompiler import verify_and_decompile_cso_dso, verify_and_decompile_dtr
        name = os.path.basename((body.get("filename") or "").strip())
        ext = Path(name).suffix.lower()
        if not name or ext not in (".cso", ".dso", ".dtr"):
            return self._json({"ok": False, "error": "Only .cso, .dso and .dtr files are supported."})
        try:
            raw = bytes.fromhex(body.get("hex_data") or "")
        except ValueError:
            return self._json({"ok": False, "error": "File data was not valid hex."}, 400)
        res = verify_and_decompile_dtr(raw, name) if ext == ".dtr" else verify_and_decompile_cso_dso(raw, name)
        if not res.get("ok"):
            return self._json({"ok": False, "error": f"Could not parse {name}: {res.get('error')}"})
        (SCRIPTS_DIR / "uploads").mkdir(parents=True, exist_ok=True)
        (SCRIPTS_DIR / "uploads" / name).write_bytes(raw)
        self._json(script_list_payload("uploads/" + name))


# =========================================================================== #
# Startup
# =========================================================================== #

def main() -> None:
    try:
        import capstone  # noqa: F401
    except ImportError:
        sys.exit("Capstone is required (function sizes, disassembly, address checks): pip install -r portal/requirements.txt")
    _migrate_legacy_auth()
    finish_pending_restore()
    load_registry()
    GA.move_made(BASE_DIR / "binaries")
    if not GF.startup(BASE_DIR / "binaries"):
        GF.pc_help(BASE_DIR / "binaries")
    try:
        ES.auto_extract(BASE_DIR / "binaries")          # the game's scripts, for the Game Scripts tab
    except Exception as e:  # noqa: BLE001 - the scripts are a bonus; never stop the portal over them
        print(f"[!] Could not copy the game's scripts out: {e}")
    load_tasks()
    regenerate_after_update()
    if not MV.find_msvc71_bin():
        print("[!] The 2003 compiler is not installed yet. You can still browse functions and use decomp.me;")
        print("    to verify here, put VCToolkitSetup.exe in the project folder and run, from that folder:")
        print("    python portal/scripts/setup_msvc71.py VCToolkitSetup.exe")
    p = progress()
    url = f"http://{'localhost' if HOST in ('127.0.0.1', '0.0.0.0') else HOST}:{PORT}"
    print("=" * 78)
    print(" SCARFACE: THE WORLD IS YOURS — MATCHING DECOMP PORTAL")
    print("=" * 78)
    print(f"  URL        : {url}")
    print(f"  Compiler   : {p['compiler']}")
    print(f"  Verified   : {p['matched_functions']:,} functions (PC {p['by_binary']['pc']:,}, Xbox {p['by_binary']['xbox']:,})")
    print(f"  Work queue : {sum(1 for t in ALL_TASKS if t['status'] != 'VERIFIED' and in_default_queue(t)):,} functions")
    if p.get("no_game"):
        print("  NO GAME YET: put the US Xbox disc image (.iso, .zip or .7z) in the binaries folder and start the")
        print("               portal again. Until then there is nothing to work on (docs/GAME_VERSIONS.md).")
    print(f"  Look-alikes: {len(GROUPS):,} groups; a match in one is tried on the rest of its group")
    if any(t["bin"] == "proto" for t in ALL_TASKS):
        pp = p["prototype"]
        print(f"  Prototype  : {pp['matched']:,} / {pp['total']:,} (April 2006 Xbox build, unreleased code; counted on its own)")
        same = sum(1 for t in ALL_TASKS if t.get("in_retail") == "code")
        older = sum(1 for t in ALL_TASKS if t.get("in_retail") == "method")
        if same or older:
            print(f"               {same:,} are the same code as retail (matched along with it) and {older:,} are older")
            print("               versions of retail functions; both are left out of the work queue")
    print(f"  Maintainers: {', '.join(sorted(MAINTAINERS))}")
    print("=" * 78)
    for b, problem in BINARY_PROBLEMS.items():
        print(f"[!] NOT USED: {problem}")
    if not (BASE_DIR / ".git").exists():
        print("[!] This folder was downloaded as a ZIP, not with git clone. Don't update it with a new ZIP: that")
        print("    would replace your verified functions. Connect it to Git once (docs/CONTRIBUTING.md,")
        print('    "Downloaded the ZIP?"), then update with: git pull')
    # Check the game's scripts in the background: the portal is usable meanwhile.
    def scripts_at_start() -> None:
        check_scripts()
        build_script_texts()                     # so the first search inside the scripts doesn't wait
    threading.Thread(target=scripts_at_start, name="script-check", daemon=True).start()
    n = catch_up_lookalikes()
    if n:
        print(f"[*] Trying earlier matches on {n:,} look-alike(s) in the background (for example the prototype's")
        print("    copies of retail code); they are recorded as they match.")
    if os.environ.get("SCARFACE_NO_BROWSER") != "1":
        if os.name == "nt":
            subprocess.Popen(["cmd", "/c", "start", url])
        else:
            import webbrowser
            threading.Timer(1.0, lambda: webbrowser.open(url)).start()
    if not SU.disabled() and (BASE_DIR / ".git").exists():
        threading.Thread(target=_update_checker, name="update-check", daemon=True).start()
    if CLAIMS.enabled():
        print(f"  Shared claims: {CLAIMS.url()} (checked before every claim)")
        CLAIMS.start_polling()
    ThreadingHTTPServer((HOST, PORT), Handler).serve_forever()


if __name__ == "__main__":
    main()
