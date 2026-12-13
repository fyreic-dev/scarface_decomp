"""The exception-frame facts of docs/COMPILER_NOTES.md ("PC build: reading an exception frame"), checked by compiling.

One test per rule. They need the real compiler (cl.exe 13.10.3052) and are skipped without it. If one fails,
the notes are wrong for this compiler: fix the notes, not the test.

The helpers read three things out of a compiled function:
  * its instructions (`lines`),
  * its events in order (`events`): 'S=0' for a dword store to the state slot, 'S=1b' for a byte store,
    the callee's short name for a call, 'vtable(X)' for a vtable store,
  * its unwind table (`table`): per state, the state it goes back to and what the clean-up code does.
"""
import re
import struct
import pytest
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

import msvc_verify as MV
from conftest import needs_compiler

G7 = "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
G6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
MD = Cs(CS_ARCH_X86, CS_MODE_32)
BOTH = pytest.mark.parametrize("flags", [G6, G7], ids=["G6", "G7"])

_BUILT = {}


def build(src: str, flags: str = G7):
    key = (src, flags)
    if key not in _BUILT:
        r = MV.compile_cpp(src, flags)
        assert r.ok, r.error
        _BUILT[key] = MV.CoffObject(r.obj)
    return _BUILT[key]


def function(co, name: str):
    return next(f for f in co.functions() if name in f.name and not f.name.startswith(("__", "$")))


def lines(src: str, name: str, flags: str = G7) -> list:
    """One function's instructions as 'mnemonic operands'."""
    fn = function(build(src, flags), name)
    return [f"{i.mnemonic} {i.op_str}".strip() for i in MD.disasm(fn.code, 0)]


# ---- what a callee takes off the stack, from its decorated name -------------------------------------
_PRIM = {"C": 4, "D": 4, "E": 4, "F": 4, "G": 4, "H": 4, "I": 4, "J": 4, "K": 4, "M": 4, "N": 8, "O": 8}


def _skip_name(s, i):
    while s[i] != "@":
        i = i + 1 if s[i].isdigit() else s.index("@", i) + 1
    return i + 1


def _type(s, i, sizes, seen):
    c = s[i]
    if c.isdigit():
        return seen[int(c)], i + 1
    start = i
    if c == "_":
        n, i = (8 if s[i + 1] in "JK" else 4), i + 2
    elif c in _PRIM:
        n, i = _PRIM[c], i + 1
    elif c in "PQRSA":
        if s[i + 1] == "6":                              # pointer to function: calling convention, result, arguments
            j = i + 3
            j = j + 1 if s[j] == "X" else _type(s, j, sizes, seen)[1]
            while s[j] not in "@Z":
                if s[j] == "X":
                    j += 1
                    break
                j = _type(s, j, sizes, seen)[1]
            j += 1 if s[j] == "@" else 0
            seen.append(4)
            return 4, j + 1
        i = i + 3 if s[i + 2] == "X" else _type(s, i + 2, sizes, [])[1]
        n = 4
    elif c in "VUT":
        j = _skip_name(s, i + 1)
        n, i = (sizes.get(s[i + 1:j].split("@")[0], 4) + 3) & ~3, j
    else:
        raise ValueError(s[i:i + 6])
    if i - start > 1:
        seen.append(n)
    return n, i


def callee_pop(name: str, sizes: dict):
    """Bytes the function with this decorated name takes off the stack itself; None when not known."""
    if name.startswith("__imp_"):
        name = name[6:]
    if not name.startswith("?"):
        m = re.match(r"_\w+@(\d+)$", name)
        return int(m.group(1)) if m else 0
    try:
        i = _skip_name(name, (4 if name[2] == "_" else 3) if name.startswith("??") else 1)
        kind = name[i]
        i += 1 if kind in "YSKC" else 2
        cc = name[i]
        i += 1
        seen, hidden, total = [], 0, 0
        if name[i] == "@":
            i += 1
        elif name[i] == "?":
            i = _type(name, i + 2, sizes, seen)[1]
            hidden = 4
        else:
            hidden = 4 if name[i] in "VU" else 0
            i = i + 1 if name[i] == "X" else _type(name, i, sizes, seen)[1]
        while name[i] not in "@Z":
            if name[i] == "X":
                break
            n, i = _type(name, i, sizes, seen)
            total += n
        return 0 if cc == "A" else total + hidden if cc in "EG" else None
    except (ValueError, IndexError):
        return None


def short(n: str) -> str:
    """??0A@@QAE@XZ -> A::A, ??1A@@QAE@XZ -> A::~A, ?g@@YAXXZ -> g"""
    table = (("??0", "{0}::{0}"), ("??1", "{0}::~{0}"), ("??_7", "vtable({0})"))
    for head, form in table:
        if n.startswith(head):
            return form.format(n[len(head):].split("@")[0])
    for head, word in (("??2", "operator new"), ("??3", "operator delete"), ("??_L", "vector constructor iterator"),
                       ("??_M", "vector destructor iterator")):
        if n.startswith(head):
            return word
    return "::".join(n[1:].split("@@")[0].split("@")[::-1]) if n.startswith("?") else n.lstrip("_")


