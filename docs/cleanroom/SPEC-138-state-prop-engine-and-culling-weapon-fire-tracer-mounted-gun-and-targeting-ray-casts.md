# SPEC-138: state prop engine and culling, weapon fire and tracer, mounted gun, and targeting ray casts: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the state prop, weapon state prop,
weapon pickup, targeting and character template sources and headers). Every step was then read again in the
PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for this page; nothing
here is confirmed by a match.

Related pages: [SPEC-131](SPEC-131-vehicle-seat-state-character-script-calls-and-weapon-state-fire-reload-butt.md),
[SPEC-137](SPEC-137-spawners-pickups-prop-spawner-spawn-mixer-traffic-and-state-prop-helpers.md).

## The list

Verdict: **S** = step-by-step section below; **N** = not in the material, a note from the game; **R** = already
reconstructed (none here). "Not yet written" means the reading session did not finish that function; its owner
is a best guess from callers and neighbours and must be checked.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x0060A880 | 213 | `StatePropObject` | apply damage | S |
| 2 | 0x0060ADC0 | 324 | `StatePropObject` | set day or night | S |
| 3 | 0x0060B5F0 | 230 | free function for state props (culling) | "not a priority" test | S |
| 4 | 0x0060C2F0 | 92 | engine culler template, state prop instance | upper bound by distance | N |
| 4 | 0x0060C7A0 | 323 | engine culler template, state prop instance | fill the nearest-props list | N |
| 4 | 0x0060C8F0 | 254 | engine culler template, state prop instance | cull | N |
| 5 | 0x0060BEF0 | 1010 | `StatePropObject` | create the engine | S |
| 6 | 0x0060D3C0 | 85 | `WeaponPickup` | picked up by a character | S |
| 7 | 0x0060DD10 | 141 | `WeaponStateProp` (static) | send a gunshot sense event | S |
| 8 | 0x0060E390 | 452 | `MountedWeaponStateProp` | set the gun direction | S |
| 9 | 0x0060EB80 | 1646 | `WeaponStateProp` | fire one bullet with a tracer | S |
| 10 | 0x0060F680 | 143 | `MountedWeaponStateProp` | detach from the owner | S |
| 11 | 0x0060F7F0 | 343 | `WeaponStateProp` (static) | scripted "fire bullets" hack | S |
| 12 | 0x0060F950 | 198 | `WeaponStateProp` | request fire | S |
| 13 | 0x006116B0 | 510 | `Targeting` | check a ray hit against a character | S |
| 14 | 0x006118B0 | 187 | `Targeting` | vector to the target | S |
| 15 | 0x00611970 | 1098 | `Targeting` | work out the point under the reticle | S |
| 16 | 0x00612010 | 595 | `Targeting` | target direction from the reticle | S |
| 17 | 0x00612270 | 1036 | `Targeting` | target direction on foot | S |
| 18 | 0x00612680 | 250 | `Targeting` | target direction in a vehicle | S |
| 19 | 0x00612A20 | 296 | static helper of the targeting HUD code | pick the reticle record | S |
| 20 | 0x00614310 | 186 | targeting HUD updater | direction to the reticle | S |
| – | 0x00613010 | 415 | probably the auto-target list | not yet written | S |
| – | 0x00613290 | 323 | probably the auto-target list | not yet written | S |
| – | 0x00613690 | 183 | probably the targeting HUD updater | not yet written | S |
| – | 0x00613890 | 220 | unknown (no callers found) | not yet written | – |
| – | 0x00613D10 | 293 | probably the targeting HUD updater | not yet written | S |
| – | 0x00613E40 | 217 | probably the targeting HUD updater | not yet written | S |
| – | 0x00613F20 | 422 | probably the targeting HUD updater | not yet written | S |
| – | 0x006140D0 | 572 | probably the targeting HUD updater | not yet written | S |
| – | 0x00614560 | 1335 | probably the targeting HUD updater | not yet written | S |
| – | 0x00614AA0 | 372 | probably the targeting HUD updater | not yet written | S |
| – | 0x00615670 | 305 | probably `CharacterTemplate` | not yet written (random pick from a comma list) | S |
| – | 0x00616540 | 299 | `WeaponStateProp` or the mortar template | not yet written (spawns a `MortarObject`) | S |

## 0. Things many of these use

