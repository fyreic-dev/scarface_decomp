"""The narrow relocation proofs of issue #420: data in the zero-filled tail of .data, the global allocation
operators at their two addresses each (reports/address_identities.json), and exact whole-body equality for
small functions without relocations. Each proof is tested with what it must still refuse."""
import hashlib
import json
import struct
from pathlib import Path

import pytest

import msvc_verify as MV
from conftest import FLAGS, ROOT, needs_compiler, needs_pc
from sf_binaries import Section

PC_SHA = "1c1dd03ff81592acfa43c45f461fbdc4818503c739cd2f127e0a61fe6a6969c6"
WRITE_DATA = 0xC0000040                  # initialized data, readable, writable
FAKE_SHA = "00" * 32

# --------------------------------------------------------------------------- #
# Made-up stand-ins
# --------------------------------------------------------------------------- #


class Sec:
    def __init__(self, chars, data=b"", size=0, relocs=()):
        self.chars, self.data, self.size, self.relocs = chars, data, size or len(data), list(relocs)


class Sym:
    def __init__(self, name, section, value=0, typ=0):
        self.name, self.section, self.value, self.type = name, section, value, typ


class Coff:
    def __init__(self, sections, symbols):
        self.sections = sections
        self.symbols = dict(enumerate(symbols))


BSS = MV.IMAGE_SCN_CNT_UNINITIALIZED_DATA | 0xC0000000


class TailImage:
    """A PE image whose .data holds raw bytes up to LO and is zero-filled by the loader up to HI."""
    kind = "pe"
    image_base = 0x00400000
    LO, HI = 0x00700400, 0x00701000

    def __init__(self, sha=FAKE_SHA, chars=WRITE_DATA, vsize=None, code=False, path="madeup.exe"):
        self.sha256 = sha
        self.path = Path(path)
        self.parts = {}
        self.data_section = Section(".data", 0x00700000, vsize if vsize is not None else self.HI - 0x00700000,
                                    0x1000, self.LO - 0x00700000, code, chars=chars)

    @property
    def sections(self):
        return [Section("made-up", va, len(d), 0, len(d), True) for va, d in self.parts.items()] + [self.data_section]

    def put(self, va, data):
        self.parts[va] = bytearray(data)

    def read(self, va, n):
        for start, data in self.parts.items():
            if start <= va and va + n <= start + len(data):
                return bytes(data[va - start:va - start + n])
        return None

    def section_of(self, va):
        return next((s for s in self.sections if s.va <= va < s.va + max(s.vsize, s.raw_size)), None)


@pytest.fixture
def fake_tail(monkeypatch):
    monkeypatch.setitem(MV.ZERO_FILL_TAILS, FAKE_SHA, (".data", TailImage.LO, TailImage.HI))


# --------------------------------------------------------------------------- #
# 1. The zero-filled tail of .data
# --------------------------------------------------------------------------- #


def test_the_zero_filled_tail_is_known_only_for_the_exact_file_and_section(fake_tail):
    assert MV.ZERO_FILL_TAILS[PC_SHA] == (".data", 0x007FCC00, 0x0085D7AC)
    assert MV.zero_fill_tail(TailImage()) == (TailImage.LO, TailImage.HI)
    assert MV.zero_fill_tail(TailImage(sha="11" * 32)) is None                       # another file
    assert MV.zero_fill_tail(TailImage(chars=0x40000040)) is None                    # not writable
    assert MV.zero_fill_tail(TailImage(chars=WRITE_DATA | MV.IMAGE_SCN_MEM_EXECUTE)) is None
    assert MV.zero_fill_tail(TailImage(code=True)) is None
    assert MV.zero_fill_tail(TailImage(vsize=TailImage.LO - 0x00700000)) is None     # nothing zero-filled
    assert MV.zero_fill_tail(TailImage(vsize=TailImage.HI - 0x00700000 - 0x10)) is None  # header disagrees
    assert MV.zero_fill_tail(None) is None