def events(src: str, name: str, flags: str = G7, sizes: dict = None) -> list:
    """The function as a list: state stores ('S=0' a dword, 'S=1b' a byte), calls by short name, vtable stores,
    'ret'. The state slot is the dword the prologue's `push -1` made; esp is followed to find it."""
    co = build(src, flags)
    fn = function(co, name)
    rel = {o: co.symbols[si].name for (o, si, _t) in fn.relocs}
    depth, pend, out, at_label, after_jump, linked, zero = None, 0, [], {}, False, False, {}
    ins = list(MD.disasm(fn.code, 0))
    for k, i in enumerate(ins):
        m, o = i.mnemonic, i.op_str
        names = [rel[x] for x in range(i.address, i.address + i.size) if x in rel]
        if depth is None:
            depth = 0 if (m, o) == ("push", "-1") else None
            continue
        if after_jump and i.address in at_label:
            depth = at_label[i.address]
        after_jump = m in ("ret", "jmp")
        store = re.match(r"mov (dword|byte) ptr \[(?:esp(?: \+ (\w+))?|ebp - 4)\], (-?\w+)$", f"{m} {o}")
        value = None
        if store and ("ebp - 4" in o or int(store.group(2) or "0", 0) == depth):
            src_op = store.group(3)
            if re.match(r"-?(0x)?[0-9a-f]+$", src_op) and not re.match(r"[a-d][lh]$", src_op):
                value = int(src_op, 0)
            else:                                            # a register that holds 0 or -1 (xor r, r / or r, -1)
                value = zero.get({"al": "eax", "bl": "ebx", "cl": "ecx", "dl": "edx"}.get(src_op, src_op))
        if value is not None:
            out.append("S=%d%s" % (value - (1 << 32) if value >= 0x80000000 else value, "b" if store.group(1) == "byte" else ""))
        elif m == "call":
            out.append(short(names[0]) if names else "call " + o.replace("dword ptr ", ""))
        elif names and names[0].startswith("??_7"):
            out.append(short(names[0]))
        elif m == "ret":
            out.append("ret")
        if "fs:[0], esp" in o:
            pend, linked = 0, True
        first = o.split(",")[0]
        if m == "xor" and o == f"{first}, {first}":
            zero[first] = 0
        elif m == "or" and o == f"{first}, 0xffffffff":
            zero[first] = -1
        elif m == "call":
            for r in ("eax", "ecx", "edx"):
                zero.pop(r, None)
        elif m not in ("push", "cmp", "test") and not m.startswith("j"):
            zero.pop({"al": "eax", "bl": "ebx", "cl": "ecx", "dl": "edx"}.get(first, first), None)
            if m == "pop":
                zero.pop(o, None)
        if m == "push":
            depth += 4
            if not (o == "ecx" and "fs:[0], esp" in ins[k - 1].op_str):
                pend += 4
        elif m == "pop":
            depth -= 4
        elif m in ("sub", "add") and o.startswith("esp, "):
            depth += int(o[5:], 0) * (1 if m == "sub" else -1)
            pend = 0 if m == "add" else pend
        elif m == "call":
            n = callee_pop(names[0], sizes or {}) if names else None
            if n is None:
                n = 0 if ins[k + 1].op_str.startswith("esp, ") and ins[k + 1].mnemonic == "add" else pend
            depth, pend = depth - n, 0
        elif m.startswith("j") and o.startswith("0x"):
            at_label.setdefault(int(o, 16), depth)
    return out


def states(src: str, name: str, flags: str = G7, sizes: dict = None) -> list:
    return [e for e in events(src, name, flags, sizes) if e.startswith("S=")]


def frame(src: str, name: str, flags: str = G7):
    """None without a frame, else {'table': [(back to, clean-up text)], 'offsets': [where each funclet is],
    'try': [(low, high, catch high, [handler symbol, ..])], 'handler': symbol, 'object': the COFF object}."""
    co = build(src, flags)
    fn = function(co, name)
    h = next((co.symbols[si] for (_o, si, _t) in fn.relocs if co.symbols[si].name.startswith("__ehhandler$")), None)
    if h is None:
        return None
    hsec = co.sections[h.section - 1]
    rel = lambda sec: {o: si for (o, si, _t) in sec.relocs}
    info = co.symbols[rel(hsec)[h.value + 1]]
    isec = co.sections[info.section - 1]
    ioff = info.value + struct.unpack_from("<I", hsec.data, h.value + 1)[0]
    _magic, nstates, pmap, ntry, ptry = struct.unpack_from("<5I", isec.data, ioff)
    out = {"table": [], "offsets": [], "try": [], "handler": h, "object": co, "info": (info.section, ioff)}
    if nstates:
        usym = co.symbols[rel(isec)[ioff + 8]]
        usec = co.sections[usym.section - 1]
        out["map"] = (usym.section, usym.value + pmap)
        for k in range(nstates):
            at = usym.value + pmap + 8 * k
            to, act = struct.unpack_from("<iI", usec.data, at)
            if at + 4 not in rel(usec):
                out["table"].append((to, None))
                out["offsets"].append(None)
                continue
            a = co.symbols[rel(usec)[at + 4]]
            asec = co.sections[a.section - 1]
            arel = {o: co.symbols[si].name for (o, si, _t) in asec.relocs}
            text = []
            for i in MD.disasm(asec.data[a.value + act:a.value + act + 64], a.value + act):
                names = [arel[x] for x in range(i.address, i.address + i.size) if x in arel]
                if i.mnemonic in ("jmp", "call", "push") and names:
                    text.append(f"{i.mnemonic} {short(names[0])}")
                elif names:
                    text.append(f"{i.mnemonic} {i.op_str}".replace("[0]", "[guard]"))
                else:
                    text.append(f"{i.mnemonic} {i.op_str}".strip())
                if i.mnemonic in ("jmp", "ret"):
                    break
            out["table"].append((to, " ; ".join(text)))
            out["offsets"].append((a.section, a.value + act))
    if ntry:
        tsym = co.symbols[rel(isec)[ioff + 16]]
        tsec = co.sections[tsym.section - 1]
        for k in range(ntry):
            at = tsym.value + ptry + 20 * k
            lo, hi, catch_hi, ncatch, pcatch = struct.unpack_from("<iiiII", tsec.data, at)
            csym = co.symbols[rel(tsec)[at + 16]]
            csec = co.sections[csym.section - 1]
            handlers = [co.symbols[rel(csec)[csym.value + pcatch + 16 * c + 12]] for c in range(ncatch)]
            out["try"].append((lo, hi, catch_hi, handlers))
    return out


