# A retiring package in the old-only selection skips its release, and its mark is cleared anyway

**Seen in:** the PC code itself, read through `portal/agent.py packet pc 0x004B8850`
(311 bytes, no matched C++ in `reconstructed_src/pc` for this function yet, so the
disassembly and the packet's generated starter are the evidence).
**Source of the claim:** `docs/GAME_BUGS.md` lines 14–23 and the role recorded for
this function in `reports/recomp_leads_xb.json` lines 25–31.

**Claim.** When the camera's selection changes, the function that applies a selection
to its packages tests each old-only package's state against the mask 0x6FE. A package
that is retiring (state 0x100) fails that test, so the release call is skipped; its
selection mark is cleared either way, and a request queued for it earlier by the camera
is left in the retry queue.

**PC and twin.** PC 0x004B8850; Xbox twin 0x00093C70 (`reports/recomp_leads_xb.json`
lines 25–27, how_sure "sure"; also `docs/GAME_BUGS.md` line 17). `reports/pairing_xb_pc.json`
has no entry for either address, so the twin pairing rests on the recompilation report's
pairing, not on that file.

**Evidence.** The decisive instructions are in `work/packet_0x004B8850.txt`:

- At +7A to +85 the package state is extracted and tested against the mask word:
  `mov eax, [esi+0x20]` (packet line 53), `shl ecx, 0xd` / `sar ecx, 0xd` (lines 55–56,
  the signed 19-bit field), then `test [0x73bd10], ecx` at +85 (packet line 57)
  and `setne cl` at +8B. The value stored at PC 0x73BD10 is recorded as 0x6FE in
  `docs/GAME_BUGS.md` line 27 ("read from … 0x73BD10 on PC"); the packet shows the
  address tested, not the data word. 0x100 has bit 8 set, and 0x6FE does not set bit 8
  (0x6FE & 0x100 = 0), so a retiring package produces cl = 0.
- The selection mark is read at +8E to +94 (`shr eax, 0x18` / `and eax, 3` / `cmp eax, 1`,
  packet lines 59–61). Mark 1 falls through the test at +99 only when the mask test
  failed; mark 2 is handled at +E5.
- The old-only branch is at +E5: `cmp eax, 2` (packet line 90), then at +EA
  `test cl, cl` and +EC `je 0x105` (packet lines 92–93). When the mask test failed
  (cl = 0, the retiring case) the branch jumps straight to +105, skipping both calls
  in between.
- The skipped release call is the one at +F2, `E8 39 E0 FF FF` (packet line 96):
  preceded by `push 0` at +EE and `mov ecx, esi` at +F0, its relative target works out
  to PC 0x004B6980, the "Releases a package" function of `reports/recomp_leads_xb.json`
  lines 33–36. The second skipped call, at +100, targets 0x004B6830.
- The mark is cleared on the skipped path too: +105 `and byte ptr [esi+0x23], 0xfc`
  (packet line 101) is the first instruction at the jump target, so the retiring
  old-only package loses its mark (bits 0–1 of the byte at package+0x23, the same
  mark read at +8E) without the release call having run. The packet's starter
  (`work/pc_004B8850.cpp`, generated from the same disassembly) reads the same way:
  `if (!((unsigned char)r_ecx)) goto L_105;` before `sub_004B6980(0)`, with
  `*(unsigned char*)(r_esi + 35) &= 252;` at the common label.

No instruction on the path from +EC to +105+ touches the retry queue: the queue erase
lives in the release function itself (`reports/recomp_leads_xb.json` line 36: the call
to 0x4B4F40 at 0x4B6AA5 on PC), so skipping the release is what leaves the queued
request behind. That last step is the report's, through the release function's role,
not something this packet shows directly.

**Verdict: confirmed** (for the code behaviour claimed). The PC disassembly shows
exactly the structure the report describes: old-only (mark 2) plus a failed mask test
skips the 0x004B6980 release call and still clears the mark at +105. The one premise
taken from the project record rather than the packet is the mask value itself:
`docs/GAME_BUGS.md` line 27 records 0x6FE as the word read from 0x73BD10, and 0x100
fails that mask. The live stall (the package reloading, the Drive-In never starting)
depends on timing and on the queue replay at PC 0x4B5BD0, which this check did not
re-observe; `docs/GAME_BUGS.md` lines 10–11 already say the same of the real PC.

**What would settle the remaining doubt.** Read the four bytes at PC 0x73BD10 in the
game's own program file and confirm 0x6FE — the packet prints instructions, not that
data word. Packeting the release function 0x004B6980 would also confirm directly that
the erase of the retry-queue entry (claimed at its +0x125, PC 0x4B6AA5) is inside the
call that the retiring package never makes.
