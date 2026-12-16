"""Sending prepared matches to the portal (portal/scripts/submit_matches.py)."""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import submit_matches as S  # noqa: E402

FILE = '''// bin: xb
// va: 0x00243FA0
// what: The game's name key.
// spec: docs/cleanroom/SPEC-006 section 5
// tool: Claude
// a comment that is not a field: it stays in the code
extern "C" int f(void);
// va: 0x00000001
'''


def test_a_proposal_says_which_function_it_is():
    fields, code = S.read_proposal(FILE)
    assert fields == {"bin": "xb", "va": "0x00243FA0", "what": "The game's name key.",
                      "spec": "docs/cleanroom/SPEC-006 section 5", "tool": "Claude"}       # not the line after the code began
    assert code == FILE and S.task_id(fields) == "xb_00243FA0"
    assert S.task_id({"va": "0x10"}) is None and S.task_id({"bin": "xb", "va": "what"}) is None


def test_keeps_copies_and_shows_what_was_actually_recorded(tmp_path, monkeypatch, capsys):
    for name in ("a", "b", "c"):
        (tmp_path / (name + ".cpp")).write_text(FILE)
    monkeypatch.setattr(S, "call", lambda *a: {})
    monkeypatch.setattr(S, "queued_here", lambda: set())
    monkeypatch.setattr(S, "ask_pin", lambda *_: "test")
    monkeypatch.setattr(S, "check_name", lambda *a: a[1])
    replies = iter([(True, "verified"), (True, "already verified"), (False, "try again")])
    monkeypatch.setattr(S, "submit", lambda *a: next(replies))
    monkeypatch.setattr(S, "offer_publish", lambda *a: sys.exit("must not publish partial results"))
    assert S.main(["--folder", str(tmp_path), "--revise-folder", str(tmp_path / "none"),
                   "--keep", "--handle", "Owner", "--publish"]) == 1
    assert "1 newly verified here, 1 already verified, 1 to retry" in capsys.readouterr().out
    assert len(list(tmp_path.glob("*.cpp"))) == 3


def test_publish_requires_a_ready_maintainer_and_confirmation(monkeypatch):
    state = {"pending": 2, "maintainers": ["Owner"], "publish_main": True}
    sent = []

    def route(base, path, body=None):
        if path == "/api/state":
            return state
        sent.append(path)
        return {"ok": True, "mode": "pushed", "message": "Published."}

    monkeypatch.setattr(S, "call", route)
    monkeypatch.setattr("builtins.input", lambda _: "")
    assert S.offer_publish("local", "Owner", "test") == 0
    monkeypatch.setattr("builtins.input", lambda _: "PUBLISH")
    assert S.offer_publish("local", "Other", "test") == 1
    state["porting"] = 1
    assert S.offer_publish("local", "Owner", "test") == 1
    state.update(porting=0, publish_main=False)
    assert S.offer_publish("local", "Owner", "test") == 1
    state["publish_main"] = True
    assert not sent and S.offer_publish("local", "Owner", "test") == 0
    assert sent == ["/api/submit"]


def test_one_proposal_goes_through_claim_and_verify(tmp_path, monkeypatch):
    path = tmp_path / "xb_00243FA0.cpp"
    path.write_text(FILE, encoding="utf-8")
    asked = []
    answers = {"/api/task?id=xb_00243FA0": {"ok": True, "task": {"status": "UNCLAIMED"}}, "/api/claim": {"ok": True},
               "/api/verify": {"ok": True, "verified": True, "total_bytes": 75}}

    def call(base, where, body=None):
        asked.append((where, body))
        return answers[where]
    monkeypatch.setattr(S, "call", call)
    assert S.submit("http://x", "me", "1234", path) == (True, "verified, 75 bytes")
    assert [a[0] for a in asked] == ["/api/task?id=xb_00243FA0", "/api/claim", "/api/verify"]
    sent = asked[2][1]
    assert sent["id"] == "xb_00243FA0" and sent["what"] == "The game's name key." and sent["tool_used"] == "Claude"
    answers["/api/verify"] = {"ok": True, "verified": False, "matched_bytes": 70, "total_bytes": 75}
    answers["/api/cancel"] = {"ok": True}
    assert S.submit("http://x", "me", "1234", path) == (False, "not a match: 70 of 75 bytes")
    assert asked[-1][0] == "/api/cancel"                                       # the claim is given back
    answers["/api/task?id=xb_00243FA0"] = {"ok": False, "error": "Function not found."}
    assert S.submit("http://x", "me", "1234", path)[0] is False


def test_one_recorded_meanwhile_as_a_look_alike_is_a_success(tmp_path, monkeypatch):
    """The portal matches the look-alikes of each recorded function in the background: one can be recorded
    between this script's look at it and its claim or compile. Its file goes, like an already verified one."""
    path = tmp_path / "xb_00243FA0.cpp"
    path.write_text(FILE, encoding="utf-8")
    looks = iter([{"status": "UNCLAIMED"}, {"status": "VERIFIED"}])
    answers = {"/api/claim": {"ok": False, "error": "Already verified."}}

    def call(base, where, body=None):
        return {"ok": True, "task": next(looks)} if where.startswith("/api/task") else answers[where]
    monkeypatch.setattr(S, "call", call)
    ok, said = S.submit("http://x", "me", "1234", path)
    assert ok and "look-alike" in said
    looks = iter([{"status": "CLAIMED"}, {"status": "VERIFIED"}])                # recorded while it compiled
    answers.update({"/api/claim": {"ok": True}, "/api/cancel": {"ok": True},
                    "/api/verify": {"ok": False, "error": "Your claim expired or was released while compiling."}})
    assert S.submit("http://x", "me", "1234", path)[0] is True
    looks = iter([{"status": "UNCLAIMED"}, {"status": "CLAIMED"}])                # someone else's claim: a failure
    answers["/api/claim"] = {"ok": False, "error": "Claimed by Bob."}
    assert S.submit("http://x", "me", "1234", path) == (False, "couldn't claim it: Claimed by Bob.")


