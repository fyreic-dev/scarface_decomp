# SPEC-133: opening the maxi map, the regional map records, the way-point pool, the mission HUDs and the drug-wars and vice-cop menus: 34 listed addresses

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the map HUD, its resource manager
and map utilities, the mission and mission-fail HUDs, the teleport HUD and the modal overlay HUD files).
Every step was then read again in the PC 1.00.2 game at the addresses given and says what the game does. No
code was compiled for this page; nothing here is confirmed by a match.

Related pages: [LAYOUT-MapHUD2](LAYOUT-MapHUD2.md) (every `MapHUD2` offset used below),
[SPEC-090](SPEC-090-map-hud-relink-update-camera-icons-and-maxi-map.md) (the map helpers 0x005AC0C0 to
0x005AF2C0 that this page calls but does not describe again),
[SPEC-113](SPEC-113-pause-menu-pages-modal-overlay-huds-weapon-vendor-confirms-and-teleport.md) (the
drug-wars and vice-cop activate and deactivate members).

## The list

Verdicts: **S** the material has it and a section follows; **N** not in the material; **R** already on
another page. There are no N or R entries on this list.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x005A9D20 | 703 | `MapHUD2` | keep a test position inside the three map boundaries (two arguments) | S |
| 2 | 0x005A9FE0 | 844 | `MapHUD2` | open the maxi map (the text "MapHUD2::ActivateMaxiMap" is its pause reason) | S |
| — | 0x005AA1DE | 334 | none | not a function start: the return point inside §2 after the second `AllocateInHeap` | — |
| 3 | 0x005AA3B0 | 629 | `MapHUD2` | the focal point and zoom height of the maxi map (vector returned through a hidden pointer) | S |
| 4.1 | 0x005ACA40 | 71 | regional map manager (a static) | find a region record by region id | S |
| 4.2 | 0x005ACB60 | 215 | regional map manager (a static) | make an array of every map mesh | S |
| 4.3 | 0x005ACC40 | 292 | map resource record | acquire its mesh (two arguments) | S |
| 4.4 | 0x005ACD70 | 124 | map resource record | queue its file for loading (one argument) | S |
| 4.5 | 0x005ACDF0 | 158 | map region record | load its resources (one argument) | S |
| 4.6 | 0x005AD290 | 174 | map region record | add a resource record (one argument) | S |
| 4.7 | 0x005AD410 | 234 | map region record | release its meshes and heap | S |
| 4.8 | 0x005AD500 | 294 | map region record | show one interior level (one argument) | S |
| 4.9 | 0x005AD630 | 274 | regional map manager (a static) | step the load and release requests | S |
| 4.10 | 0x005AD800 | 443 | regional map manager (a static) | set the two regions of interest (three arguments) | S |
| 4.11 | 0x005AD9C0 | 173 | regional map manager (a static) | refresh the regions after a load from a save (one argument) | S |
| 4.12 | 0x005ADA90 | 312 | regional map manager (a static) | check the interior state (one argument) | S |
| 4.13 | 0x005ADD50 | 103 | map region record | constructor (two arguments) | S |
| 5.1 | 0x005AE060 | 165 | map utilities (a plain function) | pull a screen point back inside the map circle | S |
| 5.2 | 0x005AE5B0 | 184 | map utilities (a plain function) | place the elevation arrow beside a way-point icon | S |
| 5.3 | 0x005AE670 | 231 | map utilities (a plain function) | distance of an icon from the focal point, when near | S |
| 5.4 | 0x005AE880 | 190 | way-point pool (a static) | refresh the record of a marker already in the pool | S |
| 5.5 | 0x005AE940 | 220 | way-point pool (a static) | positions of the mission markers, at most ten | S |
| 5.6 | 0x005AEB90 | 270 | way-point pool (a static) | add a marker to the pool | S |
| 5.7 | 0x005AED20 | 570 | way-point pool (a static) | add a marker for a game object, by id (eight arguments) | S |
| 5.8 | 0x005AEFC0 | 290 | way-point pool (a static) | build the pool | S |
| 6 | 0x005AFA00 | 235 | `MissionFailHUD` | set which of its texts show | S |
| 7.1 | 0x005B03C0 | 204 | `MissionHUD` | set the large title text (one argument) | S |
| 7.1 | 0x005B0490 | 204 | `MissionHUD` | set the objective text (one argument) | S |
| 7.2 | 0x005B06A0 | 231 | `MissionHUD` | show or hide the start layer (one bool) | S |
| 8 | 0x005B0860 | 138 | `TeleportHUD` | set where the map blends to (seven words of arguments) | S |
| 9.1 | 0x005B0B70 | 371 | `DrugWarsHUD` | fill the four turf goal texts | S |
| 9.2 | 0x005B0E10 | 144 | `DrugWarsHUD` | point the map at the selected front | S |
| 9.3 | 0x005B2B40 | 460 | `DrugWarsHUD` | build the front menu | S |
| 10 | 0x005B12C0 | 294 | `ViceCopHUD` | confirm and close | S |

None of these has a caller in a virtual table; §2, §6 and §10 have no direct caller either (they are
reached through the script or menu tables).

## 0. Things many of these use

- **Plain helpers** (the caller cleans up unless the row says otherwise):

