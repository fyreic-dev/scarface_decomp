# SPEC-125: pedestrian steering update, target sets, action-factory builders, shared ints, corpse beacons and the taunt broadcast: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the AI sources and headers: pedestrian
navigation, the script bindings for behaviours, tasks and cover objects, the target-set files, the action
factory and shared-int files, the structured-action tasks and the decision tree). Every step was then read again
in the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for this page;
nothing here is confirmed by a match.

Names used: class names are the game's run-time type names; member names already in the repository are used as
they are; everything else is given by address. "Slot N" is a virtual call through the table at byte offset N.
Where a callee is said to "remove its own arguments" it ends with a return that pops them; otherwise the caller
moves the stack pointer back.

## The list

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x005225F0 | 777 | pedestrian navigation | shared update step: pick a steering direction | S |
| 2 | 0x00522BF0 | 196 | console function (behaviour bindings) | notify every listener of a sense event | S |
| 3 | 0x005230E0 | 139 | script argument reader (engine template) | fetch the next argument as a vector | N |
| 4 | 0x00527390 | 996 | `AttractPointTemplate` (task bindings) | register its script methods | S |
| 5 | 0x00527CE0 | 95 | cover-object bindings, file-local | set a cover type from a number or a label | S |
| 6 | 0x00527F50 | 162 | cover-object bindings, file-local | report the angle range as text | S |
| 7 | 0x00528340 | 202 | console function (target-set bindings) | add a target-set filter | S |
| 8 | 0x00528500 | 844 | `TargetSet` | pick a target | S |
| 9 | 0x00528870 | 145 | `TargetSetManager` | make a new target set | S |
| 10 | 0x005289B0 | 212 | `TargetSetManager` | offer a new possible target to every set | S |
| 11 | 0x00528B30 | 374 | `TargetSetManager` | add a filter to a set | S |
| 12 | 0x00528D10 | 711 | target-set module | update | S |
| 13 | 0x00529A50 | 131 | action factory | trigger dialogue and write its sample duration | S |
| 14 | 0x0052A300 | 145 | action factory | send a stimulus with a stagger time | S |
| 15 | 0x0052A590 | 174 | action factory | run a child only if a condition holds | S |
| 15 | 0x0052A640 | 174 | action factory | run a child only if a condition fails | S |
| 16 | 0x0052A8E0 | 219 | action factory | try to reach a looping state | S |
| 17 | 0x0052A9C0 | 132 | action factory | run an action while making sure of a state | S |
| 18 | 0x0052ABD0 | 241 | action factory | move towards a point with a hold-off margin | S |
| 19 | 0x0052ADC0 | 385 | action factory | deliver dialogue and wait for it to end | S |
| 20 | 0x0052C040 | 119 | shared-int table | constructor | S |
| 21 | 0x0052C0C0 | 165 | shared-int table | make a new entry | S |
| 22 | 0x00530D60 | 293 | `CorpseBeacon` (a static member) | good-samaritan status of a character | S |
| 23 | 0x00530EC0 | 178 | ID array with allocator (engine template) | copy constructor | N |
| 24 | 0x00530FF0 | 132 | `CorpseBeacon` | note a character that knows about the corpse | S |
| 25 | 0x00531310 | 103 | `CorpseBeaconManager` | try to make a beacon for a character | S |
| 26 | 0x00531770 | 299 | `CorpseBeacon` | constructor | S |
| 27 | 0x00531BA0 | 208 | `CorpseBeaconManager` | destructor | S |
| 28 | 0x00531C70 | 305 | `CorpseBeaconManager` | constructor | S |
| 29 | 0x00532E40 | 107 | `AITask_IdleChatAbstract` (a static member) | conversation distance | S |
| 30 | 0x00532EE0 | 115 | `AITask_IdleChatAbstract` (a static member) | set a suppression timer | S |
| 31 | 0x00536690 | 665 | `AITask_TauntResponse` (a static member) | pass the player's line on to listeners | S |
| 32 | 0x00537C60 | 46 | decision tree | index of a node | S |
| 33 | 0x00537CA0 | 61 | decision-tree state stack | recursion depth | S |

