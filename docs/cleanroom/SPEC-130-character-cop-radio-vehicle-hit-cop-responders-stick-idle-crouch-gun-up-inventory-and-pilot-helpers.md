# SPEC-130: character band 0x0057A940 to 0x00582670: cop radio, hit by a vehicle, cop responders, stick idle, crouch, gun up, inventory, and pilot-state helpers

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the contributor's own copy. Every step below was read again in the PC 1.00.2
game at the address given and says what the game does. No code was compiled for this page; nothing here is
confirmed by a match.

These 34 functions had no class in `reports/class_map_pc.json` and no spec page mentioned them. They come
from eight neighbouring source files of the character folder, in link order: the character object, the
character types, the controller input, the crouch state, the gun-up state, the inventory box, the inventory
owner, and the pilot state (the state object a character uses while in or getting out of a vehicle).

## 0. Table

S = the material has it; "not yet written" = owner and source found, section still to do.

| Address | Size | Real owner | What it is | Verdict | § |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x0057A940 | 340 | `CharacterObject` | play the cop-radio line about a car-jacking (script method `PlayCarjackCopRadio`) | S | 1 |
| 0x0057ADF0 | 1,194 | `CharacterObject` | handle being struck by a vehicle (called from the fight-volume broker and the game-object manager) | S | 2 |
| 0x0057B2A0 | 2,381 | `CharacterObject` | bullet-hit handler with the skilled-shot script calls | S, not yet written | 15 |
| 0x0057C880 | 159 | plain function | `CDT_EnableCapability` | S | 3 |
| 0x0057CFF0 | 456 | `GangMember` | reaction to the player's presence (decision-tree code) | S | 4 |
| 0x0057D2F0 | 480 | file-local function | the cop distance score | S | 5 |
| 0x0057E010 | 315 | plain function | "is this cop the closest responder" (decision-tree code) | S | 6 |
| 0x0057E1E0 | 127 | controller input | left stick idle | S | 7 |
| 0x0057E260 | 129 | controller input | right stick idle | S | 7 |
| 0x0057F510 | 172 | crouch state | set the crouch state | S | 8 |
| 0x0057F650 | 491 | crouch state | the player character's crouch update | S | 9 |
| 0x0057F910 | 269 | gun-up state | set the gun-up flag | S | 10 |
| 0x0057FA20 | 1,001 | gun-up state | the main character's gun-up update | S | 11 |
| 0x0057FF50 | 240 | `InventoryType` | rebuild the type bit field from the type text | S | 12.1 |
| 0x00580070 | 95 | `InventoryBox` | find the inventory slot that holds a type | S | 12.2 |
| 0x005800D0 | 213 | `InventoryBox` | add a count of a named item | S | 12.3 |
| 0x005801D0 | 379 | `InventoryBox` | greatest count of a type | S | 12.4 |
| 0x00580470 | 67 | `InventoryOwner` | count of a named item in the owner's inventory | S | 13.1 |
| 0x005804C0 | 390 | `InventoryOwner` | add to the inventory | S | 13.2 |
| 0x00580650 | 191 | `InventoryOwner` | remove from the inventory | S | 13.3 |
| 0x00580750 | 445 | pilot state | the helicopter update (animation per sub-state) | S, not yet written | 15 |
| 0x00580C70 | 884 | pilot state | reset (thirteen animation requests) | S, not yet written | 15 |
| 0x00580FF0 | 178 | pilot state | target angle to an animation weight | S | 14.1 |
| 0x00581110 | 251 | pilot state | finish getting out of the vehicle | S | 14.2 |
| 0x00581210 | 1,964 | pilot state | enter a seat by index (uses "LayeredAnimationMemorySegments") | S, not yet written | 15 |
| 0x00581B00 | 240 | pilot state | make a splash (script method `CreateSplash`) | S | 14.3 |
| 0x00581CB0 | 491 | pilot state | find a clear direction to jump out of a boat | S | 14.4 |
| 0x00581EA0 | 156 | pilot state | add the rocking force to the boat | S | 14.5 |
| 0x00581F40 | 535 | pilot state | choose the get-in animation | S, not yet written | 15 |
| 0x00582160 | 499 | pilot state | boat state step (door and engine calls) | S, not yet written | 15 |
| 0x00582360 | 318 | pilot state | start driving a car (entry and seat locators) | S, not yet written | 15 |
| 0x005824A0 | 136 | pilot state | target animation weight | S, not yet written | 15 |
| 0x00582530 | 319 | pilot state | driving in reverse (sub-state handler) | S, not yet written | 15 |
| 0x00582670 | 319 | pilot state | driving forward (sub-state handler) | S, not yet written | 15 |

