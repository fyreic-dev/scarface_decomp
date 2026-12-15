# SPEC-007 §7 — billboards in `p3d.py`, FORMATS.md, the glTF/Blender exports and the viewer; then the Xbox functions of §6 (research only)

Research note for the implementer. No repo code was changed; this file is the only
output. Follow the clean-room rules in `AGENTS.md` / `docs/AGENTS.md`: everything
below comes from the in-repo clean-room spec
`docs/cleanroom/SPEC-007-billboards.md` (cited as "SPEC §n"), the repository's own
code (cited `file:line`), `docs/FORMATS.md`, `docs/function_guide.json` and
`docs/HELP_WANTED.md` §1.11 (line 94–101: "SPEC-007 section 7 (billboards),
starting in `p3d.py`"). No leaked source or symbols were read; no game files were
opened for this note — the 302-group / 686-quad census is SPEC §1's, checked by
the spec examiner on the US PC files. Where code and spec disagree, code (and
ultimately the files/programs) win; §3 lists the disagreements found.

**Headline:** billboards are dropped at every stage today, uniformly for every
kind. `p3d.py` knows only the chunk id's name (`portal/tools/p3d.py:66`); it has
no field parsers for `0x17006` or any sub-chunk. The glTF exporter never indexes
them, drops them from composites with a "light flares" note, and skips
composites that contain nothing else. Blender inherits that, and its in-scene
script's `billboard` extras key already means something else (SPEC-010
particles). The portal viewer draws only static node transforms and plays no
animations at all. **12 gaps** (§4), each with an implementer plan (§5) and tests
in the existing style (§6).

---

## 1. Per-kind requirements (SPEC-007)

Two different things are called "kind" in the spec; an implementer must keep
both:

* **Facing kind** — the six camera-facing behaviours (§3.2), stored per quad as a
  four-character code, turned into numbers `NOAX` 0, `AAX` 1, `XAX` 2, `YAX` 3,
  `LXAX` 4, `LYAX` 5, unknown codes counting as `AAX` (§2.2).
* **Use kind** — sky sun/moon/flares, lamp glows, car lights, markers, decals
  (§1). A use kind determines where the quad hangs (composite joint), which
  cones it carries, and which `BQG` animation drives it.

### 1.1 The chunks (§2, all version 0)

| Chunk | Name to give it (plan) | Layout (SPEC) |
| :--- | :--- | :--- |
| `0x00017006` | Billboard (already named `p3d.py:66`) | u32 version, text name, text shader, u32 cut-off group, u32 depth test (1 in 299/302), u32 depth write (0 in all), u32 occlusion test (1 only for 3 sky groups), u32 quad count (§2.1) |
| `0x00017005` | Billboard Quad | u32 version, text name, u32 cut-off quad (1 in 202/686), u32 world-size (1 in all 686), u32 facing fourcc, u32 colour ARGB as one LE word, f32 full width, f32 full height, f32 pull (§2.2) |
| `0x00017007` | Billboard Placement (shared by group and quad) | u32 version, f32 quaternion x,y,z,w, f32 position x,y,z; always 32 bytes (§2.3) |
| `0x00017009` | Billboard Texture Corners | u32 version, u32 random-u, u32 random-v, 4×(f32 u,v), f32 offset u,v; always 52 bytes (§2.4) |
| `0x00017008` | Billboard Texture Strip | u32 version, u32 random, u16 frames, u16 first frame — outline only; in no US file (§2.5) |
| `0x0001700A` | Billboard Facing Cone | u32 version, u32 which (BOTH=3/VERT=1/HRZT=2/other=0), 4×f32 angles in radians — the game keeps their **cosines** (§2.6) |
| `0x0001700B` | Billboard View Cone | same layout as `0x1700A` (§2.6) |
| `0x0001700C` | Billboard Distance | u32 version, u32 kind (LINE or anything else), f32 near, f32 far (§2.6) |
| `0x0001700D` | Billboard Size Pair | u32 version, f32 a,b,c,d (§2.6) |

Group sub-chunks in file order: one `0x17005` per quad, one `0x17007`,
bounding box/sphere (`0x10003`/`0x10004`, library already names them
`p3d.py:36`), draw order (`0x122000`, name at `p3d.py:97`), and optionally a
frame-controller list `0x121204` of `0x121201` (121/302 groups) (§2.1). Every
quad has one `0x17007` and one `0x17009`; the 202 cut-off quads also have
`0x1700A`+`0x1700D` (200) or `0x1700B`+`0x1700D` (the two lens flares); no file
has `0x17008`/`0x1700C`, and no plain quad has cut-off chunks (§2.2). A writer
must not put `0x1700D` on a plain quad (§2.6) — the *reader* must still tolerate
it (it is read for any quad).

Traps the parser must encode, not discover later:

* **Width/height are full values; the game halves them as it reads** (§2.2).
  `p3d.fields` convention elsewhere is "as stored" (cf. `_light`,
  `p3d.py:508-513`), so fields should return full width/height and the halving
  must happen in exactly one documented place downstream.
* **Visibility is not in the record.** Neither u32 after the quad's name is a
  visibility flag: the first gates cut-off behaviour, the second
  (`world-size`) gates constant-on-screen-size (§2.2) — the spec warns the
  second word is easy to mistake for visibility. Only a `VIS` `BQG` channel
  hides a quad (§2.2, §5). Do not export a "shown" flag from either file word.
* **Facing codes are text**, NUL/space padded (`AAX\0`); `_R.fourcc`
  (`p3d.py:248-251`) already strips `\0`/space. Unknown → `AAX` (1).
* **Colour is ARGB read as one little-endian u32** (bytes B,G,R,A in file);
  return it as `"argb": f"{v:08x}"` like `_light` (`p3d.py:512`) and
  `_shader_colour` (`p3d.py:337`) do.
* **Texture mode** is derived, not stored: corners random-u only → 3, random-v
  only → 4, both → 5, neither → 0 (§2.4); strip random 0 → mode 1 (frame from
  `FSF`), random 1 → mode 2 (random frame per draw) (§2.5). Both random words
  and the offset are 0 in every US file.
* **Cut-off chunks are read only when the cut-off word is 1** (group or quad),
  except `0x1700D` which is read for any quad (§2.6). A plain quad's cones are
  therefore `null`, not zeroed.
* The group/quad `0x17007` placement is the *same chunk id* for both — one
  `NAMES` entry and one field parser serve both (§2.3). Group placement does
  nothing in 301/302 groups; quad placement turns 230 quads (§2.3).

### 1.2 Draw rules every consumer must reproduce (§3, §4)

Per group, per frame (Xbox, §3.1): group fade starts at 1; with the occlusion
word set it is §3.4's visible fraction × (1−*k*), without it (1−*k*) only when
the `d3dExtTODFactor` time-of-day extension (`0x00200300`) is switched on —
what sets *k* is still a *(check)* in the spec; then × the group's own cones
(1 for a plain group; cut-off groups have none in the files). Depth write =
group word (0 in all files); depth-test word 0 makes the comparison always
pass; one more render setting (looks like fog, *(check)*) is switched off for
the draw. The three occlusion sky groups draw with **no depth test** and fade
by §3.4 instead (§3.1).

Per quad (§3.1 steps 1–7): skip if hidden; world placement = quad ∘ group ∘
model placement; fade/size start as group fade / container size multiplier
(1.0, a `BillboardObject` field at +0x58, §2.1), cut-off quads recompute both
by §4; skip if fade ≤ 0 or size = 0; build corners by facing kind; UVs =
corners + offset; if fade ≠ 1 (within 1e-5) multiply **all four bytes,
alpha too**, by fade.

Cones and size pair (§4), per cut-off quad per frame:

```
dir = unit(quadWorldPos − cameraPos)          # (0,0,0) if distance < 1e-5
oneCone(dir, frame, axis2, ci, co):           # axis2 = frame.y (vert) or frame.x (hrzt)
    s = projZ(dir) * frame.z + proj2(dir) * axis2_axis
    c = dot(unit(s), dir)                     # 1 when dir lies in the (z, axis2) plane
    return 1 if c > ci else 0 if c <= co else 1 − (c − ci)/(co − ci)
# a cone the "which" mask excludes gives 1
facing = conePair(dir, quadWorldFrame)        # 0x1700A: is the camera in front of the light?
view   = conePair(dir, cameraFrame)           # 0x1700B: is the quad near screen centre?
P = facing.vert * view.vert ; Q = facing.hrzt * view.hrzt
fade = fadeIn * P * Q * distanceFade          # 0x1700C LINE: 1 < near, 0 ≥ far, else linear; 1 without
size = (b + (a−b)*P) * (d + (c−d)*Q)           # size pair, replaces (not multiplies) incoming size
```

Degenerate case the spec does not state: if the projected sum `s` is ~0 the
unit vector is undefined; implement `c = 0` and document it (open question Q7).

Facing kinds (§3.2) and pull (§3.3) — corner order is always
(−w,−h),(+w,−h),(+w,+h),(−w,+h) in the built frame, w/h = half sizes × size:

| Code | n | Behaviour | Pull |
| :--- | ---: | :--- | :--- |
| `AAX` | 418 | Corners from world position along camera right/up. World-size 0 → w,h first × distance in front of camera (constant screen size). The sprites: markers, car lights, almost all sky. | Centre moves toward camera along centre↔camera line |
| `YAX` | 209 | Upright yaw-only: turn about world Y from the level camera→quad direction; quad's own rotation applied first, yaw second; parent's rotation/scale ignored, only its position. Interior glows, waypoint shafts, one flare star | Every corner along built frame −z (= toward camera for YAX) |
| `NOAX` | 49 | No turning: flat quad in world placement. Ripples, blood puddle, seagulls, some wall glows | Every corner along frame −z |
| `LYAX` | 9 | About the quad's **own** Y axis (as placed/animated): angle from own X axis to the camera direction in own X/Z plane, signed by side of plane. Muzzle flash, mansion lamp flares, a statue glow | Every corner along frame −z |
| `LXAX` | 1 | Same about own X axis. Only `fx_BB_BeamShape` | Every corner along frame −z |
| `XAX` | 0 | Same about world X *(check — nothing in US files)* | Every corner along frame −z |

### 1.3 Use kinds: where each actually occurs (§1, §2.6, §5)

