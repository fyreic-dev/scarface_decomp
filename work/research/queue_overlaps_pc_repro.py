#!/usr/bin/env python3
"""Scratch reproduction: starts inside another function's span, per bin in the current PC queue.
Mirrors queue_builder.build_queue post-settle cover walk and settle_overlaps' own cover walk:
sorted starts, cover_end = max end so far, 'around' = the entry that set cover_end.
Also direct pairwise containment (any earlier entry whose [va,va+size) contains a later start).
No portal code is modified; this only reads reports/full_remaining_queue.json.
"""
import json, collections, pathlib, sys
ROOT = pathlib.Path(__file__).resolve().parents[2]
q = json.loads((ROOT / "reports/full_remaining_queue.json").read_text(encoding="utf-8"))
for b in sorted(set(t.get("bin") for t in q)):
    rows = sorted([t for t in q if t.get("bin") == b], key=lambda t: t["fva_int"])
    # cover-walk (same shape as queue_builder lines 352-364 / settle_overlaps lines 350-362)
    ov = []
    cover_end, around = 0, None
    for t in rows:
        va, sz = t["fva_int"], t["size"]
        if va < cover_end and around is not None:
            ov.append((around, t))
        if va + sz > cover_end:
            cover_end, around = va + sz, t
    # pairwise containment (may double-count if several earlier span it)
    pair = 0
    for i, a in enumerate(rows):
        for t in rows[i+1:]:
            if t["fva_int"] >= a["fva_int"] + a["size"]:
                break
            pair += 1
    print(f"{b}: entries={len(rows)} cover-overlaps={len(ov)} pairwise-containments={pair}")
    for a, t in ov:
        print(f"  earlier {a['va']} ({a.get('symbol')}) size={a['size']} end=0x{a['fva_int']+a['size']:08X} "
              f"hint={a.get('hint')!r}")
        print(f"  later   {t['va']} ({t.get('symbol')}) size={t['size']} off=+0x{t['fva_int']-a['fva_int']:X} "
              f"align16_earlier={a['fva_int']%16==0} align16_later={t['fva_int']%16==0} hint={t.get('hint')!r}")
        print(f"  later keys: { {k:t.get(k) for k in ('id','bin','tier','flags','ref') if k in t} }")
        print(f"  earlier keys: { {k:a.get(k) for k in ('id','bin','tier','flags','ref') if k in a} }")
