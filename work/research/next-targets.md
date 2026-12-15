# Best next targets for a matching swarm — ranked brief

PC (`Scarface.exe`) only. Prepared 2026-12-15 against the freshest registry available in this
checkout's history (see “Staleness” below). No function below is reported matched; “expected yield”
is a planning estimate for queueing, not a compiler verdict.

## Staleness — read this first (triage is exhausted, not merely old)

| Source | Content date | What it actually is |
|---|---|---|
| `reports/triage_pc.json` | committed 2026-11-19 (`a7559fc4`); no internal date; Dec-15 mtime is checkout time | “Unmatched” per the old `Original_Binary_Order_PC_1002.cpp` VERIFIED flags (`portal/tools/triage.py: listed()`), **not** per the registry. Do not re-run it; cross-checked below instead. |
| `reports/pairing_xb_pc.json` | committed 2026-12-10 (`139523d7`) | `matched in` column likewise derives from those lists at that date. |
| `reports/progress.json` (working tree) | `updated_at 2026-12-15 00:18:21` | PC verified 21,232; queue 2,587 (Tier1 18 / Tier2 59 / Tier3 88 / Tier4 2,422). |
| `reports/progress.json` + registry on branch `submit-161-matches` (`3a6ba450`, “161 verified PC matches by fyreic”, parent = current HEAD) | `updated_at/verified_at max 2026-12-15 12:10:32` | **Freshest registry used here:** 21,393 PC entries = working-tree 21,232 + fyreic's 161 (verified 10:42–12:10 on Dec 15; 70 are <50 B, 29 are 50–99 B, 62 are 100–199 B). Queue now **2,426** (Tier1 7 / Tier2 12 / Tier3 60 / Tier4 2,347). The registry's `generated_at` field (2026-11-08) is the reset date, not a generation time — ignore it. |
| `reports/full_remaining_queue.json` (gitignored, Dec 15 10:20) | pre-fyreic-recording | Used only for symbol/size/tier/lookalike fields. Open set recomputed as “in this file, not in the fyreic registry” = 2,426, exactly the fresh progress queue. Tiers are size buckets: `<20 / 20–39 / 40–79 / 80+ B`. |
| `reports/folded_functions.json` | committed 2026-11-19 | Same staleness as triage: 909 PC folded VAs, 866 already in the fresh registry, **43 still open**. |
| `work/pc_*.cpp` | mixed | 780 files; 611 still open vs the fresh registry. **Every** open Tier1–3 function (7+12+60) already has a work file — the small queue is attempted, not untouched. |

### Triage cross-check (top ~60, and beyond)

- **Top 60: 60/60 stale** (already in both the working-tree and fyreic registries).
  Top 80: 80/80. Top 100: 100/100. Top 116: 116/116. **First still-open triage item is rank 117**
  (`0x006E2D92`, 3 B, 1 instruction). Full top-60 list in the Appendix.
- Whole triage queue (1,050): 849 already matched in the working-tree registry;
  **869 matched in the fyreic registry, 181 still open.** Fyreic's 161 added exactly
  20 more stale triage items, at ranks 158, 297, 335, 341, 358, 369, 375, 414, 433, 481,
  503, 677, 697, 722, 733, 814, 825, 835, 850 and 1049 (none in the top 116).
- Of the 141 “twin matched” and 52 “folded” flags in triage, **zero twin-flagged and only
  3 folded items remain open in triage** (`0x006EC890`/`0x006EC960`, folded 17, 199 B;
  `0x006E6590`, folded 2 + twin, 257 B — the only triage-open twin). The leverage plays
  below therefore come from cross-checking the *whole* open queue (folded file + pairing
  XB column + queue lookalikes), not from triage's head.
- Pairing vs fresh registry: only **4** “pc matched” claims are false —
  `0x006A44A0`, `0x006A44D0`, `0x0068ADE0`, `0x00703BC0`, all reopened 2026-12-15 in
  `reports/reopened_matches.json` (kind `cleanroom`: prior matches withdrawn because their
  code/name came from the withdrawn 2003 reference pack; they must be rewritten from the
  PC disassembly alone — **do not consult the reopened code**). True remaining twin
  leverage in pairing: **28** PC-open/XB-matched pairs.