| Use | Where | Facing / cut-off facts (SPEC) | Animation |
| :--- | :--- | :--- | :--- |
| **Sun** | `Common.p3d` sky, on the `sun` joint under `sun_grp`; quad 556.6 wide (§7.1) | `AAX`, plain quad (size pair (1,1,1,1) class), world-size 1 | `BQG_sunShape`, cyclic; `CLR` through the day; `PTRN_sky` moves the joint (241 frames) |
| **Flare stars** (2) | sky, `fxSys_SunFlare*` joints | One `AAX`, one `YAX` (§3.2); size pairs (1,1,1.3,1.3) and (1.6,1.6,1.8,1.8) → size multipliers **1.3 and 2.88** (§2.6/§4); one is an occlusion group (§2.1) | `BQG_fx_BBStarShape` cyclic |
| **Lens flares** (2) | sky, `p3dBillboardQuadGroup1/2`-style joints | Cut-off with **view cone only** `0x1700B` (10,90,10,90 and 10,60,10,60 degrees), no facing cone; occlusion word set (§2.1, §2.2, §2.6) | in the 241-frame sky `BQG`s |
| **Moon** | sky, one of the six `sun_grp` billboard joints — which one is *not known* in `docs/FORMATS.md:764-767` | `AAX` (all sky but one flare star, §3.2) | Shown only at night: `VIS` channel (§5) |
| **Street-lamp flares / lamp glows** | `packages/z04/*.p3d`, `streetLightFlareAShape/BShape` etc. | Cut-off, facing cone 60/90 (24 quads) or 80/90; pull 0.3–1.0 (§2.2) | `BQG` present on 121/302 groups generally |
| **Car lights** (120 groups, 30 cars) | `art/vehicles/*.p3d`: tail + reversing pairs; police car/boat, ambulance, DEA/SWAT van flashers | Cut-off, facing cone 20,30,35,65 (123 quads — glow only from behind the car); ambulance 70/90 (6); DEA/SWAT 50/90 (14); `BrakeLight_glowShape` special 25/35/75/90; generic `TailLight_glowShape` etc. in `Common.p3d` | Vehicle-light `BQG`s: 11 frames, 58 animations (flashing) |
| **Mission/interaction markers** | `Common.p3d`: `identCopInstanceShape`, `identMoneyInstanceShape`, `identGunInstanceShape`, ten more `ident*InstanceShape`, `targetBracketInstanceShape` | `AAX` sprites (§3.2) | `BQG_identInteractInstanceShape` cyclic |
| **Waypoint shafts** | `Common.p3d`: `wayPointBBShaftShortShape/TallShape` | `YAX` | contact with `BQG` set below |
| **Interior glows** (clubs, bars, mansion) | `packages/z04/*.p3d` other, dzones/azones | mostly `YAX`; mansion lamp flares and a statue glow `LYAX` | — |
| **Buoys, site/railyard lamps** | `packages/dzones/`, `azones/`, `art/ecoprops`, `art/levels`, `art/nis` (63 groups) | cones 80/90 class | Buoy `BQG`s: 21 frames (16) |
| **NOAX decals** | ripples, blood puddle, seagulls, wall glows in `Common.p3d` | `NOAX`, plain | puddle is also a SPEC-010 effect shape — do not confuse with `blood_puddle` pool decal lane |
| **Drive-in screens** (6) | `theaterScreen1QuadShape`…`6` in `drivein_01_shell.p3d` | billboard groups despite being "screens" — facing per quad from the file (SPEC does not name it per screen) | `BQG` 201 frames (14 animations at that length include these); 5 of the 9 `TRAN`+`ROT`-carrying `BQG`s are screens (§5) |
| **Muzzle flash** | `Common.p3d` | `LYAX` | vehicle/short `BQG` class |
| **Light beam** | `fx_BB_BeamShape` | `LXAX`, the only one | — |
| **Rainbow, light beam (generic), misc glows** | `Common.p3d` (44 groups) | per file | — |

Shader facts that matter downstream (§1): nearly all billboard shaders are
`BLMD` 2 (additive) — "drawn with ordinary blending they come out as dark
squares". The exporter already has machinery for that (`Builder.material`,
`added_light`, Blender `add_light`); billboards must go through it, not around
it (§5, G4/G7).

`BQG` animations (§5): a group is driven by a `BQG`-type frame controller
(0x121201, usually named `BQG_`+group name, 121/302 groups carry a controller
list) playing a `BQG`-type animation whose groups are named after **quads**,
not joints. Channels: `VIS` Boolean (the only hider), `TRAN` Vector 2/3-DOF
(position in group), `ROT` Quaternion, `WDT`/`HGT` Float1 (full values, halved
by the game), `DIST` Float1 (pull), `CLR` Colour, `FSF` Integer (strip frame,
clamped), `OFF` Float2 (texture offset). Every PC `BQG` (122) has VIS, CLR,
WDT, HGT, DIST, FSF, OFF; nine also have TRAN+ROT. Lengths at 30 fps: vehicle
11 (58), buoys 21 (16), 2 (11), drive-in 201 (14), sky 241 (5).

---

## 2. Current behaviour, with evidence

### 2.1 `portal/tools/p3d.py` — tree yes, fields no

* **Parsed as tree, not as fields.** `read_tree` (`p3d.py:151-172`) walks any
  chunk generically, so billboard groups/quads/sub-chunks appear in `dump`
  (`p3d.py:1013-1022`) as unnamed (`?`) chunks with sizes. `NAMES`
  (`p3d.py:34-103`) has exactly one billboard entry: `0x17006: "Billboard"`
  (`p3d.py:66`). No entry for `0x17005/07/08/09/0A/0B/0C/0D`.
* **No field parsers.** `FIELDS` (`p3d.py:861-894`) has no billboard id, so
  `fields()` (`p3d.py:897-905`) returns `{}` for every billboard chunk. There
  is no aggregator like `light()` (`p3d.py:702-722`) concluding "the chunk with
  what its sub-chunks say, as one dictionary".
* **`.obj` emission drops them too**: `to_obj` iterates only mesh/skin
  (`p3d.py:984-986`). (SPEC §7 does not ask for `.obj`; noted for completeness,
  not counted as a §7 gap.)
* **Substrate exists and is sufficient:** `_R.u32/u16/f32/floats/fourcc/text`
  (`p3d.py:223-260`) covers every layout in §1.1; `channel_keys`
  (`p3d.py:910-955`) already reads every `BQG` channel type (Boolean with
  toggle semantics `921-929`, Float1/2 and Vector `944-946`, Colour `947-948`,
  Integer `949-950`, Quaternion `935-943`); `_frame_controller`
  (`p3d.py:394-405`) already parses a `BQG` controller's type/cycle-mode/drives/
  animation names.
* **Per kind:** sun, moon, flare styles, lens flares, lamp glows, car lights,
  markers, NOAX decals, `LYAX`/`LXAX` — all identically: named only at top
  level (group), every field dropped, every sub-chunk unnamed.

### 2.2 `portal/tools/p3d_gltf.py` — never indexed, dropped in composites

* **No indexing.** `KINDS` (`p3d_gltf.py:583-584`) maps chunk ids to Library
  kinds for mesh/skin/shader/skeleton/composite/stateprop/propstatedata only;
  `Library.add` (`p3d_gltf.py:846-852`) indexes only those, and `find`
  (`p3d_gltf.py:857-864`) can therefore never return a billboard group.
  Worse, `chunk_name` (`p3d_gltf.py:565-569`) skips a leading u32 version only
  for composite/animation/state-prop-data; a billboard group starts with
  version u32 0, so naïvely adding it to `KINDS` indexes it under the empty
  name (`_text` at the version's first 0 byte) — the version skip is required.
* **Composite drop.** `Builder.composite` (`p3d_gltf.py:1629-1649`) tries, in
  order, mesh → skin → composite for each part, and otherwise records
  `missing_drawables` (1648). The report line for that bucket
  (`p3d_gltf.py:1152-1154`) reads *"…part(s) that aren't models (light flares,
  particles) or aren't in these files, left out…"* — every billboard part lands
  there, mislabelled. Sky composites, car composites and placed props all go
  through this path, so **all kinds are dropped here**; this is the single
  point where street-lamp/car/marker/sky parts vanish.
* **Billboard-only composites skipped entirely.** `_has_model`
  (`p3d_gltf.py:2461-2468`) accepts only mesh/skin/composite parts; models-mode
  export skips a composite failing it (`p3d_gltf.py:2758-2759`). A marker
  composite whose only visible part is a billboard never even reaches
  `composite()`.
* **No loose enumeration.** Models mode enumerates skins, composites, meshes
  only (`p3d_gltf.py:2747-2778`); map mode goes through world geometry +
  instances → `composite()` (`p3d_gltf.py:2683-2727`). A top-level billboard
  group in no composite is emitted nowhere in either mode. `_composite_parts`
  (`p3d_gltf.py:2447-2458`) already collects every part name (any kind) — the
  guard a loose-billboard pass must respect exists in spirit, unused for
  billboards.
* **Sky is posed but empty.** `Builder.sky` (`p3d_gltf.py:1951-1968`) poses
  the sky skeleton by `PTRN_` at the hour and sets `depthWrite: false` on
  *mesh* primitives under the sky (1957-1959) — the six billboard joints move
  correctly (`docs/FORMATS.md:764-774`), but no quads hang on them.
  `sky_export` (`p3d_gltf.py:2806-2838`) scales/moves the whole sky and marks
  `followsCamera: true` (2831) — a flag nothing downstream reads (§2.4).
* **Materials would work if reached.** `Builder.material`
  (`p3d_gltf.py:1254-1326`) already maps `BLMD` 2 → `extras.blend="add"` with
  the picture premade (`added_light`, 986-998), sets `depthWrite: false` for
  non-depth kinds via `draws_depth` (956-961), and unlit extension when no
  `LIT 1` (1306-1308). But the `leaf` variant mechanism shows the hazard:
  `material(shader, leaf)` looks the suffix up in a fixed dict
  (`p3d_gltf.py:1268`) — a new `"billboard"` variant must extend that dict or
  it raises `KeyError`.
* **Animations: `BQG` counted as unmatched.** `Builder.animation`
  (`p3d_gltf.py:2078-2145`) accepts only quaternion and Vector `TRAN`/`TRA`
  channels (2102-2104, 2121-2122) and only for groups matching a skeleton
  copy's joint nodes (2094-2101). `BQG` groups are named after quads, so
  `animation()` returns False and the export loop counts them in
  `unmatched_animations` (`p3d_gltf.py:2782-2786`). `pose()`
  (`p3d_gltf.py:1938-1945`) has the same quad-blindness — so even the
  hour-posed sky cannot bake sun colour / moon visibility today.
* **No billboard emission at all:** a search for `billboard`/`17006` in
  `p3d_gltf.py` finds nothing. `EXPORT_VERSION` is 13 (`p3d_gltf.py:107`),
  with the bump-test at `portal/tests/test_p3d_gltf.py:2563`
  (`assert G.EXPORT_VERSION == 13`) and the staleness check
  `blender_export.city_current` (`portal/tools/blender_export.py:1459-1466`).

### 2.3 `portal/tools/blender_export.py` — inherits the drop; `billboard` means particles

