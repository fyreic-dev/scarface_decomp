#!/usr/bin/env python3
"""
Byte-exact verification of a C++ submission against a function in the retail binaries.

One implementation shared by the portal server (/api/verify, /api/cancel), portal/verify.py and
portal/scripts/reverify_all.py, so every path applies the same rules:

  1. Genuine-C++ policy on the raw source AND on cl.exe's preprocessed output (portal/tools/cpp_policy.py).
  2. Compile with MSVC 7.10 (cl.exe; under wibo or Wine on Linux/macOS) with a hard timeout.
  3. Pick the function by name. Never fall back to "some other function" when the name is
     ambiguous; a single-function .obj is accepted as-is.
  4. Compare EXACT length and every byte. Relocation slots are not blindly masked:
       * targets inside the same function (jump tables, branches) must land at the same offset;
       * data the .obj defines itself (string literals, float constants, const tables) must have
         identical bytes at the address the original code references;
       * the same external symbol must resolve to the same address everywhere in the function;
       * external symbols listed in `known_symbols` must resolve to their known address.
     Anything else is reported as "unverified relocation" (counted, shown, but not a mismatch).
"""

from __future__ import annotations

import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
import time
from dataclasses import dataclass, field
from pathlib import Path
from typing import Dict, List, Optional, Sequence, Tuple

sys.path.insert(0, str(Path(__file__).resolve().parent))
from cpp_policy import check_genuine_cpp, check_preprocessed, format_violations  # noqa: E402

PORTAL = Path(__file__).resolve().parent.parent      # portal/
ROOT = PORTAL.parent                                  # the project folder
COMPILE_TIMEOUT_SEC = int(os.environ.get("SCARFACE_CL_TIMEOUT", "30"))

IMAGE_SCN_CNT_CODE = 0x00000020
IMAGE_SCN_LNK_COMDAT = 0x00001000
REL_DIR32 = 0x0006
REL_REL32 = 0x0014

# --------------------------------------------------------------------------- #
# Compiler discovery / invocation
# --------------------------------------------------------------------------- #

def find_msvc71_bin() -> Optional[Path]:
    env = os.environ.get("SCARFACE_MSVC_BIN")
    cands = [Path(env)] if env else []
    cands += [
        PORTAL / "tools" / "msvc71" / "bin",
        ROOT / "tools" / "msvc71" / "bin",          # where older copies installed it
        ROOT.parent / "tools" / "msvc71" / "bin",
        Path(r"C:\Program Files (x86)\Microsoft Visual C++ Toolkit 2003\bin"),
        Path(r"C:\Program Files (x86)\Microsoft Visual Studio .NET 2003\Vc7\bin"),
    ]
    for c in cands:
        if (c / "cl.exe").exists():
            return c
    return None


def _wibo() -> Optional[str]:
    """wibo (github.com/decompals/wibo) runs cl.exe on Linux without Wine, the way decomp.me does.
    Used when SCARFACE_WIBO names it or it is on PATH; SCARFACE_USE_WINE=1 forces Wine instead."""
    if os.name == "nt" or os.environ.get("SCARFACE_USE_WINE") == "1":
        return None
    env = os.environ.get("SCARFACE_WIBO")
    if env:
        return env if Path(env).exists() else None
    local = PORTAL / "tools" / "wibo" / "wibo"       # where portal/scripts/setup_wibo.py puts it
    if local.exists() and os.access(local, os.X_OK):
        return str(local)
    return shutil.which("wibo")


def runner_name() -> str:
    """'native', 'wibo', 'wine' or '' (nothing here can run cl.exe)."""
    if os.name == "nt":
        return "native"
    if _wibo():
        return "wibo"
    return "wine" if shutil.which("wine") else ""


def _runner(bin_dir: Path) -> List[str]:
    cl = str(bin_dir / "cl.exe")
    if os.name == "nt":
        return [cl]
    wibo = _wibo()
    if wibo:
        return [wibo, cl]
    wine = shutil.which("wine")
    if not wine:
        raise RuntimeError("cl.exe is a Windows program; install wibo or Wine to run it on this OS.")
    return [wine, cl]


def _compiler_path(p: Path) -> str:
    """How cl.exe will spell a path in #line markers (wibo keeps host paths; Wine maps / to Z:\\)."""
    if os.name == "nt" or _wibo():
        return str(p)
    return "Z:" + str(p).replace("/", "\\")


def compiler_version(bin_dir: Optional[Path] = None) -> str:
    bin_dir = bin_dir or find_msvc71_bin()
    if not bin_dir:
        return "cl.exe not found"
    try:
        p = subprocess.run(_runner(bin_dir), capture_output=True, timeout=COMPILE_TIMEOUT_SEC, env=_env(bin_dir, []))
        text = (p.stdout + p.stderr).decode("latin-1", "replace")
        for line in text.splitlines():
            if "Version" in line:
                return line.strip()
        return text.strip().splitlines()[0] if text.strip() else "unknown"
    except Exception as e:  # pragma: no cover - diagnostic only
        return f"error: {e}"


# The two releases of the Visual C++ Toolkit 2003. Microsoft: 1.01 only renumbered the compiler to match
# Visual Studio .NET 2003, "no compilation-related behavior changes" (checked here on 450 game functions).
TOOLKIT_BUILDS = {
    "13.10.3052": "Visual C++ Toolkit 2003 1.0 (April 2004)",
    "13.10.3077": "Visual C++ Toolkit 2003 1.01 (July 2004)",
}
_BUILD_CACHE: dict = {}


def compiler_build(bin_dir: Optional[Path] = None) -> str:
    """'13.10.3052' or '13.10.3077' (or whatever cl.exe reports; '' when there is none). Cached per folder."""
    bin_dir = bin_dir or find_msvc71_bin()
    if not bin_dir:
        return ""
    key = str(bin_dir)
    if key not in _BUILD_CACHE:
        m = re.search(r"Version (\d+\.\d+\.\d+)", compiler_version(bin_dir))
        _BUILD_CACHE[key] = m.group(1) if m else ""
    return _BUILD_CACHE[key]


def _env(bin_dir: Path, include_dirs: Sequence[Path]) -> dict:
    env = os.environ.copy()
    env["PATH"] = str(bin_dir) + os.pathsep + env.get("PATH", "")
    env["INCLUDE"] = ";".join(_compiler_path(Path(d)) for d in include_dirs if Path(d).exists())
    env["LIB"] = ""
    env.setdefault("WINEDEBUG", "-all")
    if _wibo():
        # wibo 1.2.0 crashes under cl.exe 13.10 (SIGSEGV / "free(): invalid pointer") whenever TMPDIR is set,
        # whatever its value; TMP and TEMP are fine.
        env.pop("TMPDIR", None)
    return env


def _private_temp(env: dict, tmp_path: Path) -> dict:
    """cl.exe writes its scratch files (_CL_xxxxxxxx) to TMP. wibo looks a file name up by listing its folder,
    so a shared /tmp with thousands of entries made every compile 5 to 7 times slower (0.17 s against
    0.023 s for a small function); a folder of the compile's own costs nothing. The object is the same."""
    if os.name != "nt" and _wibo():
        t = tmp_path / "cltmp"
        t.mkdir(exist_ok=True)
        env = dict(env, TMP=str(t), TEMP=str(t))
    return env


@dataclass
class CompileResult:
    ok: bool
    obj: bytes = b""
    error: str = ""
    policy_violation: bool = False


def compile_cpp(cpp_code: str, flags: str, include_dirs: Optional[Sequence[Path]] = None,
                bin_dir: Optional[Path] = None, timeout: int = COMPILE_TIMEOUT_SEC) -> CompileResult:
    """Policy-check, preprocess-check and compile one translation unit. Returns the .obj bytes."""
    violations = check_genuine_cpp(cpp_code)
    if violations:
        return CompileResult(False, error=format_violations(violations), policy_violation=True)

    bin_dir = bin_dir or find_msvc71_bin()
    if not bin_dir:
        return CompileResult(False, error="MSVC 7.10 cl.exe not found (expected portal/tools/msvc71/bin/cl.exe).")
    include_dirs = [Path(d) for d in (include_dirs if include_dirs is not None else [ROOT / "reconstructed_src" / "include"])]
    project_dirs = list(include_dirs)          # only these count as "user code" for the /E policy check
    std_inc = bin_dir.parent / "include"
    if (std_inc / "stddef.h").exists() and std_inc not in include_dirs:
        include_dirs.append(std_inc)          # CRT/STL headers from the VC++ Toolkit 2003
    allowed = {f for f in flags.split() if f}
    bad_flags = [f for f in allowed if f.lower().startswith(("/fo", "/fe", "/fa", "/fd", "/fp", "/fr", "/yc", "/yu", "/i", "/fi", "/d"))]
    if bad_flags:
        return CompileResult(False, error=f"Refusing task flags that touch files or macros: {' '.join(bad_flags)}")

    runner = _runner(bin_dir)
    env = _env(bin_dir, include_dirs)
    with tempfile.TemporaryDirectory(prefix="sfv_") as tmp:
        tmp_path = Path(tmp)
        src = tmp_path / "candidate.cpp"
        obj = tmp_path / "candidate.obj"
        src.write_text(cpp_code, encoding="utf-8")
        env = _private_temp(env, tmp_path)
        base = runner + ["/nologo"] + flags.split()
        try:
            # Compile first: a failing /E run can hang under Wine, and errors are reported faster this way.
            rc, out, err = _run_cl(base + ["/c", f"/Fo{obj.name}", src.name], tmp_path, env, timeout)
            if rc != 0 or not obj.exists():
                return CompileResult(False, error=_clean(out + err, tmp_path) or "cl.exe failed to compile.")
            rc, out, err = _run_cl(base + ["/E", src.name], tmp_path, env, timeout)
            if rc != 0:
                return CompileResult(False, error=_clean(out + err, tmp_path) or "Preprocessing failed.")
            pp_text = out.decode("latin-1", "replace")
            user_paths = (["candidate.cpp", str(tmp_path), _compiler_path(tmp_path)]
                          + [str(d) for d in project_dirs] + [_compiler_path(d) for d in project_dirs])
            violations = check_preprocessed(pp_text, user_paths=user_paths)
            if violations:
                return CompileResult(False, error=format_violations(violations), policy_violation=True)
        except subprocess.TimeoutExpired:
            return CompileResult(False, error=f"cl.exe did not finish within {timeout} s (template recursion or a huge translation unit?).")
        return CompileResult(True, obj=obj.read_bytes())


BATCH_STEM = "sfbatch_"
_REFUSED_FLAGS = ("/fo", "/fe", "/fa", "/fd", "/fp", "/fr", "/yc", "/yu", "/i", "/fi", "/d")


def _batch_name(i: int) -> str:
    return f"{BATCH_STEM}{i:04d}"


