"""Block copies, fills and switch statements: what cl.exe 13.10.3052 makes of each way of writing them.

Each test is one rule of the two sections "Block copies and fills" and "Switch statements" of
docs/COMPILER_NOTES.md. They need the real compiler and are skipped without it. If one fails,
the notes are wrong for this compiler: fix the notes, not the test. The last tests read the matched functions
(reports/verified_registry.json) and the game's own bytes, and are skipped without them.
"""
import json
import re
import struct
from pathlib import Path

import pytest
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

import msvc_verify as MV
from conftest import ROOT, needs_compiler, needs_pc

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
G6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
BOTH = (G7, G6)
MD = Cs(CS_ARCH_X86, CS_MODE_32)
BASE = 0x1000
_CACHE = {}


def _functions(src: str, flags: str) -> dict:
    """{name: (bytes with the function's own addresses filled in as BASE + offset, {offset: outside symbol})}."""
    key = (src, flags)
    if key not in _CACHE:
        r = MV.compile_cpp(src, flags)
        assert r.ok, r.error
        obj = MV.CoffObject(r.obj)
        out = {}
        for f in obj.functions():
            code, outside = bytearray(f.code), {}
            for off, sym, kind in f.relocs:
                s = obj.symbols[sym]
                if s.section == f.section and kind == 6:
                    struct.pack_into("<I", code, off, struct.unpack_from("<I", code, off)[0] + s.value - f.offset + BASE)
                else:
                    outside[off] = s.name
            out[f.name] = (bytes(code), outside)
        _CACHE[key] = out
    return _CACHE[key]


def lines(src: str, name: str = "f@", flags: str = G7) -> list:
    """One function's instructions as 'mnemonic operands' (its tables, if any, come out as junk at the end)."""
    code, _ = next(v for n, v in _functions(src, flags).items() if name in n)
    return [f"{i.mnemonic} {i.op_str}".strip() for i in MD.disasm(code, 0)]


def layout(src: str, name: str = "f@", flags: str = G7):
    """(instructions [(address, text)] up to the first table, jump tables {address: [targets]},
    byte tables {address: [bytes]}, length of the whole function with its tables). Calls and tail jumps to
    other functions are shown with the name they go to."""
    code, outside = next(v for n, v in _functions(src, flags).items() if name in n)
    jump, byte = set(), set()
    for i in MD.disasm(code, BASE):
        if i.mnemonic == "jmp" and "*4" in i.op_str:
            jump.add(struct.unpack_from("<I", code, i.address - BASE + i.size - 4)[0])
    first = min(jump) if jump else BASE + len(code)
    for i in MD.disasm(code[:first - BASE], BASE):
        if i.mnemonic == "movzx" and "byte ptr [e" in i.op_str and i.size == 7:
            byte.add(struct.unpack_from("<I", code, i.address - BASE + 3)[0])
    first = min(list(jump) + list(byte) + [BASE + len(code)])
    ins = []
    for i in MD.disasm(code[:first - BASE], BASE):
        text = f"{i.mnemonic} {i.op_str}".strip()
        if i.mnemonic in ("call", "jmp") and (i.address - BASE + 1) in outside:
            text = f"{i.mnemonic} {outside[i.address - BASE + 1]}"
        ins.append((i.address, text))
    marks = sorted(jump | byte) + [BASE + len(code)]
    jumps, bytes_ = {}, {}
    for k, a in enumerate(marks[:-1]):
        end = marks[k + 1]
        if a in jump:
            jumps[a] = [struct.unpack_from("<I", code, o - BASE)[0] for o in range(a, end - 3, 4)]
        else:
            bytes_[a] = list(code[a - BASE:end - BASE])
    return ins, jumps, bytes_, len(code)


def has(body: list, start: str) -> bool:
    return any(x.startswith(start) for x in body)


def count_of(body: list) -> int:
    """The constant loaded into ecx for a `rep`."""
    return int(next(x for x in body if x.startswith("mov ecx, ")).split(",")[1], 0)


# --------------------------------------------------------------------------------------------------------- #
# A. Block copies and fills
# --------------------------------------------------------------------------------------------------------- #

def struct_of(size: int) -> str:
    return f"struct S {{ {'int a[%d]' % (size // 4) if size % 4 == 0 else 'char a[%d]' % size}; }};\nvoid use(S*);\n"


@needs_compiler
@pytest.mark.parametrize("flags", BOTH)
def test_a_copy_of_up_to_six_pieces_is_register_moves_and_more_is_rep_movsd(flags):
    # a piece is a dword, then one word, then one byte: 24 bytes is six pieces, 23 is seven (5 + 1 + 1)
    for size in (4, 8, 12, 16, 20, 22, 24):
        body = lines(struct_of(size) + "void __fastcall f(S* p, S* q) { *p = *q; }", flags=flags)
        assert not has(body, "rep "), size
        assert len([x for x in body if re.match(r"mov (e?[a-d][xl]), (dword|word|byte) ptr \[edx", x)]) == (size + 3) // 4
    for size in (23, 25, 28, 32, 64, 256):
        body = lines(struct_of(size) + "void __fastcall f(S* p, S* q) { *p = *q; }", flags=flags)
        assert has(body, "rep movsd") and count_of(body) == size // 4, size
        assert body[:3] == ["push esi", "push edi", "mov edi, ecx"] and body[3].startswith("mov ecx, ") and body[4] == "mov esi, edx"


@needs_compiler
def test_small_copies_load_each_piece_and_store_it_at_once_low_address_first():
    body = lines(struct_of(12) + "void __fastcall f(S* p, S* q) { *p = *q; }")
    assert body == ["mov eax, dword ptr [edx]", "mov dword ptr [ecx], eax", "mov eax, dword ptr [edx + 4]",
                    "mov dword ptr [ecx + 4], eax", "mov edx, dword ptr [edx + 8]", "mov dword ptr [ecx + 8], edx", "ret"]
    # between two globals the three loads come first, through eax, ecx, edx
    body = lines(struct_of(12) + "extern S A, B; void __cdecl f() { A = B; }")
    assert [x.split(",")[0] for x in body[:3]] == ["mov eax", "mov ecx", "mov edx"]
    assert all(x.startswith("mov dword ptr [") for x in body[3:6])


@needs_compiler
@pytest.mark.parametrize("flags", BOTH)
def test_the_tail_of_a_constant_copy_is_movsw_then_movsb(flags):
    tails = {28: [], 29: ["movsb"], 30: ["movsw"], 31: ["movsw", "movsb"]}
    for size, tail in tails.items():
        body = lines(struct_of(size) + "void __fastcall f(S* p, S* q) { *p = *q; }", flags=flags)
        k = next(i for i, x in enumerate(body) if x.startswith("rep movsd"))
        assert [x.split()[0] for x in body[k + 1:] if x.startswith("movs")] == tail
        assert count_of(body) == 7