* The module's own header says the work is `p3d_gltf.py`'s
  (`blender_export.py:3-6`, import at `:41`); there is no separate geometry
  path to fix. What *is* billboard-relevant here:
  * **Classification says "nothing to show".** `MODEL_CHUNKS`
    (`blender_export.py:796`) is `(SKIN, COMPOSITE, MESH)`; `_moves_only`
    (`blender_export.py:800-805`) therefore calls a billboard+BQG-only file
    "animations with nothing to show them on"; `inspect`
    (`blender_export.py:868-929`) counts only skins/comps/meshes (894) and
    sets `blender` from those (927), so a billboard-only file is reported as
    "Game data with nothing to show" (924-926). The upstream sniff has the
    same blind spot: `game_assets._p3d_info` calls a file "models" only for
    top-level mesh/skin (`portal/tools/game_assets.py:210-211`), and
    `blender_export.areas` trusts those row facts (`blender_export.py:86`).
  * **The in-Blender script's `billboard` extras key is taken — by particles.**
    `particle_looks` (`blender_export.py:2043-2128`) selects objects with
    `own(o, "billboard")` (2048) and gives them camera-copy rotation plus
    keyed object colours from a flat `"colours"` extras list (2074-2077);
    `game_looks` files them under "Effects" (2171-2172). Those nodes come
    from `portal/tools/cutscene_fx.py:187` (`{"billboard": True, "colours": …}`,
    documented at `cutscene_fx.py:15-19`) — SPEC-010 particle squares, **not**
    SPEC-007 quads. Any SPEC-007 extras design that uses
    `"billboard": true` (or a truthy `"billboard"`) will be swept into
    `particle_looks` and given full camera-copy rotation — right for `AAX`
    particles, wrong for `YAX`/`NOAX`/`LXAX`/`LYAX` quads. This is the naming
    collision an implementer must design around (G4/G7 use `billboardQuad`).
  * **Reusable for free once quads arrive:** `add_light`
    (`blender_export.py:1922-1946`) rebuilds `BLMD` 2 materials as
    Emission+Transparent, `see_through` (`:1971-2002`) sets blend/depth
    behaviour, and `game_looks` (`:2131-2184`) already dispatches on material
    extras `blend`/`depthWrite` (2139-2149) and node extras for collections.
    `own()` (`:1905-1911`) shows extras arrive as custom properties, nested
    dicts included as in the fakes at `portal/tests/test_p3d_gltf.py:2372`
    (`drawDistance={…}`).
  * **No facing logic** for any SPEC-007 kind; the only camera-facing code is
    the particles' `COPY_ROTATION` (2068-2073).

### 2.4 The viewer (`portal/website_kit/index.html`) — static pose, no billboard pass

The only viewer is the portal page's WebGL canvas (`#viewer`,
`index.html:7336-7343`; loader `gfView`). Evidence:

* **Static transforms only.** Node walk builds world matrices from node
  TRS/matrix once (`index.html:5432-5456`); `told()` literally advertises
  "rest pose (animations play in Blender)" (`index.html:5491`). There is no
  animation clock, sampler or `BQG` handling anywhere in the file (search:
  no `billboard`, no `followsCamera`).
* **Node extras read: only three keys.** `marks.hidden`/`marks.effect` skip a
  subtree (`index.html:5436`), `marks.ocean` excludes from fit bounds
  (`index.html:5445`). A billboard node would be drawn as an ordinary static
  quad at its node transform — i.e. facing would be whatever the exporter
  baked, with no per-frame rebuild, no cones, no pull.
* **Material extras are read and are the good news:** `add: ex.blend ===
  'add'`, `depth: ex.depthWrite !== false` (`index.html:5417-5425`), and the
  blend pass uses `SRC_ALPHA, ONE` for additive with per-prim `depthMask`
  (`index.html:5541`). So a `BLMD` 2 billboard material exported by
  `Builder.material` would already blend additively — but depth *test* is
  globally `LEQUAL` (`index.html:5523-5524`), so the §3.1 depth-test-word-0 /
  occlusion-group behaviour cannot be expressed today.
* **Bounds/fit would break.** Fit bounds accumulate every mesh's corners
  (`index.html:5445-5450`, ocean excepted); the big-city path already has to
  heuristically exclude the sky dome (`index.html:5460-5476`). A 556.6-wide
  sun quad under a 2× sky would wreck both unless excluded like the dome.
* **Big-city path is instanced-static** (`viewerBigScene`,
  `index.html:5607-5711`): per-instance matrices in one buffer, small-thing
  culling by `SMALL` (`index.html:5655`, `5696`). Dynamic per-frame corners
  do not fit this path without a separate billboard pass.
* **Shaders** (`index.html:5284-5296`): `aPos/aNormal/aUv/aColor` (+ instanced
  `aModel`); colour is linear→sRGB converted in-shader (`screen()`, 5288) —
  so exported `COLOR_0` must be linear16 like mesh colours
  (`p3d_gltf.py:1392-1399`, `2996`), not raw sRGB bytes. No UV-offset uniform
  exists — `OFF`/`FSF`/random-UV modes cannot be played by uniform tweak
  without shader work; CPU corner rebuild with per-quad VAOs is the staging
  route (§5, G8).

### 2.5 `docs/FORMATS.md` — scattered mentions, no Billboards section

* Loader table names `0x00017006` → `Billboard` (`FORMATS.md:555`) — accurate.
* Draw-order section: billboard groups carry a `0x122000`, 0.5 in most, game
  does not sort billboard groups by it (`FORMATS.md:737`, `743`) — consistent
  with SPEC §2.1.
* Sky section: `Common.p3d`'s `sky` composite has 6 meshes + 6 billboard
  groups (`FORMATS.md:754`); the six billboard joints under `sun_grp` are
  named, moon's identity marked unknown (`FORMATS.md:764-767`); billboards
  "take the camera's whole position: they sit at infinity" (`FORMATS.md:
  760-762`) — a requirement the viewer/exports do not implement (G9).
* Explicit left-out statements SPEC §7.2 tells the implementer to remove:
  "the billboards themselves are left out, like the light flares"
  (`FORMATS.md:1083-1084`) and the "Left out for now: light flares, …" list
  (`FORMATS.md:1239-1241`). Note the ambiguous word "light flares" also
  covers particle flares; the rewrite must say billboards are now exported
  without claiming the particle lane changed.
* `"billboard": true` in FORMATS (`FORMATS.md:1269-1273`) is the SPEC-010
  particle meaning — new text must use a distinct term (G11).
* Composite part kinds documented: 1 model, 0x20 shadow mesh, 0x40 shadow
  skin (`FORMATS.md:299`); particle kind 4 at `:1248`. **The billboard part
  kind code is stated nowhere in the repo or SPEC-007** — open question Q1
  (the exporter lookup can be name-based regardless, G5).

### 2.6 Per-kind summary of today's behaviour

| Kind | `p3d.py` | glTF models mode | glTF map/sky mode | Blender (in-scene) | Viewer |
| :--- | :--- | :--- | :--- | :--- | :--- |
| Sun, flare stars, lens flares, moon | group named only; fields `{}` | dropped in `composite()` 1648 (sky composite has meshes, so composite survives) | same; joints posed, quads absent | n/a (never emitted) | never seen |
| Street-lamp flares/glows | same | same; possible `missing_drawables` noise | same via placed props | n/a | never seen |
| Car tail/reverse/flashers | same | same (car composite survives via meshes) | n/a (vehicle files are models mode) | n/a | never seen |
| Markers, waypoint shafts | same | dropped; billboard-only composite skipped at 2758 | markers are runtime-placed in game; in exports they arrive via `Common.p3d` models mode | n/a | never seen |
| Interior glows (`YAX`/`LYAX`) | same | same | same via placed props | n/a | never seen |
| Buoys/lamps (dzones) | same | same | same | n/a | never seen |
| Drive-in screens | same | same (shell composite survives via meshes) | same — screens missing from area exports | n/a | never seen |
| `NOAX` decals (ripples/puddle/seagulls) | same | same | same | n/a | never seen |
| Muzzle flash (`LYAX`), beam (`LXAX`) | same | same | same | n/a | never seen |

Approximations in current code: **none** — billboards are not approximated,
they are absent. The two near-misses that could be mistaken for support are
the SPEC-010 particle `billboard:true` nodes (`cutscene_fx.py:187`) and the
sky-joint posing (`p3d_gltf.py:1962-1966`), neither of which draws a quad.

---

## 3. Spec-vs-code disagreements (files/programs win)

1. **SPEC §7.5 ("match §6's functions, small ones first") vs current queue
   policy.** `AGENTS.md:76-78`: PC is the only target; Xbox matches are
   archived, "their functions aren't queued and `keep` turns them down".
   `docs/function_guide.json` agrees with the archive: of the 26 §6
   functions, only `0x002796B0` is `"matched"` (`function_guide.json:6187-6192`);
   the other 25 are `"open"` (e.g. `0x00279660` at `:6178-6183`). SPEC §7.5's
   ordering is still the right *reading* order, but step 5 of §7 cannot be
   executed as xb matching today — the implementer must first check for a
   verified PC twin per function (§5, G12). Several named vfuncs already have
   one in `reports/verified_registry.json` (searched by symbol): e.g.
   `pure3d::BillboardQuadGroup::vfunc_17` (PC `0x00696750`),
   `pure3d::BillboardObject::vfunc_10` (PC `0x00697660`),
   `pure3d::BillboardQuadGroup::vfunc_08` (PC `0x00698940`),
   `pure3d::BillboardObjectLoader::vfunc_06` (PC `0x006993D0`),
   `pure3d::BillboardQuadGroup::vfunc_10` (PC `0x00697170`, one of SPEC §6's
   "not looked at yet"). **Re-verify each with `portal/agent.py packet pc …`
   before touching it; do not trust this note's registry snapshot.**
2. **SPEC §7.1's test ("on `Common.p3d`'s sky groups… sun's quad is 556.6
   wide") vs repo test style.** Both test files state "Every file here is made
   up; nothing comes from the game" (`portal/tests/test_p3d.py:1-2`,
   `portal/tests/test_p3d_gltf.py:1-3`). A CI test reading the real
   `Common.p3d` would break that rule and the no-game-files-in-repo rule
   (`AGENTS.md` rule 2). Resolution: synthetic 556.6-wide sun quad in tests
   (T1), plus an optional manual, uncommitted check against the user's own
   files described in the PR — not a committed test.
3. **SPEC §7.4 understates the viewer.** "Draw billboards as §3 with additive
   blending…, the cones of §4, and the `BQG` animations of §5" reads as one
   step; the viewer today plays **no** animations (`index.html:5491`) and has
   no dynamic-geometry pass. §7.4 is therefore at least two stages (G8
   facing/cones rest-pose; G8b `BQG` clock), and §3.4's occlusion fade is a
   third (G9). The spec's *(check)* items it depends on (TOD factor *k*,
   §3.1) have no data in the `.glb` at all today — the export must first
   *carry* occlusion/TOD-relevant words in extras even if v1 of the viewer
   renders occlusion groups with fade 1.
4. **No layout disagreement is possible yet** — there is no parser to disagree
   with SPEC §2. The one place current code *would* silently contradict the
   spec if extended naïvely is `chunk_name` (version-first names, §2.2 above)
   and `_composite_part`'s kind map (`p3d.py:436`: only 1/0x20/0x40 named).
   Both are called out in G1/G3/G5.
