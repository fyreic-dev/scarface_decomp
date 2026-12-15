# SPEC-006 §7 items 1–4 — the name key, placed-prop view distances and wind, lights per object, the water reflection

Research note for the implementer. No code was changed. Sources read: `AGENTS.md`,
`docs/AGENTS.md`, `docs/HELP_WANTED.md` §1.11, `docs/cleanroom/SPEC-006-lights-placed-props-reflection.md`
in full (especially §1 lights, §2 placed props, §3 reflection, §5 the name key and §7 items 1–4
with its "Questions from the implementer" answers), and the parts of SPEC-001 (lights, fog),
SPEC-003 (prop properties, starting states, zone draw distances), SPEC-005 §3–4 (draw lists,
instance pieces) and SPEC-002 (the sea) that those sections cite. Current code read:
`portal/tools/p3d.py`, `portal/tools/p3d_gltf.py`, `portal/tools/blender_export.py`,
`portal/tools/torque_names.py`, `portal/tools/hash_names.py`, `portal/tools/rcf.py`,
`portal/tools/anim_sampler.py`, `portal/tools/fog.py`, `portal/tools/media.py`, the portal
viewer in `portal/website_kit/index.html` (`openViewer`/`viewerBigScene`, ~lines 5284–5711),
and the tests named in §5. Behaviour claims below were also verified by running small synthetic
checks through the current code (§2.8). Clean-room rule honoured: only the specs in this repo,
this repo's code and its tests, and the matched C++ already in this repo were used; no leaked
material was opened.

Lane items tracked: HELP_WANTED §1.11 second bullet ("SPEC-006 section 7, items 2 to 4") plus
item 1, which the spec itself marks **Done** (`SPEC-006:156-158`) — §1.1 therefore audits item 1
for residuals rather than re-specifying it. Item 5 (decomp) is out of this lane.

One correction up front, because it shapes §4: item 1 is done, but "used wherever the tools
match objects by name" is only partly true, and the 64-bit sibling key diverges from the matched
game function for bytes ≥ 0x80. Items 2–4 are essentially unbuilt in the viewer: the exporter
already carries the raw material for item 2 (prop properties, verbatim) and item 3 (light kinds,
decay ranges, weather selection), and a baked-tint sea for item 4, but the viewer ignores all of
it, and `flatten_nodes` drops the placed-prop and sky extras on exactly the city path the viewer
loads. Two spec-versus-files conflicts need correcting in the same eventual PR (sway's source,
and the fall-off rule; §6 Q2/Q3).

---

## 1. What the spec requires

### 1.1 Item 1 — the name key (§5, §7 item 1)

From SPEC-006 §5 (`SPEC-006:126-138`), checked on the Xbox:

- Given text and a starting value: no text, or empty text, returns the starting value unchanged.
- Otherwise `h` starts as the starting value with its top bit cleared. For each character,
  **taken as a signed byte**: `h = (h × 65599) & 0x7FFFFFFF`; if the character is below `a`
  (0x61) add 0x20 to it; then `h ^= c`. At the end set the top bit: `h | 0x80000000`.
- The folding is blind: digits, `.`, `_` and the rest shift too, so case variants of a name
  share a key.
- §7 item 1 (`SPEC-006:156-158`): implement `name_key(text, start=0)` in `p3d.py`, test it
  against keys the game files carry, and use it **wherever the tools match objects by name**.

