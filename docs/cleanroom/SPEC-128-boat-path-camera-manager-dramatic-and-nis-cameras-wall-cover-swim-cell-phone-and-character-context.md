# SPEC-128: the boat path, the camera manager's object control, the dramatic and NIS cameras, wall cover, swimming, the cell phone and the character context: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the water, camera and character
sources and headers). Every step was then read again in the PC 1.00.2 game at the addresses given and says
what the game does. No code was compiled for this page; nothing here is confirmed by a match. Where the game
and the material part ways, the page gives the game.

Related pages: [SPEC-021](SPEC-021-character-camera-stateprop.md), SPEC-024, SPEC-110 (the player state
objects), SPEC-117 (water).

## The list

Verdicts: **S** the material has the function (the page says which file area), **N** not in the material,
**R** already written on another page.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x0055D2A0 | 1,436 | the boat path (water source; no type information) | steer a path round a shore boundary | S, not yet written |
| 2 | 0x0055D840 | 393 | the boat path | go on with a path that already has two nodes | S |
| 3 | 0x0055D9D0 | 181 | the boat path | update the path to a target | S |
| 4 | 0x0055F7D0 | 470 | `CameraManager` | the default collision targets | S |
| 5 | 0x00560350 | 1,637 | `CameraManager` | hand camera control to an object | S |
| 6 | 0x00561320 | 184 | `CameraObject` (static) | choose the transition between two cameras | S |
| 7 | 0x00561D40 | 128 | camera helper (a plain function, used by pointer) | camera ray hit callback | S |
| 8 | 0x00563BF0 | 311 | `GenericCharacterCamera` | request a weapon rattle | S |
| 9 | 0x00562930 | 294 | `DramaticCamera` | sample a camera animation's path | S |
| 10 | 0x00562AC0 | 1,263 | `DramaticCamera` | choose a camera animation | S |
| 11 | 0x005688B0 | 86 | `NISCamera` | is it finished | S |
| 12 | 0x00568B30 | 408 | `NISCamera` | set the animation from an animation pointer | S |
| 13 | 0x00568DE0 | 738 | `NISCamera` | frame two positions | S |
| 14 | 0x005690D0 | 71 | `NISCamera` camera-data record | clear | S |
| 15 | 0x00569190 | 356 | `NISCamera` reference point | update | S |
| 16 | 0x005694C0 | 92 | `NISCamera` | extend | S |
| 17 | 0x0056A010 | 709 | `NISCamera` | start | S |
| 18 | 0x0056A2E0 | 89 | `NISCamera` | set the animation by name from an inventory | S |
| 19 | 0x0056A580 | 78 | script function for `CameraManager` | request object control (console entry) | S |
| 20 | 0x0056C220 | 254 | `WallCover` | the east direction along the wall | S |
| 21 | 0x0056C900 | 106 | `ActionState` | may the player fire | S |
| 22 | 0x0056CD20 | 512 | `WallCover` | motion and speed in cover | S |
| 23 | 0x0056E270 | 213 | `Swim` (static) | find a dock exit point | S |
| 24 | 0x0056E750 | 591 | `Swim` | start swimming | S |
| 25 | 0x0056F4A0 | 278 | `CellPhoneState` | request a ring | S |
| 26 | 0x0056F9E0 | 105 | `CharacterContext` | set an on-foot context | S |
| 26 | 0x0056FA50 | 107 | `CharacterContext` | set a mounted-weapon context | S |
| 26 | 0x0056FAC0 | 159 | `CharacterContext` | set a vehicle context | S |
| 27 | 0x0056FBC0 | 287 | `CharacterContext` | enter the vehicle | S |
| 28 | 0x0056FCE0 | 179 | `CharacterContext` (static) | swim-to-dock fade callback | S |
| 29 | 0x00570010 | 210 | `CharacterContext` (static) | make a character leave its vehicle | S |
| 30 | 0x00570250 | 199 | `CharacterContext` | remember the nearest boat | S |
| 31 | 0x00570320 | 423 | `CharacterContext` | update the script context properties | S |
| 32 | 0x005704D0 | 200 | `CharacterContext` | update the prompt message | S |

Counts: 33 S written, 1 S not yet written, 0 N, 0 R.

## 0. Things many of these use

- **The player** is the `CharacterObject` whose pointer is at 0x00825A78: direction +0x54, position +0x64.
  0x005755D0 on it gives its vehicle or null; 0x00572880 is "is in a vehicle"; 0x00572E30 "is swimming";
  0x00575CE0 its weapon or null; the weapon toggle is 0x0058E060 on the part at +0x2AC.
- **Handles**: 0x004BF5B0 assigns an object to a handle field (a pointer or null as its one argument), and
  0x004BF5D0 looks a handle up (pushing its key word). A handle pair of words at A and A+4 is looked up by
  pushing the word at A+4 and calling with A as `this`.
