# SPEC-085: `ActiveWheeledVehicleObject`: exit position, danger zone, cover objects, sound update

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Offsets and records are named as in [LAYOUT-ActiveWheeledVehicleObject](LAYOUT-ActiveWheeledVehicleObject.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x00632CF0 | 580 | find a place to get out (slot 4) |
| 2 | 0x006333E0 | 953 | warn pedestrians in the danger zone |
| 3 | 0x006337A0 | 457 | update the cover objects around a parked car |
| 4 | 0x0063AEC0 | 678 | update the sound (slot 17) |

**Not covered.** The other five functions the list files under this class are engine code that the material
does not contain: 0x004E60D0, 0x004E5E60, 0x004C4080, 0x004A1140 and 0x004C3590 (the last is described from
the game alone in SPEC-053).

## 0. Shapes used below

- **Reading a console variable as a float**: 0x004C0880 called with the result of 0x00491F50 (name); both
  are cleaned up by the caller.
- **Registering a debug float**: the idiom of SPEC-021 (the "gAIStopFallOnSeaLevel" passage) with type code
  6: a one-byte flag; on first use the flag is set, 0x00491F50 (name) is called and kept, 0x00491A10 (name,
  6, address of the float) is called, and when the kept text is not null and not empty, 0x00491910 (name,
  the text) is called.
- **Absolute value**: a copy with the top bit cleared, in its own stack slot.
- **Minimum**: first tested "less than" second; when true the first, otherwise the second.
- **Maximum**: first tested "less than" second; when true the second, otherwise the first.
- **The vehicle object** is `LookUpHandle` of the handle at +0x08, looked up again each time it is used.

## 1. 0x00632CF0: find a place to get out

`bool (vector& result)`, virtual; the callee removes 4 bytes. 0x48 bytes of locals.

1. The debug float "gCarExitTestLength" (2.5) is registered.
2. Two local vectors without a value, declared first: the left place and the right place.
3. A local vector, the level direction: a copy of the vehicle object's direction (+0x54); its y is set to 0;
   it is passed to `math::Vector::NormalizeSafe`.
4. A local vector, the right: the two-argument cross product of the level direction and a temporary
   (0, 1.0, 0), expanded with the constant folded and the multiplications by 0 kept: x is (direction y
   times 0) minus direction z; y is (direction z times 0) minus (direction x times 0); z is direction x
   minus (direction y times 0).
5. A reference to the vehicle object's transform (+0x34; its position row is at the object's +0x64).
6. A local vector, the start, is the position row plus (the right times the debug float).
7. Two constant statics, 1.8 and 3.0, folded. A local flag **found right** is the result of 0x0044E410
   (caller cleans up) with (address of the start, 1.8, 3.0, address of the right place, and two more
   arguments that are 0, defaults).
8. The start is assigned the position row minus (the right times the debug float). A local flag **found
   left** is the result of the same call with the left place.
9. When both are found: the result takes the left place when (left place y plus 1.0) is less than the right
   place's y, and the right place otherwise; return true.
10. Otherwise, when found right: the result takes the right place; return true.
11. Otherwise, when found left: the result takes the left place; return true.
12. Return false.

Each of the four "return true" paths has its own copy of the vector copy and the exit.

## 2. 0x006333E0: warn pedestrians in the danger zone

`void (void)`, a member; plain return. Exception frame (handler 0x00718F34) for the four guarded statics;
0x3C bytes of locals.

1. A constant engine pointer, the address of the embedded engine (+0x48). When it is null, return (the game
   keeps this test of an address).
2. The rest runs only when the engine's AI state type (0x004D08A0) is 0 or is 1; the getter is called once
   for each comparison.
3. A local driver, the character in seat 0 (0x00637370 with 0).
4. A local forward speed, the engine's +0x1D0; a local, its absolute value. A constant static 0.01. The rest
   runs only when the absolute speed is greater than 0.01 (0x0072FA30).

### 2.1 About to be hit

1. A local distance ahead, 0. When the absolute speed is greater than 1.0: a static float (guard bit 0x1),
   the console variable "gAvoidVehicle_AlertedETA" read as a float; the distance ahead becomes the absolute
   speed times it.
