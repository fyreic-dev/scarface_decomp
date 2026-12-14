# SPEC-116: spawn objects, the address manager, trigger objects and the spawn mixer's loaders: 30 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the spawn-object, trigger and
world-gameplay sources and headers). Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Related pages: [LAYOUT-GenericSpawnObject](LAYOUT-GenericSpawnObject.md), SPEC-024, SPEC-030, SPEC-031,
[SPEC-078](SPEC-078-cop-spawner-constructor-resources-spawns-roadblock-and-update.md),
[SPEC-082](SPEC-082-generic-spawner-loading-resources-locators-spawn-and-update.md),
[LAYOUT-CopSpawnObject](LAYOUT-CopSpawnObject.md) (the random-number shape).

## The list

| § | Address | Size | Real owner | What |
| :--- | :--- | ---: | :--- | :--- |
| 1 | 0x00631350 | 380 | `RoomTriggerObject` | slot 4, apply changes |
| 1 | 0x00642A00 | 414 | `TurfTriggerObject` | slot 4, apply changes |
| 1 | 0x00642D10 | 414 | `VisibilityTriggerObject` | slot 4, apply changes |
| 2 | 0x006049B0 | 363 | `SpawnTriggerObject` | slot 4, apply changes |
| 3 | 0x00605330 | 191 | `WorldAmbienceSpawnObject` | constructor |
| 4 | 0x00605B30 | 489 | `WorldAmbienceSpawnObject` | slot 38, update |
| 5 | 0x004EBC50 | 187 | `CVManager`, not this class | "is any character nearer than"; not in the material; a note from the game |
| 5 | 0x004EADC0 | 185 | `CVManager`, not `SpawnObject` | "remove a spawn object"; not in the material; a note from the game |
| 6 | 0x005F1EF0 | 361 | `AddressSpawnObject` | slot 50, find a spawn position |
| 7 | 0x0063E880 | 204 | `AddressManager`, not `AddressSpawnObject` | find a location by type key |
| 8 | 0x0063D500 | 431 | `AddressManager` | constructor |
| 9 | 0x005F2150 | 622 | `AmbientSpawnObject` | slot 50, find a spawn position |
| 10 | 0x005FCBD0 | 227 | `PersistentSpawnObject` (shared by `PersistentVehicleSpawnObject`) | slot 51, should spawn now |
| 11 | 0x005F84D0 | 241 | `EnemyCharacterGeneratorSpawnObject` | slot 52, should load now |
| 12 | 0x005FEB20 | 274 | `ScatteredEnemyCharacterGeneratorSpawnObject` | slot 38, update |
| 13 | 0x005FE950 | 366 | `ScatteredEnemyCharacterGeneratorSpawnObject` | spawn |
| 14 | 0x005F9040 | 456 | `GangNestSpawnObject` | slot 34, update |
| 15 | 0x005F7740 | 477 | `CVLoadObjectLoader` | slot 6, load an object |
| 16 | 0x005F8010 | 1,087 | `DealerSpawnObject` | slot 38, update |
| 17 | 0x005F9AA0 | 734 | `GangSpawnObject` | slot 38, update |
| 18 | 0x005F9520 | 334 | `GangSpawnObject` | acquire gang resources |
| 18 | 0x005F9670 | 292 | `GangSpawnObject` | acquire vehicle resources |
| 19 | 0x005F98D0 | 457 | `GangSpawnObject` | spawn a gang car in traffic |
| 20 | 0x005F8760 | 1,462 | `EnemyVehicleGenerator` | make a roadblock |
| 21 | 0x005FA690 | 435 | `GenericSpawnObject` (a static member), not `EnemyVehicleGenerator` | find a chase-boat spawn position |
| 22 | 0x005FDFF0 | 252 | `RaceSpawner` | slot 56, after a spawn |
| 23 | 0x005FE0F0 | 1,041 | `RaceSpawner` | slot 50, find a spawn position |
| 24 | 0x00602AE0 | 255 | `SubzoneTrafficTriggerLoader` | slot 6, load an object |
| 25 | 0x00602CD0 | 974 | `TrafficConfigLoader` | slot 6, load an object |
| 26 | 0x005F25D0 | 1,902 | `CallForVehicleSpawnObject` | spawn |

## 0. Things many of these use

- **The player** is the `CharacterObject` whose pointer is at 0x00825A78: position +0x64, direction +0x54.
  0x005755D0 on it gives its vehicle (or null); a vehicle's type is the `int` at +0xC8 (2 boat, 3
  helicopter); 0x00636650 on a vehicle gives its active object, and 0x00636EF0 on that gives the address of
  its velocity.
- **The `CVManager`** is the object whose pointer is at 0x00822AF8. Members used here:

| Address | Arguments (after `this`) | What |
| :--- | :--- | :--- |
| 0x004ED390 | spawner, address of a spawn-data record, address of a position, address of a direction, a bool, 0, 0, 0 | request a character; returns it or null. The material's calls show four or five arguments; the game pushes eight |
| 0x004EDDF0 | spawn type, spawner, address of spawn data, address of a position, address of a direction, a float speed, a road path or null, an array of passenger spawn-data pointers or null, passenger count, then 0, 0, −1, 0, 0, 0 | request a vehicle; fifteen arguments |
| 0x004E9A70 | 1, address of a position, address of a direction, address of a road path, 0 | find a traffic spawn position; bool |
| 0x004E9720 | centre, position out, direction out, a float radius | find a random pavement position; bool |
| 0x004EBB60 | address of a position, 0 | bool: a vehicle may be spawned there |
| 0x004EBDD0 | address of a matrix, address of an extents vector, 0 | bool: clear the space for a vehicle |
| 0x004EBC50 | §5 | |

- **The spawn mixer** is the object whose pointer is at 0x0082C020. 0x006027F0 on it with (a name, 2) finds
  a load object by name.
- **A load object** (`CVLoadObject`): +0x04 its name; +0x08 its stream package; +0x16 a byte whose low seven
  bits are zero when it is loaded and whose top bit is the "has a colour table" flag; +0x1F a byte whose
  high four bits are the spawn type (0 character, 1 car, 2 boat, 6 the player). 0x005F7980 adds a spawn
  usage (one `int` of flag bits) and 0x005F76A0 removes one.
- **A spawn-data record** is 0x1C bytes, built by 0x00604320: +0x00 name, +0x04 script class, +0x08 class,
  +0x0C template name, +0x10 weapon, +0x14 team, +0x18 a byte idle behaviour, +0x19 a byte combat behaviour.
- **`SpawnObject` base members**: +0x10 the object's id; +0x54 direction; +0x64 position; bit 0x01 of the
  byte at +0x77 "enabled". Virtual slots: +0x94 release resources (slot 37), +0x98 update (38), +0xA8 is
  loading (42), +0xB0 is allowed to spawn (44). Statics: 0x006043C0 starts a timer and returns its handle;
  0x006043D0 with (address of a handle, seconds) is true when it has expired (both caller cleans up).