S = in the material with file and function; N = not in the material; R = already on another page (none here).

## 0. Layouts used

- pedestrian navigation: +0x00 and +0x04 start and end of the lure list (empty when equal), +0x08 its
  ring base, +0x0C its ring end; +0x24..+0x2C an aim direction that overrides the computed one; +0x50 the
  walking mode (1 = the slow mode); +0x54 a float that, when above zero, turns the override on; +0x58 an
  argument for the lure lookahead; +0x5C the owning character; +0x60 the state (2 is checked); +0x80 and
  +0x83 bytes cleared on some paths.
- Character fields used here: +0x54..+0x5C facing (x, y, z), +0x64..+0x6C position (x, y, z), +0xD8 the
  behaviour handle, +0x1AC the ground mesh query object, +0x514 a default target id.
- `TargetSet`: +0x20 + i×16 is filter i: +0 priority (byte), +1, +2, +3 three type bytes, +4, +8, +0x0C three
  keys. +0x60 + i×4 the game-set handle of filter i. +0x70 the filter count (byte). Four filters at most.
- `TargetSetManager` (singleton at 0x00824978): four entries from +0x04, eight bytes each: +0 key, +4 handle.
- target-set module: +0x00 set handle, +0x04 chosen target id, +0x08 choice time, +0x0C override start time,
  +0x10 current sequence id, +0x14 pick type, +0x18 override flag (byte).
- shared-int table: +0x00..+0x08 array begin, end, capacity end; +0x0C allocator object; +0x10 next index to
  hand out; +0x14 eight. Each entry is eight bytes: +0 value, +4 user count (byte), +5 redirect flag (byte).
- `CorpseBeacon` (0x50 bytes): +0x00..+0x14 six words, +0x20 a count of three, +0x24 a word, +0x28 a flag,
  +0x2C array (begin, end, capacity end, allocator at +0x38), +0x3C array of known ids (allocator at +0x48).
- `CorpseBeaconManager`: one array of beacons (begin, end, capacity end, allocator).
- Array with allocator object, used many times below: the allocator comes from
  `radMemoryGetAllocator`; its slot 0 adds a reference, slot 1 drops one, slot 4 allocates (size, alignment),
  slot 5 frees.

## 1. 0x005225F0: pedestrian navigation, shared update step

Arguments: a position (pointer to x, y, z), a "fleeing" flag (int-sized) and a result direction (pointer);
the callee removes twelve bytes. Returns 0, 1 or 2.

1. Take the owner from +0x5C. Ask the ground mesh test 0x004027C0 (on owner+0x1AC) about the position. If it
   gives null, write zero into the result in the order z, y, x and return 2.
2. If +0x60 is 2 and 0x00573230 (is the owner on a sidewalk) says no: call 0x005207C0(position, result),
   clear byte +0x83 and return 1.
3. If the lure list is empty, make a new lure in place: build a two-word local with 0x004014A0(owner), build a
   filter local whose only word is the table 0x0074125C, and call 0x00520CC0(&filter, &pair). The filter's
   stack slot is used later for the aim's x.
4. If the list is still empty: when on a sidewalk, clear byte +0x80, copy the owner's facing into the result and
   return 0; otherwise call 0x005207C0(position, result), and if +0x50 is 1 also call 0x00521720; return 1.
5. Otherwise clear byte +0x80 and call 0x00521760 with 0.0.
6. Lookahead is 1.0 when +0x50 is 1, else 0.1 (0x3DCCCCCD). Find the first lure: if (ring end − start) / 4 is
   above zero take the word at +0x00, else the word at +0x08 minus four times the count. Call
   0x0051A750(&temp, owner, +0x58, lookahead).
7. Aim = temp − position, with the aim's y stored as zero first. Distance = square root of the sum z², y², x²
   in that order; it is kept in the "fleeing" argument's stack slot. Normalise the aim with
   `math::Vector::NormalizeSafe`. Call 0x0051F5F0(distance), then 0x00521F80(&aim, distance).
