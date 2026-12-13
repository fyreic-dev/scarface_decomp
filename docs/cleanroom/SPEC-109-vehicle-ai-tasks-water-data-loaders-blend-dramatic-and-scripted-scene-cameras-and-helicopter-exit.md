# SPEC-109: vehicle AI tasks, the water-data loaders and water manager, the blend, dramatic and scripted-scene cameras, and the helicopter's exit place

Written by a reading session (examiner), separate from the writing session, from the outside material (the
game-object layer source) in the copy on the contributor's own computer. Every step was then read again in
the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for this page;
nothing here is confirmed by a match.

## The functions

| § | Address | Size | Listed under | Real owner and what it is |
| :--- | :--- | ---: | :--- | :--- |
| 1.1 | 0x0054B1D0 | 358 | `BoatAITask_CallForBoat` | the same; virtual slot 33, execute |
| 1.2 | 0x0054B340 | 270 | `BoatAITask_CallForBoat` | the same; private "set up the intentions", called by slot 30 (0x0054BAD0) |
| 2 | 0x00554810 | 494 | `CarAITask_CallForCar` | the same; virtual slot 32, weight |
| 3.1 | 0x00554BC0 | 548 | `CarAITask_Enemy` | the same; private "set the enemy-car state" |
| 3.2 | 0x00555290 | 223 | `CarAITask_Enemy` | the same; constructor |
| 4.1 | 0x005556A0 | 454 | `CarAITask_TrafficCop` | the same; "set the traffic-cop state" |
| 4.2 | 0x00555870 | 1,159 | `CarAITask_TrafficCop` | the same; virtual slot 33, execute |
| 5.2 | 0x0055B710 | 388 | `WaterDataShallowAreaLoader` | the same; virtual slot 6, load an object |
| 5.3 | 0x0055B8A0 | 329 | `WaterDataDockLoader` | the same; virtual slot 6, load an object |
| 5.5 | 0x0055C1A0 | 362 | `WaterDataDockLoader` (constructor) | **the water manager's constructor**; it only stores the three loaders' tables |
| 5.4 | 0x0055CCC0 | 393 | `WaterDataObstacleLoader` | the same; virtual slot 6, load an object |
| 6 | 0x0055DEB0 | 1,317 | `BlendCamera` | the same; virtual slot 9, update after the simulation |
| 7 | 0x005626C0 | 614 | `DramaticCamera` | the same; virtual slot 9 |
| 8 | 0x00569840 | 1,476 | `NISCamera` | the same; virtual slot 9 |
| 9 | 0x00634A70 | 574 | `ActiveHelicopterObject` | the same; virtual slot 4, find the place to get out |

All fifteen are written up below.

## 0. Things several functions use

- `LookUpHandle` (one handle; caller cleans up) turns a script handle into an object pointer or null.
- A vehicle AI task keeps the handle of its AI behaviour at +0x28 (car tasks) or +0x2C (boat tasks), the
  handle of its car at +0x2C (car tasks), and its weight, an `int`, at +0x20.
- A game object's position is the three floats at +0x64, its direction the three at +0x54, its id the
  `int` at +0x10. The player is the `CharacterObject` whose pointer is at 0x00825A78. A character's alert
  status is the `int` at +0xAC.
- A vehicle object's active object is what 0x00636650 on it returns. On an active vehicle, 0x00637370 with a
  role number gives the character in that role (0 is the driver), and 0x00636EF0 gives the address of its
  velocity. A character's vehicle is what 0x005755D0 returns; 0x00574010 on a character gives its
  `AIBehavior`.
- `CarAIBehavior` (see [LAYOUT-CarAIBehavior](LAYOUT-CarAIBehavior.md) and SPEC-077): 0x0054C210 with one
  `int` sets the car-AI state (1 parked, 2 traffic, 3 race, 4 chase, 5 tail, 6 flee, 7 patrol, as passed
  below); 0x0054DFA0 finds a new road path and returns a bool; 0x0054DD90 with (a path group, a version)
  builds a path from way-points; 0x0054C020 with one float sets the steering aggression; 0x0054BF90 with
  one bool turns the siren on or off. Members written directly: the wanted speed in km/h at +0x28, the
  collision flags at +0xB8, the evasion flags at +0xBC, the closest way-point at +0xC0, the current state at
  +0xA8, "initialised" at +0x98, and in the byte +0x171 the bit 0x08 "obeys speed limits" and the bits 0x70
  that belong to the destination, whose three floats are at +0x7C.
- **Float clamp**, expanded in place where a step says "clamped": when the value is not below the low bound
  and not above the high bound, the value; otherwise, when it is above the high bound, the high bound;
  otherwise the low bound.
- **Linear blend** of a and b by t, everywhere below: b minus a, times t, plus a.
- Camera helpers (plain functions, caller cleans up): 0x00561850 with (an angle, −π) wraps an angle to the
  smallest turn; 0x00561EB0 with (t, angle a, angle b, a direction float) blends two angles round the
  circle; 0x00561F30 with (the address of a vector, the address of a polar record) converts to polar;
  0x00561900 with (the address of a polar record, the address of a vector) converts back. A polar record is
  three floats: length, horizontal angle, vertical angle.
