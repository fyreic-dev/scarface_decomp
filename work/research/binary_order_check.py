#!/usr/bin/env python3
"""Scratch check for HELP_WANTED 1.8 (PC lane only): are the sizes and starts in
reconstructed_src/Original_Binary_Order_PC_1002.cpp stale?

Parses the list's own marker lines with the generator's regexes
(portal/tools/registry_outputs.py _TODO_RE/_DONE_RE, lines 849-850), then compares
every listed VA against reports/verified_registry.json (pc entries) and against
reports/full_remaining_queue.json (pc tasks). A false-start candidate is a listed VA
present in neither. Also reports queue_exclusions.json pc rows still listed, and the
starts-inside-another-function overlaps (HELP_WANTED 1.7) left in the list.

Stdlib only. Reads only; writes nothing. Run from anywhere:
    python work/research/binary_order_check.py
"""
import json
import re
import collections
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LIST = ROOT / "reconstructed_src" / "Original_Binary_Order_PC_1002.cpp"
REG = ROOT / "reports" / "verified_registry.json"
QUEUE = ROOT / "reports" / "full_remaining_queue.json"
EXCL = ROOT / "reports" / "queue_exclusions.json"

TODO_RE = re.compile(r"^// \[TODO\] 0x([0-9A-Fa-f]{8}) (.*) \((\d+) B\)$")
DONE_RE = re.compile(r"^// \[VERIFIED\] (.*) \((0x[0-9A-Fa-f]{8}), (\d+) B\)$")
PROGRESS_RE = re.compile(r"^// PROGRESS: ([\d,]+) of ([\d,]+) functions matched")

