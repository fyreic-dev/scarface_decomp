# The 2 PC queue entries that start inside another function (HELP_WANTED 1.7)

Scope: PC lane only, as assigned. Clean-room/compliance: only the shipped queue
(`reports/full_remaining_queue.json`), the seed/report JSONs, and read-only packet
disassembly of the four addresses below were used. No leaked material, no portal
tool edits, no generated-file edits.

## How the 2 were located

Scratch repro `work/research/queue_overlaps_pc_repro.py` (cover-walk identical in shape to
`queue_builder.build_queue` lines 352–364 and `settle_overlaps` lines 350–362, plus a pairwise
containment pass — both give the same 2):

| # | earlier `E` [va, va+size) | later `L` (start inside E) | offset |
|---|---|---|---|
| 1 | `0x00479E00`, 883 B (`0x373`), end `0x0047A173`, “Called directly” | `0x0047A080`, 243 B (`0xF3`), end `0x0047A173` | +0x280 |
| 2 | `0x005A9FE0`, 844 B (`0x34C`), end `0x005AA32C`, “Found by scanning for function starts” | `0x005AA1DE`, 334 B (`0x14E`), end `0x005AA32C` | +0x1FE |

Both pairs **share exactly the same end address** — the first hint that `L` is the tail of `E`,
not a second function. The shipped queue contains only PC entries (23,819); the Xbox/proto
binaries and their queue rows are not in this checkout, so the other 133 cases in 1.7
(85 xb + 50 proto per HELP_WANTED) could not be retested here (see “Third rule” caveat).

Why the current two rules in `portal/tools/sf_binaries.py:settle_overlaps` (lines 310–362) cannot decide either pair:

- **Rule 1 (resize E)** needs a *solid* `L` inside E: in a vtable (`certain`), proven, or called
  **and** `after_an_end(L)` (byte at L−1 is `CC/C3/90`, or byte at L−3 is `C2`).
  Neither `L` is in a vtable (6880-entry `vtable_methods` scan: none of the four VAs), neither is
  proven (both are unverified queue entries; no hit in `known_functions.json`), and both fail
  `after_an_end`: pair 1 bytes[L−3..L] = `98 20 00`, pair 2 = `2C E9 FF`.
  (Scratch check: `function_extent(E, max_size=L−E)` returns size `0x280`/`0x1FE`, `ok=True`,
  `not_compiled_reason=''` — so Rule 1 *would* truncate E to just before `L` if `L` were solid.
  That truncation would leave a body with no `ret` (pair 1) / deferred stack cleanup undone
  (pair 2): the solid-gate is load-bearing, and it correctly refuses.)
- **Rule 2 (drop L)** needs `L % 16 != 0`, `E % 16 == 0`, `L` not certain/proven, **and** `L`
  strictly inside an instruction of E (recursive walk `instruction_starts`).
  Pair 1 fails twice: `0x47A080 % 16 == 0`, and `L` *is* on an instruction boundary in E’s walk
  (`xor esi,esi`, 2 B). Pair 2 passes alignment (`0x5AA1DE % 16 = 14`, E 16-aligned) but `L` is
  also on a boundary (`add esp,0xc`, 3 B) — the mid-instruction list for both walks is empty.

Packets: `work/packet_0x00479E00.txt`, `work/packet_0x0047A080.txt`,
`work/packet_0x005A9FE0.txt`, `work/packet_0x005AA1DE.txt` (UTF-16; starter `.cpp` side-effects
of `packet` were removed afterwards). Detail scripts: `queue_overlaps_pc_detail.py` (+`.out.txt`),
`queue_overlaps_pc_callers2.py`, `queue_overlaps_pc_rebuild_test.py` — all in `work/research/`.

Common negative evidence for **both** later starts (queue spans + verified spans decoded, byte
scan over all code sections, raw image dword search):

- **Zero decoded `call`/`jmp` targets** to either `L` (linear decode of all 23,819 queue spans,
  and of all 21,232 verified PC spans). For contrast, decoded calls *do* exist to `0x00479E00`
  (queue spans) and a decoded `jmp 0x005A9FE0` exists at `0x005D3644` in verified 9-byte thunk
  `sub_005D3640` — the earlier starts are real entries; the later starts have no entry edge at all.
- Zero decoded jumpers (spans whose linear decode jumps to `L`): none for either.
- Zero raw dword occurrences of either `L` VA anywhere in the image (no vtable/data pointer).
- Each `L` has exactly **one** byte-scan `E8` “call” site in the whole image, and in both cases
  that `0xE8` byte sits **inside an immediate/displacement of another instruction** (details per
  pair). That single false site is why each `L` is in byte-scan `collect_call_targets` (“Called
  directly” hint) and therefore survives `build_queue`’s keep-walk (`va in known`).
- In E’s own decoded jumps, targets inside (L, common_end) exist, but **none targets L itself**;
  L is entered only by fallthrough from the preceding instruction (details below).

---

## Pair 1 — `0x00479E00` (883 B) ⊃ `0x0047A080` (243 B)

**Verdict (b): the later start `0x0047A080` is not a function. Drop it; keep `0x00479E00` at 883 B. Confidence: high.**