5. **`FORMATS.md:766-767` (moon joint unknown) vs SPEC §1 (sun and moon
   groups identified by name in `Common.p3d`).** Not a contradiction: group
   *names* are known; which *joint* the moon group hangs on is a
   composite-part fact to read from the file (joint index on the part), not to
   guess from names. G5's lookup-by-joint-index does this correctly by
   construction.

---

## 4. Gap list (12)

| # | Gap | §7 step |
| :--- | :--- | :--- |
| G1 | `p3d.py`: `NAMES` + `FIELDS` parsers for `0x17005/07/08/09/0A/0B/0C/0D` | 7.1 |
| G2 | `p3d.py`: aggregate `billboard()` reader (group+quads+cones+controllers), texture-mode derivation, facing enum | 7.1 |
| G3 | glTF Library indexing: `KINDS` + `chunk_name` version skip for `0x17006` | 7.3 |
| G4 | glTF emission core: `Builder.billboard()` unit-quad geometry, material variant, `COLOR_0`, UV bake, extras schema | 7.3 |
| G5 | Composite/standalone/sky integration: lookup order, `_has_model`, loose pass, joint placement, prop-state visibility | 7.3 |
| G6 | `BQG` export: quad-group animation path (`TRAN/ROT/WDT/HGT/VIS` → glTF tracks; `CLR/DIST/FSF/OFF` → extras tracks), hour pose | 7.3/7.4 |
| G7 | Blender in-scene script: `billboardQuad` extras, per-facing constraints/drivers, `BQG` extras playback, collections — without tripping the particle `billboard` key | 7.3 |
| G8 | Viewer small-scene pass: per-frame corner rebuild (6 facings, glTF space), cones/size-pair/distance, pull, fade, depth words; then a `BQG` clock | 7.4 |
| G9 | Viewer big-city path + sky-at-infinity (`followsCamera`) + occlusion groups (§3.4 deferred-query staging) | 7.4 |
| G10 | File classification: `game_assets._p3d_info`, `blender_export` `MODEL_CHUNKS/_moves_only/inspect/cant_show/areas` | 7.3 (portal side) |
| G11 | `FORMATS.md` Billboards section; remove left-out statements; exporter header list; `EXPORT_VERSION` 13→14 | 7.2 |
| G12 | Xbox §6 functions (research only here): 26-function table, PC-twin check, archived-queue caveat | 7.5 |

---

## 5. Implementer plan per gap

Conventions proposed once, used everywhere below (change them in one place —
the parsers — not per consumer):

* **Facing enum:** keep the file's fourcc string in `p3d.fields` (`"facing":
  "AAX"`), and add `BILLBOARD_FACING = {"NOAX":0,"AAX":1,"XAX":2,"YAX":3,
  "LXAX":4,"LYAX":5}` in `p3d.py` next to `LIGHT_TYPES` (`p3d.py:115`) with
  unknown → 1. The glTF extras carry **both** (`"facing": "AAX", "facingCode":
  1`) — the string for humans/Blender, the int for the viewer.
* **Sizes:** `p3d.fields` returns full `width`/`height` as stored; the
  aggregator adds `half_width`/`half_height`. Exporter node scale uses full
  size against a ±0.5 unit quad (G4); viewer corner math uses halves.
* **Extras namespace:** group node `"billboardGroup"`, quad node
  `"billboardQuad"` — never bare `"billboard"` (particle collision, §2.3).
  Nested dicts are precedented (`occluder`, `drawDistance`).

### G1 — `p3d.py` names and field parsers

Add to `NAMES` (near `p3d.py:66`, same comment block style as the light
sub-chunks at `p3d.py:93-102` — descriptive names of ours from SPEC-007):

```python
0x17005: "Billboard Quad", 0x17007: "Billboard Placement",
0x17008: "Billboard Texture Strip", 0x17009: "Billboard Texture Corners",
0x1700A: "Billboard Facing Cone", 0x1700B: "Billboard View Cone",
0x1700C: "Billboard Distance", 0x1700D: "Billboard Size Pair",
```

Add parsers and register in `FIELDS` (`p3d.py:861-888`), following each
existing function's one-line docstring-with-layout style:

```python
def _billboard_group(r):   # 0x17006, SPEC §2.1
    version, name, shader = r.u32(), r.text(), r.text()
    return {"version": version, "name": name, "shader": shader,
            "cut-off group": r.u32() != 0, "depth test": r.u32() != 0,
            "depth write": r.u32() != 0, "occlusion test": r.u32() != 0,
            "quads": r.u32()}

def _billboard_quad(r):    # 0x17005, SPEC §2.2
    version, name = r.u32(), r.text()
    cut, world = r.u32() != 0, r.u32() != 0
    facing = r.fourcc()                       # "AAX" etc.; unknown handled in G2
    argb = r.u32()
    return {"version": version, "name": name, "cut-off quad": cut,
            "world-size": world, "facing": facing, "argb": f"{argb:08x}",
            "width": round(r.f32(), 4), "height": round(r.f32(), 4),
            "pull": round(r.f32(), 4)}

def _billboard_placement(r):  # 0x17007, SPEC §2.3 (group and quad alike)
    r.u32()
    q = tuple(round(x, 4) for x in r.floats(4))     # x, y, z, w as stored
    return {"rotation": q, "position": _vec3(r)}

def _billboard_corners(r):    # 0x17009, SPEC §2.4
    r.u32(); ru, rv = r.u32(), r.u32()
    corners = [tuple(round(x, 4) for x in r.floats(2)) for _ in range(4)]
    return {"random u": ru != 0, "random v": rv != 0, "corners": corners,
            "offset": tuple(round(x, 4) for x in r.floats(2))}

def _billboard_strip(r):      # 0x17008, SPEC §2.5 (outline only — tolerate short)
    r.u32(); random = r.u32()
    return {"random": random != 0, "frames": r.u16(), "first frame": r.u16()}

def _billboard_cone(r):       # 0x1700A / 0x1700B, SPEC §2.6
    r.u32(); which = r.u32()
    angles = [round(x, 6) for x in r.floats(4)]     # radians as stored
    return {"which": which, "mask": CONE_MASKS.get(which, 0),
            "angles": angles,
            "cosines": [round(math.cos(a), 6) for a in angles]}

def _billboard_distance(r):   # 0x1700C, SPEC §2.6
    r.u32(); kind = r.fourcc()
    return {"kind": kind, "near": round(r.f32(), 4), "far": round(r.f32(), 4)}

def _billboard_size_pair(r):  # 0x1700D, SPEC §2.6
    r.u32()
    return {"size pair": tuple(round(x, 4) for x in r.floats(4))}
```

Notes: `fields()` already swallows `struct.error/IndexError` → `{}` on short
chunks (`p3d.py:902-905`), which is the right behaviour for the outline-only
strip chunk. `CONE_MASKS = {"BOTH":3, "VERT":1, "HRZT":2}` (§2.6: "any other
word, 0") — the `which` word in the file is the fourcc text, normalised with
`.strip().upper()` as `_frame_controller` does for cycle modes
(`p3d.py:404`). Keep radians *and* cosines in the field dict: dump fidelity
wants angles; consumers want cosines (§4 uses cosines only).

### G2 — aggregate reader `p3d.billboard(data, chunk)`

Mirror `light()` (`p3d.py:702-722`): one dict per group, sub-chunk facts
folded in, missing sub-chunks absent (not `None`-filled), exactly like
`light()` omits absent direction/position:

```python
def billboard(data, c) -> dict:
    """A Billboard group (0x17006) with its quads as one dictionary: the group's
    fields, then "placement", "draw order" and "frame controllers" when present,
    and "quads": one dict per 0x17005 — its fields plus "placement", "texture"
    (corners chunk, with derived "mode"), "strip" when present, and for a
    cut-off quad "facing cone"/"view cone"/"distance"/"size pair" when present.
    Sizes are the file's full values; "half width"/"half height" are halves."""
```

Quad-level rules to encode here (the consumer-facing policy):

* `texture.mode`: from corners random bits (0/3/4/5, §2.4); strip overrides
  (1 if strip random==0 else 2, §2.5). If both chunks present (never in US
  files), strip wins — document the choice.
* `half_width = width/2` etc.; `facing_code` via `BILLBOARD_FACING`, unknown
  fourcc → 1 with the raw string kept.
* Cones/distances copied **only if the quad's (or group's) cut-off word is 1**,
  except `size pair` which is copied whenever present (§2.6). Group-level
  `0x1700A-C` (cut-off *group*, §2.1) go under group keys `"facing cone"` etc.
  so a future file with a cut-off group parses without crashing.
* `frame controllers`: `fields()` of each `0x121201` child of the group's
  `0x121204` list (name/type/drives/animation come free from
  `_frame_controller`).

This is the single API `p3d_gltf` consumes; `dump()` improves automatically
via G1.

### G3 — Library indexing

In `p3d_gltf.py`:

1. `BILLBOARD = 0x17006` constant beside `COMPOSITE, COMPOSITE_PROP`
   (`p3d_gltf.py:99`).
2. `KINDS[BILLBOARD] = "billboard"` (`p3d_gltf.py:583-584`) — this alone makes
   `Library.named["billboard"]` exist (`p3d_gltf.py:832` builds from
   `KINDS.values()`).
3. `chunk_name`: add `BILLBOARD` to the version-first tuple
   (`p3d_gltf.py:567`) so the name is read after the u32 version (§2.2 above).
   Do **not** add the quad chunk — quads are never top-level lookups; they are
   read through their group (G5). `Ref.name` then works for groups.
4. `Library.shaders_used` (`p3d_gltf.py:873-878`) counts only primitive-group
   shaders; optionally also count billboard shaders so `region_of` prefers a
   region defining a map file's lamp shaders. Low priority; note in PR.

`find("billboard", name, prefer)` then obeys the game's name key exactly like
mesh/composite lookups (`p3d_gltf.py:857-864`).

### G4 — emission core: `Builder.billboard()`

New method on `Builder` (beside `composite`, `p3d_gltf.py:1604`), signature
mirroring `place_mesh` (`p3d_gltf.py:1333-1344`):

```python
def billboard(self, ref, parent, name=None) -> Optional[int]:
    """A Billboard group (0x17006): a group node at its placement, one quad node
    per 0x17005 on it (unit square, its placement, scale = full size), the
    shader's material marked as a billboard's must be, extras carrying what a
    viewer needs to face/fade/animate the quads (facing, world-size, pull,
    cones, size pair, texture). None when it has no quads."""
