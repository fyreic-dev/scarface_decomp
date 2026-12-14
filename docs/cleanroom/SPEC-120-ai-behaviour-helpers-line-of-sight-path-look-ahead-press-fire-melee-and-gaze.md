# SPEC-120: AI behaviour helpers — tree-task actions, gaze module, delivery rules, line of sight, path look-ahead, water check, stumble, press fire, aim test, mercy and melee — 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer: the game-object layer's AI sources (the behaviour file and its
header, the tree-creating task, the ambient gaze module, the stimulus event and the action factory header).
Every step was then read again in the PC 1.00.2 game at the addresses given and says what the game does. No
code was compiled for this page; nothing here is confirmed by a match.

All 34 listed functions lie between 0x004F7FA0 and 0x00500390. Twenty-five are written out below. Nine are
identified but not yet written; they are listed in §25 with what is known.

## 0. The functions

| Address | Size | Real owner | What | Verdict | Section |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x004F7FA0 | 90 | `AIActionTreeCreatingTask` | add an action: looping state for the average interact time | S, tree-creating task file | §1 |
| 0x004F8070 | 706 | `AIActionTreeCreatingTask` | create an action by a named method | S, tree-creating task file | not yet written (§25) |
| 0x004F9750 | 263 | ambient gaze module | check for a new active task | S, gaze module file | §2 |
| 0x004F9A00 | 148 | broadcast delivery rules | create a time-based expansion | S, behaviour file | §3 |
| 0x004FA000 | 208 | `AIBehavior` | movement step when no intention is set | S, behaviour file | §14 |
| 0x004FA330 | 97 | `AIBehavior` | position from the spawn object | S, behaviour file | §4 |
| 0x004FA720 | 76 | file-local function | ratio of a bounded ramp | S, behaviour file | §5 |
| 0x004FAA10 | 340 | `AIBehavior` | the character has a weapon | S, behaviour file | §6 |
| 0x004FAB70 | 106 | stimulus event | compiler copy | S, stimulus event header | §7 |
| 0x004FAF50 | 455 | `AIBehavior` (path member) | not settled | owner not settled | not yet written (§25) |
| 0x004FB9E0 | 233 | `AIBehavior` | process "mercy" | S, behaviour file | §23 |
| 0x004FBAD0 | 848 | `AIBehavior` | process taunt | S, behaviour file | not yet written (§25) |
| 0x004FBE20 | 540 | `AIBehavior` | process engage dialogue | S, behaviour file | not yet written (§25) |
| 0x004FC040 | 500 | `AIBehavior` | is the weapon aimed at the target | S, behaviour file | §15 |
| 0x004FC240 | 1,280 | `AIBehavior` (path member) | not settled | owner not settled | not yet written (§25) |
| 0x004FC950 | 625 | `AIBehavior` | find the look-ahead position on the path | S, behaviour file | §16 |
| 0x004FCBD0 | 736 | `AIBehavior` | update the path look-ahead position | S, behaviour file | §17 |
| 0x004FCEB0 | 205 | `AIBehavior` | next frame's look-ahead position | S, behaviour file | §18 |
| 0x004FCF80 | 593 | `AIBehavior` | check the move for water, then set the intention | S, behaviour file | §19 |
| 0x004FD570 | 225 | `AIBehavior` | check for a stumble | S, behaviour file | §20 |
| 0x004FD660 | 241 | `AIBehavior` | where to aim at the target | S, behaviour file | §21 |
| 0x004FD760 | 678 | `AIBehavior` | update "press fire" | S, behaviour file | §22 |
| 0x004FE060 | 888 | `AIBehavior` | start a behaviour through the command sequencer | S, behaviour file | not yet written (§25) |
| 0x004FE5A0 | 280 | broadcast delivery rules | arrival time | S, behaviour file | §8 |
| 0x004FE6C0 | 351 | panic vocal module | give a panic line if eligible | S, behaviour file | §9 |
| 0x004FE970 | 105 | `AIBehavior` | find or create a line-of-sight entry | S, behaviour file | §10 |
| 0x004FE9E0 | 752 | `AIBehavior` | update a line-of-sight entry (entry form) | S, behaviour file | §11 |
| 0x004FED60 | 240 | `AIBehavior` | last character position (character form) | S, behaviour file | §12 |
| 0x004FF1B0 | 543 | `AIBehavior` | not settled | owner not settled | not yet written (§25) |
| 0x004FF860 | 64 | `AIBehavior` | allow the engage stop | S, behaviour file | §13 |
| 0x004FF8A0 | 88 | `AIBehavior` | allow the engage move | S, behaviour file | §13 |
| 0x004FFC10 | 1,396 | `AIBehavior` | set up the weapon members | S, behaviour file | not yet written (§25) |
| 0x00500190 | 510 | `AIBehavior` | process melee | S, behaviour file | §24 |
| 0x00500390 | 2,348 | `AIBehavior` | work out the aim error vector | S, behaviour file | not yet written (§25) |

No N and no R verdicts: every identified function is in the material, and none is already written on
another page.

## Layout used

