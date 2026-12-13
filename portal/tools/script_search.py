#!/usr/bin/env python3
"""
Search inside the game's scripts, and look a script command up.

The portal's Game Scripts tab shows one script at a time. A modder's first question is usually the other
way round: "which scripts call SpawnVehicle, and how?" This reads the readable TorqueScript of every
script under binaries/scripts_and_data/ (your own copy of the game: docs/SCRIPTS.md) and finds a word or a
piece of text in all of them, with the lines it is on.

    python portal/tools/script_search.py SpawnVehicle
    python portal/tools/script_search.py "S02_01" --version pc
    python portal/tools/script_search.py --command AddHealth        # what the program registers under that name

Line numbers here are lines of the script's own text, as the tab's Download gives it; the tab itself shows a
compiled script under a four-line note, and counts those too.

The text of each script is worked out once and kept in binaries/scripts_and_data/.search_text.json (never
committed; binaries/ is ignored by Git), per file (size and modification time), so only a changed file is
read again. Nothing from the game's files is written anywhere else.

A script command is a C++ function the program registers under a name when it starts
(portal/tools/script_commands.py). For a word that is one, this also says how many arguments it takes, what
it gives back, where its function is in the PC game and what the matched code does. Those come from the
project's own reports (reports/script_bindings.json, script_typed_bindings.json, names.json and the
registry), not from the game's files.
"""
from __future__ import annotations

import argparse
import json
import sys
import zlib
from pathlib import Path
from typing import Callable, Dict, Iterable, List, Optional

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
if str(HERE) not in sys.path:
    sys.path.insert(0, str(HERE))

CACHE_NAME = ".search_text.json"
SCRIPT_EXTS = (".cso", ".dso", ".dtr", ".cs")
FILES_SHOWN = 200           # files listed for one search
LINES_PER_FILE = 6          # lines shown under a file
LINE_CHARS = 220            # a shown line is cut to this
COMMANDS_SHOWN = 6          # commands of the same name in different classes
SHORTEST = 2                # a search needs at least this many characters


# --------------------------------------------------------------------------- finding text
def find(texts: Dict[str, str], q: str, paths: Optional[Iterable[str]] = None,
         first_line: Optional[Dict[str, int]] = None) -> dict:
    """Every file whose text holds q (letter case ignored), in the order of `paths`, with the lines it is on.
    first_line: for a file shown with lines above its text (the portal's tab puts a note on top of a compiled
    script), how many, so the line numbers are the ones on screen.

    {"files": n, "lines": n, "hits": [{"path", "count", "lines": [{"line", "text"}]}], "more": files left out}"""
    needle = (q or "").strip().lower()
    hits: List[dict] = []
    files = lines = 0
    if len(needle) < SHORTEST:
        return {"files": 0, "lines": 0, "hits": [], "more": 0}
    for path in (paths if paths is not None else sorted(texts, key=str.lower)):
        text = texts.get(path) or ""
        if needle not in text.lower():
            continue
        shown, count = [], 0
        for no, line in enumerate(text.split("\n"), 1 + (first_line or {}).get(path, 0)):
            if needle in line.lower():
                count += 1
                if len(shown) < LINES_PER_FILE:
                    shown.append({"line": no, "text": line.strip()[:LINE_CHARS]})
        files += 1
        lines += count
        if len(hits) < FILES_SHOWN:
            hits.append({"path": path, "count": count, "lines": shown})
    return {"files": files, "lines": lines, "hits": hits, "more": files - len(hits)}


# --------------------------------------------------------------------------- the kept text
def names_mark(names: Optional[dict]) -> int:
    """A number that changes when the names a folder's scripts are shown with change (a new game file in
    binaries/ recovers more names, and then the kept text is out of date)."""
    return zlib.crc32(repr(sorted((names or {}).items())).encode("utf-8", "replace"))


def read_cache(path: Path) -> dict:
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return {"names": {}, "files": {}}
    if not isinstance(data, dict) or not isinstance(data.get("files"), dict):
        return {"names": {}, "files": {}}
    data.setdefault("names", {})
    return data


def write_cache(path: Path, data: dict) -> None:
    try:
        tmp = path.with_name(path.name + ".tmp")
        tmp.write_text(json.dumps(data), encoding="utf-8")
        tmp.replace(path)
    except OSError:
        pass                                   # the search still works from memory