The implementer's answers already recorded in the spec (`SPEC-006:170-185`) settle three facts
the implementer of items 2–4 should not re-litigate: the `.p3d` files carry **no** name keys
(names are text; keys are made at load, and only the compiled scripts' `stx` names and the AI
trees' `.dtr` keys are stored); a byte above 0x7F is a *negative* signed character, hence below
`a`, hence shifted before the XOR; and the Xbox function `sub_00243FA0` is matched.

### 1.2 Item 2 — placed props (§2, §7 item 2)

From SPEC-006 §2 (`SPEC-006:52-85`), mostly **[reported]** from the PC program:

- One placed-prop manager packs at most 4,181 props, 24 bytes each: position (height in
  hundredths), rotation, scale, model, starting state, flags.
- Each frame: after the camera moves more than **20 units**, every prop is rechecked; otherwise
  the next **350** in turn. Distance is on the **ground plane only** (x, z). A prop is drawn
  while that squared distance is below `(view_distance × draw-distance scale)² + 900`, where
  `view_distance` is a prop property (cited as SPEC-003 §1.5) and the scale is the frame-budget
  scale of §3. A prop with a non-first starting state is given that state; one within its
  model's **wake-up radius** becomes a full state prop. The manager only adds/removes props
  from drawing.
- Drawing: all copies of one model are one instanced renderable (lists 72–74), one draw call
  per list for the visible copies; up to three detail levels chosen by distance bands worked
  out from the view distance; the destroyed look is a separate mesh. Limits 894 copies drawn,
  103 instanced renderables (warnings from 850/97).
- **Wind:** a model's sway — "a number 0 to 5 in its template's flags, giving 0, 0.5, 1, 4, 50
  or 200" — sets its copies' wind strength; direction (degrees) and a second setting come from
  the renderer's global wind. Sway 0 copies don't move.
- Packed values: height ×100; per-axis scale ×20; uniform scale ×1000 kept between 0.001 and
  65; a tint in fifteenths.
- Xbox check (`SPEC-006:80-85`): same manager; constructor sets the 350 count and room for
  4,181; scan `sub_0008E8F0` uses the 900 margin, hundredths heights, plus squared distances
  1,600 (40 units) and 62,500 (250 units) for attract points. Field offsets differ from PC.

§7 item 2 (`SPEC-006:159-160`) is the build order, verbatim in substance:

> **Placed props:** use §2 in the city export and viewer: the view distance per model (with
> the draw-distance scale 1), the ground-plane distance, the 900 margin, and the sway number
> in the extras.

Note what item 2 does **not** ask for: the 20-unit/350 scan cadence, waking, attract points,
the copy limits, and the frame-time budget (§3) are runtime behaviour of the game, not of a
static exporter/viewer. They matter only as the *meaning* of the numbers to export (scale 1 =
budget off, which is exactly the §3 formula `1 − over × 0.5` at `over = 0`). §4 keeps them out
of scope except where noted.

### 1.3 Item 3 — lights per object (§1, §7 item 3)

From SPEC-006 §1 (`SPEC-006:20-50`), **[reported]**:

- The light manager (0x70 bytes) keeps groups by **kind**: 0 = area daylight (`zone_lights`),
  1 = rain daylight (`zone_rainlights`), 2 = outdoor detail lights (a list), 3 = indoor lights
  (a list), 4 = light *templates* (a list of patterns copied at run time for street lamps and
  car headlights, up to 256 copies).
- Each frame it gathers lights near the camera, within **50 units**: from kind 2, lights whose
  **fall-off type is 1** always take the distance test; types **0 and 2** are taken without the
  test when a property of the light says so, otherwise tested too; type **3 is left out**. Then
  every in-use kind-4 template copy within 50 units. Then the area's daylight: clear group, or
  rain group by weather (indoors the rain group preferred when there is one). The building
  ambient lights (`MiamiBuildingAmbientShape`, `MiamiRainyBuildingAmbientShape`) are **never**
  added in this pass — they belong to the lit windows (`buildinglights` geometry).
- Kind 3 (indoor) is **not** in this pass: it is chosen through **rooms** (a room is a volume;
  a renderable keeps whether it is inside its room, SPEC-005 §4.1 `0x81` bit 0).
- For **each lit object**, the gathered lights are reduced to **at most four directional
  lights plus an ambient colour**, chosen for that object's position and cached by position.
- Hardware: one ambient render state per frame; a point light becomes a hardware light with
  attenuation (1, 0, 0) and range 10,000,000 — i.e. direction-only once gathered.

§7 item 3 (`SPEC-006:161-162`):

> **Lights in the viewer:** gather the lights near a point as §1 and light each object with at
> most four plus ambient, so a remastered city looks like the game's at night.

### 1.4 Item 4 — the water reflection (§3, §7 item 4)

From SPEC-006 §3 (`SPEC-006:87-97`), **[reported]**:

- The water reflection is drawn **before** the main frame, by the gameplay scene: the sky is
  drawn mirrored (one axis flipped) without fog; then, into the reflection target, the sky
  again and the instanced trees of **list 72** in a single pass, also without fog. The
  sky/list-72 draw functions take an optional extra matrix put in front of every piece's own;
  only the reflection uses it. (SPEC-005 §3.2 corroborates the lists: 72–74 are "trees and
  bushes drawn many times over (instancing)"; frame step 15 is "72 (two passes; one in the
  reflection view)" — `SPEC-005:177`, `:208`.)
- The frame-time budget (33.3 ms, smoothed, publishing the 0..1 over-budget number and the
  resulting 1..0.5 distance scale) is context for §2's scale; §7 item 2 pins the scale to 1,
  so building the budget is **not** part of items 2–4.

§7 item 4 (`SPEC-006:163`):

> **The reflection:** if the viewer draws water, mirror the sky and the trees as §3 into it.

The condition is met today: the viewer does draw the sea (the exported ocean mesh is an
ordinary draw; §2.7), so item 4 is in scope for the viewer, not optional.

### 1.5 Cross-references the items depend on

- **Prop properties are words in the files.** SPEC-003 §1.1's table (`SPEC-003:48-67`, counted
  over the city's 1,009 state props): `view_distance` on 73 props with values `Small` 1,
  `Medium` 12, `Big` 24, `Large` 31, `Huge` 5; `visibility` on 454 props (`Tiny`…`Huge`);
  `sway` on 81 props (`Small` 5, `Normal` 64, `Extreme` 12); `wakeup_radius` on 118. And
  SPEC-003 §1.5 (`SPEC-003:134-138`) is only the chunk format (two texts). So §2's "the prop
  property `view_distance`" is a *word*, and neither SPEC-003 nor SPEC-006 gives a word→metres
  table. Files win: see G5/Q1.
- **Lights in the files.** SPEC-001 §1: every city light has a position and a shadow flag;
  decay-range shapes are 0 none / 1 sphere / 2 box / 3 ellipsoid (`p3d.py:116`,
  `docs/FORMATS.md:687`); only the city-wide lights in the two LOD files have no decay range;
  "the game handles an ellipsoid as a box" and considers a decay light local only when the
  decay at the viewer is above zero and it is within about 50 m (`SPEC-001:56-65`,
  `docs/FORMATS.md:697-703`). That sits awkwardly with §1's fall-off rule — see G13/Q3.
- **The sea as exported** comes from SPEC-002: a flat surface at height 0 whose colour is the
  reflection tint times the sky colour, unlit, with the ocean template's settings (including
  `ReflectionTextureName: skyTexture` and the reflection scales) recorded in extras
  (`p3d_gltf.py:151-165`, `:2015-2073`). The game's run-time reflection *target* is what the
  baked tint stands in for; item 4 replaces/augments that stand-in in the viewer.

---

## 2. Current code behaviour, with evidence

### 2.1 The name key — item 1 core is correct; three residuals

- **32-bit key, exact.** `p3d.name_key` (`portal/tools/p3d.py:175-193`) implements §5
  precisely, including the signed-byte step (`c >= 0x80` → `c -= 0x100` before the `< 0x61`
  test, `:188-191`) and start chaining. Tests pin empty/start behaviour, case folding, the
  blind fold (`"a_" == "a\x7f"`), the dropped top bit of `start`, and `0xE9` → 9
  (`portal/tests/test_p3d.py:461-472`). This matches the matched Xbox C++ already in the repo
  (`reconstructed_src/Original_Binary_Order_Xbox.cpp:345572-345593`, read-only check; the
  generated file was not edited).
- **Used where the game looks objects up by key.** `Library` indexes every named chunk by
  `p3d.name_key(chunk_name(...))` and `find()` looks up by key (`p3d_gltf.py:850`, `:858`) —
  this is the exporter's main object resolution (composites, state props, meshes). The
  animation sampler keys groups by `p3d.name_key` (`anim_sampler.py:143`, `:156`), as
  SPEC-005 §1.3 requires. `torque_names.name_key` delegates to `p3d.name_key` for ordinary
  names (`torque_names.py:30-36`), and `media.text_bible` matches line ids by key
  (`media.py:336-337`).
- **The archive hash is a different algorithm and stays separate.** `rcf.name_hash`
  (`rcf.py:44-58`) is SPEC-004's hash (`×31 + c`, no top bit, leading backslash skipped) —
  correctly *not* unified with `name_key`. Do not "fix" this.
- **Residual 1 — `name_key64` signed-byte divergence (G1).** `p3d.name_key64`
  (`p3d.py:196-206`) iterates the *unsigned* byte: bytes ≥ 0x80 never take the `< 0x61`
  branch and are XORed in as 0x80–0xFF. The matched 64-bit game function
  (`sub_00243F40`, `reconstructed_src/Original_Binary_Order_Xbox.cpp:345537-345557`) uses a
  signed `char`: any byte ≥ 0x80 is negative, hence below `a`, hence +0x20 before the XOR
  (sign-extended into 64 bits). Verified by running the current code (§2.8): for `"\x80"`
  current gives `0x80`, game semantics give `0xFFFFFFFFFFFFFFA0`; for `"\xe9"` current
  `0xe9`, game `0x9`. ASCII is unaffected (all existing sound-id tests pass by construction,
  `test_text_and_sound_names.py:10-18`), and `media.sound_id` lower-cases an ASCII path
  first (`media.py:304-313`), so impact today is confined to non-Latin-1-safe paths — but
  the function is simply wrong against the game's own matched code. It also has no `start`
  parameter, although the game function takes one; the 32-bit key's signature in §7 item 1
  includes `start=0`.
- **Residual 2 — empty-name divergence in the script lane (G2).** `torque_names.name_key("")`
  returns `0x80000000` (`torque_names.py:36`), while `p3d.name_key("")` returns `start`
  (`p3d.py:183-184`; §5 and the matched C++ both say empty returns the start value — with
  start 0 that is 0, not 0x80000000). The divergence is pinned by a test
  (`test_p3d.py:480`: "an empty script name is still a key") but no evidence in the repo
  shows a compiled script actually storing 0x80000000 for an empty identifier. Which side
  the *script compiler* (as opposed to the engine's `sub_00243FA0`) produces is unrecorded
  — see Q7. Callers that already guard empties (e.g. `fog.py:109`) are unaffected either way.
- **Residual 3 — a second implementation, and `lower()` lookups (G3, G4).**
  `hash_names.key/_step` re-implements the fold (`hash_names.py:49-66`); today it agrees
  with `p3d.name_key` on the tested ASCII samples (`test_hash_names.py:10-12` — note the
  samples are all ASCII, so the signed-byte path is untested there too). The duplicate
  exists to also serve the case-sensitive variant (the game's `sub_00243FF0`), which has no
  home in `p3d.py`. Separately, many exporter lookups still match by `.lower()` on both
  sides — internally consistent, but not the game's key: `file_lights` dicts
  (`p3d_gltf.py:2303`, `:2311`), light-group→record and group→light resolution (`:1747`,
  `:1761`), `daylight()`'s controller/animation/light tables (`:2397-2399`, `:2407`,
  `:2414`), zone entries (`:2573`, used at `:2689`), `starting_state` (`:747`), and the
  picture cache (`:854`, used at `:1225`). `lower()` and `name_key` differ exactly on the
  blind fold: names differing only by characters that fold together (e.g. `1` vs `Q`/`q`,
  `_` vs DEL) collide under the key but not under `lower()`. Real file names are authored
  consistently, so this is a fidelity/maintenance gap, not a known wrong picture — but
  §7 item 1's "wherever the tools match objects by name" is not yet literally true.
  (Path/stem matching — file names, `_lod` checks — is a different matter and should stay
  `lower()`; see §4.1.)
- Docs note: FORMATS.md's name-key paragraph (`docs/FORMATS.md:1507-1510`) still describes
  only "upper case turned to lower case", which predates the §5 blind-fold specifics.

### 2.2 Placed props — parsing and export today

- **Record decoding is faithful.** `instance_trs` (`p3d_gltf.py:258-279`) keeps the game's
  packed precision: height in whole centimetres (`int(y)` clamped to int16, ×0.01), X/Z angles
  in 2° steps, uniform scale `(s0|s1<<6|s2<<12) × 0.001` when `rec[9]` is set else per-axis
  `× 0.05` — the §2 packed values (×1000, ×20). `p3d._property_value` mirrors it
  (`p3d.py:482-494`). Tests pin position/height/scale and the rotation matrix
  (`test_p3d_gltf.py:94-114`). Two packed items are *not* honoured: the tint `rec[10]`
  (4 bits, 0→1.0 else d/15, `docs/FORMATS.md:641`) is read by neither decoder, and the
  uniform scale is not clamped to [0.001, 65] (§2) — `instance_trs:274-276` and
  `p3d.py:490` use the raw value (max encodable 262.143). See G10.
- **Placement export honours starting state and carries properties verbatim.**
  `instance_objects` (`p3d_gltf.py:2471-2509`) finds `instanceobject` script objects and
  their `instanceposition` records; the map export places one composite copy per record
  (`:2713-2727`), choosing `starting_state(states, rec[11])` (`:2724`; `p3d.start_state`'s
  fixed list at `p3d.py:121-122`, `:474-479`) and stamping `mark_prop` (`:2726`).
  `mark_prop` (`:1591-1602`) writes `{"state": name}` when not first and
  `{"properties": {name: value}}` from `prop_properties` (`:728-737`: the prop's own
  `0x08020008` children, first-of-name wins, `name` left out, state's own properties left
  out). So today a placed tree's node *does* carry `view_distance: "Huge"` and
  `sway: "Normal"` — as text, inside `properties`, on the non-flattened export. Tests:
  `test_p3d_gltf.py:2409-2441` (including a `sway` property at `:2436-2441`).
- **No numeric view distance is computed anywhere** (G5). There is no word→metres table in
  the repo, no `viewDistance` extras on placed copies (contrast world geometry, below), and
  `wakeup_radius` likewise stays a verbatim string.
- **Far LOD parts of placed props are dropped** (G9). `composite()` keeps "only the
  full-detail ones: the low-detail stand-ins for far away are left out" (`:1608-1609`):
  `lod_parts` (`:750-754`) names are hidden (`:1615`, `:1633`). State selection (damaged
  looks) *is* honoured via part visibility (`:1617-1619`).
- **World geometry already has the pattern item 2 needs.** `draw_distance`
  (`p3d_gltf.py:2589-2600`) turns a Zone Package Entry into `{"near","far","fade","from"?}`
  extras; the export stamps it on the world-geometry top node and marks `near > 0` ones
  `hidden` (`:2689-2694`, reported at `:2705-2709`). Blender's `far_away()` honours
  hidden+near (`blender_export.py:2036-2038`). The portal viewer, by contrast, only drops
  statically-`hidden` nodes (`index.html:5436`) and never reads `drawDistance` at all —
  acceptable for stand-ins (hidden is a static approximation there) but it is the cautionary
  precedent for item 2: a *camera-dependent* limit cannot be baked as `hidden`.

### 2.3 The viewer today — no placed-prop distance test, fake lighting, no reflection

The viewer is the hand-written WebGL2 code in `portal/website_kit/index.html`:
`openViewer` (`:5338-5602`), shaders `VIEW_VS`/`VIEW_VS_MANY`/`VIEW_FS` (`:5284-5309`), and
`viewerBigScene` for >6000-draw scenes (`:5607-5711`, `VIEW_BIG` at `:5297`).

- **Node walk.** `walk()` (`:5432-5456`) recurses the glTF tree accumulating world matrices;
  a node with `extras.hidden` or `extras.effect` is skipped with its subtree (`:5436`); mesh
  primitives become draws with world matrix `m` and bounding-box centre `c` (`:5440-5451`);
  ocean draws are excluded from the fitted bounds (`:5445`) but still drawn. **Ancestor
  extras are not propagated** — each draw knows only its own mesh node's extras (and
  material extras at `:5414-5425`). Light nodes (no mesh) contribute nothing: the walk never
  looks at `extensions.KHR_lights_punctual` (grep: zero hits in `index.html`), and there is
  no `drawDistance`/`viewDistance`/`properties` handling (grep: zero hits).
- **Small-scene path draws everything.** `pass(blend)` (`:5529-5552`) draws every opaque
  then every see-through draw each frame; the only distance use is sorting see-through
  far-to-near (`:5536-5537`). No per-prop culling exists to correct.
- **Big-scene path culls by square, frustum and screen size — not by §2.** Draws are grouped
  into ground squares (28×28 grid over the scene box, `:5616`), sorted by (square, primitive)
  so one instanced call draws all copies of a prim (`:5617-5643`), with per-instance matrices
  in one instanced buffer (`:5627-5628`, `:5648-5652`). Per frame, a square is drawn if its
  centre is within `limit` — `cam.dist*1.2 + big.reach`, `reach` being the user-adjustable
  `[`/`]` zoom (`:5592`, `:5654-5662`) — and passes frustum tests (`:5663-5667`); a group is
  skipped if its bounding radius is under `0.004 × distance` (`SMALL`, `:5655`, `:5696`).
  Distance here is full 3D to the square centre (`:5660-5661`, centre y = mid-height,
  `:5644`) — not ground-plane, not per-model, no squared-limit-plus-900, and the "scale" is
  the user's reach key, not 1. This is a reasonable *performance* cull; it is not §2's test,
  and crucially the instancing groups all copies of a primitive across a whole square into
  one call (`:5688-5689`), so a per-instance game test cannot be added by skipping calls —
  see §4.3.
- **Lighting is fake and view-dependent.** `VIEW_VS` transforms normals into view space
  (`:5289`); `VIEW_FS` computes `l = 0.45 + 0.55 × abs(normalize(vNormal).z)` (`:5307`) —
  brightness from the angle between the normal and the *view* direction, with a fixed 0.45
  floor as "ambient". `uLit` is a per-material 0/1 (has NORMAL and not `KHR_materials_unlit`,
  `:5424`, `:5546`, `:5683`). No light colour, direction, position, falloff, kind, or
  per-object variation exists; the big path shares the same fragment shader (`:5610`).
  There is no time uniform (nothing animates between frames except the camera), so wind
  displacement is impossible today as well as unimplemented.
- **Fog/weather scene extras are ignored.** The exporter writes scene extras
  `{weather, hour?, fog?}` (`p3d_gltf.py:2623-2632`); the viewer clears to a fixed
  `(0.09, 0.09, 0.10)` (`index.html:5521`) and applies no fog. (Blender does show fog:
  `blender_export.py:1868-1902`.) This matters for item 4's "without fog" clause (§2.7).

### 2.4 Flattening drops exactly the extras items 2 and 4 need (city path)

- `flatten_nodes` (`p3d_gltf.py:3026-3095`) takes the node tree apart for the one-file city:
  holder nodes disappear and only the keys in `PASSED_DOWN` (`:2998` — `hidden`,
  `lowDetailHull`, `occluder`, `shadowDecal`, `ocean`, `drawDistance`, `worldGeometryKind`)
  are stamped onto descendants (`:3077-3083`). The portal's city view serves this flat file
  (`blender_export.py:1438-1456` `city_one_file(..., flat=True)`; server
  (`decomp_portal_server.py:4734-4744`)).
- Placed-prop `properties`/`state` live on the prop's top (holder) node (`mark_prop`,
  `:1591-1602`), so they do **not** survive flattening. Verified synthetically (§2.8): a
  holder with `{"properties": {"view_distance": "Huge", "sway": "Normal"}, "state": "idle"}`
  over a mesh node flattens to a bare mesh node — both extras gone. The existing flatten
  test even pins the dropping (`test_p3d_gltf.py:2797` puts `properties` on the area holder;
  `:2812` asserts the crate's extras without it).
- The sky's holder extras `{"sky", "weather", "followsCamera"}` (`sky_export`, `:2831`) are
  likewise not in `PASSED_DOWN`, so in the flat city the viewer cannot identify sky draws by
  extras at all. Per-light `lightGroupKind` *does* survive (it is stamped on the light node
  itself, `:1791`, and light nodes are kept whole, `:3078`), and `drawDistance` survives
  because it is in `PASSED_DOWN`. This asymmetry is G7.

### 2.5 Lights — export today

- **Parsing is complete for the known chunks.** `p3d.light` (`p3d.py:702-722`) merges the
  light's own fields — name, type (`LIGHT_TYPES`, `p3d.py:115`), colour, **attenuation**
  triple, enabled (`:508-513`) — with sub-chunks for direction, position, spot cone, casts
  shadows, decay range (+rotation) and illumination (`:875-877`). Decay shapes:
  `DECAY_SHAPES` (`p3d.py:116`). There is no field for §1's fall-off "property", and the
  sub-chunk numbering skips `0x13005` (`p3d.py:95-97` names 1,2,3,4,6,7,8) — see G13.
- **Groups, kinds, weather, daylight are honoured.** `file_lights` (`p3d_gltf.py:2292-2312`)
  reads lights, groups (`0x2380`) and kind records (`0x8800007`); `Builder.lights`
  (`:1733-1768`) nests them as `<file> lights > <group> > <light>` with
  `lightGroupKind`/`lightGroupRecord` extras (`:1751`), marks the non-chosen weather's
  daylight `dataOnly` (`:1752-1758`), and samples the daylight at an hour via LITE animations
  (`daylight`, `:2385-2442`). `Builder.light` (`:1770-1812`) emits a glTF
  `KHR_lights_punctual` light only for point/spot lights and for directional lights *without*
  a decay range (`:1800-1801`); local directionals, ambients, disabled and light-*taking*
  lights become empty nodes carrying their settings in extras (`:1783-1793`). Per-light
  extras include type, colour, enabled, castsShadows, illumination, hour, decayRange,
  spotCone, lightGroupKind — but **not the attenuation triple**, which is parsed and then
  dropped (G12). Intensities are fixed constants (`DIRECTIONAL_LUX`/`POINT_CANDELA`,
  `:122-128`, `:1803`) because the files store only colour; the comment there says so.
  Tests pin all of this behaviour (`test_p3d_gltf.py:1103-1180`, `:1223-1353`).
- **Kinds 3 and 4 are exported like kind 2, with no room/template semantics.** Indoor (kind 3)
  point lights are glTF lights everywhere in the scene; no room volume is parsed anywhere in
  `p3d.py`/`p3d_gltf.py` (the only "room" hits in `blender_export.py` are area-selection
  helpers for cutscenes, `:443-467`). Kind-4 templates (in `Common.p3d`) export, at most, as
  ordinary lamp nodes under their file's lights group if that file is a map main; the placed
  lamp/headlight *models* get no light node attached — the placing loop (`:2713-2727`)
  composites models only. Runtime template copies (§1) therefore cannot be gathered by any
  consumer today.
- **Building ambient** is, in practice, already excluded from *glTF* light output (it is an
  ambient-type light → empty node), and `daylight()` still updates its colour/direction like
  the other three daylight lights. Nothing tags it for exclusion; a viewer implementing §1
  from extras must special-case it by name (G12/Q12) or the exporter must tag it.
- **Blender** needs no light code of its own: the glTF importer creates the
  `KHR_lights_punctual` lights (point/spot/city-wide directional), and the world colour is
  set from the fog colour when fog is shown (`blender_export.py:1874-1893`). Local
  directionals and ambients stay empty objects there too — a deliberate, documented
  limitation (`docs/FORMATS.md:1055-1060`; SPEC-001 Q&A "Local directional lights as empty
  nodes? Yes"). Item 3 is explicitly "in the viewer", so this is context, not a gap.

### 2.6 The sea today — baked tint stand-in, drawn as an ordinary surface

- `Builder.sea` (`p3d_gltf.py:2015-2073`) builds one flat mesh at height 0 (1000 m tiles,
  `OCEAN_MARGIN` past the scene box, `:2023-2039`) whose material is unlit and see-through at
  `ReflectionAlphaScale` 0.98 (`:2049-2056`); its colour is the reflection tint
  (`ReflectionRed/Green/BlueScale`) times the sky colour at the export's hour/weather
  (`sky_colour`, `:2040-2042`, `:1972-1994`), baked over the detail picture (`sea_picture`,
  `:2047`). Node extras carry the full ocean template settings (`:2064-2068`, from the
  `OCEAN` dict `:155-162` — including `ReflectionTextureName: "skyTexture"`, the scales,
  foam and wave parameters, and ocean-only `WindDirectionMean/Variance`, which must not be
  confused with the placed-prop global wind). Tests: `test_p3d_gltf.py:1921-2013`.
- **No reflection pass exists anywhere** (G14): no render target, no mirrored matrix, no
  sky/trees-only pass in the exporter, Blender script, or viewer. In the viewer the sea is
  just another blended, unlit draw (`index.html:5440-5451`, `:5538-5551`); the only special
  handling is excluding it from the fitted bounds (`:5445`). Blender merely groups the sea
  object under "Sea" (`blender_export.py:2169-2170`). Because the viewer *does* draw water,
  §7 item 4's condition is satisfied and the pass is owed (§4.5) — with the tagging and fog
  prerequisites of G15.

### 2.7 Wind — nothing in the export/viewer chain

- Grep evidence: `sway|wind` in `p3d_gltf.py` returns one hit, a comment about windscreens
  (`:1286`); in `blender_export.py` only "window" hits; in `index.html` no sway, no wind, no
  time uniform in the viewer shaders (`:5284-5309`). The only wind-adjacent data carried
  today is (a) the verbatim `sway` *word* inside placed props' `extras.properties`
  (§2.2 — lost on the flat city path, §2.4), and (b) the ocean template's wave-wind numbers
  in the sea extras (`p3d_gltf.py:160-161`), which are the sea's, not the trees'.
- The renderer's **global** wind source is unread: `fog.py` extracts only the nine `Fog*`
  properties from `EnvironmentObject`s (`fog.py:47-48`, applied at `:111-117`), although
  SPEC-001 §5 lists `WindStrength` among the ~50 look properties those same objects set
  (`SPEC-001:301-302`). No direction property is named anywhere in the repo. See G8/Q2.

### 2.8 Empirical confirmation (synthetic, run outside the repo)

1. **Name-key64 divergence.** Current code vs the matched function's semantics (§2.1):
   `"\x80"` → current `0x80`, game `0xFFFFFFFFFFFFFFA0`; `"\xe9"` → current `0xe9`, game
   `0x9`; `"abc"` → both `0x612fa1d7e0`. ASCII unchanged, as expected.
2. **Flatten drops placed-prop extras.** `G.flatten_nodes` on
   `treeA(holder: properties+state) → m(mesh)` returns one node `[{"name": "m", "mesh": 0}]`
   — `properties` and `state` both gone (cf. `PASSED_DOWN`, `p3d_gltf.py:2998`).
3. `pytest` is not installed in the default Python on this machine
   (`python -m pytest` → "No module named pytest"), so the existing test files could not be
   executed here; the synthetic runs above exercised the same functions directly. The
   implementer should run `python -m pytest portal/tests -q` and
   `python portal/scripts/check_repo.py` per `AGENTS.md`.

### 2.9 What is already correct (do not regress)

- `name_key` (§5) incl. signed bytes and start chaining; `Library.find` by key; sampler
  group-by-key; `rcf.name_hash` as the separate archive algorithm.
- Instance record precision (cm heights, 2° steps, ×1000/×20 scales), starting-state
  selection, damaged-state part visibility.
- Prop properties verbatim on non-flat exports (SPEC-003 item 8; tests `:2409-2441`).
- World-geometry `drawDistance` extras + far-stand-in `hidden`, honoured by Blender.
- Light groups/kinds, one-weather daylight with `dataOnly`, hour sampling of LITE daylight,
  local-directional/ambient as data-carrying empty nodes; `join_glbs` light-index remapping
  (`p3d_gltf.py:3221-3251`).
- Baked sea tint (tint × sky colour at the hour) and the full ocean settings in extras.
- Viewer: static `hidden` skipping, ocean excluded from fit bounds, big-scene frustum +
  screen-size culling and the manual `[`/`]` reach — all worth keeping alongside §2's test,
  not replaced by it.

---

## 3. Gap list

| # | Gap | Primary evidence |
|---|-----|------------------|
| G1 | **(item 1)** `p3d.name_key64` diverges from the matched 64-bit game function for every byte ≥ 0x80 (no signed-byte fold, no sign extension), and lacks the function's `start` parameter. Affects `media.sound_id` for non-ASCII paths only. | `p3d.py:196-206` vs matched `sub_00243F40` (`reconstructed_src/Original_Binary_Order_Xbox.cpp:345537-345557`); consumer `media.py:313`; empirical §2.8.1 |
| G2 | **(item 1)** Empty-name key disagrees between lanes: `torque_names.name_key("") == 0x80000000`, `p3d.name_key("", 0) == 0` (§5/matched C++). Pinned by test, justified by no recorded evidence. | `torque_names.py:36` vs `p3d.py:183-184`; `test_p3d.py:480` |
| G3 | **(item 1)** The folded key is implemented twice (`hash_names._step` duplicates `p3d.name_key`); agreement tested only on ASCII. The case-sensitive variant the duplicate exists for has no `p3d.py` home. | `hash_names.py:49-66`; `test_hash_names.py:10-18` |
| G4 | **(item 1)** §7.1's "wherever the tools match objects by name" is incomplete: exporter light/zone/state lookups still match by `.lower()` (both sides), which diverges from the blind-fold key on fold-equivalent names. | `p3d_gltf.py:747`, `:2303`, `:2311`, `:2414`, `:2573` (cf. correct `:850`, `:858`) |
| G5 | **(item 2)** No numeric view distance exists anywhere: the file value is a word (`Huge`…), the exporter carries it only as text inside `properties`, and there is no word→metres table — so neither the §2 squared test nor the viewer's culling can be computed. Wakeup radius likewise text-only. | `SPEC-003:60`; `p3d_gltf.py:728-737`, `:1598-1600` (no mapping); contrast `draw_distance` `:2589-2600` |
| G6 | **(item 2)** Viewer culling is not §2: small path draws all; big path uses 3D square-centre distance vs user reach + frustum + screen-size `SMALL`. No ground-plane test, no per-model limit, no `+900` squared margin, scale ≠ 1. Instanced groups (per square+prim) also block naive per-instance skipping. | `index.html:5538-5560`, `:5655-5662`, `:5696`, `:5592` |
| G7 | **(items 2, 4)** `flatten_nodes` drops placed-prop `properties`/`state` and sky extras on the one-file city the viewer loads: `PASSED_DOWN` lacks them. Even the existing word values never reach the city viewer. | `p3d_gltf.py:2998`, `:3077-3083`; `blender_export.py:1454`; empirical §2.8.2 |
| G8 | **(item 2)** Wind/sway absent end-to-end (G8a), and the spec's sway source conflicts with the files (G8b): §2/§7.2 expect a 0–5 "template flags" number→strength table; the files carry a `sway` *word* (`Small/Normal/Extreme`) with no mapping in the repo, and the global wind (direction + second setting) is parsed nowhere (`fog.py` takes only `Fog*`). Files win → spec correction owed. | `SPEC-006:74-76`, `:160` vs `SPEC-003:58`; `fog.py:47-48`; grep §2.7 |
| G9 | **(item 2)** Placed-prop LOD parts are dropped in export (`composite()` full-detail only), so distance bands (§2, up to 3 levels) cannot be honoured by any consumer; only the full-detail look ships. | `p3d_gltf.py:1608-1609`, `:1615`, `:1633`; `lod_parts` `:750-754` |
| G10 | **(item 2, minor)** Packed-value losses: tint `rec[10]` (d/15) read by neither decoder; uniform scale not clamped to [0.001, 65]. | `p3d_gltf.py:258-279` (no `rec[10]`, clamp `:274-276` absent); `p3d.py:482-494`; cf. `docs/FORMATS.md:640-647` |
| G11 | **(item 3)** Viewer ignores glTF lights entirely: no gather within 50, no kind/falloff rules, no ≤4+ambient reduction, no hardware attenuation/range rule. Lighting is the fixed view-space fake (`0.45 + 0.55·|n.z|`), identical for day lamps and night signs. | `index.html:5284-5309` (esp. `:5307`), `:5432-5456`; zero `KHR_lights_punctual` hits |
| G12 | **(item 3)** Export-side data gaps for a §1 viewer: attenuation triple parsed then dropped from extras; local directionals/ambients are empty nodes (by design for glTF, but the viewer must read extras — it reads nothing); kind-3 indoor lights ungated (no room source exists in the tools); kind-4 templates never attached to placed lamp/headlight props; building ambient untagged. | `p3d.py:513` vs `p3d_gltf.py:1783-1793`, `:1800-1806`, `:2713-2727` |
| G13 | **(item 3)** §1's fall-off gather rule is not implementable as written: the "property of the light" for types 0/2 is unnamed and absent from `p3d.light`; type numbers coincide with decay shapes, but SPEC-001 says ellipsoids are handled as boxes (not left out) and only decay lights are considered within ~50 m. Spec-vs-spec/file conflict; files/examiner must settle it (§6 Q3). | `SPEC-006:36-37` vs `SPEC-001:56-65`; `p3d.py:702-722`, `:116` |
| G14 | **(item 4)** No reflection pass anywhere: the sea is a baked unlit tint plane in the exporter, an ordinary blended draw in the viewer, and a grouped object in Blender. No mirror matrix, no render target, no sky/list-72-only pass (§3). The viewer draws water, so item 4's condition triggers. | `p3d_gltf.py:2015-2073`; `index.html:5445`, `:5538-5551`; `blender_export.py:2169-2170` |
| G15 | **(item 4)** Prerequisites missing in the viewer chain: sky draws and list-72 (tree) draws are not identifiable in the flat city (G7; no tree tag exists at all), and the viewer implements no fog, so §3's "without fog" passes cannot be distinguished from fogged ones. | `p3d_gltf.py:2831` + `:2998`; `index.html:5521`; no fog uniforms in `:5284-5309` |

Count: **15 gaps** (G1–G4 item 1 residuals; G5–G10 item 2; G11–G13 item 3; G14–G15 item 4;
G7 serves items 2 and 4). Bumping `EXPORT_VERSION` (`p3d_gltf.py:107`, currently 13; consumed
at `blender_export.py:1464` and pinned at `test_p3d_gltf.py:2563`) and raising
`ONE_FILE_MADE` (`blender_export.py:1434`) are part of the fix checklist, not gaps.

---

## 4. Implementer plan

Keep each step small and separately testable, in the order: §4.0 scans → item 1 residuals →
item 2 exporter extras → item 2 flatten → item 3 exporter data → viewer lights → viewer
placed-prop culling → reflection. (Viewer culling before reflection, because the reflection
pass reuses the same per-draw visibility test.) One PR per HELP_WANTED bullet is the repo
habit; §4.7 lists what to leave out of the first PR.

### 4.0 Step zero: scan the user's own files before choosing tables (G5, G8, G10, G13)

Following the pattern of SPEC-006's own Q&A, scan the PC files with `p3d.py`/`p3d_gltf.py`
helpers and record the answers in the spec's "Questions from the implementer" in the same PR:

1. **Placed-prop properties × placed models.** For every `instanceobject` model name that
   resolves to a state prop: which of `view_distance`, `visibility`, `sway`, `wakeup_radius`
   does it carry, with what values? (SPEC-003 counted over all 1,009 props; the placed subset
   is what item 2 needs, and it settles Q1 — which word governs the manager's distance.)
2. **Word→metres evidence.** The repo contains no table. Look for one in the only places it
   could be: prop property values that are numeric in some files, the Xbox/PC constants near
   the manager scan (`sub_0008E8F0`'s squared distances), or published research *in the repo*.
   If none exists, the examiner must supply it (Q1) — do not invent distances.
3. **Sway.** Confirm the file values are only the three words, and look for any numeric sway
   in script templates (`instanceobject` classes/templates in `.cso` script objects) that
   could be §2's "template's flags" 0–5. Also list the `EnvironmentObject` slot names beyond
   `Fog*` in `graphanims.cso`/`island_envobjects.cso` (candidate global-wind slots and their
   value ranges) — `fog.py`'s `_objects` walk already reaches them; only the `FOG` filter
   (`fog.py:47-48`) discards them.
4. **Lights.** Cross-tabulate kind (0–4) × decay shape × type × enabled/illumination for the
   city's lights, and list every light sub-chunk id actually present (is there a `0x13005`?
   does any light carry a sub-chunk `p3d.light` ignores?). This is the evidence for Q3.
5. **Packed records.** Distribution of `rec[10]` (tint) and of uniform-scale bits over all
   placements: does any file exceed 65 (clamp observable) or use tint ≠ 0?

### 4.1 Item 1 residuals (G1–G4)

- **`name_key64` (G1).** Mirror `name_key`'s signed conversion in `p3d.py:196-206`:
  convert each byte to signed before the `< 0x61` test, add 0x20 in signed space, XOR as
  unsigned 64-bit. Add the game's `start` parameter as `start: int = 0` (back-compatible;
  `media.sound_id` keeps calling with none). Sketch:

  ```python
  def name_key64(text: str, start: int = 0) -> int:
      h = start & 0xFFFFFFFFFFFFFFFF
      for c in text.encode("latin-1", "replace"):
          h = (h * 65599) & 0xFFFFFFFFFFFFFFFF
          if c >= 0x80:
              c -= 0x100            # signed byte, as in name_key
          if c < 0x61:
              c += 0x20
          h ^= c & 0xFFFFFFFFFFFFFFFF
      return h
  ```

  ASCII behaviour is unchanged (the `c < 0x61` branch and values are identical below 0x80),
  so the pinned sound ids in `test_text_and_sound_names.py:12-15` must still pass; add the
  ≥0x80 vectors from §2.8.1.
- **Empty-name divergence (G2).** Decide on evidence (Q7): scan the user's compiled scripts'
  string tables for the stx encodings of 0 (`stxaaaaaaaa`) and of 0x80000000
  (`stxaaaaaaai`) in identifier positions. If no script evidence supports 0x80000000,
  make `torque_names.name_key` delegate unconditionally (`return p3d.name_key(name)` after
  the `stx`/`ste` cases) and update the pinning test (`test_p3d.py:480`) plus any
  `test_torque_script.py` expectations that depended on it. If evidence does support it,
  keep the special case but document *why* in `torque_names.py:36` with the file evidence —
  either way the silent divergence should not survive undocumented.
- **One home for the fold (G3).** Either (preferred) add the case-sensitive sibling to
  `p3d.py` — e.g. `name_key_case_sensitive(text, start=0)` implementing the matched
  `sub_00243FF0` semantics (same loop, no +0x20) — and rewrite `hash_names.key` as a thin
  wrapper (`fold=True` → `p3d.name_key`, preserving `H.key`'s API and its
  empty-returns-`start` behaviour at `hash_names.py:51`), or keep `_step` in `hash_names`
  but delegate its fold=True case. Add a ≥0x80 sample to `test_hash_names.py:10-12` so the
  two implementations can never drift apart again silently.
- **`lower()` → key, surgically (G4).** Migrate only the first-party *chunk-name* lookups
  listed in §2.1 (`file_lights` dicts, group↔record and group↔light resolution,
  `daylight()` tables, zone-entry lookup, `starting_state`): key both the stored name and
  the lookup by `p3d.name_key`, preserving first-wins/`setdefault` semantics and the
  returned display names. Leave path/stem/suffix matching (`p3d_gltf.py:886-895`, `:2539`,
  `:2861-2873`, `fog.py:216-221`) and the picture cache (`:854` — texture file names are
  file-system names, matched as authored; migrate only if the scan shows case/fold-variant
  texture names) on `lower()`. Edge case to pin in a test: an empty name keys to 0
  (`name_key("")`), matching `Library.named`'s existing behaviour (`:850`) — first entry
  with an empty name wins, as today.
- **Docs.** Correct the FORMATS.md name-key paragraph (`:1507-1510`) to the §5 blind fold
  with the signed-byte rule, in the same PR.

### 4.2 Item 2 — exporter: numeric extras on placed copies (G5, G7, G10)

In `p3d_gltf.py`, beside `mark_prop` (`:1591-1602`):

- Add a small pure helper, e.g. `prop_view_distance(props: Dict[str, str]) -> Optional[float]`
  and `prop_sway(props) -> Optional[str/float]`, backed by tables that §4.0/Q1/Q2 supply.
  Until the tables exist, emit only what the files prove: keep `properties` verbatim
  (back-compat) and add the numeric keys only when the property is present *and* recognised:
  unknown words → no key (viewer treats missing as "always drawn", §4.3), never a guessed
  number. Suggested extras shape, following the existing camelCase/`drawDistance` precedent
  (`:2589-2600`, `:2690-2691`):

  ```python
  # on the placed copy's top node, from its prop's own properties:
  {"viewDistance": 250.0,          # metres, from view_distance (or visibility, per Q1)
   "sway": "Normal",              # the file's word, preserved
   "swayStrength": 1.0}           # only when Q2's mapping is confirmed
  ```

  `wakeupRadius` (float-parsed `wakeup_radius`) is cheap to add beside them for completeness,
  but nothing consumes it in items 2–4; add it only if the viewer work below wants a wake
  hint, else leave it in `properties` (decision recorded, §4.7).
- Stamp these in the placing loop (`:2713-2727`) via `mark_prop` (extend it) so both placed
  copies and a prop opened alone (`:2766`) carry them; per-copy cost is one small dict —
  the state-prop lookup is already cached (`properties_of`, `:1532-1539`).
- **Flatten (G7):** add the new compact keys (`viewDistance`, and `sway`/`swayStrength` if
  emitted) to `PASSED_DOWN` (`:2998`) so descendants inherit them in the flat city. Do
  **not** add the whole `properties` dict — it would be duplicated onto every mesh node of
  every copy in a 47k-placement city. (`state` staying non-flat-only is acceptable: the
  viewer does not need it; Blender per-area files keep it.)
- **Tint/clamp (G10), only as far as §4.0 proves:** if tint occurs in files, record it as
  extras `{"tint": d/15}` on the placed copy when `d != 0` (glTF has no per-node colour;
  the viewer can multiply `uBase` by it per draw — §4.3), reading `rec[10]` in the placing
  loop (`:2723-2726`) without changing `instance_trs`'s signature. Apply the uniform-scale
  clamp in `instance_trs` (`:274-276`) and `p3d._property_value` (`p3d.py:490`) only if
  §4.0 finds values that need it or the examiner confirms the clamp; a clamp that no file
  exercises is untestable and should not ship on spec faith alone.
- Bump `EXPORT_VERSION` 13 → 14 with a comment (`:107-114`); update the pin
  (`test_p3d_gltf.py:2563`). Cached city/area exports regenerate via `city_current`
  (`blender_export.py:1464`).

### 4.3 Item 2 — viewer: the §2 test per placed copy (G6), wind data (G8)

In `portal/website_kit/index.html`, `openViewer`:

- **Propagate ancestor extras in `walk()`** (`:5432-5456`): carry an inherited-extras
  parameter (like the world matrix) so a draw records `viewDistance` (and `tint`,
  `sway*`, `sky`, tree tag) from the nearest ancestor that sets it — in hierarchical files
  that is the prop top node; in the flat city it is the mesh node's own extras (§4.2).
  Record the placement **origin** (the prop top node's world translation, matrix elements
  12–14) separately from the mesh centre `c` (`:5443`): §2 tests the prop's position, and
  a tall tree's centre is the wrong point. For draws without a placed ancestor, origin =
  centre (test not applied — no `viewDistance`).
- **Small path:** in `pass()` (`:5538-5551`), skip a draw (both passes) when
  `dx² + dz² >= view² + 900` with `dx/dz` from `eye` (already computed, `:5510`) to the
  origin, `view = d.viewDistance × 1` (scale 1 per §7.2), missing → Infinity. Cache the
  multiplier as a named const (`PROP_SCALE = 1`) so a future budget implementation has one
  place to read. Tint, if §4.2 emits it: multiply `uBase` per draw (`:5544`).
- **Big path:** groups are per-(square, prim) instanced calls (`:5626-5643`), so per-instance
  culling needs either (preferred) an instanced `aView` float attribute + `uEye` uniform in
  `VIEW_VS_MANY` collapsing beyond-limit instances to a degenerate position — exact, keeps
  one call per group, costs vertex processing only — or (cheaper, approximate) a
  conservative per-group skip: skip only when the *minimum* ground distance from the eye to
  the group's square rectangle satisfies `min² >= maxViewInGroup² + 900` (never wrongly
  culls, but trees in a square with one far-reaching model stay). Recommend the shader
  attribute as the main path (the VAO/buffer plumbing at `:5648-5652` already adds an
  instanced attribute; `aModel` at `:5611` is the model to copy), with the conservative
  group skip as an optional pre-filter. Keep the existing frustum/`SMALL`/reach behaviour
  as *additional* simplifications; document that reach (`[ ]`) is a viewer perf knob, not
  the game's scale.
- **Wind (G8):** §7.2's deliverable is the sway value in the exporter's extras (§4.2); the
  viewer need not displace vertices in the same PR. If it does animate, it needs what the
  spec does not give (Q2: displacement formula/phase, global direction + second setting),
  so: parse `WindStrength` (+ any direction slot §4.0 finds) in `fog.py` alongside the
  `Fog*` extraction (`fog.py:47-48`, `:111-117`) and put the blended result in the scene
  extras next to `fog` (`p3d_gltf.py:2623-2632`); viewer sway motion is a follow-up gated
  on Q2. Do not use the ocean template's `WindDirectionMean` (`p3d_gltf.py:161`) for trees.

### 4.4 Item 3 — lights: exporter data, then viewer gather+reduce (G11–G13)

Exporter (small, do first):

- `Builder.light` (`p3d_gltf.py:1783-1793`): add `"attenuation": [c, l, q]` from
  `info["attenuation"]` (`p3d.py:513`) to extras — one line, and the only parsed light
  datum currently dropped. (`decayRange.shape` already gives the decay-shape string the
  viewer needs for the fall-off rules.)
- Tag building ambient for exclusion: in `Builder.light`, when `kind in DAYLIGHT_KINDS`
  (`:116`) and the light name is one of the two building-ambient shapes (§1), set
  `extras["buildingAmbient"] = True`. Name-based, but the names are the game's own file
  text and there are exactly two per LOD file; flag the fragility in Q12.

Viewer (`openViewer`/`viewerBigScene`, `index.html`):

- **Collect lights in `walk()`:** a node with `extras.lightType` (empty-node lights) or a
  `KHR_lights_punctual` extension (glTF lights) contributes a light record: world position
  (node translation transformed — lights hang under group holders, so accumulate the world
  matrix as for meshes), world direction for directional/spot (rotate (0,0,−1) by the world
  rotation), type, colour (prefer the glTF table entry when present — it already mirrors
  the file colour, `p3d_gltf.py:1780`; else `extras.color`), enabled, illumination,
  decayRange, spotCone, `lightGroupKind` (per-light extras; group extras do not survive
  flattening, §2.4), `dataOnly`, `buildingAmbient`. Filter out at collection time:
  `dataOnly` (the other weather), disabled, illumination ≠ "adds light".
- **Gather(point)** as a pure function (testable, §5), implementing §1 with Q3's answer
  encoded in one place:

  ```js
  gather(p) = // p: world point (the object's origin)
    kind2:  falloff rule (per Q3) + ground-or-3D 50 test as the answer states
    kind4:  copies within 50          // none until exporter attaches templates (Q6) → empty
    kind0/1: the chosen weather's group (dataOnly already filtered), minus buildingAmbient
    kind3:  NOT gathered here (rooms, §1) → fallback per Q4 (recommend: same 50 test,
            documented deviation, since no room volumes exist in the tools)
  ```

  Decay weight at a point (for scoring and intensity): implement SPEC-001's rule
  (`SPEC-001:56-58`): full weight inside the inner size, smooth fade to the outer size,
  sphere uses its first size, box rotated by the decay rotation, ellipsoid as box. This is
  also the only sensible score for the reduction below.
- **Reduce(gathered, point) → {ambient, dirs[≤4]}:** ambient lights (type ambient, from the
  daylight group) sum into the ambient colour (Q5 — confirm sum vs. daylight-only);
  point/spot/directional candidates score by `luminance(colour) × decayWeight(point)`
  (directional-without-decay score = luminance), take the best four, and convert each to a
  direction-only light as §1's hardware paragraph describes: direction = light→point
  direction for point/spot (from the object's position toward the light), light's own
  direction for directional; intensity folded how Q5 decides (recommend: colour ×
  decayWeight, attenuation ignored beyond the files' uniform (1,0,0) — but record the
  choice). Cache by rounded position (e.g. 10 m grid key) honouring §1's "cached by
  position" — in the viewer this is a `Map`, cleared never (scene-static lights).
- **Shader wiring.** Small path: per draw, set uniforms `uAmbient` (vec3) and
  `uLightDir[4]`/`uLightColor[4]` (light dirs transformed to view space on the CPU, since
  `VIEW_VS` works in view space, `:5289` — or pass a world-normal varying instead; pick one
  and keep `VIEW_VS_MANY` consistent). Fragment: `diffuse = ambient + Σ color·max(dot(n,dir),0)`,
  multiplied as today (`c.rgb × mix(1, diffuse, uLit)`), unlit materials untouched. Big
  path: per-instance uniforms are impossible inside one instanced call — compute the reduced
  set **per square** (gather/reduce at the square centre, cached by square) and pass it as
  uniforms per group call inside `big.draw`'s `one()` (`:5677-5691`, which already sets
  per-group uniforms), or as instanced attributes if per-instance fidelity is wanted.
  Square-uniform lighting is the direct analogue of the game's position cache and is the
  recommended first step; document the approximation (a lamp lights its whole square).
- **Fallback:** if the scene has no lights at all (model files), keep today's fake formula
  exactly (`:5307`) behind the same `uLit` mix, so existing model views do not go black or
  change. Decide as part of Q5 whether "has extras lights but none gathered" means black
  ambient-only or the fake — recommend ambient-only *when lights were collected*, fake only
  when none exist.

### 4.5 Item 4 — reflection in the viewer (G14, G15)

Prerequisites (exporter, tiny): make sky and tree draws identifiable after flattening —
add `"sky"` to `PASSED_DOWN` (`p3d_gltf.py:2998`; the value is already stamped on the sky
holder, `:2831`, and `Builder.sky` already walks the sky's nodes, `:1957-1959`, if stamping
mesh nodes is preferred), and tag placed copies that belong to list 72. The membership
criterion is Q10's — the working proxy until then is "placed copy whose prop carries a
`sway` property" (trees/bushes, SPEC-003:58), stamped as a compact passed-down key by the
§4.2 extras work. Fog: the viewer has none (G15); "without fog" then needs no code — but
say so in the PR, and if fog is added to the viewer later, the reflection passes below must
be the fog-off ones.

Viewer pass (small path first, then big):

1. Detect water: any draw whose node/material extras say `ocean` (today only bounds
   exclusion at `:5445` reads it). No ocean → allocate nothing, draw exactly as today.
2. Allocate the reflection target once per scene (half the canvas size is plenty; make it a
   named const), as an FBO + texture, torn down with the existing context-loss path
   (`:5713-5725`).
3. Per frame, before the main passes: render *only* sky-tagged draws and tree-tagged draws
   into the target with the mirrored camera — flip the eye's y (`eye[1] = -eye[1]`, water is
   y=0 in glTF space as exported, `p3d_gltf.py:2064`) and, equivalently, an extra mirror
   matrix in front of each piece's own (§3's "optional extra matrix"), with face culling
   flipped for the mirror. Apply the same §4.3 ground-plane test with the mirrored eye
   (ground test is y-invariant). Skip entirely when the eye is below the water (game draws
   underwater lists instead, SPEC-005 §3.3 steps 8/16 — out of scope).