`AIBehavior` offsets are those of LAYOUT-AIBehavior, with one correction: the wall normal is at +0x1F0, not
+0x1F4 (see §14). The per-frame process record offsets read here are (character +0x00,
arbitrator +0x04, position +0x08, look-ahead position +0x4C, target position +0x58, vehicle +0x48, distance
to the target +0x9C, error-free aim direction +0xC4, weapon +0xD0, weapon template +0xD4, weapon type +0xD8,
melee byte +0xFB). The gaze module layout is SPEC-088 §5.

## 1. 0x004F7FA0: the tree-creating task's "add an action: enter a looping state for the average interact time"

`AIActionTreeCreatingTask` member, file the tree-creating task's source. Two arguments (the state
name, the override name), both text pointers; the callee removes 8 bytes. No exception frame.

1. 0x0050D6C0 on `this` gives the behaviour; its action factory is at +0x518.
2. The factory call 0x0052AB60 takes three values, pushed last first: the override name is pushed, then the
   task's virtual slot +0xBC is called (no arguments; it gives the average interact time as an `int`), its
   result is pushed, then the state name. So the virtual call sits between the first and second push.
3. The "add an action" member is expanded in place: when the tree action (+0x58) is null, the new action is
   stored there and the function returns; otherwise the behaviour is fetched again with 0x0050D6C0, and
   0x00529590 on its factory with (+0x58, the new action) combines the two; the result is stored at +0x58.

## 2. 0x004F9750: the ambient gaze module's "check for a new active task"

Member of the ambient gaze module (layout in SPEC-088 §5: owner +0x00, task array +0x04/+0x08, active task
+0x14). File the gaze module's source. No arguments. Exception frame with handler 0x00710718,
for the local collection.

1. The weight to beat is the active task's weight (its +0x0C) when the active task is not null, else 0. It is
   kept in a stack local.
2. A local collection record (0x38 bytes, two character collections with their arrays) is built by 0x004F96F0
   with the owner (+0x00). The frame state becomes 0. (The repository files 0x004F96F0 under
   `DriversSmartCollection`; it is the constructor of the pair, which builds two `CharactersSmartCollection`
   parts and stores the pedestrian and driver tables 0x0073EA64 and 0x0073EA58.)
3. The end of the task array (+0x08) is read once into a local. For each task pointer from the start (+0x04):
   1. When the task's weight (+0x0C) is at most the weight to beat (signed), the loop ends.
   2. The task's "desirable before execution" member is expanded in place:
      - its suppress timer (the task's +0x08) is tested with 0x00401220; when it has not expired, go to the
        next task;
      - the task's virtual slot +0x10 with the address of the local collection; when false, go to the next
        task;
      - the task's virtual slot +0x14 gives the die roll (a float, stored in a stack slot); then a random
        float is drawn (0x004C10F0). When the random float is less than the die roll the task is taken
        (step 3);
      - otherwise the suppress timer is set for 5000 milliseconds (0x00401200 on the task's +0x08) and the
        loop goes on.
   3. Taking the task: "retire any active task" is expanded (when +0x14 is not null, its virtual slot +0x0C,
      then +0x14 is set to null); the task's virtual slot +0x04 ("assume"); +0x14 takes the task; the loop
      ends.
4. The collection is destroyed in place: each of its two arrays' storage is freed with `OperatorDelete` when
   not null, the second collection's first.

The game draws the die roll before the random number; the material writes the random number first in the
comparison.

## 3. 0x004F9A00: broadcast delivery rules, "create a time-based expansion"

Static member, file the behaviour source. Arguments: a hidden pointer to the result, then two
floats (the radius of instant effect, the travel speed). The caller removes them. Exception frame with
handler 0x007107B1.

The record is four words: +0x00 the delivery mode, +0x04 the radius, +0x08 the speed, +0x0C a shared integer
(the stagger time).

1. Room for the by-value shared-integer argument is made on the stack and the shared integer is built in
   that slot by 0x0052C240 with 0.
2. A temporary record on the stack is built by the class constructor 0x004F98E0 with (2, radius, speed, the
   shared integer).
3. The temporary is copied into the result: its first three words, then 0x0052C260 copies its shared integer
   into the result's +0x0C.
4. The temporary's shared integer is destroyed by 0x0052C290. The result pointer is returned.

## 4. 0x004FA330: `AIBehavior`, "get a position from the spawn object"

File the behaviour source. Three arguments (the character, a 32-bit key, a pointer to a vector);
the callee removes 12 bytes. `this` is not used. No exception frame.

1. 0x00442E30 on the character gives its spawner.
2. When the spawner is not null: 0x00444130 on it with (the key, 0) gives a text. When the text is not null
   and its first character is not 0, 0x004C11A0 (caller cleans up) with (the address of a local vector, the
   text) converts it; its result is the address of the converted vector.
3. In every other case 0x00442E10 on the character with the address of the same local gives the spawn
   position.
4. The three words at the address returned are copied to the output vector.

The two temporaries share one 12-byte stack slot; the source's "got it from the spawner" flag leaves no
storage.

## 5. 0x004FA720: the file-local "ratio of a bounded ramp"

A plain function in the behaviour source, not a member. Three floats (the value for zero, the value
for one, the input); the caller removes them. No frame.

1. The ratio is (input minus the value for zero) divided by (the value for one minus the value for zero).
   The game works out the numerator first and keeps the ratio in the first argument's slot.
2. Minimum with 1.0: when 1.0 is less than the ratio, the function returns 1.0 straight away.
3. Maximum with 0.0: when 0.0 is less than the ratio, the ratio is returned; otherwise 0.0.

The constants are 1.0 at 0x00763FFC and 0.0 at 0x0072F994. In the first case the maximum is not applied (the
compiler knows 1.0 is greater than 0.0).

## 6. 0x004FAA10: `AIBehavior`, "the character has a weapon"

Arguments: my character, the other character, a pointer to the "aiming at me" byte, a pointer to the "gun up"
byte; the callee removes 16 bytes. Returns a bool. No exception frame. Two local vectors on the stack, the
direction (+0x10) and the direction from the other character to me (+0x1C), side by side.

1. When either character is null, return false.
2. Both outputs are set to false, "aiming" first.
3. 0x005756A0 on the other character gives its drawn weapon's id; 0x00443A30 (caller cleans up) with (the
   id, 0) finds the object, and the run-time checked cast from `ScriptObject` to `WeaponStateProp` is
   applied. The two calls' seven arguments are removed together. When the result is null, return false.
4. The direction: when 0x005723D0 on the other character (upper body facing) is true, the three words at the
   address 0x00574A50 returns; otherwise the character's direction (+0x54).
5. The direction to me: my position (+0x64) minus the other's, x first; y is set to 0; then z;
   `math::Vector::NormalizeSafe`, its result dropped.
6. When the main character (the pointer at 0x00825A78) is not null and is the other character, go to step 8.
7. Otherwise: the dot product of the two vectors, summed z (to-me first), then x (to-me first), then y
   (direction first). When it is greater than 0.997 (0x0073EAD8): when 0x005731B0 on the other character (gun
   up) is true, "gun up" becomes true; then "aiming" becomes true. Return true in every case.
8. For the main character: 0x006112E0 gives the targeting object. When it is not null and 0x005724F0 on it
   gives my character, and 0x0057A870 on the other character (target locked) is true: "aiming" and then "gun
   up" become true. Then, when "aiming" is still false and 0x00572D00 (the joint being targeted) is greater
   than 0 as an unsigned value, the step-7 tail is shared: "gun up" when the gun is up, then "aiming". Return
   true.

## 7. 0x004FAB70: copy of a stimulus event

The compiler's copy of an stimulus event (0x50 bytes; the material declares the class in
the stimulus event header and writes no copy). One argument, the source; the callee removes 4
bytes; returns `this`.