def build_texts(files: List[dict], text_of: Callable[[str], str], marks: Dict[str, int], cache_file: Path,
                progress: Optional[Callable[[int, int], None]] = None) -> Dict[str, str]:
    """The readable text of every file in `files` ({"path", "version", "key": [size, mtime]}), from the kept
    copy where the file and its folder's names are unchanged, and from text_of(path) otherwise."""
    marks = {str(k): v for k, v in marks.items()}
    cache = read_cache(cache_file)
    old, old_marks = cache["files"], cache["names"]
    texts: Dict[str, str] = {}
    kept: Dict[str, list] = {}
    changed = False
    for n, f in enumerate(files, 1):
        path, version = f["path"], f["version"]
        hit = old.get(path)
        if (isinstance(hit, list) and len(hit) == 3 and hit[:2] == list(f["key"])
                and old_marks.get(version) == marks.get(version)):
            text = hit[2]
        else:
            try:
                text = text_of(path) or ""
            except Exception as e:  # noqa: BLE001 - one odd file shouldn't stop the search
                text = f"// could not be read: {e}"
            changed = True
        texts[path] = text
        kept[path] = list(f["key"]) + [text]
        if progress:
            progress(n, len(files))
    if changed or set(kept) != set(old) or old_marks != marks:
        write_cache(cache_file, {"names": marks, "files": kept})
    return texts


# --------------------------------------------------------------------------- script commands
def _args(fewest: int, most: int, cls: str) -> str:
    """How many arguments a script gives: the program's counts include the command's own name, and the
    object for a class's command."""
    own = 2 if cls else 1
    lo, hi = max(0, fewest - own), max(0, most - own)
    if lo == hi:
        return "no arguments" if lo == 0 else ("1 argument" if lo == 1 else f"{lo} arguments")
    return f"{lo} to {hi} arguments"


def load_commands(reports: Path = ROOT / "reports", entries: Optional[dict] = None) -> List[dict]:
    """Every script command the project knows: {"class", "name", "arguments", "returns", "prototype", "pc",
    "matched", "what"}. Read from the project's reports; empty when they are missing. entries: the registry's
    entries when the caller has them in memory already (the file is large)."""
    def read(name: str) -> dict:
        try:
            return json.loads((reports / name).read_text(encoding="utf-8"))
        except (OSError, ValueError):
            return {}

    plain = (read("script_bindings.json").get("versions") or {}).get("xb") or []
    typed = (read("script_typed_bindings.json").get("versions") or {}).get("pc") or {}
    names = read("names.json").get("names") or {}
    if entries is None:
        entries = read("verified_registry.json").get("entries") or {}
    pc_of = {v.get("name"): k[3:] for k, v in names.items() if k.startswith("pc:") and isinstance(v, dict)}

    def state(va: Optional[str]) -> dict:
        e = entries.get("pc:0x" + va[2:].upper()) if va else None
        return {"pc": va or "", "matched": bool(e), "what": (e or {}).get("what") or ""}

    out: List[dict] = []
    seen = set()
    for c in typed.get("typed") or []:
        cls, name = c.get("class") or "", c.get("name") or ""
        seen.add((cls.lower(), name.lower()))
        out.append({"class": cls, "name": name, "returns": c.get("returns") or "",
                    "arguments": _args(c.get("fewest", 0), c.get("most", 0), cls),
                    "prototype": c.get("prototype") or "", **state(c.get("function"))})
    for c in plain:
        cls, name = c.get("class") or "", c.get("name") or ""
        if (cls.lower(), name.lower()) in seen:
            continue
        seen.add((cls.lower(), name.lower()))
        va = pc_of.get(f"Script::{cls}_{name}" if cls else f"Script::{name}")
        out.append({"class": cls, "name": name, "returns": c.get("returns") or "",
                    "arguments": _args(c.get("fewest", 0), c.get("most", 0), cls), "prototype": "", **state(va)})
    return out


def command_help(q: str, commands: List[dict]) -> List[dict]:
    """The commands called q: Name, Class::Name or Class_Name, letter case ignored."""
    w = (q or "").strip().lower().rstrip("(").strip()
    if not w:
        return []
    hits = [c for c in commands
            if w == c["name"].lower()
            or (c["class"] and w in (f"{c['class']}::{c['name']}".lower(), f"{c['class']}_{c['name']}".lower()))]
    hits.sort(key=lambda c: (c["class"].lower(), c["name"].lower()))
    return hits[:COMMANDS_SHOWN]


