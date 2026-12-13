# SPEC-117: ground, ocean, markers, effects, instances, time of day, vehicle renderable, sounds, mover, mortar, shotgun, water behaviours, lights volume and load package — 30 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer: the game-object layer's sources for ground, load packages, ocean,
point-of-interest markers, effects, instances, rain, time of day, the vehicle renderable, locatable and zone
sounds, the game-object mover, the mortar, the shotgun, the state-prop plug-in behaviours and the lights
volume. Every step was then read again in the PC 1.00.2 game at the addresses given and says what the game
does. No code was compiled for this page; nothing here is confirmed by a match.

Eight of the 30 listed functions are engine code that the material only calls (the renderer's "create"
functions, a string helper, the sound manager's installers, the lights volume's constructor). They are
described more briefly, from the game alone, and marked "not in the material".

## 0. The functions

| Address | Size | Real owner | What | Section |
| :--- | ---: | :--- | :--- | :--- |
| 0x006430B0 | 389 | `GroundObject` | apply changes (slot 4) | §1.1 |
| 0x004C04F0 | 205 | engine string helper, not `GroundObject` | case-blind search for a word; not in the material | §1.2 |
| 0x004664A0 | 337 | renderer, not `GroundObject` | make a zone-package renderable; not in the material | §1.3 |
| 0x005E0360 | 520 | `OceanObject` | apply changes (slot 4) | §2.1 |
| 0x00466940 | 450 | renderer, not `OceanObject` | make an ocean renderable; not in the material | §2.2 |
| 0x005E7300 | 283 | `PoiMarkerObject` | apply changes (slot 4) | §3.1 |
| 0x005E7420 | 263 | `PoiMarkerObject` | update after the simulation (slot 9) | §3.2 |
| 0x005E7530 | 316 | `ShaftAndDiscMarker` | apply changes (slot 4) | §3.3 |
| 0x005E7670 | 370 | `ShaftAndDiscMarker` | update after the simulation (slot 9) | §3.4 |
| 0x005E81B0 | 371 | `EffectsObject` | constructor | §4.1 |
| 0x005E8C60 | 285 | `EffectsObject` | apply changes (slot 4) | §4.2 |
| 0x005E8D80 | 962 | `EffectsObject` | update after the simulation (slot 9) | §4.3 |
| 0x005E99D0 | 192 | `InstanceObject` | register a number of positions | §5.1 |
| 0x00466E90 | 456 | renderer, not `RainObject` | make the rain renderable; not in the material | §5.2 |
| 0x005ECAD0 | 323 | `TODObject` | apply changes (slot 4) | §5.3 |
| 0x005EE070 | 396 | `VehicleRenderableObject` | apply changes (slot 4) | §5.4 |
| 0x0049CA60 | 243 | sound manager, not `ZoneSoundObject` | install the collision sound player; not in the material | §6.1 |
| 0x0049CB60 | 307 | sound manager, not `ZoneSoundObject` | install the front-end and HUD sound player; not in the material | §6.2 |
| 0x005EF690 | 286 | `LocatableSoundObject` | apply changes (slot 4) | §7.1 |
| 0x005EF7E0 | 740 | `LocatableSoundObject` | update before the simulation (slot 8) | §7.2 |
| 0x006063C0 | 860 | `GameObjectMover` | update after the simulation (slot 9) | §8.1 |
| 0x00606EA0 | 527 | `MortarObject` | explode | §9.1 |
| 0x00607100 | 1,523 | `MortarObject` | update before the simulation (slot 8) | §9.2 |
| 0x00607CF0 | 1,134 | `ShotgunWeaponStateProp` | update after the simulation (slot 9) | §10.1 |
| 0x0060CF10 | 525 | `StatePropWaterCollisionBehaviour` | update (slot 4) | §11.1 |
| 0x0060D160 | 426 | `StatePropSnapToWaterBehaviour` | update (slot 4) | §11.2 |
| 0x0063C910 | 537 | `LightsVolumeObject` | apply changes (slot 4) | §12.1 |
| 0x004603D0 | 549 | the renderer's lights volume, not `LightsVolumeObject` | constructor; not in the material | §12.2 |
| 0x005DD210 | 332 | `LoadPackage`, not `LoadPackageChunkLoader` | finish setting up from code | §13.1 |
| 0x005DD5B0 | 1,022 | `LoadPackageChunkLoader` | load an object (slot 6) | §13.2 |

Things many sections use:

- `LookUpHandle` (0x00443A00, caller cleans up) turns a script handle into a pointer or null. `FindObject`
  (0x00444540, caller cleans up) takes (a name, 0). The "checked cast" is the run-time checked cast
  0x007027CC with (the object, 0, the source type, the target type, 0).
- 0x00462340 (caller cleans up) destroys a renderable through the address of its handle pointer;
  0x00462370 and 0x004623D0 (caller cleans up) take (a renderable handle, the address of a matrix).
- A scoped object that makes an allocator current: `ScopedHeap::ScopedHeap` with the allocator, undone by
  `ScopedHeap::~ScopedHeap`.
- "Apply changes" functions take one bool and the callee removes it; "update" functions take the flow-time
  pointer and the callee removes it.

## 1. `GroundObject`

**Layout used** (read from the game): +0x64 the position (three floats); +0xA5 a flag byte of the base
(bit 0x01 "reload the assets", bit 0x02 "is visible"); +0xA8 the renderable handle pointer; +0xB0 the
`LoadPackage` pointer; +0xB4 a byte of four one-bit flags: 0x01 create the collision, 0x02 create the
navigation mesh, 0x04 test that the resources exist, 0x08 create the debug collision drawables.

### 1.1 0x006430B0: apply changes (virtual slot 4)

One bool argument; the callee removes it. No exception frame.

1. The base's slot 4 (0x004430D0, `GameSimObject`) with the argument.
2. A local **name**: 0x00673C00 on the load package (+0xB0).
3. The name is searched, case-blind, for three words in turn with 0x004C04F0 (§1.2):
   - contains "shell": bit 0x04 is cleared and bits 0x01 and 0x02 are set, in one read–modify–write; then bit
     0x08 takes the value of the static bool at 0x0082FF20 (the bool is shifted left three places and merged
     in with the exclusive-or form the compiler uses for a one-bit field);
   - otherwise contains "detail": bits 0x01, 0x02 and 0x04 are set by a single "or" with 7 on the byte in
     memory; then bit 0x08 takes the static bool in the same way;
   - otherwise contains "pocket": bit 0x08 is cleared and bits 0x01, 0x02, 0x04 set, in one
     read–modify–write;
   - otherwise all four bits are cleared ("and" with 0xF0).
4. When the renderable (+0xA8) is not null and bit 0x01 of +0xA5 is set: 0x00462340 (caller cleans up) with
   the address of +0xA8, and then the pointer is set to null.
5. When the renderable is null (now or from the start): 0x004664A0 (§1.3; caller cleans up) with (the name,
   the result of 0x005DCB20 on the load package, 0). Bit 0x02 of +0xA5 is set, and then the result is stored
   at +0xA8. (The 0 is pushed before 0x005DCB20 is called.)
6. When bits 0x01 and 0x04 are both set: 0x00424E50 (caller cleans up) with (the name, 0x005DCB20 on the load
   package); when it returns null, bit 0x01 is cleared.
7. When bits 0x02 and 0x04 are both set: 0x00451910 with the same two arguments; when it returns null, bit
   0x02 is cleared.
8. Bit 0x08 is cleared (one "and" with 0xF7). In the material two assignments feed the flag through a test
   that is the constant false in this build; they leave this single store.
9. 0x00642F00 on `this` (create the optional components). Then `this`'s virtual slot +0x74 with the address
   of +0x64 (set the position to the current position).

The material's debug-drawable code (two more renderables, three static lists) is absent from this build.

### 1.2 0x004C04F0: case-blind search for a word in a text (not in the material)

A plain function of the engine's string helpers, (text, word), caller cleans up; the material only calls it.
From the game: two local buffers of 0x200 characters. The text and the word are each copied with the C
library's bounded copy (import at 0x0072F204) with a limit of 0x1FF, and the last byte of each buffer is set
to 0. Each buffer is then lower-cased in place, one character at a time (the character sign-extended and
passed to the import at 0x0072F114), the text first. The C library's substring search (import at 0x0072F1F4)
is called with (the first buffer, the second). When it returns null the result is null; otherwise the result
is the text argument plus the distance of the hit from the start of the first buffer.

### 1.3 0x004664A0: make a renderable for a zone package model (not in the material)

A plain function of the renderer, (name, inventory id, scene number), caller cleans up; the material only
calls it. Exception frame with handler 0x0070C8CB. From the game:

1. A scoped object makes the allocator in the word at 0x008111C8 current for the whole function.
2. When the scene number is below 0 or is 4 or more, return null.
3. The inventory is 0x0047E700 with the inventory id; when null, return null.
4. The model is looked up: the key is 0x006DC230 with (the name, 0); the inventory's slot +0x10 with (the
   address of a local caster object whose table is 0x00737870, the key). When null, return null.
