# HELP_WANTED 1.8, PC lane: are the sizes in the PC address-order list stale?

Scope: `reconstructed_src/Original_Binary_Order_PC_1002.cpp` only (PC list).
Checked 15 December 2026 against `reports/verified_registry.json` (pc entries) and
`reports/full_remaining_queue.json` (pc tasks) at HEAD.

## Verdict

**The PC list is not stale. Zero size mismatches, zero false-start candidates.**

| Measure | Count |
| :--- | ---: |
| Entries parsed from the list | 23,819 (21,232 VERIFIED + 2,587 TODO) |
| Listed VAs present in the registry (pc) | 21,232 |
| Of those, listed size = registry size | 21,232 |
| **Size mismatches vs registry** | **0** |
| Size mismatches vs queue file (all 23,819, incl. TODOs) | 0 |
| **False-start candidates (listed, in neither registry nor queue)** | **0** |

So the PC part of HELP_WANTED 1.8 (“still list the 100 re-measured functions with their
old sizes and the 63 false starts”) does not hold for this list at HEAD: it already
carries the settled sizes and starts. Note the 100/63 figures are three-build totals
(`docs/METHODOLOGY.md` §3: “On the three builds this re-measured 100 functions and
removed 63 false starts”); this lane measured PC only. The Xbox/prototype/PS2 lists
were not measured here.

## Method

- Parsed with the generator’s own regexes (`portal/tools/registry_outputs.py:849-850`,
  `_TODO_RE` / `_DONE_RE`): `// [VERIFIED] name (0xVA, N B)` and
  `// [TODO] 0xVA name (N B)`. Result: 23,819 unique VAs, no duplicates, no
  VERIFIED/TODO overlap. The only marker-like lines not matching are the 2 header
  prose lines (lines 5 and 7). Header agrees: `PROGRESS: 21,232 of 23,819`.
- Registry side: 21,232 pc entries (keys `pc:0x…`, all well-formed). Every
  VERIFIED-listed VA is in the registry; no TODO-listed VA is; no registry VA is
  missing from the list.
- Queue side: `reports/full_remaining_queue.json` holds 23,819 pc tasks on this
  machine (gitignored local build, all `code_check=4` — see Caveats). Every listed VA
  is in it, every queue VA is listed, and all sizes agree — including the 2,587 TODO
  sizes, which the registry alone cannot check.
- Delta convention below: `delta = registry size − listed size`.

## Discrepancy table (list vs registry)

| VA | Listed size | Registry size | Delta | Status in list |
| :--- | ---: | ---: | ---: | :--- |
| *(no rows — 0 mismatches in 21,232 compared entries)* | | | | |

Largest deltas: none — there are no discrepancies to rank.

## False-start candidates

Listed VAs absent from **both** the registry and the queue: **none (0)**.

Cross-checks against the tracked exclusion/queue inputs, for the same question:

| Source (pc) | Rows | In list | In queue file | In registry |
| :--- | ---: | ---: | ---: | ---: |
| `queue_exclusions.json` kind `nonstart` | 73 | **0** | 0 | 0 |
| `queue_exclusions.json` kind `protection` | 27 | 27 | 27 | 15 |

The `protection` rows are not false starts (functions the copy protection cut into;
they stay queued/listed by design, `registry_outputs.drop_excluded` docstring). The 4
pc `nonstart` rows in `reports/reopened_matches.json` (0x00705430, 0x007073A0,
0x006DEDF0, 0x00707D80) are likewise absent from the list.

Two further identity checks, run against this machine’s queue + binary:

- The generator’s own settled-queue pass (`registry_outputs.settle_queue`, the one
  `write_outputs` applies before writing) is the identity on the current pc queue:
  nothing dropped, no size given back (pc exclusions contain no `library`/`bink` rows,
  and no `nonstart` row is present in the queue to drop or refund).
- Re-running the binary-derived settle (`queue_builder.settle_queue` =
  `sf_binaries.settle_overlaps` on `binaries/Scarface.exe`, verified VAs proven):
  0 resized, 0 false starts dropped, VA set unchanged. The queue file’s sizes are
  already the re-measured ones.

## Not counted above: the 2 undecided overlaps (HELP_WANTED 1.7)

Two listed TODO starts fall inside an earlier listed function’s span. They are in both
the list and the queue, so they are not false-start candidates under the test above;
1.7 records them as undecided (“2 on PC”):

| Inside | Span | Start inside it |
| :--- | :--- | :--- |
| 0x00479E00 (TODO, 883 B, ends 0x0047A173) | | 0x0047A080 (TODO, 243 B) |
| 0x005A9FE0 (TODO, 844 B, ends 0x005AA32C) | | 0x005AA1DE (TODO, 334 B) |

Regeneration from a settled queue will keep these two until a third rule decides them.

## What regeneration must fix (and its inputs)

For the PC list: **nothing** — regenerating from the current settled queue and
registry reproduces exactly the listed VA set and sizes (verified above); only the
header/progress counts would move if either input’s counts change.

Inputs a correct regeneration needs, in order:

1. **Game files in `binaries/`** — `Scarface.exe` (plus `Scarface_unprotected.exe`
   beside it for the protection rows / readable range). Sizes are measured from the
   binary, never estimated.
2. **Tracked seed inputs** — `reports/known_functions.json`,
   `reports/extra_function_starts.json`, `reports/library_functions.json`,
   `reports/queue_exclusions.json` (assembled by `queue_builder.seed_data`).
3. **A settled queue** — `reports/full_remaining_queue.json` built by
   `portal/tools/queue_builder.py` (`build_queue`): per-start Capstone sizing,
   `settle_overlaps` (re-measure functions that run over a certain start; drop false
   starts), label-drop, library/exclusion filtering, verified sizes forced from the
   registry. Code stamp `code_check=4` post-dates `settle_overlaps` (2026-11-13), so
   a `code_check=4` queue file is already settled on this point.
4. **The current registry** — `reports/verified_registry.json`; VERIFIED blocks and
   their sizes come from it verbatim.
5. **The generator** — `portal/tools/registry_outputs.py:write_outputs`, which first
   applies its own exclusions pass (`settle_queue`: drop `nonstart`/`library`/`bink`
   unless verified, refund a dropped non-start’s bytes to the predecessor ending
   there), then writes VERIFIED blocks from the registry and `[TODO]` lines from the
   settled queue.

Trap to avoid (how 1.8 persisted): running the generator **without** a queue file
falls back to `known_from_files`, which parses the old lists themselves — stale sizes
and false starts would be faithfully re-emitted. Whoever regenerates must pass a
settled queue built as in (3), on a machine with the program file(s) present. On a
fresh clone the queue file does not exist (it is gitignored) and must be built first.

## Caveats

- The queue file is a local, gitignored artifact of this machine. The registry
  comparison (the prescribed one) needs no local files and is fully reproducible from
  HEAD; the queue/TODO-size and binary-settle checks used this machine’s queue built
  from `binaries/Scarface.exe`.
- Archived lanes (xb/proto/ps2) were out of scope; whether their lists still show the
  pre-settle sizes/starts is unmeasured here.

## Reproduce

    python work/research/binary_order_check.py

Stdlib only; reads the four files above, writes nothing, prints the counts and tables
used here.

## Appendix: `work/research/binary_order_check.py`

```python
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
```