def compile_many(codes: Sequence[str], flags: str, include_dirs: Optional[Sequence[Path]] = None,
                 bin_dir: Optional[Path] = None, timeout: int = COMPILE_TIMEOUT_SEC,
                 jobs: int = 1) -> List[CompileResult]:
    """compile_cpp for many translation units with few cl.exe starts: one `cl /c` over all the files and one
    `cl /P` (the same text as `/E`, written to one .i file per source) over those that compiled, in up to
    `jobs` groups at once. Each source is still its own translation unit, so its object is the one a lone
    compile gives. Every result equals compile_cpp's for the same text: whatever is not a clean success here
    (a compile error, a policy finding, a timeout, a source that spells its own file name through __FILE__)
    is done again alone by compile_cpp, so errors read exactly as they always do."""
    out: List[Optional[CompileResult]] = [None] * len(codes)
    bin_dir = bin_dir or find_msvc71_bin()
    if not bin_dir or any(f.lower().startswith(_REFUSED_FLAGS) for f in flags.split()):
        alone = list(range(len(codes)))
    else:
        alone = [i for i, c in enumerate(codes) if check_genuine_cpp(c)]
    rest = [i for i in range(len(codes)) if i not in set(alone)]
    if len(rest) == 1:
        alone, rest = alone + rest, []
    if rest:
        jobs = max(1, min(jobs, len(rest) // 2 or 1))
        groups = [rest[k::jobs] for k in range(jobs)]
        if jobs == 1:
            done = [_compile_group([codes[i] for i in groups[0]], flags, include_dirs, bin_dir, timeout)]
        else:
            from concurrent.futures import ThreadPoolExecutor
            with ThreadPoolExecutor(jobs) as ex:
                done = list(ex.map(lambda g: _compile_group([codes[i] for i in g], flags, include_dirs, bin_dir,
                                                            timeout), groups))
        for g, res in zip(groups, done):
            for i, r in zip(g, res):
                if r is None:
                    alone.append(i)
                else:
                    out[i] = r
    for i in sorted(alone):
        out[i] = compile_cpp(codes[i], flags, include_dirs=include_dirs, bin_dir=bin_dir, timeout=timeout)
    return out  # type: ignore[return-value]


def _compile_group(codes: Sequence[str], flags: str, include_dirs: Optional[Sequence[Path]], bin_dir: Path,
                   timeout: int) -> List[Optional[CompileResult]]:
    """One batch: the clean successes, and None for each source that compile_cpp has to do alone."""
    res: List[Optional[CompileResult]] = [None] * len(codes)
    include_dirs = [Path(d) for d in (include_dirs if include_dirs is not None else [ROOT / "reconstructed_src" / "include"])]
    project_dirs = list(include_dirs)
    std_inc = bin_dir.parent / "include"
    if (std_inc / "stddef.h").exists() and std_inc not in include_dirs:
        include_dirs.append(std_inc)
    runner = _runner(bin_dir)
    env = _env(bin_dir, include_dirs)
    with tempfile.TemporaryDirectory(prefix="sfb_") as tmp:
        tmp_path = Path(tmp)
        for i, c in enumerate(codes):
            (tmp_path / (_batch_name(i) + ".cpp")).write_text(c, encoding="utf-8")
        env = _private_temp(env, tmp_path)
        base = runner + ["/nologo"] + flags.split()
        todo = list(range(len(codes)))
        compiled: List[int] = []
        try:
            for _round in range(2):
                if len(todo) < 2:
                    break
                rc, o, e = _run_cl(base + ["/c"] + [_batch_name(i) + ".cpp" for i in todo], tmp_path, env,
                                   timeout * len(todo))
                made = [i for i in todo if (tmp_path / (_batch_name(i) + ".obj")).exists()]
                if rc == 0 and len(made) == len(todo):
                    compiled = made
                    break
                # cl reads every file before it writes any object, so one bad file can leave none at all:
                # the files an error names go alone, and the others try once more together.
                text = (o + e).decode("latin-1", "replace")
                bad = {i for i in todo if re.search(re.escape(_batch_name(i)) + r"\.cpp\(\d+\) : (?:fatal )?error", text)}
                for i in made:
                    (tmp_path / (_batch_name(i) + ".obj")).unlink()
                if not bad:
                    break
                todo = [i for i in todo if i not in bad]
            if compiled:
                rc, o, e = _run_cl(base + ["/P"] + [_batch_name(i) + ".cpp" for i in compiled], tmp_path, env,
                                   timeout * len(compiled))
                if rc != 0:
                    return res
        except subprocess.TimeoutExpired:
            return res
        user_paths = [str(tmp_path), _compiler_path(tmp_path)] + [str(d) for d in project_dirs] + \
            [_compiler_path(d) for d in project_dirs]
        for i in compiled:
            name = _batch_name(i)
            pre, obj = tmp_path / (name + ".i"), tmp_path / (name + ".obj")
            if not pre.exists() or not obj.exists():
                continue
            pp_text = pre.read_bytes().decode("latin-1", "replace")
            # __FILE__ would spell this batch's file name where a lone compile has candidate.cpp
            if any(f'{name}.cpp"' in ln and not ln.lstrip().startswith("#line") for ln in pp_text.splitlines()):
                continue
            if check_preprocessed(pp_text, user_paths=[name + ".cpp"] + user_paths):
                continue
            res[i] = CompileResult(True, obj=obj.read_bytes())
    return res


_FATAL_RE = re.compile(rb"\) : fatal error C\d{4}|^cl : Command line error", re.M)


def _run_cl(cmd: List[str], cwd: Path, env: dict, timeout: int) -> Tuple[int, bytes, bytes]:
    """Run cl.exe with output going to files. Under Wine, cl.exe 13.10 can spin forever after printing a
    fatal error (C1083 "Cannot open include file", ...), so once a fatal error has been printed and the
    process has not exited within a couple of seconds, it is stopped and treated as failed."""
    out_p, err_p = cwd / "_cl_stdout.txt", cwd / "_cl_stderr.txt"
    with open(out_p, "wb") as fo, open(err_p, "wb") as fe:
        proc = subprocess.Popen(cmd, cwd=cwd, env=env, stdout=fo, stderr=fe, stdin=subprocess.DEVNULL)
        start = time.monotonic()
        fatal_seen = None
        while True:
            try:
                rc = proc.wait(timeout=0.1)
                break
            except subprocess.TimeoutExpired:
                pass
            now = time.monotonic()
            if now - start > timeout:
                proc.kill()
                proc.wait()
                raise subprocess.TimeoutExpired(cmd, timeout)
            if fatal_seen is None and now - start > 0.5:
                tail = out_p.read_bytes()[-4096:] + err_p.read_bytes()[-4096:]
                if _FATAL_RE.search(tail):
                    fatal_seen = now
            if fatal_seen is not None and now - fatal_seen > 2.0:
                proc.kill()
                proc.wait()
                rc = 2
                break
    return rc, out_p.read_bytes(), err_p.read_bytes()


def _clean(raw: bytes, tmp: Path) -> str:
    text = raw.decode("latin-1", "replace").replace("\r", "")
    for p in (str(tmp), _compiler_path(tmp)):
        text = text.replace(p + "\\", "").replace(p + "/", "").replace(p, "")
    lines = [ln for ln in text.splitlines() if ln.strip() and ln.strip() != "candidate.cpp"]
    return "\n".join(lines[:200])


# --------------------------------------------------------------------------- #
# COFF parsing
# --------------------------------------------------------------------------- #

@dataclass
class CoffSymbol:
    index: int
    name: str
    value: int
    section: int        # 1-based, 0 = undefined/external, negative = absolute/debug
    type: int
    storage: int


@dataclass
class CoffSection:
    index: int          # 1-based
    name: str
    chars: int
    data: bytes
    relocs: List[Tuple[int, int, int]]   # (offset, symbol index, type)
    size: int = 0       # SizeOfRawData: for an uninitialized section (.bss) the size it allocates, with no bytes


@dataclass
class ObjFunction:
    name: str
    section: int
    offset: int
    size: int
    code: bytes
    relocs: List[Tuple[int, int, int]]   # (offset within function, symbol index, type)


class CoffObject:
    def __init__(self, data: bytes):
        if len(data) < 20:
            raise ValueError("not a COFF object")
        self.data = data
        machine, nsec, _ts, symoff, nsym, opt, _ch = struct.unpack_from("<HHIIIHH", data, 0)
        if machine != 0x14C:
            raise ValueError(f"unexpected machine 0x{machine:X} (expected i386)")
        self.strtab_off = symoff + nsym * 18
        self.sections: List[CoffSection] = []
        so = 20 + opt
        for i in range(nsec):
            o = so + i * 40
            raw_name = data[o:o + 8]
            _vs, _va, rsz, rptr, relptr, _ln, nrel, _nln, chars = struct.unpack_from("<IIIIIIHHI", data, o + 8)
            name = self._name(raw_name, is_section=True)
            sec_data = data[rptr:rptr + rsz] if rptr and rsz else b""
            relocs = []
            for r in range(nrel):
                va, sym, typ = struct.unpack_from("<IIH", data, relptr + r * 10)
                relocs.append((va, sym, typ))
            self.sections.append(CoffSection(i + 1, name, chars, sec_data, relocs, rsz))
        self.symbols: Dict[int, CoffSymbol] = {}
        idx = 0
        while idx < nsym:
            o = symoff + idx * 18
            raw_name = data[o:o + 8]
            value, secn, typ, storage, naux = struct.unpack_from("<IhHBB", data, o + 8)
            self.symbols[idx] = CoffSymbol(idx, self._name(raw_name), value, secn, typ, storage)
            idx += 1 + naux

    def _name(self, raw8: bytes, is_section: bool = False) -> str:
        if raw8[:4] == b"\0\0\0\0":
            off = struct.unpack_from("<I", raw8, 4)[0]
            start = self.strtab_off + off
            end = self.data.find(b"\0", start)
            return self.data[start:end].decode("latin-1")
        name = raw8.rstrip(b"\0").decode("latin-1")
        if is_section and name.startswith("/") and name[1:].isdigit():
            start = self.strtab_off + int(name[1:])
            end = self.data.find(b"\0", start)
            return self.data[start:end].decode("latin-1")
        return name

    def functions(self) -> List[ObjFunction]:
        by_sec: Dict[int, List[CoffSymbol]] = {}
        for s in self.symbols.values():
            if (s.type & 0xF0) == 0x20 and s.section > 0 and s.storage in (2, 3):
                sec = self.sections[s.section - 1]
                if sec.chars & IMAGE_SCN_CNT_CODE:
                    by_sec.setdefault(s.section, []).append(s)
        out: List[ObjFunction] = []
        for secn, syms in by_sec.items():
            sec = self.sections[secn - 1]
            syms.sort(key=lambda x: x.value)
            for i, s in enumerate(syms):
                end = syms[i + 1].value if i + 1 < len(syms) else len(sec.data)
                rel = [(o - s.value, si, t) for (o, si, t) in sec.relocs if s.value <= o < end]
                out.append(ObjFunction(s.name, secn, s.value, end - s.value, sec.data[s.value:end], rel))
        return out


_ADDR_NAME_RE = re.compile(r"^(?:_|\?|@)?(?:DAT|PTR|FUN|sub|off|unk|g)_([0-9A-Fa-f]{8})(?:$|@)")


def address_named(name: str) -> Optional[int]:
    """Symbols named for their address (DAT_0043A0C0, sub_00412340, ...) are checked against that address.
    Works for extern "C" names (_DAT_0043A0C0), extern "C" __fastcall ones (@sub_0032C850@8) and C++
    decorated ones (?DAT_0043A0C0@@3HA)."""
    m = _ADDR_NAME_RE.match(name)
    return int(m.group(1), 16) if m else None


def source_name(name: str) -> str:
    """The name as written in the C++: _DAT_0043A0C0 -> DAT_0043A0C0, ?DAT_0043A0C0@@3HA -> DAT_0043A0C0."""
    if name.startswith("?") or name.startswith("@"):
        return name[1:].split("@", 1)[0] or name
    if name.startswith("_") and not name.startswith("__"):
        return name[1:]
    return name


_PLAIN = re.compile(r"[A-Za-z_]\w*$")


def qualified_name(name: str) -> Optional[str]:
    """The C++ name a compiled symbol stands for, when it can be read off without guessing:
    ?Reload@Weapon@game@@QAEXXZ -> game::Weapon::Reload, _Tick -> Tick. None for operators, templates and
    anything else whose decorated name needs more than splitting.
    Constructors and destructors read the way names.json names them:
    * the DEFAULT constructor, ??0Glyph@pure3d@@QAE@XZ, is pure3d::Glyph::Glyph. A constructor with arguments
      gives None: one `X::X` cannot say which overload it is (names.json can give an entry its exact
      decorated name as "decorated", and that is looked up as it is);
    * the scalar deleting destructor, ??_GFlowClient@@UAEPAXI@Z, is FlowClient::~FlowClient: names.json's
      `X::~X` names the function that takes the delete flag (NAMES.md). The plain destructor, ??1, gives None,
      so a call to it is never checked against the deleting destructor's address."""
    if name.startswith("??0") or name.startswith("??_G"):
        rest = name[3:] if name.startswith("??0") else name[4:]
        scope, _, signature = rest.partition("@@")
        parts = scope.split("@")
        if not parts or not all(_PLAIN.match(p) for p in parts):
            return None
        if name.startswith("??0"):
            return "::".join(list(reversed(parts)) + [parts[0]]) if signature == "QAE@XZ" else None
        return "::".join(list(reversed(parts)) + ["~" + parts[0]])
    if name.startswith("??"):
        return None
    if name.startswith("?") and not name.startswith("??"):
        parts = name[1:].split("@@", 1)[0].split("@")
        return "::".join(reversed(parts)) if parts and all(_PLAIN.match(p) for p in parts) else None
    if (name.startswith("_") and not name.startswith("__")) or (name.startswith("@") and not name.startswith("@@")):
        plain = name[1:].split("@", 1)[0]     # _Name, _Name@8 (stdcall), @Name@8 (fastcall)
        return plain if _PLAIN.match(plain) else None
    return None


def underscore_name(name: str) -> Optional[str]:
    """The C name behind a symbol that starts with two underscores: the compiler puts one underscore in
    front of every C name, so the C library's own underscore names come out with two (`__iob` is `_iob`,
    `__setjmp3` is `_setjmp3`, `__ftol2` is `_ftol2`). None for anything else, and for the compiler's own
    symbols that carry an `@` (`__real@...`) or are import cells (`__imp__...`)."""
    if not name.startswith("__") or "@" in name or name.startswith("__imp_"):
        return None
    plain = name[1:]
    return plain if _PLAIN.match(plain) else None


def _split_scopes(qualified: str) -> List[str]:
    """'core::ConcreteClassRep<a::B>' -> ['core', 'ConcreteClassRep<a::B>'] (only top-level '::')."""
    parts, depth, cur, i = [], 0, "", 0
    while i < len(qualified):
        ch = qualified[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth -= 1
        if depth == 0 and qualified.startswith("::", i):
            parts.append(cur)
            cur, i = "", i + 2
            continue
        cur += ch
        i += 1
    parts.append(cur)
    return [p for p in parts if p]


def decorated_hint(qualified_cls: str, name: str) -> str:
    """The part of the MSVC decorated name that picks out qualified_cls::name in an .obj.

    Destructors give '??_GClass@...|??1Class@...' (the scalar deleting destructor first, since
    that is what a vtable slot points at), constructors '??0Class@...', and a class template
    with one class argument the '?$Name@VArg@@@' form. '|' separates alternatives; see
    select_function."""
    scopes = _split_scopes(qualified_cls)
    if not scopes:
        return name
    cls, outer = scopes[-1], scopes[:-1]
    base = cls.split("<")[0]
    tail = "".join(sc + "@" for sc in reversed(outer))
    targ = re.fullmatch(r"\w+<\s*(\w+)\s*>", cls)
    if targ:
        forms = [f"?${base}@V{targ.group(1)}@@@", f"?${base}@U{targ.group(1)}@@@"]
    elif "<" in cls:
        forms, tail = ["?$" + base + "@"], ""
    else:
        forms = [base + "@"]
    if name.startswith("~"):
        return "|".join([f"??_G{f}{tail}" for f in forms] + [f"??1{f}{tail}" for f in forms])
    if name == base:
        return "|".join(f"??0{f}{tail}" for f in forms)
    return "|".join(f"{name}@{f}{tail}" for f in forms)


def is_helper_function(name: str) -> bool:
    return name.startswith(("__ehhandler$", "__unwindfunclet$", "__catch$", "$", "__tryend$"))


_THUNK = re.compile(r"@@W[0-9A-P]+@?A[AEGI]")


def is_adjustor_thunk(name: str) -> bool:
    """?Method@Class@@W3AEXXZ: MSVC's "[thunk]: Class::Method`adjustor{4}'"."""
    return name.startswith("?") and bool(_THUNK.search(name))


def slot_address_match(task: dict, code: str) -> str:
    """Offer an address-named member as a second choice for a queued virtual method.
    The source only opts into the check. The compiled symbol must prove the full scope and address.
    Return ordinary decorated fragments so the portal can save and replay the choice."""
    va = task.get("fva_int")
    symbol = task.get("symbol") or ""
    if not isinstance(va, int) or not re.fullmatch(r"(?:[A-Za-z_]\w*::)+vfunc_\d+", symbol):
        return ""
    owner, slot = symbol.rsplit("::", 1)
    scope = "@".join(reversed(owner.split("::"))) + "@@"
    requested = f"{slot}@{scope}"
    hint = task.get("match_substr") or ""
    address = f"sub_{va:08X}"
    if address not in code or re.search(r"^//\s*verify:.*\s--match\b", code, re.M):
        return ""
    # A named queue entry may predate the contributor's address-named placeholder class.
    # Both the class and the method must encode the exact same target address.
    placeholder = f"Class_{va:08X}"
    if re.fullmatch(r"\?[A-Za-z_]\w*@(?:[A-Za-z_]\w*@)+@?", hint) and re.search(
            rf"\b{placeholder}\s*::\s*{address}\s*\(", code):
        return f"{hint}|?{address}@{placeholder}@@"
    if not all(part in (requested, requested[:-1]) for part in hint.split("|")):
        return ""
    cls = owner.split("::")[-1]
    if not re.search(rf"\b{cls}\s*::\s*{address}\s*\(", code):
        return ""
    return f"?{requested}|?{address}@{scope}"


_SLOT_ADDRESS = re.compile(
    r"\?vfunc_\d+@((?:[A-Za-z_]\w*@)+@)\|\?sub_[0-9A-F]{8}@\1"
    r"|\?[A-Za-z_]\w*@(?:[A-Za-z_]\w*@)+@?\|\?sub_([0-9A-F]{8})@Class_\2@@")


def is_slot_address_match(match: str) -> bool:
    """This ordered selector must be resolved as a unit, including during registry rechecks."""
    return bool(_SLOT_ADDRESS.fullmatch(match or ""))


def select_function(funcs: List[ObjFunction], match_substr: str = "",
                    own_name: str = "") -> Tuple[Optional[ObjFunction], str]:
    """Pick the target function out of an .obj. match_substr may list alternatives separated by '|';
    the first alternative that picks out exactly one function wins. own_name: the C++ name on record
    for the address being checked, if it has one."""
    if is_slot_address_match(match_substr):
        # A slot definition has priority. Never guess between overloads, take a thunk or let
        # the single-function fallback hide a different owner or a different address.
        for index, prefix in enumerate(match_substr.split("|")):
            hits = [f for f in funcs if f.name.startswith(prefix) and not is_adjustor_thunk(f.name)]
            if index:
                # x86 MSVC non-static members only. A namespace function could have the same prefix.
                hits = [f for f in hits if f.name[len(prefix):].startswith(("A", "E", "I", "M", "Q", "U"))]
            if len(hits) == 1:
                return hits[0], ""
            if hits:
                return None, f"Several functions match '{prefix}'. Specify the exact symbol with --match."
        return None, f"No function matches '{match_substr}'. Check the class, namespace and address."
    if "|" in match_substr:
        last = (None, "")
        for alt in [a for a in match_substr.split("|") if a]:
            fn, why = select_function(funcs, alt, own_name)
            if fn is not None:
                return fn, ""
            last = (None, why)
        return last
    main = [f for f in funcs if not is_helper_function(f.name)]
    if own_name and not any(match_substr and match_substr in f.name for f in main):
        # The function may be written under its real name once reports/names.json ties that name to the
        # address being checked (own_name): "Weapon::Reload" picks ?Reload@Weapon@@QAEXXZ. The address
        # name still wins when the code uses it, and overloads of one name are not guessed between.
        named = [f for f in main if qualified_name(f.name) == own_name and not is_adjustor_thunk(f.name)]
        if len(named) == 1:
            return named[0], ""
    if match_substr:
        hits = [f for f in main if match_substr in f.name]
        if len(hits) == 1:
            return hits[0], ""
        if len(hits) > 1:
            exact = [f for f in hits if f.name.startswith("?" + match_substr + "@") or f.name in (match_substr, "_" + match_substr)]
            if len(exact) == 1:
                return exact[0], ""
            return None, ("Several functions match '" + match_substr + "': " + ", ".join(f.name for f in hits)
                          + ". Keep only the target function out-of-line in this translation unit.")
    m = re.fullmatch(r"sub_([0-9A-Fa-f]{8})", match_substr or "")
    if m and not any(match_substr in f.name for f in main):
        # A constructor or destructor cannot carry a sub_ name: a class named for the address being checked
        # (Class_0040E880, the convention constructor_named_for and destructor_named_for read) has it as its
        # one constructor or its destructor, whichever this object file defines.
        own = [f for f in main if f.name.startswith(("??0Class_" + m.group(1).upper() + "@", "??1Class_" + m.group(1).upper() + "@"))]
        if len(own) == 1:
            return own[0], ""
    if re.fullmatch(r"sub_[0-9A-Fa-f]{8}", match_substr or "") and not any(match_substr in f.name for f in main):
        # The start-up code of a global (its dynamic initializer) cannot carry a sub_ name either: the
        # compiler writes it and calls it _$E1, _$E2... A file that defines one global with start-up code
        # has exactly one, and that is the target; the inline constructors it expands may sit beside it.
        starts = [f for f in main if re.fullmatch(r"_\$E\d+", f.name)]
        if len(starts) == 1:
            return starts[0], ""
    m = re.match(r"vfunc_[0-9]+@(.+)$", match_substr or "")
    if m and not any(match_substr in f.name for f in main):
        # A virtual slot not yet named is often the class's deleting destructor: written as a destructor,
        # the compiler calls it ??_GClass@@ (scalar) or ??_EClass@@ (vector), never vfunc_NN.
        dtors = [f for f in main if f.name.startswith(("??_G" + m.group(1), "??_E" + m.group(1)))]
        if len(dtors) == 1:
            return dtors[0], ""
    m = re.match(r"(vfunc_[0-9]+)@", match_substr or "")
    if m and not any(match_substr in f.name for f in main):
        # The slot's name is right and the class's is written another way (a template instantiation written
        # as a plain class): the one function of that name in the object file, beside inline helpers.
        slots = [f for f in main if f.name.startswith("?" + m.group(1) + "@") and not is_adjustor_thunk(f.name)]
        if len(slots) == 1:
            return slots[0], ""
    thunks = [f for f in main if is_adjustor_thunk(f.name)]
    if len(thunks) == 1 and not any(match_substr and match_substr in f.name for f in main):
        # The target is a thunk the compiler writes for a class with two bases (sub ecx, N; jmp method).
        # It is named after the method it jumps to, never after its own slot, so the name can't pick it out.
        return thunks[0], ""
    if len(main) == 1:
        return main[0], ""
    if not main:
        return None, "No function was emitted. Define the target function out-of-line (not inline/static-unused)."
    want = f" (name it so its symbol contains '{match_substr}')" if match_substr else ""
    return None, ("The .obj contains several functions and none is clearly the target" + want + ": "
                  + ", ".join(f.name for f in main[:12]))


# --------------------------------------------------------------------------- #
# Comparison
# --------------------------------------------------------------------------- #

@dataclass
class CompareResult:
    is_exact: bool
    matched: int
    total: int
    compiled_size: int
    diff_details: List[dict]
    reloc_checked: int = 0
    reloc_unverified: int = 0
    reloc_mismatch: List[str] = field(default_factory=list)
    notes: List[str] = field(default_factory=list)
    hardcoded_addresses: List[str] = field(default_factory=list)

    @property
    def percent(self) -> float:
        return round(self.matched / self.total * 100.0, 2) if self.total else 0.0

    def as_dict(self) -> dict:
        return {
            "is_exact": self.is_exact,
            "matched_bytes": self.matched,
            "total_bytes": self.total,
            "compiled_size": self.compiled_size,
            "match_percent": self.percent,
            "diff_details": self.diff_details,
            "reloc_checked": self.reloc_checked,
            "reloc_unverified": self.reloc_unverified,
            "reloc_mismatch": self.reloc_mismatch,
            "notes": self.notes,
            "hardcoded_addresses": self.hardcoded_addresses,
        }


def verification_error(result: dict, expected_size: int) -> str:
    """Why a fresh PC comparison cannot be accepted. An empty string means every byte is accounted for.

    compare_function also scores candidates. Its score includes unresolved relocation slots and can
    exclude a final padding byte. Neither is enough to verify the full extent requested by the task.
    """
    if not result.get("ok"):
        return result.get("compiler_error") or result.get("error") or "Compilation failed."
    total, compiled = result.get("total_bytes"), result.get("compiled_size")
    if total is None or compiled is None:
        return "Missing function sizes in the comparison result."
    if expected_size <= 0 or total != expected_size or compiled != expected_size:
        return (f"Expected {expected_size} bytes, compiled {compiled}, compared {total}. "
                "Check the function boundaries.")
    if result.get("reloc_mismatch"):
        return f"Relocation mismatch: {result['reloc_mismatch'][0]}"
    if result.get("matched_bytes") != expected_size:
        return f"{result.get('matched_bytes', 0)} of {expected_size} bytes match."
    if result.get("hardcoded_addresses"):
        return f"Hard-coded address: {result['hardcoded_addresses'][0]}"
    if result.get("reloc_unverified"):
        count = result["reloc_unverified"]
        return (f"{count} unchecked relocation{'s' if count != 1 else ''}. Use sub_XXXXXXXX, DAT_XXXXXXXX "
                "or a name tied to the original address in reports/names.json.")
    if (result.get("is_exact") is not True or result.get("reloc_unverified") != 0
            or result.get("reloc_mismatch") != [] or result.get("hardcoded_addresses") != []):
        return "The verifier did not confirm an exact match with every address checked."
    return ""


def apply_pc_verdict(result: dict, size: int) -> None:
    """Keep the raw byte score for diagnostics, but only mark a fully checked result exact."""
    result["verification_error"] = verification_error(result, size)
    sizes_match = result.get("compiled_size") == result.get("total_bytes") == result.get("matched_bytes") == size
    result["bytes_exact"] = bool(result.get("ok") and result.get("is_exact") and sizes_match
                                 and not result.get("reloc_mismatch"))
    result["is_exact"] = result["verified"] = not result["verification_error"]


REGISTRY_FILE = ROOT / "reports" / "verified_registry.json"
_REGISTRY_LOCK = threading.Lock()
_REGISTRY_CACHE: Dict[str, object] = {"stamp": None, "by_file": {}}

# The compiler's own array helpers, which nobody overloads: the vector constructor and destructor iterators
# (with and without unwinding). `??_U` / `??_V` (operator new[] / delete[]) are left out: a program can
# replace and overload them, so one entry matched as `??_U` says nothing about another overload.
COMPILER_HELPERS = ("??_H", "??_I", "??_L", "??_M")


def _load_registry(path: Path) -> Dict[str, Dict[int, dict]]:
    """{game file name (lower case): {va: {"match", "size"}}} from the registry's `binaries` (bin -> file)
    and `entries`. A bin without a file (the PS2 ones) is left out."""
    try:
        import registry_store as RS
        reg = RS.read(path, default={})               # the live registry plus the archived builds
        archived = [RS._read(RS.archive_file(g, path)) for g in sorted(RS.archived_groups(path))]
    except (OSError, ValueError):
        return {}
    reg = dict(reg)
    reg["binaries"] = dict(reg.get("binaries") or {})
    for a in archived:                                 # an archived build's file name comes with its archive
        for b, info in (a.get("binaries") or {}).items():
            reg["binaries"].setdefault(b, info)
    files = {b: str((info or {}).get("file", "")).lower() for b, info in (reg.get("binaries") or {}).items()}
    by_file: Dict[str, Dict[int, dict]] = {f: {} for f in files.values() if f}
    for e in (reg.get("entries") or {}).values():
        f = files.get(e.get("bin"))
        if not f:
            continue
        try:
            va = int(str(e["va"]), 16)
        except (KeyError, ValueError):
            continue
        by_file[f][va] = {"match": e.get("match") or "", "size": e.get("size")}
    return by_file


def _registry_entries(image) -> Dict[int, dict]:
    """The verified registry's entries for the game file `image` is (by its file name, as the registry's
    `binaries` list names them; numbers_not_addresses.json is read the same way), by address. Read once and
    again whenever the file changes, under a lock: the portal and reverify_all check from several threads,
    and a half-built table must never be seen."""
    path = getattr(image, "path", None)
    if not path:
        return {}
    try:
        st = REGISTRY_FILE.stat()
        stamp = (str(REGISTRY_FILE), st.st_mtime_ns, st.st_size)
    except OSError:
        stamp = (str(REGISTRY_FILE), None, None)
    with _REGISTRY_LOCK:
        if _REGISTRY_CACHE["stamp"] != stamp:
            by_file = _load_registry(REGISTRY_FILE)          # built in full before it is published
            _REGISTRY_CACHE["by_file"], _REGISTRY_CACHE["stamp"] = by_file, stamp
        by_file = _REGISTRY_CACHE["by_file"]
    return by_file.get(Path(path).name.lower(), {})


def registry_vouches(name: str, image, va: int, body: Optional[bytes] = None) -> str:
    """Why a call to `name` may go to `va` when nothing else can say so, or "" when it may not. Two cases,
    both proved by a verified registry entry of the same game file at exactly that address:
    * one of the compiler's own array helpers (COMPILER_HELPERS: `??_H@YGXPAXIHP6EPAX0@Z@Z`, the vector
      constructor iterator) whose entry was matched as that same helper (`match` is the symbol's first token
      exactly). Our object file carries its own copy of the helper, which may be built differently (with a
      frame pointer, say); the linker keeps any one copy, so its bytes are no proof and the registry entry is.
    * a destructor without arguments (`??1X@ns@@QAE@XZ`) when the entry is one byte, `ret`: the game calls an
      empty function there (the linker folds every empty one into one copy), so the destructor is empty.
      The placement `operator delete(void*, void*)` (`??3@YAXPAX0@Z`, or a class's own) is taken the same way.
      `body` is the destructor's code when this object file defines it: then it must be that one `ret` too,
      or the object itself shows the destructor is not the empty one."""
    if image is None or not name.startswith("??"):
        return ""
    entry = _registry_entries(image).get(va)
    if entry is None:
        return ""
    token = name.split("@", 1)[0]
    if token in COMPILER_HELPERS and entry["match"] == token:
        return token
    if name.startswith("??1") and name.endswith("@@QAE@XZ") and entry["size"] == 1:
        if body is not None and body != b"\xC3":
            return ""
        if image.read(va, 1) == b"\xC3":
            return "(an empty destructor: one byte, ret)"
    if name.startswith("??3") and name.endswith(("@YAXPAX0@Z", "@SAXPAX0@Z")) and entry["size"] == 1:
        # operator delete(void*, void*), the one that goes with placement new: it can only do nothing
        if body is not None and body != b"\xC3":
            return ""
        if image.read(va, 1) == b"\xC3":
            return "(an empty placement delete: one byte, ret)"
    return ""


def _defined_body(coff: "CoffObject", sym) -> Optional[bytes]:
    """The code of a function this object file defines in a section of its own, or None when the symbol is
    only declared here (or the section holds more than it)."""
    if not getattr(sym, "section", 0) or sym.section < 1 or sym.section > len(coff.sections):
        return None
    sec = coff.sections[sym.section - 1]
    data = getattr(sec, "data", None)
    return bytes(data[sym.value:]) if isinstance(data, (bytes, bytearray)) and sym.value == 0 else None


def same_code_there(coff: "CoffObject", sym, image, va: int) -> bool:
    """True when sym is a function this same object file defines in a section of its own (a template
    instantiation, or a member the compiler writes itself such as operator=), and the original has the
    same bytes at va, the addresses the linker fills in aside. Such a function has no name of ours to
    check the address by; that its whole code is there is the check. The linker may also have folded
    several identical functions into the one at va, which this allows: the bytes are what is called."""
    if image is None or sym is None or sym.section <= 0 or sym.value != 0:
        return False
    sec = coff.sections[sym.section - 1]
    if not (sec.chars & IMAGE_SCN_CNT_CODE) or not (sec.chars & IMAGE_SCN_LNK_COMDAT) or len(sec.data) < 8:
        return False
    there = image.read(va, len(sec.data))
    if there is None:
        return False
    masked = {o + k for (o, _si, _t) in sec.relocs for k in range(4)}
    if len(sec.data) - len(masked) < 4:
        return False
    return all(i in masked or there[i] == sec.data[i] for i in range(len(sec.data)))


# --------------------------------------------------------------------------- #
# Exception frames (the PC build is compiled with /EHsc)
# --------------------------------------------------------------------------- #
# A function with an exception frame pushes the address of a small handler stub the compiler writes for it:
#
#     __ehhandler$f:   mov eax, OFFSET FuncInfo ; jmp ___CxxFrameHandler
#
# FuncInfo (magic 0x19930520, the number of states, the unwind map) and the unwind map's small functions
# (`mov ecx,[ebp-N]; jmp destructor`) are part of what the function compiles to, although they sit outside
# its own bytes. They are checked here, so a frame that destroys the wrong thing on the way out is not
# accepted as a match: a constructor whose base class was written as a member compiles to the same bytes
# and to a different unwind function.

_DTOR_TAILS = ("QAE@XZ", "UAE@XZ", "IAE@XZ", "MAE@XZ")      # public/virtual/protected: void __thiscall ~X()
_DTOR_OF_ADDRESS_CLASS = re.compile(r"^\?\?1Class_(?:[0-9A-Fa-f]{8}_and_)?([0-9A-Fa-f]{8})@(?:[A-Za-z_]\w*@)*@[QUIM]AE@XZ$")
_CTOR_OF_ADDRESS_CLASS = re.compile(r"^\?\?0Class_([0-9A-Fa-f]{8})(?:_and_[0-9A-Fa-f]{8})?@(?:[A-Za-z_]\w*@)*@QAE@[A-Za-z0-9_@$?]*Z$")


def destructor_named_for(name: str) -> Optional[int]:
    """The address in the name of a class that is named for its destructor: `??1Class_004F8590@@QAE@XZ` is
    0x004F8590. A class without type information has no name of its own, and a destructor cannot carry a
    `sub_` name; a class called Class_<address of its destructor> lets a call to that destructor be checked
    like any other address-named call. A class named for another of its functions is simply not checked
    this way (the caller compares the address; a difference is not an error)."""
    m = _DTOR_OF_ADDRESS_CLASS.match(name)
    return int(m.group(1), 16) if m else None


def constructor_named_for(name: str) -> Optional[int]:
    """The same for a constructor: `??0Class_0040E880@@QAE@XZ` is 0x0040E880. A constructor cannot carry a
    `sub_` name either, so a class without type information may be called Class_<address of its constructor>
    and a call to that constructor (any arguments) is then checked against the address. Where a file needs
    both its constructor and its destructor checked (a member or a local built by a real call to the
    constructor: the compiler pushes the arguments before it works out where the object is, which an inline
    constructor that only forwards does not always give), the class is named for both, constructor first:
    Class_0052C260_and_0052C290. Each call is still compared with its own address."""
    m = _CTOR_OF_ADDRESS_CLASS.match(name)
    return int(m.group(1), 16) if m else None


_DELETE_OF_ADDRESS_CLASS = re.compile(r"^\?\?3Class_([0-9A-Fa-f]{8})@(?:[A-Za-z_]\w*@)*@SAXPAX@Z$")


def operator_delete_named_for(name: str) -> Optional[int]:
    """The same for a class's own `operator delete(void*)`: `??3Class_006E9810@@SAXPAX@Z` is 0x006E9810. The
    clean-up of a failed constructor in `new T` calls the class's operator delete as a real function, and an
    operator cannot carry a `sub_` name. A class written only to hold the allocation operators (the base of
    the classes that use them) is named for where its operator delete is."""
    m = _DELETE_OF_ADDRESS_CLASS.match(name)
    return int(m.group(1), 16) if m else None


def import_named(name: str) -> str:
    """The function an import-cell symbol stands for, as an import table spells it, or "": `__imp__atoi` is
    atoi, `__imp__Sleep@4` is Sleep (a C name loses its underscore and its argument-byte suffix),
    `__imp_??2@YAPAXI@Z` keeps its C++ name whole."""
    if not name.startswith("__imp_"):
        return ""
    rest = name[len("__imp_"):]
    if rest.startswith("?"):
        return rest
    if not rest.startswith("_") or len(rest) < 2:
        return ""
    rest = rest[1:]
    at = rest.rfind("@")
    if at > 0 and rest[at + 1:].isdigit():
        rest = rest[:at]
    return rest


def pe_import_name(image, slot_va: int) -> str:
    """The name a PE file imports into the import-address-table slot at slot_va, or "" (not a PE file, not a
    slot, or imported by number). Read from the import directory the file's header names and, for the
    official PC file, from the game's own import descriptors (the header's are the copy protection's:
    pc_reference.py)."""
    d = getattr(image, "data", None)
    if getattr(image, "kind", "") != "pe" or not d:
        return ""
    table = getattr(image, "_import_names", None)
    if table is None:
        table = {}
        try:
            import pc_reference
            pe = pc_reference._Pe(d)
            e_lfanew = struct.unpack_from("<I", d, 0x3C)[0]
            for rva in (struct.unpack_from("<I", d, e_lfanew + 24 + 104)[0],
                        pc_reference.LAYOUT.official_imports_rva if getattr(image, "reference", None) else 0):
                for _dll, fn, slot in (pe.imports(rva) if rva else ()):
                    if not fn.startswith("#"):
                        table.setdefault(slot, fn)
        except (struct.error, ImportError, ValueError):
            pass
        try:
            image._import_names = table
        except AttributeError:
            pass
    return table.get(slot_va, "")


def import_thunk_name(image, va: int) -> str:
    """The import the six bytes at va jump to (`jmp dword ptr [slot]`, the small function a linker writes for
    a call to an import that was not declared __declspec(dllimport)), or ""."""
    b = image.read(va, 6) if image is not None else None
    if not b or len(b) < 6 or b[0] != 0xFF or b[1] != 0x25:
        return ""
    return pe_import_name(image, struct.unpack_from("<I", b, 2)[0])


def vtable_slot_vouches(coff: "CoffObject", sym, fn, target: bytes, image, va: int) -> str:
    """Why the function at va is the virtual function `sym`, or "". The object file compiled here holds the
    class's vtable, and the linker would write sym's address into one slot of it. When the function being
    compared uses that vtable, the original's address for it is known; when the game's type information
    names that vtable for the same class and the original holds va in that same slot, sym is the function
    at va: the original's own vtable says so."""
    if image is None or sym is None:
        return ""
    for sec_no, sec in enumerate(coff.sections, 1):
        if sec.chars & IMAGE_SCN_CNT_CODE:
            continue
        for o, si, typ in sec.relocs:
            if typ != REL_DIR32 or coff.symbols.get(si) is not sym:
                continue
            tables = [(i, v) for i, v in coff.symbols.items()
                      if v is not None and v.section == sec_no and v.value <= o
                      and v.name.startswith("??_7") and v.name.endswith("@@6B@")]
            if not tables:
                continue
            vi, vt = max(tables, key=lambda t: t[1].value)
            for off, fsi, ftyp in fn.relocs:
                if fsi != vi or ftyp != REL_DIR32 or off + 4 > len(target):
                    continue
                if off + 4 > len(fn.code):
                    continue
                there = (struct.unpack_from("<I", target, off)[0]
                         - struct.unpack_from("<i", fn.code, off)[0]) & 0xFFFFFFFF
                slot = image.read(there + (o - vt.value), 4)
                if rtti_class_of_vtable(image, there) == vt.name[4:-3] and slot is not None \
                        and struct.unpack("<I", slot)[0] == va:
                    return (f"(slot {(o - vt.value) // 4} of the vtable 0x{there:08X}, which the game's type "
                            f"information names for this class, holds it)")
    return ""


def rtti_class_of_vtable(image, vt: int) -> str:
    """The decorated class name the run-time type information of the vtable at vt gives
    ("AbstractClassRep@@", "Texture@pure3d@@"), or "" when vt is not a complete object's vtable with type
    information."""
    try:
        col = struct.unpack("<I", image.read(vt - 4, 4))[0]
        signature, offset, _cd, td = struct.unpack("<4I", image.read(col, 16))
        if signature != 0 or offset != 0:
            return ""
        name = (image.read(td + 8, 256) or b"").split(b"\0", 1)[0].decode("latin-1")
    except (struct.error, TypeError):
        return ""
    return name[4:] if name.startswith((".?AV", ".?AU")) and name.endswith("@@") else ""


def rtti_vouches_destructor(name: str, image, va: int) -> str:
    """Why the function at va is the destructor `name` (`??1X@ns@@UAE@XZ`), or "". A destructor of a class
    with virtual functions starts by storing that class's own vtable in the object, and the game's run-time
    type information names the class of every vtable: when the first store of a constant through a register
    in the function at va (before any call or jump; an exception frame's set-up may come first) is a vtable
    whose type information names exactly the class in `name`, it is that class's destructor."""
    if image is None or not name.startswith("??1") or not name.endswith(_DTOR_TAILS):
        return ""
    cls = name[3:-6]
    head = image.read(va, 64)
    if not head:
        return ""
    try:
        import capstone
        from capstone import x86_const as X
    except ImportError:
        return ""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    for n, insn in enumerate(md.disasm(head, va)):
        if n >= 14 or insn.group(capstone.CS_GRP_CALL) or insn.group(capstone.CS_GRP_JUMP) or insn.group(capstone.CS_GRP_RET):
            break
        ops = insn.operands
        if (insn.id == X.X86_INS_MOV and len(ops) == 2 and ops[0].type == X.X86_OP_MEM and ops[0].size == 4
                and ops[0].mem.disp == 0 and ops[0].mem.index == 0 and ops[0].mem.base not in (0, X.X86_REG_ESP, X.X86_REG_EBP)
                and ops[1].type == X.X86_OP_IMM):
            vt = ops[1].imm & 0xFFFFFFFF
            if rtti_class_of_vtable(image, vt) == cls:
                return f"(the function there first stores the vtable 0x{vt:08X}, whose type information names this class)"
            return ""
    return ""


def _data_there(coff: "CoffObject", sym, image, va: int) -> bool:
    """Whether the data symbol this object file defines (a vtable, a constant) has the same bytes as the
    original at va, the pointers inside it aside (the linker fills those in)."""
    if image is None or sym.section < 1:
        return False
    sec = coff.sections[sym.section - 1]
    if sec.chars & IMAGE_SCN_CNT_CODE:
        return False
    later = [o.value for o in coff.symbols.values() if o is not None and o.section == sym.section and o.value > sym.value]
    end = min(later) if later else len(sec.data)
    payload = sec.data[sym.value:end]
    masked = {o - sym.value + k for (o, _si, _t) in sec.relocs if sym.value <= o < end for k in range(4)}
    there = image.read(va, len(payload)) if payload else None
    return there is not None and all(i in masked or there[i] == payload[i] for i in range(len(payload)))


def same_checked_code_there(coff: "CoffObject", sym, image, va: int, known_symbols: Dict[str, int],
                            known_names: Dict[str, int], depth: int = 0, statics: Optional[Dict[str, int]] = None,
                            fn_name: str = "", zero_fill: Optional[Dict[str, Tuple[int, int]]] = None) -> bool:
    """True when sym is a small function this object file defines in a section of its own (a destructor the
    compiler wrote for a class that adds nothing to its base's, or the out-of-line copy of an inline one),
    the original holds the same bytes at va, and everything the function refers to is tied to the same place
    in the original: a function by the rules of _tied, data by its bytes. same_code_there() cannot take
    these: most of their bytes are addresses, so the addresses themselves are what is checked. The linker
    may have folded the function into an identical one of another class; that is the same code."""
    if image is None or sym is None or sym.section <= 0 or sym.value != 0 or depth > 3:
        return False
    sec = coff.sections[sym.section - 1]
    n = len(sec.data)
    if not (sec.chars & IMAGE_SCN_CNT_CODE) or not (sec.chars & IMAGE_SCN_LNK_COMDAT) or not 5 <= n <= 64 or not sec.relocs:
        return False
    there = image.read(va, n)
    if there is None:
        return False
    masked = {o + k for (o, _si, _t) in sec.relocs for k in range(4)}
    if any(i not in masked and there[i] != sec.data[i] for i in range(n)):
        return False
    for o, si, typ in sec.relocs:
        other = coff.symbols.get(si)
        if other is None or typ not in (REL_DIR32, REL_REL32) or o + 4 > n:
            return False
        addend = struct.unpack_from("<i", sec.data, o)[0]
        if typ == REL_REL32:
            target = (va + o + 4 + struct.unpack_from("<i", there, o)[0] - addend) & 0xFFFFFFFF
        else:
            target = (struct.unpack_from("<I", there, o)[0] - addend) & 0xFFFFFFFF
        if statics is not None and static_local_of(fn_name, other, coff):
            # the thunk that destroys a function-local static (`mov ecx, offset x; jmp destructor`, handed to
            # atexit): the static is tied by agreement with the function's own uses of it
            if tie_static(statics, other, image, target)[0] != "ok":
                return False
        elif uninitialized_size(coff, other) is not None:
            if tie_zero_fill(zero_fill, coff, other, image, target)[0] != "ok":
                return False
        elif other.section > 0 and not (coff.sections[other.section - 1].chars & IMAGE_SCN_CNT_CODE):
            if not _data_there(coff, other, image, target):
                return False
        elif _tied(coff, other, image, target, known_symbols, known_names, depth + 1,
                   zero_fill=zero_fill)[0] != "ok":
            return False
    return True


# The global allocation operators have no name of their own to write: `new T` and the clean-up of a failed
# constructor call them by the compiler's fixed names. They are the functions reports/names.json calls
# OperatorNew and OperatorDelete (named from the code: what every `new` and `delete` of the game calls).
GLOBAL_OPERATORS = {"??2@YAPAXI@Z": "OperatorNew", "??3@YAXPAX@Z": "OperatorDelete"}


def static_local_of(fn_name: str, sym, coff: "CoffObject") -> bool:
    """Whether sym is a function-local static of the function compiled as fn_name, or the guard the compiler
    keeps for such statics (`?cache@?1??Lookup@@YAHXZ@4HA`, `?$S1@?1??Lookup@@YAHXZ@4IA`): a data symbol this
    object file defines whose name carries the function's own compiled name."""
    if sym is None or sym.section < 1 or not fn_name.startswith("?") or not sym.name.startswith("?"):
        return False
    if coff.sections[sym.section - 1].chars & IMAGE_SCN_CNT_CODE:
        return False
    # the scope's number: one digit, or letters A-P closed by @ (`?x@?1??f..`, `?x@?M@??f..`)
    if re.match(r"\?[A-Za-z_$][\w$]*@\?(?:[0-9]|[A-P]+@)\?" + re.escape(fn_name) + "@", sym.name):
        return True
    # Inside a static's name the function's name is nested one level deeper, so its name back-references
    # (`@1@` for a name used earlier, as with a class nested in the function's own class) can come out
    # renumbered (`Request@1@` in the function, `Request@2@` in its static). Compare with them masked.
    m = re.match(r"\?[A-Za-z_$][\w$]*@\?(?:[0-9]|[A-P]+@)\?(.+)@[0-9A-Z]+$", sym.name)
    if not m:
        return False
    def mask(name: str) -> str:
        return re.sub(r"(?<=@)[0-9](?=@)", "#", name)
    return mask(m.group(1)) == mask(fn_name)


def tie_static(statics: Dict[str, int], sym, image, va: int) -> Tuple[str, str]:
    """A function-local static has no name the linker could be given: its place is where the original has
    it. So it is tied by agreement: every reference to it, in the function and in its clean-up code, must
    reach one address, that address must be data of the game, and no two statics may share one."""
    prev = statics.setdefault(sym.name, va)
    if prev != va:
        return "bad", (f"the static '{sym.name}' is used for two different original addresses "
                       f"(0x{prev:08X} and 0x{va:08X})")
    if any(n != sym.name and a == va for n, a in statics.items()):
        return "bad", f"two statics of the function land on one original address (0x{va:08X})"
    sec = image.section_of(va) if image is not None else None
    if sec is None or sec.is_code:
        return ("unverified", "") if image is None else ("bad", f"the static '{sym.name}' would be at 0x{va:08X}, which is not data")
    return "ok", ""


# --------------------------------------------------------------------------- #
# Data in the zero-filled tail of a section (issue #420, group 1)
# --------------------------------------------------------------------------- #
# A variable without a start value (a function-local static of an inline function, its guard, a file-scope
# static) is put by the compiler in an uninitialized section (.bss): the object file gives its size and no
# bytes. The linker puts such data where the loader fills the section with zeros, past the bytes the file
# holds. There the original's bytes are known without reading them, but only there: the span must lie wholly
# inside [raw end, virtual end) of a writable data section of a game file known by its exact hash. Missing
# bytes are never read as zero anywhere else.

IMAGE_SCN_CNT_UNINITIALIZED_DATA = 0x00000080
IMAGE_SCN_MEM_EXECUTE = 0x20000000
IMAGE_SCN_MEM_WRITE = 0x80000000

# sha256 of the game file -> (section, raw end, virtual end): the zero-filled tail, as measured on that file.
# PC 1.00.2 (US): .data is VA 0x007B7000, VirtualSize 0x000A67AC, SizeOfRawData 0x00045C00.
ZERO_FILL_TAILS = {
    "1c1dd03ff81592acfa43c45f461fbdc4818503c739cd2f127e0a61fe6a6969c6": (".data", 0x007FCC00, 0x0085D7AC),
}


def zero_fill_tail(image) -> Optional[Tuple[int, int]]:
    """[start, end) of the part of a data section that the loader fills with zeros, or None. Only for a game
    file listed in ZERO_FILL_TAILS by its exact hash, and only when the file's own section header still says
    so: a writable section that is not code, whose VirtualSize is larger than its SizeOfRawData."""
    rec = ZERO_FILL_TAILS.get(getattr(image, "sha256", None) or "") if image is not None else None
    if rec is None or getattr(image, "kind", "") != "pe":
        return None
    name, lo, hi = rec
    for s in getattr(image, "sections", ()):
        if s.name != name:
            continue
        chars = getattr(s, "chars", 0)
        if (s.is_code or not chars & IMAGE_SCN_MEM_WRITE or chars & (IMAGE_SCN_CNT_CODE | IMAGE_SCN_MEM_EXECUTE)
                or s.vsize <= s.raw_size or s.va + s.raw_size != lo or s.va + s.vsize != hi):
            return None
        return lo, hi
    return None


def uninitialized_size(coff: "CoffObject", sym) -> Optional[int]:
    """The size of sym when it is a variable this object file allocates in an uninitialized section (.bss):
    no bytes in the file, no relocations, the size from the section header and the next symbol in the
    section. None for anything else."""
    if sym is None or sym.section < 1 or sym.section > len(coff.sections) or (sym.type & 0xF0) == 0x20:
        return None
    sec = coff.sections[sym.section - 1]
    if not sec.chars & IMAGE_SCN_CNT_UNINITIALIZED_DATA or sec.chars & IMAGE_SCN_CNT_CODE or sec.data or sec.relocs:
        return None
    total = getattr(sec, "size", 0) or 0
    later = [o.value for o in coff.symbols.values() if o is not None and o.section == sym.section and o.value > sym.value]
    end = min(later) if later else total
    if not 0 <= sym.value < end <= total:
        return None
    return end - sym.value


def tie_zero_fill(bases: Optional[Dict[str, Tuple[int, int]]], coff: "CoffObject", sym, image,
                  va: int) -> Tuple[str, str]:
    """("ok" | "bad" | "unverified", why) for an uninitialized variable (uninitialized_size) the original uses
    at va. ok when its whole span lies in the zero-filled tail (zero_fill_tail): both start as zeros. One base
    per symbol across the function, its helpers and its exception frame (bases, shared by all of them), and
    no two symbols may overlap."""
    size = uninitialized_size(coff, sym)
    tail = zero_fill_tail(image)
    if size is None or tail is None or bases is None:
        return "unverified", ""
    if not (tail[0] <= va and va + size <= tail[1]):
        return "unverified", ""
    prev = bases.get(sym.name)
    if prev is not None and prev != (va, size):
        return "bad", (f"'{sym.name}' is used for two different original addresses "
                       f"(0x{prev[0]:08X} and 0x{va:08X})")
    for n, (a, z) in bases.items():
        if n != sym.name and a < va + size and va < a + z:
            return "bad", f"'{sym.name}' and '{n}' would overlap at 0x{max(a, va):08X} in the original"
    bases[sym.name] = (va, size)
    return "ok", ""


# --------------------------------------------------------------------------- #
# Functions known at more than one address (issue #420, group 2)
# --------------------------------------------------------------------------- #

IDENTITIES_FILE = ROOT / "reports" / "address_identities.json"
_IDENTITIES_CACHE: Dict[str, object] = {"stamp": None, "rows": {}}


def _identity_rows() -> Dict[Tuple[str, str], List[dict]]:
    """{(game file name in lower case, decorated name): [{"va", "size", "sha256"}]} from
    reports/address_identities.json, read again whenever the file changes."""
    try:
        st = IDENTITIES_FILE.stat()
        stamp = (str(IDENTITIES_FILE), st.st_mtime_ns, st.st_size)
    except OSError:
        return {}
    with _REGISTRY_LOCK:
        if _IDENTITIES_CACHE["stamp"] != stamp:
            rows: Dict[Tuple[str, str], List[dict]] = {}
            try:
                data = json.loads(IDENTITIES_FILE.read_text(encoding="utf-8"))
                for r in data.get("identities", []):
                    rows.setdefault((str(r["file"]).lower(), str(r["decorated"])), []).append(
                        {"va": int(str(r["va"]), 16), "size": int(r["size"]), "sha256": str(r["sha256"]).lower()})
            except (OSError, ValueError, KeyError, TypeError, AttributeError):
                rows = {}
            _IDENTITIES_CACHE["rows"], _IDENTITIES_CACHE["stamp"] = rows, stamp
        return _IDENTITIES_CACHE["rows"]


def identity_vouches(name: str, image, va: int) -> str:
    """Why the function the object file calls by the exact decorated name `name` may be the one at va, or "".
    reports/address_identities.json lists, for one game file, the addresses where a function of that exact
    name is (the global `operator new` is at two: the game's and the engine libraries' entry), each with the
    size and sha256 of the bytes there. A record ties only its own address, and only while those bytes are
    still what the record says."""
    path = getattr(image, "path", None) if image is not None else None
    if not path or not name:
        return ""
    for r in _identity_rows().get((Path(path).name.lower(), name), ()):
        if r["va"] != va:
            continue
        body = image.read(va, r["size"])
        if body is not None and hashlib.sha256(body).hexdigest() == r["sha256"]:
            return f"(reports/address_identities.json: '{name}' is at 0x{va:08X}, {r['size']} bytes as recorded)"
    return ""


# --------------------------------------------------------------------------- #
# Small functions with no relocations (issue #420, group 3 of the destructor gap)
# --------------------------------------------------------------------------- #

def same_small_code_there(coff: "CoffObject", sym, image, va: int) -> bool:
    """True when sym is a function this object file defines in a COMDAT section of its own, shorter than the
    8 bytes same_code_there() needs, with no relocations at all, and the original has a function of exactly
    that length at va (its extent is known: a verified registry entry of the same game file at va has that
    size) holding exactly the same bytes. Nothing is masked: the whole body is compared."""
    if image is None or sym is None or sym.section <= 0 or sym.value != 0:
        return False
    sec = coff.sections[sym.section - 1]
    n = len(sec.data)
    if not (sec.chars & IMAGE_SCN_CNT_CODE) or not (sec.chars & IMAGE_SCN_LNK_COMDAT) or sec.relocs or not 1 <= n < 8:
        return False
    entry = _registry_entries(image).get(va)
    if entry is None:
        return False
    try:
        if int(entry.get("size")) != n:
            return False
    except (TypeError, ValueError):
        return False
    return image.read(va, n) == sec.data


def _tied(coff: "CoffObject", sym, image, va: int, known_symbols: Dict[str, int],
          known_names: Dict[str, int], depth: int = 0, statics: Optional[Dict[str, int]] = None,
          fn_name: str = "", zero_fill: Optional[Dict[str, Tuple[int, int]]] = None) -> Tuple[str, str]:
    """("ok" | "bad" | "unverified", why) for a symbol the exception-frame data refers to, by the same rules
    as a call in the function itself, plus the type-information check for a destructor."""
    if sym.section == 0 and identity_vouches(sym.name, image, va):
        return "ok", ""
    for want in (address_named(sym.name), known_symbols.get(sym.name), known_names.get(sym.name),
                 known_names.get(qualified_name(sym.name) or underscore_name(sym.name) or ""),
                 known_names.get(GLOBAL_OPERATORS.get(sym.name, ""))):
        if want is not None:
            return ("ok", "") if want == va else ("bad", f"'{sym.name}' is at 0x{want:08X}, but the original's exception "
                                                         f"frame uses 0x{va:08X}")
    if statics is not None and static_local_of(fn_name, sym, coff):
        return tie_static(statics, sym, image, va)
    if uninitialized_size(coff, sym) is not None:
        return tie_zero_fill(zero_fill, coff, sym, image, va)
    if same_code_there(coff, sym, image, va) or registry_vouches(sym.name, image, va, _defined_body(coff, sym)) \
            or same_small_code_there(coff, sym, image, va):
        return "ok", ""
    if rtti_vouches_destructor(sym.name, image, va) or destructor_named_for(sym.name) == va \
            or operator_delete_named_for(sym.name) == va:
        return "ok", ""
    if same_checked_code_there(coff, sym, image, va, known_symbols, known_names, depth, zero_fill=zero_fill):
        return "ok", ""
    return "unverified", ""


def _reloc_at(sec: "CoffSection", off: int):
    for o, si, typ in sec.relocs:
        if o == off:
            return si, typ
    return None


def _symbol_end(coff: "CoffObject", secn: int, start: int) -> int:
    later = [o.value for o in coff.symbols.values() if o is not None and o.section == secn and o.value > start]
    return min(later) if later else len(coff.sections[secn - 1].data)


def eh_frame_check(coff: "CoffObject", hsym, image, h_va: int, known_symbols: Dict[str, int],
                   known_names: Dict[str, int], statics: Optional[Dict[str, int]] = None,
                   zero_fill: Optional[Dict[str, Tuple[int, int]]] = None) -> Tuple[str, str]:
    """("ok" | "bad" | "unverified", why) for a function's exception handler stub `hsym`, which the original
    has at h_va: the stub, its FuncInfo, the unwind map and every unwind function are compared with what the
    original holds there, and every function they reach is tied to its address. Frames with try blocks are
    left unverified (the game's own code has none so far)."""
    U = "unverified", ""
    if image is None or hsym.section < 1:
        return U
    hsec = coff.sections[hsym.section - 1]
    stub = hsec.data[hsym.value:hsym.value + 10]
    r_info, r_cxx = _reloc_at(hsec, hsym.value + 1), _reloc_at(hsec, hsym.value + 6)
    if len(stub) != 10 or stub[0] != 0xB8 or stub[5] != 0xE9 or not r_info or not r_cxx \
            or r_info[1] != REL_DIR32 or r_cxx[1] != REL_REL32:
        return U
    there = image.read(h_va, 10)
    if there is None or there[0] != 0xB8 or there[5] != 0xE9:
        return "bad", f"the original has no exception handler stub (mov eax, FuncInfo; jmp) at 0x{h_va:08X}"
    worst = "ok"

    # the stub's jump: ___CxxFrameHandler, by its name in names.json or as the PE import it jumps through
    cxx = coff.symbols.get(r_cxx[0])
    cxx_va = (h_va + 10 + struct.unpack_from("<i", there, 6)[0] - struct.unpack_from("<i", stub, 6)[0]) & 0xFFFFFFFF
    if cxx is None or cxx.name != "___CxxFrameHandler":
        return U
    verdict, why = _tied(coff, cxx, image, cxx_va, known_symbols, known_names)
    if verdict == "unverified":
        thunk = image.read(cxx_va, 6)
        if thunk and thunk[:2] == b"\xFF\x25" and \
                pe_import_name(image, struct.unpack_from("<I", thunk, 2)[0]) == "__CxxFrameHandler":
            verdict = "ok"
    if verdict == "bad":
        return verdict, why
    if verdict != "ok":
        worst = "unverified"

    # FuncInfo: magic, number of states, unwind map, try blocks, IP-to-state map
    info = coff.symbols.get(r_info[0])
    if info is None or info.section < 1:
        return U
    isec = coff.sections[info.section - 1]
    ioff = info.value + struct.unpack_from("<I", stub, 1)[0]
    mine = isec.data[ioff:ioff + 28]
    info_va = struct.unpack_from("<I", there, 1)[0]
    theirs = image.read(info_va, 28)
    if len(mine) != 28:
        return U
    if theirs is None:
        return "bad", f"the original's handler stub at 0x{h_va:08X} does not point at readable frame data"
    m, t = struct.unpack("<7I", mine), struct.unpack("<7I", theirs)
    if m[0] != t[0] or m[1] != t[1] or m[3] != t[3] or m[5] != t[5]:
        return "bad", (f"the exception frame differs: {m[1]} unwind state(s), {m[3]} try block(s) here; the original "
                       f"(0x{info_va:08X}) has {t[1]} and {t[3]}")
    if m[3] or m[5] or _reloc_at(isec, ioff + 16) or _reloc_at(isec, ioff + 24):
        return U
    states = m[1]
    r_map = _reloc_at(isec, ioff + 8)
    if not states:
        return (worst, "") if not r_map and not t[2] else ("bad", "the exception frame's unwind map differs")
    umap = coff.symbols.get(r_map[0]) if r_map else None
    if umap is None or umap.section < 1 or not t[2]:
        return "bad", "the exception frame's unwind map differs"
    usec = coff.sections[umap.section - 1]
    uoff = umap.value + m[2]
    their_map = image.read(t[2], 8 * states)
    if len(usec.data[uoff:uoff + 8 * states]) != 8 * states:
        return U
    if their_map is None:
        return "bad", "the original's unwind map is not readable"
    for i in range(states):
        to_mine, act_field = struct.unpack_from("<iI", usec.data, uoff + 8 * i)
        to_theirs, act_va = struct.unpack_from("<iI", their_map, 8 * i)
        r_act = _reloc_at(usec, uoff + 8 * i + 4)
        if to_mine != to_theirs or bool(r_act) != bool(act_va):
            return "bad", (f"unwind state {i} differs: it goes to state {to_mine} here and {to_theirs} in the original"
                           if to_mine != to_theirs else f"unwind state {i} runs a function in one and nothing in the other")
        if not r_act:
            continue
        act = coff.symbols.get(r_act[0])
        if act is None or act.section < 1 or not (coff.sections[act.section - 1].chars & IMAGE_SCN_CNT_CODE):
            return U
        asec = coff.sections[act.section - 1]
        start = act.value + act_field
        end = _symbol_end(coff, act.section, start)
        body = asec.data[start:end]
        orig = image.read(act_va, len(body))
        inner = [(o, si, typ) for (o, si, typ) in asec.relocs if start <= o < end]
        masked = {o - start + k for (o, _si, _t) in inner for k in range(4)}
        if not body or orig is None or any(i not in masked and orig[i] != body[i] for i in range(len(body))):
            return "bad", (f"unwind function {i} differs: {body[:12].hex(' ')} here, "
                           f"{(orig or b'')[:12].hex(' ')} in the original at 0x{act_va:08X}")
        for o, si, typ in inner:
            callee = coff.symbols.get(si)
            rel = o - start
            if callee is None or typ not in (REL_DIR32, REL_REL32):
                worst = "unverified"
                continue
            addend = struct.unpack_from("<i", body, rel)[0]
            if typ == REL_REL32:
                target = (act_va + rel + 4 + struct.unpack_from("<i", orig, rel)[0] - addend) & 0xFFFFFFFF
            else:
                target = (struct.unpack_from("<I", orig, rel)[0] - addend) & 0xFFFFFFFF
            verdict, why = _tied(coff, callee, image, target, known_symbols, known_names, statics=statics,
                                 fn_name=hsym.name[len("__ehhandler$"):], zero_fill=zero_fill)
            if verdict == "bad":
                return verdict, why
            if verdict != "ok":
                worst = "unverified"
    return worst, ""


def ends_in_return(code: bytes) -> bool:
    """Whether a function's bytes end in `ret` or `ret n`."""
    return code[-1:] == b"\xC3" or (len(code) >= 3 and code[-3] == 0xC2)


_HEX_BYTES = tuple(f"{i:02X}" for i in range(256))


def compare_function(target: bytes, fn: ObjFunction, coff: CoffObject, fn_va: Optional[int] = None,
                     image=None, known_symbols: Optional[Dict[str, int]] = None,
                     known_names: Optional[Dict[str, int]] = None) -> CompareResult:
    """
    target: original bytes of the function (exact size).
    fn_va / image: the original function's address and a BinaryImage, used to check relocation targets.
    known_names: C++ names that are known to live at one address in this build ("Weapon::Reload" ->
    0x0011E4A0). Code may call such a function by its name and the address is still checked.
    """
    known_symbols = known_symbols or {}
    known_names = known_names or {}
    code = fn.code
    notes: List[str] = []
    if len(target) == len(code) + 1 and target[-1] == 0xCC and code and not ends_in_return(code):
        # A function whose last call never comes back has no `ret`, and whoever measured the original
        # then read the first padding byte after it (int3) as its last instruction. That byte is not
        # the function's.
        target = target[:-1]
        notes.append("The original's last byte is padding (int3) after a function that ends without a return; "
                     "it is not part of the function.")
    n_t, n_c = len(target), len(code)
    status = ["match"] * max(n_t, n_c)
    mismatch: List[str] = []
    checked = unverified = 0
    ext_seen: Dict[str, int] = {}
    statics: Dict[str, int] = {}          # function-local statics and guards -> the one address each is used for
    zero_fill: Dict[str, Tuple[int, int]] = {}   # uninitialized data in the zero-filled tail -> (address, size)

    reloc_slots = {}
    linked_to: Dict[int, tuple] = {}
    for off, si, typ in fn.relocs:
        reloc_slots[off] = (si, typ)

    for off, (si, typ) in sorted(reloc_slots.items()):
        for k in range(4):
            if off + k < len(status):
                status[off + k] = "reloc"
        if off + 4 > n_t or off + 4 > n_c:
            mismatch.append(f"+0x{off:X}: relocation outside the original function")
            for k in range(4):
                if off + k < len(status):
                    status[off + k] = "diff"
            continue
        sym = coff.symbols.get(si)
        addend = struct.unpack_from("<i", code, off)[0]
        orig_field = struct.unpack_from("<I", target, off)[0]
        verdict = "unverified"
        why = ""
        if fn_va is not None and typ in (REL_DIR32, REL_REL32) and sym is not None:
            if typ == REL_DIR32:
                orig_target = orig_field
            else:
                orig_target = (fn_va + off + 4 + struct.unpack_from("<i", target, off)[0]) & 0xFFFFFFFF
            sym_va_in_orig = (orig_target - addend) & 0xFFFFFFFF

            if sym.section == -1 and typ == REL_DIR32:           # absolute symbol, e.g. __except_list (fs:[0])
                expected = (sym.value + addend) & 0xFFFFFFFF
                if orig_field == expected:
                    verdict = "ok"
                else:
                    verdict, why = "bad", f"+0x{off:X}: '{sym.name}' is the constant 0x{expected:X}, but the original has 0x{orig_field:X}"
            elif sym.section == 0 and sym.name == "__except_list" and typ == REL_DIR32:
                # The C run-time library defines __except_list as the absolute value 0: the exception list is
                # the first field of the thread's block, fs:[0]. The linker writes the addend alone.
                expected = addend & 0xFFFFFFFF
                if orig_field == expected:
                    verdict = "ok"
                else:
                    verdict, why = "bad", f"+0x{off:X}: fs:[0x{expected:X}] here, fs:[0x{orig_field:X}] in the original"
            elif sym.name.startswith("__ehhandler$") and sym.section > 0 and typ == REL_DIR32 and addend == 0:
                verdict, why = eh_frame_check(coff, sym, image, orig_target, known_symbols, known_names, statics,
                                              zero_fill)
                if why:
                    why = f"+0x{off:X}: {why}"
            elif sym.section == fn.section:                       # same function / same COMDAT
                expected = (fn_va - fn.offset + sym.value + addend) & 0xFFFFFFFF
                if orig_target == expected:
                    verdict = "ok"
                else:
                    verdict, why = "bad", f"+0x{off:X}: internal reference goes to 0x{orig_target:08X} in the original, 0x{expected:08X} here"
            elif sym.section > 0 and not (coff.sections[sym.section - 1].chars & IMAGE_SCN_CNT_CODE):
                sec = coff.sections[sym.section - 1]
                # Only this symbol's own bytes: stop at the next symbol in the same section.
                later = [o.value for o in coff.symbols.values()
                         if o is not None and o.section == sym.section and o.value > sym.value]
                end = min(later) if later else len(sec.data)
                payload = sec.data[sym.value:end]
                # Pointers inside the data (vtable slots, string tables) are relocated by the
                # linker, so their bytes in the .obj are placeholders: leave them out.
                masked = {o - sym.value + k for (o, _si, _t) in sec.relocs
                          if sym.value <= o < end for k in range(4)}
                if static_local_of(fn.name, sym, coff) and not any(payload):
                    # a function-local static without a start value, or the guard of one: tied by agreement
                    verdict, why = tie_static(statics, sym, image, sym_va_in_orig)
                    if why:
                        why = f"+0x{off:X}: {why}"
                elif image is None:
                    verdict = "unverified"
                elif not payload and address_named(sym.name) is not None:
                    # A global defined here without start bytes (its start-up code is what is being checked)
                    # and named for an address: the name says where it is, as for a global defined elsewhere.
                    if address_named(sym.name) == sym_va_in_orig:
                        verdict = "ok"
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: '{sym.name}' is named for 0x{address_named(sym.name):08X}, "
                                               f"but the original uses 0x{sym_va_in_orig:08X} here")
                elif not payload and uninitialized_size(coff, sym) is not None:
                    # a variable without bytes in the object file (.bss): tied where the original's bytes are
                    # zeros that the loader fills in (zero_fill_tail), one address per symbol
                    verdict, why = tie_zero_fill(zero_fill, coff, sym, image, sym_va_in_orig)
                    if why:
                        why = f"+0x{off:X}: {why}"
                elif not payload:
                    verdict = "unverified"
                else:
                    orig_bytes = image.read(sym_va_in_orig, len(payload))
                    if orig_bytes is None:
                        verdict = "unverified"
                    elif all(i in masked or orig_bytes[i] == payload[i] for i in range(len(payload))):
                        verdict = "ok"
                    else:
                        verdict = "bad"
                        why = (f"+0x{off:X}: '{sym.name}' data differs from what the original references at "
                               f"0x{sym_va_in_orig:08X} ({payload[:16].hex(' ')} vs {orig_bytes[:16].hex(' ')})")
            else:                                                 # external symbol (or another code section)
                prev = ext_seen.get(sym.name)
                if prev is not None and prev != sym_va_in_orig:
                    verdict, why = "bad", f"+0x{off:X}: '{sym.name}' is used for two different original addresses"
                elif address_named(sym.name) is not None:
                    want = address_named(sym.name)
                    if want == sym_va_in_orig:
                        verdict = "ok"
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: '{sym.name}' is named for 0x{want:08X}, but the "
                                               f"original uses 0x{sym_va_in_orig:08X} here")
                elif sym.name in known_symbols:
                    if known_symbols[sym.name] == sym_va_in_orig:
                        verdict = "ok"
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: '{sym.name}' is 0x{known_symbols[sym.name]:08X}, but the "
                                               f"original uses 0x{sym_va_in_orig:08X} here")
                elif sym.name in known_names:          # names.json gave this exact decorated name
                    want = known_names[sym.name]
                    if want == sym_va_in_orig:
                        verdict = "ok"
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: '{sym.name}' is at 0x{want:08X}, but the original "
                                               f"uses 0x{sym_va_in_orig:08X} here")
                elif sym.section == 0 and identity_vouches(sym.name, image, sym_va_in_orig):
                    verdict = "ok"          # one of the addresses on record for exactly this decorated name
                    notes.append(f"+0x{off:X}: '{sym.name}' is the function at 0x{sym_va_in_orig:08X} "
                                 f"{identity_vouches(sym.name, image, sym_va_in_orig)}")
                elif GLOBAL_OPERATORS.get(sym.name) in known_names:
                    want = known_names[GLOBAL_OPERATORS[sym.name]]
                    if want == sym_va_in_orig:
                        verdict = "ok"
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: the global '{GLOBAL_OPERATORS[sym.name]}' is at 0x{want:08X}, but "
                                               f"the original calls 0x{sym_va_in_orig:08X} here")
                elif (qualified_name(sym.name) or underscore_name(sym.name)) in known_names:
                    want = known_names[qualified_name(sym.name) or underscore_name(sym.name)]
                    if want == sym_va_in_orig:
                        verdict = "ok"
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: '{qualified_name(sym.name) or underscore_name(sym.name)}' is at 0x{want:08X}, but "
                                               f"the original uses 0x{sym_va_in_orig:08X} here")
                elif same_code_there(coff, sym, image, sym_va_in_orig):
                    verdict = "ok"          # a compiler-made or template function compiled here: same bytes there
                elif same_small_code_there(coff, sym, image, sym_va_in_orig):
                    verdict = "ok"          # under 8 bytes, no relocations: the whole body equals the one there
                elif registry_vouches(sym.name, image, sym_va_in_orig, _defined_body(coff, sym)):
                    verdict = "ok"
                    notes.append(f"+0x{off:X}: '{sym.name}' accepted via registry helper 0x{sym_va_in_orig:08X} "
                                 f"{registry_vouches(sym.name, image, sym_va_in_orig, _defined_body(coff, sym))}")
                elif sym.section == 0 and typ == REL_DIR32 and addend == 0 and import_named(sym.name) \
                        and pe_import_name(image, sym_va_in_orig):
                    # An imported function (__declspec(dllimport)): the slot the original reads must be the
                    # slot of the import with this very name.
                    there = pe_import_name(image, sym_va_in_orig)
                    if there == import_named(sym.name) or (there and sym.name == "__imp_" + there):
                        # the second: a library that exports the decorated name itself (Bink's
                        # `_BinkSetVolume@12`), so the import table spells the symbol's own text
                        verdict = "ok"
                    elif qualified_name(import_named(sym.name)) == there:
                        # the right function declared without extern "C": the same bytes, but a name the
                        # import table does not have, so it is left unchecked instead of accepted
                        verdict = "unverified"
                        notes.append(f"+0x{off:X}: '{there}' is a C function: declare it extern \"C\" and the "
                                     "import is checked by its name")
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: '{import_named(sym.name)}' is imported here, but the "
                                               f"original uses the import slot of '{there}' (0x{sym_va_in_orig:08X})")
                elif sym.section == 0 and destructor_named_for(sym.name) == sym_va_in_orig:
                    verdict = "ok"
                elif sym.section == 0 and constructor_named_for(sym.name) == sym_va_in_orig:
                    verdict = "ok"
                elif sym.section == 0 and operator_delete_named_for(sym.name) == sym_va_in_orig:
                    verdict = "ok"
                elif sym.section == 0 and sym.name.startswith("_") and "@" not in sym.name \
                        and import_thunk_name(image, sym_va_in_orig):
                    # A C function reached through the linker's `jmp [import slot]`: the slot must be the
                    # import of this very name.
                    there = import_thunk_name(image, sym_va_in_orig)
                    if there == sym.name[1:]:
                        verdict = "ok"
                    else:
                        verdict, why = "bad", (f"+0x{off:X}: '{sym.name[1:]}' is called here, but the original "
                                               f"calls the import '{there}' (through 0x{sym_va_in_orig:08X})")
                elif sym.section == 0 and vtable_slot_vouches(coff, sym, fn, target, image, sym_va_in_orig):
                    verdict = "ok"
                    notes.append(f"+0x{off:X}: '{sym.name}' is the function at 0x{sym_va_in_orig:08X} "
                                 f"{vtable_slot_vouches(coff, sym, fn, target, image, sym_va_in_orig)}")
                elif same_checked_code_there(coff, sym, image, sym_va_in_orig, known_symbols, known_names,
                                             statics=statics, fn_name=fn.name, zero_fill=zero_fill):
                    verdict = "ok"          # a small compiler-written function: same bytes there, every address in it tied
                elif sym.section == 0 and rtti_vouches_destructor(sym.name, image, sym_va_in_orig):
                    verdict = "ok"
                    notes.append(f"+0x{off:X}: '{sym.name}' is the destructor at 0x{sym_va_in_orig:08X} "
                                 f"{rtti_vouches_destructor(sym.name, image, sym_va_in_orig)}")
                else:
                    verdict = "unverified"
                ext_seen.setdefault(sym.name, sym_va_in_orig)
        elif typ not in (REL_DIR32, REL_REL32):
            notes.append(f"+0x{off:X}: relocation type 0x{typ:X} not checked")

        if verdict == "ok":
            checked += 1
            # Proven: the linker writes the same address the original has, so these bytes match.
            # Index each byte once. Looking up the nearest earlier relocation at every
            # linked byte made building the diff quadratic in the number of references.
            link = (source_name(sym.name), f"0x{orig_target:08X}")
            for k in range(4):
                status[off + k] = "linked"
                linked_to[off + k] = link
        elif verdict == "bad":
            mismatch.append(why)
            for k in range(4):
                status[off + k] = "diff"
        else:
            unverified += 1
            if sym is not None:
                notes.append(f"+0x{off:X}: '{sym.name}' could not be tied to the original's address"
                             + (f" 0x{orig_target:08X}" if fn_va is not None and typ in (REL_DIR32, REL_REL32) else ""))

    matched = 0
    details = []
    for i in range(max(n_t, n_c)):
        t = target[i] if i < n_t else None
        c = code[i] if i < n_c else None
        st = status[i]
        if t is None or c is None:
            st = "diff"
        elif st == "match" and t != c:
            st = "diff"
        if st in ("match", "reloc", "linked") and i < n_t:
            matched += 1
        d = {"idx": i, "target": _HEX_BYTES[t] if t is not None else "--",
             "compiled": _HEX_BYTES[c] if c is not None else "--", "status": st}
        if st == "linked":
            d["symbol"], d["address"] = linked_to[i]
        details.append(d)
    if n_c != n_t:
        notes.append(f"Compiled function is {n_c} bytes; the original is {n_t} bytes.")
    exact = n_c == n_t and matched == n_t and not mismatch
    hard = (find_hardcoded_addresses(code, set(reloc_slots), image, reviewed_numbers(image, fn_va))
            if image is not None else [])
    return CompareResult(exact, matched, n_t, n_c, details, checked, unverified, mismatch, notes, hard)


