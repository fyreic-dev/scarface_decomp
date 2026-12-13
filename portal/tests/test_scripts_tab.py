"""The portal's Game Scripts tab: scripts grouped by game version, other versions compared with retail."""
import importlib
import sys

import pytest

from conftest import PORTAL


@pytest.fixture()
def server(tmp_path, monkeypatch):
    sys.path.insert(0, str(PORTAL))
    srv = importlib.import_module("decomp_portal_server")
    root = tmp_path / "scripts_and_data"
    files = {
        "xbox/scriptc/a.cso": b"same bytes",
        "xbox/scriptc/missions/m.cso": b"retail m",
        "xbox/ai/common.dtr": b"dtr",
        "prototype/scriptc/a.cso": b"same bytes",
        "prototype/scriptc/missions/m.cso": b"older m",
        "prototype/scriptc/editor.cso": b"cut from retail",
        "prototype/packages/azones/x/x.cs": b'Renderer_PropCreateBegin("x.p3d", "1");',
        "uploads/mine.cso": b"mine",
        "old_upload.dso": b"loaded before folders",
        "xbox/art/notes.txt": b"not a script",
    }
    for rel, data in files.items():
        (root / rel).parent.mkdir(parents=True, exist_ok=True)
        (root / rel).write_bytes(data)
    monkeypatch.setattr(srv, "SCRIPTS_DIR", root)
    monkeypatch.setitem(srv._SCRIPT_INDEX, "key", None)
    return srv


def test_index_groups_by_version_and_compares_with_retail(server):
    items, versions = server.script_index()
    by = {i["path"]: i for i in items}
    assert "xbox/art/notes.txt" not in by and len(items) == 9
    assert [v["id"] for v in versions] == ["xbox", "prototype", "uploads"]
    assert {v["id"]: v["count"] for v in versions} == {"xbox": 3, "prototype": 4, "uploads": 2}
    assert by["prototype/scriptc/a.cso"]["compare"] == "same"
    assert by["prototype/scriptc/missions/m.cso"]["compare"] == "changed"
    assert by["prototype/scriptc/editor.cso"]["compare"] == "only here"
    assert by["xbox/scriptc/a.cso"]["compare"] == "" and by["uploads/mine.cso"]["compare"] == ""
    assert by["old_upload.dso"]["version"] == "uploads"
    assert "decompiled_code" not in by["xbox/scriptc/a.cso"]        # the list stays light
    assert items[0]["version"] == "xbox"                              # retail first


def test_index_notices_new_files(server):
    assert len(server.script_index()[0]) == 9
    (server.SCRIPTS_DIR / "prototype" / "scriptc" / "b.cso").write_bytes(b"new")
    assert len(server.script_index()[0]) == 10


def test_detail_reads_one_file_and_refuses_paths_outside(server):
    cs = server.script_detail("prototype/packages/azones/x/x.cs")
    assert cs["ok"] and "Renderer_PropCreateBegin" in cs["decompiled_code"] and "source" in cs["format"]
    bad = server.script_detail("xbox/scriptc/a.cso")                  # not a real compiled script
    assert bad["ok"] and bad["format"] == "could not be read"
    for path in ("../../decomp_portal_server.py", "xbox/art/notes.txt", "", "xbox/nothing.cso"):
        assert not server.script_detail(path)["ok"], path



def test_compiled_scripts_are_shown_as_torquescript_with_names(server):
    import torque_script as TS
    src = 'function Tony::greet(%this)\n{\n    echo("Tony says hi");\n}\n'
    (server.SCRIPTS_DIR / "xbox" / "scriptc" / "tony.cso").write_bytes(TS.compile_text(src))
    d = server.script_detail("xbox/scriptc/tony.cso")
    assert d["ok"] and "byte for byte" in d["format"]
    assert "function Tony::" in d["decompiled_code"]           # "Tony" is a word in the folder's strings
    assert 'echo' in d["decompiled_code"] or "stx" in d["decompiled_code"]
    assert "FUNC_DECL" in d["disasm"]
    assert server.script_names("xbox") is server.script_names("xbox")     # worked out once per folder


