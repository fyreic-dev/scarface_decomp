"""portal/tools/ltcg_verify.py: the stub object and the map reader (no compiler needed), and whole checks
where the compiler and its linker can run."""
import pytest

import msvc_verify as MV
import ltcg_verify as L


def test_the_stub_object_defines_every_symbol_it_is_given():
    obj = L.stub_object(["?sub_00401000@@YAXXZ", "_sub_00402000"], ["_DAT_00800000", "__fltused"], ["__except_list"])
    coff = MV.CoffObject(obj)
    by_name = {s.name: s for s in coff.symbols.values()}
    assert by_name["?sub_00401000@@YAXXZ"].section == 1 and by_name["_sub_00402000"].value == 16
    assert by_name["_DAT_00800000"].section == 2 and by_name["__fltused"].value == 16
    assert by_name["__except_list"].section == -1
    assert coff.sections[0].data[0] == 0xC3 and coff.sections[0].data[16] == 0xC3


def test_undefined_symbols_sorts_functions_from_data():
    class S:
        def __init__(self, name, section, typ, storage=2, value=0):
            self.name, self.section, self.type, self.storage, self.value = name, section, typ, storage, value
    class C:
        symbols = {0: S("?f@@YAXXZ", 0, 0x20), 1: S("_DAT_00800000", 0, 0), 2: S("__fltused", 0, 0x20),
                   3: S("?g@@YAXXZ", 1, 0x20), 4: S("__except_list", 0, 0)}
    funcs, data, absolute = L.undefined_symbols(C())
    assert funcs == ["?f@@YAXXZ"] and data == ["_DAT_00800000", "__fltused"] and absolute == ["__except_list"]


def test_read_map_reads_publics_and_statics():
    text = """
  Address         Publics by Value              Rva+Base     Lib:Object

 0001:00000000       ?f@@YAXXZ                  10001000 f   cand.obj
 0001:00000010       _sub_00402000              10001010 f   stubs.obj
 0002:00000000       __real@3fc00000            10002000     cand.obj
 0000:00000000       __except_list              00000000     <absolute>
"""
    syms = L.read_map(text)
    assert [(m.name, m.va, m.obj) for m in syms] == [("?f@@YAXXZ", 0x10001000, "cand.obj"),
                                                    ("_sub_00402000", 0x10001010, "stubs.obj"),
                                                    ("__real@3fc00000", 0x10002000, "cand.obj")]


def test_other_functions_are_the_ones_others_may_call():
    class S:
        def __init__(self, name, section, typ, storage=2):
            self.name, self.section, self.type, self.storage, self.value = name, section, typ, storage, 0
    class C:
        symbols = {0: S("?helper@@YAHH@Z", 1, 0x20), 1: S("_caller", 1, 0x20), 2: S("?local@@YAHH@Z", 1, 0x20, 3),
                   3: S("_sub_00402000", 0, 0x20), 4: S("_DAT_00800000", 2, 0)}
    assert L.other_functions(C(), "?helper@@YAHH@Z") == ["_caller"]      # not itself, a static, a call or data


def test_link_keeps_every_root_it_is_given(monkeypatch, tmp_path):
    seen = {}
    monkeypatch.setattr(MV, "_runner", lambda b: ["run", "cl.exe"])
    monkeypatch.setattr(MV, "_env", lambda b, i: {})

    def fake(cmd, cwd, env, timeout):
        seen["cmd"] = cmd
        (cwd / "out.dll").write_bytes(b"MZ")
        (cwd / "out.map").write_text("")
        return 0, b"", b""
    monkeypatch.setattr(MV, "_run_cl", fake)
    assert L.link(b"", b"", "_one", tmp_path, tmp_path)[0] == b"MZ" and "/INCLUDE:_one" in seen["cmd"]
    L.link(b"", b"", ["_a", "_b"], tmp_path, tmp_path)
    assert [c for c in seen["cmd"] if c.startswith("/INCLUDE:")] == ["/INCLUDE:_a", "/INCLUDE:_b"]


CALLEE = """
extern "C" int __cdecl sub_00402000(int, int, int);
__declspec(noinline) int helper(int a, int b, const char* text)
{
    int n = sub_00402000(a, b, (int)text);
    if (n == 0)
        return 0;
    return sub_00402000(n, n, n) + 1;
}
extern "C" const char DAT_00800000[];
extern "C" int __cdecl caller(int a, int b) { return helper(a, b, DAT_00800000); }
"""


def _linker_runs() -> bool:
    b = MV.find_msvc71_bin()
    return bool(b and (b / "link.exe").exists() and MV.runner_name())


@pytest.mark.skipif(not _linker_runs(), reason="needs MSVC 7.1 with its linker")
def test_a_function_only_called_inside_the_program_is_checked_as_one(tmp_path):
    """As a root, helper takes its arguments on the stack. As something only caller calls, the whole-program
    build hands it the constant in a register: the check must find that reading when the first one fails."""
    flags = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 /GL"
    as_root = L.verify_ltcg(CALLEE, b"\x90" * 40, flags, match_substr="helper")
    if not as_root.get("ok") and "lstrcmpiA" in str(as_root.get("compiler_error")):
        pytest.skip("this wibo cannot run the whole-program linker (wibo 1.2.0): Wine or Windows can")
    assert as_root["ok"], as_root
    # the other reading, built by hand: the program's root is the caller
    plain = MV.CoffObject(MV.compile_cpp(CALLEE, flags.replace(" /GL", "")).obj)
    name = next(f.name for f in plain.functions() if "helper" in f.name)
    assert L.other_functions(plain, name) == ["_caller"]
    funcs, data, absolute = L.undefined_symbols(plain)
    dll, map_text, err = L.link(MV.compile_cpp(CALLEE, flags).obj, L.stub_object(funcs, data, absolute), ["_caller"],
                                MV.find_msvc71_bin(), tmp_path)
    assert dll is not None, err
    (_cf, called), _why = L.linked_function(dll, map_text, name, 200)
    stack = L.verify_ltcg(CALLEE, bytes.fromhex(as_root["compiled_hex"].replace(" ", "")), flags, match_substr="helper")
    assert stack["is_exact"] and stack["ltcg_root"] == "itself"
    assert called.code != bytes.fromhex(as_root["compiled_hex"].replace(" ", ""))     # the two readings differ
    reg = L.verify_ltcg(CALLEE, called.code, flags, match_substr="helper")
    assert reg["is_exact"] and reg["ltcg_root"] == "its callers in the file"
    assert any("whole-program" in n for n in reg["notes"])
