#!/usr/bin/env python3
"""
The portal as tools for AI agents (Claude Code, Claude Desktop, Cursor, VS Code, OpenCode: any MCP client).

An agent sees a fixed set of tools: find a function, read it, claim it, compile and check C++ against the
game's bytes, save and let go. It doesn't have to work out the web page. Everything goes through the portal
running on this computer, with the same rules: claims are checked with everyone else's (the shared claim
list, when it is set up), a match is the compiler's verdict, and a match is recorded under the person's
name. Sending matches to GitHub stays the person's step (Submit your work); no tool here does it.

    python portal/mcp_server.py          # speaks MCP over stdin/stdout; an MCP client starts it

Settings, from the environment the MCP client gives it:
    SCARFACE_USER   the person's name in the portal         (needed to claim and compile)
    SCARFACE_PIN    their PIN                               (needed to claim and compile)
    SCARFACE_PORTAL the portal's address, default http://127.0.0.1:8085
    SCARFACE_TOOL   what to credit in "Made with", default "an AI agent through portal/mcp_server.py"

docs/MCP.md has the client set-ups. Standard library only; start the portal first.
"""

from __future__ import annotations

import json
import os
import sys
import urllib.error
import urllib.parse
import urllib.request
from typing import Any, Callable, Dict, List, Optional

PROTOCOL = "2025-06-18"
VERSION = "1.0"
PORTAL = os.environ.get("SCARFACE_PORTAL", "http://127.0.0.1:" + os.environ.get("SCARFACE_PORT", "8085")).rstrip("/")
TIMEOUT = 600                    # a compile of a big function can take a while

INSTRUCTIONS = """\
You are helping with a matching decompilation of Scarface: The World Is Yours (2006): each function of the game
is rewritten in C++ that compiles, with the game's compiler (Visual C++ 2003), to exactly the original bytes.
The PC game is the main target. Work loop:
  1. next_function (or list_functions) to pick one; small ones first.
  2. get_function to read it: disassembly, target bytes, starter C++, names and hints.
  3. claim it before compiling. If someone else holds it, take another.
  4. compile with your C++; read the differing bytes against the disassembly; change one thing at a time;
     repeat until it says MATCH. A match is recorded under the person's name on this computer.
  5. If ten tries bring no gain, save_and_release with your best code and move on.
Rules: real C++ only (no inline assembly, no __declspec(naked), no emitted bytes, no hard-coded addresses);
calls and globals are written sub_XXXXXXXX / DAT_XXXXXXXX or by a name the function's notes give; never use
leaked source code; a function is matched only when compile says MATCH. Don't send anything to GitHub: the
person presses Submit your work in the portal."""


class PortalError(Exception):
    pass


def call(method: str, path: str, body: Optional[dict] = None, query: Optional[dict] = None) -> dict:
    url = PORTAL + path + ("?" + urllib.parse.urlencode(query) if query else "")
    data = json.dumps(body).encode() if body is not None else None
    req = urllib.request.Request(url, data=data, method=method, headers={"Content-Type": "application/json"})
    try:
        with urllib.request.urlopen(req, timeout=TIMEOUT) as r:
            return json.loads(r.read() or b"{}")
    except urllib.error.HTTPError as e:
        try:
            out = json.loads(e.read() or b"{}")
        except ValueError:
            out = {}
        out.setdefault("ok", False)
        out.setdefault("error", f"The portal answered HTTP {e.code}.")
        return out
    except (urllib.error.URLError, OSError) as e:
        raise PortalError(f"Can't reach the portal at {PORTAL} ({e}). Start it first (START_PORTAL.bat or "
                          "python portal/decomp_portal_server.py), or set SCARFACE_PORTAL.")


def creds() -> dict:
    user, pin = os.environ.get("SCARFACE_USER", "").strip(), os.environ.get("SCARFACE_PIN", "").strip()
    if not user or not pin:
        raise PortalError("SCARFACE_USER and SCARFACE_PIN aren't set in this MCP server's environment. The person "
                          "adds them to the MCP client's settings for this server (docs/MCP.md); reading works without them.")
    return {"user": user, "pin": pin}


# -- tools -------------------------------------------------------------------------------------------------

def t_status(_: dict) -> dict:
    s = call("GET", "/api/state")
    prog = s.get("progress") or {}
    pc = prog.get("pc") or {}
    setup = call("GET", "/api/setup").get("items") or []
    return {"portal": PORTAL, "signed_in_as": os.environ.get("SCARFACE_USER", "") or None,
            "pc_game": {"matched": pc.get("matched"), "total": pc.get("total"), "percent_of_code_by_size": pc.get("percent_bytes")},
            "all_versions": {"matched": prog.get("matched_functions"), "total": prog.get("total_functions")},
            "left": s.get("remaining_by_game"),
            "setup": [{"what": i.get("title"), "ready": i.get("ok"), "fix": i.get("fix") or None} for i in setup]}