- The main character pointer is the word at 0x00825A78. "Is the main character" is expanded in place everywhere:
  that word is non-null and equal to the character.
- Game time is the word at +0x2C of the object whose pointer is at 0x0080AC04.
- Handles are turned into pointers by 0x00443A00 (cdecl, one argument). A handle member is set by 0x004BF5B0
  (this = the member, one argument, the new object or 0). A static script-pointer is resolved by 0x004BF5D0.
- Every place where the material calls a small helper and the game shows the helper's body inline is called
  "expanded" below; build those as inline helpers in the class header.

### Layouts used

- `StatePropObject`: template handle +0xC0; room +0xC4; engine pointer +0xC8; current health float +0xCC (used
  when there is no engine); collision mask +0xDC; distance scale float +0xE0; position +0x64..+0x6C; transform
  +0x34; scale +0x110..+0x118; wake-up data pointer +0x11C; light handle +0x120; flags byte +0x128 (0x01 to be
  culled, 0x02 engine created, 0x10 marked for deletion, 0x40 and 0x80 passed to the engine); flags byte +0x129
  (0x08 woken, 0x20 passed to the engine, 0x40 highest priority); flags byte +0x12A (0x20 light added).
- State prop template (pointer from +0xC0): +0x22 loaded byte; +0x24 passed to the engine; +0x44 cull radius;
  +0x130 byte "uses the ambient idle set"; +0x134 physics handle; +0x158 wake radius; +0x160 light locator;
  +0x170 flag word; +0x173 flag byte (0x08 has a day/night light); +0xC4 damage scale.
- `WeaponStateProp`: template pointer +0x150; owner handle +0x154; last fire time +0x12C, secondary +0x130;
  tracer counter +0x134; clip count +0x138; shots fired +0x140; secondary ammo +0x144.
  `MountedWeaponStateProp` adds +0x16C (attach data), +0x180 (byte), +0x184 (word choosing the joint name).
- `WeaponPickup`: two bytes +0x12C and +0x12D.
- `Targeting`: target handle +0xE0; target direction +0xE8; point under the reticle +0xF4; direction to the
  reticle +0x100; enemy-under-reticle handle +0x13C; bytes +0x140 over enemy, +0x141 near enemy, +0x142 critical
  joint, +0x145 point stale, +0x146 direction stale.

## 1. 0x0060A880: `StatePropObject`, apply damage

Thiscall, two arguments (damage as a float, damager id), callee clears 8 bytes.

1. When the engine (+0xC8) is non-null: call 0x004AD170 on the engine with (damage, id); then on this call
   0x0060A450 and then 0x006099E0; return.
2. Otherwise do nothing unless damage is greater than 0.0 (the constant at 0x0072F994; the jump skips when the
   damage is at most zero).
3. Scale: look up the template handle; when non-null look it up a second time and use its float +0xC4, else 1.0.
   The scale is written into the damager-id argument slot (the slot is reused).
4. Current health is expanded in place: the engine is read again; when non-null call 0x004ACD80 on it, else use
   float +0xCC.
5. The new value is health minus scale times damage. It is clamped below at zero in place: when it is below 0.0,
   zero is written into the damage argument slot, otherwise the value is; the slot is pushed and 0x00609AB0 is
   called on this. The call appears twice, once per branch.

## 2. 0x0060ADC0: `StatePropObject`, set day or night

Thiscall, one bool (day), callee clears 4 bytes, 0x40 bytes of locals.

1. Call 0x0060A6C0 (is in state) with the key word at 0x0082CBD0; return when true.
2. Look up the template; return when null or bit 0x08 of its byte +0x173 is clear.
3. Call 0x0060A780 (set state) with the key at 0x0082CBCC for day, 0x0082CBC8 for night.
4. Day: when bit 0x20 of +0x12A is set, clear it and call 0x0045FC30 on the light manager (pointer word at
   0x008111CC) with the handle +0x120. Return.
5. Night: the locator is template +0x160; return when null. Make a local matrix with 0x006608C0 (identity) and
   put locator +0xC..+0x14 in its translation row. Call 0x006614D0 on the matrix with (the matrix, this+0x34).
6. When bit 0x20 is clear: set it, then call 0x0045FBD0 on the light manager with the id taken from the table at
   0x0082E168 indexed by bits 12 to 14 of template word +0x170, the 64-byte matrix pushed by value, and 0; store
   the result in +0x120. When it is set: call 0x0045FC50 with (handle +0x120, matrix by value).

