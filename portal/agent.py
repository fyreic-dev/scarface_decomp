#!/usr/bin/env python3
"""
A command-line way to work on functions, for a coding agent (or a person who lives in a terminal).
No browser, no AI key and no PIN: it reads the same files the portal does and checks with the same rules.

    python portal/agent.py next --bin pc --max-size 40      functions still open, smallest first
    python portal/agent.py packet pc 0x006B7390             everything known about one, and a starter file
    python portal/agent.py check work/pc_006B7390.cpp       compile it and compare with the original bytes
    python portal/agent.py check-many work/pc_006B7390*.cpp  several at once (variants): same verdicts, faster
    python portal/agent.py keep work/pc_006B7390.cpp        an exact match goes to reports/to_submit/

The project works on the PC game only for now: the Xbox, prototype and PS2 matches are archived
(reports/archive/, portal/tools/registry_store.py). They are still read for help (an Xbox twin's C++, look-alikes),
but their functions aren't queued and new matches of them aren't kept.

No game files or compiler? Matched functions still need a one-line description of what they do:

    python portal/agent.py describe --who yourname           a batch of matched functions with none yet
    python portal/agent.py describe-keep work/descriptions_yourname.json     check them; ready to send

A match is only *recorded* by the portal, under a person's handle: after `keep`, the person runs
`python portal/scripts/submit_matches.py`. See AGENTS.md for the whole loop and the rules.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import random
import re
import shutil
import sys
from pathlib import Path
from typing import Optional

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "portal" / "tools"))
sys.path.insert(0, str(ROOT / "portal"))

import names as NAMES  # noqa: E402
import ps2_overlay as PO  # noqa: E402
import readability as READ  # noqa: E402
import registry_outputs as RO  # noqa: E402

BINARIES = {"pc": ROOT / "binaries" / "Scarface.exe", "xb": ROOT / "binaries" / "default.xbe",
            "proto": ROOT / "binaries" / "game.xbe"}
QUEUE = ROOT / "reports" / "full_remaining_queue.json"
WORK = ROOT / "work"
TO_SUBMIT = ROOT / "reports" / "to_submit"
TO_REVISE = ROOT / "reports" / "to_revise"        # clearer text for functions already matched
DEFAULT_FLAGS = "/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4"
HEADER = re.compile(r"^//\s*(bin|va|what|tool|spec):\s*(.*)$", re.M)
CLASSMATES = 3
NEAREST = 3            # matched functions with the most similar instructions (portal/tools/similar.py)
NEAREST_FLOOR = 0.6


def registry() -> dict:
    """Every recorded match: the live registry and the archived builds (portal/tools/registry_store.py)."""
    import registry_store as RS
    return RS.entries()


def functions() -> list:
    """Every function the project knows of on the Xbox, PC and prototype builds: the portal's queue when this
    computer has one, otherwise the address-order lists that come with the repository."""
    if QUEUE.exists():
        return [t for t in json.loads(QUEUE.read_text(encoding="utf-8")) if t.get("bin") in BINARIES and "fva_int" in t]
    return [t for b, fns in RO.known_from_files(ROOT / "reconstructed_src").items() if b in BINARIES for t in fns.values()]


def key_of(b: str, va: int) -> str:
    return f"{b}:0x{va:08X}"


def find(b: str, va: int) -> dict:
    t = _known_function(b, va)
    if t is not None:
        return t
    e = registry().get(key_of(b, va))
    if e and e.get("size"):                  # matched already, so no longer in the queue of open work
        return {"bin": b, "fva_int": va, "va": f"0x{va:08X}", "size": int(e["size"]), "symbol": e.get("symbol", ""),
                "flags": e.get("flags") or DEFAULT_FLAGS, "status": "VERIFIED"}
    sys.exit(f"{key_of(b, va)} is not a function the project knows of. `next` lists the ones that are open.")


_MEMO: dict = {}


def _stamp(*paths: Path) -> tuple:
    out = []
    for p in paths:
        try:
            st = p.stat()
            out.append((str(p), st.st_mtime_ns, st.st_size))
        except OSError:
            out.append((str(p), None, None))
    return tuple(out)


def _memo(key: tuple, make):
    """One value per key for the life of the process (the key carries the files' stamps, so an edited file
    is read again). A permuter run checks thousands of times against the same function list and game file."""
    if key not in _MEMO:
        _MEMO[key] = make()
    return _MEMO[key]


def _known_function(b: str, va: int) -> Optional[dict]:
    """The first entry of functions() for (b, va), without reading the whole list on every check."""
    if QUEUE.exists():
        def index():
            idx = {}
            for t in functions():
                idx.setdefault((t["bin"], t["fva_int"]), t)
            return idx
        return _memo(("queue",) + _stamp(QUEUE), index).get((b, va))
    if b not in BINARIES or b not in RO.BIN_INFO:
        return None
    recon = ROOT / "reconstructed_src"
    # A single packet needs just one line. Once a batch starts looking up
    # different functions, parse this build's listing once, like the queue.
    key = ("listed", b) + _stamp(recon / RO.BIN_INFO[b][0])
    if va == _memo(("first",) + key, lambda: va):
        return _memo(("one",) + key, lambda: RO.known_one(recon, b, va))
    return _memo(key, lambda: RO.known_from_files(recon, only=b).get(b, {})).get(va)


def image(b: str):
    path = BINARIES[b]
    if not path.exists():
        sys.exit(f"binaries/{path.name} is missing: this needs your own copy of the game (binaries/README.md).")
    key = ("image", b, os.environ.get("SCARFACE_PC_OFFICIAL_ONLY", ""))
    return _memo(key + _stamp(path, path.with_name("Scarface_unprotected.exe")), lambda: _image(b))


def _image(b: str):
    from sf_binaries import BinaryImage
    from game_files import refusal
    path = BINARIES[b]
    problem = refusal(path)
    if problem:
        sys.exit(problem)
    return BinaryImage(path)


def flags_for(t: dict, target=None) -> list:
    import msvc_verify as MV
    return MV.flag_options(t["bin"], t.get("flags") or DEFAULT_FLAGS, target, va=t.get("fva_int"),
                           automatic=t.get("status") != "VERIFIED")


def known_names(b: str) -> dict:
    path = ROOT / "reports" / "names.json"
    return _memo(("names", b) + _stamp(path), lambda: NAMES.addresses(NAMES.load(path), b))


def codegen_hints(b: str, tb: bytes) -> list:
    """What the function's own instructions say about how its source was written (checked on the Xbox
    game against the matched functions; see docs/METHODOLOGY.md section 5)."""
    try:
        import capstone
    except ImportError:
        return []
    from msvc_verify import P6_ONLY as MV_P6
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    insns = list(md.disasm(bytes(tb), 0))
    mn = {i.mnemonic for i in insns}
    text = [f"{i.mnemonic} {i.op_str}" for i in insns]
    out = []
    if any(t.startswith("and esp, 0xfffffff8") for t in text[:4]):
        out.append("the frame is aligned to 8 bytes (and esp, -8): no flag asks for it. The compiler does it for "
                   "an 8-byte local object used 13 or more times (calls on it), a local array of about 128 bytes "
                   "or more filled with `= {0}`/memset or copied as a struct (rep stos/movs), or a double used in "
                   "a loop. Write that local plainly; no __declspec(align(8)) is needed (docs/COMPILER_NOTES.md).")
    if b in ("xb", "proto") and mn & {"fsqrt", "fsin", "fcos", "fpatan"} and \
            any("xmm" in i.op_str or i.mnemonic.startswith(MV_P6) for i in insns):
        out.append("x87 math next to SSE code: write sqrt()/sin()/cos()/atan2() on doubles (the SSE of the "
                   "console has no doubles, so they stay on the x87), not sqrtf; keep /arch:SSE.")
    if b in ("xb", "proto") and any(t.startswith("fstp dword ptr [esp") for t in text) and "movss" in mn:
        out.append("a called function's float result arrives in ST0 and is stored to the stack to reach an "
                   "xmm register (fstp [esp]; movss): that is normal /arch:SSE code, not a flag miss.")
    if b == "pc":
        import round2_hints
        out += round2_hints.hints(tb)
    return out


def archived_note(b: str) -> str:
    """Why a build isn't worked on now, or "" when it is."""
    import registry_store as RS
    if RS.is_active(b):
        return ""
    return (f"The {b} build is archived: the project works on the PC game only for now (reports/archive/, "
            "docs/GAME_VERSIONS.md). Use --bin pc.")