```

**Geometry (per quad, cached by (shader, corners, offset, strip-first)):**
unit quad corners (−0.5,−0.5),(0.5,−0.5),(0.5,0.5),(−0.5,0.5) in glTF space,
normal +Z, indices `[0,1,2, 0,2,3]`, `mode: 4` — the exact precedent is
`cutscene_fx.Effects._quad` (`portal/tools/cutscene_fx.py:114-131`):
positions/uv/normal accessor pattern, `doubleSided` set on the material.
Cache key must include the baked UV transform (below), since two quads of one
group share a shader but not corners.

**UV bake:** stored corners pair with game corners (−w,−h)…(−w,+h) (§2.4);
glTF flips V for every mesh (`p3d_gltf.py:1391`: `(u, 1.0−v)`), so billboard
UVs = `(u + off_u, 1 − (v + off_v))` per corner. Strip: bake the *first*
frame into UVs — scale/shift u by `1/frames` and `first/frames`
(clamped `first ≤ frames`, §2.5) — for the rest pose; animated `FSF` is G6's
extras problem. Random modes (3/4/5/2) bake frame/offset 0 and are carried in
extras (no US file uses them).

**Colour:** per-vertex `COLOR_0` from the quad colour word, converted exactly
as mesh colours (`p3d_gltf.py:1397-1399`): `(LINEAR16[r], LINEAR16[g],
LINEAR16[b], a*257)`, normalized 5123. Uniform across the 4 corners (the
game's colour is per-quad). This is what makes sun/moon `CLR` baking (G6)
possible: recolour = rewrite COLOR_0 or, for the viewer, a uniform multiply.

**Material:** `self.material(shader, "billboard")` — extend the suffix dict at
`p3d_gltf.py:1268` (`"billboard": " (billboard)"`), the cache-key branch at
`:1264`, and the extras branch at `:1321-1322` (pattern: `leaf` — but branch
so the billboard variant does not also get `extras["leaves"]`). In the
billboard variant additionally set `doubleSided: true` on the *variant*
material only (shared-material mutation hazard, §2.2: `material()` caches by
shader name at `:1265-1266`; `cutscene_fx._quad` mutates its shader's shared
material at `:122-125` — billboards must not repeat that for meshes sharing
the shader). `BLMD` 2, unlit and cut-out handling then come free.

**Hierarchy:** group node under the composite joint (`at`, G5) with TRS =
group placement (`pos()`/`rot()`, `p3d_gltf.py:240-245`); quad node under it
with TRS = quad placement and `scale=[width, height, 1]` (full sizes against
the ±0.5 unit quad; `z` scale 1 — pull is extras, not scale). BQG `TRAN/ROT`
then animate this node's TRS in G6 with no geometry rebuild.

**Extras schema** (the contract G7/G8 consume; keep flat-ish, JSON-native):

```json
group node:  {"billboardGroup": {"name": "...", "shader": "...",
  "cutOff": false, "depthTest": true, "depthWrite": false,
  "occlusion": false, "drawOrder": 0.5,
  "facingCone": null | {"which": 3, "cos": [ciV, coV, ciH, coH]},
  "viewCone":   null | {...}, "distance": null | {"kind": "LINE", "near": 0, "far": 0}}}
quad node:   {"billboardQuad": {"name": "...", "facing": "AAX", "facingCode": 1,
  "worldSize": true, "pull": 0.3, "cutOff": true,
  "colour": [255, 255, 255, 255],
  "facingCone": {"which": 3, "cos": [...]}, "viewCone": null,
  "distance": null, "sizePair": [1, 1, 1, 1],
  "texture": {"mode": 0, "corners": [[0,0],[1,0],[1,1],[0,1]], "offset": [0,0]},
  "shown": true}}
```

`drawOrder` via the existing `draw_order()` helper (`p3d_gltf.py:572-580`,
clamped 0..1 like mesh extras at `:1471-1473`) — SPEC §2.1 says the game
clamps it; FORMATS notes billboards are not sorted by it, so it is data, not
a viewer sort key (G8). Missing shader: the game warns and uses shader
`error` (§2.1); `Builder.material` already falls back via
`shader_from_name` (`p3d_gltf.py:1246-1252`) — record the missing name in the
group extras and in `report.missing_textures`-style reporting rather than
inventing an `error` shader lookup.

**Report:** add `billboards: int` (groups) / count quads in `Report`
(`p3d_gltf.py:1107-1127`) + a `lines()` entry (1129-1161) modelled on the
shadow-decal line (1157-1160), so exports *say* billboards went in. This also
removes billboards from the `missing_drawables` bucket (1152-1154) once G5
lands — update that line's wording only if particles remain its sole tenant;
check before editing the string (tests may match it).

### G5 — composite/standalone/sky integration

* `Builder.composite` (`p3d_gltf.py:1636-1648`): insert a billboard lookup
  between skin and composite:
  `bb = self.lib.find("billboard", part, own); if bb: self.billboard(bb, at); continue`.
  Lookup is **name-based, kind-agnostic** (except the existing shadow skip at
  `:1633`): the billboard part kind code is unknown (Q1), and `p3d.py:436`'s
  kind map should gain the true code once read from a file — do not hard-code
  a guess. Prop-state visibility already works: `hidden` set from
  `states_of` (`p3d_gltf.py:1616-1619`) filters by part name before lookup.
* `_has_model` (`p3d_gltf.py:2466`): add `"billboard"` to the accepted kinds
  tuple, so billboard-only composites export in models mode.
* Models mode loose pass (`p3d_gltf.py:2742-2778`): after the mesh loop, add
  a billboard loop mirroring it — `main_chunks(BILLBOARD)`, skip when
  `--only` excludes it or when its name is in `_composite_parts(lib)`
  (`p3d_gltf.py:2447-2458`, already kind-blind), `tops.append((name,
  b.billboard(ref)))`, then the existing `_lay_out` (2779) places it.
  **Sky composites must not double-emit**: sky parts go through `composite()`
  (via `b.sky`, `p3d_gltf.py:2760-2764`) and their names are in
  `_composite_parts`, so the loose pass skips them automatically.
* Map mode: nothing new structurally — placed props and world geometry reach
  billboards through `composite()` (G5 first bullet). Street-lamp flares on
  placed lamp props and car lights on vehicle composites come in that way.
* Sky: in `Builder.sky` (`p3d_gltf.py:1957-1959`) the depthWrite=false sweep
  runs over mesh primitives under the sky top — extend the same sweep to
  billboard materials under the top (their group extras already carry the
  words; the sweep is for Blender's benefit). No change to `PTRN_` posing:
  billboard nodes hang on the joint nodes `composite()` already creates
  (1635 `at`), so hour posing moves them for free.
* `region_of`/`shaders_used` (G3.4) — optional.

### G6 — `BQG` animation export

**Where:** `Builder.animation()` (`p3d_gltf.py:2078-2145`) and `pose()`
(`p3d_gltf.py:1930-1949`). Both currently require skeleton-copy nodes
(2094-2095 / 1932-1934). Add a billboard path *before* the skeleton path
returns False:

```python
def _billboard_animation(self, ref) -> bool:
    """A BQG animation (type "BQG"): its groups name quads. For each quad node
    found by name (the nodes Builder.billboard made, registered in
    self.billboard_nodes {lower name: node}), write TRAN/ROT/WDT/HGT as
    glTF translation/rotation/scale tracks (WDT/HGT are full sizes -> scale
    x/y against the unit quad), and VIS/CLR/DIST/FSF/OFF as key lists in the
    quad node's extras["bqg"] (see schema). True when any quad matched."""