@needs_compiler
@pytest.mark.parametrize("size", [8, 12, 24, 28, 64])
def test_memcpy_of_a_constant_size_and_every_spelling_of_a_copy_give_the_same_bytes(size):
    s = struct_of(size)
    h = "#include <string.h>\n"
    for flags in BOTH:
        assign = lines(s + "void __fastcall f(S* p, S* q) { *p = *q; }", flags=flags)
        assert lines(h + s + "void __fastcall f(S* p, S* q) { memcpy(p, q, sizeof(S)); }", flags=flags) == assign
        local = lines(s + "void __fastcall f(S* q) { S t = *q; use(&t); }", flags=flags)
        assert lines(s + "void __fastcall f(S* q) { S t(*q); use(&t); }", flags=flags) == local
        assert lines(s + "void __fastcall f(S* q) { S t; t = *q; use(&t); }", flags=flags) == local
        assert lines(h + s + "void __fastcall f(S* q) { S t; memcpy(&t, q, sizeof t); use(&t); }", flags=flags) == local


@needs_compiler
def test_a_run_time_memcpy_is_rep_movsd_then_rep_movsb():
    h = "#include <string.h>\n"
    body = lines(h + "void __fastcall f(char* p, char* q, int n) { memcpy(p, q, n); }")
    assert body == ["push esi", "push edi", "mov edi, ecx", "mov ecx, dword ptr [esp + 0xc]", "mov eax, ecx", "shr ecx, 2",
                    "mov esi, edx", "rep movsd dword ptr es:[edi], dword ptr [esi]", "mov ecx, eax", "and ecx, 3",
                    "rep movsb byte ptr es:[edi], byte ptr [esi]", "pop edi", "pop esi", "ret 4"]
    # a size the compiler can see is a multiple of four has no shift and no byte tail
    body = lines(h + "void __fastcall f(int* p, int* q, int n) { memcpy(p, q, n * 4); }")
    assert has(body, "rep movsd") and not has(body, "shr") and not has(body, "rep movsb")
    # memmove is never expanded
    assert has(lines(h + "void __fastcall f(char* p, char* q) { memmove(p, q, 16); }"), "call")


V3 = "struct V { float x, y, z; };\n"
V3_SET = "struct V { float x, y, z; void Set(float a, float b, float c) { x = a; y = b; z = c; } };\n"


@needs_compiler
def test_floats_are_copied_as_integers_unless_a_value_has_to_wait():
    plain = lines(V3 + "void __fastcall f(V* p, V* q) { *p = *q; }")
    assert not [x for x in plain if x.startswith("f")]
    # member by member, and a hand-written operator=, are the same bytes as the compiler's own copy
    assert lines(V3 + "void __fastcall f(V* p, V* q) { p->x = q->x; p->y = q->y; p->z = q->z; }") == plain
    own = "struct V { float x, y, z; V& operator=(const V& o) { x = o.x; y = o.y; z = o.z; return *this; } };\n"
    assert lines(own + "void __fastcall f(V* p, V* q) { *p = *q; }") == plain
    # all three read before the first store (arguments of an inline setter): the first goes through eax,
    # the two that wait go through the FPU
    waits = lines(V3_SET + "void __fastcall f(V* p, V* q) { p->Set(q->x, q->y, q->z); }")
    assert waits == ["fld dword ptr [edx + 8]", "mov eax, dword ptr [edx]", "fld dword ptr [edx + 4]",
                     "mov dword ptr [ecx], eax", "fstp dword ptr [ecx + 4]", "fstp dword ptr [ecx + 8]", "ret"]
    # a double member is always carried by the FPU; a struct of doubles copied whole is not
    d = "struct D { double x, y; };\n"
    assert lines(d + "void __fastcall f(D* p, D* q) { p->x = q->x; p->y = q->y; }")[:2] == \
        ["fld qword ptr [edx]", "fstp qword ptr [ecx]"]
    assert not [x for x in lines(d + "void __fastcall f(D* p, D* q) { *p = *q; }") if x.startswith("f")]


@needs_compiler
def test_a_member_with_its_own_operator_or_a_vtable_stops_the_block_copy():
    own = ("struct V { float x, y, z; V& operator=(const V& o) { x = o.x; y = o.y; z = o.z; return *this; } };\n"
           "struct W { int a; V v; int b[8]; };\n")                      # 48 bytes: a block copy would be rep movsd
    body = lines(own + "void __fastcall f(W* p, W* q) { *p = *q; }")
    assert not has(body, "rep ") and len([x for x in body if x.startswith("mov dword ptr [ecx")]) == 12
    # a class with a vtable is copied member by member, from +4: the vtable pointer is not copied
    body = lines("struct B { virtual void v(); float m[3]; };\nvoid __fastcall f(B* p, B* q) { *p = *q; }")
    assert body[0] == "mov eax, dword ptr [edx + 4]" and "mov dword ptr [ecx], eax" not in body
    # .. a plain struct member gets its own rep movsd, the members round it their own moves
    part = lines("struct M { int m[8]; }; struct B { virtual void v(); int a, b; M c; };\nvoid __fastcall f(B* p, B* q) { *p = *q; }")
    assert "lea esi, [edx + 0xc]" in part and "lea edi, [ecx + 0xc]" in part and count_of(part) == 8
    assert part[0] == "mov eax, dword ptr [edx + 4]" and "mov dword ptr [ecx + 8], eax" in part
    # .. and a raw array member is a loop, one element a turn, not a block copy
    loop = lines("struct B { virtual void v(); int m[16]; };\nvoid __fastcall f(B* p, B* q) { *p = *q; }")
    assert not has(loop, "rep ") and "mov ecx, 0x10" in loop and has(loop, "jne")
    # without a vtable a constructor, a destructor or a base class change nothing: one block
    for cls in ("struct B { int b[16]; B() {} };", "struct B { int b[16]; ~B(); };", "struct A { int a[4]; }; struct B : A { int b[12]; };"):
        whole = lines(cls + "\nvoid __fastcall f(B* p, B* q) { *p = *q; }")
        assert has(whole, "rep movsd") and count_of(whole) == 16