## 3. 0x0060B5F0: the "not a priority" test for state props

Cdecl, two arguments (prop, pointer to the centre), returns a bool.

1. Look up the template; when null or its byte +0x22 is zero, call 0x0060B070 on the prop and return true.
2. Squared distance from the prop position (+0x64) to the centre, added in the order z, y, x; the result is
   stored in the centre argument slot.
3. When woken (bit 0x08 of +0x129): when the distance is greater than the square of (template +0x158 plus 2.0,
   the constant at 0x00764008) and the prop is not marked for deletion (bit 0x10 of +0x128), call 0x0042A180 and
   then 0x004B0E60 on its result with the prop; return true when that returns true.
4. Return false when bit 0x40 of +0x129 is set or the byte at 0x0082CBB2 is non-zero.
5. Radius is template +0x44, plus 10.0 (0x0075DF48) when bit 0x02 of +0x128 is set; return whether the distance
   times float +0xE0 is greater than the radius squared.

## 4. The engine culler, state prop instance (not in the material)

The culler's template is in an engine header that the material does not hold. From the game:

- 0x0060C2F0 is an upper-bound search over an array of prop pointers: count is the byte span shifted right by 2,
  halved with a signed shift; it calls 0x00609F40 with (value, element, pointer to the centre); a false result
  moves the start past the middle, otherwise the count becomes the half.
- 0x0060C7A0 fills a 46-entry list held by the culler (count at +0xBC), callee clears 12 bytes, centre by
  value. For each prop in the set (16-bit count at +0x30+8, array at +0x30) it runs §3; true sets bit 0x01 of
  +0x128. Otherwise it finds the upper bound; a position at or past the end marks the prop culled; else the
  element in slot 45, if any, is marked culled, the tail is moved up with the memmove import (0x0072F1C4), the
  prop is stored, its bit 0x01 cleared, and the count grows to at most 46.
- 0x0060C8F0 zeroes 46 slots with a string store, calls the fill, then for every set entry with bit 0x01 set:
  when the engine is non-null and engine byte +0x150 has bit 0x04, call engine virtual +0x108; else when bit
  0x02 of +0x128 is set call 0x0060AAB0 with 1. Last, walking the list from the end to the start, each non-null
  entry with neither 0x02 nor 0x10 of +0x128 set is added to the static list at 0x0082CBD8 at the 16-bit index
  0x0082CBB0 through 0x004BF5B0, and the index is increased.

## 5. 0x0060BEF0: `StatePropObject`, create the engine

Thiscall, no arguments; exception frame with handler 0x00717E63.

1. Construct a heap scope (0x0043C710) with the word at 0x007C6480 (exception state 0).
2. When bit 0x02 of +0x128 is set call 0x0060AAB0 with 1.
3. Look up the template; when null or byte +0x22 is zero, destroy the scope (0x0043C730) and return.
4. Copy the scale +0x110..+0x118 into a local. Allocate 0x154 bytes with 0x004ACCB0; when non-null construct the
   engine with 0x004AE3C0 (pointer to the scale local), exception state 1 around it; store in +0xC8; return
   (through the scope destructor) when null. Add 1 to the counter at 0x0082CBA0.
5. Engine calls in this order: 0x004ACCF0 (template+0x24); 0x004ACF90 (bit 25 of template word +0x170); look up
   template +0x134 and, when non-null, 0x004ACD20 (its +0x24); 0x004ACF70 (bit 0x20 of +0x129); 0x004AD0D0
   (this); 0x004ACD30 (this+0xA8); 0x004ADEC0 (this+0x34).
6. A separate local creation record is built by 0x004ACBF0 (this, mask +0xDC) and passed with this+0xCC to
   0x004AED60. When room +0xC4 is greater than zero call 0x004ACC70 on engine+0xC4 with it.
7. Virtual +0xB8 on this, its result pushed to virtual +0x44. Engine 0x004AED70 with bit 0x80 of +0x128, then
   0x004AE1B0 with bit 0x40.
8. When template byte +0x130 is non-zero: resolve the static pointer at 0x0082CBC0; when it does not resolve,
   make one with 0x00427230 (the text "AmbientIdleActionPointSet", 0) and assign it with 0x004BF5B0; resolve
   again and call its virtual +0x74 with this.
