"""
The packet's hints from the compiler study of 14 December 2026 (portal/tools/round2_hints.py) and the
starter's literal zeros (starter_synth.zero_constants). No compiler needed: hand-written machine code in,
hint text out.
"""
import importlib
import struct
import sys

from conftest import PORTAL

import round2_hints as H
import starter_synth as SS

sys.path.insert(0, str(PORTAL))
A = importlib.import_module("agent")


def call(at: int, target: int = 0x1000) -> bytes:
    return b"\xE8" + struct.pack("<i", target - (at + 5))


# push ebx; push esi; mov esi, ecx; xor ebx, ebx; mov [esi+4], ebx; mov [esi+8], ebx; mov [esi+0Ch], ebx;
# mov [esi+10h], bl; call f; pop esi; pop ebx; ret
CTOR = bytes.fromhex("53 56 8B F1 33 DB 89 5E 04 89 5E 08 89 5E 0C 88 5E 10") + call(18) + bytes.fromhex("5E 5B C3")


def test_a_zero_register_is_named_with_its_store_count_and_why_it_is_ebx():
    h = H.hints(CTOR)
    z = [x for x in h if x.startswith("EBX holds 0")]
    assert len(z) == 1
    assert "4 store(s) of 0" in z[0] and "byte use" in z[0] and "The register that holds 0" in z[0]
    assert "hole" not in z[0] and "later takes" not in z[0]


def test_three_stores_is_the_hole():
    code = bytes.fromhex("53 56 8B F1 33 DB 89 5E 04 89 5E 08 89 5E 0C") + call(15) + bytes.fromhex("5E 5B C3")
    z = [x for x in H.hints(code) if "holds 0" in x]
    assert z and "3 store(s)" in z[0] and "hole" in z[0]


def test_a_zero_that_later_takes_a_value_is_a_local_that_starts_at_zero():
    # push edi; xor edi, edi; cmp [esp+8], edi; mov [ecx], edi; jle +7; call f; mov edi, eax; push edi; call g; ..
    code = (bytes.fromhex("57 33 FF 39 7C 24 08 89 39 7E 07") + call(11) + bytes.fromhex("8B F8 57")
            + call(19) + bytes.fromhex("83 C4 04 5F C3"))
    z = [x for x in H.hints(code) if x.startswith("EDI holds 0")]
    assert z and "`mov edi, eax`" in z[0] and "T* x = 0;" in z[0]


def test_a_zero_byte_register_that_takes_a_bool_is_a_result_local():
    # .. xor ebx, ebx; cmp esi, ebx; push ebx; push ebx; call f; mov bl, al; call g; mov al, bl; ..
    code = (bytes.fromhex("53 56 8B F1 33 DB 3B F3 53 53") + call(10) + bytes.fromhex("8A D8")
            + call(17) + bytes.fromhex("8A C3 5E 5B C3"))
    z = [x for x in H.hints(code) if x.startswith("EBX holds 0")]
    assert z and "bool result = false;" in z[0]


def test_no_zero_hint_for_a_loop_counter_or_scratch_zero():
    # xor esi, esi; loop: call f; add esi, 1; cmp esi, 4; jl loop
    code = bytes.fromhex("56 33 F6") + call(3) + bytes.fromhex("83 C6 01 83 FE 04 7C F3 5E C3")
    assert not [x for x in H.hints(code) if "holds 0" in x]
    assert not [x for x in H.hints(bytes.fromhex("33 C0 89 01 89 41 04 C3")) if "holds 0" in x]


def test_a_bool_function_with_kept_values_gets_the_register_swap_hint():
    # push ebx; push esi; push edi; .. lea esi, [ebx+ebx*2]; shl esi, 4; push esi; call new; .. mov al, 1 .. xor al, al
    code = (bytes.fromhex("53 56 57 8B F9 8B 5C 24 10 8D 34 5B C1 E6 04 56") + call(16)
            + bytes.fromhex("83 C4 04 85 C0 74 05 5F 5E B0 01 5B C3 5F 5E 32 C0 5B C3"))
    h = [x for x in H.hints(code) if "swaps two of ESI/EDI/EBX/EBP" in x]
    assert h and "Buy(n)" in h[0] and "r_bool_helper" in h[0] and "lea r, [n+n*k]" in h[0]


def test_stores_between_pushes_and_the_call_get_the_store_order_hint():
    # push 3; push 2; mov [ecx], 0; mov [ecx+4], 1; call f; ret
    code = bytes.fromhex("6A 03 6A 02 C7 01 00 00 00 00 C7 41 04 01 00 00 00") + call(17) + b"\xC3"
    h = [x for x in H.hints(code) if x.startswith("Stores sit between")]
    assert h and "+0x11" in h[0]


def test_push_jmp_into_a_call_is_one_call_per_arm():
    # test al, al; je +4; push 2; jmp L; push 1; L: call f; add esp, 4; ret
    code = bytes.fromhex("84 C0 74 04 6A 02 EB 02 6A 01") + call(10) + bytes.fromhex("83 C4 04 C3")
    h = [x for x in H.hints(code) if "`push; jmp`" in x]
    assert h and "if (c) f(a); else f(b);" in h[0]


def test_the_pc_packet_carries_the_hints_and_other_builds_do_not():
    assert any("holds 0" in x for x in A.codegen_hints("pc", CTOR))
    assert not any("holds 0" in x for x in A.codegen_hints("xb", CTOR))
    assert H.hints(b"\xC3") == []


def test_the_starter_writes_a_register_that_holds_zero_as_the_literal():
    src = ("int C::f()\n{\n    int r_eax, r_ebx, t2;\n\n    r_ebx = 0;\n    t2 = g(r_ebx, 1);\n"
           "    if (t2 != r_ebx) {\n        m_Field20 = r_ebx;\n        m_Field32 = (unsigned char)r_ebx;\n"
           "        if (DAT_00822C02 != ((unsigned char)r_ebx)) h();\n    }\n    return r_eax;\n}\n")
    out = SS.zero_constants(src)
    assert "r_ebx" not in out
    assert "int r_eax, t2;" in out and "g(0, 1)" in out and "t2 != 0" in out and "m_Field20 = 0;" in out
    assert "m_Field32 = 0;" in out and "DAT_00822C02 != 0)" in out
    one = SS.zero_constants("void f()\n{\n    int r_ebx;\n\n    r_ebx = 0;\n    g(r_ebx);\n}\n")
    assert one == "void f()\n{\n    g(0);\n}\n"


def test_the_starter_keeps_a_register_that_takes_another_value():
    src = "void f()\n{\n    int r_edi;\n\n    r_edi = 0;\n    if (a) r_edi = g();\n    h(r_edi);\n}\n"
    assert SS.zero_constants(src) == src
    src = "void f()\n{\n    int r_esi;\n\n    r_esi = 0;\n    do { h(r_esi); r_esi += 1; } while (r_esi < 4);\n}\n"
    assert SS.zero_constants(src) == src
