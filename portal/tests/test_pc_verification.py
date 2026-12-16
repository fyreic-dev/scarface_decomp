"""Fresh PC submissions need a complete comparison, even when the candidate score reaches 100%."""
import sys
from types import SimpleNamespace

import pytest

import conftest
import decompme as DME
import game_files
import msvc_verify as MV
import sf_binaries
from test_exception_frames import Image

sys.path.insert(0, str(conftest.PORTAL))
import agent
import decomp_portal_server as server
import verify


VA = 0x00401000
TARGET = b"\xb8\x00\x20\x40\x00\xc3"  # mov eax, 0x00402000; ret
SOURCE = "// bin: pc\n// va: 0x00401000\nextern int data;\nint *sub_00401000() { return &data; }"
G6, G7 = "/O2 /G6", "/O2 /G7"


def compiled(symbol, code=TARGET):
    """Only the compiler is simulated. Read a real COFF object, select the function and check relocations."""
    relocs = [DME.Reloc(1, symbol, MV.REL_DIR32)] if symbol else []
    return MV.CompileResult(True, DME.build_target_object(code, relocs, "_sub_00401000"))


@pytest.fixture
def pc(monkeypatch, tmp_path):
    t = dict(bin="pc", fva_int=VA, va="0x00401000", id="pc_00401000", symbol="sub_00401000",
             status="UNCLAIMED", size=len(TARGET), flags=G6)
    image = Image()
    image.put(VA, TARGET)
    image.put(0x402000, b"\0" * 4)
    path = tmp_path / "pc_00401000.cpp"
    path.write_text(SOURCE, encoding="utf-8")
    builds, calls = {}, []

    def compile_cpp(code, flags, **kwargs):
        calls.append((code, flags))
        return builds.get(flags, compiled("_data"))

    monkeypatch.setattr(MV, "find_msvc71_bin", lambda: "cl.exe")
    monkeypatch.setattr(MV, "compiler_version", lambda: "fixture")
    monkeypatch.setattr(MV, "compile_cpp", compile_cpp)
    monkeypatch.setattr(MV, "compile_many", lambda codes, flags, **kwargs: [compile_cpp(c, flags) for c in codes])
    monkeypatch.setattr(server, "image_for", lambda b: image)
    monkeypatch.setattr(server, "known_names", lambda b: {})
    monkeypatch.setattr(server, "ALL_TASKS", [t])
    monkeypatch.setattr(server, "REGISTRY", {"entries": {}})
    monkeypatch.setattr(server, "IMPORT_STATUS", {})
    monkeypatch.setattr(server, "compiler_build", lambda: "fixture")
    for name in ("save_registry", "append_audit", "save_overlay", "queue_port"):
        monkeypatch.setattr(server, name, lambda *a, **k: None)
    monkeypatch.setattr(agent, "find", lambda b, va: t)
    monkeypatch.setattr(agent, "image", lambda b: image)
    monkeypatch.setattr(agent, "known_names", lambda b: {})
    monkeypatch.setattr(verify, "BINARIES", {"pc": path})
    monkeypatch.setattr(game_files, "refusal", lambda path: "")
    monkeypatch.setattr(sf_binaries, "BinaryImage", lambda path: image)
    args = SimpleNamespace(bin="pc", file=path, va=t["va"], flags=verify.DEFAULT_FLAGS,
                           size=len(TARGET), match="", show_diff=False)
    return SimpleNamespace(task=t, image=image, path=path, builds=builds, calls=calls, args=args)


def test_unchecked_relocation_is_not_a_match_in_any_pc_checker(pc, capsys):
    r = server.run_verify(pc.task, SOURCE, object_b64="ignored by PC")
    assert r["ok"] and r["bytes_exact"] and r["matched_bytes"] == r["total_bytes"] == 6
    assert not r["verified"] and not r["is_exact"]
    assert r["reloc_unverified"] == 1 and "unchecked" in r["verification_error"]
    assert pc.calls == [(SOURCE, G6), (SOURCE, G7)]
    assert not agent.check(pc.path)[0] and not agent.check_many([pc.path])[0][0]
    assert verify.check(pc.args) == 1
    out = capsys.readouterr().out
    assert "unchecked" in out and "NOT VERIFIED" in out


def test_game_tuning_tries_the_original_flags_on_a_tied_unresolved_address(pc, capsys):
    pc.task["flags"] = MV.PC_G6
    pc.builds[MV.PC_G6] = compiled("_DAT_00402000")
    for r in (server.run_verify(pc.task, SOURCE), agent.check(pc.path)[1], agent.check_many([pc.path])[0][1]):
        assert r["verified"] and r["reloc_checked"] == 1 and r["flags"] == MV.PC_G6
        assert r["flags_tried"] == [MV.PC_G7, MV.PC_G6]
    pc.calls.clear()
    assert verify.check(pc.args) == 0
    assert [fl for _, fl in pc.calls] == [MV.PC_G7, MV.PC_G6]
    pc.args.flags_given = True
    pc.calls.clear()
    assert verify.check(pc.args) == 0 and pc.calls == [(SOURCE, MV.PC_G6)]


