# Each pump replays the idle packages' queued requests, frees their nodes, then runs the dispatch sweep

**Seen in:** the PC code itself, read through `portal/agent.py packet pc 0x004B5BD0`
(454 bytes, no matched C++ in `reconstructed_src/pc` for this function yet, so the
disassembly and the packet's generated starter are the evidence).
**Source of the claim:** `docs/GAME_BUGS.md` lines 18–20 ("On the next pump the
queue replays that request (PC 0x4B5BD0 …) and the package … loads again") and the
role recorded in `reports/recomp_leads_xb.json` lines 67–70. This is the check
left open in `work/research/bug-free-slot-picker-ready-package.md` lines 52–55.

**Claim.** Each pump replays the queued requests of packages that are idle,
frees the replayed nodes, then runs the main package dispatch sweep.

**PC and twin.** PC 0x004B5BD0; Xbox twin 0x00090F40 (`reports/recomp_leads_xb.json`
lines 65–70, how_sure "sure", sizes 454/422). `reports/pairing_xb_pc.json` has no
entry for either address, so the twin pairing rests on the recompilation report's
pairing, not on that file.

**Evidence.** The order in the packet is replay, free, then sweep, twice over:

- First loop, over the list at DAT_0081D5E0 — the same global the queue store
  (0x4B4E80) and the erase (0x4B4F40) use: `mov edx, [0x81d5e0]` at +00 and the
  begin/end compare `je 0x74` at +0F skip the loop when empty
  (`work/packet_0x004B5BD0.txt` lines 9 and 16). Each entry is a node pointer;
  the package is the node's first field and its state the masked word at
  package+0x20: `mov eax, [esi]` / `mov ecx, [eax]` / `mov ebx, [ecx+0x20]` /
  `and ebx, 0x7ffff` / `cmp ebx, 1` at +14 to +21, and `jne 0x69` at +24 advances
  both cursors past a non-idle entry (packet lines 18–23 and 48; starter
  `work/pc_004B5BD0.cpp` lines 39–41 and 61–65). Only state exactly 1 replays;
  every other entry stays in the queue.
- The replay is a call to the request-asking function with the node's stored
  context: `mov eax, [eax+0x4]` at +26, pushes at +29/+2B, call at +2C whose
  relative target computes to PC 0x004B6920 (packet lines 24–27; starter line 43,
  `((Object*)r_ecx)->sub_004B6920(r_eax, 0)`, with the package in ecx from +16).
  That callee's recorded role is asking the package's current owner about a
  request (`reports/recomp_leads_xb.json` lines 44–45), and its matched C++ shows
  the two outcomes for a request: notify the owner at package+0x04, then either
  defer back into the retry queue when the state word carries a 0x900 bit, or
  store the context at package+0x0C and set the low state to 2
  (`reconstructed_src/pc/engine/GlobalFunctions.cpp` lines 152048–152059). A
  package the pump has just found at exact state 1 has no 0x900 bit, so its
  replay takes the acting branch, subject to that callee's own two early
  returns (lines 152041–152047), which the pump does not re-check.
- The node is freed immediately after the replay call, before the list is
  compacted: `mov ecx, [esi]` / `push ecx` / call at +31 to +34, whose target
  computes to PC 0x0043CE70 (packet lines 28–30; starter lines 44–45) — the
  operator-delete call the report's callee sequence lists second
  (`reports/recomp_leads_xb.json` line 70). The remaining entries are then
  shifted down one slot and the end pointer decremented (`add [edx], -4` at +5E,
  packet line 45; starter lines 50–59), and the loop retests at the same slot
  (`jmp 0x6f` at +67, packet line 47), so the entry shifted into the freed
  node's place is examined next. The free happens whether or not the replay
  call acted, since the pump checks no result from it.
- A second, parallel loop does the same for the neighbouring list at
  DAT_0081D5E4 from +74 (packet line 52): the same exact-1 test at +94
  (`cmp ecx, 1` / `jne 0x10b`, packet lines 61–62), two calls computing to
  0x4B6EE0 at +A2 and +BA, a call computing to 0x4B6E50 at +CF, the same free
  target 0x0043CE70 at +D7, and the same shift-and-decrement at +101 (starter
  lines 76–109). The role sentence does not mention this second queue; it does
  not contradict it either, and it is replayed and freed before the sweep too.
- Only after both loops does the sweep run, starting at +11A
  (`call` computing to 0x004B64F0, packet line 109; starter line 116): if that
  returns nonzero it is called again and its result receives the call computing
  to 0x004B7890 at +12F (starter lines 118–121), and then three further lists —
  at DAT_0081D5F4 (+134), DAT_0081D5F8 (+163) and DAT_0081D5FC (+192), packet
  lines 117, 134 and 151 — are walked package by package, calling 0x004B7890
  on each package (in ecx) whose signed state word passes
  `test [0x73bd28], eax` at +152 (`je` skips the call; starter lines 122–169).
  Every 0x004B7890 call target above was computed from the packet's relative
  call bytes the same way.

**Verdict: confirmed** (for the replay/free/sweep structure and order). The PC
disassembly shows the first loop taking only exact-state-1 packages from the
DAT_0081D5E0 retry queue, calling 0x004B6920 with each node's stored context,
freeing each replayed node through 0x0043CE70 and compacting the list, running
a parallel replay/free loop over the DAT_0081D5E4 list, and only then making
the 0x004B7890 dispatch calls over the three following lists. That is the
mechanism by which the stale request left behind in batch #1 gets replayed on
the next pump. Two premises are the report's/traced run's rather than this
packet's: what the replay call causes inside 0x004B6920 in a live run (its
matched C++ above shows the branches), and the mask word at 0x73BD28, which the
packet addresses but does not print, so exactly which states the sweep acts on
is not enumerated here.

**What would settle the remaining doubt.** Read the four bytes at PC 0x73BD28
in the game's own program file for the sweep mask, and observe one traced pump
in the credits drive: a stale Trailer Park node in the DAT_0081D5E0 list whose
package reaches state 1, passes the `cmp ebx, 1` at +21, is called at +2C and
freed at +34, with its package then leaving state 1. The code structure
claiming that sequence is fully shown by the packet.
