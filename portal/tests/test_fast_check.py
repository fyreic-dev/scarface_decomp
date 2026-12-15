"""Faster checks (December 2026): many variants through one cl.exe start (msvc_verify.compile_many,
agent.check_many, permute.py's Scorer), a private TMP for cl.exe under wibo, and the function list read for
one address only (registry_outputs.known_one). Each must give exactly what the one-at-a-time check gives."""
import json
import re
import sys

import pytest

from conftest import ROOT, PORTAL, needs_compiler, needs_pc

import msvc_verify as MV
import registry_outputs as RO

sys.path.insert(0, str(PORTAL))
import agent as A  # noqa: E402

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"


# ------------------------------------------------------------------ the function list, one address at a time

def test_known_one_reads_the_same_line_as_the_whole_list(tmp_path):
    name = RO.BIN_INFO["pc"][0]
    lines = ["// " + RO.FULL_LISTING, "",
             "// [TODO] 0x00401000 sub_00401000 (16 B)",
             "// [VERIFIED] Car::Honk (0x00401010, 32 B)",
             "int x; // mentions 0x00401020 but is not a listing line",
             "// [TODO] 0x00401020 sub_00401020 (8 B)\x0c// [VERIFIED] Car::Stop (0x00401030, 4 B)",
             "// [TODO] 0x00401000 sub_00401000_again (17 B)",          # the later line wins, as in the dict
             "// [todo] 0x00401040 lower case is no listing line (2 B)",
             "// [VERIFIED] A::f(int (0x00401050, 1 B)) (0x00401060, 6 B)"]
    (tmp_path / name).write_text("\r\n".join(lines) + "\n", encoding="utf-8")
    full = RO.known_from_files(tmp_path)["pc"]
    for va in (0x401000, 0x401010, 0x401020, 0x401030, 0x401040, 0x401050, 0x401060, 0x401070):
        assert RO.known_one(tmp_path, "pc", va) == full.get(va), hex(va)
    assert RO.known_one(tmp_path, "pc", 0x401000)["symbol"] == "sub_00401000_again"
    assert RO.known_one(tmp_path / "none", "pc", 0x401000) is None


