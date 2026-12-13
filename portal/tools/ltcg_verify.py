"""Checking a function the way the PC game was built: with link-time code generation.

The PC game was compiled with /GL and linked with /LTCG (whole-program optimisation). The compiler then
writes the code at link time, knowing every function of the program: which registers a function it calls
leaves alone, that a function never returns, which arguments can travel in registers. The bytes it writes
can differ from what the same C++ gives compiled one file at a time. Example: 0x004CF4E0 sets five fields,
calls a member that never touches ecx, and returns `this` with `mov eax, ecx` straight after the call.
Compiled alone that cannot come out: a call may change ecx, so the compiler keeps `this` in another
register. With /GL and /LTCG, and the callee's body in the same program, it comes out byte for byte.

How a check runs (verify_ltcg):
1. The C++ is compiled as usual, without /GL, to learn what it uses but does not define (the functions
   and globals it calls by their sub_XXXXXXXX / DAT_XXXXXXXX names, the run-time helpers).
2. It is compiled again with /GL.
3. A small object file is written that defines each of those as an ordinary function (`ret`) or a
   global. It is not part of the link-time program, so calls to them follow the usual conventions:
   what a callee does to the registers matters only when its body is in the C++ itself. Give it there
   (`__declspec(noinline)`, so it stays a call) when the function relies on it.
4. link /LTCG builds a DLL from both, with a map file. The function under test is the program's root
   (kept with /INCLUDE), so it takes its arguments the usual way. When that does not match and the C++
   has other functions, the program is built once more from those instead: the function is then only
   what they call, and the build may hand it arguments in registers, as it does in the game for
   functions nothing outside the program calls (0x00493510 gets its third argument in edx from the
   three script commands that call it). Give such a function with a caller below it.
5. The function's bytes are read from the DLL. Every address in them (the base relocations, and calls
   and jumps that leave the function) is turned back into the symbol it points at, and the result is
   compared with the original exactly as a compiled object is (msvc_verify.compare_function): the same
   bytes, and every address tied to the original's.

`--flags` with /GL asks for it: `python portal/agent.py check work/pc_004CF4E0.cpp --flags "... /GL"`.
"""
from __future__ import annotations

import bisect
import struct
import subprocess
import tempfile
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Sequence, Tuple

import msvc_verify as MV

GL = "/GL"
LINK_TIMEOUT_SEC = 60


# --------------------------------------------------------------------------- #
# The stub object: every undefined symbol as a plain function or global
# --------------------------------------------------------------------------- #

def undefined_symbols(coff: "MV.CoffObject") -> Tuple[List[str], List[str], List[str]]:
    """(functions, globals, absolute symbols) the object uses but does not define."""
    funcs, data, absolute = [], [], []
    defined = {s.name for s in coff.symbols.values() if s.section != 0 and s.storage in (2, 3)}
    for s in coff.symbols.values():
        if s.section != 0 or s.storage != 2 or s.value != 0 or s.name in defined \
                or s.name in funcs or s.name in data or s.name in absolute:
            continue
        if s.name == "__except_list":
            absolute.append(s.name)
        elif s.name == "__fltused":
            data.append(s.name)             # a marker the compiler adds for float code (typed as a function)
        elif (s.type & 0xF0) == 0x20:
            funcs.append(s.name)
        else:
            data.append(s.name)
    if "__fltused" not in defined and "__fltused" not in data:
        data.append("__fltused")
    return sorted(set(funcs)), sorted(set(data)), sorted(set(absolute))