5. 0x00471B10 on the model with the scene pointer: entry [scene number] of the pointer array at +0x04 of the
   object whose pointer is at 0x008111D0.
6. A second scoped object makes current the allocator that 0x004675B0 returns (called on the same object with
   10). Inside it a handle of 0xC bytes is made with `OperatorNew` and the constructor 0x00461870 with the
   model; a failed allocation gives null.
7. Both scoped objects end (the inner first); the handle is returned.

## 2. `OceanObject`

**Layout used:** +0xA5 the base's flag byte (bit 0x01 reload the assets, bit 0x02 visible); +0xA8 the
renderable handle; +0xB0 the ocean (a reference-counted drawing-layer object: slot 0 adds a reference, slot 1
releases one); +0xB4 the template name; +0xB8 the tuning template name; +0xBC, +0xC0, +0xC4, +0xC8 the
reflection red, green, blue and alpha scales; +0xCC, +0xD0, +0xD4 the water colour; +0xD8 detail opacity;
+0xDC detail texture scale; +0xE0 foam least height; +0xE4 foam greatest height; +0xE8 foam greatest
opacity; +0xEC, +0xF0 the two specular values; +0xF4 the room index (`int`). On the ocean template: +0x24
the inventory name, +0x2C the reflection texture name, +0x30 the detail texture name, +0x34 the foam texture
name.

### 2.1 0x005E0360: apply changes (virtual slot 4)

One bool argument; the callee removes it. No exception frame.