8. If the float +0x54 is above 0.0, the aim becomes +0x24..+0x2C. Call 0x00521380(position, &aim).
9. Copy the owner's facing, set its y to zero and normalise it; set the aim's y to zero and normalise it.
   Negated aim = aim × −1.0 (0x007495E8). Call 0x00660770(&negated, 1e-5) on the facing copy.
10. If that says equal, the result is (−z, y, x) of the aim (a right-angle turn) and the function returns 0.
11. Else factor = 1.0 (0x00763FFC) when fleeing, 0.3 (0x0073050C) otherwise; aim = facing + aim × factor
    (facing is the first operand), normalise with 0x00660640, copy into the result, return 0.

## 2. 0x00522BF0: console function, sense event to every listener

Arguments (cdecl): count and text list.

1. Sense type = `atoi` (import 0x0072F1F0) of text 1. Position = 0x004C11A0 of text 2 into a local. Range =
   0x004C0880 of text 3, kept in the list argument's slot; it is read back before the stack is moved back by
   four.
2. Look up text 4 with the find-object call (second argument 0) and cast it, checked, to `CharacterObject`.
3. Text 5 when the count is at least 6, else null; text 6 when the count is at least 7, else null.
4. Build a 0x14-byte position record: a zero word, x, y, z, a zero word.
5. Call 0x004FA690 to build a 16-byte value straight into the outgoing argument area (the count slot holds the
   stack pointer for this).
6. Call 0x005084A0(sense type, &record, range, character, text 5, text 6, the 16-byte value). The caller moves
   the stack back by 0x28.

## 3. 0x005230E0: fetch the next script argument as a vector (not in the material)

From the game alone: decrements the argument count at 0x00811FE8 and steps the list pointer 0x00811FE4. With at
least three left it converts text 2 with 0x004C11A0. Otherwise, when the defaults pointer 0x00811FE0 and what it
points at are both non-null, it copies three words from there; else it calls 0x004BFBE0 on the result.

## 4. 0x00527390: `AttractPointTemplate`, register script methods

For each method, in the material's order: allocate 0x10 bytes with `AllocateInHeap` (alignment 4); when that
gives non-null, build the wrapper with the constructor that fits the argument shape (0x00526A60 one text,
0x00446C20 one float, 0x00526940 one int, 0x00526B80 two ints, 0x00526BF0 three ints, 0x00446280 none), else
use null. Then call 0x00492270(class text, method text, the empty text 0x0072FC64, wrapper, the empty text,
argument count + 2, argument count + 2). Each call pushes its own copy of the text "AttractPointTemplate". The
usage texts of the material are all the empty text in the game. The caller moves the stack back by 0x24 per
pair of calls; the last call by 0x1C. The wait-when-busy setter is the folded body 0x00436610; the tolerance and
retry-suppression setters are 0x00517CD0 and 0x00517CE0.

## 5. 0x00527CE0: cover object, set a type from a number or a label

Arguments: the object and a text.

1. `strtol` (import 0x0072F1CC), base 10, writing its end pointer into the text argument's slot.
2. If the end pointer moved, call 0x0051C030 on the object with the number and stop.
3. Otherwise a found flag starts as the low byte of that same slot (not set on purpose). Walk four rows of the
   table at 0x007CB40C (value, label): CROUCH_STAND_TO_SHOOT, STAND_LEAN_LEFT_TO_SHOOT,
   STAND_LEAN_RIGHT_TO_SHOOT, NONE. Compare with `stricmp` (import 0x0072F244); on a match note the value and
   set the flag. The loop never stops early.
4. If the flag is set, call 0x0051C030 with the noted value.

## 6. 0x00527F50: cover object, angle range as text

1. Spread = 0x0051C0A0. Get the target direction with 0x0051C050 into a local.
2. Angle of the object's facing = 0x004BED80(x, z), stored in the object argument's slot; angle of the target
   direction the same way.
3. Difference = target − object, wrapped by 0x0040B330(−π, π, difference).
4. First convert (wrapped + spread) × 57.2958 (0x00732E18) with 0x004C1230, then (wrapped − spread) ×
   57.2958.
