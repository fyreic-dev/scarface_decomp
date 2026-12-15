#!/usr/bin/env python3
"""Scratch detail for the 2 PC overlap pairs. Read-only: imports portal sf_binaries/queue_builder
functions, reads binaries/Scarface.exe (with protection-removed copy filled in by BinaryImage)
and reports/*.json. Writes nothing except stdout.
"""
import sys, json, struct, pathlib, collections
ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "portal" / "tools"))
import sf_binaries as SB
import queue_builder as QB

PAIRS = [(0x00479E00, 0x0047A080), (0x005A9FE0, 0x005AA1DE)]
q = json.loads((ROOT / "reports/full_remaining_queue.json").read_text())
qt = {t["fva_int"]: t for t in q if t.get("bin") == "pc"}
img = SB.BinaryImage(ROOT / "binaries" / "Scarface.exe")
print("sections:", [(s.name, hex(s.va), hex(s.raw_size), s.is_code) for s in img.code_sections()])
print("reference copy present:", img.reference is not None)

def hx(va, n):
    b = img.read(va, n) or b""
    return " ".join(f"{x:02X}" for x in b)

# registry / seed files
for name in ["known_functions.json", "extra_function_starts.json", "queue_exclusions.json", "library_functions.json", "eh_frames_pc.json", "verified_registry.json"]:
    p = ROOT / "reports" / name
    print(f"\n-- {name} exists={p.exists()}")
    if not p.exists():
        continue
    txt = p.read_text(encoding="utf-8", errors="ignore")
    for va in [x for pair in PAIRS for x in pair]:
        needle = f"{va:08X}"
        low = needle.lower()
        # cheap textual hits (08X / lowercase forms); offsets vary by file format
        hits = [i for i in range(len(txt)) if txt[i:i+8].upper() == needle]
        if hits:
            print(f"  0x{va:08X}: {len(hits)} textual hit(s), first context: {txt[max(0,hits[0]-80):hits[0]+120]!r}")

try:
    vt = QB.vtable_methods(img)
    print("\nvtable_methods entries:", len(vt))
except Exception as e:
    vt = {}
    print("vtable_methods failed:", repr(e))

calls_byte = SB.collect_call_targets(img)
print("collect_call_targets (byte scan E8):", len(calls_byte))

# byte-scan E8 sites targeting each later VA (site = VA of the 0xE8 byte), anywhere in code sections
def e8_sites(tgt):
    out = []
    for s in img.code_sections():
        blob = img.data[s.raw:s.raw+s.raw_size]
        lo, hi = s.va, s.va + s.raw_size
        i = blob.find(b"\xE8")
        while i != -1:
            if i + 5 <= len(blob):
                rel = struct.unpack_from("<i", blob, i+1)[0]
                if s.va + i + 5 + rel == tgt and lo <= tgt < hi:
                    out.append(s.va + i)
            i = blob.find(b"\xE8", i+1)
    return out

def dword_sites(tgt):
    pat = struct.pack("<I", tgt)
    out = []
    start = 0
    while True:
        i = img.data.find(pat, start)
        if i == -1:
            break
        sec = img.section_of(0)  # placeholder
        # map file offset to VA via sections
        va = None
        for s in img.sections:
            if s.raw <= i < s.raw + max(s.raw_size, 0):
                va = s.va + (i - s.raw)
        out.append((i, hex(va) if va is not None else None))
        start = i + 1
    return out

def containing(va):
    cand = None
    for sva, t in sorted(qt.items()):
        if sva <= va < sva + t["size"]:
            cand = (sva, t["size"], t.get("symbol"))
        elif sva > va:
            break
    return cand

# decoded call/jump targets over ALL pc queue spans (linear decode, as queue_builder does for really_called)
print("\ndecoding all pc spans for decoded callers/jumpers ...")
spans = [(va, t["size"]) for va, t in sorted(qt.items())]
decoded_calls, decoded_jumps = SB.decoded_targets(img, spans)
print(f"decoded call targets: {len(decoded_calls)}; spans with jumps: {len(decoded_jumps)}")