def test_an_uninitialized_allocation_takes_its_size_from_the_object_file():
    coff = Coff([Sec(BSS, size=40), Sec(WRITE_DATA, b"\0" * 8), Sec(BSS, size=8, relocs=[(0, 0, 6)]),
                 Sec(MV.IMAGE_SCN_CNT_CODE | BSS, size=4)],
                [Sym("_big", 1, 0), Sym("?g@@3HA", 1, 32), Sym("_last", 1, 36), Sym("_init", 2, 0),
                 Sym("_reloc", 3, 0), Sym("_code", 4, 0), Sym("_fn", 1, 0, typ=0x20)])
    s = coff.symbols
    assert [MV.uninitialized_size(coff, s[i]) for i in range(3)] == [32, 4, 4]
    assert MV.uninitialized_size(coff, s[3]) is None          # bytes in the file: the defined-data check's
    assert MV.uninitialized_size(coff, s[4]) is None          # relocations
    assert MV.uninitialized_size(coff, s[5]) is None          # code
    assert MV.uninitialized_size(coff, s[6]) is None          # a function symbol
    assert MV.uninitialized_size(coff, Sym("_x", 0)) is None  # only declared here


def test_zero_fill_ties_only_whole_spans_inside_the_tail_one_base_each(fake_tail):
    coff = Coff([Sec(BSS, size=12)], [Sym("_a", 1, 0), Sym("_b", 1, 8)])
    a, b = coff.symbols[0], coff.symbols[1]
    img = TailImage()
    lo, hi = TailImage.LO, TailImage.HI
    bases = {}
    assert MV.tie_zero_fill(bases, coff, a, img, lo + 0x10)[0] == "ok"
    assert MV.tie_zero_fill(bases, coff, a, img, lo + 0x10)[0] == "ok"
    assert MV.tie_zero_fill(bases, coff, a, img, lo + 0x20)[0] == "bad"        # one symbol, two bases
    assert MV.tie_zero_fill(bases, coff, b, img, lo + 0x14)[0] == "bad"        # overlaps _a's 8 bytes
    assert MV.tie_zero_fill(bases, coff, b, img, lo + 0x18)[0] == "ok"
    # the span must lie wholly in [raw end, virtual end)
    assert MV.tie_zero_fill({}, coff, a, img, lo - 4)[0] == "unverified"       # starts in the file's bytes
    assert MV.tie_zero_fill({}, coff, a, img, lo - 0x100)[0] == "unverified"
    assert MV.tie_zero_fill({}, coff, a, img, hi - 4)[0] == "unverified"       # runs past the end
    assert MV.tie_zero_fill({}, coff, b, img, hi - 4)[0] == "ok"
    assert MV.tie_zero_fill({}, coff, a, img, 0x00401000)[0] == "unverified"
    assert MV.tie_zero_fill({}, coff, a, TailImage(sha="11" * 32), lo)[0] == "unverified"   # another file
    assert MV.tie_zero_fill(None, coff, a, img, lo)[0] == "unverified"         # nobody keeps the bases


def test_the_exception_frame_shares_the_bases_of_the_function(fake_tail):
    """_tied (exception frames, helpers) ties uninitialized data by the same proof and the same bases."""
    coff = Coff([Sec(BSS, size=4)], [Sym("?$S1@?1??Other@@YAXXZ@4IA", 1, 0)])
    guard = coff.symbols[0]
    img = TailImage()
    bases = {}
    assert MV._tied(coff, guard, img, TailImage.LO, {}, {}, zero_fill=bases)[0] == "ok"
    assert MV._tied(coff, guard, img, TailImage.LO + 4, {}, {}, zero_fill=bases)[0] == "bad"
    assert MV._tied(coff, guard, img, TailImage.LO - 4, {}, {}, zero_fill={})[0] == "unverified"
    assert MV._tied(coff, guard, img, TailImage.LO, {}, {})[0] == "unverified"         # no shared bases


ZF_SRC = """
struct Class_00604000_and_00604100 { Class_00604000_and_00604100(); ~Class_00604000_and_00604100(); int m_Field00; };
static int s_count;
extern "C" int __cdecl Use(int v)
{
    static Class_00604000_and_00604100 s;
    s_count += v;
    return s.m_Field00 + s_count;
}
"""


