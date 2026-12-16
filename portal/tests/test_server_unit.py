"""Small parts of portal/decomp_portal_server.py that need no compiler or game files."""
import importlib
import json
import io
import sys

import pytest

import conftest


@pytest.fixture(scope="module")
def S():
    sys.path.insert(0, str(conftest.PORTAL))
    return importlib.import_module("decomp_portal_server")


class _GoneWriter(io.RawIOBase):
    def write(self, b):
        raise ConnectionAbortedError(10053, "An established connection was aborted")


def test_a_page_that_stopped_waiting_is_not_an_error(S, capsys):
    """Stop & Save (or a closed tab) drops the connection before the AI answer arrives. Writing the
    reply then fails; that must not print tracebacks or try to send a second, 500 reply."""
    h = S.Handler.__new__(S.Handler)
    h.wfile = _GoneWriter()
    h.request_version = "HTTP/1.1"
    h.requestline = "POST /api/ai HTTP/1.1"
    h.command = "POST"
    h.client_address = ("127.0.0.1", 1)
    h.close_connection = False
    h.log_request = lambda *a, **k: None
    h._json({"ok": True})
    assert h.close_connection is True
    out = capsys.readouterr()
    assert "Traceback" not in out.out + out.err


def test_saved_file_for_an_entry(S):
    import registry_outputs as RO
    assert RO.entry_path({"bin": "pc", "symbol": "CollisionBehaviourTypeGroup::vfunc_00"}).startswith("reconstructed_src/pc/")
    assert RO.entry_path({"bin": "xb", "symbol": "sub_001CDC80"}).startswith("reconstructed_src/xbox/")
    assert RO.entry_path({"bin": "nope", "symbol": "x"}) == ""


def test_maintainer_download_never_pushes_and_still_requires_login(S, monkeypatch):
    h = S.Handler.__new__(S.Handler)
    answers = []
    h._json = answers.append
    h._auth = lambda b: b.get("user")
    monkeypatch.setattr(S, "MAINTAINERS", {"Owner"})
    monkeypatch.setattr(S, "make_submission", lambda user: {"submitted_by": user, "count": 1})
    monkeypatch.setattr(S, "git_sync", lambda user: pytest.fail("unexpected publish"))
    h.post_export({})
    assert not answers
    h.post_export({"user": "Owner"})
    h.post_submit({"user": "Owner", "export_only": True})
    h.post_submit({"user": "Other"})
    assert [a["mode"] for a in answers] == ["file", "file", "file"]
    assert [a["bundle"]["submitted_by"] for a in answers] == ["Owner", "Owner", "Other"]


class _Img:
    """Just enough of BinaryImage: bytes at addresses."""
    def __init__(self, blobs):
        self.blobs = blobs

    def read(self, va, n):
        for base, data in self.blobs.items():
            if base <= va and va + n <= base + len(data):
                return data[va - base:va - base + n]
        return None


@pytest.mark.parametrize("code, ok", [
    (b"\xC3", True),                                    # void f() {}
    (b"\x56\x8B\xF1\x5E\xC3", True),                    # push esi; mov esi, ecx; pop esi; ret
    (b"\xE8\x00\x00\x00\x00\xCC", True),                # call to a function that does not return
    (b"\xFF\x24\x85\x00\x10\x00\x00\xCB\xCF", True),     # jmp [table]: the data after it is never run
    (b"\xCB", False),                                   # retf: never made from C++
    (b"\x3C\x8B", False),                               # cmp al, 8Bh and then nothing
    (b"\x05\x05\x02\x05\x05\xCC", False),               # a table of small numbers, then padding
    (b"\xC5\x10\x8B\x4D\x00\xC3", False),               # lds: the middle of another instruction
    (b"\xC2\x83\xC0", False),                           # "ret 0xC083": the tail of xor eax, edx / add eax, 1
    (b"\x33\xC0\xC2\x08\x00", True),                   # xor eax, eax; ret 8: an ordinary __stdcall return
])
def test_data_is_not_queued_as_a_function(code, ok):
    from sf_binaries import not_compiled_reason
    reason = not_compiled_reason(_Img({0x1000: code}), 0x1000, len(code))
    assert (reason == "") is ok, reason


def test_old_queues_lose_their_non_functions_once(S, tmp_path, monkeypatch):
    img = _Img({0x1000: b"\xC3", 0x2000: b"\xCB", 0x3000: b"\xCB"})
    monkeypatch.setattr(S, "image_for", lambda b: img)
    monkeypatch.setattr(S, "QUEUE_JSON", tmp_path / "q.json")
    import queue_builder
    monkeypatch.setattr(queue_builder, "settle_queue", lambda tasks, *a, **k: tasks)     # (its own test: test_overlaps.py)
    monkeypatch.setattr(S, "REPORTS_DIR", tmp_path)
    tasks = [{"bin": "xb", "fva_int": 0x1000, "size": 1}, {"bin": "xb", "fva_int": 0x2000, "size": 1},
             {"bin": "xb", "fva_int": 0x3000, "size": 1}]
    kept = S.drop_non_code(tasks, verified={"xb:0x00003000"})    # verified ones always stay
    assert [t["fva_int"] for t in kept] == [0x1000, 0x3000]
    assert all(t["code_check"] for t in kept)
    assert S.read_json(tmp_path / "q.json", None) == kept
    (tmp_path / "q.json").unlink()
    assert S.drop_non_code(kept, verified=set()) is kept and not (tmp_path / "q.json").exists()  # checked once


def test_prototype_functions_also_in_retail_are_left_out_of_the_queue(S, monkeypatch):
    """The queue lists the released game plus the prototype's own code. A prototype function with the
    same code as a retail one is matched along with it, and one with the same class method is an older
    version of it; both only show up in their own lane, when searched for, or once verified."""
    def task(i, b, symbol, group=""):
        return {"id": f"{b}{i}", "bin": b, "symbol": symbol, "lookalike_group": group, "status": "UNCLAIMED"}
    xb_same = task(1, "xb", "sub_00011000", "g1")
    proto_same = task(2, "proto", "sub_00022000", "g1")
    xb_method = task(3, "xb", "Car::Drive")
    proto_method = task(4, "proto", "Car::Drive")
    proto_own = task(5, "proto", "EditorTool::Draw")
    proto_pair = [task(6, "proto", "sub_00033000", "g2"), task(7, "proto", "sub_00034000", "g2")]
    tasks = [xb_same, proto_same, xb_method, proto_method, proto_own] + proto_pair
    monkeypatch.setattr(S, "GROUPS", {"g1": [xb_same, proto_same], "g2": proto_pair})
    monkeypatch.setattr(S, "BY_SYMBOL", {"Car::Drive": [xb_method, proto_method], "EditorTool::Draw": [proto_own]})
    assert [S.in_retail(t) for t in tasks] == ["", "code", "", "method", "", "", ""]
    for t in tasks:
        t["in_retail"] = S.in_retail(t)
    assert [t["id"] for t in tasks if S.in_default_queue(t)] == ["xb1", "xb3", "proto5", "proto6", "proto7"]


def test_progress_without_the_game_isnt_100_percent(S, monkeypatch):
    """A fresh clone with no game in binaries/ has no work queue. The matched functions are then not "all
    there are": the totals come from the project's own lists, and the portal says the game is missing."""
    monkeypatch.setattr(S, "REGISTRY", {"entries": {
        "xb:0x00011000": {"bin": "xb", "size": 10}, "xb:0x00011010": {"bin": "xb", "size": 6},
        "pc:0x00700000": {"bin": "pc", "size": 4}, "proto:0x00012000": {"bin": "proto", "size": 2}}})
    monkeypatch.setattr(S, "ALL_TASKS", [])
    monkeypatch.setattr(S, "accepted_binaries", lambda: {})
    monkeypatch.setattr(S, "_LISTED", {"xb": 100, "pc": 20, "proto": 50, "": 0})
    p = S.progress()
    assert (p["matched_functions"], p["total_functions"], p["matched_percent"]) == (3, 120, 2.5)
    assert p["no_game"] is True and p["prototype"] == {"matched": 1, "total": 50}
    # with the Xbox game here, its own queue counts; the PC's still comes from the lists. The PC game is the
    # project, so without it the portal still says the game is missing
    monkeypatch.setattr(S, "accepted_binaries", lambda: {"xb": "default.xbe"})
    monkeypatch.setattr(S, "ALL_TASKS", [{"bin": "xb", "status": "UNCLAIMED"}] * 7 + [{"bin": "xb", "status": "VERIFIED"}] * 2)
    p = S.progress()
    assert p["no_game"] is True and p["total_functions"] == 2 + 7 + 20
    monkeypatch.setattr(S, "accepted_binaries", lambda: {"xb": "default.xbe", "pc": "Scarface.exe"})
    assert S.progress()["no_game"] is False


def test_how_many_look_alikes_are_still_to_try(S, monkeypatch):
    """What the page shows beside the count of new matches, which keeps rising while this is above zero."""
    monkeypatch.setattr(S, "PORT_STATUS", {"a": {"running": True, "total": 67, "tried": 60},
                                           "b": {"running": False, "total": 9, "tried": 2},     # finished or failed
                                           "c": {"running": True, "total": 5, "tried": 5}})
    assert S.porting_left() == 7
    monkeypatch.setattr(S, "PORT_STATUS", {})
    assert S.porting_left() == 0