def test_known_one_agrees_with_the_repository_lists():
    recon = ROOT / "reconstructed_src"
    full = RO.known_from_files(recon)
    if not full.get("pc"):
        pytest.skip("no address-order list in this checkout")
    vas = sorted(full["pc"])
    for va in vas[:: max(1, len(vas) // 60)] + [0x00400000, 0x7FFFFFF0]:
        assert RO.known_one(recon, "pc", va) == full["pc"].get(va), hex(va)


def test_find_reads_the_list_once_per_address(monkeypatch, tmp_path):
    monkeypatch.setattr(A, "QUEUE", tmp_path / "none.json")
    calls = []
    real = RO.known_one
    monkeypatch.setattr(RO, "known_one", lambda *a: calls.append(a) or real(*a))
    A._MEMO.clear()
    full = RO.known_from_files(ROOT / "reconstructed_src").get("pc") or {}
    if not full:
        pytest.skip("no address-order list in this checkout")
    va = sorted(full)[10]
    assert A.find("pc", va)["size"] == full[va]["size"] == A.find("pc", va)["size"]
    assert len(calls) == 1


def test_batch_indexes_only_the_requested_build_and_refreshes_on_edit(monkeypatch, tmp_path):
    monkeypatch.setattr(A, "QUEUE", tmp_path / "none.json")
    monkeypatch.setattr(A, "ROOT", tmp_path)
    monkeypatch.setattr(A, "_MEMO", {})
    recon = tmp_path / "reconstructed_src"
    recon.mkdir()
    listing = recon / RO.BIN_INFO["pc"][0]
    listing.write_text("// " + RO.FULL_LISTING + "\n" +
                       "".join(f"// [TODO] 0x{va:08X} sub_{va:08X} (16 B)\n" for va in range(16, 64, 16)))
    calls = []
    real = RO.known_from_files

    def index(path, *, only):
        calls.append(only)
        return real(path, only=only)

    monkeypatch.setattr(RO, "known_from_files", index)
    for va in (16, 32, 48, 16, 32, 64):
        assert A._known_function("pc", va) == RO.known_one(recon, "pc", va)
    assert calls == ["pc"]
    listing.write_text(listing.read_text() + "// [VERIFIED] Example::Run (0x00000020, 24 B)\n")
    assert A.find("pc", 32)["symbol"] == "Example::Run"
    assert A.find("pc", 16)["size"] == 16
    assert calls == ["pc", "pc"]


@pytest.mark.parametrize("exact,winner", [(False, "second"), (True, "last")])
def test_packet_checks_readings_together_and_preserves_ranking(tmp_path, monkeypatch, exact, winner):
    import disasm_synth as DS
    readings = ["bad", "second", "tie", "last"]
    monkeypatch.setattr(DS, "synthesize_all", lambda *a, **kw: readings)
    monkeypatch.setattr(MV, "find_msvc71_bin", lambda: tmp_path)
    original = tmp_path / "demo.reading.cpp"
    original.write_text("keep me")

    def check(items, jobs):
        assert [text for _, text in items] == [f"// bin: pc\n// va: 0x00401000\n\n{s}\n" for s in readings]
        return [(ok, {"ok": n >= 0, "matched_bytes": n}, {}, "")
                for ok, n in [(False, -1), (False, 8), (False, 8), (exact, 8)]]

    monkeypatch.setattr(A, "check_many", check)
    assert A.best_starter(tmp_path / "demo.cpp", "pc", 0x401000, "demo", "", b"", [], []) == winner
    assert original.read_text() == "keep me"


# ------------------------------------------------------------------ cl.exe: TMP, and many files in one start

def test_packet_still_writes_a_draft_if_the_compiler_cannot_start(tmp_path, monkeypatch, capsys):
    import disasm_synth as DS
    monkeypatch.setattr(DS, "synthesize_all", lambda *a, **kw: ["first", "second"])
    monkeypatch.setattr(MV, "find_msvc71_bin", lambda: tmp_path)

    def unavailable(*args, **kwargs):
        raise OSError("cannot start cl.exe")

    monkeypatch.setattr(A, "check_many", unavailable)
    assert A.best_starter(tmp_path / "demo.cpp", "pc", 0x401000, "demo", "", b"", [], []) == "first"
    assert "cannot start cl.exe" in capsys.readouterr().err


def test_cl_gets_a_temp_folder_of_its_own_under_wibo(monkeypatch, tmp_path):
    from types import SimpleNamespace
    monkeypatch.setattr(MV, "os", SimpleNamespace(name="posix"))  # wibo is a Linux runner
    monkeypatch.setattr(MV, "_wibo", lambda: "/x/wibo")
    env = MV._private_temp({"TMP": "/tmp", "PATH": "p"}, tmp_path)
    assert env["TMP"] == env["TEMP"] == str(tmp_path / "cltmp") and (tmp_path / "cltmp").is_dir()
    assert env["PATH"] == "p"
    monkeypatch.setattr(MV, "_wibo", lambda: None)            # Wine keeps its own TEMP
    assert MV._private_temp({"TMP": "/tmp"}, tmp_path) == {"TMP": "/tmp"}


SOURCES = [
    "int f(int a) { return a * 3 + 1; }",
    "struct S { int a, b; int Sum() const; }; int S::Sum() const { return a + b; }",
    "int g(int a) { return a +; }",                                          # does not compile
    "namespace { int k; int h(int x) { return x + k; } } int u(int a) { return h(a) * 2; }",
    "const char* where() { return __FILE__; }",                              # spells its own file name
    'int v(int a) { __asm { mov eax, a } }',                                 # refused by the policy
    "#include <math.h>\nfloat w(float a) { return sqrtf(a) + floorf(a); }",
    "int f(int a) { return a * 3 + 1; }",                                    # the same text again
]


def _code(cr):
    """What the check reads from an object: every function's name, bytes and relocations."""
    if not cr.ok:
        return (False, cr.error, cr.policy_violation)
    obj = MV.CoffObject(cr.obj)
    return (True, [(re.sub(r"\?A0x[0-9a-f]{8}", "?A0x", f.name), f.code,
                    [(o, re.sub(r"\?A0x[0-9a-f]{8}", "?A0x", obj.symbols[s].name), t) for o, s, t in f.relocs])
                   for f in obj.functions()])


@needs_compiler
@pytest.mark.parametrize("jobs", [1, 2])
def test_compile_many_gives_what_compile_cpp_gives(jobs):
    one = [_code(MV.compile_cpp(s, G7)) for s in SOURCES]
    many = [_code(r) for r in MV.compile_many(SOURCES, G7, jobs=jobs)]
    assert many == one
    assert [x[0] for x in one] == [True, True, False, True, True, False, True, True]


@needs_compiler
def test_compile_many_does_a_source_with_its_own_file_name_alone(monkeypatch):
    alone = []
    real = MV.compile_cpp
    monkeypatch.setattr(MV, "compile_cpp", lambda code, *a, **k: alone.append(code) or real(code, *a, **k))
    MV.compile_many(SOURCES[:2] + [SOURCES[4]], G7)
    assert alone == [SOURCES[4]]                       # the other two went through one cl.exe start


# ------------------------------------------------------------------ agent.check_many against agent.check

def _registry_files(tmp_path, n):
    entries = json.loads((ROOT / "reports" / "verified_registry.json").read_text(encoding="utf-8"))["entries"]
    keys = sorted(k for k, e in entries.items() if e.get("bin") == "pc" and int(e["va"], 16) < 0x650000
                  and int(e["size"]) <= 120)[:: 97][:n]
    files = []
    for k in keys:
        e = entries[k]
        va = int(e["va"], 16)
        head = f"// bin: pc\n// va: 0x{va:08X}\n"
        if not re.search(r"^//\s*verify:", e["code"], re.M):
            head += (f"// verify: python portal/verify.py x.cpp --va 0x{va:08X} --bin pc"
                     + (f" --match '{e['match']}'" if e.get("match") else "") + f' --flags "{e["flags"]}"\n')
        f = tmp_path / f"pc_{va:08X}.cpp"
        f.write_text(head + e["code"], encoding="utf-8")
        files.append(f)
    return files


@pytest.fixture
def both_pc_files(monkeypatch):
    """The protection-removed copy beside the official file, when this computer has it: the matched functions
    in encrypted parts then match, and the MATCH path is checked too. Without it both sides read the official
    file alone and still have to agree."""
    import pc_reference
    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY", raising=False)
    return pc_reference.copy_path(ROOT / "binaries" / "Scarface.exe") is not None


def _same(res):
    ok, r = res[0], res[1]
    return re.sub(r"\?A0x[0-9a-f]{8}", "?A0x", json.dumps([ok, r], sort_keys=True))


@needs_compiler
@needs_pc
def test_check_many_gives_the_verdicts_check_gives(tmp_path, both_pc_files):
    files = _registry_files(tmp_path, 8)
    broken = tmp_path / "broken.cpp"
    broken.write_text(files[0].read_text(encoding="utf-8") + "\nint oops( {\n", encoding="utf-8")
    nearly = tmp_path / "nearly.cpp"                  # the same function, one byte off: G6 then G7 is tried
    text = re.sub(r"^//\s*verify:.*\n", "", files[1].read_text(encoding="utf-8"), flags=re.M)
    nearly.write_text(text + "\nint unused_extra_function(int a) { return a; }\n", encoding="utf-8")
    items = files + [broken, nearly]
    one = [_same(A.check(f)) for f in items]
    many = [_same(r) for r in A.check_many(items, jobs=2)]
    assert many == one
    if both_pc_files:
        assert sum(json.loads(x)[0] for x in one) >= len(files) - 1      # matched functions still match


@needs_compiler
@needs_pc
def test_check_many_reports_a_file_check_would_stop_on(tmp_path):
    bad = tmp_path / "bad.cpp"
    bad.write_text("int x;", encoding="utf-8")
    good = _registry_files(tmp_path, 1)[0]
    (ok1, r1, _t, _x), (ok2, r2, _t2, _x2) = A.check_many([bad, good])
    assert not ok1 and "// bin:" in r1["error"]
    assert _same((ok2, r2)) == _same(A.check(good))


@needs_compiler
@needs_pc
def test_check_many_command_prints_each_file(tmp_path, capsys, both_pc_files):
    files = _registry_files(tmp_path, 2)
    code = A.main(["check-many"] + [str(f) for f in files])
    out = capsys.readouterr().out
    assert all(f"== {f}" in out for f in files) and out.count("result   :") == 2
    if both_pc_files:
        assert code == 0 and out.count("MATCH: byte for byte") == 2


# ------------------------------------------------------------------ the permuter's scorer

def test_scorer_compiles_each_text_once(monkeypatch, tmp_path):
    import permute as P
    sent = []

    class FakeAgent:
        @staticmethod
        def check_many(items, match, flags, jobs=1):
            sent.append([t for _n, t in items])
            return [(t.endswith("win"), {"ok": "bad" not in t, "matched_bytes": len(t), "compiled_hex": "C3",
                                         "notes": []}, None, t) for _n, t in items]

    sc = P.Scorer.__new__(P.Scorer)
    sc.agent, sc.path, sc.match, sc.flags, sc.jobs = FakeAgent, tmp_path / "pc_00401000.cpp", "", "", 2
    sc.target, sc.n, sc.ties, sc.seen = b"\xC3", 0, {}, {}
    got = sc.score_many(["a", "bb", "a", "bad", "win"])
    assert sent == [["a", "bb", "bad", "win"]]                    # one batch, the repeat left out
    assert [g[0][0] for g in got] == [1, 2, 1, -1, 3] and [g[1] for g in got] == [False, False, False, False, True]
    sc.score_many(["bb", "ccc"])
    assert sent[-1] == ["ccc"] and sc.n == 5
