"""
End-to-end tests for portal/website_kit/index.html against portal/tools/mock_portal_api.py, in headless Chrome.
Run:  python3 -m pytest -q portal/tests/test_frontend_e2e.py
"""
import json
import os
import sys
import threading
import time
import urllib.request
from http.server import ThreadingHTTPServer
from urllib.parse import parse_qs, urlsplit

import pytest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))
import mock_portal_api as mock  # noqa: E402
from conftest import launch_chromium  # noqa: E402

playwright = pytest.importorskip("playwright.sync_api")

PORT = 8799
BASE = f"http://127.0.0.1:{PORT}/"


@pytest.fixture(scope="module")
def server():
    srv = ThreadingHTTPServer(("127.0.0.1", PORT), mock.Handler)
    th = threading.Thread(target=srv.serve_forever, daemon=True)
    th.start()
    yield
    srv.shutdown()


GF_FLAGS = ("gf_missing", "gf_interrupted", "no_blender", "no_ffmpeg", "model_error", "partial_city", "cant_show", "bad_glb",
            "porting", "no_fog", "update", "gh_waiting", "gh_token", "gh_rejected")


def reset(lease_sec=900, no_login=False, legacy_claim=False, dme_browser_fail=False, **delays):
    flags = {k: delays.pop(k) for k in GF_FLAGS if k in delays}
    payload = {"delays": {"verify": 0.15, "ai": 0.25, "fast": 0.05, **delays}, "lease_sec": lease_sec,
               "no_login": no_login, "legacy_claim": legacy_claim, "dme_browser_fail": dme_browser_fail, **flags}
    req = urllib.request.Request(BASE + "__reset", data=json.dumps(payload).encode(),
                                 headers={"Content-Type": "application/json"}, method="POST")
    urllib.request.urlopen(req).read()


def calls(path=None):
    data = json.loads(urllib.request.urlopen(BASE + "__calls").read())
    return [c for c in data if path is None or c[0] == path]


def wait_for_calls(path, timeout=5.0):
    """The calls to path, waiting up to timeout seconds for the first: for requests the browser makes on its own
    time, such as an <audio> element fetching its sound after it appears."""
    end = time.monotonic() + timeout
    while True:
        found = calls(path)
        if found or time.monotonic() > end:
            return found
        time.sleep(0.05)


@pytest.fixture(scope="module")
def browser(server):
    with playwright.sync_playwright() as p:
        b = launch_chromium(p)
        yield b
        b.close()


@pytest.fixture
def page(browser):
    reset()
    ctx = browser.new_context(viewport={"width": 1440, "height": 1000}, bypass_csp=True)   # see test_page_runs_under_its_policy
    # No internet in CI: block Google Fonts so failures don't pollute the console.
    ctx.route("https://fonts.googleapis.com/**", lambda r: r.abort())
    ctx.route("https://fonts.gstatic.com/**", lambda r: r.abort())
    pg = ctx.new_page()
    errors = []
    pg.on("pageerror", lambda e: errors.append(str(e)))
    pg.on("console", lambda m: errors.append(m.text) if m.type == "error" and "fonts.g" not in m.text and "ERR_FAILED" not in m.text and "Failed to load resource" not in m.text else None)
    pg.errors = errors
    pg.goto(BASE + "#workbench")
    pg.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    wait_until_loaded(pg)
    yield pg
    assert not errors, errors
    ctx.close()


def wait_until_loaded(pg):
    """The startup screen covers the page (and makes it inert) until the first data is in."""
    pg.wait_for_function("!document.querySelector('.app-shell').hasAttribute('inert')")


def fresh_page(browser, viewport=None):
    ctx = browser.new_context(viewport=viewport or {"width": 1440, "height": 1000}, bypass_csp=True)
    ctx.route("https://fonts.googleapis.com/**", lambda r: r.abort())
    ctx.route("https://fonts.gstatic.com/**", lambda r: r.abort())
    pg = ctx.new_page()
    pg.errors = []
    pg.on("pageerror", lambda e: pg.errors.append(str(e)))
    return ctx, pg


def sign_in(pg, user="Tester", pin="1234"):
    pg.fill("#contrib-name", user)
    pg.fill("#contrib-pin", pin)
    pg.click("#auth-form-row button[type=submit]")
    pg.wait_for_selector("#auth-signed-in-row", state="visible")


def status(pg):
    return pg.text_content("#verify-status")


# --------------------------------------------------------------------------- #

def test_boot_header_and_links(page):
    assert "PORTAL ONLINE" in page.text_content("#server-status")
    assert page.text_content("#top-verified-value").startswith("0 / 200")
    page.wait_for_function("document.querySelector('a[data-repo-link]').href.includes('example-org')")
    hrefs = page.eval_on_selector_all("a[href]", "els => els.map(e => e.getAttribute('href'))")
    assert all(not h.startswith("[") for h in hrefs), hrefs
    assert any(h == "https://github.com/example-org/scarface_decomp" for h in hrefs)   # from /api/state repo_url
    assert any(h == "https://github.com/example-org/scarface_decomp/tree/main/reconstructed_src" for h in hrefs)
    icon = page.get_attribute("link[rel=icon]", "href")
    assert "xmlns='http://www.w3.org/2000/svg'" in icon
    assert page.text_content("#cnt-t1") == "50"


def test_no_founder_default_and_signin_required(page):
    assert page.input_value("#contrib-name") == ""
    assert page.is_enabled("#btn-step1-claim")
    page.click("#btn-step1-claim")
    assert "Sign in" in status(page)
    assert not calls("/api/claim")


def test_pin_never_in_localstorage(page):
    sign_in(page)
    ls = page.evaluate("JSON.stringify(localStorage)")
    ss = page.evaluate("JSON.stringify(sessionStorage)")
    assert "1234" not in ls
    assert "1234" in ss
    assert page.text_content("#auth-user-label") == "Tester"


def test_claim_keeps_editor_edits(page):
    sign_in(page)
    page.fill("#wb-editor", "// my own work\nint keep_me = 1;")
    page.click("#btn-step1-claim")
    page.wait_for_function("document.getElementById('btn-step1-claim').textContent.includes('Claimed by You')")
    assert "keep_me" in page.input_value("#wb-editor")
    assert page.is_enabled("#btn-step3-verify")


def test_verify_partial_and_compile_error(page):
    sign_in(page)
    page.click("#btn-step1-claim")
    page.wait_for_function("document.getElementById('btn-step1-claim').textContent.includes('Claimed by You')")
    page.fill("#wb-editor", "void f() { COMPILE_ERROR }")
    page.click("#btn-step3-verify")
    page.wait_for_selector("#compiler-err", state="visible")
    assert "C2143" in page.text_content("#compiler-err")
    page.fill("#wb-editor", "void f() { int a; }")
    page.click("#btn-step3-verify")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('bytes matched')")
    assert page.is_visible("#diff-panel")
    assert "mismatch" in page.text_content("#wb-diff-summary")


def test_exact_match_promotes(page):
    sign_in(page)
    page.click("#btn-step1-claim")
    page.wait_for_function("document.getElementById('btn-step1-claim').textContent.includes('Claimed by You')")
    page.fill("#wb-editor", "void f() { /* MATCH_ALL */ }")
    page.focus("#wb-editor")
    page.keyboard.press("Control+Enter")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('VERIFIED')")
    page.wait_for_function("document.getElementById('top-verified-value').textContent.startsWith('1 / 200')")
    assert "VERIFIED" in page.text_content(".queue-item.selected .status-pill")
    # top contributors are ranked by bytes matched; the number of functions shows on hover
    row = "#dashboard-leaderboard-preview .board-row .count"
    page.wait_for_function(f"(document.querySelector('{row}') || {{}}).textContent?.endsWith(' Bytes')")
    assert page.get_attribute(row, "title") == "1 function"


def test_what_it_does(page):
    """A one-line plain-English description goes with the match, and a rebuilt function's can be changed."""
    sign_in(page)
    page.click("#btn-step1-claim")
    page.wait_for_function("document.getElementById('btn-step1-claim').textContent.includes('Claimed by You')")
    assert page.is_hidden("#wb-what-save") and "when it verifies" in page.text_content("#wb-what-note")
    page.click("#wb-what-open")                                         # optional until the function matches
    page.fill("#wb-what", "  Turns the   headlights on ")
    page.fill("#wb-editor", "void f() { /* MATCH_ALL */ }")
    page.click("#btn-step3-verify")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('VERIFIED')")
    assert [c for c in calls("/api/verify")][-1][1]["what"] == "Turns the   headlights on"
    page.wait_for_function("document.getElementById('wb-what-note').textContent.startsWith('Written by Tester')")
    assert page.input_value("#wb-what") == "Turns the headlights on"
    assert page.is_visible("#wb-what-save") and page.is_disabled("#wb-what-save")
    page.fill("#wb-what", "Turns the car's headlights on or off")
    assert page.is_enabled("#wb-what-save")
    page.click("#wb-what-save")
    page.wait_for_function("document.getElementById('verify-status').textContent.startsWith('Saved.')")
    assert calls("/api/describe")[-1][1]["what"] == "Turns the car's headlights on or off"
    assert page.is_disabled("#wb-what-save")


def test_switching_with_unsaved_edits_asks_first(page):
    page.fill("#wb-editor", "// unsaved")
    first_title = page.text_content("#wb-title")
    msgs = []
    page.once("dialog", lambda d: (msgs.append(d.message), d.dismiss()))
    page.click(".queue-item:nth-child(2)")
    page.wait_for_timeout(300)
    assert msgs and "unsaved" in msgs[0]
    assert page.text_content("#wb-title") == first_title
    assert page.input_value("#wb-editor") == "// unsaved"
    page.once("dialog", lambda d: d.accept())
    page.click(".queue-item:nth-child(2)")
    page.wait_for_function("!document.getElementById('wb-title').textContent.includes('Func0000')")


def test_paging_does_not_replace_loaded_function(page):
    page.fill("#wb-editor", "// work in progress")
    title = page.text_content("#wb-title")
    page.click("#btn-next-page")
    page.wait_for_function("document.getElementById('page-info').textContent.startsWith('Page 2')")
    page.wait_for_timeout(200)
    assert page.text_content("#wb-title") == title
    assert page.input_value("#wb-editor") == "// work in progress"


def test_search_is_debounced_and_ordered(page):
    before = len(calls("/api/queue"))
    page.click("#search-filter")
    page.keyboard.type("EasyFunc000", delay=20)
    page.wait_for_function("document.getElementById('queue-count').textContent === '4'")
    after = len(calls("/api/queue"))
    assert after - before <= 2, after - before
    syms = page.eval_on_selector_all(".q-sym-text", "els => els.map(e => e.textContent)")
    assert syms and all("EasyFunc000" in s for s in syms)


def test_ai_run_then_stop_mid_flight(page):
    reset(ai=1.5)
    page.reload()
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    sign_in(page)
    page.fill("#ai-key", "test-key")
    # pick a Hard function so the AI keeps going
    page.fill("#search-filter", "HardFunc0001")
    page.wait_for_function("document.getElementById('queue-count').textContent === '1'")
    page.once("dialog", lambda d: d.accept())
    page.click(".queue-item")
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('HardFunc0001')")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('btn-step2-ai').textContent.includes('AI Attempt')")
    page.click("#btn-step4-cancel")      # Stop & Save Now
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('Released claim')")
    assert page.is_enabled("#btn-step1-claim")
    assert "ai attempt" not in page.input_value("#wb-editor")   # no half-tested candidate left behind
    time.sleep(1.6)                      # let the aborted AI request's server side finish
    assert "Released claim" in status(page)
    assert len(calls("/api/cancel")) == 1


def test_batch_run_processes_whole_page(page):
    reset(ai=0.02, verify=0.02)
    page.reload()
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    sign_in(page)
    page.fill("#ai-key", "test-key")
    page.fill("#search-filter", "Func000")          # 10 functions: 0000-0009 (4 Easy, 6 Hard)
    page.wait_for_function("document.getElementById('queue-count').textContent === '10'")
    page.on("dialog", lambda d: d.accept())
    page.click("#btn-autopilot")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('Batch finished')", timeout=60000)
    txt = status(page)
    assert "4 of 10" in txt, txt
    cancels = calls("/api/cancel")
    assert len(cancels) == 6, cancels                 # every unsolved function was released
    assert page.text_content("#btn-autopilot") == "Batch Run"


def test_hash_routing_and_back_button(page):
    page.click("#nav-leaderboard")
    assert page.evaluate("location.hash") == "#leaderboard"
    assert page.is_visible("#view-leaderboard")
    page.go_back()
    page.wait_for_function("document.getElementById('view-workbench').classList.contains('active')")
    assert page.get_attribute("#nav-workbench", "aria-current") == "page"


def test_mobile_drawer(browser):
    reset()
    ctx = browser.new_context(viewport={"width": 390, "height": 844}, bypass_csp=True)
    ctx.route("https://fonts.googleapis.com/**", lambda r: r.abort())
    ctx.route("https://fonts.gstatic.com/**", lambda r: r.abort())
    pg = ctx.new_page()
    errors = []
    pg.on("pageerror", lambda e: errors.append(str(e)))
    pg.goto(BASE)
    pg.wait_for_function("document.getElementById('server-status-text').textContent.includes('ONLINE')")
    wait_until_loaded(pg)
    assert not pg.is_visible("#nav-dashboard")
    pg.click("#nav-toggle")
    pg.wait_for_selector("#nav-dashboard", state="visible")
    pg.click("#nav-how")
    pg.wait_for_selector("#view-how", state="visible")
    pg.wait_for_timeout(300)
    assert not pg.is_visible("#nav-dashboard")
    width = pg.evaluate("document.documentElement.scrollWidth")
    assert width <= 392, width                       # no horizontal overflow
    assert not errors, errors
    ctx.close()


def test_script_upload_same_file_twice(page, tmp_path):
    f = tmp_path / "test.cso"
    f.write_bytes(b"\x01\x02\x03\x04" * 10)
    page.click("#nav-scripts")
    for n in (1, 2):
        page.set_input_files("#local-script-input", str(f))
        deadline = time.time() + 10
        while len(calls("/api/upload-script")) < n and time.time() < deadline:
            time.sleep(0.05)
        page.wait_for_function("document.getElementById('script-meta-title').textContent.includes('test.cso')")
    ups = calls("/api/upload-script")
    assert len(ups) == 2
    assert page.input_value("#local-script-input") == ""


def test_api_key_not_remembered_by_default(page):
    page.fill("#ai-key", "secret-key")
    assert "secret-key" not in page.evaluate("JSON.stringify(localStorage)")
    page.check("#ai-remember-key")
    assert "secret-key" in page.evaluate("JSON.stringify(localStorage)")


