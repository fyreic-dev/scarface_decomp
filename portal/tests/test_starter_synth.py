"""
The starter C++ the portal writes for each function (portal/tools/starter_synth.py).

A starter has to compile, name every call and global for its address (sub_XXXXXXXX / DAT_XXXXXXXX, never
a number), and for simple functions it should already compile to the original bytes.
"""
import re
import struct

import pytest

from conftest import FLAGS, ROOT, make_xbe, needs_compiler, needs_pc

import decompme as D
import disasm_synth as DS
import msvc_verify as MV
from sf_binaries import BinaryImage

FN = 0x11000           # function under test
OTHER = 0x11100        # another function in .text
DATA = 0x30000         # a global in .data


def call(at: int, target: int) -> bytes:
    return b"\xE8" + struct.pack("<i", target - (FN + at + 5))


def image_with(tmp_path, code: bytes) -> BinaryImage:
    text = bytearray(b"\xCC" * 0x200)
    text[:len(code)] = code
    text[0x100] = 0xC3
    return BinaryImage(make_xbe(tmp_path / "t.xbe", [(".text", FN, bytes(text), 0x6), (".data", DATA, b"\0" * 16, 0x7)]))


def starter(img: BinaryImage, code: bytes, symbol: str) -> str:
    return DS.synthesize_cpp(symbol, f"0x{FN:08X}", code, DS.disassemble(code), relocs=D.find_relocations(code, FN, img))


CASES = {
    # symbol: machine code. Each starter must compile back to exactly these bytes.
    "Foo::vfunc_01": bytes.fromhex("8B 41 10 C3"),                                   # return m_Field10;
    "Foo::vfunc_02": bytes.fromhex("8B 44 24 04 89 41 08 C2 04 00"),                 # m_Field08 = a1;
    "sub_00011000": b"\xA1" + struct.pack("<I", DATA) + b"\xC3",                     # return DAT_00030000;
    "Bar::vfunc_00": bytes.fromhex("56 8B F1") + call(3, OTHER) + bytes.fromhex("8B C6 5E C3"),
    "Baz::vfunc_04": bytes.fromhex("8B 41 08 85 C0 74 03 B0 01 C3 32 C0 C3"),         # return m_Field08 != 0;
    # push ebp; mov ebp, esp ... pop ebp: built with frame pointers kept.
    "Frame::vfunc_03": bytes.fromhex("55 8B EC 8B 45 08 89 41 08 5D C2 04 00"),      # m_Field08 = a1;
    "Fwd::vfunc_01": bytes.fromhex("55 8B EC 5D") + b"\xE9" + struct.pack("<i", OTHER - (FN + 9)),   # hands a1 on
    # movss: built with /arch:SSE.
    "Sse::vfunc_02": bytes.fromhex("F3 0F 10 44 24 04 F3 0F 11 41 08 C2 04 00"),     # m_Field08 = a1; (floats)
    "Bits::vfunc_01": bytes.fromhex("8A 41 1C D0 E8 24 01 C3"),                      # return (one bit of +0x1C);
    "Flag::vfunc_01": bytes.fromhex("8B 51 08 33 C0 85 D2 0F 95 C0 C3"),             # int: return m_Field08 != 0;
    "Short::vfunc_01": bytes.fromhex("66 8B 41 08 C3"),                              # return m_Field08; (a short)
    "No::vfunc_02": bytes.fromhex("32 C0 C2 08 00"),                                 # return false;
    # A COM call: `this` pushed as the first argument, __stdcall (Direct3D's interfaces).
    "Com::vfunc_01": bytes.fromhex("8B 41 0C 8B 08 50 FF 51 08 C3"),                 # m_Field0C->Release();
}


@pytest.mark.parametrize("symbol", sorted(CASES))
def test_starter_names_things_by_address_and_never_by_number(tmp_path, symbol):
    code = CASES[symbol]
    cpp = starter(image_with(tmp_path, code), code, symbol)
    assert "Callee" not in cpp and "TODO" not in cpp
    assert not re.search(r"\b(eax|ecx|edx|esi|edi|ebx)\b(?!_)", cpp.split("\n", 3)[-1]), cpp
    assert "196608" not in cpp and "0x30000" not in cpp.upper().replace("DAT_00030000", "")
    if code[:1] == b"\xA1":
        assert 'extern "C" int DAT_00030000;' in cpp and "return DAT_00030000;" in cpp
    if symbol.startswith("Bar"):
        assert "sub_00011100" in cpp and "return this;" in cpp


# Code MSVC itself writes for these, so the starter can reproduce it byte for byte (the Baz example is
# hand-made: MSVC would use setne there, so it only checks the shape of the C++).
EXACT = sorted(k for k in CASES if not k.startswith("Baz"))



@needs_compiler
@pytest.mark.parametrize("symbol", EXACT)
def test_starter_compiles_to_the_original_bytes(tmp_path, symbol):
    code = CASES[symbol]
    img = image_with(tmp_path, code)
    cpp = starter(img, code, symbol)
    res = {}
    for flags in MV.flag_options("xb", FLAGS, code):
        res = MV.verify_submission(cpp, code, flags, "", fn_va=FN, image=img)
        assert res.get("ok"), res.get("compiler_error")
        if res["is_exact"]:
            break
    assert res["is_exact"] and not res.get("hardcoded_addresses"), cpp


def test_a_frame_pointer_turns_frame_pointers_on(tmp_path):
    code = CASES["Frame::vfunc_03"]
    cpp = starter(image_with(tmp_path, code), code, "Frame::vfunc_03")
    assert '#pragma optimize("y", off)' in cpp and "m_Field08 = a1;" in cpp
    plain = CASES["Foo::vfunc_02"]
    assert "#pragma" not in starter(image_with(tmp_path, plain), plain, "Foo::vfunc_02")


def test_a_frame_pointer_and_a_jump_means_the_arguments_are_handed_on(tmp_path):
    code = CASES["Fwd::vfunc_01"]
    cpp = starter(image_with(tmp_path, code), code, "Fwd::vfunc_01")
    assert "vfunc_01(int a1)" in cpp and "sub_00011100(a1);" in cpp


@needs_compiler
def test_an_indexed_stack_access_is_an_element_of_the_local(tmp_path):
    """sub esp,0xC; mov ecx, a1; mov eax, 1; mov [esp+ecx*4], eax; mov eax, [esp+ecx*4]: the indexed
    accesses are elements of the 12-byte local at the frame base (issue #435 3.2), declared whole
    instead of dropped as TODOs."""
    code = bytes.fromhex("83 EC 0C 8B 4C 24 10 B8 01 00 00 00 89 04 8C 8B 04 8C 83 C4 0C C3")
    img = image_with(tmp_path, code)
    cpp = starter(img, code, "sub_00011000")
    assert "char local_C[12];" in cpp and "TODO" not in cpp, cpp
    res = {}
    for flags in MV.flag_options("xb", FLAGS, code):
        res = MV.verify_submission(cpp, code, flags, "", fn_va=FN, image=img)
        assert res.get("ok"), res.get("compiler_error")
        if res["is_exact"]:
            break
    assert res.get("ok"), res.get("compiler_error") or res.get("error")


def test_an_indexed_stack_access_records_its_slot():
    import starter_synth as S

    lf = S.Lifter("sub_00011000", FN, b"", [])
    lf.depth = 12
    lf.stack_ok = True
    assert lf.stack_slot(S.Mem("esp", "eax", 4, 0, 4, None)) is None
    assert lf.indexed_slots == {-12}