2. A local `bool`, false. When 0x005540B0 (caller cleans up) with (the engine, the distance ahead, 0, the
   address of that `bool`, and a fifth argument 0.0 that is a default) returns a value other than 0:
   1. A reference to the engine's position row (+0x64).
   2. A local count: the number of entries in the pointer array that 0x00553D50 () returns the address of
      (begin at +0x00, end at +0x04).
   3. A local filtered character, the main character (the pointer at 0x00825A78).
   4. A loop with an unsigned index from 0 while less than the count: the detected character is the entry
      at the index (0x00553D50 is called again on every pass). When it is not the filtered character, and
      its AI behaviour (0x00574010) is not null: 0x00507770 is called on the behaviour with (25, the
      position, 9999.9, the driver, a null pointer, and two more arguments that are 0, defaults).

      The position is passed as the address of a temporary record of five words that the game builds on the
      stack: a zero, the three floats of the position, a zero.

### 2.2 A close shave

1. Two static floats (guard bits 0x2 and 0x4): "gAvoidVehicle_MinSpeedForCloseShave" and
   "gAvoidVehicle_SpeedForMaxCShaveDist", each read as a float.
2. A local flag, **just crashed**: 0x0049AEA0 () is true and the driver is the main character.
3. The rest runs only when the absolute speed is greater than or equal to the first static, or just crashed
   is true.
4. A local ratio is the minimum of (1.0, (absolute speed minus the first static) divided by (the second
   static minus the first static)). It is then raised to the power 1.7: the compiler's power intrinsic
   0x00702A26 with the exponent as the double at 0x00763DD8.
5. A static float (guard bit 0x8), "gAvoidVehicle_CloseShaveMaxDist" read as a float. A local shave distance
   is 0.35 plus (the ratio times (that static minus 0.35)); the game computes (static minus 0.35) times the
   ratio, plus 0.35 (0x007412AC).
6. The distance ahead is set to 2.0. When just crashed: the shave distance becomes the maximum of (4.0,
   itself), and the distance ahead is set to 4.0.
7. A second local `bool`, false (its own byte). When 0x005540B0 with (the engine, the distance ahead, 1, the
   address of that `bool`, the shave distance) returns a value other than 0: the same loop as 2.1 step 2,
   with 26 in place of 25, and with one addition: after each call of 0x00507770, when the random float
   0x004C10F0 () is less than 0.5, the loop ends.

The exception state is 0, 1, 2 and 3 while each of the four statics is being initialised.

## 3. 0x006337A0: update the cover objects

`void (const flow-time record&)`, a member; the callee removes 4 bytes. 0x44 bytes of locals. The argument is
not used.

1. A local template pointer, `LookUpHandle` of the handle at +0x658. When 0x00630310 on it returns false,
   return.
2. Three local flags: **can have cover** true, **has moved** false, and a third, true, that is never read
   (no code).
3. The engine pointer (the address of +0x48) and a reference to its transform.
4. A constant static float, the cosine of 5 degrees (LAYOUT §5). When the y of the transform's up row
   (engine +0x48) is less than it, can have cover becomes false.