def table(src: str, name: str, flags: str = G7):
    fr = frame(src, name, flags)
    return None if fr is None else fr["table"]


H = '''
void g(); void h(int); int k(int); extern int G;
struct A   { A(); A(int); ~A(); int v; };                 // constructor and destructor are real functions
struct A8  { A8(); ~A8(); int v[2]; };                    // the same, eight bytes
struct B   { B(); B(int); ~B(); int v; };
struct T   { T(int); T(const T&); ~T(); int v; };         // has a copy constructor
T mk(int); void useT(const T&); void byval(T); int val(const T&);
'''
LINK = ["push eax", "mov dword ptr fs:[0], esp"]


# ---------------------------------------------------------------------------------------------------
# the set-up and the way out
# ---------------------------------------------------------------------------------------------------
@needs_compiler
@BOTH
def test_four_bytes_of_locals_are_push_ecx_and_push_minus_one_comes_first(flags):
    for src, name in (("void __cdecl f() { A a; g(); }", "?f@@"),
                      ("void __cdecl f() { if (G == 0) { A a; g(); } G++; }", "?f@@"),       # nothing built before the branch
                      ("struct M { int x; void m(); }; void M::m() { A a; h(x); }", "?m@M"),
                      ("struct M { M(); A a; }; M::M() { g(); }", "??0M@@"),
                      ("struct M { ~M(); A a; }; M::~M() { g(); }", "??1M@@")):
        body = lines(H + src, name, flags)
        assert body[0] == "push -1" and body[2:5] == ["mov eax, dword ptr fs:[0]"] + LINK, body[:6]
        assert body[5] == "push ecx"


@needs_compiler
@BOTH
def test_with_sub_esp_the_first_block_decides_which_comes_first(flags):
    def first(src):
        body = lines(H + src, "?f@@", flags)
        assert "sub esp, 8" in body[:9]
        return body[0]
    # the first block (up to the first jump) writes the frame (here: a state store) -> push -1 first
    assert first("void __cdecl f() { A8 a; g(); }") == "push -1"
    assert first("void __cdecl f() { g(); A8 a; g(); }") == "push -1"
    assert first("void __cdecl f() { A8 a; if (k(1)) g(); G++; }") == "push -1"
    # it does not (the object is built behind a branch) -> mov eax, fs:[0] first
    assert first("void __cdecl f() { if (G == 0) { A8 a; g(); } G++; }") == "mov eax, dword ptr fs:[0]"
    assert first("void __cdecl f() { if (k(1)) { A8 a; g(); } G++; }") == "mov eax, dword ptr fs:[0]"
    assert first("void __cdecl f(int x) { if (x) { A8 a; g(); } G++; }") == "mov eax, dword ptr fs:[0]"


@needs_compiler
@BOTH
def test_without_locals_mov_eax_fs_comes_first(flags):
    src = ("struct N { N(const char*); ~N(); int v; }; struct P { void set(const N&); };\n"
           "struct Q { char pad[0x30]; P p; void m(const char* a); };\nvoid Q::m(const char* a) { p.set(N(a)); }")
    body = lines(src, "?m@Q", flags)             # the temporary lives in the argument's place: no locals at all
    assert body[:4] == ["mov eax, dword ptr fs:[0]", "push -1", "push 0", "push eax"]
    assert body[4] == "mov eax, dword ptr [esp + 0x10]" and body[5] == "mov dword ptr fs:[0], esp"   # the next load slips in
    assert not [x for x in body if x.startswith("sub esp")] and body[6] != "push ecx"
    assert body[-2:] == ["add esp, 0xc", "ret 4"]