NUMBERS_FILE = ROOT / "reports" / "numbers_not_addresses.json"


def reviewed_numbers(image, fn_va: Optional[int]) -> set:
    """The values reports/numbers_not_addresses.json lists for this function: plain numbers that happen to
    fall inside the program's address range (Unicode's limit 0x10FFFF in the Xbox game's text code, say).
    Each is listed for one function of one game file, with the reason, after someone looked at it."""
    if fn_va is None or image is None or not getattr(image, "path", None):
        return set()
    try:
        rows = json.loads(NUMBERS_FILE.read_text(encoding="utf-8")).get("numbers", [])
    except (OSError, ValueError):
        return set()
    out = set()
    for r in rows:
        try:
            if str(r["file"]).lower() == image.path.name.lower() and int(str(r["va"]), 16) == fn_va:
                out.add(int(str(r["value"]), 16))
        except (KeyError, TypeError, ValueError):
            pass
    return out


def find_hardcoded_addresses(code: bytes, reloc_offsets: set, image, numbers: Optional[set] = None) -> List[str]:
    """
    Operands in the compiled code that hold a literal address inside the original image without a
    relocation, e.g. `*(int*)0x00419E48` or `return 0x0085AEF4;`. They can match bytes, but they are
    not reconstructed source (the address only exists in the 2006 binary), so they block VERIFIED.
    """
    try:
        import capstone
        from capstone import x86_const as X
    except ImportError as e:
        # Never skip this check silently: without it a hard-coded address would count as verified.
        raise RuntimeError("The Capstone disassembler is required: pip install capstone") from e
    lo = min(s.va for s in image.sections) if image.sections else 0
    hi = max(s.va + max(s.vsize, s.raw_size) for s in image.sections) if image.sections else 0
    lo = max(lo, image.image_base + 0x1000)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    out = []
    for insn in md.disasm(code, 0):
        if insn.group(capstone.CS_GRP_JUMP) or insn.group(capstone.CS_GRP_CALL):
            continue
        for op in insn.operands:
            val = None
            if op.type == X.X86_OP_IMM and op.size == 4:
                val = op.imm & 0xFFFFFFFF
                if numbers and val in numbers:
                    continue                    # a number someone looked at, not an address (never memory at it)
            elif op.type == X.X86_OP_MEM and op.mem.base == 0 and op.mem.index == 0:
                val = op.mem.disp & 0xFFFFFFFF
            if val is None or not (lo <= val < hi):
                continue
            raw = struct.pack("<I", val)
            pos = code.find(raw, insn.address, insn.address + insn.size)
            if pos != -1 and pos not in reloc_offsets:
                out.append(f"+0x{insn.address:X}: {insn.mnemonic} {insn.op_str}")
    return out