```

Registration: `Builder.billboard` records `self.billboard_nodes[name.lower()] =
(node, group_ref)` — but the same group placed many times (map instances)
creates many node sets; `animation()` today binds to *one* best skeleton copy
(2094). For billboards the sane v1 rule, matching `BQG_` controller naming
(SPEC §5): apply a `BQG` animation to the nodes of the group its controller
drives — resolve via the group's `0x121204` controller list (G2) →
controller `fields["animation"]` == this animation's name → that group's quad
nodes (all placements). Fallback when no controller list names it: first
matching quad-node set. Document the choice; the common case (vehicle file,
sky file, one placement) is unambiguous either way.

Channel mapping (all keys via `p3d.channel_keys`, which already handles every
type — §2.1; sampling semantics incl. STEP mode and bool toggles live in
`portal/tools/anim_sampler.py` header rules, reuse `Animation.value` where a
bake is needed):

| Channel | glTF track | Notes |
| :--- | :--- | :--- |
| `TRAN` (Vector 2/3DOF) | `translation` on quad node, `pos()`-mirrored | via `_vector_keys` (`p3d_gltf.py:2148-2163`) which already re-expands 1/2DOF constants |
| `ROT` (Quaternion) | `rotation`, `rot()`-mirrored, sign-continuity loop as at `p3d_gltf.py:2113-2119` | |
| `WDT`, `HGT` (Float1) | `scale` = (W, H, 1) merged when both present; single channel scales one axis (other axis from rest scale) | full values — **no halving** against ±0.5 quad (halving trap, G1) |
| `VIS` (Boolean) | extras `bqg.VIS`: `[[frame, shown], …]` expanded from toggles (`channel_keys` bool return + `fields["starts on"]`, `p3d.py:921-929`) | Blender keys hide/scale from it (G7); viewer clock samples it (G8). *If* SPEC-005 item-3 visibility-as-scale lands first, prefer emitting scale-0 keys instead — check `Builder.animation` then-current behaviour and do not emit both. |
| `CLR` (Colour) | extras `bqg.CLR`: `[[frame, [a,r,g,b]], …]` (bytes 0–255 as `channel_keys` returns, `p3d.py:948`) | no standard glTF vertex-colour track exists |
| `DIST` (Float1) | extras `bqg.DIST`: `[[frame, pull], …]` | pull is facing-dependent; cannot be a node track |
| `FSF` (Integer) | extras `bqg.FSF`: `[[frame, n], …]`, clamped at export to strip frames (§5) | |
| `OFF` (Float2) | extras `bqg.OFF`: `[[frame, [u,v]], …]` | |

Animation-level: name from `fields["name"]`; `extras.loops` when cyclic
(precedent `p3d_gltf.py:2141-2142`); frame rate `fields["frame rate"]`
(30). `play_settings`/`controller_play` interplay: `BQG` controllers are
`ANIM`-mode in practice (SPEC-011 via `p3d_gltf.py:628-640`) — reuse
`play_settings` (2082-2086) unchanged; prop-state `played()` resampling
(2132-2134) applies to TRS tracks only, extras tracks keep raw frames +
the Play applied by consumers — or resample extras through `played()` too
when a Play exists. Pick resampling extras (single consumer rule: extras
frames are *scene* frames/rate), document in the extras schema comment.

**Hour pose (sky):** in `Builder.sky` after the `PTRN_` pose
(`p3d_gltf.py:1962-1966`), pose each sky billboard group by its `BQG` at
`frame = hour × FRAMES_PER_HOUR` using `anim_sampler.Animation.value(group,
param, frame)`: bake `CLR` → rewrite that quad's `COLOR_0` (via the LINEAR16
conversion) and set material base colour fallback if no `COLOR_0` path is
taken; bake `VIS` false → `shown: false` in extras (viewer/Blender skip) —
do **not** delete the node (the day animation may still be wanted; with
`hour` set, `PTRN_` is already suppressed from animations at
`p3d_gltf.py:2783-2784`, and `BQG` tracks must be suppressed the same way —
`self.posed.add(id(anim.chunk))` precedent at `:1966`). `WDT/HGT/TRAN/ROT`
bake into node TRS at that frame by the same sampling. Without `hour`, emit
the tracks (G6 above) and the rest pose is as stored — matching how
`PTRN_sky` behaves today (`FORMATS.md:1087-1089`).

**Unmatched counting:** after G6, a `BQG` animation matching quads returns
True and no longer inflates `unmatched_animations` (2786). A `BQG` for a
group not in the export still counts — correct.

### G7 — Blender in-scene script (`blender_export.py`, the `OPEN_SCRIPT` half)

All changes inside `OPEN_SCRIPT` (starts `blender_export.py:1491`), in the
style of `particle_looks` (`:2043-2128`) and `game_looks` (`:2131-2184`), and
defensively: wrap the new function in the same try/except+traceback pattern
(`finish()` calls each look the same way, `:2195-2198`).

1. **Selection:** `billboards = [o for o in scene.objects if own(o,
   "billboardQuad")]`. This is disjoint from particles
   (`own(o,"billboard")`, `:2048`) by construction. Nested extras may arrive
   as a dict or a JSON string depending on importer version — normalise:
   `bb = own(o,"billboardQuad"); bb = json.loads(bb) if isinstance(bb,str)
   else bb` (`json` is already imported in the script, `:1497` in the
   `import bpy, json, …` line). Same for `bqg` extras.
2. **Facing constraints** (per `bb["facing"]`, using the same
   camera-following empty pattern as `particle_looks` `:2051-2067` — one
   "face this camera" empty copying the active camera's rotation, so cutscene
   multi-camera handling comes free):
   * `AAX`: `COPY_ROTATION` from that empty, `owner_space="LOCAL"`,
     `mix_mode="BEFORE"` exactly as particles (`:2070-2073`). Pull/`DIST`:
     offset along local +Z is *not* expressible by rotation copy; v1 leaves
     pull to extras (documented), or keys `location.z` from `DIST` track
     with a driver — stage it: extras-only in v1 like `FSF/OFF` below.
   * `YAX`: yaw-only tracking. Blender has no yaw-only copy-rotation; use a
     `DAMPED_TRACK`/`TRACK_TO` constraint to the camera empty with
     track-axis −Z/up Y — but that also pitches. Acceptable v1 approximation
     or leave `YAX` static with extras? **Decision for implementer:** try
     `COPY_ROTATION` with euler-order masking is not available; the honest
     v1 is Track-To (upright approximated by locking the empty's pitch via a
     second empty that copies only Z rotation — `COPY_ROTATION` on a
     dedicated euler channel *is* possible by copying to an empty parented
     with rotation constrained… ). Simplest robust: driver-free approach —
     parent the quad to a per-quad empty carrying a `COPY_ROTATION` (Z
     euler only via `use_x/y=False` flags on the constraint? Blender's
     Copy Rotation has per-axis checkboxes in the UI; via Python:
     `c.use_x = c.use_y = False`). Yes — `CopyRotationConstraint.use_x/y/z`
     exist; set only `use_z` (Blender Z-up: yaw is Z). State this in the PR
     and test with fakes (T8). `XAX`: same with only `use_x`… in Blender
     space XAX-about-world-X maps to the corresponding Blender axis after
     the glTF importer's axis conversion — **verify empirically in-scene**;
     flag as the riskiest item in G7.
   * `NOAX`: nothing.
   * `LXAX`/`LYAX`: no constraint expresses "rotate about own axis by the
     angle that faces the camera" without a driver. v1: leave static, keep
     extras; documented limitation (9+1 quads in the whole game). A driver
     expression is possible (`atan2` over the object's matrix vs camera
     matrix) but risks dependency cycles with animated parents — defer.
3. **`BQG` extras playback** (when `own(o,"bqg")` present):
   * `VIS`: key `hide_render` (and `hide_viewport`) at expanded frames —
     stepped, values from G6 extras.
   * `CLR`: the particle pattern verbatim (`:2074-2077`): set `o.color`,
     `keyframe_insert("color", frame=…)`. Works because `particle_looks`
     also rewires materials to multiply by object colour — billboard
     materials need the same rewiring. Reuse: factor the material-rewire
     loop (`:2081-2127`) to accept both particle and billboard objects, or
     call a shared helper. Note `o.color` is linear — extras bytes must be
     converted `/255` then linearised like the exporter's `LINEAR16`
     (Blender-side: use the same sRGB→linear approx the script already uses
     elsewhere, or store `CLR` extras already-linear floats from G6 —
     **prefer storing linear floats in extras for CLR** to keep one
     conversion site in the exporter; decide in G6 and write it down).
   * `DIST`/`FSF`/`OFF`: v1 extras-only (present in the .blend as custom
     properties, commented in code). `OFF`/`FSF` would need per-quad
     material duplication (shared-material hazard) — defer explicitly.
4. **Collections:** add `"Billboards"` to the `groups` dict in `game_looks`
   (`:2152-2153`) and an `elif own(o, "billboardQuad"):` branch beside the
   particle branch (`:2171-2172`), shown by default (`off` dict `:2179`
   unchanged for it).
5. Additive/depth: no new code — `game_looks` already applies `add_light` /
   `see_through` from material extras (`:2138-2149`), and billboard materials
   carry `blend:"add"` from G4.

### G8 — Viewer: dynamic billboard pass, then a `BQG` clock

File: `portal/website_kit/index.html`. Stage 1 (rest pose, facing+cones) is
the §7.4 core; stage 2 (clock) is separable and flagged.

**Collection (at load):** in the node walk (`index.html:5432-5456`), detect
`n.extras?.billboardQuad`. Do not push these into `draws` (they would be
drawn static *and* by the new pass, and would pollute fit bounds): push
`{node extras (quad+group merged at export? viewer walks parents — carry the
group extras down the walk), worldMatrix, prim (for texture/material),
centre}` into a separate `billboards[]` list, and skip their subtree's mesh
bounds (like `marks.ocean`, `:5445`). Skinned-node caveat mirrors `:5439`:
billboard nodes are never skinned, hierarchy applies normally. Hidden
subtrees (`marks.hidden`, `:5436`) still skip billboards inside them — a
far-away stand-in prop's lamp glow correctly disappears with it.

**Per-frame corner rebuild (stage 1), in glTF space.** Add a small dynamic
program reusing `VIEW_FS` with `uModel = identity` and a dynamic
position buffer (4 verts/quad, `TRIANGLES` via index buffer shared), or a
per-quad VAO with `bufferSubData` — counts are tiny (≤686 quads in all game
files; a city scene has lamp/car quads in the hundreds). Camera basis is
already computed per frame: `eye`, `fwd`, `right`, `up`
(`index.html:5501`, `5510-5511`), view matrix at `:5512-5514`.

```js
// glTF space throughout: pos() mirroring happened at export; do NOT
// transplant game-space cross orders. All bases below are right-handed.
function billboardCorners(B, eye, right, up, fwd) {
  const P = worldPos(B.world);                 // translation column
  const dist = len(sub(P, eye));
  let fade = groupFade(B);                     // stage1: 1 (see G9 for occlusion/TOD)
  let size = 1;
  // cones (§4) — facing frame = rotation cols of B.world; view frame =
  // (right, up, -fwd). Degenerate projection -> c = 0 (Q7).
  if (B.cutOff) { ...compute Pq, Q, fade *= Pq*Q*distFade(B,P,eye);
                  size = (b+(a-b)*Pq)*(d+(c2-d)*Q); }
  if (fade <= 0 || size === 0 || !B.shown) return null;
  const hw = B.halfW * size, hh = B.halfH * size;
  switch (B.facingCode) {
    case 1: { // AAX
      const toCam = unit(sub(eye, P));
      const C = add(P, mul(toCam, B.pull));
      let w = hw, h = hh;
      if (!B.worldSize) { const depth = dot(sub(P, eye), fwd); w *= depth; h *= depth; }
      return [C-R*w-U*h, C+R*w-U*h, C+R*w+U*h, C-R*w+U*h];   // UV pair order §2.4
    }
    case 3: { // YAX — own rotation first, yaw second; parent rot/scale ignored
      const toCamH = unit([eye[0]-P[0], 0, eye[2]-P[2]]) || [0,0,1];
      const Rr = unit(cross([0,1,0], toCamH)), Uu = cross(toCamH, Rr);
      const M = mul(basisMatrix(Rr, Uu, toCamH), B.ownRotOnly); // column-vector order
      return flatQuad(M, P, hw, hh, B.pull);
    }
    case 2: { /* XAX: same with level dir in Y/Z, axis (1,0,0) */ }
    case 4: case 5: { // LXAX/LYAX about own axis — see pseudocode below
    }
    default: { // NOAX: flat quad in world placement
      return flatQuad(B.worldRot, P, hw, hh, B.pull);
    }
  }
}
flatQuad(M, P, hw, hh, pull) =
  [ (±hw, ±hh, +pull) corners transformed by M, + P ]  // +Z in glTF local = toward
                                                       // the viewer side after mirroring;
                                                       // game-space −z pull maps to +z here.
                                                       // VERIFY with the NOAX identity test (T10).