def test_auto_tuning_keeps_old_diagnostics_and_explicit_flags(pc):
    pc.task["flags"] = MV.PC_G6
    for r in (server.run_verify(pc.task, SOURCE), agent.check(pc.path)[1], agent.check_many([pc.path])[0][1]):
        assert not r["verified"] and r["flags"] == MV.PC_G6 and r["reloc_unverified"] == 1
    pc.builds[MV.PC_G7] = compiled("_DAT_00402000")
    assert agent.check(pc.path)[1]["flags_tried"] == [MV.PC_G7]
    assert not agent.check(pc.path, flags=MV.PC_G6)[0]
    pinned = f"// verify: --flags '{MV.PC_G6}'\n" + SOURCE
    (ok, r, *_), = agent.check_many([("pinned", pinned)])
    assert not ok and r["flags_tried"] == [MV.PC_G6]


def test_server_retries_after_first_tuning_cannot_select_a_function(pc):
    pc.task["flags"] = MV.PC_G6
    pc.builds[MV.PC_G7] = MV.CompileResult(False, error="first build unavailable")
    pc.builds[MV.PC_G6] = compiled("_DAT_00402000")
    r = server.run_verify(pc.task, SOURCE)
    assert r["verified"] and r["flags_tried"] == [MV.PC_G7, MV.PC_G6]


def test_library_auto_order_agrees_across_verifiers_and_keeps_fallbacks(pc):
    va = 0x0064AC70
    pc.image.put(va, TARGET)
    pc.task.update(fva_int=va, va=f"0x{va:08X}", flags=MV.PC_G6, match_substr="sub_00401000")
    # Move the synthetic function to another address without changing its symbol.
    source = SOURCE.replace("// va: 0x00401000", "// va: 0x0064AC70")
    pc.path.write_text(source, encoding="utf-8")
    pc.args.va = pc.task["va"]
    pc.args.match = pc.task["match_substr"]
    options = [MV.PC_G7, MV.PC_G6, MV.PC_G6.replace(" /EHsc", ""), MV.PC_G7.replace(" /EHsc", "")]
    for result in (server.run_verify(pc.task, source), agent.check(pc.path)[1], agent.check_many([pc.path])[0][1]):
        assert not result["verified"] and result["flags_tried"] == options
        assert result["flags"] == MV.PC_G6 and result["reloc_unverified"] == 1
    pc.builds[options[-1]] = compiled("_DAT_00402000")
    pc.builds[MV.PC_G7] = MV.CompileResult(False, error="first build unavailable")
    for result in (server.run_verify(pc.task, source), agent.check(pc.path)[1], agent.check_many([pc.path])[0][1]):
        assert result["verified"] and result["flags_tried"] == options
        assert result["flags"] == options[-1] and result["reloc_checked"] == 1
    pc.calls.clear()
    assert verify.check(pc.args) == 0 and [fl for _, fl in pc.calls] == options
    pc.builds[MV.PC_G7] = compiled("_DAT_00402000")
    assert server.run_verify(pc.task, source)["flags_tried"] == [MV.PC_G7]
    assert agent.check(pc.path)[1]["flags_tried"] == [MV.PC_G7]
    assert agent.check_many([pc.path])[0][1]["flags_tried"] == [MV.PC_G7]
    assert not agent.check(pc.path, flags=MV.PC_G6)[0]
    pinned, error = server.submission_task(pc.task, {"flags": MV.PC_G6})
    assert not error and server.flag_options(pinned) == [MV.PC_G6, MV.PC_G7, *options[2:]]
    assert server.flag_options(dict(pc.task, status="VERIFIED")) == server.flag_options(pinned)


@pytest.mark.parametrize("failed", [1, 2])
def test_library_failure_in_the_middle_does_not_hide_an_exact_match(pc, failed):
    va = 0x0064AC70
    pc.image.put(va, TARGET)
    pc.task.update(fva_int=va, va=f"0x{va:08X}", flags=MV.PC_G6, match_substr="sub_00401000")
    options = server.flag_options(pc.task)
    assert len(options) == 4
    pc.builds[options[failed]] = MV.CompileResult(False, error="target not emitted")
    pc.builds[options[-1]] = compiled("_DAT_00402000")
    result = server.run_verify(pc.task, SOURCE)
    assert result["flags_tried"] == options and result["flags"] == options[-1]
    assert result["verified"] and result["reloc_checked"] == 1