Counts: 23 written, 11 found and not yet written, none outside the material, none already on another page.

### 0.1 Shapes used below

- **The main character** is the `CharacterObject` whose pointer is at 0x00825A78.
- **Game time**: the unsigned word at +0x2C of the object whose pointer is at 0x0080AC04.
- **Squared length** of a difference is summed z, then y, then x, unless a step says otherwise.
- **Absolute value** is taken by clearing the sign bit of a stored copy of the float.
- **A float test "at most"** is a compare whose jump is taken when the first value is greater; the step
  says which value is first.
- **Button down** on the character's intention is 0x00570B60 on the intention (+0x1B0 of the character)
  with the button number. **Request a locomotion type** is 0x00572140 on the character with (the address of
  a name object, 0); it returns a bool.
- **A name made once** is a function static name object: on first use its guard bit is set, it is built by
  0x00668440 from the text, and its destructor stub is registered with `atexit`.
- **Make a key from text**: 0x006DC230 (text, prefix key), caller cleans up. **Integer to text**:
  0x004C0D30 (buffer, value), caller cleans up. **Next word of a text**: 0x004C0DB0 (text, 0, the address
  of the delimiter text at 0x0073A264, which holds a space, a tab and a line end, the address of the "next"
  pointer, the address of the length), caller cleans up. **Find a child by key**: 0x00442600 on a group
  with the key.

### 0.2 Layouts used

`CharacterObject` (see `reports/pc_class_sizes.json` for its size): +0x10 id; +0x54 direction; +0x64
position; +0xA8 handle of the script inventory (the inventory-owner part); +0xB4 template; +0xE8 handle of
the AI behaviour; +0x165 byte, knocked down; +0x168 the magnitude of the last car hit; +0x180 damage
direction (0 front, 1 back); +0x190 handle of the last vehicle; +0x194 id of the vehicle colliding with it;
+0x1AC engine object; +0x1B0 intention; +0x29D byte, under scripted-scene control; +0x2AC the pilot-state
object; +0x2DC a swimming-state object; +0x2E8 the pilot state's state word; +0x378 handle of the vehicle.

Crouch state: +0x00 character, +0x04 state (0 none, 1 all the way, 2 run), +0x08 start time.
Gun-up state: +0x00 character, +0x04 the gun-up byte.
`InventoryType` (a group): +0x40 the type text, +0x44 greatest weight, +0x48 type bit field.
`InventoryBox` (a group): +0x40 slot count, +0x44 base type text.
`InventoryObject`: +0x30 count, +0x34 name, +0x38 type. Its size is 0x3C.
Pilot state: +0x10 byte, seat index; +0x40 force; +0x44 force duration; +0x48 the last root matrix;
+0x8B byte, "entering" hack; +0x8C character; +0x90 handle of the vehicle.

## 1. 0x0057A940: `CharacterObject`, play the car-jacking cop-radio line

Two arguments, (sequence index, vehicle name text); the callee removes them. 0x78 bytes of locals, no
exception frame. Three text-buffer locals: the line (at the bottom of the frame plus 0x0C), the vehicle name
(plus 0x30) and a returned copy (plus 0x54). The buffer type's assign is 0x0041EAC0, its append 0x00517F00
and its "without the last N characters" 0x00577E50.

1. The line's first byte is set to 0 (empty).
2. Only when all of these hold: 0x0049A7E0 on the character is true (it has a vehicle); the main character
   is not null and is this character; the template (+0xB4) is null or its byte at +0xA8 is 0; and
   0x004A35B0 returns 2 (the global sound player is idle):
   - index 0: the line takes "carjacking_00";
   - index 1: the line takes "suspect_ident_"; the vehicle-name buffer takes the text argument; the
     returned copy is the vehicle name without its last 8 characters, and the vehicle-name buffer takes it.
     When its length (a byte count expanded in place) is at most 20 (signed test), the line has the vehicle
     name appended; then the vehicle-name buffer is overwritten with "_01" and appended in turn. The game
     reuses the vehicle-name buffer for the "_01" text.
   - any other index: the line takes "hitandrun_00".
3. The line's length is counted in place and kept in the frame's lowest word. When it is not 0:
   - a name object one word above that slot is built from "radio_cop" (0x0043FEE0);
   - the mix is 0x0049BE20 with "duck_phonecall" (caller cleans up);
   - a layer-name object is built from the line by 0x004182B0, in the frame's lowest word (over the
     length);
   - 0x004A45C0 (caller cleans up) is called with six values: the name's address, the layer name's
     address, the mix, 0, 0, 1. The source passes four; the last two are defaults.