```

`LXAX`/`LYAX` (stage 1, own rotation = rotation part of `B.world`):

```js
// LYAX: axis a = ownY; reference r = ownX. LXAX: a = ownX; r = ownY (Q3).
const a = axisOf(B.world, B.facingCode === 5 ? 1 : 0);
const r = axisOf(B.world, B.facingCode === 5 ? 0 : 1);
const toCam = unit(sub(eye, P));
let proj = sub(toCam, mul(a, dot(toCam, a)));
if (len(proj) < 1e-6) return flatQuad(B.worldRot, P, hw, hh, pull); // edge-on: keep own
proj = unit(proj);
const ang = Math.atan2(dot(cross(r, proj), a), dot(r, proj));
const M = mul(axisAngle(a, ang), B.worldRot);
return flatQuad(M, P, hw, hh, pull);
```

**Colour/fade:** multiply the prim's base colour (uniform `uBase`) by fade —
all four components (SPEC §3.1 step 7: alpha too). `COLOR_0` stays in the
static attribute; if `CLR` baking (G6 hour pose) rewrote it, it is already
the hour colour. Stage-2 `CLR` track multiplies additionally.

**Depth:** per group, before drawing its quads: `depthMask(group.depthWrite)`;
if `!group.depthTest`, `gl.depthFunc(gl.ALWAYS)` for those quads then restore
`LEQUAL` (`index.html:5524`). Additive blending already per-material
(`p.add`, `:5541`) — billboard prims carry it via G4 materials. Draw
billboards after the blend pass (`pass(true)`, `:5558-5559`), sorted
far-to-near by centre distance like `seeThrough` (`:5537`) — *not* by
`drawOrder` (FORMATS:743). `twoSided` is guaranteed by G4's material variant,
so culling state is moot (`:5542`).

**Stage 2 — `BQG` clock (separate PR/commit):** viewer gains a playhead for
billboard nodes only: `t = (now - start)/1000 * 30` frames (animations are
30 fps, SPEC §5); sample extras tracks (`VIS` step, `CLR` lerp byte-wise,
`DIST`, `FSF`/`OFF` ignored — UVs are baked, see G6) and glTF TRS tracks for
billboard quad nodes (implement a minimal sampler for translation/rotation/
scale targeting billboard nodes only — do not attempt general glTF animation
playback in this step; `index.html:5491` text updated accordingly). Loop when
`extras.loops` or animation `cyclic`. This is what makes police flashers
blink and the moon appear in the viewer (SPEC §7.4). Sampling rules (STEP vs
blend, bool toggles already expanded at export) must mirror
`anim_sampler.py` — cite it in a comment.

### G9 — big-city path, sky-at-infinity, occlusion staging

* **Big path:** exclude billboard draws from `viewerBigScene` inputs
  (`index.html:5478-5479` builds `draws` before it; G8's separate list is
  never passed in) and draw the G8 dynamic pass also when `big` is set —
  after `big.draw(...)` (`index.html:5553-5556`), same depth/blend state
  hygiene. Sky quads in a city scene: the sky node is scaled to reach past
  the city (`p3d_gltf.py:2828-2830`); billboard world positions under it
  inherit that scale — acceptable v1 (sun stays on its joint direction).
* **`followsCamera`:** sky billboards "take the camera's whole position"
  (`FORMATS.md:760-762`) while sky meshes take only x/z. Viewer v1: when a
  billboard's ancestor chain includes a node with `extras.followsCamera`
  (exported at `p3d_gltf.py:2831`), recompute `P = eye + (P − skyCentre)`
  per frame (i.e. offset by eye delta). Implement behind the G8 world-pos
  function so non-sky quads are unaffected. (The dome/meshes' x/z following
  is **not** implemented in the viewer today either — billboards-only is the
  §7.4 scope; note it, don't fix the dome here.)
* **Occlusion groups (§3.4):** stage A (v1, with G8): draw with depth test
  off (group word) and fade 1 — flares visible through buildings; document
  in code comment + FORMATS. Stage B (optional, later): WebGL2
  `ANY_SAMPLES_PASSED` query per occlusion group per the SPEC §3.4 recipe
  (square ±0.1×depth around first quad centre, area × samples × 0.95) —
  needs a query render of a depth-only square; sizeable, and the
  frame-lag *(check)* in SPEC §3.4 applies. Do not block G8 on it.
* **TOD factor *k*:** no data in glb → fade contribution 1 in v1 for
  non-occlusion groups. If a future export carries scene hour extras (it
  already does: `_scene_extras`, `p3d_gltf.py:2789` — check what it writes),
  a viewer-side day/night fade for `BLMD` glows is a *new* behaviour not in
  SPEC §3.1's evidence — leave as open question Q2, do not invent.

### G10 — classification (portal side)

* `game_assets._p3d_info` (`portal/tools/game_assets.py:210-211`): add
  `0x17006` to the models set (`top & {0x10000, 0x10001, 0x17006}`) so
  billboard-only files classify as models; row facts then carry
  `"p3d": "models"` and `blender_export.areas` (`:86`) keeps the area.
* `blender_export.MODEL_CHUNKS` (`:796`): add `P3G.BILLBOARD`.
  `_moves_only` (`:800-805`) then treats billboard files as showable.
  `inspect` (`:894`, `:907-912`, `:927`): count billboards; when present (and
  no skins/meshes), kind `"models"` with a parts line like
  *"3 billboard groups (camera-facing glows and markers)"*; include in the
  `blender` bool (`:927`).
* `cant_show` (`:827-859`): no code change needed once `P3G.export` succeeds
  on billboard-only files (G5 loose pass) — verify by test (T12).

### G11 — docs and export version

* `FORMATS.md`: new **Billboards** section (own words from SPEC §2, §3.2, §5):
  chunk table (§1.1 above), six facings, cones/size-pair in one paragraph,
  `BQG` channel table, exports' extras schema (link G4), and the viewer/
  Blender behaviour staging. Place it after *Particle systems* (its current
  `billboard:true` text at `:1269-1273` must be disambiguated: rename in
  prose to "particle squares" there). Remove/rewrite the two left-out
  statements (`:1083-1084`, `:1239-1241`) — the second also lists shadow
  volumes/collision which remain left out; keep those words.
* `p3d_gltf.py` header "What goes where" (`:32-68`): add a Billboard line
  (group → quads on joints, extras schema pointer). Bump `EXPORT_VERSION`
  13→14 (`:107`) with a comment entry; update
  `portal/tests/test_p3d_gltf.py:2563` (`== 13` → `== 14`) — the
  `city_current` machinery (`blender_export.py:1459-1466`) then forces city
  re-export automatically, which is the desired behaviour (old city exports
  lack lamp glows).
* Answer SPEC-007's open *(check)*s only if the implementer's file reads
  settle them (Q-list §7); otherwise add questions under SPEC §7
  "Questions from the implementer" per `docs/AGENTS.md:91-93`.

### G12 — Xbox §6 functions (research only in this note — do not match here)

Status per `docs/function_guide.json` (xb bin; line = `"va"` line, status at
+5): **1 matched, 25 open.** SPEC §6 also lists 4 "not looked at yet"
functions. Ordered as SPEC §7.5 suggests (small first), with the PC-twin
caveat of §3.1 — for each, the implementer's first step is
`python portal/agent.py packet pc <pc-twin>` / queue search, *not* xb work:

| VA (xb) | Bytes | Role (SPEC §6) | Guide |
| :--- | ---: | :--- | :--- |
| `0x00279660` | 78 | facing code → number (§2.2) | open (`:6178`) |
| `0x002796B0` | 52 | cone code BOTH/VERT/HRZT → 3/1/2 | **matched** (`:6187`) |
| `0x00279980` | 84 | distance fade LINE (§4) | open (`:6205`) |
| `0x002796F0` | 648 | one cone pair in a frame (§4 step 2) | open (`:6196`) |
| `0x0027C110` | 96 | billboard-object loader ctor (chunk 0x17006) | open (`:6349`) |
| `0x0027C1B0` / `0x0027C560` | 75 / 161 | plain / cut-off group ctors (0x94 / 0xc8) | open (`:6358`, `:6376`) |
| `0x0027A260` / `0x0027A950` | 187 / 127 | plain / cut-off quad ctors (0xc4 / 0x108) | open (`:6286`, `:6304`) |
| `0x002799E0` | 353 | flat quad in a frame + pull (NOAX end) | open (`:6214`) |
| `0x00279B50` | 293 | AAX quad | open (`:6223`) |
| `0x00279C80` / `0x00279D30` | 175 ea | XAX / YAX | open (`:6232`, `:6241`) |
| `0x00279DE0` / `0x00279F90` | 419 / 406 | LXAX / LYAX | open (`:6250`, `:6259`) |
| `0x0027A130` | 208 | strip frame pick + texture offset | open (`:6268`) |
| `0x0027A210` | 9 | `BillboardQuadGroup::vfunc_17` — plain group cones = 1 | open xb (`:6277`); PC twin verified (§3.1) |
| `0x0027A350` | 1528 | one quad per frame (§3.1 steps 2–7) | open (`:6295`) |
| `0x0027A9D0` | 433 | `BillboardCutOffQuad::vfunc_08` — fade/size (§4) | open (`:6313`) |
| `0x0027B010` | 87 | `BillboardObject::vfunc_10` — container draw | open xb (`:6322`); PC twin verified |
| `0x0027B0A0` | 1744 | reads one quad (§2.2–2.6) | open (`:6331`) |
| `0x0027BC00` | 1294 | occlusion test (§3.4) | open (`:6340`) |
| `0x0027C2C0` | 663 | `BillboardQuadGroup::vfunc_08` — draws a group (§3.1) | open xb (`:6367`); PC twin verified |
| `0x0027C670` | 1672 | reads a group (§2.1) | open (`:6385`) |
| `0x0027CD00` | 118 | `BillboardObjectLoader::vfunc_06` | open xb (`:6394`); PC twin verified |
| `0x002A8190` | 583 | `BillboardQuadGroupAnimationController::vfunc_09` — BQG channels (§5) | open (`:6403`) |
| not in §6 table | — | `BillboardQuad::vfunc_07` (1166), `BillboardQuadGroup::vfunc_10` (96) + `vfunc_13` (540), `BillboardCutOffQuadGroup::vfunc_17` (460) — "not looked at yet" (SPEC §6) | check guide/PC queue separately; PC `vfunc_10` twin verified (§3.1) |

Reading order for the eventual matcher (small, self-contained first):
`00279660` → `00279980` → constructors (`0027C110`, `0027C1B0`, `0027C560`,
`0027A260`, `0027A950`) → cone pair `002796F0` → quad builders
(`002799E0`, `00279B50`, `00279C80/D30`, `00279DE0/F90`) → loaders/readers
(`0027B0A0`, `0027C670`, `0027CD00`) → per-frame (`0027A350`, `0027A9D0`,
`0027C2C0`) → occlusion `0027BC00` → controller `002A8190`. Each match's
`// what:` from its guide entry (full texts at the lines above), per SPEC §7.5.

---

## 6. Test cases (existing style)

Style rules to follow: synthetic files only, built with the helpers in
`portal/tests/test_p3d.py` (`chunk/text/p3d/prim_group`, `:13-35`) and
`portal/tests/test_p3d_gltf.py` (`export/read_glb/values/skeleton/composite/
mesh`, `:17-69`; sky builder `sky_file()` `:1397-1416`); Blender-script tests
exec `BX.OPEN_SCRIPT` against `FakeObject` fakes (`test_p3d_gltf.py:2045-2155`,
`:2148-2151`); viewer tests are Playwright e2e with screenshot pixel asserts
(`portal/tests/test_frontend_e2e.py:1024-1053`). Run:
`python -m pytest portal/tests -q` and `python portal/scripts/check_repo.py`
(`AGENTS.md`, "Other work").

**`test_p3d.py` (G1/G2):**

* **T1 — group/quad fields, sun-sized.** Build one `0x17006` (version 0,
  "sunShape", shader "sun", cut 0, depth-test 1, depth-write 0, occlusion 0,
  1 quad) with a `0x17005` (width **556.6**, height 200.0, facing `AAX\0`
  stored as u32, colour word `0xFF112233`, pull 0), `0x17007` identity,
  `0x17009` corners (0,0)(1,0)(1,1)(0,1) offset (0,0). Assert `NAMES` strings
  for all nine ids via `walk` names; `fields()` dicts exact; `billboard()`
  gives `half_width == 278.3`, `facing_code == 1`, no cone keys (plain quad).