def post(path, body):
    req = urllib.request.Request(BASE + path.lstrip("/"), data=json.dumps(body).encode(),
                                 headers={"Content-Type": "application/json"}, method="POST")
    return json.loads(urllib.request.urlopen(req).read())


def test_lease_expiry_fires_once_and_keeps_code(page):
    reset(lease_sec=2)
    page.reload()
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    sign_in(page)
    page.click("#btn-step1-claim")
    page.wait_for_function("document.getElementById('btn-step1-claim').textContent.includes('Claimed by You')")
    page.fill("#wb-editor", "// typed during lease")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('claim expired')", timeout=8000)
    n1 = len(calls("/api/task"))
    page.wait_for_timeout(3000)
    n2 = len(calls("/api/task"))
    assert n2 - n1 <= 1, (n1, n2)                     # no once-per-second polling
    assert page.input_value("#wb-editor") == "// typed during lease"
    assert page.is_enabled("#btn-step1-claim")


def test_claimed_by_someone_else_locks_buttons(page):
    post("/api/login", {"user": "Alice", "pin": "9"})
    post("/api/claim", {"id": "t0000", "user": "Alice", "pin": "9"})
    page.reload()
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func0000')")
    sign_in(page, "Bob", "7")
    assert "Claimed by Alice" in page.text_content("#btn-step1-claim")
    assert not page.is_enabled("#btn-step2-ai")
    assert not page.is_enabled("#btn-step3-verify")
    assert not page.is_enabled("#btn-step4-cancel")
    assert "Alice" in page.text_content(".queue-item.selected .status-pill")


def test_no_login_route_never_implies_a_valid_sign_in(page):
    reset(no_login=True, legacy_claim=True)
    post("/api/claim", {"id": "t0001", "user": "Alice", "pin": "9"})
    page.reload()
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    page.fill("#contrib-name", "Founder")
    page.fill("#contrib-pin", "wrong")
    page.click("#auth-form-row button")
    page.wait_for_selector("#auth-status-msg:has-text('Restart')")
    assert not page.is_visible("#auth-signed-in-row") and not calls("/api/github-submissions")


def test_wrong_pin_signs_out(page):
    reset()
    post("/api/login", {"user": "Carol", "pin": "1111"})
    page.reload()
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    page.fill("#contrib-name", "Carol")
    page.fill("#contrib-pin", "2222")
    page.click("#auth-form-row button")
    page.wait_for_selector("#auth-status-msg:has-text('Wrong PIN')")
    assert not page.is_visible("#auth-signed-in-row") and not calls("/api/claim")


def test_decompme_button_creates_scratch_then_reopens_it(page):
    # No sign-in needed: anyone can look at a function on decomp.me.
    with page.context.expect_page() as info:
        page.click("#btn-decompme")
    tab = info.value
    tab.wait_for_url("**/scratch/mock1/claim?token=tokmock1")
    assert len(mock.SCRATCHES) == 1
    sent = mock.SCRATCHES[0]
    assert sent["compiler"] == "msvc7.1" and sent["platform"] == "win32" and sent["has_target_obj"]
    assert "starter for t0000" in sent["source_code"]
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('Opened on decomp.me')")
    page.wait_for_function("document.getElementById('btn-decompme').textContent.includes('My decomp.me')")
    assert [c for c in calls("/api/decompme") if c[1].get("slug") == "mock1"]
    tab.close()
    with page.context.expect_page() as info:                 # second click: same scratch, nothing new created
        page.click("#btn-decompme")
    info.value.wait_for_url("**/scratch/mock1")
    assert len(mock.SCRATCHES) == 1


def test_suggest_a_name_link(page):
    """Under the function's name: a GitHub issue with the function filled in, for suggesting a name."""
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    href = page.get_attribute("#wb-name a", "href")
    assert "/issues/new?" in href and "labels=name" in href
    from urllib.parse import parse_qs, urlparse
    q = parse_qs(urlparse(href).query)
    title = page.text_content("#wb-title")
    assert q["title"][0].startswith("Name for ") and q["title"][0].split()[-1] in title
    assert "Suggested name:" in q["body"][0]
    assert page.get_attribute("#wb-name a", "target") == "_blank"


def test_good_first_functions_list(page):
    """The queue's "Good first functions" choice lists small ones with a head start, and says why."""
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    page.select_option("#lane-filter", "GOOD_FIRST")
    page.wait_for_function("document.querySelectorAll('#queue-list .q-why').length > 0")
    syms = page.eval_on_selector_all("#queue-list .q-sym-text", "els => els.map(e => e.textContent)")
    assert syms and all("Easy" in s for s in syms)
    assert page.text_content("#queue-list .q-why").startswith("Good first: ")
    assert calls("/api/queue")[-1][1]["lane"] == "GOOD_FIRST"


def test_decompme_falls_back_to_the_server(page):
    reset(dme_browser_fail=True)
    page.reload()
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    with page.context.expect_page() as info:
        page.click("#btn-decompme")
    info.value.wait_for_url("**/scratch/server1/claim?token=srv")
    assert [c for c in calls("/api/decompme") if c[1].get("create")]


def test_scripts_by_game_version(page):
    """Pick a version, search, open a file; prototype files say how they compare with retail."""
    page.click("#nav-scripts")
    page.wait_for_selector("#script-file-list .script-row")
    opts = page.eval_on_selector_all("#script-version option", "os => os.map(o => o.value)")
    assert opts[:3] == ["ALL", "xbox", "prototype"]          # plus "uploads" if another test loaded a file
    assert page.input_value("#script-version") == "xbox"
    assert page.locator("#script-file-list .script-row").count() == 2
    page.wait_for_function("document.getElementById('script-meta-title').textContent.includes('xbox/scriptc/init.cso')")
    page.select_option("#script-version", "prototype")
    rows = page.locator("#script-file-list .script-row")
    assert rows.count() == 3
    tags = page.eval_on_selector_all("#script-file-list .script-tag", "ts => ts.map(t => t.textContent)")
    assert sorted(t for t in tags if t) == ["Changed from retail", "Only in this version", "Same as retail"]
    assert "only here" in page.text_content("#script-list-count")
    page.fill("#script-search", "editor")
    assert rows.count() == 1
    rows.first.click()
    page.wait_for_function("document.getElementById('script-decompiled-view').textContent.includes('cut from retail')")
    assert "only in this version" in page.text_content("#script-meta-title")
    total = page.text_content("#script-version option[value=ALL]")
    assert f"({page.text_content('#side-scripts-count')} files)" in total
    page.fill("#script-search", "nothing-like-this")
    assert "No scripts match" in page.text_content("#script-file-list")


def test_search_inside_the_scripts_and_open_the_line(page):
    """Search the text of every script: the files and lines it is on, what a command is, and the line shown."""
    page.click("#nav-scripts")
    page.wait_for_selector("#script-file-list .script-row")
    page.select_option("#script-version", "ALL")
    page.select_option("#script-search-in", "text")
    assert "Type a word" in page.text_content("#script-file-list")
    assert "SpawnVehicle" in page.get_attribute("#script-search", "placeholder")
    page.fill("#script-search", "spawnvehicle")
    page.wait_for_selector("#script-file-list .script-hit")
    assert page.text_content("#script-list-count") == "1 line in 1 file"
    assert page.get_attribute("#script-file-list .script-row", "data-path") == "prototype/scriptc/editor.cso"
    assert page.text_content("#script-file-list .script-hit .no") == "4"
    assert 'SpawnVehicle("sedan");' in page.text_content("#script-file-list .script-hit .txt")
    assert "1 argument" in page.text_content("#script-command-help")        # the word is a script command
    page.click("#script-file-list .script-hit")
    page.wait_for_selector("#script-decompiled-view mark")
    assert page.text_content("#script-decompiled-view mark").strip() == 'SpawnVehicle("sedan");'
    assert page.text_content("#script-decompiled-view").startswith("// cut from retail")   # the text is whole
    assert "active" in page.get_attribute("#script-file-list .script-row", "class")
    page.select_option("#script-version", "xbox")                           # only the version picked
    page.wait_for_function("document.getElementById('script-file-list').textContent.includes('No script has')")
    assert not page.is_visible("#script-file-list .script-hit")
    page.select_option("#script-search-in", "names")                        # back to file names
    page.fill("#script-search", "init")
    assert page.locator("#script-file-list .script-row").count() == 1
    assert page.is_hidden("#script-command-help")


def test_startup_screen_stays_until_the_data_is_in(browser):
    """While the queue is still loading, a startup screen covers the page and ticks off each step."""
    reset()
    ctx, pg = fresh_page(browser)
    held, gate = [], {"open": False}
    pg.route("**/api/queue*", lambda r: r.continue_() if gate["open"] else held.append(r))
    pg.goto(BASE)
    pg.wait_for_function("document.querySelector('#boot-steps li[data-step=state]').classList.contains('is-done')")
    assert pg.is_visible("#boot-screen")
    assert "not everything has loaded yet" in pg.text_content("#boot-sub")
    assert "is-active" in pg.get_attribute("#boot-steps li[data-step=queue]", "class")
    assert pg.evaluate("document.querySelector('.app-shell').hasAttribute('inert')")
    assert held
    gate["open"] = True
    for r in held:
        r.continue_()
    pg.wait_for_selector("#boot-screen", state="detached")
    assert not pg.evaluate("document.querySelector('.app-shell').hasAttribute('inert')")
    assert "Func" in pg.text_content("#wb-title")
    assert not pg.errors, pg.errors
    ctx.close()


def test_startup_screen_says_when_the_portal_does_not_answer(browser):
    reset()
    ctx, pg = fresh_page(browser)
    pg.route("**/api/state", lambda r: r.abort())
    pg.goto(BASE)
    pg.wait_for_selector("#boot-retry", state="visible")
    assert "Can't reach the portal" in pg.text_content("#boot-hint")
    assert "is-fail" in pg.get_attribute("#boot-steps li[data-step=state]", "class")
    pg.wait_for_timeout(400)
    assert pg.is_visible("#boot-screen")                       # stays up: the user decides
    pg.click("#boot-skip")
    pg.wait_for_selector("#boot-screen", state="detached")
    assert "OFFLINE" in pg.text_content("#server-status-text")
    ctx.close()


def test_still_loading_note_while_scripts_are_checked(browser):
    """The game-script check runs after the portal starts; the top bar says so until it's done."""
    reset()
    ctx, pg = fresh_page(browser)
    n = {"calls": 0}

    def state(route):
        resp = route.fetch()
        body = resp.json()
        n["calls"] += 1
        running = n["calls"] <= 2
        body["scripts"] = {"running": running, "versions": [
            {"id": "xbox", "label": "Retail", "compiled": 10, "checked": 3 if running else 10, "exact": 3 if running else 10}]}
        route.fulfill(response=resp, json=body)

    pg.route("**/api/state", state)
    pg.goto(BASE)
    wait_until_loaded(pg)
    pg.wait_for_selector("#bg-work", state="visible")
    assert "STILL LOADING" in pg.text_content("#bg-work-text") and "3 / 10" in pg.text_content("#bg-work-text")
    pg.wait_for_selector("#bg-work", state="hidden", timeout=15000)
    pg.wait_for_function("document.getElementById('toast').textContent.includes('Everything is loaded')")
    assert "10 of 10" in pg.text_content("#toast")
    assert not pg.errors, pg.errors
    ctx.close()


def test_ai_feedback_always_describes_the_code_it_shows(page):
    """Each AI prompt shows the best code so far. A failed attempt's errors come with that attempt's own code,
    and a worse attempt is reported as dropped, with what is still wrong in the best code."""
    sign_in(page)
    prompts, compiled = [], []
    # The AI decides how many tries it takes: here five, the fourth a repeat of the second, then it gives up.
    replies = ["int bad(", "int good() { return 1; }", "int worse() { }", "int good() { return 1; }", "GIVE UP: I can't get closer."]

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        code = replies[min(len(prompts), len(replies)) - 1]
        reply = code if code.startswith("GIVE UP") else "```cpp\n" + code + "\n```"
        route.fulfill(json={"ok": True, "reply": reply, "used_model": "m"})

    def verify(route):
        code = json.loads(route.request.post_data)["cpp_code"]
        compiled.append(code)
        if "bad(" in code:
            return route.fulfill(json={"ok": False, "compiler_error": "error C2059: syntax error"})
        got = 8 if "good" in code else 4
        route.fulfill(json={"ok": True, "is_exact": False, "matched_bytes": got, "total_bytes": 12, "match_percent": got / 12 * 100,
                            "diff_details": [{"idx": 9, "status": "diff", "target": "C3", "compiled": "90"}],
                            "compiled_hex": "90 90"})

    page.route("**/api/fast-synthesize", lambda r: r.fulfill(json={"ok": False}))
    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", verify)
    page.fill("#ai-key", "test-key")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('The AI stopped')", timeout=30000)
    assert len(prompts) == 5 and len(compiled) == 3            # the repeated code wasn't compiled again
    assert 'The AI stopped after 4 tries: "I can\'t get closer."' in status(page)
    assert "There is no limit (this is try 1)" in prompts[0] and "GIVE UP:" in prompts[0]
    assert "Attempt 4 was exactly the code of attempt 2, which matched 8/12 bytes" in prompts[4]
    assert "did not compile. It was:" in prompts[1] and "int bad(" in prompts[1] and "C2059" in prompts[1]
    assert "The current best C++ (attempt 2) compiled and matched 8/12" in prompts[2]
    assert "int good() { return 1; }" in prompts[2].split("Current best C++")[1]
    assert "Attempt 3 matched only 4/12 bytes" in prompts[3] and "The current best C++ (attempt 2)" in prompts[3]
    assert "int good() { return 1; }" in page.input_value("#wb-editor")


def test_ai_run_stops_at_the_persons_limit(page):
    """With "Stop after" set, a run ends there even if the AI would go on."""
    sign_in(page)
    prompts = []

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "reply": "```cpp\nint f() { return %d; }\n```" % len(prompts), "used_model": "m"})

    page.route("**/api/fast-synthesize", lambda r: r.fulfill(json={"ok": False}))
    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", lambda r: r.fulfill(json={"ok": True, "is_exact": False, "matched_bytes": 2, "total_bytes": 12,
                                                           "match_percent": 16.7, "diff_details": [], "compiled_hex": "90"}))
    page.fill("#ai-key", "test-key")
    page.evaluate("document.getElementById('ai-fold').open = true")    # folded away once a key is in
    page.fill("#ai-max-tries", "2")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('your limit')", timeout=30000)
    assert len(prompts) == 2 and "other than the 2 the person set (this is try 2)" in prompts[1]
    assert "Best after 2 tries (your limit)" in status(page)
    page.reload()
    assert page.input_value("#ai-max-tries") == "2"            # kept for next time
    page.evaluate("document.getElementById('ai-fold').open = true")
    page.fill("#ai-max-tries", "")


