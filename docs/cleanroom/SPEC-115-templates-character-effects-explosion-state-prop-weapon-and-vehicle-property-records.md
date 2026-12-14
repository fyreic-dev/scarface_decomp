# SPEC-115: templates and property records: character, effects, explosion, state prop, weapon, vehicle; 31 functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the template sources and headers for
characters, effects, explosions, state props, weapons and vehicles). Every step was then read again in the PC
1.00.2 game at the addresses given and says what the game does. No code was compiled for this page; nothing
here is confirmed by a match.

Thirteen of the 31 listed functions are members of engine-side attribute records, or an engine helper, whose
source the material does not contain. They are marked "not in the material" in the table; §8 still describes
them from the game alone, because each is short and regular.

## The list

| Address | Size | Real owner | What | Where |
| :--- | ---: | :--- | :--- | :--- |
| 0x00615510 | 307 | `CharacterTemplate` | constructor | §1.1 |
| 0x00615AE0 | 209 | `CharacterTemplate` | slot 10, loading complete | §1.2 |
| 0x00409380 | 741 | engine: skeleton partition set-up (plain function) | not in the material | §8.1 |
| 0x00615900 | 432 | `CharacterSpeedsObject` | constructor | §1.3 |
| 0x00615D00 | 509 | `EffectsTemplate` | slot 10, loading complete | §2 |
| 0x006162A0 | 451 | `ExplosionTemplate` | the internal "loading complete" | §3 |
| 0x00630D00 | 275 | `StatePropTemplate` | constructor | §4.1 |
| 0x00630EA0 | 273 | `StatePropTemplate` (also `MortarTemplate`'s slot 10) | slot 10, loading complete | §4.2 |
| 0x004AC6E0 | 273 | engine: the state-prop attributes record | constructor; not in the material | §8.2 |
| 0x0061AB70 | 405 | `WeaponTemplate` | constructor | §5.1 |
| 0x0061ADE0 | 506 | `WeaponTemplate` | slot 29, create a weapon | §5.2 |
| 0x0062E3E0 | 290 | `VehicleTemplate` | constructor | §6.1 |
| 0x0061BA40 | 219 | `AirplaneTemplate` | slot 4, apply changes | §6.2 |
| 0x0062FFD0 | 263 | `WheeledVehicleTemplate` | slot 10, loading complete | §6.3 |
| 0x0062EE20 | 227 | `VehicleDamageEffectProperties` | slot 4, apply changes | §6.4 |
| 0x0062C3E0 | 281 | `VehicleZoneMeshProperties` | slot 4, apply changes | §6.5 |
| 0x0062C750 | 220 | the per-zone effect record inside `VehicleZoneEffectProperties` | update from the names | §6.6 |
| 0x0062BA10 | 179 | `AirplaneControlFeedbackTemplate` | slot 31, build the behaviours | §7.1 |
| 0x0062C920 | 482 | `AirplaneFlapControlBehaviour` | slot 3, update | §7.2 |
| 0x0062BE00 | 359 | `VehicleMountedWeaponTemplate` | slot 31, build the behaviours | §7.3 |
| 0x0062BF90 | 442 | `VehicleFixedWeaponTemplate` | slot 31, build the behaviours | §7.4 |
| 0x004CFC40 | 174 | engine: the random-water-object attributes record | constructor; not in the material | §8.3 |
| 0x004CA3A0 | 163 | engine: the helicopter control attributes record | constructor; not in the material | §8.4 |
| 0x004CFEC0 | 329 | engine: the damage-propagation attributes record | update dependents; not in the material | §8.5 |
| 0x004CDE50 | 258 | engine: the suspension attributes record | update dependents; not in the material | §8.6 |
| 0x004C1840 | 186 | engine: the airplane zone attributes record | update dependents; not in the material | §8.7 |
| 0x004C4F80 | 353 | engine: the boat zone attributes record | update dependents; not in the material | §8.8 |
| 0x004CDFB0 | 491 | engine: the water-spray attributes record | update dependents; not in the material | §8.9 |
| 0x004CF710 | 382 | engine: the water-spray attributes record | constructor; not in the material | §8.10 |
| 0x004E4E70 | 304 | engine: the wheel player-control attributes record | update dependents; not in the material | §8.11 |
| 0x004E57B0 | 324 | engine: the wheeled-vehicle physics properties record | constructor; not in the material | §8.12 |

## 0. Things many of these use

- **The template base.** `Template` adds two members to `ScriptObject`: the inventory id, a 16-bit value at
  +0x20, and the "data is loaded" byte at +0x22. Its constructor is expanded in place wherever a class
  derives from it directly: `ScriptObject::ScriptObject`, then +0x20 = 0xFFFF and +0x22 = 0. Its "loading
  complete" is the one store +0x22 = 1. `StreamedTemplate` has an out-of-line constructor (0x00447F40) and
  ends at +0x40.
- **A script-object pointer member** is one word holding a handle. `LookUpHandle` (plain function, caller
  cleans up) turns it into a pointer or null; 0x004BF5B0 on the member's address with a pointer (or null)
  assigns; 0x004BF590 is the same member's constructor from a pointer. A default-constructed one is a store
  of 0.
- **Find by name**: `FindObject` with (text, 0), caller cleans up. A checked cast after it is the run-time
  cast helper 0x007027CC with (pointer, 0, the type record of `ScriptObject`, the target's type record, 0).
- **Inventories**: 0x0047E700 with an inventory id gives the inventory object or null; 0x0047E750 with an
  id gives its name id; 0x006DC230 with (text, 0) makes a key. Finding a typed object is the inventory's
  virtual slot +0x10 with (the address of a one-word local caster object holding only a table, the key).
- **Float clamp**, the engine's in-place helper, used all through §8: when the value is not less than the
  low bound and not greater than the high bound, the value; otherwise, when it is greater than the high
  bound, the high bound; otherwise the low bound. The value is loaded from memory afresh for each test.
- `ScopedHeap::ScopedHeap` with an allocator number makes that allocator current until
  `ScopedHeap::~ScopedHeap`.

---------------------------------------------------------------------------------------------------

## 1. Character template and speeds object

Layout used, `CharacterTemplate` (base `StreamedTemplate`, table 0x0075ECCC): +0x40 the character
configuration record (0x28 bytes; constructor 0x0040E850; its words at +0x60 and +0x64 are the character
type text and its identifier); eleven text pointers +0x68 … +0x90 (model inventory, model name, shadow
inventory, shadow model name, blood-pool decal name, tunables name, collidable name at +0x80, collision
behaviour type name, collision hierarchy name at +0x88, dialogue name, at +0x90 the override stimulus
tables); +0x94 float, animation displacement adjust; four bools +0x98 female, +0x99 armour, +0x9A sound
boss, +0x9B acrobatic (SPEC-089 reads it); +0x9C float, height adjust; +0xA0 char, combat attack count;
+0xA1 char, "insult below this reputation"; +0xA2 char, "recognise at this reputation".

The order above is the game's; the material's header lists the two floats and the override text in a
different order, so follow the offsets.

### 1.1 0x00615510: constructor

`(const char* name, allocator)`; the callee removes 8 bytes. Exception frame with handler 0x0071818D.

1. `StreamedTemplate`'s constructor with (name, allocator). State 0. The table.
2. The configuration record's constructor on +0x40. Then +0x60 and +0x64 are set to 0 (a nested member's
   in-place constructor). State 1.
3. Stores in this order: +0x68, +0x6C, +0x70, +0x74, +0x78, +0x7C, +0x80, +0x84, +0x88, +0x8C, +0x90 all
   0; +0x94 = 1.0; +0x98, +0x99, +0x9A = false; +0x9B = true; +0x9C = 0; +0xA0 = 5. This is declaration
   order, not the order of the source's initialiser list.
4. Two function statics, `int`s, guard bits 0x1 and 0x2 of the word at 0x0082CE18: at 0x0082CE14 the result
   of 0x004920B0 (caller cleans up) with ("gDefaultInsultTonyBelowReputation", 0); at 0x0082CE10 the same
   with "gDefaultRecognizeTonyAtReputation". The frame state is 2 and 3 while each is made. The first guard
   test is made before the stores of step 3 finish (the compiler has moved it up); only its branch comes
   after.
5. +0xA2 takes the low byte of the second static, then +0xA1 the low byte of the first (the game stores
   them in that order; the source assigns the other way round).

### 1.2 0x00615AE0: loading complete (slot 10; also `MainCharacterTemplate`'s)

No arguments. Exception frame with handler 0x007181A8, for the scoped object.

1. A scoped object makes allocator 10 current.
2. The inventory id (+0x20) is read. The template's name is fetched by the member 0x00673C00 on `this`.
3. A local skeleton pointer starts null. When 0x0047E700 with the id gives an inventory: the key of the
   name is made, and the inventory's typed find is called with a caster whose table is 0x0072F5D4 (the
   skeleton caster); its result is the skeleton. This is the resource manager's "get an object of a type by
   name" helper expanded in place.