@needs_compiler
def test_the_compilers_own_copy_and_a_hand_written_one_differ_only_in_some_places():
    plain = "struct V { float x, y, z; };\n"
    own = ("struct V { float x, y, z; V() {} V(const V& o) : x(o.x), y(o.y), z(o.z) {} "
           "V& operator=(const V& o) { x = o.x; y = o.y; z = o.z; return *this; } };\n")
    for same in ("void __fastcall f(V* p, V* q) { *p = *q; }", "extern V A, B; void __cdecl f() { A = B; }",
                 "void use(V*); void __fastcall f(V* q) { V t = *q; use(&t); }"):
        assert lines(plain + same) == lines(own + same)
    # copying a member out: the compiler's copy takes the member's address first, the hand-written one does not
    member = "struct C { int k; V v; }; extern V A; void __fastcall f(C* p) { A = p->v; }"
    assert lines(plain + member)[:2] == ["add ecx, 4", "mov eax, dword ptr [ecx]"]
    assert lines(own + member)[0] == "mov eax, dword ptr [ecx + 4]"
    # two copies in a row: the compiler's copies each step the pointers, the hand-written ones count on
    two = "void __fastcall f(V* p, V* q) { p[0] = q[0]; p[1] = q[1]; }"
    assert "add edx, 0xc" in lines(plain + two) and "mov eax, dword ptr [edx + 0x10]" in lines(own + two)
    # passed by value: the compiler's copy loads the last two pieces before it stores them
    by_value = "void use(V); void __fastcall f(V* q) { use(*q); }"
    assert lines(plain + by_value)[4:8] == ["mov edx, dword ptr [ecx + 4]", "mov ecx, dword ptr [ecx + 8]",
                                             "mov dword ptr [eax + 4], edx", "mov dword ptr [eax + 8], ecx"]
    assert lines(own + by_value)[4:8] == ["mov edx, dword ptr [ecx + 4]", "mov dword ptr [eax + 4], edx",
                                           "mov ecx, dword ptr [ecx + 8]", "mov dword ptr [eax + 8], ecx"]
    # three of them in one struct (36 bytes): a block copy, or nine pairs of moves
    three = "struct W { V a, b, c; }; void __fastcall f(W* p, W* q) { *p = *q; }"
    assert has(lines(plain + three), "rep movsd") and not has(lines(own + three), "rep ")


@needs_compiler
def test_a_struct_passed_by_value_is_pushed_moved_or_block_copied_by_size():
    def call(size):
        return lines(struct_of(size).replace("void use(S*);", "void use(S);") + "void __fastcall f(S* q) { use(*q); }")
    assert call(8)[:4] == ["mov eax, dword ptr [ecx + 4]", "mov ecx, dword ptr [ecx]", "push eax", "push ecx"]
    for size in (12, 16, 24):
        body = call(size)
        assert f"sub esp, {size:#x}" in body and "mov eax, esp" in body and not has(body, "rep ")
    for size in (28, 64):
        body = call(size)
        k = body.index("mov edi, esp")
        assert body[k - 2].startswith("sub esp, ") and body[k + 1].startswith("rep movsd") and count_of(body) == size // 4


@needs_compiler
def test_a_struct_returned_by_value_comes_back_in_registers_only_when_it_is_plain_and_eight_bytes_or_less():
    assert lines("struct S { int a, b; }; S __fastcall f(S* q) { return *q; }") == \
        ["mov eax, dword ptr [ecx]", "mov edx, dword ptr [ecx + 4]", "ret"]
    # a constructor, or more than eight bytes: the caller passes where to build it and gets that address back
    assert lines("struct S { int a, b; S() {} }; S __fastcall f(S* q) { return *q; }")[0] == "mov eax, ecx"
    big = lines("struct M { float m[16]; }; M __fastcall f(M* q) { return *q; }")
    assert big[0] == "mov eax, dword ptr [esp + 4]" and has(big, "rep movsd") and big[-1] == "ret 4"


@needs_compiler
@pytest.mark.parametrize("flags", BOTH)
def test_memset_to_zero_is_stores_through_a_register_up_to_ten_pieces_then_rep_stosd(flags):
    h = "#include <string.h>\n"
    for size in (8, 16, 32, 38, 40):
        body = lines(h + f"void __fastcall f(char* p) {{ memset(p, 0, {size}); }}", flags=flags)
        assert body[0] == "xor eax, eax" and not has(body, "rep ")
        assert len([x for x in body if x.endswith((", eax", ", ax", ", al")) and x.startswith("mov ")]) == (size + 3) // 4
    for size in (39, 41, 44, 64, 256):
        body = lines(h + f"void __fastcall f(char* p) {{ memset(p, 0, {size}); }}", flags=flags)
        assert has(body, "rep stosd") and count_of(body) == size // 4
    body = lines(h + "void __fastcall f(char* p) { memset(p, 0, 64); }", flags=flags)
    assert body == ["push edi", "mov edi, ecx", "mov ecx, 0x10", "xor eax, eax", "rep stosd dword ptr es:[edi], eax", "pop edi", "ret"]
    # a single dword of zero is an immediate
    assert lines(h + "void __fastcall f(char* p) { memset(p, 0, 4); }", flags=flags)[0] == "mov dword ptr [ecx], 0"


@needs_compiler
def test_a_run_time_memset_and_other_fill_bytes():
    h = "#include <string.h>\n"
    body = lines(h + "void __fastcall f(char* p, int n) { memset(p, 0, n); }")
    assert body == ["push edi", "mov edi, ecx", "mov ecx, edx", "shr ecx, 2", "xor eax, eax", "rep stosd dword ptr es:[edi], eax",
                    "mov ecx, edx", "and ecx, 3", "rep stosb byte ptr es:[edi], al", "pop edi", "ret"]
    assert "or eax, 0xffffffff" in lines(h + "void __fastcall f(char* p) { memset(p, 0xff, 64); }")
    # a fill byte only known at run time is spread over eax first (mov dh, dl ... shl eax, 16)
    spread = lines(h + "void __fastcall f(char* p, int c) { memset(p, c, 64); }")
    assert "shl eax, 0x10" in spread and has(spread, "rep stosd")


@needs_compiler
def test_an_initialiser_of_zero_stores_the_first_member_itself_and_fills_one_less():
    u = "void use(void*);\n"
    whole = lines("#include <string.h>\n" + u + "struct S { int a[16]; }; void __cdecl f() { S x; memset(&x, 0, sizeof x); use(&x); }")
    assert count_of(whole) == 16 and not [x for x in whole if re.match(r"mov dword ptr \[esp.*\], 0$", x)]
    init = lines(u + "struct S { int a[16]; }; void __cdecl f() { S x = {0}; use(&x); }")
    assert "mov dword ptr [esp + 4], 0" in init and count_of(init) == 15 and "lea edi, [esp + 8]" in init
    assert lines(u + "void __cdecl f() { int x[16] = {0}; use(x); }") == init
    # a text buffer: the first byte, then 63 more: 15 dwords, a word and a byte
    for text in ('""', "{0}"):
        buf = lines(u + f"void __cdecl f() {{ char b[64] = {text}; use(b); }}")
        assert "mov byte ptr [esp + 4], 0" in buf and count_of(buf) == 15 and "lea edi, [esp + 5]" in buf
        assert has(buf, "stosw") and has(buf, "stosb")
    # a list of values: each named value is an immediate store in order, the rest is filled
    some = lines(u + "void __cdecl f() { int x[16] = {1, 2, 3}; use(x); }")
    assert [x for x in some if x.startswith("mov dword ptr [esp")] == \
        ["mov dword ptr [esp + 4], 1", "mov dword ptr [esp + 8], 2", "mov dword ptr [esp + 0xc], 3"]
    assert count_of(some) == 13
    # the text of a filled buffer is copied from the string, the rest zeroed
    hello = lines(u + 'void __cdecl f() { char b[64] = "hello"; use(b); }')
    assert count_of(hello) == 14 and has(hello, "stosw") and not has(hello, "stosb")      # 64 - 6 = 58 = 14 * 4 + 2