def test_a_com_call_is_a_stdcall_virtual_without_this_as_an_argument(tmp_path):
    code = CASES["Com::vfunc_01"]
    cpp = starter(image_with(tmp_path, code), code, "Com::vfunc_01")
    assert "virtual void __stdcall vfunc_02();" in cpp and "->vfunc_02();" in cpp


def test_sse_code_reads_as_float_code(tmp_path):
    code = CASES["Sse::vfunc_02"]
    cpp = starter(image_with(tmp_path, code), code, "Sse::vfunc_02")
    assert "float m_Field08;" in cpp and "vfunc_02(float a1)" in cpp and "m_Field08 = a1;" in cpp and "TODO" not in cpp
    assert MV.uses_sse(code) and not MV.uses_sse(CASES["Foo::vfunc_02"])
    no_eh = FLAGS.replace(" /EHsc", "")               # no exception frame: also tried without /EHsc, last
    assert MV.flag_options("xb", FLAGS, code) == [FLAGS, FLAGS + " /arch:SSE", no_eh, no_eh + " /arch:SSE"]
    assert MV.flag_options("proto", FLAGS, code)[-1].endswith("/arch:SSE")
    assert MV.flag_options("xb", FLAGS, CASES["Foo::vfunc_02"]) == [FLAGS, no_eh]
    assert MV.flag_options("xb", no_eh, CASES["Foo::vfunc_02"]) == [no_eh]
    assert MV.flag_options("pc", FLAGS, code) == [FLAGS, FLAGS.replace("/G6", "/G7")]


def test_one_bit_of_a_byte_is_a_bitfield_member(tmp_path):
    code = CASES["Bits::vfunc_01"]
    cpp = starter(image_with(tmp_path, code), code, "Bits::vfunc_01")
    assert "unsigned char : 1;" in cpp and "unsigned char m_Field1C_bit1 : 1;" in cpp
    assert "bool vfunc_01()" in cpp and "return m_Field1C_bit1;" in cpp and ">>" not in cpp


def test_the_return_type_follows_how_much_of_eax_is_filled(tmp_path):
    def of(symbol):
        return starter(image_with(tmp_path, CASES[symbol]), CASES[symbol], symbol)
    assert "int vfunc_01()" in of("Flag::vfunc_01") and "return m_Field08 != 0;" in of("Flag::vfunc_01")
    assert "unsigned short vfunc_01()" in of("Short::vfunc_01")
    assert "bool vfunc_02(int a1, int a2)" in of("No::vfunc_02") and "return false;" in of("No::vfunc_02")


def test_neg_sbb_is_read_as_a_comparison(tmp_path):
    # mov eax, [ecx+8]; neg eax; sbb eax, eax; neg eax; ret  and the same ending in inc eax
    for tail, want in (("F7 D8", "return m_Field08 != 0;"), ("40", "return !m_Field08;")):
        code = bytes.fromhex("8B 41 08 F7 D8 1B C0 " + tail + " C3")
        cpp = starter(image_with(tmp_path, code), code, "Neg::vfunc_01")
        assert want in cpp and "TODO" not in cpp, cpp


def test_the_other_reading_differs_in_whether_a_value_is_returned(tmp_path):
    # mov eax, [ecx+8]; push eax; call OTHER; add esp, 4; ret: it may or may not pass the result on.
    code = bytes.fromhex("8B 41 08 50") + call(4, OTHER) + bytes.fromhex("83 C4 04 C3")
    img = image_with(tmp_path, code)
    all_ = DS.synthesize_all("Pass::vfunc_01", f"0x{FN:08X}", code, DS.disassemble(code), relocs=D.find_relocations(code, FN, img))
    assert len(all_) == 4 and all_[0] == starter(img, code, "Pass::vfunc_01")
    assert "void vfunc_01()" in all_[0] and "int vfunc_01()" in all_[1] and "return sub_00011100(m_Field08);" in all_[1]
    # then each of the two with the member read through an inline getter of the class
    assert "sub_00011100(Get08());" in all_[2] and "return sub_00011100(Get08());" in all_[3]
    assert "int Get08() { return m_Field08; }" in all_[2]


def test_a_signed_test_makes_the_member_signed(tmp_path):
    # cmp word ptr [ecx+8], 0; jle +3; mov al, 1; ret; xor al, al; ret
    code = bytes.fromhex("66 83 79 08 00 7E 03 B0 01 C3 32 C0 C3")
    cpp = starter(image_with(tmp_path, code), code, "Signed::vfunc_01")
    assert "    short m_Field08;" in cpp and "unsigned short" not in cpp


def test_a_byte_compare_reads_one_byte(tmp_path):
    # mov eax, [ecx+8]; cmp byte ptr [eax], 0; je +3; mov al, 1; ret; xor al, al; ret
    code = bytes.fromhex("8B 41 08 80 38 00 74 03 B0 01 C3 32 C0 C3")
    cpp = starter(image_with(tmp_path, code), code, "Byte::vfunc_01")
    assert "*(unsigned char*)" in cpp and "*(int*)" not in cpp


def test_a_built_in_template_argument_is_not_declared(tmp_path):
    code = CASES["Foo::vfunc_01"]
    cpp = starter(image_with(tmp_path, code), code, "om::Command0<void>::vfunc_01")
    assert "class void" not in cpp and "Command0<void>::vfunc_01" in cpp


def test_a_bool_call_result_can_be_passed_on(tmp_path):
    # mov al, [ecx+8]; test al, al; jne +3; xor al, al; ret; call OTHER; ret
    code = bytes.fromhex("8A 41 08 84 C0 75 03 32 C0 C3") + call(10, OTHER) + b"\xC3"
    cpp = starter(image_with(tmp_path, code), code, "Pass::vfunc_02")
    assert "bool vfunc_02()" in cpp and "bool __cdecl sub_00011100" in cpp, cpp


def test_branches_become_if_blocks(tmp_path):
    code = CASES["Baz::vfunc_04"]
    cpp = starter(image_with(tmp_path, code), code, "Baz::vfunc_04")
    assert "bool vfunc_04()" in cpp and "goto" not in cpp and "return true;" in cpp and "return false;" in cpp


def test_garbage_never_breaks_the_starter():
    code = bytes.fromhex("FF FF 0F 0B C7 C7 9A 12 34")
    cpp = DS.synthesize_cpp("sub_00401000", "0x00401000", code, DS.disassemble(code))
    assert "sub_00401000" in cpp


def test_disassembly_keeps_one_format():
    lines = DS.disassemble(bytes.fromhex("8B 44 24 08 0F B6 41 04 C6 41 05 01 C3"))
    assert "mov eax, [esp+0x8]" in lines[0]                 # small displacements are hex too
    assert "movzx eax, byte ptr [ecx+0x4]" in lines[1]      # the size is kept where it is the only clue
    assert "mov byte ptr [ecx+0x5], 1" in lines[2]


REAL = [
    # (game file, id, symbol, address, size, match). Their starters match the game exactly.
    ("Scarface.exe", "pc_006F7EC0", "audio::SeqEventNestTrack::vfunc_01", 0x006F7EC0, 52,
     "vfunc_01@SeqEventNestTrack@audio@@|vfunc_01@SeqEventNestTrack@audio@"),
    ("default.xbe", "xb_0020E7E0", "sub_0020E7E0", 0x0020E7E0, 48, "sub_0020E7E0"),
]


def _real(file: str):
    return pytest.mark.skipif(not (ROOT / "binaries" / file).exists(), reason=f"binaries/{file} missing")