4. 0x00409380 (§8.1) with the skeleton; plain call, caller cleans up.
5. When the collidable name (+0x80) and the collision hierarchy name (+0x88) are both not null: 0x00425070
   (caller cleans up) with (+0x80, "CharBulletHierarchy", +0x88, the result of 0x0047E750 with the
   inventory id). The game calls 0x0047E750 first and cleans up all five pushed values together.

### 1.3 0x00615900: `CharacterSpeedsObject`'s constructor

`(name, allocator)`, `ret 8`, no exception frame. Table 0x0075EF6C. Layout: +0x20 four controller
thresholds; +0x30 fourteen rows of four floats (one row per speed type, 0x10 bytes each); +0x110 sprint
speed, +0x114 weapon sprint speed, +0x118 swim sprint speed; +0x11C, +0x120, +0x124, +0x128 the walking and
running minimums and maximums for other characters.

`ScriptObject::ScriptObject`, the table, then only constant stores: the source's fourteen calls of its
"initialise one speed type" member are expanded in place and folded. The values:

- Thresholds: +0x20 = 0, +0x24 = 0.25, +0x28 = 0.75, +0x2C = 2.0. (The game stores +0x24, +0x28, +0x2C and
  then +0x20.)
- Each row is (0, W, R, R) with these (W, R) pairs, by row number: 0 (2.5, 5.0); 1 (2.0, 4.0); 2 and 3
  (1.1, 2.2); 4 (2.5, 5.0); 5, 6 and 7 (1.25, 2.5); 8 (2.5, 5.0); 9, 10, 11, 12 and 13 (1.25, 2.5).
- +0x110, +0x114, +0x118 = 6.0; +0x11C = 1.0; +0x120 = 2.0; +0x124 = 3.0; +0x128 = 5.0.

Store order inside a row, as the game has it: rows 0, 4 and 8 are written W, 0, R, R; row 1 is written 0, W,
R, R; row 2 is written 0, W, R, R and is followed at once by the two R words of row 3, then row 3's 0 and W;
rows 5, 6, 7, 9, 10 and 11 are written R, R, 0, W; then row 13 (+0x100) and after it row 12 (+0xF0), both R,
R, 0, W, as the source calls them. The last stores are +0x110, +0x114, +0x118, +0x11C, +0x128, +0x120,
+0x124 in that order.

## 2. 0x00615D00: `EffectsTemplate`, loading complete (slot 10)

No arguments, no exception frame. Layout (base `Template`): fifteen text pointers +0x24 … +0x5C, then ten
renderable handles +0x60 … +0x84, in the header's order: +0x24 gore explosion effect name, +0x28 grenade
explosion, +0x2C head shot, +0x30 blood-pool shader, +0x34 blood-footprint shader, +0x38 heavy shot, +0x3C
light shot, +0x40 sand footprint, +0x44 dust footprint, +0x48 water footprint, +0x4C, +0x50, +0x54, +0x58,
+0x5C the five ambient effect names; handles +0x60 gore, +0x64 grenade, +0x68 head shot, +0x6C blood-pool
decal, +0x70 blood-footprint decal, +0x74 heavy shot, +0x78 light shot, +0x7C sand, +0x80 dust, +0x84
water.