The words at +0x00 and +0x04 are copied; the text at +0x08 is copied byte by byte up to and including its
terminator, from the empty text at 0x0072FC64 when the source text's address is null (a test left by the text
class's copy); then the nine words from +0x2C to +0x4C, in rising order.

## 8. 0x004FE5A0: broadcast delivery rules, "arrival time"

Arguments: a hidden pointer to the result (a shared integer), then the "from" and "to" positions (addresses
of vectors); the callee removes 12 bytes. Exception frame with handler 0x00710911, for the local result.

1. A local shared integer is built by 0x0052C240 with 0; the frame state becomes 1.
2. When the mode (+0x00) is 0, nothing more is worked out.
3. When the mode is 1, 0x0052C3B0 assigns the stagger time (+0x0C) to the local.
4. Otherwise:
   1. The difference "from" minus "to" is formed z, then y, then x, and its squared length is summed x, then
      y, then z; the square root is taken and the radius (+0x04) subtracted.
   2. Maximum with 0.0: when 0.0 is less than the distance, the distance; otherwise 0.0 (0x0072F994).
   3. The distance is divided by the speed (+0x08). The game time (the word at +0x2C of the object whose
      pointer is at 0x0080AC04) is read; the quotient is multiplied by −1000.0 (0x007310A8) and truncated
      to an integer; the game time minus that integer is assigned to the local with 0x0052C390.
5. 0x0052C260 copies the local into the result; the frame state goes back, and 0x0052C290 destroys the
   local. The result pointer is returned.

The material adds the time to (seconds times 1000.0); the game subtracts (seconds times −1000.0).

## 9. 0x004FE6C0: the panic vocal module's "give a panic line if eligible"

Member of the panic vocal module (`AIBehavior` +0x538): +0x00 a shared integer, the next time a line is
allowed; +0x04 an `int`, the extra time required. One argument, the character; the callee removes 4 bytes.
Exception frame with handler 0x00710928, for the vocal record.

1. 0x005746F0 gives the shared world-area effect memory. A local probability is set to 1.0 and a byte,
   "reacting to gunfire", to false.