# --------------------------------------------------------------------------- #
# One-call API
# --------------------------------------------------------------------------- #

SSE_FLAG = "/arch:SSE"


# Instructions the 2003 compiler writes only under /arch:SSE: it then targets the Pentium III, whose
# conditional moves and flag-setting float compares it uses too. Without it, it compares with
# fcom/fnstsw and never writes these (none occur in the Xbox code built without /arch:SSE).
P6_ONLY = ("cmov", "fcomi", "fcompi", "fcomip", "fucomi", "fucompi", "fucomip")   # the disassembler spells the popping forms fcompi/fucompi


def uses_sse(target: Optional[bytes]) -> bool:
    """True when the function's own instructions show it was built with /arch:SSE: it uses the SSE
    registers (xmm0-xmm7), a conditional move, or an fcomi-style compare."""
    if not target:
        return False
    try:
        import capstone
    except ImportError:
        return False
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    return any("xmm" in insn.op_str or insn.mnemonic.startswith(P6_ONLY)
               for insn in md.disasm(bytes(target), 0))


# The C++ exception frame the compiler writes under /EHsc when a function has an object to destroy
# while unwinding: it reads and replaces the exception list at fs:[0]. A function without one compiles
# the same with or without /EHsc unless the source has such an object, so /EHsc stays off unless the
# function's bytes show a frame (examiner, round Q32-Q43: none in the Xbox game or engine code).
EH_FRAME = re.compile(rb"\x64(?:[\xA1\xA3]|[\x89\x8B][\x05\x0D\x15\x1D\x25\x2D\x35\x3D])\x00\x00\x00\x00")


