# The free-slot picker treats a ready package as still holding its slot

**Seen in:** the PC code itself: matched C++ in `reconstructed_src/pc/engine/GlobalFunctions.cpp`
lines 153270–153311, cross-checked against `portal/agent.py packet pc 0x004B7F70`
(58 bytes, "ALREADY MATCHED").
**Source of the claim:** `docs/GAME_BUGS.md` lines 20–21 (the Drive-In package "finds
no free slot (PC 0x4B7F70)") and the role recorded in `reports/recomp_leads_xb.json`
lines 81–86.

**Claim.** The function that picks a free streaming slot in a context returns the first
enabled entry that is empty or whose package is idle (state 0x01). A ready package
(state 0x40) does not free its entry: the picker passes over it, and if every enabled
entry is held that way it reports no free slot.

**PC and twin.** PC 0x004B7F70; Xbox twin 0x00093590 (`reports/recomp_leads_xb.json`
lines 81–84, how_sure "sure", sizes 58/58; also `docs/GAME_BUGS.md` line 21).
`reports/pairing_xb_pc.json` has no entry for either address (its nearest neighbours are
0x000934A0 → 0x004B7E80 and 0x000935D0 → 0x004B7FB0), so the twin pairing rests on the
recompilation report's pairing, not on that file.

**Evidence.** The matched C++ (`reconstructed_src/pc/engine/GlobalFunctions.cpp`):

- Line 153272 states the summary the code then implements: "Returns the first enabled
  slot whose object is absent or has kind one, or 255 when no slot qualifies."
- Lines 153294–153296: the loop bound is `n = m_Field52` (the slot count).
- Line 153297: the entry must be enabled (`if (m_Flags3C[i])`) before it can be
  returned at all.
- Lines 153298–153300: an empty entry (`Node* p = m_Ptr0C[i]; if (!p)`) returns its
  index at once.
- Lines 153302–153306: otherwise the package's 19-bit state field at package+0x20
  (`int t = p->value;`, the same field the selection applier at PC 0x4B8850 reads with
  `shl`/`sar` 0xd) is compared exactly: `if (t == 1) return i;`. State 0x40 therefore
  does not return; the loop advances.
- Line 153310: when no enabled entry qualifies, the function returns 0xFF.

The packet disassembly (`work/packet_0x004B7F70.txt`) says the same thing instruction
by instruction: `cmp byte ptr [edx+ecx+0x3c], 0` at +13 (enabled flags, packet line 16),
`mov edx, [ecx+edx*4+0xc]` at +1A (slot pointers, line 18), `test edx, edx` / `je 0x38`
at +1E/+20 (empty returns, line 19), `mov edx, [edx+0x20]` then `shl edx, 0xd` /
`sar edx, 0xd` at +22 to +28 (state field), and `cmp edx, 1` / `je 0x38` at +2B/+2E
(packet line 24; only the exact value 1 returns). Falling off the loop reaches
`or al, 0xff` at +36 (packet line 29), the "no free slot" result.

**Verdict: confirmed.** Both the matched C++ and the raw disassembly show the claimed
rule in full: enabled and (empty or state exactly 1) is free; a ready package (0x40)
keeps its entry, and a context whose enabled entries are all held that way yields 255.
This is the last link of the stall in `docs/GAME_BUGS.md` lines 20–21; whether the
three slots are in fact all held by ready packages during the credits drive is a
run-time question this code reading does not settle, and the report itself notes the
timing dependence (lines 10–11).

**What would settle the remaining doubt.** Nothing in this function's code is left in
doubt. The open part of the claim is run-time: packet PC 0x4B5BD0 (the pump that
replays the retry queue, Xbox 0x00090F40) and observe, in a traced run, the three slot
occupants and their states at the moment the picker returns 0xFF.