@needs_compiler
@pytest.mark.parametrize("file,tid,symbol,va,size,match", [pytest.param(*r, marks=_real(r[0])) for r in REAL])
def test_real_functions_match_from_the_starter_alone(file, tid, symbol, va, size, match):
    img = BinaryImage(ROOT / "binaries" / file)
    code = img.read(va, size)
    cpp = DS.synthesize_cpp(symbol, f"0x{va:08X}", code, DS.disassemble(code), relocs=D.find_relocations(code, va, img))
    res = MV.verify_submission(cpp, code, FLAGS, match, fn_va=va, image=img)
    assert res.get("ok"), res.get("compiler_error")
    assert res["is_exact"] and not res.get("hardcoded_addresses"), cpp


@needs_compiler
@needs_pc
def test_the_scratch_target_uses_the_names_the_starter_compiles_to():
    """decomp.me compares symbol names, so the target object must name each call the way MSVC will
    name it from the scratch's own C++ (here a __stdcall function and plain ones)."""
    img = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    va, size, symbol = 0x006F7EC0, 52, "audio::SeqEventNestTrack::vfunc_01"
    code = img.read(va, size)
    cpp = DS.synthesize_cpp(symbol, f"0x{va:08X}", code, DS.disassemble(code), relocs=D.find_relocations(code, va, img))
    obj, fields = D.prepare(img, va, size, symbol, FLAGS, cpp, [], build="pc")
    cr = MV.compile_cpp(fields["source_code"], FLAGS)
    assert cr.ok, cr.error
    mine = MV.CoffObject(cr.obj)
    fn, _ = MV.select_function(mine.functions(), "vfunc_01@SeqEventNestTrack@audio@@")
    target = MV.CoffObject(obj).functions()[0]
    tobj = MV.CoffObject(obj)
    got = {o: mine.symbols[si].name for o, si, _t in fn.relocs}
    want = {o: tobj.symbols[si].name for o, si, _t in target.relocs}
    assert got == want and fn.code == target.code


def test_adjustor_thunk_starter_declares_the_class_instead_of_a_body():
    import starter_synth as SS
    target = bytes.fromhex("83E904E908000000")                        # sub ecx, 4; jmp +8
    assert SS.adjustor_thunk(target, 0x248810) == (4, 0x248820)
    assert SS.adjustor_thunk(bytes.fromhex("81E900010000E900000000"), 0x1000) == (0x100, 0x100B)
    assert SS.adjustor_thunk(bytes.fromhex("83E904C390909090"), 0x1000) is None      # not a jump
    assert SS.adjustor_thunk(bytes.fromhex("83E903E908000000"), 0x1000) is None      # not a whole number of words
    assert SS.adjustor_thunk(target, None) is None
    code = DS.synthesize_cpp("core::ControllerSystemXBox::vfunc_00", "0x00248810", target, [])
    assert "An adjustor thunk" in code and "namespace core {" in code and "__asm" not in code
    assert "class ControllerSystemXBox : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1" in code
    assert code.count("virtual void sub_00248820();") == 3 and "ControllerSystemXBox::ControllerSystemXBox() {}" in code
    wide = DS.synthesize_cpp("sub_00001000", "0x00001000", bytes.fromhex("83E90CE900000000"), [])
    assert "class Class_00001000_Base0 { public: virtual void sub_00001008(); char m_pad04[0x8]; };" in wide and "namespace" not in wide
    tmpl = DS.synthesize_cpp("core::Rep<a::B>::vfunc_01", "0x00001000", target, [])
    assert "class Class_00001000 :" in tmpl and "namespace" not in tmpl


@needs_compiler
def test_adjustor_thunk_starter_compiles_to_the_thunk():
    target = bytes.fromhex("83E904E908000000")
    code = DS.synthesize_cpp("core::ControllerSystemXBox::vfunc_00", "0x00248810", target, [])
    cr = MV.compile_cpp(code, FLAGS)
    assert cr.ok, cr.error
    fn, why = MV.select_function(MV.CoffObject(cr.obj).functions(), "vfunc_00@ControllerSystemXBox@core@@")
    assert fn is not None and fn.code[:4] == target[:4] and len(fn.code) == 8 and len(fn.relocs) == 1, why



@needs_compiler
def test_a_label_before_the_end_still_compiles(tmp_path):
    """A jump to the function's last instructions, when the starter can't read them (they become // TODO
    comments) and the function returns nothing: the label must still be followed by a statement, or MSVC
    stops with "missing ';' before '}'" (seen on an 11 KB PC function)."""
    import types
    import starter_synth as SS
    lf = types.SimpleNamespace(locals={}, vars=[])
    for tail in ([SS.SComment("TODO: mov dword ptr fs:[0x0], ecx")],
                 [SS.SComment("TODO: mov esp, ebp"), SS.SRet(None, None)], []):
        stmts = [SS.SGoto("L_10"), SS.SLabel("L_10")] + tail
        try:
            body = SS.render_body(lf, stmts, "void")
        except AttributeError:
            pytest.skip("render_body needs more of the lifter than this test gives it")
        cpp = "void f()\n{\n" + "\n".join(body) + "\n}\n"
        assert re.search(r"L_10:\n(\s*//[^\n]*\n)*\s*;", cpp) or re.search(r"L_10:\n\s*;", cpp), cpp
        code = b"\xC3"
        img = image_with(tmp_path, code)
        res = MV.verify_submission(cpp.replace("void f()", "void sub_00011000()"), code, FLAGS, "", fn_va=FN, image=img)
        assert res.get("ok"), (res.get("compiler_error"), cpp)


@needs_compiler
def test_a_member_that_hands_its_own_this_on_is_one_of_the_readings(tmp_path):
    """`void C::f(int a1, int a2) { if (a2 == 1) g(a1); else h(a1); }` with g and h members: ecx is never touched,
    so the instructions look like a plain function's, but the compiler keeps ecx for `this` and picks other
    registers. synthesize_variants offers that reading too."""
    other2 = OTHER + 0x10
    code = (bytes.fromhex("83 7C 24 08 01 75 0D 8B 44 24 04 50") + call(12, OTHER) + bytes.fromhex("C2 08 00")
            + bytes.fromhex("8B 54 24 04 52") + call(25, other2) + bytes.fromhex("C2 08 00"))
    img = image_with(tmp_path, code)
    import starter_synth as SS
    variants = SS.synthesize_variants("sub_00011000", f"0x{FN:08X}", code, DS.disassemble(code),
                                      relocs=D.find_relocations(code, FN, img))
    exact = []
    for cpp in variants:
        res = MV.verify_submission(cpp, code, FLAGS, "", fn_va=FN, image=img)
        exact.append(bool(res.get("is_exact")))
    assert any(exact) and not exact[0], variants


@needs_compiler
def test_a_member_that_hands_this_on_may_use_ecx_after_the_call(tmp_path):
    """`bool C::f(int a1, int a2) { return g(&a2, 1, a1, a2) > 0; }` with g a member: the arguments go through
    eax and edx because ecx holds `this`, and ecx is only written below the call (the `xor ecx, ecx` of the
    `setg`). That write used to rule the reading out (PC 0x0055BDB0, 0x004950C0, 0x005185C0)."""
    code = (bytes.fromhex("8B 44 24 08 8B 54 24 04 50 52 6A 01 8D 44 24 14 50") + call(17, OTHER)
            + bytes.fromhex("33 C9 85 C0 0F 9F C1 8A C1 C2 08 00"))
    img = image_with(tmp_path, code)
    import starter_synth as SS
    variants = SS.synthesize_variants("sub_00011000", f"0x{FN:08X}", code, DS.disassemble(code),
                                      relocs=D.find_relocations(code, FN, img))
    exact = [bool(MV.verify_submission(cpp, code, FLAGS, "", fn_va=FN, image=img).get("is_exact")) for cpp in variants]
    assert any(exact) and not exact[0], variants