def _item(i: dict) -> dict:
    out = {"id": i["id"], "name": i.get("name") or i.get("symbol"), "address": i.get("va"), "bytes": i.get("size"),
           "status": i.get("status")}
    if i.get("claimed_by"):
        out["claimed_by"] = i["claimed_by"]
    if i.get("best_matched_bytes"):
        out["best_so_far"] = f"{i['best_matched_bytes']}/{i.get('size')} bytes"
    if i.get("lookalikes"):
        out["lookalikes"] = i["lookalikes"]
    return out


def t_list(a: dict) -> dict:
    game = a.get("game", "pc")
    q = {"game": game, "lane": a.get("lane", "ALL"), "tier": a.get("size", "ALL"), "sort": a.get("sort", "SIZE_ASC"),
         "q": a.get("search", ""), "page": int(a.get("page", 1)), "limit": max(1, min(100, int(a.get("limit", 20))))}
    r = call("GET", "/api/queue", query=q)
    return {"total": r.get("total"), "page": q["page"], "functions": [_item(i) for i in r.get("items") or []]}


def t_next(a: dict) -> dict:
    me = os.environ.get("SCARFACE_USER", "").strip().lower()
    q = {"game": a.get("game", "pc"), "lane": a.get("lane", "ALL"), "tier": a.get("size", "ALL"),
         "sort": a.get("sort", "SIZE_ASC"), "q": a.get("search", ""), "limit": 100}
    for page in range(1, 6):
        r = call("GET", "/api/queue", query=dict(q, page=page))
        for i in r.get("items") or []:
            if i.get("status") == "VERIFIED":
                continue
            if i.get("status") == "CLAIMED" and str(i.get("claimed_by") or "").lower() != me:
                continue
            return {"function": _item(i), "next": f"get_function with id {i['id']}, then claim it."}
        if page * 100 >= int(r.get("total") or 0):
            break
    return {"function": None, "next": "Nothing free in that list. Try another size, lane or game."}


def t_get(a: dict) -> dict:
    tid = str(a["id"])
    r = call("GET", "/api/task", query={"id": tid})
    t = r.get("task")
    if not t:
        raise PortalError(r.get("error") or f"No function {tid}.")
    lines = t.get("disasm_lines") or []
    cap = int(a.get("max_disassembly_lines", 400))
    out = {"id": t["id"], "symbol": t.get("symbol"), "address": t.get("va"), "bytes": t.get("size"),
           "game": t.get("bin"), "status": t.get("status"), "claimed_by": t.get("claimed_by") or None,
           "compiler_flags": t.get("flags"), "notes": t.get("hint"),
           "name": (t.get("known_name") or {}).get("name") if isinstance(t.get("known_name"), dict) else None,
           "what_it_does": t.get("what") or None, "spec": t.get("guide") or None,
           "names_to_use": t.get("names_to_use") or None,
           "lookalikes": t.get("lookalikes") or 0,
           "same_function_elsewhere": [{"id": c.get("id"), "build": c.get("build"), "status": c.get("status")}
                                       for c in (t.get("counterparts") or [])][:6] or None,
           "best_so_far": (f"{t['best_matched_bytes']}/{t.get('size')} bytes" if t.get("best_matched_bytes") else None),
           "target_bytes_hex": t.get("target_hex"),
           "disassembly": lines[:cap] + ([f"... {len(lines) - cap} more lines"] if len(lines) > cap else []),
           "starter_cpp": t.get("best_cpp") or t.get("starter_cpp"),
           "starter_from": t.get("starter_kind") or None}
    return {k: v for k, v in out.items() if v not in (None, "", [])}


def t_claim(a: dict) -> dict:
    r = call("POST", "/api/claim", dict(creds(), id=str(a["id"])))
    if not r.get("ok"):
        return {"claimed": False, "why": r.get("error"), "next": "Pick another function (next_function)."}
    t = r.get("task") or {}
    return {"claimed": True, "id": t.get("id"), "minutes": t.get("lease_minutes"),
            "next": "compile your C++ for it. Claiming again renews the claim if a session runs long."}