@needs_compiler
@BOTH
def test_the_exit_loads_unlinks_and_drops_locals_plus_twelve(flags):
    for decl, drop in (("A a;", "0x10"), ("A8 a;", "0x14"), ("A a; A8 b;", "0x18")):
        body = lines(H + "void __cdecl f() { %s g(); }" % decl, "?f@@", flags)
        load = next(i for i, x in enumerate(body) if x.startswith("mov ecx, dword ptr [esp"))
        assert body[load + 1:] == ["mov dword ptr fs:[0], ecx", "add esp, " + drop, "ret"]
    saved = lines(H + "int __cdecl f(int x) { A a; h(x); h(x); return k(x); }", "?f@@", flags)
    tail = saved[next(i for i, x in enumerate(saved) if x.startswith("mov ecx, dword ptr [esp")):]
    assert tail[0].startswith("mov ecx") and "pop esi" in tail and tail[-3:] == ["mov dword ptr fs:[0], ecx", "add esp, 0x10", "ret"]


# ---------------------------------------------------------------------------------------------------
# the state number
# ---------------------------------------------------------------------------------------------------
@needs_compiler
@BOTH
def test_states_count_up_in_source_order_and_come_back_down(flags):
    assert events(H + "void __cdecl f() { A a; g(); }", "?f@@", flags) == ["A::A", "S=0", "g", "S=-1", "A::~A", "ret"]
    three = H + "void __cdecl f() { A a; B b(1); A8 c; g(); }"
    assert events(three, "?f@@", flags) == ["A::A", "S=0", "B::B", "S=1b", "A8::A8", "S=2b", "g",
                                            "S=1b", "A8::~A8", "S=0b", "B::~B", "S=-1", "A::~A", "ret"]
    t = table(three, "?f@@", flags)
    assert [to for to, _ in t] == [-1, 0, 1]
    assert [c.split("jmp ")[1] for _, c in t] == ["A::~A", "B::~B", "A8::~A8"]
    assert all(c.startswith("lea ecx, [ebp - ") for _, c in t)            # a local: its address


@needs_compiler
def test_the_table_gives_the_nesting():
    def back(src):
        return [to for to, _ in table(H + src, "?f@@")]
    assert back("void __cdecl f() { A a; { B b(1); g(); } g(); }") == [-1, 0]                    # b inside a's life
    assert back("void __cdecl f() { { A a; g(); } { B b(1); g(); } }") == [-1, -1]               # two blocks side by side
    assert back("void __cdecl f() { A8 c; { A a; g(); } { B b(1); g(); } g(); }") == [-1, 0, 0]  # both inside c
    assert back("void __cdecl f(int x) { if (x) { A a; g(); } else { B b(1); g(); } }") == [-1, -1]
    assert back("void __cdecl f(int n) { A a; for (int i = 0; i < n; i++) { B b(i); g(); } g(); }") == [-1, 0]
    side = H + "void __cdecl f() { A8 c; { A a; g(); } { B b(1); g(); } g(); }"
    assert states(side, "?f@@") == ["S=0", "S=1b", "S=0b", "S=2b", "S=0b", "S=-1"]              # numbers are not used twice


@needs_compiler
def test_a_store_is_a_dword_when_the_slot_passes_through_minus_one_else_a_byte():
    assert states(H + "void __cdecl f() { A a; A b; A c; g(); }", "?f@@") == ["S=0", "S=1b", "S=2b", "S=1b", "S=0b", "S=-1"]
    # two blocks side by side at the top: each comes from -1 and goes back to it, so every store is a dword
    assert states(H + "void __cdecl f() { { A b; g(); } { A c; g(); } }", "?f@@") == ["S=0", "S=-1", "S=1", "S=-1"]
    # the same two inside an outer object: the slot never holds -1 between them, so bytes
    assert states(H + "void __cdecl f() { A a; { A b; g(); } { A c; g(); } g(); }", "?f@@") == \
        ["S=0", "S=1b", "S=0b", "S=2b", "S=0b", "S=-1"]
    # past 255 the store is a dword again
    many = H + "void __cdecl f() { A a; " + " ".join("useA(A(%d));" % i for i in range(257)) + " }"
    ev = states(many.replace("void g();", "void g(); struct A; void useA(const A&);"), "?f@@")
    assert "S=255b" in ev and "S=256" in ev and "S=257" in ev


@needs_compiler
def test_an_object_gets_a_state_only_if_something_can_throw_while_it_lives():
    assert frame(H + "void __cdecl f() { A a; }", "?f@@") is None                       # nothing between
    assert frame(H + "void __cdecl f() { A a; G = 1; }", "?f@@") is None
    assert frame(H + "void __cdecl f() { g(); A a; }", "?f@@") is None                  # the call is before it
    two = H + "void __cdecl f() { A a; A b; }"                                          # b's constructor can throw: a has a state, b none
    assert len(table(two, "?f@@")) == 1
    assert events(two, "?f@@") == ["A::A", "S=0", "A::A", "A::~A", "S=-1", "A::~A", "ret"]