def lay_out(src, match, externs, bss_at, flags=FLAGS):
    """Compile src and lay it out the way a linker would: code at 0x00500000 on, .bss sections from bss_at on
    (where TailImage's loader fills zeros, so no bytes are put there). (image, va, bytes, {symbol: address})."""
    cr = MV.compile_cpp(src, flags)
    assert cr.ok, cr.error
    coff = MV.CoffObject(cr.obj)
    fn, why = MV.select_function(coff.functions(), match)
    assert fn is not None, why
    where, at, zat = {}, 0x00500000, bss_at
    for sec in coff.sections:
        if sec.chars & MV.IMAGE_SCN_CNT_UNINITIALIZED_DATA:
            where[sec.index], zat = zat, zat + ((sec.size + 3) & ~3)
        else:
            where[sec.index], at = at, at + ((len(sec.data) + 0x1F) & ~0xF)
    address = {}
    for s in coff.symbols.values():
        if s.section > 0:
            address[s.index] = where[s.section] + s.value
        elif s.name in externs:
            address[s.index] = externs[s.name]
    image = TailImage()
    for sec in coff.sections:
        if sec.chars & MV.IMAGE_SCN_CNT_UNINITIALIZED_DATA:
            continue
        data = bytearray(sec.data)
        for off, si, typ in sec.relocs:
            if si in address and typ in (MV.REL_DIR32, MV.REL_REL32):
                value = address[si] + struct.unpack_from("<i", data, off)[0]
                if typ == MV.REL_REL32:
                    value -= where[sec.index] + off + 4
                struct.pack_into("<I", data, off, value & 0xFFFFFFFF)
        image.put(where[sec.index], data)
    va = where[fn.section] + fn.offset
    return image, va, image.read(va, fn.size), {s.name: address.get(s.index) for s in coff.symbols.values()}


ZF_EXTERNS = {"??0Class_00604000_and_00604100@@QAE@XZ": 0x00604000, "??1Class_00604000_and_00604100@@QAE@XZ": 0x00604100,
              "_atexit": 0x00604200}


@needs_compiler
def test_statics_in_the_zero_filled_tail_are_tied_in_the_function_and_its_helpers(fake_tail):
    """An extern "C" function's static (its name does not carry the function's compiled name, so it is not
    tied as a static local) and a file-scope static: both .bss, both tied by the zero-fill proof, in the
    function and in the atexit thunk that destroys the static (a helper, checked by same_checked_code_there)."""
    image, va, code, names = lay_out(ZF_SRC, "Use", ZF_EXTERNS, TailImage.LO + 0x40)
    r = MV.verify_submission(ZF_SRC, code, FLAGS, "Use", fn_va=va, image=image, known_names={"atexit": 0x00604200})
    assert r["ok"] and r["is_exact"] and r["reloc_unverified"] == 0 and not r["reloc_mismatch"], r
    assert MV.uninitialized_size(MV.CoffObject(MV.compile_cpp(ZF_SRC, FLAGS).obj),
                                 next(s for s in MV.CoffObject(MV.compile_cpp(ZF_SRC, FLAGS).obj).symbols.values()
                                      if s.name == "_s_count")) == 4

    # the same code with the statics in the file-backed part of .data, which may hold anything: not tied
    image, va, code, _ = lay_out(ZF_SRC, "Use", ZF_EXTERNS, TailImage.LO - 0x40)
    image.put(TailImage.LO - 0x40, b"\0" * 0x40)
    r = MV.verify_submission(ZF_SRC, code, FLAGS, "Use", fn_va=va, image=image, known_names={"atexit": 0x00604200})
    assert r["ok"] and r["reloc_unverified"] > 0

    # and in a file whose hash is not on record: not tied
    image, va, code, _ = lay_out(ZF_SRC, "Use", ZF_EXTERNS, TailImage.LO + 0x40)
    image.sha256 = "11" * 32
    r = MV.verify_submission(ZF_SRC, code, FLAGS, "Use", fn_va=va, image=image, known_names={"atexit": 0x00604200})
    assert r["ok"] and r["reloc_unverified"] > 0


