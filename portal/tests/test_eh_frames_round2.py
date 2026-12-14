"""Exception-frame facts of docs/COMPILER_NOTES.md settled in round 2 (aligned frames, frames over a page,
array new/delete). Checked by compiling; skipped without the compiler. If one fails, fix the notes."""
import pytest
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

import msvc_verify as MV
from conftest import needs_compiler

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
MD = Cs(CS_ARCH_X86, CS_MODE_32)
HEAD = "struct A { A(); A(int); ~A(); };\nvoid g(int);\nvoid gp(void*);\n"


def build(src, flags=G7):
    r = MV.compile_cpp(src, flags)
    assert r.ok, r.error
    return MV.CoffObject(r.obj)


def first(src, name="?F@", n=4):
    co = build(HEAD + src)
    fn = next(f for f in co.functions() if name in f.name and not f.name.startswith(("__", "$")))
    return [f"{i.mnemonic} {i.op_str}".strip() for i in MD.disasm(fn.code, 0)][:n]


def aligned(src):
    return "and esp, 0xfffffff8" in first(src)


def calls(src, name):
    co = build(HEAD + src)
    fn = next(f for f in co.functions() if name in f.name and not f.name.startswith(("__", "$")))
    return {co.symbols[si].name for _, si, _ in fn.relocs}


@needs_compiler
def test_an_eight_byte_object_used_often_aligns_the_frame():
    body = lambda n: "".join(f"s.add({i});" for i in range(n))
    cls = "struct S {{ S(int); ~S(); void add(int); int a[{}]; }};\n"
    assert aligned(cls.format(2) + "void F(int x) { S s(x); " + body(13) + " }")
    assert not aligned(cls.format(2) + "void F(int x) { S s(x); " + body(12) + " }")
    for words in (1, 3, 4):                      # 4, 12, 16 bytes: never, even at 40 calls
        assert not aligned(cls.format(words) + "void F(int x) { S s(x); " + body(40) + " }")


@needs_compiler
def test_a_zero_filled_local_array_aligns_the_frame():
    assert aligned("void F(int x) { A a(x); char buf[124] = {0}; gp(buf); }")
    assert not aligned("void F(int x) { A a(x); char buf[120] = {0}; gp(buf); }")
    assert aligned("void F(int x) { char buf[132] = {0}; gp(buf); }")
    assert not aligned("void F(int x) { char buf[128] = {0}; gp(buf); }")


@needs_compiler
def test_an_aligned_frame_starts_push_minus_one_whatever_the_first_block():
    src = "void F(int x) { char buf[8000]; for (int i = 0; i < x; i++) buf[i] = 0; A a(1); gp(buf); }"
    assert first(src, n=5) == ["push ebp", "mov ebp, esp", "and esp, 0xfffffff8", "push -1", "push 0"]


@needs_compiler
def test_a_frame_over_a_page_without_alignment_starts_with_fs():
    for src in ("void F(int x) { char buf[8000]; volatile int v = x; A a(1); gp(buf); }",
                "void F(int x) { char buf[8000]; if (x) { A a(1); gp(buf); } }"):
        assert first(src, n=2) == ["mov eax, dword ptr fs:[0]", "push -1"]


@needs_compiler
def test_array_new_and_delete_call_the_plain_operators_without_new_header():
    src = "A* mk(int n) { return new A[n]; }\nvoid del(A* p) { delete[] p; }\n"
    assert "??2@YAPAXI@Z" in calls(src, "?mk@") and "??_L@YGXPAXIHP6EX0@Z1@Z" in calls(src, "?mk@")
    assert "??3@YAXPAX@Z" in calls(src, "?del@") and "??_M@YGXPAXIHP6EX0@Z@Z" in calls(src, "?del@")
    decl = "void* operator new[](unsigned int);\nvoid operator delete[](void*);\n"
    assert "??_U@YAPAXI@Z" in calls(decl + src, "?mk@")
    assert "??_V@YAXPAX@Z" in calls(decl + src, "?del@")