def _diff(rows: List[dict], cap: int) -> List[str]:
    # "linked" bytes are addresses the linker fills in: they count as matching
    bad = [x for x in rows or [] if x.get("status") not in ("match", "ok", "same", "linked", "reloc")]
    out = [f"+{int(x.get('idx', 0)):#06x}: game {x.get('target', '??')}  yours {x.get('compiled', '--')}"
           + (f"  ({x['status']})" if x.get("status") not in ("diff",) else "") for x in bad[:cap]]
    if len(bad) > cap:
        out.append(f"... {len(bad) - cap} more differing bytes")
    return out


FLAGS_NOTE = ("On PC the portal always tries both /G6 and /G7 (it stops early only when /G6 matches) and keeps the "
              "better, so adding /G7 yourself changes nothing. A '// verify:' line's --flags is honoured: it replaces the "
              "function's own flags, and /G7 is still tried when they say /G6 (so /G7 there only stops /G6 being tried).")


def _flags(r: dict) -> dict:
    """Which flag set gave this result, the sets the portal tried, and one line on how the choice is made."""
    if not r.get("flags"):
        return {}
    out = {"flags": r["flags"]}
    tried = [f for f in r.get("flags_tried") or [] if isinstance(f, str)]
    if len(tried) > 1:
        out["flags_tried"] = tried
    out["flags_note"] = FLAGS_NOTE
    return out


def t_compile(a: dict) -> dict:
    tool = (a.get("tool_used") or os.environ.get("SCARFACE_TOOL") or "an AI agent through portal/mcp_server.py")[:120]
    body = dict(creds(), id=str(a["id"]), cpp_code=str(a["cpp"]), tool_used=tool)
    if a.get("what"):
        body["what"] = str(a["what"])[:160]
    r = call("POST", "/api/verify", body)
    if not r.get("ok"):
        err = r.get("error") or r.get("compiler_error") or "It didn't compile."
        return {"compiled": False, "error": str(err)[:3000],
                "next": "Fix the error and compile again." if "claim" not in str(err).lower() else "claim the function first."}
    total = r.get("total_bytes")
    out = {"compiled": True, "matched_bytes": r.get("matched_bytes"), "total_bytes": total,
           "result": "MATCH" if r.get("verified") or r.get("is_exact") else "not yet"}
    out.update(_flags(r))
    if out["result"] == "MATCH":
        out["recorded"] = bool(r.get("verified"))
        out["next"] = ("Matched and recorded under the person's name on this computer. Tell them; they send it to "
                       "GitHub with Submit your work. Then take the next function.")
    else:
        out["differences"] = _diff(r.get("diff_details") or [], int(a.get("max_diff_lines", 50)))
        out["next"] = "Read the differing offsets against the disassembly, change one thing, compile again."
    return out


def t_release(a: dict) -> dict:
    body = dict(creds(), id=str(a["id"]))
    if a.get("cpp"):
        body["cpp_code"] = str(a["cpp"])
    r = call("POST", "/api/cancel", body)
    if not r.get("ok"):
        return {"released": False, "why": r.get("error")}
    t = r.get("task") or {}
    return {"released": True, "kept": (f"{t['best_matched_bytes']}/{t.get('size')} bytes" if t.get("best_matched_bytes")
                                       else "nothing (no code, or no better than before)")}