def cmd_next(args) -> int:
    if args.bin and archived_note(args.bin):
        sys.exit(archived_note(args.bin))
    import registry_store as RS
    done = registry()
    rows = [t for t in functions() if key_of(t["bin"], t["fva_int"]) not in done and RS.is_active(t["bin"])
            and (not args.bin or t["bin"] == args.bin) and args.min_size <= int(t["size"]) <= args.max_size]
    rows.sort(key=lambda t: (int(t["size"]), t["bin"], t["fva_int"]))
    score = {}
    if args.order == "similar":
        import similar as SIM
        if not SIM.RANKED.exists():
            sys.exit("Run `python portal/tools/similar.py rank` first (about a minute): it writes work/nearest_open.json.")
        ranked = json.loads(SIM.RANKED.read_text(encoding="utf-8"))
        score = {(r["bin"], int(r["va"], 16)): (r["score"], r["nearest"][0]["key"]) for r in ranked}
        rows = [t for t in rows if (t["bin"], t["fva_int"]) in score]
        rows.sort(key=lambda t: (-score[(t["bin"], t["fva_int"])][0], int(t["size"]), t["bin"], t["fva_int"]))
    waiting = {p.stem.lower() for p in TO_SUBMIT.glob("*.cpp")} if TO_SUBMIT.exists() else set()
    rows = [t for t in rows if f"{t['bin']}_{t['fva_int']:08x}" not in waiting]
    rows = spread(rows, args.who)
    print(f"{len(rows):,} open functions match. " + ("Most like a matched function first:" if score else "Smallest first:"))
    for t in rows[args.skip:args.skip + args.n]:
        near = score.get((t["bin"], t["fva_int"]))
        tail = f"   {near[0]:.2f} like {near[1]}" if near else ""
        print(f"  {t['bin']:<5} 0x{t['fva_int']:08X}  {int(t['size']):>5} B  {t.get('symbol', '')}{tail}")
    return 0


WINDOW = 40          # --who reorders within runs of this many, so the list keeps its order of priority


def spread(rows: list, who: str) -> list:
    """The same list in an order of this person's own: within each run of WINDOW, shuffled by their name.
    Several people (or their AIs) working from the same list then start on different functions instead of
    racing for the same ones, and everyone still works near the top of it."""
    if not who:
        return rows
    rng = random.Random(int(hashlib.sha256(who.strip().lower().encode()).hexdigest(), 16))
    out = []
    for i in range(0, len(rows), WINDOW):
        run = rows[i:i + WINDOW]
        rng.shuffle(run)
        out += run
    return out


# ---------------------------------------------------------------------------------------------------------
# Descriptions: no game files or compiler needed. The matched C++ is in the repository; an AI reads it (and
# what the functions it calls do) and writes one plain sentence per function.

DESCRIBE_RULES = """\
Write one plain sentence per function, at most 160 characters, saying what it does in the game's terms
("Turns the car's headlights on or off", "Returns the weapon the character is holding"). If you can't
tell what it is for, say what it returns or changes ("Clears the list at +0x20 and resets its count").
Don't restate the code (no sentence that is mostly sub_/DAT_ names and offsets), don't guess at names,
and skip a function rather than write a guess. Put them in work/descriptions_<who>.json:

  {"schema": "scarface_descriptions_v1", "by": "<the model> for <who>",
   "descriptions": {"xb:0x00012340": {"what": "...", "how": "read"}, ...}}

then: python portal/agent.py describe-keep work/descriptions_<who>.json"""
_CALL = re.compile(r"\b(sub_[0-9A-F]{8})\b")