- Still-open totals now: 2,426 PC functions (7 <20 B, 12 at 20–39 B, 60 at 40–79 B,
  2,347 at 80+ B; only 27 are <50 B). Warn: several Tier1/2 “small” entries are documented
  in `work/` as mid-function fragments, not standalone functions
  (`0x004983D0/0x00498460/0x004984F0/0x00498530` shared epilogues; `0x00702897`,
  `0x00702955` EH-vector fragments; `0x00702E4F` SEH-epilog tail). Packet-confirm
  standalone-ness before assigning swarm hours to any <40 B entry.

Definitions: **mates** = matched functions in the fresh registry sharing the candidate's
class (symbol prefix before the final `::`). **Folded yield** = +1 queue function, but
*slots* = classes claiming that one body (306 slots across all 43 open folded VAs);
slots are the maintainer-visible reach, not extra queue entries. **Lookalike** = queue
`lookalike_group`: one text, addresses/class names swapped, matches the group.

---

## (a) Folded / twin leverage plays

| Rank | VA | Size | Name | Why | Expected yield |
|---:|---|---:|---|---|---|
| A1 | 0x005A41E0 | 263 B | `ExoticsHUD2::vfunc_42` | Folded **59 slots** — best slots/100 B (22.4) left in the queue; fresh (no work file); XB twin 0x00193A30 paired by text, unmatched. | 1 verified; 59 slots |
| A2 | 0x006EC890 | 199 B | `om::MetaType<GlobalVehicleSound>::vfunc_01` | Folded **17 slots**; highest-ranked still-open folded item in triage (rank 491, score 1.678); fresh. | 1; 17 slots |
| A3 | 0x006EC960 | 199 B | `om::MetaType<GlobalVehicleSound>::vfunc_02` | Folded **17 slots**; same class/shape as A2 (consecutive template siblings) — assign to A2's worker, second should be cheaper. | 1; 17 slots |
| A4 | 0x00643950 | 265 B | `fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_04` | Folded **23 slots**; fresh; text-paired XB twin 0x0023ED20. | 1; 23 slots |
| A5 | 0x0066A7F0 | 104 B | `pure3d::SimpleFrameController::vfunc_26` | Folded **7 slots + XB twin matched** (0x00273C10) + 14 class mates — double leverage at small size. Work note: best 32/104 but compiled 102 vs 104 B; *only* missing piece is `mov eax,edi` before `fld [eax+0xC]` at +0x1E (byte score is shift-depressed). | 1; 7 slots; twin-port head start |
| A6 | 0x005A4580 | 416 B | `ExoticsHUD2::vfunc_37` | Folded **45 slots**; fresh; same HUD class family as A1 (cheaper after A1). | 1; 45 slots |
| A7 | 0x00683790 | 317 B | `renderer::DecalContainer::vfunc_14` | Folded **14 slots**; fresh (XB twin is itself a parked near-miss, 139/301 — use as a shape lead only). | 1; 14 slots |
| A8 | 0x006E6590 | 257 B | `core::Drive::vfunc_04` | Folded 2 + **XB twin matched** (0x002AC8C0, sizes 259/257 B agree); 9 mates; the only twin-flagged item left in triage (fresh, no work file). | 1; 2 slots; clean port |
| A9 | 0x0066B290 | 255 B | `pure3d::BlendFrameController::vfunc_32` | Folded 4 + XB twin matched (0x00274640); 15 mates; fresh. | 1; 4 slots |
| A10 | 0x005CF430 | 320 B | `HUDTrackable::vfunc_29` | Folded 3 + XB twin matched (0x001A2FC0); 10 mates; fresh. | 1; 3 slots |