TOOLS: List[Dict[str, Any]] = [
    {"name": "portal_status", "fn": t_status,
     "description": "How far the project is (the PC game first), whether the portal is set up to compile, and who it works for.",
     "inputSchema": {"type": "object", "properties": {}}},
    {"name": "list_functions", "fn": t_list,
     "description": "A page of functions. game: pc (the only target for now; the Xbox, prototype and PS2 are archived, so other lists nothing). size: ALL, TIER_1_QUICK "
                    "(<20 bytes), TIER_2_SMALL, TIER_3_MEDIUM, TIER_4_LARGE. lane: ALL, XB_TWIN_DONE (PC functions whose "
                    "Xbox version is matched: a head start), GOOD_FIRST, PARTIAL, VERIFIED. sort: SIZE_ASC, SIZE_DESC or "
                    "DEFAULT (most look-alikes first). search: part of a name or address.",
     "inputSchema": {"type": "object", "properties": {
         "game": {"type": "string", "enum": ["pc", "other"], "default": "pc"},
         "size": {"type": "string", "default": "ALL"}, "lane": {"type": "string", "default": "ALL"},
         "sort": {"type": "string", "default": "SIZE_ASC"}, "search": {"type": "string"},
         "page": {"type": "integer", "minimum": 1, "default": 1},
         "limit": {"type": "integer", "minimum": 1, "maximum": 100, "default": 20}}}},
    {"name": "next_function", "fn": t_next,
     "description": "The first function in a list that nobody else is working on (same filters as list_functions). Doesn't claim it.",
     "inputSchema": {"type": "object", "properties": {
         "game": {"type": "string", "enum": ["pc", "other"], "default": "pc"},
         "size": {"type": "string", "default": "ALL"}, "lane": {"type": "string", "default": "ALL"},
         "sort": {"type": "string", "default": "SIZE_ASC"}, "search": {"type": "string"}}}},
    {"name": "get_function", "fn": t_get,
     "description": "Everything about one function: disassembly, the game's bytes, compiler flags, starter C++ (from a matched "
                    "twin or look-alike when there is one), its name and the names of what it calls, notes and hints.",
     "inputSchema": {"type": "object", "required": ["id"], "properties": {
         "id": {"type": "string", "description": "e.g. pc_004BF600"},
         "max_disassembly_lines": {"type": "integer", "default": 400}}}},
    {"name": "claim", "fn": t_claim,
     "description": "Claim a function before compiling it, so nobody else works on it. Checked with everyone else's claims "
                    "when the shared claim list is set up. Claiming again renews it.",
     "inputSchema": {"type": "object", "required": ["id"], "properties": {"id": {"type": "string"}}}},
    {"name": "compile", "fn": t_compile,
     "description": "Compile C++ for a claimed function with the game's compiler and compare it with the game's bytes. Says "
                    "MATCH, or lists the differing bytes, and which compiler flags gave the result (/G6 and /G7 are both "
                    "always tried). A match is recorded under the person's name on this computer.",
     "inputSchema": {"type": "object", "required": ["id", "cpp"], "properties": {
         "id": {"type": "string"}, "cpp": {"type": "string", "description": "the whole C++ file"},
         "what": {"type": "string", "description": "optional: what the function does, one plain sentence"},
         "tool_used": {"type": "string", "description": "the model that wrote the code"},
         "max_diff_lines": {"type": "integer", "default": 50}}}},
    {"name": "save_and_release", "fn": t_release,
     "description": "Stop on a function: keeps your best C++ (when it matches more bytes than before) and frees the claim.",
     "inputSchema": {"type": "object", "required": ["id"], "properties": {
         "id": {"type": "string"}, "cpp": {"type": "string", "description": "your best C++ so far (optional)"}}}},
]
BY_NAME: Dict[str, Callable[[dict], dict]] = {t["name"]: t["fn"] for t in TOOLS}


# -- MCP over stdio (JSON-RPC 2.0, one message per line) ---------------------------------------------------

def handle(msg: dict) -> Optional[dict]:
    mid, method, params = msg.get("id"), msg.get("method"), msg.get("params") or {}
    if mid is None:                       # a notification (notifications/initialized and the like): no answer
        return None

    def ok(result: dict) -> dict:
        return {"jsonrpc": "2.0", "id": mid, "result": result}

    if method == "initialize":
        return ok({"protocolVersion": params.get("protocolVersion") or PROTOCOL,
                   "capabilities": {"tools": {"listChanged": False}},
                   "serverInfo": {"name": "scarface-decomp", "version": VERSION},
                   "instructions": INSTRUCTIONS})
    if method == "ping":
        return ok({})
    if method == "tools/list":
        return ok({"tools": [{k: t[k] for k in ("name", "description", "inputSchema")} for t in TOOLS]})
    if method == "tools/call":
        fn = BY_NAME.get(params.get("name"))
        if not fn:
            return {"jsonrpc": "2.0", "id": mid, "error": {"code": -32602, "message": f"No tool {params.get('name')!r}."}}
        try:
            result = fn(params.get("arguments") or {})
            return ok({"content": [{"type": "text", "text": json.dumps(result, indent=1, ensure_ascii=False)}],
                       "structuredContent": result, "isError": False})
        except (PortalError, KeyError, ValueError, TypeError) as e:
            text = str(e) if isinstance(e, PortalError) else f"Bad arguments: {e}"
            return ok({"content": [{"type": "text", "text": text}], "isError": True})
    return {"jsonrpc": "2.0", "id": mid, "error": {"code": -32601, "message": f"Unknown method {method!r}."}}


def main() -> int:
    out = sys.stdout
    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        try:
            msg = json.loads(line)
        except ValueError:
            out.write(json.dumps({"jsonrpc": "2.0", "id": None, "error": {"code": -32700, "message": "Parse error."}}) + "\n")
            out.flush()
            continue
        batch = msg if isinstance(msg, list) else [msg]
        answers = [a for a in (handle(m) for m in batch if isinstance(m, dict)) if a is not None]
        if answers:
            out.write(json.dumps(answers if isinstance(msg, list) else answers[0], ensure_ascii=False) + "\n")
            out.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
