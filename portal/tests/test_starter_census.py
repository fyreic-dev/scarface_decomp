"""portal/scripts/starter_census.py: the census of where the starters stop (issue #435, section 2).

The classifier is given small hand-assembled pairs (the game's bytes, the rebuild's) and must name the class
of the census table in docs/COMPILER_NOTES.md; the list, the TSV, the summary and the comparison of two runs
are tested on made-up rows. One test builds a real starter when the compiler and the game are here.

    python3 -m pytest portal/tests/test_starter_census.py -q -p no:cacheprovider
"""
import json

import pytest

from conftest import needs_compiler, needs_pc

import starter_census as SC

RET = "c3"


def first(t, m, beyond=False, notes=()):
    return SC.first_difference(bytes.fromhex(t), bytes.fromhex(m), beyond, notes)


# --------------------------------------------------------------------------- the classes

def test_a_different_frame_size_is_the_stack_layout_and_nothing_lies_beyond_it():
    # sub esp,0x10; mov eax,[esp+0x14]; add esp,0x10; ret   against 0xc / 0x10 / 0xc
    t = "83ec10" "8b442414" "83c410" + RET
    m = "83ec0c" "8b442410" "83c40c" + RET
    cls, sub, off, detail = first(t, m)
    assert (cls, sub, off) == ("frame", "frame size", 0) and detail.startswith("sub esp, 0x10 ;")
    assert first(t, m, beyond=True)[0] == "none"


def test_a_frame_against_none_and_a_saved_register_set():
    # push ecx; mov eax,[esp+8]; pop ecx; ret   against   mov eax,[esp+4]; ret
    assert first("51" "8b442408" "59" + RET, "8b442404" + RET)[:2] == ("frame", "frame against none")
    # push ebx; push esi; mov esi,ecx; mov ebx,[esi]; mov eax,ebx; pop esi; pop ebx; ret  against no ebx saved
    t = "53" "56" "8bf1" "8b1e" "8bc3" "5e" "5b" + RET
    m = "56" "8bf1" "8b1e" "8bc3" "5e" + RET
    assert first(t, m)[:2] == ("frame", "saved registers")


def test_an_argument_pushed_from_esi_in_the_body_is_not_the_frame():
    # push esi; mov esi,ecx; push esi; call x; pop esi; ret   against   push esi; mov esi,ecx; push edi; call x; ...
    t = "56" "8bf1" "56" "e800000000" "5e" + RET
    m = "56" "8bf1" "57" "e800000000" "5e" + RET
    assert first(t, m)[0] == "register"


def test_a_missing_exception_frame_and_another_set_up():
    eh_g6 = "6aff" "6800007a00" "64a100000000"          # push -1; push stub; mov eax,fs:[0]
    eh_g7 = "64a100000000" "6aff" "6800007a00"          # mov eax,fs:[0]; push -1; push stub
    body = "8b442404" + RET
    assert first(eh_g6 + body, body)[:2] == ("eh", "game has a frame, rebuild none")
    assert first(body, eh_g6 + body)[:2] == ("eh", "rebuild has a frame, game none")
    assert first(eh_g6 + body, eh_g7 + body)[:2] == ("eh", "both framed, set-up differs")


def test_an_untied_handler_is_the_exception_table_only_when_the_check_says_so():
    t = "6aff" "6800007a00" "64a100000000" "8b442404" + RET
    m = "6aff" "6800000000" "64a100000000" "8b4c2404" + RET      # the rebuild's own stub, and ecx for eax
    note = "the exception frame differs: 3 unwind state(s), 0 try block(s) here; the original (0x007A0000) has 4 and 0"
    assert first(t, m, notes=[note])[:2] == ("eh", "both framed, table differs")
    assert first(t, m)[0] == "register"                          # no note: the handler is only untied


def test_float_order_register_missing():
    # fld [ecx]; fadd [ecx+4]   against   fld [ecx+4]; fadd [ecx]
    assert first("d901" "d84104" + RET, "d94104" "d801" + RET)[0] == "float"
    # mov eax,[ecx]; mov edx,[ecx+4]   against the two the other way round
    assert first("8b01" "8b5104" + RET, "8b5104" "8b01" + RET)[0] == "order"
    # mov eax,[ecx]  against  mov edx,[ecx]
    assert first("8b01" + RET, "8b11" + RET)[0] == "register"
    # mov eax,[ecx]; ret  against  mov eax,[ecx]; test eax,eax; ret
    cls, _sub, off, _d = first("8b01" + RET, "8b01" "85c0" + RET)
    assert (cls, off) == ("missing", 2)