def test_earlier_matches_catch_up_on_their_look_alikes(S, monkeypatch, tmp_path):
    """A retail match made before the prototype was added is tried on the prototype's identical copy at
    startup, credited to whoever matched it. A failed try is not repeated at every start, unless the
    match's code changes."""
    def task(i, b, va):
        return {"id": f"{b}_{va:08X}", "bin": b, "fva_int": va, "va": f"0x{va:08X}", "symbol": f"sub_{va:08X}",
                "status": "UNCLAIMED", "lookalike_group": "g", "size": 8, "flags": "/O2"}
    src, twin, other = task(1, "xb", 0x11000), task(2, "proto", 0x22000), task(3, "proto", 0x33000)
    src["status"] = "VERIFIED"
    reg = {"entries": {S.task_key(src): {"code": "int f() { return 1; }", "verified_by": "Ana", "tool_used": "by hand"}}}
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "GROUPS", {"g": [src, twin, other]})
    monkeypatch.setattr(S, "CATCHUP_JSON", tmp_path / "catchup.json")
    monkeypatch.setattr(S.MV, "find_msvc71_bin", lambda: "cl")
    monkeypatch.setattr(S, "relocs_for", lambda t: [])
    monkeypatch.setattr(S.LA, "port_code", lambda code, *a: code)
    monkeypatch.setattr(S, "save_overlay", lambda t: None)
    monkeypatch.setattr(S, "save_registry", lambda: None)
    monkeypatch.setattr(S, "append_audit", lambda e: None)
    tries = []

    def verify(m, code):
        tries.append(m["id"])
        return {"ok": True, "verified": m is twin, "matched_bytes": 8, "total_bytes": 8}
    monkeypatch.setattr(S, "run_verify", verify)
    jobs = []
    monkeypatch.setattr(S, "queue_port", lambda t, code, user, tool, catchup=False, tried=None:
                        jobs.append((t, code, user, tool, catchup)) or len(S.catchup_targets(t, code, user, tried or {})))

    assert S.catch_up_lookalikes() == 2
    S.port_lookalikes(*jobs[0])
    assert sorted(tries) == sorted([twin["id"], other["id"]])
    assert twin["status"] == "VERIFIED" and reg["entries"][S.task_key(twin)]["verified_by"] == "Ana"
    assert reg["entries"][S.task_key(twin)]["ported_from"] == src["id"]

    jobs.clear(); tries.clear()
    assert S.catch_up_lookalikes() == 0                      # the failed try is remembered, not repeated
    reg["entries"][S.task_key(src)]["code"] = "int f() { return 1; } // tidied"
    jobs.clear()
    assert S.catch_up_lookalikes() == 1                      # new code: worth another try
    assert [m["id"] for m in S.catchup_targets(src, jobs[0][1], "Ana", S.read_json(S.CATCHUP_JSON, {}))] == [other["id"]]

    monkeypatch.setattr(S.MV, "find_msvc71_bin", lambda: None)
    assert S.catch_up_lookalikes() == 0          # nothing to compile with: nothing is tried or remembered


def test_submissions_carry_only_new_matches_and_imports_check_each_one(S, monkeypatch, tmp_path):
    """A contributor's file holds the matches that are not on GitHub yet; importing it compiles each one
    again and adds only exact matches, credited to whoever made them."""
    def task(va, status="UNCLAIMED"):
        return {"id": f"xb_{va:08X}", "bin": "xb", "fva_int": va, "va": f"0x{va:08X}", "symbol": f"sub_{va:08X}",
                "status": status, "size": 4, "flags": "/O2", "lookalike_group": ""}
    a, b, c = task(0x1000, "VERIFIED"), task(0x2000, "VERIFIED"), task(0x3000)
    reg = {"entries": {S.task_key(a): {"bin": "xb", "va": a["va"], "size": 4, "symbol": a["symbol"], "code": "int a();", "verified_by": "Bo"},
                       S.task_key(b): {"bin": "xb", "va": b["va"], "size": 4, "symbol": b["symbol"], "code": "int b();", "verified_by": "Bo",
                                       "tool_used": "by hand"}}}
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "published_keys", lambda base=None: frozenset({S.task_key(a)}))
    sub = S.make_submission("Bo")
    assert sub["format"] == S.SUBMISSION_FORMAT and list(sub["entries"]) == [S.task_key(b)]
    assert sub["entries"][S.task_key(b)]["code"] == "int b();" and "imported_by" not in sub["entries"][S.task_key(b)]
    assert S.submission_filename("Bo the Great!").startswith("scarface-submission-Bo-the-Great-")

    # import on a maintainer's portal: c is new and matches, a is already there, an unknown key and a miss fail
    reg2 = {"entries": {S.task_key(a): reg["entries"][S.task_key(a)]}}
    a2, c2, d2 = dict(a), dict(c), task(0x4000)
    monkeypatch.setattr(S, "REGISTRY", reg2)
    monkeypatch.setattr(S, "ALL_TASKS", [a2, c2, d2])
    monkeypatch.setattr(S, "save_overlay", lambda t: None)
    monkeypatch.setattr(S, "save_registry", lambda: None)
    monkeypatch.setattr(S, "append_audit", lambda e: None)
    monkeypatch.setattr(S, "queue_port", lambda *a, **k: 0)
    monkeypatch.setattr(S, "run_verify", lambda t, code: {"ok": True, "verified": "good" in code, "matched_bytes": 4 if "good" in code else 2,
                                                          "total_bytes": 4, "flags": "/O2"})
    bundle = {"format": S.SUBMISSION_FORMAT, "submitted_by": "Cy", "entries": {
        S.task_key(a): {"code": "good a"}, S.task_key(c2): {"code": "good c", "verified_by": "Cy", "tool_used": "AI"},
        S.task_key(d2): {"code": "bad d"}, "xb:0x09999999": {"code": "good ?"}}}
    st = S.import_submission(bundle, "Founder")
    assert (st["added"], st["already"], len(st["failed"]), st["running"], st["error"]) == (1, 1, 2, False, "")
    e = reg2["entries"][S.task_key(c2)]
    assert e["verified_by"] == "Cy" and e["tool_used"] == "AI" and e["imported_by"] == "Founder" and c2["status"] == "VERIFIED"
    assert d2["status"] == "UNCLAIMED"
    assert S.import_submission({"entries": {}}, "Founder")["error"]          # not a submission file


# --------------------------------------------------------------------------- "what it does"

@pytest.fixture
def described(S, monkeypatch):
    """A registry with one rebuilt function and the task list around it; nothing is written to disk."""
    reg = {"entries": {"xb:0x00011000": {"bin": "xb", "va": "0x00011000", "size": 6, "symbol": "Car::Lights",
                                         "flags": "/O2", "verified_by": "Alice", "code": "void f() {}"}}}
    tasks = [{"id": "xb_00011000", "bin": "xb", "fva_int": 0x11000, "va": "0x00011000", "size": 6, "symbol": "Car::Lights",
              "status": "VERIFIED", "flags": "/O2"},
             {"id": "xb_00011010", "bin": "xb", "fva_int": 0x11010, "va": "0x00011010", "size": 8, "symbol": "sub_00011010",
              "status": "UNCLAIMED", "flags": "/O2"}]
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "ALL_TASKS", tasks)
    monkeypatch.setattr(S, "TASK_BY_ID", {t["id"]: t for t in tasks})
    monkeypatch.setattr(S, "save_registry", lambda: None)
    return reg, tasks


def test_verified_task_shows_compiler_and_match_credit_without_changing_queue(S, described, monkeypatch):
    reg, tasks = described
    task = dict(tasks[0], id="pc_00401000", bin="pc", va="0x00401000", fva_int=0x00401000,
                flags=S.MV.PC_G6)
    entry = dict(reg["entries"]["xb:0x00011000"], bin="pc", va=task["va"], flags=S.MV.PC_G7,
                 what="Turns the lights on.", what_by="Bob", revised_by="Carol")
    reg["entries"][S.task_key(task)] = entry
    monkeypatch.setattr(S, "target_bytes", lambda t: b"\x90" * 6)
    before = dict(task)
    shown = S.live_task(task)
    assert shown["verified_by"] == "Alice" and shown["what_by"] == "Bob"
    assert shown["flags"] == S.MV.PC_G7 and task == before
    assert shown["starter_cpp"] == entry["code"]
    entry.pop("flags")
    assert S.live_task(task)["flags"] == S.MV.PC_G6
    reg["entries"].pop(S.task_key(task))
    opened = S.live_task(dict(task, status="UNCLAIMED", starter_cpp="void f() {}"))
    assert "verified_by" not in opened
    assert opened["compiler_label"].startswith(S.MV.PC_G7) and "/G6" in opened["compiler_label"]


def test_open_library_task_shows_automatic_tuning_and_ehsc_fallback(S, described, monkeypatch):
    _, tasks = described
    task = dict(tasks[1], id="pc_0064AC70", bin="pc", va="0x0064AC70", fva_int=0x0064AC70,
                flags=S.MV.PC_G6, starter_cpp="void f() {}")
    monkeypatch.setattr(S, "target_bytes", lambda t: b"\x90" * t["size"])
    label = S.live_task(task)["compiler_label"]
    assert label.startswith(S.MV.PC_G7) and "/G6" in label and "without /EHsc" in label
    assert not S.live_task(dict(task, flags_asked=True)).get("compiler_label", "").startswith(S.MV.PC_G7)


def test_what_is_one_short_line(S):
    assert S.clean_what("  Turns the\n headlights\x00 on  ") == "Turns the headlights on"
    assert len(S.clean_what("x" * 500)) == S.WHAT_MAX
    assert S.clean_what(None) == "" and S.clean_what(42) == ""


def test_describing_a_rebuilt_function(S, described):
    reg, tasks = described
    assert "Only rebuilt functions" in S.describe_verified(tasks[1], "Something", "Bob")
    assert S.describe_verified(tasks[0], "Turns the car's lights on", "Bob") is None
    e = reg["entries"]["xb:0x00011000"]
    assert e["what"] == "Turns the car's lights on" and e["what_by"] == "Bob" and e["what_how"] == "human"
    assert S.live_task(tasks[0])["what"] == "Turns the car's lights on"
    # too long, or only addresses: turned down with the reason, not cut short
    assert "longer than 160" in S.describe_verified(tasks[0], "x " * 90, "Bob")
    assert "restates the code" in S.describe_verified(tasks[0], "Calls sub_00012340(DAT_00450000, 0x20, 8)", "Bob")
    assert e["what"] == "Turns the car's lights on"
    assert S.describe_verified(tasks[0], "  ", "Bob") is None and "what" not in e         # cleared
    assert "what_how" not in e


