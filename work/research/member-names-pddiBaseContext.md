# Member names for `pure3d::pddiBaseContext` (PC)

Research only — no code changed. Every proposal below is tied to matched PC
C++ in `reconstructed_src/pc/`. No name is taken from leaked material.
Where matched PC code cannot decide a name, the stand-in stays and the
table says what would decide it.

## Class picked, and why

**`pure3d::pddiBaseContext`** — the richest of the suggested hunting
grounds:

- `reports/class_map_pc.json` lists **110 functions** for it (101 virtual
  slots, 1 constructor, 1 destructor, 7 caller-assigned).
- 16 matched functions sit in `reconstructed_src/pc/pure3d/pddiBaseContext.cpp`,
  the constructor (`0x0065ACC0`) and destructor (`0x00659F20`) are matched in
  `reconstructed_src/pc/engine/GlobalFunctions.cpp`, and about 112 matched
  functions in `reconstructed_src/pc/pure3d/d3dContext.cpp` are its derived
  class's overrides of the same slots (or the base slots themselves), which
  is where most of the member evidence lives.
- By comparison `ShadowSkinImpl` has 3 matched functions and 2 stand-in
  fields, and `d3dPrimStream` (filed under `pc/audio/`) has 8 matched
  functions, most of whose fields (`m_Position`, `m_Colour`, `m_UV`) are
  already named in the matched code.

Negative evidence, checked directly:

- `reports/fields_pc.json`: **no** `pddiBaseContext` entry (209 classes;
  the only "Context" class is `ScriptContextProperties`). The class is
  engine-internal, not script-visible, so there is no game registration
  to take names from.
- `reports/script_fields_xb.json`: likewise **no** entry.
- `reports/names.json`: no `"members"` entry for `pc:pure3d::pddiBaseContext`
  yet. It does name the constructor `pc:0x0065ACC0` and destructor
  `pc:0x00659F20` (from run-time type information / vtable shape), which
  is how the constructor/destructor blocks below were identified.

## Layout (matched-PC evidence only)

- Base subobject `pure3d::pddiObject`, 0x0C bytes (`0x0065C9B0`:
  vptr = `DAT_007687B4`, `+0x04 = 0`, `+0x08 = 1`).
- The class's own members run from `+0x0C` to `+0x210`; **`sizeof = 0x214`**
  (constructor declaration in `0x0065ACC0`, GlobalFunctions.cpp:480223-480227;
  the derived `d3dContext` members in the cleaned declarations in
  d3dContext.cpp start at `+0x218`, with `+0x214` a derived word).
- One useful cross-check: the constructor zeroes `array[18]` at `+0x118`
  with a single `memset` (480233). Counted out, those 18 words are exactly
  3 words (`+0x118,+0x11C,+0x120`) + 5 matrix-stack pointers (`+0x124..+0x134`)
  + 5 state-stack pointers (`+0x138..+0x148`) + 5 current-state pointers
  (`+0x14C..+0x15C`). The destructor (`0x00659F20`) releases the first 5
  stack pointers with a loop and the next 5 one by one, matching that split.

## Members

Confidence: **High** = record it. **Medium** = probably right name, one
link in the chain is not in matched PC code; recorded only after the
decider named. **None** = keep the stand-in.

### Inherited `pddiObject` words (+0x00..+0x0B) — not this class's members

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x00 | `m_Field00` (in ctor/dtor decls) | — (vptr) | Base ctor `0x0065C9B0` stores `DAT_007687B4`; base dtor body `0x0065C9D0` restores it (GlobalFunctions.cpp:482396-482426) | n/a |
| +0x04 | `m_Field04` | **keep** | Set to 0 by `0x0065C9B0`; no matched-PC use found (searched both context files). Decider: match `pddiObject` slots 0/1/2 (AddRef/Release shapes) — only slot 3 (scalar deleting dtor, `0x0065C9E0`) is matched anywhere. | None |
| +0x08 | `m_Field08` | **keep** | Set to 1 by `0x0065C9B0`; no matched-PC use found. Same decider as +0x04. Initially 1 is consistent with a reference count, but that is a guess today. | None |