4. Main pass: the ocean draw samples the reflection texture with projected coordinates
   (mirrored proj×view×worldPosition, perspective divide, bias to 0..1) in place of the
   baked sky-colour base, tinted by the template's reflection scales (already in the ocean
   extras, `p3d_gltf.py:2064-2068`), composited with the detail picture as the sea material
   already does today (`sea_picture` mixing, `:2047`) — the exact compositing order is Q10;
   keep the baked material as the fallback when no sky/tree draws were tagged. This needs a
   dedicated ocean branch in the shader/uniform plumbing (`pass()`, `:5538-5551`), not a
   material tweak, because the sea's texture is a made texture (`:2047-2048`), not a
   sampled render.
5. Big path: reuse `big.draw` (`:5656-5709`) with mirrored proj/view and a predicate that
   only draws tree-tagged groups (prims need the tag recorded when squares/groups are built,
   `:5617-5643`; sky draws in the big path are ordinary draws from `walk()` and can be
   rendered with the small-path loop into the same target). If that proves too invasive for
   the first PR, land reflection for the small path and say so — but note the whole-city
   view (where water is actually visible) always takes the big path (`VIEW_BIG`, `:5297`),
   so reflection that only works on single areas misses item 4's point. Budget for the big
   path from the start.

Blender: no change (§7.4 says "if the viewer draws water"). The baked sea remains Blender's
reflection stand-in; note it in the PR description.