def test_ai_run_ends_when_new_code_gets_no_closer(page):
    """No limit on tries, and new code every time: but twelve tries in a row that match no more bytes end the run,
    or it would go on, and cost, for ever."""
    sign_in(page)
    prompts = []

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "reply": "```cpp\nint f() { return %d; }\n```" % len(prompts), "used_model": "m"})

    page.route("**/api/fast-synthesize", lambda r: r.fulfill(json={"ok": False}))
    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", lambda r: r.fulfill(json={"ok": True, "is_exact": False, "matched_bytes": 2, "total_bytes": 12,
                                                           "match_percent": 16.7, "diff_details": [], "compiled_hex": "90"}))
    page.fill("#ai-key", "test-key")
    page.fill("#ai-max-tries", "")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('without getting any closer')", timeout=60000)
    assert len(prompts) == 13                                   # the first got closer (0 to 2 bytes), then twelve that didn't
    assert "ends by itself after 12 tries in a row" in prompts[0] and "(11 so far)" in prompts[-1]
    assert "Best: 2/12 B" in status(page)


def test_ai_run_ends_when_the_ai_sends_no_new_code(page):
    """No limit on tries, but a model that only repeats itself isn't trying any more."""
    sign_in(page)
    prompts = []

    def ai(route):
        prompts.append(1)
        route.fulfill(json={"ok": True, "reply": "```cpp\nint f() { return 1; }\n```", "used_model": "m"})

    page.route("**/api/fast-synthesize", lambda r: r.fulfill(json={"ok": False}))
    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", lambda r: r.fulfill(json={"ok": True, "is_exact": False, "matched_bytes": 2, "total_bytes": 12,
                                                           "match_percent": 16.7, "diff_details": [], "compiled_hex": "90"}))
    page.fill("#ai-key", "test-key")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('no new code')", timeout=30000)
    assert len(prompts) == 6                                    # one compiled, then five repeats


def _match_one(pg):
    pg.click("#btn-step1-claim")
    pg.wait_for_function("document.getElementById('btn-step1-claim').textContent.includes('Claimed by You')")
    pg.fill("#wb-editor", "void f() { /* MATCH_ALL */ }")
    pg.focus("#wb-editor")
    pg.keyboard.press("Control+Enter")
    pg.wait_for_function("document.getElementById('verify-status').textContent.includes('VERIFIED')")


def test_submit_your_work_gives_contributors_a_file(page):
    """Anyone can submit: the button is always there, the workbench says when there is something to send,
    and a contributor gets one file to post, with plain next steps."""
    sign_in(page)
    assert page.is_visible("#btn-git-sync") and "Submit your work" in page.text_content("#btn-git-sync")
    assert not page.is_visible("#submit-strip") and not page.is_visible("#btn-import")
    page.click("#btn-git-sync")
    page.wait_for_function("document.getElementById('toast').textContent.includes('already on GitHub')")

    _match_one(page)
    assert "Submit your work" in page.text_content("#verify-status")
    page.wait_for_selector("#submit-strip", state="visible")
    assert "1 local change" in page.text_content("#submit-strip") and "1 pending change" in page.text_content("#submit-note")
    with page.expect_download() as dl:
        page.click("#submit-strip button")
    assert dl.value.suggested_filename == "scarface-submission-Tester.json"
    page.wait_for_selector("#submit-dialog[open]")
    body = page.text_content("#submit-dialog")
    assert "ready to send" in body and "Downloads" in body and "under your name" in body
    assert "Nothing has been sent" in body and "attach the JSON" in body and dl.value.suggested_filename in body
    hrefs = page.eval_on_selector_all("#sd-actions a", "els => els.map(e => e.href)")
    assert any("discord.gg" in h for h in hrefs)
    issue = urlsplit(page.get_attribute("#sd-actions a.primary", "href"))
    assert issue.path == "/example-org/scarface_decomp/issues/new"
    assert parse_qs(issue.query) == {"title": ["Submission: 1 new match from Tester"],
                                    "template": ["01-submit-matches.yml"]}
    assert page.is_visible('#sd-body a[href$="#automated-pc-batches"]')
    page.click("#sd-actions button")
    page.wait_for_selector("#submit-dialog[open]", state="detached")


def test_submission_issue_title_counts_each_kind_of_change(page):
    sign_in(page)
    bundle = {"entries": {"x": {}}, "descriptions": {"y": {}}, "names": {"u": {}, "v": {}},
              "submitted_by": "Alice & Bob"}
    page.route("**/api/submit", lambda r: r.fulfill(json={"ok": True, "mode": "file", "count": 4,
                                                        "filename": "batch.json", "bundle": bundle}))
    with page.expect_download():
        page.click("#btn-git-sync")
    page.wait_for_selector("#submit-dialog[open]")
    issue = urlsplit(page.get_attribute("#sd-actions a.primary", "href"))
    assert parse_qs(issue.query)["title"] == ["Submission: 1 new match, 1 description, 2 names from Alice & Bob"]
    assert not page.is_visible('#sd-body a[href$="#automated-pc-batches"]')   # mixed exports use an issue


def test_maintainer_can_cancel_or_download_without_publishing(page):
    sign_in(page, user="Founder")
    _match_one(page)
    page.wait_for_selector("#submit-strip", state="visible")
    page.click("#btn-git-sync")
    page.click("#sd-actions button:has-text('Cancel')")
    assert not calls("/api/submit") and not calls("/api/export-submission")
    page.click("#submit-strip button")
    with page.expect_download() as dl:
        page.click("#sd-actions button:has-text('Download JSON')")
    assert dl.value.suggested_filename == "scarface-submission-Founder.json"
    page.wait_for_selector("#sd-title:has-text('Local copy prepared')")
    assert "Nothing was published" in page.text_content("#sd-body")
    assert not page.query_selector("#sd-actions a")
    assert calls("/api/export-submission")[0][1]["export_only"] is True
    assert not calls("/api/submit")
    assert page.is_visible("#submit-strip")


def test_unsafe_branch_offers_explicit_export_without_retrying_publish(page):
    sign_in(page, user="Founder")
    _match_one(page)
    attempts = []

    def blocked(route):
        attempts.append(1)
        route.fulfill(status=409, json={"ok": False, "error": "This branch cannot publish.", "can_export": True})

    page.route("**/api/submit", blocked)
    page.click("#btn-git-sync")
    page.click("#sd-actions button:has-text('Publish to GitHub')")
    page.wait_for_selector("#sd-title:has-text('Not sent yet')")
    assert "This branch cannot publish" in page.text_content("#sd-body")
    assert not calls("/api/export-submission")
    with page.expect_download():
        page.click("#sd-actions button:has-text('Download JSON')")
    assert attempts == [1] and len(calls("/api/export-submission")) == 1


def test_old_portal_never_offers_export_to_maintainers(page):
    def older(route):
        state = route.fetch().json()
        state.pop("export_available", None)
        route.fulfill(json=state)

    page.route("**/api/state", older)
    page.reload()
    wait_until_loaded(page)
    sign_in(page, user="Founder")
    page.wait_for_selector("#btn-import", state="visible")
    page.click("#btn-git-sync")
    assert page.is_visible("#sd-actions button:has-text('Publish to GitHub')")
    assert not page.is_visible("#sd-actions button:has-text('Download JSON')")
    assert not calls("/api/submit") and not calls("/api/export-submission")


def test_maintainers_push_and_import(page, tmp_path):
    sign_in(page, user="Founder")
    page.wait_for_selector("#btn-import", state="visible")
    _match_one(page)
    page.wait_for_selector("#submit-strip", state="visible")
    page.click("#btn-git-sync")
    page.wait_for_selector("#submit-dialog[open]")
    body = page.text_content("#sd-body")
    assert "Founder (maintainer)" in body and "1 pending change" in body and "No issue is needed" in body
    assert not calls("/api/submit")
    page.click("#sd-actions button:has-text('Publish to GitHub')")
    page.wait_for_selector("#sd-title:has-text('Sent to GitHub')")
    assert len(calls("/api/submit")) == 1 and not calls("/api/export-submission")
    assert "Sent to GitHub" in page.text_content("#sd-title")
    page.click("#sd-actions button")

    sub = tmp_path / "sub.json"
    sub.write_text(json.dumps({"format": "scarface-decomp-submission", "submitted_by": "Alice",
                               "entries": {"a": {"code": "x"}, "b": {"code": "y"}}}))
    page.set_input_files("#import-input", str(sub))
    page.wait_for_function("document.getElementById('sd-title').textContent.includes('Submission imported')")
    text = page.text_content("#sd-body")
    assert "Added 1 function from Alice" in text and "core::Bad" in text and "Submit your work" in text


def test_personal_work_and_local_proposals(page):
    def configured(route):
        state = route.fetch().json()
        route.fulfill(json=dict(state, default_handle="Founder", my_work_available=True))

    events = []
    files = [dict(id="pc_00401100", size=6, digest="first"), dict(id="pc_00401200", size=6, digest="second")]

    def local(route):
        body = route.request.post_data_json
        endpoint = urlsplit(route.request.url).path
        events.append((endpoint, body))
        if endpoint == "/api/my-work":
            row = dict(id="pc_00401100", va="0x00401100", bin="pc", title="First", status="published", size=6)
            ready = dict(items=files, skipped=0, blocked=[])
            route.fulfill(json=dict(ok=True, user="Founder", count=2, bytes=10, pc_count=1, pc_bytes=6,
                                    pending_count=0, pending_bytes=0, total=1, limit=25, offset=0, rows=[row], ready=ready))
        elif endpoint == "/api/verify":
            ok = body["ready_digest"] == "first"
            route.fulfill(json=dict(ok=True, verified=ok, newly_promoted=ok, total_bytes=6, matched_bytes=6,
                                    reloc_checked=1, verification_error="" if ok else "1 unchecked relocation"))
        else:
            route.fulfill(json={"ok": True, "renewed": False})

    page.route("**/api/state", configured)
    for endpoint in ("my-work", "verify", "claim", "cancel"):
        page.route("**/api/" + endpoint, local)
    page.reload()
    wait_until_loaded(page)
    assert page.input_value("#contrib-name") == "Founder" and not events
    sign_in(page, "Founder")
    page.click("#nav-dashboard")
    page.wait_for_selector("#ready-count:has-text('2 ready')")
    assert "10 bytes" in page.text_content("#my-stats")
    page.click("#my-browse summary")
    page.fill("#my-query", "00401100")
    page.press("#my-query", "Enter")
    page.wait_for_function("!document.querySelector('#my-refresh').disabled")
    assert events[-1][1]["query"] == "00401100"
    assert "First" in page.text_content("#my-rows")
    page.click("#ready-run")
    page.wait_for_selector("#ready-progress:has-text('1 verified')")
    assert "1 failed" in page.text_content("#ready-progress") and "unchecked" in page.text_content("#ready-log")
    assert [p for p, _ in events if p != "/api/my-work"] == [
        "/api/claim", "/api/verify", "/api/claim", "/api/verify", "/api/cancel"]
    assert not calls("/api/submit") and not calls("/api/github-import")
    page.evaluate("signOutContributor()")
    assert not page.is_visible("#my-work") and not page.text_content("#ready-log")


def test_github_submissions_are_not_shown_to_contributors(page):
    """Only a maintainer's page asks about the GitHub issues: a contributor sees no count and no Import."""
    reset(gh_waiting=2)
    sign_in(page)
    page.click("#nav-dashboard")
    page.wait_for_timeout(300)
    assert not page.is_visible("#gh-strip") and not calls("/api/github-submissions")


def test_verified_owner_opens_dashboard_and_signing_out_removes_tools(page):
    reset(gh_waiting=1)
    page.route("**/api/login", lambda route: route.fulfill(json={"ok": True, "role": "owner"}))
    page.route("**/api/github-submissions", lambda route: route.fulfill(json={
        "ok": True, "available": True, "waiting": 0, "issues": [], "checked": 1}))
    sign_in(page, user="Founder")
    page.wait_for_selector("#owner-head:has-text('Owner portal')")
    assert page.url.endswith("#dashboard")
    assert page.is_visible("#btn-import")
    page.click("#auth-signed-in-row button")
    assert not page.is_visible("#owner-head") and not page.is_visible("#gh-strip")
    assert not page.is_visible("#btn-import")


def test_local_storage_cannot_make_a_founder_an_owner(page):
    sign_in(page, user="Tester")
    page.evaluate("localStorage.setItem('sf_contrib_handle', 'Founder')")
    page.route("**/api/login", lambda route: route.fulfill(
        status=403, json={"ok": False, "error": "PIN required"}))
    page.reload()
    wait_until_loaded(page)
    assert not page.is_visible("#auth-signed-in-row")
    assert not page.is_visible("#btn-import") and not calls("/api/github-submissions")


def test_maintainer_refreshes_unavailable_github_queue_and_cancels_import(page):
    """An unavailable cache is distinct from an empty queue. Refresh can recover every issue."""
    reset(gh_waiting=89)
    page.route("**/api/github-submissions", lambda r: r.fulfill(json={"ok": True, "available": False, "checked": 1}))
    sign_in(page, user="Founder")
    page.click("#nav-dashboard")
    page.wait_for_selector("#gh-strip-count:has-text('Submissions unavailable')")
    assert page.is_disabled("#btn-gh-import")
    page.click("#btn-gh-refresh")
    page.wait_for_selector("#gh-strip-count:has-text('89 submissions')")
    assert calls("/api/github-refresh")[0][1] == {"user": "Founder", "pin": "1234"}
    assert page.locator("#gh-strip-list li").count() == 89
    assert "#488 Submission: 3 new matches from Alice88" in page.text_content("#gh-strip-list")
    page.click("#btn-gh-import")
    assert "89 issues" in page.text_content("#sd-body")
    page.click("#sd-actions button:has-text('Cancel')")
    assert not calls("/api/github-import")


def test_maintainer_imports_github_submissions_and_gets_the_comments_to_paste(page):
    """Confirm before importing. Without a GitHub sign-in, provide comments with each file's fingerprint."""
    reset(gh_waiting=2)
    sign_in(page, user="Founder", pin="1234")
    page.click("#nav-dashboard")
    page.wait_for_selector("#gh-strip-count:has-text('2 submissions')")
    assert page.text_content("#gh-strip-count") == "2 submissions"
    assert "#400 Submission: 3 new matches from Alice0" in page.text_content("#gh-strip-list")
    assert "comment to paste" in page.text_content("#gh-strip-progress")
    page.click("#btn-gh-import")
    assert "No GitHub sign-in" in page.text_content("#sd-body")
    page.click("#sd-actions button.primary")
    page.wait_for_function("document.getElementById('gh-strip-progress').textContent.includes('1 of 3 checked, 1 added (issue 1 of 2)')")
    assert page.is_disabled("#btn-gh-import")                # in the background, with its progress on the page
    page.wait_for_selector("#sd-title:has-text('GitHub verification results')")
    sent = calls("/api/github-import")
    assert len(sent) == 1 and sent[0][1] == {"user": "Founder", "pin": "1234", "report": False}
    text = page.text_content("#sd-body")
    assert "Added 4 functions from 2 issues" in text and "#400" in text and "Comment for #401" in text
    boxes = page.eval_on_selector_all("#sd-body textarea", "els => els.map(e => e.value)")
    assert len(boxes) == 2 and all("<!-- import_issues.py sha256=" in b for b in boxes)
    page.click("#sd-actions button")
    assert page.text_content("#gh-strip-count") == "2 submissions"  # local verification leaves GitHub untouched
    assert page.is_enabled("#btn-gh-refresh")
    page.click("#btn-gh-results")
    assert "Comment for #401" in page.text_content("#sd-body")