@needs_compiler
def test_three_stores_of_one_constant_through_a_pointer_use_a_register_and_keep_the_source_order():
    s = "struct S { int a, b, c, d; };\n"
    assert lines(s + "void __fastcall f(S* p) { p->a = 0; p->b = 0; }") == \
        ["mov dword ptr [ecx], 0", "mov dword ptr [ecx + 4], 0", "ret"]
    assert lines(s + "void __fastcall f(S* p) { p->a = 0; p->b = 0; p->c = 0; }") == \
        ["xor eax, eax", "mov dword ptr [ecx], eax", "mov dword ptr [ecx + 4], eax", "mov dword ptr [ecx + 8], eax", "ret"]
    assert lines(s + "void __fastcall f(S* p) { p->d = 0; p->c = 0; p->b = 0; p->a = 0; }")[1:5] == \
        ["mov dword ptr [ecx + 0xc], eax", "mov dword ptr [ecx + 8], eax", "mov dword ptr [ecx + 4], eax", "mov dword ptr [ecx], eax"]
    # a chained assignment stores right to left
    assert lines(s + "void __fastcall f(S* p) { p->a = p->b = p->c = p->d = 0; }")[1] == "mov dword ptr [ecx + 0xc], eax"
    assert lines(s + "void __fastcall f(S* p) { p->a = 5; p->b = 5; p->c = 5; }")[0] == "mov eax, 5"
    assert lines(s + "void __fastcall f(S* p) { p->a = -1; p->b = -1; p->c = -1; }")[0] == "or eax, 0xffffffff"
    # NOT a rule without exceptions: with the result alive in eax the same three stores stay immediates
    kept = lines("struct C { int a, b, c; int z(); }; int h(int);\n"
                 "int C::z() { int r = a; if (r) r = h(r); c = 0; b = 0; a = 0; return r; }", "z@")
    assert [x for x in kept if x.endswith(", 0")] == ["mov dword ptr [esi + 8], 0", "mov dword ptr [esi + 4], 0", "mov dword ptr [esi], 0"]


@needs_compiler
@pytest.mark.parametrize("flags", BOTH)
def test_a_loop_that_fills_becomes_stores_or_rep_stosd_and_a_loop_that_copies_stays_a_loop(flags):
    def fill(n, what="int", value="0"):
        return lines(f"void __fastcall f({what}* p) {{ for (int i = 0; i < {n}; i++) p[i] = {value}; }}", flags=flags)
    forty = fill(40)
    assert not has(forty, "rep ") and len([x for x in forty if x.endswith(", eax") and x.startswith("mov dword ptr [ecx")]) == 40
    assert count_of(fill(41)) == 41 and has(fill(41), "rep stosd")
    assert "mov eax, 0x3f800000" in fill(48, "float", "1.0f")
    # five chars are a dword and a byte: the loop was read as a fill before it was expanded
    assert fill(5, "char") == ["xor eax, eax", "mov dword ptr [ecx], eax", "mov byte ptr [ecx + 4], al", "ret"]
    run = lines("void __fastcall f(int* p, int n) { for (int i = 0; i < n; i++) p[i] = 0; }", flags=flags)
    assert run == ["test edx, edx", "push edi", "mov edi, ecx", "jle 0xd", "mov ecx, edx", "xor eax, eax",
                   "rep stosd dword ptr es:[edi], eax", "pop edi", "ret"]
    copy = lines("void __fastcall f(int* p, int* q, int n) { for (int i = 0; i < n; i++) p[i] = q[i]; }", flags=flags)
    assert not has(copy, "rep ") and has(copy, "jne")
    # a short copy loop is unrolled into moves (ten or fewer turns), a longer one stays a loop
    assert not [x for x in lines("void __fastcall f(int* p, int* q) { for (int i = 0; i < 10; i++) p[i] = q[i]; }", flags=flags) if x.startswith("j")]
    assert has(lines("void __fastcall f(int* p, int* q) { for (int i = 0; i < 11; i++) p[i] = q[i]; }", flags=flags), "jne")


@needs_compiler
def test_an_initialiser_list_of_floats_is_immediate_stores_in_order():
    body = lines("void use(void*); void __cdecl f() { float m[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1}; use(m); }")
    stores = [x for x in body if x.startswith("mov dword ptr [esp")]
    assert len(stores) == 16 and [x.endswith("0x3f800000") for x in stores] == [i % 5 == 0 for i in range(16)]
    assert [int(re.search(r"\+ (\w+)\]", x).group(1), 0) for x in stores] == list(range(4, 68, 4))
    # the same matrix written as a loop of zeros and then the diagonal: zeros through a register, diagonal last
    loop = lines("void use(void*); void __cdecl f() { float m[16]; for (int i = 0; i < 16; i++) m[i] = 0; "
                 "m[0] = m[5] = m[10] = m[15] = 1.0f; use(m); }")
    assert loop[1] == "xor eax, eax" and len([x for x in loop if x.startswith("mov dword ptr [esp") and x.endswith(", eax")]) == 16
    assert len([x for x in loop if x.endswith("0x3f800000")]) == 4


STR = "#include <string.h>\n"


@needs_compiler
def test_strlen_and_strcpy_are_byte_loops_and_g6_says_inc_where_g7_says_add_1():
    g7 = lines(STR + "int __fastcall f(const char* s) { return strlen(s); }")
    assert g7 == ["lea edx, [ecx + 1]", "mov al, byte ptr [ecx]", "add ecx, 1", "test al, al", "jne 3", "sub ecx, edx", "mov eax, ecx", "ret"]
    g6 = lines(STR + "int __fastcall f(const char* s) { return strlen(s); }", flags=G6)
    assert g6[2] == "inc ecx" and g6[:2] + g6[3:] == g7[:2] + g7[3:]
    for flags in BOTH:                                      # never `repne scasb` at /O2
        for src in ("int __fastcall f(const char* s) { return strlen(s); }", "void __fastcall f(char* d, const char* s) { strcat(d, s); }"):
            assert not has(lines(STR + src, flags=flags), "repne")
    copy = lines(STR + "void __fastcall f(char* d, const char* s) { strcpy(d, s); }")
    assert copy == ["push esi", "mov eax, edx", "mov esi, ecx", "sub esi, eax", "mov cl, byte ptr [eax]",
                    "mov byte ptr [esi + eax], cl", "add eax, 1", "test cl, cl", "jne 7", "pop esi", "ret"]
    assert lines(STR + "int __fastcall f() { return strlen(\"hello\"); }") == ["mov eax, 5", "ret"]
    # a short text is copied as immediates or as dwords from the string, with no loop
    assert lines(STR + 'void __fastcall f(char* d) { strcpy(d, "abc"); }') == ["mov dword ptr [ecx], 0x636261", "ret"]