### Matrices

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x0C | `m_Field0C`, ctor `a` | **`m_viewMatrix`** | Slot 21 (`0x00659060`, d3dContext.cpp): parameters are literally named `view`/`projection`, body `m_Field0C = *view`. Slot 22 (`0x006E4260`) returns `&m_Field0C`. Ctor copies the identity global `DAT_007F1BF0` into it (480230). | High |
| +0x4C | `m_Field4C`, ctor `b` | **`m_projectionMatrix`** | Slot 21 second copy; slot 113 (`0x006DD460`) returns `&m_Field4C`; slot 114 multiplies stack-0 top × this matrix. Ctor identity copy as above. | High |
| +0x8C | `m_Field8C`, ctor `p8c[0x40]` | **`m_projectionProductMatrix`** | Slot 114 (`0x0065A190`): `m_Field8C.sub_006614D0(&stack0top, &m_Field4C)` then `return &m_Field8C` — the only matched-PC write to it, and the returned value of that slot. 16 floats in the cleaned declarations; multiply takes its address as destination. | High |
| +0xCC | `m_FieldCC`, ctor `c` | tentative `m_flipMatrix` — **do not record yet** | Slot 106 (`0x006590C0`): `Identity()` then `[5] = -1.0f`, `[13] = value+value` (a Y-reflection about `y = value`); slot 108 (`0x00659110`) returns `&m_FieldCC`. What the reflection is *for* is nowhere in matched PC code (no matched caller of slot 108 found). Decider: find a matched caller of slot 108. | Medium |
| +0x10C | ctor `p10c` | **keep `m_Field10C`** | Never written in the matched base constructor (480228-480239) and never used in any matched-PC body. May be a derived-class word or padding. Decider: match the `d3dContext` constructor (unmatched on PC and Xbox). | None |

Type note (all four): declarations in matched code already type them as a
16-float matrix (`d3dContext_Matrix m_Field00[16]`), so renaming changes
no widths. Revision risk: none.

### The two held references

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x110 | `m_Field110`, ctor `first` | tentative `m_display` | Ctor (`0x0065ACC0`): first constructor argument stored here, slot 0 called on it (matched code names slot 0 `add()`, 480218/480232). Dtor (`0x00659F20`, 479787-479790): slot 1 called on it (the release counterpart). *Which* of the two references is the display is **not** decided by any matched PC function — no matched body reads +0x110/+0x114 (searched all of `reconstructed_src/pc`). | Medium |
| +0x114 | `m_Field114`, ctor `second` | tentative `m_device` | Same evidence, second argument. Dtor releases +0x114 first, then +0x110. | Medium |

Decider for both: match the `d3dContext` constructor, which passes its
own display/device objects to `0x0065ACC0`. Pointer width 4 either way;
no layout risk. Do not record the display/device assignment (as opposed
to "the two held references") until then.

### Frame words

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x118 | inside ctor `array[0]` | tentative `m_frameNumber` | Zeroed by the ctor `memset`. No matched-PC read/write found anywhere (searched `m_Field118`, `+0x118` across `reconstructed_src/pc`). The begin-frame slot 4 (`0x00658E10`) is **unmatched** (`0x00658E10` does not occur in `reports/verified_registry.json`), and it is the only function that could increment it. | Medium |
| +0x11C | `m_Field11C` | tentative `m_inFrame` | End-frame slot 5 (`0x00658E60`, pddiBaseContext.cpp:166-172): optional statistics work, then `m_Field11C = 0`. Zeroed in ctor. Declared `int` in matched starter code, so a 4-byte flag — no width risk. But matched PC code only ever *clears* it; the "set at begin frame" half is in unmatched slot 4. | Medium |
| +0x120 | inside ctor `array[2]` | **keep `m_Field120`** | No matched-PC use found at all. Decider: match slot 4 (`0x00658E10`). | None |

### Matrix stacks (built by slot 121, `0x0065A430`)