def test_descriptions_travel_in_submissions(S, described, monkeypatch):
    reg, tasks = described
    monkeypatch.setattr(S, "published_keys", lambda base=None: frozenset(reg["entries"]))
    monkeypatch.setitem(S._PUBLISHED, "what", {"xb:0x00011000": ""})
    S.describe_verified(tasks[0], "Turns the car's lights on", "Bob")
    bundle = S.make_submission("Bob")
    assert bundle["count"] == 1 and bundle["entries"] == {}
    assert bundle["descriptions"] == {"xb:0x00011000": {"what": "Turns the car's lights on", "what_by": "Bob",
                                                        "how": "human"}}
    # a maintainer imports it elsewhere: the text only, nothing to compile
    reg["entries"]["xb:0x00011000"].pop("what")
    monkeypatch.setattr(S, "append_audit", lambda *a: None)
    st = S.import_submission(dict(bundle, descriptions={"xb:0x00011000": {"what": "Turns the car's lights on\n", "what_by": "Bob",
                                                                          "how": "by shape"},
                                                        "xb:0x0FFFFFFF": {"what": "nobody", "what_by": "Eve"}}), "Maint")
    assert st["described"] == 1 and not st["error"] and st["refused"] == []
    assert reg["entries"]["xb:0x00011000"]["what"] == "Turns the car's lights on"
    assert reg["entries"]["xb:0x00011000"]["what_by"] == "Bob"
    assert reg["entries"]["xb:0x00011000"]["what_how"] == "shape"
    # one too long is turned down with the reason, not cut short (the first 2,085 lost their ends that way)
    st = S.import_submission(dict(bundle, descriptions={"xb:0x00011000": {"what": "y" * 161, "what_by": "Bob"}}), "Maint")
    assert st["described"] == 0 and st["refused"][0]["key"] == "xb:0x00011000"
    assert reg["entries"]["xb:0x00011000"]["what"] == "Turns the car's lights on"


def test_a_text_only_import_needs_no_compiler(S, monkeypatch):
    """Descriptions and names are text: only matches and revisions need the compiler to import."""
    started = []
    monkeypatch.setattr(S.MV, "find_msvc71_bin", lambda: None)
    monkeypatch.setattr(S.threading, "Thread", lambda **kw: type("T", (), {"start": lambda self: started.append(kw)})())

    class H:
        _auth = lambda self, body: "Maint"                                    # noqa: E731
        answers = []
        _json = lambda self, obj, code=200: H.answers.append(obj)            # noqa: E731
    monkeypatch.setattr(S, "MAINTAINERS", {"Maint"})
    h = H()
    S.Handler.post_import(h, {"bundle": {"format": S.SUBMISSION_FORMAT, "entries": {},
                                         "descriptions": {"xb:0x00011000": {"what": "A thing."}}}})
    assert H.answers[-1]["ok"] is True and started
    S.Handler.post_import(h, {"bundle": {"format": S.SUBMISSION_FORMAT, "entries": {"xb:0x00011000": {"code": "x"}}}})
    assert H.answers[-1]["ok"] is False and len(started) == 1


def test_what_reaches_the_generated_files_and_the_feed(S):
    import registry_outputs as RO
    e = {"bin": "xb", "va": "0x00011000", "size": 6, "symbol": "Car::Lights", "flags": "/O2", "verified_by": "Alice",
         "code": "void f() {}", "what": "Turns the car's lights on", "verified_at": "2026-11-10 10:00:00"}
    assert "// What it does: Turns the car's lights on\n" in RO._block("xb:0x00011000", e)
    assert "What it does" not in RO._block("xb:0x00011000", dict(e, what=""))
    assert "<summary>Turns the car&apos;s lights on 0x00011000" in RO.feed_xml({"entries": {"xb:0x00011000": e}}) or \
        "<summary>Turns the car's lights on 0x00011000" in RO.feed_xml({"entries": {"xb:0x00011000": e}})


# --------------------------------------------------------------------------- the city for Blender

class _Replies:
    """Just enough of a request handler for the post_* methods: what they answer."""
    def __init__(self):
        self.sent = []

    def _json(self, obj, code=200):
        self.sent.append((code, obj))


def test_the_city_export_gets_the_time_of_day_and_weather_the_page_picked(S, monkeypatch):
    """The page always sends the weather, and an hour only when one is picked: none is the sky as stored,
    and midnight (0) is an hour like the others."""
    asked = []
    monkeypatch.setattr(S.BLENDER, "start", lambda version, index, hour=None, weather="clear":
                        asked.append((version, hour, weather)) or None)
    monkeypatch.setattr(S.GAME_FILES, "index", lambda: {})
    h = _Replies()
    for body in ({"version": "pc", "weather": "clear"}, {"version": "pc", "hour": 18, "weather": "rain"},
                 {"version": "pc", "hour": 0, "weather": "clear"}, {"version": "pc", "hour": 24, "weather": "rain"}):
        S.Handler.post_game_files_blender(h, body)
        assert h.sent[-1][0] == 200 and h.sent[-1][1]["ok"] is True
    assert asked == [("pc", None, "clear"), ("pc", 18.0, "rain"), ("pc", 0.0, "clear"), ("pc", 24.0, "rain")]
    S.Handler.post_game_files_blender(h, {"version": "pc", "hour": "six", "weather": "rain"})
    assert h.sent[-1] == (400, {"ok": False, "error": "The hour is from 0 to 24."}) and len(asked) == 4


def test_the_city_export_says_when_the_hour_or_weather_cant_be(S, monkeypatch):
    """The real job's answers reach the page as errors, and nothing starts."""
    monkeypatch.setattr(S.BLENDER, "busy", lambda: "")
    monkeypatch.setattr(S.GAME_FILES, "index", lambda: {})
    h = _Replies()
    S.Handler.post_game_files_blender(h, {"version": "pc", "hour": 25})
    assert h.sent[-1] == (400, {"ok": False, "error": "The hour is from 0 to 24."})
    S.Handler.post_game_files_blender(h, {"version": "pc", "weather": "snow"})
    assert h.sent[-1] == (400, {"ok": False, "error": "The weather is clear or rain."})
    assert not S.BLENDER.running


def test_the_city_time_of_day_and_weather_are_kept_with_the_other_settings(S, monkeypatch, tmp_path):
    """Like the frames a second and the Xbox tones beside them, the city's time of day and weather are kept
    for next time; a save of the other switches leaves them, and what isn't a time or a weather is ignored."""
    monkeypatch.setattr(S, "SPEED_FILE", tmp_path / "portal_speed.json")
    monkeypatch.setattr(S, "apply_texture_look", lambda on: None)

    def kept():
        st = S.speed_settings()
        return st["city_hour"], st["city_weather"]
    assert kept() == (None, "clear")                                       # nothing kept yet: as stored, clear
    h = _Replies()
    S.Handler.post_game_files_speed(h, {"use_cores": True, "use_gpu": True, "xbox_look": False, "fps": 60,
                                        "city_hour": 18, "city_weather": "rain"})
    assert h.sent[-1][0] == 200 and (h.sent[-1][1]["city_hour"], h.sent[-1][1]["city_weather"]) == (18, "rain")
    assert kept() == (18, "rain") and S.speed_settings()["fps"] == 60
    S.Handler.post_game_files_speed(h, {"use_cores": False})
    assert kept() == (18, "rain") and S.speed_settings()["cores"] is False
    S.Handler.post_game_files_speed(h, {"city_hour": 30, "city_weather": "snow"})
    S.Handler.post_game_files_speed(h, {"city_hour": "dusk", "city_weather": None})
    S.Handler.post_game_files_speed(h, {"city_hour": True})
    assert kept() == (18, "rain")
    S.Handler.post_game_files_speed(h, {"city_hour": 0})
    assert kept() == (0, "rain")
    S.Handler.post_game_files_speed(h, {"city_hour": None, "city_weather": "clear"})     # As stored
    assert kept() == (None, "clear")
    (tmp_path / "portal_speed.json").write_text('{"city_hour": 99, "city_weather": "fog"}', encoding="utf-8")
    assert kept() == (None, "clear")


def test_the_setup_checklist_says_what_is_missing_and_how_to_fix_it(S, monkeypatch):
    whole = type("Img", (), {"reference": object()})()        # the PC game, all of its code readable
    monkeypatch.setattr(S, "image_for", lambda b: whole if b == "pc" else None)
    monkeypatch.setattr(S, "compiler_build", lambda: "")
    monkeypatch.setattr(S.GAME_FILES, "index", lambda: None)
    monkeypatch.setattr(S.MOVIES, "find_ffmpeg", lambda d: None)
    monkeypatch.setattr(S.BX, "find_blender", lambda d: None)
    rows = {r["key"]: r for r in S.setup_checklist()}
    assert [k for k in rows if k != "claims"] == ["game", "pc_whole", "compiler", "copied", "ffmpeg", "blender"]   # claims: once its address is set
    assert rows["game"]["ok"] and rows["game"]["note"] == "PC Scarface.exe 1.00.2" and not rows["game"]["fix"]
    for key, word in (("compiler", "setup_msvc71.py"), ("copied", "Copy everything"), ("ffmpeg", "Install FFmpeg"),
                      ("blender", "blender.org")):
        assert not rows[key]["ok"] and word in rows[key]["fix"] and not rows[key]["note"], key
    monkeypatch.setattr(S, "compiler_build", lambda: "13.10.3052")
    monkeypatch.setattr(S.BX, "find_blender", lambda d: S.Path("C:/Blender/blender.exe"))
    rows = {r["key"]: r for r in S.setup_checklist()}
    assert rows["compiler"]["ok"] and "13.10.3052" in rows["compiler"]["note"]
    assert rows["blender"]["ok"] and "blender.exe" in rows["blender"]["note"]


def test_the_checklist_says_when_most_of_the_pc_code_is_out_of_reach(S, monkeypatch):
    """Someone with only the official Scarface.exe can check about a tenth of the PC code: the checklist says so.
    The project works on the PC game only, so the Xbox disc doesn't stand in for it any more; the full PC
    reference does."""
    class Img:
        def __init__(self, reference=None): self.reference = reference
    for k, v in (("compiler_build", lambda: ""),):
        monkeypatch.setattr(S, k, v)
    monkeypatch.setattr(S.GAME_FILES, "index", lambda: None)
    monkeypatch.setattr(S.MOVIES, "find_ffmpeg", lambda d: None)
    monkeypatch.setattr(S.BX, "find_blender", lambda d: None)
    def rows_with(images):
        monkeypatch.setattr(S, "image_for", lambda b: images.get(b))
        return {r["key"]: r for r in S.setup_checklist()}
    xbox_only = rows_with({"xb": Img()})
    assert "pc_whole" not in xbox_only and not xbox_only["game"]["ok"]
    only_pc = rows_with({"pc": Img()})["pc_whole"]
    assert not only_pc["ok"] and "1,500" in only_pc["fix"] and "Xbox" not in only_pc["fix"]
    assert not rows_with({"pc": Img(), "xb": Img()})["pc_whole"]["ok"]
    assert rows_with({"pc": Img(reference=object())})["pc_whole"]["note"] == "Every PC function can be checked"