def stub_object(funcs: Sequence[str], data: Sequence[str], absolute: Sequence[str]) -> bytes:
    """A COFF object defining each function as `ret` (16 bytes apart) and each global as 16 zero bytes."""
    text = b"".join(b"\xC3" + b"\xCC" * 15 for _ in funcs) or b"\xC3"
    dat = b"\0" * (16 * max(1, len(data)))
    strtab = bytearray(b"\0\0\0\0")

    def name8(name: str) -> bytes:
        raw = name.encode("latin-1")
        if len(raw) <= 8:
            return raw.ljust(8, b"\0")
        off = len(strtab)
        strtab.extend(raw + b"\0")
        return b"\0\0\0\0" + struct.pack("<I", off)

    syms = bytearray()
    nsym = 0
    for i, sec_name in enumerate((b".text", b".data")):        # section symbols
        syms += sec_name.ljust(8, b"\0") + struct.pack("<IhHBB", 0, i + 1, 0, 3, 0)
        nsym += 1
    for i, n in enumerate(funcs):
        syms += name8(n) + struct.pack("<IhHBB", 16 * i, 1, 0x20, 2, 0)
        nsym += 1
    for i, n in enumerate(data):
        syms += name8(n) + struct.pack("<IhHBB", 16 * i, 2, 0, 2, 0)
        nsym += 1
    for n in absolute:
        syms += name8(n) + struct.pack("<IhHBB", 0, -1, 0, 2, 0)
        nsym += 1
    nsec = 2
    hdr_size = 20 + 40 * nsec
    text_off = hdr_size
    data_off = text_off + len(text)
    sym_off = data_off + len(dat)
    out = bytearray(struct.pack("<HHIIIHH", 0x14C, nsec, 0, sym_off, nsym, 0, 0))
    out += b".text\0\0\0" + struct.pack("<IIIIIIHHI", 0, 0, len(text), text_off, 0, 0, 0, 0, 0x60500020)
    out += b".data\0\0\0" + struct.pack("<IIIIIIHHI", 0, 0, len(dat), data_off, 0, 0, 0, 0, 0xC0300040)
    out += text + dat + syms
    struct.pack_into("<I", strtab, 0, len(strtab))
    out += strtab
    return bytes(out)


# --------------------------------------------------------------------------- #
# Linking and reading the DLL back
# --------------------------------------------------------------------------- #

@dataclass
class MapSymbol:
    va: int
    name: str
    obj: str
    section: int


def read_map(text: str) -> List[MapSymbol]:
    out = []
    for line in text.splitlines():
        p = line.split()
        if len(p) < 4 or ":" not in p[0] or not p[0][:4].isdigit():
            continue
        try:
            sec = int(p[0].split(":")[0], 16)
            va = int(p[2], 16)
        except ValueError:
            continue
        if sec == 0:
            continue
        out.append(MapSymbol(va, p[1], p[-1], sec))
    out.sort(key=lambda m: m.va)
    return out


def base_relocations(pe) -> List[int]:
    """Every HIGHLOW base relocation's address (VA) in the DLL."""
    out = []
    if not hasattr(pe, "DIRECTORY_ENTRY_BASERELOC"):
        return out
    base = pe.OPTIONAL_HEADER.ImageBase
    for blk in pe.DIRECTORY_ENTRY_BASERELOC:
        for e in blk.entries:
            if e.type == 3:
                out.append(base + e.rva)
    return sorted(out)


class _Coff:
    """Just enough of MV.CoffObject for compare_function: symbols by index, sections by 1-based index."""

    def __init__(self):
        self.symbols: Dict[int, MV.CoffSymbol] = {}
        self.sections: List[MV.CoffSection] = []


def other_functions(coff: "MV.CoffObject", own: str) -> List[str]:
    """The functions the object defines for others to call (external linkage), apart from `own`."""
    out: List[str] = []
    for s in coff.symbols.values():
        if (s.type & 0xF0) == 0x20 and s.section > 0 and s.storage == 2 and s.name != own and s.name not in out:
            out.append(s.name)
    return out


def link(gl_obj: bytes, stubs: bytes, keep, bin_dir: Path, tmp: Path) -> Tuple[Optional[bytes], str, str]:
    """(DLL bytes, map text, error) for the /GL object and the stubs. keep: the function, or functions, the
    program is built from (its roots): they are reachable from outside, so they keep the usual conventions."""
    roots = [keep] if isinstance(keep, str) else list(keep)
    (tmp / "cand.obj").write_bytes(gl_obj)
    (tmp / "stubs.obj").write_bytes(stubs)
    runner = MV._runner(bin_dir)
    runner = runner[:-1] + [str(bin_dir / "link.exe")]
    env = MV._env(bin_dir, [])
    cmd = runner + ["/nologo", "/LTCG", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/OPT:NOREF", "/OPT:NOICF",
                    "/MAP:out.map", "/OUT:out.dll"] + [f"/INCLUDE:{r}" for r in roots] + ["cand.obj", "stubs.obj"]
    try:
        rc, out, err = MV._run_cl(cmd, tmp, env, LINK_TIMEOUT_SEC)
    except subprocess.TimeoutExpired:
        return None, "", f"link.exe did not finish within {LINK_TIMEOUT_SEC} s."
    if rc != 0 or not (tmp / "out.dll").exists():
        return None, "", MV._clean(out + err, tmp) or "link.exe failed."
    return (tmp / "out.dll").read_bytes(), (tmp / "out.map").read_text(encoding="latin-1"), ""


