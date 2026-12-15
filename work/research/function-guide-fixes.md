# Function guide audit — `docs/function_guide.json` vs the registry and matched code

Audit only: the guide itself was **not** edited (it is generated; corrections below are proposals).
Files were taken as winning over the guide. No leaked material was read or used; evidence is the
project's own registry, matched code, `reports/names.json`, `reports/class_map_pc.json` /
`reports/class_hints_pc.json`, and the clean-room specs the guide links to.

## How the status field is defined, and what I checked it against

The guide's `about` field says: *"'status' is whether it is in
reports/verified_registry.json"*, PC entries are by address, Xbox entries by work-queue name,
and "whose Xbox twins do the same unless a spec says otherwise".

- PC status: `reports/verified_registry.json` (21,232 entries, all `pc:`).
- Xbox status: the current registry is PC-only (PC is the only live target), so Xbox status was
  checked against the archived Xbox registry `reports/archive/registry_xb.json` (13,803 entries).
  All 41 Xbox entries the guide calls `matched` are still there.

## Sampling rule (deep audit)

Guide totals: 951 entries — pc/open 730, pc/matched 1, xb/open 179, xb/matched 41.

Deep-audited **26 entries**, stratified by (bin × guide status × still-in-registry), VA-sorted
within each stratum, picked at evenly spaced indices
(`round(i·(n−1)/(k−1))` for k picks):

| Stratum | Pool | Picked |
|---|---|---|
| pc, guide `open`, now in registry | 575 | 10 |
| pc, guide `open`, still not in registry | 155 | 6 |
| pc, guide `matched` | 1 | 1 |
| xb, guide `open`, now in archived registry | 42 | 4 |
| xb, guide `matched` | 41 | 3 |
| xb, guide `open`, still not in archived registry | 137 | 2 |
| **Total deep-audited** | | **26** |

For each picked entry I read the registry code body (not just its `// what:`), the
`reconstructed_src` VERIFIED definition, `reports/names.json`, and (PC)
`class_map_pc.json`/`class_hints_pc.json`, and checked the linked spec section.

## Exhaustive sweeps (all 951 entries, not just the sample)

- **Status sweep:** 617 of 951 guide statuses are now wrong.
  - PC: 575 of 730 guide-`open` are in the current registry (matched since the guide was written).
    The single PC guide-`matched` entry is still matched.
  - Xbox (archive registry): 42 of 179 guide-`open` are now matched; all 41 guide-`matched` are
    still matched.
  - No guide-`matched` entry (either bin) was found to have lost its match.
- **Spec-link sweep:** all 21 distinct `spec` links (951 entries) resolve to a real heading
  anchor in the named spec file. 0 broken file/anchor links. (Semantic fit of each link was
  checked on the 26-entry sample, § below; PC links are cohort links by design — SPEC-006 §4/§6
  are umbrella sections that do not list individual VAs, SPEC-006:111-148.)

Headline: the guide's `status` field is stale for roughly two-thirds of its PC entries. Every
PC `open` entry must be re-derived from the registry before the guide is regenerated; the
one-liners mostly survive (see sample: only 2 of 18 matched-code lines needed fixing).

## Per-entry audit (26)

Verdict key: **correct** = no change needed · **fix status** · **fix line** · **fix spec link**
(an entry can need both status and line; counts at the end are by type and overlap).

### PC — guide says `open`, now matched (10)

1. **pc 0x0040F390** — Guide: `open` | "Adds a reference (the common reference-counting base)." |
   spec SPEC-006 §6 (low). Reality: matched (5 B): `m_Field04 += 1` at +0x4; `names.json` =
   `RefCounted::AddRef`. Line is right. **Verdict: fix status.**
   Evidence: registry `pc:0x0040F390` (UpperBodyAnimStateCondition::vfunc_00, RRutherrfordd,
   claude-fable-5-2, 2026-12-01); `reconstructed_src/pc/engine/UpperBodyAnimStateCondition.cpp:11`;
   `class_map_pc` notes this is shared code in many tables (slot 0), so the registry's
   UpperBody… symbol name is a shared-code artefact — `names.json` + body win.