## 2. 0x0057ADF0: `CharacterObject`, handle being struck by a vehicle

Six arguments, (vehicle, address of the collision point, address of the normal, distance as a float,
address of the character's collidable position, address of the box); the callee removes 0x18 bytes.
Exception frame with handler 0x007148E8, for the damage record. Below, E is the stack pointer after the four
register pushes; the arguments sit at E+0x84 to E+0x98.

1. When the vehicle is null, return.
2. The character's own vehicle, expanded in place: `LookUpHandle` of +0x378; when null, 0x0058BA40 on the
   pilot-state object (+0x2AC) gives an object, and when that is not null and its slot +0x138 is true,
   0x0060E630 on it gives the vehicle; otherwise null. When the argument equals it, return.
3. Return when +0x2E8 is not 0 or the byte +0x29D is not 0.
4. When +0x194 is 0 it takes the vehicle's id.
5. The vehicle's active object is 0x00636650 on the vehicle, kept in the local at E+0x10. Its velocity
   (the address 0x00636EF0 returns) is copied to a local vector, and `math::Vector::NormalizeSafe` on it
   gives the **speed**, stored in the vehicle argument's slot (E+0x84).
6. When the speed is at most 1.0 (the float at 0x00763FFC): when the engine object (+0x1AC) is not null,
   0x00402880 on it with the vehicle; then 0x00571920 on this with (point, normal, distance, box); return.
7. Otherwise: the active object is fetched again; when not null, its slot +0x34 with (point, normal,
   this). Then the same two calls as step 6.
8. A copy of the vehicle's position (+0x64) is made by 0x00401190 into the local at E+0x2C. A 16-byte
   delivery-rules record is built by value on the stack by 0x004FA690; then 0x005084A0 (caller cleans up
   ten words) with (14, the position's address, 50.0, 0, 0, 0, the record).
9. When 0x00636610 on the active object (kept in E+0x10) is true, the vehicle's type (+0xC8) is 1, and the
   main character is not null: 0x00491BF0 (caller cleans up) with (2,
   "HandleTonyVehicleToPedCollisionDialogue", the result of 0x004C0CE0 on this character's id).
10. The driver's id, in the normal argument's slot (E+0x8C), starts at 0. When 0x00636650 on the vehicle
    is not null, 0x00637370 on the active object (fetched again) with 0 gives a character; when not null,
    its id.
11. When 0x004019A0 on this is false (not the main character): the AI behaviour is `LookUpHandle` of
    +0xE8; when not null, the position copy is made again into the same local, and 0x00507770 on the
    behaviour with (0x14, its address, 0, 0, 0, 0, 0). The source passes five values.
12. Return when 0x00572C30 on this is true (dead), +0x2E8 is not 0, the byte +0x165 is not 0, or
    0x0056DEE0 on the object at +0x2DC is true.
13. **Damage**: 0x00437550 (float to integer) of the speed times 5.0 (0x00764544). The source's second
    figure for the main character leaves nothing. Then a real call 0x0043B230 with three addresses, whose
    result is not used: the damage, stored in the distance argument's slot; 0 in the box argument's slot;
    200 in the point argument's slot.
14. The car's position is the three words at +0xAC of the active object. A local vector, this character's
    position minus it, is normalised (0x00660640); nothing reads it afterwards. The source's side test
    leaves nothing.
15. The dot product of the velocity with this character's direction (+0x54), summed z, y, x with the
    velocity first. When it is less than 0.0, +0x180 takes 0; otherwise 1.
16. When the engine object is not null, its first three words take the velocity.
17. A damage record at E+0x40 is built by 0x005745C0 with 4 (exception state 0). Its damage word (+0x10)
    takes the damage and its killer word (+0x24) the driver's id.
18. The magnitude (record +0x14), by the speed:
    - at most 5.0: 1, and the damage word is set to 0;
    - otherwise at most 25.0 (0x007495F0): 2;
    - otherwise: 2 for the main character, else 3 (formed from the bool by negate, subtract with borrow,
      add 3).
    The source's animation-scale arithmetic and both clamps leave nothing.
19. When the magnitude is 1 and +0x168 is not 0, skip to step 21.
20. When the vehicle's type is 1 and +0x168 is less than the magnitude (signed): 0x00571A60 on the record
    with 4; the record's +0x2C takes the vehicle's id; 0x00578DB0 on this with the record's address; +0x168
    takes the magnitude.
21. 0x00402380 destroys the record (state −1).

## 3. 0x0057C880: `CDT_EnableCapability`

Three arguments (character, bit number, bool); the caller cleans up. Exception frame with handler
0x007149BD, used only while the static is made.

1. The AI behaviour is 0x00574010 on the first argument (no cast or test of the character). When null,
   return.
2. A function static `int` at 0x00825D48, guard bit 0x1 of 0x00825D4C: 0x004920B0 with
   ("$ECDTRegister_Capability", 0), caller cleans up.
3. The register value is `AIBehavior::GetDecisionTreeRegister` with the static.
4. The mask is 1 shifted left by the bit number. When the bool is true the value takes "or" with the mask,
   otherwise "and" with its complement.
5. `AIBehavior::SetDecisionTreeRegister` with (the static, read again, the value).

## 4. 0x0057CFF0: `GangMember`, reaction to the player's presence

No arguments; returns 0 (none), 1 (provoke) or 3 (attack).

1. The gang heat is 0x00430580 on the object 0x00430570 returns, called with (0x22, 0).
2. Locals: the main character; the behaviour (0x00574010 on this); the response id (0x004FAC30); its
   sense kind (0x004FAD00) and source (0x004FAE30), called in that order.
3. When the source equals the main character's id and the sense kind is 0x12 or 0x15: return 3.
4. Two local vectors: the main character's position minus this character's; and the main character's
   position minus this character's spawn position (the address 0x00442E10 on this returns into a local).
   Each difference is formed x, y, z.
5. When 0x004FECD0 on the behaviour with the main character is less than −3000 (signed): return 0.
6. When the squared length of the first vector (summed z, y, x) is at least the square of +0x438:
   return 0.
7. When the squared length of the second vector (summed z, y, x) is at least the square of (+0x434 minus 1.0): return 0.
   The source's "greatest distance from the spawn" member is expanded as that subtraction.
8. Three bools: this character has a vehicle (0x005755D0); the main character has a vehicle; the main
   character has a weapon (0x00575CE0); and "melee weapon" is the last and 0x00572A70 on the main
   character.
9. When the gang heat is less than 6000 and any of these holds, the attack is suppressed: heat less than
   2000; heat less than 4000 with a melee weapon; no weapon; the main character in a vehicle. Suppressed:
   return 0 when this character is in a vehicle and the main character is not, otherwise 1. Not
   suppressed: return 3.

## 5. 0x0057D2F0: the cop distance score

A file-local function with register arguments: the cop in `eax`, the address of the player's position in
`edi`; two stack bools (player in a car, player moving in a car) that the caller removes. Returns a float.
The source's fifth argument (the car's velocity) is not passed.

1. A local copy of the cop's position. The squared distance to the player is summed z, y, x of (cop minus
   player).
2. "Cop in car" is 0x005755D0 on the cop not null.
3. The cop's car is `LookUpHandle` of +0x190 (the source's find and checked conversion become this).
   Three locals start at 0: the squared distance to the car, and the car's position.