- **Script calls**: 0x00491BF0 (count, function name, text arguments…), caller cleans up; 0x004C0CE0 turns
  an `int` into text and 0x004C0610 a bool.
- **A road path** (`RoadPath`, constructor with (11, 25)): +0x04 the waypoint array (0x14 bytes each:
  position at +0x00, a nav-mesh pointer at +0x0C); +0x0C the 16-bit waypoint count; +0x28 the end
  intersection; +0x34 the number of lanes in the travel direction. 0x0044DCC0 copies from another path;
  0x0044DDA0 with 0 reverses; 0x0044D4B0 is "can be reversed"; 0x0044D580 shifts to a lane and takes the
  **address** of an `int`; 0x0044D820 with 0 clears.
- **Random numbers**: 0x0042B070 on the generator whose pointer is at 0x00831660 with (low, high) gives a
  float in that range; 0x00401330 (low, high), caller cleans up, gives an unsigned integer in the inclusive
  range. Where the integer form is expanded in place it has the shape described in LAYOUT-CopSpawnObject.
- **Squared distances** are summed in the order each section gives; the order changes the bytes.

## 1. The three room-shaped trigger objects: apply changes (slot 4)

0x00631350 (`RoomTriggerObject`), 0x00642A00 (`TurfTriggerObject`) and 0x00642D10
(`VisibilityTriggerObject`) are the same function except for the callback address and the last step. Each
class is a `ScriptObject` with its room trigger pointer at +0x20. One bool argument ("on init"); the callee
removes it. No exception frame. 0x208 bytes of locals: a 20-entry array of vectors, a 256-character buffer, a
temporary vector, a float height, a bool "found", and one word the string lengths are stored to.

1. `ScriptObject`'s slot 4 (0x004444D0) with the argument. When the argument is false, return.
2. When +0x20 is not null: 0x004BDBA0 with it (caller cleans up), then +0x20 is set to null.
3. Found is true; the count is 0; the height is 0.0.
4. A loop that is entered only while the count is less than 20 (tested first), and repeats while found is
   true (tested last):
   - the C library's formatted print (import at 0x0072F200) writes "point%d" with the count into the buffer;
   - the attribute of that name is fetched: 0x00444310 with (the buffer, 0);
   - when it is not null and its length is not 0 (the length is counted in place and stored to the spare
     word): 0x004C11A0 (caller cleans up) with (the address of the temporary vector, the text) and the
     vector it returns the address of is copied into the array entry; the count goes up by one. Otherwise
     found becomes false;
   - in both cases the attribute is deleted: 0x004453D0 with (the buffer, 0, 0).
5. The attribute "height" is fetched the same way; when it is not null and not empty, the height is
   0x004C0880 with the text (a float result, caller cleans up). Then "height" is deleted.