def test_the_portal_knows_when_it_has_only_the_protected_pc_file(S, monkeypatch):
    """The page shows a banner when only the official, protected Scarface.exe is there: most of the PC code is hidden."""
    class Img:
        def __init__(self, reference=None): self.reference = reference
    monkeypatch.setattr(S, "image_for", lambda b: None)
    assert S.pc_view() == "none"
    monkeypatch.setattr(S, "image_for", lambda b: Img() if b == "pc" else None)
    assert S.pc_view() == "protected"
    monkeypatch.setattr(S, "image_for", lambda b: Img(reference=object()) if b == "pc" else None)
    assert S.pc_view() == "whole"
    page = (S.Path(S.__file__).parent / "website_kit" / "index.html").read_text(encoding="utf-8")
    assert 'id="pc-protected"' in page and "STATE.pc_view !== 'protected'" in page


def test_wrong_pin_never_suggests_resetting_a_shared_account_locally(S, monkeypatch, tmp_path):
    monkeypatch.setattr(S, "AUTH_JSON", tmp_path / "contributor_tokens.json")
    monkeypatch.setattr(S, "LEGACY_AUTH_JSON", tmp_path / "none.json")
    monkeypatch.setattr(S, "_FAILS", {})
    assert S.authenticate("Somebody", "first-pin-1234")[0]
    ok, why = S.authenticate("Somebody", "another-pin-99")
    assert not ok and "different PIN" in why and "rename" not in why
    assert "first-pin" not in why and "another-pin" not in why


def test_the_ai_is_shown_how_the_matched_functions_it_calls_are_declared(S, monkeypatch):
    """A call and a jump to matched functions: each is listed with its own definition line. One that is not
    matched, one whose definition cannot be told apart from its helpers, and an E8 inside an operand are not."""
    import struct
    fn = 0x00401000

    def rel(op, at, target):
        return bytes([op]) + struct.pack("<i", target - (fn + at + 5))
    # mov eax, 0x000000E8 ; call 0x402000 ; call 0x403000 ; call 0x404000 ; jmp 0x405000
    code = bytes.fromhex("B8 E8 00 00 00") + rel(0xE8, 5, 0x402000) + rel(0xE8, 10, 0x403000) + rel(0xE8, 15, 0x404000) \
        + rel(0xE9, 20, 0x405000)
    monkeypatch.setattr(S, "REGISTRY", {"entries": {
        "pc:0x00402000": {"bin": "pc", "symbol": "sub_00402000", "what": "Adds a node.",
                          "code": "class Class_00402000 { public: int sub_00402000(int a1, int a2, int a3); };\n"
                                  "int Class_00402000::sub_00402000(int a1,\n    int a2, int a3)\n{\n    return a1;\n}\n"},
        "pc:0x00404000": {"bin": "pc", "symbol": "Named", "code": "int a(int x) {\n return x; }\nint b(int x) {\n return x; }\n"},
        "pc:0x00405000": {"bin": "pc", "symbol": "sub_00405000", "code": "void __cdecl sub_00405000(void)\n{\n}\n"}}})
    t = {"bin": "pc", "fva_int": fn, "size": len(code), "status": "OPEN", "symbol": "sub_00401000"}
    called = S.matched_callees(t, code)
    assert [(c["va"], c["decl"]) for c in called] == [
        ("0x00402000", "int Class_00402000::sub_00402000(int a1, int a2, int a3)"),
        ("0x00405000", "void __cdecl sub_00405000(void)")]
    assert called[0]["what"] == "Adds a node." and called[1]["what"] == ""
    assert S.matched_callees(t, None) == []


def test_the_ai_is_shown_matched_functions_of_the_same_class(S, monkeypatch):
    reg = {"entries": {
        "xb:0x00000010": {"bin": "xb", "va": "0x00000010", "size": 40, "symbol": "core::Timer::vfunc_02", "code": "class Timer { int m_ticks; };"},
        "xb:0x00000020": {"bin": "xb", "va": "0x00000020", "size": 12, "symbol": "core::Timer::vfunc_03", "code": "// short"},
        "pc:0x00000030": {"bin": "pc", "va": "0x00000030", "size": 99, "symbol": "core::Timer::vfunc_02", "code": "// the PC's"},
        "xb:0x00000040": {"bin": "xb", "va": "0x00000040", "size": 50, "symbol": "core::Clock::vfunc_01", "code": "// another class"},
        "xb:0x00000050": {"bin": "xb", "va": "0x00000050", "size": 70, "symbol": "core::Timer::vfunc_09", "code": "x" * 9000}}}
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "_CLASSMATES", (-1, {}))
    t = {"bin": "xb", "fva_int": 0x20, "symbol": "core::Timer::vfunc_03"}
    near = S.neighbours(t)
    assert [n["symbol"] + "@" + n["va"] for n in near] == ["core::Timer::vfunc_02@0x00000010", "core::Timer::vfunc_02@0x00000030"]
    assert near[0]["code"].startswith("class Timer") and "Xbox" in near[0]["build"] and "PC" in near[1]["build"]
    assert S.neighbours({"bin": "xb", "fva_int": 0x99, "symbol": "sub_00000099"}) == []      # not in a class
    assert S.class_of("pure3d::Shader::vfunc_04") == "pure3d::Shader" and S.class_of("sub_1") == ""


def test_matched_functions_join_a_freshly_built_queue(S, monkeypatch):
    """A queue built on this computer holds the functions still to do. The ones matched before it was built
    get a task each, from the registry, so they can be opened, named and tried on their look-alikes."""
    monkeypatch.setattr(S, "REGISTRY", {"entries": {
        "xb:0x00011000": {"bin": "xb", "va": "0x00011000", "size": "18", "symbol": "Weapon::vfunc_02",
                          "match": "vfunc_02@Weapon@@", "flags": "/O2 /G6"},
        "xb:0x00011100": {"bin": "xb", "va": "0x00011100", "size": 6, "symbol": "sub_00011100", "match": "sub_00011100", "flags": "/O2"},
        "pc:0x00401000": {"bin": "pc", "va": "0x00401000", "size": 9, "symbol": "sub_00401000", "match": "", "flags": "/O2"},
        "proto:0x00012000": {"bin": "proto", "va": "0x00012000", "size": 9, "symbol": "sub_00012000", "match": "", "flags": "/O2"},
        "xb:0x00011200": {"bin": "xb", "va": "nonsense", "size": 9},
    }})
    queue = [{"id": "xb_00011100", "bin": "xb", "fva_int": 0x11100, "size": 6}]
    made = S.matched_tasks(queue, ["xb", "pc"])                 # the prototype's file isn't on this computer
    assert [t["id"] for t in made] == ["xb_00011000", "pc_00401000"]
    t = made[0]
    assert (t["symbol"], t["match_substr"], t["fva_int"], t["size"], t["flags"]) == ("Weapon::vfunc_02", "vfunc_02@Weapon@@", 0x11000, 18, "/O2 /G6")
    assert t["va"] == "0x00011000" and made[1]["va"] == "PC 0x00401000" and t["tier"] == "TIER_1_QUICK"
    assert S.task_key(t) == "xb:0x00011000" and "lookalikes" not in t          # so the look-alike groups are rebuilt
    assert S.matched_tasks(queue + made, ["xb", "pc"]) == []


def test_easy_pass_tries_each_starting_point_once(S, monkeypatch):
    t = {"id": "xb_00011000", "bin": "xb", "symbol": "sub_00011000", "va": "0x00011000", "fva_int": 0x11000, "size": 6,
         "status": "UNCLAIMED", "best_cpp": "int kept() { return 1; }\n"}
    monkeypatch.setattr(S, "target_bytes", lambda task: b"\xB8\x01\x00\x00\x00\xC3")
    monkeypatch.setattr(S, "lookalike_starter", lambda task: ("int kept() { return 1; }", "xb_1"))
    monkeypatch.setattr(S, "counterpart_starter", lambda task: ("", ""))
    monkeypatch.setattr(S, "starter_relocs", lambda task, tb: None)
    monkeypatch.setattr(S, "synthesize_all", lambda *a, **k: ["int drafted() { return 1; }", "void drafted() { }"])
    monkeypatch.setattr(S, "disassemble", lambda tb: [])
    assert S.easy_codes(t) == ["int kept() { return 1; }\n", "int drafted() { return 1; }", "void drafted() { }"]
    monkeypatch.setattr(S, "target_bytes", lambda task: None)
    assert S.easy_codes(t) == []
    held = dict(t, id="xb_2", fva_int=0x11010, status="CLAIMED", claimed_by="Bob", claim_expires_at=S.now_ts() + 600)
    done = dict(t, id="xb_3", fva_int=0x11020, status="VERIFIED")
    big = dict(t, id="xb_4", fva_int=0x11030, size=40)
    monkeypatch.setattr(S, "ALL_TASKS", [big, held, done, t])
    assert [x["id"] for x in S.easy_targets("Alice", {})] == ["xb_00011000", "xb_4"]       # smallest first
    assert [x["id"] for x in S.easy_targets("Bob", {"xb:0x00011000": S.EASY_VERSION})] == ["xb_2", "xb_4"]
    # tried under an older starter (a plain number, as before) is tried again
    assert [x["id"] for x in S.easy_targets("Alice", {"xb:0x00011000": 4})] == ["xb_00011000", "xb_4"]


def test_easy_version_follows_the_starter_code(S, monkeypatch, tmp_path):
    """The easy pass's 'tried' mark is for one version of the starter code and compiler options: when
    one of the files that make them changes, every function is tried again."""
    tools = tmp_path / "tools"
    tools.mkdir()
    for name in ("disasm_synth.py", "class_merge.py", "msvc_verify.py", "lookalikes.py", "decompme.py"):
        (tools / name).write_text("x = 1\n", encoding="utf-8")
    monkeypatch.setattr(S, "PORTAL_DIR", tmp_path)
    before = S._easy_version()
    (tools / "msvc_verify.py").write_bytes(b"x = 1\r\n")  # don't translate CRLF twice on Windows
    assert S._easy_version() == before
    (tools / "starter_synth.py").write_text("x = 1\n", encoding="utf-8")
    assert S._easy_version() != before
    before = S._easy_version()
    (tools / "msvc_verify.py").write_text("x = 2\n", encoding="utf-8")         # a new flag option does
    assert S._easy_version() != before
    monkeypatch.setattr(S, "EASY_RELEASE", S.EASY_RELEASE + 1)
    assert S._easy_version().startswith(f"{S.EASY_RELEASE}.")