5. Return 0x004C0D70("%s %s", the minus text, the plus text).

## 7. 0x00528340: console function, add a target-set filter

1. Key of text 1 with 0x006DC230(text, 0). Ints with `atoi` through a register that holds the import address.
   The priority is kept in the list argument's slot.
2. Types two and three start at −1 and keys two and three at zero, all in registers. When the count is above
   6 read type two and key two; when above 8 read type three and key three.
3. Call 0x00528B30 on the singleton 0x00824978 with eight arguments (§11). The caller moves the stack back
   after each group of calls.

## 8. 0x00528500: `TargetSet`, pick a target

Arguments: the character, the pick type and an out pointer for the id; the callee removes twelve bytes.

1. Build a bit field of filters that have objects. For each filter's game set, walk its objects: when an object
   fails slot 0x90 remove it with slot 0x78 and do not step the index (a 16-bit index).
2. Sum the priority bytes of the marked filters. Roll a score with the in-place truncation shape (store the
   control word, set rounding to chop, store as int, restore). Walk the marked filters adding priority; pick
   the first whose running sum is above the score. The set is `LookUpHandle` of +0x60 + i×4.
3. If none is picked, or the set is null, write zero to the out pointer and return.
4. Pick type 1 (random): index = `_ftol2` (0x0070297C) of a roll over the count, taken as 16 bits.
5. Pick type 0 (closest): best = the largest float (0x00732B88). The loop is written out four at a time, then the
   remainder. Distance² = dx² + dz² + dy² in that order, each d = object − character (positions at +0x64).
   Strictly smaller replaces the best.
6. Other types write nothing. The type argument's slot holds the distance; the object pointer's slot holds the
   count.

## 9. 0x00528870: `TargetSetManager`, make a new target set

Argument: a key; the callee removes four bytes.

1. Find the first of four entries whose `LookUpHandle` of the handle word gives null. None: return 0.
2. Store the key into that entry first. Then `AllocateInHeap`(0x74, the static at 0x007CB5F4, which is 10).
   Non-null: `TargetSet::TargetSet`(0, 10).
3. Assign it into the handle with 0x004BF5B0. Call slot 0x1C on `LookUpHandle` of the handle. Return
   `LookUpHandle` of the handle again.

## 10. 0x005289B0: `TargetSetManager`, offer a new possible target

Arguments: the target and a type number; the callee removes eight bytes. Three small wrappers (0x00528AC0,
0x00528AD0, 0x00528AE0) pass 0, 1 and 2.

1. If the target's slot 0x90 says no, return.
2. For each of four entries (counted down), when `LookUpHandle` gives a set: take it again and loop its
   filters (count byte +0x70). For each of the three keys of a filter: when the key is non-zero and the type
   byte beside it equals the type, and 0x00444870 (is the target of this key) says yes, call slot 0x74 on
   `LookUpHandle` of that filter's set handle with the target. No cast is done on the set.

## 11. 0x00528B30: `TargetSetManager`, add a filter to a set

Eight arguments: set key, priority, three types, three keys; the callee removes 0x20 bytes.

1. Set = 0x00528910(set key). If its count is not below 4 (signed), stop.
2. Write the new count first, then key one (+4), priority (+0), type two (+2), type one (+1), key two (+8),
   key three (+0x0C), type three (+3).
3. `AllocateInHeap`(0x40, 10); non-null: the game-set constructor 0x00442410(0, 9, the shorts at 0x007BE7EC
   and 0x007BE7F0); else null. Call its slot 0x1C. Store set + 0x10 into +0x60 + index×4.
4. For each of the three types: type 0 uses the set at [0x00822AF8]+0x40; type 1 uses 0x004BF5D0 on the
   object 0x0082FED8 with the word at 0x0082FEDC; type 2 uses [0x00822AF8]+0xB4; any other type uses
   whatever set the previous step left. Walk it (count 16-bit at +0x38, array at +0x30); for each object that
   0x00444870 accepts for the key, call slot 0x74 on the new set.

## 12. 0x00528D10: target-set module, update

Arguments: the character and its behaviour; the callee removes eight bytes.