2. When 0x00571540 on that memory with 20000 is true (the last shot was within 20 seconds):
   1. When the same call with 2000 is true, "reset the extra time" is expanded: +0x04 becomes 1000.
   2. The distance from the character's position (+0x64) to the memory's position (+0x08): the
      difference is formed z, y, x and the squares summed x, y, z; the square root is stored in the
      argument's own stack slot (the character pointer is already in a register).
   3. When the distance is less than 100.0 (0x0072FA40): "reacting" becomes true (between the pushes and the
      call), and the probability is 0.2 (0x007495EC) plus 0.6 (0x00747680) times the ramp of §5 called with
      (15.0, 2.0, the distance).
3. The game time is read. 0x0052C360 on the shared integer gives its value. When the game time is less
   (signed) than that value plus the extra time minus 1000, return.
4. A random float is drawn. When it is greater than the probability, return; when it is less or equal, go on.
5. 0x0049BA80 (caller cleans up) with (the address of a local vocal record, "shotat_00" when reacting else
   "harassed_00") builds the record; the frame state becomes 0. The record's word at +0x10 is set to 1
   (high priority).
6. 0x00571F50 on the character with the record's address (request the line). 0x0057C4B0 on the character
   with (the shared integer, 2000): the second value is a default the material does not write.
7. The extra time (+0x04) is doubled (added to itself). The frame state becomes −1 and 0x0041A6E0 destroys
   the record.

## 10. 0x004FE970: `AIBehavior`, "find or create the line-of-sight entry"

One argument, the character id; the callee removes 4 bytes. Returns the entry pointer. No exception frame.

1. 0x004FE930 with the id (find the entry). When the result is not null it is returned.
2. Otherwise `AllocateInHeap` (caller cleans up) with (0x78, 10). When the result is not null, the entry's
   constructor is expanded on it, in this store order: bit 0 of the byte at +0x0C cleared (has sight); +0x10
   and +0x14 zero (time stamps); +0x00 the id; +0x20, +0x1C, +0x18 zero (position); +0x2C, +0x28, +0x24 zero
   (my position); +0x48, +0x4C and +0x70 zero (three pointers of the ray result); +0x04 −1 (ticket).
3. 0x004C04D0 on the table (+0x88) with the pointer (also when the allocation gave null) inserts it. The
   pointer is returned.

## 11. 0x004FE9E0: `AIBehavior`, "update a line-of-sight entry" (the form that takes the entry)

Seven arguments: the entry, the other character, "has sight" (bool), the current time, the address of a
position, the confirmed-facing value, "source is a ray cast" (bool); the callee removes 28 bytes. No exception
frame. Locals: a smart position (0x14 bytes) and a short text record (the "sense data").

1. My character: `LookUpHandle` of +0x84, kept in a stack local (not tested for null).
2. The entry's last-update time (+0x14) takes the current time.
3. When the entry's "has sight" bit (bit 0 of +0x0C) differs from the argument:
   - when the argument is true and "source is a ray cast" is false: the candidate is the current time minus
     the class static at 0x007C8B7C (2000). The larger of the time stamp (+0x10) and the candidate is
     kept: when the time stamp is less than the candidate (unsigned), the candidate; otherwise the time
     stamp. The bit is cleared;
   - otherwise the bit takes the argument and the candidate is the current time.

   The time stamp (+0x10) is stored from the candidate in both cases.
4. When the argument "has sight" is true: the position (+0x18) is copied from the argument and "my position"
   (+0x24) from my character's position (+0x64).
5. When the bit is now set and "source is a ray cast" is true, the senses below are posted. Each post is a call
   to 0x00506AC0 on `this` with seven values: (sense type, the address of the smart position, range, the
   other character, a type text, a data text, a stagger-time pointer); the last is a default (null) that the
   material does not write. The smart position is the given position with the object id and the last word
   0: for the first three posts its five words are stored in place, later ones call 0x00401190 with the
   position's address.
   1. Type 4, range 50.0.
   2. When 0x00572690 on the other character (crouching): type 5, range 15.0.
   3. When 0x005727A0 (melee attacking): type 0x0C, range 50.0; otherwise, when 0x005754E0 (hit by a melee
      attack): type 0x0D, range 50.0.
   4. §6 is called with (my character, the other, the address of the "source is a ray cast" argument slot as
      "aiming", the address of the "has sight" argument slot as "gun up"); both slots are set to false
      first. When it returns true and the confirmed-facing value is 0:
      - type 6, range 20.0;
      - when 0x00576A30 (a gun is visible): type 7, range 20.0;
      - when 0x00575670 with 5 (the chainsaw is equipped): type 0x28, range 20.0;
      - when "aiming" is set and either the other is the main character (0x004019A0) or its alert status
        (+0xAC) is at least 4: when "gun up" is set, the sense-data text starts empty; the key of "Head" is
        made by 0x006DC230 ("Head", 0) and kept in the "aiming" slot; when the other is the main character
        and 0x00572D00 equals that key, the text is set to "headshot" (0x0041EAC0); type 8 is posted with
        the text's address as data. Then, whether or not the gun is up, type 9 with the literal "headshot"
        as data.

All posted data texts other than these are null; the type text is always null.

## 12. 0x004FED60: `AIBehavior`, "last character position" (the form that takes a character)

Arguments: a hidden pointer to the result vector, the character, "position with sight" (bool); the callee
removes 12 bytes. No exception frame.