def test_every_script_is_checked_once_and_counted(server, monkeypatch):
    import torque_script as TS
    (server.SCRIPTS_DIR / "xbox" / "scriptc" / "tony.cso").write_bytes(TS.compile_text('$a = "Tony";\n'))
    monkeypatch.setattr(server, "SCRIPT_CHECK_FILE", server.SCRIPTS_DIR / ".decompile_check.json")
    monkeypatch.setitem(server._SCRIPT_INDEX, "key", None)
    res = server.check_scripts(verbose=False)
    assert res["xbox/scriptc/tony.cso"] is True and res["xbox/scriptc/a.cso"] is False   # a.cso is not a script
    xbox = {v["id"]: v for v in server.script_check_summary()["versions"]}["xbox"]
    assert (xbox["compiled"], xbox["checked"], xbox["exact"]) == (3, 3, 1)
    files = {f["path"]: f for f in server.script_list_payload()["files"]}
    assert files["xbox/scriptc/tony.cso"]["exact"] is True and files["xbox/ai/common.dtr"]["exact"] is None

    def boom(*a, **k):
        raise AssertionError("checked again although nothing changed")
    monkeypatch.setattr(TS, "check", boom)
    assert server.check_scripts(verbose=False) == res                 # from the saved results


# --------------------------------------------------------------------------- searching inside the scripts
def _with_tony(server):
    import torque_script as TS
    src = 'function Tony::greet(%this)\n{\n    echo("Tony says hi");\n    SpawnVehicle("sedan");\n}\n'
    (server.SCRIPTS_DIR / "xbox" / "scriptc" / "tony.cso").write_bytes(TS.compile_text(src))
    server._SCRIPT_INDEX["key"] = None


def test_a_word_is_found_inside_every_script_with_its_lines(server):
    _with_tony(server)
    server.build_script_texts()
    res = server.script_search("says HI")                      # letter case doesn't matter
    assert res["ok"] and res["ready"] and (res["files"], res["lines"]) == (1, 1)
    hit = res["hits"][0]
    assert hit["path"] == "xbox/scriptc/tony.cso" and hit["count"] == 1
    line = hit["lines"][0]
    assert "Tony says hi" in line["text"]
    shown = server.script_detail("xbox/scriptc/tony.cso")["decompiled_code"].split("\n")
    assert "Tony says hi" in shown[line["line"] - 1]            # the line number is the one the tab shows
    assert server.script_search("decompiled from")["files"] == 0    # the tab's own note on top is not the game's text
    assert server.script_search("same bytes")["files"] == 0         # nor is a file that could not be read
    plain = server.script_search("x.p3d")                       # a plain-text script is searched too
    assert [h["path"] for h in plain["hits"]] == ["prototype/packages/azones/x/x.cs"]
    assert server.script_search("x.p3d", "xbox")["files"] == 0  # only the version asked for
    assert server.script_search("nothing-like-this")["hits"] == []
    assert not server.script_search("a")["ok"] and not server.script_search("x" * 300)["ok"]


def test_the_scripts_text_is_kept_and_only_a_changed_file_is_read_again(server, monkeypatch):
    import script_search as SS
    _with_tony(server)
    server.build_script_texts()
    assert (server.SCRIPTS_DIR / SS.CACHE_NAME).is_file()
    assert SS.CACHE_NAME not in " ".join(i["path"] for i in server.script_index()[0])     # not listed as a script
    read = []
    real = server.script_text
    monkeypatch.setattr(server, "script_text", lambda rel: read.append(rel) or real(rel))
    monkeypatch.setitem(server._SCRIPT_TEXT, "key", None)       # as after a restart
    server.build_script_texts()
    assert read == []                                           # all from the kept copy
    (server.SCRIPTS_DIR / "prototype" / "packages" / "azones" / "x" / "x.cs").write_bytes(b'echo("changed here");')
    server.build_script_texts()
    # the changed file, and the loose files shown with every folder's words (their names can change with it)
    assert "prototype/packages/azones/x/x.cs" in read and not [r for r in read if r.startswith("xbox/")]
    assert server.script_search("changed here")["files"] == 1 and server.script_search("x.p3d")["files"] == 0


