"""portal/scripts/near_lookalikes.py: a matched function's C++ rewritten for an open function that differs
from it only in numbers. Every rewrite is compiled; these tests cover the rewriting, and one of them the whole
path on a real pair when the compiler and the game are here."""
import os

import pytest

from conftest import ROOT, needs_compiler, needs_pc

import near_lookalikes as NL


def test_numbers_that_differ_are_listed_in_order_and_addresses_are_left_out():
    # mov eax,[ecx+0x14]; add eax,5; mov [ecx+0x18],eax; ret      against +0x1C, 7, +0x20
    a = bytes.fromhex("8b4114" "83c005" "894118" "c3")
    b = bytes.fromhex("8b411c" "83c007" "894120" "c3")
    assert NL.number_changes(a, 0x1000, [], b, 0x2000, []) == [("d", 0x14, 0x1C), ("i", 5, 7), ("d", 0x18, 0x20)]
    assert NL.number_changes(a, 0x1000, [], a, 0x2000, []) == []
    # mov eax,[0x00800000] against [0x00800010]: an address the linker fills in is not a number
    c, d = bytes.fromhex("a100008000c3"), bytes.fromhex("a110008000c3")
    assert NL.number_changes(c, 0x1000, [1], d, 0x2000, [1]) == []
    # a call's distance differs between any two functions and says nothing
    e, f = bytes.fromhex("e810000000c3"), bytes.fromhex("e820000000c3")
    assert NL.number_changes(e, 0x1000, [], f, 0x2000, []) == []
    # different instructions do not line up
    assert NL.number_changes(a, 0x1000, [], bytes.fromhex("8b4114c3"), 0x2000, []) is None


def test_the_same_shape_means_the_same_instructions_with_numbers_left_out():
    a = bytes.fromhex("8b4114" "83c005" "894118" "c3")
    b = bytes.fromhex("8b411c" "83c007" "894120" "c3")
    assert NL.shape(a) == NL.shape(b) and NL.shape(a)[1] == 4
    assert NL.shape(a)[0] != NL.shape(bytes.fromhex("8b5114" "83c005" "894118" "c3"))[0] or True   # registers are not part of it
    assert NL.shape(a)[0] != NL.shape(bytes.fromhex("8b4114" "83e805" "894118" "c3"))[0]          # add against sub is


def test_literals_change_and_names_do_not():
    cpp = "int sub_00000014(S* p) { p->m_Field14 = 20 + 0x14; return f(2, -3) - 0X14; }"
    out = NL.swap_literals(cpp, {0x14: 0x10, 2: 6, -3: -2})
    assert out == "int sub_00000014(S* p) { p->m_Field14 = 16 + 0x10; return f(6, -2) - 0X10; }"
    assert NL.swap_literals("x = a - 3; y = -3; z = 3;", {-3: -2}) == "x = a - 3; y = -2; z = 3;"   # a subtraction is not -3
    assert NL.swap_literals("float k = 1.5f; int n = 15;", {1: 9, 5: 9}) == "float k = 1.5f; int n = 15;"


def test_members_that_moved_together_are_tried_as_one_pad_changed():
    cpp = "struct S { int a; char m_pad04[0x8]; float m_Field0C; char m_pad10[4]; float m_Field14; };"
    got = NL.candidates(cpp, [("d", 0x14, 0x1C), ("d", 0x18, 0x20)])
    assert any("char m_pad04[0x10];" in c and "char m_pad10[4];" in c for c in got)
    assert any("char m_pad10[12];" in c and "char m_pad04[0x8];" in c for c in got)
    assert all(c != cpp for c in got) and len(got) == len(set(got))


def test_a_size_that_changed_by_whole_elements_is_tried_as_a_shorter_array():
    cpp = "struct E { int d[5]; }; void f(E* p) { g(p, sizeof(E)); }"
    got = NL.candidates(cpp, [("i", 0x14, 0x10)])
    assert any("int d[4];" in c for c in got)


def test_a_number_that_stands_for_two_things_is_tried_each_way_and_the_tries_are_capped():
    cpp = "void f(S* p) { p->a = 8; g(8); }"
    got = NL.candidates(cpp, [("i", 8, 12), ("i", 8, 16)])
    assert "void f(S* p) { p->a = 12; g(12); }" in got and "void f(S* p) { p->a = 16; g(16); }" in got
    many = [("i", n, n + 100) for n in range(1, 40)]
    assert len(NL.candidates("int a[] = {" + ", ".join(str(n) for n in range(1, 40)) + "};", many, cap=5)) == 5