def describe(c: dict) -> str:
    """One command in a sentence or two."""
    name = f"{c['class']}::{c['name']}" if c["class"] else c["name"]
    gives = {"void": "gives nothing back", "": "", "bool": "gives back yes or no", "int": "gives back a whole number",
             "float": "gives back a number", "string": "gives back text"}.get(c["returns"], f"gives back {c['returns']}")
    parts = [f"{name}: script command, {c['arguments']}" + (f", {gives}" if gives else "") + "."]
    if c["prototype"]:
        parts.append(f"Bound to: {c['prototype']}.")
    if c["pc"]:
        parts.append(f"PC function {c['pc']} ({'matched' if c['matched'] else 'not matched yet'}).")
    if c["what"]:
        parts.append(f"What the matched code does: {c['what']}")
    return " ".join(parts)


# --------------------------------------------------------------------------- command line
def _version(rel: Path) -> str:
    return rel.parts[0] if len(rel.parts) > 1 else "uploads"


def folder_texts(scripts_dir: Path, bin_dir: Path, progress=None) -> Dict[str, str]:
    """The text of every script under scripts_dir, as the portal shows it (the command line's own way in)."""
    import torque_script as TS
    paths = sorted((p for p in scripts_dir.rglob("*") if p.is_file() and p.suffix.lower() in SCRIPT_EXTS),
                   key=lambda p: str(p).lower())
    by_version: Dict[str, list] = {}
    for p in paths:
        by_version.setdefault(_version(p.relative_to(scripts_dir)), []).append(p)
    names = {v: TS.names_for([p for p in ps if p.suffix.lower() != ".dtr"], bin_dir) for v, ps in by_version.items()}

    def text_of(rel: str) -> str:
        p = scripts_dir / rel
        raw, ext = p.read_bytes(), p.suffix.lower()
        if ext == ".cs":
            return raw.decode("latin-1")
        if ext == ".dtr":
            from cso_dso_dtr_decompiler import verify_and_decompile_dtr
            res = verify_and_decompile_dtr(raw, p.name, bin_dir)
            return res.get("decompiled_code", "") if res.get("ok") else f"// {p.name}: {res.get('error')}"
        return TS.decompile(raw, names[_version(Path(rel))])

    files = [{"path": p.relative_to(scripts_dir).as_posix(), "version": _version(p.relative_to(scripts_dir)),
              "key": [p.stat().st_size, p.stat().st_mtime_ns]} for p in paths]
    return build_texts(files, text_of, {v: names_mark(n) for v, n in names.items()}, scripts_dir / CACHE_NAME, progress)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("text", nargs="?", help="the word or text to look for (letter case ignored)")
    ap.add_argument("--version", help="only this folder under binaries/scripts_and_data/ (pc, xbox, ps2, prototype)")
    ap.add_argument("--command", metavar="NAME", help="only say what the script command NAME is")
    ap.add_argument("--scripts-dir", type=Path, default=ROOT / "binaries" / "scripts_and_data")
    ap.add_argument("--bin-dir", type=Path, default=ROOT / "binaries")
    args = ap.parse_args(argv)
    word = args.command or args.text
    if not word:
        ap.error("give the text to look for, or --command NAME")
    for c in command_help(word, load_commands()):
        print(describe(c))
    if args.command:
        return 0
    if len(word.strip()) < SHORTEST:
        ap.error(f"give at least {SHORTEST} characters")
    if not args.scripts_dir.is_dir():
        print(f"No scripts in {args.scripts_dir}. Put the game (or its download) in binaries/ and start the portal "
              "once, or run portal/scripts/extract_scripts.py: docs/SCRIPTS.md.", file=sys.stderr)
        return 1

    def progress(n: int, total: int) -> None:
        if n == total or n % 100 == 0:
            print(f"\rreading the scripts: {n:,} of {total:,}", end="" if n < total else "\n", file=sys.stderr)

    texts = folder_texts(args.scripts_dir, args.bin_dir, progress)
    paths = [p for p in sorted(texts, key=str.lower) if not args.version or p.split("/")[0] == args.version]
    res = find(texts, word, paths)
    for h in res["hits"]:
        print(f"\n{h['path']}  ({h['count']} line{'s' if h['count'] != 1 else ''})")
        for ln in h["lines"]:
            print(f"  {ln['line']:>6}: {ln['text']}")
        if h["count"] > len(h["lines"]):
            print(f"          ... and {h['count'] - len(h['lines'])} more")
    print(f"\n{res['lines']:,} line{'s' if res['lines'] != 1 else ''} in {res['files']:,} file"
          f"{'s' if res['files'] != 1 else ''}" + (f" ({res['more']:,} files not listed)" if res["more"] else ""))
    return 0


if __name__ == "__main__":
    sys.exit(main())