def linked_function(dll: bytes, map_text: str, fn_name: str, want_size: int):
    """(_Coff, ObjFunction) for one function of the linked DLL, with every address in it turned back into
    a symbol reference, as an object file would have it; (None, why) when it is not there."""
    import pefile
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32
    pe = pefile.PE(data=dll)
    base = pe.OPTIONAL_HEADER.ImageBase
    img = pe.get_memory_mapped_image()
    syms = read_map(map_text)
    me = next((m for m in syms if m.name == fn_name), None)
    if me is None:
        return None, f"'{fn_name}' is not in the linked program (inlined everywhere?)"
    text_sec = me.section
    later = [m.va for m in syms if m.section == text_sec and m.va > me.va]
    end = min(later) if later else me.va + want_size
    size = end - me.va
    code = bytearray(img[me.va - base:end - base])
    while len(code) > want_size and code[-1] in (0xCC, 0x90, 0x00):
        code.pop()                                   # the linker's padding to the next function
    size = len(code)
    vas = [m.va for m in syms]

    def owner(v: int) -> Optional[MapSymbol]:
        i = bisect.bisect_right(vas, v) - 1
        return syms[i] if i >= 0 else None

    cf = _Coff()
    code_sec = MV.CoffSection(1, ".text", MV.IMAGE_SCN_CNT_CODE, bytes(code), [])
    cf.sections.append(code_sec)
    sym_index: Dict[str, int] = {}
    data_secs: Dict[str, int] = {}
    relocs_all = base_relocations(pe)

    def sym_for(m: MapSymbol) -> int:
        if m.name in sym_index:
            return sym_index[m.name]
        idx = len(cf.symbols)
        from_stub = m.obj.lower().startswith("stubs")
        sec_chars = next((s.Characteristics for s in pe.sections
                          if s.VirtualAddress + base <= m.va < s.VirtualAddress + base + s.Misc_VirtualSize), 0)
        is_code = bool(sec_chars & MV.IMAGE_SCN_CNT_CODE)
        if from_stub or is_code:
            secn, value, typ = 0, 0, (0x20 if is_code else 0)
        else:
            # data the C++ itself defines (a float constant, a string, a virtual table): its bytes are
            # compared with what the original has at the address it uses
            nxt = [v for v in vas if v > m.va]
            dend = min(min(nxt) if nxt else m.va + 64, m.va + 256)
            payload = img[m.va - base:dend - base]
            inner = [(r - m.va, 0, MV.REL_DIR32) for r in relocs_all if m.va <= r < dend]
            cf.sections.append(MV.CoffSection(len(cf.sections) + 1, ".rdata", 0x40000040, payload, inner))
            secn, value, typ = len(cf.sections), 0, 0
            data_secs[m.name] = secn
        cf.symbols[idx] = MV.CoffSymbol(idx, m.name, value, secn, typ, 2)
        sym_index[m.name] = idx
        return idx

    relocs: List[Tuple[int, int, int]] = []
    for r in relocs_all:
        if me.va <= r < me.va + size and r + 4 <= me.va + size:
            off = r - me.va
            v = struct.unpack_from("<I", code, off)[0]
            m = owner(v)
            if m is None:
                continue
            struct.pack_into("<i", code, off, v - m.va)
            relocs.append((off, sym_for(m), MV.REL_DIR32))
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    for ins in md.disasm(bytes(code), me.va):
        if ins.mnemonic not in ("call", "jmp") and not ins.mnemonic.startswith("j"):
            continue
        if ins.size < 5 or ins.bytes[0] not in (0xE8, 0xE9, 0x0F):
            continue
        try:
            t = int(ins.op_str, 16)
        except ValueError:
            continue
        if me.va <= t < me.va + size:
            continue
        m = owner(t)
        if m is None:
            continue
        off = ins.address - me.va + ins.size - 4
        struct.pack_into("<i", code, off, t - m.va)
        relocs.append((off, sym_for(m), MV.REL_REL32))
    fn = MV.ObjFunction(fn_name, 1, 0, size, bytes(code), sorted(relocs))
    code_sec.data = bytes(code)
    return (cf, fn), ""