6. When the count is greater than 0: +0x20 becomes 0x004BDB10 (caller cleans up) with (the count, the
   array, the height, the class's callback). The callbacks are 0x00631320, 0x006429B0 and 0x00642CC0.
7. When +0x20 is not null, the object's own address is stored at +0x00 of the trigger.
8. When the attribute "numPoints" exists (fetched with (name, 0)), it is deleted.
9. `TurfTriggerObject` and `VisibilityTriggerObject` only: the same for the attribute "type".

## 2. 0x006049B0: `SpawnTriggerObject`, apply changes (slot 4)

The same shape as §1 with these differences. Exception frame with handler 0x00717B3E, for the `new`.
`this` is kept in a stack word as well as a register, because the register is reused as the copy
destination inside the loop and reloaded after it.

- There is no "destroy the old trigger" step.
- The height test is "not null and the first character is not 0", not a length.
- After "height" is deleted: a new room trigger of 0x28 bytes is made (the trigger's own `new`, 0x004BD190)
  and constructed by 0x004BD820 with (the count, the array, the height, null); the result, or null when the
  allocation failed, is stored at +0x20. This is done whatever the count is.
- "numPoints" and "type" are not touched.

## 3. 0x00605330: `WorldAmbienceSpawnObject`'s constructor

`(name, allocator)`; the callee removes 8 bytes. Exception frame with handler 0x00717BC8 (one state, the
base). Size of the members: up to +0xBC.

Layout: +0x78 a spawn-data record; +0x94 the character load object; +0x98 the spawn template group (or its
name key); +0x9C the spawn trigger object (or its name key); +0xA0 float, the current time-of-day
multiplier; +0xA4 float, the resource load distance; +0xA8 float, the spawn distance; +0xAC float, the
greatest attract-point range; +0xB0, +0xB1, +0xB2 three bytes: turn-on time, turn-off time, multiplier;
+0xB3 a byte of bits: 0x01 acquired, 0x02 has spawned, 0x04 use the nearest attract point, 0x08 move to and
use it, 0x10 create shadows, 0xE0 a three-bit colour-table index; +0xB4 a byte of bits: 0x01 dealer
priority, 0x02 staff member, 0x04 check for an overloaded world, 0x08 delete when culled; +0xB8 the initial
activity text.

1. `SpawnObject::SpawnObject` with the two arguments; the table 0x0075D1F4; 0x00604320 on +0x78.
2. Stores, in the game's order: +0x94, +0x98, +0x9C, +0xAC and +0xB8 are zeroed; the bytes +0xB2, +0xB1 and
   +0xB0 are zeroed in that order; +0xA0 = 1.0; +0xA4 = 60.0; +0xA8 = 40.0; the byte +0xB3 = 0x10; the byte
   +0xB4 = (its old value with the bits 0x0B cleared) with 0x04 set — the old value is read before the
   other stores.

## 4. 0x00605B30: `WorldAmbienceSpawnObject`, update (slot 38)

One argument, the address of a centre position; the callee removes it. No exception frame.

1. When the turn-off byte differs from the turn-on byte: the time of day is 0x005EC8A0 on the object
   0x005EC7B0 returns. When it is not negative:
   - on = the turn-on byte times 10 and off = the turn-off byte times 10, both from unsigned bytes;
   - the multiplier (+0xA0) is set to 0.0;
   - "in range" is: when on is less than off, on ≤ time and time ≤ off; otherwise on ≤ time or time ≤ off;
   - when in range, the multiplier becomes the multiplier byte, as a float, times 0.1 (the float at
     0x00730C8C; the material divides by 10.0).
2. When the "enabled" bit is clear, or the multiplier is at most 0.0: slot 37 (+0x94) is
   called and the function returns.
3. The class's "acquire resources" member 0x006059C0 with (the centre, false).
4. The rest runs only when all of these hold, tested in this order: bit 0x01 of +0xB3; slot 42 (+0xA8) is
   false; slot 44 (+0xB0) is true; bit 0x02 of +0xB3 is clear.
5. When the spawn trigger object (+0x9C) is not null: 0x00604900 on it with the address of the player's
   position must be true, else return. Otherwise: a local float takes the spawn distance; the difference
   (centre minus +0x64) is formed by the subtract member 0x004012A0 on the centre and measured by
   `math::Vector::MagnitudeSqr`; the function returns unless that is less than the local squared.
6. 0x004EBC50 on the `CVManager` with (the address of +0x64, 0.1, false); when true, return.
7. 0x004ED390 with (this, the address of +0x78, the address of +0x64, the address of +0x54, bit 0x04 of
   +0xB4 as a bool, 0, 0, 0). When it gives null, return.
8. Bit 0x02 of +0xB3 is set. Then 0x00604580 (caller cleans up, six arguments) with (the character, +0xB8,
   bit 0x04 of +0xB3, bit 0x08 of +0xB3, bit 0x02 of +0xB4, +0xAC). The byte +0xB3 is read for those bits
   after the bit was set.
9. `CharacterObject::SetDamageableByMainCharacter` on the character with false.

## 5. Two `CVManager` members (not in the material)

The material does not have `CVManager`. These notes are from the game alone, so the callers above can be
read.

**0x004EBC50** `(address of a position, float distance, bool)`; the callee removes 12 bytes; returns a
bool. The distance is squared first and kept in the argument's own slot. For each object of the set at
+0x40 of the manager (array at +0x30 of the set, 16-bit count at +0x38): its position is the three floats
at +0x64, or, when the bool is true, the vector 0x00442E10 on the object returns through a local. The
squared distance to the argument position (object minus argument; summed z, then y, then x) is compared;
the first one less than the squared distance returns true. Otherwise false.

**0x004EADC0** `(spawn object)`; called only from `SpawnObject`'s destructor (0x00604340). For six sets —
index 0 to 4 at +0x40 + 8 × index of the manager, index 5 at +0xB8 — it walks the set backwards and, for
each object whose spawner (0x00442E30 on the object) is the argument: when the spawn object's byte at +0x76
is 1 and (the index is 0 or 5, or 0x00636910 and 0x006383C0 on the object are both false), the object is
deleted (`ScriptObject::Delete`); otherwise 0x0065AE30 on the object with 0. It ends with a tail jump to
0x004C03E0 on +0x7C of the manager, keeping the argument.

## 6. 0x005F1EF0: `AddressSpawnObject`, find a spawn position (slot 50)

`(centre, position out, direction out, road path, speed out)`; the callee removes 20 bytes; returns a bool.
No exception frame. Members: +0x208 float, the spawn radius near the address; +0x20C the closest address
position (three floats).

1. A local copy of the player's direction.
2. When the radius is greater than 0.0:
   - a random float between 0.0 and the radius (0x0042B070), the **range**;
   - a local vector (0, 0, −1.0);
   - a random float between 0.0 and 6.2831855 (the literal 0x40C90FDB), the angle;
   - `choreo::RotateYVector` (0x004BEC90, caller cleans up) with (the angle, the address of the vector);
   - the vector is scaled by the range and the closest address position is added, component by component;
   - a local pair of floats (the result's x and z); 0x0055BDB0 on the object 0x0055C440 returns, with (the
     address of the pair, true). When that is true the function returns false;
   - otherwise the result is copied to the position output.
3. Otherwise the closest address position is copied to the position output.
4. The direction output takes the negated copy of the player's direction, and the function returns true.

## 7. 0x0063E880: `AddressManager`, find a location by type key

`(type key, condition, address of a search position, position out, direction out, bool exclude used, bool
mark)`; the callee removes 28 bytes; returns a bool. No exception frame. Layout of the manager: §8.

1. +0x2C takes the type key. +0x30 takes the "no key" value read from 0x007EAF70.
2. A loop over 36 entries of the key table at 0x0082ED58: at the first entry equal to the type key, +0x38
   takes the matching entry of the pointer table at 0x0082ECB0 and the loop stops. Nothing else records
   whether one was found.
3. The byte +0x574 takes "mark" and the byte +0x575 takes "exclude used".
4. A local request record of 0x3C bytes, its constructor expanded in place: +0x00 a name, null; +0x04 the
   condition; +0x08 a parent id, the "no id" value read from 0x0082ED40; +0x0C the search position (copied);
   +0x18 the byte "exclude used"; +0x19 the byte "mark"; +0x1C the result position; +0x28 the result
   direction; +0x34 and +0x38 two ids, both the "no id" value.
5. 0x0063E640 on the manager with (the address of the record, null). Its bool is the function's result.
6. The record's result position and result direction are copied to the two outputs, whatever the result.

## 8. 0x0063D500: `AddressManager`'s constructor

`(name, allocator)`; the callee removes 8 bytes. Exception frame with handler 0x007193A8 (one state, the
base).

Layout: +0x20 `int`, the capacity (1000); +0x24 the address array; +0x28 the next free address; +0x2C and
+0x30 two keys; +0x34 a parent id; +0x38 the active set pointer; +0x3C float, the greatest distance squared;
+0x40 float, the least distance squared; +0x44 the list being loaded; +0x48 and +0x4A two shorts; +0x4C 55
shorts, the free handles; +0xBA 55 shorts; +0x128 55 list records of 0x14 bytes (+0x00, +0x04, +0x08 three
words; +0x0C a byte; +0x0E, +0x10, +0x12 three shorts); +0x574 and +0x575 two bools.

1. `ScriptObject::ScriptObject`; the table 0x00764E7C.
2. +0x20 = 1000; +0x24 and +0x28 null; +0x2C and +0x30 each take the value read from 0x007EAF70 (two
   separate reads); +0x34 takes the value read from 0x0082ED40; +0x38 null; +0x3C = 25,000,000.0; +0x40 =
   0.0; +0x44 null; the shorts +0x48 and +0x4A zero.
3. The 55 list records are built in place: the three words and the byte zero; the shorts −1, 0, −1.
4. +0x574 = true; +0x575 = false. The instance pointer at 0x0082ED44 takes `this`.
5. The address array: `AllocateInHeap` with (capacity × 12, 9). When it gives memory, each 12-byte element
   is default-built: its first and second words keep only their top three bits (an "and" with 0xE0000000)
   and its third word loses its low six bits (an "and" with 0xFFFFFFC0). Both +0x24 and +0x28 take the
   array (or null).
6. The free handles: entry i takes i, for 0 to 54.
7. For each of 36 type-name pointers in the table at 0x007EAF78: when the name is "LOCATOR" (an eight-byte
   compare in place), the result is null. Otherwise 8 bytes come from `AllocateInHeap` (8, 9); when that
   succeeds, a static script-object pointer is built in place — both words zero, then, when the name is not
   null and not empty, its second word takes 0x006DC230 with (the name, 0). The result is stored in the
   matching entry of the table at 0x0082ECB0.

## 9. 0x005F2150: `AmbientSpawnObject`, find a spawn position (slot 50)

Same signature as §6. No exception frame. Members (from `GenericSpawnObject`): +0xAC and +0xB0 the vehicle
load-object array (begin, end); +0xE0 the spawn distance; +0xE4 the least spawn distance; +0x1F4 a float,
the pulse radius.

**When there are vehicle load objects.** The first one is read; when it is null, return false.

- *Its spawn type is 2 (boat).* A local direction is the player's velocity (0x00572E60 gives its address),
  replaced by the velocity of the player's vehicle when the player has one (the vehicle is fetched twice).
  Its y is set to 0 and `math::Vector::NormalizeSafe` gives the **speed**. A local search position is the
  player's position with y set to 0. When the speed is less than 1.0, return false. 0x004507A0 (caller
  cleans up) with (the search position by value, the direction by value, the spawn distance +0xE0,
  6.2831855, 6, the address of a local spawn position); false returns false. The spawn direction is the
  search position minus the spawn position — the y term is written as the negation of the spawn
  position's y — normalised with 0x00660640. The two outputs are written, the speed output too when its
  pointer is not null, and the function returns true.
- *Its spawn type is 1 (car).* The result is 0x005FA850 on `this` with the five arguments passed on.
- *Anything else*: false.

**When there are none.** When the pulse radius is less than the least spawn distance it takes that value.
The result is 0x004E9720 on the `CVManager` with (centre, position out, direction out, the pulse radius).
When false: the pulse radius goes up by 1.0, and when it is then greater than the spawn distance it goes
back to the least spawn distance. When true: it goes back to the least spawn distance.

## 10. 0x005FCBD0: `PersistentSpawnObject`, should spawn now (slot 51)

No arguments; returns a bool. No exception frame. +0x128 is the spawn name; +0x98/+0x9C the character
load-object array; +0xAC/+0xB0 the vehicle one.

1. The result starts true. A local key is 0x006DC190 (caller cleans up) with (the spawn name, 0).
2. When there are character load objects: for every object of the `CVManager`'s character set (the set at
   +0x40 of the manager; array +0x30, 16-bit count +0x38): when the spawn name is not null, and the object's
   key (+0x0C) is not zero and equals the local key, the result becomes false. The loop does not stop
   early. The spawn name is read from the member on every pass.