### 4.6 Versioning and docs checklist

- `EXPORT_VERSION` 13 → 14 (`p3d_gltf.py:107-114`) with a comment naming each change;
  update the pin at `test_p3d_gltf.py:2563` (`>=` forms at `:2398`, `:2448` need no change).
- `ONE_FILE_MADE` (`blender_export.py:1434`) — raise when the flat file's *contents* change
  shape (new passed-down keys), so old one-file cities regenerate.
- FORMATS.md: name-key paragraph (§4.1); placed-prop extras (`viewDistance` etc.) beside the
  existing `drawDistance` description (`:618-629` area); light extras (`attenuation`,
  `buildingAmbient`) in the lights export paragraph (`:1055-1060`); the sea/reflection note.
- SPEC-006 itself: answer §6's questions in its "Questions from the implementer" (the
  §4.0 scans), and correct §2's wind paragraph and §1's fall-off rule if the files/examiner
  settle them differently (§6 Q2/Q3) — files win, spec fixed in the same PR
  (`docs/AGENTS.md:91-93`).

### 4.7 Out of scope for items 2–4 (first PR)

The 20-unit/350 rescan cadence, waking to full state props, attract-point distances
(1,600/62,500), the 894/103 limits, the frame-time budget (§3 — scale pinned at 1), LOD-band
switching in the viewer (export LOD parts only if Q9 is answered cheaply; otherwise G9 stays
documented), vertex wind displacement (needs Q2's formula), room-exact kind-3 gating (needs
Q4), kind-4 template instantiation for car headlights (runtime objects with no file
placement), and any Blender-side reflection. Each is a §2/§3 behaviour the *game* has, not
something §7 items 2–4 ask the exporter/viewer to reproduce.

