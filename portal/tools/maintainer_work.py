"""A signed-in contributor's credits, with a small page of registry metadata for the portal."""
from __future__ import annotations

import contributors
import names as function_names

PAGE_SIZE = 25


def _size(entry: dict) -> int:
    try:
        return int(entry.get("size") or 0)
    except (TypeError, ValueError, OverflowError):
        return 0


def _status(key: str, entry: dict, published_keys) -> str:
    # The published snapshot is the live PC registry. Other builds live in the archive.
    if not key.startswith("pc:") or entry.get("bin", "pc") != "pc":
        return "archived"
    if key in published_keys:
        return "published"
    code = entry.get("code")
    return "pending" if isinstance(code, str) and code.strip() and not entry.get("excerpt") else "local"


def _name(names: dict, key: str) -> str:
    info = names.get(key)
    return info["name"] if isinstance(info, dict) and isinstance(info.get("name"), str) else ""


def matches(entries: dict, published_keys, user: str, query: str = "", offset: int = 0, *, names=None) -> dict:
    """Use a snapshot of registry entries, including archives, and the signed-in handle.

    Counts and the ten most recent credits are independent of the search. Browse PC first,
    newest within each group. Only return display fields, never registry source or notes.
    """
    table = contributors.aliases()
    user = contributors.canonical((user or "").strip(), table)
    handles = {user} if user else set()
    handles.update(alias for alias in table if user and contributors.canonical(alias, table) == user)
    names = names or {}
    needle = (query or "").strip().casefold()
    address = "0x" + needle[2:].zfill(8) if needle.startswith("0x") else ""
    task_key = "pc:0x" + needle[3:] if needle.startswith("pc_") else ""
    try:
        offset = max(0, int(offset))
    except (TypeError, ValueError, OverflowError):
        offset = 0

    def row(key):
        entry = entries[key]
        build, _, va = key.partition(":")
        symbol = entry.get("symbol") or ""
        if not symbol or function_names.DEFAULT_RE.fullmatch(symbol):
            symbol = _name(names, key) or symbol
        return {"key": key, "bin": build, "va": va, "id": "pc_" + va[2:] if build == "pc" else None,
                "title": symbol or va, "size": _size(entry), "verified_at": entry.get("verified_at") or "",
                "status": _status(key, entry, published_keys)}

    def found(key):
        folded = key.casefold()
        if needle in folded or (address and folded.endswith(address)) or (task_key and folded.startswith(task_key)):
            return True
        return needle in (entries[key].get("symbol") or "").casefold() or needle in _name(names, key).casefold()

    total_bytes = pc_count = pc_bytes = pending_count = pending_bytes = 0
    credited = []
    for key, entry in entries.items():
        if entry.get("verified_by") not in handles:
            continue
        size = _size(entry)
        total_bytes += size
        status = _status(key, entry, published_keys)
        if status != "archived":
            pc_count += 1
            pc_bytes += size
        if status == "pending":
            pending_count += 1
            pending_bytes += size
        credited.append(((entry.get("verified_at") or "").replace("T", " "), key))

    # Verification stamps have second precision. Use the registry key as a stable tie-breaker
    # across batches and only build response dictionaries for the rows that will be shown.
    credited.sort(reverse=True)
    recent = [row(key) for _, key in credited[:10]]
    selected = [key for _, key in credited if not needle or found(key)]
    selected.sort(key=lambda key: not key.startswith("pc:"))
    return {"user": user, "count": len(credited), "bytes": total_bytes, "pc_count": pc_count, "pc_bytes": pc_bytes,
            "pending_count": pending_count, "pending_bytes": pending_bytes, "recent": recent,
            "rows": [row(key) for key in selected[offset:offset + PAGE_SIZE]],
            "total": len(selected), "offset": offset, "limit": PAGE_SIZE}