def has_eh_frame(target: Optional[bytes]) -> bool:
    """True when the function's bytes read or set the exception list at fs:[0] (mov r32, fs:[0] or
    mov fs:[0], r32)."""
    return bool(target) and EH_FRAME.search(bytes(target)) is not None


def verify_line_options(text: str) -> Dict[str, str]:
    """--match and --flags from a '// verify: python portal/verify.py ...' line at the top of a file: a file
    whose function can't be picked by its own name (a template instantiation, a compiler helper) or that
    is built without one of the usual flags says so there. {} when there is no such line."""
    import shlex
    m = re.search(r"^//\s*verify:\s*(.*)$", text, re.M)
    if not m:
        return {}
    try:
        words = shlex.split(m.group(1).split("   (")[0])
    except ValueError:
        return {}
    out = {}
    for flag, key in (("--match", "match"), ("--flags", "flags")):
        if flag in words[:-1]:
            out[key] = words[words.index(flag) + 1]
    return out


# Compile as C, not C++: for the public C libraries inside the engine (zlib, libpng; SPEC-014 section 5),
# whose published source is C and does not compile as C++.
C_FLAG = "/TC"


def allowed_flags(own: str, asked: str) -> str:
    """'' when the flags asked for are the function's own flags, fewer of them, /G7 in place of /G6, or
    /arch:SSE added (a unit built without /EHsc, say) or /TC added (a C library); otherwise why not. Nothing else may reach the compiler from a submission."""
    words = str(asked).split()
    ok = set(str(own).split()) | {SSE_FLAG, C_FLAG, "/GL"}     # /GL: link-time code generation, as the PC game was built
    if "/G6" in ok:
        ok.add("/G7")           # the other processor tuning: some PC functions only match with it (flag_options)
    if not words or len(set(words)) != len(words) or any(w not in ok for w in words) \
            or ("/G6" in words and "/G7" in words):
        return (f"flags: only the function's own flags ({own}), fewer of them, /G7 in place of /G6, "
                f"{SSE_FLAG}, {C_FLAG} or /GL.")
    return ""