- Camera objects: virtual slot +0x74 sets the position (address of a vector), +0x78 the direction, +0x7C the
  roll (one float), +0x80 the transform (address of a matrix); 0x005616B0 with one float sets the field of
  view; slots +0x20 and +0x24 are the updates before and after the simulation (one flow-time pointer each).
- A flow-time record has its milliseconds as a float at +0x08 and its seconds as a float at +0x0C.

## 1. `BoatAITask_CallForBoat`

Layout used: +0x30 the target's id; +0x34 the wanted position, two floats (x, z); +0x3C the wanted
direction, two floats. On the boat AI behaviour: +0x20 the boat's handle, +0x28 the wanted speed in km/h,
+0x5C the wanted position (two floats), +0x64 the wanted direction (two floats), +0x74 a bool "has a wanted
direction" (SPEC-083 has the rest).

The class keeps one static record of the last "can a boat be called" answer, at 0x007CE03C: two floats each
for the spawn position (+0x00), spawn direction (+0x08), destination position (+0x10, so 0x007CE04C),
destination direction (+0x18, 0x007CE054) and destination offset direction (+0x20, 0x007CE05C); then the
dock pointer (+0x28), the dock index (+0x2C), a bool "valid" (+0x30, 0x007CE06C) and a bool "keep updating
the position" (+0x31, 0x007CE06D).

The length and half width of a boat come from the record 0x004D0B10 returns when called on what 0x00636740
returns for the boat: the float at +0x00 is the forward length, the float at +0x08 the half width.

### 1.1 0x0054B1D0: execute (slot 33)

One argument, the flow-time pointer; the callee removes it. No exception frame. 0x28 bytes of locals.

1. A local **behaviour** is `LookUpHandle` of +0x2C.
2. When "keep updating the position" (0x007CE06D) is false, go to step 7.
3. When 0x00572E30 on the player (swimming) is false: the behaviour's wanted speed (+0x28) becomes 0.0; go
   to step 7.
4. A local vector **to the player**: the player's position minus the boat's position (the boat is
   `LookUpHandle` of the behaviour's +0x20). It is normalised with `math::Vector::NormalizeSafe` and the
   length that call returns is kept as the **distance**. The task's wanted direction (+0x3C, +0x40) becomes
   the x and the z of the normalised vector.
5. A local **stop length**: a function static float at 0x007CE010 (8.0 in the data, no guard), plus the
   boat's forward length. The static is loaded first and the length added to it. The boat is looked up again
   for this.
6. When the distance is greater than the stop length:
   - the task's wanted position becomes (the player's x minus the direction's x times the stop length, the
     player's z minus the direction's z times the stop length); the player's position is first copied to a
     local vector, and the y product is not formed;
   - on the behaviour: the wanted position is copied in (the game stores +0x60 before +0x5C), the wanted
     direction is copied from the task's +0x3C and +0x40, +0x74 becomes true, and the wanted speed becomes
     35.0;
   - the base class's execute is called with the flow-time pointer (it is the shared empty one-argument
     function 0x00438400), and the function returns. This is a second copy of step 7.

   Otherwise the behaviour's wanted speed becomes 0.0.
7. The base class's execute (0x00438400) with the flow-time pointer; return.

The source builds two vectors for a debug drawing before step 7; nothing of them is left.

### 1.2 0x0054B340: set up the intentions

No arguments, no result, no exception frame. 0x10 bytes of locals.

1. The behaviour is `LookUpHandle` of +0x2C.
2. The class's "set the target" member with the player, expanded in place: when the player pointer is not
   null, +0x30 takes the player's id; otherwise 0.
3. A **width**: a function static float at 0x007CE014 (1.5 in the data, no guard), plus the boat's half
   width; the static is loaded first.
4. The wanted position (+0x34, +0x38) becomes the static record's destination position plus its offset
   direction times the width; each product has the offset direction as its first factor, and each sum has
   the destination position as its first term.
5. The wanted direction (+0x3C, +0x40) is copied from the static record's destination direction.
6. The boat is looked up again. A local 2-D difference is the wanted position minus (the boat's x, the
   boat's z). Its dot product with the wanted direction is summed second component first. When it is less
   than 0.0, the wanted direction is negated, first component then second.
7. The static record's "valid" byte (0x007CE06C) becomes false.

## 2. 0x00554810: `CarAITask_CallForCar`, weight (slot 32)

Layout used: +0x34 a text pointer, the target's name, or null; +0x38 a bool "done".

No arguments, no result. Exception frame with handler 0x007138B0, for the vocal request and the name
temporary of step 6. The weight constant is read from the `int` at 0x007CE0BC (1000 in the data).

1. When "done" is true, go to step 9.
2. A local **target**: when the name is not null, `FindObject` with (the name, 0), converted with the
   run-time checked cast from `ScriptObject` to `CharacterObject`; otherwise the player.
3. Locals, in this order: the behaviour (`LookUpHandle` of +0x28); the active vehicle (0x00636650 on
   `LookUpHandle` of +0x2C); **my speed**, the float at +0x284 of the active vehicle; **my driver**,
   0x00637370 on the active vehicle with 0.
4. When the behaviour's state (+0xA8) is 1 and my speed is less than 2.5 (0x00764004), steps 5 to 7 run;
   otherwise step 8.
5. When my driver is null, or the player pointer is not null and equals my driver: nothing more (go to 9).
6. The distance to the target: the subtract member 0x004012A0 on the car's position with (the address of a
   temporary, the address of the target's position), and the length member 0x00402AA0 on what it returns.
   The car is looked up again for this. When the distance is less than 8.0 (0x00764000):
   - 0x004D3C80 with false on the engine part of the active vehicle (its address is the active vehicle plus
     0x48); this turns the horn off;
   - 0x00584840 with 1 on the driver's pilot state (the driver plus 0x2E8);
   - when 0x00572A80 on the player returns false: a local vocal request is built by 0x0041A5A0; a temporary
     name is built by 0x006EB7A0 with ("delivery_00", 0), assigned to the request by 0x006EB9D0 and
     destroyed by 0x006EBBD0; the request's word at +0x0C is set to 1; 0x00571F50 on the driver with the
     request's address; the request is destroyed by 0x0041A6E0. (The material sends the line when its
     "is Tony" test is true; in the game the line is sent when 0x00572A80 is false.)
   - "done" becomes true.