@needs_compiler
@BOTH
def test_what_cannot_throw_gives_no_frame(flags):
    pre = H + ('void gn() throw(); __declspec(nothrow) void gd(); extern "C" void gc();\n'
               'extern "C" double sqrt(double); extern float F;\n'
               'struct IE { IE() { v = 0; } ~IE() {} int v; };\n')
    for body in ("A a; gn();",                       # callee declared throw()
                 "A a; gd();",                       # __declspec(nothrow)
                 "A a; gc();",                       # extern "C"
                 "A a; F = (float)sqrt(F);",
                 "A a; G = G / 3; F = F * 2.0f;",    # arithmetic never counts
                 "IE e; g(); h(e.v);"):              # an empty inline destructor: nothing to do
        assert frame(pre + "void __cdecl f() { %s }" % body, "?f@@", flags) is None, body
    assert frame(pre + "void __cdecl f() throw() { A a; g(); }", "?f@@", flags) is None      # the function itself is throw()
    assert frame(pre + "void __cdecl f() { A a; g(); }", "?f@@", flags) is not None


@needs_compiler
def test_a_call_through_a_pointer_always_counts_as_throwing():
    pre = H + 'struct V { virtual void m(); virtual void n() throw(); }; extern "C" { typedef void (*CFN)(); }\n'
    for src in ("void __cdecl f(V* v) { A a; v->m(); }", "void __cdecl f(V* v) { A a; v->n(); }",
                "void __cdecl f(void (*p)()) { A a; p(); }", "void __cdecl f(CFN p) { A a; p(); }"):
        assert states(pre + src, "?f@@") == ["S=0", "S=-1"], src


@needs_compiler
def test_the_store_before_a_destructor_that_cannot_throw_is_left_out():
    pre = H + ("struct Ad { Ad(); ~Ad() throw(); int v; };\n"
               "struct ID { ID() { v = 0; } ~ID() { G = v; } int v; };\n"
               "struct IC { IC() { v = 0; } ~IC() { h(v); } int v; };\n")
    assert events(pre + "void __cdecl f() { Ad a; g(); }", "?f@@") == ["Ad::Ad", "S=0", "g", "Ad::~Ad", "ret"]
    assert events(pre + "void __cdecl f() { ID a; g(); }", "?f@@") == ["S=0", "g", "ret"]          # destructor expanded: one store to G
    assert events(pre + "void __cdecl f() { IC a; g(); }", "?f@@") == ["S=0", "g", "S=-1", "h", "ret"]   # its call can throw
    assert table(pre + "void __cdecl f() { IC a; g(); }", "?f@@")[0][1].endswith("jmp IC::~IC")     # the funclet calls the real copy


@needs_compiler
def test_a_state_store_nothing_can_see_is_removed():
    pre = H + "struct I { I() { v = 0; } ~I(); int v; };\n"
    assert states(pre + "void __cdecl f() { I a; I b; g(); }", "?f@@") == ["S=0", "S=1b", "S=0b", "S=-1"]
    # three in a row: the byte store of 1 is overwritten by the byte store of 2 and is gone; three states stay in the table
    assert states(pre + "void __cdecl f() { I a; I b; I c; g(); }", "?f@@") == ["S=0", "S=2b", "S=1b", "S=0b", "S=-1"]
    assert len(table(pre + "void __cdecl f() { I a; I b; I c; g(); }", "?f@@")) == 3


# ---------------------------------------------------------------------------------------------------
# constructors and destructors
# ---------------------------------------------------------------------------------------------------
CD = H + ("struct Base { Base(); ~Base(); int b; };\n"
          "struct VBase { VBase(); virtual ~VBase(); virtual void m(); int b; };\n")


@needs_compiler
@BOTH
def test_a_constructor_numbers_bases_then_members_in_declaration_order(flags):
    src = CD + "struct X : Base { X(); A a; B b; };\nX::X() { g(); }"
    assert events(src, "??0X@@", flags) == ["Base::Base", "S=0", "A::A", "S=1b", "B::B", "S=2b", "g", "ret"]   # never back to -1
    assert table(src, "??0X@@", flags) == [(-1, "mov ecx, dword ptr [ebp - 0x10] ; jmp Base::~Base"),
                                           (0, "mov ecx, dword ptr [ebp - 0x10] ; add ecx, 4 ; jmp A::~A"),
                                           (1, "mov ecx, dword ptr [ebp - 0x10] ; add ecx, 8 ; jmp B::~B")]
    # the initialiser list's order changes nothing: members are built as they are declared
    lst = CD + "struct X { X(); A a; B b; };\nX::X() : b(2), a(1) { g(); }"
    assert events(lst, "??0X@@", flags) == ["A::A", "S=0", "B::B", "S=1b", "g", "ret"]
    body = lines(src, "??0X@@", flags)
    assert body[5:8] == ["push ecx", "push esi", "mov esi, ecx"] and "mov dword ptr [esp + 4], esi" in body[8:11]   # `this` kept for the funclets


@needs_compiler
def test_the_last_part_of_a_constructor_has_no_state_when_the_body_cannot_throw():
    assert frame(CD + "struct X { X(); int x; A a; };\nX::X() {}", "??0X@@") is None
    assert frame(CD + "struct X : Base { X(); int x; };\nX::X() {}", "??0X@@") is None
    two = CD + "struct X { X(); A a; B b; };\nX::X() {}"
    assert events(two, "??0X@@") == ["A::A", "S=0", "B::B", "ret"] and len(table(two, "??0X@@")) == 1
    assert len(table(CD + "struct X { X(); A a; B b; };\nX::X() { g(); }", "??0X@@")) == 2