9. Set bit 0x02 of +0x128; call 0x0060A450.
10. When the byte at 0x0082CBA8 is zero, call 0x00492520 (this, 1, "OnStateCreated"); otherwise write an 8-byte
    record into the table at 0x0082C8B8 at index 0x0082CBAC (id this+0x10 at +0, byte 1 at +4) and add 1.
11. Cdecl 0x004227A0 (engine+0xD0, this+0x34, pointer to the scale local). Engine 0x004ACD60 (result unused).
    Virtual +0x114 on this.
12. Wake-up data +0x11C, when non-null: damage float +0xC greater than zero → §1 with (damage, word +0x10);
    byte +0x14 → apply impulse expanded (engine non-null → 0x0060A400, then engine 0x004AD1B0 with data+0x18),
    then engine 0x004ACDF0 without a null test, true → 0x004ACDE0 → 0x006C8230 with data+0x24; then
    0x0042A180 → 0x004AF6B0 with the data; destroy the data with 0x004AEF00, free it with operator delete, and
    clear +0x11C.
13. Destroy the scope and return.

## 6. 0x0060D3C0: `WeaponPickup`, picked up

Thiscall, one argument (character), callee clears 4 bytes. When the character is the main character (expanded)
call 0x0060B0F0 on this. "Add a clip" is true only when both bytes +0x12C and +0x12D are zero. Call 0x00575420
on the character with (template +0x130, the inverse of "add a clip", 0). Then virtual +0x108 on this.

## 7. 0x0060DD10: `WeaponStateProp`, gunshot sense event (static)

Cdecl, arguments: position pointer, range float, source character, and a 16-byte rules record by value (three
words and an object at +0xC). Exception frame 0x00717F48. The rules are copied (object copied with 0x0052C260)
into the argument area, and cdecl 0x005084A0 is called with (2, position, range, source, 0, 0, rules copy), then
0x00575EA0 with the position; one stack adjust of 0x2C. The function destroys its own by-value rules parameter
with 0x0052C290 before returning.

## 8. 0x0060E390: `MountedWeaponStateProp`, set the gun direction

Thiscall, one pointer (direction), callee clears 4 bytes, 0xAC bytes of locals; this is kept in a local.

1. The pose getter is expanded: engine +0xC8 → 0x004ACD60 → its +0x98 → virtual +0x34; any null returns.
2. The joint index: 0x006DC230 on the text at 0x007DDBF8 when word +0x184 is non-zero, else 0x007DDBF4, with 0;
   then 0x00669520 with the key. Return when the index is at least byte +0x1C of the pose (unsigned).
3. One matrix local: copy +0x34 and invert it in place with 0x006618C0. Copy the direction into a local and turn
   it with 0x00661260 (rotate vector).
4. Read the quaternion at pose +0x14 plus index times 16; make the gun matrix with identity and fill it with
   0x006626E0. The up vector is worked out in place from the local direction against the world up; the left
   vector is never stored. Call 0x00660D10 on the gun matrix with (direction, up), turn it back with
   0x006624B0 into the quaternion slot, and set bit 0x02 of pose byte +0x1D.
5. Virtual +0x24 with 1, then +0x18 with 0, on the pose; when the engine is non-null call 0x004ADEC0 with
   engine+0x54.

## 9. 0x0060EB80: `WeaponStateProp`, fire one bullet with a tracer

Thiscall (character, secondary, sound name), callee clears 12 bytes; exception frame 0x00717FED; 0x44 bytes of
locals. Returns true.

1. Keep a byte "is main" local. Call 0x0060E8D0 with (3 when secondary else 2, 0).
2. Sound: when the name is null and template byte +0x3A or +0x38 is set, get the player through virtual +8 of
   the sub-object at +0xA8; when non-null call 0x004A4E40 (player, "is main" worked out again) and 0x004A4E00.
   When the name is non-null the player is fetched twice and 0x004A6450 is called with (player, name).
3. 0x005EE420 with the character. Vibration expanded: when the owner is the main character call 0x0061AB50
   with 0 on the template.
4. Ammo: when secondary and virtual +0x12C is true, decrease +0x144 when it is above zero; else virtual +0x144.
   Add 1 to +0x140. Fire time: when virtual +0x12C and secondary, +0x130 gets the game time, else +0x12C.