3. Otherwise, when there are vehicle load objects: the same over the global vehicle set, which is looked up
   through the static script-object pointer at 0x0082EA70 (0x004BF5D0 on it with the word at 0x0082EA74)
   once for the count and again on every pass.

## 11. 0x005F84D0: `EnemyCharacterGeneratorSpawnObject`, should load now (slot 52)

No arguments; returns a bool. No exception frame.

1. Alive = 0x005F9EF0; spawned = 0x005F9EE0; total = 0x005F9DD0 (all on `this`, in that order). The rest
   runs when (spawned minus alive) is less than the total, or the total (fetched a second time) is
   negative; otherwise return false.
2. A local copy of the player's position.
3. When the resource load distance (+0xDC) is less than 0.0, return true.
4. The distance is squared once and kept. For each 12-byte locator of the array at +0x88/+0x8C: the squared
   distance from the locator to the player's position (player minus locator; summed z, then y, then x);
   the first one less than the kept square returns true. Otherwise false.

## 12. 0x005FEB20: `ScatteredEnemyCharacterGeneratorSpawnObject`, update (slot 38)

One argument, the address of a position; the callee removes it. No exception frame.

Layout: +0x78 ten load-object pointers; +0xA0 float, resource load distance; +0xA4 float, spawn distance;
+0xA8 float, spread; +0xAC `int`, the number of load objects; +0xB0 `int`, the number still to spawn;
+0xB4 name, +0xB8 script class, +0xBC class, +0xC0 weapon, +0xC4 team (five texts); +0xC8 and +0xC9 two
behaviour bytes; +0xCA bool "acquired"; +0xCB bool "spawn requested".

1. The difference (argument minus +0x64) is formed first.
2. "In range" is: the load distance is less than 0.0, or the squared difference (summed z, then x, then y)
   is less than the load distance squared.
3. When in range and not acquired: 0x005F7980 with 0x40 on each load object, then acquired becomes true.
   When not in range and acquired: 0x005F76A0 with 0x40 on each, then acquired becomes false. Each loop
   reads the count from the member on every pass. This is the class's "acquire resources" member expanded
   in place for a true and a false argument.
4. When "spawn requested" is true, slot 44 is true and slot 42 is false: §13; then, when +0xB0 is not
   greater than 0, "spawn requested" becomes false.

## 13. 0x005FE950: the same class, spawn

No arguments. No exception frame. 0x8C bytes of locals: a position copy, a direction (0, 0, 1.0), an offset
(0, 0, the spread), a matrix, a spawn position and a spawn-data record, all separate.

1. The matrix is made an identity and then a rotation about y (`math::Matrix::FillRotateY`) by the angle
   (0.0174533, the float at 0x0072F3C8, divided by the number to spawn as a float) times 360.0.
2. The count is the number to spawn at this moment; when it is not greater than 0, return.
3. That many times: the index is 0x005FE810 on `this`; when it is negative the pass is skipped. Otherwise:
   - the offset is rotated by the matrix (0x00660720 on the offset with the matrix);
   - the spawn position is the position copy plus the offset;
   - the spawn-data record is built (0x00604320) and filled: name, then the chosen load object's name as
     the template, then script class, class, weapon, team and the two behaviour bytes;
   - 0x004ED390 with (this, the record, the spawn position, the direction, true, 0, 0, 0); when it gives a
     character, +0xB0 goes down by one.

## 14. 0x005F9040: `GangNestSpawnObject`, update (slot 34)

One argument (not used); the callee removes it. No exception frame.

Layout: the class is a set of spawn objects (array +0x30, 16-bit count +0x38); +0x4C the nest's index;
+0x50 the flee threshold; +0x54 the "still to kill" count; +0x58 the total to spawn; +0x5C the count of
characters in vehicles; +0x60 a byte of bits: 0x01 below the flee threshold, 0x02 cops were present, 0x04
the nest is destroyed, 0x08 flee gameplay on, 0x10 flee gameplay ended.

1. The cop set is looked up through the static script-object pointer at 0x0082FEC0 (0x004BF5D0 with the
   word at 0x0082FEC4). "Cops present" is: the set is not null and its 16-bit count is greater than 0. Bit
   0x02 takes it. Bit 0x04 takes 0x0063F390 (caller cleans up) with the nest's index. Each bit is written
   with the "shift, exclusive-or, mask, exclusive-or" shape of a one-bit field assignment.
2. When slot 35 (+0x8C, "is enabled") is false, return.
3. Locals: in-vehicle 0, remaining 0, spawned 0, a bool "any enabled" false. +0x58 is set to 0.
4. For each spawn object S of the set:
   - when 0x005FA3D0 on S is true (it has vehicle load objects): when +0x5C is 0, in-vehicle goes up by
     0x005FA3F0 on S;
   - otherwise, when S's "enabled" bit is set and 0x005F9F00 on S is true: remaining goes up by (0x005F9DD0
     on S minus 0x005F9EE0 on S; the second is called first); spawned goes up by 0x005F9EF0 on S; "any
     enabled" becomes true;
   - in every case +0x58 goes up by 0x005F9DD0 on S.