4. When the car is not null, its position is copied. When the cop is in it, go to step 6. Otherwise, when
   0x00636650 on the car is not null and 0x006365F0 on that active object (fetched again) is greater than
   50.0: the squared distance from cop to car, summed z, y, x of (car minus cop); go to step 6.
5. No usable car: when both bools are true, return the squared distance times 100.0; otherwise the
   squared distance.
6. The vector from the car to the player (player minus car); its squared length is kept; the dot with the
   car's direction (+0x54), summed z, y, x, the vector first. "Facing away" is the dot less than 0.0.
7. Cop in the car: facing away gives the square of (square root of the squared distance plus 10.0);
   otherwise the squared distance.
8. Cop beside the car: when both bools are true, the sum of the two square roots (car to player, then cop
   to car), plus 12.0 when facing away or 2.0 otherwise, squared by multiplying by itself; otherwise the
   squared distance.

## 6. 0x0057E010: "is this cop the closest responder"

One argument, the cop; the caller cleans up. Returns a bool.

1. Locals: "player in a car" (0x005755D0 on the main character not null); "moving" false; a zero vector.
2. When in a car: the vehicle is fetched again and its active object taken; when not null, its velocity
   is loaded straight from the address 0x00636EF0 returns (not copied into the local), otherwise the zero
   local. "Moving" is set to true and then back to false unless the squared length is greater than 9.0.