@needs_compiler
def test_two_statics_the_original_keeps_in_one_place_are_not_a_match(fake_tail):
    src = """
static int s_a;
static int s_b;
extern "C" int __cdecl Use(int v) { s_a = v; s_b = v + 1; return s_a + s_b; }
"""
    image, va, code, names = lay_out(src, "Use", {}, TailImage.LO + 0x40)
    r = MV.verify_submission(src, code, FLAGS, "Use", fn_va=va, image=image, known_names={})
    assert r["ok"] and r["is_exact"] and r["reloc_unverified"] == 0, r
    # the original uses one address for both: they would overlap
    a, b = names["_s_a"], names["_s_b"]
    patched = code.replace(struct.pack("<I", b), struct.pack("<I", a))
    assert patched != code
    image.put(va, patched)
    r = MV.verify_submission(src, patched, FLAGS, "Use", fn_va=va, image=image, known_names={})
    assert r["ok"] and not r["is_exact"] and "overlap" in " ".join(r["reloc_mismatch"]), r


# --------------------------------------------------------------------------- #
# 2. operator new / delete at two addresses each
# --------------------------------------------------------------------------- #


class OpImage(TailImage):
    def __init__(self, path="Scarface.exe"):
        super().__init__(path=path)
        self.put(0x0043CE00, bytes.fromhex("8b44240450e846f5290050e880f5290083c408c3"))
        self.put(0x0043CE70, bytes.fromhex("8b44240485c0740989442404e99ff62900c3"))
        self.put(0x006E97D0, bytes.fromhex("e92b36d5ff"))
        self.put(0x006E9810, bytes.fromhex("e95b36d5ff"))


def test_the_identity_records_on_file_match_the_game():
    rows = json.loads((ROOT / "reports" / "address_identities.json").read_text(encoding="utf-8"))["identities"]
    got = {(r["decorated"], r["va"]) for r in rows}
    assert got == {("??2@YAPAXI@Z", "0x0043CE00"), ("??2@YAPAXI@Z", "0x006E97D0"), ("??3@YAXPAX@Z", "0x0043CE70"),
                   ("??3@YAXPAX@Z", "0x006E9810"), ("??_V@YAXPAX@Z", "0x0043CE70")}
    img = OpImage()
    for r in rows:
        assert hashlib.sha256(img.read(int(r["va"], 16), r["size"])).hexdigest() == r["sha256"]
    names = json.loads((ROOT / "reports" / "names.json").read_text(encoding="utf-8"))["names"]
    assert names["pc:0x006E9810"]["name"] == "content::LoadRequest::~LoadRequest"    # not renamed


def test_operator_new_and_delete_tie_at_each_recorded_address_only():
    img = OpImage()
    for name, va in (("??2@YAPAXI@Z", 0x0043CE00), ("??2@YAPAXI@Z", 0x006E97D0), ("??3@YAXPAX@Z", 0x0043CE70),
                     ("??3@YAXPAX@Z", 0x006E9810), ("??_V@YAXPAX@Z", 0x0043CE70)):
        assert MV.identity_vouches(name, img, va), (name, hex(va))
    assert not MV.identity_vouches("??2@YAPAXI@Z", img, 0x0043CE70)          # another recorded address
    assert not MV.identity_vouches("??2@YAPAXI@Z", img, 0x006E97D4)          # a wrong address
    assert not MV.identity_vouches("??_V@YAXPAX@Z", img, 0x006E9810)         # recorded for 0x0043CE70 only
    assert not MV.identity_vouches("??2@YAPAXIH@Z", img, 0x0043CE00)         # another overload
    assert not MV.identity_vouches("??_U@YAPAXI@Z", img, 0x0043CE00)         # not on record
    assert not MV.identity_vouches("??2@YAPAXI@Z", OpImage("other.exe"), 0x006E97D0)   # another game file
    img.put(0x006E97D0, bytes.fromhex("e92b36d5fe"))                         # other bytes there: the hash fails
    assert not MV.identity_vouches("??2@YAPAXI@Z", img, 0x006E97D0)