1. The table's count (the 16-bit value at +0x90) is sign-extended. A counter runs from 0 while less than the
   count; the entry is read at the counter's low 16 bits, sign-extended, from the array at +0x88; the loop
   stops at the first entry whose id (+0x00) equals the character's id (+0x10, read once before the loop).
2. When none matches, or the matching entry read again is null, the result is the static zero vector at
   0x008236BC.
3. When "position with sight" is true, the result is the entry's position (+0x18).
4. Otherwise, when the entry's "has sight" bit is set, the result is the character's position (+0x64).
5. Otherwise the perception time is 4000 minus the truncation of (the perception tunable, +0x54, times
   −12000.0, the float at 0x0073ECE0); when the game time minus the entry's time stamp (+0x10), compared
   signed, is less than it, the character's position; otherwise the entry's position.

The truncation's control word and value use the two argument slots. The material writes 4000 plus the
truncation of 12000.0 times the tunable.

## 13. 0x004FF860 and 0x004FF8A0: `AIBehavior`, "allow the engage stop" and "allow the engage move"

Each takes the process data and the current time (not used); the callee removes 8 bytes; returns a bool. No
frame. Each is the "allow engage movement control" member expanded in place, with its bool argument fixed.

1. When the process data's "movement has been set" byte (+0xFF) is not 0, return false.
2. When 0x00673C00 on the cover state (+0x2AC) is not 0 (not "not in cover"), return false.
3. When the "move asked for by a task" byte (+0x54E) is not 0, return false.
4. Only in 0x004FF8A0: 0x0050C190 on the steering avoidance state (+0x17C) gives the time since avoidance
   was active; when it is less than 5.0 (0x00764544), return false.
