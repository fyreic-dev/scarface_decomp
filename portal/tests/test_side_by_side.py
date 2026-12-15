"""portal/scripts/side_by_side.py: the game's instructions next to a rebuild's, the first difference marked.

No compiler and no game files: the two sides are small byte strings (real instruction encodings), and the
result dictionary is the shape agent.check returns.

    python3 -m pytest portal/tests/test_side_by_side.py -q -p no:cacheprovider
"""
import sys
from pathlib import Path

SCRIPTS = Path(__file__).resolve().parent.parent / "scripts"
if str(SCRIPTS) not in sys.path:
    sys.path.insert(0, str(SCRIPTS))

import side_by_side as S  # noqa: E402

PUSH_ESI = "56"
MOV_EAX_ESP8 = "8B442408"          # mov eax, dword ptr [esp + 8]
MOV_EAX_ESPC = "8B44240C"          # mov eax, dword ptr [esp + 0xc]
MOV_ECX_ESP8 = "8B4C2408"          # mov ecx, dword ptr [esp + 8]
SUB_ESP_10 = "83EC10"
SUB_ESP_14 = "83EC14"
POP_ESI = "5E"
RET = "C3"


def code(*parts):
    return bytes.fromhex("".join(parts))


def test_the_same_code_has_no_difference():
    a = code(PUSH_ESI, MOV_EAX_ESP8, POP_ESI, RET)
    rows = S.align(S.disasm(a), S.disasm(a))
    assert S.first_difference(rows) is None
    assert [r.mark for r in rows] == [" "] * 4 and S.same_share(rows) == 1.0


def test_the_first_difference_is_marked():
    game = code(PUSH_ESI, MOV_EAX_ESP8, "40", POP_ESI, RET)          # inc eax
    mine = code(PUSH_ESI, MOV_EAX_ESP8, "48", POP_ESI, RET)          # dec eax
    rows = S.align(S.disasm(game), S.disasm(mine))
    first = S.first_difference(rows)
    assert (first.game.off, str(first.game), str(first.mine)) == (5, "inc eax", "dec eax")
    assert [r.mark for r in rows].count(">") == 1


def test_a_missing_instruction_shows_on_one_side_only():
    game = code(PUSH_ESI, MOV_EAX_ESP8, "40", POP_ESI, RET)
    mine = code(PUSH_ESI, MOV_EAX_ESP8, POP_ESI, RET)
    rows = S.align(S.disasm(game), S.disasm(mine))
    first = S.first_difference(rows)
    assert str(first.game) == "inc eax" and first.mine is None
    lines = S.render(rows, everything=True)
    assert lines[2].startswith(">    5  inc eax") and lines[2].rstrip().endswith("|")


def test_stack_offsets_masked():
    game = code(SUB_ESP_10, MOV_EAX_ESP8, RET)
    mine = code(SUB_ESP_14, MOV_EAX_ESPC, RET)
    assert S.first_difference(S.align(S.disasm(game), S.disasm(mine))) is not None
    assert S.first_difference(S.align(S.disasm(game), S.disasm(mine), mask_stack=True)) is None


def test_registers_masked():
    game = code(MOV_EAX_ESP8, RET)
    mine = code(MOV_ECX_ESP8, RET)
    assert S.first_difference(S.align(S.disasm(game), S.disasm(mine))) is not None
    assert S.first_difference(S.align(S.disasm(game), S.disasm(mine), regs=False)) is None


def test_jump_and_call_targets_and_addresses_do_not_count():
    game = code("E8 10000000", "A1 00104000", RET)       # call +0x10; mov eax, dword ptr [0x401000]
    mine = code("E8 00000000", "A1 00000000", RET)       # the rebuild's unlinked call and address
    rows = S.align(S.disasm(game), S.disasm(mine))
    assert S.first_difference(rows) is None
    stub = code("6A FF", "68 CAB27000")                 # push -1; push <the exception handler>
    assert S.first_difference(S.align(S.disasm(stub), S.disasm(code("6A FF", "68 00000000")))) is None
    assert S.first_difference(S.align(S.disasm(stub), S.disasm(code("6A FF", "6A 00")))) is not None


def test_long_runs_that_agree_are_cut():
    same = [MOV_EAX_ESP8] * 12
    game = code(*same, "40", RET)
    mine = code(*same, "48", RET)
    lines = S.render(S.align(S.disasm(game), S.disasm(mine)), context=2)
    assert any("... 8 the same" in x for x in lines)
    assert sum(x.startswith(">") for x in lines) == 1
    assert len(lines) == 2 + 1 + 2 + 1 + 1                  # start, cut, context, the difference, ret
    with_bytes = S.render(S.align(S.disasm(game), S.disasm(mine)), everything=True, show_bytes=True)
    assert len(with_bytes) == 14 and "8b 44 24 08" in with_bytes[0]


def test_mine_bytes_takes_the_tied_addresses_from_the_game():
    target = code("A1 00104000", RET)
    r = {"compiled_hex": "A1 00 00 00 00 C3", "diff_details": [
        {"idx": 0, "status": "match"}, {"idx": 1, "status": "linked"}, {"idx": 2, "status": "linked"},
        {"idx": 3, "status": "linked"}, {"idx": 4, "status": "linked"}, {"idx": 5, "status": "diff"}]}
    assert S.mine_bytes(r, target) == target
    assert S.first_byte_difference(r) == 5
    assert S.first_byte_difference({"diff_details": []}) is None


def test_an_unreadable_byte_is_a_row_of_its_own():
    rows = S.disasm(bytes.fromhex("C3 FF"))
    assert [str(x) for x in rows] == ["ret", "db 0xff"]