Slot 121 allocates five `pddiMatrixStack` objects (16-byte header: vptr,
capacity at +0x04, top index at +0x08, matrix array at +0x0C — see the
`Arr`/`MakeArr` block, d3dContext.cpp:15247-15288): capacity **32** at
`+0x124`, capacity **2** at each of `+0x128..+0x134`, every matrix
identity-initialised. Slots 15-25, 19, 112, 114 and 129 all index them as
`m_Field124[which]`; slot 129 (`0x0064F9E0`) hands the chosen stack's top
to the device `SetTransform` with a per-index state from table
`DAT_007EBEC8` (values are game data, not in the matched C++).

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x124 | `m_Field124[0]`, `f124` | **`m_modelViewMatrixStack`** | The only 32-deep stack. Slot 114 multiplies *this* stack's top by the projection matrix (+0x4C) — the model-view × projection product; multiplying a texture stack by projection would be meaningless. Dtor loop-deletes it with the other four (479791-479799). | High |
| +0x128 | `f128` | tentative `m_textureMatrixStack0` | One of four 2-deep stacks (slot 121). No matched-PC caller pushes a literal index ≥ 1 (searched `vfunc_15..25(1..4)` in `pc/pure3d`). | Medium |
| +0x12C | `f12c` | tentative `m_textureMatrixStack1` | As above. | Medium |
| +0x130 | `f130` | tentative `m_textureMatrixStack2` | As above. | Medium |
| +0x134 | `f134` | tentative `m_textureMatrixStack3` | As above. | Medium |

Decider for +0x128..+0x134: the values in `DAT_007EBEC8` (the
SetTransform states for indices 1-4), or a matched caller that pushes
stack ≥ 1 while setting up a texture stage. All five are 4-byte pointers;
no width risk.

### State stacks (built by slot 122, `0x0065AA00`)

Slot 122 news up five `pddiStack<T>` pools of **4 entries** each, stores
the pool at `+0x138..+0x148` and the address of the pool's current top
element (`data + top × elementSize`, top initially 0) at
`+0x14C..+0x15C` (d3dContext.cpp:15368-15450). The pool constructors —
matched in GlobalFunctions.cpp and named there, with the stack vtable
for each named in the corresponding `pddiStack<T>` destructor file —
settle each pairing, and the element sizes match the state classes'
known sizes (ViewState 52 = fields to +0x30; RenderState 28 = fields to
+0x1B plus pad; LightingState 1004; FogState 20; StencilState 36):

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x138 | `unk138` | **`m_viewStateStack`** | Pool built by `0x0065A650` (`pddiViewState` stack ctor, GlobalFunctions.cpp:479914), element 52. Pop slot 99 (`0x0065A1C0`) bit 2 decrements this pool's top and recomputes +0x14C from it. | High |
| +0x13C | `unk13c` | **`m_renderStateStack`** | Pool built by `0x0065A700` (`pddiRenderState` stack ctor, :479982), element 28. Slot 99 bit 1 → recomputes +0x150. | High |
| +0x140 | `unk140` | **`m_lightingStateStack`** | Pool built by `0x0065A800` (:480033), vptr `DAT_0076865C` = `pddiStack<pddiLightingState>` vtable (pddiLightingState_.cpp), element 1004. Slot 99 bit 4 → +0x154. | High |
| +0x144 | `unk144` | **`m_fogStateStack`** | Pool built by `0x0065A8C0` (`pddiFogState` stack ctor, :480099), element 20. Slot 99 bit 8 → +0x158. | High |
| +0x148 | `unk148` | **`m_stencilStateStack`** | Pool built by `0x0065A960` (`pddiStencilState` stack ctor, :480150), element 36. Slot 99 bit 16 → +0x15C. | High |

Destructor calls the scalar-deleting-destructor slot (`vfunc_00(1)`) on
each of the five (479800-479814), matching `pddiStack<T>` bodies that
free the data array at +0x0C. Type note: recording these as typed
`pddiStack<T>*` keeps width 4 — no layout risk; the two matched
functions that type them `int` (slots 121/122 blocks) would need casts
when the names are adopted there.

### Current-state pointers (+0x14C..+0x15C)

