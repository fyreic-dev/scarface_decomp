"""Real portal account decisions with isolated files and a fake shared service."""
import importlib
from types import SimpleNamespace
from unittest.mock import Mock

import pytest
from conftest import PORTAL


@pytest.fixture
def app(tmp_path, monkeypatch):
    monkeypatch.syspath_prepend(str(PORTAL))
    s = importlib.import_module("decomp_portal_server")
    monkeypatch.setenv("SCARFACE_CLAIMS_URL", "https://identity.test")
    monkeypatch.setattr(s, "AUTH_JSON", tmp_path / "local.json")
    monkeypatch.setattr(s, "LEGACY_AUTH_JSON", tmp_path / "old.json")
    monkeypatch.setattr(s, "_FAILS", {})
    monkeypatch.setattr(s, "_PROVEN_NAMES", {})
    monkeypatch.setattr(s, "MAINTAINERS", {s.FOUNDER})
    monkeypatch.setattr(s, "REGISTRY", {"entries": {"old": {"verified_by": "Prior Name"}}})
    claims = s.CLAIMS_CLIENT.Claims(tmp_path / "config", tmp_path / "keys")
    monkeypatch.setattr(s, "CLAIMS", claims)
    account = {s.FOUNDER: claims.secret_from_pin(s.FOUNDER, "test-passphrase")}

    def service(method, path, body):
        assert method == "POST" and path == "/v1/identity" and "pin" not in body
        name = body["name"]
        if body["register"]:
            account.setdefault(name, body["secret"])
        if account.get(name) == body["secret"]:
            return 200, {"ok": True, "name": name}
        return 403, {"ok": False, "error": "Name taken"}

    claims._call = Mock(side_effect=service)
    return s


def login(app, name, pin, **extra):
    h = SimpleNamespace(_json=Mock())
    app.Handler.post_login(h, dict(user=name, pin=pin, **extra))
    return h._json.call_args.args


def test_only_configured_owner_with_the_registered_key_gets_owner_tools(app, monkeypatch):
    assert login(app, app.FOUNDER, "wrong-passphrase", confirm_new=True)[1] == 403
    assert not app.AUTH_JSON.exists() and not app.CLAIMS.secrets_file.exists()
    assert login(app, app.FOUNDER, "test-passphrase")[0]["role"] == "owner"
    assert not app.CLAIMS._call.call_args.args[2]["register"]
    assert login(app, app.FOUNDER, "wrong-passphrase")[1] == 403
    monkeypatch.setattr(app, "MAINTAINERS", set())
    assert "role" not in login(app, app.FOUNDER, "test-passphrase")[0]
    assert login(app, "Prior Name", "test-passphrase", confirm_new=True)[1] == 403
    assert not app.CLAIMS._call.call_args.args[2]["register"]


def test_renaming_local_accounts_cannot_borrow_the_last_claim_key(app):
    assert login(app, "Alice", "example-original")[1] == 200
    app.AUTH_JSON.rename(app.AUTH_JSON.with_suffix(".backup"))
    assert login(app, "Alice", "example-different")[1] == 403
    assert not app.AUTH_JSON.exists()
    assert login(app, "Alice", "example-original")[1] == 200
    assert login(app, "A LICE", "example-original", confirm_new=True)[1] == 403


def test_offline_or_malformed_reply_cannot_create_a_name(app):
    for error in [TimeoutError(), (404, {}), (200, {}), (200, {"ok": True, "name": "Other"})]:
        app.CLAIMS._call.side_effect = [error]
        assert login(app, "Visitor", "test-passphrase")[1] == 403
        assert not app.AUTH_JSON.exists()


def test_restore_cannot_register_and_direct_api_cannot_skip_proof(app):
    assert login(app, "Visitor", "test-passphrase", resume=True)[1] == 403
    h = app.Handler.__new__(app.Handler)
    h._json = Mock()
    for h.path in ["/api/github-submissions", "/api/import-status"]:
        for name in ["Alice", app.FOUNDER]:
            h.post_owner_status({"user": name, "pin": "a-wrong-passphrase", "role": "owner"})
            assert h._json.call_args.args[1] == 403
    assert app.FOUNDER not in app.read_json(app.AUTH_JSON, {})


def test_existing_legacy_key_requires_a_valid_local_pin(app):
    app.write_json(app.AUTH_JSON, {app.FOUNDER: app._make_token("local-test-only")})
    app.CLAIMS.keep_secret(app.FOUNDER, app.CLAIMS.secret_from_pin(app.FOUNDER, "test-passphrase"))
    assert login(app, app.FOUNDER, "wrong-pin")[1] == 403
    assert not app.CLAIMS._call.called
    assert login(app, app.FOUNDER, "local-test-only")[0]["role"] == "owner"
    assert app.CLAIMS._call.call_count == 2


def test_offline_mode_never_grants_elevated_access(app, monkeypatch):
    monkeypatch.setenv("SCARFACE_CLAIMS_URL", "off")
    monkeypatch.setattr(app, "MAINTAINERS", {app.FOUNDER, "Maint"})
    for name in (app.FOUNDER, "Maint", "Prior Name"):
        assert login(app, name, "test-passphrase", confirm_new=True)[1] == 403
    assert not app.AUTH_JSON.exists()