def test_the_first_search_says_the_scripts_are_still_being_read(server, monkeypatch):
    _with_tony(server)
    started = []

    class Later:
        def __init__(self, target=None, **kw):
            self.target = target

        def start(self):
            started.append(self.target)

    monkeypatch.setattr(server.threading, "Thread", Later)
    monkeypatch.setitem(server._SCRIPT_TEXT, "running", False)
    first = server.script_search("Tony")
    assert first["ok"] and first["ready"] is False and first["total"] == len(server.script_index()[0])
    assert len(started) == 1
    server.script_search("Tony")
    assert len(started) == 1                                    # one reading at a time
    started[0]()
    assert server.script_search("Tony")["ready"] is True


def test_a_script_command_is_explained_from_the_projects_reports(tmp_path):
    import json
    import script_search as SS
    (tmp_path / "script_bindings.json").write_text(json.dumps({"versions": {"xb": [
        {"class": "", "name": "SpawnVehicle", "handler": "0x00010000", "fewest": 2, "most": 4, "returns": "int"},
        {"class": "CharacterObject", "name": "AddHealth", "handler": "0x00020000", "fewest": 3, "most": 3, "returns": "void"},
        {"class": "VehicleObject", "name": "AddHealth", "handler": "0x00030000", "fewest": 3, "most": 3, "returns": "void"}]}}))
    (tmp_path / "script_typed_bindings.json").write_text(json.dumps({"versions": {"pc": {"typed": [
        {"class": "", "name": "CDT_Initialize", "function": "0x0057D4D0", "returns": "void", "fewest": 3, "most": 3,
         "prototype": "void CDT_Initialize(ScriptObject*, unsigned int)"}]}}}))
    (tmp_path / "names.json").write_text(json.dumps({"names": {
        "pc:0x00401000": {"name": "Script::SpawnVehicle"}, "pc:0x00402000": {"name": "Script::CharacterObject_AddHealth"}}}))
    (tmp_path / "verified_registry.json").write_text(json.dumps({"entries": {
        "pc:0x00401000": {"what": "Makes a vehicle from its name."}}}))
    commands = SS.load_commands(tmp_path)
    spawn = SS.command_help("spawnvehicle", commands)
    assert len(spawn) == 1 and spawn[0]["pc"] == "0x00401000" and spawn[0]["matched"]
    text = SS.describe(spawn[0])
    assert "1 to 3 arguments" in text and "whole number" in text and "Makes a vehicle" in text and "(matched)" in text
    both = SS.command_help("AddHealth", commands)               # the same name in two classes
    assert [c["class"] for c in both] == ["CharacterObject", "VehicleObject"]
    assert "1 argument," in SS.describe(both[0]) and "not matched yet" in SS.describe(both[0])
    assert "PC function" not in SS.describe(both[1])            # no PC address known: not made up
    assert [c["class"] for c in SS.command_help("VehicleObject::AddHealth", commands)] == ["VehicleObject"]
    typed = SS.command_help("CDT_Initialize", commands)[0]
    assert "2 arguments" in SS.describe(typed) and "ScriptObject*" in SS.describe(typed)
    assert SS.command_help("NoSuchCommand", commands) == [] and SS.load_commands(tmp_path / "missing") == []


def test_search_from_the_command_line(server, capsys):
    import script_search as SS
    _with_tony(server)
    assert SS.main(["SEDAN", "--scripts-dir", str(server.SCRIPTS_DIR), "--bin-dir", str(server.SCRIPTS_DIR.parent),
                    "--version", "xbox"]) == 0
    out = capsys.readouterr().out
    assert "xbox/scriptc/tony.cso  (1 line)" in out and '("sedan");' in out and "1 line in 1 file" in out