def test_identity_records_reach_the_exception_frame_rules():
    img = OpImage()
    delete = Sym("??3@YAXPAX@Z", 0)
    names = {"OperatorDelete": 0x0043CE70, "OperatorNew": 0x0043CE00}
    assert MV._tied(None, delete, img, 0x006E9810, {}, names)[0] == "ok"
    assert MV._tied(None, delete, img, 0x0043CE70, {}, names)[0] == "ok"
    assert MV._tied(None, delete, img, 0x0043CE00, {}, names)[0] == "bad"     # not recorded: OperatorDelete says no
    assert MV._tied(None, delete, None, 0x006E9810, {}, names)[0] == "bad"    # no file to check the record in


NEW_SRC = """
struct Object { virtual void vfunc_00(); int sub_006EAA70(int, int, int, int); void sub_006EB4E0(int); };
struct Unk_006EAC10 { int unk00; };
void __cdecl sub_006EAC10(Unk_006EAC10* arg0, int arg1, int arg2, int arg3, int arg4)
{
    int result = (int)operator new(68);
    if (result) {
        result = ((Object*)result)->sub_006EAA70(arg1, arg2, arg3, arg4);
    } else {
        result = 0;
    }
    arg0->unk00 = result;
    ((Object*)result)->vfunc_00();
    if (arg2) {
        result = arg0->unk00;
        ((Object*)arg2)->sub_006EB4E0(result);
    }
}
"""


@needs_compiler
@needs_pc
def test_a_call_to_the_engine_libraries_operator_new_matches_in_the_game():
    """0x006EAC10 calls operator new at 0x006E97D0 (the libraries' entry, `jmp 0x0043CE00`)."""
    from sf_binaries import BinaryImage
    import names as NAMES
    img = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    known = NAMES.addresses(NAMES.load(ROOT / "reports" / "names.json"), "pc")
    target = img.read(0x006EAC10, 76)
    r = MV.verify_submission(NEW_SRC, target, FLAGS, "sub_006EAC10", fn_va=0x006EAC10, image=img, known_names=known)
    assert r["ok"] and r["is_exact"] and r["reloc_unverified"] == 0 and not r["reloc_mismatch"], r
    # the same source against a function that calls operator new somewhere else is not a match
    moved = bytearray(target)
    at = target.index(b"\xE8")                                                # the first call: operator new
    struct.pack_into("<i", moved, at + 1, struct.unpack_from("<i", target, at + 1)[0] + 0x10)
    r = MV.verify_submission(NEW_SRC, bytes(moved), FLAGS, "sub_006EAC10", fn_va=0x006EAC10, image=img, known_names=known)
    assert r["ok"] and not r["is_exact"]


# --------------------------------------------------------------------------- #
# 3. Exact whole-body equality below 8 bytes
# --------------------------------------------------------------------------- #

CODE_COMDAT = MV.IMAGE_SCN_CNT_CODE | MV.IMAGE_SCN_LNK_COMDAT
DTOR = bytes.fromhex("8b098b01ff6004")                    # mov ecx,[ecx]; mov eax,[ecx]; jmp [eax+4]


def small(body=DTOR, chars=CODE_COMDAT, relocs=()):
    return Coff([Sec(chars, body, relocs=relocs)], [Sym("??1AllocatorRef@@QAE@XZ", 1, 0, typ=0x20)])


def test_a_small_function_without_relocations_matches_by_its_whole_body(monkeypatch):
    img = TailImage()
    img.put(0x004485B0, DTOR + b"\xCC" * 9)
    entries = {0x004485B0: {"match": "sub_004485B0", "size": 7}}
    monkeypatch.setattr(MV, "_registry_entries", lambda image: entries)
    coff = small()
    assert MV.same_small_code_there(coff, coff.symbols[0], img, 0x004485B0)
    assert MV._tied(coff, coff.symbols[0], img, 0x004485B0, {}, {})[0] == "ok"
    assert not MV.same_small_code_there(coff, coff.symbols[0], img, 0x004485B1)          # wrong address
    entries[0x004485B0]["size"] = 8                                                      # another extent there
    assert not MV.same_small_code_there(coff, coff.symbols[0], img, 0x004485B0)
    entries[0x004485B0]["size"] = 7
    for other in (small(DTOR[:-1] + b"\x08"),                          # one byte differs
                  small(chars=MV.IMAGE_SCN_CNT_CODE),                  # not a section of its own
                  small(relocs=[(2, 0, MV.REL_DIR32)]),                # has a relocation
                  small(DTOR + b"\xC3")):                              # 8 bytes: same_code_there's business
        assert not MV.same_small_code_there(other, other.symbols[0], img, 0x004485B0)
    monkeypatch.setattr(MV, "_registry_entries", lambda image: {})                       # extent not known
    assert not MV.same_small_code_there(coff, coff.symbols[0], img, 0x004485B0)