- **`dynamic_cast`** is 0x007027CC with (object, 0, source type, target type, 0), cleaned by the caller.
- **The random generator** (used in §8 and §10) is the pair of 16-bit words at 0x00831660. One step: the
  first word becomes 0x9069 times its old value plus its old high carry half, and the second the same with
  0x4650; the result is the first word shifted up 16 plus the low half of the second. A float in [0, 1) takes
  that result's low 23 bits, sets the exponent of 1.0 (0x3F800000) and subtracts 1.0.
- **Float compares** use the usual x87 shapes: "test ah, 0x41 / jne" skips when the left side is at most the
  right; "test ah, 5 / jp" is taken when the left is at least the right.
- **0x00660640** normalises a three-float vector in place; **0x006605D0** does it safely (`this` the
  vector, the length left on the FPU); **0x004E8C80** does it safely for two floats.
- The float 0.0 at 0x0072F994 and 1.0 at 0x00763FFC are used by several sections; the degree-to-radian
  factor 0.0174533 is at 0x0072F3C8.

## 1. 0x0055D2A0: the boat path, steer round a shore boundary — not yet written

Called from 0x0055C4A0. What was read before stopping: it calls 0x0055AEC0 (closest boundary point, with
1000.0 pushed first) and 0x0055AA50 (inside test); the boundary's point count is at +0x18 of the boundary
and its points (two floats each) at +0x14; the path's node count is the byte at +0xA0 and is compared with
20. The index walks forwards and backwards round the boundary with wrap-round, and a two-dimensional cross
product times the float of the turn direction is compared with zero. The rest is not yet read closely enough
to write.

## 2. 0x0055D840: the boat path, carry on towards a target

Layout used (the boat path): node array at +0x00, 20 entries of two floats; the byte at +0xA1 is the first
node's slot and the byte at +0xA0 the node count. The global int at 0x00825100 is a test flag.

Arguments: a target (address of two floats), an optional target direction (pointer), the maximum turn rate
(float), a bool for shallow water. Callee clean-up of 0x10. Called only from §3.

1. 0x0055B5D0 (update the parameters) with the turn rate.
2. "Node −1" is worked out in place: index = first slot + count − 1. When it is below zero it is raised by a
   multiple of 20 (the unsigned divide-by-20 idiom with 0xCCCCCCCD); when it is then at least 20 it is
   lowered by 20 times its quotient. Its two floats are copied into a local position.
3. "Node −2" the same way with − 2, then node −1 is worked out a second time (three copies of the index
   code in all).
4. A local direction is node −1 minus node −2 (the y part is subtracted before the x part). It is
   normalised in place: the length is the square root of x·x + y·y, 1.0 (0x00763FFC) is divided by it, and
   both parts are multiplied by that. The inverse is parked in the turn-rate argument's slot.
5. The test flag at 0x00825100 is set to 0; a local velocity is (0, 0).
6. A local "to target" is the target minus the position (x, then y); 0x004E8C80 normalises it and its result
   (the distance) is parked in the same argument slot.
7. 0x0055CE50 (the path helper) with nine arguments: the position, the direction, the velocity, the target,
   the "to target" vector, the distance (by value), the target again, the target direction pointer and the
   shallow-water bool. Its bool is returned; this is a call, not a tail jump.

## 3. 0x0055D9D0: the boat path, update the path to a target

Arguments (seven, callee clean-up of 0x1C): the position, the direction, the velocity, the target (each the
address of two floats), the target direction pointer, the turn rate (float) and the shallow-water bool.
Called from 0x005487D0 (`BoatAIBehaviour`).

1. 0x0055BEB0 (prepare for a change).
2. When the node count byte at +0xA0 is below 2:
   - 0x0055B5D0 with the turn rate;
   - when the count is 0, 0x0055BBB0 (add a node) with the position;
   - 0x00825100 = 0;
   - a local "to target" is the target minus the position, normalised by 0x004E8C80, the distance kept;
   - 0x0055CE50 with (position, direction, velocity, target, "to target", distance, target, target
     direction pointer, bool), and its result is returned.
3. Otherwise the four arguments target, target direction, turn rate and bool are passed on to §2 and its
   result returned.

## 4. 0x0055F7D0: `CameraManager`, the default collision targets

Layout used (`CameraManager`): +0x30 the blend camera; +0xB0 the current camera object; +0xB8 and +0xBC
handles (action map, control object); +0xC0 the vehicle handle; +0xC4 the first of the per-state camera
pointers (four bytes each); +0xE8 the control state; +0xF4 and +0xF8 the low and high target heights;
+0xFD and +0xFE bytes; +0xB4 a float (the transition time).