def test_better_names_travel_in_submissions(S, monkeypatch, tmp_path):
    """A function already on GitHub whose text was improved here, and a name given here, go into the file;
    a maintainer's import compiles the text again and keeps it on the same terms as a revision made there."""
    t = {"id": "xb_00011000", "bin": "xb", "fva_int": 0x11000, "va": "0x00011000", "symbol": "sub_00011000",
         "status": "VERIFIED", "size": 6, "flags": "/O2", "lookalike_group": ""}
    old = "void sub_00011000(int a1) { m_Field08 = a1; }"
    new = "void sub_00011000(int ammo) { m_ammo = ammo; }"
    reg = {"entries": {"xb:0x00011000": {"bin": "xb", "va": "0x00011000", "size": 6, "symbol": "sub_00011000", "code": new,
                                           "verified_by": "Bo", "revised_by": "Cy", "source": "portal"},
                       "xb:0x00012000": {"bin": "xb", "va": "0x00012000", "size": 6, "symbol": "sub_00012000", "code": "int same();",
                                           "verified_by": "Bo", "revised_by": "Cy", "source": "portal"}}}
    reports = tmp_path / "reports"
    reports.mkdir()
    (reports / "names.json").write_text(json.dumps({"schema": "scarface_names_v1", "names": {}}), encoding="utf-8")
    monkeypatch.setattr(S, "REPORTS_DIR", reports)
    monkeypatch.setattr(S, "NAMES_ADDED_JSON", tmp_path / "names_added.json")
    monkeypatch.setattr(S, "_NAMES_CACHE", [None, {}])
    monkeypatch.setattr(S, "_KNOWN_NAMES", {})
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "published_keys", lambda base=None: frozenset(reg["entries"]))
    monkeypatch.setattr(S, "_PUBLISHED", {"what": {}, "names": {}, "code": {"xb:0x00011000": S._text_mark(old),
                                                                          "xb:0x00012000": S._text_mark("int same();")}})
    assert S.add_name(t, "Weapon::SetAmmo", "It stores its argument in the ammo count.", "Cy") == ""
    bundle = S.make_submission("Cy")
    assert bundle["entries"] == {} and list(bundle["revisions"]) == ["xb:0x00011000"] and bundle["count"] == 2
    assert bundle["revisions"]["xb:0x00011000"]["code"] == new and bundle["names"]["xb:0x00011000"]["name"] == "Weapon::SetAmmo"
    assert S.pending_count() == 2

    # the maintainer's side: it has the old text and no name
    reg["entries"]["xb:0x00011000"].update(code=old, revised_by="")
    (reports / "names.json").write_text(json.dumps({"schema": "scarface_names_v1", "names": {}}), encoding="utf-8")
    monkeypatch.setattr(S, "_NAMES_CACHE", [None, {}])
    monkeypatch.setattr(S, "ALL_TASKS", [t])
    monkeypatch.setattr(S, "save_registry", lambda: None)
    monkeypatch.setattr(S, "append_audit", lambda e: None)
    monkeypatch.setattr(S, "run_verify", lambda task, code: {"ok": True, "verified": "m_ammo" in code, "reloc_unverified": 0})
    worse = dict(bundle, revisions={"xb:0x00011000": {"code": "void broken() {}", "revised_by": "Cy"}})
    st = S.import_submission(worse, "Maint")
    assert st["revised"] == 0 and reg["entries"]["xb:0x00011000"]["code"] == old           # it no longer matches: not kept
    st = S.import_submission(bundle, "Maint")
    assert (st["revised"], st["named"], st["error"]) == (1, 1, "")
    assert reg["entries"]["xb:0x00011000"]["code"] == new and reg["entries"]["xb:0x00011000"]["revised_by"] == "Cy"
    assert S.community_names()["xb:0x00011000"] == {"name": "Weapon::SetAmmo", "by": "Cy", "why": "It stores its argument in the ammo count."}
    assert not (tmp_path / "names_added.json").read_text(encoding="utf-8").count("xb:0x00011000") > 1


def test_an_import_of_many_revisions_saves_the_registry_once(S, monkeypatch):
    """Saving the registry (and its generated files) after every kept revision took over a minute each: an
    import of 3,158 revisions would have run for days. The import now saves once at the end."""
    tasks, entries, revisions = [], {}, {}
    for i in range(5):
        va = 0x11000 + 0x10 * i
        key = f"xb:0x{va:08X}"
        tasks.append({"id": f"xb_{va:08X}", "bin": "xb", "fva_int": va, "va": f"0x{va:08X}", "symbol": f"sub_{va:08X}",
                      "status": "VERIFIED", "size": 6, "flags": "/O2", "lookalike_group": ""})
        entries[key] = {"bin": "xb", "va": f"0x{va:08X}", "size": 6, "symbol": f"sub_{va:08X}",
                        "code": f"int f{i}(int a1);", "verified_by": "Bo", "source": "portal"}
        revisions[key] = {"code": f"int f{i}(int count);", "revised_by": "Cy"}
    reg = {"entries": entries}
    saves = []
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "ALL_TASKS", tasks)
    monkeypatch.setattr(S, "save_registry", lambda: saves.append(1))
    monkeypatch.setattr(S, "append_audit", lambda e: None)
    monkeypatch.setattr(S, "run_verify", lambda task, code: {"ok": True, "verified": True, "reloc_unverified": 0})
    st = S.import_submission({"format": "scarface-decomp-submission", "from": "Cy", "entries": {}, "revisions": revisions},
                             "Maint")
    assert st["revised"] == 5 and st["error"] == ""
    assert all("count" in e["code"] for e in entries.values())
    assert len(saves) == 1


def test_starter_code_uses_the_names_recorded_for_the_class(S, monkeypatch, tmp_path):
    import json
    (tmp_path / "names.json").write_text(json.dumps({"schema": "scarface_names_v1", "names": {}, "members": {
        "xb:ns::Foo": {"+0x10": {"name": "m_health", "by": "someone", "why": "compared with the damage taken"}}}}))
    monkeypatch.setattr(S, "REPORTS_DIR", tmp_path)
    monkeypatch.setattr(S, "_MEMBERS_CACHE", [None, {}])
    code = "namespace ns {\nclass Foo\n{\npublic:\n    int f();\n    char m_pad00[0x10];\n    int m_Field10; // +0x10\n};\n" \
           "int Foo::f() { return m_Field10; }\n}\n"
    t = {"bin": "xb", "symbol": "ns::Foo<Thing>::f"}
    assert S.member_names({"bin": "xb", "symbol": "ns::Foo::f"}) == {0x10: "m_health"} == S.member_names(t)
    assert "return m_health;" in S.named_members({"bin": "xb", "symbol": "ns::Foo::f"}, code)
    assert S.member_names({"bin": "proto", "symbol": "ns::Foo::f"}) == {} and S.member_names({"bin": "xb", "symbol": "free"}) == {}


def test_a_submission_can_pick_its_function_and_drop_flags(S):
    """A template instantiation is picked by part of its symbol; flags may only be the task's own,
    fewer of them, or /arch:SSE, so a submission can't pass the compiler options of its own."""
    t = {"flags": "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4", "match_substr": ""}
    assert S.submission_task(t, {}) == (t, "")
    t2, bad = S.submission_task(t, {"match": "?$_Sort@", "flags": "/O2 /Ot /Oy /G6 /Gd /GR /Zp4"})
    assert not bad and t2["match_substr"] == "?$_Sort@" and "/EHsc" not in t2["flags"] and t["match_substr"] == ""
    assert not S.submission_task(t, {"flags": t["flags"] + " /arch:SSE"})[1]
    for flags in ("/O2 /Fo..\\x.obj", "/O2 /O2", " ", "/FI evil.h"):
        assert S.submission_task(t, {"flags": flags})[1], flags
    assert S.submission_task(t, {"match": "x" * 401})[1] and not S.submission_task(t, {"match": "x" * 400})[1]


def test_the_verify_line_in_the_code_picks_the_function_from_the_verify_button(S):
    """The Verify button sends only the code: a template instantiation says in its '// verify:' line which
    compiled function is the target, and that line counts as if the match had been sent with it."""
    t = {"flags": "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4", "match_substr": "sub_00436E80"}
    code = ("// bin: pc\n// va: 0x00436E80\n"
            "// verify: python portal/verify.py x.cpp --va 0x00436E80 --bin pc --match '?$_Sort@'\n#include <algorithm>\n")
    t2, bad = S.submission_task(t, {"cpp_code": code})
    assert not bad and t2["match_substr"] == "?$_Sort@" and t2["flags"] == t["flags"]
    # what the request sends wins over the line; a line asking for flags of its own is refused as before
    assert S.submission_task(t, {"cpp_code": code, "match": "?$_Rotate@"})[0]["match_substr"] == "?$_Rotate@"
    assert S.submission_task(t, {"cpp_code": code.replace("--match", "--flags '/FI evil.h' --match")})[1]
    assert S.submission_task(t, {"cpp_code": "void f() {}\n"}) == (t, "")


