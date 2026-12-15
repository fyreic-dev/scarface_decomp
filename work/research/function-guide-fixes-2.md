# Function guide audit #2 — `docs/function_guide.json` vs the registry and matched code

Audit only: the guide itself was **not** edited (it is generated; corrections below are proposals).
Files were taken as winning over the guide. No leaked material was read or used; evidence is the
project's own registries (PC `reports/verified_registry.json`, archived Xbox
`reports/archive/registry_xb.json`), matched code in `reconstructed_src/`, `reports/names.json`,
`reports/class_map_pc.json` / `reports/class_hints_pc.json` / `reports/class_hints_xb.json`, and the
clean-room specs the guide links to.

Batch #1 (`work/research/function-guide-fixes.md`) already sweep-checked all 951 guide statuses
(617 stale) and deep-audited 26 entries. This batch does **not** redo that sweep; it deep-audits a
new slice only (below).

## Sampling rule (batch #2)

Every VA deep-audited in batch #1 was excluded first (pc: 0x0040F390, 0x0045C3C0, 0x00465840,
0x0046F0F0, 0x00474EA0, 0x004979A0, 0x00659D40, 0x00685F70, 0x006A5150, 0x0071E340, 0x00414E10,
0x004661B0, 0x00472AF0, 0x004AFB50, 0x0068AF40, 0x00751250, 0x006E97D0; xb: 0x000436F0, 0x0005B650,
0x00273460, 0x002A5B70, 0x00048710, 0x000566D0, 0x002A8160, 0x00042AB0, 0x002A9050).

Remaining guide-`open` entries were split into three pools, VA-sorted, and picked at evenly spaced
indices (`round(i·(n−1)/(k−1))` for k picks), prioritising the brief's three classes:

| Pool | Rule | Pool size (after exclusions) | Picked |
|---|---|---|---|
| A | pc, `"confidence": "low"` (the ~230 engine entries, SPEC-006 §6) | 221 | 12 |
| B | xb, guide `open` | 173 | 9 |
| C | pc, not low (SPEC-006 §4 cohort link — category (c): §4 is an umbrella section that lists no individual VAs) | 493 | 4 |
| **Total** | | | **25** |