One argument, the address of an array of two vectors; callee clean-up of 4. Returns an int count.

1. No player: return 0.
2. A local "lower" is the player's position with the height at +0xF4 added to y.
3. The camera at +0xB0: its virtual slot at +0x40 gives a matrix; the fourth row (+0x30) is copied into a
   local camera position.
4. A local "to target" is lower minus the camera position. A local "away" is that vector with y set to 0 and
   normalised safely (0x006605D0); the returned length is thrown away.
5. The extra height is the float at +0xF8 minus the one at +0xF4.
6. "To target" is normalised safely too. The cosine is the square root of (1.0 − y·y), with 1.0 from
   0x00763FFC; the sine is the y part itself.
7. Half the extra height is taken (0.5 at 0x007644EC). A local "upper" is lower plus (half·0.0, half,
   half·0.0) — the game really multiplies by 0.0 (0x0072F994) for the x and z parts. Upper shares its stack
   slot with the camera position.
8. Three products of the sine and "away": x is away.x·sine, y is sine·away.y, z is away.z·sine. The vector
   (cosine·0.0 − the x product, cosine − the y product, cosine·0.0 − the z product) is scaled by the half
   height and added to upper.
9. Array entry 0 takes upper, entry 1 takes lower; return 2.

## 5. 0x00560350: `CameraManager`, hand camera control to an object

Two arguments: the object (may be null) and a bool "go back to the previous camera"; callee clean-up of 8.
The private "go to a control state" is written out in place three times (state 0 for characters, 5 for
wheeled vehicles, 6 for boats).

1. When the object is null, the control handle (+0xBC) looks up to nothing and the state at +0xE8 is 7, the
   object becomes the player (0x00825A78); then, when 0x005755D0 on the player gives a vehicle (it is called
   twice), the object becomes that vehicle.
2. When the control handle looks up to the object already, return.
3. 0x004BF5B0 puts the object into the handle at +0xBC.
4. Casts in turn: `CharacterObject`, then `WheeledVehicleObject`, then `BoatObject`; none of them: return.
5. Each copy of the state change, for its target state n:
   - when +0xE8 already equals n, return;
   - the new camera is the pointer for that state (+0xC4 for state 0, +0xD8 for 5, +0xDC for 6);
   - a "changed" flag is computed only when the current state lies in 0 to 8, and is kept in the object
     argument's slot in the character copy;
   - the vehicle handle at +0xC0 is cleared with 0x004BF5B0(null);
   - in the two vehicle copies: when there is a control object, 0x00516360 with (its id, 0) and then the
     assignment 0x0055F0E0;
   - in the character copy, when the current state is 5 or 6: a local two-vector array is built by
     0x00401A90 (array, 0xC, 2, 0x0046D130); §4 fills it; the camera's fourth row is read as in §4;
     0x00561C20 (the line test) gets the second target by value, the camera position by value, false and
     the addresses of a distance, a position and a normal, and the caller removes 0x28 bytes; a hit means
     "cut, do not blend".
6. When changed: a current state of 7 calls 0x004F65B0 with 7, a state of 8 calls it with 6.
7. When going back to the previous camera: the new camera's virtual slots +0x74 (with the previous camera's
   +0x64 value) and +0x78 (with its +0x54 value) are called, then 0x00561710 on the previous camera gives
   the field of view and 0x005616B0 sets it on the new one. Otherwise the float at +0xB4 is set to 1e12
   (0x5368D4A5).
8. When the byte +0xFE is set: 0x0055DBC0 on the blend camera (+0x30) and +0xFE = false. Otherwise, when
   no cut was asked for: §6 picks the transition for (previous, new); when the result's type (+4) is 1,
   0x0055DE10 with (previous, 0, new) and +0xFE = true.
9. +0xE8 takes the state; +0xFD = false.
10. The action map handle (+0xB8) is looked up and passed to the state camera's virtual slot +0x94 (taking
    the action map's +0x10 field). The snap id is the control object's +0x10 or 0 and goes to slot +0x9C;
    then slot +0xA0.
11. When the control object casts to `CharacterObject` and 0x0055F080 (character mode) is true, 0x00575070
    with the looked-up action map.
12. When changed: a local time record from 0x00437770 (0, 1.0) and this object's own virtual slots +0x20
    and +0x24 with its address.

## 6. 0x00561320: `CameraObject`, choose a transition (static)

Two camera arguments; the caller cleans up. A priority from the type int at +0x80 is worked out in place
twice (tables at 0x005613B0 and 0x005613C4): type 1 gives 1, types 2 and 3 give 2, types 4 and 5 give 3,
anything else −1.

- First priority above the second: return the first camera's +0x9C.
- First below second: return the second camera's +0x8C.
- Equal: when the first camera's int at +0xA0 is greater (signed) than its int at +0x90, return its +0x9C,
  else the second's +0x8C.