def test_the_other_class_width_setcc_callee_constant():
    # mov al,[ecx]  against  movzx eax,byte ptr [ecx]
    assert first("8a01" + RET, "0fb601" + RET)[:2] == ("other", "width")
    # cmp eax,ecx; setl al   against   cmp eax,ecx; jge +2; mov al,1
    assert first("3bc1" "0f9cc0" + RET, "3bc1" "7d02" "b001" + RET)[:2] == ("other", "setcc against a jump")
    # call +0x10   against   call +0x20 (another callee, not tied)
    assert first("e810000000" + RET, "e820000000" + RET)[:2] == ("other", "callee or address")
    # and eax,0xff  against  and eax,0x7f
    assert first("25ff000000" + RET, "257f000000" + RET)[:2] == ("other", "constant")


def test_a_switch_and_its_untied_table():
    jt = "ff248500104000"                                # jmp dword ptr [eax*4 + 0x401000]
    assert first(jt + RET, "ff248500000000" + RET)[0] == "other"          # only the table's address: untied
    assert first(jt + RET, "ff248500000000" + RET)[1] == "addresses only"
    # the game jumps through a table, the rebuild compares: cmp eax,1; je +0
    assert first("83f801" + jt + RET, "83f801" "7400" + RET)[0] == "switch"


def test_classify_reads_a_check_record():
    target = bytes.fromhex("83ec10" "8b442414" "83c410" + RET)
    rec = {"addr": "0x00401000", "size": 11, "ok": True, "verdict": False, "exact": False, "matched": 4,
           "total": 11, "flags": "/O2", "mine_hex": "83ec0c" "8b442410" "83c40c" + RET}
    row = SC.classify(rec, target)
    assert (row["class"], row["subclass"], row["first_diff"], row["class_beyond_frame"]) == ("frame", "frame size", "+0x0", "none")
    assert SC.classify(dict(rec, ok=False, compiler_error="line 4 : error C2065"), target)["class"] == "compile"
    assert SC.classify(dict(rec, verdict=True), target)["class"] == "matched"
    assert SC.classify(dict(rec, verdict=True), target)["matched"] == 11
    assert SC.classify({"addr": "0x00401000", "size": 11, "error": "starter: boom"}, target)["class"] == "error"
    assert set(SC.classify(rec, target)) == set(SC.COLUMNS)


def test_every_class_the_classifier_names_is_in_the_census_table():
    names = {k for k, _label in SC.CLASSES}
    assert {"frame", "eh", "float", "missing", "compile", "structural", "order", "register", "other", "switch",
            "matched"} <= names


# --------------------------------------------------------------------------- the list

def test_open_functions_and_a_sample_that_keeps_its_members(tmp_path):
    p = tmp_path / "map.json"
    p.write_text(json.dumps({"bins": {"pc": {"start": 0x00401000, "d": [0, 0x10, 0x10, 0x10, 0x0064F000 - 0x00401030],
                                             "s": [16, 16, 16, 16, 16], "m": "01001"}}}))
    funcs = SC.open_functions(p, done={"pc:0x00401020"})
    assert funcs == [(0x00401000, 16), (0x00401030, 16)]
    many = [(0x00401000 + 16 * k, 16) for k in range(200)]
    s = SC.sample(many, 20, 1)
    assert len(s) == 20 and s == sorted(s) and s == SC.sample(many, 20, 1) and s != SC.sample(many, 20, 2)
    gone = [f for f in many if f not in s][:30]                  # matched since: the sample stays the same
    assert SC.sample([f for f in many if f not in gone], 20, 1) == s


def test_a_list_from_a_plain_file_or_a_census_tsv(tmp_path):
    p = tmp_path / "list.txt"
    p.write_text("0x00401010\n# note\n0x004012A0 35\npc:0x00401330\n")
    assert SC.read_list(p) == [0x00401010, 0x004012A0, 0x00401330]
    rows = [row("0x00402000", 50, 10, "frame"), row("0x00403000", 20, 20, "matched")]
    SC.write_tsv(tmp_path / "c.tsv", rows)
    assert SC.read_list(tmp_path / "c.tsv") == [0x00402000, 0x00403000]