SMALL_SRC = """
struct Allocator { virtual void vfunc_00(); virtual void Release(); virtual void vfunc_02(); virtual void vfunc_03();
                   virtual void vfunc_04(); virtual void Free(void* ptr); };
struct AllocatorRef { Allocator* m_Allocator; ~AllocatorRef() { m_Allocator->Release(); } };
class Vector_sub_00448800 { public: ~Vector_sub_00448800(); void* m_Begin; void* m_End; void* m_Capacity; AllocatorRef m_Alloc; };
Vector_sub_00448800::~Vector_sub_00448800() { m_End = m_Begin; if (m_Begin) { m_Alloc.m_Allocator->Free(m_Begin); } }
"""


@needs_compiler
@needs_pc
def test_the_seven_byte_destructor_of_issue_420(monkeypatch):
    """0x00448800's unwind funclet calls the 7-byte AllocatorRef destructor folded into 0x004485B0."""
    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY")
    from sf_binaries import BinaryImage
    import names as NAMES
    img = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    if img.reference is None:
        pytest.skip("0x00448800 needs the protection-removed copy beside the official file")
    known = NAMES.addresses(NAMES.load(ROOT / "reports" / "names.json"), "pc")
    target = img.read(0x00448800, 87)
    r = MV.verify_submission(SMALL_SRC, target, FLAGS, "sub_00448800", fn_va=0x00448800, image=img, known_names=known)
    assert r["ok"] and r["is_exact"] and r["reloc_unverified"] == 0 and not r["reloc_mismatch"], r


LIB_NEW_SRC = """
class Class_0069DD30
{
public:
    Class_0069DD30(int a1, int a2, int a3);
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14();
    char m_Pad04[0x12C];
};
Class_0069DD30* __stdcall sub_00477A00(int a1, int a2)
{
    Class_0069DD30* request = new Class_0069DD30(a1, 0, a2);
    request->vfunc_14();
    return request;
}
"""


@needs_compiler
@needs_pc
def test_plain_new_in_engine_code_ties_both_library_entries(monkeypatch):
    """0x00477A00: `new T(..)` calls operator new at 0x006E97D0 and its exception frame frees through operator
    delete at 0x006E9810. Written plainly, both global operators are tied by their records."""
    monkeypatch.delenv("SCARFACE_PC_OFFICIAL_ONLY")
    from sf_binaries import BinaryImage
    import names as NAMES
    img = BinaryImage(ROOT / "binaries" / "Scarface.exe")
    if img.reference is None:
        pytest.skip("0x00477A00 needs the protection-removed copy beside the official file")
    known = NAMES.addresses(NAMES.load(ROOT / "reports" / "names.json"), "pc")
    target = img.read(0x00477A00, 105)
    r = MV.verify_submission(LIB_NEW_SRC, target, FLAGS, "sub_00477A00", fn_va=0x00477A00, image=img, known_names=known)
    assert r["ok"] and r["is_exact"] and r["reloc_unverified"] == 0 and not r["reloc_mismatch"], r
    # without the records the game's two library entries are not OperatorNew / OperatorDelete: no match
    monkeypatch.setattr(MV, "identity_vouches", lambda name, image, va: "")
    r = MV.verify_submission(LIB_NEW_SRC, target, FLAGS, "sub_00477A00", fn_va=0x00477A00, image=img, known_names=known)
    assert r["ok"] and not r["is_exact"] and len(r["reloc_mismatch"]) == 2, r