@needs_compiler
def test_strcat_finds_both_ends_then_copies_with_rep_movsd_and_rep_movsb():
    body = lines(STR + "void __fastcall f(char* d, const char* s) { strcat(d, s); }")
    k = body.index("shr ecx, 2")
    assert body[k + 1].startswith("rep movsd") and body[k + 2:k + 5] == ["mov ecx, eax", "and ecx, 3", "rep movsb byte ptr es:[edi], byte ptr [esi]"]
    assert "add ecx, -1" in body                                            # /G7; /G6 writes dec ecx
    assert "dec ecx" in lines(STR + "void __fastcall f(char* d, const char* s) { strcat(d, s); }", flags=G6)


@needs_compiler
def test_strcmp_is_a_two_byte_step_loop_and_against_a_literal_a_repe_cmpsb():
    src = STR + "int __fastcall f(const char* a, const char* b) { return strcmp(a, b); }"
    g7, g6 = lines(src), lines(src, flags=G6)
    assert "sbb eax, eax" in g7 and "sbb eax, -1" in g7 and "add eax, 2" in g7 and "add esi, 2" in g7
    assert "cmp dl, byte ptr [esi]" in g7 and "push ebx" not in g7           # /G7 compares with memory
    assert "mov bl, byte ptr [esi]" in g6 and "cmp dl, bl" in g6 and "push ebx" in g6
    lit = lines(STR + 'int __fastcall f(const char* a) { return strcmp(a, "hello") == 0; }')
    assert "mov ecx, 6" in lit and has(lit, "repe cmpsb") and "sete al" in lit
    mem = lines(STR + "int __fastcall f(const char* a, const char* b) { return memcmp(a, b, 16) == 0; }")
    assert "mov ecx, 4" in mem and has(mem, "repe cmpsd")


@needs_compiler
def test_the_string_functions_that_stay_calls():
    for src in ("void __fastcall f(char* d, const char* s) { strncpy(d, s, 16); }",
                "int __fastcall f(const char* a, const char* b) { return strncmp(a, b, 4); }",
                "int __fastcall f(const char* a, const char* b) { return _stricmp(a, b); }",
                "const char* __fastcall f(const char* a) { return strchr(a, 47); }",
                "void __fastcall f(char* p, char* q, int n) { memmove(p, q, n); }"):
        body = lines(STR + src)
        assert has(body, "call") and not has(body, "rep")
    # with the intrinsic turned off the others are calls too
    assert has(lines(STR + "#pragma function(strlen)\nint __fastcall f(const char* s) { return strlen(s); }"), "call")


# --------------------------------------------------------------------------------------------------------- #
# B. Switch statements
# --------------------------------------------------------------------------------------------------------- #

G = "".join(f"void g{i}(); " for i in range(20)) + "void gd();\nextern int V;\n"


def switch_of(groups, default=True, arg="__fastcall f(int x)", value="x", after=""):
    """groups: one list of case values for each body; body k calls gk()."""
    body = "".join(" " + " ".join(f"case {v}:" for v in g) + f" g{k}(); break;" for k, g in enumerate(groups))
    if default:
        body += " default: gd(); break;"
    return G + f"void {arg} {{ switch ({value}) {{{body} }} {after} }}"


def singles(values, **kw):
    return switch_of([[v] for v in values], **kw)


def form(src, flags=G7):
    ins, jumps, bytes_, _ = layout(src, flags=flags)
    return "two-level" if jumps and bytes_ else "plain" if jumps else "none"


def head(src, flags=G7):
    """The instructions that pick the case: everything before the first body."""
    out = []
    for _, text in layout(src, flags=flags)[0]:
        if text.startswith(("call", "ret", "jmp ?")):
            break
        out.append(text)
    return out


@needs_compiler
@pytest.mark.parametrize("flags", BOTH)
def test_four_cases_make_a_jump_table_and_three_make_a_chain_of_compares(flags):
    for n in (1, 2, 3):
        assert form(singles(range(n)), flags) == "none"
    for n in (4, 5, 8):
        src = singles(range(n))
        assert form(src, flags) == "plain"
        h = head(src, flags)
        assert len(h) == 3 and h[0] == f"cmp ecx, {n - 1}" and h[1].startswith("ja ") and h[2].startswith("jmp dword ptr [ecx*4 + ")
        assert len(layout(src, flags=flags)[1].popitem()[1]) == n
    # the default makes no difference to the form
    assert form(singles(range(4), default=False), flags) == "plain" and form(singles(range(3), default=False), flags) == "none"


@needs_compiler
def test_a_chain_subtracts_the_gaps_and_g6_writes_dec_where_g7_writes_sub_1():
    def tests(values, flags=G7):
        return [x for x in head(singles(values), flags) if not x.startswith("j")]
    assert tests([0, 1, 2]) == ["sub ecx, 0", "sub ecx, 1", "sub ecx, 1"]          # `sub reg, 0` only comes from a switch
    assert tests([0, 1, 2], G6) == ["sub ecx, 0", "dec ecx", "dec ecx"]
    assert tests([5, 6, 7]) == ["sub ecx, 5", "sub ecx, 1", "sub ecx, 1"]
    assert tests([7, 6, 5]) == tests([5, 6, 7])                                    # in rising order whatever the source says
    assert tests([1, 5, 9]) == ["sub ecx, 1", "sub ecx, 4", "sub ecx, 4"]
    # where subtracting saves no bytes the chain compares the value itself
    assert tests([10, 20, 30]) == ["cmp ecx, 0xa", "cmp ecx, 0x14", "cmp ecx, 0x1e"]
    assert tests([0, 10, 20]) == ["test ecx, ecx", "cmp ecx, 0xa", "cmp ecx, 0x14"]
    assert tests([100, 200, 300]) == ["sub ecx, 0x64"] * 3                          # cmp would need 4-byte constants
    assert tests([3, 4]) == ["sub ecx, 3", "sub ecx, 1"] and tests([3, 5]) == ["sub ecx, 3", "sub ecx, 2"]
    assert tests([3, 6]) == ["cmp ecx, 3", "cmp ecx, 6"]
    assert tests([-1, 0, 1]) == ["cmp ecx, -1", "test ecx, ecx", "cmp ecx, 1"]


@needs_compiler
def test_the_value_is_rebased_before_the_bounds_check():
    stack = dict(arg="__cdecl f(int x)")
    h = head(singles([5, 6, 7, 8, 9], **stack))
    assert h[:3] == ["mov eax, dword ptr [esp + 4]", "add eax, -5", "cmp eax, 4"] and h[3].startswith("ja ") and h[4].startswith("jmp dword ptr [eax*4")
    assert head(singles([1, 2, 3, 4, 5], **stack))[1] == "add eax, -1"
    assert head(singles([1, 2, 3, 4, 5], **stack), G6)[1] == "dec eax"
    assert head(singles([-2, -1, 0, 1, 2], **stack))[1] == "add eax, 2"
    assert head(singles([200, 201, 202, 203, 204], **stack))[1] == "add eax, 0xffffff38"
    assert head(singles([0, 1, 2, 3, 4], **stack))[1] == "cmp eax, 4"                # lowest case 0: nothing to rebase
    # the value arrives in a register that is kept: lea into another one
    assert head(singles([5, 6, 7, 8, 9]))[:2] == ["lea eax, [ecx - 5]", "cmp eax, 4"]
    for flags in BOTH:                                                              # never `sub` before a table
        assert not [x for x in head(singles([5, 6, 7, 8, 9], **stack), flags) if x.startswith("sub")]