7. Otherwise, when the distance is less than 8.5 (0x00746364), the horn member is called with true; when it
   is not, with false. The distance stays on the float stack between the two compares.
8. (State not 1, or speed not below 2.5.) When my driver is not null, the player pointer is not null and
   they are equal, "done" becomes true.
9. The weight (+0x20) becomes 0 when "done" is true and the constant when it is false. The game forms it
   without a branch.

## 3. `CarAITask_Enemy`

Size 0x84 (the one allocation, near 0x00558AD8, asks for 0x84 bytes). Table 0x0074637C. Members:

| Offset | Type | Purpose | Start |
| :--- | :--- | :--- | :--- |
| +0x34 | three floats | destination | (0, 0, 0) |
| +0x40 | float | greatest speed | 200.0 |
| +0x44 | float | steering aggression | 0.0 |
| +0x48 | float | collision stun time | −1.0 |
| +0x4C | float | stun impact scale | 1.0 |
| +0x50 | script handle | the target character | null |
| +0x54 | script handle | the path group | null |
| +0x58 | unsigned | path version | 0 |
| +0x5C | unsigned | number of path nodes | 0 |
| +0x60 | `int` | current path point | −1 |
| +0x64 | `int` | first path point | −1 |
| +0x68 | `int` | number of laps | −1 |
| +0x6C | `int` | current lap | 0 |
| +0x70 | float | race difficulty | 1.0 |
| +0x74 | `int` | the enemy-car state | 0 |
| +0x78 | `int` | the wanted enemy-car state | 1 |
| +0x7C | bool | go to the destination | false |
| +0x7D | bool | the path is done | false |
| +0x7E | bool | stop at the end of the path | true |
| +0x7F | bool | braking has begun | false |
| +0x80 | bool | "stop and get out" override | false |

### 3.1 0x00554BC0: set the enemy-car state

One argument, the new state; the callee removes it. No exception frame, no locals.

1. The old state is +0x74. When the argument equals it, return.
2. +0x74 takes the argument. The behaviour is `LookUpHandle` of +0x28.
3. A jump table of seven entries on (+0x74 read back, minus 1); any other value returns.
   - **1:** the car-AI state becomes 1. (Several cases below end here; call it "park".)
   - **2:** when the old state is not 0 and "find a new road path" returns false: park. Otherwise the car-AI
     state becomes 2, the bit 0x08 of +0x171 is set, the collision flags become −1 and the evasion flags 0.
   - **3:** when `LookUpHandle` of the path group (+0x54) is null: park. Otherwise the path group is looked
     up a second time and 0x0054DD90 is called with (it, +0x58); +0x60 becomes −1 and +0x6C becomes 0; when
     +0x64 is not negative, the behaviour's closest way-point (+0xC0) takes it; the car-AI state becomes 7;
     the collision flags become 2 and the evasion flags 0.
   - **4:** the car-AI state becomes 5. **5:** the car-AI state becomes 4. Both then clear the bit 0x08 of
     +0x171 and set the collision flags to 2 and the evasion flags to 0; the two cases share that code.
   - **6:** when the path group is null: park. Otherwise it is looked up again and 0x0054C1C0 is called on
     the behaviour with (the path group, +0x58, +0x68, +0x70, the last a float). Then the bit 0x08 is
     cleared, the collision flags become 2 and the evasion flags 0, and after those stores the car-AI state
     becomes 3.
   - **7:** when "go to the destination" (+0x7C) is true: when the old state is 1 or 0 (tested in that
     order), "find a new road path" is called and its result dropped; then 0x00554AA0 is called on the
     behaviour with the destination (+0x34) passed by value. When it is false: the path group is looked up
     and the result kept; the behaviour's destination is removed in place (the bits 0x70 of +0x171 are
     cleared, and the floats at +0x84, +0x80 and +0x7C are zeroed in that order); then, when the kept
     result is not null, the path group is looked up again and 0x0054DD90 is called with (it, +0x58), and
     when it is null, "find a new road path" is called. In every case the car-AI state then becomes 6, the
     bit 0x08 is cleared, the collision flags become 2 and the evasion flags 0.

The collision-flag value 2 with evasion 0 is stored by one shared tail for cases 3 and 7.