def test_a_portal_of_another_copy_is_named_before_anything_is_sent(tmp_path, monkeypatch):
    """A second copy of the project on the same computer, started by mistake, answers on the same port and
    knows none of this folder's functions (with no game files it knows none at all)."""
    path = tmp_path / "xb_00243FA0.cpp"
    path.write_text(FILE, encoding="utf-8")
    queue = tmp_path / "queue.json"
    queue.write_text('[{"id": "xb_00243FA0", "bin": "xb"}, {"id": "xb_00100000"}, "junk"]', encoding="utf-8")
    here = S.queued_here(queue)
    assert here == {"xb_00243FA0", "xb_00100000"}
    assert S.queued_here(tmp_path / "none.json") == set()                       # no queue built yet: nothing to say
    answers = {"/api/task?id=xb_00243FA0": {"ok": False, "error": "Function not found."}, "/api/queue?limit=1": {"total": 0}}
    monkeypatch.setattr(S, "call", lambda base, where, body=None: answers[where])
    said = S.another_portal("http://x", [path], here, tmp_path)
    assert "is not this folder's" in said and "xb_00243FA0" in said and "without the game files" in said
    assert str(tmp_path / "START_PORTAL.bat") in said
    answers["/api/queue?limit=1"] = {"total": 31000}                              # an older queue, not an empty one
    assert "without the game files" not in S.another_portal("http://x", [path], here, tmp_path)
    answers["/api/task?id=xb_00243FA0"] = {"ok": True, "task": {"status": "UNCLAIMED"}}
    assert S.another_portal("http://x", [path], here, tmp_path) is None           # this folder's portal
    assert S.another_portal("http://x", [path], set(), tmp_path) is None          # nothing to compare with


def test_the_waiting_matches_are_well_formed():
    for path in sorted((Path(__file__).resolve().parents[2] / "reports" / "to_submit").glob("*.cpp")):
        fields, _code = S.read_proposal(path.read_text(encoding="utf-8"))
        assert S.task_id(fields) == path.stem, path.name                        # named after its function
        # a sentence saying what it does, except from the portal's starter code (no AI), which only writes
        # one when the code's shape says it for certain (and marks it "how: shape")
        starter = fields.get("tool", "") == "the portal's starter code (no AI)"
        # ... and except a match carried over to its byte twin in another build by machine
        # (portal/scripts/port_twins.py): it says what its twin's match says, marked "how: twin", or nothing
        carried = fields.get("tool", "").endswith("carried over by port_twins.py")
        assert (fields.get("what") or starter or carried) and len(fields.get("what", "")) <= 160, path.name
        if starter and fields.get("what"):
            assert fields.get("how") == "shape", path.name
        if carried and fields.get("what"):
            assert fields.get("how") == "twin", path.name
        # where it came from: a spec, or the tool that wrote it (agent.py keep's own rule); a look-alike
        # names the already matched function it copies
        assert fields.get("spec") or fields.get("tool"), path.name
        if "look-alike" in fields.get("tool", ""):
            assert re.search(r"look-alike of (\w+ )?0x[0-9A-F]{8}", fields["tool"]), path.name


def test_a_verify_line_says_which_function_and_flags():
    text = ("// bin: xb\n// va: 0x00025400\n// verify: python portal/verify.py x.cpp --va 0x00025400 --bin xb "
            "--match '??_I' --flags \"/O2 /Ot /Oy /G6 /Gd /GR /Zp4\"   (built without /EHsc)\nint x;\n")
    assert S.verify_options(text) == {"match": "??_I", "flags": "/O2 /Ot /Oy /G6 /Gd /GR /Zp4"}
    assert S.verify_options("// bin: xb\nint x;\n") == {}


def test_better_text_for_a_matched_function_is_kept_only_when_clearer(tmp_path, monkeypatch):
    path = tmp_path / "xb_00243FA0.cpp"
    path.write_text(FILE, encoding="utf-8")
    asked = []
    answers = {"/api/task?id=xb_00243FA0": {"ok": True, "task": {"status": "VERIFIED"}},
               "/api/verify": {"ok": True, "verified": True, "revised": True}}

    def call(base, where, body=None):
        asked.append((where, body))
        return answers[where]
    monkeypatch.setattr(S, "call", call)
    assert S.revise("http://x", "me", "1234", path) == (True, "kept in place of the stored text")
    body = asked[-1][1]
    assert body["keep_revision"] is True and body["only_if_clearer"] is True and "/api/claim" not in [a[0] for a in asked]
    answers["/api/verify"] = {"ok": True, "verified": True, "revised": False, "not_kept": "It leaves 3 thing(s) to name; the stored text leaves 2."}
    assert S.revise("http://x", "me", "1234", path)[0] is True                     # nothing to gain: the file can go
    answers["/api/verify"] = {"ok": True, "verified": False, "matched_bytes": 70, "total_bytes": 75}
    assert S.revise("http://x", "me", "1234", path) == (False, "no longer matches: 70 of 75 bytes")
    answers["/api/task?id=xb_00243FA0"] = {"ok": True, "task": {"status": "UNCLAIMED"}}
    assert "not matched yet" in S.revise("http://x", "me", "1234", path)[1]