def _with_registry(monkeypatch, entries):
    import starter_synth as SS
    monkeypatch.setitem(SS._REPORTS, "verified_registry.json", {"entries": entries})
    monkeypatch.setattr(SS, "_SHAPES", {})
    return SS


def test_callee_shape_reads_a_matched_function_s_own_definition(monkeypatch):
    """How a matched function is called is in its verified C++: member or not, how many arguments, void or not.
    Anything that cannot be told for sure (helpers beside it, a double, an object by value) gives None."""
    SS = _with_registry(monkeypatch, {
        "pc:0x00011100": {"symbol": "sub_00011100", "code": "// note\nvoid __cdecl sub_00011100(void)\n{\n}\n"},
        "pc:0x00011200": {"symbol": "Foo::vfunc_03", "code": "class Foo { public: int vfunc_03(int a, char* b, bool c); };\n"
                                                             "int Foo::vfunc_03(int a, char* b, bool c)\n{\n    return a;\n}\n"},
        "pc:0x00011300": {"symbol": "sub_00011300", "code": "float __cdecl sub_00011300(double x)\n{\n    return 0;\n}\n"},
        "pc:0x00011400": {"symbol": "Named", "code": "int a(int x) {\n return x; }\nint b(int x) {\n return x; }\n"},
        "pc:0x00011500": {"symbol": "sub_00011500", "code": "struct V { int a, b; };\nint __stdcall sub_00011500(V v)\n{\n    return v.a;\n}\n"},
    })
    assert SS.callee_shape("pc", "sub_00011100") == {"member": False, "conv": "cdecl", "nargs": 0, "void": True}
    assert SS.callee_shape("pc", "sub_00011200") == {"member": True, "conv": "thiscall", "nargs": 3, "void": False}
    assert SS.callee_shape("pc", "sub_00011300") is None        # a double takes two stack slots
    assert SS.callee_shape("pc", "sub_00011400") is None        # two functions, neither named for it
    assert SS.callee_shape("pc", "sub_00011500") is None        # an object by value
    assert SS.callee_shape("pc", "sub_00011600") is None        # not matched
    assert SS.callee_shape("", "sub_00011100") is None


@needs_compiler
def test_a_jump_to_a_matched_function_hands_on_only_what_it_takes(tmp_path, monkeypatch):
    """`void f(int a1) { g = a1; h(a1); k(); }` ends in `jmp k`. The instructions do not say whether k takes
    f's argument; k's verified C++ does (PC 0x004EF680: no arguments). The reading that looks it up matches."""
    other2 = OTHER + 0x10
    SS = _with_registry(monkeypatch, {f"pc:0x{other2:08X}": {
        "symbol": f"sub_{other2:08X}", "code": f"void __cdecl sub_{other2:08X}(void)\n{{\n}}\n"}})
    code = (bytes.fromhex("8B 44 24 04 50 A3") + struct.pack("<I", DATA) + call(10, OTHER)
            + bytes.fromhex("83 C4 04") + b"\xE9" + struct.pack("<i", other2 - (FN + 18 + 5)))
    img = image_with(tmp_path, code)
    variants = SS.synthesize_variants("sub_00011000", f"PC 0x{FN:08X}", code, DS.disassemble(code),
                                      relocs=D.find_relocations(code, FN, img))
    exact = [bool(MV.verify_submission(cpp, code, FLAGS, "", fn_va=FN, image=img).get("is_exact")) for cpp in variants]
    assert any(exact) and not exact[0], variants
    assert f"sub_{other2:08X}();" in variants[exact.index(True)]


def test_two_returns_that_store_the_same_global_are_one_store(tmp_path):
    """A Create() that keeps what it made in a global: `if (p) { t = p->Init(); } else { t = 0; } g = t; return t;`.
    Written as two stores, the 0 goes in as a constant (mov [g], 0) instead of through eax."""
    g = DATA
    code = (bytes.fromhex("6A 02 6A 04") + call(4, OTHER) + bytes.fromhex("83 C4 08 85 C0 74 0D 8B C8")
            + call(0x12, OTHER + 0x40) + b"\xA3" + g.to_bytes(4, "little") + b"\xC3"
            + b"\x33\xC0\xA3" + g.to_bytes(4, "little") + b"\xC3")
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "} else {" in cpp and cpp.count(" = t2;") == 1 and cpp.count("return") == 1, cpp


def test_an_unsigned_count_above_zero_stays_a_compare(tmp_path):
    """test eax, eax; jbe: the source had `n > 0` with n unsigned (`!= 0` compiles to je/jne)."""
    code = bytes.fromhex("8B 44 24 04 85 C0 76 03 33 C0 C3 B8 01 00 00 00 C3")
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "> (unsigned int)0" in cpp or "<= (unsigned int)0" in cpp, cpp


def test_a_bool_result_in_al_is_returned_directly(tmp_path):
    """eax walks a list and al is the result (`mov al, 1; ret`): with the result kept in the int r_eax it
    came out as `mov eax, 1`. Returned directly, it is a bool again."""
    code = bytes.fromhex("8B 44 24 04 85 C0 74 09 8B 00 85 C0 75 FA B0 01 C3 32 C0 C3")
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "bool __cdecl sub_00011000" in cpp or "bool sub_00011000" in cpp, cpp


def test_a_local_only_used_by_address_with_room_above_it_is_a_buffer(tmp_path):
    """`char buf[32]; Fill(buf);`: declared as an int, the frame comes out 28 bytes smaller."""
    code = bytes.fromhex("83 EC 20 8D 04 24 50") + call(7, OTHER) + bytes.fromhex("83 C4 04 83 C4 20 C3")
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "char local_20[32]" in cpp, cpp


def test_a_local_filled_by_address_and_read_by_parts_is_one_array(tmp_path):
    """`int v[3]; Get(&v); Use(v[0], v[1], v[2]);` keeps the three in memory, as the game does."""
    code = (bytes.fromhex("83 EC 0C 8D 04 24 50") + call(7, OTHER) + bytes.fromhex("83 C4 04")
            + bytes.fromhex("8B 44 24 08 8B 4C 24 04 8B 14 24 50 51 52") + call(0x1A, OTHER + 0x40)
            + bytes.fromhex("83 C4 0C 83 C4 0C C3"))
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "local_C[3]" in cpp and "local_C[1]" in cpp, cpp


def test_a_countdown_register_is_tested_after_the_subtract(tmp_path):
    """`sub ebx, 1; jne` loops while the new value isn't 0 (three times from 3), not while it isn't 1."""
    code = (bytes.fromhex("53 BB 03 00 00 00") + call(6, OTHER) + bytes.fromhex("83 EB 01 75 F6 5B C3"))
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "!= 1" not in cpp, cpp


def test_an_argument_only_tested_as_a_byte_is_a_bool(tmp_path):
    code = bytes.fromhex("80 7C 24 04 00 74 05") + call(7, OTHER) + bytes.fromhex("C3")
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "bool a1" in cpp, cpp