---

## 5. Test cases (existing style)

Style references: synthetic chunk builders and `read_glb`/`node_named` helpers in
`portal/tests/test_p3d_gltf.py` (`:17-44`, `record` at `:90-91`, `area` at `:252`,
`prop_property` at `:854`, light builders `sub`/`light`/`lit_area` at `:1062-1090`,
`door_prop(props=…)` at `:2264-2273`); name-key tests at `test_p3d.py:461-481`,
`test_hash_names.py:10-18`, `test_text_and_sound_names.py:10-18`; flatten test at
`test_p3d_gltf.py:2794-2821`; sea tests at `:1921-2013`. The viewer JS has no unit harness:
`portal/tests/test_frontend_e2e.py` drives it in headless Chrome (playwright, skipped when
unavailable). For the pure viewer functions below, expose them deliberately (e.g. a small
`window.SFVIEW = {…}` object in `index.html`) so the e2e harness can assert them with
`page.evaluate` — that is new test infrastructure, and worth saying so in the PR.

Proposed tests:

**Item 1 (Python).**

1. `test_name_key64_takes_signed_bytes` (in `test_text_and_sound_names.py`, beside `:18`):
   `name_key64("\xe9") == 9`, `name_key64("\x80") == 0xFFFFFFFFFFFFFFA0`,
   `name_key64("abc", start)` chaining if `start` is added; existing ASCII sound ids
   (`:12-15`) unchanged.