# --------------------------------------------------------------------------- the TSV, summary, compare

def row(addr, size, matched, cls, beyond=None, sub=""):
    return {"addr": addr, "size": size, "matched": matched, "total": size, "class": cls, "first_diff": "+0x0",
            "class_beyond_frame": beyond or cls, "flags": "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4", "subclass": sub,
            "detail": "sub esp, 0x10 | sub esp, 0xc"}


def test_the_tsv_round_trips(tmp_path):
    rows = [row("0x00402000", 50, 10, "frame", "float", "frame size"), row("0x00403000", 20, 20, "matched")]
    SC.write_tsv(tmp_path / "c.tsv", rows)
    text = (tmp_path / "c.tsv").read_text()
    assert text.splitlines()[0].split("\t")[:8] == ["addr", "size", "matched", "total", "class", "first_diff",
                                                     "class_beyond_frame", "flags"]
    assert SC.read_tsv(tmp_path / "c.tsv") == rows


def test_the_summary_counts_bytes_blocked_by_class():
    rows = [row("0x1", 100, 10, "frame", "float", "frame size"), row("0x2", 60, 0, "eh", "eh"),
            row("0x3", 40, 40, "matched"), row("0x4", 30, 0, "frame", "none", "saved registers")]
    text = SC.summary(rows)
    assert "4 functions, 230 bytes; the starters put 50 in place (21.7%), 1 match." in text
    assert f"| {SC.LABEL['frame']} | 2 | 120 | 66.7% |" in text
    assert f"| {SC.LABEL['eh']} | 1 | 60 | 33.3% |" in text
    assert "| frame: frame size | 1 | 90 |" in text and "| **total** | 4 | 180 | |" in text


def test_compare_names_new_matches_worse_functions_and_moves():
    old = [row("0x1", 100, 10, "frame"), row("0x2", 60, 30, "eh"), row("0x3", 40, 0, "float"),
           row("0x9", 10, 0, "order")]
    new = [row("0x1", 100, 60, "float"), row("0x2", 60, 20, "eh"), row("0x3", 40, 40, "matched"),
           row("0x8", 10, 0, "order")]
    text = SC.compare(old, new)
    assert "3 functions in both runs (1 only in the old, 1 only in the new: left out)." in text
    assert "bytes in place: 40 -> 120 (+80;" in text
    assert "new matches (1): 0x3" in text
    assert "worse (1):" in text and "0x2  30 -> 20 of 60  (eh -> eh)" in text
    assert "frame -> float: 1 (100 bytes)" in text and "float -> matched: 1 (40 bytes)" in text
    assert f"| {SC.LABEL['frame']} | 1 -> 0 (-1) | 90 -> 0 (-90) |" in text
    assert "better: 2, worse: 1, unchanged: 0" in text


def test_from_raw_classes_records_again_without_compiling(tmp_path):
    rec = {"addr": "0x00401000", "size": 11, "ok": True, "verdict": False, "exact": False, "matched": 4,
           "total": 11, "flags": "/O2", "mine_hex": "83ec0c" "8b442410" "83c40c" + RET,
           "target_hex": "83ec10" "8b442414" "83c410" + RET}
    raw = tmp_path / "raw.jsonl"
    raw.write_text(json.dumps(rec) + "\n")
    out = tmp_path / "c.tsv"
    assert SC.main([f"--from-raw={raw}", f"--out={out}"]) == 0
    [r] = SC.read_tsv(out)
    assert (r["class"], r["subclass"], r["matched"]) == ("frame", "frame size", 4)
    assert SC.main([str(out), "--summary", f"--compare={out}"]) == 0


# --------------------------------------------------------------------------- the real thing

@needs_compiler
@needs_pc
def test_one_real_starter_is_built_checked_and_classed(tmp_path):
    import agent
    funcs = SC.open_functions(done=agent.registry())
    if not funcs:
        pytest.skip("no open function below 0x00650000")
    va, size = min(funcs, key=lambda f: f[1])
    [(rec, target)] = list(SC.build([va], starters=tmp_path))
    assert rec["addr"] == f"0x{va:08X}" and len(target) == size
    assert (tmp_path / f"pc_{va:08X}.cpp").exists() or rec.get("error")
    row = SC.classify(rec, target)
    assert row["class"] in dict(SC.CLASSES) and row["class_beyond_frame"] in dict(SC.CLASSES)