Each holds `&stack->data[stack->top]` for its pool. Slot 99 (pop,
`0x0065A1C0`) recomputes exactly one per set mask bit, and slot 123
(`0x00658C20`, "synchronise the state") calls virtual slot 0 on the
current objects with the **same bit mapping** (bit1→+0x150, bit2→+0x14C,
bit4→+0x154, bit8→+0x158, bit16→+0x15C) — independent confirmation of
the pairings. Slot 120 ("set the defaults", `0x00658320`) writes its
defaults through all five.

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x14C | `m_Field14C` | **`m_currentViewState`** | Slots 6-11 store clear colour/depth/stencil at +4/+8/+0xC of this block; slots 26-31 store transform mode (+0x10), camera window (+0x14), frustum (+0x24) and call slot 130. Slot 120 defaults: clear colour `0xFF000000`, depth 1.0, window (0,0,1,1), frustum (1, 1000, ~90°, 4:3). | High |
| +0x150 | `m_Field150` | **`m_currentRenderState`** | Base setters write through it and the `d3dContext` overrides then call device `SetRenderState` with the matching D3D state: slot 62/63 (+4, state 0x16), 66/67 depth test (+8, state 7), 68/69 depth compare (+0xC, state 23), 70/71 Z-write (+0x10, state 14), 84/85 fill mode (+0x14, state 8), 64/65 four switches at +0x18. | High |
| +0x154 | `m_Field154` | **`m_currentLightingState`** | Eight lights of 0x7C from +4, ambient colour at +0x3E4: slot 43 (`0x00659410` base / `0x0064B850` override, `SetRenderState(139,…)`) and slot 44 getter are labelled ambient-light; slots 45-61 are the per-light setters/getters. Cleaned declarations comment this block "eight lights from +4, the ambient colour behind them". | High |
| +0x158 | `m_Field158` | **`m_currentFogState`** | Slot 86: base setter writes bool at +4, override calls `SetRenderState(28,…)` (fog enable), labelled "fog enabled"; slot 88 writes three ints at +8/+0xC/+0x10; slot 89 getter labelled "get context fog parameters". Cleaned declarations comment it "fog". | High |
| +0x15C | `m_Field15C` | **`m_currentStencilState`** | Base setters write through it; overrides call `SetRenderState` 52 (enable, +4), 56 (compare, +8), 57 (reference, +0xC), 58 (read mask, +0x10), 59 (write mask, +0x14); slot 83 getter writes the three values at +0x18 out. | High |

Type note: the *pointee* types are the five `pddi*State` classes, but
slots 99 and 122 declare these words `int` and assign
`(int)(data + top*size)`. Renaming to typed pointers is width-neutral
(4 bytes); adopting the names in those two functions will need casts.
The states' own fields are other classes' members and are out of scope
here — they are cited only because the setters' contents identify which
state each pointer holds.

### Statistics block (+0x160..+0x1FF, forty floats)

The whole block behaves as one float array: slot 93 (`0x00659DF0`)
returns `(int)table[index]`, slot 94 (`0x00659E20`) returns
`table[index]`, both indexed from +0x160. Slot 124 (`0x00658C80`)
zeroes +0x168..+0x18C and +0x198..+0x1CC only; the constructor also
zeroes +0x190/+0x194 and +0x1D0..+0x1FF (480236-480237). **No matched-PC
function increments any of these counters** (searched all body uses in
both context files) — the increments evidently lived in code that is
unmatched or compiled out. So only the two entries that matched code
actually *uses* can be named:

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x160 | array index 0 | **keep** (tentative `m_statistics[0]`) | Read only through the indexed slots 93/94 as index 0 candidate; its write is in unmatched slot 4. Decider: match `0x00658E10`. | None |
| +0x164 | `m_Field164` | tentative **`m_frameTimeMs`** | Slot 126 (`0x00658D90`): computes `DAT_0072F994 / m_Field164` and `sprintf`s the pair — a time and its reciprocal-scaled rate — then draws the text twice. The format string itself is game data (`DAT_007683DC`), not in the matched C++, so the millisecond unit is inferred from the reciprocal pattern, not read. | Medium |
| +0x168..+0x18C (10 floats) | `m_Field168…m_Field18C` | **keep all** | Only touched by slot 124 (zeroed) and slot 125 (`0x00658D20`): `(+0x168 + +0x170) / +0x178 → +0x18C` when the divisor is positive, else 0. Totals and ratios with no known quantities. Decider: a matched increment site. | None |
| +0x190, +0x194 | ctor `f190,f194` | **keep both** | Zeroed in the constructor only; NOT reset by slot 124 (so not per-frame), and never read/written in any matched-PC body found. | None |
| +0x198..+0x1CC (14 floats) | `m_Field198…m_Field1CC` | **keep all** | Zeroed by slot 124; slot 125 computes `+0x198 / +0x1A0 → +0x1A4` (else 0). Same decider as above. | None |
| +0x1D0..+0x1FF (12 floats) | ctor `f1d0[0..11]` | **keep all** | Zeroed in the constructor only; no matched-PC use found. | None |

### Line font, flags and scalars at the tail