@needs_compiler
def test_the_vtable_store_comes_after_the_base_and_before_the_members():
    src = CD + "struct X : VBase { X(); virtual void m(); A a; B b; };\nX::X() { g(); }"
    assert events(src, "??0X@@") == ["VBase::VBase", "S=0", "vtable(X)", "A::A", "S=1b", "B::B", "S=2b", "g", "ret"]
    alone = CD + "struct X { X(); virtual void m(); A a; };\nX::X() { g(); }"
    assert events(alone, "??0X@@") == ["vtable(X)", "A::A", "S=0", "g", "ret"]


@needs_compiler
def test_initialiser_list_stores_sit_between_the_member_constructors_and_body_stores_after_them():
    cls = CD + "struct X { X(int); int x; A a; int y; B b; int z; };\n"

    def order(src):
        out = []
        for x in lines(cls + src, "??0X@@"):
            m = re.match(r"mov dword ptr \[esi(?: \+ (\w+))?\], (\d)$", x)
            if m:
                out.append("xyz"[int(m.group(2)) - 1])
            elif x.startswith("call"):
                out.append("call")
        return out
    assert order("X::X(int q) : x(1), a(q), y(2), b(q), z(3) { g(); }") == ["x", "call", "y", "call", "z", "call"]
    assert order("X::X(int q) : a(q), b(q) { x = 1; y = 2; z = 3; g(); }") == ["call", "call", "x", "y", "z", "call"]


@needs_compiler
@BOTH
def test_a_destructor_starts_at_the_top_state_and_counts_down(flags):
    src = CD + "struct X : VBase { ~X(); virtual void m(); A a; B b; };\nX::~X() { g(); }"
    assert events(src, "??1X@@", flags) == ["vtable(X)", "S=2", "g", "S=1b", "B::~B", "S=0b", "A::~A", "S=-1", "VBase::~VBase", "ret"]
    assert [to for to, _ in table(src, "??1X@@", flags)] == [-1, 0, 1]
    # an empty body: the member destroyed first needs no state, so one state fewer
    empty = CD + "struct X { ~X(); A a; B b; };\nX::~X() {}"
    assert events(empty, "??1X@@", flags) == ["S=0", "B::~B", "S=-1", "A::~A", "ret"] and len(table(empty, "??1X@@", flags)) == 1
    assert frame(CD + "struct X { ~X(); int x; A a; };\nX::~X() {}", "??1X@@", flags) is None


# ---------------------------------------------------------------------------------------------------
# new, delete, arrays
# ---------------------------------------------------------------------------------------------------
NEW = H + ("struct An { An() throw(); ~An(); int v; };\nstruct I { I() { v = 0; } ~I(); int v; };\nstruct Heap;\n"
           "void* operator new(unsigned int, Heap*);\nvoid* operator new(unsigned int, int tag);\n"
           "void operator delete(void*, int tag);\n")


@needs_compiler
@BOTH
def test_new_sets_its_state_at_the_null_test_and_the_funclet_frees_the_memory(flags):
    src = NEW + "void __cdecl f() { A* p = new A(1); h(1); h((int)p); }"
    assert events(src, "?f@@", flags) == ["operator new", "S=0", "A::A", "S=-1", "h", "h", "ret"]
    assert table(src, "?f@@", flags) == [(-1, "mov eax, dword ptr [ebp - 0x10] ; push eax ; call operator delete ; pop ecx ; ret")]
    body = lines(src, "?f@@", flags)
    call = next(i for i, x in enumerate(body) if x.startswith("call"))
    je = next(i for i, x in enumerate(body) if x.startswith("je"))
    between = body[call + 1:je]                    # the pointer is kept for the funclet, tested, and the state is set
    assert "mov dword ptr [esp + 4], eax" in between and [x for x in between if x.startswith(("test eax", "cmp eax"))]
    assert between[-1].startswith("mov dword ptr [esp + 0x10], ")                           # the state store, last before the jump
    # returned at once: the state is not set back
    assert states(NEW + "A* __cdecl f() { return new A(3); }", "?f@@", flags) == ["S=0"]
    # after a local it is one more state inside the local's
    after = NEW + "void __cdecl f() { A a; A* p = new A(1); h((int)p); }"
    assert states(after, "?f@@", flags) == ["S=0", "S=1b", "S=0b", "S=-1"] and [to for to, _ in table(after, "?f@@", flags)] == [-1, 0]


@needs_compiler
def test_new_without_a_frame():
    assert frame(NEW + "An* __cdecl f() { return new An; }", "?f@@") is None                  # constructor declared throw()
    assert frame(NEW + "I* __cdecl f() { return new I; }", "?f@@") is None                    # inline constructor without calls
    assert frame(NEW + "A* __cdecl f(Heap* hp) { return new (hp) A(3); }", "?f@@") is None    # placement new with no matching delete
    assert frame(NEW + "void __cdecl f(A* p) { delete p; }", "?f@@") is None
    placed = table(NEW + "A* __cdecl f() { return new (7) A(3); }", "?f@@")                   # a matching delete(void*, int): a frame
    assert placed == [(-1, "push 7 ; mov eax, dword ptr [ebp - 0x10] ; push eax ; call operator delete ; add esp, 8 ; ret")]