## 7. 0x00561D40: the camera's ray hit callback

One argument, the hit record; returns a bool, always false in effect. It is only reached through a pointer.

1. The volume (hit +8) has the word 5: return false.
2. The object (hit +4) is null, or its collision part (+0x58) is null: return false.
3. 0x00420730 on the part's +0x10 gives a 64-bit type mask.
4. When it shares a bit with the prop mask (the pair at 0x00825208 / 0x0082520C): push the hit, call
   0x0042A180 (the fade manager) and 0x004B0610 (fade a prop); return false.
5. Else when it shares a bit with the vehicle mask (0x00825210 / 0x00825214): the engine object is the
   part's +0x14, 0x004D1690 gives the vehicle and 0x00636670 asks it to fade; return false.

## 8. 0x00563BF0: `GenericCharacterCamera`, request a weapon rattle

One bool argument "single shot"; callee clean-up of 4.

1. The character from the handle at +0x28C; its weapon from 0x00575CE0 (called twice).
2. +0x214 = the result of 0x0060D770 times 0.001 (0x0073CB48).
3. When single shot: the squared length of the rattle vector at +0x218 (x, y, z added in that order) above
   0.01 (a plain data float at 0x007CE7A0, no guard) sets +0x214 back to 0.
4. +0x210 = a ranged random float (0x0042B070 on the generator) between the results of 0x0060D790 and
   0x0060D7A0.
5. +0x20C = a ranged random float where the game calls 0x0060D7B0 for both ends.
6. One random integer, written out in place as two generator steps; when it is above zero, +0x20C is
   negated.

## 9. 0x00562930: `DramaticCamera`, sample the path

Two arguments: the address of an array of vectors and the most samples; callee clean-up of 8. Returns the
count, or −1.

1. No animation controller (+0x100): return −1.
2. The frame count is the controller's virtual slot +0x34 (a float). The most-samples value minus one is
   kept in that argument's slot and turned to float.
3. For i from 0 while below the most: frame = float(i) times the frame count divided by that float; slot
   +0x38 sets the frame and slot +0x24 updates; the position is read from the vector camera (+0x104) at
   +0xDC.
4. The sample is kept when i is 0; otherwise when 0x00660770 (near test) against the last kept one with
   1e-5 (0x3727C5AC) is false and either i is the last or 0x00660770 with 0.1 is false. A kept sample is
   stored and becomes the last; the count goes up.

## 10. 0x00562AC0: `DramaticCamera`, choose an animation

Four arguments: a character matrix, the "no camera" weight, the character position, the address of a
"mirrored" bool; callee clean-up of 0x10. Called from 0x00562FB0. Exception frame 0x00713ECC.

Layout used: +0xAC the animation count; +0xB0 the records, 0x10 bytes each (+0 animation, +4 a Y rotation
in degrees, +8 weight, +0xC "normal allowed" byte, +0xD "mirror allowed" byte); +0x100 controller; +0x104
the vector camera.

1. A new controller: 0xB0 bytes from 0x006E97D0, constructor 0x0069EB50 (frame state 0); it is assigned with
   a reference count (new gets slot 0, the old one slot +4) into +0x100. A new vector camera: 0x100 bytes,
   constructor 0x006754C0 (state 1), into +0x104. Either null: return −1.
2. 0x0069ED30 gives the controller the camera. A local array of eight vectors is built with 0x00401A90.
   A local two-by-N byte table marks valid choices.
3. For each record: slot +0x68 with (animation, 0, 0); §9 with (array, 8); none: next.
4. A rotation that is not 0.0: a local matrix is made identity (0x006608C0). A rotation of exactly 180
   (0x00746B3C) or −180 (0x00747178) stores −1.0 at row 2 column 2 and then row 0 column 0; any other
   calls 0x006609D0 with degrees times 0.0174533. 0x006612C0 turns the samples in place.
5. Normal choice when allowed: for each sample, a copy is moved by the character matrix (0x006610F0) and
   0x00561C20 tests the line from the character position to it (both by value, true, three out
   addresses); a hit ends the test. All clear marks the choice valid and counts it.
6. Mirrored choice when allowed: the same with each sample's x negated first.
7. No valid choice: −1. The total weight of valid ones, plus the no-camera weight when it is above 0.0;
   a total of exactly 0.0 gives −1.
8. A pick is a random float (written out in place as in §0) times the total. For each choice the weight is
   taken off; when the pick is at most 0.0 the mirrored bool is set (0 or 1) and the index is returned.
   Falling off the end: −1.

## 11. 0x005688B0: `NISCamera`, is it finished