| Off | Stand-in | Proposal | Evidence | Conf. |
| :--- | :--- | :--- | :--- | :--- |
| +0x200 | `m_Field200`, ctor `cell` | **`m_lineFont`** | Ctor: `new` of a 4-byte object whose constructor (`0x006ECD80`, GlobalFunctions.cpp:551016-551020) stores `this` at its +0x00 — a helper holding only a back-pointer to the context. Slot 40 (`0x00659360`) prints into the open string run through it (`p->sub_0065F630(...)`, `p` at +0x200); slot 41 (`0x006593B0`) ends the run via `m_Field200->sub_0065F850()`, which draws the pending stream through the context's slot 33 and clears the stream static (`DAT_00831628`, :485144-485148). Dtor frees it (479815-479819). | High |
| +0x204 | `m_Field204` (bool) | **`m_showStatistics`** | End-frame slot 5 (`0x00658E60`): `if (m_Field204) { vfunc_125(); vfunc_126(); }` — recompute ratios, then draw the overlay text. Setter/getter pair slots 96/97 (`0x00659E30`/`0x00659E40`). | High |
| +0x205 | `m_Field205` (uchar) | **keep `m_Field205`** | Only matched-PC touch: cleared at the end of slot 41 (`0x006593B0`). The draw-string slot 38 that sets it around text output is unmatched on PC. Decider: match slot 38 (`0x00659200`). | None |
| +0x208 | `m_Field208` (uint) | **keep `m_Field208`** | Setter/getter pair slots 90/91 (`0x00659DB0` clamps the argument to 255; `0x00659DE0` returns it). A 0-255 quantity, but nothing in matched PC code says of what. Decider: a matched caller of slot 90/91. | None |
| +0x20C | `m_Field20C` (bool) | **`m_viewportLocked`** | Slot 92 (`0x0064F930`) stores its argument here. The viewport setter `0x0064B490` (GlobalFunctions.cpp:476754-476759) returns immediately when it is set, otherwise reads/truncates/writes the viewport record through the device — i.e. true means "do not change the viewport". | High |
| +0x20D | `m_Field20D` (bool) | tentative, paired with +0xCC — **do not record yet** | Written only by slot 106 (`0x006590C0`, alongside the reflection matrix build); returned by slot 107 (`0x00659100`). No matched reader of its meaning. | Medium |
| +0x210 | `m_Field210` (float) | tentative, paired with +0xCC — **do not record yet** | Written only by slot 106 (argument stored, and `2×value` written into the +0xCC matrix in the same function). No matched reader. | Medium |

Type notes: +0x204/+0x20C are 1-byte in the constructor declaration
(`unsigned char f204`, `f20c`) and `bool` in the cleaned declarations —
recording them as `bool` members is width-neutral. +0x208 is read as
`unsigned int` by slot 91 and clamped to 255 by slot 90; a future rename
as a byte-sized count would be a type change and is **not** proposed
here. +0x206/+0x20E are alignment padding shorts in the constructor
declaration, never touched as members.

## Summary

- **Members examined: 75** offset-addressable slots (3 inherited
  `pddiObject` words, 4 matrices, +0x10C, 2 references, 3 frame words,
  10 stack pointers, 5 current-state pointers, the 40-float statistics
  block counted per float, and 7 tail scalars/flags).
- **High-confidence proposals: 17** — `m_viewMatrix`, `m_projectionMatrix`,
  `m_projectionProductMatrix`, `m_modelViewMatrixStack`, the five state
  stacks (`m_viewStateStack`, `m_renderStateStack`,
  `m_lightingStateStack`, `m_fogStateStack`, `m_stencilStateStack`), the
  five current-state pointers (`m_currentViewState`,
  `m_currentRenderState`, `m_currentLightingState`, `m_currentFogState`,
  `m_currentStencilState`), `m_lineFont`, `m_showStatistics`,
  `m_viewportLocked`.
- Tentative (medium, one link missing from matched PC code):
  `m_display`/`m_device` (+0x110/+0x114), `m_frameNumber` (+0x118),
  `m_inFrame` (+0x11C), `m_textureMatrixStack0..3` (+0x128..+0x134),
  `m_frameTimeMs` (+0x164), and the slot-106 trio around +0xCC/+0x20D/+0x210.
- Everything else keeps its stand-in; the decider for each is named in
  its row. The recurring deciders are matching slot 4 (`0x00658E10`,
  begin frame), slot 38 (`0x00659200`, draw string), and the
  `d3dContext` constructor.