Reserve A (clean twin ports, sizes agree, no work file): `0x0068AB10`
TextureBuilder::vfunc_01 (304 B, XB 0x00261EE0), `0x00692B60` MultiController::vfunc_22
(324 B, 14 mates), `0x0068AC40` TextureBuilder::vfunc_02 (375 B),
`0x006A97D0` ImageConverter::vfunc_02 (391 B). Deprioritise table-paired twins whose XB
size wildly disagrees (likely partial/table-slot pairings, not whole-function ports):
`0x005E3450` (80 vs XB 47 B), `0x00471330` (138 vs 76 B), `0x00659450`/`0x00659660`
(303/211 vs XB 24/34 B).

## (b) Near-misses one insight away (from `work/pc_*.cpp` stuck notes)

Exact remaining diffs are quoted from each work file's `// stuck:` note. Skip everything
else documented-stuck; these are the within-a-few-bytes set.

| Rank | VA | Size | Name | Why — exact remaining diff | Expected yield |
|---:|---|---:|---|---|---|
| B1 | 0x00415240 | 76 B | `sub_00415240` | **75/76**: only the first compare's jump opcode — game `test ah,5 / jp`, ours `test ah,5 / jnp`, identical layout. (`>=` gave 74, nested/goto gave 56, `!(a2>a1)` gave 72.) | 1, if the `jp` spelling is found |
| B2 | 0x006ED660 | 29 B | `om::TRbTree<audio::SeqTrack,0>::Comp<…>::vfunc_00` | **25/29**, cluster of 4 (`0x006ED680` SeqBuss, `0x006EE420` MixerBuss, `0x006F0E10` SeqPlayerLayer, all 25/29): tail `cmp/jbe/or -1/sbb/neg` matches; only prologue allocation differs — game keeps stored-key pointer in ECX, argument pointer in EDX; ours EAX/ECX. Progress `good_first` (RTTI-named). | up to **4** for one insight |
| B3 | 0x006A44A0 | 10 B | `pure3d::ShadowSkin::vfunc_35` | **8/10**: game loads the pointer chain into ECX (`mov ecx,[ecx+44]; mov ecx,[ecx]; jmp`), every tried form puts the intermediate in EAX. Lookalike pair with `0x006A44D0` (::vfunc_12, same note, 8/10). Tier1, 3 mates. **Reopened Dec 15 — rewrite from disassembly only.** | up to **2** (lookalike pair) |
| B4 | 0x0040A6A0 | 26 B | `sub_0040A6A0` | **24/26**: only the pointer register — game `mov edx,[ecx+8] / cmp [edx+50],eax`, ours reuses ECX. All local/accessor forms tried keep ECX allocation. Tier2 (one of only 12). | 1 |
| B5 | 0x00675C70 | 106 B | `sub_00675C70` | **105/106**: at +0x47 game `sar ax,3`, ours `shr ax,3` — one byte; cast/short-local forms CSE into the compare (99). | 1 |
| B6 | 0x00699F60 | 68 B | `sub_00699F60` | **66/68**: only the found-block SIB order — game `add eax,esi; movsx eax,[edi+eax*4+2]`, ours `add esi,eax; …[edi+esi*4+2]`. | 1 (+ SIB-cluster evidence) |
| B7 | 0x00683B10 | 88 B | `sub_00683B10` | **86/88**: only the `lea` for end (game `[esi+eax]`, ours `[eax+esi]`) and the `je` after it (game: own duplicated epilogue; ours: merged tail). | 1 (+ SIB cluster) |
| B8 | 0x006DEC30 | 84 B | `sub_006DEC30` | **82/84**: only `lea`/push of `&local_8` — game EDX, compiler picks ECX in every tried form. (Triage rank 603.) | 1 |
| B9 | 0x004A72C0 | 113 B | `sub_004A72C0` | **111/113 from the untouched starter** (not attempted beyond starter check): only +0x40/+0x42 register diff, `lea eax` vs `edx` for the second call arg. Cheapest untried B item. | 1 |
| B10 | 0x00470730 | 99 B | `sub_00470730` | **95/99**: only a2/a3 allocation — game keeps a2 in EBP and reloads a3, ours keeps a3 in EBP and reloads a2 at the call; locals in both orders tried, allocator still hoists a3. | 1 |

