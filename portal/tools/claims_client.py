"""
The portal's side of the shared claim list (services/claims): every contributor's portal checks it before
claiming a function, so two people, or two AI agents, don't work on the same one.

The address is in portal/claims_service.json ({"url": "https://..."}), or SCARFACE_CLAIMS_URL overrides it.
With no address, or when the service can't be reached, the portal works on its own as before: a claim is
never refused because the shared list is down.

Each portal proves who it claims for with a secret made from the person's name and portal PIN (PBKDF2, so
the PIN itself is never sent and can't be read back from it): the same person has the same secret on every
computer. The last secret that worked for a name is kept in portal/private/claims_secret.json (gitignored) and
tried when the PIN-made one is turned down: a name first used before secrets came from the PIN, or a PIN that
has been changed since, keeps working on that computer.

Standard library only.
"""

from __future__ import annotations

import hashlib
import json
import os
import secrets
import threading
import time
import urllib.error
import urllib.request
from pathlib import Path
from typing import Dict, Optional, Tuple

TIMEOUT = 6                      # seconds: a slow shared list must not hold up the person's claim for long
POLL_SECONDS = 60


class Claims:
    def __init__(self, config: Path, secrets_file: Path):
        self.config = config
        self.secrets_file = secrets_file
        self.lock = threading.Lock()
        self.remote: Dict[str, Tuple[str, int]] = {}      # id -> (name, expires_at), from the last poll
        self.skew = 0                                     # service clock minus ours
        self.last_poll = 0.0
        self.last_error = ""
        self._poller: Optional[threading.Thread] = None

    # -- set-up ------------------------------------------------------------------------------------------
    def url(self) -> str:
        env = os.environ.get("SCARFACE_CLAIMS_URL", "").strip()
        if env.lower() == "off":                         # tests, and anyone who wants to work on their own
            return ""
        if env:
            return env.rstrip("/")
        try:
            u = json.loads(self.config.read_text(encoding="utf-8")).get("url") or ""
        except (OSError, ValueError, AttributeError):
            u = ""
        return str(u).strip().rstrip("/")

    def enabled(self) -> bool:
        return bool(self.url())

    @staticmethod
    def secret_from_pin(name: str, pin: str) -> str:
        """The same on every computer for the same name and PIN; the PIN can't be read back from it."""
        salt = ("scarface-claims/v1/" + name.strip().casefold()).encode()
        return hashlib.pbkdf2_hmac("sha256", pin.encode(), salt, 100_000).hex()

    def _book(self) -> dict:
        try:
            book = json.loads(self.secrets_file.read_text(encoding="utf-8"))
            return book if isinstance(book, dict) else {}
        except (OSError, ValueError):
            return {}

    def kept_secret(self, name: str) -> str:
        s = self._book().get(name)
        return s if isinstance(s, str) and len(s) >= 24 else ""

    def keep_secret(self, name: str, secret: str) -> None:
        with self.lock:
            book = self._book()
            if book.get(name) == secret:
                return
            book[name] = secret
            self.secrets_file.parent.mkdir(parents=True, exist_ok=True)
            tmp = self.secrets_file.with_suffix(".tmp")
            tmp.write_text(json.dumps(book, indent=2), encoding="utf-8")
            os.replace(tmp, self.secrets_file)

    def secrets_for(self, name: str, pin: str = "") -> list:
        """The secrets to try, in order: the one made from the PIN, then the one that last worked here."""
        out = [self.secret_from_pin(name, pin)] if pin else []
        kept = self.kept_secret(name)
        if kept and kept not in out:
            out.append(kept)
        if not out:                                      # no PIN given and nothing kept: a secret for this computer
            out.append(secrets.token_urlsafe(32))
            self.keep_secret(name, out[0])
        return out

    def secret_for(self, name: str, pin: str = "") -> str:
        """The secret a claim of this name was made with: the one kept after the last success, else the PIN's."""
        return self.kept_secret(name) or self.secrets_for(name, pin)[0]

    # -- requests ----------------------------------------------------------------------------------------
    def identify(self, name: str, pin: str, *, register: bool, local_verified: bool) -> Tuple[bool, str]:
        """Prove the shared name before saving any local account. Never trust a cached key on its own."""
        unavailable = "Cannot check the shared name list. Check your connection and try again."
        candidates = [self.secret_from_pin(name, pin)]
        if local_verified:
            legacy = self.kept_secret(name)
            if legacy and legacy not in candidates:
                candidates.append(legacy)
        for key in candidates:
            try:
                code, reply = self._call("POST", "/v1/identity", {
                    "name": name, "secret": key, "register": register,
                })
            except (OSError, ValueError):
                return False, unavailable
            if not isinstance(reply, dict):
                return False, unavailable
            if code == 200 and reply.get("ok") is True and reply.get("name") == name:
                self.keep_secret(name, key)
                return True, ""
            if code != 403:
                return False, unavailable
        return False, str(reply.get("error") or "That name is already in use. Check your PIN.")

    def _call(self, method: str, path: str, body: Optional[dict] = None) -> Tuple[int, dict]:
        data = json.dumps(body).encode() if body is not None else None
        req = urllib.request.Request(self.url() + path, data=data, method=method,
                                     headers={"Content-Type": "application/json", "User-Agent": "scarface-portal"})
        try:
            with urllib.request.urlopen(req, timeout=TIMEOUT) as r:
                return r.status, json.loads(r.read() or b"{}")
        except urllib.error.HTTPError as e:
            try:
                return e.code, json.loads(e.read() or b"{}")
            except ValueError:
                return e.code, {}

    def claim(self, task_id: str, name: str, minutes: int, pin: str = "") -> Tuple[str, dict]:
        """("ok" | "taken" | "refused" | "offline" | "off", the service's answer)."""
        if not self.enabled():
            return "off", {}
        code, out = 0, {}
        for secret in self.secrets_for(name, pin):
            try:
                code, out = self._call("POST", "/v1/claim", {"id": task_id, "name": name, "secret": secret,
                                                             "minutes": int(minutes)})
            except (OSError, ValueError) as e:
                self.last_error = str(e)
                return "offline", {}
            if code != 403:                              # 403: not this name's secret; try the next one
                if code == 200 and out.get("ok"):
                    self.keep_secret(name, secret)
                break
        if code == 200 and out.get("ok"):
            self._note(task_id, name, int(out.get("expires_at") or 0), out.get("now"))
            return "ok", out
        if code == 409:
            if out.get("holder"):
                self._note(task_id, str(out["holder"]), int(out.get("expires_at") or 0), out.get("now"))
            return "taken", out
        if code in (400, 403, 429):
            return "refused", out
        self.last_error = f"HTTP {code}"
        return "offline", out

    def release(self, task_id: str, name: str, pin: str = "") -> None:
        """Give a claim back, in the background: the person never waits on it."""
        if not self.enabled():
            return
        with self.lock:
            held = self.remote.get(task_id)
            if held and held[0] == name:
                self.remote.pop(task_id, None)

        def go():
            try:
                self._call("POST", "/v1/release", {"id": task_id, "name": name, "secret": self.secret_for(name, pin)})
            except (OSError, ValueError) as e:
                self.last_error = str(e)
        threading.Thread(target=go, daemon=True).start()

    def poll(self) -> bool:
        if not self.enabled():
            return False
        try:
            code, out = self._call("GET", "/v1/claims")
        except (OSError, ValueError) as e:
            self.last_error = str(e)
            return False
        if code != 200 or not isinstance(out.get("claims"), list):
            self.last_error = f"HTTP {code}"
            return False
        now_s = int(out.get("now") or time.time())
        fresh = {}
        for c in out["claims"]:
            try:
                fresh[str(c["id"])] = (str(c["name"]), int(c["expires_at"]))
            except (KeyError, TypeError, ValueError):
                continue
        with self.lock:
            self.remote = fresh
            self.skew = now_s - int(time.time())
            self.last_poll = time.time()
            self.last_error = ""
        return True

    def _note(self, task_id: str, name: str, expires_at: int, service_now) -> None:
        with self.lock:
            if service_now:
                self.skew = int(service_now) - int(time.time())
            self.remote[task_id] = (name, expires_at)

    def start_polling(self) -> None:
        if self._poller or not self.enabled():
            return

        def loop():
            while True:
                self.poll()
                time.sleep(POLL_SECONDS)
        self._poller = threading.Thread(target=loop, daemon=True, name="claims-poll")
        self._poller.start()

    # -- what the queue shows ------------------------------------------------------------------------------
    def holder(self, task_id: str) -> Optional[Tuple[str, int]]:
        """(name, seconds left) of a live claim on the shared list, by our clock, or None."""
        with self.lock:
            held = self.remote.get(task_id)
            skew = self.skew
        if not held:
            return None
        left = held[1] - (int(time.time()) + skew)
        return (held[0], left) if left > 0 else None

    def status(self) -> dict:
        with self.lock:
            return {"enabled": self.enabled(), "url": self.url(), "claims": len(self.remote),
                    "last_poll": int(self.last_poll), "error": self.last_error}