For each picked entry: registry presence/code (PC current registry; Xbox archived registry),
the `reconstructed_src` VERIFIED definition for its bin, `names.json`, class-map/hints, and the
linked spec section. PC §4/§6 spec links are treated as cohort links by design (SPEC-006:111-148,
as in batch #1) and are only counted as `fix spec link` where a specific spec section contradicts
the line (one case, #12).

Sample reality check: 15 of the 25 guide-`open` entries are now matched (11 pc + 2 xb + 2 pc),
10 are still open.

## Per-entry audit (25)

Verdict key: **correct** = no change needed · **fix status** · **fix line** · **fix spec link**
(an entry can need several; counts at the end are by type and overlap).

### Pool A — pc low-confidence "engine" entries (12)

1. **pc 0x0040F3A0** — Guide: `open` | "Releases a reference; deletes the object at 0." |
   spec SPEC-006 §6 (low). Reality: matched (30 B): if the count at +0x4 is < 2, marks it
   `0x08000000` and deletes `this`; else decrements it. `names.json` = `content::LoadObject::Release`;
   the registry symbol (`UpperBodyAnimStateCondition::vfunc_01`) is a shared-code artefact
   (`class_map_pc`: NISStreamDataLoader slot 1, shared code), so the body + names win. Line right.
   **Verdict: fix status.**
   Evidence: registry `pc:0x0040F3A0` (RRutherrfordd, Claude Opus 5.5, 2026-12-01);
   `reconstructed_src/pc/engine/UpperBodyAnimStateCondition.cpp:59`; `names.json` pc:0x0040F3A0.
2. **pc 0x0047E710** — Guide: `open` | "Finds a loaded inventory by its name." |
   spec SPEC-006 §6 (low). Reality: matched (28 B), a three-call chain only: turn the argument
   into an index in the global name-pointer table (by `strcmpi` name or pointer identity,
   −1 if absent), then return that index's entry from a 256-entry table (0 if out of range).
   No file checked (registry, `names.json`, class map, hints — all silent for this VA) mentions
   an inventory; the registry's own `// what:` deliberately says only "table look-up".
   **Verdict: fix status + fix line** (e.g. "Returns the object registered for a name in the
   256-entry name table, or 0 if the name is not in it.").
   Evidence: registry `pc:0x0047E710` (RRutherrfordd, Claude Fable 5.2, 2026-11-30);
   `reconstructed_src/pc/engine/GlobalFunctions.cpp:105709-105712`; callees in registry
   `pc:0x0047CA30` (index search) and `pc:0x0047C900` (256-entry table); caller context
   `GlobalFunctions.cpp:51418-51427` (name in, result stored to a global — still no inventory).
3. **pc 0x00659E50** — Guide: `open` | "Allocates render-library memory." |
   spec SPEC-006 §6 (low). Reality: matched (25 B) forwarder: if the registered external-memory
   object (`DAT_008315CC`, set by `pure3d::_pddiExtMemRegistration`'s setter) is present, calls
   its slot 0 with both arguments. Its immediate sibling 0x00659E70 forwards one argument to
   slot 1 — the alloc/free-shaped pair on the render library's external-memory registration
   object. The body delegates rather than allocating itself, but the line's substance (the
   render library's allocation entry point) is right.
   **Verdict: fix status.**
   Evidence: registry `pc:0x00659E50` (NoahBPeterson, portal starter, 2026-12-01);
   `reconstructed_src/pc/engine/GlobalFunctions.cpp:479657-479664` (sibling at `:479689-479696`);
   `reconstructed_src/pc/pure3d/_pddiExtMemRegistration.cpp:31-35`.
4. **pc 0x00669680** — Guide: `open` | "Resets a pose to its skeleton's rest pose." |
   spec SPEC-006 §6 (low). Reality: matched (144 B): copies each source record's 16-byte value,
   position and matrix into the pose's output arrays and returns `this`. `names.json` =
   `pure3d::Pose::UpdateFromSkeleton` (slot 11; `class_map_pc` agrees: Pose slot 11). Nothing
   in the body or the name says "reset" or "rest pose" — it updates from a source pose.
   **Verdict: fix status + fix line** (e.g. "Updates the pose from its skeleton: copies each
   joint's value, position and matrix from the source pose.").
   Evidence: registry `pc:0x00669680` (dnb4ever, gpt-6.1-sol, 2026-12-14);
   `reconstructed_src/pc/pure3d/Pose.cpp:140-147`; `names.json` pc:0x00669680.
5. **pc 0x00680770** — Guide: `open` | "Shadow mesh constructor." | spec SPEC-006 §6 (low).
   Reality: matched (233 B) constructor: base call, vtable store, fields copied/refcount-swapped
   from the argument. `names.json` = `pure3d::ShadowMeshImpl::ShadowMeshImpl`;
   `class_map_pc` = ShadowMeshImpl constructor. **Verdict: fix status.**
   Evidence: registry `pc:0x00680770` (NoahBPeterson, portal starter, 2026-12-01);
   `reconstructed_src/pc/engine/GlobalFunctions.cpp:503781`; `names.json` pc:0x00680770.
6. **pc 0x0068C930** — Guide: `open` | "Loads a picture chunk." | spec SPEC-006 §6 (low).
   Reality: matched (36 B): loads an image from the chunk (via `sub_0068C4D0` with the loader's
   +0x18 field) and hands back the image and its +8 value. `names.json` =
   `pure3d::ImageLoader::Load`; `class_map_pc` = ImageLoader slot 6. "Picture" = image.
   **Verdict: fix status.**
   Evidence: registry `pc:0x0068C930` (RRutherrfordd, Claude Fable 5.2, 2026-12-10);
   `reconstructed_src/pc/pure3d/ImageLoader.cpp:38`; `names.json` pc:0x0068C930.
7. **pc 0x00694A50** — Guide: `open` | "Copies a composite drawable." | spec SPEC-006 §6 (low).
   Reality: matched (31 B): allocates 84 bytes and, if that succeeds, constructs the new object
   from `this` (the CompositeDrawable constructor at 0x00694910) and returns it, else 0.
   `names.json` = `pure3d::CompositeDrawable::Clone` (slot 5; `class_map_pc` agrees). A clone
   is a copy; line's substance right. **Verdict: fix status.**
   Evidence: registry `pc:0x00694A50` (RRutherrfordd, Claude Opus 5.5, 2026-12-01, ported from
   xb 0x002776D0); `reconstructed_src/pc/pure3d/CompositeDrawable.cpp:1124-1132`;
   `names.json` pc:0x00694A50.
8. **pc 0x0069C7B0** — Guide: `open` | "Loads a geometry (FORMATS.md, *Models*)." |
   spec SPEC-006 §6 (low). Reality: matched (1218 B): reads the mesh name, primitive groups,
   centre/bounding box, draw settings, vertex-animation offsets and controller, and fade;
   `names.json` = `pure3d::GeometryLoader::LoadObject` (slot 6; `class_map_pc` agrees).
   **Verdict: fix status.**
   Evidence: registry `pc:0x0069C7B0` (RRutherrfordd, Claude Opus 5.5, 2026-12-11);
   `reconstructed_src/pc/pure3d/GeometryLoader.cpp:281`; `names.json` pc:0x0069C7B0.
9. **pc 0x006A5FC0** — Guide: `open` | "Optimised mesh piece destructor." |
   spec SPEC-006 §6 (low). Reality: matched (82 B) scalar-deleting destructor: releases the two
   held sub-objects (+0x4C, +0x38), runs the base cleanup, frees `this` if flag bit 0.
   `names.json` = `pure3d::PrimGroupOptimized::~PrimGroupOptimized`; `class_map_pc` = slot 3
   scalar deleting destructor. **Verdict: fix status.**
   Evidence: registry `pc:0x006A5FC0` (dnb4ever, gemini-4, 2026-12-09);
   `reconstructed_src/pc/pure3d/PrimGroupOptimized.cpp:111`; `names.json` pc:0x006A5FC0.
10. **pc 0x006E9280** — Guide: `open` | "Iterator constructor." | spec SPEC-006 §6 (low).
    Reality: matched (22 B): stores the table pointer at +0x0 and zeroes +0x4/+0x8/+0xC, returns
    `this`. The matched caller context names the class `HashFinder` ("starts a search of table";
    fields table/key/index/step) and immediately uses the next method (0x006E92A0) to look a key
    up — i.e. it initialises a hash-table search cursor. No vtable store, so not a C++ constructor,
    but "iterator" is the substance. **Verdict: fix status** (line not contradicted).
    Evidence: registry `pc:0x006E9280` (NoahBPeterson, portal starter, 2026-11-20);
    `reconstructed_src/pc/engine/GlobalFunctions.cpp:546753` (definition),
    `:547743-547770` (HashFinder context and use), `:547748` (lookup method).
11. **pc 0x006EAEE0** — Guide: `open` | "Load stream constructor." | spec SPEC-006 §6 (low).
    Reality: matched (103 B) constructor: zeroes the fields, sets the flag bytes from its
    arguments, stores the vtable. `names.json` = `content::LoadStream::LoadStream`;
    `class_map_pc` = LoadStream constructor. **Verdict: fix status.**
    Evidence: registry `pc:0x006EAEE0` (RRutherrfordd, portal starter, 2026-11-22);
    `reconstructed_src/pc/engine/GlobalFunctions.cpp:548887`; `names.json` pc:0x006EAEE0.
12. **pc 0x00704500** — Guide: `open` | "Allocates memory simply." | spec SPEC-006 §6 (low).
    Reality: still not in the registry — but the files identify it precisely, and not as an
    allocator: it is a shader-maker function pointer installed by name ("simple", and also
    "foam", "nightlight", "untextured", plus "environment" when the capability word is ≤ 2).
    The installing function (0x00704770, matched) registers seventeen shader factories.
    **Verdict: correct status; fix line + fix spec link** (e.g. "Maker function for the simple
    shader (also installed as foam / nightlight / untextured; SPEC-100 §4.4).",
    spec → SPEC-100 §4.4 `0x00704770: install the shader types`).
    Evidence: absent from `reports/verified_registry.json`, `names.json`, `class_map_pc`,
    `class_hints_pc`; SPEC-100:617-628 (`"simple" (0x00704500)` at :624, foam/nightlight/
    untextured at :626); `reconstructed_src/pc/engine/GlobalFunctions.cpp:567615-567637`
    (installations at :567620, :567622, :567629-567631).

### Pool B — xb guide-`open` entries (9)

Xbox status was checked against the archived registry `reports/archive/registry_xb.json`
(the current registry is PC-only), as in batch #1.

13. **xb 0x00043730** (`renderer::Display_List::vfunc_08`) — Guide: `open` |
    "Draw list: adds one piece of a container to the list it belongs in, from its layer, fade,
    lighting and blending (table slot 8; SPEC-005 section 3.1-3.2)." |
    spec SPEC-005 §4.2. Reality: not in the archived registry; no VERIFIED definition in
    `reconstructed_src/xbox/`. SPEC-005:310 states vfunc_08 "adds one piece to its list (§3.2)",
    and §3.2 opens with layer / fading / lit picking which of the 84 lists a piece belongs in
    (SPEC-005:159-161). Line and link both fit. **Verdict: correct.**
    Evidence: absent from `reports/archive/registry_xb.json`; SPEC-005:159-161,310.
14. **xb 0x00055690** (`sub_00055690`) — Guide: `open` |
    "renderer::ParticleEffectRenderable constructor (checked on the Xbox): 0xA8 bytes, type mask
    0x4 at 0x54." | spec SPEC-005 §4.3. Reality: not in the archived registry. SPEC-005:318-325
    lists `sub_00055690` among the constructors ("Every type mask below is set at 0x54 by a
    function in default.xbe… Those functions are the constructors"), and the §4.3 table row gives
    ParticleEffectRenderable size 0xA8, type mask 0x4 (SPEC-005:344). Verbatim fit.
    **Verdict: correct.**
    Evidence: absent from archived registry; SPEC-005:318-325,344.
15. **xb 0x0005B610** (`renderer::SkidmarkRenderable::vfunc_03`) — Guide: `open` |
    "SkidmarkRenderable's override: destructor (deleting): frees this kind's own drawables, then
    the base part." | spec SPEC-005 §4.1. Reality: matched in the archive (63 B) deleting
    destructor: releases the owned child at +0x84 (the kind's container field), runs the base
    destructor, frees `this` if flag bit 0. That is the slot-3 template of SPEC-005:280
    ("every kind overrides it and frees its own drawables") applied to its single container —
    same judgement as batch #1's ZonePkg vfunc_03. **Verdict: fix status.**
    Evidence: archive registry `xb:0x0005B610` (RRutherrfordd, Claude Fable 5.2, 2026-12-01);
    `reconstructed_src/xbox/engine/SkidmarkRenderable.cpp:48-60`; SPEC-005:280,338.
16. **xb 0x000947F0** (`StreamTriggerLoader::vfunc_06`) — Guide: `open` |
    "Reads a stream trigger." | spec SPEC-011 §5. Reality: not in the archived registry;
    SPEC-011:170 is the verbatim table row "`0x0947F0` | `StreamTriggerLoader::vfunc_06` |
    reads a stream trigger". **Verdict: correct.**
    Evidence: absent from archived registry; SPEC-011:166-170.
17. **xb 0x001CF860** (`sub_001CF860`) — Guide: `open` | "Gore effect." |
    spec SPEC-010 §9. Reality: not in the archived registry; SPEC-010:476 is the verbatim
    §9 table row "`0x1CF860` | `sub_001CF860` | gore effect" (between headshot and grenade
    effect rows). **Verdict: correct.**
    Evidence: absent from archived registry; SPEC-010:475-477.
18. **xb 0x00270CE0** (`pure3d::ParticleSystemLoader::vfunc_06`) — Guide: `open` |
    "Reads `0x1580C`." | spec SPEC-010 §9. Reality: not in the archived registry;
    SPEC-010:497 is the verbatim row "`0x270CE0` | `pure3d::ParticleSystemLoader::vfunc_06` |
    reads `0x1580C`", and §1.3 (SPEC-010:81) defines that chunk as the particle system.
    **Verdict: correct.**
    Evidence: absent from archived registry; SPEC-010:81,497.
19. **xb 0x00279980** (`sub_00279980`) — Guide: `open` |
    "A billboard quad's distance fade: with the LINE kind, 1 nearer than the near distance,
    0 beyond the far one, a straight line between; otherwise 1." |
    spec SPEC-007 §6. Reality: not in the archived registry; SPEC-007:340 tables it as
    "the distance fade (`LINE`)" and SPEC-007:180-181 gives exactly the guide's formula
    ("`LINE` gives 1 nearer than *near*, 0 at *far* and beyond, and a straight line between.
    Any other kind gives 1 always"). **Verdict: correct.**
    Evidence: absent from archived registry; SPEC-007:180-181,340.
20. **xb 0x0027CD00** (`pure3d::BillboardObjectLoader::vfunc_06`) — Guide: `open` |
    "Loads a billboard group: makes the 0x5c-byte container, reads the group into it, and
    returns it under the group's name." | spec SPEC-007 §6. Reality: matched in the archive
    (118 B): checks chunk `0x17006`, `new BillboardObject`, the quad-group loader reads into it,
    then `*object` / `*uid` are handed back. The 0x5C size follows from BillboardObject's last
    field at +0x58; the uid out-parameter is the name key. Substance matches SPEC-007:357
    ("makes the container and reads the group into it"); the registry's own `// what:` says the
    same work in other words ("with its id" for the name key). **Verdict: fix status.**
    Evidence: archive registry `xb:0x0027CD00` (RRutherrfordd, Claude Opus 5.5, 2026-12-01);
    `reconstructed_src/xbox/pure3d/BillboardObjectLoader.cpp:173-182` (object layout :141-153);
    SPEC-007:357.
21. **xb 0x002A88F0** (`sub_002A88F0`) — Guide: `open` |
    "Reads one vertex set (chunk 0x00121306): colour lists (CLR0, CLR1) and texture offsets
    (UV0, UV1, UV2), each a 0x00010F0n sub-chunk." | spec SPEC-008 §1 (horizon heading).
    Reality: not in the archived registry. §1.2 is the covering text despite the horizon
    heading: a vertex set `0x00121306` sits under a mesh's `0x00121305` (SPEC-008:32-33) and
    "the Xbox's vertex-set reader takes `0x00010F00` plus a small number. It accepts colour
    lists (`CLR0`, `CLR1`) and texture offsets (`UV0`, `UV1`, `UV2`)" (SPEC-008:42-43) —
    the same cohort-link judgement as batch #1 #26. **Verdict: correct.**
    Evidence: absent from archived registry; SPEC-008:32-33,42-43.

### Pool C — pc non-low entries (SPEC-006 §4 cohort link) (4)

22. **pc 0x00438400** — Guide: `open` |
    "An entity's name setter that does nothing (the released game keeps no names)." |
    spec SPEC-006 §4. Reality: matched (3 B) empty body. It is shared code: `class_map_pc`
    puts this VA in ScriptObject slot 5 "(also in unrelated tables: shared code)", and the
    registry's own class guess for the ported twin is yet another class's vfunc_05 — neither
    identifies it as an entity name setter. The body's only checkable content, "does nothing",
    is right (and matches the empty name setters of SPEC-005:282); the specific identity rests
    solely on the §4 report, exactly as in batch #1 #1/#4. **Verdict: fix status** (line not
    contradicted; shared-code caveat recorded).
    Evidence: registry `pc:0x00438400` (RRutherrfordd, Claude Opus 5.5, 2026-11-30, twin of
    xb 0x00022710); `reconstructed_src/pc/engine/Animation360Action.cpp:171-173`;
    `class_map_pc.json` 0x00438400; `class_hints_pc.json` 0x00438400.
23. **pc 0x00467950** — Guide: `open` | "Sets the first or second sky renderable." |
    spec SPEC-006 §4. Reality: matched (75 B): the bool argument selects the +0x2C or +0x28
    field, AddRefs the new value (slot 0), Releases the old (slot 1), stores it. Those fields
    are the Render Manager's two skies at 0x28 and 0x2C (SPEC-005:358). Line confirmed.
    **Verdict: fix status.**
    Evidence: registry `pc:0x00467950` (RRutherrfordd, portal starter, 2026-12-01);
    `reconstructed_src/pc/engine/GlobalFunctions.cpp:92158`; callers
    `reconstructed_src/pc/engine/GamePlayScene.cpp:228,269`; SPEC-005:358.
24. **pc 0x00477680** — Guide: `open` | "Loads a sky record (`0x08800002`)." |
    spec SPEC-006 §4. Reality: not in the registry and no `names.json` entry, but
    `class_map_pc`/`class_hints_pc` tie it to `renderer::SkyLoader` virtual slot 6 (the loader
    slot), and the chunk id is corroborated outside the guide: FORMATS.md maps `0x08800002`
    to `SkyLoader` / Sky, and SPEC-001 §3.1 is the checked sky-record section. Status and
    line both stand (the §4 link is the cohort link; cf. SPEC-001 §3.1 for the specific text).
    **Verdict: correct.**
    Evidence: absent from registry/`names.json`; `class_map_pc.json` 0x00477680;
    `docs/FORMATS.md:544,738`; SPEC-001:157.
25. **pc 0x00750D60** — Guide: `open` |
    "Checks an archive's header (the magic text and version)." | spec SPEC-006 §4.
    Reality: not in the registry; absent from `names.json`, `class_map_pc`, both hint files,
    the xb↔pc pairing file, every SPEC, and `reconstructed_src` (no definition or declaration
    hit). Nothing contradicts the line; it is unverifiable until matched (same caveat as
    batch #1 #14-16). **Verdict: correct** (status correct; line unverifiable).
    Evidence: absent from all of the above.

## Counts

Deep-audited: **25** (12 pool A + 9 pool B + 4 pool C; no VA from batch #1).

- Correct: **9** (#13, #14, #16, #17, #18, #19, #21, #24, #25)
- Needs a fix: **16** (#1-12, #15, #20, #22, #23)

Needs-fix by type (types overlap; #2 and #4 need status + line, #12 needs line + spec link):

- fix status: **15** — every needs-fix entry except #12 is a guide-`open` entry that has since
  been matched (13 pc in `reports/verified_registry.json`, 2 xb in
  `reports/archive/registry_xb.json`). (Consistent with batch #1's sweep: most guide-`open`
  statuses are stale; this batch did not redo the sweep.)
- fix line: **3** — pc 0x0047E710 (#2), pc 0x00669680 (#4), pc 0x00704500 (#12). All three are
  pool-A low-confidence lines; in the 11 matched pool-A entries, 9 lines survived checking.
- fix spec link: **1** — pc 0x00704500 (#12): SPEC-006 §6 (low list, "no notes" by its own
  description at SPEC-006:142-148) should be SPEC-100 §4.4, which names this VA. No other
  sample entry had a broken or wrong-section link; all xb §-links checked out verbatim
  against their spec tables.

Suggested regeneration note for the guide's owner: re-derive `status` from the registries as
in batch #1, fix the three lines above, and note that the SPEC-006 §6 low-confidence lines are
the weak spot — 2 of the 3 wrong lines in this sample are low-confidence guesses that matched
code now contradicts or narrows (#2, #4), and the third (#12) is contradicted by a later spec
that the guide does not cite.