PC_G6 = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
PC_G7 = PC_G6.replace("/G6", "/G7")


def prefer_g6_tie(best: dict, trial: dict) -> bool:
    """Keep the old diagnostic on equal misses after swapping the default PC trial order."""
    return (best.get("flags") == PC_G7 and trial.get("flags") == PC_G6
            and not best.get("verified") and not trial.get("verified")
            and best.get("matched_bytes") == trial.get("matched_bytes"))


def flag_options(bin_name: str, flags: str, target: Optional[bytes] = None,
                 va: Optional[int] = None, *, automatic: bool = False) -> List[str]:
    """The flag sets to try for one function. Recorded and custom settings retain their order.

    Automatic checks of ordinary PC game code try /G7 first (docs/COMPILER_NOTES.md).
    /G6 stays available for exceptions and for scoring near misses. The Xbox builds (retail and
    prototype) also try /arch:SSE when the function's own instructions show it (uses_sse): parts of
    the game were built for the console's Pentium III that way, and the compiler never writes those
    instructions without it. They also try without /EHsc when the function has no exception frame
    (has_eh_frame): the Xbox code was built without it. PC functions in 0x00649570..0x00702E14 were
    built without /EHsc too (issue #435 section 4's flag map) and try the set without it when their
    own bytes show no exception frame. The portal, the command-line checks and the re-verifier all
    use this. For automatic checks of ordinary PC functions in that four-profile range,
    try /G7 first and keep both no-/EHsc fallbacks in their original order."""
    if (automatic and bin_name == "pc" and flags == PC_G6 and target
            and va is not None and 0x00401000 <= va < 0x006433E0):
        return [PC_G7, PC_G6]
    opts = [flags]
    if bin_name == "pc" and "/G6" in flags:
        opts.append(flags.replace("/G6", "/G7"))
    if bin_name in ("xb", "proto") and "/arch:" not in flags and uses_sse(target):
        opts.append(flags + " " + SSE_FLAG)
    if bin_name in ("xb", "proto") and " /EHsc" in flags and target and not has_eh_frame(target):
        opts += [o.replace(" /EHsc", "") for o in list(opts)]       # queues built before /EHsc was dropped
    if bin_name == "pc" and va is not None and 0x00649570 <= va <= 0x00702E14 \
            and " /EHsc" in flags and target and not has_eh_frame(target):
        opts += [o.replace(" /EHsc", "") for o in list(opts)]
        if automatic and flags == PC_G6:
            opts[:2] = [PC_G7, PC_G6]
    return opts