5. Direction is a copy of character +0x224; when 0x005722B0 on the owner is true it is minus this+0x54..+0x5C.
6. Spread, main character only: a static random source at 0x0082CCEC with guard bit 1 of 0x0082CCF4, made by
   0x006604D0 with 0 (exception state 0). Three draws with 0x0060D800: the first goes to a local, the second to
   the sound-name slot, the third stays on the float stack. Scale is the static 0.005 (0x007DDC14) times template
   +0xB4; x gets the third draw, y the second, z the first, each times the scale.
7. Range: the static 50.0 (0x007DDC04) goes into the second argument slot. Main character → template +0xBC
   plus the result of 0x004305A0 with 0x65 on the object from 0x00430570. Otherwise weapon types 0xF and 0x10
   (each with a null test) use 450.0 (0x007DDC08). Then cap with the static 450.0 at 0x007DDC10.
8. Full damage range is template +0xB8. In a vehicle (0x00572880) and type not 9: both values are clamped
   between 100.0 (0x0072FA40) and themselves, in place. Main character with 0x005865E0 true → full damage
   range becomes range minus 1.0 (0x00763FFC).
9. Vehicle adjust: the vehicle comes from 0x005755D0; 0x00636650 is called twice; 0x00636EF0 gives the velocity,
   NormalizeSafe gives the speed (stored in the character slot). When the speed is above 5.0 (0x00764544) the
   dot product is velocity times direction, terms z, y, x; when above zero, a flag is set and the adjust is 0.1
   (0x007DDC0C) times dot times speed.
10. Start: virtual +0x11C into a local; when bit 0x02 of character byte +0x269 is set use character +0x230..
    +0x238 instead; otherwise subtract 0.75 (0x0075E67C) times the direction, reusing the velocity local.
11. Tracer frequency, not main character only: when +0x134 is below template +0x4C (unsigned) add 1 and do not
    render, else zero it and render; main character always renders. The render byte lives in the character slot.
12. Make the tracer with 0x005ED3A0; 0x005ECED0 (start); end is direction times range plus start, built in the
    velocity local; 0x005ECF00 (end); 0x005ECFA0 (range); 0x005ECFB0 (full damage range); +0xE4 = template +0x40
    as a float; +0x108 = this+0x10; +0xE0 = owner+0x10; secondary and type 0xC → 0x005ED1F0; virtual +0x3C;
    with the vehicle flag → 0x005ED1D0 (adjust); virtual +0x44 (render).
13. Sense radius 50.0 in the secondary slot, replaced by template +0xAC when that is above zero. A 0x14-byte
    position record (0, start, 0) is built; 0x004F9A00 (10.0, 100.0) builds the rules directly in the argument
    area; §7 is called with (record, radius, character, rules); one adjust of 0x1C.

## 10. 0x0060F680: `MountedWeaponStateProp`, detach

When byte +0x180 is zero: look up the owner (+0x154) and call its virtual +0x74 with this+0x16C; look the owner
up again and copy +0x90..+0x98 into its engine (+0x1AC) at +0x1A4..+0x1AC. Then clear +0x154 with 0x004BF5B0 and
0. The manager whose pointer is at 0x00822BC4 has sets at +0x28 and +0x2C; call virtual +0x78 on each with this.

## 11. 0x0060F7F0: `WeaponStateProp`, scripted fire hack (static)

Resolve the set at 0x0082CCCC through the handle lookup each time; return when null or its 16-bit count is
zero. Current time is the game time. The loop count is the data word at 0x007DDC24 (1). While it is above zero
and the set is not empty: walk the set with a 16-bit index; skip a character whose virtual +0x48 is true or
whose 0x00575CE0 weapon is null; skip a weapon whose +0x12C is at least the current time (unsigned); take it
when nothing is picked yet or its +0x12C is lower than the lowest so far. When one is found call §9 on its
weapon with (character, 0, 0) and remove the character with the set's virtual +0x78. At the end the set's
virtual +0x7C is reached by a tail jump.

## 12. 0x0060F950: `WeaponStateProp`, request fire