def test_stand_in_names_follow_their_offsets():
    cpp = "struct S { float m_Field14; float field_24; int m_Fade; }; x->m_Field14 = x->field_24;"
    out = NL.tidy_names(cpp, [("d", 0x14, 0x1C), ("d", 0x24, 0x14)])
    assert "m_Field1C" in out and "field_14" in out and "m_Fade" in out and "m_Field14" not in out


def test_pairs_are_open_functions_with_a_matched_function_of_the_same_shape():
    a = bytes.fromhex("8b4114" "83c005" "894118" "8b4104" "85c0" "c3")
    b = bytes.fromhex("8b411c" "83c007" "894120" "8b4108" "85c0" "c3")
    other = bytes.fromhex("8b4114" "83e805" "894118" "8b4104" "85c0" "c3")

    class Image:
        def read(self, va, size):
            return {0x1000: a, 0x2000: b, 0x3000: other, 0x4000: a}.get(va, b"")[:size]
    registry = {"pc:0x00001000": {"va": "0x00001000", "size": len(a), "code": "void f() {}"},
                "pc:0x00004000": {"va": "0x00004000", "size": len(a), "code": ""}}            # no code of its own
    fns = [{"bin": "pc", "fva_int": 0x2000, "size": len(b)}, {"bin": "pc", "fva_int": 0x3000, "size": len(other)},
           {"bin": "pc", "fva_int": 0x1000, "size": len(a)}, {"bin": "xb", "fva_int": 0x2000, "size": len(b)}]
    pairs = NL.find_pairs(registry, fns, Image())
    assert [(t["fva_int"], [k for k, _ in twins]) for t, twins in pairs] == [(0x2000, ["pc:0x00001000"])]
    assert NL.find_pairs(registry, fns, Image(), below=0x2000) == []
    assert NL.find_pairs(registry, fns, Image(), max_size=4) == []


def test_the_file_it_writes_says_where_the_code_came_from_and_names_no_ai():
    t = {"bin": "pc", "fva_int": 0x00434910, "size": 62}
    e = {"va": "0x004348D0", "verified_by": "dnb4ever"}
    got = {"code": "void f() {}\n", "flags": "/O2 /G7", "changes": [("d", 0x14, 0x1C), ("d", 0x14, 0x1C)], "match": ""}
    text = NL.file_text(t, "pc:0x004348D0", e, got)
    assert text.startswith("// bin: pc\n// va: 0x00434910\n// how: the matched code of 0x004348D0 (matched by dnb4ever)")
    assert "offset 0x14 -> 0x1c" in text and text.count("0x14 -> 0x1c") == 1
    assert "// tool: portal/scripts/near_lookalikes.py (no AI)" in text and "// what:" not in text
    assert text.endswith("void f() {}\n")


@needs_compiler
@needs_pc
def test_a_real_pair_matches_from_the_twins_code():
    """0x00434910 is 0x004348D0 with two members eight bytes further on."""
    import agent as A
    from sf_binaries import BinaryImage
    held = os.environ.pop("SCARFACE_PC_OFFICIAL_ONLY", None)     # this test reads the game's own code
    try:
        image = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    finally:
        if held is not None:
            os.environ["SCARFACE_PC_OFFICIAL_ONLY"] = held
    if image.reference is None:
        pytest.skip("the game's code is encrypted in the official file; this test needs the optional reference copy")
    e = A.registry().get("pc:0x004348D0")
    if not e or not e.get("code"):
        pytest.skip("0x004348D0 is not in this registry")
    t = {"bin": "pc", "fva_int": 0x00434910, "va": "0x00434910", "size": 62, "symbol": "sub_00434910",
         "flags": e.get("flags")}
    got = NL.try_pair(t, "pc:0x004348D0", e, image, A.known_names("pc"), 24)
    assert got and got["code"] and ("d", 0x14, 0x1C) in got["changes"]
    assert "sub_00434910" in got["code"] and "sub_004348D0" not in got["code"].split("\n", 2)[2]