Evidence:

1. **No end of E before L.** E’s prologue is at +0x00: SEH setup (`push -1; push 0x70D46B;
   mov eax,fs:[0]; push eax; mov fs:[0],esp`), `sub esp,0x5D0` (+0x15), `push ebx/ebp/esi/edi`
   (+0x1B..+0x1E). The block just before L is loop-exit code reached by fallthrough: loop at
   E+0x240, `jne` back at +0x26B, then +0x26D `xor ebx,ebx`, +0x26F `lea ecx,[esp+0x30]`,
   +0x273 `mov byte ptr [esp+0x5E8],0`, **+0x27B `call`** (5 B, `E8 80 98 20 00`), then **+0x280 = L**
   `xor esi,esi`. A second path joins the same block (`je +0x2D5` at +0x228 → `jmp +0x26F` at +0x2DD).
   No `ret`/`int3`/padding anywhere between +0x240 and +0x280; bytes before L are the tail of that
   call’s rel32 (`98 20 00`). Trimming E at L (the (a) hypothesis) would leave an unterminated body.
2. **L’s “function” needs E’s frame and registers.** As a standalone entry L references
   `[esp+0x18]` at its +0x04, `[esp+0x5F8]` (+0x23), `[esp+0x5F4]`, `[esp+0x5E8]`, `[esp+0x5E0]` —
   offsets that only exist after E’s `sub esp,0x5D0` + 4 pushes. Its epilogue is E’s:
   `pop edi/esi/ebp/ebx; mov fs:[0],ecx; add esp,0x5DC; ret 0xC` (E+0x35D..+0x370 = L+0xDD..+0xF3).
   Entered directly it would pop four “saved” registers it never pushed and `add esp,0x5DC`.
   The packets’ disassembly from L is byte-identical to E’s from +0x280 onward (common end,
   then 13×`CC` padding to next start `0x0047A180`).
3. **The sole “caller” is a phantom E8 inside E itself.** The only E8 byte in the image computing
   target `0x0047A080` is at `0x0047A076` (E+0x276): bytes `E8 05 00 00 00`, rel32=+5. That address
   is the displacement low byte (`0x5E8`) of `mov byte ptr [esp+0x5E8],0` at E+0x273. It is inside
   that instruction in both the recursive walk and a linear decode. No other evidence vouches for L:
   not in vtable, not in `known_functions.json`, no dword reference, no decoded call/jump (§ above).
4. **EH record agrees:** `reports/eh_frames_pc.json` has a frame for `0x00479E00` (4 cleanup
   states; packet hint) and none for `0x0047A080` — expected, since L has no SEH prologue of its own.
   (`not_compiled_reason` is `''` for both spans, so that check cannot separate them.)

The 16-alignment of L is a coincidence manufactured by the false site: `0x47A076 + 5 + 5 = 0x47A080`.

## Pair 2 — `0x005A9FE0` (844 B) ⊃ `0x005AA1DE` (334 B)

**Verdict (b): the later start `0x005AA1DE` is not a function. Drop it; keep `0x005A9FE0` at 844 B. Confidence: high.**

Evidence:

1. **No end of E before L.** E is a coherent single function: `sub esp,0x60` (+0x00),
   `push esi` (+0x03), `mov esi,ecx` (+0x04, this), an early balanced exit
   (`pop esi; add esp,0x60; ret` at +0x25..+0x29), main path `push ebp; push edi` (+0x33/+0x34).
   Just before L: +0x1EF `push ebp`, +0x1F0 `call`, +0x1F5 `push 1`, +0x1F7 `push 0x40`,
   **+0x1F9 `call`** (5 B, `E8 42 2C E9 FF`), then **+0x1FE = L** `add esp,0xC`.
   That first instruction of L is precisely the deferred `__cdecl` cleanup for the three pushes
   outstanding at +0x1F9 (ebp + two args = 0xC) — entered standalone it would discard the return
   address. No `ret`/`int3`/padding before L; bytes before L are the call rel32 tail (`2C E9 FF`).
2. **L’s “function” needs E’s registers and frame.** Throughout L: `esi` is `this`
   (`mov ecx,[esi+0xB4]` at L+0x07, `movsx edi,[esi+0x8C]`, `[esi+0xAC]`/`[esi+0xB0]`…), set only at
   E+0x04; `ebp` is the array base set at E+0x196 (`mov ebp,eax`) and saved by the `push ebp` at
   E+0x1EF. The common epilogue (`pop edi; pop ebp; mov al,1; pop esi; add esp,0x60; ret`,
   E+0x343..+0x34B) exactly undoes E’s pushes (`esi` +0x03, `ebp`/`edi` +0x33/+0x34) and
   `sub esp,0x60` — none of which a standalone entry to L would have executed. Common end is
   followed by 4×`CC` to next start `0x005AA330`. The two packets’ disassembly is identical from
   L onward (offset-shifted).