| Address | Arguments | What |
| :--- | :--- | :--- |
| 0x005AC110 | address of an `int` | the region table: returns its first entry and writes its entry count through the pointer |
| 0x00443A00 | a handle | `LookUpHandle`: the object, or null |
| 0x00438F20 | a name | `FindObjectByName` |
| 0x007027CC | (object, 0, from-type, to-type, 0) | the run-time cast; the five words are removed together with the next clean-up |
| 0x006DF640 | (buffer, text, 0x40) | copy text, at most 64 bytes |
| 0x006DEA00 | (buffer, text, 0x40) | append text, at most 64 bytes |
| 0x0043CE20 / 0x0043CE70 | (size, heap) / pointer | `AllocateInHeap` / `OperatorDelete` |
| 0x004922D0 | (text, 0, 0, 0, −1) | `Con::evaluate` |
| 0x004C05C0 | text | `IsNonEmptyNonExcludedName`, used here to read a script result as a bool |
| 0x00491A70 | (format, values…) | run a formatted script line; returns the result text |
| 0x004C0D70 | (format, values…) | format into a shared buffer |
| import at 0x0072F1F0 | text | text to `int` |
| import at 0x0072F200 | (buffer, format, value) | formatted print into a buffer |
| 0x004C0630 | (1, text, 0, 0) | copy the text into new memory |
| 0x00678420 | text | text-key state: 1 a loaded key, 0 a key not yet loaded, anything else not a key |

- **Front-end object slots**: +0x44 visibility (one bool), +0x74 alpha (one value), +0x9C set text (text,
  a value, a bool). Callee cleans up for all three.
- **The mesh-name build**, written out in place in §4.2, §4.3 and §4.6: 0x006DF640 copies "MP_" into a
  64-byte local, 0x006DEA00 appends the table entry's name and then "_scr" (the three calls' nine words
  are removed together, or with the first clean-up after). Then the cast arguments (0, `FEP3DObject`,
  `ScriptObject`, 0) are pushed **before** `FindObjectByName` is called with the local; the find's one
  word is removed, its result is pushed, and the cast runs.

## Layouts used