def test_cmov_and_fcomi_also_mean_arch_sse():
    """The 2003 compiler writes conditional moves and fcomi-style compares only under /arch:SSE."""
    sys.path.insert(0, str(conftest.PORTAL / "tools"))
    MV = importlib.import_module("msvc_verify")
    assert MV.uses_sse(bytes.fromhex("0F44C1C3"))          # cmove eax, ecx; ret
    assert MV.uses_sse(bytes.fromhex("DBF1C3"))            # fcomi st(1); ret
    assert MV.uses_sse(bytes.fromhex("DFF1C3"))            # fcomip st(1), printed fcompi; ret
    assert MV.uses_sse(bytes.fromhex("F30F1045 08C3".replace(" ", "")))   # movss xmm0, [ebp+8]
    assert not MV.uses_sse(bytes.fromhex("D8D1DFE0C3"))    # fcom st(1); fnstsw ax; ret
    assert MV.flag_options("xb", "/O2 /G6", bytes.fromhex("0F44C1C3")) == ["/O2 /G6", "/O2 /G6 /arch:SSE"]
    assert MV.verify_line_options("// verify: python portal/verify.py a.cpp --va 0x1 --bin xb --match '??_I'\n") == {"match": "??_I"}
    assert MV.allowed_flags("/O2 /G6 /EHsc", "/O2 /G6") == "" and MV.allowed_flags("/O2", "/O2 /Fo x")
    assert MV.allowed_flags("/O2 /G6 /GR", "/TC /O2 /G6") == ""      # a public C library, compiled as C
    assert MV.allowed_flags("/O2 /G6", "/TP /O2 /G6") and MV.allowed_flags("/O2 /G6", "/O2 /G6 /Ob1")
    # the other processor tuning in place of the function's own (some PC functions only match with /G7)
    assert MV.allowed_flags("/O2 /G6 /EHsc", "/O2 /G7 /EHsc") == "" and MV.allowed_flags("/O2 /G6", "/O2 /G6 /G7")
    assert MV.allowed_flags("/O2 /EHsc", "/O2 /G7 /EHsc")            # only where the function's own row has /G6
    # /EHsc: tried without it when the function has no exception frame at fs:[0]; kept when it has one
    frame = bytes.fromhex("6AFF68000000006" "4A10000000050C3")    # push -1; push h; mov eax, fs:[0]; push eax; ret
    assert MV.has_eh_frame(frame) and not MV.has_eh_frame(bytes.fromhex("C3"))
    assert MV.flag_options("xb", "/O2 /G6 /EHsc", bytes.fromhex("C3")) == ["/O2 /G6 /EHsc", "/O2 /G6"]
    assert MV.flag_options("xb", "/O2 /G6 /EHsc", frame) == ["/O2 /G6 /EHsc"]
    assert MV.flag_options("pc", "/O2 /G5 /EHsc", bytes.fromhex("C3")) == ["/O2 /G5 /EHsc"]


def test_starts_missing_from_the_queue_are_counted(S, tmp_path, monkeypatch):
    """A queue built before reports/extra_function_starts.json grew lacks those functions: the start-up
    message counts the listed starts that are neither queued nor matched, for the game files that are here."""
    (tmp_path / "reports").mkdir()
    (tmp_path / "reports" / "extra_function_starts.json").write_text(json.dumps(
        {"starts": {"xb": ["0x00011000", "0x00011010", "0x00011020"], "proto": ["0x00012000"]}}))
    monkeypatch.setattr(S, "BASE_DIR", tmp_path)
    monkeypatch.setattr(S, "REGISTRY", {"entries": {"xb:0x00011010": {}}})
    queue = [{"bin": "xb", "fva_int": 0x11000}]
    assert S.starts_not_queued(queue, {"xb"}) == 1            # 0x11020; the prototype's file is not here
    assert S.starts_not_queued(queue, {"xb", "proto"}) == 2
    assert S.starts_not_queued(None, set()) == 0


def test_a_function_compiled_alongside_is_checked_by_its_bytes():
    """A call to a function the same object file defines in its own section (a template instantiation, a
    compiler-written operator=) has no name to check the address by: the original must hold the same
    code at the called address, the linker-filled addresses aside."""
    import msvc_verify as MV
    from types import SimpleNamespace as NS
    body = bytes.fromhex("8B C1 8B 4C 24 04 E8 00 00 00 00 C2 04 00")
    code = NS(chars=MV.IMAGE_SCN_CNT_CODE | MV.IMAGE_SCN_LNK_COMDAT, data=body, relocs=[(7, 3, MV.REL_REL32)])
    data = NS(chars=0x40, data=body, relocs=[])
    coff = NS(sections=[code, data])
    there = bytearray(body); there[7:11] = b"\x12\x34\x56\x78"          # the linker's call target
    image = NS(read=lambda va, n: bytes(there[:n]) if va == 0x11000 else None)
    sym = NS(section=1, value=0)
    assert MV.same_code_there(coff, sym, image, 0x11000)
    assert not MV.same_code_there(coff, sym, image, 0x12000)            # nothing readable there
    assert not MV.same_code_there(coff, NS(section=2, value=0), image, 0x11000)     # data, not code
    assert not MV.same_code_there(coff, NS(section=0, value=0), image, 0x11000)     # defined elsewhere
    there[0] = 0x90
    assert not MV.same_code_there(coff, sym, image, 0x11000)            # other code at that address


def test_a_jump_through_the_copy_protections_section_is_not_the_games_code():
    """The retail PC file: the protection overwrote some functions' bytes with `jmp [pointer in its own
    section]`. Such bytes are not a function to match, wherever in it the jump is."""
    import struct
    from types import SimpleNamespace
    from sf_binaries import not_compiled_reason

    class Img:
        kind = "pe"

        def __init__(self, code, wrapped=True):
            self.code, self.wrapped = code, wrapped

        def read(self, va, n):
            return self.code[va - 0x1000:va - 0x1000 + n]

        def protection_sections(self):
            return [SimpleNamespace(va=0xF81000, vsize=0xE31F1, raw_size=0xE3200)] if self.wrapped else []

    stub = b"\xFF\x25" + struct.pack("<I", 0xFB0BD8)                      # jmp dword ptr [0xFB0BD8]
    assert "copy protection" in not_compiled_reason(Img(stub), 0x1000, 6)
    inside = b"\x8B\x44\x24\x04" + stub                                    # mov eax, [esp+4]; then the jump
    assert "+0x4" in not_compiled_reason(Img(inside), 0x1000, 10)
    assert not_compiled_reason(Img(stub, wrapped=False), 0x1000, 6) == ""     # a plain program: a tail call through a pointer
    own = b"\xFF\x25" + struct.pack("<I", 0x72F320)                       # through the game's own import table
    assert not_compiled_reason(Img(own), 0x1000, 6) == ""


def test_withdrawn_matches_are_out_of_the_registry_and_stay_out():
    import importlib.util
    from pathlib import Path
    root = Path(__file__).resolve().parents[2]
    spec = importlib.util.spec_from_file_location("reopen_matches", root / "portal" / "scripts" / "reopen_matches.py")
    RM = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(RM)
    registry = {"entries": {"pc:0x006DED30": {"size": 6, "symbol": "sub_006DED30", "verified_by": "A", "verified_at": "t",
                                              "code": "void f();"},
                            "pc:0x006DE620": {"size": 40}}}
    reopened = {"matches": [{"key": "pc:0x006DED30", "kind": "protection", "why": "w"}, {"key": "pc:0x00000001", "why": "gone already"}]}
    assert RM.apply(registry, reopened) == ["pc:0x006DED30"] and list(registry["entries"]) == ["pc:0x006DE620"]
    assert reopened["matches"][0]["was"] == {"size": 6, "symbol": "sub_006DED30", "verified_by": "A", "verified_at": "t"}
    assert RM.apply(registry, reopened) == []                              # a second run changes nothing
    # recorded again by mistake and withdrawn again: the first record of who matched it is kept
    registry["entries"]["pc:0x006DED30"] = {"size": 6, "symbol": "sub_006DED30", "verified_by": "B", "verified_at": "later"}
    assert RM.apply(registry, reopened) == ["pc:0x006DED30"] and reopened["matches"][0]["was"]["verified_by"] == "A"

    spec = importlib.util.spec_from_file_location("check_repo", root / "portal" / "scripts" / "check_repo.py")
    CR = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(CR)
    out = CR.withdrawn_matches()
    real = json.loads((root / "reports" / "verified_registry.json").read_text(encoding="utf-8"))["entries"]
    # 17 withdrawn + 27 listed, 7 in both; then 85 one-to-six-byte function endings withdrawn (December 2026)
    assert len(out) == 122 and "pc:0x006DED30" in out
    # one of them is in the registry only when it was matched again with the protection-removed copy, which
    # has the game's own bytes where the official file has the protection's jump (docs/GAME_VERSIONS.md)
    back = set(out) & set(real)
    assert all(out[k] == "protection" and real[k].get("ref") == "unprotected" for k in back), sorted(back)


def test_starts_listed_as_not_functions_cannot_be_recorded(S, tmp_path, monkeypatch):
    """A queue built before a start was listed in reports/queue_exclusions.json, or before its match was
    withdrawn (reports/reopened_matches.json), still holds it. It must not be matched again, by hand or by
    copying a look-alike's code onto it: that is how seven withdrawn matches came back once."""
    (tmp_path / "queue_exclusions.json").write_text(json.dumps(
        {"starts": {"pc": [{"va": "0x006DEC00", "kind": "protection", "why": "x"}, {"kind": "broken row"}]}}))
    (tmp_path / "reopened_matches.json").write_text(json.dumps({"matches": [{"key": "pc:0x006DED30"}, "junk"]}))
    monkeypatch.setattr(S, "REPORTS_DIR", tmp_path)
    assert S.never_queued() == {"pc:0x006DEC00", "pc:0x006DED30"}
    monkeypatch.setattr(S, "REPORTS_DIR", tmp_path / "nothing here")
    assert S.never_queued() == set()

    monkeypatch.setattr(S, "NEVER_QUEUED", {"pc:0x006DEC00"})
    monkeypatch.setattr(S, "REGISTRY", {"entries": {}})
    t = {"id": "pc_006DEC00", "bin": "pc", "fva_int": 0x6DEC00, "size": 5, "symbol": "sub_006DEC00", "flags": "/O2"}
    with pytest.raises(ValueError, match="not a function to match"):
        S.record_verified(t, "void f() {}", "Someone", "a tool", {}, write=False)
    assert S.REGISTRY["entries"] == {}