### 3.2 0x00555290: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x007138C8 (one state, the base).

1. `CarAITask::CarAITask` with the two arguments. The table.
2. Stores in this order: the destination zeroed (+0x34, +0x38, +0x3C); +0x40 = 200.0; +0x44 = 0.0;
   +0x48 = −1.0; +0x4C = 1.0; the handle constructor 0x004BF590 with null on +0x50 and then on +0x54;
   +0x58 = 0; +0x5C = 0; +0x60 = −1; +0x6C = 0; +0x70 = 1.0; +0x74 = 0; +0x7D, +0x7F and +0x80 false.
3. The class's "reset to defaults" member, a virtual one, expanded in place: +0x78 = 1; +0x64 = −1;
   +0x68 = −1; +0x7C false; +0x7E true; then "set the steering aggression" with 0.0, itself expanded:
   +0x44 = 0.0, and when `LookUpHandle` of +0x28 is not null, 0x0054C020 on it with 0.0; then the
   "set the target" member 0x00554DF0 with null.

The initialiser list also gives +0x78, +0x64, +0x68, +0x7C and +0x7E the same values; the game writes each
of them once.

## 4. `CarAITask_TrafficCop`

Layout used: +0x34 the wanted state (`int`); +0x38 the state; +0x3C the difficulty (0 easy, 1 medium,
anything else hard); +0x40 the target's handle; +0x48 a float, the "collided in view" timer; +0x4C a float,
the driver's first aggression. States as numbers: 0 none, 2 patrol, 3 get in range, 4 tail, 5 chase the car.

On a wheeled active vehicle: the wheeled engine is at +0x67C and its "stopped for" timer is the float at
+0x38 of that (so +0x6B4 of the active vehicle); the collision state is at +0xD0, with the bit 0x02 of its
byte +0x78 "was in a collision" and the float at +0x68 the collision speed. On an `AIBehavior`: +0x4C the
aggression tunable, +0x50 the vehicle-ramming tunable.

### 4.1 0x005556A0: set the traffic-cop state

One argument, the new state; the callee removes it. No exception frame.

1. The old state is +0x38. When the argument equals it, return. +0x38 takes the argument; the behaviour is
   `LookUpHandle` of +0x28.
2. **State 2:** when the old state is not 0 and "find a new road path" returns false: the siren is turned
   off and the car-AI state becomes 1. Otherwise: the siren is turned off; the car-AI state becomes 2; the
   bit 0x08 of +0x171 is set; the collision flags become −1, the evasion flags 0, the wanted speed 60.0.
3. **State 3:** nothing.
4. **State 4:** the siren is turned on; the car-AI state becomes 5; the bit 0x08 is cleared; the collision
   flags become −1, the evasion flags 0, the wanted speed 120.0.
5. **State 5:** the siren is turned on; the car-AI state becomes 4; the bit 0x08 is cleared; the collision
   and evasion flags become 0. The active vehicle is fetched (0x00636650 on `LookUpHandle` of +0x2C) and
   the driver (role 0). Then by difficulty:
   - 0: wanted speed 175.0; steering aggression 0.2; when the driver fetched above is not null, the ramming
     tunable of its `AIBehavior` becomes 0.2.
   - 1: wanted speed 200.0; steering aggression 0.4; the driver is fetched again from the active vehicle,
     and when it is not null its ramming tunable becomes 0.5.
   - otherwise: wanted speed 235.0; steering aggression 0.75; the driver is fetched again, and when it is
     not null its ramming tunable becomes 1.0.

   In each case the wanted speed is stored before the steering-aggression call.
6. Any other state: nothing.

### 4.2 0x00555870: execute (slot 33)

One argument, the flow-time pointer; the callee removes it. No exception frame. 0x48 bytes of locals.

1. The behaviour is `LookUpHandle` of +0x28. When it is null or its +0x98 is 0, return.
2. A local **my engine**: the active vehicle of the car, plus 0x67C.
3. When the timer (+0x48) is greater than 0.0, the flow-time seconds are subtracted from it. Otherwise:
   the active vehicle is fetched again; its collision state C is at +0xD0. When C's "was in a collision"
   bit is set, the state (+0x38) is 2 or 4 (tested in that order), and C's collision speed is greater than
   9.0 (0x00746564): the player's vehicle is fetched; when it is not null, its active vehicle is fetched
   and 0x004DE6E0 is called on C; when that result equals the player's active vehicle plus 0x48,
   0x006404A0 is called with 0x39 (caller cleans up) and the timer becomes 5.0.