def test_an_x87_compare_taken_on_parity_keeps_its_own_operator(tmp_path):
    """jp/jnp after `test ah, 41h` is how MSVC writes `a <= b`; its opposite is `!(a <= b)`, not `a > b`
    (which is je/jne)."""
    code = (b"\xD9\x05" + struct.pack("<I", DATA) + b"\xD8\x1D" + struct.pack("<I", DATA + 4)
            + bytes.fromhex("DF E0 F6 C4 41 7B 05") + call(0x13, OTHER) + bytes.fromhex("C3"))
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "!(" in cpp and "<=" in cpp, cpp


def test_an_inlined_vector_erase_walks_two_pointers():
    """`sub edx, edi` then `mov [edx+eax], ebx` in the loop is `*d++ = *s++` in the source."""
    import starter_synth as SS
    cpp = ("    r_eax = r_edi;\n    r_edx = r_esi;\n    r_edx -= r_edi;\n    do {\n        r_ebx = *(int*)r_eax;\n"
           "        *(int*)(r_edx + r_eax) = r_ebx;\n        r_eax += 4;\n    } while (r_eax != r_ecx);\n"
           "    r_edx = 0;\n")
    out = SS.erase_loops(cpp)
    assert "*(int*)r_edx = r_ebx;" in out and "r_edx -= r_edi" not in out, out
    # the offset is read after the loop: left alone
    kept = cpp.replace("    r_edx = 0;\n", "    m = r_edx;\n")
    assert SS.erase_loops(kept) == kept


def test_a_run_of_member_stores_gets_a_reading_in_member_order():
    import starter_synth as SS
    cpp = "    m_Field18 = a4;\n    m_Field08 = 0;\n    m_Field0C = (int)a3;\n    m_Field04 = f(1);\n"
    assert SS.member_order(cpp) == "    m_Field08 = 0;\n    m_Field0C = (int)a3;\n    m_Field18 = a4;\n    m_Field04 = f(1);\n"


def test_this_in_ecx_and_a_pushed_argument_carry_over_a_jump(tmp_path):
    """`mov ecx, esi; push edi; je L` sets up both sides: the call at L is a member call with that argument."""
    code = (bytes.fromhex("56 57 8B F1 8B 7C 24 0C 8B 46 08 85 C0 8B CE 57 74 07") + call(0x12, OTHER)
            + bytes.fromhex("EB 05") + call(0x19, OTHER + 0x40) + bytes.fromhex("5F 5E C2 04 00"))
    cpp = starter(image_with(tmp_path, code), code, "Foo::vfunc_05")
    assert "sub_00011140(a1)" in cpp and 'extern "C" void __cdecl sub_00011140' not in cpp, cpp


def test_new_with_a_constructor_is_one_conditional_expression():
    import starter_synth as SS
    cpp = ("    r_eax = DAT_007D43EC;\n    r_eax = sub_0043CE20(72, r_eax);\n    if (r_eax) {\n"
           "        r_eax = ((Object*)r_eax)->sub_005AE110(1, 2);\n        r_esi = r_eax;\n    } else {\n"
           "        r_esi = 0;\n    }\n")
    out = SS.new_expressions(cpp)
    assert "int mem1 = sub_0043CE20(72, DAT_007D43EC);" in out, out
    assert "r_esi = mem1 ? (((Object*)mem1)->sub_005AE110(1, 2)) : 0;" in out, out


def test_a_member_call_on_an_address_inside_an_object_casts_the_whole_address(tmp_path):
    """lea ecx, [eax+0A8h]; call: `((Object*)(r + 168))->f()`, never `((Object*)r + 168)` (pointer arithmetic)."""
    code = (bytes.fromhex("8B 44 24 04 8D 88 A8 00 00 00") + call(10, OTHER) + bytes.fromhex("C3"))
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "*)a1 + " not in cpp and "+ 168" not in cpp.replace("(a1 + 168)", ""), cpp


def test_a_member_returning_this_after_a_call_gets_a_stand_in_reading():
    import starter_synth as SS
    cpp = ('extern "C" void __cdecl sub_004C5110(void);\n\nclass Class_004C5B50\n{\npublic:\n'
           '    int sub_004C5B50();\n    int m_Field00; // +0x00\n};\n\nint Class_004C5B50::sub_004C5B50()\n{\n'
           '    m_Field00 = 1;\n    sub_004C5110();\n    return 0;\n}\n')
    out = SS.standin_reading(cpp)
    assert "__declspec(noinline) void Class_004C5B50::sub_004C5110()" in out and "return this;" in out, out
    assert "Class_004C5B50* sub_004C5B50();" in out and 'extern "C" void __cdecl sub_004C5110' not in out, out


def test_release_and_clear_gets_a_reading_through_an_inline_template():
    import starter_synth as SS
    cpp = ("class C\n{\n    int m_FieldAC;\n};\n\nvoid C::f()\n{\n    t1 = m_FieldAC;\n    if (m_FieldAC) {\n"
           "        ((Object*)t1)->vfunc_01();\n        m_FieldAC = 0;\n    }\n}\n")
    out = SS.release_reading(cpp)
    assert "Release_01(*(Object**)&(m_FieldAC));" in out and "template <class T> inline void Release_01" in out, out


def test_the_compilers_own_string_loops_are_written_as_the_calls():
    import starter_synth as SS
    cpp = ("    r_eax = a1;\n    r_edx = r_eax + 1;\n    do {\n        t4 = *(bool*)r_eax;\n        r_eax += 1;\n"
           "    } while (t4);\n    r_eax -= r_edx;\n    do {\n        t9 = *(bool*)r_edx;\n"
           "        *(bool*)r_eax = *(bool*)r_edx;\n        r_edx += 1;\n        r_eax += 1;\n    } while (t9);\n")
    out = SS.string_calls(cpp)
    assert "r_eax = strlen((const char*)(a1));" in out and "strcpy((char*)r_eax, (const char*)r_edx);" in out, out
    assert out.startswith("#include <string.h>"), out


def test_a_jump_table_is_a_switch(tmp_path):
    """cmp eax, 3; ja D; jmp [eax*4+table], with the table after the code: a switch, and the table's bytes are
    not read as instructions."""
    table = FN + 0x30
    code = bytearray(bytes.fromhex("8B 44 24 04 83 F8 03 77 1F FF 24 85") + struct.pack("<I", table)
                     + bytes.fromhex("B8 01 00 00 00 C2 04 00 B8 02 00 00 00 C2 04 00 B8 03 00 00 00 C2 04 00"
                                     "B8 04 00 00 00 C2 04 00"))
    code += b"\x90" * (0x30 - len(code))
    for t in (0x28, 0x10, 0x18, 0x20):
        code += struct.pack("<I", FN + t)
    code = bytes(code)
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "switch (a1) {" in cpp and "case 3:" in cpp and "default:" in cpp and "TODO" not in cpp, cpp


def test_two_cdecl_calls_sharing_one_cleanup_each_take_their_own_pushes(tmp_path):
    """push x5; call f; push x5; call f; add esp, 28h: five arguments each, even with an object in ecx."""
    pushes = bytes.fromhex("6A FF 6A 00 6A 00 6A 00 6A 01")
    code = (bytes.fromhex("56 8B F1") + pushes + call(13, OTHER) + pushes + call(28, OTHER)
            + bytes.fromhex("83 C4 28 5E C3"))
    cpp = starter(image_with(tmp_path, code), code, "Foo::vfunc_03")
    assert cpp.count("sub_00011100(1, 0, 0, 0, -1)") == 2, cpp