def test_generated_files_are_not_rewritten_after_every_single_match(S, monkeypatch):
    """A batch of matches (submit_matches.py) saved the registry AND rewrote every generated file per match:
    half a minute each with a full registry. The registry is still saved every time; the generated files are
    rewritten at once only when the last rewrite is ten times its own duration ago, else a moment after the
    last match, and always before a push."""
    writes, saved = [], []
    monkeypatch.setattr(S, "write_outputs", lambda *a, **k: writes.append(1))
    monkeypatch.setattr(S, "write_json", lambda *a, **k: saved.append(1))
    monkeypatch.setattr(S, "compiler_version", lambda: "13.10.3052")
    monkeypatch.setattr(S, "OUTPUTS_SETTLE", 3600.0)             # no timer fires inside the test
    S._OUTPUTS.update(written=S.time.time(), took=30.0, stale=False, timer=None)     # a slow rewrite just happened
    S.save_registry()                                            # a match made in the page: written at once
    assert len(writes) == 1
    writes.clear()
    saved.clear()
    S._OUTPUTS.update(written=S.time.time(), took=30.0)          # (the stand-in above took no time)
    monkeypatch.setattr(S._BATCH, "on", True, raising=False)     # matches sent as a batch
    for _ in range(25):
        S.save_registry()
    assert len(saved) == 25 and writes == [] and S._OUTPUTS["stale"]
    S.refresh_outputs()                                          # what a push does first
    assert len(writes) == 1 and not S._OUTPUTS["stale"] and S._OUTPUTS["timer"] is None
    S._OUTPUTS.update(written=S.time.time() - 301.0, took=30.0)  # long enough ago
    S.save_registry()
    assert len(writes) == 2
    S._OUTPUTS.update(written=S.time.time(), took=0.0)           # a small registry: every match shows at once
    S.save_registry()
    assert len(writes) == 3


def test_the_lookalike_worker_defers_the_generated_files_too(S, monkeypatch):
    """Every match of a batch is followed by a save from the look-alike worker's own thread; that one rewrote
    all the generated files each time, so the batch was no faster."""
    import threading
    seen = {}

    class Stop(BaseException):
        pass

    class Jobs:
        def get(self):
            seen["batch"] = getattr(S._BATCH, "on", False)
            raise Stop()

    monkeypatch.setattr(S, "PORT_JOBS", Jobs())

    def run():
        try:
            S._port_worker()
        except Stop:
            pass

    th = threading.Thread(target=run)
    th.start()
    th.join(5)
    assert seen == {"batch": True}


def test_a_twin_of_another_class_starts_with_this_functions_class():
    import decomp_portal_server as S
    t = {"symbol": "pure3d::d3dExtWin32Control::vfunc_22"}
    m = {"symbol": "pure3d::d3dExtXboxControl::vfunc_21"}
    code = ("namespace pure3d {\nclass d3dExtXboxControl { public: virtual void vfunc_21(); };\n"
            "void d3dExtXboxControl::vfunc_21() {}\n}\n")
    new, head = S.own_class(t, m, code, "")
    assert "d3dExtXboxControl" not in new and "d3dExtWin32Control::vfunc_22()" in new
    assert "renamed pure3d::d3dExtWin32Control" in head
    t = {"symbol": "pure3d::SimpleFrameController::vfunc_03"}
    m = {"symbol": "NISResourceLoaderAction::vfunc_03"}
    new, head = S.own_class(t, m, "class NISResourceLoaderAction {};\n", "")
    assert new == "class SimpleFrameController {};\n" and "fix the namespace" in head
    assert S.own_class(t, t, "x", "") == ("x", "")


def test_batch_runs_skip_functions_held_on_the_shared_claim_list(monkeypatch):
    import decomp_portal_server as S
    t = {"id": "pc_00401000", "status": "UNCLAIMED", "claimed_by": "", "claim_expires_at": 0}
    monkeypatch.setattr(S.CLAIMS, "holder", lambda i: ("Bob", 600) if i == "pc_00401000" else None)
    assert S._held_by_someone_else(t, "Alice")
    assert not S._held_by_someone_else(t, "Bob")                    # your own claim from another computer
    monkeypatch.setattr(S.CLAIMS, "holder", lambda i: None)
    assert not S._held_by_someone_else(t, "Alice")


def test_a_function_the_patch_changed_says_so():
    import decomp_portal_server as S
    assert "sound-card crash fix" in S.patch_note({"bin": "pc", "fva_int": 0x006EFFC0})
    assert S.patch_note({"bin": "pc", "fva_int": 0x0049B410}).startswith("New in the official 1.00.2 patch")
    assert S.patch_note({"bin": "pc", "fva_int": 0x00401000}) == ""
    assert S.patch_note({"bin": "xb", "fva_int": 0x006EFFC0}) == ""


def test_stand_ins_dressed_up_as_names_still_count():
    import readability as R
    for c in ("Base_sub_00444D00 x;", "int m_flag1C;", "char m_BufferC0[4];", "int m_ResultFor18;",
              "short m_wordInitFFFF;", "void VirtualSlot0();"):
        assert R.grade(c)["stand_ins"], c
    for c in ("char m_pad04[0x1C];", "float m_Pos2D;", "int m_Matrix44;", "int m_slotCount;", "int m_Health;"):
        assert not R.grade(c)["stand_ins"], c


def test_a_name_one_letter_off_a_contributors_asks_did_you_mean(S, monkeypatch, tmp_path):
    monkeypatch.setattr(S, "AUTH_JSON", tmp_path / "contributor_tokens.json")
    monkeypatch.setattr(S, "LEGACY_AUTH_JSON", tmp_path / "none.json")
    monkeypatch.setattr(S, "known_contributors", lambda: {"RRutherrfordd (Founder)", "NoahBPeterson", "Sam"})
    assert S.similar_contributor("RRutherrford (Founder)") == "RRutherrfordd (Founder)"
    assert S.similar_contributor("NoahBPetersen") == "NoahBPeterson"
    assert S.similar_contributor("Sam2") == ""                          # short names are left alone
    assert S.similar_contributor("Completely New") == ""
    ok, why = S.authenticate("RRutherrford (Founder)", "pin-12345678")
    assert not ok and "did you mean 'RRutherrfordd (Founder)'" in why
    assert not S.authenticate("RRutherrford (Founder)", "pin-12345678", confirm_new=True)[0]
    assert S.authenticate("NoahBPetersen", "pin-12345678", confirm_new=True)[0]
    assert S.authenticate("Completely New", "pin-12345678")[0]


def test_the_protection_removed_copy_under_the_official_name_is_explained(tmp_path, monkeypatch):
    """A download often holds the protection-removed copy named Scarface.exe: the portal says what it is and what
    is still needed (the official US 1.00.2 patch) instead of only "not accepted". Explaining renames nothing:
    the rename happens when the patch is there (test_game_files)."""
    import game_files as GF
    exe = tmp_path / "Scarface.exe"
    exe.write_bytes(b"MZ" + b"\0" * 64)
    monkeypatch.setattr(GF, "is_unprotected_copy", lambda p: str(p).endswith("Scarface.exe"))
    why = GF.refusal(exe)
    assert "copy protection removed" in why and "official US 1.00.2 patch" in why and "Scarface_unprotected.exe" in why
    lines = []
    GF._report({n: ("different" if n == "Scarface.exe" else "ok") for n in GF.EXPECTED}, tmp_path, None, None, lines.append)
    text = "\n".join(lines)
    assert "NOT USED on its own" in text and "another region's patch won't do" in text
    assert exe.exists() and not (tmp_path / "Scarface_unprotected.exe").exists()


def test_archived_matches_are_never_pending(S, monkeypatch, tmp_path):
    """The archived builds' matches are loaded beside the live registry for help, but they are on GitHub
    already: a submission must not carry them (a contributor's bundle came out at 30,619 entries)."""
    live = tmp_path / "reports" / "verified_registry.json"
    (tmp_path / "reports" / "archive").mkdir(parents=True)
    live.write_text('{"entries": {}}', encoding="utf-8")
    (tmp_path / "reports" / "archive" / "registry_xb.json").write_text('{"entries": {}}', encoding="utf-8")
    monkeypatch.setenv("SCARFACE_ARCHIVE", "on")
    monkeypatch.setattr(S, "REGISTRY_JSON", live)
    reg = {"entries": {"xb:0x00011000": {"bin": "xb", "code": "int a();"},
                       "pc:0x00401000": {"bin": "pc", "code": "int b();"}}}
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "published_keys", lambda base=None: frozenset())
    assert S.pending_keys() == ["pc:0x00401000"]
    assert list(S.make_submission("Bo")["entries"]) == ["pc:0x00401000"]


def test_state_sends_source_names_not_their_text(S, monkeypatch, tmp_path):
    """/api/state is asked for after every match: it names reconstructed_src's files and the page loads a file's
    text when it is opened (/api/source). With the text, the answer came to 23 MB and took seconds."""
    (tmp_path / "pc").mkdir()
    (tmp_path / "pc" / "a.cpp").write_text("int a() { return 1; }\n", encoding="utf-8")
    (tmp_path / "b.h").write_text("int b();\n", encoding="utf-8")
    monkeypatch.setattr(S, "RECON_DIR", tmp_path)
    assert S.list_sources(names_only=True) == {"b.h": "", "pc/a.cpp": ""}
    assert S.list_sources()["pc/a.cpp"].startswith("int a()")


def test_an_import_picks_the_function_its_files_verify_line_names(S, monkeypatch):
    """A destructor's file holds the base class's destructor too; its '// verify: ... --match' line says which one
    is the function, and an import checks it the same way the Verify button does."""
    t = {"id": "pc_00401000", "bin": "pc", "fva_int": 0x401000, "va": "0x00401000", "symbol": "sub_00401000",
         "status": "UNCLAIMED", "size": 4, "flags": "/O2", "lookalike_group": ""}
    reg = {"entries": {}}
    monkeypatch.setattr(S, "REGISTRY", reg)
    monkeypatch.setattr(S, "ALL_TASKS", [t])
    for name in ("save_overlay", "save_registry", "append_audit"):
        monkeypatch.setattr(S, name, lambda *a, **k: None)
    monkeypatch.setattr(S, "queue_port", lambda *a, **k: 0)
    seen = []
    monkeypatch.setattr(S, "run_verify", lambda tv, code: seen.append(tv.get("match_substr")) or
                        {"ok": True, "verified": True, "flags": "/O2", **S.MV.CompareResult(True, 4, 4, 4, []).as_dict()})
    code = "// bin: pc\n// va: 0x00401000\n// verify: python portal/verify.py x --match '??1Class_00401000@@UAE@XZ'\n\nint a;"
    st = S.import_submission({"format": S.SUBMISSION_FORMAT, "submitted_by": "Cy",
                              "entries": {"pc:0x00401000": {"code": code, "verified_by": "Cy"}}}, "Founder")
    assert st["added"] == 1 and seen == ["??1Class_00401000@@UAE@XZ"] and t["match_substr"] == "??1Class_00401000@@UAE@XZ"