TWO_LEVEL = [   # (groups, form): two-level when 3 * range > 4 * (bodies + 3)
    ([[0], [1], [2], [8]], "plain"), ([[0], [1], [2], [9]], "two-level"),
    ([[0], [2], [4], [6], [8]], "plain"), ([[0], [3], [6], [9], [12]], "two-level"),
    ([[0], [2], [4], [6], [8], [10], [12], [14]], "two-level"),                      # 8 bodies over 15
    ([[0], [2], [4], [6], [8], [10], [12], [14], [15]], "plain"),                    # 9 bodies over 16
    ([[0], [2], [4], [6], [8], [10], [12], [14], [16]], "two-level"),                # 9 bodies over 17
    ([[0], [2], [4], [6], [8], [10], [12], [14], [16], [17], [18], [19]], "plain"),  # 12 over 20
    ([[0], [2], [4], [6], [8], [10], [12], [14], [16], [17], [18], [20]], "two-level"),
    ([[1, 2, 3], [4, 5, 6]], "plain"), ([[1, 2, 3, 4], [5, 6, 7]], "two-level"),     # 2 bodies over 6, over 7
    ([[1, 3, 5], [2, 4, 6]], "plain"), ([[1, 3, 5, 7], [2, 4, 6]], "two-level"),
    ([[0, 1], [2, 3], [4, 5], [6, 7]], "plain"), ([[0, 1, 2], [3, 4, 5], [6, 7, 8], [9, 10, 11]], "two-level"),
    ([[1, 2, 4, 5]], "plain"), ([[1, 2, 4, 6]], "two-level"),                        # 1 body over 5, over 6
    ([[0], [1], [2], [3], [254]], "two-level"),                                      # the widest table: 255 values
]


@needs_compiler
@pytest.mark.parametrize("groups,want", TWO_LEVEL)
def test_a_table_with_holes_gets_a_byte_index_when_that_is_smaller(groups, want):
    values = [v for g in groups for v in g]
    r, b = max(values) - min(values) + 1, len(groups)
    assert ("two-level" if 3 * r > 4 * (b + 3) else "plain") == want                 # the rule
    for flags in BOTH:
        assert form(switch_of(groups), flags) == want                                # the compiler


@needs_compiler
def test_the_two_level_table_layout():
    ins, jumps, bytes_, size = layout(switch_of([[1, 2, 3], [10, 11, 12]]))
    texts = [t for _, t in ins]
    assert texts[:5] == ["lea eax, [ecx - 1]", "cmp eax, 0xb", texts[2], "movzx eax, byte ptr [eax + 0x1034]", "jmp dword ptr [eax*4 + 0x1028]"]
    (jt, targets), (bt, index) = jumps.popitem(), bytes_.popitem()
    assert jt % 4 == 0 and bt == jt + 4 * len(targets)                               # byte table right after the jump table
    assert index == [0, 0, 0, 2, 2, 2, 2, 2, 2, 1, 1, 1]                             # bodies numbered by rising value, default last
    assert len(targets) == 3 and size == bt - BASE + 12                              # no padding after the byte table
    assert int(texts[2].split()[1], 0) == targets[2]                                 # `ja` goes where the last entry goes


@needs_compiler
def test_cases_more_than_255_apart_are_split_by_compares():
    assert form(singles([0, 1, 2, 3, 255])) == "none"                               # 256 values: no table at all for 5 cases
    far = singles([0, 1, 2, 3, 4, 1000, 1001, 1002, 1003, 1004])
    h = head(far)
    assert h[:3] == ["cmp ecx, 0x3e8", h[1], h[2]] and h[1].startswith("jg ") and h[2].startswith("je ")
    assert sorted(len(t) for t in layout(far)[1].values()) == [4, 5]                 # two tables; 1000 itself is tested by the `je`
    powers = head(singles([1, 10, 100, 1000, 10000]))
    assert powers[:3] == ["cmp ecx, 0x64", powers[1], powers[2]] and powers[3:5] == ["sub ecx, 1", powers[4]]


@needs_compiler
def test_consecutive_cases_with_one_body_count_as_two_compares_and_become_a_range_test():
    # table when the compares needed (1 for a lone value, 2 for a run of neighbours with one body) reach four
    assert form(switch_of([[1, 2, 3, 4]])) == "none" and form(switch_of([[1, 2, 3], [4]])) == "none"
    assert form(switch_of([[1, 2, 3, 4, 5], [6]])) == "none" and form(switch_of([[1], [2, 3]])) == "none"
    assert form(switch_of([[1, 2], [3, 4]])) == "plain" and form(switch_of([[1, 2], [3], [4]])) == "plain"
    assert form(switch_of([[1, 2, 3], [4, 5, 6]])) == "plain"
    rng = head(switch_of([[1, 2, 3, 4]]))
    assert [x.split()[0] for x in rng] == ["test", "jle", "cmp", "jg"] and rng[2] == "cmp ecx, 4"
    # the same test written as an if says `cmp 1; jl`
    ifs = lines(G + "void __fastcall f(int x) { if (x >= 1 && x <= 4) g0(); else gd(); }")
    assert ifs[:4] == ["cmp ecx, 1", ifs[1], "cmp ecx, 4", ifs[3]] and ifs[1].startswith("jl ") and ifs[3].startswith("jg ")


BODIES = G + "void __fastcall f(int x) { switch (x) { %s } g9(); }"


def stores(src, flags=G7):
    """The constants stored to V, in the order of the bytes."""
    return [int(m.group(1), 0) for m in (re.match(r"mov dword ptr \[.*\], (-?(?:0x)?[0-9a-f]+)$", t) for _, t in layout(src, flags=flags)[0]) if m]


@needs_compiler
def test_with_a_table_the_bodies_follow_the_source_and_the_default_goes_last():
    case = {v: f"case {v}: V = {10 + v}; break;" for v in range(4)}
    default = "default: V = 99; break;"
    assert stores(BODIES % " ".join([case[0], case[1], case[2], case[3], default])) == [10, 11, 12, 13, 99]
    assert stores(BODIES % " ".join([case[2], case[0], case[3], case[1], default])) == [12, 10, 13, 11, 99]
    assert stores(BODIES % " ".join([default, case[2], case[0], case[3], case[1]])) == [12, 10, 13, 11, 99]     # default first
    assert stores(BODIES % " ".join([case[2], case[0], default, case[3], case[1]])) == [12, 10, 13, 11, 99]     # default in the middle
    # the default stays where it is written when the case above falls into it
    calls = [t.split("?")[1][:2] for _, t in layout(G + "void __fastcall f(int x) { switch (x) { case 0: g0(); break; case 1: g1(); "
                                                       "default: gd(); break; case 2: g2(); break; case 3: g3(); break; } g9(); }")[0]
             if t.startswith("call")]
    assert calls == ["g0", "g1", "gd", "g2", "g3"]


