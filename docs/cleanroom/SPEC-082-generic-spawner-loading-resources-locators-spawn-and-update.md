# SPEC-082: `GenericSpawnObject`: is loading, acquire resources, pick a locator, spawn, update

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [SPEC-024 D.2](SPEC-024-game-objects-round-3.md); slots, helper members and records
as in [LAYOUT-GenericSpawnObject](LAYOUT-GenericSpawnObject.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x005FA260 | 359 | is loading (slot 42) |
| 2 | 0x005FB120 | 1,089 | acquire or release resources |
| 3 | 0x005FB700 | 532 | pick a locator to spawn at |
| 4 | 0x005FAD40 | 977 | spawn (slot 55) |
| 5 | 0x005FBF50 | 1,828 | update (slot 38) |
| 6 | 0x005FAAF0 | 121 | find a valid spawn position (slot 50): source shape only |
| 7 | 0x005FBAB0 | 911 | the six-argument constructor: source shape only |

## 0. Inline members and their shapes

- **Array size** is (end minus begin) divided by the element size, a signed division: a shift right by two
  for pointer elements, a multiplication by 0x2AAAAAAB with the usual sign correction for the 12-byte
  vectors. Where the source asks "size greater than 0" or "size equal to 0" on a pointer array, the game
  tests the difference of the two pointers against the mask 0xFFFFFFFC or uses the flags of the shift.
- **Get a bit** (index): the word at the bit-field object's +4 plus four times (index shifted right by five),
  tested against 1 shifted left by (index and 31). The index is treated as unsigned.
- **Set a bit** (index, value): with a constant true it is an "or" with that mask; with a constant false it
  is an "and" with the inverted mask.
- **Push back** on an array: as SPEC-024 D.2 describes. **Back** is the element just before end.
- **Minimum of two integers** (first, second): the first is tested "less than" the second; when true the
  first, otherwise the second.
- **Is loaded** on a load object: the low seven bits of its byte at +0x16 are all clear.
- **Spawn type** of a load object: its byte at +0x1F shifted right by four.
- **Square** of a float: the value loaded once, duplicated and multiplied.

## 1. 0x005FA260: is loading

`bool (void)`, virtual; plain return; 8 bytes of locals.

When resources acquired (+0xE8) is false, the result is false. Otherwise:

1. A local count is the size of the character templates. A local "loaded" counter starts at 0.
2. A loop with a signed index from 0 while less than the count: the counter goes up by one when all three
   hold, tested in this order: the element is not null; its bit in the acquired-characters field (+0xA8) is
   set; the element is loaded.
3. When the most-characters limit (+0x80) is less than or equal to 0 and the counter is less than the count,
   the result is true.
4. Otherwise (written as an `else if`, so it is also reached when the limit is not positive but the counter
   is not below the count): when the counter is less than the minimum of (the size of the character
   templates, read again and converted to `int`; the limit), the result is true.
5. The count is assigned the size of the vehicle templates and a second counter is declared; steps 2 to 4
   are repeated with the vehicle templates (+0xAC), their field (+0xBC) and their limit (+0x84).
6. The result is false.

The game keeps each counter in a stack slot together with a pointer that walks the array; all "true" results
share one exit and all "false" results another.

## 2. 0x005FB120: acquire or release resources

`bool (const vector& centre, bool currently acquired, bool force dump)`, a member; the callee removes 12
bytes. One 4-byte local (the usage).

1. A local usage is the result of slot 45 on `this`. A local **acquired** starts as "currently acquired".
2. **When force dump is false and 0x005FA460 (centre) returns true**, tested in that order:
   - When currently acquired is true, nothing more happens and the result is "currently acquired".
   - Otherwise one of the two blocks below runs and the result is true.

   **Block A, a template group needs setting up.** A local flag is true when the template group (+0xD0) is
   not null, the character templates are empty and the vehicle templates are empty. When it is true: a loop
   with a signed index from 0 while less than the group usage count (+0xD4):
   1. A local template is the result of 0x00604640 on the group with one argument 0 (a default).
   2. When its spawn type is 0: it is pushed back on the character templates; 0x005F7980 is called on the
      back element with (usage or 1); the bit (size minus 1) is set in the acquired-characters field.
   3. Otherwise the same three things with the vehicle templates and the acquired-vehicles field.

   The game computes (usage or 1) once before the loop and shares the bit-setting code between the two arms.

   **Block B, otherwise.** For the characters:
   - When the limit (+0x80) is less than or equal to 0: a local count is the size; a loop from 0 while less
     than the count calls 0x005F7980 on each element with the usage and sets its bit.
   - Otherwise: a local "chosen" counter 0; a local "to choose" is the minimum of (the size converted to
     `int`, the limit); while chosen is less than to choose: a local choice is 0x00401330 (0, size minus 1)
     — the random unsigned integer in a range, caller cleans up; when the choice's bit is not set,
     0x005F7980 is called on that element with the usage, its bit is set and chosen goes up by one. The size
     is read again on every pass.

   Then the same for the vehicles with +0x84, +0xAC and +0xBC.
3. **Otherwise, when currently acquired is true:** a local count is the size of the character templates; a
   loop from 0 while less than the count: when the element's bit is set, 0x005F76A0 is called on the element
   with the usage and the bit is cleared. The count is then assigned the size of the vehicle templates and
   the same loop runs for them. The result is false.
4. Otherwise the result is "currently acquired".

The source compares the bit test with `true` (equal in step 3, not equal in block B); the game has a plain
test of the bit.

## 3. 0x005FB700: pick a locator

`bool (vector* position, vector* direction)`, a member; the callee removes 8 bytes. 0x28 bytes of locals.

1. A local flag, **found**, false.
2. The last locator tested (+0x124) becomes (itself plus 1) modulo the size of the locators. The size is
   unsigned here, so the game uses an unsigned division.
3. A local vector, the locator, is a copy of the element at that index.
4. The engine camera is the result of 0x006024A0 on the camera manager (0x0055F0D0, no arguments). (The
   repository's name on 0x006024A0 belongs to another class that shares the code.)
5. A local vector, the camera position, is a copy of the fourth row (+0x30) of the matrix the camera's slot
   16 (+0x40) returns.
6. A local vector is the camera position minus the locator. A local distance is its length (z product, then
   y, then x; then the square root).
7. When the distance is less than or equal to the spawn distance (+0xE0):
   - When "allow spawning on camera" (+0x13A) is true, found becomes true.
   - Otherwise, with three constant statics 15.0, 25.0 and 10.0 folded into the code: a local smallest
     distance is the minimum of (25.0, spawn distance minus 10.0) — the float minimum: the first tested
     "less than" the second; when true the first, otherwise the second. When the distance is greater than
     it, found becomes true. Otherwise, when the distance is greater than 15.0 and the camera's slot 22
     (+0x58), called with (address of the locator, 0.5), returns false, found becomes true.
8. When found is true:
   1. The character set is the pointer at +0x40 of the manager whose instance pointer is at 0x00822AF8. A
      local count is the signed 16-bit value at the set's +0x38.
   2. A local character pointer starts null. A loop with an `int` index from 0 while less than the count,
      pre-incremented: the character is the set's element (the pointer array at the set's +0x30, indexed by
      the index narrowed to 16 bits). Two constant statics, 3.0 and 4.0, are declared inside the loop and
      folded.
   3. Found becomes false and the loop ends when both hold: (the character is not dead, 0x00572C30 on it,
      or its slot 48 (+0xC0) returns a time less than or equal to 3.0); and the squared length of (the
      character's position (+0x64) minus the locator) is less than 4.0.
   4. When found is still true: the position argument's target takes the locator; the direction argument's
      target takes the camera-minus-locator vector; its y is set to 0; `math::Vector::NormalizeSafe` is
      called on it. The game never copies the y.
9. The result is found. The game has three exits: true, false after the loop, and the flag register for the
   early failures.

## 4. 0x005FAD40: spawn

`void (const vector& position, const vector& direction, const RoadPath& road path, float speed, unsigned
char on time, unsigned char off time)`, virtual; the callee removes 0x18 bytes. No exception frame; 0xF4
bytes of locals.

### 4.1 Vehicles

When the vehicle templates are not empty:

1. A local index is 0x005FA9B0 with true (the default, pushed). The rest of 4.1 runs only when it is greater
   than or equal to 0.
2. A local spawn-data record (its constructor 0x00604320 is called). Its name takes +0x128; its template
   name takes the name (+0x04) of the vehicle template at the index; its script class takes +0x130; its
   class takes +0x12C; its team takes +0x134. That is the order of the assignments in the source.
3. A local array of six spawn-data records, built by the compiler's array-construction helper 0x00401A90
   with (address, 0x1C, 6, 0x00604320).
4. A loop with an index from 0 while less than 6: the local element takes a copy of the passenger record
   (+0x144 plus 0x1C times the index; seven words). Then, when its template name is null and any of its
   name, its class (+0x08) or its script class (+0x04) is not null, tested in that order: a local index is
   0x005FA8A0 with false, and when it is greater than or equal to 0 the element's template name takes the
   name of the character template at that index. The game runs the loop as a count-down from 6 with two
   walking pointers.
5. A local array of four record pointers: for elements 0 to 3 of the six, the address of the element when
   its template name is not null, otherwise null. A second local array of two, the same for elements 4 and
   5. The game computes each without a branch.
6. A local object pointer is the result of 0x004EDDF0 on the manager at 0x00822AF8 with fifteen arguments:
   the spawn type of the vehicle template at the index; `this`; address of the record; position; direction;
   speed; address of the road path; the array of four; 4; the array of two; 2; the palette index (+0x13C);
   on time; off time; and a last 0 that is a default.
7. When the object is not null: spawned so far (+0xF0) and alive now (+0xF4) each go up by one; when alive
   now is greater than or equal to 0x005F9E80 (), done respawning (+0x108) is set; slot 56 is called with
   the object.

### 4.2 Characters

Otherwise, when the character templates are not empty:

1. A local index is 0x005FA8A0 with true (the default). The rest runs only when it is greater than or equal
   to 0.
2. A local weapon index −1; a local weapon count, the size of the weapon templates; when the count is
   greater than 0 the weapon index is 0x00401330 (0, count minus 1).
3. A local spawn-data record. Assignments in this order: name from +0x128; template name from the character
   template at the index; script class from +0x130; class from +0x12C; idle behaviour from +0x138; combat
   behaviour from +0x139.
4. When the weapon index is greater than or equal to 0: the record's weapon name is, when the weapon
   template pointer at that index is not null, the result of 0x00673C00 on it (the repository's name on that
   address belongs to another class), and otherwise the static pointer at 0x007DB4B0 (the text "none").
5. The record's team takes +0x134.
6. A local object pointer, null.
7. When the unique-suffix flag (+0x13B) is set: a local buffer of 128 characters, declared inside this
   block; 0x006DE930 (caller cleans up) with (buffer, 128, "%s%d", the record's name, the static counter at
   0x007DB4AC); the record's name takes the buffer.
8. The object is the result of 0x004ED390 on the manager at 0x00822AF8 with (`this`, address of the record,
   position, direction, the negation of "allow spawning over water" (+0x1EF), false, on time, off time).
   The source writes this call once in each arm of the suffix test; the game has it once.
9. When the object is not null: the two counters go up by one; done respawning is set as in 4.1; when the
   unique-suffix flag is set, the static counter goes up by one and, when it is then greater than 150
   (unsigned), is set to 1; slot 56 is called with the object.

## 5. 0x005FBF50: update

`void (const vector& centre)`, virtual; the callee removes 4 bytes. It has an exception frame (handler
0x00717748) for the local road path and the guarded static; 0xD4 bytes of locals.

### 5.1 Is this spawner switched on now?

1. A local flag, **nest allows**, true. When the nest (+0x10C) is not null, it becomes the result of the
   nest's slot 35 (+0x8C).
2. Two local unsigned chars, on time and off time, both 0.
3. When the time-of-day count (+0x11C) is greater than 0:
   1. A local time is 0x005EC8A0 on the object 0x005EC7B0 () returns.
   2. When the time is greater than or equal to 0: the current multiplier (+0x120) is set to 0. A local
      count is the time-of-day count. A loop from 0 while less than the count:
      - a local turn-on is the record's first byte times 10 and a local turn-off its second byte times 10,
        both as `int`;
      - a local flag: when turn-on is less than turn-off, it is (turn-on less than or equal to the time, and
        the time less than or equal to turn-off); otherwise it is (turn-on less than or equal to the time,
        or the time less than or equal to turn-off);
      - when the flag is true: the current multiplier becomes the record's third byte, as `int` then float,
        divided by 10.0 (the game multiplies by 0.1 at 0x00730C8C); on time and off time take the record's
        first and second bytes; the loop ends.
4. When the enabled bit (bit 0 of +0x77) is clear, or nest allows is false, or the current multiplier is
   less than or equal to 0, tested in that order: resources acquired (+0xE8) takes the result of 0x005FB120
   with (centre, resources acquired, true), and the function returns.

### 5.2 Resources

1. Slot 49 is called with the centre.
2. Resources acquired takes the result of 0x005FB120 with (centre, resources acquired, false; the false is
   the default, pushed).
3. Everything below runs only when resources acquired is true and slot 42 on `this` returns false.

### 5.3 The five conditions

1. A local flag, **mission allows**, the result of slot 44.
2. A local flag, **total is good**: when total to spawn (+0xEC) is greater than 0, it is (spawned so far
   less than 0x005F9DD0 ()); otherwise true.
3. A local flag, **alive is good**: when the co-existing count (+0xF8) is greater than or equal to 0, it is
   (alive now less than 0x005F9E80 ()); otherwise true.
4. When "delete when finished" (+0x1EC) is true and total is good is false, the flagged-for-deletion bit is
   set (an "or" of 0x10 into +0x77).
5. A local flag, **timer expired**, the result of the static 0x006043D0 (caller cleans up) with (address of
   the respawn timer (+0x104), time before respawn (+0x100)).
6. A local flag, **need to respawn**, false.
   - When the count before respawn (+0xFC) is greater than 0: it becomes true when alive now is less than or
     equal to that count and (the respawn timer equals 0xFFFFFFFF or timer expired is true).
   - Otherwise it becomes true when the respawn timer equals 0xFFFFFFFF or timer expired is true.
7. When need to respawn is true and alive now is less than 0x005F9E80 (), done respawning (+0x108) is
   cleared.
8. A local flag, **respawn allows**: need to respawn, or done respawning is false.
9. A local flag, **class allows**, the result of slot 51.
10. Everything below runs only when mission allows, total is good, alive is good, respawn allows and class
    allows are all true, tested in that order.

### 5.4 The spawn policy

A local flag, **policy allows**, false.

- When the trigger object (+0xD8) is not null: it is the result of 0x00604900 on the trigger with the
  address of the main character's position (the pointer at 0x00825A78, plus 0x64).
- Otherwise, when the spawn policy (+0x7C) is 1: a local squared distance is `math::Vector::MagnitudeSqr`
  (called) of (centre minus this object's position (+0x64); the call 0x004012A0 into a temporary). When it
  is less than the square of the spawn distance (+0xE0) and greater than or equal to the square of the
  minimum spawn distance (+0xE4), the flag becomes true.
- Otherwise, when the spawn policy is 0, the flag becomes true.

Everything below runs only when policy allows is true.

### 5.5 Find a place and spawn

1. Locals in this order: a position vector (0, 0, 0); a direction vector (0, 0, −1.0); a `RoadPath` built by
   `RoadPath::RoadPath` 0x0044DBC0 with (1, 25) — the temporary allocator and a default; a speed 0; a flag
   **found** false.
2. When the locators are not empty, found is the result of 0x005FB700 with (address of the position,
   address of the direction). Otherwise it is the result of slot 50 with (centre, address of the position,
   address of the direction, address of the road path, address of the speed).
3. When found is true:
   1. When the base's spawn speed is greater than 0, the speed takes it. The spawn speed is the signed
      16-bit value at +0x74, converted to float and divided by 3.6 (the game multiplies by 0.277778 at
      0x00745E2C). The source calls the inline getter twice; the game computes it once.
   2. Slot 55 is called with (position, direction, road path, speed, on time, off time).
   3. Section 5.6 runs when "spawn in pairs" (+0x1F3) is true.
4. The road path's destructor (`RoadPath::~RoadPath` 0x0044DC10) runs at the end of this block, also when
   found is false.

### 5.6 A second one beside the first

1. Two new local flags, total is good and alive is good, computed exactly as in 5.3 steps 2 and 3 (they
   hide the outer ones). The rest runs only when both are true.
2. A debug float named "gSpawnInPairsChance" with the value 0.5: a static float at 0x007DB50C and a
   one-byte "registered" flag at 0x0082BAD4. This is the same registration idiom as in SPEC-021 (the
   "gAIStopFallOnSeaLevel" passage), with type code 6 for a float: on the first pass the flag is set,
   0x00491F50 (name) is called and its result kept, 0x00491A10 (name, 6, address of the float) is called,
   and, when the kept result is not null and its first character is not 0, 0x00491910 (name, the kept
   result) is called.
3. The rest runs only when the random float 0x004C10F0 () is less than that static.
4. A local vector, the old position, is a copy of the position. The position has (direction times 1.5,
   0x0073EB58) added. The direction is multiplied by −1.0 (a multiplication by the constant at 0x007495E8).
5. A function static, 64 bits wide, at 0x0082BAC8 and 0x0082BACC, guarded by bit 0 of 0x0082BAD0: the result
   of 0x004216C0 with "CollisionAILineOfSightBehaviourGroup", with bit 63 set on top.
6. A local start vector is the old position, then 2.0 is added to its y. A local end vector is the position,
   then 0.2 (0x007495EC) is added to its y. A local axis vector is end minus start. A local length is the
   value `math::Vector::NormalizeSafe` returns for the axis.
7. A local hit-result record (no constructor code).
8. When 0x004258B0 (caller cleans up) with (address of start, address of the axis, length, the 64-bit mask,
   address of the hit result, and a last 1 that is a default) returns false:
   1. A constant static table of four rows of three floats at 0x0075C2A8: (0.4, 0, 0), (−0.4, 0, 0),
      (0, 0, 0.4), (0, 0, −0.4).
   2. A local flag, **can spawn**, true. A loop with an index from 0 while less than 4:
      a local vector is a copy of end; a vector made of the row's three floats is added to it; the axis is
      assigned (that vector minus start); the length is assigned the value `math::Vector::NormalizeSafe`
      returns; when 0x004258B0 with the same arguments returns true, can spawn becomes false and the loop
      ends.
   3. When can spawn is true, slot 55 is called again with (position, direction, road path, speed, on time,
      off time).

The game runs that loop on a byte offset from 0 to 0x30 in steps of 12 and has no storage for the flag.

## 6. 0x005FAAF0: find a valid spawn position (source shape)

What it does is in [SPEC-054](SPEC-054-spawn-objects-instances-markers-sounds-and-world-objects.md) (slot
50). The shape the material gives:

- `bool (const vector& centre, vector* position, vector* direction, RoadPath* road path, float* speed)`,
  virtual.
- A local flag, false. When the vehicle templates are not empty, it is the result of a private non-virtual
  member "find a traffic position" with all five arguments; otherwise of a private non-virtual member "find
  a pavement position" with the first three. The flag is returned.
- Both members are defined earlier in the same file and both are expanded in place here. The traffic one
  also exists out of line, at 0x005FA850 (SPEC-054 files it under `AmbientSpawnObject`).
- **The traffic member**: a local flag, false; a local spawn type, 1; when the first vehicle template pointer
  is not null, the spawn type becomes that template's spawn type; the flag takes the result of 0x004E9A70 on
  the manager at 0x00822AF8 with (spawn type, the position, the direction, the road path, and a last 0 that
  is a default); then, when the speed pointer is not null, 14.0 is stored through it; the flag is returned.
  The centre is not used.
- **The pavement member**: a local flag, false, then assigned the result of 0x004E9720 on the same manager
  with (centre, the position, the direction, and a last −1.0 that is a default); the flag is returned.

## 7. 0x005FBAB0: the six-argument constructor (source shape)

What it stores is in [SPEC-030 D.1](SPEC-030-car-danger-tasks-and-vehicle-spawner.md). The shape the material
gives:

- Every scalar member of SPEC-030 D.1 step 2 is in the initialiser list, in declaration order, with the
  values listed there. The four arrays and the six passenger records are not in the list; they are built by
  their own default constructors.
- The body, in order: "reserve" is called on the locators with the locator count, then on the character
  templates, the vehicle templates and the weapon templates with their counts (the inline that SPEC-030 D.1
  step 3 describes).
- Then an inner block that makes the allocator argument current for its duration (the scoped object of
  SPEC-030 D.1 step 4). Inside it, two assignments, each a choice: when the count is greater than 0, the
  bit-field class's static "create" with the count, otherwise null; characters first, vehicles second.
- After the block, the time-of-day records are cleared with one memory-set call of 12 bytes (the size of one
  record times 4).
- The two distances come from two constant static floats of the class (70.0 for loading, 50.0 for spawning).
