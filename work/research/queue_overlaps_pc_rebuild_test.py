#!/usr/bin/env python3
"""Scratch test of a proposed third settle rule on ALL PC overlap cases reconstructable here.

Mirrors queue_builder.build_queue's PC lane (portal/tools/queue_builder.py lines 289-366,
read-only import) to rebuild the PRE-settle extent set, runs the current two rules
(sf_binaries.settle_overlaps), then applies the proposed third rule (below) to every
pre-settle overlap and to whatever the current rules leave overlapping.

Proposed Rule 3 (drop the later start L, keep earlier E's size) fires only when ALL hold:
  R3a  L is inside E's span and L is in E's recursive-descent instruction walk
       (instruction_starts), on an instruction boundary - not mid-instruction (that is Rule 2).
  R3b  L is reached in that walk only by fallthrough: the walk instruction immediately
       before L (by address) ends exactly at L and is not a jump/ret/int3, and no decoded
       jump instruction in E targets L, and no decoded jump in ANY extent span targets L.
  R3c  No decoded `call` in ANY extent span (pre-settle extents, linear decode as in
       queue_builder's really_called) targets L; L is not in a vtable, not proven
       (verified/known), and no raw dword in the image equals L.
  R3d  L's extent ends at exactly E's end (shared epilogue/tail).
Correctness reference: where the current two rules decide (resize E / drop L), Rule 3 must
not contradict (Rule 3 drop-L where Rule 1 resized = contradiction; Rule 3 not firing where
Rule 2 dropped = no contradiction, Rule 2 already decided). For the remaining overlaps its
verdict is checked against the manual per-pair evidence in queue-overlaps-pc.md.
Read-only: imports portal tools, reads binaries + reports, prints only.
"""
import sys, json, struct, pathlib, bisect, time
ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "portal" / "tools"))
import sf_binaries as SB
import queue_builder as QB
from sf_binaries import BinaryImage, Extent, collect_call_targets, decoded_targets, function_extent, not_compiled_reason, settle_overlaps

t0 = time.time()
def log(*a):
    print(f"[{time.time()-t0:7.1f}s]", *a, flush=True)

b = "pc"
p = ROOT / "binaries" / "Scarface.exe"
img = BinaryImage(p)
seed = QB.seed_data(ROOT)
known_functions, extra_starts, library = seed["known_functions"], seed["extra_starts"], seed["library"]
reg = json.loads((ROOT / "reports/verified_registry.json").read_text())
verified_keys = {k: int(e.get("size") or 0) for k, e in reg.get("entries", {}).items() if k.startswith("pc:")}
old_queue = json.loads((ROOT / "reports/full_remaining_queue.json").read_text())
old_by_key = {f"{t['bin']}:0x{t['fva_int']:08X}": t for t in old_queue if "fva_int" in t and t.get("bin") in QB.LANES}

calls = collect_call_targets(img)
vt = QB.vtable_methods(img)
kf = {int(f["va"], 16): f for f in (known_functions or []) if f.get("bin") == b}
starts = set(vt) | set(kf) | {t["fva_int"] for k, t in old_by_key.items() if k.startswith(b + ":")}
starts |= {int(v, 16) for v in (extra_starts or {}).get(b, [])}
not_ours = {int(v, 16) for v in (library or {}).get(b, [])}
lo, hi = QB.pc_range(img)
starts = {s for s in starts | calls if lo <= s < hi}
known = set(calls) | set(vt) | set(kf)
verified_spans = [(int(k.split(":")[1], 16), int(n)) for k, n in verified_keys.items()
                  if k.startswith(b + ":") and int(n or 0) > 0]
solid = set(vt) | set(kf) | {va for va, _n in verified_spans}
solid |= {t for t in decoded_targets(img, verified_spans)[0] if img.section_of(t)}
log(f"candidate starts={len(starts)} vt={len(vt)} kf={len(kf)} calls(byte)={len(calls)} solid={len(solid)} pc_range={hex(lo)}-{hex(hi)}")

extents = {}
for i, va in enumerate(sorted(starts)):
    if i % 5000 == 0:
        log(f"sized {i}/{len(starts)}")
    sec = img.section_of(va)
    if not sec or not sec.is_code or sec.library:
        continue
    if va in not_ours and va not in kf and f"{b}:0x{va:08X}" not in verified_keys:
        continue
    e = function_extent(img, va, known, solid_starts=solid)
    if va in kf:
        e = Extent(va, int(kf[va]["size"]), True, "size proven by an earlier exact match",
                   has_jump_table=e.has_jump_table if e.ok else False)
    elif verified_keys.get(f"{b}:0x{va:08X}"):
        e = Extent(va, int(verified_keys[f"{b}:0x{va:08X}"]), True, "size proven by its verified match",
                   has_jump_table=e.has_jump_table if e.ok else False)
    if e.ok and va + e.size > QB.pc_range(img)[1]:
        continue
    if e.ok and e.size >= 1 and (va in kf or not not_compiled_reason(img, va, e.size)):
        extents[va] = e
log(f"pre-settle extents={len(extents)}")

def cover_overlaps(sizes):
    """(earlier, later) pairs by the cover walk both settle_overlaps and build_queue use."""
    out = []
    cover_end, around = 0, None
    for va in sorted(sizes):
        if va < cover_end and around is not None:
            out.append((around, va))
        if va + sizes[va] > cover_end:
            cover_end, around = va + sizes[va], va
    return out