5. +0x54 = spawned plus remaining.
6. When +0x5C is 0 it becomes in-vehicle when that is greater than 0, else −1.
7. When bit 0x08 is set and bit 0x01 is clear: when "any enabled" is false the function returns. Otherwise,
   when remaining is not greater than 0 and — with +0x5C greater than 0 — (+0x5C plus spawned) is not
   greater than the threshold, or — otherwise — spawned is not greater than the threshold: bit 0x01 is set
   and the script function "GangNestBeginFleeGameplay" is called with two values (the id as text).
8. When "any enabled" is true, bit 0x08 is set, bit 0x10 is clear, +0x54 is 0 and +0x5C is not greater than
   0: the script function "GangNestEndFleeGameplay" is called with three values (the id as text, and the
   text for true — the bool's text is made first); then bit 0x10 is set.

## 15. 0x005F7740: `CVLoadObjectLoader`, load an object (slot 6)

Four arguments (only the third, the chunk file, is used); the callee removes 16 bytes. Exception frame
with handler 0x007175EB, for a temporary name. 0x188 bytes of locals: a 128-character name buffer, a
256-character buffer, and two words — the first holds the 16-bit spawn type when it is read and later the
temporary name; the second holds the resource count.

Reading: 0x004C1150 (caller cleans up) with (the file, a buffer, its size) reads a string; 0x006EB050 on the
object at +0x284 of the file with (destination, 1, size, 1) reads raw bytes.

1. A string into the name buffer (128). Two bytes, the spawn type (sign-extended). A string into the second
   buffer (256).
2. When the type is 0 or 6: a temporary name is made from the second buffer (0x00668440); when its
   identifier is not zero, 0x004A3260 with the name's address (caller cleans up); the name's empty
   destructor.
3. Four bytes, the resource count.
4. **Type 6:** a stream package from 0x004B72C0 (caller cleans up, seven arguments) with (the name buffer,
   2, 0, 0, the count, 0, 0); a string into the second buffer; 0x0047F070 with that buffer gives a
   resource, which is added to the package (0x004B65F0 on the package); 0x004EA560 on the `CVManager` with
   the package.
5. **Other types:** `AllocateInHeap` (0x20, 9) is called before the type is tested. Then two copies of the
   same code, one for type 0 and one for the rest: when the memory is not null it is constructed by
   `CVLoadObject::CVLoadObject` with (the name buffer, the type, the count), else the pointer is null; a
   string into the second buffer; 0x0047F070 with it; the result is added to the package at +0x08 of the
   new object (no null test); 0x006029B0 on the spawn mixer with the object. The two copies join at the
   call of 0x0047F070.

## 16. 0x005F8010: `DealerSpawnObject`, update (slot 38)

One argument, the address of a position; the callee removes it. No exception frame.

Layout: +0x78 bool "load objects found"; +0x7C four load-object pointers; +0x8C four bools; +0x90 `int`,
load-object count; +0x94 `int`, acquired count; +0x98 `int`, dealers spawned; +0x9C three dealer pointers;
+0xA8 twenty "do not spawn here" positions; +0x198 twenty timer handles. The class static "dealers may
spawn" is the byte at 0x0082BA84.

1. When "found" is false: the four load objects are looked up by name (0x006027F0 with the name and 2) and
   stored: "CharTemp_SD01", "CharTemp_SD02", "CharTemp_SD03", "CharTemp_SD04". When all four are not null,
   "found" becomes true and the count 4.
2. When the "enabled" bit is clear, or the static is false, or 0x0063ED90 (a mission is active) is true:
   slot 37, and return.
3. For each of the twenty timers: when 0x006043D0 with (its address, 600.0) is true, the matching position
   is cleared.
4. A search runs when fewer than 3 dealers are spawned and the address manager (0x0063CEB0) is not null:
   - `AddressManager::SetMinimumDistance` with 35.0 and `AddressManager::SetMaximumDistance` with 80.0;
   - locals: a best location (0, 0, 0); a best squared distance, 1.0e12; three address types 4, 5, 6; three
     heat limits 3000, 6000, 10000 (the gang heat they are compared with is a constant 0, so the test left
     is "the limit is greater than 0");
   - for each of the three: 0x0063E7C0 on the manager with (the type, 0, the argument position, the address
     of a local location, the address of a local direction, false, true). When it is true:
     - the nearest other dealer: a float starting at 1.0e12 (read from 0x0075BBCC); for each of the three
       dealer pointers that is not null (the loop is written out three times), the squared distance from
       the dealer to the location (summed z, then y, then x) replaces it when less;
     - a bool "too close": for each of the twenty timers whose handle is not 0xFFFFFFFF, when the squared
       distance from its position to the location is less than 900.0, the bool becomes true and the loop
       stops;
     - the squared distance from the argument position to the location. The location becomes the best one
       when, tested in this order: that distance is less than the best; it is not less than 1225.0; the
       nearest other dealer is greater than 64.0; "too close" is false.
   - When the best squared distance is not greater than 6400.0 and not less than 1225.0: the "acquire"
     member 0x005F7E50; then, when the acquired count is greater than 0 and slot 42 is false, a local
     direction (0, 0, −1.0) and the "spawn" member 0x005F7EB0 with (the address of the best location, the
     address of the direction); then 0x005F7E50 again, and return.
5. Otherwise: when no dealer is spawned, slot 37; else 0x005F7E50.

## 17. 0x005F9AA0: `GangSpawnObject`, update (slot 38)

One argument, the address of a position; the callee removes it. No exception frame.

Layout: +0x78 and +0x7C two gang load objects; +0x80 bool "found"; +0x81 and +0x82 two "acquired" bools;
+0x84 gang acquired count; +0x88 gang loaded count; +0x8C the vehicle load object; +0x90 its "acquired"
bool; +0x94 vehicle acquired count; +0x98 vehicle loaded count; +0x9C gang members spawned; +0xA0 vehicles
spawned; +0xA4 the retaliation timer handle; +0xA8 bool "gang-car event in progress"; +0xAC the event (0
gang car, 1 car bomb, 2 front attack, 3 none); +0xB0 bool "heat was at the top last time".

1. When 0x0063ED90 is true or 0x0063F050 is true (tested in that order): the timer takes a new handle
   (0x006043C0), the event becomes 3, and return.
2. When "found" is false: three look-ups (0x006027F0 with the name and 2): "CharTemp_N_Henchman02" into
   +0x78, "CharTemp_G_Henchman02" into +0x7C, "SantaMonicaTemplate" into +0x8C. When all three are not
   null, "found" becomes true.
3. The gang heat: 0x00430590 on the object 0x00430570 returns, with (0x22, 0), a float, converted to `int`
   by truncation.
4. When the heat is at least 10000: when the timer handle is 0xFFFFFFFF and the event is not 0, the timer
   takes a new handle, and then, when +0xB0 is false and a random integer from 0 to 2 (0x00401330) is 1,
   the script function "ActivateCarBomb" is called with two values (the text for true) and the event
   becomes 1. In every case +0xB0 becomes true. When the heat is below 10000, +0xB0 becomes false.
5. When 0x006043D0 with (the address of the timer, 10.0) is true and the heat is at least 10000:
   - when 0x0063ED90 is true, or 0x0063F050 is true, or 0x0063EF70 is false: the timer takes a new handle;
   - otherwise, when 0x00492080 (caller cleans up) with ("$PCM_CallInProgress", 0) is false:
     - a new event, a random integer from 0 to 2;
     - when it is 2: the script function "ML_AreAnyFrontsActive" is called with one value and its result
       tested by 0x004C05C0; when true the script function "ActivateFrontAttack" is called; when false the
       new event becomes a random integer from 0 to 1;
     - when the new event is 0 (tested after the step above, unless "ActivateFrontAttack" was just called):
       the script function "ActivateGangCarAttack" is called;
     - when the old event is 1 and the new one is not 1, "ActivateCarBomb" is called with the text for
       false; otherwise, when the new one is 1, "ActivateCarBomb" with the text for true;
     - the event takes the new value.
6. When the event is 0 and +0xA8 is false: §18's two functions with 2 and with 1; then, when slot 42 is
   false: three times, when fewer than 3 vehicles are spawned and §19 with the argument is true, +0x9C goes
   up by 2 and +0xA0 by 1; and when +0xA0 is then at least 3, +0xA8 becomes true.
7. Otherwise: when +0xA0 is 0, the vehicle function with 0; when +0x9C is 0, the gang function with 0.

## 18. 0x005F9520 and 0x005F9670: `GangSpawnObject`, acquire gang and vehicle resources

One `int` argument, the number needed; the callee removes it. No exception frame. The two are the same
function over different members: the gang one over two load objects (+0x78, flags +0x81, count +0x84,
loaded +0x88), the vehicle one over one (+0x8C, flag +0x90, count +0x94, loaded +0x98).

1. While the acquired count is less than the number needed: a random integer from 0 to (the number of load
   objects minus the acquired count minus 1), with the generator expanded in place. Then, over the load
   objects: at one whose flag is false, when the random number is 0 it gets a spawn usage (0x005F7980 with
   0x10), its flag becomes true, the count goes up by one and the scan stops; otherwise the random number
   goes down by one.
2. While the acquired count is greater than the number needed: over the load objects, each one whose flag
   is true while the count is still greater than needed loses the usage (0x005F76A0 with 0x10), its flag
   becomes false and the count goes down by one.
3. The loaded count is set to 0 and then counted: one for each load object whose flag is true and whose
   byte at +0x16 has its low seven bits clear. In the gang function the two tests are written out one after
   the other, the first storing 1 and the second adding 1.

## 19. 0x005F98D0: `GangSpawnObject`, spawn a gang car in traffic

One argument (the position; not used); the callee removes it; returns a bool. Exception frame with handler
0x00717668, for the road path.

1. A vehicle index from 0x005F9800, then two gang indices from 0x005F97A0 (called twice); when any is
   negative, return false (each is tested straight after its call).
2. A local road path (11, 25). 0x004E9A70 on the `CVManager` with (1, the address of a local position, the
   address of a local direction, the road path, 0). When false: the path is destroyed, return false.
3. The reputation level is 0x004317D0.
4. Three spawn-data records, each built by 0x00604320, in this order:
   - the car: script class "TrafficCar"; template, the vehicle load object's name;
   - the driver: script class "GangRetaliationAttacker"; weapon "WeaponTemplateAK47", then replaced by
     "WeaponTemplateUzi" when the level is not greater than 2; template, the first gang index's load
     object's name;
   - the passenger: the same with the second gang index.
5. A local array of two pointers (driver, passenger). 0x004EDDF0 with (1, this, the car record, the
   position, the direction, 14.0, the road path, the array, 2, 0, 0, −1, 0, 0, 0).
6. The result is whether that gave a vehicle; the path is destroyed.

## 20. 0x005F8760: `EnemyVehicleGenerator`, make a roadblock

`(intersection, corner)`; the callee removes 8 bytes; returns 0 or 1 in the whole register. No exception
frame. 0xE8 bytes of locals. Members used: +0x98 the character load-object array, +0xAC the vehicle one,
+0xC0 the weapon template array; +0xF0 the spawn count; +0xF4 the alive count. An intersection has its
direction at +0x54 and four corner positions of 12 bytes from +0x94.

1. A local "up" (0, 1.0, 0).
2. The first corner is the corner asked for; the second is (corner plus 1) modulo 4, signed. A local
   **position** is (second minus first) times 0.5, plus the first, component by component.
3. A local **direction** is a copy of the intersection's. The angle is the corner, as a float, times
   −1.5707964 (the float at 0x0073BAE0); when it is less than 0.0, `choreo::RotateYVector` with (the angle,
   the address of the direction).
4. Four function-static vectors, each with its own guard bit in the word at 0x0082BAB8 and no exception
   state: bit 0x1, at 0x0082BAAC, (−3.0, 0, −0.5); bit 0x2, at 0x0082BAA0, (3.0, 0, 0.5); bit 0x4, at
   0x0082BA94, (−1.0, 0, 0.5); bit 0x8, at 0x0082BA88, (1.0, 0, 1.0).
5. Two local car directions, both (0, 0, −1.0). The first is rotated about y by −1.5707964 and the second
   by +1.5707964 (literals; the material's degree conversions are folded).
6. A local matrix: identity, then 0x00660D10 on it with (the address of the direction, the address of
   "up").
7. `math::Matrix::RotateVector` six times: the two car directions into two car spawn directions; the first
   two statics into two car spawn positions, to each of which the position is then added; the last two
   statics into two pedestrian spawn positions, to each of which the position is added. All of these are
   separate locals.
8. Two local vehicle pointers, null. When 0x004EBB60 on the `CVManager` with (the first car position, 0) is
   false, or with (the second car position, 0) is false, return 0.
9. Twice, for car 1 and car 2: an index from 0x005FA9B0 on `this` with true; when it is not negative, a
   spawn-data record is built (0x00604320) with the name "SpawnedRoadblockCar1" (or "SpawnedRoadblockCar2"),
   an empty script class (the empty text at 0x0072FC64) and the indexed vehicle load object's name as
   template; 0x004EDDF0 with (1, this, the record, the car's position, the car's direction, then six zeros,
   −1 and three more zeros); when it gives a vehicle, +0xF0 and +0xF4 each go up by one. The vehicle pointer is kept.
10. Twice, for pedestrian 1 (needs the first vehicle) and pedestrian 2 (needs the second): an index from
    0x005FA8A0 on `this` with true; when it is greater than 0 and the vehicle pointer is not null: a
    spawn-data record with the name "SpawnedRoadblockPed1" (or "SpawnedRoadblockPed2"), script class
    "Enemy" and idle behaviour 1; a weapon index from 0x005FAAC0, and when it is not negative the weapon is
    the name 0x00673C00 returns for that weapon template; the template is the indexed character load
    object's name; 0x004ED390 on the `CVManager` (its pointer read again) with (this, the record, the
    **first** pedestrian position, the direction, true, 0, 0, 0). Both passes use the first pedestrian
    position; the second one is worked out and not used.
11. Return 1 when either vehicle pointer is not null, else 0.

## 21. 0x005FA690: `GenericSpawnObject`'s static "find a chase-boat spawn position"

`(centre, position out, direction out, road path, speed out)`, a plain function where the caller cleans
up; returns a bool. Its only caller is `EnemyVehicleGenerator`'s slot 50 (0x005F86F0). No exception frame.

1. The player's vehicle; when it is null, or its type is neither 2 nor 3, return false.
2. A local copy of the vehicle's position with y set to 0. A local copy of its velocity. A local copy of
   the camera direction (0x005601D0 returns its address) with y set to 0, normalised by 0x00660640.
3. The speed is `math::Vector::NormalizeSafe` of the velocity, then the larger of it and 15.0: the speed is
   tested as less than 15.0; when it is, 15.0 is taken, otherwise the speed.
4. Two function statics: a float at 0x0082BABC with guard bit 0x1 of 0x0082BAC0, set to 1.8849558; and a
   float at 0x007DB508 that has its value, 45.0, in the data and no guard.
5. 0x004507A0 with (the position by value, the negated camera direction by value, the second static, the
   first static, 3, the address of a local spawn position). When false, return false.
6. A local spawn direction: (position minus spawn position) for x and z, y set to 0; normalised by
   0x00660640. The negated camera direction and this spawn direction share one stack slot.
7. The position output, the direction output and the speed output are written; return true.

## 22. 0x005FDFF0: `RaceSpawner`, after a spawn (slot 56)

One argument (not used); the callee removes it. Exception frame with handler 0x00717888, for the road
path. Members: +0x1F4 the race destination; +0x200 and +0x20C two vectors.

1. For each vehicle load object: when 0x006E9820 on it is not null, the byte at +0x3D of what it returns
   (fetched again) is set to false.
2. When the spawn count (+0xF0) equals 0x005F9E80 on `this`: a local road path (11, 25); a local zero
   vector; a local float; slot 50 of `this` (§23) is called virtually with (the address of the zero vector,
   the address of +0x200, the address of +0x20C, the path, the address of the float); 0x00492520 (caller
   cleans up) with (this, 1, "SpawningComplete"); the "enabled" bit is cleared; the path is destroyed.

## 23. 0x005FE0F0: `RaceSpawner`, find a spawn position (slot 50)

Same signature as §6. Exception frame with handler 0x007178B0: state 0 while a local index array lives,
state 1 while a temporary road path lives. `this` is kept in a stack word that is later reused for a float.

1. The road graph is 0x00454250. A local index array (data null, allocator 11, two zero shorts, a grow
   step of 8). 0x00456130 on the graph with (the address of +0x64, the address of +0x1F4, the address of the
   array); its result is not used.
2. Two look-ups, 0x004541A0 on the graph: with (the array's first entry, the address of a local mesh
   pointer starting null, the address of a local intersection number starting −1), and the same with the
   second entry and a second pair of locals. Neither result is used.
3. When 0x0044ED80 (caller cleans up) with the first mesh is false: the array's data is freed with
   `OperatorDelete`, and the function returns false.
4. The road-path argument is cleared (0x0044D820 with 0). 0x0044C320 on the first mesh with (the path, the
   first intersection number, the second intersection number, −1, 1).
5. A temporary road path (11, 25): it copies the argument path and is reversed. 0x004504A0 (caller cleans
   up, six arguments) with (the address of a local `int` holding the temporary's count minus 2, the address
   of a local `int` holding 0, the temporary, the address of a local intersection pointer, 4, false); its
   result is not used. The argument path copies the temporary back and is reversed. 0x0044D010 on the
   argument path with (the address of a local `int` 1, the address of a second local `int` 1); its float
   result is dropped.
6. A local approach distance, 0.0. The spawn waypoint is the count minus 1, and one less again when the
   count is at least 3.
7. The intersection pointer becomes 0x00449190 on the nav mesh of the path's last waypoint, with the
   path's end intersection. When it is not null: for i from 1 while i is less than the count (read each
   pass): a local direction is waypoint i minus waypoint i−1; its length from
   `math::Vector::NormalizeSafe`, plus 0.1, is a local float; 0x00559A20 on the intersection with (the
   address of waypoint i−1's position, the address of the direction, the address of the approach distance,
   the address of a local state word, 0.0, the float). At the first true, the spawn waypoint becomes i and
   the loop stops.