def described_elsewhere() -> set:
    """Keys already described in a file waiting to be sent (work/ or reports/to_submit/)."""
    out = set()
    for folder in (WORK, TO_SUBMIT):
        for path in folder.glob("descriptions_*.json") if folder.exists() else ():
            try:
                out |= set((json.loads(path.read_text(encoding="utf-8")).get("descriptions") or {}))
            except (OSError, ValueError):
                continue
    return out


def describe_batch(entries: dict, names: dict, b: str, n: int, who: str = "", skip: set = frozenset(),
                   min_size: int = 16, graph: Optional[dict] = None, commands: Optional[dict] = None) -> list:
    """[(key, entry, [(callee key, its name, its description)])]: matched functions of b with no description,
    those whose calls are already explained first (so the batch reads bottom-up), smaller first.

    With the call graph (reports/callgraph_xb.json, portal/tools/callgraph.py) the functions that use text
    or are script commands (commands: {key: command name}) come first, then leaves first in its order, and a
    function's calls include the vtable calls the graph could tell."""
    graph = graph or {}
    order = {f"{b}:{f}": i for i, comp in enumerate(graph.get("order", [])) for f in comp}
    funcs = graph.get("functions", {})
    commands = commands or {}
    rows = []
    for k, e in entries.items():
        if not k.startswith(b + ":") or (e.get("what") or "").strip() or e.get("excerpt") or k in skip \
                or int(e.get("size", 0)) < min_size:
            continue
        calls = []
        g = funcs.get(k.split(":", 1)[1], {})
        subs = [f"{b}:0x{sub[4:]}" for sub in _CALL.findall(e.get("code", ""))]
        subs += [f"{b}:{t}" for t, _ in g.get("virtual", [])]
        for ck in dict.fromkeys(subs):
            if ck == k:
                continue
            ce = entries.get(ck) or {}
            calls.append((ck, (names.get(ck) or {}).get("name") or ce.get("symbol") or "sub_" + ck[-8:],
                          (ce.get("what") or "").strip()))
        unknown = sum(1 for _, name, what in calls if not what and name.startswith("sub_"))
        known = len(calls) - unknown
        first = 0 if (g.get("strings") or k in commands) else 1
        rows.append(((first, unknown, order.get(k, 0)) if graph else (unknown,), -known, int(e.get("size", 0)), k,
                     e, calls))
    rows.sort(key=lambda r: r[:4])
    return [(k, e, calls) for _, _, _, k, e, calls in spread(rows, who)[:n]]


def script_commands(b: str = "xb") -> dict:
    """{key: script command name} for the commands the program registers (reports/script_bindings.json)."""
    try:
        data = json.loads((ROOT / "reports" / "script_bindings.json").read_text())
    except (OSError, ValueError):
        return {}
    out = {}
    for c in data.get("versions", {}).get(b, []):
        if c.get("handler"):
            name = (c["class"] + "::" if c.get("class") else "") + c["name"]
            out.setdefault(f"{b}:0x{int(c['handler'], 16):08X}", name)
    return out


def _code_only(code: str, limit: int = 120) -> str:
    """The C++ without the starter-code boilerplate comments at the top."""
    lines = [ln for ln in code.splitlines() if not re.match(r"^//\s*(bin|va|what|tool|spec|verify):", ln)
             and not re.search(r"Starter code written from the disassembly|retype them as you work|"
                               r"^// Same machine code as|^// its addresses and names were swapped", ln)]
    text = "\n".join(lines).strip()
    rows = text.splitlines()
    return text if len(rows) <= limit else "\n".join(rows[:limit]) + f"\n// ... {len(rows) - limit} more lines"


def cmd_describe(args) -> int:
    entries = registry()
    names = NAMES.load(ROOT / "reports" / "names.json").get("names", {})
    import callgraph as CG
    graph = CG.load(ROOT / "reports" / f"callgraph_{args.bin}.json")
    commands = script_commands(args.bin)
    batch = describe_batch(entries, names, args.bin, args.n, args.who, described_elsewhere(), args.min_size,
                           graph, commands)
    left = sum(1 for k, e in entries.items() if k.startswith(args.bin + ":") and not (e.get("what") or "").strip())
    print(f"{left:,} matched {args.bin} functions have no description yet. {len(batch)} of them:\n")
    print(DESCRIBE_RULES.replace("<who>", args.who or "yourname") + "\n")
    for k, e, calls in batch:
        own = (names.get(k) or {}).get("name")
        print(f"=== {k}  {own or e.get('symbol', '')}  ({e.get('size')} bytes)")
        if k in commands:
            print(f"  it is the script command {commands[k]} (scripts call it by that name): "
                  f'give it "how": "bound"')
        g = graph.get("functions", {}).get(k.split(":", 1)[1], {})
        if g.get("casts"):
            to = list(dict.fromkeys(c[1] if isinstance(c, list) else c for c in g["casts"]))
            print("  checks objects' class with dynamic_cast to " + ", ".join(to[:4]))
        for ck, name, what in calls[:12]:
            print(f"  calls {name}" + (f": {what}" if what else "") + ("" if name.startswith("sub_") else f"  ({ck})"))
        cls = e.get("symbol", "").rsplit("::", 1)[0] if "::" in e.get("symbol", "") else ""
        import descriptions as DESC
        mates = [(m.get("symbol"), m.get("what")) for mk, m in entries.items() if cls and mk != k
                 and mk.startswith(args.bin + ":") and m.get("symbol", "").startswith(cls + "::") and m.get("what")
                 and DESC.how_of(m) in ("human", "read")]
        for sym, what in mates[:3]:
            print(f"  same class: {sym}: {what}")
        print(_code_only(e.get("code", "")) + "\n")
    return 0