The mode at +0xAC: 1 — the elapsed time (+0x210) is at least 1.0; 2 — elapsed at least the duration
(+0x20C); 3 — when there is a controller (+0x204), a tail jump to its virtual slot +0x60, else true; any
other mode: true.

## 12. 0x00568B30: `NISCamera`, set the animation (pointer)

One argument; callee clean-up of 4; exception frame 0x00713F2B.

1. Null: false.
2. The animation gets a reference, the old one at +0x200 is released and the new one stored.
3. A controller: 0xB0 bytes from 0x006E97E0 (with the second argument 10; no frame state), constructor
   0x0069EB50, assigned into +0x204. A vector camera (0x100 bytes, frame state 0) into +0x208.
4. Any of the three null: all three are released and cleared; false.
5. Controller slot +0x68 (animation, 0, 0); 0x0069ED30 with the camera; slot +0x48 with 2; slot +0x50 with
   1; the matrix at +0x214 is made identity; the mask at +0xB4 gets 0x40; true.

## 13. 0x00568DE0: `NISCamera`, frame two positions

Eight arguments: first position, second position, camera distance, horizontal angle (degrees), rise angle
(degrees), camera position out, target out, field of view out; callee clean-up of 0x20. Called from
0x00569E80.

1. The difference first minus second is taken (x kept in a local, y and z on the stack). Its length, the
   square root of z·z + y·y + x·x, is kept in the first argument's slot.
2. The absolute horizontal angle (by masking with 0x7FFFFFFF) is kept in the second argument's slot; 90.0
   (0x00746120) is taken off and the result masked again.
3. When that is at most 0.05 (0x0073C524): the target distance is half the length.
4. Otherwise: c is the cosine of the angle in radians; the root is the square root of c·c·l·l + d·d (l the
   length, d the camera distance). With two c as divisor, A is (l·c + d − root) over it and B is
   (l·c + root + d) over it. A above 0.0 and below l is used, else B.
5. The difference from step 1 (not worked out again) is normalised (0x00660640). The target out is it
   times the target distance plus the second position, x then y then z.
6. The first position minus the target goes to 0x00561FF0 (the horizontal angle of a vector); the
   horizontal angle in radians is added to it. 0x00561900 takes the address of three floats (distance,
   that heading, the rise in radians) and an out vector. The caller removes 0xC bytes for both calls.
7. The camera position out is that offset plus the target.
8. Three directions from the camera are normalised in turn: to the target, to the first position, to the
   second. Only the first position's cosine is worked out (z·z term first, then y, then x); it is kept in
   the camera-distance slot. The second dot product is not made.
9. The field of view is the arc cosine (0x00702974) times 229.183 (0x007473F0: radians to degrees and the
   factor four folded together); it is written out, then: below 10.0 (0x00763E28) becomes 10.0; else at most
   120.0 (0x0072F9B8) stays; else 120.0. Return true.

## 14. 0x005690D0: `NISCamera` camera-data record, clear

Layout used (the record, 0x98 bytes): two reference points of 0x28 bytes (camera at +0, target at +0x28),
the field of view at +0x50, an "attached" byte at +0x54, a matrix at +0x58. A reference point: +0 a dynamic
byte, +4 an object id, +8 a joint (−1 for none), +0xC the orientation kind, +0x10 an offset, +0x1C the
position.

Stores in the game's order: byte +0 = 0, +4 = 0, +0xC = 0, +8 = −1, +0x18, +0x14, +0x10 = 0, +0x24, +0x20,
+0x1C = 0; then the second point: byte +0x28, +0x2C = 0, +0x30 = −1, +0x34 = 0, +0x40, +0x3C, +0x38 = 0,
+0x4C, +0x48, +0x44 = 0; +0x50 = 0; byte +0x54 = 0.

## 15. 0x00569190: `NISCamera` reference point, update

Two arguments: a matrix pointer (may be null) and a bool "first time"; callee clean-up of 8. Called three
times from 0x005696B0.

1. No object id (+4): return. Not dynamic and not first time: return.
2. 0x00443A30 (id, 0) and a cast to a game object.
3. Position (+0x1C) = the object's +0x64. With a joint (+8 at least 0): 0x00572410 (joint) gives a matrix
   and the position takes its fourth row.
4. A switch on +0xC (table 0x005692E4): 0 — the offset (+0x10) copied as it is; 1 — turned by the object's
   matrix (+0x34) with 0x00661260; 2 — turned by the joint matrix when there is one, else the object's;
   3 — 0x00561FF0 on the object's direction (+0x54), kept in the bool's slot, and 0x005619E0 with that and a
   local copy of the offset (the caller removes 0xC bytes, counting an earlier push).
5. The position gets the result added. With a matrix pointer, sixteen dwords are copied to it from the
   object's +0x34.