3. A copy of the main character's position.
4. My score: §5 with the cop in `eax`, the copy in `edi`, and the two bools.
5. The set is read through the static script-object pointer at 0x00825D30 (0x004BF5D0 with the word at
   0x00825D34). The count is the 16-bit value at +0x38, sign-extended; elements come from the array at
   +0x30, the index sign-extended from 16 bits.
6. For each element that is not the cop: when its score (§5 again) is less than mine, return false.
7. Return true.

## 7. 0x0057E1E0 and 0x0057E260: controller input, stick idle

No arguments; return a bool. The left stick reads the floats at +0x00 and +0x04 of the input; the right
stick those at +0x08 and +0x0C. The one local is the slot of an entry push; each absolute value is formed
there.

The stick is idle when both of its values are within 0.001 (0x0073CB48) of 0, or both are within 0.001 of
−2.0. In order: test the absolute first value against 0.001; when it is at most 0.001, test the second; when
that is at most 0.001 too, return true. Any other way, the "−2" pair is tested: the absolute value of each
value minus −2.0 (the float at 0x0073C564), each at most 0.001 for true; otherwise false. The material
compares both values with exactly 0.0 and has no "−2" case.

## 8. 0x0057F510: crouch state, set the state

One argument, the new state; the callee removes it. 0x0C bytes of locals (one vector).

1. When the state equals +0x04, return.
2. 0x00572160 on the character (re-evaluate the locomotion type).
3. When the new state is 2: +0x08 is set to 0 and then 0x00572800 on the character.
4. When the engine object (+0x1AC of the character, read once) is not null, 0x00401E60 on it with a
   vector passed by value and a number: for the state 0, the vector (0, 0, 0) and 0, where the third zero
   is the state register itself; otherwise (0, 0, the float at 0x007CF784) and 1. The float is a writable
   data static holding −0.2, with no guard.
5. +0x04 takes the new state.

## 9. 0x0057F650: crouch state, the player character's update

One argument, the flow-time record; the callee removes it. The intention is kept in a register.

1. When any of these is true, set the state to none, expanded in place: 0x00572E00 on the character;
   0x005865E0 (no arguments); 0x005725B0 on the character; 0x00575670 on the character with 5 and button
   0x0B down. The expansion: only when +0x04 is not 0, 0x00572160, then (when the engine object is not
   null) 0x00401E60 with the zero vector by value and 0, then +0x04 set to 0. There is no state-2 test.
2. A jump on +0x04:
   - **0**: when 0x0057A770 on the character is true, button 0x1E is down, and 0x00572A70 on the character
     is false: the new state is 2. Otherwise, when the 16-bit button state at +0x08 of the intention is 1:
     the wall cover is 0x0056C6E0; when 0x005724D0 on the character is true, the wall cover is not null,
     and 0x0056B9D0 on it is false: the new state is 1.
   - **1**: when the button state at +0x08 is 1: 0. Otherwise, when 0x0057A870 on the character is true,
     button 0x1E is down, and 0x005724D0 is false: 2. Otherwise, when button 0x1E is down: 0.
   - **2**: +0x08 takes itself plus the flow time's milliseconds (+0x04 of the record); the static at
     0x00825E58 takes the game time; when +0x08 is greater than the word at 0x007CF78C (500, unsigned):
     when 0x0057A770 is false, or button 0x1E is not down, the new state is 0.
   - any other value: the state stays.
3. §8 with the new state. The game has separate calls of §8 for the cases that end in 0 and in 2.

## 10. 0x0057F910: gun-up state, set the flag

One argument, a bool; the callee removes it. Exception frame with handler 0x00714DEA, for the two names.

1. When the bool equals +0x04, store it and return.
2. True: the name made once from "GunsUp" (static at 0x00825E64, guard bit 0x1 of 0x00825E68, stub
   0x0072D550); request that locomotion type; when it fails, +0x04 takes false, otherwise true.
3. False: the name made once from "GunsDown" (0x00825E60, bit 0x2, stub 0x0072D540); request it; when it
   fails, +0x04 takes true, otherwise false.

## 11. 0x0057FA20: gun-up state, the main character's update

No arguments. Exception frame with handler 0x00714E34, for four names. Locals: the intention, the
"allowed" byte, the "is up" byte.

