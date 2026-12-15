# SPEC-005 §6 item 3 — STEP interpolation and visibility tracks in the glTF/Blender export

Research note for the implementer. No code was changed. Sources read: `AGENTS.md`,
`docs/AGENTS.md`, `docs/HELP_WANTED.md` §1.11 and §3.3,
`docs/cleanroom/SPEC-005-animation-drawing-renderer.md` §1–2 and §6 item 3 (plus its
"Questions from the implementer" answers), `portal/tools/p3d.py`,
`portal/tools/p3d_gltf.py`, `portal/tools/blender_export.py`,
`portal/tools/anim_sampler.py`, `portal/tools/cutscene.py` (the cutscene lane of the
Blender export), and the tests named in §5. Behaviour claims below were also verified
by running a synthetic stepped-quaternion + Boolean animation through the parser,
the sampler and the exporter (§2.6).

Lane items tracked: HELP_WANTED §1.11 first bullet ("STEP interpolation and
visibility in the glTF export") and §3.3 ("stepped keys are blended as if smooth,
and visibility tracks are ignored. Done: STEP keys hold their value; things that
should appear and disappear do."). The §3.3 "Fixed (18 November 2026)" note covers
prop-state looping/speed only; STEP and visibility remain open.

---

## 1. What the spec requires (SPEC-005 §1–2, §6 item 3)

### 1.1 Finding the keys (§1.1)

- A channel's key times are whole frame numbers (u16). At a frame, take the last
  key at or before it and the one after it.
- Before the first key the channel holds its first value; after the last key, its
  last value.
- Between two keys it blends linearly by frame position, **unless** the channel's
  Channel Interpolation Mode chunk (`0x00121110`) says not to (value 0). Then it
  holds the earlier key's value until the next key: a step.
- With no mode chunk the channel blends.

### 1.2 Each kind of channel (§1.2)

- **Float1** (`0x00121100`) / **Float2** (`0x00121101`): per-component linear blend.
- **Vector1DOF/2DOF/3DOF**: unmoving components come from the three constants;
  only the moving ones are keyed and blended.
- **Quaternion** (and the two compressed forms once unpacked): slerp, always the
  shorter way — negate the second key first if the four-way dot product is
  negative; if dot > ~0.9995, straight-blend and renormalize to length 1. The
  spec calls out the time-of-day sun joint, whose keys flip sign between frames
  153 and 154 (dot = −1.0): without the rule the sun swings the long way round.
- **Colour** (`0x00121109`): each byte of the `0xAARRGGBB` word blends on its own.
- **Integer** (`0x0012110E`): blended as floats.
- **Boolean** (`0x00121108`): after the parameter a u16 starting state
  (1 = on, anything else off); then the key count and the frame numbers, and
  **no values at all**. Every key toggles the state: at a frame, the state is the
  starting state flipped once for each key at or before it.
- A channel's sub-chunks after its keys may hold the interpolation mode; anything
  else there is skipped (SPEC-005 §1.2, last line).

### 1.3 The animation as a whole (§1.3, relevant clauses)

- The Animation chunk's two floats are its length in frames and its frame rate.
- Looping (cyclic u32 = 1): a frame past the end wraps (remainder after dividing
  by the length; negatives brought back into range). Not looping: clamp to
  [0, length].
- A group belongs to a joint **by name** (through the game's name key), not by
  position in the list.
- §2 (prop states / draw distances) contributes one interaction: a prop state's
  settings (first/last frame, speed, looping — §2.1, as corrected by SPEC-009)
  already drive the exporter's `played()` resampling. Item 3 must compose with
  that resampling, not bypass it (§4.2).

### 1.4 What §6 item 3 asks for, verbatim in substance

> **glTF export:** a channel with interpolation mode 0 uses glTF's `STEP`;
> Boolean channels become a visibility (scale 0 or 1 with `STEP`), named after
> their parameter; an animation's looping and frame rate go in its extras.

Note the spec's own progress record (§6, "Questions from the implementer"):
item 1 (Boolean + Float2 reading in `p3d.py`) and item 2 (the sampler,
`portal/tools/anim_sampler.py`, including the sun sign-flip and a door's
`opening`) are **done and checked on the PC files**. Item 3 is the remaining
exporter step. Two later specs bear on targeting and are flagged where used:
SPEC-011 §3.3 lists `PVIS` frame controllers (`CompDrawVisibilityAnimationController`
— "which parts of a composite are shown"), and SPEC-102 §12 describes the game's
visibility controller as caching bool-channel pointers and 16-bit **element**
numbers indexed by animation group. Neither changes SPEC-005's export recipe;
both matter for *which node* a visibility track should target (§4.3, §6).

---

## 2. Current code behaviour, with evidence

### 2.1 Parsing — both flags survive (no loss at this stage)

- Interpolation mode: `p3d.py` registers `_interp` for `0x121110`
  (`portal/tools/p3d.py:408-409`, table at `:871`) returning
  `{"version": …, "interpolate": <u32 != 0>}`. The mode is a **child chunk of the
  channel**, not part of `channel_keys`' return tuple; callers fetch it with
  `ch.find(0x121110)` + `p3d.fields(...)`. FORMATS.md documents the chunk as
  "u32 version, u32 interpolate (−1: yes)" (`docs/FORMATS.md:254`).
- Boolean: `_bool_channel` (`portal/tools/p3d.py:382-388`, registered `:871`)
  returns `"starts on": start == 1`. `channel_keys` (`:910-955`, Boolean branch
  `:921-929`) returns `(parameter, frames, states)` where each state is
  `(state,)` **after** that key's flip. So the pre-first-key state is *not* in
  the returned values; it is `fields["starts on"]` (equivalently: the negation
  of the first returned state). Channel-kind constants:
  `QUATERNION_CHANNELS`, `BOOLEAN_CHANNEL = 0x121108` etc. at
  `portal/tools/p3d.py:110-113`.
- The sampler already combines both correctly and is the reference semantics:
  `Channel.steps` from the mode child (`portal/tools/anim_sampler.py:68-69`),
  `Channel.starts_on` (`:72-73`), stepped hold in `at()` (`:100-101`), Boolean
  flip count via `bisect_right` (`:92-94`). `portal/tests/test_anim_sampler.py:43-46`
  (stepped Float1) and `:72-77` (Boolean VIS/GLOW) pin this behaviour.
- **Verdict: the data flags survive parsing completely.** The loss is entirely
  in the exporter (§2.2–2.5). One API hazard: `channel_keys` returns neither
  `steps` nor `starts on`, so every exporter caller must query the chunk
  separately — easy to forget, and (for Boolean) the returned values alone are
  actively misleading before the first key (§4.4).

### 2.2 Main glTF animation export — `Builder.animation()`

`portal/tools/p3d_gltf.py:2078-2145` is the only path that writes ordinary
animation channels (called from `export()` at `:2785` and `sky_export()` at
`:2835`). Three defects, in the order the code meets them:

1. **Channel-type filter drops Boolean (and everything else non-TR).**
   `:2102-2104`: `if ch.id not in p3d.QUATERNION_CHANNELS and ch.id not in
   VECTOR_CHANNELS: continue` — with `VECTOR_CHANNELS = (0x121102, 0x121103,
   0x121104)` at `:131`. Boolean `0x121108`, Float1/2, Colour, Integer and
   Entity channels never reach the sampler code. (Float/Colour/Integer/Entity
   have their own non-animation consumers — face sliders in cutscenes,
   `daylight()`, `sky_colours()`, `texture_animation()` — but Boolean has
   none anywhere in the exporter.)
2. **Interpolation is hardcoded LINEAR.**
   `:2135-2136`: every sampler is emitted with `"interpolation": "LINEAR"`,
   for both the plain path and the `played()` path. The mode child is never
   consulted here — even though a correct helper already exists in the same
   file: `_smooth(data, ch)` at `:2336-2340` (finds `0x121110`, defaults True
   with no mode chunk, exactly per §1.1). It is used by the *posing* paths
   (`pose()` at `:1941`, `:1945`; `sky_colours()` at `:1909`; and inlined
   again in `daylight()` at `:2430-2431`) but not by `animation()`.
3. **No visibility emission exists.** The body only ever sets `path` to
   `"rotation"` (`:2112`) or `"translation"` (`:2123`, gated to parameters
   `TRAN`/`TRA` at `:2121-2122`). There is no `"scale"` path, no use of
   `"starts on"`, and no parameter naming in extras. The only
   `"visibility"`-adjacent code in the file is prop-state part visibility
   (`prop_states`, `:587-602`, chunk `0x08020002`) — static state selection,
   not animated Boolean tracks.

Extras today (`:2140-2142`): `{"loops": True}` only when the play is endless
or the animation header is cyclic. Looping is therefore done; **frame rate is
not recorded** in extras (times are already converted frames→seconds at
`:2130`, so playback is right, but the spec's documentary clause is unmet).

Target resolution (`:2094-2101`): groups are matched by lower-cased name
against the best skeleton copy's joint-name→node map
(`SkeletonCopy.nodes`, `:1165-1169`, built at `:1504`); a group with no joint
match is skipped (`continue`, `:2100-2101`), and if no group matches any copy
the whole animation is refused (`:2095-2096`). Composite *part* nodes are not
in this map: parts are hung on joints by `composite()` (`:1604-1649`, part
nodes created via `place_mesh()` at `:1333-1344` under a joint node). See
gap G5.

### 2.3 Prop-state / frame-controller resampling — `played()`

When a prop state or frame controller says how to play the animation
(`play_settings()`/`controller_mode()`, `:1856-1889`), key lists are rewritten
by `played()` (`portal/tools/p3d_gltf.py:694-725`) before emission
(`:2132-2134`). Its inner `at()` (`:699-706`) always lerps (or slerps when
`turn`), and `:711-712` subdivides every key span into 8 sub-steps for slowed
rotations (`speed < 1.0`) so Blender/Linear stays on the arc. There is no
step parameter anywhere in the signature. Consequences for a stepped channel
played through a prop state:

- the held value is ramped between keys instead of holding (wrong segment
  shape), and
- a slowed stepped turn is turned into an 8-step staircase ramp — the
  subdivision exists precisely to fake smooth interpolation under LINEAR.

So fixing only the sampler label at `:2136` would still be wrong on the
`play is not None` branch: the *values* must be sampled step-wise (§4.2).

### 2.4 Camera animation — `Builder.camera_animation()`

Same pattern, second site: `portal/tools/p3d_gltf.py:1681-1729` reads only
`VECTOR_CHANNELS` (`:1687`), samples TRAN/LOOK/UP through the always-lerp
`_at()` (`:2166-2176`, used at `:1712`, `:1719`), and hardcodes
`"interpolation": "LINEAR"` at `:1698`. LOOK and UP are merged into one
rotation sampler over the union of their key frames (`:1713-1724`), which
currently also **discards each channel's own mode** (the `keys` dict at
`:1685-1693` keeps only frames/values per parameter). A stepped camera
channel therefore blends. (The cutscene camera has the analogous issue,
§2.5.)

### 2.5 Cutscene lane — `portal/tools/cutscene.py`

The Blender cutscene export (reached from `blender_export.cutscene_glb`) has
the machinery but not the wiring:

- `_Tracks.add(..., step=False)` already emits `"STEP" if step else "LINEAR"`
  (`portal/tools/cutscene.py:796-812`) — proven in production for
  scale-to-nothing effect tracks (muzzle flashes, tracers, prop-state changes:
  `:471`, `:489-490`, `:550`, `:560`, `:633`, `:1325`, `:1501`), using
  `GONE = (1e-4, 1e-4, 1e-4)` (`:1249`) instead of literal 0.
- But `_joint_keys()` (`:895-927`) keeps only quaternion and TRAN/TRA vector
  channels (`:911-920`), returns `(times, values)` with **no step flag**, and
  every body/vehicle/renderable call site uses the default
  (`tracks.add(node, path, later(times), values)` at `:1536`, `:1558`,
  `:1604`; camera at `:1578` via `_camera_keys`, `:953ff`). Boolean channels
  are dropped here too.
- Face sliders: `slider_keys()` (`:824-852`) + `shape_weights()`/
  `_value_at()` (`:855-883`) always lerp Float1 values, and `weights()`
  hardcodes LINEAR (`:820`). A stepped EXP Float1 would blend. (Arguably
  SPEC-009's item rather than SPEC-005 §6.3's, but it is the same root cause;
  listed under G7 as secondary.)

### 2.6 Blender-export layer — no interpolation code of its own

`portal/tools/blender_export.py` contains no sampler/interpolation logic; its
docstring says "The work is p3d_gltf.py's" (`:5-6`). It delegates:
`model_glb` → `P3G.export(...)` (`:380`), `area_from_files`/`make` →
`P3G.export(lib, map_mode=True, ...)` (`:1032`), `cutscene_glb` →
`CUT.export(...)` (`:779`). Fixing `p3d_gltf.py` (and optionally
`cutscene.py`) therefore fixes the Blender exports with no change here.
Anim files with no model are routed to a stand-in skeleton by `_moves_only`
(`:800-805`) but still exported through the same `Builder.animation()`.

### 2.7 Empirical confirmation (synthetic file, run outside the repo)

A hand-built `.p3d` (in-memory, test-helper style) with one group `Root`
carrying (a) a stepped Quaternion `ROT` channel (mode child `interpolate=0`,
keys at frames 0 and 10) and (b) a Boolean `VIS` channel (starts on, flips at
frames 5 and 15), exported through `p3d_gltf.export`, gave:

- Parser: ROT `channel_keys` = identity→180° key pair; mode child fields
  `{'interpolate': False}`; `_smooth(...) == False`. VIS fields
  `{'starts on': True, ...}`; `channel_keys` = `('VIS', [5, 15], [(False,),
  (True,)])`.
- Sampler: `ROT` at frame 5 = identity (held — correct); `VIS` at
  0/5/15/29 = True/False/True/True (correct).
- Exporter: exactly **one** channel, `rotation`, interpolation **LINEAR**
  (the stepped ramp the spec forbids); **no scale channel** — VIS vanished.

`pytest` is not installed in the default Python on this machine
(`python -m pytest` → "No module named pytest"), so the existing test files
could not be executed here; the synthetic run above exercised the same code
paths directly. The implementer should run
`python -m pytest portal/tests -q` per `AGENTS.md`.

### 2.8 What is already correct (do not regress)

- Static posing honours STEP: `pose()` uses `_quat_at(..., _smooth(...))`
  and `_sample(..., _smooth(...))` (`:1941`, `:1945`; helpers `:2325-2333`,
  `:2360-2369`) — the sky at `--hour` is stepped correctly today.
- `daylight()` CLR/DIR sampling honours the mode (`:2430-2432` via `_sample`).
- `sky_colours()` Integer sampling honours it (`:1909`).
- Shorter-way quaternion handling in the export path: sign-flip correction
  against the previous key (`:2113-2118`), and `_slerp` with the 0.9995
  near-equal branch (`:2343-2357`) used by `played()`/`pose()`.
- Non-rising/duplicate frames are filtered for glTF (`:2125-2129`;
  cutscene `_Tracks.add` at `cutscene.py:797-802`).
- Looping extras (`:2141-2142`) and the `Play` machinery (passes, backwards,
  bounce, held poses; tests at `test_p3d_gltf.py:2697-2714`, `:2939-2951`).

---

## 3. Gap list

| # | Gap | Primary evidence |
|---|-----|------------------|
| G1 | `Builder.animation()` hardcodes LINEAR for every sampler; the channel's interpolation-mode child is never read on this path. | `p3d_gltf.py:2135-2136` vs existing `_smooth()` at `:2336-2340` |
| G2 | `played()` resampling always blends (lerp/slerp) and subdivides slowed turns into 8 sub-steps; no step awareness, so prop-state/controller-played stepped channels are ramped even if G1 is fixed. | `p3d_gltf.py:694-725`, esp. `:699-706`, `:711-712`; call site `:2132-2134` |
| G3 | Channel filter admits only quaternion + vector channels; Boolean (and Float/Colour/Integer/Entity) channels are silently skipped in `animation()`. | `p3d_gltf.py:2102-2104`, `:131` |
| G4 | No Boolean→visibility conversion anywhere: no `scale` path emission, no use of `starts on`, no pre-first-key baseline key, no parameter naming. | `p3d_gltf.py:2111-2137` (rotation/translation only); `starts on` read nowhere in the exporter |
| G5 | Target resolution assumes group name = joint name in a skeleton copy. PVIS visibility targets composite *parts/elements* (SPEC-011 §3.3; SPEC-102 §12 group-index→element), whose nodes are not in `SkeletonCopy.nodes`; such groups would be skipped at `:2100-2101` even after G3 is fixed. Unverified against real PVIS files — see §6 Q1. | `p3d_gltf.py:2094-2101`, `:1165-1169`, `:1504`; part nodes at `:1333-1344`, `:1629-1648` |
| G6 | `camera_animation()` hardcodes LINEAR, lerps via `_at()`, and loses per-channel mode when merging LOOK+UP into one rotation sampler. | `p3d_gltf.py:1681-1729`, `:1698`, `:2166-2176` |
| G7 | Cutscene lane: `_joint_keys()` drops the step flag and Boolean channels; `_Tracks.add(step=…)` is never fed from source data (all joint/camera call sites default LINEAR). Secondary: face-slider `weights()` hardcodes LINEAR and `_value_at()` always lerps. | `cutscene.py:895-927`, `:1536`, `:1558`, `:1578`, `:1604`; `:796-821`, `:824-883` |
| G8 | Animation extras incomplete vs item 3: `loops` is emitted, `frameRate` (and any visibility-parameter naming) is not. | `p3d_gltf.py:2140-2142` |

Count: **8 gaps** (G1–G5 are the core item-3 work in `p3d_gltf.py`; G6–G7 are
the same defect on the camera/cutscene lanes; G8 is a small documentary
completion). Bumping `EXPORT_VERSION` (`p3d_gltf.py:107`, currently 13;
consumed by `blender_export.py:1464`, `:1488`) is part of the fix checklist,
not a gap.

---

## 4. Implementer plan

### 4.0 Step zero: scan real files before choosing the visibility target (G5)

Following the pattern of the spec's earlier implementer Q&A, scan the user's
own PC files with `p3d.py`/`anim_sampler.py` and record, in the PR/spec:

1. Every Boolean channel grouped by animation type (`PTRN`, `PVIS`, `BQG`, …)
   and by parameter (`VIS`, others?). SPEC-005's earlier scan counted 1,256
   Boolean channels (starting state 1 in 1,070, 0 in 186) but did not publish
   the parameter/type breakdown.
2. For `PVIS` animations: what the group names are — joint names, composite
   part (drawable) names, or neither — and whether they match nodes the
   exporter actually creates (`SkeletonCopy.nodes` keys vs part node names).
3. How many Boolean channels sit in groups that `Builder.animation()` can
   already reach (joint-named groups in `PTRN` animations).

This decides whether visibility targeting is "the group node's scale" (simple)
or needs a part/element lookup (§4.3). Do not guess; files win over specs.

### 4.1 `Builder.animation()` — STEP for TR channels (G1, G3 partially)

In `portal/tools/p3d_gltf.py:2102-2137`:

- Compute `smooth = _smooth(data, ch)` (existing helper, `:2336-2340`) once per
  channel; emit `"interpolation": "LINEAR" if smooth else "STEP"`.
- Keep the quaternion sign-flip pass (`:2113-2118`) — harmless under STEP and
  still needed under LINEAR/`played()`.
- Do not widen the filter beyond Boolean in this change: Float1/Float2 have no
  glTF path in `animation()` today (they are consumed elsewhere per-lane), and
  adding TRS-adjacent paths for them is a separate decision (§6 Q5).

### 4.2 `played()` — step-aware resampling (G2)

Add a keyword-only `step: bool = False` parameter (existing tests call
`played(keys, Play, rate, turn)` positionally — `test_p3d_gltf.py:2702`,
`:2944-2950` — so the new parameter must not break that):

- In inner `at(frame)`: when `step`, return the last key's value at-or-before
  `frame` (first key's value before the first key) with no lerp/slerp —
  mirroring `_sample(..., False)` at `:2325-2333` and `anim_sampler` `:97-101`.
- Skip the slowed-turn subdivision when `step` (`:711-712` guard becomes
  `if turn and play.speed < 1.0 and not step`): subdividing a held value adds
  redundant keys and, worse, the current subdivision *values* are slerped.
- Marks logic (`:707-714`) needs no change: with step sampling, the value is
  constant between consecutive original keys, so emitting marks at
  bounds + interior keys and labelling the sampler STEP reproduces the game
  exactly, including a play range that starts mid-segment (`at(lo)` = held
  value) and ranges extending past the last key (held, `:706`).
- Backwards/bounce (`:713-719`): keep sampling in forward animation time via
  `at(f)` and reversing the mark order as today; the held value at each
  played frame is then the forward-time state at that frame, which is the
  only defensible reading (flagged as Q8).
- Caller at `:2134` passes `step=not smooth`.

Pseudocode sketch (illustrative only, not to be copied blindly):

```python
def played(keys, play, rate, turn, *, step=False):
    def at(frame):
        if step:
            held = keys[0][1]
            for f, v in keys:
                if f <= frame: held = v
            return held
        ... existing lerp/slerp ...
    ...
    if turn and play.speed < 1.0 and not step:
        ... existing subdivision ...
```

### 4.3 Boolean → visibility scale (G3, G4, G5)

In `Builder.animation()` (`:2102-2137`), add a Boolean branch before/alongside
the quaternion/vector branches:

- Read `param, frames, post_states = p3d.channel_keys(data, ch)` and
  `starts_on = p3d.fields(data, ch)["starts on"]`.
- Build the full key list **including the pre-first-key state** (see trap in
  §4.4): conceptually `[(0, starts_on)] + [(f, s) for f, s in zip(frames,
  post_states)]`, dropping the synthetic key when the first flip is at
  frame 0 (the flip key already carries the correct state at t=0), and
  handling the no-keys case as a single constant key (§4.5).
- Map state → scale vector: on = `(1.0, 1.0, 1.0)`, off = `(0.0, 0.0, 0.0)`
  per the spec's wording — subject to Q2 (cutscene precedent uses 1e-4,
  `GONE`, `cutscene.py:1249`) and Q4 (node rest scale).
- Emit with `path="scale"`, `kind="VEC3"`, `"interpolation": "STEP"`
  (always — Boolean is inherently stepped; its own mode child, if any, should
  not soften it).
- If `play is not None`, route through `played(..., step=True)` with the
  synthetic baseline included in `keys` *before* resampling, so a play range
  starting after some flips samples the right state.
- Naming: record the parameter where glTF allows it — most plausibly
  `channel["extras"] = {"parameter": param}` and/or an animation-extras list.
  Decide per Q3; do not rename nodes.
- Target node: start with the existing group→joint-node resolution
  (`:2099-2101`). If the §4.0 scan shows PVIS groups naming parts/elements,
  extend resolution: build a name→node map for the chosen copy's subtree
  (joint nodes plus part nodes created by `composite()`/`place_mesh()`), or —
  if groups are index-based per SPEC-102 §12 — map group index through the
  composite's part order (`composite()`, `:1629-1648`) to the corresponding
  part node. This is the one genuinely uncertain piece; the scan decides.

### 4.4 The pre-first-key trap (applies to G4, and to `played()`)

`channel_keys` Boolean values are **post-flip** states
(`p3d.py:921-929`). Naively emitting `(frame_i, state_i)` with STEP gives,
for t < first flip, glTF's hold-first-output = post-first-flip state — the
exact opposite of the game (which shows `starts_on`). The synthetic baseline
key at frame 0 (§4.3) fixes the plain path; including it before `played()`
fixes the resampled path. The equivalent trap for stepped TR channels does
not exist: the first key's value *is* the pre-first-key value (§1.1), and
glTF's hold-before-first matches.

### 4.5 Edge cases checklist

- **First key not at frame 0 (stepped TR):** emit keys at their own frames;
  glTF holds the first output before the first input — game-identical. No
  synthetic key at t=0 (contrast Boolean, §4.4).
- **First key at frame 0 (stepped TR / Boolean):** no duplicate-time key;
  for Boolean the frame-0 flip already determines the t=0 state.
- **Boolean with no keys:** constant state = `starts on`. Either emit a
  one-key STEP scale track (needed for correctness when it starts off) or
  skip when it starts on (no-op). Pick one and pin it in a test (Q-decision
  in plan; recommend: emit only when off, since an always-on track is noise —
  but record the choice).
- **Boolean flips at the same frame twice / non-rising frames:** the existing
  rising-time filter (`:2125-2129`) keeps the first of equal frames. Two flips
  at one frame net to no change in the game; keeping the first post-flip
  state for that frame is wrong by one toggle if only two keys share the
  frame. Rare/absent in practice (keys are u16 frames from authored tracks);
  either dedupe by net parity or document. At minimum, do not emit duplicate
  times (glTF requires strictly increasing input).
- **Equal-value consecutive keys (stepped TR):** harmless under STEP; keep
  them (they may be authored holds). Ensure no similarity-based dedupe is
  introduced. Under `played()` subdivision they stay equal — fine.
- **Visibility-off segments:** the off scale applies between its STEP key and
  the next key; a track ending off holds off to the animation end (and the
  node stays at scale 0 after the animation in viewers that hold last
  output — same convention as the rotation/translation tracks today).
  A one-frame on-pulse (flips at adjacent frames) must survive: no
  min-duration filtering.
- **Node rest scale:** joint nodes may carry a non-unit static `scale`
  (`:1499`); placed/composite top nodes may carry `place` scale (`:1627-1628`).
  An absolute `(1,1,1)` on-value would clobber it while the animation plays.
  Decide (Q4): absolute per spec, or rest-scale × {0,1}.
- **Conflict with a real scale track:** `animation()` emits no other scale
  path today (SCAL-parameter vectors are filtered out at `:2121-2122`), so a
  visibility scale channel cannot collide within this exporter — unless a
  future change adds SCAL. Two Boolean channels with different parameters on
  the same group/node would both target `scale` in one animation (invalid/
  conflicting in glTF): merge rule needed (Q3) — e.g. first-wins with a report
  note, or logical AND of states.
- **Group with no matching node / animation with only unsuitable groups:**
  existing behaviour (`:2095-2101`, `unmatched_animations` counter at
  `:2786`) — visibility-only animations whose groups don't resolve will count
  as unmatched until G5's targeting lands; the §4.0 scan must say whether
  that is acceptable for a first PR.
- **Looped STEP/Boolean:** wrap-at-length is the viewer's job via the existing
  `extras loops` convention (`:2141-2142`; Blender script applies Cycles
  modifiers — `test_p3d_gltf.py:2733-2754`). A STEP sampler looping from last
  key back to first-key-at-t0 is well-defined; the Boolean baseline key at
  t=0 ensures the wrap frame shows `starts_on` until the first flip — correct.

### 4.6 Camera lane (G6) — same PR if cheap, else documented follow-up

- TRAN: store `_smooth` per parameter alongside frames/values (`:1685-1693`);
  emit STEP/LINEAR per TRAN's own mode. Straightforward.
- LOOK/UP merge (`:1713-1724`): one rotation sampler is built from two
  channels that may disagree on mode. Conservative rule: STEP only if every
  contributing channel that is present steps; otherwise LINEAR (documented
  approximation — between union keys the rotation is still interpolated by
  the viewer, whereas the game would hold LOOK while blending UP). Flag as
  Q6; do not silently pick without a note.
- `_at()` itself (`:2166-2176`) is shared with sky posing? No — posing uses
  `_sample`/`_quat_at`; `_at` is used by `camera_animation` and `_sample`'s
  smooth branch. Leave `_at` alone; add step handling at the call sites.

### 4.7 Cutscene lane (G7) — optional same-PR or follow-up

- `_joint_keys()` (`cutscene.py:895-927`): record per-(joint, path) the
  channel's `_smooth` result; return it alongside times/values; pass
  `step=not smooth` at `:1536`, `:1558`, `:1604`. `_Tracks.add` already
  supports it (`:796-812`) and dedupes near-equal times.
- `_camera_keys` + call site `:1578`: same wiring (watch the LOOK/UP merge
  the same way as §4.6 — check how `_camera_keys` builds rotation there).
- Boolean in cutscenes: `_joint_keys` currently skips them; NIS prop
  visibility is already script-driven via `_prop_states` GONE tracks
  (`:413-490`). Whether PVIS-style Boolean tracks occur in cutscene streams
  is a §4.0-scan question; do not add speculatively.
- Face sliders (`weights()`/`_value_at()`): only if the scan shows stepped
  Float1 EXP channels in shipped files; otherwise leave a note (SPEC-009
  territory).

### 4.8 Extras and versioning (G8)

- Animation extras (`:2140-2142`): add the frame rate next to `loops`, e.g.
  `{"frameRate": rate, ...}` (key-name decision Q7; existing style is
  camelCase single-word `loops` / `lowDetailHull` / `shadowDecal`).
  Consider also recording `frames` (length) while there — optional.
- Bump `EXPORT_VERSION` 13 → 14 with a comment line (`:107-114`), so cached
  portal/Blender exports regenerate (`blender_export.py:1464`, `:1488`).
  Update the pinning test `test_p3d_gltf.py:2563`
  (`assert G.EXPORT_VERSION == 13`) accordingly.
- HELP_WANTED §3.3 can then move its first clause to the Done side; §1.11
  loses its first bullet. (Documentation edits in the same PR, per repo
  habit; the spec's Questions section gets the §4.0 scan results.)

### 4.9 Out of scope for this item

Float1/Float2/Colour/Integer/Entity as *animated glTF channels* in
`Builder.animation()` (each already has a lane-specific consumer or is
SPEC-009 texture-animation work); billboard `VIS` tracks (SPEC-007 — no
billboard export exists yet); shader `BOOL` channels (`SHAD`, SPEC-011 §3.3 —
not visibility, must not become scale tracks; see Q5).

---

## 5. Test cases (existing style)

Style references: synthetic chunk builders in `portal/tests/test_p3d_gltf.py`
(`animation()` at `:131-141` builds quaternion-only groups with no mode
child; `skeleton`/`composite`/`mesh` at `:49-64`; `export`, `read_glb`,
`values` at `:17-43`), the richer channel builder in
`portal/tests/test_anim_sampler.py:12-25` (`channel(..., step=True)` appends
an `0x121110` kid with value 0), Boolean chunk construction at
`test_p3d.py:488-494` and `test_anim_sampler.py:73-77`, and STEP assertions in
`test_cutscene.py:208-211`, `:529`. The `animation()` helper in
`test_p3d_gltf.py` will need a local variant (or a `step=`/extra-channel
parameter) that attaches a mode kid and/or a Boolean channel to a group —
mirroring `test_anim_sampler.channel()`.

Proposed tests in `portal/tests/test_p3d_gltf.py` (near the existing animation
tests at `:144-179`, `:2673-2714`):

1. `test_stepped_keys_export_as_step` — stepped ROT (mode kid value 0):
   sampler `interpolation == "STEP"`, times `[0.0, 10/30]`, outputs unchanged;
   control case without mode kid stays `LINEAR` (guards the sun sign-flip
   test at `:174-179`).
2. `test_stepped_translation_keys_hold` — Vector3DOF `TRAN` with mode 0:
   STEP sampler on `translation`.
3. `test_a_boolean_channel_becomes_a_visibility_track` — `VIS` starts on,
   flips at 5 and 15: one `scale` channel, STEP, times `[0.0, 5/30, 15/30]`,
   values `[(1,1,1), (0,0,0), (1,1,1)]` (or GONE per Q2 decision).
4. `test_a_boolean_channel_that_starts_off` — starts off, flip at 12:
   values `[(0,0,0), (1,1,1)]`, times `[0.0, 12/30]` (pins the §4.4 baseline).
5. `test_a_boolean_channel_flipping_at_frame_zero` — starts on, flip at 0:
   first value is the off scale at t=0; assert times strictly increasing
   (no duplicate t=0).
6. `test_a_boolean_channel_without_keys` — encodes the §4.5 decision
   (no channel when starts-on / constant off-scale when starts-off).
7. `test_stepped_keys_before_the_first_key` — stepped TRAN first key at
   frame 10: first input time is `10/30` (no synthetic t=0 key; glTF hold
   semantics), values as authored.
8. `test_played_stepped_channels_hold_and_do_not_subdivide` — unit-test
   `G.played(keys, G.Play(True, 0, False, 0.0, 10.0, 0.1), rate, turn=False,
   step=True)`: output times are the marks only (no 8× subdivision), values
   held; plus the rotation variant (`turn=True`, slow speed) asserting the
   key count equals the plain-case count. Mirror the table style of
   `test_passes_backwards_and_held_poses` (`:2697-2714`).
9. `test_a_prop_plays_a_stepped_animation_as_step` — the existing
   `playing_prop` + `animation` harness (`:2665-2694`) with a stepped
   channel: exported sampler is STEP and times respect the prop's frame
   range/speed.
10. `test_animation_extras_carry_the_frame_rate` — `extras["frameRate"]`
    equals the header rate (and `loops` still present when cyclic).
11. Camera (if §4.6 lands): stepped TRAN camera channel → STEP sampler;
    mixed LOOK-step/UP-smooth → the documented rule from Q6.
12. Cutscene (if §4.7 lands): stepped joint channel in a synthetic stream →
    STEP in the gathered animation, following the assertion pattern at
    `test_cutscene.py:208-211` (`how == "STEP"`).

Parser/sampler tests already exist and should not need changes
(`test_p3d.py:486-502`, `test_anim_sampler.py:43-46`, `:72-77`); they are the
proof that §2.1 holds.

---

## 6. Open questions for the spec's "Questions from the implementer"

In the style of SPEC-005 §6's existing Q&A. Each blocks or shapes a specific
decision above; the §4.0 scan answers Q1/Q5 empirically.

1. **Visibility target node.** SPEC-005 §6.3 says Boolean channels "become a
   visibility (scale 0 or 1 with STEP)". On which node? The exporter's
   group resolution is joint-name based (`p3d_gltf.py:2099-2101`), but a
   `PVIS` controller (SPEC-011 §3.3) drives "which parts of a composite are
   shown", and the game's controller caches group-index → element-number
   (SPEC-102 §12). Do PVIS animation groups name joints, parts, or neither in
   the shipped files? If neither, what group-index → exported-node mapping
   does the examiner expect (composite part order? drawable element order)?
2. **Scale 0 or 1e-4?** The spec says scale 0 or 1. The cutscene exporter
   hides with `(1e-4, 1e-4, 1e-4)` (`cutscene.py:1249`, `GONE`) — presumably
   because a literal 0 scale breaks matrix inversion in Blender. Should the
   new visibility tracks use 0, 1e-4, or 0 with a Blender-side check?
3. **"Named after their parameter" — where?** glTF channels/samplers have no
   name field. Options: `extras` on the channel (`{"parameter": "VIS"}`),
   an extras list on the animation, or nothing (the node/group already
   carries context). Related: if two Boolean channels with different
   parameters target the same node in one animation, both would emit a
   `scale` channel — first-wins, AND-merge, or refuse-and-note?
4. **Rest scale.** The "on" value: literal `(1,1,1)`, or the node's existing
   static scale (joint scale at `p3d_gltf.py:1499`, placed scale at
   `:1627-1628`) multiplied by the visibility state?
5. **Which Boolean channels?** Item 3 says "Boolean channels" unqualified.
   But `SHAD` animations carry a `BOOL` parameter (SPEC-011 §3.3) that is a
   shader value, not visibility, and `BQG` carries `VIS` for billboard quads
   (SPEC-007 §5) which are not exported yet. Filter by animation type
   (`PVIS` only), by parameter (`VIS` only), or convert all Booleans that
   reach `Builder.animation()`? The scan (§4.0) should enumerate
   (animation-type × parameter) counts first.
6. **Camera LOOK/UP mode merge** (`p3d_gltf.py:1713-1724`): when LOOK steps
   and UP blends (or vice versa), the merged rotation sampler cannot be both.
   STEP-if-all-step (conservative) acceptable, or should the exporter emit
   the rotation resampled at union keys with per-segment honesty
   documented?
7. **Extras shape:** key name for frame rate (`frameRate`? following the
   existing `"loops": true` convention), and should the animation length in
   frames (`info["frames"]`) be recorded too?
8. **`played()` backwards/bounce with STEP:** sampling forward-time held
   values and reversing the sequence (§4.2) is the exporter's reconstruction
   of SPEC-009 playback, not a game-observed behaviour for stepped channels.
   Does the examiner know of a stepped channel actually played backwards by
   a prop state in shipped files, which would ground-truth this?
9. **Unmatched visibility-only animations:** until Q1 is resolved, an
   animation whose groups name parts (not joints) is skipped and counted in
   `report.unmatched_animations` (`p3d_gltf.py:2786`). Acceptable for the
   first PR (with the §4.0 scan published), or must targeting land together
   with STEP?

---

*Research only. No repository code was modified; the only file written is this
note (`work/research/spec005-step-visibility.md`). The synthetic verification
script was run from the temp folder and deleted.*