def check_descriptions(data: dict, entries: dict) -> tuple:
    """(the descriptions that can be sent, [(key, why not)]) for a descriptions file."""
    import descriptions as DESC
    if not isinstance(data, dict) or data.get("schema") != "scarface_descriptions_v1":
        return {}, [("file", 'its "schema" must be "scarface_descriptions_v1"')]
    if not str(data.get("by") or "").strip():
        return {}, [("file", 'say who wrote them in "by" (the model, for whom)')]
    good, bad = {}, []
    for k, d in (data.get("descriptions") or {}).items():
        what = re.sub(r"\s+", " ", str((d or {}).get("what") or "")).strip() if isinstance(d, dict) else ""
        e = entries.get(k)
        if not e:
            bad.append((k, "not a matched function (only matched functions are described)"))
        elif (e.get("what") or "").strip():
            bad.append((k, "already described"))
        elif DESC.problem(what):
            bad.append((k, DESC.problem(what)))
        else:
            good[k] = {"what": what, "how": DESC.normal_how(d.get("how") or "read")}
    return good, bad


def cmd_describe_keep(args) -> int:
    path = Path(args.file)
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, ValueError) as ex:
        sys.exit(f"Can't read {path}: {ex}")
    good, bad = check_descriptions(data, registry())
    for k, why in bad:
        print(f"  no   {k}: {why}")
    if not good:
        print("Nothing to keep.")
        return 1
    TO_SUBMIT.mkdir(parents=True, exist_ok=True)
    dest = TO_SUBMIT / ("descriptions_" + re.sub(r"[^A-Za-z0-9_-]+", "_", path.stem.replace("descriptions_", "")) + ".json")
    if dest.exists():
        old = json.loads(dest.read_text(encoding="utf-8"))
        good = dict(old.get("descriptions") or {}, **good)
    dest.write_text(json.dumps({"schema": "scarface_descriptions_v1", "by": str(data["by"])[:64], "descriptions": good},
                               indent=1, ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"Kept {len(good)} in {dest.relative_to(ROOT)}. A maintainer sends them with "
          "python portal/scripts/submit_descriptions.py; anyone else posts the file in the Discord or a pull request.")
    return 0 if not bad else 1


_CLASS_HINTS = None


def class_hint(b: str, va: int) -> str:
    """What reports/class_hints_<pc|xb>.json says about a function with no class of its own ("" for none):
    a lead from published research (scarface-p3d's coverage table), to check against the code."""
    global _CLASS_HINTS
    if b not in ("pc", "xb"):
        return ""
    if _CLASS_HINTS is None:
        _CLASS_HINTS = {}
        for which in ("pc", "xb"):
            try:
                rows = json.loads((ROOT / "reports" / f"class_hints_{which}.json").read_text(encoding="utf-8")).get("hints", [])
                _CLASS_HINTS[which] = {int(r[0], 16): r for r in rows}
            except (OSError, ValueError, IndexError):
                _CLASS_HINTS[which] = {}
    r = _CLASS_HINTS.get(b, {}).get(va)
    if not r:
        return ""
    how = {"vtable": "it is in that class's virtual table", "ctor/vtref": "it writes that class's virtual table pointer",
           "callers": "everything that calls it is a method of that class, so it may be a helper and not a member",
           "virtual": "it is in that class's virtual table",
           "constructor": "it stores that class's virtual table pointer and returns this (a constructor)",
           "destructor": "the class's scalar deleting destructor calls it (its destructor)",
           "vtable store": "it stores that class's virtual table pointer without returning this (a destructor, or "
                           "code that builds the object inline)"}
    if b == "pc":
        if len(r) > 4 and r[3] == "game":
            return (f"the game's own class information puts it in {r[1]}: {how.get(r[2], r[2])} "
                    f"(reports/class_map_pc.json; {r[4]}). Check it against the code.")
        return (f"scarface-p3d's coverage table attributes it to {r[1]} ({r[4] if len(r) > 4 else r[3]}): "
                f"{how.get(r[2], r[2])}. Check it against the code.")
    return (f"its PC twin ({r[3]}) is attributed to {r[1]} by scarface-p3d's coverage table: "
            f"{how.get(r[2], r[2])}. Check it against the code.")


_EH_FRAMES = None


def eh_lead(b: str, va: int) -> str:
    """What reports/eh_frames_pc.json says about a PC function's C++ exception frame ("" for none): the objects
    with destructors its source holds, in order. From the game's own frame records, so exact."""
    global _EH_FRAMES
    if b != "pc":
        return ""
    if _EH_FRAMES is None:
        try:
            _EH_FRAMES = json.loads((ROOT / "reports" / "eh_frames_pc.json").read_text(encoding="utf-8")).get("functions", {})
        except (OSError, ValueError):
            _EH_FRAMES = {}
    e = _EH_FRAMES.get(f"0x{va:08X}")
    if not e:
        return ""
    sys.path.insert(0, str(ROOT / "portal" / "tools"))
    import eh_frames
    return eh_frames.lead(e)


_FIX_LEADS = None


def fix_lead(b: str, va: int) -> str:
    """What reports/fusionfix_leads_xb.json says about an Xbox function ("" for none): the name a published
    fix for the PC game gives it, or what the fix changes in it. A lead to check against the code."""
    global _FIX_LEADS
    if b != "xb":
        return ""
    if _FIX_LEADS is None:
        try:
            rows = json.loads((ROOT / "reports" / "fusionfix_leads_xb.json").read_text(encoding="utf-8")).get("functions", [])
            _FIX_LEADS = {int(r["xb"], 16): r.get("hooks", []) for r in rows}
        except (OSError, ValueError, KeyError, TypeError):
            _FIX_LEADS = {}
    said = []
    for h in _FIX_LEADS.get(va, []):
        where = f"{h.get('file', '?')} line {h.get('line', '?')}"
        name = h.get("name") or ""
        what = {"call": f"calls this function as `{name}`", "start": f"hooks this function's start with its own `{name}`",
                "patch": "changes something inside this function" + (f" (`{name}`)" if name else "")}.get(h.get("kind"), "uses this function")
        said.append(f"{what} ({where}" + (f": {h['note']}" if h.get("note") else "") + ")")
    return ("ThirteenAG's Scarface Fusion Fix " + "; ".join(said) + ". Check it against the code.") if said else ""


_SIBLING_LEADS = None
SIBLING_TITLES = {"crash": "Crash Tag Team Racing", "hulk": "The Incredible Hulk: Ultimate Destruction",
                  "hulk_eu": "The Incredible Hulk: Ultimate Destruction (Europe)"}


def sibling_lead(b: str, va: int) -> str:
    """What reports/sibling_twins.json says about a function ("" for none): which of Radical's other Xbox
    games has the same function, byte for byte apart from addresses, and where. Shared engine code."""
    global _SIBLING_LEADS
    if _SIBLING_LEADS is None:
        try:
            rows = json.loads((ROOT / "reports" / "sibling_twins.json").read_text(encoding="utf-8")).get("functions", {})
            _SIBLING_LEADS = {(bb, int(r["va"], 16)): r.get("in", {}) for bb, rs in rows.items() for r in rs}
        except (OSError, ValueError, KeyError, TypeError, AttributeError):
            _SIBLING_LEADS = {}
    found = _SIBLING_LEADS.get((b, va))
    if not found:
        return ""
    where = [SIBLING_TITLES.get(k, k) + (f" (at {v})" if v else "") for k, v in sorted(found.items())]
    return ("engine code shared with other games: the same function, apart from addresses, is in the Xbox version of "
            + "; ".join(where) + ". None of them has names, but a spec from older engine source may fit.")


_RECOMP_LEADS = None


def recomp_lead(b: str, va: int) -> str:
    """What reports/recomp_leads_xb.json says about an Xbox function ("" for none): the role a bug report
    from a recompilation of the PC game gives its PC twin. A lead to check against the code."""
    global _RECOMP_LEADS
    if b != "xb":
        return ""
    if _RECOMP_LEADS is None:
        try:
            rows = json.loads((ROOT / "reports" / "recomp_leads_xb.json").read_text(encoding="utf-8")).get("functions", [])
            _RECOMP_LEADS = {int(r["xb"], 16): r for r in rows}
        except (OSError, ValueError, KeyError, TypeError):
            _RECOMP_LEADS = {}
    r = _RECOMP_LEADS.get(va)
    if not r:
        return ""
    return (f"its PC twin ({r['pc']}, {r['how_sure']}) is described by a bug report on the game's streaming code "
            f"(docs/GAME_BUGS.md): {r['role']} Check it against the code.")


def patch_lead(b: str, va: int) -> str:
    """For a PC function the official 1.00.2 patch changed or added: what docs/PATCH_1002.md says."""
    if b != "pc":
        return ""
    try:
        rep = json.loads((ROOT / "reports" / "patch_1002_changes.json").read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return ""
    for row in rep.get("changed", []):
        r = dict(zip(rep["columns"], row))
        if int(r["pc"], 16) == va:
            return (f"changed by the official 1.00.2 patch ({r['area'].replace('_', ' ')}); its 1.00 version is at "
                    f"{r['v100']}, {r['size_100']} bytes against {r['size_1002']} now (docs/PATCH_1002.md).")
    for r in rep.get("new_in_1002", []):
        if int(r["pc"], 16) == va:
            return f"new in the official 1.00.2 patch: {r['what']} (docs/PATCH_1002.md)."
    return ""


def cmd_packet(args) -> int:
    import decompme as DME
    from disasm_synth import disassemble, synthesize_cpp
    b, va = args.bin, int(args.va, 16)
    t = find(b, va)
    size = int(t["size"])
    img = image(b)
    tb = img.read(va, size)
    if not tb:
        sys.exit(f"Could not read {size} bytes at {key_of(b, va)}.")
    done = registry()
    entry = done.get(key_of(b, va))
    try:
        relocs = DME.find_relocations(tb, va, img)
    except Exception:
        relocs = None
    lines = disassemble(tb)
    symbol = t.get("symbol") or f"sub_{va:08X}"
    label = f"{'PC ' if b == 'pc' else 'Proto ' if b == 'proto' else ''}0x{va:08X}"
    print(f"{symbol}  ({b} 0x{va:08X}, {size} bytes)" + ("   ALREADY MATCHED" if entry else ""))
    print(f"flags: {' | '.join(flags_for(t, tb))}")
    names = NAMES.load(ROOT / "reports" / "names.json").get("names", {})
    own = names.get(key_of(b, va))
    if isinstance(own, dict) and own.get("name"):
        print(f"name on record: {own['name']}  ({own.get('why', '')})")
    for hint in codegen_hints(b, tb):
        print("hint: " + hint)
    frame = eh_lead(b, va)
    if frame:
        print("hint: " + frame)
    lead = class_hint(b, va)
    if lead:
        print("lead: " + lead)
    lead = fix_lead(b, va)
    if lead:
        print("lead: " + lead)
    lead = sibling_lead(b, va)
    if lead:
        print("lead: " + lead)
    lead = patch_lead(b, va)
    if lead:
        print("lead: " + lead)
    lead = recomp_lead(b, va)
    if lead:
        print("lead: " + lead)
    print("\ntarget bytes:\n  " + " ".join(f"{x:02X}" for x in tb[:512]) + (" ..." if size > 512 else ""))
    print("\ndisassembly:")
    for ln in lines:
        print("  " + ln)
    by_address = {a: n for n, a in known_names(b).items()}
    called = sorted({int(m, 16) for m in re.findall(r"0x([0-9a-fA-F]{5,8})", "\n".join(lines))} & set(by_address))
    if called:
        print("\nnames on record for addresses it uses (call them by name; the address is still checked):")
        for a in called:
            print(f"  0x{a:08X}  {by_address[a]}")
    cls = "::".join(symbol.split("::")[:-1])
    mates = [e for k, e in done.items() if cls and k.startswith(b + ":") and k != key_of(b, va)
             and e.get("symbol", "").startswith(cls + "::") and not e.get("excerpt")]
    mates.sort(key=lambda e: (READ.grade(e.get("code", ""))["left"], -int(e.get("size", 0))))
    for e in mates[:CLASSMATES]:
        print(f"\n--- already matched in the same class: {e['symbol']} ({e['va']}, {e['size']} bytes) ---")
        print(e.get("code", "").strip()[:5000])
    shown = {f"{e['bin']}:{e['va']}" for e in mates[:CLASSMATES] if e.get("bin") and e.get("va")}
    try:
        import similar as SIM
        near = SIM.nearest_for(b, va, size, k=NEAREST + len(shown), code=tb, floor=NEAREST_FLOOR)
    except Exception:
        near = []
    near = [(s, it) for s, it in near if it["key"] not in shown][:NEAREST]
    for s, it in near:
        e = done.get(it["key"], {})
        print(f"\n--- already matched, similar instructions ({s:.2f}): {e.get('symbol') or it['key']} "
              f"({it['key']}, {e.get('size', it['size'])} bytes) ---")
        print(e.get("code", "").strip()[:5000])
    WORK.mkdir(exist_ok=True)
    out = WORK / f"{b}_{va:08X}.cpp"
    if not out.exists() or args.force:
        body = entry["code"] if entry else best_starter(out, b, va, symbol, label, tb, lines, relocs)
        out.write_text(f"// bin: {b}\n// va: 0x{va:08X}\n// what: \n// tool: \n\n{body.rstrip()}\n", encoding="utf-8")
        print(f"\nstarter written to {out.relative_to(ROOT)}")
    else:
        print(f"\n{out.relative_to(ROOT)} is already there (kept; --force writes the starter again)")
    return 0


def best_starter(out: Path, b: str, va: int, symbol: str, label: str, tb: bytes, lines, relocs) -> str:
    """The starter: the instructions can be read more than one way (whether eax is returned, whether a
    function that never touches ecx is a member handing its `this` on), so with the compiler set up each
    reading is compiled and the one that comes closest is written. Without the compiler, the first."""
    from disasm_synth import synthesize_all, synthesize_cpp
    try:
        readings = synthesize_all(symbol, label, tb, lines, relocs=relocs)
    except Exception:
        readings = []
    if len(readings) < 2:
        return readings[0] if readings else synthesize_cpp(symbol, label, tb, lines, relocs=relocs)
    import msvc_verify as MV
    if MV.find_msvc71_bin() is None:
        return readings[0]
    best, best_score = readings[0], -1
    # One batch per flag set, just like check-many. Each reading still gets
    # its own translation unit. A tie keeps the earlier reading.
    items = [(f"{out.stem}.r{i}", f"// bin: {b}\n// va: 0x{va:08X}\n\n{code.rstrip()}\n")
             for i, code in enumerate(readings)]
    try:
        results = check_many(items, jobs=1)
    except OSError as exc:
        print(f"Could not run the compiler: {exc}. Using the first reading.", file=sys.stderr)
        return readings[0]
    for code, (ok, r, _t, _text) in zip(readings, results):
        if ok:
            return code
        if r.get("ok") and r.get("matched_bytes", -1) > best_score:
            best, best_score = code, r["matched_bytes"]
    return best


def header(text: str) -> dict:
    return {k: v.strip() for k, v in HEADER.findall(text)}


def selection(t: dict, text: str, match: str = "", flags: str = "") -> tuple:
    """(match, flag sets to try) for one check. Which compiled function is the target: --match, else the
    file's '// verify:' line, else the queue's own pick, else the address name (sub_XXXXXXXX), so an inline
    helper, <math.h> or a 'delete' that adds a second function to the object file doesn't hide it. The
    flags: --flags or the '// verify:' line (the function's own flags, fewer of them, or /arch:SSE), else
    the usual ones."""
    import msvc_verify as MV
    line = MV.verify_line_options(text)
    pick = (match or line.get("match") or MV.slot_address_match(t, text)
            or t.get("match_substr") or f"sub_{t['fva_int']:08X}")
    asked = flags or line.get("flags", "")
    if asked:
        bad = MV.allowed_flags(t.get("flags") or DEFAULT_FLAGS, asked)
        if bad:
            sys.exit(bad)
        return pick, [" ".join(asked.split())]
    return pick, None


def check(path: Path, match: str = "", flags: str = "") -> tuple:
    """(verified, result, task, text) for a work file. verified: exact bytes, every address checked, real C++."""
    import msvc_verify as MV
    text = path.read_text(encoding="utf-8")
    b, va, t, img, tb, pick, sets, asked = _prepare(str(path), text, match, flags)
    best = None
    tried = []
    for flags in sets:
        r = MV.verify_submission(text, tb, flags, pick, fn_va=va, image=img, include_dirs=INCLUDE_DIRS,
                                 known_names=known_names(b))
        r["flags"] = flags
        tried.append(flags)
        if b == "pc":
            MV.apply_pc_verdict(r, len(tb))
        best = _better(best, r)
        if _verdict(r):
            break
    best["flags_tried"], best["flags_asked"] = tried, asked
    return _verdict(best), best, t, text


INCLUDE_DIRS = [ROOT / "reconstructed_src" / "include", ROOT / "reconstructed_src"]


def _prepare(name: str, text: str, match: str, flags: str) -> tuple:
    import msvc_verify as MV
    h = header(text)
    if h.get("bin") not in BINARIES or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", h.get("va", "")):
        sys.exit(f"{name}: it needs '// bin: xb|pc|proto' and '// va: 0x........' lines at the top (`packet` writes them).")
    b, va = h["bin"], int(h["va"], 16)
    t = find(b, va)
    if not MV.find_msvc71_bin():
        sys.exit("The 2003 compiler is not installed here (python portal/scripts/setup_msvc71.py, see docs/CONTRIBUTING.md).")
    img = image(b)
    tb = img.read(va, int(t["size"]))
    if b == "pc" and (not tb or len(tb) != int(t["size"])):
        sys.exit(f"{name}: could not read all {t['size']} target bytes at 0x{va:08X}.")
    pick, fixed = selection(t, text, match, flags)
    return b, va, t, img, tb, pick, fixed or flags_for(t, tb), bool(fixed)


def _better(best, r: dict) -> dict:
    """A verified result wins even if an unchecked address gave a previous flag set the same score."""
    import msvc_verify as MV
    if (best is None or _verdict(r) or (r.get("ok") and
            (r.get("matched_bytes", 0) > best.get("matched_bytes", -1) or MV.prefer_g6_tie(best, r)))):
        return r
    return best


def _verdict(best: dict) -> bool:
    return bool(best.get("ok") and best.get("is_exact") and not best.get("hardcoded_addresses")
                and not best.get("reloc_unverified"))


def check_many(items, match: str = "", flags: str = "", jobs: int = 2) -> list:
    """check() for many work files or texts at once: one result per item, each the very one check() gives,
    but the sources of one flag set go through the compiler together (msvc_verify.compile_many), so cl.exe
    starts twice per flag set and not twice per source. An item is a Path or (name, text). An item check()
    would stop on (no '// bin:' line, an unknown address, flags not allowed) gets (False, {"ok": False,
    "error": the message}, None, text)."""
    import msvc_verify as MV
    out: list = [None] * len(items)
    live = []                                  # [index, text, b, va, t, img, tb, pick, sets, asked, best]
    for i, it in enumerate(items):
        name, text = (str(it), Path(it).read_text(encoding="utf-8")) if isinstance(it, (str, Path)) else it
        try:
            live.append([i, text, *_prepare(name, text, match, flags), None, []])
        except SystemExit as e:
            out[i] = (False, {"ok": False, "error": str(e.code)}, None, text)
    step = 0
    while live:
        # every item still open at this step of its own flag list, grouped by those flags
        groups: dict = {}
        for row in live:
            groups.setdefault(row[8][step], []).append(row)
        for fl, rows in groups.items():
            codes = [row[1] for row in rows]
            crs = MV.compile_many(codes, fl, include_dirs=INCLUDE_DIRS, jobs=jobs) \
                if "/GL" not in fl.split() else [None] * len(rows)
            for row, cr in zip(rows, crs):
                _i, text, b, va, _t, img, tb, pick = row[:8]
                if cr is None:
                    r = MV.verify_submission(text, tb, fl, pick, fn_va=va, image=img, include_dirs=INCLUDE_DIRS,
                                             known_names=known_names(b))
                else:
                    lost = MV._lost(tb, va, img)
                    r = dict(lost) if lost else MV._verify_compiled(cr, tb, pick, va, img, None, known_names(b))
                r["flags"] = fl
                row[11].append(fl)
                if b == "pc":
                    MV.apply_pc_verdict(r, len(tb))
                row[10] = _better(row[10], r)
                row.append(_verdict(r))
        step += 1
        still = []
        for row in live:
            exact = row.pop()
            if exact or step >= len(row[8]):
                row[10]["flags_tried"], row[10]["flags_asked"] = row[11], row[9]
                out[row[0]] = (_verdict(row[10]), row[10], row[4], row[1])
            else:
                still.append(row)
        live = still
    return out


def flags_line(r: dict) -> str:
    """The flag set that gave the result, and the ones it was picked from ('// verify: --flags' gives just one)."""
    tried = r.get("flags_tried") or [r["flags"]]
    others = [f for f in tried if f != r["flags"]]
    if others:
        return r["flags"] + "  (the better of " + str(len(tried)) + "; also tried: " + " | ".join(others) + ")"
    if r.get("flags_asked"):
        return r["flags"] + "  (the only set asked for, by --flags or the '// verify:' line)"
    return r["flags"] + ("  (matched on the first set, so no other was tried)" if r.get("is_exact")
                         else "  (the only set for this function)")


def report(r: dict) -> None:
    if not r.get("ok"):
        print("DID NOT COMPILE\n" + str(r.get("compiler_error") or r.get("error") or "")[:4000])
        return
    print(f"function : {r.get('compiled_sym')} ({r.get('compiled_size')} bytes)")
    print(f"flags    : {flags_line(r)}")
    print(f"result   : {r['matched_bytes']}/{r['total_bytes']} bytes | addresses checked {r['reloc_checked']}, "
          f"unchecked {r['reloc_unverified']}")
    if r.get("verification_error"):
        print("  - " + r["verification_error"])
    aligned = r["total_bytes"] - r["matched_bytes"] <= 4 * len(r.get("reloc_mismatch") or [])
    for line in (r.get("notes") or []) + ((r.get("reloc_mismatch") or []) if aligned else []) + \
            ["hard-coded address: " + x for x in r.get("hardcoded_addresses") or []]:
        print("  - " + line)
    wrong = [d for d in r.get("diff_details") or [] if d.get("status") == "diff"]
    for d in wrong[:16]:
        print(f"  +0x{d['idx']:X}: original {d['target']}  yours {d['compiled']}")
    if len(wrong) > 16:
        print(f"  ... and {len(wrong) - 16} more bytes differ")


def cmd_check(args) -> int:
    ok, r, _t, text = check(Path(args.file), args.match, args.flags)
    return _say(ok, r, text)


def _say(ok: bool, r: dict, text: str) -> int:
    report(r)
    if ok:
        g = READ.grade(text)
        print("MATCH: byte for byte, every address checked."
              + (f" Still to name: {', '.join(g['stand_ins'][:8])}" if g["left"] else " Nothing left to name."))
        return 0
    if r.get("ok") and r.get("is_exact"):
        print("The bytes match, but it is not accepted yet: an address is hard-coded or could not be checked. "
              "Use sub_XXXXXXXX / DAT_XXXXXXXX names (or a name from reports/names.json) for what it calls and reads.")
    return 1


def cmd_check_many(args) -> int:
    """Several work files (variants of one function, or different ones) checked together: the same verdicts
    as `check` on each, with far fewer compiler starts."""
    files = [Path(f) for f in args.files]
    worst = 0
    for f, (ok, r, _t, text) in zip(files, check_many(files, args.match, args.flags, jobs=args.jobs)):
        print(f"== {f}")
        if r.get("error"):
            print(r["error"])
            worst = 1
            continue
        worst = max(worst, _say(ok, r, text))
    return worst


def cmd_keep(args) -> int:
    path = Path(args.file)
    m = re.match(r"^([a-z0-9]+)_[0-9A-Fa-f]{8}$", path.stem)
    if m and archived_note(m.group(1)):
        print("Not kept: " + archived_note(m.group(1)))
        return 1
    ok, r, t, text = check(path, args.match, args.flags)
    report(r)
    if not ok:
        print("Not kept: it has to match byte for byte with every address checked.")
        return 1
    h = header(text)
    if len(h.get("what", "")) < 12 or not (h.get("tool") or h.get("spec")):
        print("Not kept yet: fill in '// what:' (one plain sentence on what the function does) and '// tool:' "
              "(what wrote the code, e.g. the model's name) at the top of the file.")
        return 1
    # Already matched: a clearer text of it (real names, same bytes) waits in reports/to_revise/, and the
    # portal keeps it only if it leaves fewer things to name (portal/scripts/submit_matches.py).
    folder = TO_REVISE if key_of(t["bin"], t["fva_int"]) in registry() else TO_SUBMIT
    folder.mkdir(parents=True, exist_ok=True)
    dest = folder / f"{t['bin']}_{t['fva_int']:08X}.cpp"
    import msvc_verify as MV
    if (args.match or args.flags) and not MV.verify_line_options(text):
        # say in the file how it was checked, so submit_matches.py and the portal check it the same way
        line = f"// verify: python portal/verify.py {dest.relative_to(ROOT).as_posix()} --va 0x{t['fva_int']:08X} --bin {t['bin']}"
        line += f" --match '{args.match}'" if args.match else ""
        line += f' --flags "{" ".join(args.flags.split())}"' if args.flags else ""
        dest.write_text(line + "\n" + text, encoding="utf-8")
    else:
        shutil.copyfile(path, dest)
    if folder is TO_REVISE:
        print(f"Already matched, so kept as a clearer text: {dest.relative_to(ROOT)}. A person sends it with: "
              "python portal/scripts/submit_matches.py (the portal keeps it if it leaves fewer things to name)")
    else:
        print(f"Kept: {dest.relative_to(ROOT)}. A person records it with: python portal/scripts/submit_matches.py")
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("next", help="functions still open, smallest first")
    p.add_argument("--bin", choices=sorted(BINARIES))
    p.add_argument("--min-size", type=int, default=1)
    p.add_argument("--max-size", type=int, default=10 ** 9)
    p.add_argument("-n", type=int, default=20)
    p.add_argument("--skip", type=int, default=0)
    p.add_argument("--order", choices=("size", "similar"), default="size",
                   help="similar: those most like an already matched function first (portal/tools/similar.py rank)")
    p.add_argument("--who", default="", help="your name: an order of your own near the top of the list, so "
                   "several people's AIs don't all start on the same functions")
    p.set_defaults(fn=cmd_next)
    p = sub.add_parser("describe", help="matched functions with no description yet, to describe (no game files needed)")
    p.add_argument("--bin", choices=sorted(BINARIES), default="pc")
    p.add_argument("-n", type=int, default=15)
    p.add_argument("--min-size", type=int, default=16, help="skip smaller ones (mostly one-line getters)")
    p.add_argument("--who", default="", help="your name: a batch of your own, so people don't overlap")
    p.set_defaults(fn=cmd_describe)
    p = sub.add_parser("describe-keep", help="check a descriptions file and make it ready to send")
    p.add_argument("file")
    p.set_defaults(fn=cmd_describe_keep)
    p = sub.add_parser("packet", help="everything known about one function, and a starter file in work/")
    p.add_argument("bin", choices=sorted(BINARIES))
    p.add_argument("va")
    p.add_argument("--force", action="store_true")
    p.set_defaults(fn=cmd_packet)
    for name, fn, text in (("check", cmd_check, "compile a work file and compare it with the original"),
                           ("keep", cmd_keep, "put an exact match in reports/to_submit/ for a person to record")):
        p = sub.add_parser(name, help=text)
        p.add_argument("file")
        p.add_argument("--match", default="", help="part of the target's compiled symbol (a template "
                       "instantiation, a compiler helper), when the file's own name can't pick it")
        p.add_argument("--flags", default="", help="the function's own flags, fewer of them, /arch:SSE or /TC (a C library) "
                       "(e.g. a unit built without /EHsc)")
        p.set_defaults(fn=fn)
    p = sub.add_parser("check-many", help="check several work files at once (variants of one function): the same "
                       "verdicts as check, with far fewer compiler starts")
    p.add_argument("files", nargs="+")
    p.add_argument("--match", default="", help="as for check, for every file")
    p.add_argument("--flags", default="", help="as for check, for every file")
    p.add_argument("--jobs", type=int, default=2, help="compilers run at once (default 2)")
    p.set_defaults(fn=cmd_check_many)
    args = ap.parse_args(argv)
    return args.fn(args)


if __name__ == "__main__":
    sys.exit(main())