"Create a particle effect" is 0x00465840 (caller cleans up) with (name, inventory, 1); the 1 is a default
the source does not write. "Create a decal" is 0x00465C80 with (name, inventory). "Add an ambient effect" is
0x00464340 with (kind, name). The inventory is always 0x0047E700 with the id at +0x20, fetched just before
the call.

1. +0x22 = 1 (the base's loading complete, in place).
2. For each of the pairs (+0x24, +0x60), (+0x28, +0x64), (+0x2C, +0x68), in that order: when the name is
   not null, its first character is not 0, and the handle is 0, the handle takes "create a particle
   effect".
3. When +0x6C is 0, +0x30 is not null and its first character is not 0: +0x6C takes "create a decal". The
   same for +0x70 with +0x34. (Here the handle is tested first, as in the source.)
4. The same as step 2 for (+0x38, +0x74) and (+0x3C, +0x78).
5. For +0x4C, +0x50, +0x54, +0x58, +0x5C with kinds 0, 1, 2, 3, 4: when the name is not null, "add an
   ambient effect".
6. When +0x40 is not null, +0x7C takes "create a particle effect" from it (no test of the first character
   or of the handle). When +0x48 is not null, the same into +0x84. Nothing is done for +0x44.

## 3. 0x006162A0: `ExplosionTemplate`, internal loading complete

No arguments. Exception frame with handler 0x007181FE. Called from the class's apply changes (0x00616470)
and loading complete (0x006164A0). Layout (base `Template`): +0x24 sound name, +0x28 the explosion
attributes record, +0x94 the pool (an array of script-object pointers), +0x98 pool size, +0x9C locked pool
size, +0xA0 next free index.

1. +0x9C takes +0x98. When it is at most 0, return.
2. A local allocator number from 0x00433D60 (no arguments). A scoped object makes it current. State 0.
3. The pool array: `OperatorNew` of (locked size times 4) bytes; when it succeeds, the array-construction
   helper 0x00401A90 with (block, 4, count, the element constructor 0x00409CE0); else null. State 1 during
   this. The result goes to +0x94.
4. 0x00434820 on the attributes record with (the inventory id +0x20, the locked size).
5. For i from 0 while i is less than +0x9C (re-read each time):
   - `OperatorNew` of 0xF0 bytes; when it succeeds, `ExplosionObject::ExplosionObject` with ("Explosion",
     the allocator number); else null. State 2 during this.
   - The result is assigned to pool[i] (0x004BF5B0).
   - On `LookUpHandle` of pool[i]: 0x004453D0 with ("scriptClass", 0, "Explosion").
   - On `LookUpHandle` of pool[i], looked up again each time: virtual slot +0x10 with 0, then virtual slot
     +0x14 with 0.
   - 0x00433DC0 on the record at +0x74 of `LookUpHandle` of pool[i], with (the address of the attributes
     record, 0, the sound name +0x24).
6. +0xA0 = 0. The scoped object ends.

## 4. State prop template

Layout, `StatePropTemplate` (base `Template`, table 0x00763584): +0x24 the attributes record (0xF4 bytes,
§8.2); +0x118 the mass attributes record (0x14 bytes, constructor 0x004AC110); +0x12C object script class
text; +0x130 bool, has an idle action; +0x134 physics template pointer; +0x138 plug-in template names;
+0x13C two plug-in template pointers; +0x144 destroy-explosion template pointer; +0x148 weapon template
name; +0x14C weapon template pointer; +0x150 attract point text; +0x154 reference count; +0x158 wake-up
radius; +0x15C collision radius squared; +0x160 dynamic-light locator; +0x164 final mesh name identifier;
+0x168 script context pointer; +0x16C script context set id; +0x170 a 32-bit word of bit-fields; +0x174,
+0x176, +0x178 three shorts, the locator offsets.

Bit-fields at +0x170, from bit 0: movement type (8 bits), surface type (4), dynamic-light name index (3,
bits 12 to 14), then single bits: destroys tires (15), is an attract point (16), frustum-only collision
(17), has collision (18), has a second and a third detail level (19, 20), sway amount (3 bits, 21 to 23),
destroy on collision (24), is a door (25), has a renderable (26), time-of-day enabled (27), never wakes
(28), never culled (29), effect only (30).

### 4.1 0x00630D00: constructor

`(name, allocator)`, `ret 8`. Exception frame with handler 0x00718D43.

1. `ScriptObject::ScriptObject`; +0x20 = 0xFFFF; +0x22 = 0; state 0; the table.
2. The attributes constructor (§8.2) on +0x24. State 1. The mass attributes constructor on +0x118.
3. Stores of 0 to +0x12C, the byte +0x130, +0x134, +0x138, +0x13C, +0x140, +0x144, +0x148.
4. 0x004BF590 on +0x14C with null.
5. Stores of 0 to +0x150, +0x154, +0x158, +0x15C, +0x160, +0x164. (The game pushes the null for step 6 and
   forms the address before these stores.)
6. 0x004BF590 on +0x168 with null.
7. Body and the remaining members, in the game's order: +0x68 takes the address of +0x118 (the attributes
   record's pointer to its mass attributes); the byte +0x170 = 1 (movement type); the word +0x170 is
   and-ed with 0x800000FF (every other field 0; bit 31 is left alone); +0x16C = 0; the three shorts 0;
   +0x22 = 0 again.

The two pointers built by 0x004BF590 are the ones the source names in its initialiser list; the other
pointer members are default-constructed.

### 4.2 0x00630EA0: loading complete (slot 10)

No arguments, no exception frame; one word of locals (the caster).

1. +0x22 = 1. 0x004AC990 on the attributes record with the inventory id (+0x20; the id is read before the
   store).
2. For each of the two plug-in template pointers (+0x13C, +0x140): when `LookUpHandle` of it is not null,
   and the byte at +0x22 of `LookUpHandle` of it (a second look-up) is 0, virtual slot +0x28 of
   `LookUpHandle` of it (a third look-up).
3. +0x160 = null.
4. When the time-of-day bit (0x08 of the byte +0x173) is set and 0x0047E700 with the inventory id gives an
   inventory: for i = 0 and 1: a key is made by 0x006DC190 (caller cleans up) with ("Shape", the word at
   0x0082E168 + 4·i); the inventory's typed find is called with the locator caster (table 0x00759F88) and
   the key; when it gives something, +0x160 takes it, the three-bit field at bits 12 to 14 of +0x170 takes
   i, and the loop ends.
5. When the state-prop data pointer (+0x48) is not null, the byte +0x6C is 0, the data's number of states
   is at most 1, the collision behaviour type text (+0x5C) is not null, and that text equals
   "StatePropCamera": the never-wakes bit (0x10 of the byte +0x173) is set. The number of states is read in
   place as the byte length of a pointer array (the word at +0x18 minus the word at +0x14 of the data, with
   the low two bits cleared) compared as "greater than 4" for the failing case. The text compare is the
   intrinsic 16-byte compare, expanded in place.

## 5. Weapon template

Layout, `WeaponTemplate` (base `Template`, table 0x0075FA3C), by offset: +0x24 weapon type; +0x28, +0x2C,
+0x30, +0x34 firing rate, cadence, alternate rate, alternate cadence; bools +0x38 automatic, +0x39
automatic alternate, +0x3A rapid fire, +0x3B allowed in a car, +0x3C in a boat, +0x3D in rage, +0x3E has
secondary fire; +0x40 damage; +0x44 clip size; +0x48 burst size; +0x4C tracer frequency; +0x50 … +0x64 six
barrel-creep floats; +0x68, +0x6C, +0x70 three trapezoid names; +0x74 sound name; +0x78 vibration name;
+0x7C melee position (three floats); +0x88 melee radius; +0x8C melee damage; +0x90 … +0xA8 seven range
floats; +0xAC sound radius; +0xB0 attachment radius; +0xB4 bullet randomness; +0xB8 full-damage range;
+0xBC range; +0xC0 pick-up priority (signed byte); +0xC1 infinite ammunition; +0xC2 silenced; +0xC4
inventory type; +0xC8 bool, is a weapon in the inventory; +0xCC, +0xD0 ammunition type texts; +0xD4 pick-up
(model) name; +0xD8 a text; +0xDC price; +0xE0 inventory weight; +0xE4 … +0xF4 five shotgun floats; +0xF8,
+0xFC projectile template names; +0x100 greatest explosion radius; +0x104 alternate clip size.

### 5.1 0x0061AB70: constructor

`(name, allocator)`, `ret 8`, no exception frame. `ScriptObject::ScriptObject`, then only stores, in this
order (the body's assignments have been reordered by value):

+0x20 = 0xFFFF (16-bit); +0x24 = −1; +0x40 = 10; +0x44 = 10; +0x3B, +0x3C, +0x3D, +0x3E = true; +0x4C = 1;
+0x22 = 0; the table; +0x68, +0x6C, +0x70, +0x74, +0x78 = 0; +0x28, +0x2C, +0x30, +0x34 = 0; +0x38, +0x39,
+0x3A = false; +0x48 = 0; +0x50, +0x54, +0x58, +0x5C, +0x60, +0x64 = 0; +0x84, +0x80, +0x7C = 0 (the
vector, z first); +0x8C = 10; +0x90, +0x94, +0x98, +0x9C, +0xA0, +0xA4, +0xA8 = −1.0; +0xC8 = true; +0x88
= 0.3; +0xAC = 0; +0xB0 = 3.0; +0xB4 = 0.5; +0xB8 = 100.0; +0xBC = 150.0; +0xC0, +0xC1, +0xC2 = 0; +0xC4 =
0; +0xCC, +0xD0, +0xD4, +0xD8 = 0; +0xDC = 10.0; +0xE0 = 2.0; +0xE4 = 1.0; +0xE8 = 2.0; +0xEC = 10.0; +0xF0
= 7.0; +0xF4 = 300.0; +0xF8, +0xFC, +0x100 = 0; +0x104 = 3.

The five names +0x68 … +0x78 are the initialiser list (in declaration order); everything else is the body.

### 5.2 0x0061ADE0: create a weapon (slot 29)

No arguments; returns the new weapon object. Exception frame with handler 0x00718478, for the scoped
object. The function is virtual in the game.

1. A scoped object makes allocator 9 current. The result starts null.
2. A switch on the weapon type (+0x24) through a byte table (0x0061AFC0, 26 entries for types 1 to 26) and
   a jump table (0x0061AFA4, 7 entries); type 0 and types above 26 make nothing. Each case allocates with
   the placement form that takes the allocator (`AllocateInHeap` with (size, 9)) and, when that succeeds,
   runs the class's constructor with (the empty text at 0x0072FC64, 9); when it fails the result is null:

| Types | Class | Bytes |
| :--- | :--- | ---: |
| 1, 2, 3, 4, 5 | `MeleeWeaponStateProp` | 0x160 |
| 6, 7, 8, 11, 13, 15, 16, 17, 18, 19, 26 | `WeaponStateProp` | 0x160 |
| 9, 10 | `ShotgunWeaponStateProp` | 0x16C |
| 12 | `AK47ShotgunWeaponStateProp` | 0x16C |
| 14 | `M16MortarWeaponStateProp` | 0x168 |
| 20, 21, 22, 23 | `MortarWeaponStateProp` | 0x168 |
| 24, 25 | `MountedWeaponStateProp` | 0x188 |

   In the game's code the cases sit in this order: the plain weapon, the AK-47 shotgun, the shotgun, the
   melee weapon, the M16 mortar, the mortar, the mounted weapon.
3. The class's "initialise a weapon" member 0x0061AAF0 with the result (already matched; it sets bit 0x10
   of the byte at +0x12A of the weapon, gives it the template, sets "isVisible" to "true" and "modelName"
   to +0xD4, and calls its slots +0x10 and +0x14 with 0).
4. `FindObject` with ("GameCleanupGroup", 0), a checked cast to `GameGroup`, and that object's virtual slot
   +0x74 with the result. The cast's result is not tested.
5. The scoped object ends; return the result.

## 6. Vehicle templates and property records

### 6.1 0x0062E3E0: `VehicleTemplate`'s constructor

`(name, allocator)`, `ret 8`. Exception frame with handler 0x00718B93. Table 0x0076241C. Layout: +0x40 the
vehicle attributes record (0x14 bytes, constructor 0x004C4EF0); five text pointers +0x54 … +0x64 (art
template, player physics, AI physics, damage properties, character entry); +0x68, +0x6C, +0x70 three camera
property names and +0x74 the combat one; six text pointers +0x78 … +0x8C; fifteen script-object pointers
+0x90 … +0xC8 (art template +0x90, player physics +0x94, AI physics +0x98, damage properties +0x9C,
character entry +0xA0, three camera properties +0xA4, +0xA8, +0xAC, combat camera +0xB0, then +0xB4 …
+0xC8); +0xCC bool, targetable; +0xCD bool, can shoot from the vehicle; +0xD0 sound name; +0xD4 required
driver; +0xD8 a member built by 0x004ACC00; +0xE4 a member built by 0x004CCD10.

1. `StreamedTemplate`'s constructor. State 0; the table; the attributes constructor on +0x40.
2. Stores of 0, in this order: +0x54, +0x58, +0x5C, +0x60, +0x64; +0x78, +0x7C, +0x80, +0x84, +0x88, +0x8C;
   +0x90, +0x94, +0x98, +0x9C, +0xA0; +0xA4, +0xA8, +0xAC (the array of three, written through one pointer);
   +0xB0, +0xB4, +0xB8, +0xBC, +0xC0, +0xC4, +0xC8.
3. State 1. +0xCD = true, then +0xCC = false; +0xD0 = 0; +0xD4 = 0.
4. 0x004ACC00 on +0xD8; 0x004CCD10 on +0xE4.
5. Body: +0x68, +0x6C, +0x70 = 0 (the loop of three, unrolled) and +0x74 = 0.

### 6.2 0x0061BA40: `AirplaneTemplate`, apply changes (slot 4)

`(bool onInit)`, `ret 4`, no exception frame. Members beyond the base: +0xEC … +0xF4 the airplane
attributes record (art attributes pointer, player physics attributes pointer, AI physics attributes
pointer); +0xF8 airplane art template pointer; +0xFC drop-object properties name; +0x100 drop-object
properties pointer.

1. `VehicleTemplate`'s slot 4 (0x0062E510) with the argument.
2. +0xF8 is assigned `LookUpHandle` of the art template (+0x90).
3. A local starts null; when `LookUpHandle` of +0xF8 is not null, the local is `LookUpHandle` of +0xF8
   (again) plus 0x12C. +0xEC takes the local.
4. When the name +0xFC is not null: `FindObject` with (the name, 0), a checked cast to
   `VehicleDropObjectProperties`, and the result is assigned to +0x100. Otherwise null is assigned. (The
   source tests the name twice in one condition; one test is left. The 0 pushed before the branch serves as
   `FindObject`'s second argument on one path and as the null on the other.)
5. +0xF0 takes (`LookUpHandle` of +0x94) plus 0x70, or null when the look-up is null. +0xF4 the same from
   +0x98.

### 6.3 0x0062FFD0: `WheeledVehicleTemplate`, loading complete (slot 10)

No arguments. Exception frame with handler 0x00718C58. Members beyond the base: +0xEC the wheeled
attributes record; +0xFC the wheeled art template pointer.

1. `VehicleTemplate`'s loading complete (0x0062E910).
2. A scoped object makes allocator 13 current.
3. When `LookUpHandle` of +0xFC and `LookUpHandle` of the player physics template (+0x94) are both not
   null: 0x0062F7C0 on `LookUpHandle` of +0xFC with `LookUpHandle` of +0x94 (the argument is looked up
   first).
4. When `LookUpHandle` of +0xFC is not null: 0x004E4280 on the record at +0x138 of `LookUpHandle` of +0xFC
   (looked up again, after the arguments are pushed) with (the address of +0x40, the address of +0xEC).
5. A block record is found by two reads: the word at +0x40 (the attributes' art attributes pointer), the
   word that points to (its model attributes), plus 0x38. E is the float 0x004E1200 returns (no arguments).
   Then: block +0x08 takes E plus itself; block +0x10 takes E plus itself plus 0.3; block +0x0C takes E
   plus itself plus 0.3. The game stores them in that order (+0x08, +0x10, +0x0C) with E as the first term
   of each sum, and keeps E on the float stack across the three.
6. The scoped object ends.

### 6.4 0x0062EE20: `VehicleDamageEffectProperties`, apply changes (slot 4)

`(bool onInit)`, `ret 4`, no exception frame. Layout by offset: +0x20 the damage-effect attributes record
(attribute pointers at +0x24 low damage, +0x2C medium damage, +0x30 after destroy, +0x38 wipe-out, +0x3C
severed part); +0x40 name and +0x44 pointer, low damage; +0x48 and +0x4C, medium; +0x50 and +0x54, after
destroy; +0x58 the fire-trigger attributes record; +0x68 fire template name and +0x6C pointer; +0x70 and
+0x74, wipe-out; +0x78 and +0x7C, severed part.

"Look up properties" is a file-local template helper, not expanded: 0x0062E260 (and a second instance,
0x0062E2E0), a plain function with (name, the address of the pointer member, the address of the attributes
pointer, a message text), caller cleans up.

1. `ScriptObject`'s slot 4 (0x004444D0) with the argument.
2. 0x004CDAF0 on +0x58.
3. 0x0062E260 three times: (+0x40, &+0x44, &+0x24, "low damage effect template"); (+0x48, &+0x4C, &+0x2C,
   "medium damage effect template"); (+0x50, &+0x54, &+0x30, "after-destroy effect template"). The twelve
   arguments are cleaned up together afterwards.
4. The plain "look up" helper for the fire template, expanded in place: the name +0x68 is read; null is
   assigned to +0x6C; when the name is not null and its first character is not 0: `FindObject`, a checked
   cast to `FireTemplate`, the result assigned to +0x6C, and one `LookUpHandle` of +0x6C whose result is not
   used.
5. 0x0062E260 with (+0x70, &+0x74, &+0x38, "wipeout effect template"); 0x0062E2E0 with (+0x78, &+0x7C,
   &+0x3C, "severed part effect properties").
6. The empty function 0x005E1BB0 is called on +0x20 (the attributes' "update dependents").

### 6.5 0x0062C3E0: `VehicleZoneMeshProperties`, apply changes (slot 4)

`(bool onInit)`, `ret 4`, no exception frame. Layout used: +0x380 thirty zone records of 8 bytes: +0x00 a
name key, +0x04 a pointer to `VehicleZoneProperties`.

1. `ScriptObject`'s slot 4 with the argument.
2. For each of the 30 records: when the key is not 0, 0x004447B0 (find by key; one argument, caller cleans
   up) and a checked cast to `VehicleZoneProperties`, assigned to the record's pointer; otherwise null is
   assigned. One shared assignment call serves both paths.
3. Four "set the flapping door type" calls, expanded in place, for zone 18 with type 1, zone 19 with type
   2, zone 1 with type 3 and zone 0 with type 4, in that order. Each: when `LookUpHandle` of the zone's
   pointer is not null, the word at +0x3C of `LookUpHandle` of it (looked up again) is read, and when that
   is not null its `int` at +0x10 takes the type. The source's range test on the type leaves nothing.

### 6.6 0x0062C750: the per-zone effect record, update from the names

One argument, a pointer to a two-word zone record (+0x00 damage-effect attributes, +0x04 destroy-effect
attributes); `ret 4`. The object: +0x00 destroy-effect template name, +0x04 its pointer, +0x08
damage-effect template name, +0x0C its pointer.

1. The zone record's +0x04 is set to null.
2. When the name +0x00 is not null and not empty: `FindObject`, a checked cast to `ParticleEffectTemplate`,
   assigned to +0x04; when `LookUpHandle` of +0x04 is then not null, the zone record's +0x04 takes
   (`LookUpHandle` of +0x04, again) plus 0x24. Otherwise null is assigned to +0x04.
3. The same for the name +0x08 and the pointer +0x0C, writing the zone record's +0x00, except that the zone
   record's +0x00 is not cleared first.

## 7. Vehicle behaviour builders

All three "build the behaviours" functions take the active vehicle and end `ret 4`. On the active vehicle:
its engine is the member at +0x48 (an address, tested for null all the same); 0x004D1690 returns its
vehicle object; 0x00636590 adds a behaviour; 0x00636F10 with a slot number returns a plug-in prop;
0x00636F40 with (slot, prop) sets one.

### 7.1 0x0062BA10: `AirplaneControlFeedbackTemplate` (slot 31)

Exception frame with handler 0x007189EB. The template's attributes record is at +0x24; its art-model
pointer is at +0x4C.

Return when any of these is null, tested in this order: the vehicle; the word at +0x4C; the engine address;
the pose 0x004D0880 on the engine returns; the vehicle cast to `ActiveAirplaneObject` (checked cast from
`ActiveVehicleObject`); the address of the airplane engine at +0x660 of the cast result. Then a new object
of 0x10 bytes (`OperatorNew`) is built by `AirplaneFlapControlBehaviour::AirplaneFlapControlBehaviour` with
(the pose, the address of +0x24, the address of the airplane engine plus 0x40), or is null when the
allocation fails, and is added to the vehicle.

### 7.2 0x0062C920: `AirplaneFlapControlBehaviour`, update (slot 3)

One argument (not used), `ret 4`; 0x98 bytes of locals, no exception frame. The object: +0x04 pose, +0x08
flap attributes, +0x0C flap state. Flap attributes: five joint indices at +0x14 … +0x24, greatest wing
angle +0x2C, tail +0x30, rudder +0x34. Flap state: left wing +0x00, right wing +0x04, tail +0x08, air
rudder +0x0C, water rudder +0x10.

1. Return when +0x08, then +0x0C, then +0x04 is null.
2. The five joint indices are copied to a local array.
3. The rudder factor is the air rudder; when the absolute value of the air rudder is less than the absolute
   value of the water rudder, it is the water rudder. Each absolute value is taken on a stack copy by
   and-ing with 0x7FFFFFFF.
4. Four clamps to −1.0 … 1.0, in this order: the rudder factor, the left wing, the right wing, the tail.
   Here the clamp is a real call, 0x00402990 (plain function, three pointers: value, low, high; float
   result), and before each call fresh temporaries holding −1.0 and 1.0 are stored. The twelve arguments
   are removed together after the fourth call.
5. A local array of five factors: left, right, tail, rudder, rudder. A local array of five greatest angles:
   wing, wing, tail, rudder, rudder.
6. For i from 0 to 4: skip when joint index i is negative. A local matrix is set to identity; the angle is
   factor i times angle i; for i below 3 `math::Matrix::FillRotateX`, else `math::Matrix::FillRotateY`,
   with the angle. A local quaternion is built from the matrix by 0x006624B0. The pose's "set object
   quaternion" is expanded in place: the four words are copied to (the pose's array at +0x14) plus 16 times
   the joint index, and bit 0x02 of the pose's byte at +0x1D is set.

### 7.3 0x0062BE00: `VehicleMountedWeaponTemplate` (slot 31)

Exception frame with handler 0x00718A4B. The template: +0x24 attachment joint name (a key), +0x28 weapon
template name, +0x2C rotation arc in degrees, +0x30 the attachment attributes record (its "has an offset"
byte at +0x38 and offset matrix at +0x3C of the template).

1. Return when the vehicle is null or its engine address is null.
2. A local matrix is copied from the identity constant at 0x007F1BF0 (sixteen words).
3. When +0x24 is not 0: the joint index is 0x004D1850 on the engine with (the name, 1). When it is not
   negative and 0x004D0900 on the engine gives a record: 0x004CCF10 on that record with (the index, the
   address of the matrix); the byte +0x38 = true; the matrix is copied to +0x3C.
4. Return unless +0x28 is not null and not empty, `FindObject` of it is not null, and that object's virtual
   slot +0x74 (§5.2) returns a weapon. No cast is made.
5. When the vehicle's plug-in prop 0 is null, the weapon is set as prop 0; otherwise as prop 1.
6. On the weapon: 0x0060D8C0 with true; 0x0060E640 with the vehicle object; 0x0060E2D0 with +0x2C.
7. A new object of 0x14 bytes (`OperatorNew`) built by
   `VehiclePropAttachmentBehaviour::VehiclePropAttachmentBehaviour`; when the allocation fails the code
   goes on with null. In its data at +0x04: the weapon is assigned to the pointer at +0x04; the word at
   +0x08 takes the address of the template's +0x30; the vehicle object is assigned to the pointer at +0x10.
   The behaviour is added to the vehicle.

### 7.4 0x0062BF90: `VehicleFixedWeaponTemplate` (slot 31)

Exception frame with handler 0x00718A76. The template: +0x24 joint name, +0x28 weapon template name, +0x2C
the attachment attributes record ("has an offset" at +0x34, matrix at +0x38 of the template).

1. Steps 1 to 3 of §7.3, with the byte +0x34 and the matrix +0x38.
2. Return unless +0x28 is not null and not empty. The template is `FindObject` of the name (not tested).
3. A new object of 0x164 bytes (`OperatorNew`) built by `VehicleWeaponStateProp::VehicleWeaponStateProp`
   with (the empty text, 13). State 0 during this. The result is not tested for null afterwards.
4. On the new weapon, the body of §5.2 step 3 written out: bit 0x10 of the byte +0x12A is set; 0x0060D7D0
   with the template; 0x004453D0 with ("isVisible", 0, "true"); 0x004453D0 with ("modelName", 0, the
   template's +0xD4); virtual slot +0x10 with 0; virtual slot +0x14 with 0.
5. When the vehicle's plug-in prop 2 is null, the weapon is set as prop 2; otherwise as prop 3.
6. The weapon's word at +0x160 takes the vehicle object.
7. The attachment behaviour as in §7.3 step 7, with the address of the template's +0x2C. State 1 during
   the `new`.

---------------------------------------------------------------------------------------------------

## 8. Engine-side functions, described from the game alone

The material calls these but does not define them. Offsets are in the record itself.

### 8.1 0x00409380: skeleton partition set-up

Plain function, one argument (a skeleton), caller cleans up. The frame is aligned to 8 bytes. Exception
frame with handler 0x0070A1A8. A local 12-byte builder is constructed by 0x0040A370 with the skeleton and
destroyed at the end by 0x0040A400. On it, 0x0040A330 adds one joint number, 0x0040A2C0 commits what was
added under an identifier, and 0x0040A320 (no arguments) empties it. The sequence:

1. Add 0. Commit with the word at 0x007FD2C8. Empty.
2. Add 3, 4, 5, 6, 7, 8, 9, 26. Commit with 0x007FD2CC. (Not emptied.)
3. Add 0, 1, 2. Commit with 0x007FD2D0. Empty.
4. Add 11, 12, 13. Commit with 0x007FD2D4. (Not emptied.)
5. Add 10, 39, 40, 41, then 14 to 26 in rising order. Commit with 0x007FD2D8. Empty.
6. Add 11, 16, 22, 17, 23, 18, 24, 19, 25, 12, 13. Commit with 0x007FD2DC. Empty.
7. Add 22, 23, 24, 25. Commit with 0x007FD2E0.

### 8.2 0x004AC6E0: the state-prop attributes record's constructor

No arguments; returns `this`. Exception frame with handler 0x0070F241. Stores, in order: byte +0x00 = 0;
byte +0x04 = 0; +0x08, +0x0C, +0x10, +0x14, +0x18 = 0; +0x1C = 32.0; +0x20 = 64.0; +0x24, +0x28 = 0; the
byte +0x2C takes its old value with bit 0x02 cleared and bits 0x05 set (the value is read at the top of the
function); +0x30, +0x34 = 0; state 0; +0x38, +0x3C, +0x40, +0x44 = 0; bytes +0x48 = 0, +0x49 = 1, +0x4A = 0,
+0x4B = 0; state 1; the constructor 0x004C9670 on +0x4C; then +0xC4 = 101.0; +0xC8 = 0; +0xCC = −1.0; +0xD0
= 0.05; +0xD4 = 1024 (an `int`); +0xD8 = 5.0; +0xDC = 2.0; +0xE0 = 20.0; +0xE4 = 4.0; +0xE8 = 0.0666667;
state 2; +0xEC, +0xF0 = 0; and last 0x004CA1C0 on +0x4C.

### 8.3 0x004CFC40: the random-water-object attributes record's constructor

No arguments; returns `this`. Exception frame with handler 0x0070FAF3. The compiler's array-construction
helper 0x0070284D with (this, 0x18, 3, constructor 0x004CCBC0, destructor 0x004CCCA0). Then +0x48 = 60.0;
+0x50 = 50.0; +0x54 = 2.0; +0x5C = 30.0; +0x64 = 8 (an `int`); +0x68 = 0.25; +0x6C = 0; the same helper
with (this + 0x70, 0x48, 8, constructor 0x004CE420, destructor 0x004CFC00) — its arguments are pushed
before those stores; then +0x2B0, +0x2B4, +0x2B8, +0x2BC = 0; and 0x004CE440 on `this`.

### 8.4 0x004CA3A0: the helicopter control attributes record's constructor

No arguments; returns `this`; no frame. +0x2C and +0x34 = 10.0; +0x00 … +0x28 (eleven words) and +0x30 =
1.0; 0x004CA340 on +0x38 and again on +0x48 (a register-preserving helper: `this` stays in `edx` across
both). +0x5C = 30.0. +0x58 is the larger of 0.01 and (the float at 0x007C7598 times 30.0): 0.01 is tested
as less than the product; when it is, the product, else 0.01. Then five (0.785398, 45.0) pairs at +0x60 …
+0x84.

### 8.5 0x004CFEC0: the damage-propagation attributes record, update dependents

No arguments. A loop over 18 records of 0x20 bytes starting at +0x00: the floats at +0x04, +0x0C, +0x14
and +0x1C of each record are clamped to 0.0 … 1.0 in place. Then 0x132 bytes at +0x240 are zeroed (76
words and one 16-bit word). The function ends with a tail jump to 0x004CED80 on `this`.

### 8.6 0x004CDE50: the suspension attributes record, update dependents

No arguments, no frame. In order: +0x00 becomes the larger of itself and 0.01 (it is tested as less than
0.01; when it is, 0.01, else itself); +0x08 the larger of itself and 1.01, same form; +0x0C clamped to
0.01 … 0.99; +0x10 clamped to 0.01 … 0.99; +0x14 the larger of itself and 1.01; +0x18 the smaller of
itself and 0.99 (it is tested as less than 0.99; when it is, itself, else 0.99). The last one ends in two
separate returns, one storing the member onto itself and one storing the constant.

### 8.7 0x004C1840: the airplane zone attributes record, update dependents

One word of locals. +0x04 is clamped to 0.0 … 100.0 (call it A) and +0x08 to 0.0 … 1.0 (B). D is 100.0
minus A. When D is less than 0.001, +0x0C = 0; otherwise +0x0C = B divided by D.

### 8.8 0x004C4F80: the boat zone attributes record, update dependents

Two words of locals. +0x00 is clamped to 1.0 … 100.0 (A); +0x04 to 0.0 … 1.0 (B); +0x08 to 0.0 … 1.0;
+0x10 to 0.0 … 1.0 (C). D is A minus 1.0. When D is less than 0.001, +0x0C and +0x14 = 0. Otherwise R is
1.0 divided by D; +0x0C = B times R; +0x14 = (1.0 minus C) times R.

### 8.9 0x004CDFB0: the water-spray attributes record, update dependents

No arguments. In order:

1. +0x04 is clamped to 0.0 … 0.95. +0x08 is clamped between (the new +0x04 plus 0.05) and 1.0. In this
   second clamp the low bound sits on the float stack and is compared against the member (the operands
   are the other way round from the usual in-place form); the result is the same.
2. Five "at least 0.1 above" steps; in each, the sum is tested as less than the member, and when it is the
   member is kept, else the sum: +0xE8 against (+0xE0 plus 0.1); +0xF0 against (the new +0xE8 plus 0.1);
   +0x118 against (+0x110 plus 0.1); +0x124 against (+0x120 plus 0.1); +0x12C against (+0x128 plus 0.1).
3. For each of two records of 0x5C bytes starting at +0x24: `math::Matrix::FillRotateX` on the matrix at
   +0x1C of the record with (the record's float at +0x0C times 0.0174533), then
   `math::Matrix::FillTranslate` on the same matrix with the address of the record's +0x10.
4. Six conversions by 0.277778: +0xE4 from +0xE0; +0xEC from +0xE8; +0xF4 from +0xF0; +0x114 from +0x110;
   +0x11C from +0x118; +0x140 from +0x13C.

### 8.10 0x004CF710: the water-spray attributes record's constructor

No arguments; returns `this`; two words of locals. +0x00, +0x04 = 0; +0x08 = 1.0; +0x0C = 0; +0x10 = 1.0;
+0x14 = 0; +0x18, +0x1C = 1.0; +0x20 = 0. Then, for each of the two records at +0x24: +0x04 and +0x08 =
1.0; +0x00 and +0x0C = 0; +0x10, +0x14, +0x18 = 0; `math::Matrix::Identity` on +0x1C; then the rotate and
translate of §8.9 step 3. Then: +0xFC, +0x104, +0x124, +0x12C, +0x144, +0x15C = 1.0; +0xDC = 0; +0xE0 =
10.0; +0xE8 = 40.0; +0xF0 = 100.0; +0xF8 = 0; +0x100 = 0.4; +0x108, +0x10C = 0; +0x110 = 10.0; +0x118 =
20.0; +0x120 = 0.7; +0x128 = 0.8; +0x130 = 0.1; +0x134 = 0.5; +0x138 = 0; +0x13C = −3.6; +0x148 = −1.0;
+0x14C, +0x150 = 0; +0x154 = 4.0; +0x158 = 0.2; and last §8.9 on `this`.

### 8.11 0x004E4E70: the wheel player-control attributes record, update dependents

No arguments, no frame. +0x04 = +0x00 times 0.277778; +0x08 and +0x0C are each clamped to 0.0 … 1.0; +0x14
= +0x10 times 0.277778; +0x18 and +0x1C are each clamped to 0.0 … 1.0. The last clamp ends in three
separate returns (member onto itself, 1.0, 0).

### 8.12 0x004E57B0: the wheeled-vehicle physics properties record's constructor

No arguments; returns `this`; no frame. +0x00 = 0; the constructor 0x004E3FE0 on +0x04; +0x40 = −25.0;
+0x44 = 0; +0x68 = 90.0; +0x6C = 1.5708; +0x48, +0x4C, +0x50, +0x54 = 1.0; +0x5C and +0x64 = 0.0872665;
+0x58, +0x60, +0x70 = 5.0; +0x74 = 6.0; +0x78 = 4.0; +0x7C, +0x80 = 1.0; +0x84 = 0.2; +0x88, +0x8C, +0x90,
+0x94 = 0; the constructor 0x004E4FC0 on +0x98; the constructor 0x004E5030 on +0x108; +0x234 = 100.0;
+0x238 = 5.0; +0x23C = 0.7; +0x240 = 45.0; +0x244 = 0; +0x248 = 8.0; +0x24C = 40.0; +0x254 = 0.5; +0x258 =
8.0; +0x25C, +0x260 = 6.0; +0x264 = 26.0; +0x268 = 0.3; bytes +0x26C, +0x26D = 0; +0x270, +0x274, +0x278 =
0; and last 0x004E5580 on `this`.

---------------------------------------------------------------------------------------------------

## 9. What to check first when building

- Constructors store in declaration order; where a value is in the body the compiler has grouped stores by
  value (§1.3, §5.1), so give the exact order above a try before anything else.
- `StatePropTemplate`, `WeaponTemplate`, `EffectsTemplate` and `ExplosionTemplate` have the `Template` base
  expanded in place; `CharacterTemplate` and `VehicleTemplate` call `StreamedTemplate`'s constructor.
- §6.4's look-up helper is a real function with two instances; the one-argument-less "look up" for the fire
  template is expanded.
- §7.2 calls the clamp as a function taking three pointers; everywhere in §8 the clamp is in place.
- §5.2 and §7.4 pass the allocator number 9 and 13 as constants; §3 keeps its allocator in a local that is
  re-read inside the loop.
- The thirteen functions of §8 belong in engine files; the list files them under game classes only because
  those classes' functions call them.