8. A local spawn direction is zeroed. When the path's lane count is greater than 1: the remainder of the
   spawn count (+0xF0) divided by 2, signed; when it is greater than 0 the path is shifted to lane 2, else
   to lane 1 (the lane number is a local `int` passed by address); the distance starts as (the spawn count
   divided by 2, signed) as a float. Otherwise: shifted to lane 1; the distance starts as the spawn count as
   a float. Either way the distance is that times 8.0, plus the approach distance, plus 6.0.
9. A local spawn position is the spawn waypoint's position. The spawn direction is the negation of (the
   spawn waypoint minus the one before), normalised by 0x00660640.
10. The position output is the direction times the distance, plus the spawn position. The direction output
    is the negated direction. The speed output is 0.0. The temporary path is destroyed, the array's data is
    freed, and the function returns true.

## 24. 0x00602AE0: `SubzoneTrafficTriggerLoader`, load an object (slot 6)

Four arguments (only the chunk file is used); the callee removes 16 bytes. Exception frame with handler
0x0071798B, for the scoped allocator.

1. A scoped object makes allocator 9 current (`ScopedHeap::ScopedHeap`).
2. A record of 12 bytes from `OperatorNew`; it is not tested for null. Layout: +0x00 a key; +0x04 a region
   name; +0x08 two shorts.