2. **pc 0x0045C3C0** — Guide: `open` | "Draws the unlit see-through lists 38 and 37." |
   spec SPEC-006 §4. Reality: matched (456 B): walks two draw lists, visibility-tests each entry
   (`sub_0045B110`), applies fade, calls the piece's draw, resets fade. Line consistent.
   **Verdict: fix status.**
   Evidence: registry `pc:0x0045C3C0` (dnb4ever, gpt-6-astra, 2026-12-14);
   `reconstructed_src/pc/engine/GlobalFunctions.cpp:81765`.
3. **pc 0x00465840** — Guide: `open` | "Makes a particle-effect renderable from an effect's name." |
   spec SPEC-006 §4. Reality: matched (322 B): hashes the first argument, looks the object up by
   name, then `new Class_00470D70(found, a3)` — and `names.json` gives 0x00470D70 as
   `renderer::ParticleEffectRenderable::ParticleEffectRenderable`. Line confirmed.
   **Verdict: fix status.**
   Evidence: registry `pc:0x00465840` (xRostro, claude-opus-5-5, 2026-12-14);
   `reconstructed_src/pc/engine/GlobalFunctions.cpp:89780`; `names.json` pc:0x00470D70.
4. **pc 0x0046F0F0** — Guide: `open` | "Draws an instanced piece's copies in one call." |
   spec SPEC-006 §4. Reality: matched (21 B): if the count at `this+0x78 -> +0xC` is > 0, makes a
   single virtual call `vfunc_05()` on the global at DAT_00811368. The single-call shape matches
   the line; "instanced copies" itself is not visible in this body (it rests on the §4 report).
   **Verdict: fix status** (line not contradicted).
   Evidence: registry `pc:0x0046F0F0` (RRutherrfordd, ported from xb 0x000538B0 twin, 2026-12-01);
   `reconstructed_src/pc/engine/GlobalFunctions.cpp:96416`.
5. **pc 0x00474EA0** — Guide: `open` | "Shadow renderable destructor." | spec SPEC-006 §4.
   Reality: matched (30 B), slot 3 scalar-deleting destructor: runs the own destructor, frees
   `this` when flag bit 0 is set. `names.json` = `renderer::ShadowRenderable::ScalarDeletingDestructor`;
   `class_map_pc`: ShadowRenderable virtual slot 3. **Verdict: fix status.**
   Evidence: registry `pc:0x00474EA0` (RRutherrfordd, gemini-3.8-flash, 2026-11-30);
   `reconstructed_src/pc/engine/ShadowRenderable.cpp:59`.