* **T2 — facing enum + unknown.** Parametrize fourccs
  `NOAX/XAX/YAX/LXAX/LYAX/AAX/ZZZZ` → codes 0,2,3,4,5,1,1(raw kept).
* **T3 — cut-off quad cones.** Cut-off quad with `0x1700A` which=`BOTH`,
  angles (20°,30°,35°,65°) in radians → `mask==3`, `cosines ≈ cos` of each;
  `0x1700D` (1,1,1.3,1.3) round-trips; plain quad carrying a stray `0x1700D`
  still surfaces size pair but *no* cones from `billboard()` (not cut-off);
  cone chunk with which=`XXXX` → mask 0.
* **T4 — texture modes.** Corners random (1,0)→3, (0,1)→4, (1,1)→5,
  (0,0)→0; strip chunk (random 0, frames 4, first 9) → mode 1 and
  `first frame` clamped only in aggregator output (9→4) if clamping there —
  assert whichever rule G2 documents. Short strip chunk (missing u16s) →
  `fields()=={}` not an exception (existing `fields` tolerance).
* **T5 — group cut-off + controllers.** Group cut-off=1 with `0x1700A` at
  group level and a `0x121204` list holding one `0x121201` BQG controller →
  `billboard()` group keys present; `dump()` contains `Billboard Quad`.

**`test_p3d_gltf.py` (G3–G6, G10/G11):**

* **T6 — indexing.** `lib.find("billboard", "sunShape")` returns the group
  (case-insensitive, per `find`); a group named `""`-adjacent version bytes
  does not collapse onto key 0 (regression for the `chunk_name` trap).
* **T7 — emission core.** Composite with a mesh part + billboard part
  (`billboard()` helper building G1's chunks): exported doc has the quad
  node under the joint node, unit-quad mesh (positions ±0.5, UVs =
  `(u+off, 1−(v+off))` asserted via `values()`, `COLOR_0` ==
  LINEAR16-converted colour, material `doubleSided` + extras
  `blend:"add"` for a BLMD-2 shader), quad extras exactly the G4 schema
  (facing/pull/cones nulls), `report.billboards == 1`, and `"sunShape"` not
  in `report.missing_drawables`. Upside-down corners variant
  (0,1)(1,1)(1,0)(0,0) → UV v-flip asserted (pairing preserved).
* **T8 — integration.** (a) Billboard-only composite exports in models mode
  (regression for `_has_model`); (b) loose top-level billboard group exports
  side by side, and the same group referenced by a composite is **not**
  duplicated (count nodes by name); (c) map mode: placed prop whose composite
  has a lamp billboard → quad node under the placed copy with instance TRS
  (reuse the `area()/record()` helpers); (d) prop state hiding the billboard
  part (`prop_states` shown=False) → quad absent.
* **T9 — sky.** Extend the `sky_file()` pattern: add a billboard group +
  composite part on the `sun` joint and a moon-lookalike on another joint,
  each with a `BQG` (241 frames; moon `VIS` keys off at frame 120, sun `CLR`
  two keys). Without hour: animations include the BQG name; quad nodes under
  the right joints (assert via `where()`-style walk, `:1419-1432`). With
  `hour=12`: no `BQG` in animations, sun `COLOR_0` == baked noon colour,
  moon extras `shown is False`; with `hour=0`: moon shown. Sun height from
  joints unchanged (existing `test_the_sun_where_the_game_puts_it` still
  passes).
* **T10 — BQG tracks.** Vehicle-light `BQG` (11 frames): `VIS` bool keys
  (starts on, toggles at 3, 6), `WDT/HGT` float keys, `DIST` keys. Assert:
  glTF animation channels target the quad node (`translation/rotation/scale`
  as applicable; scale values == full WDT/HGT), extras `bqg.VIS` expanded
  `[[0,True],[3,False],[6,True]]`-style frames, `bqg.DIST` present,
  `report.unmatched_animations == 0` for the file, and a second animation
  for a missing group still counts unmatched.
* **T11 — version bump.** Existing `test_a_city_from_before_the_occluders…`
  pattern: update `== 13` to `== 14` (`test_p3d_gltf.py:2563`); assert a
  folder stamped 13 is not `city_current`.

**Blender script fakes (`test_p3d_gltf.py`, G7):**

* **T12 — facing dispatch.** Exec `OPEN_SCRIPT` with `FakeObject`s carrying
  `billboardQuad={facing: "AAX"|"YAX"|"NOAX"|"LYAX", …}` and a fake camera;
  assert: AAX gets a `COPY_ROTATION` constraint targeting the facing empty;
  YAX gets one with only the yaw axis enabled; NOAX gets none; LYAX gets
  none in v1 (documented); and a particle object (`billboard=1, colours=[…]`)
  is still handled by `particle_looks` only (regression for the collision).
  Assert a `"Billboards"` collection is made in `game_looks` and particles
  still land in `"Effects"`.

**Viewer e2e (`test_frontend_e2e.py`, G8/G9):**

* **T13 — billboard faces the camera.** Build a glb (synthetic p3d → G4
  export) with one additive AAX quad + stub texture; open in viewer, assert
  screenshot centre pixels are additive-bright (pattern of
  `test_a_model_opens_in_the_portals_own_3d_view`, `:1024-1053`); orbit 90°
  (mouse drag as there) and assert the quad still covers centre pixels
  (facing rebuilt) while a NOAX control quad in the same file turns edge-on
  (centre pixels go dark/background). Expose `VIEWER.billboards` count for
  the assert (mirrors `VIEWER.big/draws` asserts at `:967`).
* **T14 — cones.** Car-light-style cut-off quad (facing cone 20/30/35/65°):
  camera behind the light → visible; camera in front → centre pixels dark.
  (Two viewer loads or one drag-orbit with pixel checks — keep to the
  existing screenshot style, no new harness.)
* **T15 — big scene exclusion.** City-view test (`:963-986` pattern): billboard
  draws do not break fit (`VIEWER.shown` sane) and a lamp glow is present in
  pixels at street level. Keep this one loose — the existing city test's
  exact 9002-count assert (`:967`) will need its number updated when city
  exports gain billboards; flag that in the PR.

**Docs (G11):** no test home exists for FORMATS prose; the repo check
(`check_repo.py`) plus a grep that "billboards themselves are left out"
(`FORMATS.md:1084`) is gone and a `Billboards` heading exists.

---

## 7. Open questions for the implementer (SPEC §7 "Questions from the implementer" is currently *none yet*, SPEC line 387)

* **Q1 — Composite part kind code for billboards.** Not in SPEC-007 or
  FORMATS (cf. particle kind 4). Read it from the user's files
  (`composite_prop(ref.data, k)[1]`, `p3d_gltf.py:556-562`) across the six
  sky joints and a car composite; then name it in `p3d.py:436`'s kind map and
  FORMATS:299. G5's name-based lookup makes this non-blocking.
* **Q2 — TOD factor *k* and the "looks like fog" render setting** (SPEC §3.1
  *(check)*s). What sets `d3dExtTODFactor`'s *k* / on-switch? Is the third
  render state fog? Until known, G8/G9 render group fade = 1 (occlusion
  aside). The Xbox reader functions in G12 (`0027C2C0`, `0027BC00`) are where
  this gets answered — a matcher, not the exporter implementer.
* **Q3 — `LXAX` reference axis and `XAX` exact construction** (SPEC §3.2
  *(check)*s). G8 assumes LXAX measures from own Y; verify against
  `0x00279DE0` in G12 or accept the assumption documented in code. `XAX`
  has no file instances — implement by symmetry, test by construction only.
* **Q4 — YAX parent rule.** "Parent's rotation and scale are not used, only
  its position" (SPEC §3.2): G8 reads this as *world position* from the full
  chain, rotation/scale discarded for corner building. If the game's
  placement stack differs (e.g. only the immediate parent's translation),
  nested-prop YAX glows (lamp on a placed prop under a rotated area node)
  would shift — verify against a placed-lamp file when implementing G8.
* **Q5 — Moon joint identity** (`FORMATS.md:766-767`). Resolve from the
  composite part→joint mapping in `Common.p3d` during G5 verification; the
  exporter must use the joint index, never the name.
* **Q6 — Occlusion number allocation + count timing** (SPEC §3.4 *(check)*s):
  who hands out +0x90 numbers ("as the sky loads"?), and is the pixel count
  this frame's or last frame's? Only matters for G9 stage B / G12's
  `0027BC00`.
* **Q7 — Cone degenerate case** (§1.2 above): projected sum near zero →
  `c = 0` assumed. Check `0x002796F0` when matched.
* **Q8 — World-size-0 distance metric** (SPEC §3.2): Euclidean distance or
  camera-space depth? No US file uses world-size 0 (all 686 are 1), so G8's
  depth choice is untestable against files — document it.
* **Q9 — Strip chunk exactness** (SPEC §2.5 is outline-only, no US file):
  is `frames`/`first` really u16/u16 after u32 random? G1 parses SPEC's
  layout tolerantly; a future file with a strip would confirm.
* **Q10 — `BQG` multi-placement binding** (G6): when one group is placed
  many times (map instances), does the game play the same `BQG` phase on
  every copy? The exporter binds tracks per quad-node set; phase sync
  across copies in Blender/viewer is an assumption to verify visually
  (e.g. blinking buoys along the coast).

---

## 8. Suggested landing order (one small PR each, per HELP_WANTED §1.11)

1. **G1+G2** (`p3d.py` parsers/aggregator + T1–T5) — no behaviour change
   elsewhere; `dump` improves immediately.
2. **G11 (docs part 1)** FORMATS Billboards section wording "exported as
   data; viewer/Blender playback staged" — or land docs *with* step 3 to
   avoid claiming playback early. Either way remove the two left-out
   sentences only when the code behind them lands.
3. **G3+G4+G5** (indexing, emission, integration + T6–T8) + `EXPORT_VERSION`
   bump (G11) turning on lamps/car lights/markers/sun in Blender files as
   static quads with full extras. This is the first user-visible win.
4. **G6** (`BQG` tracks + hour bake, T9/T10) — flashing lights and
   day/night sun/moon in Blender and in hour exports.
5. **G7** (Blender facing/playback, T12) — depends on 3–4's extras schema
   being frozen.
6. **G8 stage 1** (viewer facing/cones rest pose, T13/T14), then **G8
   stage 2** (`BQG` clock) as its own PR.
7. **G9** (big-path pass-through, `followsCamera`; occlusion stage A is
   free inside G8 — depth-test-off from extras), **G10** classification
   (can land with step 3).
8. **G12** matching when the queue/policy allows (§3.1) — research only here.

Every step: `python -m pytest portal/tests -q` +
`python portal/scripts/check_repo.py` before reporting done
(`docs/AGENTS.md:188-190` equivalent in top-level AGENTS "Other work").