@needs_compiler
def test_arrays_go_through_the_vector_iterators():
    local = H + "void __cdecl f() { A a[3]; g(); }"
    assert events(local, "?f@@") == ["vector constructor iterator", "S=0", "g", "S=-1", "vector destructor iterator", "ret"]
    assert table(local, "?f@@")[0][1].startswith("push A::~A ; push 3 ; push 4 ; lea eax, [ebp - ")
    fresh = H + "A* __cdecl f() { return new A[5]; }"
    assert events(fresh, "?f@@")[:3] == ["operator new", "S=0", "vector constructor iterator"]
    assert "call operator delete" in table(fresh, "?f@@")[0][1]


# ---------------------------------------------------------------------------------------------------
# temporaries, objects by value
# ---------------------------------------------------------------------------------------------------
@needs_compiler
def test_a_temporary_is_an_object_like_any_other():
    sizes = {"T": 4}
    assert events(H + "void __cdecl f() { useT(T(1)); g(); }", "?f@@", G7, sizes) == ["T::T", "S=0", "useT", "S=-1", "T::~T", "g", "ret"]
    assert events(H + "void __cdecl f() { useT(mk(1)); g(); }", "?f@@", G7, sizes) == ["mk", "S=0", "useT", "S=-1", "T::~T", "g", "ret"]
    two = H + "void __cdecl f() { useT(T(1)); useT(T(2)); g(); }"                    # one statement each: side by side
    assert states(two, "?f@@", G7, sizes) == ["S=0", "S=-1", "S=1", "S=-1"] and [to for to, _ in table(two, "?f@@")] == [-1, -1]
    one = H + "void __cdecl f() { h(val(T(1)) + val(T(2))); g(); }"                  # one statement: the second inside the first
    assert [to for to, _ in table(one, "?f@@")] == [-1, 0]
    ref = H + "void __cdecl f() { const T& t = mk(1); g(); useT(t); }"               # bound to a reference: lives to the end
    assert events(ref, "?f@@", G7, sizes) == ["mk", "S=0", "g", "useT", "S=-1", "T::~T", "ret"]


@needs_compiler
def test_an_object_passed_by_value_is_the_callees_to_destroy():
    sizes = {"T": 4}
    assert frame(H + "void __cdecl f() { byval(T(1)); g(); }", "?f@@") is None        # built in the argument's place
    assert frame(H + "void __cdecl f() { byval(mk(1)); g(); }", "?f@@") is None
    copy = H + "void __cdecl f() { T t(1); byval(t); g(); }"                          # a copy of a local: only the local has a state
    assert events(copy, "?f@@", G7, sizes) == ["T::T", "S=0", "T::T", "byval", "g", "S=-1", "T::~T", "ret"]
    callee = H + "void __cdecl f(T t) { g(); h(t.v); }"                               # the callee: alive from the first instruction
    assert events(callee, "?f@@", G7, sizes) == ["S=0", "g", "h", "S=-1", "T::~T", "ret"]
    assert table(callee, "?f@@") == [(-1, "lea ecx, [ebp + 4] ; jmp T::~T")]


@needs_compiler
def test_a_returned_object_is_state_zero_behind_a_flag():
    sizes = {"T": 4}
    assert frame(H + "T __cdecl f() { g(); return T(1); }", "?f@@") is None            # built straight into the caller's place
    assert frame(H + "T __cdecl f() { g(); return mk(1); }", "?f@@") is None
    named = H + "T __cdecl f() { T t(1); g(); return t; }"
    assert events(named, "?f@@", G7, sizes) == ["T::T", "S=1", "g", "T::T", "S=0b", "T::~T", "ret"]     # first store is 1; leaves in state 0
    t = table(named, "?f@@")
    assert t[0] == (-1, "mov eax, dword ptr [ebp - 0x10] ; and eax, 1 ; je 0x20 ; and dword ptr [ebp - 0x10], 0xfffffffe ; "
                        "mov ecx, dword ptr [ebp + 4] ; jmp T::~T")
    assert t[1][0] == 0 and t[1][1].startswith("lea ecx, [ebp - ")


@needs_compiler
def test_a_temporary_that_may_not_exist_has_a_flag_in_its_funclet():
    src = H + "void __cdecl f(int x) { h(x ? val(T(1)) : 0); g(); }"
    clean = table(src, "?f@@")[0][1]
    assert re.match(r"mov eax, dword ptr \[ebp - 0x\w+\] ; and eax, 1 ; je 0x\w+ ; and dword ptr \[ebp - 0x\w+\], 0xfffffffe ; "
                    r"lea ecx, \[ebp [-+] \w+\] ; jmp T::~T$", clean)
    assert "T::~T" in events(src, "?f@@", G7, {"T": 4})