1. The base's slot 4 (0x004430D0) with the argument.
2. When the template name (+0xB4) is null, return.
3. `FindObject` with (the template name, 0), and the result converted with the run-time checked cast from
   `ScriptObject` to `OceanTemplate`. When that is null, return. (The cast's five arguments are pushed
   around the find call: four before it, then the find's result.)
4. When the renderable is not null and bit 0x01 of +0xA5 is set: 0x00462340 with the address of +0xA8, then
   the pointer is set to null.
5. The four names are tested in the order +0x24, +0x30, +0x2C, +0x34, each for "not null and first
   character not 0"; when all pass and the renderable is null: 0x00466940 (§2.2; caller cleans up) with
   (the reflection name, the detail name, the foam name, the inventory name, 0); bit 0x02 of +0xA5 is set;
   the result is stored at +0xA8.
6. When the renderable is not null:
   1. A local **ocean** is 0x00463650 (caller cleans up) with the renderable. The reference assignment is
      expanded in place: when the new one is not null its slot 0 is called; when the old one (+0xB0) is not
      null its slot 1 is called; the new one is stored.
   2. When the ocean is not null, eight setters are called on it, the ocean pointer read from +0xB0 again
      for each after the first: 0x00689880 with (+0xBC, +0xC0, +0xC4, +0xC8); 0x00689820 with +0xE0;
      0x00689840 with +0xE4; 0x00689860 with +0xE8; 0x00689800 with +0xDC; 0x006897E0 with +0xD8;
      0x006898C0 with (+0xCC, +0xD0, +0xD4); 0x006897B0 with (+0xEC, +0xF0).
   3. A local tuning template, null; when the tuning name (+0xB8) is not null and its first character is
      not 0, it becomes 0x005E0180 (caller cleans up) with (the name, 0).
   4. 0x005E0270 on `this` with (the tuning template, 0.0).
   5. When +0xB0 is not null, 0x00689AD0 on it.
7. When the renderable is not null and the room index (+0xF4) is greater than 0 (signed): the empty function
   0x005E1BB0 is called, caller cleans up, with (the renderable, the room index). The material's "set the
   room" is an empty function in this build but the call is kept.

### 2.2 0x00466940: make an ocean renderable (not in the material)

A plain function of the renderer, (reflection texture name, detail texture name, foam texture name,
inventory name, scene number), caller cleans up; the material only calls it. Exception frame with handler
0x0070C906. From the game:

1. A scoped object makes the allocator in the word at 0x008111C8 current for the whole function.
2. When the scene number is below 0 or is 4 or more, return null.
3. The inventory is 0x0047E710 with the inventory name; when null, return null.
4. Three locals, each null unless its name is not null and not empty, in which case it is 0x004654A0 (caller
   cleans up) with (the inventory, the name): first the reflection name, then the detail name, then the foam
   name.
5. A new object of 0x88 bytes (0x006E97D0) is built by `renderer::OceanRenderable::OceanRenderable` with
   the three; the result (null on a failed allocation) is stored in the static at 0x008111E0.
6. Its slot +0x18 is called with "OceanRenderable" — without a null test.
7. The scene, entry [scene number] of the pointer array at +0x04 of the object at 0x008111D0, has its slot
   +0x04 called with the static.
8. As in §1.3 step 6, a handle of 0xC bytes is made under a second scoped object, by the constructor
   0x00461870 with the static's value, and returned.

## 3. `PoiMarkerObject` and `ShaftAndDiscMarker`

**Layout used:** +0xA8 the state prop's id; +0xAC a script handle to the state prop; +0xB0 the id of the
object of interest; +0xB4 a script handle to it; +0xB8 the attach offset (three floats); +0xC4 the fixed
location (three floats); +0xD0 the default state name; +0xD4 the marker kind of the base. Added by
`ShaftAndDiscMarker`: +0xD8 the marker type (`int`; 0 is "on a character", 1 "at a position", −1 none);
+0xDC a bool "a valid position has been set"; +0xDD a bool "force the short form".

Handles are read with `LookUpHandle` every time they are used, and assigned with 0x004BF5B0 on the handle's
address. Members of the class used here: 0x005E7100 returns the location of interest through a vector
pointer; 0x005E7170 returns the distance from the player as a float. On a state prop: virtual slot +0x44
sets visibility, slot +0x80 sets the transform, 0x0060A6C0 is "is in this state" (one key) and 0x0060A780
"set the state" (one key). The cutscene manager is the object whose pointer is at 0x0080ECF4; its state is
the word at +0x270, and 0 is idle.

### 3.1 0x005E7300: `PoiMarkerObject`, apply changes (slot 4)

One bool argument; the callee removes it. No exception frame.

1. The base's slot 4 (0x004430D0) with the argument.
2. When the prop id (+0xA8) is not 0 and the prop handle looks up as null: 0x00443A30 with (the id, 0), the
   result converted with the run-time checked cast from `ScriptObject` to `StatePropObject`, and the handle
   assigned from it.
3. When the id of interest (+0xB0) is not 0: when its handle looks up as null, the same find and cast to
   `GameObject`, assigned to the handle at +0xB4. Then the id is tested again, and when it is still not 0,
   0x006607E0 is called on the fixed location (+0xC4) and its result dropped (the material's check that
   location and object are not both set; only the call is left).
4. When the default state name (+0xD0) is not null and the prop handle looks up as not null: a key is made
   by 0x006DC190 (caller cleans up) with (the name, 0). Then the class's "set the prop's state" member,
   expanded in place: when the prop handle looks up as not null, it is looked up once more and 0x0060A780
   is called on the result with the key. (So the handle is looked up three times on this path.)

### 3.2 0x005E7420: `PoiMarkerObject`, update after the simulation (slot 9)

One argument (the flow-time pointer, not used); the callee removes it. 0x4C bytes of locals: a position
vector and a matrix.

1. When the id of interest is not 0 and its handle looks up as null: `ScriptObject::Delete` on `this`, and
   return.
2. When the prop handle looks up as not null: it is looked up again and its slot +0x44 is called with false
   when the cutscene manager's state is not 0, and with true otherwise.
3. The position is fetched by 0x005E7100. The matrix is made the identity. The attach offset (+0xB8) is
   added to the position in place, x, then y, then z. `math::Matrix::FillTranslate` on the matrix with the
   position's address.
4. When the prop handle looks up as not null: looked up again, slot +0x80 with the matrix's address.
5. `this`'s slot +0x74 with the position's address.

### 3.3 0x005E7530: `ShaftAndDiscMarker`, apply changes (slot 4)

One bool argument; the callee removes it. 0x94 bytes of locals; no exception frame.

1. §3.1 with the argument.
2. A local position from 0x005E7100; a local matrix made the identity.
3. Two function statics, floats with values in the data and no guards: 0.2 at 0x007D9A18 (the height above)
   and 5.0 at 0x007D9A14 (the depth below). Both are read from memory at run time.
4. A local start point: the position with the first static added to y (the game adds the position's y to
   the loaded static). A local direction (0, −1.0, 0). A local ray-result record.
5. 0x004258B0 (caller cleans up) with: the address of the start, the address of the direction, the length
   (the second static plus the first, added at run time), a 64-bit mask with only bit 63 set (pushed as the
   words 0 and 0x80000000), the address of the result record, and a trailing 1 that the material's call does
   not show.
6. When it returns true: the position's y becomes the larger of the hit point's y (the float at +0x0C of
   the record) and 0.0 — the hit's y is tested as less than 0.0; when it is, 0.0 is taken, otherwise the
   hit's y — and +0xDC becomes true (the store is duplicated on both paths). When it returns false, +0xDC
   becomes false. The hit normal that the material copies is not used and leaves nothing.
7. `math::Matrix::FillTranslate` on the matrix with the position. When the prop handle looks up as not null:
   looked up again, slot +0x80 with the matrix's address. `this`'s slot +0x74 with the position's address.
8. When the marker type (+0xD8) is 0, the attach offset is cleared, written z, then y, then x.

### 3.4 0x005E7670: `ShaftAndDiscMarker`, update after the simulation (slot 9)

One argument, the flow-time pointer; the callee removes it. One local byte.

1. When the id of interest is not 0 and its handle looks up as null: `ScriptObject::Delete`, and return.
2. When +0xDC is false: `this`'s slot +0x10 (apply changes) with false.
3. The distance is 0x005E7170. Locals: a state key and a transition key, both 0; a bool **visible**, true.
4. Two function statics, floats in the data without guards: 40.0 at 0x007D9A20 and 2.0 at 0x007D9A1C. Four
   class statics hold keys: the shaft's state key at 0x0082ACE0 and transition key at 0x0082ACE4, the
   disc's state key at 0x0082ACE8 and transition key at 0x0082ACEC.
   - When the distance is not less than 40.0 and +0xDD is false: the two shaft keys.
   - Otherwise, when the distance is not less than 2.0: the two disc keys.
   - Otherwise, when the marker type is 0: visible becomes false.
5. When the prop handle looks up as not null, the state key is not 0 and the transition key is not 0:
   - when the cutscene manager's state is not 0: the prop's slot +0x44 with false;
   - otherwise: slot +0x44 with "visible"; then, when 0x0060A6C0 with the state key is false and 0x0060A6C0
     with the transition key is false, 0x0060A780 with the transition key. The handle is looked up afresh
     before each of these calls.
6. When the marker type is 0: §3.2 on `this` with the flow-time pointer (a direct call, not through the
   table).

## 4. `EffectsObject`

**Layout used:** +0x64 the position; +0xA8 the template name; +0xAC a pointer to the array of blood-pool
records; +0xB0 the number of records (6); +0xB4 footprint size (1.0); +0xB8 the greatest number of bloody
footsteps (10); +0xBC, +0xC0, +0xC4, +0xC8 the gore, head-shot, light-shot and heavy-shot effect sizes (all
1.0); +0xCC, +0xCD, +0xCE three debug bools (head shot, heavy shot, light shot); +0xD0 pool greatest radius
(1.0); +0xD4 pool step (0.02); +0xD8 an update interval (3); +0xDC a script handle to the `EffectsTemplate`;
+0xE0 a debug bool "play the debug effect"; +0xE4 its template name; +0xE8 its renderable handle.

A blood-pool record is 0x30 bytes: +0x00 position (three floats), +0x0C radius, +0x10 greatest radius, +0x14
the dead character, +0x18 a decal id, +0x1C a collision object, +0x20 a decal-triangle record (constructor
0x00425E20), +0x2C a bool "leaves footprints".

On a character: +0x34 the transform (16 words), +0x64 the position, +0x3A1 a bool "has stepped in blood",
+0x3A4 the count of steps since. The character set is the object at +0x40 of the object whose pointer is at
0x00822AF8: its count is the 16-bit value at +0x38 and its pointer array is at +0x30. The player is the
pointer at 0x00825A78. **"Find the player in the set"**, used three times below, is a loop over the set with
an `int` counter whose low 16 bits, sign-extended, index the array; an entry matches when the player pointer
is not null and equals it.

### 4.1 0x005E81B0: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x00717028.

1. `GameSimObject::GameSimObject` with (name, allocator). The table 0x00759DCC.
2. Stores, in this order: +0xA8 null; +0xB0 6; +0xB4 1.0; +0xB8 10; +0xBC, +0xC0, +0xC4, +0xC8 1.0; +0xCC,
   +0xCD, +0xCE false; +0xD0 1.0; +0xD4 0.02; +0xD8 3. This is declaration order, not the order of the
   material's initialiser list.
3. The handle at +0xDC is built by 0x004BF590 with null. Then +0xE0 false, +0xE4 null, +0xE8 null.
4. Body: the position is set to zero by three direct stores (+0x64, +0x68, +0x6C); no call is left.
5. The record array: `AllocateInHeap` with (the count times 0x30, the allocator); there is no count word in
   front of the block. When the block is not null and the count is at least 1, the constructor 0x00425E20
   runs on +0x20 of each record in turn. A failed allocation gives null. The pointer is stored at +0xAC.
6. A loop over the count (compared signed against +0xB0, re-read each time): for each record +0x14 becomes
   null, +0x1C null, +0x2C false, and the position (0, 0, 0) written x, y, z; the array pointer is read
   from +0xAC again for each of the four.

### 4.2 0x005E8C60: apply changes (slot 4)

One bool argument; the callee removes it. A local matrix; no exception frame.

1. The base's slot 4 (0x004430D0).
2. When the template name is not null and the template handle looks up as null: `FindObject` with (the
   name, 0), the checked cast from `ScriptObject` to `EffectsTemplate`, assigned to the handle (0x004BF5B0).
3. When +0xE0 is true: `FindObject` with (+0xE4, 0), cast to `ParticleEffectTemplate`. When that is not
   null:
   - when +0xE8 is not null, 0x00462340 with its address (the pointer is not cleared afterwards);
   - +0xE8 becomes 0x00465840 (caller cleans up) with (the word at +0x28 of the template, the word at +0x2C,
     and a trailing 1 the material's call does not show);
   - the player is looked for in the set; when found, its transform is copied to the local matrix;
   - 0x004623D0 (caller cleans up) with (the handle, the matrix's address). When the player was not found
     the matrix is passed uninitialised.

### 4.3 0x005E8D80: update after the simulation (slot 9)

One argument (not used); the callee removes it. 0x64 bytes of locals.

1. **Debug effect.** When +0xE0 is true and +0xE8 is not null: the player is looked for in the set, its
   transform copied to a local matrix when found, and 0x00462370 (caller cleans up) with (the handle, the
   matrix's address); the call is written once in the material and appears on both paths in the game. When
   +0xE0 is false and +0xE8 is not null: 0x00462340 with the address of +0xE8.
2. **Sea level.** A local sea level, 0.0. The ocean object is 0x004BF5D0 on the static script-object pointer
   at 0x0082FF08 with the word at 0x0082FF0C. A local bool **ocean active** is true when the ocean is not
   null and its virtual slot +0xB8 returns true; when active, the sea level is 0x005E0130 on the ocean.
3. **Characters.** The set's count is read once. For each character:
   1. When +0x3A1 is true and +0x3A4 is greater than +0xB8 (signed), +0x3A1 becomes false.
   2. A local copy of the character's position. A local bool **underwater**: ocean active, and the
      position's y is less than the sea level.
   3. When +0x3A1 is false and underwater is false: for each pool record (the array pointer and the count
      re-read each time round) whose +0x2C is true: the distance is the square root of the squared
      differences (record position minus character position) summed z, then y, then x; when it is at most the record's radius (+0x0C), the character's +0x3A1 becomes true and +0x3A4 becomes 0.
      The loop does not stop at the first hit.
4. **Debug shots.** A function static unsigned word at 0x0082ADF0 is read and never written. The block runs
   when +0xCC is true, or +0xCD is true, or (+0xCE is true and the static modulo 240 is 0, an unsigned
   division).
   1. The player is looked for in the set; when not found, return.
   2. A local direction is a copy of the vector 0x00574A50 on the player returns; its x and its z are each
      multiplied by −1.0 (the float at 0x007495E8).
   3. When +0xCC is true: 0x005E8AF0 on `this` with (the player, the direction's address).
   4. A local position is a copy of the vector that 0x00572480 on the player with 3 returns.
   5. When +0xCE is true, the class's "play a shot effect" member is expanded in place for the light case:
      when the template handle looks up as not null, it is looked up twice more (the material fetches both
      effect handles; here the first of the two gives the light handle, the word at +0x78 of the template,
      and the second result is not used); a local matrix is made the identity, 0x00661800 on it with the
      direction, `math::Matrix::FillTranslate` with the position; when the light handle is not null,
      0x004623D0 with (the handle, the matrix) and 0x004624B0 with (the handle, 0, +0xC4).
   6. When +0xCD is true, the same expanded again for the heavy case: of the two extra look-ups the second
      gives the heavy handle (+0x74 of the template); the size passed is +0xC8. The two expansions share the
      one local matrix.

## 5. `InstanceObject`, the rain renderable, `TODObject`, `VehicleRenderableObject`

### 5.1 0x005E99D0: `InstanceObject`, register a number of positions

`InstanceObject` derives from `ScriptObject` directly. Layout used: +0x20 the model name key; +0x28 the
`StatePropTemplate` pointer; +0x2C a 16-bit location handle; +0x30 a word of bit-fields whose low nine bits
are the greatest number of locations.

One `int` argument; the callee removes it. 0x14 bytes of locals (one search record).

1. The low nine bits of +0x30 take the argument (the exclusive-or merge the compiler uses for a bit-field).
2. A local cull distance, 5.0. The game keeps it in the argument's stack slot.
3. When the template is not null, the cull distance is the float at +0x40 of the template.
4. Otherwise the class's "find the active template" member is expanded in place. A search record of 0x14
   bytes is built: the model name key at +0x00, the 16-bit value 0xFFFF at +0x04, and zeros at +0x08, +0x0C
   and +0x10. The C library's binary search (import at 0x0072F1D8) is called with (the record's address, the
   start of the static array at 0x0082AE00, the element count, 0x14, the compare function 0x0046A550). The
   count is the array's end pointer (0x0082AE04) minus its start, divided by 0x14 as a signed division. When
   an entry is found, the cull distance is the float at +0x10 of it.
5. 0x004B3080 on the object 0x0042A180 returns (the state-prop manager), with (the handle at +0x2C, the cull
   distance, the template, the nine-bit count). The four arguments are pushed before 0x0042A180 is called.

### 5.2 0x00466E90: make the rain renderable (not in the material)

A plain function of the renderer, (streak particle-system name, splash particle-system name, inventory id,
scene number), caller cleans up; the material only calls it (from `RainObject`'s apply changes). Exception
frame with handler 0x0070C9A6. From the game:

1. A scoped object makes current the allocator 0x004675B0 returns, called on the object at 0x008111D0 with
   5.
2. When the scene number is below 0 or is 4 or more, return null. The inventory is 0x0047E730 with the id;
   when null, return null.
3. The streak system: the key 0x006DC230 with (the name, 0), then the inventory's slot +0x10 with (a local
   caster whose table is 0x00737890, the key). When it is not null, the splash system is 0x004654D0 (caller
   cleans up) with (the inventory, the splash name). When either is null, return null.
4. A new object of 0x454 bytes (0x006E97D0) is built by `renderer::RainRenderable::RainRenderable` with (the
   streak system, the splash system). Its slot +0x18 is called with the streak name, without a null test,
   and its word at +0x7C is set to 0.
5. A handle is made as in §1.3 step 6 (allocator from 0x004675B0 with 10; 0xC bytes; constructor
   0x00461870). Then 0x0069A890 on the object at 0x008111D0 with the renderable. The handle is returned.

### 5.3 0x005ECAD0: `TODObject`, apply changes (slot 4)

Layout used: +0x30 a bool "time of day is paused"; +0x34 the speed (float); +0x38 hours and +0x3C minutes
(unsigned); five arrays of six entries: +0x40 key-frame times (floats), +0x58 hold lengths, +0x70 transition
lengths, +0x88 names of the clear-weather settings, +0xA0 names of the rainy settings; +0xB8 a bool "rain is
on"; +0xBC the rain share (float); +0xC0 and +0xC4 the frames to fade rain in and out; +0xC8 a bool "apply
the environment data only".

One bool argument; the callee removes it. All the renderer functions below are plain functions where the
caller cleans up.

1. The base's slot 4, 0x004444D0 (`ScriptObject`'s), with the argument.
2. For i from 0 to 5: 0x00461B60 with (i, the key-frame time); 0x00461C30 with (i, the hold length);
   0x00461C50 with (i, the transition length) — the three calls' arguments are removed together; when the
   clear name is not null, 0x00461B80 with (i, the key 0x006DC230 makes from (the name, 0)); when the rainy
   name is not null, 0x00461BA0 the same way.
3. When +0xC8 is false:
   - 0x00461B50 with the negation of +0x30;
   - 0x00461B00 with the speed;
   - 0x00464D30 with (hours, minutes, 0);
   - the rain share clamped into the range 0.0 to 1.0: when it is not less than 0.0 and not greater than 1.0, the
     value; otherwise, when it is greater than 1.0, 1.0; otherwise 0.0. 0x00461C10 with (the clamped value,
     +0xC0, +0xC4);
   - 0x00461BC0 with +0xB8.
4. Otherwise the class's "sync to the renderer's time" member, expanded in place: 0x00461AE0 with (the
   address of +0x38, the address of +0x3C, the address of a local that is not used again).

### 5.4 0x005EE070: `VehicleRenderableObject`, apply changes (slot 4)

Layout used: +0x34 the transform; +0xA5 the base's flag byte; +0xA8 the renderable handle; +0xB0 the shadow's
renderable handle; +0xB4 the vehicle model name; +0xB8 the shadow model name; +0xBC the inventory name;
floats +0xC0 chassis shininess, +0xC4 chassis specular, +0xC8 chassis reflectiveness, +0xCC chassis dirt,
+0xD0 window transparency, +0xD4 window shininess, +0xD8 window specular, +0xDC window reflectiveness, +0xE0
window dirt, +0xE4 damage.

One bool argument; the callee removes it. 0x70 bytes of locals (one settings record).

1. The base's slot 4 (0x004430D0).
2. When the renderable is not null and bit 0x01 of +0xA5 is set: 0x00462340 with its address, then null. The
   same, separately, for the shadow handle.
3. When the model name is not null, the inventory name is not null, the model name is not empty, the
   inventory name is not empty (tested in that order) and the renderable is null: the inventory id is
   0x0042BF10 (caller cleans up) with the inventory name; the renderable becomes 0x00465E60 with (the model
   name, the id, 0); bit 0x02 of +0xA5 is set before the store.
4. The same five tests with the shadow name and the shadow handle: the handle becomes 0x00467590 with (the
   shadow name, the id from a second call of 0x0042BF10, 0, 1).
5. When the shadow handle is not null: 0x00462370 with (the handle, the address of +0x34).
6. When the renderable is not null: a local settings record is built by its constructor 0x00465050 (the
   material shows no constructor call; the record has one). Ten floats are copied into it, at these offsets
   of the record: +0x24 chassis shininess, +0x28 chassis specular, +0x3C chassis dirt, +0x40 window
   transparency, +0x44 window shininess, +0x30 chassis reflectiveness, +0x50 window reflectiveness, +0x60
   window dirt, +0x48 window specular, +0x08 damage (the order the game stores them in). 0x00462AA0 with (the
   renderable, the record's address).

## 6. The two sound-player installers called by `ZoneSoundObject` (not in the material)

`ZoneSoundObject`'s apply changes (0x005F1BF0, already matched) calls both. They are plain functions of the
sound manager, whose source the material does not contain; the material only shows the calls. The sound
manager is the object whose pointer is at 0x0081CBF8. Both have an exception frame for a temporary name
object (constructor 0x006EB7A0 with (text, 1); text getter 0x006EB6D0; destructor 0x006EBBD0).

### 6.1 0x0049CA60: install the collision sound player

One argument, a name; caller cleans up. Handler 0x0070E163. From the game:

1. When the manager's word at +0x11C is not 0, return.
2. The inventory is 0x0047E710 with "PermanentSound"; when null, return.
3. A local one-word description is set to null. A temporary name object is made from the argument; a 64-bit
   key is 0x006DC130 (caller cleans up) with (the name's text, 0, 0). The inventory's slot +0x10 is called
   with (the address of a local caster whose table is 0x0073AD64, the low half of the key); the high half is
   stored in the word after the caster's table pointer before the call. The result goes into the
   description; the temporary name is destroyed.
4. When the result is null, return. Otherwise a player of 0x6C bytes is allocated by 0x004A32D0 and built
   by `CollisionSoundPlayer::CollisionSoundPlayer` with the description's address (null when the allocation
   failed), and stored at +0x11C of the manager, whose pointer is read again.

### 6.2 0x0049CB60: install the front-end and HUD sound player

One argument, a pointer to a description whose first word is a name; caller cleans up. Handler 0x0070E183.
From the game:

1. When the manager's word at +0x120 is not 0, return. The inventory is found as in §6.1.
2. A local record of three words is zeroed. The sound is found as in §6.1 step 3, with the name read through
   the argument and a caster whose table is 0x0073AD6C; it is stored in the record's first word. When null,
   return.
3. When the text of the name object at +0x28 of the sound is not null, the record's second word becomes
   0x0049C480 (caller cleans up) with that text; the same with the name at +0x34 for the third word.
4. A player of 0x218 bytes is allocated by 0x004A3450 and built by `FeHudSoundPlayer::FeHudSoundPlayer`
   with the record's address, and stored at +0x120 of the manager.

## 7. `LocatableSoundObject`

**Layout used:** +0xB0 the sound point's template pointer; +0xB4 a pointer to the position vector the object
reports; +0xBC the sound player handle; +0xC0 the `LocatableSoundTemplate` pointer; +0xC4 the greatest
distance (float; negative means none); +0xC8 the layer name (one word); +0xD0 the template name; +0xD4 a
bool "enabled"; +0xD5 a bool "is one of the nearest"; +0xD6 a bool "master enabled". On the template: +0x24
the sound name, +0x28 the name of the dialogue point template.

Statics of the class: an array of three object pointers at 0x0082B49C (the nearest ones); the pointer at
0x0082B4A8 (the nearest "in the world" one); the index of the farthest of the three at 0x0082B4AC; a bool
"time of day changed" at 0x007DA9E4 (starts true). The sound manager's null layer name is the word at
0x0081CC08. The sound-player functions are plain functions where the caller cleans up: 0x0049AF90 is
playing; 0x0049AF70 stop, with a fade in milliseconds; 0x0049B020 is "in the world"; 0x0049AF50 start a
layer (handle, address of a layer name, a bool).

### 7.1 0x005EF690: apply changes (slot 4)

One bool argument; the callee removes it. 0x10 bytes of locals.

1. The base's slot 4 (0x004430D0).
2. +0xC0 is set to null; when the template name (+0xD0) is not null, +0xC0 becomes `FindObject` with (the
   name, 0), with no cast. (The material's assert with a checked cast leaves nothing.)
3. A local sound name: null, or the template's +0x24 when the template is not null.
4. +0xB0 is set to null; when the template is not null, +0xB0 becomes `FindObject` of (the template's +0x28,
   0) converted with the checked cast from `ScriptObject` to `SoundPoiTemplate`.
5. When the handle (+0xBC) is not null: 0x0049AEC0 with it, then null.
6. When the sound name is not null and not empty:
   - a local description of two words: the first byte true and the second word 2 (the 2 is the record's own
     default, written before the bool);
   - the handle becomes 0x0049C3D0 with the description's address;
   - 0x0049AFD0 with (the handle, true); 0x0049AFB0 with (the handle read from +0xBC again, true);
   - a local name object is built by 0x0043FEE0 from the sound name (the material passes the text
     directly; the game's "set the sound" takes a name object);
   - 0x0049CD30 with (the handle, the name object's address, the position pointer +0xB4, null).
7. `this`'s slot +0x74 with the position pointer (+0xB4). Then 0x005EF620 on `this` (update for the time of
   day).

### 7.2 0x005EF7E0: update before the simulation (slot 8)

One argument (not used); the callee removes it. 0x1C bytes of locals. The material's call to the base's
update and its debug overlay leave nothing.

1. When the handle is null, return. A local bool **playing** is 0x0049AF90 with the handle.
2. When (enabled is false, or nearest is false, or master enabled is false) and playing is true: 0x0049AF70
   with (the handle, 500).
3. When enabled is false, or master enabled is false, or the layer name (+0xC8) equals the null layer name,
   return.
4. When the "time of day changed" static is true: 0x005EF620 on `this`.
5. When nearest is true and playing is false: 0x0049AF50 with (the handle, the address of +0xC8, the
   negation of 0x0049B020 with the handle). Then nearest is set to false (always).
6. A local player position, (0, 0, 0), replaced by the player's position when the pointer at 0x00825A78 is
   not null.
7. A local squared distance: (player position minus this object's position), the squares summed z, then y,
   then x, expanded in place.
8. The next block runs when the greatest distance is less than 0.0, or the squared distance is less than
   the greatest distance squared:
   - **Not "in the world"** (0x0049B020 false): with i the farthest index, when entry i of the array is
     null it becomes `this`; otherwise a local vector is (player position minus that entry's position),
     its squared length is taken by a real call of `math::Vector::MagnitudeSqr`, and when that is greater
     than this object's squared distance, entry i becomes `this`.
   - **"In the world":** when 0x00572880 on the player (in a vehicle; no null test of the player) is false,
     or the squared distance is less than 3600.0 (the float at 0x00745EDC): a local farthest value starts at
     the largest float (0x00732B88); when the pointer at 0x0082B4A8 is not null, it is replaced by the
     squared length of (player position minus that object's position), again through a local vector and a
     real call; when the farthest value is greater than this object's squared distance, the pointer at
     0x0082B4A8 becomes `this`. The two local vectors of this step share one stack slot.
9. The farthest index is read again. When entry [index] is `this`: a local farthest value 0.0; for i from 0
   to 2 (unsigned): when entry i is null, the index static becomes i and the function returns; otherwise the
   squared distance from the player to entry i (in place, summed z, y, x) is compared, and when it is
   greater than the farthest value, it becomes the farthest value and the index static becomes i.

## 8. `GameObjectMover`

**Layout used** (the class derives from `ScriptObject`): +0x20 the speed (float); +0x24 the object's name;
+0x28 a script handle to the object being moved; +0x34 a script handle to the path (a game set: its count is
the 16-bit value at +0x38 and its pointer array is at +0x30); +0x38 the path index (`int`); +0x3C a pointer
to the array of attachment records and +0x44 its 16-bit count; +0x4C the goal position; +0x58 a flag byte:
bit 0x02 "moving", bit 0x04 "loop the path". An attachment record is 0x1C bytes: +0x00 a script handle to
the attached object, +0x04 a position offset, +0x10 a direction offset.

### 8.1 0x006063C0: update after the simulation (slot 9)

One argument, the flow-time pointer (its seconds are the float at +0x0C); the callee removes it. 0x5C bytes
of locals. No exception frame.

1. When the object handle looks up as null and the name (+0x24) is not null: `FindObject` with (the name,
   0), the checked cast to `GameObject`, assigned to the handle.
2. When the handle (still) looks up as null, return.
3. A local **object position**, a copy of the object's position (+0x64 of the looked-up object). The
   material also copies the object's direction; the copy is gone but one more `LookUpHandle` call, with its
   result dropped, is left behind.
4. **When bit 0x02 is set (moving):**
   1. The tolerance is 2.0 when the path handle looks up as not null, else 0.01.
   2. A local vector **to the goal** is the goal (+0x4C) minus the object position. Its squared length is
      summed z, then y, then x.
   3. *When the squared length is less than the tolerance squared:*
      - when the path looks up as not null, the path index is at least 0 and it is less than the path's
        count: the index goes up by one and is stored. When it is now at least the count: with bit 0x04 set
        it becomes itself modulo the count (signed); otherwise 0x00492520 (caller cleans up) is called with
        (`this`, 1, "OnMovementFinished") and then `GameObjectMover::Stop`. After that, when the index is at
        least 0: the path entry [index] (indexed by the low 16 bits, sign-extended) is converted with the
        checked cast to `GameObject`; when not null the goal becomes its position, otherwise
        `GameObjectMover::Stop`.
      - otherwise: the same console call, and then the stop member expanded in place: bit 0x02 is cleared,
        0x00606130 on `this`, and the path index becomes −1. (The console call is made before the bit is
        cleared; the two other stops in this function are real calls.)
   4. *Otherwise:* the distance is the result of `math::Vector::NormalizeSafe` on "to the goal". A step is
      the speed times the seconds, kept in the argument's stack slot. The smaller is taken with the distance
      as the first value: when the distance is less than the step, the distance, otherwise the step. "To the
      goal" is scaled by it, added to the object position, and the object's slot +0x74 is called with the
      position's address (the handle looked up again).
5. **Attachments.** The count is read once. For each record (indexed by the low 16 bits of the counter,
   sign-extended; the array pointer re-read at each use) whose handle looks up as not null:
   - a local matrix is copied from the identity matrix constant at 0x007F1BF0;
   - 0x004091C0 (caller cleans up) with (the address of the record's position offset, the address of its
     direction offset, the matrix's address);
   - when the moved object's handle looks up as not null (looked up again for the value), 0x006614D0 on the
     matrix with (the matrix's address, the address of the object's transform at +0x34);
   - the attached object's slot +0x80 with the matrix's address.

The material's assert in the "not moving" branch leaves nothing.

## 9. `MortarObject`

**Layout used:** +0x54 the direction; +0x64 the position; +0xA8 a sub-object whose own virtual slot +0x08
returns the state prop's sound player; +0x12C a script handle to the `MortarTemplate`; +0x134 a script handle
to the shooter; +0x138 a script handle to the weapon; +0x13C the speed; +0x140 the up force; +0x144 the life
time in milliseconds; +0x148 a bool "active"; +0x149 a bool "dud"; +0x14C the launch velocity (three floats).
On the mortar template: +0x180 speed decay, +0x188 up-force decay, +0x18C down force, +0x19C the explosion
template's name, +0x1A0 the fire template's name. Virtual slot +0x74 sets the position; slot +0x108 destroys
the prop.

Statics of the source file: a 64-bit ray mask at 0x0082C058 (low) and 0x0082C05C (high), filled on first
use; the name key of the characters' collision object at 0x0082C060 and of the player's at 0x0082C064; the
greatest life time, the float 4000.0 at 0x007DCE6C. The effects object is what 0x005E8350 (no arguments)
returns. The ocean object is 0x004BF5D0 on the static pointer at 0x0082FF08 with the word at 0x0082FF0C.

A ray-result record, as these functions read it: +0x00 the collidable hit, +0x04 the collision object,
+0x08 the hit point, +0x24 a triangle index, +0x28 a mesh pointer. The name key of a collision object is the
word at +0x5C of it.

### 9.1 0x00606EA0: explode

Arguments: a surface kind (`int`), a surface normal by value (12 bytes), a pointer to a ray result or null,
and a bool "it hit something"; the callee removes 0x18 bytes. 0x4C bytes of locals; no exception frame.

1. The effects object is fetched. 0x00609AB0 on `this` with 0.0 (set the health). "Active" becomes false.
2. When "dud" is true: slot +0x108 on `this`, and return.
3. The sound player is fetched (slot +0x08 of the sub-object at +0xA8); when not null, 0x004A6450 (caller
   cleans up) with (it, "explode").
4. When the "hit" argument is true:
   - **Hit a character** is true when the result pointer is not null, its +0x00 is not null, its +0x04 is
     not null and that collision object's name key equals the static at 0x0082C060.
   - When it hit a character: 0x005E8A70 on the effects object with the address of the position. Nothing
     else in this step.
   - Otherwise: when the template's fire template name (+0x1A0) is not null, `FindObject` with (the name, 0)
     and `StartFireUsingTemplate` with the result; when that gives an object, its slot +0x74 with the
     address of this position. Then the weapon handle is looked up; when it is not null, its weapon type is
     0x0060D710; when the type is 0x14, or (fetched a second time) 0x15, the effect kind is 0x14, otherwise
     0x16; 0x005E8010 on the effects object with (the effect kind, the surface argument, the address of the
     position, the address of a local up vector (0, 1.0, 0), the address of the normal argument). The game
     shares the call between the two kinds.
   The material tests "did not hit a character" twice; the game has one branch.
5. When the template's explosion template name (+0x19C) is not null: `FindObject` with (the name, 0) and the
   checked cast to `ExplosionTemplate`; a local matrix made the identity and given the position by
   `math::Matrix::FillTranslate`; a shooter id, 0, or the id (+0x10) of the shooter when its handle looks up
   as not null (looked up twice); `ExplosionTemplate::Explode` on the template, without a null test, with
   (the matrix's address, null, 1.0, the shooter id, null, null).
6. Slot +0x108 on `this`.

The template handle is looked up afresh for every read of the template.

### 9.2 0x00607100: update before the simulation (slot 8)

One argument, the flow-time pointer (+0x08 milliseconds, +0x0C seconds, both floats); the callee removes it.
0x74 bytes of locals; no exception frame.

1. The shooter is looked up once and kept. A local bool **fired by a non-player** is false only when the
   shooter is not null, the player pointer (0x00825A78) is not null and they are equal.
2. The speed becomes itself minus (the template's speed decay times the seconds); it is stored, and then,
   when it is less than 10.0, 10.0 is stored over it.
3. A local **displacement**: (the speed times the seconds) times the direction. A separate local is the
   launch velocity times the seconds; it is added to the displacement.
4. The up force becomes itself minus the template's up-force decay (not scaled by time). When "fired by a
   non-player" is false, (the up force minus the template's down force) times the seconds is added to the
   displacement's y.
5. The material then builds a random vector that nothing uses. What is left, three times over: the engine's
   random generator is advanced in place (the two state words at the address held in 0x00831660; the first
   becomes its low 16 bits times 0x9069 plus its high 16 bits, the second its low 16 bits times 0x4650 plus
   its high 16 bits), and the template handle is looked up with the result dropped.
6. A local **old position**, a copy of +0x64. A local **new position**, the displacement plus the position.
   Slot +0x74 with the new position's address.
7. When both words of the ray mask static are 0, it is filled from 0x004216C0 (caller cleans up) with
   "CollisionMortarRayBehaviourGroup" (a 64-bit result). There is no guard bit.
8. A local **own collidable**: null, or — when the shooter is not null and the object at +0x1AC of the
   shooter is not null — the word at +0xBC of that object. When not null: 0x00420830 (caller cleans up) with
   (it, false).
9. A local **vehicle collidable**, null, and a local **vehicle id**, 0.
   - When the shooter is not null: the vehicle id is `CharacterObject::GetVehicleID`; when it is not 0 and
     0x00636740 on the shooter's vehicle (0x005755D0) is not null, the vehicle collidable is the word at
     +0x20 of what 0x00636740 returns (the vehicle and its engine object are each fetched a second time).
   - Otherwise, when the weapon handle looks up as not null and the weapon's slot +0x138 is true: with the
     weapon looked up a third time, when 0x0060E630 on it (its vehicle) is not null and 0x00636740 on that
     is not null, the vehicle collidable is the word at +0x20 of the result (0x0060E630 is called three
     times and 0x00636740 twice).
   - When the vehicle collidable is not null: 0x00420830 with (it, false).
10. A local surface kind, 0. A local ray-result record. 0x00424050 (caller cleans up) with (the old
    position's address, the new position's address, the record's address, the mask's two words, 0.0, true,
    true, and two trailing values 0 and 1 that the material's call does not show). When it returns true:
    1. When the record's collidable and collision object are both not null and the collision object's name
       key equals either static (0x0082C060 first, then 0x0082C064): the character is the word at +0x14 of
       the collidable; when its vehicle id is not 0 and equals the local vehicle id, the rest of step 10 is
       skipped.
    2. Slot +0x74 with the address of the record's hit point. A local surface normal (0, 1.0, 0).
    3. When the record's mesh pointer is not null: a local decal-triangle record is built by 0x00425E30 with
       (the collision object, the triangle index, 0); the surface normal becomes a copy of what 0x00425F30
       returns (called on the triangle with the address of a temporary); the effects object is fetched and,
       when not null, the surface kind becomes 0x00426020 on the triangle and 0x005E7FD0 is called on the
       effects object with (0x14, the surface kind, the triangle's address, the address of the hit point,
       the address of a temporary up vector (0, 1.0, 0)).
    4. §9.1 with (the surface kind, the surface normal by value, the record's address, true).
11. When "active" is true, the new position's y is less than the old position's y, and the ocean object is
    not null: a local hit position, a copy of the old position; the ocean object is fetched again and
    0x005E0570 is called on it with the addresses of the old position, the new position and the hit
    position; when true, slot +0x74 with the hit position and §9.1 with (5, (0, 1.0, 0) by value, null,
    true).
12. When the vehicle collidable is not null: 0x00420830 with (it, true). Then the same for the own
    collidable.
13. The life time becomes itself plus the milliseconds and is stored; when it is greater than 4000.0 (read
    from the static): §9.1 with (the surface kind, (0, 1.0, 0) by value, null, false).
14. 0x0060A5B0 on `this` with the flow-time pointer (the base class's update). The material's debug locator
    drawing leaves nothing.

Each "(0, 1.0, 0) by value" is first written to a local vector and copied from there onto the stack.

## 10. `ShotgunWeaponStateProp`

**Layout used:** +0x64 the position; +0x150 the `WeaponTemplate` pointer; +0x160 the index in the target set
to go on from (`int`); +0x164 a 16-bit count of victims; +0x166 a 16-bit count of frames waited; +0x168 a
bool "firing". On the weapon template: +0xE4 the spread shape's base width, +0xE8 its top width, +0xEC its
length, +0xF0 the length within which damage is full, +0xF4 the damage. On the owner: +0x10 its id, +0x68
its position's y, +0x224 the bullet direction of its intention record (three floats).

### 10.1 0x00607CF0: update after the simulation (slot 9; the same function fills slot 9 of `AK47ShotgunWeaponStateProp`)

One argument (not used); the callee removes it. The function keeps a frame pointer and aligns its stack to 8
bytes; exception frame with handler 0x00717C58 (for the mask static and the damage record). 0x114 bytes of
locals.

1. When "firing" is false, return. When the frames waited (signed 16-bit) is 1 or less, it goes up by one
   and the function returns.
2. The owner is 0x00575460 on `this`. The target set is 0x004BF5D0 on the static pointer at 0x0082CDBC with
   the word at 0x0082CDC0; its count is the 16-bit value at +0x38, read once. A counter i starts at +0x160.
3. For i while it is less than the count: the set's entry (indexed by the low 16 bits of i, sign-extended)
   is converted with the checked cast from `ScriptObject` to `CharacterObject`. The entry is examined only
   when the cast is not null, 0x00572C30 on it (dead) is false and its virtual slot +0x48 (asleep) is false:
   1. Locals: **my position**, a copy of +0x64; **my direction**, a copy of the owner's +0x224; a height,
      my position's y minus the owner's y; **target position**, the victim's position with the height added
      to y; **target direction**, target position minus my position; the **distance**, the result of
      `math::Vector::NormalizeSafe` on the target direction.
   2. Go on only when the distance is less than the template's length (+0xEC).
   3. A vertical miss: the absolute value of (my direction's y minus the target direction's y), times the
      distance; the absolute value is taken by clearing the sign bit of the stored float. Go on only when it
      is less than a function static float, 1.0 at 0x007DCF50 (in the data, no guard).
   4. A local trapezoid record is built by 0x00612D90 and filled: centre (my position's x, my position's
      z); direction (my direction's x, my direction's z); +0x10 the template's +0xE8; +0x14 the template's
      +0xE4; +0x18 the template's +0xEC; +0x1C 1.0. A local array of four two-float points is constructed
      with the array-construction helper 0x00401A90 (the array, 8, 4, the empty function 0x0046D130).
      0x00613450 (caller cleans up) with (the record, the array).
   5. A local point (target position's x, target position's z). Go on only when 0x00612B50 (caller cleans
      up) with (the array, the point's address) is true.
   6. A local **start**, a copy of my position; a local **finish** filled by 0x00611190 (caller cleans up)
      with (the victim, the finish's address, 1).
   7. A function static 64-bit mask at 0x0082C068/0x0082C06C with guard bit 0x1 in the word at 0x0082C070,
      made by 0x004216C0 with "CollisionShotgunRayBehaviourGroup".
   8. 0x00424050 with (start, finish, a local ray-result record, the mask's two words, 0.0, true, true, 0,
      1). When it returns true (something is in the way), go on to the next entry.
   9. Otherwise the victim is hit:
      - a local impulse is made by a real call of 0x00402A70 (caller cleans up) with (the impulse's address,
        a function static float 10000.0 at 0x007DCF4C read from memory, the target direction's address);
      - a local damage record is built by 0x005745C0 with 6;
      - the damage is the template's +0xF4; when the distance is greater than the template's +0xF0, it is
        multiplied by (length minus distance) divided by (length minus full-damage length), the quotient
        formed first;
      - it is clamped by a real call of 0x00402990 (caller cleans up) with the addresses of the damage, a
        local 10.0 and a local 10000.0 (the 10000.0 is stored first; the 10.0 reuses the distance's stack
        slot), and converted by a real call of 0x00437550;
      - the record gets the impulse at +0x04, the converted damage at +0x10 and the owner's id at +0x24;
      - 0x00579DC0 on the victim with the record's address;
      - the victim count goes up by one (a 16-bit add), +0x160 becomes i plus 1, the damage record is
        destroyed (0x00402380), and the loop ends with i unchanged.
4. When the victim count (signed 16-bit) is greater than 4, or i is at least the count, "firing" becomes
   false.

The material's debug overlay at the top of the function leaves nothing.

## 11. The two water behaviours of state props

Both classes are declared inside the source file, not in a header. Both updates are virtual slot 4 of their
class and take the flow-time pointer (seconds at +0x0C); the callee removes it. The ocean object is what
0x0060AA90 (no arguments) returns; its virtual slot +0x100 takes (x, z, the address of a height, the address
of a normal) and fills the two.

### 11.1 0x0060CF10: `StatePropWaterCollisionBehaviour`, update

**Layout used:** +0x04 a script handle to the state prop; +0x08 a pointer to the attributes; +0x0C a bool
"has hit the water"; +0x10 the seconds left before destruction (negative: none). Attributes: +0x00 the test
height offset; +0x04 the delay before destruction; +0x08 the snap height offset; +0x0C a script handle to
the splash `ExplosionTemplate`. On the state prop: +0x10 its id, +0x34 its transform, +0xC8 its engine
object (whose +0xD0 is the collidable); slot +0x74 sets the position and slot +0x78 the direction.

0x58 bytes of locals. The prop handle is looked up again at every use.

1. When the prop handle looks up as null, or the attributes pointer is null, return.
2. When the time left is not less than 0.0: the seconds are subtracted and the result stored; when it is now
   at most 0.0, 0x0060AA20 on the prop (start its destruction).
3. The ocean is fetched; when null, return. A pointer to the prop's transform is kept.
4. **When +0x0C is false:**
   1. The ocean's slot +0x100 with (the transform's +0x30, its +0x38, the address of a local water height,
      the address of a local normal that is not used).
   2. The rest runs only when (the transform's +0x34 plus the attributes' +0x00) is less than the water
      height.
   3. +0x0C becomes true. A local collidable: null, or the word at +0xD0 of the prop's engine object when
      that is not null.
   4. A real call of 0x00402A40 (caller cleans up) with (the transform's +0x14, 0.0, and a third value
      0.00001 that the material's call does not show). When it is true, a local direction takes x and z
      from the transform's second row (+0x10, +0x18); otherwise from its third row (+0x20, +0x28). Its y is
      set to 0 (the row's y is never copied). It is normalised.
   5. The prop's slot +0x78 with the direction's address. The time left becomes the attributes' +0x04.
   6. When the splash template handle looks up as not null: a local matrix is a copy of the transform with
      its +0x34 replaced by the water height; `ExplosionTemplate::Explode` on the splash template (looked
      up again) with (the matrix's address, the collidable, 1.0, the prop's id, null, null).
5. **Otherwise:** a local position is a copy of the transform's fourth row; the ocean's slot +0x100 as
   before; the position's y becomes the water height plus the attributes' +0x08; the prop's slot +0x74 with
   the position's address.

### 11.2 0x0060D160: `StatePropSnapToWaterBehaviour`, update

**Layout used:** +0x04 the state prop's engine object; +0x08 a pointer to the attributes (one float, the
snap height offset); +0x0C a bool "snapping". On the engine object: +0x54 its transform. Statics: a key at
0x0082CCBC (the name key of "crateFloatingA"); a function static float 0.012 at 0x007DDBA8, in the data with
no guard.

0x60 bytes of locals: a matrix, a normal, a water height, an impulse vector.

1. When the engine pointer or the attributes pointer is null, return. The ocean is fetched; when null,
   return.
2. A local matrix is a copy of the engine's transform. The ocean's slot +0x100 with (the matrix's +0x30,
   its +0x38, the water height's address, the normal's address).
3. **When +0x0C is false:** the owner object is fetched first, 0x004AD0C0 on the engine.
   - When the position's y (the matrix's +0x34) is less than 0.0, or the absolute value of (y minus the
     water height) is less than 0.5: +0x0C becomes true and 0x004AE1B0 is called on the engine with false.
     The absolute value is taken by masking the stored float with 0x7FFFFFFF, the mask held in a register.
   - Otherwise, when all of these hold in turn: the owner is not null; its virtual slot +0x58 returns true;
     the word at +0x0C of its template (the script handle at +0xC0 of the owner, looked up) equals the key
     static; 0x004ACDE0 on the engine is not null; and bit 0x01 of the byte that 0x004ACDE0 (called again)
     points to is set — then a local vector (0, −10.0 times a mass, 0) is built and 0x0060A960 is called on
     the owner with (its address, 0). The mass is the float that the word at +0x68 of the template points
     to; the 0 is a default the material's call does not show.
4. **When +0x0C is (now) true:**
   - the water height becomes itself plus the attributes' offset, and is stored;
   - the absolute value of (the water height minus y) is compared with the static;
   - when it is greater: when the water height is greater than y, y becomes the static plus y; otherwise y
     becomes y minus the static;
   - when it is not greater: y becomes the water height;
   - 0x004ADF20 on the engine with the matrix's address.

## 12. `LightsVolumeObject`

**Layout used** (the class derives from `ScriptObject`): +0x0C the object's hash key; +0x20 a pointer to the
lights volume (0x28 bytes). Members of the base used here: 0x00444310 reads an attribute, with (a name, 0);
0x004453D0 writes one, with (a name, null, a text or null).

### 12.1 0x0063C910: apply changes (slot 4)

One bool argument; the callee removes it. Exception frame with handler 0x00719349 (for the scoped allocator
and the `new`). 0x5CC bytes of locals: an array of 100 vectors, a 256-character name buffer, and smaller
ones.

1. The base's slot 4, 0x004444D0, with the argument. When the argument is false, return.
2. When +0x20 is not null: 0x00464140 (caller cleans up) with the hash key, and +0x20 becomes null. The old
   volume is not freed here.
3. Locals: a bool **found**, true; a count, 0; a height, 0.0. A loop, entered while the count is below 100
   and repeated while "found" is still true:
   - the name is printed into the buffer with the format "point%d" and the count (the C library's formatted
     print, import at 0x0072F200);
   - the attribute of that name is read; when it is not null and its length, taken by a string-length loop
     expanded in place, is not 0, a vector is parsed from it by 0x004C11A0 (caller cleans up; called with
     the address of a temporary and the text, returning the temporary's address) and copied to the next
     array entry, and the count goes up; otherwise "found" becomes false;
   - the attribute is then written with (the name, null, null), which removes it.
4. The attribute "height" is read; when not null and not empty, the height is 0x004C0880 (caller cleans up)
   of it. The attribute is removed the same way.
5. The attribute "lightGroupName" is read into a local.
6. When the count is greater than 0: a scoped object makes allocator 8 current; a new object of 0x28 bytes
   (`OperatorNew`) is built by §12.2 with (the count, the array, the height), or is null when the
   allocation failed; it is stored at +0x20; then 0x004640D0 (caller cleans up) with (the hash key, the
   volume, the key 0x006DC230 makes from (the group name, 0)).
7. "lightGroupName" is removed. When the attribute "numPoints" reads as not null, it is removed too.

The material's leading check for a 101st point, and its two asserts, leave nothing.

### 12.2 0x004603D0: the lights volume's constructor (not in the material)

A member of the renderer's lights-volume class, whose source the material does not contain; the material
only shows the `new`. Arguments (a count, a pointer to an array of vectors, a height); the callee removes
0xC bytes; returns `this`. Exception frame with handler 0x0070C628. From the game:

The object: +0x00, +0x04, +0x08 an array of two-float points (begin, end, capacity end); +0x10 a float, the
mean of the points' y; +0x14 the height; +0x18 a centre (three floats); +0x24 a radius.

1. The three array words are zeroed; +0x10 becomes 0 and +0x14 the height argument.
2. Room is reserved for the count: when the count is not 0, `OperatorNew` of (count times 8) bytes; on
   success begin and end take the block and the capacity end the block plus the size, on failure end and
   capacity end are zeroed.
3. When the count is not greater than 0 or the array pointer is null, return.
4. Locals: a least corner, all three 1.0e12 (the bits 0x5368D4A5), and a greatest corner, all three
   −1.0e12; a running sum of y, 0.0.
5. For each input vector: each component of the least corner is replaced by the vector's when the corner's
   value is not less than it; each component of the greatest corner is replaced when the corner's value is
   less than it; the pair (the vector's x, the vector's z) is appended to the array (only while the end is
   below the capacity end); the vector's y is added to the sum.
6. +0x10 becomes the sum divided by the count converted to float.
7. The centre is (greatest plus least) times 0.5 for each component. The radius is the length of (centre
   minus least), the squares summed z, then y, then x.

## 13. `LoadPackage` and its chunk loader

**Layout used on a `LoadPackage`:** +0x30 the pointer array of its member objects and +0x38 their 16-bit
count (it is a game set); +0x48 a pointer to its template array (a small record: begin, end, capacity end,
and a fourth word); +0x4C its stream package; +0x50 a word whose low six bits are the package type: 1 a
sub-zone, 2 a conditional sub-zone, 0xC a pocket; a value with either of the low two bits set is "some kind
of sub-zone". On a load object: +0x24 its template pointer, +0x28 its 16-bit resource id (0xFFFF means
none).

### 13.1 0x005DD210: `LoadPackage`, finish setting up from code

This function is filed under the chunk loader on the list because the loader is its only caller; it is a
member of `LoadPackage` (defined in the load package's own source file). No arguments. Exception frame with
handler 0x00716CC3 (for the scoped allocator and the `new`).

1. A local count of resources: the member count, sign-extended. When the type has either of the low two bits
   set, the result of 0x00652580 (no arguments; in this build a function that returns a constant) is added.
2. 0x00438400 on the stream package with the count.
3. When the type has either of the low two bits set: the empty function 0x005E1BB0 is called, caller cleans
   up, with (the package's name from 0x00673C00, the stream package). The material's debug-drawable
   resources are gone, but the call and its arguments remain.
4. While the member count is greater than 0 (signed 16-bit):
   1. The load object is entry 0 of the array.
   2. When its resource id is not 0xFFFF: 0x004B65F0 on the stream package with the id.
   3. When its template is not null:
      - when +0x48 is null: under a scoped object that makes allocator 9 current, a record of 0x10 bytes is
        made with `OperatorNew`; its array is given room for (the member count) pointers — `OperatorNew` of
        four times the count, begin and end set to the block and the capacity end to the block plus the
        size; a count of 0 zeroes the three words; a failed block zeroes end and capacity end — and it is
        stored at +0x48 (null when the record's allocation failed);
      - the template is appended: when the array's end is below its capacity end, the end moves on by four
        and the pointer is written at the old end.
   4. `ScriptObject::Delete` on the load object, which removes it from the set.

### 13.2 0x005DD5B0: `LoadPackageChunkLoader`, load an object (slot 6)

Four arguments (a pointer to the result, a name, the chunk file, an inventory); only the chunk file is used;
the callee removes 0x10 bytes. 0xB0 bytes of locals; no exception frame.

Reading helpers: 0x004C1150 (caller cleans up) reads a text from (the file, a buffer, the buffer's size).
**"Read a bool with a default"** is expanded in place each time: one byte is read by 0x006EB050 on the
object at +0x284 of the file with (the byte's address, 1, 1, 1); the value 0xFF gives the default, anything
else gives "not 0". 0x00445610 on a script object with (the file, an attribute name) sets that attribute
from the file.

1. A local buffer of 128 characters is zeroed. The package's name is read into it (size 0x80).
2. Two bools are read, both with default false: **sub-zone** and **conditional sub-zone**.
3. When sub-zone is true and `FindEntryByName` (caller cleans up) with (the buffer, 5) is null, return.
4. A new `LoadPackage`: `AllocateInHeap` with (0x58, 9) and `LoadPackage::LoadPackage` with (the buffer,
   9); null on a failed allocation. No later use tests it for null.
5. When sub-zone is true the type field becomes 1; otherwise, when conditional sub-zone is true, it becomes 2
   (each a mask-and-set on the word at +0x50).
6. The attribute "slotName" is set from the file.
7. The buffer is read again (the parent group's name), and then a second local buffer of 32 characters (the
   inventory name, size 0x20).
8. A local parent group, the pointer at 0x0082A2B8. When a case-blind compare (import at 0x0072F244) of the
   inventory name with "::Permanent" gives 0: the parent becomes the pointer at 0x0082A2B4 and the
   inventory name's first character is set to 0. Otherwise, when the first buffer is not empty: the parent
   becomes `FindObject` with (the buffer, 0).
9. 0x004453D0 on the package with ("inventoryName", null, the inventory name).
10. The first buffer is read five more times (size 0x80 each); only the reads matter.
11. A bool is read with default true; 0x00445470 on the package with ("active", null, the bool).
12. A bool **pocket** is read with default false; when true, the type field becomes 0xC.
13. A bool **global prerequisite** is read with default false. The first buffer is read once more (the
    prerequisite's name). Four bytes are read and dropped: 0x006EB050 with (a local's address, 1, 4, 1).
14. While 0x006EB110 on the file is true: when 0x006EB150 on the file returns 0x08800106, a load object is
    made — `AllocateInHeap` with (0x2C, 9) and `LoadObject::LoadObject` with (null, 9) — and its attributes
    "resourceName", "resourceName2", "resourceName3", "templateName" and "streamedTemplateName" are set
    from the file in that order; then its slot +0x10 with false, its slot +0x14 with false, the package's
    slot +0x74 with the load object, and the load object's slot +0x18. In every case 0x006EB300 on the file
    follows.
15. 0x005DC8F0 (caller cleans up) with the "global prerequisite" bool; the package's slot +0x10 with true;
    0x005DC8F0 with false.
16. When the package's stream package (+0x4C) is not null and "pocket" is true: 0x004B4A60 (caller cleans
    up) with 1 is called twice, the first result giving the start (its first word) and the second the end
    (its second word) of an array of stream-package pointers. With an index from 0: for each entry, the name
    is the first word of the stream package; when it is not null, not empty, and a case-blind compare of
    (the first buffer, the name) gives 0, the index is stored as a 16-bit value at +0x1A of this package's
    stream package and the search ends.
17. The package's slot +0x14 with true; §13.1 on the package; the parent group's slot +0x74 with the
    package.

The material's asserts and its memory-tracker calls leave nothing.

## 14. What to check first when building

- The eight "not in the material" functions (§1.2, §1.3, §2.2, §5.2, §6.1, §6.2, §12.2) belong in the
  engine's renderer, string-helper and sound-manager files, not in the game-object files the list names.
- §13.1 belongs in the load package's file, and §9.1 is a non-virtual member called three times from §9.2.
- Members expanded in place: "set the prop's state" (§3.1), "play a shot effect" twice (§4.3), "find the
  active template" as a library binary search (§5.1), "sync to the renderer's time" (§5.3), the stop member
  once of three uses (§8.1), "read a bool with a default" six times (§13.2).
- Real calls where a helper might be expected in place: the squared length of the two "farthest" vectors
  (§7.2), the scalar-times-vector, clamp and float-to-int of §10.1, and the "nearly equal" test of §11.1.
- Function statics without guard bits, with values in the data: §3.3 (0.2, 5.0), §3.4 (40.0, 2.0), §10.1
  (1.0, 10000.0), §11.2 (0.012); with a guard bit: the 64-bit mask of §10.1. The mortar's mask (§9.2) is a
  file static filled when both its words are 0.
- Default arguments the game really pushes: the trailing 1 of the thin ray cast (§3.3), the trailing 0 and 1
  of the ray test (§9.2, §10.1), the third value of "nearly equal" (§11.1), the 0 after the impulse vector
  (§11.2), the 1 of the particle renderable's create (§4.2).
- §10.1 is the only function here that needs an aligned stack frame.
- Calls kept although the callee is empty in this build: §2.1 step 7 and §13.1 step 3.