def verify_submission(cpp_code: str, target: bytes, flags: str, match_substr: str = "",
                      fn_va: Optional[int] = None, image=None, known_symbols: Optional[Dict[str, int]] = None,
                      include_dirs: Optional[Sequence[Path]] = None, bin_dir: Optional[Path] = None,
                      known_names: Optional[Dict[str, int]] = None) -> dict:
    """Returns {"ok": False, "compiler_error": ...} or {"ok": True, ...CompareResult fields, compiled_sym, compiled_hex}.
    Flags with /GL: built the way the PC game was, with link-time code generation (ltcg_verify.py)."""
    lost = _lost(target, fn_va, image)
    if lost:
        return lost
    if "/GL" in flags.split():
        import ltcg_verify
        return ltcg_verify.verify_ltcg(cpp_code, target, flags, match_substr, fn_va=fn_va, image=image,
                                       known_symbols=known_symbols, include_dirs=include_dirs, bin_dir=bin_dir,
                                       known_names=known_names)
    cr = compile_cpp(cpp_code, flags, include_dirs=include_dirs, bin_dir=bin_dir)
    return _verify_compiled(cr, target, match_substr, fn_va, image, known_symbols, known_names)


def verify_many(codes: Sequence[str], target: bytes, flags: str, match_substr: str = "",
                fn_va: Optional[int] = None, image=None, known_symbols: Optional[Dict[str, int]] = None,
                include_dirs: Optional[Sequence[Path]] = None, bin_dir: Optional[Path] = None,
                known_names: Optional[Dict[str, int]] = None, jobs: int = 1) -> List[dict]:
    """verify_submission for many sources against one function, compiled together (compile_many). Each
    result is the one verify_submission gives for that source alone."""
    if "/GL" in flags.split():
        return [verify_submission(c, target, flags, match_substr, fn_va=fn_va, image=image,
                                  known_symbols=known_symbols, include_dirs=include_dirs, bin_dir=bin_dir,
                                  known_names=known_names) for c in codes]
    lost = _lost(target, fn_va, image)
    if lost:
        return [dict(lost) for _ in codes]
    crs = compile_many(codes, flags, include_dirs=include_dirs, bin_dir=bin_dir, jobs=jobs)
    return [_verify_compiled(cr, target, match_substr, fn_va, image, known_symbols, known_names) for cr in crs]