# ---------------------------------------------------------------------------------------------------
# try / catch (the game has none: 0 of its 2,737 frames)
# ---------------------------------------------------------------------------------------------------
@needs_compiler
def test_try_gives_an_ebp_frame_two_states_and_the_catch_code_behind_the_ret():
    src = H + "void __cdecl f() { A a; try { g(); } catch (...) { h(1); } g(); }"
    body = lines(src, "?f@@")
    assert body[:3] == ["push ebp", "mov ebp, esp", "push -1"] and "mov dword ptr [ebp - 0x10], esp" in body
    assert body[-3:] == ["mov esp, ebp", "pop ebp", "ret"] and "mov ecx, dword ptr [ebp - 0xc]" in body
    fr = frame(src, "?f@@")
    assert fr["table"][0][1].endswith("jmp A::~A") and fr["table"][1:] == [(0, None), (0, None)]    # the try and its catch: no funclet
    assert [(lo, hi, catch_hi) for lo, hi, catch_hi, _ in fr["try"]] == [(1, 1, 2)]
    assert states(src, "?f@@") == ["S=0", "S=1b", "S=0", "S=-1"]
    fn = function(fr["object"], "?f@@")
    handler = fr["try"][0][3][0]
    assert handler.section == fn.section and handler.value == fn.offset + fn.size                    # right behind the function's ret
    code = fr["object"].sections[fn.section - 1].data[handler.value:]
    tail = [f"{i.mnemonic} {i.op_str}".strip() for i in MD.disasm(code, 0)]
    assert tail[-2].startswith("mov eax, ") and tail[-1] == "ret"                                    # hands back where to go on


# ---------------------------------------------------------------------------------------------------
# the funclets and the tables
# ---------------------------------------------------------------------------------------------------
@needs_compiler
def test_funclets_then_the_handler_stub_and_the_map_then_the_record():
    fr = frame(H + "void __cdecl f() { A a; B b(1); g(); }", "?f@@")
    co = fr["object"]
    sec, first = fr["offsets"][0]
    assert co.sections[sec - 1].name == ".text$x" and fr["offsets"] == [(sec, 0), (sec, 8)]          # state order, eight bytes each
    assert (fr["handler"].section, fr["handler"].value) == (sec, 16)                                 # the stub right behind them
    stub = co.sections[sec - 1].data[16:26]
    assert stub[0] == 0xB8 and stub[5] == 0xE9 and len(co.sections[sec - 1].data) == 26              # mov eax, record ; jmp handler
    assert co.sections[fr["map"][0] - 1].name == ".xdata$x"
    assert fr["map"] == (fr["info"][0], 0) and fr["info"][1] == 16                                   # 8 bytes a state, then the record
    record = co.sections[fr["info"][0] - 1].data[16:]
    assert struct.unpack_from("<II", record) == (0x19930520, 2) and len(record) == 28


@needs_compiler
def test_states_follow_the_source_and_funclets_follow_the_code():
    src = H + ("void useA(const A&);\nvoid __cdecl f(int x) { switch (x) { case 10: useA(A(1)); break; "
               "case 200: useA(A(2)); break; case 3000: useA(A(3)); break; } }")
    assert [s for s in states(src, "?f@@") if s != "S=-1"] == ["S=2", "S=1", "S=0"]      # the compiler laid the last case out first
    fr = frame(src, "?f@@")
    assert [to for to, _ in fr["table"]] == [-1, -1, -1]
    assert [off for _, off in fr["offsets"]] == [16, 8, 0]                               # state 2's funclet is the first one


# ---------------------------------------------------------------------------------------------------
# function-local statics; /G6 against /G7
# ---------------------------------------------------------------------------------------------------
@needs_compiler
def test_a_function_local_static_has_a_state_and_its_funclet_tells_g6_from_g7():
    src = H + "A* __cdecl f() { static A s; return &s; }"
    assert events(src, "?f@@", G7) == ["S=0", "A::A", "atexit", "ret"] == events(src, "?f@@", G6)
    assert "and al, 0xfe" in table(src, "?f@@", G7)[0][1]                 # /G7 clears the guard's bit in a byte
    assert "and eax, 0xfffffffe" in table(src, "?f@@", G6)[0][1]          # /G6 in the whole word
    assert "test byte ptr [0], al" in lines(src, "?f@@", G7) and "test al, cl" in lines(src, "?f@@", G6)


@needs_compiler
def test_g6_and_g7_give_the_same_frame():
    for src, name in ((H + "void __cdecl f() { A a; B b(1); g(); }", "?f@@"),
                      (H + "void __cdecl f() { A a; { A b; g(); } useT(T(2)); g(); }", "?f@@"),
                      (CD + "struct X : VBase { X(); virtual void m(); A a; B b; };\nX::X() { g(); }", "??0X@@"),
                      (CD + "struct X : Base { ~X(); A a; };\nX::~X() { g(); }", "??1X@@"),
                      (NEW + "void __cdecl f() { A a; A* p = new A(1); h((int)p); }", "?f@@")):
        assert events(src, name, G6, {"T": 4}) == events(src, name, G7, {"T": 4})
        assert table(src, name, G6) == table(src, name, G7)
        assert lines(src, name, G6)[:6] == lines(src, name, G7)[:6]