**`MapHUD2`**: every offset is on [LAYOUT-MapHUD2](LAYOUT-MapHUD2.md). The three constraint centres are
the vectors at +0xEC (Miami), +0xF8 (the island) and +0x104 (the third, round Sosa's place), with radii at
+0x11C, +0x120 and +0x124 in the same order. Its instance pointer is at 0x00827514.

**Region table entry** (0x18 bytes, from 0x005AC110): +0x00 id; +0x04 name text; +0x08 type (0x19 a
region, 0x1A a resource); +0x0C load state of a resource (1 waiting, 2 queued, 6 loaded); +0x10 resource
count; +0x14 the region record, or null. The id 0x18 means "none".

**Map region record**: +0x00, +0x04, +0x08 the begin, end and capacity-end of a list of 12-byte resource
records; +0x0C not written by the constructor; +0x10 bool loaded; +0x14 its table index; +0x18 the heap
(a heap name text); +0x1C a group handle, set up by 0x004BF590 with 0 and set by 0x004BF5B0 (both on the
address of +0x1C, one argument, callee cleans up). The resource count is (end − begin) / 12, done with the
multiply by 0x2AAAAAAB and a shift, and recomputed on every loop pass where a loop uses it.

**Map resource record** (12 bytes): +0x00 the mesh (`FEP3DObject`); +0x04 its table index; +0x08 a 16-bit
resource id. A mesh's byte +0x39 bit 0x01 means "its geometry is in".

**Regional map statics**: initialised byte 0x00827584; load-all byte 0x00827585; terminating byte
0x00827586; after-load byte 0x00827588; the two active region ids 0x00827570 and 0x00827574; the two
active region records 0x00827568 and 0x0082756C; the two ids to release 0x00827578 and 0x0082757C; the
current interior id 0x007D43DC and the exterior to restore 0x007D43D8 (both start 0x18 in the data); the
load state 0x007D43E0 (starts 1); the last state 0x007D43E4; the interior check counter 0x007D43E8 (starts
−1); the two buffer-in-use bytes 0x00827564 and 0x00827565 with their heap texts at 0x007D43C8 ("Front-end
Map Primary") and 0x007D43CC ("Front-end Map Secondary"). 0x005AC050 with two indices swaps both the ids
and the records of the two active slots.

**`GOPoint`** (from the game's type name): +0x30 the handle of the object it marks; +0x3C the icon number;
+0x40 a clip value; +0x44 a signed state byte; +0x45 bits: 0x02 flip, 0x04 draw the elevation arrow, 0x08
the marked object is a `PositionObject` (its position is then at +0x20 instead of +0x64).

**Way-point record** (0x20 bytes from heap 0x16): +0x00 the `GOPoint`; +0x04 the icon sprite; +0x08 and
+0x0C screen x and y (floats); +0x10 alpha (float); +0x14 the flip byte; +0x18 an `int`; +0x1C the
elevation byte.

**Way-point statics**: initialised byte 0x00827BCC; the pool's begin, end and capacity-end at 0x00827BD8,
0x00827BDC, 0x00827BE0 (pointers to records, at most 150); an iterator 0x00827AF0; the landmark set
0x00827BC8; the active count 0x00827BC0; the elevation arrow: sprite 0x007D4440, x 0x007D4444, y
0x007D4448, alpha 0x007D444C, flip byte 0x007D4450.

**`MissionFailHUD`**: +0x68, +0x6C, +0x70, +0x74, +0x78, +0x7C, +0x80, +0x84, +0x88, +0x8C front-end
objects (§6 says which is used how); +0xA0 bits: 0x02, 0x04, 0x10.
**`MissionHUD`**: +0x6C the start layer; +0x70 the large title text; +0x74 the objective text; +0x80 the
pulse behaviour; static byte 0x00827BF4.
**`TeleportHUD`**: +0x78 an icon; +0x7C, +0x80, +0x84 a vector; +0x8C the map element; +0xA0 a bool.
**`DrugWarsHUD`**: +0x6C the turf menu client; +0x70 the front menu client; +0x74 the current menu
client; +0x98 and +0x9C two meters; +0xA0 and +0xA4 two texts. A menu client's selected data is its slot
+0x1C; a drug-wars data record has the turf at +0x08 and the front at +0x0C.
**`ViceCopHUD`**: +0x60 bits (0x10 visible); +0x74 the cash on entry; +0x78 the cash now; +0x80 the menu
client; a vice-cop data record has the heat on entry at +0x08 and the heat now at +0x0C.

## 1. 0x005A9D20: `MapHUD2`, keep a test position inside the boundaries

Two arguments, the test position and the gain (both addresses of three floats); `ret 8`; returns a bool.
No exception frame.

1. The test position's x becomes itself plus the gain's x; its z becomes the gain's z plus itself (the
   gain is loaded first for z). Its y is copied into the y of each centre (+0xF0, +0xFC, +0x108), in that
   order.
2. Three difference vectors, test position minus each centre, are kept in three separate locals, in the
   order Miami, island, third.
3. Three lengths, each summed z², then y², then x², then the square root: Miami's is stored in the
   gain's argument slot, the island's in a local, the third's in the test position's argument slot.
4. When the Miami length is at most +0x11C, or the island length at most +0x120, or the third length at
   most +0x124 (tested in that order): go to step 8.
5. When the third length is less than the Miami length **and** less than the island length: 0x00660640
   normalises the third difference in place; 0x004015A0 (caller cleans up) with (a result local, the
   difference, the radius +0x124) scales it; 0x004018E0 on the centre +0x104 with (a second local, that
   result; callee cleans up) adds; the three words are copied to the test position and then its y becomes
   +0x108.
6. Otherwise, when the Miami length is less than the island length: the Miami difference is normalised in
   place and then, written out in place, each part is multiplied by +0x11C and added to the matching part
   of +0xEC. z goes through a local into the test position, then x and y are stored, then y is replaced by
   +0xF0.
7. Otherwise the same with the island difference, +0x120, +0xF8 and finally y from +0xFC.
8. After 5–7: when a camera blend is running (+0x160 true) return false at once (the copied y values are
   **left** in the centres). Otherwise, and also on the way from step 4: the three centre y values (+0xF0,
   +0xFC, +0x108) are set to 0 and the result is true.

## 2. 0x005A9FE0: `MapHUD2`, open the maxi map

No arguments; returns a bool. No exception frame. 0x60 bytes of locals.

1. `MapHUD2::ActivationAllowed` (0x005A9150). When false: +0x168 = −1, +0x16C = 0, return false.
2. When the mode (+0x9C) is not 0: return false.
3. The HUD manager is the object whose pointer is at 0x00827508. When bit 0x04 of its byte +0x59 is set:
   0x005A5B60 on it with (0x1B, 1).
4. (address of a local array, 18, 0x1B) are pushed; then the eighteen `int`s 0x21, 0x1C, 0x1E, 0x1F, 0x1D,
   0x22 and 0x25 to 0x30 are stored into the array; then 0x005A5870 on the manager (callee cleans up).
   Bit 0x20 of its byte +0x59 is then set, always.
5. `this`'s slot +0x84 (pause) with ("MapHUD2::ActivateMaxiMap", −1.0). +0x6C's visibility false.
6. The display object (pointer at 0x00831680): its slot +0x70; when true its slot +0x64 is called and the
   float result thrown away.
7. The screen width, 0x00438F30 with 1, is kept; 0x00438F50 with 1 is called and its result is not used
   (both words removed together).
8. The display's slot +0x70 again: when true its slot +0x60 gives the aspect factor, otherwise 1.0 (from
   0x00763FFC). The width (as a float) times the factor, then 480.0 (0x007376F0) divided by that, is kept
   as the **ratio**.
9. +0x70's slot +0x88 with (address of local P, address of local Q); P is later read as a 16-bit value.
10. 0x005ACB60 (§4.2) with the address of a count local gives the mesh array.
11. `AllocateInHeap` with (0x18, 1); when not null, 0x005DBED0 on it with (the count plus one as a byte, 1),
    otherwise null; stored at +0xB4 (before the next call). 0x005DBE20 on +0xB4 with (+0x70, 1). Then for
    each mesh, counted from 0 while less than the count: 0x005DBE20 on +0xB4 (read again each pass) with
    (the mesh, 6). `OperatorDelete` of the array.
12. `AllocateInHeap` with (0x40, 1); 0x005DAEA0 on it (`BehaviourAnimScale`) with (+0xB4, 2, 5, 0xA), or null;
    stored at +0xAC. The **step** is the width divided by the map width (+0x8C, a signed 16-bit value) by
    integer division. 0x005DADC0 on +0xAC with (the step as a float, 0.75, 0.0, 0x11); 0x005DAE00 with
    (1.0, the ratio); 0x005DB370 starts it.
13. `AllocateInHeap` with (0x3C, 1); 0x005DAE40 on it (`BehaviourAnimTranslate`) with (+0xB4, 2, 0xA), or null;
    stored at +0xB0. The step is worked out again the same way; P is divided by it (integer). 0x005DADC0
    with (P as a float, P divided by the step as a float, 0.0, 0x11); 0x005DAE00 with (1.0, 1.0 divided by
    the ratio); 0x005DB370.
14. 0x005AD070 (loads every region; no arguments).
15. The four words (0.25, 0, 0, 1) are pushed for 0x004F3940 (the last one is the default the material
    leaves out); between the pushes and the call: +0x9C = 1, +0x98 = 1, +0x14C = true, +0x165 = false.
    Return true.

## 3. 0x005AA3B0: `MapHUD2`, the focal point and zoom height

Arguments: a hidden pointer for the returned vector, and the address of a float for the zoom height;
`ret 8`. No exception frame. 0x9C bytes of locals, holding an array of ten positions.

1. 0x005AE940 (§5.5) with the array gives a count; it is clamped to 0..10 by the integer clamp of
   SPEC-090.
2. The centre local is (+0xBC, 0, +0xC4). "IsTonyInMiami();" through `Con::evaluate` and
   `IsNonEmptyNonExcludedName` (six words removed together) says whether the player is in Miami.
3. The radial centre (copied, three words) is +0xEC when in Miami, otherwise +0xF8; the radius, kept on the
   float stack, is +0x11C or +0x120 the same way.
4. When the count is above 0: left and right start at +0xBC, back at +0xC4 in a local, and front at +0xC4
   on the float stack. When the focus byte (+0x165) is false, for each position:
   - its distance from the radial centre (summed z², y², x², then the square root); positions not
     nearer than the radius are skipped;
   - left becomes the position's x when that is less than left; right becomes it when greater than right;
     back becomes the z when greater than back; front becomes the z when less than front.
   After the loop (or straight away when the focus byte is true) the centre's x becomes (right − left) ×
   0.5 (0x007644EC) + left and its z (back − front) × 0.5 + front.
5. The **first zoom** is (+0x12C − +0x128) × 0.25 (0x007652E4) + +0x128. A local takes (+0xBC, +0xC0,
   +0xC4), reusing the radial-centre slot. The flat distance is the square root of (centre z − its z)²
   plus (centre x − its x)², summed in that order.
6. The zoom height is (+0x12C − first zoom) × (distance ÷ radius) + first zoom. It is stored through the
   pointer, then clamped to +0x128..+0x12C and stored again.
7. The focus byte is flipped (it becomes true when it was false). The centre (x, 0, z) is copied into the
   hidden pointer, which is returned.

## 4. The regional map records

### 4.1 0x005ACA40: find a region record by id

One argument, the id (caller cleans up). When it is 0x18, null. Otherwise the region table is fetched (its
count written into the argument slot) and searched from the first entry for one with that id **and** type
0x19; its +0x14 is returned. Null when none.

### 4.2 0x005ACB60: make the array of map meshes

One argument, the address of an `int` count (caller cleans up). 0x40 bytes of locals.

1. The count is set to 0. The table is fetched with its size written into the argument slot.
2. The count goes up once for every entry of type 0x1A (adding to the memory through the pointer each
   time).
3. `AllocateInHeap` with (count × 4, done as two adds, 1).
4. For each entry of type 0x1A, in table order: the mesh-name build of §0 and the cast; the result is
   stored in the next array slot. No null test.
5. The array is returned (held in the argument slot during the loop).

### 4.3 0x005ACC40: map resource record, acquire the mesh

Two arguments, a heap text and a bool "first time"; `ret 8`.

1. The table entry is the table plus 24 times +0x04. The mesh-name build and the cast; the result is
   stored at +0x00.
2. First time: the mesh's visibility false; return.
3. Otherwise, only when the entry's state is 2 **and** the mesh's bit 0x01 of +0x39 is clear:
   0x00438930 on the mesh (callee cleans up) with (the heap, the entry's name, "Front-end",
   "FE_CameraShape", 0, 0); bit 0x01 of +0x39 is set (the mesh re-read); visibility true; alpha 255.
4. The camera: when the mesh's +0x2C is not null, that object's +0x34, otherwise null; cast from
   `pure3d::Camera` to `pure3d::VectorCamera`. With no null test, 0x00699480 on it with 7500.0 and then
   0x0067DD30 with 5.0.
5. The entry's state becomes 6.

### 4.4 0x005ACD70: map resource record, queue the file

One argument, the heap text; `ret 4`. Only when the entry's state is 1:

1. 0x004C0D70 with ("frontend/%s.p3d", the entry's name); 0x0047F070 on that gives an id, kept in the
   16-bit +0x08.
2. 0x0047E690 with the heap gives a record R. 0x0047F040 with (R, "Resource", 0x80).
3. 0x0047F1E0 with (the 16-bit id, R, the heap, 0, 0x100); the last is a default the material leaves out.
   The twelve words of these five calls are removed together.
4. The state becomes 2.

### 4.5 0x005ACDF0: map region record, load the resources

One argument, a heap text that may be null; `ret 4`.

1. When already loaded (+0x10), return.
2. The heap is the argument; when null, the free-buffer choice is written out in place: when 0x00827564 is
   false it is set and the heap is the text at 0x007D43C8; otherwise, when 0x00827565 is false it is set
   and the heap is the text at 0x007D43CC; otherwise null.
3. +0x18 = the heap. When null, return (still not loaded).
4. For each resource record, the count worked out again each pass: 0x005ACD70 (§4.4) on it with +0x18
   (read again each pass).
5. Loaded becomes true.

### 4.6 0x005AD290: map region record, add a resource

One argument, the table index; `ret 4`. 0x4C bytes of locals.

1. The low 16 bits of a local word (the new record's id) are set to 0; its upper half is not written.
2. The table is fetched with its size written into the argument's own slot (the index was read into a
   register first), then the mesh-name build with the entry at that index and the cast.
3. The mesh's visibility false, with no null test.
4. When the end is below the capacity-end (unsigned): the end goes up by 12; when the old end was not null
   the mesh, the index and the whole local word are written there. When the list is full nothing is added
   (the game does not grow it).

### 4.7 0x005AD410: map region record, release

No arguments.

1. The table entry is fetched with +0x14. When the entry address is not null and the region is loaded:
   - for each resource record (the byte offset kept in a local, the count recomputed each pass, the heap
     +0x18 read again each pass): when its mesh is not null and the mesh's bit 0x01 of +0x39 is set: the
     mesh's visibility false; 0x00438930 on the mesh with six words: the text "Front-end",
     "dummy", that same "Front-end" text, "FE_CameraShape", 0 and 0; the bit is cleared. Then, for every record, 0x005AD170 on it with the heap;
   - after the loop, when the load state (0x007D43E0) is not 7: loaded = false (stored after the heap is
     pushed), 0x005ABF90 with the heap (caller cleans up), +0x18 = null.
2. Always: 0x004BF5B0 on +0x1C with 0.

### 4.8 0x005AD500: map region record, show one interior level

One argument, the level (−1 for "by where the player is"); `ret 4`; returns a bool, which starts false.

1. The group is `LookUpHandle` of +0x1C. When not loaded or the group is null: return false.
2. The level count is the signed 16-bit value at group +0x38; when not above 0, return false.
3. When the level count is above the resource count (unsigned compare) **or** the level is at least the
   level count (signed): the table is fetched (the argument slot takes its size) and true is returned.
4. The player's position (the character whose pointer is at 0x00825A78, +0x64; no null test) is copied to
   a local.
5. For each level c from 0:
   - level not negative: the mesh of record c; the result becomes true **before** the null test; null
     skips; the alpha is 255 when c equals the level and 128 otherwise, made with `setne`, a subtract, an
     and with 0x7F and an add of 0x80, and pushed as the whole register; alpha slot;
   - level negative: the object at group +0x30, index c as a signed 16-bit value; null skips; 0x006312F0
     on it with the address of the player position. When true: the mesh of record c, the result true
     before its null test, alpha 255. When false: the mesh, alpha 128 (the result unchanged).
6. Return the result.

### 4.9 0x005AD630: step the load and release requests

No arguments; returns a bool. When not initialised: return false.

For each slot p of 0 and 1:

1. When release[p] is not 0x18: the region is 0x005ACA40 of it. When it is not null and is loaded:
   - when the load state is 7 or 8: 0x005AD410 on it; then when the state is 8 it becomes the last state;
   - otherwise: the last state takes the state, the state becomes 8, 0x005ACFA0 on the region with 0, and
     **return false**.
   Then (also when the region is null or not loaded): when the state is 7, return true; otherwise
   release[p] = 0x18 and return true. The other slot is not looked at.
2. Otherwise, only when both release ids are 0x18 and the terminating byte is false: active[p] is pushed,
   the state is set to 1, and 0x005ACA40 runs. When the region is not null and not loaded: a "started"
   flag becomes true, 0x005ACDF0 on it with null, and record[p] = the region.

After both slots: when "started", the state becomes 3. Return true.

### 4.10 0x005AD800: set the regions of interest

Three arguments (caller cleans up): region A and region B (bytes, widened without sign) and a bool
"from an interior trigger". The two widened ids are kept as two local `int`s, the **wanted** ids.

1. When not initialised and the bool is false:
   - when the current interior is not 0x18, A equals active[0] and B equals the exterior to restore:
     active[0] = A, active[1] = the current interior; return;
   - otherwise active[1] = B, active[0] = A, the current interior and the restore id both 0x18 (in that
     order); return.
2. When the load state is not 1: return.
3. When the bool is false and the current interior is not 0x18: its region (0x005ACA40); when not null and
   0x005AD500 on it with −1 is true, return. Otherwise the restore id and then the current interior
   become 0x18.
4. When active[0] equals B: 0x005AC050 with (1, 0); otherwise, when active[1] equals A: with (0, 1). One
   call site serves both.
5. For each active slot p: when its id equals either wanted id, that wanted id becomes 0x18. Otherwise,
   when its id is not 0x18, the region lookup is written out in place (the table's size into the first
   argument's slot); when the region is not null and loaded: record[p] = null, release[p] = active[p],
   active[p] = 0x18, the load state = 4.
6. When wanted[0] is not 0x18 it goes into active[0]; when wanted[1] is not 0x18 into active[1]. When
   active[0] equals active[1], active[1] becomes 0x18.
7. 0x005AD630 (§4.9); its result is not used.

### 4.11 0x005AD9C0: refresh after a load

One argument, a bool "force" (caller cleans up). One local.

1. When the load state is not 1 or "force" is true: the after-load byte becomes 1; when "force" and not
   initialised, 0x18 is stored into the current interior, active[0], active[1], release[0], release[1];
   return.
2. When not initialised: return. When bit 0x40 of byte +0x44 of the object whose pointer is at 0x0080AC04
   is clear: return.
3. When the current interior is not 0x18: 0x005AD630, the after-load byte = 0, return.
4. 0x004B4AE0 gives the current stream trigger; null returns. 0x004B8390 on it with (address of the local,
   address of the argument slot). 0x005AD800 with (the local, the argument slot's value, 0). The after-load
   byte = 0.

### 4.12 0x005ADA90: check the interior state

One argument, a bool "force" (caller cleans up).

1. Return when the load-all byte is true, when not initialised, when terminating, or when the load state is
   not 1.
2. When the counter (0x007D43E8) is below 30 and "force" is false: the counter goes up by one; return.
3. The region of the current interior (0x005ACA40). When it is not null:
   - "force": 0x005ACF10 on it;
   - loaded: 0x005AD500 on it with −1; when true, go to step 6;
   - not loaded and the current interior is not 0x18: the restore id takes active[1] (stored between the
     pushes); 0x005AD800 with (the low byte of active[0], the current interior, 1); the counter = 0;
     return.
4. (No region, or the level check false, or no interior.) When record[0] is not null: 0x005AD010 on it
   with 255.
5. When active[1] is above 11 (signed) and the restore id is not 0x18: 0x005AD800 with (the low byte of
   active[0], the restore id, 0). Otherwise, when record[0] and record[1] are both null and active[0] is
   not 0x18: 0x005AD9C0 with 0 (the null register pushed). Then the restore id and the current interior
   become 0x18.
6. The counter becomes 0, made as −1 plus 1.

The low byte of active[0] is pushed as a whole register whose upper bytes are left over; the callee reads
only the byte.

### 4.13 0x005ADD50: map region record, constructor

Two arguments, the table index and a resource count; `ret 8`. Exception frame with handler 0x00715E38 (for
the list member). +0x00, +0x04 and +0x08 = 0; the 0 for the later call is pushed; the frame state = 0;
loaded = false; +0x14 = the index; +0x18 = null; 0x004BF590 on +0x1C. When the count is above 0: 0x005AD340
on `this` with it (reserves the list). +0x0C is not written. Returns `this`.

## 5. The way-point helpers

### 5.1 0x005AE060: pull a point back inside the circle

Two arguments (caller cleans up): the address of two floats (x, y) and an `int` "inside". Returns a bool.

1. The limit is inside × 0.1 (0x00730C8C) + 0.55 (0x0074F850); when inside is 1 it is then replaced by
   0.575 (0x0074F84C). The negative limit goes into the second argument's slot; the limit into a local and
   stays on the float stack. The result starts false.
2. When x is greater than the limit the scale is the limit ÷ x; otherwise when x is less than the negative
   limit it is the negative limit ÷ x; otherwise go to step 3. With a scale: the result becomes true, x and
   then y are multiplied by it.
3. When y (as it now is) is greater than the limit: scale = limit ÷ y, x and y multiplied by it, return
   true. Otherwise when y is less than the negative limit: scale = negative limit ÷ y, the same, return
   true. Otherwise return the result.

### 5.2 0x005AE5B0: the elevation arrow

Four arguments (caller cleans up): a way-point record, the address of the player position, the address of a
16-bit width, and a fourth that is not read.

1. The marker's position: `LookUpHandle` of the marker's +0x30; its +0x20 when bit 0x08 of the marker's +0x45 is
   set, otherwise its +0x64; copied to a local.
2. When the player's y + 3.0 (0x0072F990) is less than the marker's y, the flip is false. Otherwise, when
   the player's y − 3.0 is greater than the marker's y, the flip is true. Otherwise return.
3. Stored in this order: the alpha static takes the record's +0x10; the x static takes width × 0.5 + the
   record's x (the width widened through the first argument's slot); the flip static; the y static takes
   the record's y.
4. 0x00675790 on the arrow sprite's +0x28 with the address of the x static.

### 5.3 0x005AE670: near the focal point

Five arguments (caller cleans up): a way-point record and the addresses of a 16-bit focal x, a 16-bit
focal y, a 16-bit size and a float distance out. Returns a bool.

1. Half the size (× 0.5). The icon centre x = half + the record's x (into the first argument's slot); y =
   half + the record's y (a local).
2. The focal x (as a float, kept in the size's slot) must have focal x + 10.0 (0x00763E28) greater than
   centre x and focal x − 10.0 less than it; then the same for focal y (kept in the focal x's slot) and
   centre y. Any failure returns false.
3. dx = focal x − centre x and dy = focal y − centre y; dx² and dy² are each stored and their sign bits
   cleared by an and with 0x7FFFFFFF; the distance is the square root of dy² + dx² (that order), stored
   through the last pointer. Return true.

### 5.4 0x005AE880: refresh a marker already in the pool

Six arguments (caller cleans up): the marker, icon, state, flip, elevation and clip. Returns a bool.

1. When not initialised: false. The iterator static is set to the pool's begin and moved one by one (stored
   each step) until a record whose marker is not null and equals the argument; none found: false.
2. On the marker: +0x44 = the state byte; +0x45 = (its bits with 0x02 and 0x04 cleared) or (flip & 1) ×
   2 or (elevation & 1) × 4; +0x3C = the icon; +0x40 = the clip.
3. On the record: +0x1C = the elevation byte; the import at 0x0072F200 prints "MIcon%02i" with the icon
   into a local; +0x14 = the flip byte; `FindObjectByName` of the local (four words removed together);
   when the result is not null and differs from +0x04 it replaces +0x04. Return true.

### 5.5 0x005AE940: positions of the mission markers

One argument, an array of ten positions (caller cleans up). Returns the number filled.

For each pool record in order (the pool size worked out once at the start): when the record and its
marker are not null, the marker's icon is compared with each of the four values at 0x007D442C (15, 16,
24, 25). On every match the marker's position (read as in §5.2 step 1) is copied to the next slot; when
ten are filled, return 10 at once. Return the number filled.

### 5.6 0x005AEB90: add a marker to the pool

Six arguments as §5.4 (caller cleans up). Returns a bool.

1. When not initialised: false.
2. §5.4 with all six; when true, return **false** (it was already in the pool).
3. When the marker is null, or the pool already holds 150 or more (unsigned), return true.
4. "MIcon%02i" with the marker's +0x3C (not the icon argument) is printed and found. When not found, return
   true.
5. `AllocateInHeap` with (0x20, 0x16); when not null the record's start is written out in place: +0x0C = 0,
   +0x08 = 0, +0x10 = −1.0, +0x14 = 0.
6. +0x00 = the marker, +0x04 = the sprite, +0x18 = 5, +0x14 = flip, +0x10 = 255.0, +0x1C = elevation.
   The marker's +0x45 is set as in §5.4 and its +0x40 takes the clip. The state argument is not stored.
7. 0x00448670 on the pool (0x00827BD8) with the address of a local holding the record (adds it). Return
   true.

### 5.7 0x005AED20: add a marker for an object, by id

Eight arguments (caller cleans up): the object id, the icon, two values passed on unread, state, flip,
elevation and clip. Exception frame with handler 0x00715E6A. Returns a bool.

1. Two function statics: under bit 0x01 of 0x00827BF0, 0x006DC230 with ("S01a", 0) into 0x00827BEC (the
   frame state 0 during the call); under bit 0x02, ("S01c", 0) into 0x00827BE8 (state 1).
2. The current mission is 0x0063ED70's result. When 0x004F1010's object has +0x10 not equal to 10 and the
   mission equals the first static, return false. When the mission equals the second static, return false.
3. Return false when the icon is below 2 or above 29, when the id is 0, or when `LookUpHandle` of the id is null.
4. The landmark set is 0x005AEA20's result. For each of 150 slots: the set's +0x30 array at that index (as
   a signed 16-bit value) is cast to `GOPoint` (no null test); `LookUpHandle` of its +0x30:
   - equals the object: return §5.4 with (that point, icon, state, flip, elevation, clip);
   - null, and no free point yet: it becomes the free point.
5. No free point: return false.
6. 0x00444310 on the object with ("tbe", 0); 0x005ADF40 on the free point with that result (callee
   cleans up). 0x005AE1E0 on the free point (callee cleans up) with (the object, icon, the two passed-on
   values, state, flip, elevation, clip).
7. When the object casts to `PositionObject`, bit 0x08 of the point's +0x45 is set, otherwise cleared.
8. Return §5.6 with (the point, icon, state, flip, elevation, clip).

### 5.8 0x005AEFC0: build the pool

No arguments.

1. 0x005AEB10 (empties the pool).
2. When not initialised: "CreateLandmarkIconSet();" through `Con::evaluate`; `radMemoryAlloc` with (0x16, 0x258)
   (seven words removed together). The begin is stored; when not null the end equals it and the
   capacity-end is it plus 0x258, otherwise both are null. "DL_IconElev" is found into the arrow sprite
   static and made visible (no null test). Initialised = true; 0x007D43EC = 7.
3. The landmark set is 0x005AEA20's result, kept at 0x00827BC8; when null, return.
4. The active count is set to 0. For each index below the set's signed 16-bit +0x38: the cast to
   `GOPoint`; null skips; `LookUpHandle` of its +0x30 null skips; §5.6 with (the point, its +0x3C, its
   +0x44 widened with sign, bit 0x02 of +0x45 as 0 or 1, bit 0x04 as 0 or 1, its +0x40); every point that
   got this far adds one to a register count.
5. The active count takes that count.

## 6. 0x005AFA00: `MissionFailHUD`, set which texts show

No arguments. One shared 0 is pushed before each branch below and serves as the last argument of whichever
call follows.

1. Visibility false on +0x8C, +0x6C, +0x70, +0x74, +0x78, +0x7C, in that order.
2. Bit 0x10 of +0xA0 clear: +0x80's text set to ("[MISSIONFAIL_YOUFAILED]", 0, 0). Set: +0x80's
   visibility false, +0x8C's true, and +0x68's text ("[MISSIONFAIL_CANCELLED]", 0, 0).
3. Bit 0x02 clear: +0x84's text ("[MISSIONFAIL_RESTARTMISSION]", 0, 0) and visibility true. Set: +0x84's
   visibility false.
4. Bit 0x04 clear: +0x88's text ("[MISSIONFAIL_CONTINUE]", 0, 0) and visibility true. Set: visibility
   false.

## 7. `MissionHUD`

### 7.1 0x005B03C0 and 0x005B0490: set the title, set the objective

One argument, the text; `ret 4`. The two bodies are the same except that the first works on +0x70 and the
second on +0x74; call that object T.

1. The length is counted in place and kept in the argument slot. When 0: T's text ("[NOKEY]", 0, 0); then
   the argument slot is overwritten with 1 and the function **jumps** to T's visibility slot (a tail call).
2. A copy is made with 0x004C0630. Its key state is 0x00678420 of the copy (five words removed together).
3. State 1: T's text (text, 0, 0) and visibility true. State 0: T's text (text, 0, 1) and visibility false.
   Otherwise: "REPRO_IsShowPMGTemplateData();" through `Con::evaluate` and `IsNonEmptyNonExcludedName`; when
   true, T's text (text, 0, 1) and visibility true; when false, nothing is set.
4. When the copy is not null it is freed with `OperatorDelete`.

### 7.2 0x005B06A0: show or hide the start layer

One bool; `ret 4`. 0x28 bytes of locals: a ten-word description record.

1. +0x6C's visibility takes the bool; the static byte 0x00827BF4 takes it.
2. True:
   - in the record, words 1, 5, 6, 7, 8 and 9 are set to 0 (word 1 before the find, the rest after
     pushing its argument); word 0 = the object `FindObjectByName` finds for "DL_MS_Start"; word 4 = 255; word 3 = 100;
     word 2 = 0.2 — these stored after (7, 0x40) are pushed for `AllocateInHeap`;
   - when the memory is not null, the record is copied by value (ten words) onto the stack and
     `BehaviourAnimPulse::BehaviourAnimPulse` (0x005DAF90) runs on it; +0x80 takes the result, or null.
3. False: when +0x80 is not null it is freed with `OperatorDelete` (no destructor is called) and set to
   null.
4. Always: "SetBlockingActionMap(false);" and then "MissionScreen_SetActionMap();" through `Con::evaluate`,
   ten words removed together.

## 8. 0x005B0860: `TeleportHUD`, set where the map blends to

Seven words of arguments, `ret 0x1C`: a position by value (x, y, z), a height, a step, a rate and a bool.

1. When +0x8C is null: +0xA0 = the bool; return.
2. +0x78's visibility true.
3. +0x80 = the position's y, +0x7C = x, +0x84 = z, then +0x80 = the height (replacing y).
4. 0x005A9750 on +0x8C with (the vector +0x7C/+0x80/+0x84 by value, the step, the rate, 1).
5. +0xA0 = the bool.

## 9. `DrugWarsHUD`

### 9.1 0x005B0B70: the turf goal texts

No arguments. 0x24 bytes of locals.

1. The turf is the turf menu's +0x38 plus its +0x28 (worked out in place). A "no more keys" byte is set to
   false.
2. Status = text to `int` of 0x00491A70("GetTurfStatus( %i );", turf); level the same with
   "TOM_GetTurfOwnershipLevel( %i );"; name = 0x00491A70("GetTurfName( %i );", turf), left as text. Eight
   words removed together.
3. Only when the current menu (+0x74) is the turf menu (+0x6C), for i from 0 to 3: the object found by
   name from 0x004C0D70("DW_Goal%i", i + 1) is stored in a four-pointer local array (i + 1 kept in a
   local); null skips.
   - i = 0: status 0 gives the text ("[TURF_Locked]", 0, 1); otherwise the text (0x004C0D70("%s %i%s",
     name, level, "[PERCENTOWNED]"), 0, 1). Then visibility true.
   - i above 0: when "no more keys" is false: key = 0x00491A70("GetTurfGoalTBE( %i, %i );", turf, i); two
     copies by 0x004C0630, first A then B; "no more keys" = (0x00678420 of A is below 1); twelve words
     removed together. When still false, the goal's text (B, 0, 0). A and then B are freed with
     `OperatorDelete`. Then (also when "no more keys" was already true) visibility = not "no more keys".

### 9.2 0x005B0E10: point the map at the selected front

No arguments. When the current menu (+0x74) is null, return.

1. Its selected data (slot +0x1C): 0x00491A70("GetFrontLocation( %i, %i );", turf +0x08, front +0x0C);
   0x004C11A0 with (address of a local vector, that text) reads the vector; five words removed together.
2. Its y + 2000.0 (0x0073EAE0).
3. On the map element (pointer at 0x00827514): 0x005A8D10 with 2 when the current menu is the front menu
   (+0x70), otherwise 1.
4. 0x005A9750 on the map with (the vector by value, 0.005, 1.0, 1).

### 9.3 0x005B2B40: build the front menu

No arguments. 0x10 bytes of locals.

1. When +0x70 is not null: its slot 0 with 1 (deleting destructor); +0x70 = null.
2. The allocator is 0x0043CC30 of the heap text at 0x007D4514 ("Front-end Modal"), kept in a local.
   `AllocateInHeap` with (0x44, the allocator) (three words removed together); when not null
   `GenericMenuClient::GenericMenuClient` (0x005C60A0) with the allocator; +0x70 takes it or null.
3. The turf data is the turf menu's slot +0x1C (kept in a local). The front count is text to `int` of
   0x00491A70("GetNumberOfFrontsInTurf(%i);", its +0x08).
4. The menu is +0x70's address plus 0x14, kept in a local. For i from 0 to 5:
   - when the menu address is not null (tested every pass): `AllocateInHeap` with (0x3C, the allocator); when not
     null, three objects are found, in this order, from 0x004C0D70 with i + 1 of "DrugWarsFrontIcon%i",
     "DrugWarsFrontText%i" and "DrugWarsFrontBack%i", each pushed as found, and
     `DrugWarsHUD::DrugWarsHUDFrontMenuItem::DrugWarsHUDFrontMenuItem` (0x005B0FF0) runs with (back, text,
     icon); 0x005C50B0 on the menu with the item or null;
   - when i is below the front count: `AllocateInHeap` with (0x10, the allocator); when not null
     `DrugWarsHUD::DrugWarsHUDMenuItemData::DrugWarsHUDMenuItemData` (0x005B1210) with (the turf, i);
     0x005C51E0 on +0x70 with it or null.
5. 0x0058E810 on the address +0x70 plus 0x14 with the object found by name for "DrugWarsFrontCursor"; 0x005C4980
   on what that returns, with no arguments; 0x005C5ED0 on the menu kept in step 4; 0x005C5320 on +0x70.
6. The meters: +0x98's slot +0x04 with 0, +0x9C's slot +0x04 with 0, +0x98's slot +0x10 with 1.5, +0x9C's
   slot +0x10 with 1.4.
7. +0xA0 takes the object found by name for "DrugWarsFrontUpgradeTitle" and +0xA4 the one for
   "DrugWarsFrontUpgradeOption"; the two words removed together.

## 10. 0x005B12C0: `ViceCopHUD`, confirm and close

No arguments. One local word.

1. Return when bit 0x10 of +0x60 is clear, or when the map element (0x00827514) has the legend shown
   (+0x163) or the modal mini map shown (+0x162).
2. When +0x80 is not null: its slot +0x18 with (0, "accept").
3. When the cash now (+0x78) differs from the cash on entry (+0x74): 0x00431630 with the difference.
4. The two data records are +0x80's slot +0x20 with 0 and then with 1 (no null test of +0x80 here).
5. When the first record's heat now differs from its heat on entry: the value through the local word is
   turned into a float; 0x00430570 (no arguments) gives the broker; 0x00431110 on it with (0x20, the
   float, 0). The same for the second record with 0x22, through the **same** local word.
6. "ML_IsMissionListGenerated();" through `Con::evaluate` and `IsNonEmptyNonExcludedName`; when true,
   0x005A9130 on the map element with "MissionList_StartIndex(-1);".
7. "MaxiMap_ModalShutDown();" through `Con::evaluate`. The map's +0x164 becomes false, written in place.
8. 0x005A42F0 on `this` with (0, 1); the 1 is a default the material leaves out.

## 11. What to check first when building

- 0x005AA1DE is not a function. It is a return address inside §2 and must not be built.
- §1: the copied y values stay in the centres when a blend is running; the third centre's branch uses
  calls where the other two are written out; the three lengths sit in argument slots and a local.
- §2 and §10 push trailing default arguments the material does not show (0x004F3940's last 1; 0x005A42F0's
  1), as do §4.4 (0x0047F1E0's 0x100) and every set-text call (the 0, 0 or 0, 1 pairs).
- §3: the zoom height is stored twice (before and after the clamp); the y of the returned centre is 0.
- §4.6 zeroes only 16 bits of the word it later copies whole; a full list is left as it is.
- §4.8 and §4.9 return from inside the loop; §4.9 handles only the first slot with a release request.
- §4.10's store orders in step 1 and its in-place lookup in step 5 are what the game has; its "state is
  1" test returns early.
- §5.6 ignores its state argument and returns false when §5.4 succeeds; §5.7 passes two values on to
  0x005AE1E0 only.
- §7.1 tail-jumps on an empty text; §7.2 and §4.7 free without a destructor.
- §9.3 step 5 makes four calls where the material shows fewer; check 0x0058E810's return value.
- §10 reuses one local word for both heat values.