6. **pc 0x004979A0** — Guide: `open` | "The id of the chunk being read." | spec SPEC-006 §6 (low).
   Reality: matched (4 B) `Condition::vfunc_07`: `return m_Field08;` — it returns a condition's
   stored value, nothing to do with chunks (that description belongs to the chunk reader's id
   getter, cf. guide pc 0x006EB350). **Verdict: fix status + fix line** ("Returns the condition's
   value stored at +0x08").
   Evidence: registry `pc:0x004979A0` (RRutherrfordd, ported from xb 0x000CE970, 2026-11-30);
   `reconstructed_src/pc/engine/UpperBodyAnimStateCondition.cpp:243`.
7. **pc 0x00659D40** — Guide: `open` | "Whether fog is on." | spec SPEC-006 §4.
   Reality: matched (10 B) `pure3d::d3dContext::vfunc_87`: `return *(bool*)(fogBlock158 + 4)`.
   Neighbours confirm the field: slot 86 is "set context fog enabled", slot 89 "get context fog
   parameters", and +0x158 is commented `fog` throughout `d3dContext.cpp`. **Verdict: fix status.**
   Evidence: registry `pc:0x00659D40` (RRutherrfordd, Claude Opus 5.5, 2026-12-01);
   `reconstructed_src/pc/pure3d/d3dContext.cpp:13123` (cf. lines 3326, 13239).
8. **pc 0x00685F70** — Guide: `open` | "Drawable piece constructor." | spec SPEC-006 §4.
   Reality: matched (53 B) constructor: calls the `pure3d::Entity` base, stores the vtable,
   clears fields. `names.json`/`class_map_pc` = `pure3d::DrawablePrimitive` constructor.
   **Verdict: fix status.**
   Evidence: registry `pc:0x00685F70` (dnb4ever, claude-haiku, 2026-12-08);
   `reconstructed_src/pc/engine/GlobalFunctions.cpp:505835`.
9. **pc 0x006A5150** — Guide: `open` | "Destructor of a skinned streamed mesh piece." |
   spec SPEC-006 §6 (low). Reality: matched (93 B) destructor releasing fields in vtable-swap
   order, then the base destructor. `names.json` = `pure3d::PrimGroupSkinnedStreamed::~PrimGroupSkinnedStreamed`.
   **Verdict: fix status.**
   Evidence: registry `pc:0x006A5150` (RRutherrfordd, starter picked by Claude Opus 5.5,
   2026-12-09); `reconstructed_src/pc/engine/GlobalFunctions.cpp:521352`.
10. **pc 0x0071E340** — Guide: `open` | "Makes the keys of the starting-state names at start-up." |
    spec SPEC-006 §4. Reality: matched (194 B): calls the name-key function `sub_006DC230` on
    eleven fixed table entries and stores the results in eleven globals. Hashing eleven fixed
    names into globals is consistent with the line; *which* names ("starting-state") is only in
    the §4 report, not in the code. **Verdict: fix status** (line not contradicted by the code).
    Evidence: registry `pc:0x0071E340` (dnb4ever, claude-haiku, 2026-12-08);
    `reconstructed_src/pc/engine/GlobalFunctions.cpp:584425`.

### PC — guide says `open`, still open (6)

For these there is no matched code; "correct" means status is right and no file checked
contradicts the line (line rests on the spec provenance noted).

11. **pc 0x00414E10** — Guide: `open` | "Releases a render-library object." | spec SPEC-006 §6 (low).
    Reality: not in registry. `names.json` = `pure3d::pddiObject::Release`, corroborating the line.
    **Verdict: correct.**
    Evidence: `names.json` pc:0x00414E10; `class_map_pc` (virtual slot 1, shared code).
12. **pc 0x004661B0** — Guide: `open` | "Makes a character renderable from its name and puts it in a scene." |
    spec SPEC-006 §4. Reality: not in registry. `class_hints_pc` ties it (ctor/vtref,
    scarface-p3d, `engine/render`) to `content::LoadInventory::DynamicCaster<renderer::CharacterRenderable>`,
    consistent with the line. **Verdict: correct.**
    Evidence: `reports/class_hints_pc.json` 0x004661B0.
13. **pc 0x00472AF0** — Guide: `open` | "Draws the rain straight away." | spec SPEC-006 §4.
    Reality: not in registry. `class_map_pc`: `renderer::RainRenderable` virtual slot 11, and
    SPEC-005 §4.1 slot 11 is "draw straight away, outside the draw lists" (SPEC-005:286).
    **Verdict: correct.**
    Evidence: `class_map_pc.json` 0x00472AF0; SPEC-005:286.
14. **pc 0x004AFB50** — Guide: `open` | "Fills in a packed location." | spec SPEC-006 §4.
    Reality: not in registry; no entry in `names.json`, `class_map_pc` or `class_hints_pc`.
    Nothing contradicts the line; it rests solely on the §4 report. **Verdict: correct** (status
    correct; line unverifiable until matched).
    Evidence: absent from registry/`names.json`/`class_map_pc.json`/`class_hints_pc.json`.
15. **pc 0x0068AF40** — Guide: `open` | "Finds the picture handler for a file." |
    spec SPEC-006 §6 (low). Reality: not in registry; no names/hints/class-map corroboration.
    **Verdict: correct** (same caveat as #14; the low-confidence flag is appropriate).
    Evidence: absent from registry/`names.json`/`class_map_pc.json`/`class_hints_pc.json`.
16. **pc 0x00751250** — Guide: `open` | "Opens a file in an archive by its name hash." |
    spec SPEC-006 §4. Reality: not in registry; no names/hints/class-map corroboration.
    **Verdict: correct** (same caveat as #14).
    Evidence: absent from registry/`names.json`/`class_map_pc.json`/`class_hints_pc.json`.

### PC — guide says `matched` (1)

17. **pc 0x006E97D0** — Guide: `matched` | "Allocates memory (a third form)." | spec SPEC-006 §6 (low).
    Reality: matched (5 B) wrapper tail-calling `sub_0043CE00`; `names.json` = `OperatorNew_Lib`
    and 0x0043CE00 itself is named `OperatorNew`. **Verdict: correct.**
    Evidence: registry `pc:0x006E97D0` (RRutherrfordd, gemini-3.8-flash, 2026-11-10);
    `reconstructed_src/pc/engine/GlobalFunctions.cpp:547191`.

### Xbox — guide says `open`, now matched in the archived registry (4)

18. **xb 0x000436F0** (`renderer::Display_List::vfunc_07`) — Guide: `open` |
    "Draw list: adds a container (table slot 7)." | spec SPEC-005 §4.2.
    Reality: matched in archive (63 B): loops over the container's pieces (array at container
    +0x44..+0x48) calling the per-piece add (slot 8) for each — i.e. adding the container, as
    SPEC-005:310 states. **Verdict: fix status.**
    Evidence: archive registry `xb:0x000436F0` (RRutherrfordd, c2scope lift, 2026-12-05);
    `reconstructed_src/xbox/engine/Display_List.cpp:13`; SPEC-005:310,349-350.
19. **xb 0x0005B650** (`renderer::SkidmarkRenderable::vfunc_09`) — Guide: `open` |
    "SkidmarkRenderable's override: per-frame update before drawing (animation, wind, skinning,
    ageing); empty in the base." | spec SPEC-005 §4.1.
    Reality: matched in archive (16 B), but the body is a single forwarder: it dereferences
    `this+0x84 -> +0x44 -> +0x00` (the skidmark container, SPEC-005:338) and calls
    `sub_0005A7C0(arg)`. It does none of the named work itself; the parenthetical is the generic
    slot-9 template (SPEC-005:284) pasted onto every kind. **Verdict: fix status + fix line**
    (e.g. "Forwards its argument to `sub_0005A7C0` on the object reached through the container
    at +0x84.").
    Evidence: archive registry `xb:0x0005B650` (RRutherrfordd, Claude Fable 5.2, 2026-12-01);
    `reconstructed_src/xbox/engine/SkidmarkRenderable.cpp:65`; callee `sub_0005A7C0` is itself
    not in the archive registry.
20. **xb 0x00273460** (`pure3d::SimpleFrameController::vfunc_18`) — Guide: `open` |
    "Sets a frame controller's direction kind (forwards, backwards and others)." |
    spec SPEC-009 §7. Reality: matched in archive (91 B): sets `m_Mode`, and when it changed
    updates frame and looping flag. Line confirmed (SPEC-009:424 "sets the direction kind").
    **Verdict: fix status.**
    Evidence: archive registry `xb:0x00273460` (RRutherrfordd, Claude Opus 5.5, 2026-12-01);
    `reconstructed_src/xbox/core/SimpleFrameController.cpp:311`.
21. **xb 0x002A5B70** — Guide: `open` | "Sphere generator channels." | spec SPEC-010 §9.
    Reality: matched in archive (79 B) constructor: sets the vtable, zeroes fields, and fetches
    two channel objects (`FLT1`-keyed) from the argument. The line is the verbatim SPEC-010 §9
    table entry (SPEC-010:505). **Verdict: fix status.**
    Evidence: archive registry `xb:0x002A5B70` (RRutherrfordd, portal starter, 2026-11-22);
    `reconstructed_src/xbox/engine/GlobalFunctions.cpp:211207`.

### Xbox — guide says `matched` (3, sample of 41)

22. **xb 0x00048710** — Guide: `matched` | "Plays an effect at a matrix." | spec SPEC-010 §9.
    Reality: matched (61 B): under a scoped heap, if the effect's type word is 4 it calls
    `sub_00055870(a2)` on it. Line is verbatim SPEC-010:482; nothing in the body contradicts it
    (the callee is still unmatched, so this rests on the spec). **Verdict: correct.**
    Evidence: archive registry `xb:0x00048710` (RRutherrfordd, Claude Opus 5.5, 2026-11-13);
    `reconstructed_src/xbox/engine/GlobalFunctions.cpp:20435`; SPEC-010:482.
23. **xb 0x000566D0** (`renderer::ZonePkgRenderable::vfunc_03`) — Guide: `matched` |
    "ZonePkgRenderable's override: destructor (deleting): frees this kind's own drawables, then
    the base part." | spec SPEC-005 §4.1. Reality: matched (30 B) slot-3 pattern exactly:
    own destructor, free `this` if flag bit 0, return `this`. **Verdict: correct.**
    Evidence: archive registry `xb:0x000566D0` (RRutherrfordd, gemini-3.8-flash, 2026-11-10);
    `reconstructed_src/xbox/engine/ZonePkgRenderable.cpp:13`.
24. **xb 0x002A8160** — Guide: `matched` |
    "Sets a shader animation's target shader directly, keeping a reference." | spec SPEC-009 §7.
    Reality: matched (41 B): AddRefs the new value (vfunc_00), Releases the old `m_Field34`
    (vfunc_01), stores the new one. Exactly the line; SPEC-009:409 lists it as "sets the target
    shader directly". **Verdict: correct.**
    Evidence: archive registry `xb:0x002A8160` (RRutherrfordd, Claude Opus 5.5, 2026-11-13);
    `reconstructed_src/xbox/engine/GlobalFunctions.cpp:211601`; SPEC-009:409.

### Xbox — guide says `open`, still open (2)

25. **xb 0x00042AB0** — Guide: `open` |
    "Draws the shadow decals (draw lists 7, 8 and 77) inside the static-shadow extension's begin and end." |
    spec SPEC-004 §4. Reality: not in the archived registry; SPEC-004:155-157 describes it, and
    `docs/AGENTS.md` still lists it among the five Xbox functions waiting to be matched.
    **Verdict: correct.**
    Evidence: absent from `reports/archive/registry_xb.json`; SPEC-004:155-157.
26. **xb 0x002A9050** — Guide: `open` |
    "Reads a mesh's vertex sets (chunk 0x00121305), one 0x00121306 at a time." |
    spec SPEC-008 §1 (`#1-the-horizons-colour-by-the-hour-checked`).
    Reality: not in the archived registry. The heading looks off-topic, but §1.2 is where the
    vertex-set reader is described: a vertex set (`0x00121306`) sits under a mesh's
    `0x00121305` (SPEC-008:32-33) and "the Xbox's vertex-set reader" accepts the set chunks
    (SPEC-008:42-43). **Verdict: correct** (spec link is the right cohort link, despite the
    horizon heading).
    Evidence: absent from `reports/archive/registry_xb.json`; SPEC-008:32-33,42-43.

## Counts

Deep-audited: **26** (plus the exhaustive status and spec-anchor sweeps of all 951 above).

- Correct: **12** (#11–17, #22–26)
- Needs a fix: **14** (#1–10, #18–21)

Needs-fix by type (types overlap; #6 and #19 need two):

- fix status: **14** — every needs-fix entry is a guide-`open` entry that has since been matched
  (10 PC in `reports/verified_registry.json`, 4 Xbox in `reports/archive/registry_xb.json`).
- fix line: **2** — pc 0x004979A0 (#6), xb 0x0005B650 (#19).
- fix spec link: **0** in the sample; 0 broken anchors in the full 951-entry sweep.

Suggested regeneration note for the guide's owner: re-derive `status` from the registries
(617 of 951 currently wrong: 575 PC + 42 Xbox), fix the two lines above, and treat the
SPEC-006 §4/§6 PC links as cohort links (correct by design) rather than per-function evidence.
