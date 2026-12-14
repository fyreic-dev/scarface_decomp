"""portal/scripts/stdlib_sweep.py: the compiler's own sort and heap templates, tried on open functions."""
import os

import pytest

from conftest import ROOT, needs_compiler, needs_pc

import stdlib_sweep as SS


def test_the_source_it_writes_for_each_kind_of_element():
    op = SS.source("op", 16, "float", 4, "Class_00424820", "sort")
    assert "struct Class_00424820\n{\n    int m_Field00;\n    float m_Key;\n    int m_Field08;\n    int m_Field0C;\n};" in op
    assert "inline bool operator<(const Class_00424820& left, const Class_00424820& right)" in op
    assert op.count("template void std::") == 1 and "template void std::sort<Class_00424820*>(Class_00424820*, Class_00424820*);" in op
    pred = SS.source("pred", 20, "int", 0, "R", "sort_heap")
    assert "operator<" not in pred
    assert "template void std::sort_heap<R*, bool (__cdecl*)(const R&, const R&)>(R*, R*, bool (__cdecl*)(const R&, const R&));" in pred
    assert "template void std::sort<unsigned short*>(unsigned short*, unsigned short*);" in SS.source("scalar", 0, "unsigned short", 0)
    ptr = SS.source("ptrpred", 0, "", 0, "R", "sort")
    assert "struct R;" in ptr and "template void std::sort<R**, bool (__cdecl*)(R*, R*)>(R**, R**, bool (__cdecl*)(R*, R*));" in ptr
    assert "nth_element<R*>(R*, R*, R*);" in SS.source("op", 8, "int", 0)


def test_a_helper_is_named_from_its_symbol_and_knows_which_template_brings_it():
    assert SS.helper_name("??$_Sort@PAUR@@H@std@@YAXPAUR@@0H@Z") == "_Sort"
    assert SS.helper_name("??$sort_heap@PAUR@@@std@@YAXPAUR@@0@Z") == "sort_heap"
    assert SS.helper_name("?_Maxlen@?$_Temp_iterator@UR@@@std@@QBEHXZ") == ""
    assert SS.OWNER["_Unguarded_partition"] == "sort" and SS.OWNER["_Adjust_heap"] == "sort_heap"


def test_the_likeliest_element_is_tried_first_and_every_key_offset_follows():
    cands = [{"style": "op", "size": 16, "key": "float", "flags": SS.G6, "symbol": "??$_Sort@X", "bytes": 238},
             {"style": "op", "size": 8, "key": "float", "flags": SS.G7, "symbol": "??$_Sort@X", "bytes": 202},
             {"style": "pred", "size": 20, "key": "int", "flags": SS.G7, "symbol": "??$_Sort@X", "bytes": 320}]
    got = SS.plans(cands, 202)
    assert got[0] == ("op", 8, "float", 0, SS.G7, "_Sort") and got[1] == ("op", 8, "float", 4, SS.G7, "_Sort")
    assert ("pred", 20, "int", 0, SS.G7, "_Sort") in got and ("pred", 20, "int", 4, SS.G7, "_Sort") not in got
    assert [g[3] for g in got if g[1] == 16] == [0, 4, 8, 12] and len(got) == len(set(got))


def test_what_it_says_a_match_does_is_true_by_construction():
    assert SS.describe("op", 16, "float", 0, "_Unguarded_partition") == \
        "The standard library's _Unguarded_partition, a helper of std::sort, for 16-byte records ordered by their leading float."
    assert SS.describe("op", 16, "int", 8, "sort_heap") == "The standard library's std::sort_heap for 16-byte records ordered by the int at +0x8."
    assert "20-byte records, with the comparison function it is given" in SS.describe("pred", 20, "int", 0, "_Sort")
    assert SS.describe("scalar", 0, "unsigned short", 0, "_Median").endswith("for unsigned short values.")
    assert "for pointers, with the comparison function it is given" in SS.describe("ptrpred", 0, "", 0, "_Adjust_heap")


def test_the_file_it_writes_carries_the_verify_line_and_names_no_ai():
    t = {"bin": "pc", "fva_int": 0x004C9FE0, "size": 139}
    got = {"code": "#include <algorithm>\n", "flags": SS.G7, "match": "??$sort_heap@X", "what": "The standard library's std::sort_heap for x."}
    text = SS.file_text(t, got)
    assert text.startswith("// verify: python portal/verify.py reports/to_submit/pc_004C9FE0.cpp --va 0x004C9FE0 --bin pc --match '??$sort_heap@X'")
    assert "// what: The standard library's std::sort_heap for x.\n" in text
    assert "// tool: portal/scripts/stdlib_sweep.py (no AI)\n" in text and text.endswith("#include <algorithm>\n")


@needs_compiler
def test_the_templates_compile_for_every_kind_and_emit_the_helpers():
    import msvc_verify as MV
    for style, size, key in (("op", 16, "float"), ("pred", 20, "int"), ("scalar", 0, "unsigned short"), ("ptrpred", 0, "")):
        r = MV.compile_cpp(SS.source(style, size, key, 0), SS.G7)
        assert r.ok, (style, r.error)
        helpers = {SS.helper_name(f.name) for f in MV.CoffObject(r.obj).functions()}
        assert {"_Sort", "_Median", "_Insertion_sort", "_Unguarded_partition", "sort_heap", "_Adjust_heap"} <= helpers, style


@needs_compiler
@needs_pc
def test_a_real_function_is_found_from_the_header_alone():
    """0x00425210 is std::_Sort for 16-byte records with a leading float key (matched long ago, by hand)."""
    import agent as A
    import msvc_verify as MV
    import near_lookalikes as NL
    from sf_binaries import BinaryImage
    held = os.environ.pop("SCARFACE_PC_OFFICIAL_ONLY", None)     # this test reads the game's own code
    try:
        image = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    finally:
        if held is not None:
            os.environ["SCARFACE_PC_OFFICIAL_ONLY"] = held
    if image.reference is None:
        pytest.skip("the game's code is encrypted in the official file; this test needs the optional reference copy")
    t = {"bin": "pc", "fva_int": 0x00425210, "size": 202}
    cands = []
    for flags in (SS.G7, SS.G6):
        r = MV.compile_cpp(SS.source("op", 16, "float", 0), flags)
        cands += [{"style": "op", "size": 16, "key": "float", "flags": flags, "symbol": f.name, "bytes": len(f.code)}
                  for f in MV.CoffObject(r.obj).functions()
                  if NL.shape(f.code)[0] == NL.shape(image.read(0x00425210, 202))[0]]
    got = SS.try_function(t, cands, image, A.known_names("pc"), 20)
    assert got["code"] and got["flags"] == SS.G7 and SS.helper_name(got["match"]) == "_Sort"
    assert "struct Class_00425210" in got["code"] and got["what"].startswith("The standard library's _Sort, a helper of std::sort")