4. When the wanted state (+0x34) differs from the state (+0x38), §4.1 with the wanted state.
5. A local **target** is `LookUpHandle` of +0x40. When it is null, return.
6. The target's vehicle is fetched; a local bool **get out** starts false.
7. **The target has no vehicle:**
   1. A local vector **from the target to me**: the car's position minus the target's position.
   2. The address of the target's velocity is fetched (0x00572E60 on the target). The source also takes its
      length into a local that is never used; nothing of that is left.
   3. A local vector **my heading**, a copy of the car's active vehicle's velocity; it is normalised and
      the returned length kept as **my speed**.
   4. "From the target to me" is normalised and the returned length kept as the **distance**.
   5. Four tests in a chain; the first that holds parks the car (one shared call of 0x0054C210 with 1):
      - the dot product of "from the target to me" with the car's direction is greater than 0.3
        (0x0073050C) and the distance is less than 20.0;
      - the distance is less than 8.0 and the dot product of my heading with the target's velocity is less
        than 0.0;
      - the distance is less than 4.0;
      - my speed is greater than 0.0 and the dot product of my heading with the car's direction is less
        than −0.2 (0x0073C520).

      Every dot product is summed z, then y, then x, with the local vector as the first factor of each
      product. The car is looked up afresh for each use of its direction.
   6. When my engine's "stopped for" timer is greater than 0.25 (0x007652E4), go to step 9; otherwise
      return.
8. **The target has a vehicle:**
   1. When the "stopped for" timer of the target vehicle's wheeled engine is greater than 5.0
      (0x00764544) and my engine's is greater than 0.25: the car-AI state becomes 1 and "get out" becomes
      true. (The source also copies the target vehicle's position into a local it never reads; nothing is
      left.)
   2. A **shooting aggression** is 0x005504A0 (caller cleans up, float result) with (the car, the target's
      vehicle, a least value, a greatest value): (0.1, 0.7) for difficulty 0, (0.4, 1.0) for difficulty 1,
      (1.0, 1.0) otherwise. The two floats and the vehicle are pushed before the car's handle is looked
      up.
   3. The driver of the car is fetched; when it is not null, the aggression tunable of its `AIBehavior`
      takes the shooting aggression.
   4. When "get out" is false, return.
9. **Getting out.** The car-AI state becomes 1. The driver is fetched (again); when it is null, return.
   Otherwise:
   1. Its `AIBehavior` is fetched, and 0x005020F0 is called on it with (the target's id, true).
   2. Two local vectors, the two door positions: 0x006381D0 on the car with (the address of the first, 0)
      and then with (the address of the second, 1); the car is looked up for each.
   3. The target's position is copied into a local vector. Two more local vectors: each door position minus that copy.
   4. A local `int` **door**, 0. `math::Vector::MagnitudeSqr` of the first difference is kept; that of the
      second is compared with it; when the second is less than the first, the door becomes 1.
   5. When the driver's alert status is at least 4 (signed), the door becomes 1 minus itself.
   6. 0x00584840 on the driver's pilot state (driver plus 0x2E8) with the door.
   7. The driver's aggression tunable takes +0x4C. The weight (+0x20) becomes 0.

All seven vectors of steps 7 and 9 are separate locals.

## 5. The water-data loaders and the water manager

### 5.1 Shared shapes

- Each loader is a chunk handler of 0x14 bytes: table at +0x00, a zero at +0x04, its chunk number at +0x08,
  zeros at +0x0C and +0x10. Its slot 6, "load an object", takes (the address of the result pointer, a name
  key, the chunk file, an inventory) and removes 0x10 bytes.
- The chunk file's reader is the object at +0x284 of the file; 0x006EB050 on it with (destination, count,
  element size, 1) reads data. The file members used directly: 0x006EB110 "chunks remain" (bool),
  0x006EB150 "begin a chunk" (returns its number), 0x006EB300 "end the chunk".
- **Read a string**, expanded in place: one byte is read into a local (count 1, size 1); that many bytes
  are read into a local buffer of 256 characters (count = the byte widened, size 1); the buffer's byte at
  that index is set to 0.
- **Read an `int` or a float**: (count 1, size 4). **Read a vector**: (count 3, size 4).
- Every water object has "set the name" at virtual slot +0x18 (one text pointer).
- Chunk numbers: 0x08800201 a shallow area, 0x08800200 a shoreline inside it, 0x08800202 an obstacle,
  0x08800203 a dock.
- The 2-D form of a position is its x and its z.

### 5.2 0x0055B710: load a shallow area

Exception frame with handler 0x00713B7C (state 0 around the first `new`, state 1 around the second).

1. Read a string.
2. A new `ShallowWater`: `OperatorNew_Lib` (0x006E97D0) with 0x30, then `ShallowWater::ShallowWater`; null
   when the allocation failed. Its name is set from the buffer. Its boundary is the part at +0x0C.
3. The file-local helper 0x0055B690 (plain function, caller cleans up) with (the boundary, the file) reads
   the boundary's points.
4. While chunks remain: begin a chunk; when its number is 0x08800200: read a string into the same buffer;
   a new boundary object is made with the plain `OperatorNew` (0x20 bytes) and constructed by 0x0055A870;
   the helper 0x0055B690 with (it, the file); 0x0055A840 on the shallow area with the new boundary (add a
   shoreline). In every case, end the chunk.
5. The result pointer takes the shallow area.

### 5.3 0x0055B8A0: load a dock

Exception frame with handler 0x00713B9E (state 0 around the `new`).

1. Read a string.
2. A new `WaterDock`: `OperatorNew_Lib` with 0x24, then `WaterDock::WaterDock`. Its name is set.
3. Read an `int`; the dock's byte at +0x14 ("for boats") is whether it is not 0. Read a second `int`, the
   count; the game pushes the arguments of this second read before it stores the byte.