def test_maintainer_import_comments_and_closes_with_a_github_sign_in(page):
    reset(gh_waiting=1, gh_token=True)
    sign_in(page, user="Founder")
    page.click("#nav-dashboard")
    page.wait_for_selector("#gh-strip-count:has-text('1 submission')")
    assert page.text_content("#gh-strip-count") == "1 submission"
    page.click("#btn-gh-import")
    text = page.text_content("#sd-body")
    assert "byte-for-byte" in text and "post results on GitHub and close accepted issues" in text
    assert not calls("/api/github-import")
    page.click("#sd-actions button:has-text('Verify & report')")
    page.wait_for_selector("#sd-title:has-text('GitHub verification results')")
    assert calls("/api/github-import")[0][1]["report"] is True
    assert "Commented and closed." in page.text_content("#sd-body")
    assert not page.query_selector("#sd-body textarea")
    page.click("#sd-actions button")
    page.wait_for_selector("#gh-strip-progress:has-text('No submission issues are waiting')")
    assert page.is_disabled("#btn-gh-import") and page.is_enabled("#btn-gh-refresh")


def test_maintainer_sees_github_rejections_and_issue_stays_open(page):
    reset(gh_waiting=1, gh_token=True, gh_rejected=True)
    sign_in(page, user="Founder")
    page.click("#nav-dashboard")
    page.click("#btn-gh-import")
    page.click("#sd-actions button.primary")
    page.wait_for_selector("#sd-title:has-text('GitHub verification results')")
    text = page.text_content("#sd-body")
    assert "1 rejected" in text and "One function did not match" in text and "Issue left open." in text
    assert "core::Bad" in text and "4 of 12 bytes match" in text
    assert not page.query_selector("#sd-body textarea")
    page.click("#sd-actions button")
    assert page.text_content("#gh-strip-count") == "1 submission"


def test_the_ai_key_is_hidden_but_not_a_password_field(page):
    """Browsers offered to save the key (and the search box) as a login; it is masked text instead."""
    assert page.get_attribute("#ai-key", "type") == "text"
    assert page.evaluate("getComputedStyle(document.getElementById('ai-key')).webkitTextSecurity") == "disc"
    assert page.eval_on_selector_all("input[type=password]", "els => els.map(e => e.id)") == ["contrib-pin"]


def test_downloads_from_each_section(page):
    """Functions, game scripts and source files can each be downloaded, everything or verified only,
    as a .zip in the original layout or as one .txt."""
    page.click("#btn-dl-functions")
    page.wait_for_selector("#submit-dialog[open]")
    assert "address" in page.text_content("#sd-body")
    page.select_option("#sd-body select[name=build]", "xb")
    page.check("#sd-body input[name=only][value=verified]")
    page.check("#sd-body input[name=format][value=txt]")
    with page.expect_download() as dl:
        page.click("#sd-actions .btn.primary")
    assert dl.value.suggested_filename == "scarface-functions-verified-xb.txt"
    page.wait_for_selector("#submit-dialog[open]", state="detached")
    assert any(c[0] == "/download/functions" and c[1] == {"build": "xb", "only": "verified", "format": "txt"} for c in calls())

    page.goto(BASE + "#scripts")
    page.click("#btn-dl-scripts")
    opts = page.eval_on_selector_all("#sd-body select[name=version] option", "els => els.map(e => e.value)")
    assert opts[0] == "all" and "xbox" in opts
    with page.expect_download() as dl:
        page.click("#sd-actions .btn.primary")
    assert dl.value.suggested_filename == "scarface-scripts-all.zip"

    page.click("#btn-dl-scripts")
    page.select_option("#sd-body select[name=version]", "prototype")
    page.check("#sd-body input[name=only][value=verified]")
    page.click("#sd-actions .btn.primary")
    page.wait_for_function("document.getElementById('dl-note').textContent.includes('No script files match')")
    page.click("#sd-actions .btn:not(.primary)")

    page.goto(BASE + "#sources")
    page.click("#btn-dl-sources")
    with page.expect_download() as dl:
        page.click("#sd-actions .btn.primary")
    assert dl.value.suggested_filename == "scarface-sources-all.zip"


def test_game_files_copy_and_browse(page):
    """Game files: the versions found are ticked, the PC says how to add it, a copy runs with progress,
    then each version's own files can be listed and filtered."""
    page.click("#nav-gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    assert page.eval_on_selector_all("input[name=gf-version]", "els => els.map(e => [e.value, e.checked, e.disabled])") == [
        ["xbox", True, False], ["pc", True, False], ["ps2", True, False], ["prototype", True, False]]
    assert "_ISO-Version.iso + " in page.text_content("#gf-versions")          # the PC disc, read without installing
    assert page.text_content("#gf-notes") == ""
    assert "Needs up to" in page.text_content("#gf-space") and "free on this drive" in page.text_content("#gf-space")
    assert page.is_hidden("#gf-result")

    page.uncheck("input[name=gf-version][value=ps2]")
    page.uncheck("input[name=gf-version][value=pc]")
    page.check("input[name=gf-mode][value=every]")
    page.click("#gf-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Reading')")
    assert page.is_disabled("#gf-start") and page.is_visible("#gf-stop")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)
    start = [c for c in calls("/api/game-files/start")][-1][1]
    assert start == {"versions": ["xbox", "prototype"], "mode": "every", "folders": "game"}

    page.wait_for_selector("#gf-result:not([hidden]) .gf-tab")
    assert page.eval_on_selector_all(".gf-tab", "els => els.map(e => e.textContent)") == ["Xbox", "PC", "PS2", "Xbox 2006 prototype"]
    page.wait_for_function("document.querySelectorAll('#gf-list .gf-row').length > 0")
    assert all(s == "only here" for s in page.eval_on_selector_all("#gf-list .st", "els => els.map(e => e.textContent)"))
    page.click(".gf-tab:has-text('Xbox 2006 prototype')")
    page.wait_for_function("document.querySelector('#gf-list .p').textContent.startsWith('art/')")
    page.click(".gf-kind:has-text('Sounds')")
    page.wait_for_function("[...document.querySelectorAll('#gf-list .p')].every(e => e.textContent.endsWith('.rsd'))")
    page.select_option("#gf-status", "changed")
    page.wait_for_function("[...document.querySelectorAll('#gf-list .st')].every(e => e.textContent === 'different')")
    page.fill("#gf-search", "prototype_010")
    page.wait_for_function("document.getElementById('gf-count').textContent === '1 file'")
    page.click("#gf-open-version")
    page.wait_for_timeout(200)
    assert calls("/api/game-files/open")[-1][1] == {"folder": "prototype"}