@needs_compiler
def test_with_a_chain_the_default_comes_first_and_the_cases_in_falling_order_whatever_the_source():
    for order in ([0, 1, 2], [2, 0, 1], [1, 2, 0]):
        text = " ".join(f"case {v}: V = {10 + v}; break;" for v in order) + " default: V = 99; break;"
        assert stores(BODIES % text) == [99, 12, 11, 10]
    # the same with a chain of `cmp` (bodies that call, so the last test is not folded into a computed value)
    spread = BODIES % "case 30: g3(); break; case 10: g1(); break; case 20: g2(); break; default: gd(); break;"
    assert [t.split("?")[1][:2] for _, t in layout(spread)[0] if t.startswith("call")] == ["gd", "g3", "g2", "g1"]
    # without a default the last case tested falls through (`jne` to the end) and still comes first
    none = BODIES % " ".join(f"case {v}: V = {10 + v}; break;" for v in (0, 1, 2))
    assert stores(none) == [12, 11, 10] and [t.split()[0] for _, t in layout(none)[0]][:6] == ["sub", "je", "sub", "je", "sub", "jne"]


@needs_compiler
def test_return_in_each_case_and_break_then_return_are_the_same_bytes():
    a = lines(G + "int __fastcall f(int x) { switch (x) { case 0: return 10; case 1: return 11; case 2: return 12; case 3: return 13; } return 99; }")
    b = lines(G + "int __fastcall f(int x) { int r; switch (x) { case 0: r = 10; break; case 1: r = 11; break; case 2: r = 12; break; "
                  "case 3: r = 13; break; default: r = 99; break; } return r; }")
    assert a == b and a.count("ret") == 5
    # a result set before the switch is loaded between the compare and the `ja`
    c = lines(G + "int __fastcall f(int x) { int r = 99; switch (x) { case 0: r = 10; break; case 1: r = 11; break; case 2: r = 12; break; "
                  "case 3: r = 13; break; } return r; }")
    assert c[:3] == ["cmp ecx, 3", "mov eax, 0x63", c[2]] and c[2].startswith("ja ")


def table(src):
    ins, jumps, _, _ = layout(src)
    return jumps.popitem()[1], dict(ins)


FOUR = "case 0: g0(); break; case 1: g1(); break; case 2: g2(); break; case 3: g3(); break; "


@needs_compiler
def test_which_cases_keep_a_table_entry():
    def entries(extra):
        return len(table(G + "void __fastcall f(int x) { switch (x) { " + FOUR + extra + " } g9(); }")[0])
    assert entries("") == 4
    assert entries("case 4: break;") == 4                          # an empty case at the end, no default: dropped
    assert entries("case 4: break; default: break;") == 4
    assert entries("case 4: default: gd(); break;") == 4           # a label beside `default:` is dropped
    assert entries("case 4: gd(); break; default: gd(); break;") == 5      # its own copy of the default's code: kept
    assert entries("case 4: break; default: gd(); break;") == 5
    assert entries("case 4: goto done; } done: ; {") == 5          # `goto` to after the switch: kept (the notes' trick)
    # fall-through, and two cases with one body: one entry each, both pointing at the same place
    t, _ = table(G + "void __fastcall f(int x) { switch (x) { case 0: case 1: g0(); break; case 2: g2(); break; case 3: g3(); break; "
                     "case 4: g4(); break; default: gd(); } g9(); }")
    assert t[0] == t[1] and len(set(t)) == 4
    same, _ = table(G + "void __fastcall f(int x) { switch (x) { case 0: g0(); break; case 1: g0(); break; case 2: g2(); break; "
                        "case 3: g3(); break; default: gd(); } g9(); }")
    assert same[0] == same[1]                                      # the same code written twice is folded too
    fall, ins = table(G + "void __fastcall f(int x) { switch (x) { case 0: g0(); case 1: g1(); break; case 2: g2(); break; "
                          "case 3: g3(); break; default: gd(); } g9(); }")
    assert ins[fall[0]] == "call ?g0@@YAXXZ" and ins[fall[1]] == "call ?g1@@YAXXZ" and fall[1] == fall[0] + 5


@needs_compiler
def test_the_table_follows_the_code_on_a_four_byte_boundary_and_is_part_of_the_function():
    pads = set()
    for extra in ("", "g10();", "g10(); g11();", "V = 1;", "V = 1; g10();"):
        src = G + "void __fastcall f(int x) { switch (x) { " + FOUR + f"default: {extra} gd(); break; }} }}"
        ins, jumps, _, size = layout(src)
        (at, targets), = jumps.items()
        assert at % 4 == 0 and size == at - BASE + 4 * len(targets)          # the function ends with the table's last entry
        k = len(ins)
        while ins[k - 1][1] in ("nop", "mov edi, edi", "lea ecx, [ecx]"):
            k -= 1
        pad = [t for _, t in ins[k:]]
        assert pad in ([], ["nop"], ["mov edi, edi"], ["lea ecx, [ecx]"])    # 0, 1, 2 or 3 bytes
        pads.add(len(pad) and {"nop": 1, "mov edi, edi": 2, "lea ecx, [ecx]": 3}[pad[0]])
    assert len(pads) >= 2


@needs_compiler
def test_the_type_of_the_switch_value_shows_in_how_it_is_loaded():
    def first(decl, pre=""):
        src = G + pre + f"void __fastcall f(S* p) {{ switch (p->v) {{ {FOUR} case 4: g4(); break; default: gd(); }} }}"
        return head(src.replace("S* p", decl) if decl != "S* p" else src)[0]
    assert first("S* p", "struct S { int a; char v; };\n") == "movsx eax, byte ptr [ecx + 4]"
    assert first("S* p", "struct S { int a; unsigned char v; };\n") == "movzx eax, byte ptr [ecx + 4]"
    assert first("S* p", "struct S { int a; short v; };\n") == "movsx eax, word ptr [ecx + 4]"
    assert first("S* p", "struct S { int a; unsigned short v; };\n") == "movzx eax, word ptr [ecx + 4]"
    assert first("S* p", "enum E { A, B, C, D, F }; struct S { int a; E v; };\n") == "mov eax, dword ptr [ecx + 4]"
    # a bit-field is shifted and masked, and the bounds check stays even when every value has a case
    bits = G + ("struct S { unsigned a : 2; unsigned v : 3; unsigned c : 27; };\nvoid __fastcall f(S* p) { switch (p->v) { " + FOUR +
                "case 4: g4(); break; case 5: g5(); break; case 6: g6(); break; case 7: g7(); break; } }")
    assert head(bits)[:5] == ["mov eax, dword ptr [ecx]", "shr eax, 2", "and eax, 7", "cmp eax, 7", head(bits)[4]]
    assert head(bits)[4].startswith("ja ")