4. 0x0055B2F0 on the dock with the count (set the number of positions).
5. For an index from 0 while it is less than the count (signed; no pass when the count is not positive):
   read a vector into a local; a local 2-D point takes its x and z; 0x0055B230 on the dock with (the
   index, the address of the 2-D point).
6. The result pointer takes the dock.

### 5.4 0x0055CCC0: load an obstacle

Exception frame with handler 0x00713C1B (state 0 while the water manager's static is built, state 1 around
the `new`).

1. Read a string. Read a vector, the centre. Read a float, the radius. A local 2-D centre takes the
   vector's x and z.
2. The water manager is fetched by its accessor 0x0055C440, and the walk starts at the first word of it
   (the obstacle list's begin).
3. A loop over the obstacle pointers. At the top of every pass the accessor is expanded in place: when bit
   0x1 of the guard word 0x00825134 is clear it is set, §5.5 is run on the static at 0x00825104, and the
   stub 0x0072D360 is registered with `atexit`. The pass ends the loop when the walking pointer equals the
   list's end (the word at 0x00825108). Otherwise, for the obstacle O it points to:
   - a sum: O's radius (+0x14) plus the new radius plus 15.0 (0x007644E4), in that order;
   - a 2-D difference: O's centre (+0x0C, +0x10) minus the new centre;
   - when the square of the sum is greater than (the difference's x squared plus its y squared), the new
     obstacle overlaps an old one: the function returns without making anything;
   - otherwise the pointer moves on by one.
4. A new `WaterObstacle`: `OperatorNew_Lib` with 0x18, then `WaterObstacle::WaterObstacle` with (the
   address of the 2-D centre, the radius). Its name is set. The result pointer takes it.

### 5.5 0x0055C1A0: the water manager's constructor

No arguments; returns `this`. Exception frame with handler 0x00713BCE; the state is 0, 1 and 2 after the
first, second and third list.

The manager (0x30 bytes at 0x00825104) is three pointer lists of four words each, at +0x00, +0x10 and
+0x20: begin, end, end of storage; the fourth word is not written here.

1. Each list is built with a capacity, in place: the plain `OperatorNew` for the bytes; begin takes the
   block; when it is not null, end takes the block and end of storage the block plus the bytes; when it is
   null, end and end of storage are zeroed. The sizes are 0x400 bytes (256 obstacles), 0x200 (128 shallow
   areas) and 0x40 (16 docks).
2. Three loaders are made, in the order shallow area, obstacle, dock. Each: 0x006E97E0 (caller cleans up)
   with (0x14, 15) allocates it; when the block is not null its words are filled as in §5.1 (the zero at
   +0x04, the chunk number, the two zeros, and last the table: 0x00746C3C, 0x00746C5C, 0x00746C7C); then
   0x006EA060 is called on the object whose pointer is at 0x0085CE58 with (the loader or null, the same
   chunk number).
3. The 16-bit overlay key at 0x007CE664 is set to −1.

## 6. 0x0055DEB0: `BlendCamera`, update after the simulation (slot 9)

Layout used: +0xAC and +0xB0 the two cameras being blended; +0xB4 a bool "the first camera is live"; +0xB5
"first update"; +0xB6 "orbit"; +0xB8 a float, the committed turn direction; +0xBC the blend time in
seconds; +0xC0 the first camera's data record; +0xF0 the transition's blend mode (`int`); +0xF4 the
transition's duration. A data record is 0x28 bytes: camera position (+0x00), target position (+0x0C),
horizontal aim angle (+0x18), vertical aim angle (+0x1C), roll (+0x20), field of view (+0x24). 0x0055DCE0 on
`this` with (a camera, the address of a record) fills a record.

One argument, the flow-time pointer; the callee removes it. No exception frame. 0xD4 bytes of locals.

1. When the first camera is live: its slot +0x20 and then its slot +0x24 with the flow-time pointer; then
   0x0055DCE0 with (it, the address of +0xC0).
2. The second camera's slot +0x20 and slot +0x24; 0x0055DCE0 with (it, the address of a local record
   **second**).
3. The blend time becomes the flow-time seconds plus itself (the seconds are loaded first). A fraction is
   the new time divided by the duration, clamped into the range 0.0 to 1.0.
4. A local **t** from the fraction f by the blend mode: 1 gives f times f; 2 gives (f plus f) minus (f
   times f); 3 gives (3.0 minus (f plus f)), times f, times f; anything else gives f.
5. When "first update" is true, four squared distances are taken, each summed z, then y, then x:
   - A, between the two camera positions (second minus first);
   - B, between the two target positions (second minus first);
   - C, from the first camera to its target; D, from the second camera to its target.

   The larger of C and D is taken as: when C is less than D, D, otherwise C. "Orbit" becomes true when A is
   greater than that and A is also greater than (B plus B); otherwise false. "First update" becomes false.
6. A local **angle difference**: 0x00561850 with (the second's horizontal angle minus the first's, −π).
   Its absolute value is taken by clearing the sign bit of a stored copy. When that is at most 2.61799 (0x00746D80; 150 degrees), the turn direction (+0xB8) becomes 0.0. Otherwise, when the turn
   direction equals 0.0, it takes the angle difference.
7. A local **result** record is filled as the steps go. Its horizontal angle is 0x00561EB0 with (t, the
   first's horizontal angle, the second's, the turn direction). Its vertical angle is the linear blend of
   the two vertical angles.
8. **When "orbit" is true:**
   - two local polar records come from 0x00561F30, for (first camera position minus first target) and for
     (second camera position minus second target); each difference is its own local vector;
   - a third polar record: its length is the linear blend of the two lengths; its horizontal angle is
     0x00561EB0 with (t, the two horizontal angles, the turn direction); its vertical angle is the linear
     blend of the two vertical angles;
   - 0x00561900 converts it to a local vector;
   - the result's target position is the linear blend of the two target positions, and the result's camera
     position is that local vector plus the target position (the vector is the first term).

   **Otherwise** the result's camera position is the linear blend of the two camera positions.
9. The result's roll and field of view are the linear blends of the two rolls and of the two fields of
   view.
10. A local matrix: `math::Matrix::Identity`; then 0x00660B90 on it with (minus the result's vertical
    angle, its horizontal angle, its roll); then `math::Matrix::FillTranslate` with the address of the
    result's camera position.
11. This object's slot +0x80 with the matrix's address; 0x005616B0 with the result's field of view.

## 7. 0x005626C0: `DramaticCamera`, update after the simulation (slot 9)

Layout used: +0xF0 the elapsed time; +0xF4 the hold time before; +0xF8 the animation's duration; +0xFC the
hold time after (negative means for ever); +0x100 the animation controller; +0x104 the animated camera;
+0x108 a bool "in use"; +0x109 "mirror the animation"; +0x10A "follow the character"; +0x10C the
character's id; +0x110 an offset (three floats); +0x11C the character's transform (a matrix; its fourth
row is at +0x14C); +0x15C a matrix that turns the animation. The object is 0x19C bytes (SPEC-096).

On the controller: slot +0x38 sets the frame (one float), slot +0x6C returns the animation (its frame
count is the float at +0x0C), slot +0x24 updates it. On the animated camera: slot +0x40 returns the
address of its camera-to-world matrix; its field of view is the float at +0x10.

One argument, the flow-time pointer; the callee removes it. No exception frame. 0x4C bytes of locals.

1. When "in use" is false: one local vector is set to (0, 10.0, 0) and passed to slot +0x74; the same
   local is set to (0, 0, 1.0) and passed to slot +0x78; slot +0x7C with 0.0; return.
2. The frame is chosen:
   - when the elapsed time is at most the hold-before time: the frame is 0.0;
   - otherwise, when (the duration plus the hold-before time) is greater than the elapsed time: the frame
     is (the elapsed time minus the hold-before time) times (the frame count divided by the duration). The
     game divides the count by the duration first; the material writes the division of the time first;
   - otherwise, when the hold-after time is less than 0.0, or (the hold-after time plus the duration plus
     the hold-before time, added in that order) is not less than the elapsed time: the frame is the frame
     count, whose word is passed on as it is;
   - otherwise: 0x00560E90 with false on the camera manager (the pointer at 0x008251A8), and return.

   The frame is passed to the controller's slot +0x38; the last two cases share that call.
3. The elapsed time becomes the flow-time seconds plus itself.
4. When "follow the character" is true: 0x00443A30 with (the id, 0), converted with the checked cast from
   `ScriptObject` to `CharacterObject`; when that is not null, the fourth row of the character's transform
   becomes the offset plus the character's position (the offset is the first term).
5. The controller's slot +0x24. The animated camera's matrix is copied (sixteen words) into a local
   matrix. 0x006614D0 on the local matrix with (its own address, the address of +0x15C) multiplies it by
   the turning matrix.
6. When "mirror the animation" is true, six elements of the local matrix change sign, in this order: row
   1, row 2 and row 3 of column 0; then columns 1, 2 and 3 of row 0.
7. 0x006614D0 again with (the local matrix's address, the address of +0x11C).
8. This object's slot +0x80 with the matrix; 0x005616B0 with the animated camera's field of view.

## 8. 0x00569840: `NISCamera`, update after the simulation (slot 9)

Layout used: +0x84 the base's camera pointer; +0xAC the mode (0 idle, 1 one point, 2 two points blended, 3
an animation); +0xB0 the blend mode; +0xB9 a bool "mirror the animation"; +0xBA "orbit"; +0xBC a float, the
committed turn direction; +0xC0 the saved target (three floats); +0xCC and +0x164 the two camera-data
records; +0x1FC an optional "advance" object; +0x204 the animation controller; +0x208 the animated camera;
+0x20C the duration; +0x210 the elapsed time; +0x214 a matrix that turns the animation. In a camera-data
record: the camera position at +0x1C, the target position at +0x44, the field of view in degrees at +0x50,
the camera transform at +0x58. So for the first record these are +0xE8, +0x110, +0x11C and +0x124, and for
the second +0x180, +0x1A8 and +0x1B4. 0x005696B0 on a record with one bool updates it.

One argument, the flow-time pointer; the callee removes it. No exception frame. 0xC4 bytes of locals. Two
local vectors, **new position** and **new direction**, are filled by the modes.

1. When +0x84 is null, return. The elapsed time becomes the flow-time seconds plus itself.
2. A jump table of four entries on the mode; any other value goes straight to step 7.
3. **Mode 0:** the new position is (0, 10.0, 0), the new direction (0, 0, 1.0), and the saved target is
   stored as the constants (0, 10.0, 1.0).
4. **Mode 1:** the first record is updated with false. The new position is a copy of its camera position;
   the new direction is its target position minus the new position; the saved target is a copy of its
   target position.
5. **Mode 3:** the first record is updated with false. When the "advance" object is not null, its slot 0
   with the controller; otherwise the controller's slot +0x20 with (the flow-time milliseconds, false).
   Then exactly as §7 steps 5 to 8, with the turning matrix at +0x214, the mirror flag at +0xB9 and the
   first record's camera transform (+0x124) as the second matrix. Last, the saved target becomes the
   matrix's fourth row plus twice its third row; each doubling is the element added to itself. The function
   returns here, without step 7.
6. **Mode 2:**
   1. Both records are updated with false, the first one first.
   2. A fraction: the elapsed time divided by the duration, then 0x00402990 (caller cleans up, float
      result) with the addresses of the fraction, of a local 0.0 and of a local 1.0. The clamp is a call
      here, not expanded.
   3. A local **blend** from the fraction f by the blend mode: 1 gives f times f; 2 gives (2.0 minus f)
      times f; 3 gives (−2.0 times f, plus 3.0), times f, times f; anything else gives f.
   4. When the two fields of view differ: `CameraObject::SetFOV` on `this` with their linear blend.
   5. Two polar records from 0x00561F30, for each record's target position minus its camera position.
   6. The angle difference and the turn direction (+0xBC) exactly as §6 step 6, from the two horizontal
      angles.
   7. A third polar record: length 1.0; horizontal angle 0x00561EB0 with (blend, the two horizontal
      angles, the turn direction); vertical angle the linear blend. 0x00561900 converts it into the new
      direction.
   8. When "orbit" is true: the interpolate member 0x004018A0 on the saved target with (the address of the
      first target position, the address of the second, blend); a distance, the linear blend of the two
      polar lengths; 0x00402A70 (caller cleans up) with (the address of a temporary, the distance, the
      address of the new direction) scales the direction; the subtract member 0x004012A0 on the saved
      target with (the address of a second temporary, the scaled vector) gives the new position, which is
      copied out.
   9. Otherwise: 0x004018A0 on the new position with (the address of the first camera position, the
      address of the second, blend); an average, (the first polar length plus the second) times 0.5;
      0x00402A70 with (a temporary, the average, the new direction); the saved target becomes the new
      position plus that scaled vector.
7. This object's slot +0x74 with the new position. `math::Vector::NormalizeSafe` on the new direction;
   when the length it returns equals 0.0, the new direction becomes (0, 0, 1.0). Slot +0x78 with the new
   direction.

## 9. 0x00634A70: `ActiveHelicopterObject`, find the place to get out (slot 4)

One argument, the address of the result vector; the callee removes it; returns a bool. No exception frame.
0x48 bytes of locals. The vehicle object's handle is at +0x08.

1. A tunable registered once, guarded by a whole byte at 0x0082E338 (not a bit): 0x00491F50 with
   "gHelicopterExitTestLength" and its result kept; 0x00491A10 with (the same text, 6, the address of the
   float at 0x007E9DD8, which holds 9.0); when the kept result is not null and its first character is not
   0, 0x00491910 with (the text, the kept result). The byte is set before the calls.
2. A local **flat direction**: a copy of the vehicle object's direction with y set to 0, then
   `math::Vector::NormalizeSafe`.
3. A local **right** vector, the cross product of the flat direction with (0, 1, 0), worked out with the
   zeros as real multiplications by the constant 0.0 and the ones folded away: x is (direction y times
   0.0) minus direction z; y is (direction z times 0.0) minus (direction x times 0.0); z is direction x
   minus (direction y times 0.0).
4. The vehicle object is looked up again; its transform is at +0x34 and the fourth row of that at +0x30.
5. A local **start**: the fourth row plus right times the tunable (the float is read from 0x007E9DD8 for
   every product). A local flag **found right** is 0x0044E410 (caller cleans up) with (the address of
   start, 3.0, 1.0, the address of a local **right place**, true, 0).
6. The same local start is set to the fourth row minus right times the tunable. **Found left** is
   0x0044E410 with (the address of start, 3.0, 1.0, the address of a local **left place**, true, 0).
7. When both were found: when the left place's y is greater than the right place's y, the result takes the
   left place, otherwise the right place. When only the right was found, the right place; when only the
   left, the left place. Return true in all three; return false when neither was found.

## 10. What to check first when building

- §5.5 belongs to the water manager, not to a loader; the three loader constructors are expanded inside
  it. §5.4 has the manager's accessor expanded inside its loop, guard test and all.
- §3.2: "reset to defaults" and "set the steering aggression" are expanded in the constructor.
- §2: the vocal line is sent when 0x00572A80 returns false; check the sense against how the repository
  names that function before writing the test.
- §7 step 2 and §6 step 4 give the game's operand order where it differs from the material.
- §8: the clamp is a real call taking three addresses; in §6 it is expanded in place.
- §1: two function statics (8.0 and 1.5) live in the data with no guard.
- §4.2: the driver is fetched separately in steps 8.3 and 9, and the car is looked up afresh for nearly
  every use.