## 16. 0x005694C0: `NISCamera`, extend

A switch on the mode (+0xAC, table 0x0056950C):

- 0 and 3: false;
- 1: the byte at +0xB8 ("second camera") = 1; true;
- 2: the second record (+0x164) is copied over the first (+0xCC) as 0x26 dwords, §14 clears the second, the
  low byte of the mask at +0xB4 is ANDed with 0x73, +0xB8 = 1; true;
- above 3: true.

## 17. 0x0056A010: `NISCamera`, start

1. 0x006070B0 (all mortars made duds).
2. A switch on the set mask (+0xB4) minus 3, through a byte table at 0x0056A248 and jumps at 0x0056A238:
   masks 0x03 and 0x10 give mode 1; 0x43 and 0x50 give mode 3; 0x8F gives mode 2; any other returns false.
3. The first record (+0xCC) is updated with §15's caller 0x005696B0 (true).
4. In mode 2 the second (+0x164) is updated too, and four squared distances are made (each z·z + y·y +
   x·x): S1 between the camera positions, S2 between the targets, S3 camera to target in the first record,
   S4 in the second (kept in a local). The larger of S3 and S4 is S3 when S3 is at least S4. The orbit byte
   (+0xBA) is true only when S1 is above that larger one and above S2 + S2.
5. The first field of view (+0x11C) equal to 0.0 becomes 70.0 (0x428C0000); the second (+0x1B4) equal to
   0.0 takes the first.
6. `CameraObject::SetFOV` (0x005616E0) with the first; the elapsed time (+0x210) = 0; a local time record
   from 0x00437770 (0, 1.0) and the virtual slot +0x24 with its address; true.

## 18. 0x0056A2E0: `NISCamera`, set the animation by name

Two text arguments, the animation name and the inventory name; callee clean-up of 8.

1. 0x0047E690 with the inventory name, then 0x0047E700; null: false.
2. A key from 0x006DC230 (name, 0). The inventory's virtual slot +0x10 with a local caster (vtable
   0x0072FA08) and the key; null: false.
3. §12 with it.

## 19. 0x0056A580: request object control (script function)

The usual console shape: the manager pointer and the argument array. atoi (import at 0x0072F1F0) of the
second text; above zero: 0x00443A30 (id, 0), else 0x00444540 (the text, 0). Cast from `ScriptObject` to
`GameSimObject`, then 0x00561180 on the manager with (the object, 0).

## 20. 0x0056C220: `WallCover`, the east direction

Layout used (`WallCover`): +0x30 the cover state (2 in cover west, 3 in cover east); the probe records are
0x1C bytes (a hit byte, a point, a normal) and the centre one has its hit byte at +0x6C, point +0x70,
normal +0x7C; the left shoulder's hit byte is +0x50; +0xC4 the shoulder width; +0xD0 the wall distance;
+0xD4 the character.

One argument, the out vector; callee clean-up of 4.

1. Left shoulder not hit: false.
2. The centre normal is copied into a local and x is negated on the stack.
3. Out = the centre point. Width times (normal.z, 0.0, −normal.x) is added (the 0.0 product is really made).
4. Distance times the normal is added (each part kept in a local, then added).
5. The character's position (+0x64) is subtracted; y is then set to 0 and the vector normalised safely
   (0x006605D0, result dropped). True.

## 21. 0x0056C900: `ActionState`, may the player fire

Layout used: +0x30 the action state (1 wall cover, 2 taunt); +0x3C the taunt "may fire" byte.

1. State 2: return the byte at +0x3C.
2. State 1: the wall cover object from its handle (0x00825914 / 0x00825918); present: a tail jump to
   0x0056C700 (ready to shoot); absent: true.
3. Other: when there is a player and 0x005729B0 on it is false, and the wall cover object exists with its
   byte +0xE6 (close to the wall) set: false. Otherwise true.

## 22. 0x0056CD20: `WallCover`, motion and speed in cover

Two arguments: the motion vector and the speed (both addresses); callee clean-up of 8. A local "set" flag.

1. State not 3 or 2: speed = 0, motion = the character's direction (+0x54), then step 8.
2. Speed not above 0.0: step 8.
3. East = §20, west = 0x0056C320 (in that order) into two locals.
4. Two dot products against (normal.z, 0, −normal.x) and its negation. The motion.y times 0.0 product is
   made once and added last to both. The east one is kept in the speed argument's slot.
5. East above 0.3 (0x0073050C) and above 0.0: when east is possible and the speed is above 0.0 the motion
   takes the east vector and the flag is set; when east is not possible, speed = 0. Then, unless the state
   is already 3: state = 3, 0x0056C750, and the camera blend written out in place (0x00564F80, and 0x005632B0
   on it when present).