5. When can have cover is still true:
   1. A local destruction state, the engine's +0x578. When it is 3, can have cover becomes false.
   2. When can have cover is still true:
      - a local flag **empty**, true; a loop with a seat number from 0 while less than 6: when 0x00637370
        with the number returns non-null, empty becomes false and the loop ends;
      - a local, the seconds stopped (this object's +0x6B4);
      - two constant statics 1.0 and 10.0, folded; can have cover becomes (empty and the seconds stopped are
        greater than or equal to 1.0) or (the seconds stopped are greater than 10.0);
      - when can have cover is true and "cover objects made" (+0x7BC) is true: a constant static 0.1; when
        the squared distance from the position where they were made (+0x7B0) to the transform's position
        row is greater than 0.01 (the square, folded; 0x0073EEC8), has moved becomes true. The squared
        distance is expanded: the three differences, then z squared plus x squared plus y squared.
6. **When can have cover is true**, and either "cover objects made" is false or has moved is true:
   1. The cover properties pointer (0x00630110 on the template).
   2. A local box record. When 0x004D0B30 on the engine with its address returns true: a loop with an index
      from 0 while less than 4: 0x00632F70 is called on `this` with (address of the box, the cover
      properties, the index) when either (the index divided by 2 is 0 and the front cover type (+0x20) is
      not 3) or (the index divided by 2 is 1 and the rear cover type (+0x24) is not 3). The game divides
      with an unsigned shift.
   3. "Cover objects made" is set to true and the position where they were made takes the transform's
      position row.
7. **Otherwise, when can have cover is false and "cover objects made" is true:** for each of the four ids at
   +0x7A0: when it is not 0, the script object is `LookUpHandle` of it; when that is not null,
   `ScriptObject::Delete` is called on it; the id is set to 0. Then "cover objects made" is set to false.

## 4. 0x0063AEC0: update the sound

`void (void)`, virtual; plain return. 0x7C bytes of locals.

The whole body runs only when the sound player handle (+0x18) is not null, the locomotion pointer (+0x10) is
not null, and the engine address is not null, tested in that order.

1. When the collision sound type (+0x14) is less than 0, it becomes the result of 0x0049B8C0 with the text
   "automobile".
2. A local locomotion pointer (+0x10, treated as the wheeled kind).
3. A slip factor, 0; a loop with an unsigned wheel number from 0 while less than 4 sets it to 1.0 when
   0x004C3640 (wheel) is true. The slip factor is never used, so the game keeps only the four calls
   (SPEC-022 §2.6).
4. A brake factor, 0. A constant reference to the wheeled engine's intention record, reached through the
   locomotion object (the pointer at its +0x08, plus 8). When the record's "handbrake on" byte is true, the
   brake factor is 1.0; otherwise it is the record's wanted brake factor.
5. A stretch factor, 0. A loop over the four wheels: a local is 0x004C3600 (wheel); when it is less than the
   stretch factor, the stretch factor takes it.
6. An in-air factor, 0. A loop over the four wheels: when 0x004C3560 (wheel) is false, 0.25 (0x007652E4) is
   added.
7. A spin, 0. A loop over the four wheels: a local is 0x004C3590 (wheel); when it is greater than the spin,
   the spin takes it.
8. A local surface-type pointer, null. A loop over the four wheels: when the first byte of the record that
   the wheel-info provider's slot 1 returns for the wheel is not 0, the pointer becomes 0x004C3670 (wheel)
   on the locomotion object and the loop ends. The physics attributes are fetched (0x004C6B90 on +0x67C)
   again on every pass.
9. A constant reference to this vehicle's velocity (0x00636EF0 on `this`); a constant reference to the
   engine's transform; a constant reference to the motion state.
10. The source next takes the forward speed and the gear record and works out a "speed factor" in two
    arms; none of it is used. The game keeps one thing from it: a second call of 0x004C6B90 on +0x67C whose
    result is dropped.
11. A local sideways speed, the engine's +0x1C8. Two local flags from the wheeled engine's flag byte (this
    object's +0x6DC): **sliding sideways** is bit 2 and **slipping forward** is bit 3. An `if`, `else if`
    with empty bodies follows in the source (no code).
12. A local record for the sound player (LAYOUT §3), filled in this order: position (address of the engine's
    position row); velocity (the reference of step 9); direction (address of the engine's direction row);
    throttle (the intention's wanted thrust factor); brake; suspension stretch; in-air factor; wheel spin;
    scrape (engine +0x574); damage state (this vehicle's health, 0x006365F0, converted to `int` by a C cast,
    which the game does with the control-word change for truncation); destruction state (engine +0x578);
    surface type; horn (engine +0x475); sideways speed; "sliding sideways"; "slipping straight" takes the
    slipping-forward flag; "the player is steering" (0x00636610 on `this`); the gear record (address of +0x04
    of the wheeled engine's physics attributes, fetched again); the vehicle's id (+0x10 of the object
    0x004D1690 on `this` returns).
13. 0x004A11E0 is called with (the sound player handle, address of the record).
14. When the engine's flag byte (+0x180) has bit 0 set and bit 1 clear: a constant reference to this
    vehicle's velocity again (0x00636EF0); 0x004A02F0 (caller cleans up) with (the sound player handle, the
    text "splash", the address of the engine's position row, the address of a temporary vector (10.0, 0, 0),
    the velocity, a null pointer).

All five wheel loops use an unsigned counter.

## 5. What to check first when building

- §2: four guarded statics in one guard word, and two separate one-byte locals for the `bool` passed by
  address.
- §4: the dead slip-factor loop and the dead gear-record fetch still leave their calls.
- §3: the cosine of 5 degrees is a guarded static computed at run time.
- §1 and §3 look the vehicle object or template up through a handle; nothing caches the pointer.