def test_game_files_previews(page):
    """A copied sound plays in the page and a .p3d shows its pictures; both toggle closed again."""
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.click("#gf-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)
    page.wait_for_selector("#gf-result:not([hidden]) .gf-tab")
    page.wait_for_function("document.querySelectorAll('#gf-list .gf-row').length > 0")
    buttons = page.eval_on_selector_all("#gf-list .gf-row", "rows => rows.map(r => [r.querySelector('.p').firstChild.textContent.split('.').pop(), (r.querySelector('.a button') || {}).textContent || ''])")
    assert dict(buttons) == {"rsd": "Play", "p3d": "Open", "bik": "Watch", "cso": "", "dat": ""}
    # sorted by what they are, under a heading for each kind with how many there are
    heads = page.eval_on_selector_all("#gf-list .gf-group", "hs => hs.map(h => h.firstChild.textContent)")
    assert heads == ["Sounds", "Models & textures", "Videos", "Scripts & text", "Other"]
    assert page.text_content("#gf-list .gf-group span").endswith(" files")
    page.select_option("#gf-kind-pick", "videos")
    page.wait_for_function("document.querySelectorAll('#gf-list .gf-group').length === 1")
    assert calls("/api/game-files/list")[-1][1]["kind"] == "videos"
    assert page.get_attribute(".gf-kind[aria-pressed=true]", "title") == "Show only videos"
    page.select_option("#gf-kind-pick", "")
    page.wait_for_function("document.querySelectorAll('#gf-list .gf-group').length === 5")

    page.click("#gf-list .gf-row:has-text('.rsd') .a button")
    page.wait_for_selector("#gf-list .gf-prev audio")
    page.wait_for_selector("#gf-list .gf-prev .gf-line")                     # the words, from its subtitles
    assert page.text_content("#gf-list .gf-prev .gf-line") == "Say hello to my little friend!"
    page.wait_for_function("document.querySelector('#gf-list .gf-prev audio').readyState >= 1")
    assert page.eval_on_selector("#gf-list .gf-prev audio", "a => a.duration") == pytest.approx(0.2, abs=0.01)
    assert page.get_attribute("#gf-list .gf-row:has-text('.rsd') .a button", "aria-expanded") == "true"
    page.click("#gf-list .gf-row:has-text('.rsd') .a button")
    assert page.query_selector("#gf-list .gf-prev") is None

    page.click("#gf-list .gf-row:has-text('_006.p3d') .a button")
    page.wait_for_selector("#gf-list .gf-prev .gf-what")
    assert page.text_content("#gf-list .gf-prev .gf-what") == "1 model; 2 pictures."
    assert page.eval_on_selector_all("#gf-list .gf-prev .gf-bl button", "bs => bs.map(b => b.textContent)") == ["View here", 
        "Open in Blender", "Download .glb"]
    page.wait_for_function("[...document.querySelectorAll('#gf-list .gf-pic img')].length === 2 && [...document.querySelectorAll('#gf-list .gf-pic img')].every(i => i.complete && i.naturalWidth > 0)")
    assert page.eval_on_selector_all("#gf-list .gf-pic img", "els => els.map(e => e.naturalWidth)") == [8, 16]
    assert page.eval_on_selector_all("#gf-list .gf-pic figcaption", "els => els.map(e => e.textContent)") == ["wall.bmp · 8×8", "sign.tga · 16×8"]
    sound = [c for c in calls("/api/game-files/sound")][-1][1]
    assert set(sound) == {"version", "path"} and sound["path"].endswith(".rsd")


def test_game_files_in_blender(page):
    """Copied .p3d files get a Blender download; the In Blender box downloads a whole map area and exports the
    city, then opens its folder."""
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    assert page.is_visible("#gfb-need") and page.is_hidden("#gfb-tools")      # nothing copied yet: copy first
    page.click("#gf-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)
    page.wait_for_selector("#gfb-tools:not([hidden])")
    assert page.is_hidden("#gfb-need")
    page.wait_for_function("document.querySelectorAll('#gf-list .gf-row').length > 0")
    page.click("#gf-list .gf-row:has-text('_006.p3d') .a button")
    page.wait_for_selector("#gf-list .gf-prev .gf-bl")
    with page.expect_download() as dl:
        page.click("#gf-list .gf-prev .gf-bl button:has-text('Download .glb')")
    assert dl.value.suggested_filename.endswith(".glb")
    assert calls("/api/game-files/model")[-1][1]["path"].endswith("_006.p3d")
    assert "File > Import > glTF 2.0" in page.text_content("#gf-list .gf-prev p[role=status]")
    page.click("#gf-list .gf-prev .gf-bl button:has-text('Open in Blender')")
    page.wait_for_function("document.querySelector('#gf-list .gf-prev p[role=status]').textContent.startsWith('Blender is opening it')")
    assert "Opened/" in page.text_content("#gf-list .gf-prev p[role=status]")
    assert "Blender 4.2" in page.text_content("#gfb-app")
    page.wait_for_function("document.querySelectorAll('#gfb-area option').length === 3")
    assert page.eval_on_selector_all("#gfb-area optgroup", "gs => gs.map(g => g.label)") == ["The city", "Interiors"]
    page.select_option("#gfb-area", "azones/donutshop_01")
    with page.expect_download() as dl:
        page.click("#gfb-area-dl")
    assert dl.value.suggested_filename == "donutshop_01.glb" or dl.value.suggested_filename.endswith(".glb")
    assert calls("/api/game-files/model")[-1][1]["area"] == "azones/donutshop_01"
    page.click("#gfb-area-open")
    page.wait_for_function("document.getElementById('gfb-area-status').textContent.startsWith('Blender is opening it')")
    assert calls("/api/game-files/open-in-blender")[-1][1]["area"] == "azones/donutshop_01"
    assert page.is_hidden("#gfb-city-blender")                               # nothing exported yet
    page.click("#gfb-city")
    page.wait_for_selector("#gfb-city-stop:not([hidden])")
    page.wait_for_function("document.getElementById('gfb-city-status').textContent.includes('3 areas written')",
                           timeout=10000)
    assert page.is_visible("#gfb-city-open") and page.is_enabled("#gfb-city")
    # the whole city in the page's own view: each model drawn in every place it stands, only what is in view
    page.click("#gfb-city-view")
    page.wait_for_function("!document.getElementById('viewer').hidden && document.getElementById('viewer-info').textContent.includes('in view')",
                           timeout=20000)
    assert page.evaluate("VIEWER.big && VIEWER.draws") == 9002
    page.wait_for_function("VIEWER.frames > 3")
    assert 0 < page.evaluate("VIEWER.shown") <= 9002
    import media
    _w, _h, rgba = media.decode_png(page.locator("#viewer-canvas").screenshot())
    px = [rgba[i:i + 3] for i in range(0, len(rgba), 4 * 7)]
    assert sum(1 for r, g, b in px if r > 150 and g < 110 and b < 110) > len(px) * 0.01, "the city isn't on screen"
    for _ in range(12):                                                        # zoomed in: most of it is out of view
        page.mouse.wheel(0, -400)
    page.wait_for_timeout(300)
    assert page.evaluate("VIEWER.shown") < 9002
    page.keyboard.press("Escape")
    assert page.is_hidden("#viewer")
    page.click("#gfb-city-blender")                                            # the whole city, joined up
    page.wait_for_function("document.getElementById('gfb-city-bl-status').textContent.includes('bringing in 3 areas')")
    assert calls("/api/game-files/open-in-blender")[-1][1]["city"] is True
    page.click("#gfb-city-open")
    page.wait_for_timeout(200)
    tab = [c[1] for c in calls("/api/game-files/blender") if "version" in (c[1] or {})][-1]["version"]
    assert calls("/api/game-files/open")[-1][1] == {"folder": "blender:" + tab}


def _gf_copied(page):
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.click("#gf-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)
    page.wait_for_function("document.querySelectorAll('#gf-list .gf-row').length > 0")


def test_game_files_blender_not_found_asks_where_it_is(page):
    reset(no_blender=True)
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('_006.p3d') .a button")
    page.click("#gf-list .gf-prev .gf-bl button:has-text('Open in Blender')")
    page.wait_for_selector("#gf-list .gf-prev .gf-where")
    status = "#gf-list .gf-prev p[role=status]"
    assert "Couldn't find Blender" in page.text_content(status)
    page.fill("#gf-list .gf-where input", "C:\\Games\\notepad.exe")
    page.click("#gf-list .gf-where button")
    page.wait_for_function(f"document.querySelector('{status}').textContent.startsWith(\"That isn't Blender\")")
    page.fill("#gf-list .gf-where input", "D:\\Tools\\Blender\\blender.exe")
    page.click("#gf-list .gf-where button")
    page.wait_for_function(f"document.querySelector('{status}').textContent.startsWith('Blender is opening it')")
    assert page.query_selector("#gf-list .gf-where") is None
    assert calls("/api/game-files/blender-path")[-1][1] == {"path": "D:\\Tools\\Blender\\blender.exe"}


def test_game_files_a_failed_export_says_why_on_the_page(page):
    reset(model_error=True)
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('_006.p3d') .a button")
    page.click("#gf-list .gf-prev .gf-bl button:has-text('Download .glb')")
    page.wait_for_function("document.querySelector('#gf-list .gf-prev p[role=status]').textContent.startsWith('Nothing to show')")
    assert page.eval_on_selector("#gf-list .gf-prev p[role=status]", "p => p.classList.contains('err')")


def test_a_model_opens_in_the_portals_own_3d_view(page):
    """View here: the same .glb Blender would get, drawn in the page. The picture really is the model (its red
    texture is on screen), the mouse turns it, and Esc closes it and frees the graphics memory."""
    import media
    reset()
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('_006.p3d') .a button")
    page.click("#gf-list .gf-prev .gf-bl button:has-text('View here')")
    page.wait_for_function("!document.getElementById('viewer').hidden && document.getElementById('viewer-info').textContent.includes('triangles')")
    assert page.text_content("#viewer-info").startswith("2 parts · 2 triangles")
    page.wait_for_timeout(300)
    w, h, rgba = media.decode_png(page.locator("#viewer-canvas").screenshot())
    px = [rgba[i:i + 3] for i in range(0, len(rgba), 4 * 7)]
    red = sum(1 for r, g, b in px if r > 150 and g < 110 and b < 110)
    assert red > len(px) * 0.02, "the textured triangle isn't on screen"
    box = page.locator("#viewer-canvas").bounding_box()
    page.mouse.move(box["x"] + box["width"] / 2, box["y"] + box["height"] / 2)
    page.mouse.down()
    page.mouse.move(box["x"] + box["width"] / 2 + 260, box["y"] + box["height"] / 2, steps=4)
    page.mouse.up()
    page.wait_for_timeout(200)
    assert media.decode_png(page.locator("#viewer-canvas").screenshot())[2] != rgba        # it turned
    page.keyboard.press("Escape")
    assert page.is_hidden("#viewer")
    # a map area has the button too
    page.wait_for_function("document.querySelectorAll('#gfb-area option').length > 0")
    page.click("#gfb-area-view")
    page.wait_for_function("!document.getElementById('viewer').hidden && document.getElementById('viewer-info').textContent.includes('triangles')")
    page.click("#viewer-close")
    assert page.is_hidden("#viewer")


def test_the_3d_view_says_so_when_it_cant_show_a_file(page):
    reset(bad_glb=True)
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('_006.p3d') .a button")
    page.click("#gf-list .gf-prev .gf-bl button:has-text('View here')")
    page.wait_for_function("document.querySelector('#gf-list .gf-prev p[role=status]').textContent.includes('Open in Blender still works')")
    assert page.is_hidden("#viewer")


def test_blender_version_is_picked_beside_the_tools_and_says_what_each_has(page):
    """The Blender tools have their own version picker (the same choice as the tabs). When the copy kept only
    what one version has, the others say how little of the city they hold, and a version with none of it
    doesn't offer to export it."""
    reset(partial_city=True)
    _gf_copied(page)
    page.wait_for_function("document.querySelectorAll('#gfb-version option').length > 1")
    labels = page.eval_on_selector_all("#gfb-version option", "os => os.map(o => o.textContent)")
    values = page.eval_on_selector_all("#gfb-version option", "os => os.map(o => o.value)")
    assert "the whole city, 3 areas" in labels[0] and "only 1 area of its own" in labels[1]
    assert page.input_value("#gfb-version") == "pc"                         # the PC's tab is the one it opens on
    page.select_option("#gfb-version", values[0])
    page.wait_for_function("document.getElementById('gfb-version-note').textContent.includes('pick PC here')")
    assert page.is_visible("#gfb-city")
    page.select_option("#gfb-version", values[1])                              # the same as pressing its tab
    page.wait_for_function("document.getElementById('gfb-version-note').textContent.includes('not its whole city')")
    assert page.eval_on_selector("#gf-tabs .gf-tab[aria-selected=true]", "b => b.textContent") in labels[1]
    assert "Every version complete" in page.text_content("#gfb-version-note") and page.is_visible("#gfb-city")
    if len(values) > 2:
        page.select_option("#gfb-version", values[2])
        page.wait_for_function("document.getElementById('gfb-version-note').textContent.includes('no city to export here')")
        assert page.is_hidden("#gfb-city")


def test_the_city_at_a_time_of_day_in_a_weather(page):
    """Beside Export the city: a time of day (As stored, or a whole hour from midnight to midnight) and a weather.
    As stored sends no hour; the status says the time and weather, with the export's notes (no fog, and why);
    the choice is kept for next time; and a city exported at another time says that Open opens it that way."""
    reset(no_fog=True)
    _gf_copied(page)
    page.wait_for_selector("#gfb-tools:not([hidden])")
    hours = page.eval_on_selector_all("#gfb-city-hour option", "os => os.map(o => [o.value, o.textContent])")
    assert hours[0] == ["", "As stored"] and [v for v, _t in hours[1:]] == [str(h) for h in range(25)]
    named = dict(hours)
    assert (named["6"], named["12"], named["18"], named["23"]) == ("6 a.m.", "noon", "6 p.m.", "11 p.m.")
    assert named["0"].startswith("midnight") and named["24"].startswith("midnight") and named["0"] != named["24"]
    assert page.eval_on_selector_all("#gfb-city-weather option", "os => os.map(o => [o.value, o.textContent])") == \
        [["clear", "Clear"], ["rain", "Rain"]]
    assert page.input_value("#gfb-city-hour") == "" and page.input_value("#gfb-city-weather") == "clear"
    assert "Export the city again after changing these" in page.text_content("#gfb-city-look-note")

    def export():
        page.click("#gfb-city")
        page.wait_for_selector("#gfb-city-stop:not([hidden])")
        page.wait_for_function("document.getElementById('gfb-city-status').textContent.includes('3 areas written')",
                               timeout=10000)
        return [c[1] for c in calls("/api/game-files/blender") if "version" in (c[1] or {})][-1]

    sent = export()                                                            # as before: no hour
    assert "hour" not in sent and sent["weather"] == "clear"
    status = page.text_content("#gfb-city-status")
    assert status.endswith("MB), with the sky as stored, in clear weather.") and "No fog" not in status
    assert page.text_content("#gfb-city-made") == ""

    page.select_option("#gfb-city-hour", "18")
    page.select_option("#gfb-city-weather", "rain")
    page.wait_for_timeout(200)
    kept = calls("/api/game-files/speed")[-1][1]                               # kept with the other settings
    assert (kept["city_hour"], kept["city_weather"]) == (18, "rain")
    assert page.text_content("#gfb-city-made") == (
        "The city was exported with the sky as stored, in clear weather, and Open the whole city in Blender opens it "
        "that way. To have it at 6 p.m. in the rain, press Export the city again.")
    page.click("#gfb-city")
    page.wait_for_function("document.getElementById('gfb-city-status').textContent.startsWith('Exporting')")
    assert " at 6 p.m. in the rain: " in page.text_content("#gfb-city-status")
    assert page.text_content("#gfb-city-made") == ""                           # nothing to open while it runs
    page.wait_for_function("document.getElementById('gfb-city-status').textContent.includes('3 areas written')",
                           timeout=10000)
    sent = [c[1] for c in calls("/api/game-files/blender") if "version" in (c[1] or {})][-1]
    assert sent["hour"] == 18 and sent["weather"] == "rain"
    status = page.text_content("#gfb-city-status")
    assert "MB), at 6 p.m. in the rain. No fog: the game's script scriptc/graphanims.cso isn't among the copied files." \
        in status
    assert page.text_content("#gfb-city-made") == ""                           # the city is as picked

    page.reload()                                                              # next visit: the same choice
    wait_until_loaded(page)
    page.wait_for_function("document.getElementById('gfb-city-hour').value === '18'")
    assert page.input_value("#gfb-city-weather") == "rain"
    page.wait_for_function("document.getElementById('gfb-city-status').textContent.includes('at 6 p.m. in the rain')")
    page.select_option("#gfb-city-hour", "0")                                  # midnight is an hour too: sent
    page.wait_for_function("document.getElementById('gfb-city-made').textContent.includes('To have it at midnight in the rain')")
    assert "exported at 6 p.m. in the rain" in page.text_content("#gfb-city-made")
    sent = export()
    assert sent["hour"] == 0 and sent["weather"] == "rain"
    assert "at midnight in the rain" in page.text_content("#gfb-city-status")
    page.select_option("#gfb-city-hour", "")
    page.wait_for_timeout(200)
    assert calls("/api/game-files/speed")[-1][1]["city_hour"] is None
    assert "To have it with the sky as stored, in the rain" in page.text_content("#gfb-city-made")
    page.click("#gfb-city-blender")                                            # opens what is in the folder
    page.wait_for_function("document.getElementById('gfb-city-bl-status').textContent.includes('bringing in 3 areas')")
    assert set(calls("/api/game-files/open-in-blender")[-1][1]) == {"version", "city"}


def test_no_blender_button_for_a_file_this_copy_cant_show(page):
    reset(cant_show=True)
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('_006.p3d') .a button")
    page.wait_for_function("document.querySelector('#gf-list .gf-prev').textContent.includes('nothing to show from the Xbox')")
    assert page.query_selector("#gf-list .gf-prev .gf-bl") is None             # no button that could only fail


def test_new_matches_say_when_lookalikes_are_still_being_tried(page):
    """The count of new matches keeps rising after a batch while each match is tried on the functions with the
    same code. The page says so, so it doesn't look like something is stuck."""
    reset(porting=41)
    page.goto(BASE)
    page.wait_for_function("document.getElementById('submit-note').textContent.includes('still trying 41 look-alikes')")
    reset()
    page.reload()
    page.wait_for_function("document.getElementById('submit-note').textContent.length > 0")
    assert "look-alike" not in page.text_content("#submit-note")


def test_game_files_subtitles_and_their_sound(page):
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('_021.p3d') .a button")
    page.wait_for_selector("#gf-list .gf-prev .gf-line")
    assert page.text_content("#gf-list .gf-prev .gf-what").startswith("Subtitles")
    assert page.query_selector("#gf-list .gf-prev .gf-bl") is None            # nothing for Blender
    page.click("#gf-list .gf-prev button:has-text('Play the sound')")
    page.wait_for_selector("#gf-list .gf-prev audio")
    assert wait_for_calls("/api/game-files/sound")[-1][1]["path"].endswith("sounds/pc_020.rsd")


def test_game_files_movies_play_in_the_page(page):
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('.bik') .a button")
    page.wait_for_function("document.querySelector('#gf-list .gf-prev p[role=status]').textContent.includes('%')",
                           timeout=5000)
    page.wait_for_selector("#gf-list .gf-prev video", timeout=10000)
    assert "/api/game-files/movie?" in page.get_attribute("#gf-list .gf-prev video", "src")
    assert "kept for next time" in page.text_content("#gf-list .gf-prev p[role=status]")


def test_game_files_movies_without_ffmpeg_say_how_to_get_it(page):
    reset(no_ffmpeg=True)
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('.bik') .a button")
    page.wait_for_selector("#gf-list .gf-prev .gf-where")
    assert "FFmpeg" in page.text_content("#gf-list .gf-prev p[role=status]")
    page.fill("#gf-list .gf-where input", "C:\\ffmpeg\\bin\\ffmpeg.exe")
    page.click("#gf-list .gf-where button")
    page.wait_for_selector("#gf-list .gf-prev video", timeout=10000)


def test_ffmpeg_installs_with_one_click(page):
    """Install FFmpeg starts Windows' own installer in its own window; when it is done, Try again plays the movie."""
    reset(no_ffmpeg=True)
    _gf_copied(page)
    page.click("#gf-list .gf-row:has-text('.bik') .a button")
    page.click("#gf-list .gf-prev button:has-text('Install FFmpeg')")
    page.wait_for_function("document.querySelector('#gf-list .gf-prev p[role=status]').textContent.includes('installing FFmpeg')")
    assert calls("/api/game-files/ffmpeg-install")
    page.click("#gf-list .gf-prev button:has-text('Try again')")
    page.wait_for_selector("#gf-list .gf-prev video", timeout=10000)


def test_game_files_every_texture(page):
    _gf_copied(page)
    page.wait_for_selector("#gf-textures:not([hidden])")
    page.click("#gft-start")
    page.wait_for_function("document.getElementById('gft-status').textContent.startsWith('The PC')")
    assert page.is_visible("#gft-stop")
    page.wait_for_function("document.getElementById('gft-status').textContent.startsWith('Done')", timeout=10000)
    assert "7 sharper from another version, 172 that only other versions have" in page.text_content("#gft-status")
    page.click("#gft-open")
    page.wait_for_timeout(200)
    assert calls("/api/game-files/open")[-1][1] == {"folder": "textures"}


def test_game_files_speed(page):
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-speed:not([hidden])")
    assert "Use all 8 processor cores" in page.text_content("#gf-cores-text")
    assert "NVIDIA" in page.text_content("#gf-gpu-text")
    assert page.is_checked("#gf-use-cores") and page.is_checked("#gf-use-gpu")
    page.uncheck("#gf-use-cores")
    page.wait_for_timeout(200)
    assert calls("/api/game-files/speed")[-1][1] == {"use_cores": False, "use_gpu": True, "xbox_look": False, "fps": 30,
                                                     "city_hour": None, "city_weather": "clear"}


def test_game_files_stop(page):
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.click("#gf-start")
    page.wait_for_selector("#gf-stop:not([hidden])")
    page.click("#gf-stop")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Stopped')", timeout=10000)
    assert page.is_enabled("#gf-start") and page.is_hidden("#gf-stop")


def _gf_text(page, sel):
    return page.text_content(sel).strip()


def _gf_done(page):
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)


def test_game_files_no_copying_twice(page):
    """Copied once with these choices: the button says so and can't copy again; other choices take a second
    press; Stop can't cut the move into place in half."""
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.check("input[name=gf-mode][value=unique]")           # not the quick button's choices
    page.click("#gf-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Putting')"
                           " && document.getElementById('gf-stop').disabled", timeout=10000)
    assert "can’t be stopped" in _gf_text(page, "#gf-progress-text")
    _gf_done(page)
    assert _gf_text(page, "#gf-start") == "Copied ✓" and page.is_disabled("#gf-start")
    assert "Already copied like this" in _gf_text(page, "#gf-space")
    assert page.is_enabled("#gf-quick-start") and page.is_visible("#gf-check")
    page.click("#gf-check")                                     # every file there: nothing to do
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Already copied: every file')",
                           timeout=10000)
    assert len(calls("/api/game-files/start")) == 2 and page.is_disabled("#gf-start")
    page.check("input[name=gf-mode][value=every]")
    assert _gf_text(page, "#gf-start") == "Copy again with these choices" and page.is_hidden("#gf-check")
    page.click("#gf-start")
    assert _gf_text(page, "#gf-start") == "Press again to replace your copy"
    assert "stays as it is until the new one is ready" in _gf_text(page, "#gf-progress-text")
    assert len(calls("/api/game-files/start")) == 2
    page.click("#gf-start")
    _gf_done(page)
    assert calls("/api/game-files/start")[-1][1]["mode"] == "every" and _gf_text(page, "#gf-start") == "Copied ✓"
    page.click("#gf-quick-start")                               # a copy exists: the quick button asks too
    assert _gf_text(page, "#gf-quick-start") == "Press again to replace your copy"
    page.check("input[name=gf-folders][value=type]")            # changing a choice takes the question back
    assert _gf_text(page, "#gf-quick-start") == "Copy everything, PC first"
    assert len(calls("/api/game-files/start")) == 3


def test_game_files_missing_files_are_put_back(page):
    reset(gf_missing=True)
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.click("#gf-start")
    _gf_done(page)
    page.click("#gf-check")
    page.wait_for_selector("#gf-stop:not([hidden])")
    _gf_done(page)
    assert len(calls("/api/game-files/start")) == 2


def test_game_files_a_cut_off_copy_can_be_finished(page):
    reset(gf_interrupted=True)
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('The last copy was cut off')")
    assert _gf_text(page, "#gf-start") == "Finish the copy" and page.is_enabled("#gf-start")
    assert _gf_text(page, "#gf-quick-start") == "Finish the copy"
    page.click("#gf-start")
    _gf_done(page)
    assert _gf_text(page, "#gf-start") == "Copied ✓"


def test_game_files_one_click_for_blender(page):
    """"Copy everything, PC first": every version found, the PC-first layout, as in the game, in one click."""
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.wait_for_selector("#gf-quick:not([hidden])")
    page.uncheck("input[name=gf-version][value=ps2]")
    page.check("input[name=gf-mode][value=best]")
    page.check("input[name=gf-folders][value=type]")
    page.click("#gf-quick-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)
    assert calls("/api/game-files/start")[-1][1] == {"versions": ["xbox", "pc", "ps2", "prototype"], "mode": "pc",
                                                      "folders": "game"}
    assert page.is_checked("input[name=gf-mode][value=pc]")


def test_game_files_pc_first(page):
    """The PC first, then what only the others have: the choice reaches the server, PC/ and Not on the PC/ can be
    opened, and the other versions only offer their exclusives."""
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.check("input[name=gf-mode][value=pc]")
    page.click("#gf-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)
    assert calls("/api/game-files/start")[-1][1]["mode"] == "pc"
    page.wait_for_selector("#gf-result:not([hidden]) .gf-tab")
    sub = page.text_content("#gf-result-sub")
    assert "The PC first" in sub and "PC/ has the PC's" in sub and "came from Xbox" in sub
    assert page.is_visible("#gf-open-notpc") and page.is_hidden("#gf-open-best")
    page.click(".gf-tab:has-text('PC')")
    assert page.is_visible("#gf-open-version") and page.is_hidden("#gf-open-only")
    page.select_option("#gf-status", "picked")
    page.wait_for_function("[...document.querySelectorAll('#gf-list .st')].length > 0 && [...document.querySelectorAll('#gf-list .st')].every(e => e.textContent === 'copied')")
    page.click("#gf-open-notpc")
    page.wait_for_timeout(200)
    assert calls("/api/game-files/open")[-1][1] == {"folder": "notpc"}
    page.click(".gf-tab:has-text('PS2')")
    assert page.is_hidden("#gf-open-version")


def test_game_files_best_version_by_type(page):
    """The best version of each file, sorted by type: the choice reaches the server, then Best/ can be
    opened and each version's picks listed."""
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.check("input[name=gf-mode][value=best]")
    page.check("input[name=gf-folders][value=type]")
    page.click("#gf-start")
    page.wait_for_function("document.getElementById('gf-progress-text').textContent.startsWith('Done')", timeout=10000)
    assert calls("/api/game-files/start")[-1][1] == {"versions": ["xbox", "pc", "ps2", "prototype"], "mode": "best", "folders": "type"}
    page.wait_for_selector("#gf-result:not([hidden]) .gf-tab")
    assert "Best/ has" in page.text_content("#gf-result-sub") and "from PC" in page.text_content("#gf-result-sub")
    assert page.is_visible("#gf-open-best") and page.is_hidden("#gf-open-shared")
    page.click(".gf-tab:has-text('PC')")
    page.select_option("#gf-status", "picked")
    page.wait_for_function("[...document.querySelectorAll('#gf-list .st')].length > 0 && [...document.querySelectorAll('#gf-list .st')].every(e => e.textContent === 'best')")
    page.click("#gf-open-best")
    page.wait_for_timeout(200)
    assert calls("/api/game-files/open")[-1][1] == {"folder": "best"}
    assert page.is_hidden("#gf-open-version")                  # Best has no per-version folder, only exclusives
    page.click("#gf-open-only")
    page.wait_for_timeout(200)
    assert calls("/api/game-files/open")[-1][1] == {"folder": "only:pc"}


def test_page_runs_under_its_policy(browser):
    """The portal's Content-Security-Policy (tools/web_security.py) with nothing set aside: the page loads, its
    views and the workbench work, and the browser refuses nothing. (The other tests set the policy aside because
    Playwright's wait_for_function runs its check with eval, which the policy refuses.)"""
    reset()
    ctx = browser.new_context(viewport={"width": 1440, "height": 1000})
    ctx.add_init_script("window.__refused = []; document.addEventListener('securitypolicyviolation',"
                        " e => window.__refused.push(e.violatedDirective + ' ' + e.blockedURI));")
    outside = []
    ctx.on("request", lambda r: outside.append(r.url) if not r.url.startswith(BASE) and not r.url.startswith(("data:", "blob:")) else None)
    pg = ctx.new_page()
    errors = []
    pg.on("pageerror", lambda e: errors.append(str(e)))
    resp = pg.goto(BASE)
    csp = resp.headers["content-security-policy"]
    assert "frame-ancestors 'none'" in csp and "object-src 'none'" in csp and resp.headers["x-frame-options"] == "DENY"
    for _ in range(100):
        if "ONLINE" in (pg.text_content("#server-status-text") or "") and "Func" in (pg.text_content("#wb-title") or ""):
            break
        time.sleep(0.1)
    assert "Func" in pg.text_content("#wb-title")
    for view in ("dashboard", "scripts", "leaderboard", "how", "gamefiles", "sources", "workbench"):
        pg.click("#nav-" + view)
        time.sleep(0.3)
    fams = pg.evaluate("document.fonts.ready.then(() => [...document.fonts].filter(f => f.status === 'loaded').map(f => f.family))")
    assert any("Josefin Sans" in f for f in fams), fams
    assert pg.evaluate("window.__refused") == [], pg.evaluate("window.__refused")
    assert not errors, errors
    assert not [u for u in outside if "fonts.g" in u], outside
    ctx.close()


def test_other_sites_cant_frame_or_read_the_portal(browser):
    reset()
    ctx = browser.new_context()
    pg = ctx.new_page()
    pg.set_content(f'<iframe src="{BASE}" width="800" height="600"></iframe>')
    time.sleep(0.6)
    assert not pg.frames[1].url.startswith(BASE.rstrip("/"))        # refused: the browser shows its error page
    with urllib.request.urlopen(BASE + "api/state") as r:           # nor embed its answers in their pages
        assert r.headers["Cross-Origin-Resource-Policy"] == "same-origin" and r.headers["X-Frame-Options"] == "DENY"
        assert "default-src 'none'" in r.headers["Content-Security-Policy"]
    ctx.close()


def test_the_dashboard_lists_what_is_set_up_and_what_is_missing(page):
    page.click(".side-btn:has-text('Dashboard')")
    page.wait_for_selector("#setup-card:not([hidden])")
    assert page.text_content("#setup-stat") == "2 of 3 ready"
    rows = page.locator("#setup-list li")
    assert rows.count() == 3 and "ok" in rows.nth(0).get_attribute("class")
    last = rows.nth(2)
    assert "todo" in last.get_attribute("class") and "Blender" in last.text_content()
    assert "blender.org" in last.text_content() and "Missing" in last.text_content()


def test_functions_the_specs_describe_have_their_own_list(page):
    page.click("#nav-versions")              # the specs describe the Xbox game's functions
    page.select_option("#lane-filter", "IN_GUIDE")
    end = time.monotonic() + 5.0                              # the list's own refresh may still be on its way
    while calls("/api/queue")[-1:] and calls("/api/queue")[-1][1].get("lane") != "IN_GUIDE" and time.monotonic() < end:
        time.sleep(0.05)
    page.wait_for_function("!Array.from(document.querySelectorAll('#view-workbench .sym, #view-workbench code'))"
                           ".some((e) => e.textContent.includes('EasyFunc'))")
    assert calls("/api/queue")[-1][1].get("lane") == "IN_GUIDE"


def test_the_pc_first_layout_is_the_default(page):
    assert page.is_checked("input[name=gf-mode][value=pc]")
    assert "Recommended" in page.text_content("label.gf-mode:has(input[value=pc]) b")
    assert page.evaluate("document.querySelector('input[name=gf-mode]').value") == "pc"      # and it comes first


def test_finding_a_cutscene_by_name(page):
    page.evaluate("""() => { GF_SCENES = [{name: 'NIS_01_intro', then: ['NIS_01_part2']}, {name: 'NIS_07_bank'},
                                          {name: 'NIS_12_boat'}]; fillGfScenes(); }""")
    assert page.locator("#gfb-scene option").count() == 3 and page.text_content("#gfb-scene-count") == "3 cutscenes"
    page.evaluate("() => { const f = document.getElementById('gfb-scene-find'); f.value = 'BANK'; fillGfScenes(); }")
    assert page.locator("#gfb-scene option").all_text_contents() == ["NIS_07_bank"]
    assert page.text_content("#gfb-scene-count") == "1 of 3 cutscenes"
    page.evaluate("() => { const f = document.getElementById('gfb-scene-find'); f.value = 'part2'; fillGfScenes(); }")
    assert page.locator("#gfb-scene option").all_text_contents() == ["NIS_01_intro, then NIS_01_part2"]
    page.evaluate("() => { const f = document.getElementById('gfb-scene-find'); f.value = 'zzz'; fillGfScenes(); }")
    assert page.locator("#gfb-scene option").all_text_contents() == ["No cutscene with that in its name"]
    assert page.is_disabled("#gfb-scene-open")


def test_game_files_open_on_the_pc_and_say_how_many_of_each_kind_there_are(page):
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.click("#gf-start")
    _gf_done(page)
    page.wait_for_selector("#gf-tabs .gf-tab")
    assert page.text_content("#gf-tabs .gf-tab[aria-selected=true]") == "PC"          # not just the first tab
    tiles = page.eval_on_selector_all("#gf-kinds .gf-kind", "els => els.map(e => e.innerText.replace(/\\s+/g, ' '))")
    assert tiles and all(" only in this version" in t for t in tiles)
    assert not any(t.startswith("0 ") for t in tiles)                                 # the big number is how many it has
    page.click("#gf-tabs .gf-tab:has-text('Xbox')")
    page.wait_for_function("document.getElementById('gfb-version-note').textContent.includes('pick PC here')")


def test_a_cutscenes_pieces_are_one_row_until_asked_for(page):
    page.goto(BASE + "#gamefiles")
    page.wait_for_selector("#gf-versions .gf-ver")
    page.click("#gf-start")
    _gf_done(page)
    page.wait_for_selector("#gf-list .gf-row")
    rows = [{"path": f"cement.rcf/art/nis/MNIS_AMB_Tony_Beaten_by_Cops/stream{i}.p3d", "kind": "animations", "size": 1000,
             "status": "changed", "placed": "PC", "picked": False} for i in range(4)]
    rows.append({"path": "cement.rcf/art/nis/MNIS_Bank/stream0.p3d", "kind": "animations", "size": 500,
                 "status": "changed", "placed": "PC", "picked": False})
    rows.append({"path": "cement.rcf/art/other/walk.p3d", "kind": "animations", "size": 10, "status": "changed",
                 "placed": "PC", "picked": False})
    page.route("**/api/game-files/list*", lambda r: r.fulfill(json={"ok": True, "files": rows, "total": len(rows),
                                                                     "kinds": {"animations": len(rows)}}))
    page.evaluate("loadGfList()")
    page.wait_for_selector("#gf-list .gf-scene")
    shown = page.locator("#gf-list .gf-row:visible")
    assert shown.count() == 3                                       # one for each cutscene, one for the other file
    lead = page.locator("#gf-list .gf-scene").first
    assert "in 4 files that belong together" in lead.text_content()
    assert lead.locator(".p").text_content().startswith("cement.rcf/art/nis/MNIS_AMB_Tony_Beaten_by_Cops/")
    assert "stream0" not in lead.locator(".p").inner_text() and lead.locator(".z").text_content() == "4 KB"
    assert page.locator("#gf-list .gf-scene").nth(1).locator(".gf-pieces").is_hidden()   # a cutscene in one file
    lead.locator(".gf-pieces").click()
    assert page.locator("#gf-list .gf-row:visible").count() == 6 and lead.locator(".gf-pieces").text_content() == "Hide the files"
    lead.locator(".gf-pieces").click()
    assert page.locator("#gf-list .gf-row:visible").count() == 3
    page.unroute("**/api/game-files/list*")


def test_the_ai_is_told_what_the_specs_say_and_to_name_things(page):
    sign_in(page)
    prompts = []

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "reply": "GIVE UP: enough", "used_model": "m"})

    page.route("**/api/fast-synthesize", lambda r: r.fulfill(json={"ok": False}))
    page.route("**/api/ai-proxy", ai)
    page.evaluate("""() => { currentTask.guide = {what_it_does: 'Works out the name key of a text.', spec: 'docs/cleanroom/SPEC-006.md',
                                                  low_confidence: false}; }""")
    page.fill("#ai-key", "test-key")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('The AI stopped')", timeout=30000)
    assert "from the project's specs (checked on the game): Works out the name key of a text." in prompts[0]
    assert "NAMES: the byte-for-byte match always comes first" in prompts[0] and "a guessed name that sounds sure is worse" in prompts[0]
    page.evaluate("() => { currentTask.guide = {what_it_does: 'Maybe draws the HUD.', spec: '', low_confidence: true}; }")
    page.click("#btn-step2-ai")
    for _ in range(100):
        if len(prompts) >= 2:
            break
        page.wait_for_timeout(100)
    assert "NOT checked against this code; trust the disassembly over it): Maybe draws the HUD." in prompts[1]


def test_a_matched_function_says_what_is_left_to_name(page):
    page.evaluate("""() => { renderReadable({readable: {grade: 'matched', left: 3, stand_ins: ['sub_001B0920', 'DAT_0045418C'], raw_addresses: 1}}); }""")
    text = page.inner_text("#wb-readable")
    assert "Matched byte for byte. 3 things left to name" in text and "sub_001B0920, DAT_0045418C" in text
    assert "1 place works on a raw address" in text and "the better version is kept if it still matches" in text
    page.evaluate("() => { renderReadable({readable: {grade: 'readable', left: 0, stand_ins: [], raw_addresses: 0}}); }")
    assert page.inner_text("#wb-readable") == "Matched, and it reads as finished C++."
    page.evaluate("() => { renderReadable({}); }")
    assert page.is_hidden("#wb-readable")
    assert page.locator("#lane-filter option[value=NEEDS_NAMES]").count() == 1


def test_the_ai_sees_its_classmates_and_the_run_is_metered(page):
    sign_in(page)
    prompts = []

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "reply": "GIVE UP: enough" if len(prompts) > 1 else "```cpp\nint f() { return 1; }\n```",
                            "used_model": "m"})

    page.route("**/api/fast-synthesize", lambda r: r.fulfill(json={"ok": False}))
    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", lambda r: r.fulfill(json={"ok": True, "is_exact": False, "matched_bytes": 2, "total_bytes": 12,
                                                           "match_percent": 16.7, "diff_details": [], "compiled_hex": "90"}))
    page.evaluate("""() => { currentTask.neighbours = [{symbol: 'core::Timer::vfunc_02', va: '0x00401200', size: 31,
        build: 'the retail Xbox game', code: 'class Timer { public: int m_ticks; };'}];
        currentTask.callees = [{va: '0x004310C0', symbol: 'sub_004310C0', what: 'Adds a node.',
                                decl: 'int Class_004310C0::sub_004310C0(int a1, int a2, int a3)'}]; }""")
    page.fill("#ai-key", "test-key")
    page.fill("#ai-price-in", "2")
    page.fill("#ai-price-out", "10")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('The AI stopped')", timeout=30000)
    assert "Already matched in the same class" in prompts[0]
    assert "Functions it calls that are already matched" in prompts[0]
    assert "// 0x004310C0: int Class_004310C0::sub_004310C0(int a1, int a2, int a3)   (Adds a node.)" in prompts[0]
    assert "// core::Timer::vfunc_02 (0x00401200, 31 bytes, the retail Xbox game)" in prompts[0] and "int m_ticks;" in prompts[0]
    meter = page.inner_text("#ai-meter")
    sent = round(sum(len(p) for p in prompts) / 4)
    assert meter.startswith("This run: 2 tries") and f"{sent:,} tokens sent" in meter and "at your prices" in meter
    assert "isn't counted here" in meter
    page.fill("#ai-price-in", "")
    page.fill("#ai-price-out", "")
    assert "at your prices" not in page.inner_text("#ai-meter")