3. A string is read into a 256-character buffer; +0x04 takes 0x004990F0 (caller cleans up) with (the
   buffer, 0). Four bytes are read; +0x00 takes them. Twice: four bytes are read and their low 16 bits
   stored in the next short.
4. The record is appended to the spawn mixer's array whose end pointer is at +0x24 and capacity end at
   +0x28: when the end is below the capacity end, the end moves on by one pointer and, when the old end was
   not null, the record is stored there.

## 25. 0x00602CD0: `TrafficConfigLoader`, load an object (slot 6)

Same arguments. Exception frame with handler 0x007179B9: state 0 the scoped allocator, state 1 while the
new record is being constructed.

The record is 0x6C bytes, constructed by 0x00602A50: +0x00 name; +0x04 key; +0x08 three character arrays
and +0x38 three vehicle arrays, each 16 bytes (begin +0x00, end +0x04, capacity end +0x08); +0x68 byte, the
most vehicles; +0x69 byte, the most characters; +0x6A byte, the vehicle mix.

**Reserve**, expanded in place wherever a step says so: when the number is 0 the three words become null;
otherwise `OperatorNew` of (number × 4) bytes; begin takes the result; when it is null, end and capacity
end become null, else capacity end is the result plus the size and end is the result.

**Append**, expanded in place: as in §24 step 4.