def test_a_thunk_pops_what_the_function_it_jumps_to_pops():
    """`mov ecx, [ecx+14h]; jmp f` leaves the stack to f; anything that touches the stack is not a thunk."""
    import starter_synth as SS
    va = 0x00430580
    assert SS._thunk_target(bytes.fromhex("8B 49 14 E9 A8 24 00 00"), va) == va + 8 + 0x24A8
    assert SS._thunk_target(bytes.fromhex("56 8B 49 14 E9 A8 24 00 00"), va) is None
    assert SS._thunk_target(bytes.fromhex("8B 44 24 04 C3"), va) is None


def test_two_calls_through_a_register_sharing_one_cleanup_each_take_their_own_push(tmp_path):
    """push 1; call edi; mov esi, eax; push 2; call edi; add esp, 8: cdecl, one argument each (0x00493480)."""
    code = bytes.fromhex("56 57 8B 7C 24 0C 6A 01 FF D7 8B F0 6A 02 FF D7 83 C4 08 03 C6 5F 5E C3")
    cpp = starter(image_with(tmp_path, code), code, "sub_00011000")
    assert "(1)" in cpp and "(2)" in cpp and "(1, " not in cpp, cpp


def test_the_frame_going_away_is_not_a_shared_cleanup(tmp_path):
    """sub esp, 10h; ...; push x3; call [eax+0Ch]; push y; call f; add esp, 10h; ret: the add takes off the frame,
    so the virtual call keeps its three arguments (0x00671ED0)."""
    code = (bytes.fromhex("8B 01 83 EC 10 8D 14 24 52 8B 54 24 1C 52 8B 54 24 1C 52 FF 50 0C 8B 44 24 1C 50 8D 4C 24 04")
            + call(0x1F, OTHER) + bytes.fromhex("83 C4 10 C2 0C 00"))
    cpp = starter(image_with(tmp_path, code), code, "Foo::vfunc_02")
    assert "TODO" not in cpp and "vfunc_03(a1, a2" in cpp, cpp


# ---------------------------------------------------------------- C++ exception frames (the PC build)

EH_HEAD = bytes.fromhex("6A FF 68") + struct.pack("<I", OTHER + 0x80) + bytes.fromhex("64 A1 00 00 00 00 50 64 89 25 00 00 00 00")
EH_TAIL = bytes.fromhex("64 89 0D 00 00 00 00 83 C4 10 C3")


def eh_starter(tmp_path, monkeypatch, code: bytes, objects: list, symbol: str = "sub_00011000", **reading) -> str:
    """The starter of a function of the PC game whose exception frame holds these objects."""
    import starter_synth as SS
    monkeypatch.setitem(SS._REPORTS, "eh_frames_pc.json", {"functions": {f"0x{FN:08X}": {"states": len(objects), "objects": objects}}})
    monkeypatch.setitem(SS._REPORTS, "names.json", {"names": {}})
    monkeypatch.setitem(SS._IMAGES, "pc", None)
    img = image_with(tmp_path, code)
    return SS.synthesize(symbol, f"PC 0x{FN:08X}", code, DS.disassemble(code), D.find_relocations(code, FN, img), **reading)


def test_a_local_with_a_destructor_is_declared_where_its_constructor_runs(tmp_path, monkeypatch):
    """lea ecx, [local]; push 6; call Ctor ... lea ecx, [local]; call Dtor: `Class_<dtor> local_10(6);`, the
    frame's pushes and state stores are no statements, and what it calls is not extern "C" (0x004ABBD0)."""
    code = (EH_HEAD + bytes.fromhex("51 6A 06 8D 4C 24 04") + call(0x1C, OTHER + 0x20)
            + bytes.fromhex("C7 44 24 0C 00 00 00 00") + call(0x29, OTHER)
            + bytes.fromhex("8D 0C 24 C7 44 24 0C FF FF FF FF") + call(0x39, OTHER + 0x40) + bytes.fromhex("8B 4C 24 04") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "local", "at": "-0x10", "state": 0, "back_to": -1,
                                                    "calls": f"0x{OTHER + 0x40:08X}"}])
    assert "TODO" not in cpp and "fs:" not in cpp, cpp
    assert "Class_00011140 local_10(6);" in cpp and "Class_00011140(int a1) { sub_00011120(a1); }" in cpp, cpp
    assert "~Class_00011140();" in cpp and "void __cdecl sub_00011100(void);" in cpp and 'extern "C" void' not in cpp, cpp


def test_a_local_whose_address_rides_a_register_variable_is_still_declared(tmp_path, monkeypatch):
    """A method (ecx is the tracked `this` variable on entry); lea ecx, [local]; push 6; call Ctor ...
    lea ecx, [local]; call Dtor: the calls' object is Var(r_ecx), not AddrOf, but the assignment
    `r_ecx = (int)&local_10` immediately before each call folds the same way (0x0049AA10)."""
    code = (EH_HEAD + bytes.fromhex("51 6A 06 8D 4C 24 04") + call(0x1C, OTHER + 0x20)
            + bytes.fromhex("C7 44 24 0C 00 00 00 00") + call(0x29, OTHER)
            + bytes.fromhex("8D 0C 24 C7 44 24 0C FF FF FF FF") + call(0x39, OTHER + 0x40)
            + bytes.fromhex("8B 4C 24 04") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "local", "at": "-0x10", "state": 0, "back_to": -1,
                                                    "calls": f"0x{OTHER + 0x40:08X}"}], symbol="Foo::vfunc_00")
    assert "TODO" not in cpp and "fs:" not in cpp, cpp
    assert "Class_00011140 local_10(6);" in cpp and "~Class_00011140();" in cpp, cpp
    assert "r_ecx = (int)&local_10" not in cpp, cpp


def test_a_local_whose_register_is_reassigned_before_the_call_is_not_folded(tmp_path, monkeypatch):
    """lea ecx, [local]; xor ecx, ecx; call Ctor: the address no longer reaches the call, so the
    local keeps its explicit constructor call and no declaration is invented."""
    code = (EH_HEAD + bytes.fromhex("51 6A 06 8D 4C 24 04 33 C9") + call(0x1E, OTHER + 0x20)
            + bytes.fromhex("C7 44 24 0C 00 00 00 00") + call(0x2B, OTHER)
            + bytes.fromhex("8D 0C 24 C7 44 24 0C FF FF FF FF") + call(0x3B, OTHER + 0x40)
            + bytes.fromhex("8B 4C 24 04") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "local", "at": "-0x10", "state": 0, "back_to": -1,
                                                    "calls": f"0x{OTHER + 0x40:08X}"}], symbol="Foo::vfunc_00")
    assert "Class_00011140 local_10(6);" not in cpp and "sub_00011120" in cpp, cpp


@needs_pc
@needs_compiler
def test_a_scope_guard_with_a_zero_register_between_call_and_state_store():
    """Push(9); xor ebp,ebp; cmp guard; mov [state], ebp: the state value is the register variable
    r_ebp (known 0), and its assignment sits between the Push call and the store. The guard still
    folds to a declared local (0x00422320: 5/202 bytes before, 121/202 after)."""
    import sys
    from pathlib import Path

    sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
    import agent

    img = agent.image("pc")
    if img.reference is None:
        pytest.skip("needs the optional PC reference copy")
    va = 0x00422320
    task = agent.find("pc", va)
    code = img.read(va, int(task["size"]))
    cpp = DS.synthesize_cpp(task.get("symbol") or f"sub_{va:08X}", f"PC 0x{va:08X}",
                            code, DS.disassemble(code), relocs=D.find_relocations(code, va, img))
    assert "local_14(9)" in cpp, cpp
    res = {}
    for flags in MV.flag_options("pc", FLAGS, code):
        res = MV.verify_submission(cpp, code, flags, "", fn_va=va, image=img)
        assert res.get("ok"), res.get("compiler_error")
        if res["is_exact"]:
            break
    assert res.get("ok"), res.get("compiler_error") or res.get("error")