def test_names_pass_keeps_only_a_clearer_exact_version(page):
    """Ask the AI to name them: the bytes stay fixed, and what the portal refuses goes back to the AI."""
    sign_in(page)
    prompts, sent = [], []

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "used_model": "m",
                            "reply": "```cpp\nint named_%d() { return 1; }\n```" % len(prompts)})

    def verify(route):
        body = json.loads(route.request.post_data)
        sent.append(body)
        kept = len(sent) > 1
        task = page.evaluate("() => JSON.parse(JSON.stringify(currentTask))")
        task["readable"] = {"grade": "matched", "stand_ins": ["m_Field08"], "raw_addresses": 0, "left": 1}
        route.fulfill(json={"ok": True, "is_exact": True, "matched_bytes": 12, "total_bytes": 12, "match_percent": 100,
                            "diff_details": [], "revised": kept, "task": task,
                            "not_kept": "" if kept else "It leaves 3 thing(s) to name; the stored text leaves 3."})

    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", verify)
    page.evaluate("""() => { Object.assign(currentTask, {status: 'VERIFIED', can_rename: true,
        names_to_use: [{now: 'sub_0011E4A0', name: 'Weapon::Reload'}],
        readable: {grade: 'matched', stand_ins: ['sub_0011E4A0', 'm_Field08', 'a1'], raw_addresses: 0, left: 3}});
        setEditor('void sub_00401000(int a1) { sub_0011E4A0(); }'); renderReadable(currentTask); }""")
    assert page.inner_text("#btn-ai-names") == "Ask the AI to name them"
    page.click("#btn-ai-names")
    assert "Paste an API key" in page.inner_text("#verify-status") and not prompts
    page.fill("#ai-key", "test-key")
    page.click("#btn-ai-names")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('Names improved')", timeout=30000)
    assert "already verified" in prompts[0] and "void sub_00401000(int a1) { sub_0011E4A0(); }" in prompts[0]
    assert "sub_0011E4A0 is Weapon::Reload" in prompts[0] and "Stand-in names still in it: sub_0011E4A0, m_Field08, a1." in prompts[0]
    assert "was not kept: It leaves 3 thing(s) to name" in prompts[1]
    assert all(b["keep_revision"] and b["only_if_clearer"] for b in sent) and len(sent) == 2
    assert "1 left to name (was 3)" in page.inner_text("#verify-status")
    assert page.input_value("#wb-editor") == "int named_2() { return 1; }"
    page.evaluate("() => { currentTask.can_rename = false; renderReadable(currentTask); }")
    assert page.locator("#btn-ai-names").count() == 0           # text that comes from a source file is changed there