sizes0 = {va: e.size for va, e in extents.items()}
pre = cover_overlaps(sizes0)
log(f"PRE-settle cover overlaps: {len(pre)}")

proven = set(kf) | {va for va in extents if f"{b}:0x{va:08X}" in verified_keys}
resized, false_starts = settle_overlaps(img, dict(sizes0), set(vt), calls, proven)
log(f"Rule1 resized={len(resized)} Rule2 dropped={len(false_starts)}")
sizes1 = {**sizes0, **resized}
for va in false_starts:
    sizes1.pop(va, None)
rem = cover_overlaps(sizes1)
log(f"remaining overlaps after current two rules (cover walk): {len(rem)} {[ (hex(a),hex(l)) for a,l in rem]}")

# sanity vs shipped queue sizes
qmap = {t["fva_int"]: t["size"] for t in old_queue if t.get("bin") == "pc"}
both = [va for va in sizes1 if va in qmap]
mismatch = [va for va in both if sizes1[va] != qmap[va]]
log(f"settled-vs-queue: common={len(both)} size-mismatches={len(mismatch)} {[hex(x) for x in mismatch[:10]]}")

# ---- Rule 3 machinery over the PRE-settle extent spans (as build_queue's really_called) ----
log("decoding pre-settle spans for decoded calls/jumps ...")
spans = [(va, e.size) for va, e in sorted(extents.items())]
dec_calls, dec_jumps = decoded_targets(img, spans)
jumpers_to = {}
for s, tg in dec_jumps.items():
    for t in tg:
        jumpers_to.setdefault(t, set()).add(s)
dword_cache = {}
def has_dword(tgt):
    if tgt not in dword_cache:
        dword_cache[tgt] = struct.pack("<I", tgt) in img.data
    return dword_cache[tgt]

def rule3(earlier, later, sizes):
    """True if proposed Rule 3 fires (drop later). sizes = the sizes in force for ends."""
    if later not in dec_calls and later in vt:
        return False
    if later in proven:
        return False
    if later in dec_calls:
        return False
    if has_dword(later):
        return False
    if later + (sizes.get(later, 0)) != earlier + sizes[earlier]:
        return False
    if later in jumpers_to:
        return False
    walked = SB.instruction_starts(img, earlier, sizes[earlier])
    if later not in walked:
        return False
    preds = [a for a in walked if a < later]
    if not preds:
        return False
    a = max(preds)
    if a + walked[a] != later:
        return False
    blob = img.read(a, walked[a])
    md = SB._cs()
    ins = next(iter(md.disasm(blob, a)), None)
    if ins is None or ins.mnemonic.startswith("j") or ins.mnemonic in ("ret", "int3", "jmp"):
        return False
    return True

# evaluate Rule 3 on every pre-settle pair, judged against current-rules outcomes
agree = contradict = fires = already = 0
detail = []
for earlier, later in pre:
    r1 = earlier in resized
    r2 = later in false_starts
    r3 = rule3(earlier, later, sizes0)
    if r3:
        fires += 1
    if r1 and r3:
        contradict += 1; detail.append(("CONTRADICT rule1-resized", earlier, later))
    elif r2 and r3:
        agree += 1; detail.append(("agree rule2-dropped (r3 also drops)", earlier, later))
    elif r3:
        detail.append(("r3-only (undecided by current rules)", earlier, later))
    elif r1 or r2:
        already += 1
log(f"pre-settle pairs={len(pre)} rule3-fires={fires} agrees-with-rule2={agree} contradicts-rule1={contradict} decided-by-current-and-r3-silent={already}")
for tag, e_, l_ in detail:
    log(f"  {tag}: earlier=0x{e_:08X} (size0={sizes0[e_]}) later=0x{l_:08X} (size0={sizes0.get(l_)})")

# remaining pairs under sizes1: rule3 with settled sizes (ends unchanged except resized earliers)
log("--- remaining pairs, Rule 3 re-checked with settled sizes ---")
for earlier, later in rem:
    r3 = rule3(earlier, later, sizes1)
    log(f"  0x{earlier:08X}+{sizes1[earlier]} / 0x{later:08X}+{sizes1[later]} same_end={earlier+sizes1[earlier]==later+sizes1[later]} Rule3(drop later)={r3}")

# also: does Rule 3 fire on ANY settled pair besides rem? (sizes1 overlaps == rem by construction)
log(f"done in {time.time()-t0:.1f}s")
print(json.dumps({
    "pre_settle_extents": len(extents),
    "pre_overlaps": len(pre),
    "rule1_resized": len(resized),
    "rule2_dropped": len(false_starts),
    "remaining": [[hex(a), hex(l)] for a, l in rem],
    "settled_vs_queue_common": len(both),
    "settled_vs_queue_size_mismatches": len(mismatch),
    "mismatch_examples": [hex(x) for x in mismatch[:10]],
    "rule3_fires_on_pre": fires,
    "rule3_agrees_rule2": agree,
    "rule3_contradicts_rule1": contradict,
    "rule3_only": [[tag, hex(e_), hex(l_)] for tag, e_, l_ in detail if tag.startswith("r3-only")],
}, indent=1))