5. Return true when 0x005729B0 on the character (the process data's +0x00) is false.

## 14. 0x004FA000: movement step when no intention is set

`AIBehavior` member. One argument, the per-frame process record (pointer); the callee removes 4 bytes. No
exception frame. Twenty bytes of stack locals: a direction vector and a speed record.

1. The record's +0x04 is the motion arbitrator. 0x0051EBA0 on it gives the current intention.
2. When bit 0x08 of the intention's byte +0xB9 is set (it has a facing):
   1. the intention's facing direction (+0x5C, three floats) is copied to a local, its y is set to 0, and
      `NormalizeSafe` (0x006605D0) is called on it; the returned length is dropped from the FPU;
   2. a speed record is built in the other local by 0x00570980 with (1, 0, 0) pushed last first (so the first
      argument is 1);
   3. 0x0051EA60 on the arbitrator with (2, address of the direction local, address of the speed local).
3. Otherwise the direction used is the wall normal at +0x1F0 when the "facing a wall" byte +0x554 is not zero,
   else the intention's +0x50 (the intention is fetched again with 0x0051EBA0). The speed record is built the
   same way, then 0x0051EA60 on the arbitrator with (2, that direction's address, speed local).
4. Both paths end by writing 0 to +0x118, +0x114 and +0x110 in that order (the stored move direction).

Note: The game reads +0x1F0 here and the store that fills it (0x00507DBA) also writes +0x1F0; LAYOUT-AIBehavior
has been corrected to match (the record before it at +0x1E8 is two words, not a vector).

## 15. 0x004FC040: is the weapon aimed at the target

`AIBehavior` member, `const`. One argument, the process record; returns a byte; the callee removes 4 bytes. No
exception frame. The answer starts as true (kept in a register) and only the "too far off" exits return false.

1. The character is the record's +0x00. 0x005729B0 on it asks "in the fixed fifty-calibre gun". When true:
   1. the mounted gun is the record's +0xD0; 0x0060FB50 on it with the address of a local vector fills the
      gun's direction;
   2. x and z are each multiplied by −1.0 (0x0073EA9C), y is set to 0 (the store of 0 to y happens between
      the x and z products), then `NormalizeSafe`;
   3. the error-free aim direction (the record's +0xC4, three floats) is copied to a second local, its y set
      to 0, then `NormalizeSafe`;
   4. the dot is summed z first (aim z times gun z), then x (gun x times aim x), then y; when the dot is less
      than 0.92 (0x0073EA94) the result is false, otherwise true.
2. Else when the character's visual-detail flags (+0x1A8) have any of bits 0x20 and 0x40 set: true.
3. Else when the cover state (+0x2AC) is "in cover, shooting" (its one-word state getter 0x00673C00 returns
   4): the weapon is the record's +0xD0; its direction (+0x54..+0x5C) is negated (z and x; y is set to 0),
   then `NormalizeSafe`; the aim direction is handled as in step 1.3; the dot is summed z, x, y and compared
   with 0.92 as above.
4. Else when the weapon (+0xD0) is null: true.
5. Else the three negated weapon direction parts are loaded, then the threshold is chosen: −1.0 when the
   record's vehicle (+0x48) is not null; else 0.92 when the distance to the target (+0x9C) is greater than
   2.0 (0x00764008); else 0.5 (0x007644EC). The dot with the aim direction is not normalised and has no y
   cleared; it is summed z, y, x. When the dot is less than the threshold: false; otherwise true.

Game versus material: in a vehicle the threshold is −1.0, so the test never fails there.

## 16. 0x004FC950: find the look-ahead position on the path

`AIBehavior` member. Two arguments: the process record and a fraction along the current segment (float). The
callee removes 8 bytes. No exception frame. Writes the record's +0x4C, +0x50, +0x54 (the look-ahead
position).

1. The distance to look ahead: the character's engine object (character +0x1AC), 0x004063B0 on it (its
   locomotion speed), times 0.8 (0x0073EA84). When 1.0 is less than that product the product is kept,
   otherwise 1.0.
2. The look-ahead is reset to 1.0 when any of these holds, tested in this order:
   - the collision adjustment vector from 0x00572EE0 on the character has a horizontal squared length (z
     squared plus x squared) greater than 1e-05 (0x0073EAAC);
   - the engine object's fall vector (+0x15C, three floats) has a squared length greater than 1e-05;
   - the steering avoidance state (+0x17C) is active (0x0050BCA0);
   - the "stuck" byte +0x552 is not zero.
3. The path is at +0x9C: node array pointer at its +0x04 (20-byte nodes, position at the start), 16-bit
   count at its +0x0C. The current node is the signed byte +0x544 minus one, used as a 16-bit index.
4. Loop while the remaining look-ahead is greater than 0, the current node is less than the count minus one,
   and the current node is at most the byte +0x544 (re-read each pass):
   1. the segment vector is next node minus current node; its length is the square root of the squared parts
      summed z, y, x;
   2. what is left on the segment is (1.0 minus the fraction) times the length; the step taken is the smaller
      of that and the remaining look-ahead (when "left on segment" is less than the remaining, it is taken);
   3. the remaining look-ahead loses the step;
   4. the new fraction is the old fraction plus step divided by length, then raised to 0 when negative;
   5. the record's look-ahead position is the current node plus the new fraction times the segment vector
      (stored z first, then x, then y);
   6. the fraction (kept in the argument slot) is set to 0 and the current node moves on by one.

## 17. 0x004FCBD0: update the path look-ahead position

`AIBehavior` member. One argument, the process record; the callee removes 4 bytes. No exception frame.

1. The node index is the signed byte +0x544. The first node tried is that index minus one, made 0 when
   negative, done without a branch (a sign mask).
2. The best node starts at −1 and the best squared distance at the largest float (bits 0x7F7FFFFF). The
   character position (record +0x08, three floats) is copied to a local.
3. Loop while the node is less than the path count minus one and the node minus the index is less than 4
   (path array as in §16):
   1. v is next node minus this node; w is the position minus this node;
   2. c1 is w dot v and c2 is v dot v, both summed z, y, x with w's part first; the fraction is c1 / c2;
   3. when c1 is at most 0 the distance is w's squared length; else when c2 is at most c1 the distance is
      the squared length of the position minus the next node and the fraction becomes 1.0; else it is the
      squared length of the position minus (this node plus fraction times v);
   4. when the distance is at most the best: the best node becomes this node plus one, the best distance
      becomes the distance plus 1e-05, the best fraction becomes the fraction.
4. The low byte of the best node is stored at +0x544.
5. §16 is called with (record, best fraction). When the loop never ran the fraction is an unset local.

## 18. 0x004FCEB0: next frame's look-ahead position

`AIBehavior` member. Five stack values: the hidden result pointer, the process record, the motion vector
pointer, the speed record pointer, the seconds (float). The callee removes 20 bytes. Returns the result
pointer.

1. A local speed record is made: its first word copied from the given one, its float the given speed times
   the random speed factor at +0xFC.
2. 0x00572680 on the character turns that record into a speed s.
3. The result is computed as: (record position +0x08 plus motion times 0.2 [0x007495EC]) plus (motion times
   s) times the seconds. Each part is done x, y, z.

## 19. 0x004FCF80: check the move for unsafe ground (water) and set the intention

`AIBehavior` member. Five arguments: the process record, the seconds, the motion vector pointer, the speed
record pointer, and an unused fifth. The callee removes 20 bytes. Returns a byte: true when the move was
asked for.

1. 0x00572E30 on the character ("is swimming") is stored in the record argument's slot after the record is
   read.
2. §18 is called with (address of a new-position local, record, motion, speed, seconds).
3. When swimming: go to step 6.
4. The ocean object is looked up through the handle at 0x0082FF0C with 0x004BF5D0 (it is looked up again
   each time it is used, up to four times); when null, go to step 6. Its virtual slot +0xB8 must give true
   (visible) or go to step 6.
5. Water test:
   1. cache: when bit 0 of +0x43C is set, the squared distance from the record position to +0x464 (parts
      summed z, y, x) is less than 0.01 (0x0072FA30), and the dot of +0x470 with the motion (z, y, x) is
      greater than 0.9 (0x0075F8FC): the move is into water.
   2. else, when the record's y is at most the sea level (0x005E0130 on the ocean) minus 1.0 plus 1.0 (both
      steps are kept): 0x004251E0, caller clean-up, with (new-position address, address of a height
      [stored in the record argument's slot], 1, 3.0). False means water. True means water when the height
      is less than the sea level minus 1.0 and less than the new y minus 0.001 (0x0073CB48).
   3. When water: the velocity record reached through character +0x1AC, then +0x178, then +0x10C (six words)
      is set to zero; bit 0 of +0x43C is set; +0x464 takes the record position; +0x470 takes the motion;
      return false.
6. Moving: a local speed record is made as in §18 step 1; 0x0051EA60 on the arbitrator (record +0x04) with
   (2, motion, local speed); bit 0 of +0x43C is cleared; +0x110 takes the motion; return true.

## 20. 0x004FD570: check for a stumble

`AIBehavior` member. Three arguments: the current time (unsigned milliseconds), the frame time (float), the
minimum stumble period (int). The callee removes 12 bytes. No exception frame of its own beyond the static
guard (handler 0x00710885 covers the guarded build).

1. A function static int (0x008236C8, guard bit 1 of 0x008236CC) is built once as the console int variable
   "gAvgTimeBetweenStumbles" (0x004920B0, default 0) minus the minimum period.
2. The chance is 1000.0 (0x0072F9B4) divided by that static as a float, times the frame time; it is kept in
   the minimum-period argument slot.
3. When a random float (0x004C10F0) is at most the chance:
   1. a name object is made in that same slot from "stumbleState" (0x00668440);
   2. the character is looked up from +0x84; 0x00576FC0 on it with (address of the name, the word at
      0x00825B3C, 0);
   3. the name is destroyed (0x005E1BB0).
4. In all cases +0x4A4 takes the current time plus the minimum period.

Game versus material: step 4 uses the minimum period argument directly; the static only drives the chance.

## 21. 0x004FD660: where to aim at the target

`AIBehavior` member. Two stack values: hidden result pointer, process record; the callee removes 8 bytes.

1. The result starts as the record's +0x58 (three floats, the target position).
2. The target is looked up from +0x224. When it is in a vehicle (0x005755D0) and seated (0x00572890): the
   vehicle position (+0x64 of the vehicle) is used; the active object (0x00636650), its engine at +0x48,
   0x004D0B10 on that, and the float at +0x10 of the result times 0.3 (0x0073050C) is added to y.
3. Else, when the record's byte +0xF9 is zero: the joint position from 0x00572480 with joint 11 on the
   target, minus the target position, is added to the result.

## 22. 0x004FD760: update "press fire"

`AIBehavior` member. Two arguments: the process record and the "press fire" wish (byte). The callee removes 8
bytes. Returns a byte. No exception frame.

1. The time is the game clock (global 0x0080AC04, its +0x2C), unsigned. "Automatic" is true when the weapon
   template (record +0xD4) is not null and its byte +0x38 is not zero. The aggression is +0x4C.
2. The aggression is replaced by 1.0 when the distance (+0x9C) is less than 3.0 (0x0073EA7C); or when the
   record's vehicle (+0x48) is null, the engage target (+0x224) looked up is in a vehicle (0x00572880) and the
   distance is less than 8.0 (0x0073EA80).
3. When the record's vehicle is not null, its type (+0xC8) is 3 and the weapon is automatic: return true.
4. When the melee byte (+0xFB) is zero, the template is not null and its firing period (+0x28) is at most
   300, the burst field +0x270 (signed) decides:
   1. negative: when the time is less than its negation (unsigned) return false; otherwise it becomes 0 and
      the wish is returned;
   2. positive: when the time is at most it, return the wish; otherwise a random float times ((1.0 minus
      aggression) times 1000.0 [the static float at 0x007C8BA4] plus 200.0) is truncated to t, and the field
      becomes −200 minus t minus the time; return the wish;
   3. zero: when the wish is false return it; otherwise the field becomes the time minus trunc(random times
      −300.0) plus 200; return true.
5. Otherwise: melee returns the wish; a null template returns the wish; when the time is at most the field or
   the wish is false, return false. Else:
   1. the static float at 0x007C8BA8 (starts 4.0) is lowered to 1.5 when 1.5 is less than it, and written
      back (so after the first pass it stays 1.5);
   2. the period as a float is kept; a = trunc(random times (factor minus 1.5) times (1.0 minus aggression)
      times period); b = trunc(random times period times −0.5), with a second random draw;
   3. the field becomes a minus b plus the period plus the time; return true.

All truncations change the FPU control word to chop and restore it.

## 23. 0x004FB9E0: process "mercy"

`AIBehavior` member. Two arguments: the process record and the current time (unused). The callee removes 8
bytes. Exception frame (handler 0x007107E8) for the animation name local.

1. The stimulus "get the response event id" is expanded: the stimulus record is at +0x39C. When 0x0050C1E0 on
   it is true (no stimulus), or the byte +0x56F is not zero, return. The id is the record's first word (read
   with the one-word getter 0x00673C00); when 0, return.
2. "Get the response type" is expanded with its own "has an active stimulus of this id" test: the same two
   tests again, then the first word must equal the id; else return. 0x0051EBA0 on the stimulus record gives
   the table event; the low four bits of its byte +0x03 must be 11 (the "mercy" reaction), else return.
3. 0x004FAEC0 (set the response handled, a real call) on `this` with the id.
4. The character is the record's +0x00. When its animation priority (0x00572250) is less than the reaction
   priority (the int at 0x007CF5A8, signed), return.
5. A name object is built from "mercy" (0x00668440) in the record argument's slot; the frame state becomes 0;
   0x00576FC0 on the character with (address of the name, the reaction priority, 0). The last 0 is a default
   argument the material does not write. The frame state becomes −1 and the name is destroyed (0x005E1BB0).

## 24. 0x00500190: process melee

`AIBehavior` member. Three arguments: the process record, the current time (unused), the "attack" wish
(byte). The callee removes 12 bytes. Exception frame (handler 0x0071096F) for the three static key builds
and the animation name.

1. When the record's melee byte (+0xFB) is zero, return.
2. The engage target is looked up from +0x224 (0x00443A00, caller clean-up); when null, or its alert status
   (+0xAC) is 0 (dead), return.
3. The character is the record's +0x00; when 0x00572E30 (swimming) is true, return.
4. The priority is 0x00572250 on the character. The static "attacks enabled" byte is at 0x007C8BE4 (starts
   1). "Can attack" is true when enabled and the priority is at least the int at 0x007CF5B4 (signed).
5. When enabled and not "can attack": go on only when the priority is at least the int at 0x007CF5AC, the
   character's byte +0x165 is zero (not knocked down), and 0x005727F0 on the character is true; else
   return. When not enabled: return.
6. The target's weapon comes from 0x00575CE0; when not null, 0x0060D710 is called on it and the result is
   thrown away (the material's "target has a chainsaw" value is computed but never used; the game keeps the
   call).
7. When "can attack" is false or the wish is false, return.
8. Three function static keys under one guard word (0x008236F8, bits 1, 2 and 4, each tested and set in
   turn): "PUNCH" into 0x008236F4, "BAT" into 0x008236F0, "CHAINSAW" into 0x008236EC, each made by 0x006DC230
   with (text, 0), caller clean-up; frame states 0, 1, 2 during the builds, −1 after each.
9. The key is the chainsaw one when the record's weapon type (+0xD8) is 5; else the bat one when the weapon
   (+0xD0) is not null; else the punch one.
10. "Set the last melee attack target" is expanded: 0x004BF5B0 on +0x254 with the target.
11. A name object is made from the key (0x006ECD80) in an argument slot; frame state 3; 0x00576FC0 on the
    character with (name address, the int at 0x007CF5B0, 0); the result goes to +0x358; frame state −1; the
    name is destroyed (0x005E1BB0).

## 25. Identified but not yet written

- 0x004F8070 (706): the tree-creating task's "create an action using a method". Uses a scoped heap with a
  function static, the script call 0x00492520, the "create and skip" factory 0x00529D70 and three uses of
  the condition factory 0x0052E630 with reference-counted results. Not yet written.
- 0x004FAF50 (455): an `AIBehavior` path member that uses 0x0044CEC0 and a 0.4 tolerance; name not settled.
  Not yet written.
- 0x004FBAD0 (848): process taunt (uses "Taunt", "Flank" and "combatattack_00"). Not yet written.
- 0x004FBE20 (540): process engage dialogue (uses "combatdefend_00"). Not yet written.
- 0x004FC240 (1,280): an `AIBehavior` movement member, probably "move away from a position"; not settled. Not
  yet written.
- 0x004FE060 (888): starts the combat or idle behaviour through the command sequencer; called from the
  decision-tree runner. Not yet written.
- 0x004FF1B0 (543): an `AIBehavior` member with four handle look-ups, three calls of 0x0050CB90, one of
  0x0050CC10 and one of 0x004FF030; name not settled. Not yet written.
- 0x004FFC10 (1,396): set up the weapon members. Not yet written.
- 0x00500390 (2,348): work out the aim error vector (several console float statics for accuracy). Not yet
  written.

## 26. What to check first when building

- §14: the wall normal is read at +0x1F0; LAYOUT-AIBehavior's +0x1F4 is wrong for this build.
- §15: in a vehicle the threshold is −1.0, so the test always passes there; the plain weapon path does not
  normalise and does not clear y.
- §16 and §17: the index byte +0x544 is signed; §17 calls §16 with a fraction that is unset when its loop
  never runs; the best distance is stored with 1e-05 added.
- §19: the sea level test keeps "minus 1.0 plus 1.0"; the ground-height call has two default values pushed
  (1 and 3.0) and is caller clean-up; the "is swimming" result and the height share the record argument's
  slot.
- §20: the static is built once from a console variable minus the first call's minimum period.
- §22: the static factor at 0x007C8BA8 is written back to 1.5; the time sums are written as subtractions of
  negative products.
- Members expanded in place: "add an action" (§1), "desirable before execution" and "retire the active task"
  (§2), the response id and type look-ups (§23), "set the last melee attack target" (§24).
- Default arguments the game pushes: the trailing 0 of the play-animation call (§20, §23, §24), the null
  stagger pointer of the sense post (§11).
- Real calls kept although their results are unused: the target weapon's type in §24.