def test_easy_pass_runs_in_the_background_and_reports(page):
    """Match the easy ones: no AI, started with one confirmation, followed until it is done."""
    sign_in(page)
    asked = []
    page.on("dialog", lambda d: (asked.append(d.message), d.accept()))
    assert page.inner_text("#btn-easy") == "Match the easy ones"
    page.click("#btn-easy")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('Easy pass finished')", timeout=30000)
    assert "No AI is used" in asked[0] and "stop it at any time" in asked[0]
    assert "3 of 40 functions matched" in page.inner_text("#verify-status") and "matched, not yet named" in page.inner_text("#verify-status")
    assert page.inner_text("#btn-easy") == "Match the easy ones"


MATCHED = """() => { Object.assign(currentTask, {status: 'VERIFIED', can_rename: true,
    readable: {grade: 'matched', stand_ins: ['m_Field08', 'a1'], raw_addresses: 0, left: 2}});
    setEditor('void sub_00401000(int a1) { m_Field08 = a1; }'); updateTaskUI(currentTask, {keepEditor: true}); }"""


def test_a_matched_function_is_named_in_the_portal(page):
    sign_in(page)
    page.evaluate(MATCHED)
    answers = iter(["Weapon::SetAmmo", "It stores its argument in the ammo count the HUD reads."])
    page.on("dialog", lambda d: d.accept(next(answers)))
    assert page.inner_text("#btn-name-fn") == "Name this function"
    page.click("#btn-name-fn")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('Named Weapon::SetAmmo')")
    sent = calls("/api/name")[-1][1]
    assert sent["name"] == "Weapon::SetAmmo" and sent["why"].startswith("It stores") and sent["id"]
    page.evaluate("() => { currentTask.status = 'VERIFIED'; renderKnownName(currentTask); }")   # (the mock's copy isn't matched)
    assert "Named Weapon::SetAmmo (named by Tester)" in page.inner_text("#wb-name")
    assert page.inner_text("#btn-name-fn") == "Change the name"


def _names_ai(page, prompts, names):
    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "used_model": "m", "reply":
                            "FUNCTION NAME: Weapon::SetAmmo | It stores its argument in the member the HUD reads.\n"
                            "```cpp\nvoid sub_00401000(int ammo) { m_ammo = ammo; }\n```"})

    def verify(route):
        task = page.evaluate("() => JSON.parse(JSON.stringify(currentTask))")
        task["readable"] = {"grade": "readable", "stand_ins": [], "raw_addresses": 0, "left": 0}
        route.fulfill(json={"ok": True, "is_exact": True, "matched_bytes": 9, "total_bytes": 9, "match_percent": 100,
                            "diff_details": [], "revised": True, "not_kept": "", "task": task})

    def name(route):
        names.append(json.loads(route.request.post_data))
        route.fulfill(json={"ok": True})

    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", verify)
    page.route("**/api/name", name)


def test_an_ai_match_is_followed_by_a_names_pass(page):
    """Auto-Decompile that matches asks once more, for names only, and records the name the AI gives the function."""
    sign_in(page)
    page.fill("#ai-key", "test-key")
    prompts, names = [], []
    _names_ai(page, prompts, names)
    page.evaluate("() => { window.__matched = %s; runAiAutoSolve = async () => { window.__matched(); setStatus('Matched 9/9 bytes.', 'ok'); return true; }; }" % MATCHED)
    assert page.is_checked("#ai-names-after")
    page.evaluate("() => solveThenName()")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('reads as finished C++')", timeout=30000)
    assert len(prompts) == 1 and "NameItDeserves | one sentence" in prompts[0] and "already verified" in prompts[0]
    assert names[0]["name"] == "Weapon::SetAmmo" and names[0]["why"].endswith("(suggested by " + page.evaluate("() => getAiConfig().model") + ")")
    page.uncheck("#ai-names-after")
    page.evaluate("() => solveThenName()")
    page.wait_for_timeout(600)
    assert len(prompts) == 1 and "Matched 9/9 bytes." in page.inner_text("#verify-status")      # the box is off: no extra request


def test_names_batch_goes_through_matched_functions(page):
    sign_in(page)
    page.fill("#ai-key", "test-key")
    prompts, names = [], []
    _names_ai(page, prompts, names)
    ids = [t["id"] for t in json.loads(urllib.request.urlopen(BASE + "api/queue").read())["items"][:2]]
    assert len(ids) == 2

    def task(route):
        body = route.fetch().json()
        body["task"].update(status="VERIFIED", can_rename=True, claimed_by="", starter_cpp="void sub_00401000(int a1) { m_Field08 = a1; }",
                            readable={"grade": "matched", "stand_ins": ["m_Field08", "a1"], "raw_addresses": 0, "left": 2})
        route.fulfill(json=body)

    page.route("**/api/task?*", task)
    page.route("**/api/names-queue", lambda r: r.fulfill(json={"ok": True, "total": 7, "ids": ids}))
    asked = []
    page.on("dialog", lambda d: (asked.append(d.message), d.accept()))
    page.click("#btn-names-batch")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('Naming finished')", timeout=60000)
    assert "7 matched functions still have things to name" in asked[0] and "bytes stay fixed" in asked[0]
    assert "2 of 2 functions read better now" in page.inner_text("#verify-status")
    assert len(prompts) == 2 and len(names) == 2 and page.inner_text("#btn-names-batch") == "Name the matched ones"


def test_ai_replies_that_are_only_part_of_a_file(page):
    """An AI that answers with the function alone (or cuts the file into several blocks) is not sent to the compiler as is."""
    got = page.evaluate("""() => {
      const F = '`'.repeat(3);
      const decl = 'class Car { public: void Honk(); int m_horn; };';
      const fn = 'void Car::Honk() { m_horn = 1; }';
      const t = {symbol: 'Car::Honk'};
      return {
        split: extractCppBlock('First the class:\\n' + F + 'cpp\\n' + decl + '\\n' + F + '\\nthen:\\n' + F + 'cpp\\n' + fn + '\\n' + F),
        whole: extractCppBlock(F + 'cpp\\n' + decl + '\\n' + fn + '\\n' + F + '\\nThe line that matters:\\n' + F + 'cpp\\nm_horn = 1;\\n' + F),
        one: extractCppBlock(F + 'cpp\\n' + fn + '\\n' + F),
        frag: [isFragment(fn, t), isFragment(decl + fn, t), isFragment('// class Car\\n' + fn, t),
               isFragment('void sub_00011000() {}', {symbol: 'sub_00011000'}), isFragment('struct Car { void Honk(); };' + fn, t)],
      };
    }""")
    assert got["split"].startswith("class Car") and got["split"].endswith("void Car::Honk() { m_horn = 1; }")
    assert got["whole"] == "class Car { public: void Honk(); int m_horn; };\nvoid Car::Honk() { m_horn = 1; }"
    assert got["one"] == "void Car::Honk() { m_horn = 1; }"
    assert got["frag"] == [True, False, True, False, False]


def test_wrong_reference_is_only_reported_when_the_rest_lines_up(page):
    got = page.evaluate("""() => [
      onlyReferencesDiffer({matched_bytes: 37, total_bytes: 41, reloc_mismatch: ['+0x6: ...']}),
      onlyReferencesDiffer({matched_bytes: 29, total_bytes: 41, reloc_mismatch: ['+0x6: ...']}),
      onlyReferencesDiffer({matched_bytes: 10, total_bytes: 114, reloc_mismatch: ['a', 'b']}),
      onlyReferencesDiffer({matched_bytes: 41, total_bytes: 41, reloc_mismatch: []}),
      buildDiffFeedback({matched_bytes: 29, total_bytes: 41, reloc_mismatch: ['+0x6: named for 0x003FD9D8'], diff_details: []}, 'Your code').includes('Wrong references'),
      buildDiffFeedback({matched_bytes: 37, total_bytes: 41, reloc_mismatch: ['+0x6: named for 0x003FD9D8'], diff_details: []}, 'Your code').includes('Wrong references'),
    ]""")
    assert got == [True, False, False, False, False, True]