1. "Allowed" is true; false when 0x00572E00 on the character is true.
2. When 0x005865E0 is false and 0x00575670 on the character with 5 is true:
   - the character animation is +0x178 of the engine object; three names are made once, in this order:
     "GunsReadyOneWay" (0x00825E78, bit 0x1 of 0x00825E7C, stub 0x0072D530), "GunsReadyFourWays"
     (0x00825E74, bit 0x2, stub 0x0072D520), "GunsDown" (0x00825E70, bit 0x4, stub 0x0072D510);
   - when 0x00572DE0 on the character is true and `CharacterObject::CanShootPeds` is false: when the
     animation's locomotion type (0x00668380 on +0x14C of the animation) is not "GunsDown", request it;
   - otherwise, when button 0x0B is down: when 0x005778D0 on the character is true and the type is not
     "GunsReadyFourWays", request that; otherwise, when 0x005778D0 (called again) is false and the type is
     not "GunsReadyOneWay", request that;
   - otherwise, when +0x04 is true: the name made once from "GunsUp" (0x00825E6C, bit 0x8, stub
     0x0072D500); request it when the type is not it. When +0x04 is false: the same with "GunsDown".
3. "Allowed" becomes false when: 0x00572A70 is true and button 0x1E is down; 0x00572880 is true and
   0x00575CE0 is null; 0x0058BEB0 on the object at +0x2AC of the character is true; 0x00572DE0 is true.
4. When 0x0056B930 on the wall cover (0x0056C6E0) is true, or "allowed" is false: the timer static at
   0x00825E5C is set to 0. Otherwise, the timer takes the game time when any of these holds:
   - 0x00572690 true (crouching): with 0x005726A0 true, button 0x0B down; otherwise button 0x0F, button
     0x11, 0x00572CA0 or 0x00572CB0;
   - not crouching: `CharacterObject::IsSniping`; 0x005865E0; 0x0056B9F0 on the wall cover; with
     0x00572A70 true, 0x0057A770 or the two fire tests; otherwise 0x0057A770, 0x0057A820, or the two fire
     tests.
5. "Is up" starts false and becomes true when:
   - `CharacterObject::IsCharacterInCar`: the timer plus 1000 is greater than the game time (unsigned);
   - otherwise, 0x00572A70 and the timer plus 1000 greater;
   - otherwise, 0x005726A0 and the timer plus 500 greater;
   - otherwise, the timer plus 500 greater.
6. §10 with "is up", then 0x00570AA0 on the intention with it (the byte is loaded as a word once).

## 12. `InventoryType` and `InventoryBox`

### 12.1 0x0057FF50: rebuild the type bit field

No arguments. Locals: the text pointer, the length, and a 12-byte buffer.

1. +0x48 is set to 0 (after the first call's arguments are pushed). The first word of +0x40 is read.
2. While the word's length is not 0: the copy length is the length plus 1, and when that is greater than
   12 (unsigned), 12; 0x006DF640 (buffer, text, length), caller cleans up; the C library's text-to-integer
   (the import at 0x0072F1F0, kept in a register) gives the number; +0x48 takes "or" with 1 shifted left by
   it. The pointer moves past the word and past one more character when that is not the end. The next word
   is read; when its length is 0, stop; the pointer moves past it the same way; the next word is read for
   the loop test.

### 12.2 0x00580070: find the slot that holds a type

One argument, the type; the callee removes it. The mask (1 shifted by the type) is formed once.

For each index from 0 while less than +0x40 (signed): the index as text (a 12-byte local), the key from
that text and the prefix key at 0x00825E94, the child by key; when its +0x48 has the mask bit, return it.
Return null after the loop. The source's checked conversion and the null test of the child leave nothing.

### 12.3 0x005800D0: add a count of a named item

Three arguments (type, name, count); the callee removes them. 0x40 bytes of locals.

1. The slot is §12.2 with the type. The item is the child of the slot by the key from the name and the
   prefix key at 0x00825E90.
2. Found: its +0x30 takes itself plus the count; return.
3. Not found: a 64-byte buffer starts with the eight characters and terminator copied from 0x00748484
   ("INV_OBJ_"), and the rest is zeroed in place; 0x006DEA00 (buffer, name, 0x40), caller cleans up.
   `AllocateInHeap` with (0x3C, 9); when not null, `InventoryObject::InventoryObject` with (buffer, 9).
   Its slot +0x1C; then +0x34 takes 0x004990F0 with (name, 0); +0x38 the type; +0x30 the count; the
   slot's own slot +0x74 with the item. The allocation result is not tested before the slot call.

### 12.4 0x005801D0: greatest count of a type

One argument, the type; the callee removes it. Returns an `int`.

1. The slot (§12.2); when null, return 0.
2. The type as text; its length is counted in place.
3. Walk the slot's type text by words (§12.1's reader). For each word: when its length equals the type
   text's and the C library's bounded compare (the import at 0x0072F1F8) gives 0, the next word is the
   count: when its length is 0, return 0; otherwise copy at most 12 bytes as in §12.1 and return its
   integer. Otherwise skip the next word; when it is empty, return 0.