2. Empty-name decision (wherever §4.1 lands it): `torque_names.name_key("")` equals the
   evidence-backed value, and `test_p3d.py:480` updated to match — one assertion, both lanes.
3. `test_hash_names.py`: add a ≥0x80 sample to `test_folded_key_is_the_games` (`:10-12`) and,
   if the sibling moves to `p3d.py`, a case-sensitive vector (`"Abc"` ≠ `"abc"`, `"%i"` case
   at `:18` preserved).

**Item 2 (Python exporter).**

4. `test_placed_props_carry_a_numeric_view_distance` (beside `:2409`, using
   `door_prop(props=[("view_distance", "Huge"), ("sway", "Normal"), ("wakeup_radius", "12.5")])`):
   placed copies' extras carry the numeric `viewDistance` from the §4.0 table and the
   verbatim `properties`; a prop without the property carries neither key; unknown word →
   no key, no crash. (Encode the table §4.0 produces; if Q1 is unanswered, this test is the
   reason to wait.)
5. `test_flatten_passes_a_placed_props_view_distance` (extend `:2794`): holder with
   `viewDistance` → mesh descendant keeps it; `properties` still *not* passed down (pins the
   size decision in §4.2).
6. `test_instance_record_tint_and_scale_clamp` (only if §4.0 confirms them): `record(...)`
   with `rec[10]=8` → tint extras 8/15 on the placed copy; uniform bits for 100 → scale 65.