Reserve B (delta 2–8, assign after the SIB/register pattern hunt below):
`0x006C76A0` 123/125 (only SIB base/index at +0x29/+0x33),
`0x004C91F0` 90/92 (final `fmul` pointer EAX vs ECX),
`0x004FA330` 95/97 (else-branch `lea eax` vs `lea ecx`),
`0x006F1E50` 147/149 (first remainder load order EDX/EAX, B8/B9 swapped),
`0x0044CE50` 107/111 (only SIB base/index at +2F/+48/+4C/+5D),
`0x004F5B80` 103/107 (only `mov edi,eax`/`xor esi,esi` swapped at +0x3A/+0x3C),
`0x00493480` 136/141 (only allocator scratch regs after `min()`, +0x4C..+0x5D),
`0x006EB5D0` 66/71 (only +6..+10: game `mov eax,edi; sub eax,2`, ours `lea eax,[edi-2]; test`),
`0x004872E0` 149/156 (only a2 in EBP vs EBX, 7 bytes at +0x32/+0x39/+0x3D/+0x41/+0x7C/+0x7E/+0x96),
`0x0066A580` 108/116 (XB-twin-matched; `add imm32` vs game `sub`, jump-threading to shared `je`).

**Cluster insight (HELP_WANTED 1.12):** B6, B7, reserve `0x006C76A0`, `0x0044CE50` and the
parked giants `0x00418450` (1383/1384, `lea ecx,[edx+ecx+30h]` operand order at +0x14B) and
`0x00472680` (659/660, `mov edx,[ecx+eax]` vs `[eax+ecx]`) are all the *same* SIB base/index
choice. One compiler-pattern result (or a `permute.py` rewrite) plausibly closes the whole
cluster — worth one pattern-hunter before assigning these individually. Parked-giant reserves
(delta 1–2 at 660–1,384 B: also `0x005A7330` 1163/1165 load order at +0x270,
`0x0064AC70` 1332/1340 two-instruction order) are specialist assignments, not general-swarm
items: one match each for hours of work.

**Maintainer-only blockers, not swarm work:** `0x00675720` compiles **102/102 bytes** but the
checker flags the `and ebp,0xFFFFFF` mask immediate as a hard-coded address — needs a
one-line `numbers_not_addresses.json` exemption. `0x00470A40` compiles to the exact 143
bytes but the checker cannot tie its EH-handler symbol — a checker-selection issue.

## (c) Solid medium functions with matched classmates (fresh: no work file)

All Tier3 (<80 B) is already attempted, so “solid medium” now means fresh 170–220 B named
functions whose class shape/member names can be copied from matched classmates in
`packet` output. Mates = same-class matched count in the fresh registry.

| Rank | VA | Size | Name | Why | Expected yield |
|---:|---|---:|---|---|---|
| C1 | 0x006E7AB0 | 178 B | `core::Win32Drive::vfunc_15` | **16 mates**; triage rank 841, only 2 fields, 0 x87, 7 calls — best mates/effort in this pool. | 1 |
| C2 | 0x0059E4F0 | 209 B | `ExoticsHUD2::vfunc_54` | **26 mates**; same class as A1/A6 — do A1 first and reuse its shape/names. | 1 |
| C3 | 0x0068C700 | 190 B | `pure3d::Image8::vfunc_14` | **12 mates** (vfunc_15/16 are 7–13 B matched neighbours). | 1 |
| C4 | 0x00669910 | 176 B | `pure3d::CharacterPose::vfunc_11` | 6 mates; smallest-with-mates fresh named item. | 1 |
| C5 | 0x00675010 | 176 B | `pure3d::frontend::Pure3dObject::vfunc_08` | 6 mates. | 1 |
| C6 | 0x0069A560 | 178 B | `pure3d::TextureFont::vfunc_19` | 9 mates. | 1 |
| C7 | 0x007033A0 | 183 B | `pure3d::d3dDevice::vfunc_10` | 8 mates; triage rank 871 (8 fields, 0 x87). | 1 |
| C8 | 0x006A1700 | 170 B | `pure3d::VertexAnimController::vfunc_09` | Smallest fresh mates-pool item (170 B, 4 mates). | 1 |
| C9 | 0x00515F10 | 204 B | `AITask_SlowDownCarForCorpses::vfunc_00` | 11 mates (incl. a same-slot matched namesake at 0x005162A0). | 1 |
| C10 | 0x0062BA10 | 179 B | `AirplaneControlFeedbackTemplate::vfunc_31` | 5 mates. | 1 |