# --- parse the list (last occurrence of a VA wins, as in known_from_files) ---
listed = {}          # va -> (status, symbol, size)
occurrences = collections.defaultdict(list)
unmatched_markers = []
header_progress = None
for lineno, raw in enumerate(LIST.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
    if header_progress is None:
        m = PROGRESS_RE.match(raw)
        if m:
            header_progress = (int(m.group(1).replace(",", "")), int(m.group(2).replace(",", "")))
    m = TODO_RE.match(raw)
    if m:
        va, sym, size, status = int(m.group(1), 16), m.group(2), int(m.group(3)), "TODO"
    else:
        m = DONE_RE.match(raw)
        if m:
            sym, va, size, status = m.group(1), int(m.group(2), 16), int(m.group(3)), "VERIFIED"
        elif "[VERIFIED]" in raw or "[TODO]" in raw:
            unmatched_markers.append((lineno, raw))
            continue
        else:
            continue
    listed[va] = (status, sym, size)
    occurrences[va].append((status, size, lineno))

by_status = collections.Counter(v[0] for v in listed.values())
dups = {va: occ for va, occ in occurrences.items() if len(occ) > 1}
print(f"list: {LIST.name}")
print(f"  parsed entries (unique VAs): {len(listed)}  VERIFIED={by_status['VERIFIED']} TODO={by_status['TODO']}")
print(f"  duplicate VAs: {len(dups)}")
print(f"  marker-like lines not matching the generator regexes (header prose): {len(unmatched_markers)}")
for ln, raw in unmatched_markers:
    print(f"    line {ln}: {raw[:110]}")
print(f"  header PROGRESS line: {header_progress}")

# --- registry (pc) ---
reg_data = json.loads(REG.read_text(encoding="utf-8"))
registry = {}
reg_key_mismatch = 0
for key, e in reg_data.get("entries", {}).items():
    if e.get("bin") != "pc":
        continue
    va = int(str(e["va"]), 16)
    registry[va] = int(e.get("size") or 0)
    if key != f"pc:0x{va:08X}":
        reg_key_mismatch += 1
print(f"registry pc entries: {len(registry)} (key/va mismatches: {reg_key_mismatch})")

# --- queue file (pc) ---
queue_data = json.loads(QUEUE.read_text(encoding="utf-8"))
queue = {}
queue_dups = 0
for t in queue_data:
    if t.get("bin") != "pc" or "fva_int" not in t:
        continue
    va = int(t["fva_int"])
    queue_dups += va in queue
    queue[va] = int(t.get("size") or 0)
print(f"queue file pc tasks: {len(queue)} (duplicate VAs: {queue_dups}); "
      f"code_check values: {dict(collections.Counter(t.get('code_check') for t in queue_data if t.get('bin') == 'pc'))}")

# --- comparison 1: list vs registry (delta = registry - listed) ---
both_reg = sorted(set(listed) & set(registry))
mismatch_reg = [(va, listed[va][2], registry[va], registry[va] - listed[va][2], listed[va][0])
                for va in both_reg if listed[va][2] != registry[va]]
print(f"\nvs registry: present in both={len(both_reg)}  size-equal={len(both_reg) - len(mismatch_reg)}  "
      f"MISMATCHED={len(mismatch_reg)}")
print(f"  VERIFIED-listed but not in registry: {sum(1 for va, v in listed.items() if v[0] == 'VERIFIED' and va not in registry)}")
print(f"  TODO-listed but in registry:         {sum(1 for va, v in listed.items() if v[0] == 'TODO' and va in registry)}")
print(f"  registry VAs missing from list:      {len(set(registry) - set(listed))}")
print("  discrepancy table (VA | listed | registry | delta (reg-listed) | status in list):")
if mismatch_reg:
    for va, ls, rs, d, st in mismatch_reg:
        print(f"    0x{va:08X} | {ls} | {rs} | {d:+d} | {st}")
else:
    print("    (no rows)")
top3 = sorted(mismatch_reg, key=lambda r: -abs(r[3]))[:3]
print(f"  top 3 largest |delta|: {[(f'0x{va:08X}', d) for va, _l, _r, d, _s in top3] or 'none'}")

# --- comparison 2: list vs queue (covers TODO sizes, which the registry cannot) ---
both_q = sorted(set(listed) & set(queue))
mismatch_q = [(va, listed[va][2], queue[va], queue[va] - listed[va][2], listed[va][0])
              for va in both_q if listed[va][2] != queue[va]]
print(f"\nvs queue file: present in both={len(both_q)}  size-equal={len(both_q) - len(mismatch_q)}  "
      f"MISMATCHED={len(mismatch_q)}")
for st in ("VERIFIED", "TODO"):
    sub = [r for r in mismatch_q if r[4] == st]
    n = sum(1 for va in both_q if listed[va][0] == st)
    print(f"  {st}: compared={n} mismatched={len(sub)}")
for va, ls, qs, d, st in mismatch_q[:20]:
    print(f"    0x{va:08X} | listed {ls} | queue {qs} | {d:+d} | {st}")
print(f"  queue VAs missing from list: {len(set(queue) - set(listed))}")

# --- false-start candidates: listed VA in neither registry nor queue ---
false_starts = sorted(set(listed) - set(registry) - set(queue))
print(f"\nfalse-start candidates (listed, absent from registry AND queue): {len(false_starts)}")
for va in false_starts:
    st, sym, size = listed[va]
    print(f"    0x{va:08X} | {size} B | {st} | {sym}")

# --- exclusions: pc rows of queue_exclusions.json still listed/queued ---
excl = json.loads(EXCL.read_text(encoding="utf-8")).get("starts", {}).get("pc", [])
print(f"\nqueue_exclusions pc rows still present (kind: total / in list / in queue / in registry):")
for kind in sorted({r.get("kind") for r in excl}):
    vas = [int(str(r["va"]), 16) for r in excl if r.get("kind") == kind]
    print(f"  {kind}: {len(vas)} / {sum(v in listed for v in vas)} / {sum(v in queue for v in vas)} / "
          f"{sum(v in registry for v in vas)}")

# --- overlaps remaining in the list (cover walk; HELP_WANTED 1.7, undecided) ---
sizes = {va: v[2] for va, v in listed.items()}
cover_end, around, overlaps = 0, None, []
for va in sorted(sizes):
    if va < cover_end and around is not None:
        overlaps.append((around, va))
    if va + sizes[va] > cover_end:
        cover_end, around = va + sizes[va], va
print(f"\nstarts inside an earlier listed function's span (cover walk): {len(overlaps)}")
for a, v in overlaps:
    print(f"  0x{v:08X} ({listed[v][0]}, {sizes[v]} B) starts inside 0x{a:08X} "
          f"({listed[a][0]}, {sizes[a]} B, ends 0x{a + sizes[a]:08X})")

print("\nSUMMARY")
print(f"  parsed={len(listed)} (VERIFIED={by_status['VERIFIED']}, TODO={by_status['TODO']})")
print(f"  in_registry={len(both_reg)} size_matched={len(both_reg) - len(mismatch_reg)} mismatched_vs_registry={len(mismatch_reg)}")
print(f"  mismatched_vs_queue={len(mismatch_q)} false_start_candidates={len(false_starts)}")