@needs_compiler
def test_an_if_chain_tests_and_runs_in_source_order_and_a_switch_tests_first():
    ifs = [t for _, t in layout(G + "void __cdecl f(int x) { if (x == 30) g0(); else if (x == 10) g1(); else if (x == 20) g2(); else gd(); g9(); }")[0]]
    assert [x for x in ifs if x.startswith(("cmp", "jne", "call"))] == \
        ["cmp eax, 0x1e", ifs[2], "call ?g0@@YAXXZ", "cmp eax, 0xa", ifs[6], "call ?g1@@YAXXZ", "cmp eax, 0x14", ifs[10],
         "call ?g2@@YAXXZ", "call ?gd@@YAXXZ"]
    assert not [x for x in ifs if x.startswith("je ")]
    sw = [t for _, t in layout(G + "void __cdecl f(int x) { switch (x) { case 30: g0(); break; case 10: g1(); break; case 20: g2(); break; "
                                   "default: gd(); } g9(); }")[0]]
    assert [x.split()[0] for x in sw[1:7]] == ["cmp", "je", "cmp", "je", "cmp", "je"]
    assert [x for x in sw if x.startswith("cmp")] == ["cmp eax, 0xa", "cmp eax, 0x14", "cmp eax, 0x1e"]        # rising order
    assert [x for x in sw if x.startswith("call")] == ["call ?gd@@YAXXZ", "call ?g0@@YAXXZ", "call ?g2@@YAXXZ", "call ?g1@@YAXXZ"]
    # `==` joined with `||` compares each value; two neighbouring cases with one body make a range test
    either = lines(G + "void __cdecl f(int x) { if (x == 1 || x == 2) g0(); else gd(); }")
    assert [x for x in either if x.startswith("cmp")] == ["cmp eax, 1", "cmp eax, 2"]
    both = head(G + "void __cdecl f(int x) { switch (x) { case 1: case 2: g0(); break; default: gd(); } }")
    assert [x.split()[0] for x in both[1:]] == ["test", "jle", "cmp", "jg"]


# --------------------------------------------------------------------------------------------------------- #
# The same rules on the game: the matched functions' own bytes
# --------------------------------------------------------------------------------------------------------- #

REGISTRY = ROOT / "reports" / "verified_registry.json"
needs_registry = pytest.mark.skipif(not REGISTRY.exists(), reason="reports/verified_registry.json missing")
_GAME = {}


def matched():
    """{address: (size, flags, source text, instructions, bytes)} for every matched PC function."""
    if not _GAME:
        import os
        from sf_binaries import BinaryImage
        # These four tests read the game's own code, which the official file keeps encrypted. They need the
        # optional protection-removed copy beside it (portal/tools/pc_reference.py) and are skipped without it.
        held = os.environ.pop("SCARFACE_PC_OFFICIAL_ONLY", None)
        try:
            image = BinaryImage(ROOT / "binaries" / "Scarface.exe")
        finally:
            if held is not None:
                os.environ["SCARFACE_PC_OFFICIAL_ONLY"] = held
        if image.reference is None:
            pytest.skip("the game's code is encrypted in the official file; these tests need the optional reference copy")
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        for key, e in json.loads(REGISTRY.read_text(encoding="utf-8"))["entries"].items():
            if not key.startswith("pc:"):
                continue
            va, size = int(e["va"], 16), int(e["size"])
            raw = image.read(va, size)
            if raw:
                _GAME[va] = (size, e.get("flags", ""), e.get("code", ""), [f"{i.mnemonic} {i.op_str}".strip() for i in md.disasm(raw, va)], raw)
    return _GAME


@needs_pc
@needs_registry
def test_in_the_game_every_jump_table_is_inside_its_function_on_a_four_byte_boundary():
    seen = 0
    for va, (size, _, _, ins, raw) in matched().items():
        at = None
        for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(raw, va):
            if i.mnemonic == "jmp" and "*4" in i.op_str and i.size == 7:
                at = struct.unpack_from("<I", raw, i.address - va + 3)[0]
                break
        if at is None:
            continue
        seen += 1
        assert va < at < va + size and at % 4 == 0, hex(va)
        assert va <= struct.unpack_from("<I", raw, at - va)[0] < va + size, hex(va)      # its first entry points into the function
    assert seen >= 80


@needs_pc
@needs_registry
def test_in_the_game_no_constant_block_copy_or_fill_is_below_the_cut_off():
    copies = fills = 0
    for va, (_, _, _, ins, _) in matched().items():
        for n, x in enumerate(ins):
            if not x.startswith(("rep movsd", "rep stosd")):
                continue
            count = None                                   # the nearest thing above that sets ecx: a constant, or not
            for y in reversed(ins[max(0, n - 8):n]):
                m = re.match(r"mov ecx, (0x[0-9a-f]+|\d+)$", y)
                if m:
                    count = int(m.group(1), 0)
                if m or re.match(r"(mov|lea|shr|and|sub|add|imul|shl|pop|xor|or) ecx\b", y):
                    break
            if count is None:
                continue
            tail = [y.split()[0] for y in ins[n + 1:n + 6] if y.split()[0] in ("movsw", "movsb", "stosw", "stosb")]
            if x.startswith("rep movsd"):
                copies += 1
                assert count * 4 + 2 * ("movsw" in tail) + ("movsb" in tail) >= 23, hex(va)     # 24 bytes and less are moves
                assert count >= 5, hex(va)
            else:
                fills += 1
                assert count >= 9, hex(va)                                                      # ten stores and fewer are stores
    assert copies >= 150 and fills >= 30


@needs_pc
@needs_registry
def test_in_the_game_inc_and_dec_in_string_loops_and_switch_chains_tell_g6_from_g7():
    loops = chains = 0
    for va, (_, flags, code, ins, _) in matched().items():
        g7 = "/G7" in flags
        for i in range(len(ins) - 3):
            m = re.match(r"mov (\w)l, byte ptr \[(e\w\w)\]$", ins[i])
            if m and ins[i + 2] == f"test {m.group(1)}l, {m.group(1)}l" and ins[i + 3].startswith("jne") \
                    and ins[i + 1] in (f"inc {m.group(2)}", f"add {m.group(2)}, 1"):
                loops += 1
                assert ins[i + 1].startswith("add") == g7, hex(va)
        if re.search(r"\bswitch\s*\(", code):
            for i in range(1, len(ins) - 1):
                if re.match(r"(dec e\w\w|sub e\w\w, 1)$", ins[i]) and re.match(r"j(e|ne) ", ins[i + 1]) and re.match(r"j(e|ne) ", ins[i - 1]):
                    chains += 1
                    assert ins[i].startswith("sub") == g7, hex(va)
                    break
    assert loops >= 60 and chains >= 40


@needs_pc
@needs_registry
def test_in_the_game_sub_reg_0_before_a_je_is_always_a_switch():
    seen = 0
    for va, (_, _, code, ins, _) in matched().items():
        if any(re.match(r"sub e\w\w, 0$", ins[i]) and ins[i + 1].startswith("je") for i in range(len(ins) - 1)):
            seen += 1
            assert re.search(r"\bswitch\s*\(", code), hex(va)
    assert seen >= 20