Excluded from C despite mates, because their work notes show deep stuck (>10 B, structural):
`0x00658E10` (51/79, 19 mates), `0x00707D90` (30/58, 7 mates), `0x0043C250` (35/91, 14 mates),
`0x0068ADE0` (20/40, reopened-cleanroom rewrite). The full fresh mates≥4 pool at 55–220 B is
only 20 functions — C quickly runs into the attempted set, which is itself a finding.

### Overall first five to assign

1. **0x006ED660** (+3 siblings) — 29 B cluster at 25/29; one prologue-register insight → up to 4 verified.
2. **0x005A41E0** — 59 folded slots at 263 B, fresh; best remaining slots-per-hour.
3. **0x00415240** — 75/76; a single `jp`/`jnp` opcode is the whole diff.
4. **0x006A44A0** (+lookalike 0x006A44D0) — 10 B Tier1 pair at 8/10; one ECX-allocation insight → 2 verified.
5. **0x006EC890** (+sibling 0x006EC960) — 17 slots each at 199 B, fresh; best still-open folded score in triage.

---

## Suggested 200-function swarm composition

Open pool is 2,426, of which 2,347 are ≥80 B and 611 already have (mostly stuck) work files.
A 200-swarm maximising matches/hour should *not* be size-ordered; it should be
insight-ordered:

| Slice | n | Rationale |
|---|---:|---|
| B near-misses (delta ≤10, excl. giants/maintainer items) | 25 | Cheapest possible matches: starter/work file already at 90–99%. Assign in SIB/register clusters (B6/B7/… together) so one pattern hunt serves ~10 functions. Realistic return 10–18, plus reusable compiler notes (HELP_WANTED 1.12). |
| A leverage (15 folded by slots + 20 clean XB twin ports, overlap counted once, ≈35) | 35 | Folded top-15 by slots claims 240 slots; twin ports are mostly rename-and-retarget of matched XB C++. Highest maintainer-visible yield per hour. |
| C fresh mediums with mates (named, mates≥4 first — only 20 at 55–220 B — then mates≥3 at 80–300 B, no work file) | 70 | Packet prints up to 3 same-class matched functions; copying class shape is the proven fast path. This is the volume slice. |
| Triage-still-open smalls (ranks 117+, <60 B, packet-confirmed standalone only) | 40 | There are only 27 open functions <50 B total and several are fragments (see Staleness); take what packet confirms as real entries, expect ~half to reclassify as fragments/boundaries — budget a packet-check first pass, don't burn full attempts. |
| Pattern specialists (SIB-cluster giants, EH/checker-tie cases as *pattern* work, `permute.py` rewrites) | 30 | Low direct count (maybe 2–6 giants closed) but each pattern found re-prices slices 1–2. Cap at 30 so puzzle work cannot eat the swarm. |
| **Total** | **200** | Planning estimate: ~95–135 verified from the 200 (B 10–18, A 25–35 queue + 240 slots from the folded slice, C 40–60, smalls 15–25, specialists 2–6), remainder parked with notes per AGENTS.md “give up honestly”. |

Guardrails for the swarm lead: (1) regenerate/refresh the queue from the fyreic registry
before dispatch — triage's head is 100% stale and its first 116 ranks must never be assigned;
(2) the 4 reopened-cleanroom VAs (`0x006A44A0/D0`, `0x0068ADE0`, `0x00703BC0`) are
rewrite-from-disassembly assignments only; (3) exclude the documented fragment entries
until their queue boundaries are settled; (4) pair siblings to one worker (A2+A3, B2×4,
B3×2, A1+A6+C2 same-class) — sibling seconds are consistently cheaper than firsts.

---

