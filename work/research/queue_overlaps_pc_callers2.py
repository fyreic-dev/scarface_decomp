#!/usr/bin/env python3
"""Follow-up scratch: who (decoded) calls each of the 4 VAs, incl. verified spans (not in queue);
and the exact host instruction for the pair-2 byte-scan site. Read-only."""
import sys, json, struct, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "portal" / "tools"))
import sf_binaries as SB

img = SB.BinaryImage(ROOT / "binaries" / "Scarface.exe")
targets = {0x00479E00, 0x0047A080, 0x005A9FE0, 0x005AA1DE}

# verified spans from registry
reg = json.loads((ROOT / "reports/verified_registry.json").read_text())
entries = reg.get("entries", {})
spans = []
for k, e in entries.items():
    if k.startswith("pc:"):
        try:
            va = int(k.split(":")[1], 16); n = int(e.get("size") or 0)
        except Exception:
            continue
        if n > 0:
            spans.append((va, n, e.get("symbol")))
print(f"verified pc spans: {len(spans)}")

md = SB._cs()
from capstone import x86_const as X
hits = {t: [] for t in targets}
for va, n, sym in spans:
    blob = img.read(va, n)
    if not blob:
        continue
    for insn in md.disasm(blob, va):
        if insn.mnemonic in ("call", "jmp") and insn.operands and insn.operands[0].type == X.X86_OP_IMM:
            t = insn.operands[0].imm & 0xFFFFFFFF
            if t in targets:
                hits[t].append((insn.address, va, sym, insn.mnemonic, insn.op_str))
for t in sorted(targets):
    print(f"0x{t:08X}: {len(hits[t])} decoded call/jmp sites in verified pc spans")
    for h in hits[t][:10]:
        print("   site=0x%08X in 0x%08X (%s) %s %s" % h)

# registry entry that mentions 5A9FE0
e = entries.get("pc:0x005D3640")
print("\npc:0x005D3640 size", e.get("size") if e else None, "symbol", e.get("symbol") if e else None)
if e:
    print((e.get("code") or "")[:1500])

# pair-2 byte-scan site host, exact bytes around 0x72A150 function (queue size 33)
va = 0x0072A150
blob = img.read(va, 0x40)
print(f"\nsub_0072A150 bytes 0x{va:X}:", " ".join(f"{x:02X}" for x in blob[:0x30]))
for insn in md.disasm(blob, va):
    mark = " <-- E8 site inside this" if insn.address < 0x0072A167 < insn.address + insn.size else ""
    print(f"  0x{insn.address:08X} +0x{insn.address-va:02X}: {insn.bytes.hex(' '):20s} {insn.mnemonic} {insn.op_str}{mark}")
    if insn.address > 0x0072A167 + 8:
        break
site = 0x0072A167
rel = struct.unpack_from("<i", img.read(site, 5), 1)[0]
print(f"E8 at 0x{site:08X}: rel32={rel:#x} target=0x{site+5+rel:08X} bytes={img.read(site,5).hex(' ')}")

# pair-1 site detail
va1 = 0x00479E00
for insn in md.disasm(img.read(va1+0x270, 0x20), va1+0x270):
    print(f"pair1 +0x{insn.address-va1:X}: {insn.bytes.hex(' ')} {insn.mnemonic} {insn.op_str}")
site1 = 0x0047A076
rel1 = struct.unpack_from("<i", img.read(site1, 5), 1)[0]
print(f"E8 at 0x{site1:08X} (+0x{site1-va1:X}): rel32={rel1:#x} target=0x{site1+5+rel1:08X} bytes={img.read(site1,5).hex(' ')}; host insn at 0x47A073 is the mov byte [esp+0x5e8],0 whose disp low byte is 0xE8")