def _lost(target: bytes, fn_va: Optional[int], image) -> Optional[dict]:
    lost = image.unrestored_in(fn_va, len(target)) if fn_va is not None and hasattr(image, "unrestored_in") else []
    if lost:
        return {"ok": False, "compiler_error":
                f"0x{fn_va:08X} cannot be checked: at 0x{lost[0]:08X} the protection-removed copy holds a call or an "
                "address of its own in place of the game's bytes, and the official file is encrypted there "
                "(docs/GAME_VERSIONS.md)."}
    return None


def _verify_compiled(cr: CompileResult, target: bytes, match_substr: str, fn_va: Optional[int], image,
                     known_symbols: Optional[Dict[str, int]], known_names: Optional[Dict[str, int]]) -> dict:
    if not cr.ok:
        return {"ok": False, "compiler_error": cr.error, "policy_violation": cr.policy_violation}
    try:
        coff = CoffObject(cr.obj)
    except ValueError as e:
        return {"ok": False, "compiler_error": f"Could not read the compiled object: {e}"}
    own_name = next((n for n, a in (known_names or {}).items() if a == fn_va), "") if fn_va is not None else ""
    fn, why = select_function(coff.functions(), match_substr, own_name)
    if fn is None:
        return {"ok": False, "compiler_error": why}
    res = compare_function(target, fn, coff, fn_va=fn_va, image=image, known_symbols=known_symbols,
                           known_names=known_names)
    out = {"ok": True, **res.as_dict(), "compiled_sym": fn.name,
           "compiled_hex": fn.code.hex(" ").upper()}
    if fn_va is not None and hasattr(image, "uses_copy") and image.uses_copy(fn_va, len(target)):
        out["ref"] = "unprotected"          # bytes the official PC file does not hold (pc_reference.py)
    return out