Thiscall (auto fire, secondary), callee clears 8 bytes. "Has ammo in the clip" is expanded: 0x0060DAF0 or
+0x138 greater than zero; return false otherwise. Virtual +0x128 with the two arguments; false returns false.
For the main path call §9 with (owner, secondary, 0); when template byte +0xC2 (no null test) is zero, the
weapon type is expanded (null → 0, else +0x24) and 0x006404A0 is called with the entry of the table at
0x007DFD90 for that type. The other path calls cdecl 0x0060D8D0 with the owner and returns true.

## 13. 0x006116B0: `Targeting`, check a ray hit against a character

Thiscall (start, finish, result, hit position, is-character byte pointer), callee clears 0x14 bytes.

1. Read the main character first. Return false unless result +0 and +4 are non-null.
2. A static id at 0x007DDE44 (data, starts at -1, no guard bit) is set from 0x004205D0("CharacterBulletCol")
   when negative and compared with the collidable's +0x10; on a match set the is-character byte to 1.
3. The character is the collidable's +0x14; return when null or 0x00572C30 is true.
4. Friendly (0x00575E40 false): distance from the main character with 0x004012A0 and 0x00402AA0, compared with
   15.0 (0x007DDE40); close and the main character's 16-bit +0x1C6 or +0x1C8 equal to 1 or 2 → 0x00572D10 on
   the main character, hit = true, hit position = result +8..+0x10.
5. Enemy: when the side value +0xB0 is not 1, set +0x141 and set +0x13C to the character (0x0055F0E0). Zero a
   collision point local, call 0x00578CC0 (start, finish, point) for the joint. With the character engine
   (+0x1AC) non-null call 0x00572CF0 with 0x00402E40(joint) on the engine for a joint of zero or more, else 0.
   For a joint of zero or more: side not 1 → +0x140 = 1; hit; hit position = point; when 0x00574530 (joint,
   joint position) is true, 0x00566DD0 blends the two with 0.5 (0x007DDE3C) into the hit position; +0x142 =
   0x00571980(joint).

## 14. 0x006118B0: `Targeting`, vector to the target

Hidden return pointer, callee clears 4 bytes. The result starts as (1, 0, 0). With the main character and a
target (looked up twice), call cdecl 0x00611190 (target, local, 0) and (main, local, 0) with one adjust of
0x18; the result is target position minus main position.

## 15. 0x00611970: `Targeting`, point under the reticle

Exception frame 0x007180AD, 0x74 bytes of locals.

1. Clear +0x145. The direction getter is expanded (§20 when +0x146 is set; copy +0x100) into a local.
2. Start is 1.0 (0x007DDE50) times the direction and finish 80.0 (0x007DDE4C) times it, each component times the
   static. The camera position (0x005601F0) is added to the start, camera first. The distance from the camera to
   the main character position is a square root of the terms z, y, x; the start moves along the direction by it,
   and the finish is added to the start.
3. In a vehicle (0x005755D0 called three times, 0x00636740 twice), its collidable (engine +0x20) is switched off
   with 0x00420830 (c, 0) and back on at the end with (c, 1).
4. +0xF4 = finish; clear +0x140, +0x141 and +0x13C; an "ocean test" byte is set.
5. A static 64-bit mask at 0x0082CD90 with guard bit 1 of 0x0082CD98 comes from
   0x004216C0("CollisionBulletRayBehaviourGroup") (exception state 0). Cast with 0x00424050 (start, finish,
   result, mask low, mask high, 0, 1, 1, 0, 1); the last two are default arguments that are pushed.
6. While there is a hit and the count is at most 3 (0x007DDE48): when the ocean (statics 0x0082FF08 and
   0x0082FF0C) resolves and its sea level (0x005E0130) is below the point's y, clear the ocean byte; +0xF4 =
   point; clear the is-character byte and a hit position (it shares the direction slot); §13 true → +0xF4 = hit
   position and leave; else 0x00610C10 (vehicle, zone, point, finish, result, hit position), a zone sets +0x140
   and +0xF4; when the is-character byte is set add 1 to the count and cast again with 0x00422D30 (same ten
   arguments), going on while it hits.
7. After the loop: with the ocean resolved and the byte set, zero a second hit local and call 0x005E0570
   (start, +0xF4, hit); true → +0xF4 = hit.

## 16. 0x00612010: `Targeting`, direction from the reticle