4. Return 0 when the words run out.

## 13. `InventoryOwner`

The script inventory is `LookUpHandle` of +0xA8, expanded in place each time; the source's checked
conversion leaves nothing. "Fill in the result" is a member at 0x00580420 with (result address, bool,
name, count); in several places it is expanded in place instead: when the address is not null, its byte 0
takes the bool, +0x04 the name and +0x08 the count (the store order varies by place).

### 13.1 0x00580470: count of a named item

One argument, the name. When the inventory is null, return 0. The item is the child by the key from the
name and the prefix key at 0x00825EA8; null gives 0; otherwise its +0x30.

### 13.2 0x005804C0: add to the inventory

Four arguments (name, count, result address, "only checking"); the callee removes 0x10 bytes.

1. When the inventory is null or the count is 0: the result filled in place with false, the name and the
   count; return.
2. The data block is `FindObject` with (name, 0). Its type is text-to-integer of 0x00444130 on it with
   (the key at 0x00825E9C, 0); its weight the same with the key at 0x00825EA0 (kept in the frame's lowest
   word). The source's third field read leaves nothing.
3. The greatest weight is 0x005801B0 on the inventory with the type; when 0, fill in place (false) and
   return.
4. The current count (0x00580350) and the greatest count (§12.4). When equal, fill in place and return.
5. The amount is the count, unless (current plus count) is greater than the greatest and the greatest is
   at least 0: then greatest minus current.
6. The current weight is 0x005803A0. When the greatest weight is at least 0 and (amount times weight plus
   current weight) is greater than it: the difference (greatest weight minus current weight) is stored as
   an integer in a local, loaded as an integer, divided by the weight (integer divide on the float stack),
   floored by 0x0040A680 and truncated by 0x00437550; when the amount is greater, it takes that.
7. When the amount is 0: the member 0x00580420 with (result, false, name, count), a real call; return.
8. When "only checking" is false, §12.3 on the inventory with (type, name, amount). Then 0x00580420 with
   (result, true, name, count minus amount).

### 13.3 0x00580650: remove from the inventory

Three arguments (name, count, result address); the callee removes them.

1. Inventory null or count 0: fill in place with false; return. The source's checks of the data block
   leave nothing.
2. The item by key (prefix key at 0x00825EA8). When null or its count is 0: fill in place with false.
3. When the count is at least the item's count (signed): `ScriptObject::Delete` on the item, then
   0x00580420 with (result, true, name, the item's count).
4. Otherwise: the item's count takes itself minus the count, then 0x00580420 with (result, true, name,
   count).

## 14. Pilot state

The vehicle is `LookUpHandle` of +0x90 each time it is needed. **The seat locator name**, expanded in
place: the byte at 0x007CF8C8 (the fifth character of the writable text "Seat0" at 0x007CF8C4) takes '0'
plus the seat index (+0x10), and the key is 0x006DC190 with (that text, 0). The vehicle engine is 0x00636740
on the vehicle; 0x004D2560 on the engine with (key, the address of the zero vector at 0x00831664, the address
of the vector at 0x007CF8B8, the address of a matrix) gives the transform at the locator.

### 14.1 0x00580FF0: target angle to a weight

One argument, the angle; the callee removes it. Returns a float. The one local, the slot of an entry push,
holds the start angle, first π.

1. When the vehicle's type (+0xC8) is 1: by the seat index, 0 gives 2.5, 1 or 2 gives 2.0, any other 3.1.
   When it is 2: seat 0 gives 2.6, seat 2 gives 2.0, any other 3.1.
2. 0x0040B330 (caller cleans up) with (minus the start, 2π (0x007495B8) minus the start, the angle) wraps
   the angle; the start is added; the result is multiplied by 0.159155 (0x00747058).

### 14.2 0x00581110: finish getting out of the vehicle

One argument, a bool; the callee removes it.

1. When the vehicle or the character (+0x8C) is null, return (leaving +0x8B alone).
2. 0x0057A650 on the character with 0.
3. The engine object's +0x90 to +0x98 are copied to its +0x1A4 to +0x1AC (expanded in place); then
   0x00403070 on it with the address of +0x48.