for earlier, later in PAIRS:
    print("\n" + "=" * 90)
    print(f"PAIR earlier=0x{earlier:08X} later=0x{later:08X}")
    for va in (earlier, later):
        t = qt.get(va)
        print(f"  queue 0x{va:08X}: size={t['size'] if t else None} sym={t.get('symbol') if t else None} hint={t.get('hint') if t else None!r} ref={t.get('ref') if t else None}")
    esz, lsz = qt[earlier]["size"], qt[later]["size"]
    print(f"  earlier end=0x{earlier+esz:08X} later end=0x{later+lsz:08X} same_end={earlier+esz==later+lsz}")
    print(f"  in vtable_methods: earlier={earlier in vt} later={later in vt} "
          f"{vt.get(later)} {vt.get(earlier)}")
    print(f"  in byte-scan calls: earlier={earlier in calls_byte} later={later in calls_byte}")
    print(f"  in decoded calls (all queue spans): earlier={earlier in decoded_calls} later={later in decoded_calls}")
    jumpers = [s for s, tg in decoded_jumps.items() if later in tg]
    callers_decoded = []
    # decoded_targets only returns the set of calls, not sites; recompute sites below from E8 scan + decode at site
    print(f"  decoded jumpers (spans whose linear decode jumps to later): {[hex(x) for x in jumpers]}")
    print(f"  bytes before later [-16..0): {hx(later-16,16)}")
    print(f"  bytes at later [0..16): {hx(later,16)}")
    print(f"  bytes at common end [-8..+16): {hx(earlier+esz-8,24)}")
    nxt = min([v for v in qt if v > earlier+esz-1], default=None)
    # next queue start at/after common end
    after = sorted(v for v in qt if v >= earlier+esz)
    print(f"  next queue start at/after common end: {hex(after[0]) if after else None} gap_bytes={after[0]-(earlier+esz) if after else None}")
    prevs = sorted(v for v in qt if v < earlier)
    print(f"  prev queue start before earlier: {hex(prevs[-1]) if prevs else None} size={qt[prevs[-1]]['size'] if prevs else None} end={hex(prevs[-1]+qt[prevs[-1]]['size']) if prevs else None}")
    # settle_overlaps pieces
    before = img.read(later-3, 3) or b"\0\0\0"
    after_an_end = before[2] in (0xCC, 0xC3, 0x90) or before[0] == 0xC2
    print(f"  after_an_end(later)={after_an_end} bytes[-3:]={' '.join(f'{x:02X}' for x in before)} -> solid(later) by rule1 = certain/proven or (called and after_an_end): not in vt, not verified-queued")
    walked = SB.instruction_starts(img, earlier, esz)
    print(f"  instruction_starts(earlier): later in walk={later in walked} size_at_later={walked.get(later)} "
          f"mid-instruction={[a for a,n in walked.items() if a < later < a+n]}")
    # preceding instruction in the walk
    preds = sorted(a for a in walked if a < later)
    if preds:
        a = preds[-1]
        print(f"    predecessor insn in walk: 0x{a:08X} (+0x{a-earlier:X}) len={walked[a]} bytes={hx(a, walked[a])} end==later:{a+walked[a]==later}")
    e_same = SB.function_extent(img, earlier, set(qt), max_size=later-earlier)
    print(f"  function_extent(earlier, max_size=later-earlier=0x{later-earlier:X}): ok={e_same.ok} size={e_same.size} (0x{e_same.size:X}) reason={e_same.reason!r}")
    print(f"    not_compiled_reason(earlier, that size)={SB.not_compiled_reason(img, earlier, e_same.size)!r}")
    e_full = SB.function_extent(img, earlier, set(qt))
    print(f"  function_extent(earlier, known=all queue starts): ok={e_full.ok} size={e_full.size} (0x{e_full.size:X}) tails={[hex(x) for x in e_full.tail_calls]}")
    e_lat = SB.function_extent(img, later, set(qt))
    print(f"  function_extent(later, known=all queue starts): ok={e_lat.ok} size={e_lat.size} (0x{e_lat.size:X}) reason={e_lat.reason!r} tails={[hex(x) for x in e_lat.tail_calls]}")
    print(f"  not_compiled_reason(later, queued size)={SB.not_compiled_reason(img, later, lsz)!r}")
    print(f"  not_compiled_reason(earlier, queued size)={SB.not_compiled_reason(img, earlier, esz)!r}")
    # jumps inside earlier span (linear decoded_targets for just this span)
    _c, j = SB.decoded_targets(img, [(earlier, esz)])
    jt = j.get(earlier, set())
    print(f"  earlier's own decoded jump targets incl later={later in jt}; targets in [later, common_end): "
          f"{[hex(x) for x in sorted(jt) if later <= x < earlier+esz]}")
    _c2, j2 = SB.decoded_targets(img, [(later, lsz)])
    print(f"  later's own decoded jump targets in its span (self-loops etc): {[hex(x) for x in sorted(j2.get(later,set())) if later <= x < later+lsz]}")
    # E8 byte-scan sites
    sites = e8_sites(later)
    print(f"  E8 byte-scan sites targeting later: {[hex(x) for x in sites]}")
    for site in sites:
        cont = containing(site)
        print(f"    site 0x{site:08X} containing queue fn={cont} bytes={hx(site,5)}")
        if cont:
            cva, csz, _ = cont
            w = SB.instruction_starts(img, cva, csz)
            # linear decode from container start: is site on a linear boundary? and recursive walk?
            print(f"      site in recursive walk of container: {site in w} (len={w.get(site)}); "
                  f"site is mid-insn in walk: {[hex(a) for a,n in w.items() if a < site < a+n]}")
            blob = img.read(cva, csz)
            md = SB._cs()
            lin = {i.address: i for i in md.disasm(blob, cva)}
            if site in lin:
                ins = lin[site]
                print(f"      linear decode at site: {ins.mnemonic} {ins.op_str} size={ins.size}")
            else:
                host = [a for a,i in lin.items() if a < site < a+i.size]
                print(f"      linear decode: site NOT on boundary; inside linear insn at {[hex(a) for a in host]} "
                      f"{[(lin[a].mnemonic, lin[a].op_str) for a in host]}")
    ds = dword_sites(later)
    print(f"  raw dword occurrences of later VA in file image: {len(ds)} {ds[:12]}")
    for off, va_s in ds[:8]:
        print(f"    fileoff={off:#x} va={va_s} context bytes={img.data[off-8:off+12].hex(' ')}")
    # also dword for earlier for contrast
    ds2 = dword_sites(earlier)
    print(f"  raw dword occurrences of earlier VA: {len(ds2)} {ds2[:6]}")