3. **The sole “caller” is a phantom E8 inside a `push` immediate.** The only E8 site computing
   target `0x005AA1DE` is at `0x0072A167` inside queue function `sub_0072A150` (33 B): linear
   decode gives `push 0x72E890` at +0x15 (`68 90 E8 72 00`) — the `0xE8` is immediate byte 2;
   read as rel32 (`E8 72 00 E8 FF`, rel = −0x17FF8E) it lands on `0x005AA1DE` by chance. The site
   is mid-instruction in both the recursive walk and linear decode of its host. No decoded
   call/jump, vtable slot, dword pointer, or seed record vouches for L.
4. **E itself is a proven entry** (contrast with L): verified 9-byte thunk `sub_005D3640`
   tail-jumps to `0x005A9FE0` (decoded site `0x005D3644`; registry code calls
   `object->sub_005A9FE0()`), and `0x005A9FE0` is in `reports/extra_function_starts.json`
   (hidden-start seed — hence its “Found by scanning” hint, not a call hint).
   Corollary to flag, not relied on: `reports/patch_1002_changes.json` pairs the 1.00.2 entry
   `0x005AA1DE` (334 B) with a 1.00 function at `0x005A9DA0` (844 B, likeness 0.591); if L is
   dropped that pairing row should be re-derived (the same-size 844 B candidate in 1.00.2 is
   `0x005A9FE0`). I did not verify the 1.00 side — no 1.00 binary is in `binaries/`.

Rejected hypothesis (a) for both pairs: neither E has a `ret`/padding end at L on any path;
both reach L only by fallthrough from a `call`; both share L’s exact end/epilogue. A real
second entry at L would need its own prologue and a decoded/indirect caller — there is none,
and the frame arithmetic above makes standalone entry impossible for compiler-generated C++.
Residual risk (why “high”, not certain): an indirect entry through a computed pointer leaves
no dword/decoded trace; but it would still have to enter mid-frame with E’s locals/registers.

---

## Third settle rule (pursued under (c): neither current rule decides either pair)

The manual decisions above reduce to a formalisable rule. Proposed **Rule 3 — drop L, keep E’s
size** — fires only when *all* hold:

- **R3a (on-boundary, fallthrough-only reach):** L is in E’s recursive-descent walk
  (`instruction_starts`) on an instruction boundary, **and** the walk instruction immediately
  before L by address ends exactly at L and is not a jump/`ret`/`int3`, **and** no decoded jump
  in E targets L, **and** no decoded jump in any extent span targets L.
- **R3b (no entry evidence):** no decoded `call` in any extent span targets L; L ∉ vtable;
  L not proven (verified/`known_functions`); no raw dword in the image equals L.
- **R3c (shared tail):** L’s extent ends at exactly E’s end (same epilogue).

Test (`work/research/queue_overlaps_pc_rebuild_test.py`, ~5.7 min): rebuilt the PC lane’s
pre-settle extent set exactly as `build_queue` does (seed data, verified sizes, solid starts),
then ran the current `settle_overlaps`, then Rule 3 over **all** pre-settle overlaps.

- Pre-settle PC extents: 23,875. Pre-settle cover overlaps: **142**.
- Current rules: Rule 1 resized **2** earliers; Rule 2 dropped **49** laters.
  (Post-settle cover overlaps drop to 9; the other 7 laters are removed by `build_queue`’s
  post-settle keep-walk and never reach the shipped queue. Settled sizes match the shipped
  queue for all 23,819 common entries, 0 mismatches — the reconstruction is faithful.)
- **Rule 3 fires on exactly 2 of the 142** pre-settle overlaps: precisely the two pairs above.
  It contradicts Rule 1 **0** times (never fires where E was correctly resized), agrees with
  Rule 2 **0** times (never fires on Rule 2’s mid-instruction drops — R3a excludes them), is
  silent on the 133 pairs the current rules already decide, and silent on the 7 keep-walk cases.
  Re-checked with settled sizes on the 9 post-settle overlaps, it fires only on the same 2.
- Score vs current two rules on PC data: current rules decide 51 (2 resized + 49 dropped) and
  leave these 2 (the only 2 that survive into the shipped queue); Rule 3 decides those 2 as
  drop-later — matching the per-pair evidence — with **0 false fires in 142** overlaps.

Caveat: tested on PC only, because this checkout’s queue/binaries contain only the PC build.
Before adopting, the maintainer should rerun the same scratch test adapted to the xb/proto
binaries (the other 133 HELP_WANTED cases live there); Rule 3 as stated is conservative
(five simultaneous conditions), which is why it stayed silent everywhere else on PC.

## Bottom line for the queue

| later start | verdict | action |
|---|---|---|
| `0x0047A080` (inside `0x00479E00`+883) | not a function (b) | drop entry; E keeps 883 B |
| `0x005AA1DE` (inside `0x005A9FE0`+844) | not a function (b) | drop entry; E keeps 844 B |

No file outside `work/research/` and `work/packet_0x*.txt` was modified (packet starter
side-effects removed). Scratch: `queue_overlaps_pc_repro.py`, `queue_overlaps_pc_detail.py`,
`queue_overlaps_pc_callers2.py`, `queue_overlaps_pc_rebuild_test.py` (all under `work/research/`).