**Item 3 (Python exporter).**

7. `test_light_extras_carry_the_attenuation` (extend `:1103`, builders at `:1062-1090` — the
   `light()` helper may need an `attenuation` argument): `lamp_a` extras include
   `[1.0, 0.0, 0.0]`.
8. `test_the_building_ambient_light_is_tagged` (beside the weather tests `:1333-1353`): a
   kind-0 group containing `MiamiBuildingAmbientShape` → that light's extras carry
   `buildingAmbient: true`; the sun's do not.

**Items 2–4 (viewer JS, via the §5 preamble's exposed pure functions + e2e).**

9. `groundPass` (the §2 test): point at ground distance² exactly `view²+900` boundary
   (strict `<` per §2's "below"), a prop directly above/below the eye (ground distance 0 at
   any height → visible), missing `viewDistance` → visible. Encodes G6's fix at unit level.
10. `gatherLights`/`reduceLights`: kind-2 sphere light at 60 m excluded / at 40 m included;
    the Q3-decided falloff cases (one test per type 0/1/2/3 as answered); `dataOnly`,
    disabled and light-taking lights excluded; building-ambient excluded; result capped at
    4 directionals + ambient, with the nearest/brightest survivor asserted; empty scene →
    `null` (fake-lighting fallback preserved).
11. Reflection smoke (e2e, `test_frontend_e2e.py` style): synthetic GLB with an ocean node +
   sky-tagged + tree-tagged draws → reflection target created and ocean draw samples it
   (assert via the exposed state, not pixels); same GLB without ocean → no target, scene
   drawn as before; eye below y=0 → reflection skipped.

Parser/exporter tests already exist and should not need changes except the version pin
(`test_p3d_gltf.py:2563`): name key (`test_p3d.py:461-481`), instance records (`:94-114`),
prop properties verbatim (`:2409-2441`), lights/weather/daylight (`:1103-1353`), sea
(`:1921-2013`), flatten shape (`:2794-2821`).

---

## 6. Open questions for the spec's "Questions from the implementer"

In the style of SPEC-006 §7's existing Q&A. Each blocks or shapes a specific decision above;
the §4.0 scans answer Q1–Q3/Q11 empirically where files can.

1. **View-distance table.** `view_distance` in the files is a word (`Small/Medium/Big/Large/Huge`,
   73 props) and `visibility` is a six-word scale on 454 props (SPEC-003 §1.1). Which property
   does the placed-prop manager's §2 test use, and what is the word→metres table? Is the same
   table used for both words where they overlap (`Small…Huge`)? Without this, item 2's exporter
   can only carry the word forward.
2. **Sway's source and mapping.** §2 says sway is "a number 0 to 5 in its template's flags,
   giving 0, 0.5, 1, 4, 50 or 200"; SPEC-003 §1.1 shows a `sway` *property* with values
   `Small/Normal/Extreme`. Are the runtime numbers derived from those words (by what mapping),
   or is there a separate template chunk/script field the tools do not parse today? And the
   global wind: which file/script values give its direction (degrees) and "second setting" —
   are they `EnvironmentObject` slots next to `WindStrength`? If the viewer is ever to move
   trees, what is the displacement formula (phase from instance position? from height? time
   base)? Files win: if the template number cannot be found in the files, §2/§7.2 should be
   corrected to the property word.
3. **Fall-off types.** §1's gather rule keys on fall-off types 0–3 with an unnamed "property
   of the light" for types 0/2 — which property, and is the type the decay shape
   (0 none/1 sphere/2 box/3 ellipsoid, `p3d.py:116`)? SPEC-001 says an ellipsoid "is handled
   as a box" for decay and that only decay-range lights are considered within ~50 m; §1 says
   type 3 is left out and type 0 may be taken untested. Which wins for ellipsoid and
   no-decay lights in kind 2? Is there a light sub-chunk beyond `0x13008` (the numbering
   skips `0x13005`) holding the property?
4. **Rooms.** §1 chooses kind-3 lights "through rooms", but no room volume is parsed by any
   tool and no room chunk is documented in FORMATS.md. Where in the files are rooms defined
   (a chunk in shell files? script objects?), or is the room membership purely run-time
   (streamed interiors)? Until answered, the viewer's fallback (gather kind 3 by the same
   50-unit test) needs the examiner's blessing as a documented deviation.