1. No set (`LookUpHandle` gives null): call 0x00574150, clear byte +0x5C6 of the behaviour, call 0x0053FC80,
   then the abort 0x00541B70; clear +0x10 and return.
2. When more than 10000 ms (unsigned) have passed since +0x08, pick again with §8 into +0x04 and store the time.
3. Read the latest response through 0x004FAC30, its sense 0x004FAD00, type 0x004FACB0 and source 0x004FAE30.
   Only types 4 and 5 are looked at. "Is a character" comes from a cast of the source.
4. Can-see flag (kept in the behaviour argument's slot) = 0x00501850 above −[0x007C8B7C] (2000).
5. Attacker = 0x00443A30 plus a cast. Sense 0x15 or 0x13 always counts; otherwise only an attacker with
   0x0044E9A0 (distance squared) below 100.0 (0x007CB618).
6. Turn the override on when not seeing, or when the attacker distance is below 0.81 (0x007CB61C) × the largest float.
   The distance to the chosen target is never measured in the game. The override lasts 5000 ms from +0x0C.
7. If the wanted id differs from the one acting now, take a new sequence id into +0x10. The default id is the
   behaviour's +0x514.
8. Begin either "TSM_AttackTarget" with the id as text (0x004C0CE0) or "TSM_Distracted" with "-1"
   (0x0073EB98); the two share the tail: 0x00540130 (engage), 0x0053F670 (wait without end), 0x0053D2A0 (end),
   0x00541CD0 (execute).

## 13. 0x00529A50: action factory, trigger dialogue and write the sample duration

Arguments: vocal text, a shared int by value, a suppress int. Exception frame handler 0x00711DD3.
`OperatorNew`(0x3C); non-null: 0x0052CF20(owner = factory +0, vocal, the address of the shared int argument,
suppress == 1). At the end the shared int argument is destroyed with 0x0052C290.

## 14. 0x0052A300: action factory, send a stimulus with a stagger time

Arguments: target, stimulus type, shared int by value. `OperatorNew`(0x14). The shared int is copied with
0x0052C260 straight into the outgoing slot; then 0x0052C9B0(target, the id read from owner+0x10, type, copy).
The argument is destroyed with 0x0052C290.

## 15. 0x0052A590 and 0x0052A640: run a child only if a condition holds / fails

Arguments: child action and a condition pointer by value (a reference-counted pointer).

1. `OperatorNew`(0x0C); non-null: 0x0052CDE0 builds a do-nothing action.
2. Copy the condition pointer into a slot (zero the slot, add a reference via slot 0, drop the old via slot 1,
   store).
3. 0x0052A590 calls 0x0052A4E0(child, nothing, copy); 0x0052A640 calls 0x0052A4E0(nothing, child, copy).
4. Exception state goes to −1; the argument's reference is dropped through a register saved for it.

## 16. 0x0052A8E0: try to reach a looping state

Arguments: state text and an override text; the callee removes eight bytes.

1. Trigger = 0x0052A420; wait = 0x00529BE0(1); first = 0x00529590(trigger, wait).
2. The length of the override is worked out in place (kept in the override slot); when it is zero the state
   text is used instead.
3. 0x0041EAA0 builds a four-byte name straight into the outgoing slot; 0x0052E9C0(&result held in the state
   slot, owner, name). After the stack moves back by eight, that slot is the pointer argument for the next
   call.
4. Copy the pointer; return §15's 0x0052A640(first, copy); drop the reference.

## 17. 0x0052A9C0: run an action while making sure of a state

Arguments: state text, the wrapped action, override text; the callee removes twelve bytes. No exception frame.
Two local text buffers of 0x24 bytes; the override is copied first (null becomes the empty text). Call §16,
then 0x0052BD80 into a slot, 0x0052A6F0(wrapped, slot), and return 0x00529590(try, result).

## 18. 0x0052ABD0: move towards a point with a hold-off margin

Arguments: position, distance, tolerance, speed, policy; the callee removes 0x14 bytes.

1. A local position holder whose id is owner+0x10, set with 0x004015D0.
2. Proximity = distance + tolerance. 0x0052E960(&result, &holder, position, proximity). (Not 0x0052E370.)
3. Wait = 0x0052A840 on that; move = 0x00529840(position, distance, speed, policy); return
   0x00529590(wait, move); drop the reference.

## 19. 0x0052ADC0: deliver dialogue and wait for it to end

Arguments: shared int by value, vocal, wait, optional flag, suppress; the callee removes 0x14 bytes.

1. When the vocal's +0x0C is zero: wait 600 ms (0x258) with 0x0052EB60 wrapped by §15's 0x0052A590.
2. Trigger with §13 using a copy of the shared int; join with 0x00529590.
3. `OperatorNew`(0x10); 0x0052D5F0(owner, &argument) makes the safe declone step. Then the wait-until is built in
   place: 0x0052E700 then 0x0052A840. Then the wait period, then the final 0x00529590. The argument is
   destroyed at the end.

## 20. 0x0052C040: shared-int table constructor

Default-construct the array with its allocator at +0x0C; +0x00..+0x08 zero. +0x10 = 0, +0x14 = 8. Exception
states 0, then byte 3.

## 21. 0x0052C0C0: shared-int table, make a new entry

Argument: the value; the callee removes four bytes. Returns the index.

1. When the array is full: chosen = +0x10. If that entry's user count is not zero, search: for each i,
   index = (start + i) mod size (unsigned divide); the first free one is chosen, +0x14 becomes that index + 1,
   and the search stops. Set its user count to 1, then its value; return the chosen index.
2. Otherwise build the entry word (user count 1, redirect 0) first, push it with the value only when
   end < capacity end, and return the size from before the push.

## 22. 0x00530D60: `CorpseBeacon`, good-samaritan status

Argument: the behaviour.

1. A local 0x24-byte text holds "goodsamstatus" (copied from 0x00743318). 0x00444310 reads that attribute;
   `atoi` it. Non-zero: return it − 1.
2. Function statics with guard 0x00824A10: bit 1 fills 0x00824A0C with
   0x00492110("gGoodSamaritanPercentagePedAndCar", 0); bit 2 fills 0x00824A08 with
   0x00492110("gGoodSamaritanPercentagePedOnly", 0) plus the first value.
3. Roll. Roll at most the ped-only total: 3 if the roll is at most the ped-and-car value, else 2. Otherwise 1.
4. 0x00445410(name, 0, status) stores it; return status − 1.

## 23. 0x00530EC0: copy constructor of an ID array (not in the material)

From the game alone: takes the other array's allocator (adds a reference), allocates room for its size, copies
the words and sets begin, end and capacity end.

## 24. 0x00530FF0: `CorpseBeacon`, note a knowing character

Argument: an id. Uses the array at +0x3C. When the count equals the static 0x0073CC78 (20, read from memory),
replace the first entry whose find-and-cast to `GameObject` gives null. Otherwise push the id if there is room.

## 25. 0x00531310: `CorpseBeaconManager`, try to make a beacon

Argument: a character. Beacons are 0x50 bytes. "Active" is done in place: the array has entries, or the id is
non-zero and its find-and-cast to `CharacterObject` gives non-null. The first inactive one is set up with
0x00530F80; return 1. None: return 0.

## 26. 0x00531770: `CorpseBeacon` constructor

Zero +0x00..+0x14, +0x20 = 3, +0x24 = 0, +0x28 = false. Construct the arrays at +0x2C and +0x3C. Reserve 0x0C
bytes in the first and 20×4 in the second (count read from the static; the zero test is kept). Exception states
0, 3, 4, 7.

## 27. 0x00531BA0: `CorpseBeaconManager` destructor

No direct callers. For each beacon destroy its +0x3C array and then its +0x2C array; then destroy the outer
array.

## 28. 0x00531C70: `CorpseBeaconManager` constructor

Construct the array and reserve 0x140 bytes. Four times: build a temporary beacon (§26), push a copy with
0x005316D0, destroy the temporary's arrays. Exception states 3, 5, 7, 6, 8.

## 29. 0x00532E40: `AITask_IdleChatAbstract`, conversation distance

Function static with guard 0x00824A50 bit 1: 0x00824A4C = 0x004C0880 of 0x00491F50("gNPCConversationDistance").
Return it. Has an exception frame.

## 30. 0x00532EE0: `AITask_IdleChatAbstract`, set a suppression timer

Arguments: name, interval, context; the callee removes twelve bytes. Low = 0 when the context is zero, else
interval × 0.7 (0x0072FA0C) truncated in place; high = interval × 1.3 (0x0076400C) truncated in place. The
arguments are pushed before the getter 0x0050D6C0 is called, then 0x004FA240.

## 31. 0x00536690: `AITask_TauntResponse`, pass the player's line on to listeners

Arguments (cdecl): target object, event text, vocal text, a broadcast flag (byte). Exception frame handler
0x00713138.

1. Return at once if the event text or the vocal text is null or empty (event first).
2. Read the main character from 0x00825A78. Cast the target with `RTDynamicCast` from `ScriptObject` to
   `CharacterObject` (this comes before the main-character test).
3. Return if the main character is null, or if `CharacterObject::CanShootPeds` (0x00572A80) on it gives
   non-zero. (The material tests "is Tony" here; state the game's call.)
4. Copy its position (+0x64) and facing (+0x54) into locals.
5. Shared int local from 0x00529C40; exception state 0. Call 0x0057C4B0 on the main character with (&shared,
   2000); the 2000 is a pushed default.
6. With a character target: behaviour = 0x004FA620(its +0xD8, 0). Non-null: copy the position into the
   outgoing area with 0x00401190 and call 0x00507770(1, &copy, 10.0, main, event, vocal, &shared). The
   material's debug message is gone.
7. Without one, and only when the flag is set: the set is [0x00822AF8]+0x40; count = its 16-bit +0x38, read
   once. For each index (16-bit, sign-extended into the array at +0x30):
   - skip the main character itself;
   - behaviour = 0x00574010 on it (the repository's name for that address is a folded one); skip when null;
   - difference = its position − main position, worked out z, then y, then x and kept in one local; a copy goes
     to a second local that is normalised with `math::Vector::NormalizeSafe`;
   - dot = facing.z × n.z + facing.y × n.y + n.x × facing.x (z term first); below 0.75 (0x00746138): skip;
   - the kept difference (not worked out again) goes to a third local; `math::Vector::MagnitudeSqr` must be
     strictly below 625.0 (0x00741290);
   - copy the position with 0x00401190 and call 0x00507770(1, &copy, 25.0, main, event, vocal, &shared) on
     that behaviour.
8. Exception state −1; destroy the shared int with 0x0052C290. The early returns skip this.

## 32. 0x00537C60: decision tree, index of a node

If the node is the root at 0x00824C60, return 0xFFFF (made with an or). Otherwise (node − the node array
start, read from this+8 then +0x0C) / 20, signed, done with the multiply by 0x66666667.

## 33. 0x00537CA0: decision-tree state stack, recursion depth

Arguments: tree and index; the callee removes eight bytes. Count, with a down counter, the stack entries (16-bit
node indexes at this+4 + i×2) whose node (20 bytes each) has type byte +5 equal to 2. The zero test on the
count is unsigned.

## 34. What to check first when building

- §1 keeps the distance in an argument slot and reuses a filter slot for the aim; the sum and the dot keep
  z-first order.
- §2, §7 and §31 are cdecl; check who moves the stack back for each call group.
- §8 uses two different float-to-int shapes: in-place truncation for the filter roll, `_ftol2` for the random
  index.
- §11 stores the filter fields in a fixed order (count first) and the "other type" case uses a stale set.
- §12 never measures the distance to the chosen target; the override test multiplies by the largest float.
- §15–§19 drop references through saved registers and build several helper values straight into argument
  slots.
- §22, §29 have function statics with guard bits; §24 and §26 read the count 20 from memory.
- §31 calls `CharacterObject::CanShootPeds` where the material asks about Tony, and computes the difference only
  once.
- Two functions (§3, §23) are engine templates not in the material.