# --------------------------------------------------------------------------- #
# One call
# --------------------------------------------------------------------------- #

def verify_ltcg(cpp_code: str, target: bytes, flags: str, match_substr: str = "",
                fn_va: Optional[int] = None, image=None, known_symbols: Optional[Dict[str, int]] = None,
                include_dirs: Optional[Sequence[Path]] = None, bin_dir: Optional[Path] = None,
                known_names: Optional[Dict[str, int]] = None) -> dict:
    """verify_submission for a function built with /GL and linked with /LTCG (flags include /GL)."""
    plain_flags = " ".join(f for f in flags.split() if f != GL)
    cr = MV.compile_cpp(cpp_code, plain_flags, include_dirs=include_dirs, bin_dir=bin_dir)
    if not cr.ok:
        return {"ok": False, "compiler_error": cr.error, "policy_violation": cr.policy_violation}
    try:
        coff = MV.CoffObject(cr.obj)
    except ValueError as e:
        return {"ok": False, "compiler_error": f"Could not read the compiled object: {e}"}
    own_name = next((n for n, a in (known_names or {}).items() if a == fn_va), "") if fn_va is not None else ""
    fn0, why = MV.select_function(coff.functions(), match_substr, own_name)
    if fn0 is None:
        return {"ok": False, "compiler_error": why}
    gl = MV.compile_cpp(cpp_code, plain_flags + " " + GL, include_dirs=include_dirs, bin_dir=bin_dir)
    if not gl.ok:
        return {"ok": False, "compiler_error": gl.error, "policy_violation": gl.policy_violation}
    bin_dir = bin_dir or MV.find_msvc71_bin()
    if not bin_dir or not (bin_dir / "link.exe").exists():
        return {"ok": False, "compiler_error": "link.exe (from the same Toolkit as cl.exe) is needed for /GL."}
    funcs, data, absolute = undefined_symbols(coff)
    with tempfile.TemporaryDirectory(prefix="sfl_") as tmp:
        dll, map_text, err = link(gl.obj, stub_object(funcs, data, absolute), fn0.name, bin_dir, Path(tmp))
    if dll is None:
        return {"ok": False, "compiler_error": err}
    got, why = linked_function(dll, map_text, fn0.name, len(target))
    if got is None:
        return {"ok": False, "compiler_error": why}
    cf, fn = got
    res = MV.compare_function(target, fn, cf, fn_va=fn_va, image=image, known_symbols=known_symbols,
                              known_names=known_names)
    root = "itself"
    if not res.is_exact:
        # The function was the program's root: reachable from outside, so it took its arguments the usual way.
        # In the game some functions are only called from inside the program, and the whole-program build
        # hands them arguments in registers (0x00493510 gets its third in edx). Build once more from the
        # file's other functions, so this one is only what they call, as in the game.
        callers = other_functions(coff, fn0.name)
        if callers:
            with tempfile.TemporaryDirectory(prefix="sfl_") as tmp:
                dll2, map2, _err = link(gl.obj, stub_object(funcs, data, absolute), callers, bin_dir, Path(tmp))
            got2 = linked_function(dll2, map2, fn0.name, len(target)) if dll2 is not None else (None, "")
            if got2[0] is not None:
                cf2, fn2 = got2[0]
                res2 = MV.compare_function(target, fn2, cf2, fn_va=fn_va, image=image,
                                           known_symbols=known_symbols, known_names=known_names)
                if res2.is_exact or res2.matched > res.matched:
                    cf, fn, res, root = cf2, fn2, res2, "its callers in the file"
    out = {"ok": True, **res.as_dict(), "compiled_sym": fn.name, "ltcg": True, "ltcg_root": root,
           "compiled_hex": " ".join(f"{b:02X}" for b in fn.code)}
    if root != "itself":
        out["notes"] = list(out.get("notes") or []) + [
            "built as a function only the file's other functions call (whole-program build): it may take "
            "arguments in registers"]
    if fn_va is not None and hasattr(image, "uses_copy") and image.uses_copy(fn_va, len(target)):
        out["ref"] = "unprotected"
    return out