6. Else west above 0.3 and above 0.0: the same with the west vector and state 2, but the camera blend is a
   call to 0x0056BBC0.
7. When the flag is set: return.
8. Speed = 0 and the motion takes the centre normal.

## 23. 0x0056E270: `Swim`, find a dock exit (static)

Two arguments: the search position and the exit position out (addresses); the caller cleans up. Called
from 0x00570687.

1. A local two-float point is (x, z) of the search position.
2. The water manager from 0x0055C440; 0x0055BAD0 on it with (the point, 5.0, 0) — the last is a default.
   Null: false.
3. 0x0055B390 on the dock with (a local point, a local out-direction, an int kept in the first argument's
   slot, the search point).
4. A ray: start (point x − direction x, 4.0, point y − direction y) — the game's height is the folded 4.0;
   direction (0, −1.0, 0); length 6.0; the mask 0x80000000 in the high half and 0 in the low; a result
   record; and a trailing 1. 0x004258B0, caller removes 0x1C.
5. Hit: the out takes the result's point (+8); true. Miss: false.

## 24. 0x0056E750: `Swim`, start swimming

Layout used: +0 the character; +9 the "swimming" byte; +0xA the "had a weapon" byte. Exception frame
0x007141FA.

1. +0xA = 0. A weapon: toggle it and +0xA = 1.
2. When the character is the player (the player pointer non-null and equal):
   - in a vehicle: return;
   - the wall cover object (0x0056C6E0, called twice): 0x0056C6D0 on it;
   - the cell phone state (0x0056F650, twice): 0x0056F450 on it;
   - when 0x005865E0 is true and the rage state (0x005868E0, twice) exists: 0x005867F0 on it.
3. 0x00574990 (0) clears the animation.
4. A function static name: guard bit 1 of 0x008259CC, object 0x008259C8, built from "Swim" by 0x00668440
   (frame state 0), destructor 0x0072D490 by atexit.
5. 0x00572140 with (the name, 2); false: return.
6. When +9 is clear: a sound name from "dive_splash" (0x004182B0 into a local), and 0x004A3590 with it,
   the position (+0x64) and 1 or 0 for "is the player" (caller removes 0xC). Then when 0x004444E0 (0x23) is
   true, 0x00492520 with (the character, 2, "OnSwimStateChange", "true"), caller removes 0x10.
7. When the character is not the player: a key static (guard bit 2 of the same word, frame state 1) made by
   0x006DC230 ("deathTriggers", 0) into 0x008259C4, no atexit. 0x004447B0 finds it; it is cast to
   `GameGroup`. For each member (count the signed word at +0x38, array +0x30, a 16-bit index): cast to
   `RoomTriggerObject`; when 0x006312F0 says the position is inside: virtual slot +0xF8 with (0, 1), then
   `ScriptObject::Schedule` (0x00443F50) with (1, "KillMe", then six zeros).
8. +9 = 1.

## 25. 0x0056F4A0: `CellPhoneState`, request a ring

One bool "the user may hang up"; callee clean-up of 4. Exception frame 0x00714285. Layout used: +0x30 the
phone state (0 none, 1 picking up); +0x34 the bool.

1. The player is in a vehicle: false.
2. Bool clear and 0x005725F0 false: false (that call sets up no object).
3. The player swimming, or +0x30 not 0: false.
4. +0x34 = the bool. A weapon: toggle it.
5. A local name from "Cellphone_Answer" (0x00668440, frame state 0), 0x005721B0 on the player with it, the
   name destroyed (0x005E1BB0).
6. A function static name: guard bit 1 of 0x008259F8, object 0x008259F4, made by 0x006ECD80 from
   0x006683B0 ("CellPhone"), caller removes 4; atexit 0x0072D4A0.
7. 0x00572140 with (the name, 2). +0x30 = 1; true.

## 26. 0x0056F9E0, 0x0056FA50, 0x0056FAC0: `CharacterContext`, set a context

Layout used (`CharacterContext`): two 0x20-byte records at +4 (+0 type, +4 exit position, +0x10 entry
point, +0x14 entry joint, +0x18 mounted weapon id, +0x1C the vehicle handle); +0x44 the next record index;
+0x48 the properties index; +0x4C the character; +0x50 a lock ticket; +0x54 the prompt message id; +0x58 a
suppression mask; +0x60 the nearest boat distance; +0x64 a "close to shore" byte. The record in use is
(index + 1) modulo 2, made with the signed AND-0x80000001 idiom. The record clear writes: type −1, the
position zeros, entry 0, joint −1, weapon 0, and 0x004BF5B0(0) on the handle.

- **On foot** (a vector by value and a record pointer; callee clean-up of 0x10): a null pointer picks the
  record in use and clears it; then type 1 and the position.