## Appendix — triage top 60: all stale (in fresh fyreic registry)

1. 0x006E3DD0 6B fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01 (2026-11-20 19:33:13, NoahBPeterson)
2. 0x006E3F10 7B core::FileRequest::vfunc_03 (2026-11-20 19:34:01, NoahBPeterson)
3. 0x006E37C0 8B core::FileRequest::vfunc_05 (2026-11-20 19:33:02, NoahBPeterson)
4. 0x006E3EB0 6B DealerSpawnObject::vfunc_45 (2026-11-20 19:33:37, NoahBPeterson)
5. 0x006E3F00 6B fight::ParamBranch<ExitConditionTrack>::vfunc_01 (2026-11-20 19:33:48, NoahBPeterson)
6. 0x006E4010 6B GlanceAtOvertakingPed::vfunc_10 (2026-11-20 19:34:36, NoahBPeterson)
7. 0x006E4150 6B GangSpawnObject::vfunc_45 (2026-11-20 19:35:12, NoahBPeterson)
8. 0x006E6430 7B core::Drive::vfunc_06 (2026-11-20 19:43:09, NoahBPeterson)
9. 0x006E3750 7B core::FileCompletionRequest::vfunc_03 (2026-11-20 19:32:38, NoahBPeterson)
10. 0x006E5190 8B core::File::vfunc_27 (2026-11-20 19:38:41, NoahBPeterson)
11. 0x006E5E70 8B fight::SequenceAction::vfunc_04 (2026-11-20 19:42:34, NoahBPeterson)
12. 0x006F4DC0 8B audio::OggVorbisStream::vfunc_10 (2026-11-20 19:55:17, NoahBPeterson)
13. 0x006E9E70 27B NISStreamDataLoader::vfunc_04 (2026-11-20 19:46:48, NoahBPeterson)
14. 0x006E3760 6B core::DriveCompletionRequest::vfunc_06 (2026-11-20 19:32:49, NoahBPeterson)
15. 0x006E3E60 6B core::FileGetPositionRequest::vfunc_06 (2026-11-20 19:33:25, NoahBPeterson)
16. 0x006E3F60 6B core::DriveOpenRequest::vfunc_06 (2026-11-20 19:34:13, NoahBPeterson)
17. 0x006E3FC0 6B core::DriveMediaRequest::vfunc_06 (2026-11-20 19:34:25, NoahBPeterson)
18. 0x006E4070 6B core::DriveCreateDirectoryRequest::vfunc_06 (2026-11-20 19:34:49, NoahBPeterson)
19. 0x006E40D0 6B core::DriveDestroyDirectoryRequest::vfunc_06 (2026-11-20 19:35:00, NoahBPeterson)
20. 0x006E4200 6B core::DriveFindCloseRequest::vfunc_06 (2026-11-20 19:35:23, NoahBPeterson)
21. 0x006E4270 6B core::DriveFileDestroyRequest::vfunc_06 (2026-11-20 19:35:35, NoahBPeterson)
22. 0x006E42C0 6B core::DriveCancelRequest::vfunc_06 (2026-11-20 19:35:46, NoahBPeterson)
23. 0x006E42D0 6B core::DriveLockRequest::vfunc_06 (2026-11-20 19:35:58, NoahBPeterson)
24. 0x006EE9B0 6B sub_006EE9B0 (2026-11-22 16:08:03, RRutherrfordd (Founder))
25. 0x006E5030 7B core::File::vfunc_16 (2026-11-20 19:38:18, NoahBPeterson)
26. 0x006E51A0 7B core::File::vfunc_30 (2026-11-20 19:38:53, NoahBPeterson)
27. 0x006E51D0 7B core::File::vfunc_32 (2026-11-20 19:39:16, NoahBPeterson)
28. 0x006E51E0 7B core::File::vfunc_33 (2026-11-20 19:39:27, NoahBPeterson)
29. 0x006F4D90 7B audio::OggVorbisStream::vfunc_02 (2026-11-22 01:21:16, RRutherrfordd (Founder))
30. 0x006E6460 8B core::Drive::vfunc_22 (2026-11-20 19:43:43, NoahBPeterson)
31. 0x006E6BD0 8B core::CementLibrary::vfunc_02 (2026-11-20 19:44:52, NoahBPeterson)
32. 0x006E5570 8B core::InstanceDrive::vfunc_04 (2026-11-20 19:39:51, NoahBPeterson)
33. 0x006E5E60 8B core::InstanceDrive::vfunc_48 (2026-11-20 19:42:23, NoahBPeterson)
34. 0x006F7900 15B audio::SeqActionWait::vfunc_01 (2026-11-20 19:56:53, NoahBPeterson)
35. 0x006F7920 15B audio::SeqActionWait::vfunc_04 (2026-11-20 19:57:16, NoahBPeterson)
36. 0x006FA6A0 15B audio::SeqActionWaitBeat::vfunc_03 (2026-11-20 19:58:01, NoahBPeterson)
37. 0x006FA6B0 15B audio::SeqActionWaitBeat::vfunc_04 (2026-11-20 19:58:14, NoahBPeterson)
38. 0x00703300 10B pure3d::d3dDevice::vfunc_06 (2026-11-20 20:00:30, NoahBPeterson)
39. 0x006DF720 5B UpperBodyAnimStateCondition::vfunc_13 (2026-11-20 19:31:38, NoahBPeterson)
40. 0x007027E6 6B fight::ConditionFactory::vfunc_07 (2026-11-22 00:28:02, RRutherrfordd (Founder))
41. 0x006ECCB0 6B GlobalVehicleSound::vfunc_00 (2026-11-22 16:06:14, RRutherrfordd (Founder))
42. 0x006E63E0 11B sub_006E63E0 (2026-11-22 16:01:30, RRutherrfordd (Founder))
43. 0x006F16C0 11B sub_006F16C0 (2026-11-20 19:53:28, NoahBPeterson)
44. 0x006E3700 18B core::FileCompletionRequest::vfunc_01 (2026-11-20 19:32:26, NoahBPeterson)
45. 0x006EB0E0 11B sub_006EB0E0 (2026-11-20 19:47:44, NoahBPeterson)
46. 0x006F1740 11B sub_006F1740 (2026-11-20 19:53:43, NoahBPeterson)
47. 0x006EFA50 12B sub_006EFA50 (2026-11-22 00:28:54, RRutherrfordd (Founder))
48. 0x006EFD30 12B sub_006EFD30 (2026-11-21 18:39:39, RRutherrfordd (Founder))
49. 0x006F1800 12B sub_006F1800 (2026-11-20 19:53:54, NoahBPeterson)
50. 0x00701280 12B movie::PlayerBink::vfunc_05 (2026-11-20 20:00:18, NoahBPeterson)
51. 0x006E51C0 13B core::File::vfunc_31 (2026-11-20 19:39:04, NoahBPeterson)
52. 0x00708110 13B pure3d::d3dVehicleShader::vfunc_30 (2026-11-21 18:40:02, RRutherrfordd (Founder))
53. 0x006F09E0 14B audio::StreamPlayerAllocator::vfunc_01 (2026-11-20 19:52:06, NoahBPeterson)
54. 0x006F2EF0 14B om::SparksHeap::vfunc_00 (2026-11-20 19:54:42, NoahBPeterson)
55. 0x006E0010 5B GameMemorySegmentCollection::vfunc_00 (2026-11-22 15:57:55, RRutherrfordd (Founder))
56. 0x006F1390 15B sub_006F1390 (2026-11-20 19:52:17, NoahBPeterson)
57. 0x006F7910 15B audio::SeqActionWait::vfunc_03 (2026-11-20 19:57:05, NoahBPeterson)
58. 0x006DF3E0 14B sub_006DF3E0 (2026-11-22 00:27:34, RRutherrfordd (Founder))
59. 0x00701150 14B movie::PlayerBink::vfunc_16 (2026-11-20 19:59:44, NoahBPeterson)
60. 0x006FF3A0 14B sub_006FF3A0 (2026-11-20 19:58:47, NoahBPeterson)