def test_later_flags_can_tie_the_byte_score_and_resolve_the_address(pc, capsys):
    pc.builds[G7] = compiled("_DAT_00402000")
    result = server.run_verify(pc.task, SOURCE)
    assert result["verified"] and result["reloc_checked"] == 1 and result["flags"] == G7
    for ok, r, *_ in (agent.check(pc.path), agent.check_many([pc.path])[0]):
        assert ok and r["flags"] == G7 and r["flags_tried"] == [G6, G7]
    pc.builds[verify.DEFAULT_FLAGS.replace("/G6", "/G7")] = pc.builds[G7]
    assert verify.check(pc.args) == 0
    assert "NOT VERIFIED" not in capsys.readouterr().out


@pytest.mark.parametrize("obj,reason", [
    (compiled(None), "Hard-coded address"),
    (compiled("_DAT_00402001"), "Relocation mismatch"),
    (compiled("_DAT_00402000", TARGET[:-1] + b"\x90"), "5 of 6 bytes"),
    (compiled("_DAT_00402000", TARGET + b"\x90"), "compiled 7"),
])
def test_comparison_requires_the_entire_body_and_every_address(pc, obj, reason):
    pc.builds.update({G6: obj, G7: obj})
    result = server.run_verify(pc.task, SOURCE)
    assert not result["verified"] and reason in result["verification_error"]


def test_a_score_trimming_a_trailing_int3_does_not_verify_the_full_target(pc):
    body = b"\xe8\0\0\0\0"
    pc.image.put(VA, body + b"\xcc")
    pc.builds.update({G6: compiled(None, body), G7: compiled(None, body)})
    r = server.run_verify(pc.task, SOURCE)
    assert r["matched_bytes"] == r["total_bytes"] == 5 and not r["verified"] and not r["bytes_exact"]
    assert "Expected 6 bytes" in r["verification_error"]
    assert not agent.check(pc.path)[0] and not agent.check_many([pc.path])[0][0]


def test_no_truncated_target_or_missing_proof_can_be_recorded(pc, monkeypatch):
    monkeypatch.setattr(server, "target_bytes", lambda t: TARGET[:-1])
    assert not server.run_verify(pc.task, SOURCE)["ok"] and not pc.calls
    with pytest.raises(ValueError):
        server.record_verified(pc.task, SOURCE, "Alice", "", {"ok": True, "verified": True})
    assert not server.REGISTRY["entries"]


def test_link_time_codegen_also_refuses_unavailable_reference_bytes(pc):
    pc.image.unrestored_in = lambda va, size: [va + 2]
    result = server.run_verify(dict(pc.task, flags="/O2 /GL"), SOURCE)
    assert not result["ok"] and "cannot be checked" in result["compiler_error"] and not pc.calls


def test_import_rechecks_new_matches_and_revisions_without_trusting_bundle_results(pc):
    key = server.task_key(pc.task)
    entry = {"code": SOURCE, "verified": True, "reloc_unverified": 0, "verified_by": "Contributor"}
    bundle = {"format": server.SUBMISSION_FORMAT, "entries": {key: entry}}
    status = server.import_submission(bundle, "Maintainer")
    assert status["added"] == 0 and "unchecked" in status["failed"][0]["reason"]
    assert pc.task["status"] == "UNCLAIMED" and not server.REGISTRY["entries"]
    pc.builds[G7] = compiled("_DAT_00402000")
    assert server.import_submission(bundle, "Maintainer")["added"] == 1
    stored = server.REGISTRY["entries"][key]
    stored["note"] = "1 external relocation(s) unchecked"  # a historical match
    before = stored.copy()
    revised = "// verify: python portal/verify.py foo --match sub_00401000\n" + SOURCE
    bundle.update(entries={}, revisions={key: {"code": revised, "revised_by": "Another"}})
    pc.builds.clear()
    status = server.import_submission(bundle, "Maintainer")
    assert status["revised"] == 0 and status["failed"][0]["kind"] == "revision"
    assert "unchecked" in status["failed"][0]["reason"] and stored == before
    pc.builds[G6] = compiled("_DAT_00402000")
    assert server.import_submission(bundle, "Maintainer")["revised"] == 1
    assert stored["verified_by"] == "Contributor" and stored["code"] == revised
    assert stored["flags"] == G6 and stored["match"] == "sub_00401000" and not stored["note"]


def test_pc_lookalikes_without_relocations_still_compile_and_compare(pc, monkeypatch):
    src = dict(pc.task, id="pc_00401100", fva_int=0x401100, status="VERIFIED")
    monkeypatch.setattr(server, "PORT_STATUS", {})
    monkeypatch.setattr(server, "lookalike_targets", lambda *args: [pc.task])
    monkeypatch.setattr(server, "relocs_for", lambda t: [])
    monkeypatch.setattr(server.LA, "port_code", lambda *args: SOURCE)
    status = server.port_lookalikes(src, SOURCE, "Alice", "tool")
    assert pc.calls and not status["matched"] and not server.REGISTRY["entries"]