- **Mounted weapon** (id and pointer; 8): type 3 and +0x18 = the id; the store is written out in both arms.
- **Vehicle** (vehicle, entry point, joint, pointer; 0x10): type 0 stored, then the handle assigned. When the
  entry point is null: 0x00636650 on the vehicle (called twice) and 0x00637220 on it with (the character's
  position, the address of the joint argument); a non-null result goes to +0x10 and the joint slot's value to
  +0x14.

## 27. 0x0056FBC0: `CharacterContext`, enter the vehicle

1. The record in use: the vehicle from its handle; it or the entry point null: false.
2. `WheeledVehicleObject`: 0x005839A0 on the character's +0x2E8 with (character, vehicle, the entry's name
   at +4, 1). `BoatObject`: 0x00585CE0 (character, vehicle). `AirplaneObject`: 0x00583710 (character,
   vehicle).
3. Success and the character is the player: 0x0056F830 with the vehicle. Return the result.

## 28. 0x0056FCE0: `CharacterContext`, the swim-to-dock callback (static)

One argument, the context. A state int is switched:

- 2: when the character's swim state (0x006F4D90) exists, 0x0056DEF0 on it; the character's virtual slot
  +0x74 with the record's exit position; the engine object at +0x1AC copies its +0x90 to +0x98 into +0x1A4 to
  +0x1AC; 0x00574990 (0); state 3.
- 3: 0x004E8790 on the `CVManager` (0x00822AF8) with +0x50; +0x50 = 0; state 0.

## 29. 0x00570010: `CharacterContext`, leave the vehicle (static)

One character argument. Exception frame 0x007142B8. When 0x00572880 is true: a local context from
0x0056FDF0; the on-foot setter in place (the record cleared, type 1, the character's position); 0x0056FE80
runs it. No destructor call follows.

## 30. 0x00570250: `CharacterContext`, nearest boat

+0x60 = the largest float (0x7F7FFFFF). The `CVManager`'s set at +0xB4: count word +0x38, array +0x30, a
16-bit index counting down. For each vehicle whose type (+0xC8) is 2: its active object (0x00636650);
the player's position minus the object's +0xAC; z·z + y·y + x·x below +0x60 replaces it.

## 31. 0x00570320: `CharacterContext`, script context properties

1. Local arrays "worst" and "counts", five each, cleared by stores. A prompt (+0x54 above −1) sets count 4
   to 1.
2. For each member of the active group (0x00825A04, a 16-bit index): 0x004999E0 (character, 0). When the
   member's byte +0x45 is set: it replaces the worst of its button (+0x44) when that is null or has a lower
   priority (+0x24); the button's count goes up. Otherwise it is moved to the full group (its virtual slot
   +0x74 adds it).
3. Room = 5 minus the active count, at least 1. The index at +0x48 is reset to the last when it is below
   zero or past the end.
4. That many times: a candidate from the full group; an evictee is that button's worst when its count is at
   least the limit (table 0x00747B7C: 0, 1, 1, 0, 3). When there is no evictee or the evictee's priority is
   above the candidate's: 0x004999E0 (character, evictee); when the candidate is now active, it becomes the
   worst, the count goes up, it joins the active group and the evictee joins the full one. The index goes
   down and wraps to the last.

## 32. 0x005704D0: `CharacterContext`, the prompt message

1. A shown message (+0x54 above −1): 0x005D92D0 (id, 1) and +0x54 = −1.
2. A switch on the record's type (table 0x00570578, eight entries): 3 "[HUD_ENTERMOUNTED]", 5
   "[HUD_EXITWATER]", 7 "[HUD_EXITBOAT]", 0 "[HUD_ENTERBOAT]" when the vehicle's type is 2 else
   "[HUD_ENTERVEHICLE]"; 1 sets bit 1 of +0x58 and returns; others show nothing.
3. Any type but 1 clears bit 1 of +0x58. With a text: 0x005D91A0 (text, 4, 0, 0x005701D0, this) and the id
   goes to +0x54.

## 33. What to check first when building

- §1 is not yet written.
- §5 writes the state change three times; only the character copy keeps the "changed" flag in an argument
  slot, and only it runs the line test.
- §4 and §20 really multiply by 0.0; §22 makes its 0.0 product once for both dot products.
- §13: the game makes only one of the two cosines and folds the factor four into 229.183; the ray start in
  §23 has the folded height 4.0.
- §22: the east arm writes the camera blend out, the west arm calls it.
- §24 and §25: function statics with guard bits; the swim name is made straight from text, the phone one
  through 0x006683B0.
- Default arguments really pushed: §23 (0 and 1), §24 (0x00574990's 0, slot +0xF8's 1), §28.
- Values kept in argument slots: §2, §8 (none), §9, §10, §13 (three), §15, §22, §23, §26.