4. The vehicle's slot +0x110 with (character, seat index is 0).
5. When the bool is true: when 0x004444E0 on the vehicle with 0x15 is true, 0x00492520 (caller cleans up)
   with (vehicle, 2, "ExitVehicleCallback", 0x004C0CE0 of the character's id); 0x005774C0 on the character
   with 0; when 0x005750D0 on the character is true, 0x0056F830 with the character (caller cleans up).
6. +0x8B is set to false.

### 14.3 0x00581B00: make a splash

No arguments. 0x28 bytes of locals.

1. When the character is null, return.
2. The ocean is +0xB0 of the object the static pointer at 0x0082FF08 gives (0x004BF5D0 with the word at
   0x0082FF0C). The effects object is 0x005E8350.
3. A local copy of the engine object's +0x90; its y takes 0x00689710 on the ocean with (x, z, 16).
4. Two local vectors, (0, 1, 0) and (0, −1, 0), are written after the pushes; 0x005E8010 on the effects
   object with (0x11, 5, the position's address, the address of (0, −1, 0), the address of (0, 1, 0)).
5. "Is main" is the character compared with the main character in place. A layer name is built from
   "dive_splash" (0x004182B0) in the slot just below the position; 0x004A3590 (caller cleans up) with
   (layer name, position, is main).

### 14.4 0x00581CB0: find a clear direction out of a boat

One argument, the address of the result vector; the callee removes it. Returns a bool. 0x94 bytes of
locals: the locator matrix, the heading, the ray direction, the ray position and the ray result are
separate.

1. The engine (as above); its +0x568 is the ocean, its +0x20 the collidable.
2. The transform at the seat locator into the matrix.
3. The heading is the cross product of the matrix's first row with (0, 1, 0), formed with real
   multiplies by 0.0 (0x0072F994) and the multiplies by 1.0 folded: x is (row y times 0) minus row z; y is
   (row z times 0) minus (row x times 0); z is row x minus (row y times 0).
4. For each of the six floats at 0x00749598 (1.5707, 4.7123, 0.7853, 3.9269, 2.3561, 5.4977), in that
   order:
   1. `math::Matrix::FillRotateY` on the matrix with the angle;
   2. 0x00660750 on the ray direction with (the heading's address, the matrix's address); 0x00660640
      normalises it; each component is multiplied by 7.5 (0x00749594);
   3. the ray position is the matrix's fourth row plus the direction; its y takes the ocean's height
      (0x00689710 with x, z, 16);
   4. the direction becomes the ray position minus the fourth row;
   5. 0x00420830 with (collidable, 0); 0x00424050 with (the fourth row's address, the ray position's
      address, the result's address, the 64-bit mask from 0x00825EB0, 0, 0, 0, 0, 1); "clear" is that
      result being false; 0x00420830 with (collidable, 1). The caller removes all fourteen words at once.
   6. When clear: the result vector takes the direction and is normalised; return true.
5. Return false.

### 14.5 0x00581EA0: add the rocking force

One argument, the flow-time record; the callee removes it.

1. +0x44 takes itself minus the record's float at +0x08 (stored before the test). When it is at most 0.0,
   return.
2. The engine and the transform at the seat locator, as above.
3. A local force vector: y takes +0x40, then x and z take 0. 0x006C8330 on the engine's +0x28 with (the
   force's address, the address of the matrix's fourth row).

## 15. Found and not yet written

The material has each of these in the files named above; they still need their sections:

- 0x0057B2A0, the bullet-hit handler: `CharacterObject`'s source, the function with the skilled-shot
  script calls (nine `MgACTION_SKILLED_SHOT(` format strings in the game).
- The pilot state's 0x00580750 (helicopter update, using the names behind 0x007CF7EC and 0x007CF7F0),
  0x00580C70 (reset), 0x00581210 (enter a seat), 0x00581F40 (choose the get-in animation, names behind
  0x007CF850 to 0x007CF86C), 0x00582160 (boat step), 0x00582360 (start driving), 0x005824A0 (target
  weight; it calls §14.1), 0x00582530 and 0x00582670 (the reverse and forward sub-state handlers, entered
  through a table, so they have no direct callers).

## 16. What to check first when building

- §5 takes register arguments (`eax`, `edi`): it must be a file-local static helper.
- §2 keeps the speed in its first argument's slot and the clamp's three values in three other argument
  slots; the clamp is a real call whose result is dropped.
- §7: the game's idle test has a tolerance and a second "−2" case the material lacks.
- §9 and §11: "set to none", "the stick is idle", "is reloading" and the wall-cover tests are members
  expanded in place or called on member objects; the name statics differ between §10 and §11.
- §13: the "fill in the result" member is expanded at the early exits and called at the late ones.
- §14: the seat locator name is expanded in place and writes into a writable static text.