def test_the_other_reading_calls_the_constructor_as_the_real_function(tmp_path, monkeypatch):
    """The same local, read with its constructor as a real function of the class: the class is named for
    both addresses (constructor first) and nothing forwards. A member built this way has its arguments
    pushed before `lea ecx, [esi+n]`, which the forwarding inline constructor does not give (0x0052CA60)."""
    code = (EH_HEAD + bytes.fromhex("51 6A 06 8D 4C 24 04") + call(0x1C, OTHER + 0x20)
            + bytes.fromhex("C7 44 24 0C 00 00 00 00") + call(0x29, OTHER)
            + bytes.fromhex("8D 0C 24 C7 44 24 0C FF FF FF FF") + call(0x39, OTHER + 0x40) + bytes.fromhex("8B 4C 24 04") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "local", "at": "-0x10", "state": 0, "back_to": -1,
                                                    "calls": f"0x{OTHER + 0x40:08X}"}], real_ctors=True)
    assert "Class_00011120_and_00011140 local_10(6);" in cpp and "    Class_00011120_and_00011140(int);" in cpp, cpp
    assert "~Class_00011120_and_00011140();" in cpp and "sub_00011120" not in cpp, cpp


def test_a_call_to_operator_delete_is_also_read_as_a_delete_expression(monkeypatch):
    """`sub_<operator delete>(p);` has a second reading, `delete (char*)(p);`: the same call, but the compiler
    takes the pointer through eax (0x0043D730). The deleting destructor's own `(int)this` stays a call."""
    import starter_synth as SS
    monkeypatch.setitem(SS._REPORTS, "names.json", {"names": {"pc:0x0043CE70": {"name": "OperatorDelete"},
                                                              "xb:0x00027600": {"name": "OperatorDelete"}}})
    cpp = "void f()\n{\n    sub_00462340((int)(&m_Field7C));\n    sub_0043CE70(m_Field6C);\n    sub_0043CE70((int)this);\n}\n"
    out = SS.delete_reading(cpp, "pc")
    assert "    delete (char*)(m_Field6C);\n" in out and "    sub_0043CE70((int)this);\n" in out and "sub_00462340(" in out
    assert SS.delete_reading(cpp, "xb") is None and SS.delete_reading("void f()\n{\n}\n", "pc") is None


def test_a_float_global_holding_a_common_literal_is_written_as_the_literal(monkeypatch):
    """`x + DAT_00746000` where the game's .rdata holds 0.3f there: written `x + 0.3f`, the decl
    left in place (issue #435 3.7). A value outside the common set is left alone."""
    import starter_synth as SS

    from types import SimpleNamespace
    section = SimpleNamespace(name=".rdata", chars=0x40000040)
    monkeypatch.setitem(SS._IMAGES, "pc", SimpleNamespace(section_of=lambda va: section))
    cpp = 'extern "C" float DAT_00746000;\nfloat f(float x) { return x + DAT_00746000; }\n'
    monkeypatch.setattr(SS, "game_bytes", lambda game, va, n: struct.pack("<f", 0.3))
    out = SS.float_literals(cpp, "pc")
    assert out is not None and "+ 0.3f;" in out and 'extern "C" float DAT_00746000;' in out, out
    for use in ("DAT_00746000 = 3.0f", "++DAT_00746000", "take(&DAT_00746000)", "DAT_00746000 *= 2"):
        assert SS.float_literals(cpp.replace("return x + DAT_00746000", use), "pc") is None
    section.chars |= 0x80000000
    assert SS.float_literals(cpp, "pc") is None
    section.chars = 0x40000040
    section.name = ".data"
    assert SS.float_literals(cpp, "pc") is None
    section.name = ".rdata"
    monkeypatch.setattr(SS, "game_bytes", lambda game, va, n: struct.pack("<f", 2.5))
    assert SS.float_literals(cpp, "pc") is None


@needs_pc
@needs_compiler
def test_the_float_literal_reading_matches_0x0062FFD0(monkeypatch):
    from starter_checks import check_pc_variants
    results, variants = check_pc_variants(0x0062FFD0, monkeypatch)
    assert any("0.3f" in v for v in variants)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


def test_a_member_passed_on_is_also_read_through_an_inline_getter():
    """`f(m_Field00, a1)` has a second reading, `f(Get00(), a1)` with the getter written in the class: the
    same value, another order of registers (0x00529E40). A member the class does not declare is left."""
    import starter_synth as SS
    cpp = ("class C\n{\npublic:\n    void* f(int a1);\n    int m_Field00; // +0x00\n};\n\n"
           "void* C::f(int a1)\n{\n    m_Field00 = 1;\n    return new K(m_Field00, a1, m_Field08);\n}\n")
    out = SS.getter_reading(cpp)
    assert "    int m_Field00; // +0x00\n    int Get00() { return m_Field00; }\n" in out, out
    assert "    m_Field00 = 1;\n    return new K(Get00(), a1, m_Field08);\n" in out, out
    assert SS.getter_reading("void f(int a1)\n{\n    g(a1);\n}\n") is None


def test_a_constructor_with_a_frame_has_a_base_class(tmp_path, monkeypatch):
    """call Base (ecx still this); state 0; vtable store; ...; mov eax, esi: a constructor whose base class has
    the destructor the frame names; the vtable store and `return this` are the compiler's (0x0041EE80)."""
    code = (EH_HEAD + bytes.fromhex("51 56 8B F1 89 74 24 04") + call(0x1D, OTHER + 0x20)
            + bytes.fromhex("33 C0 8D 4E 20 89 44 24 10 C7 06") + struct.pack("<I", DATA) + bytes.fromhex("89 46 1C")
            + call(0x34, OTHER) + bytes.fromhex("8B 4C 24 08 8B C6 5E") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "pointer", "at": "-0x10", "state": 0, "back_to": -1,
                                                    "calls": f"0x{OTHER + 0x60:08X}"}])
    assert "class __declspec(novtable) Class_00011160" in cpp and "Class_00011160() { sub_00011120(); }" in cpp, cpp
    assert "class Class_00011000 : public Class_00011160" in cpp and "Class_00011000::Class_00011000()" in cpp, cpp
    assert "return" not in cpp.split("Class_00011000::Class_00011000()")[1] and "DAT_00030000" not in cpp, cpp
    assert "m_Field1C = 0;" in cpp and "m_Field20.sub_00011100();" in cpp, cpp


def test_memory_kept_for_the_frame_is_a_new_expression(tmp_path, monkeypatch):
    """p = Alloc(12); [slot] = p; if (p) return p->Ctor(); return 0; with the frame freeing the slot: `new`."""
    code = (EH_HEAD + bytes.fromhex("51 6A 0C") + call(0x18, OTHER) + bytes.fromhex("83 C4 04 89 04 24 85 C0 C7 44 24 0C 00 00 00 00 74 16 8B C8")
            + call(0x31, OTHER + 0x20) + bytes.fromhex("8B 4C 24 04") + EH_TAIL + bytes.fromhex("8B 4C 24 04 33 C0") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "delete", "at": "-0x10", "then": "call", "state": 0,
                                                    "back_to": -1, "calls": "0x0043CE70"}])
    assert "return new Class_00011120();" in cpp and "char m_pad00[0xC];" in cpp, cpp
    assert "static void* operator new(unsigned int n) { return (void*)sub_00011100(n); }" in cpp, cpp
    assert "local_10" not in cpp and "if (" not in cpp, cpp