# --------------------------------------------------------------------------- issue #399: look-alike ports and claims

def test_a_ported_lookalike_gives_back_the_porting_persons_own_shared_claim(S, monkeypatch):
    sent = []
    m = {"id": "pc_00541410"}
    monkeypatch.setattr(S.CLAIMS, "enabled", lambda: True)
    monkeypatch.setattr(S.CLAIMS, "release", lambda task_id, name, pin="": sent.append((task_id, name, pin)))
    monkeypatch.setattr(S.CLAIMS, "kept_secret", lambda name: "s" * 32)
    monkeypatch.setattr(S.CLAIMS, "holder", lambda i: ("Ana", 600))
    assert S.release_own_shared_claim(m, "Ana") and sent == [("pc_00541410", "Ana", "")]
    assert not S.release_own_shared_claim(m, "Bob") and len(sent) == 1          # someone else's claim: never
    monkeypatch.setattr(S.CLAIMS, "holder", lambda i: None)
    assert not S.release_own_shared_claim(m, "Ana") and len(sent) == 1          # not on the shared list
    monkeypatch.setattr(S.CLAIMS, "holder", lambda i: ("Ana", 600))
    monkeypatch.setattr(S.CLAIMS, "kept_secret", lambda name: "")
    assert not S.release_own_shared_claim(m, "Ana") and len(sent) == 1          # no secret kept: no made-up one
    monkeypatch.setattr(S.CLAIMS, "enabled", lambda: False)
    assert not S.release_own_shared_claim(m, "Ana")


def test_a_description_sent_with_a_compile_of_a_matched_function_that_has_none_is_kept(S, monkeypatch):
    t = {"bin": "pc", "fva_int": 0x00529710, "id": "pc_00529710", "symbol": "sub_00529710"}
    entries = {"pc:0x00529710": {"bin": "pc", "va": "0x00529710", "code": "x", "verified_by": "Ana",
                                 "ported_from": "pc_00529770"}}
    monkeypatch.setattr(S, "REGISTRY", {"entries": entries})
    monkeypatch.setattr(S, "save_registry", lambda *a, **k: None)
    monkeypatch.setattr(S, "archived", lambda t: False)
    assert not S.describe_if_missing(t, "", "Ana")
    assert S.describe_if_missing(t, "Makes a new repeat-until-failure action from the value it is given.", "Ana")
    e = entries["pc:0x00529710"]
    assert e["what"].startswith("Makes a new repeat") and e["what_by"] == "Ana" and e["what_how"] == "human"
    assert not S.describe_if_missing(t, "Does something else entirely with its two arguments.", "Bob")
    assert e["what"].startswith("Makes a new repeat") and e["what_by"] == "Ana"     # one that is there is kept
    assert not S.describe_if_missing({"bin": "pc", "fva_int": 0x1, "id": "pc_00000001"}, "A thing it does.", "Ana")


def test_lookalikes_are_recorded_without_the_source_functions_description(S, monkeypatch):
    """They are often different classes: the description is not copied (the port passes none)."""
    import inspect
    src = inspect.getsource(S.port_lookalikes)
    call = src[src.index("record_verified("):]
    assert "what=" not in call[:call.index(")")]


def test_a_function_github_already_has_is_not_claimed_from_a_folder_that_is_behind(S, monkeypatch):
    t = {"bin": "pc", "fva_int": 0x00401000, "id": "pc_00401000"}
    asked = []
    monkeypatch.setattr(S.SU, "disabled", lambda: False)
    monkeypatch.setattr(S.SU, "matched_upstream", lambda base: {"pc:0x00401000": "dnb4ever"})
    fresh = {"state": "behind", "new_matches": 3, "checked": S.time.time(), "running": False}
    monkeypatch.setattr(S, "update_summary", lambda: dict(fresh))
    monkeypatch.setattr(S, "check_for_update", lambda fetch=True: asked.append(1) or dict(fresh))
    assert S.matched_on_github(t) == "dnb4ever" and not asked                   # a recent check is reused
    assert S.matched_on_github({"bin": "pc", "fva_int": 0x00402000, "id": "pc_00402000"}) == ""
    fresh["checked"] = S.time.time() - S.CLAIM_CHECK_SECONDS - 5
    assert S.matched_on_github(t) == "dnb4ever" and asked == [1]                # an old one asks GitHub again
    fresh.update(state="current", new_matches=0, checked=S.time.time())
    assert S.matched_on_github(t) == ""                                         # up to date: nothing to refuse
    fresh.update(state="behind", new_matches=3)
    monkeypatch.setattr(S.SU, "matched_upstream", lambda base: (_ for _ in ()).throw(OSError("no git")))
    assert S.matched_on_github(t) == ""                                         # a failed check never stops a claim
    monkeypatch.setattr(S.SU, "disabled", lambda: True)
    assert S.matched_on_github(t) == ""


def test_the_claim_route_refuses_it_with_who_matched_it(S, monkeypatch):
    t = {"bin": "pc", "fva_int": 0x00401000, "id": "pc_00401000", "status": "UNCLAIMED", "claimed_by": "",
         "claim_expires_at": 0, "symbol": "sub_00401000", "va": "0x00401000", "size": 5}
    monkeypatch.setattr(S, "TASK_BY_ID", {"pc_00401000": t})
    monkeypatch.setattr(S, "archived", lambda t: False)
    monkeypatch.setattr(S, "live_task", lambda t: {"id": t["id"]})
    monkeypatch.setattr(S, "matched_on_github", lambda t: "dnb4ever")
    claimed = []
    monkeypatch.setattr(S.CLAIMS, "enabled", lambda: True)
    monkeypatch.setattr(S.CLAIMS, "claim", lambda *a, **k: claimed.append(a) or ("ok", {}))

    class H(_Replies):
        _auth = lambda self, body: "Ana"                                      # noqa: E731
    h = H()
    S.Handler.post_claim(h, {"id": "pc_00401000"})
    code, out = h.sent[-1]
    assert out["ok"] is False and out["behind"] is True and "dnb4ever already matched" in out["error"]
    assert not claimed and t["status"] == "UNCLAIMED"                           # nothing claimed, here or shared


def test_the_leaderboard_ranks_people_by_bytes(S, monkeypatch):
    """The dashboard's top contributors are ranked by the bytes of machine code they matched, not by how many
    functions: one long function is more work than many tiny ones."""
    reg = {"entries": {"pc:0x1": {"verified_by": "Many", "size": 5}, "pc:0x2": {"verified_by": "Many", "size": 5},
                       "pc:0x3": {"verified_by": "Many", "size": 5}, "pc:0x4": {"verified_by": "Long", "size": 900},
                       "pc:0x5": {"size": 50}}}
    monkeypatch.setattr(S, "REGISTRY", reg)
    assert list(S.leaderboard())[:2] == ["Many", "Long"]
    assert S.leaderboard_bytes() == {"Long": 900, "Many": 15}


def test_run_verify_says_which_flag_set_won_and_which_were_tried(S, monkeypatch):
    """A PC result names the winning set and every set actually compiled (#423)."""
    g6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
    g7 = g6.replace("/G6", "/G7")
    t = {"id": "pc_00401000", "bin": "pc", "fva_int": 0x401000, "size": 6, "flags": g6, "symbol": "sub_00401000"}
    monkeypatch.setattr(S.MV, "find_msvc71_bin", lambda: "cl.exe")
    monkeypatch.setattr(S, "target_bytes", lambda task: b"\x90" * 6)
    monkeypatch.setattr(S, "image_for", lambda b: None)
    monkeypatch.setattr(S, "known_names", lambda b: {})
    score = {g6: 4, g7: 6}
    monkeypatch.setattr(S.MV, "verify_submission", lambda code, tb, flags, *a, **k: {
        "ok": True, **S.MV.CompareResult(score[flags] == 6, score[flags], 6, 6, []).as_dict()})
    r = S.run_verify(t, "void f() {}")
    assert r["verified"] and r["flags"] == g7 and r["flags_tried"] == [g7]
    score.update({g6: 5, g7: 3})
    r = S.run_verify(t, "void f() {}")
    assert not r["verified"] and r["flags"] == g6 and r["flags_tried"] == [g7, g6]
    score.update({g6: 6})
    r = S.run_verify(t, "void f() {}")
    assert r["verified"] and r["flags"] == g6 and r["flags_tried"] == [g7, g6]
    for old in (dict(t, status="VERIFIED"), S.submission_task(t, {"flags": g6})[0]):
        assert S.run_verify(old, "void f() {}")["flags_tried"] == [g6]


def test_a_cleanroom_withdrawal_lets_the_function_be_matched_again():
    """Matches withdrawn for names from the 2003 Hit & Run reference pack (kind "cleanroom") are real functions:
    the old record goes, a fresh match recorded after the withdrawal stays, and the queue keeps them."""
    import importlib.util
    from pathlib import Path
    root = Path(__file__).resolve().parents[2]
    spec = importlib.util.spec_from_file_location("reopen_matches", root / "portal" / "scripts" / "reopen_matches.py")
    RM = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(RM)
    row = {"key": "pc:0x00656BB0", "kind": "cleanroom", "why": "w", "withdrawn_at": "2026-12-15 05:00:00"}
    registry = {"entries": {"pc:0x00656BB0": {"size": 10, "symbol": "x", "verified_by": "A", "verified_at": "2026-12-02 21:42:37"}}}
    assert RM.apply(registry, {"matches": [row]}) == ["pc:0x00656BB0"] and registry["entries"] == {}
    registry["entries"]["pc:0x00656BB0"] = {"size": 10, "symbol": "sub_00656BB0", "verified_by": "B", "verified_at": "2026-12-16 10:00:00"}
    assert RM.apply(registry, {"matches": [row]}) == [] and "pc:0x00656BB0" in registry["entries"]

    spec = importlib.util.spec_from_file_location("check_repo", root / "portal" / "scripts" / "check_repo.py")
    CR = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(CR)
    reopened = json.loads((root / "reports" / "reopened_matches.json").read_text(encoding="utf-8"))["matches"]
    clean = {r["key"] for r in reopened if r.get("kind") == "cleanroom"}
    assert clean and "cleanroom" not in CR.withdrawn_matches().values()   # one (0x006DF6E0) is also a protection start
    assert "hnr-src-2003" not in (root / "reports" / "names.json").read_text(encoding="utf-8")