Thiscall (target, bullet), callee clears 8 bytes. Direction expanded as in §15; target = copy, NormalizeSafe,
bullet = target. Point expanded (+0x145 → §15; copy +0xF4). When 0x0058B690 on main+0x2AC is true and there is a
vehicle: two weapon slots from 0x00638580 and 0x006385A0 (vehicle fetched again); a target adds 0x00611190
(target, point, 0); bullet = point minus the first slot's +0x11C, or the second's muzzle, or the point; normalise;
target = bullet. Else with a weapon and (0x005731B0 or a wall cover with 0x0056B9F0) bullet = point minus the
weapon's muzzle; else point minus the main position from 0x00611190; normalise.

## 17. 0x00612270: `Targeting`, direction on foot

Thiscall (target, bullet), callee clears 8 bytes; main character kept in a register, intention at main+0x1B0.

1. Rage (0x005865E0 true, 0x00586600 and 0x00586620 false): blend the camera direction (0x005601D0) with +0xE8
   by 0.2 (0x007DDE5C) through 0x00566DD0 into the target and normalise; with a weapon and a target the bullet
   is target position minus muzzle (virtual +0x11C), normalised, else the target; the character faces the target
   with y cleared (normalised, main virtual +0x78).
2. Melee (0x00572A70): a locked target (expanded) or a target with 0x005731B0 → §14, normalised, into both; else
   both are intention +0x50..+0x58.
3. Sniping (0x005729C0): point expanded minus camera position, normalised, into both.
4. Else §16.
5. Wall cover active (0x0056C6E0 → 0x0056B9F0): in cover (0x0056B9D0) → the target is the cover normal
   (0x0056BA00) and return. Else the aim is from 0x00610CF0, or the normal while rolling in (0x0056BAE0); the
   character direction is main +0x54; the dot of the two is summed y, x, z. When 0x0056BB30 (can fire east) and
   the dot is below zero, the target is the direction turned a quarter one way with y zero; the west side turns
   it the other way; otherwise the aim is used.

## 18. 0x00612680: `Targeting`, direction in a vehicle

Thiscall (target, bullet), callee clears 8 bytes. Locked target expanded (main, 0x0057A770, handle lookup) → §16.
No weapon (0x00575CE0) → §16. Otherwise §16, then when the absolute of (absolute y minus 1.0) is at most 1e-5
(0x0075EA6C): when 0x00610D60 with 0.0005 on +0xE8 is true target = +0xE8, else (0, 0, 1); bullet = target.

## 19. 0x00612A20: pick the reticle record (static helper)

Cdecl (character, output record). Call 0x006112E0 first; return when the character or that result is null.
The key is one of the static words: in a car 0x0082CDE0 locked / 0x0082CDDC not; in a boat 0x0082CDE8 /
0x0082CDE4; no weapon 0x0082CDD8 locked / 0x0082CDD4 not; with a weapon: 0x005729B0 true → 0x006DC190 of
0x0060D700(0); rage (0x005865E0) and not melee → 0x0082CDF0; locked and output virtual +0x54 true →
0x0082CDEC; locked otherwise → 0x006DC190 of 0x0060D6F0(0); not locked → as for 0x005729B0. A non-zero key is
looked up with 0x00619FF0; when found, output +0x10, +0x14, +0x18, +0x1C get its +0x28, +0x24, +0x30, +0x2C
(note the swapped pairs).

## 20. 0x00614310: targeting HUD updater, direction to the reticle

Thiscall, one output vector, callee clears 4 bytes. Get the camera object with 0x0055F0D0 then 0x0055EF80.
Screen point = (+0x30 plus +0x40, +0x44 plus +0x34, +0x48 plus +0x38). A ray local is zeroed (six words and a
byte) and 0x00613B10 fills it from the point. The output gets the ray's first point minus the camera position
(+0x64..+0x6C) and is normalised (the length is popped and dropped).

## 21. What to check first when building

1. The argument slots reused as locals in §1, §3, §9 (character, sound name and secondary slots) and §16.
2. The two separate locals in §5 (scale and creation record) and the order of the engine calls.
3. The pushed default arguments of the ray cast in §15 and the cast count limit (at most 3).
4. Term orders: z, y, x in §3, §9 and §15; y, x, z in §17.
5. Static guard bits: 0x0082CCF4 (§9) and 0x0082CD98 (§15); 0x007DDE44 has none.
6. The swapped pairs in §19.
7. The functions marked "not yet written" still need a reading.
