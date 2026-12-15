# The release function erases a waiting package's retry-queue entry, at the pinpointed call

**Seen in:** the PC code itself, read through `portal/agent.py packet pc 0x004B6980`
(436 bytes, no matched C++ in `reconstructed_src/pc` for this function yet, so the
disassembly and the packet's generated starter are the evidence for the function
itself). The erase callee it calls was packeted separately and is already matched.
**Source of the claim:** the role recorded for this function in
`reports/recomp_leads_xb.json` lines 35–38, and `docs/GAME_BUGS.md` lines 31–33 on
the recompilation's fix erasing through the game's own erase (PC 0x4B4F40). This
is the check left open in `work/research/bug-old-only-selection-skips-release.md`
lines 63–67.

**Claim.** The function that releases a package, for a package that is still
waiting, erases its entry from the retry queue — specifically the call to
0x4B4F40 at PC 0x4B6AA5.

**PC and twin.** PC 0x004B6980; Xbox twin 0x00091FD0 (`reports/recomp_leads_xb.json`
lines 33–38, how_sure "sure", sizes 436/448). `reports/pairing_xb_pc.json` has no
entry for either address, so the twin pairing rests on the recompilation report's
pairing, not on that file.

**Evidence.** The pinpointed call is there, with the guards the summary leaves out:

- At +11B the raw package word at package+0x20 is tested against 0x901
  (`test eax, 0x901` / `je 0x151`, `work/packet_0x004B6980.txt` lines 100–101;
  starter `work/pc_004B6980.cpp` line 108, `if (r_eax & 2305)`). 0x901 is bits
  0x001, 0x100 and 0x800. The 0x900 bits are exactly the ones the matched
  request function uses to defer a request into the retry queue instead of
  acting on it (`reconstructed_src/pc/engine/GlobalFunctions.cpp` lines
  152053–152055: `if ((f20 & 0x900) != 0) { sub_004B4E80(self, a1); return; }`),
  and 0x001 is the idle state. So the test is "idle or carrying a deferral bit",
  not any single state number.
- It then pushes 0 and the package pointer and calls: `push 0` at +122,
  `push esi` at +124, `E8 96 E4 FF FF` at +125 (packet lines 102–104). The
  relative target works out to 0x004B6980+0x12A−0x1B6A = PC 0x004B4F40, i.e. the
  call sits at PC 0x4B6AA5 as claimed; the starter writes it as
  `sub_004B4F40((int)this, 0)` (`work/pc_004B6980.cpp` line 109). These are the
  only direct calls in the function besides 0x4B7B90 at +28, 0x4B4EF0 at +53
  and 0x4B7C50 at +183 (all targets computed from the packet bytes the same way).
- The callee does erase, and the second argument 0 selects the removing branch.
  Its matched C++ (`reconstructed_src/pc/engine/GlobalFunctions.cpp` lines
  150998–151031) scans the list at DAT_0081D5E0 — the same global the queue
  store (0x4B4E80) and the pump (0x4B5BD0) use — for a node whose first field
  is the package (lines 151002–151010), returns 0 when none is found (lines
  151012–151013), and when found with `a2 == 0` shifts the remaining entries
  down and decrements the end pointer (lines 151015–151027) before returning 1.
  The release code checks that return at +12D (`test al, al` / `je 0x151`,
  packet lines 106–107): no entry found, no owner call follows.
- What "still waiting" amounts to in the code is a set of guards before +11B,
  each of which bypasses the erase: the entry mask test
  `test [0x73bd1c], eax` / `je 0x4b` at +0C/+12 (packet line 13) — a masked
  state other than 0x80 exits at +19, and state 0x80 takes the separate
  0x4B7B90 path at +28 and returns (starter lines 50–61); a package whose
  field at +0x10 is set and whose masked state is exactly 1 clears its slot
  fields and returns at +94 to +B4, before the erase block (packet lines 54–55,
  starter lines 77–81); and masked state exactly 2 takes the +D9 branch (owner
  calls 11 and 10, state set to 1, return; starter lines 91–107) and never
  reaches +11B either (`cmp ecx, 2` / `jne 0x11b`, packet lines 75–76).
- The exact-1 test comes after the erase, and gates only what follows it:
  at +131 to +13D the masked state is compared with 1 (`cmp ecx, 1` / `jne 0x151`,
  packet lines 108–111), and only then is the owner at package+0x04 called
  (push 0xA at +14C; starter lines 113–117). An idle (1) package with field+0x10
  clear therefore erases its queue entry first and notifies its owner second;
  a 0x100/0x800-bit package that reaches +11B via the main path also attempts
  the erase (bit 8/11 passes the 0x901 test) but skips the owner call.

**Verdict: confirmed** (for the call and its effect). The PC disassembly shows
the erase call to 0x4B4F40 at exactly PC 0x4B6AA5, passing 0 so that the matched
callee removes the package's entry from the DAT_0081D5E0 queue, and the call is
in the release path an old-only package would have taken had the selection
applier at PC 0x4B8850 not skipped the release (batch #1). The role's phrase
"still waiting" is a summary: the code's own guards are the 0x73BD1C entry mask,
the field+0x10/state-1 early return, the state-2 branch, and the 0x901 test,
with the exact-1 check after the erase gating only the owner call. One premise
is taken from the traced report rather than the packet, as in batch #1: the
packet prints the mask address 0x73BD1C, not the data word stored there, so
which states pass the `je 0x4b` at +12 is not enumerated here.

**What would settle the remaining doubt.** Read the four bytes at PC 0x73BD1C in
the game's own program file and confirm the mask excludes the idle and 0x900
bits (so that a queued, then-idle package reaches +11B) — the same kind of check
batch #1 left for the 0x6FE word at 0x73BD10. The guard structure itself, and
the erase call at its pinpointed address, are fully shown by the packet.