REPORT = {"id": "a1b2c3d4", "when": "2026-12-05T21:00:00", "where": "POST /api/verify",
          "summary": "ValueError: bad size", "setup": "portal abc12345 · Python 3.12.0 · Windows 11",
          "detail": "Traceback (most recent call last):\n  File \"<project>/portal/x.py\"\nValueError: bad size",
          "issue_url": "https://github.com/scarface-decomp/scarface_decomp/issues/new?title=%5Bportal+a1b2c3d4%5D",
          "search_url": "https://github.com/scarface-decomp/scarface_decomp/issues?q=is%3Aissue+a1b2c3d4",
          "times": 1, "source": "server"}


def test_a_server_error_offers_a_report_and_sends_nothing_itself(page):
    """When the portal answers with an error report, the page shows it with a ready-made GitHub issue and a
    search for duplicates. It opens nothing and sends nothing until the person presses a button."""
    import json as _json
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    assert page.is_hidden("#err-report")
    page.route("**/api/zz-broken", lambda r: r.fulfill(status=500, content_type="application/json",
               body=_json.dumps({"ok": False, "error": "Server error: ValueError: bad size", "report": REPORT})))
    page.evaluate("apiFetchJson('/api/zz-broken')")
    page.wait_for_selector("#err-report:not([hidden])")
    assert page.text_content("#err-report-what") == "ValueError: bad size"
    assert "a1b2c3d4" in page.text_content("#err-report-meta") and "POST /api/verify" in page.text_content("#err-report-meta")
    assert page.get_attribute("#err-report-send", "href") == REPORT["issue_url"]
    assert page.get_attribute("#err-report-search", "href") == REPORT["search_url"]
    assert page.get_attribute("#err-report-send", "target") == "_blank"
    assert "Nothing is sent unless you press Report" in page.text_content("#err-report .err-note")
    assert "<project>/portal/x.py" in page.text_content("#err-report-detail")
    assert len(page.context.pages) == 1                                 # no tab was opened for them
    page.click("#err-report >> text=Dismiss")
    assert page.is_hidden("#err-report")
    page.evaluate("apiFetchJson('/api/zz-broken')")                     # the same bug again: don't nag
    page.wait_for_timeout(300)
    assert page.is_hidden("#err-report")


def test_a_script_error_on_the_page_is_reported_the_same_way(page):
    import json as _json
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    sent = []
    rep = dict(REPORT, id="0badc0de", where="the page: view-workbench", source="page")

    def answer(route):
        sent.append(_json.loads(route.request.post_data))
        route.fulfill(status=200, content_type="application/json", body=_json.dumps({"ok": True, "report": rep}))
    page.route("**/api/client-error", answer)
    page.evaluate("setTimeout(() => { throw new Error('queue row has no id'); }, 0)")
    page.wait_for_selector("#err-report:not([hidden])")
    assert "0badc0de" in page.text_content("#err-report-meta")
    assert len(sent) == 1 and "queue row has no id" in sent[0]["message"] and "pin" not in sent[0]
    # a request that was cancelled, or one the portal could not be reached for, is not a script error
    page.click("#err-report >> text=Dismiss")
    page.evaluate("(() => { Promise.reject(Object.assign(new Error('gone'), {name: 'AbortError'})); })()")
    page.evaluate("(() => { Promise.reject(Object.assign(new Error('cannot reach'), {status: 0})); })()")
    page.wait_for_timeout(300)
    assert len(sent) == 1
    page.errors.clear()                                                 # the three errors above were the test's own


def test_ai_run_starts_from_a_matched_twins_code(page):
    """A PC function that opened with its matched Xbox version's code: Auto-Decompile compiles that code, then
    the code written from this function's own bytes. On a tie the AI starts from the Xbox code."""
    sign_in(page)
    twin = "// from the Xbox version\nint twin() { return 7; }"
    page.evaluate("(code) => { currentTask.starter_kind = 'counterpart'; currentTask.best_matched_bytes = 0;"
                  " editorEl().value = code; }", twin)
    prompts, compiled, synth = [], [], []

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "reply": "GIVE UP: done.", "used_model": "m"})

    def verify(route):
        code = json.loads(route.request.post_data)["cpp_code"]
        compiled.append(code)
        route.fulfill(json={"ok": True, "is_exact": False, "matched_bytes": 3, "total_bytes": 12, "match_percent": 25,
                            "diff_details": [{"idx": 3, "status": "diff", "target": "C3", "compiled": "90"}],
                            "compiled_hex": "90"})

    page.route("**/api/fast-synthesize", lambda r: (synth.append(1), r.fulfill(json={"ok": True, "cpp_code": "int synth() { }"})))
    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", verify)
    page.fill("#ai-key", "test-key")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('The AI stopped')", timeout=30000)
    assert synth == [1] and compiled and compiled[0].strip() == twin.strip() and len(compiled) == 2
    assert "matched Xbox version of this function" in prompts[0] and "int twin() { return 7; }" in prompts[0]
    assert "FOR REFERENCE ONLY" not in prompts[0]                       # it is the starting code already
    assert "int twin() { return 7; }" in page.input_value("#wb-editor")


def test_an_xbox_version_is_a_reference_when_this_functions_own_code_does_better(page):
    """When the code written from the PC function's own bytes matches more, the AI starts from that, and the
    Xbox version's code is in the prompt as a reference."""
    sign_in(page)
    twin = "// from the Xbox version\nint twin() { return 7; }"
    page.evaluate("(code) => { currentTask.starter_kind = 'counterpart'; currentTask.best_matched_bytes = 0;"
                  " editorEl().value = code; }", twin)
    prompts = []

    def ai(route):
        prompts.append(json.loads(route.request.post_data)["prompt"])
        route.fulfill(json={"ok": True, "reply": "GIVE UP: done.", "used_model": "m"})

    def verify(route):
        code = json.loads(route.request.post_data)["cpp_code"]
        n = 9 if "synth" in code else 3
        route.fulfill(json={"ok": True, "is_exact": False, "matched_bytes": n, "total_bytes": 12, "match_percent": n * 8,
                            "diff_details": [{"idx": 11, "status": "diff", "target": "C3", "compiled": "90"}],
                            "compiled_hex": "90"})

    page.route("**/api/fast-synthesize", lambda r: r.fulfill(json={"ok": True, "cpp_code": "int synth() { }"}))
    page.route("**/api/ai-proxy", ai)
    page.route("**/api/verify", verify)
    page.fill("#ai-key", "test-key")
    page.click("#btn-step2-ai")
    page.wait_for_function("document.getElementById('verify-status').textContent.includes('The AI stopped')", timeout=30000)
    assert "Current best C++ (9/" in prompts[0] and "int synth() { }" in prompts[0]
    assert "FOR REFERENCE ONLY" in prompts[0] and "int twin() { return 7; }" in prompts[0]


def test_a_tip_for_the_ai_goes_into_its_prompt_for_that_function(page):
    """The person's tip for a function is sent with every try on it, and stays with that function."""
    sign_in(page)
    page.fill("#ai-tip", "It's one field registered per call, in order.")
    prompt = page.evaluate("() => buildAiPrompt(currentTask, 'int f();', 0, [], '')")
    assert "A TIP FROM THE PERSON WORKING ON THIS FUNCTION" in prompt and "one field registered per call" in prompt
    other = page.evaluate("() => buildAiPrompt(Object.assign({}, currentTask, {id: 'pc_00000000'}), 'int f();', 0, [], '')")
    assert "A TIP FROM THE PERSON" not in other


def test_workbench_is_the_pc_game_and_other_versions_have_their_own_page(page):
    """The Workbench asks for the PC game's functions; "Other versions" is the same page for the rest, with its own
    list of views."""
    page.wait_for_function("document.getElementById('wb-title').textContent.includes('Func')")
    page.evaluate("switchView('workbench')")
    page.wait_for_function("document.querySelector('#view-workbench .card-title').textContent === 'PC functions'")
    pc_lanes = page.eval_on_selector_all("#lane-filter option", "els => els.map(e => e.value)")
    assert "XB_TWIN_DONE" in pc_lanes and "PS2" not in pc_lanes and "Shared Engine" not in pc_lanes
    page.select_option("#lane-filter", "ALL")
    page.wait_for_function("() => true")
    assert calls("/api/queue")[-1][1]["game"] == "pc"
    page.click("#nav-versions")
    page.wait_for_function("document.querySelector('#view-workbench .card-title').textContent === 'Other versions'")
    other = page.eval_on_selector_all("#lane-filter option", "els => els.map(e => e.value)")
    assert "Shared Engine" in other and "PS2" in other and "XB_TWIN_DONE" not in other
    page.wait_for_function("() => true")
    page.wait_for_timeout(500)
    assert calls("/api/queue")[-1][1]["game"] == "other"
    assert page.get_attribute("#nav-versions", "aria-current") == "page"


def test_someone_new_starts_on_the_smallest_pc_functions_and_a_returning_list_is_kept(page):
    """No saved list: the PC page starts on the smallest first. Change it, and it is what comes back next time."""
    page.evaluate("Object.keys(localStorage).filter(k => k.startsWith('sf_wb_prefs_')).forEach(k => localStorage.removeItem(k))")
    page.evaluate("fillLaneMenu()")
    assert page.input_value("#sort-filter") == "SIZE_ASC"
    page.select_option("#sort-filter", "SIZE_DESC")
    page.evaluate("fillLaneMenu()")
    assert page.input_value("#sort-filter") == "SIZE_DESC"


def test_the_ai_settings_fold_into_one_line_once_a_key_is_in(page):
    page.evaluate("document.getElementById('ai-key').value = ''; updateAiFold(true)")
    assert page.evaluate("document.getElementById('ai-fold').open") is True
    assert "no key yet" in page.text_content("#ai-fold-status")
    page.evaluate("document.getElementById('ai-key').value = 'k-123'; saveAiSettings(); updateAiFold(true)")
    assert page.evaluate("document.getElementById('ai-fold').open") is False
    assert "key ready" in page.text_content("#ai-fold-status")


def test_the_dashboard_says_how_to_start_or_where_you_left_off(page):
    page.evaluate("signOutContributor && signOutContributor()")
    page.evaluate("renderYouCard()")
    page.wait_for_function("document.getElementById('you-title').textContent === 'New here?'")
    assert "Start with a quick one" in page.text_content("#you-body")
    sign_in(page)
    page.evaluate("renderYouCard()")
    page.wait_for_function("document.getElementById('you-title').textContent === 'Your work'")


def test_the_buttons_that_work_through_a_list_sit_with_the_list(page):
    assert page.evaluate("!!document.querySelector('.run-many #btn-autopilot') && !!document.querySelector('.run-many #btn-easy')"
                         " && !!document.querySelector('.run-many #btn-names-batch')")
    assert page.evaluate("!document.querySelector('.step-bar #btn-autopilot')")


def test_batch_run_is_in_the_step_bar_too(page):
    """The step bar has its own Batch Run, the same as the list's: both show the same state."""
    sign_in(page)
    assert page.inner_text("#btn-step-batch") == "Batch Run" == page.inner_text("#btn-autopilot")
    page.evaluate("() => { isBusy = true; syncWorkflowButtons(); }")
    assert page.is_disabled("#btn-step-batch") and page.is_disabled("#btn-autopilot")
    page.evaluate("() => { isBusy = false; autopilotRunning = true; syncWorkflowButtons(); }")
    assert page.inner_text("#btn-step-batch") == "Stop Batch" and not page.is_disabled("#btn-step-batch")
    page.evaluate("() => { autopilotRunning = false; syncWorkflowButtons(); }")


def test_the_patch_note_is_shown_and_sent_to_the_ai(page):
    sign_in(page)
    note = page.evaluate("() => { currentTask.patch_note = 'Changed by the official 1.00.2 patch: x.'; return lookalikeNote(currentTask); }")
    assert "Changed by the official 1.00.2 patch" in note
    prompt = page.evaluate("() => buildAiPrompt(currentTask, 'int f();', 0, [], '')")
    assert "History of this function: Changed by the official 1.00.2 patch" in prompt


def test_a_name_one_letter_off_asks_did_you_mean(page):
    """Signing in with a new name one letter off a contributor's asks first: OK signs in as them, Cancel starts
    the new name."""
    sent = []

    def login(route):
        body = json.loads(route.request.post_data)
        sent.append(body)
        if body["user"] == "RRutherrford (Founder)" and not body.get("confirm_new"):
            route.fulfill(json={"ok": False, "error": "did you mean", "similar": "RRutherrfordd (Founder)"})
        else:
            route.fulfill(json={"ok": True, "message": "OK"})
    page.route("**/api/login", login)
    page.once("dialog", lambda d: d.accept())
    sign_in(page, "RRutherrford (Founder)", "pin-1234")
    assert page.inner_text("#auth-user-label") == "RRutherrfordd (Founder)"
    assert [b["user"] for b in sent] == ["RRutherrford (Founder)", "RRutherrfordd (Founder)"]
    page.evaluate("signOutContributor()")
    sent.clear()
    page.once("dialog", lambda d: d.dismiss())
    sign_in(page, "RRutherrford (Founder)", "pin-1234")
    assert page.inner_text("#auth-user-label") == "RRutherrford (Founder)" and sent[-1].get("confirm_new") is True


def test_update_pill_updates_and_goes_away(browser, server):
    reset(update="behind")
    ctx, pg = fresh_page(browser)
    pg.goto(BASE + "#workbench")
    wait_until_loaded(pg)
    pg.wait_for_selector("#update-pill", state="visible")
    assert "1,290 NEW MATCHES" in pg.text_content("#update-pill")
    pg.click("#update-pill")
    assert "keeps everything saved on this computer" in pg.text_content("#sd-body")
    pg.click("#sd-actions button:has-text('Update now')")
    pg.wait_for_function("document.getElementById('sd-title').textContent === 'Updated from GitHub'")
    assert "Your own unsent work was kept" in pg.text_content("#sd-body")
    pg.wait_for_selector("#update-pill", state="hidden")
    assert [c for c in calls("/api/update")]
    assert not pg.errors, pg.errors
    ctx.close()


def test_restart_pill_explains_and_does_not_update(browser, server):
    reset(update="restart")
    ctx, pg = fresh_page(browser)
    pg.goto(BASE + "#workbench")
    wait_until_loaded(pg)
    pg.wait_for_selector("#update-pill", state="visible")
    assert "RESTART THE PORTAL" in pg.text_content("#update-pill")
    pg.click("#update-pill")
    assert pg.text_content("#sd-title") == "Start the portal again"
    assert pg.query_selector("#sd-actions button:has-text('Update now')") is None    # nothing to press but Close
    assert not pg.errors, pg.errors
    ctx.close()


def test_no_pill_when_up_to_date(page):
    assert page.is_hidden("#update-pill")