1. Allocator 9 is made current. The record is made (null when the allocation fails).
2. A string; +0x00 takes 0x004990F0 with (the buffer, 0). Four bytes into +0x04. One byte into +0x69, one
   into +0x68, one into +0x6A. Four bytes, the first count; four bytes, the second count. The first
   character array reserves (first plus second).
3. For i from 0 to 3: a bool "has a colour table", false. When i is less than 2: the array index is 0, the
   number is the first or second count, and the bool is true when i is 0. Otherwise: the array index is i
   minus 1; four bytes are read, the number; that character array reserves the number. Then, the number of
   times: a string is read; the load object is looked up in the spawn mixer's character list (begin at
   +0x5C, end at +0x60) with the C library's binary search (import at 0x0072F1D8) — key, the address of a
   local that holds the buffer's address; element size 4; comparison 0x005F7390; when an entry is found and
   it is not null, the top bit of its byte at +0x16 takes the bool and it is appended to the character
   array.
4. For each of the three vehicle arrays: four bytes, the number; reserve; the number of times, a string, a
   binary search in the mixer's vehicle list (+0x6C, +0x70), and an append when found and not null.
5. The record is appended to the mixer's array whose end is at +0x14 and capacity end at +0x18.

## 26. 0x005F25D0: `CallForVehicleSpawnObject`, spawn

No arguments; returns a bool. Exception frame with handler 0x0071752B, for the road path. 0x10C bytes of
locals.

Layout: +0x78 the vehicle spawn data; +0x94 the driver spawn data; +0xB0 the vehicle load object; +0xB4 the
driver load object; +0xB8 `int`, the failure count; +0xBC bool.

Every "fail" below means: +0xB8 goes up by one and the function returns false.

1. Local copies of the player's position and direction. The vehicle load object's spawn type decides: 1
   car, 2 boat, anything else fails.

**Boat.**

2. 0x0054BA60 (caller cleans up) with (the address of a local position, the address of a local direction,
   the address of the position copy, the address of the direction copy); false fails.
3. A local array of one pointer, the driver data. 0x004EDDF0 with (the spawn type read from the load object
   again, this, the address of +0x78, the position, the direction, the float read from 0x007DB314 — a
   function static with its value 5.0 in the data — null, the array, 1, 0, 0, −1, 0, 0, 0). Null fails.
4. **The driver's orders** (shared in shape with the car case): the character is 0x00637370 with 0 on the
   vehicle's active object; when it is not null: its command sequencer is 0x00574150;
   `AICommandSequencer::Begin` with "CallForBoat"; `AICommandSequencer::Cmd_Nil`;
   `AICommandSequencer::Wait_InVehicle` with (−1, 0, "-1"); `AICommandSequencer::End`;
   `AICommandSequencer::Execute`; then 0x00577B70 on the character with (2, "BoatAITask_CallForBoat").
   Return true.

**Car.**

5. A local road path (11, 25). A local triangle record of two words built by 0x0044AB30. A found flag
   exists only as control flow.
6. When 0x00521030 (caller cleans up) with (the player, the address of the record) is true: 0x00449B10 on
   the record's second word with (the record's first word, the address of a local mid point); then
   0x0044EE00 (caller cleans up) with (the address of the mid point, the address of a temporary holding the
   negated player direction, read from the player again, the road path, 1). When that is true: two local
   copies, the first waypoint's position and the last one's; the squared distances from each to the player
   (first: summed x, then y, then z; last: the same); when the first is less than the last, go to step 8,
   otherwise to step 9.
7. When either call of step 6 was false: 0x0044E700 (caller cleans up, eight arguments) with (the address
   of the position copy, the addresses of two local `int`s, the address of a local position, the address of
   a local `int`, the address of a local float, the road path, true). False destroys the path and fails.
8. When the path can be reversed (0x0044D4B0), it is reversed.
9. The path is shifted to the lane whose number is the constant `int` 4 at 0x0075B77C, passed by address.
10. Two function-static floats with guard bits in the word at 0x0082B9D8: bit 0x1, at 0x0082B9D4, 625.0;
    bit 0x2, at 0x0082B9D0, 64.0. A third, at 0x007DB310, has its value 700.0 in the data and no guard.
11. The spawn node is 0 and a best distance is −1.0. For i from 1 while i is less than the count (read once
    before the loop): A is the squared distance from the player to waypoint i−1 and B to waypoint i (each
    summed x, then y, then z). When A is greater than 64.0:
    - when the best distance equals −1.0, or B is less than it: the best distance takes B and the node
      i−1;
    - when A is not greater than 625.0 and B is greater than 625.0: the node becomes i and the loop stops;
    - otherwise, when A is greater than 625.0 and B is not: the node becomes i−1 and the loop stops.
12. A local spawn position, the node's waypoint. A local spawn direction, the next waypoint minus it,
    normalised by 0x00660640.
13. When the distance from the player to the spawn position (a square root in place) is greater than
    700.0: the failure count goes up, the path is destroyed, return false.
14. A local "up" starts as a copy of the direction and is crossed, in place, first with (0, 1, 0) — the
    game really multiplies by the float 0.0 at 0x0072F994 three times and leaves the factor 1 out — and
    then with the direction. A local matrix: identity; 0x00660D10 with (the direction, the "up"); its
    fourth row (+0x30) takes the spawn position. A local extents vector (1.5, 1.0, 5.0).
15. When 0x004EBDD0 on the `CVManager` with (the matrix, the extents, 0) is false: as step 13's failure.
16. The driver array as in step 3. 0x004EDDF0 with (the spawn type, this, the address of +0x78, the spawn
    position, the spawn direction, 14.0, the road path, the array, 1, 0, 0, −1, 0, 0, 0). Null destroys the
    path and fails.
17. The driver's orders as in step 4, with "CallForCar" and (1, "CarAITask_CallForCar"). The path is
    destroyed; return true.

## 27. What to check first when building

- Five listed functions belong to another class than the list says (see the table). 0x004EBC50 and
  0x004EADC0 are `CVManager` members and the material does not have that class.
- The material's calls to the character and vehicle requests show fewer arguments than the game pushes
  (eight and fifteen); the trailing ones are defaults. The same holds for `Wait_InVehicle` (a third text
  argument "-1"), 0x0044EE00 (a fourth, 1), 0x004EBDD0 (a third, 0), 0x004EBB60 (a second, 0), 0x004EBC50
  (a third, false) and 0x006027F0 (a second, 2).
- §1: three classes, one body. The loop tests the count at the top and the "found" bool at the bottom.
- §16 and §20 write a short loop out several times (three dealers; two cars; two pedestrians).
- §20, §21 and §26 have function statics; which have a guard bit and which sit in the data is given in each
  section.
- §24 and §25 look a load object up with a binary search in place, where §16 and §17 call 0x006027F0.