def test_new_with_a_class_s_own_operators(tmp_path, monkeypatch):
    """The frame frees the memory through a function of its own: the class's operator delete, declared in a
    base class named for that function's address; its operator new is inline and calls the allocator."""
    code = (EH_HEAD + bytes.fromhex("51 6A 0C") + call(0x18, OTHER) + bytes.fromhex("83 C4 04 89 04 24 85 C0 C7 44 24 0C 00 00 00 00 74 16 8B C8")
            + call(0x31, OTHER + 0x20) + bytes.fromhex("8B 4C 24 04") + EH_TAIL + bytes.fromhex("8B 4C 24 04 33 C0") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "pointer", "at": "-0x10", "then": "call", "state": 0,
                                                    "back_to": -1, "calls": f"0x{OTHER + 0x40:08X}"}])
    assert "class Class_00011140" in cpp and "static void operator delete(void* p);" in cpp, cpp
    assert "static void* operator new(unsigned int n) { return (void*)sub_00011100(n); }" in cpp, cpp
    assert "class Class_00011120 : public Class_00011140" in cpp and "return new Class_00011120();" in cpp, cpp


def test_a_destructor_hands_nothing_back(tmp_path, monkeypatch):
    """The same frame as a constructor's, but nothing in eax at the end and its vtable first: a destructor."""
    code = (EH_HEAD + bytes.fromhex("51 56 8B F1 89 74 24 04 C7 06") + struct.pack("<I", DATA)
            + bytes.fromhex("C7 44 24 10 00 00 00 00") + call(0x2B, OTHER) + bytes.fromhex("8B CE C7 44 24 10 FF FF FF FF")
            + call(0x3A, OTHER + 0x60) + bytes.fromhex("8B 4C 24 08 5E") + EH_TAIL)
    cpp = eh_starter(tmp_path, monkeypatch, code, [{"kind": "pointer", "at": "-0x10", "state": 0, "back_to": -1,
                                                    "calls": f"0x{OTHER + 0x60:08X}"}])
    assert "Class_00011000::~Class_00011000()" in cpp and "class Class_00011000 : public Class_00011160" in cpp, cpp
    assert "~Class_00011160();" in cpp and "sub_00011160" not in cpp and "DAT_00030000" not in cpp, cpp


def test_a_guarded_block_with_a_frame_is_a_static_local():
    """if (!(guard & 1)) { guard |= 1; x = f(); }: `static int x = f();`; the guard is the compiler's."""
    import starter_synth as SS
    cpp = ('extern "C" int DAT_0081C6E4;\nextern "C" int DAT_0081C6E8;\nint __cdecl sub_006DC230(int);\n\n'
           "int __cdecl sub_00011000(void)\n{\n    if (!(DAT_0081C6E8 & 1)) {\n        *(int*)&DAT_0081C6E8 |= 1;\n"
           "        DAT_0081C6E4 = sub_006DC230(0);\n    }\n    return DAT_0081C6E4;\n}\n")
    out = SS.static_locals(cpp)
    assert "    static int s_0081C6E4 = sub_006DC230(0);\n    return s_0081C6E4;\n" in out, out
    assert "DAT_0081C6E8" not in out and "DAT_0081C6E4" not in out, out
    obj = ('struct Object\n{\n    void sub_004A2B80();\n};\n\nextern "C" Object DAT_0081CD4C;\nextern "C" int DAT_0081CD5C;\n\n'
           "Object* __cdecl sub_00011000(void)\n{\n    if (!(DAT_0081CD5C & 1)) {\n        *(int*)&DAT_0081CD5C |= 1;\n"
           "        DAT_0081CD4C.sub_004A2B80();\n    }\n    return &DAT_0081CD4C;\n}\n")
    out = SS.static_locals(obj)
    assert "class Class_004A2B80\n{\npublic:\n    Class_004A2B80();" in out, out
    assert "    static Class_004A2B80 s_0081CD4C;\n    return (Object*)&s_0081CD4C;\n" in out and "DAT_0081CD" not in out, out
    assert SS.static_locals(cpp.replace("|= 1", "|= 2")) == cpp.replace("|= 1", "|= 2")     # not the tested bit: left alone


def test_each_reading_is_also_offered_with_its_globals_file_local():
    code = ('extern "C" int DAT_0080099C;\nextern "C" char DAT_0072FC64[];\nextern "C" int DAT_00800000;\n'
            'extern "C" int __cdecl sub_006683B0(int);\n'
            'int* f() { return &DAT_00800000; }\nint g() { return DAT_0080099C + DAT_0072FC64[0]; }\n')
    local = DS.file_local_data(code)
    assert "static int DAT_0080099C;" in local
    assert 'extern "C" char DAT_0072FC64[];' in local            # an array: left alone
    assert 'extern "C" int DAT_00800000;' in local               # its address is taken: left alone
    assert 'extern "C" int __cdecl sub_006683B0(int);' in local  # functions are not data
    assert DS.file_local_data("int f() { return 1; }") == ""     # nothing to change


@needs_compiler
@needs_pc
def test_the_file_local_reading_matches_a_function_the_plain_one_misses():
    """0x004223F0 reads a global right after a call. With the global extern the compiler copies the call's
    result out of eax first; file-local, it reads the global first, as the game does."""
    import os
    held = os.environ.pop("SCARFACE_PC_OFFICIAL_ONLY", None)     # this test reads the game's own code
    try:
        img = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    finally:
        if held is not None:
            os.environ["SCARFACE_PC_OFFICIAL_ONLY"] = held
    if img.reference is None:
        pytest.skip("the game's code is encrypted in the official file; this test needs the optional reference copy")
    va, size = 0x004223F0, 55
    code = img.read(va, size)
    readings = DS.synthesize_all("sub_004223F0", "0x004223F0", code, DS.disassemble(code), relocs=D.find_relocations(code, va, img))
    flags = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
    exact = [bool(MV.verify_submission(c, code, flags, "", fn_va=va, image=img).get("is_exact")) for c in readings]
    assert not exact[0] and any(exact)
    assert "static int DAT_0080099C;" in readings[exact.index(True)]


@needs_pc
@needs_compiler
def test_the_reg_update_reading_matches_0x004D2330(monkeypatch):
    """`add ebp, 52; push ebp` at the tail: written as a use of `r_ebp + 52` (no assignment), the
    compiler emits the add-and-push the game has; as `r_ebp += 52; use(r_ebp)` it emits lea/push
    (issue #435 3.7; 383/386 -> 386/386)."""
    from starter_checks import check_pc_variants
    results, variants = check_pc_variants(0x004D2330, monkeypatch)
    assert any("r_ebp + 52" in v for v in variants)
    assert all(result.get("ok") for _ok, result, _t, _text in results)
    assert any(ok for ok, _result, _t, _text in results)


def test_static_helpers_keep_the_named_virtual_method_selectable():
    from starter_synth import _select_static_method
    cpp = "void ns::Widget::vfunc_02() {}"
    picked = _select_static_method(cpp, "ns::Widget::vfunc_02")
    assert MV.verify_line_options(picked)["match"] == "?vfunc_02@Widget@ns@@"
    assert _select_static_method(picked, "ns::Widget::vfunc_02") == picked
    assert _select_static_method(cpp, "sub_00401230") == cpp
    assert _select_static_method(cpp, "Other::vfunc_02") == cpp