5. **The ≤4 reduction.** By what metric are the four chosen (nearest? brightest × decay?
   directional preferred?), how is intensity rescaled when a point light becomes a
   direction-only hardware light (decay folded into colour? colour verbatim?), and how is
   the ambient colour formed (sum of ambient-type lights? daylight group only?)? The spec
   says only "chosen for that object's position (and cached by position)".
6. **Kind-4 templates.** Should the exporter attach template lights to placed lamp models
   (which `modelname`s? lamps only, or any placed prop whose model the templates name), given
   that headlight copies are run-time vehicles with no file placement? §7 item 3's gather
   includes "every placed template copy in use" — with none in the GLB, that clause is empty.
7. **Empty script names.** Does the compiled-script lane ever store a key for the empty
   identifier, and is it 0 (engine `sub_00243FA0` with start 0, §5) or 0x80000000 (current
   `torque_names` special case)? Scan evidence from the user's `.cso` string tables settles it.
8. **`name_key64` on the PC.** The signed-byte divergence (G1) is proven against the Xbox's
   matched function; the PC twin's semantics are assumed identical (the sound ids in the PC
   files are ASCII, so this is about correctness, not about any known wrong file). Confirm
   the PC function, if it differs, and whether `start` should be added to the Python API.
9. **LOD bands.** §2: "up to three detail levels, chosen by distance bands worked out from
   its view distance" — what are the band fractions/multipliers? Until known, exporting LOD
   parts (§2.2 drops them today) cannot be done faithfully; is full-detail-only until then
   acceptable for item 2?
10. **Reflection membership and compositing.** Which placed models are list 72 (all placed
    props? only swaying trees/bushes? detail-band 1 only, per SPEC-005 step 15)? At what
    resolution is the reflection target, and how is it composited with the detail texture —
    DetailOpacity over the tinted reflection (the baked formula, `p3d_gltf.py:2047`), or
    reflection over detail? What happens with the camera below the water?
11. **Packed-record edges.** Do any shipped placements use tint ≠ 0 or a uniform scale above
    65, i.e. are G10's clamp/tint observable in the files at all? (Scan §4.0.5.)
12. **Building ambient identity.** Is name-matching (`MiamiBuildingAmbientShape` /
    `MiamiRainyBuildingAmbientShape`, kinds 0/1, type ambient) the only available tag for
    §1's exclusion, or does the daylight group mark it structurally (order in the group?
    a frame-controller pattern)?

---

*Research only. No repository code was modified; the only file written is this note
(`work/research/spec006-gaps.md`). The synthetic verification snippets were run from the
shell against the current code and changed nothing.*
