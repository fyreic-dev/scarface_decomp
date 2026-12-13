# SPEC-136: the load package's loading context, the mission manager and stages, a pause page lookup, instance props, trace fire, the sound listener, sound points, tape tracks and a cop spawner reset: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the mission, pause, render, sound,
load and spawn-object sources and headers). Every step was then read again in the PC 1.00.2 game at the
addresses given and says what the game does. No code was compiled for this page; nothing here is confirmed
by a match.

Related pages: [LAYOUT-CopSpawnObject](LAYOUT-CopSpawnObject.md) (members and the random-number shape),
SPEC-057 and SPEC-058 (the in-place truncating conversion), SPEC-117 (load package).

## The list

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x005DDD30 | 155 | load package loading context: its per-package object array record | constructor | S |
| 2 | 0x005DDDD0 | 159 | load package loading context | constructor | S |
| 3 | 0x005DDFA0 | 57 | load package loading context | add an object to the current package's array | S |
| 4 | 0x005DDFE0 | 170 | load package loading context | forget a package | S |
| 5 | 0x005DEFD0 | 58 | `MissionManager` | constructor | S |
| 6 | 0x005DEE80 | 79 | `MissionManager` | mission index from a name | S |
| 7 | 0x005DF010 | 112 | `MissionManager` | add a mission deliverer | S |
| 8 | 0x005DEED0 | 248 | `MissionManager` (gang nests) | update all nests of one turf | S |
| 9 | 0x005DE430 | 226 | `MissionManager` (stage priorities; `this` unused) | add a stage-priority object | S |
| 10 | 0x005DE610 | 313 | `MissionManager` (gang nests) | is a nest active at this time of day | S |
| 11 | 0x005DE810 | 827 | `MissionManager` (stage priorities) | is a stage definition valid | S |
| 12 | 0x005DF0C0 | 526 | `MissionManager` (stage priorities) | work out a stage's priority (recursive) | S |
| 13 | 0x005DF4F0 | 104 | `MissionStage` | activate an object group | S |
| 13 | 0x005DF560 | 154 | `MissionStage` | deactivate an object group | S |
| 14 | 0x005E1760 | 75 | `PauseMenu` | find a page by id | S |
| 15 | 0x005E9490 | 339 | `InstanceObject` | add a location from text | S |
| 16 | 0x005E9A90 | 165 | `InstanceObject` (static) | read a locator position into a template | S |
| 17 | 0x005E9CE0 | 475 | `InstanceObject` (static) | read damage states into a template | S |
| 17 | 0x005E9610 | 118 | a local record type of the `InstanceObject` file | construct ten damage-state records | S |
| 18 | 0x005E9EC0 | 332 | `InstanceObject` (static) | a state-prop data object has loaded | S |
| 19 | 0x005E9770 | 127 | `InstanceObject` (static) | the one visible mesh of the final state | S |
| 20 | 0x005E9C10 | 170 | a sorted-insert helper used by `InstanceObject` | insert into the sorted active-template array | N |
| 20 | 0x005E9710 | 80 | `StatePropData` (engine), not `InstanceObject` | find a global user-data entry by name | N |
| 21 | 0x005ECF00 | 156 | `TraceFireObject` | set the end position | S |
| 22 | 0x005EDA80 | 207 | `TraceFireObject` | damage after distance fall-off | S |
| 23 | 0x005EE440 | 202 | sound listener module (namespace functions) | rage mode ends | S |
| 24 | 0x005EE5F0 | 134 | sound listener module | watch for high-speed driving | S |
| 25 | 0x005EE850 | 334 | sound listener module | choose the default mix | S |
| 26 | 0x005EE9A0 | 223 | sound listener module | set the day and night times | S |
| 27 | 0x005EF2C0 | 137 | sound listener module | is the lure vocal condition met | S |
| 28 | 0x005EEBD0 | 1,648 | sound listener module | update before the simulation | S |
| 29 | 0x005F1240 | 308 | `SoundPoiObject` (static) | find the best sound point | S |
| 30 | 0x005F1A80 | 205 | `TapeTrackLibrary` | a random locked track from one unlock list | S |
| 31 | 0x005F3FC0 | 187 | `CopSpawnObject` | visibility reset | S |

Counts: 32 S written, 0 S not yet written, 2 N, 0 R.

Two repository labels next to this list are wrong and are worth fixing when these are built: the function at
0x005DDE70 is the loading context's set-the-current-package function (it calls §1 and makes three `GameGroup`
objects), not a separate loader class; and 0x005DF2F0 makes the `MissionManager` (it allocates 0x20 bytes,
calls §5, then jumps to 0x005DF7B0), it is not an AI manager.

## Layouts used

- **Loading context** (at least 0x18 bytes): +0 pointer to the package map (a three-word dynamic array record:
  begin, end, capacity); +4 current package; +8 current package's index in the map; +0xC, +0x10, +0x14 three
  group pointers. Each map entry is a pointer to a record whose +0 is a pointer to the object array record and
  whose +4 is the package.
- **Object array record** (8 bytes used): +0 pointer to a 0x10-byte array object (begin +0, end +4, capacity
  +8); +4 cleared.
- **`MissionManager`** (0x20 bytes; the one instance pointer at 0x0082A408): +0/+4/+8 begin, end, capacity of a
  sorted array of deliverer keys (4 bytes each); +0x10/+0x14/+0x18 begin, end, capacity of a sorted array of
  8-byte name records (key, then mission index).
- **`MissionStage`**: +0x7C array data, +0x84 a 16-bit element count (the array of 4-byte object-group ids).
- **`PauseMenu`**: +0x68 begin and +0x6C end of the page pointer array; a page's id is at +0x74.
- **`InstanceObject`**: +0x2C a 16-bit registration handle; +0x30 a flags word (bit 22, mask 0x400000,
  damage state tested; bits 9 to 17 a nine-bit count of added locations); +0x34 a 16-bit damage state.
- **`StatePropTemplate`**: +0x20 16-bit current inventory id; +0x40 visibility end distance; +0x48 its
  `StatePropData`; +0x70 the damage profile items, 0x14 bytes each (+0 health value, +8 state key, +0x10
  collision state); +0x174, +0x176, +0x178 three 16-bit locator offsets.
- **`StatePropData`** (engine): +0xC composite drawable (its bounding box of six floats at +0x10); +0x14 begin
  and +0x18 end of the state pointer array; +0x20 begin and +0x24 end of the global user-data array (8 bytes
  each: name key, value text). A state: +8 key; +0x10 drawable count; +0x14 visibility records (8 bytes:
  name key, then a visible byte at +4); +0x30 user-data count; +0x34 user-data records (8 bytes: key, text).
- **Active-template record** (0x14 bytes, the sorted array at 0x0082AE00 begin, 0x0082AE04 end, 0x0082AE08
  capacity): +0 key; +4 16-bit inventory id; +8 template; +0xC `StatePropData`; +0x10 cull radius.
- **`TraceFireObject`**: +0xB8 start position (three floats); +0xC4 finish position; +0xE4 damage; +0xE8
  range; +0xEC full-damage range.
- **`CopSpawnObject`**: as on its layout page.

## 1. Object array record constructor (0x005DDD30)

`this` in ECX; plain return; returns `this`. An exception frame is set up (handler 0x00716D03). +4 is
written 0 first. A scoped heap guard is made on the stack with heap 1 (the temporary heap; constructor
0x0043C710). 0x10 bytes are asked for from the general allocator (0x0043CE00). If that gives a block, the
frame state becomes 0 and the array object is filled in place: 0x800 bytes (512 pointers) are asked for the
same way; if that gives a block, begin and end are both the block and capacity is the block plus 0x800;
otherwise begin (already written with the null result), end and capacity are 0. A null first allocation gives 0. The result is stored at
+0, the frame state goes back to −1, the heap guard is destroyed (0x0043C730) and the frame is removed.

## 2. Loading context constructor (0x005DDDD0)

`this` in ECX; returns `this`; same frame handler 0x00716D03. Writes 0 to +4, +0xC, +0x10 and +0x14; +8 is
not written. A heap guard for heap 9 is made; a 0x10-byte array object is allocated and, when non-null,
given room for eight pointers (0x20 bytes) in the same pattern as §1; the result goes to +0; then the guard
is destroyed. Called from 0x005DC770.

## 3. Add an object (0x005DDFA0)

`this` in ECX, one argument (the object), `ret 4`. If the index at +8 is below the map's size (end minus
begin, shifted right by 2; unsigned compare) the map entry at that index is read and its record's +0 gives
the array object. If that is non-null and its end is below its capacity, the end is advanced by 4 and stored
back before the old end is tested for null; when non-null the object pointer is written there. Nothing is
returned.

## 4. Forget a package (0x005DDFE0)

`this` in ECX, one argument (the package), `ret 4`.

1. Unset, written in place: if +4 equals the package, +4, +0xC, +0x10 and +0x14 become 0.
2. Find, written in place: walk the map from begin to end comparing each entry's +4 with the package. Not
   found: return.
3. Delete the entry's record: if the record is non-null, read its array object; if that is non-null, set its
   end to its begin, free the begin block if non-null (0x0043CE70), then free the array object; then free the
   record.
4. Remove without keeping order: the map's end goes back by 4 first; then, if the found slot is below the new
   end, the last element is copied into the found slot.
5. If +4 is non-null and +8 is at least the new size (unsigned), call 0x005DDCA0 with the package and the
   address of +8 to find its new index.

## 5. `MissionManager` constructor (0x005DEFD0)

`this` in ECX; an exception frame (handler 0x00716D78) is set up but its state word is never written.
Zeroes +0, +4, +8, +0x10, +0x14 and +0x18 (the other two words stay as they were). Returns `this`.

## 6. Mission index from a name (0x005DEE80)

`this` in ECX, a text argument, `ret 4`. An 8-byte record is on the stack; its first word gets the key of the
text (0x006DC230 with the text and 0). Then the imported binary search (0x0072F1D8) is called, cdecl, with the
record's address, the name array's begin, the count (end minus begin, shifted right by 3), 8, and the
compare function 0x0046A550; all 0x1C bytes come off at once. A hit returns the word at the hit plus 4; a
miss returns −1.

## 7. Add a mission deliverer (0x005DF010)

`this` in ECX, a text argument, `ret 4`. The key of the text is stored over the argument's own stack slot.
The membership test is written in place: binary search with the key's address, begin, count (shift right by
2), 4 and 0x0046A550. Found: return. Not found: the push-back is in place (if end is below capacity, the end
is advanced and stored before the null test, and the key is written), then the imported sort (0x0072F1EC) is
called with begin, the count worked out again, 4 and the same compare function; 0x10 bytes cleaned.

## 8. Update all nests of one turf (0x005DEED0)

`this` in ECX, two arguments (turf index, a heal byte), `ret 8`.

1. The turf letter, written in place through a jump table at 0x005DEFB8: index 1 gives "B" (0x00733990),
   2 gives "D" (0x00733444), 3 gives "C" (0x00733998); 0 and anything above 3 (unsigned) give "A"
   (0x0073344C).
2. The key of the letter is made with 0x006DC230 using the static prefix key at 0x0082A454 as the second
   argument.
3. The database object comes from the static script-object lookup 0x004BF5D0 called on 0x0082A420 (word at
   0x0082A424). The group is found by key with 0x00442600 on it; the result is used as is.
4. The loop counter is a signed `int` from 0 below the group's 16-bit count at +0x38 (sign extended); each
   element is read from the pointer array at +0x30 with the counter sign-extended from 16 bits.
5. For each element: call `GNM_UpdateNest` (0x005DEB50). If the heal byte is set: health is the imported
   text-to-integer (0x0072F1F0) of the field read with the static key at 0x0082A44C (0x00444130, second
   argument 0); if it is below 100, it goes up by 1 and is then held at 100 by a test that turns anything above 100 into
   100; the field is written back (0x00444EA0 with the key, 0 and the text from 0x004C0CE0); then
   `GNM_UpdateNest` is called again.

## 9. Add a stage-priority object (0x005DE430)

Two arguments (type text, a float priority), `ret 8`; ECX is not used. Frame handler 0x00716D5B.

1. A 64-byte text buffer: the first word is set to the three letters "SP_" and a terminating zero, the other
   fifteen words are cleared with a string store.
2. The type text is appended with 0x006DEA00 (buffer, type, 0x40).
3. 0x30 bytes are allocated; when non-null the frame state is 0 and the `GameSetObject` constructor 0x00442A90
   is called with the buffer and 0; then the state is −1.
4. The new object's virtual slot +0x1C is called (its code init).
5. The type field is written: key at 0x0082A42C, 0, the type text.
6. The priority is turned into text into the same buffer (0x004C0AD0 with buffer and priority) and written
   under the key at 0x0082A428.
7. The object is added to the group from the static pointer at 0x0082A410 (word 0x0082A414) through that
   group's virtual slot +0x74. The object is returned.

## 10. Is a nest active now (0x005DE610)

One argument (the nest), `ret 4`.

1. The time-range text is read with the key at 0x0082A434. If its key equals the static key at 0x0082A450
   (the word "none"), or the key is 0, the answer is true.
2. Otherwise two units are read from the text with the string-unit reader 0x004C0DB0 (text, 0, separators
   space, tab and new line at 0x0073A264, address of the start, address of the size). Each is copied with 0x006DF640 into a
   16-byte local buffer, copy length size plus one held at 16 (unsigned; above 16 becomes 16), then turned
   into an integer through the import pointer held in a register. After the first, the text pointer moves on
   by the size and then by one more character when it is not at the end.
3. The time-of-day object comes from the static pointer at 0x0082A418 (word 0x0082A41C); its current time
   is 0x005EC8A0; the answer is 0x005EC970 with (current, start, end), cdecl.

## 11. Is a stage definition valid (0x005DE810)

One argument (the stage), `ret 4`. In order:

1. The validity-function text (key 0x0082A430). If non-empty (0x004C05C0): run it with the console
   evaluator 0x004922D0 (text, 0, 0, 0, −1), test the result text with 0x004C05C0; false returns false.
   0x18 bytes are cleaned together.
2. The time range (key 0x0082A434), parsed exactly as in §10; when 0x005EC970 says outside, return false.
3. The ignore-limits field (key 0x0082A438): if 0x004C05C0 gives 1, return true.
4. The data broker is fetched (0x00430570). The minimum and maximum stat texts (keys 0x0082A43C and
   0x0082A440) are kept in locals.
5. Each check calls the stat check 0x005DE520 with the stat value and the addresses of the two texts,
   stopping at the first failure. The values, in order: integer stat 0x56; float stat 0x20 plus 0.5 (the
   constant at 0x007644EC), through the imported floor, then the in-place truncating conversion; float stat
   0x49 the same way; integer stat 0x0E; integer stat 0x12; float stat 0x22 plus 0.5 through the out-of-line
   floor 0x0040A680, then truncated. The last result becomes the answer through a set-if-not-equal.

## 12. Work out a stage's priority (0x005DF0C0)

Two arguments (the stage, the depth), `ret 8`; frame handler 0x00716D9D.

1. The toybox is the parent of the stage's parent (0x004439C0 twice), kept in a local.
2. The type priority is written in place: the priority field turned into a float (0x004C0880) times 10.0
   (0x00763E28), stored, then the stage-type field passed to 0x005DE7A0 and multiplied by the stored value.
3. The static key of "storyLinks" is made once (guard bit 1 of 0x0082A4DC, value at 0x0082A4D8, frame state
   0 while it is made, then −1).
4. The running total (the first local) is 0 and the count (in EBP) is 0. If depth plus one is at least 5,
   go straight to step 6.
5. Loop over the story-links text: read a unit; size 0 ends the loop; copy size plus one (held at 128) into
   the static buffer at 0x0082A458 (no guard); find that child by name in the toybox (0x00442500); move on
   in the text; a null child ends the loop. If §11 says the child is valid, add the recursive result for the
   child with the depth plus one to the total and count it.
6. Result: no children counted gives the imported ceiling (0x0072F21C) of the current value, truncated in
   place. Otherwise the total is divided by the count (signed), loaded as a float, the current value is
   added, the sum is halved (times 0.5), then ceiling and truncation as before.

## 13. Activate and deactivate an object group (`MissionStage`)

**Activate (0x005DF4F0)**, `this` in ECX, one argument (the id), `ret 4`. An id of 0 returns. A loop with an
`int` counter (index sign-extended from 16 bits) compares the array's entries with the id; a hit returns.
Otherwise the id is inserted with 0x0047CBD0 on +0x7C (address of the argument's own slot, and the 16-bit
count in AX as the position), then 0x00492520 is called with the object from `ScriptObject` handle look-up
0x00443A00 of the id, 2, "Recurse" (0x00736F88) and "Activate" (0x0073A510); 0x10 bytes cleaned.

**Deactivate (0x005DF560)**, same shape. When the id is found, the same call is made with "Deactivate"
(0x0073A504) and then the erase is written in place: a second search with a 16-bit counter against the
16-bit count in CX; when the index differs from the count, 0x004C02E0 removes that index. When it is not
found, the id is inserted exactly as in activate.

## 14. Find a pause page (0x005E1760)

`this` in ECX, one argument (id), `ret 4`. Size is (end minus begin) shifted by 2; zero returns 0. An unsigned
counter walks the array with the size worked out again each pass; the first page whose +0x74 equals the id is
returned (begin held in a register). No hit returns 0.

## 15. Add a location from text (`InstanceObject`, 0x005E9490)

`this` in ECX, one text argument, `ret 4`. 0x330 bytes of locals. Called by the static wrapper 0x005E9760.

1. If bit 22 of +0x30 is clear: set it (the word is stored back after the test of the damage state is
   started); if the 16-bit +0x34 is below 0, register in place: the state-prop manager (0x0042A180) is asked
   with 0x004AF280 and `this`, and the 16-bit result is stored at +0x2C.
2. If +0x2C sign-extended equals the `int` at 0x0073BAA8 (0xFF), return.
3. Stack layout from the lowest local upward: scale-x float, second-number float, tint, scale vector,
   rotation vector, position vector, then three 255-byte text buffers.
4. The imported formatted reader (0x0072F1C8) is called with the text, the format at 0x00759F60
   (eight floats then three texts), the position's three floats, the rotation's three, the scale-x
   float, the second number and the three buffers; the first byte of each buffer is cleared after the
   arguments are pushed and before the call; 0x34 bytes cleaned.
5. Scale x takes scale-x in both paths, before the branch. At least 10 items read: scale y is the second
   number, scale z is the first buffer as a float, tint is the second buffer as a float, the name is the
   third buffer. Fewer: scale z and scale y are scale-x, tint is the second number, the name is the first
   buffer.
6. The manager is fetched again and 0x004B0130 is called on it with `this`, the position, rotation and scale
   addresses, the tint value and the name. When it returns true the nine-bit count in bits 9 to 17 of +0x30
   goes up by one: the field is added to through an and-with-not-511, add 0x200, exclusive-or, and-with
   0x3FE00, exclusive-or sequence, so other bits are kept. No warning call is made on failure.

## 16. Read a locator position (0x005E9A90)

Static, cdecl, four arguments (inventory, model key, append text, template); returns a `bool` in AL.

1. The locator key is 0x006DC190 with the append text and the model key.
2. The inventory's virtual slot +0x10 is called with the address of a local caster object whose only word is
   the address 0x00759F88, and the key.
3. A null result returns false. Otherwise the position at +0xC of the locator is copied to a local; x, y and
   z are each multiplied by 100.0 (0x00759EE0). Y and z are stored back; x stays on the FPU.
4. Each is turned into an integer with the run-time float-to-integer routine 0x0070297C, x then y then z,
   and stored as 16-bit values at +0x174, +0x176, +0x178.
5. Returns false in all cases.

## 17. Read damage states (0x005E9CE0, with 0x005E9610)

Static, cdecl, two arguments (template, `StatePropData`); frame handler 0x0071706B, 0x10C bytes of locals.

1. A fixed-capacity local array of ten 12-byte records: its 120 bytes of storage start at the lowest buffer;
   a second 120-byte block above it is first copied into the storage with a string move of thirty words, then
   begin and end are set to the storage and capacity to the second block's address, and only then is
   0x005E9610 called on the second block. 0x005E9610 (`this` in ECX) clears all thirty words: the first six
   in the order +0, +0xC, +4, +0x10, +8, +0x14, then the rest in 12-byte groups. Each record is name key,
   percent damage (0.0), collision state (0).
2. The working record (name, percent, collision) and the loop counter are cleared; frame state 0.
3. Outer loop: counter from 0 below the state count ((end minus begin) shifted by 2, signed). A null state is
   skipped. The has-damage flag (in DL) is cleared; the record's name is the state's key (+8). Inner loop over
   the user-data count: key equal to the static key at 0x0082AE24 (collision): the value's first character
   'f' gives collision 2, 'w' gives 1, anything else leaves it. Otherwise key equal to 0x0082AE28 (percent):
   percent is the value as a float (0x004C0880), and the flag is set. The record is not reset between states.
4. When the flag is set and end is below capacity, end is advanced (stored before the null test) and the
   three words are copied.
5. The imported sort is called with begin, the count ((end minus begin) divided by 12 through a multiply by
   0x2AAAAAAB), 12 and compare 0x005E9350.
6. The count is worked out again; for each record, at template +0x70 onward with stride 0x14: the key is
   written at +8 first, then +0 gets 101.0 (0x00759FB4) minus the percent, then +0x10 gets the collision
   state. The loop counts down.

## 18. A state-prop data object has loaded (0x005E9EC0)

Static, cdecl, two arguments (inventory id, `StatePropData`).

1. If the global user-data block size (end minus begin) has no bits above the lowest three, return; if begin
   is null, return; if the first entry's key is not the static name key at 0x0082AE20, return.
2. The key of the first entry's text is 0x006DC190 (text, 0).
3. A local active-template record: key, inventory id 0xFFFF, template 0, the data, cull 0. The cull radius
   starts at 20.0 and lives in the data argument's own stack slot from here on.
4. If the drawable at +0xC is non-null, its six-float box at +0x10 is copied onto the stack and 0x00464000
   is called (cdecl); its result becomes the cull radius.
5. Search (0x005E9920, a binary search of the static array with stride 0x14 and compare 0x0046A550).
6. Found: the record's inventory id (16-bit), data (+0xC) and cull (+0x10) are written. If the record's
   template is non-null: the template's 16-bit +0x20 gets the id, then 0x005E97F0 (template, data), then the
   template's virtual slot +0x10 with 0, then slot +0x28, then +0x40 gets the cull radius.
7. Not found: if the array's end differs from its capacity, the local record gets the id and the cull radius
   and is inserted with §20 (address of the array record at 0x0082AE00, address of the local record).
8. In every case past step 1: the manager (0x0042A180) gets 0x004AFA00 with the key and the cull radius
   squared.

## 19. The final state's single mesh (0x005E9770)

Static, cdecl, one argument (template); returns a key.

1. The data is the template's +0x48; null returns 0.
2. Search the states for the one whose +8 equals the static key at 0x0082AE1C; a signed `int` counter. Not
   found returns 0.
3. The index is tested for at least 0, the state is read again from the array, and its drawable records are
   walked with a count-down loop: every record with its visible byte set gives its name key as the result and
   adds one to the visible count.
4. A visible count of exactly 1 returns that key; otherwise 0.

## 20. Not in the material (from the game alone)

- **0x005E9C10**, cdecl (array record, item). A binary search for the first 0x14-byte record whose key is at
  least the item's key (unsigned), using a divide-by-0x14 through a multiply by 0x66666667. Then, if end
  plus 0x14 is at most capacity, 0x005E96B0 opens a gap of 1 at that position and the five words are copied
  in; the position is returned. If full, the old end is returned and nothing is written.
- **0x005E9710**, `this` in ECX, `ret 4`. Walks the 8-byte entries from +0x20 to +0x24 with an unsigned
  counter, comparing each entry's first word with the key of the text argument (0x006683B0, worked out again
  on every pass). Returns the address of the matching entry or 0. 21 callers.

## 21. Set the end position (`TraceFireObject`, 0x005ECF00)

`this` in ECX, one argument (address of a vector), `ret 4`.

1. The difference new minus start is formed for x, y, z; the squared length sums z first, then y, then x.
2. If that sum is above 0.01 (0x0072FA30), the new vector is copied into +0xC4, +0xC8, +0xCC.
3. Otherwise the finish is the start lifted by 0.1 in y (0x00730C8C): finish x from start x, finish y
   start y plus 0.1, finish z copied as a plain word. A spare copy of z is written into a 12-byte local.

## 22. Damage after fall-off (0x005EDA80)

`this` in ECX, one argument (address of the hit point), `ret 4`; the float result is left on the FPU.

1. If the static enable byte at 0x007DA914 (starts at 1) is 0, return 0.0.
2. The distance is the square root of the squared difference from the start, summed z first, then x, then
   y. It is stored into the argument's own slot.
3. If the distance is at least the range (+0xE8), return 0.0.
4. If it is at most the full-damage range (+0xEC), return the damage (+0xE4).
5. Otherwise the fall-off value is (range minus distance) times damage, divided by (range minus full-damage
   range). The out-of-line clamp 0x00402990 is called, cdecl, with the address of that value, the address
   of a local 10.0, and the address of 10000.0 (written over the argument slot); its result is returned.

## 23. Rage mode ends (0x005EE440)

No arguments. Frame handler 0x007172E0.

1. If the rage character (0x0082B42C) is non-null: 0x0049ABB0 with 0, 200.0, 200.0 and 3 (0x10 cleaned); a
   0x30-byte vocal request is built on the stack (constructor 0x0041A5A0, frame state 0); a temporary name
   "rageoutro_00" is made with 0x006EB7A0 (text, 0) (state byte 1), assigned to the request's +0 with
   0x006EB9D0, then destroyed with 0x006EBBD0 (state 0); the null mix name (0x0082B480) is assigned to
   +0x10 the same way; +0x28 is set to 1; the main character (0x00825A78) gets 0x00571F50 with the request's
   address; 0x004A4C20 is called; state −1; the request's destructor 0x0041A6E0.
2. Always: the rage character becomes 0.

## 24. High-speed driving (0x005EE5F0)

No arguments. If the main character is null, is not in a vehicle (0x00572880), has no vehicle (0x005755D0) or
no engine (0x00636740), the slow branch is taken. The speed is the engine's float at +0x1C4. Above 16.7
(0x0075ABE4): if the flag at 0x0082B41C is clear, set it and call 0x0049B220 with 1. Otherwise, when below 13.9
(0x0075ABE0), and also on every null path: if the flag is set, clear it and call 0x0049B220 with 0.

## 25. Choose the default mix (0x005EE850)

No arguments.

1. Only while the car-mix slot (0x0082B45C) is still 0: the mix "def_incar" is looked up once with
   0x0049BE20 as a test (4 bytes cleaned); when that finds it, six look-ups follow ("def_incar" again, then
   the helicopter, day, night, rage and scripted mixes) stored in turn at 0x0082B45C to 0x0082B470, with
   0x18 bytes cleaned together after the sixth. The main character's pointer is loaded before the rage test.
2. Rage character set: the setter is written in place: if the current mix (0x0082B458) differs from the
   rage mix, 0x0049B6A0 (current, 500, 0, 0) and 0x0049BF00 (new, 500, 0, 2, 0), 0x24 bytes cleaned
   together, and the current mix becomes the new one.
3. Otherwise the file-local setter 0x005EE5B0 is called with the mix in ESI (a register argument) after the
   choice: scripted when the camera manager (0x008251A8) through 0x00655AA0 gives a cut scene that is not
   finished (0x005688B0 false) and the word at +0x270 of the object at 0x0080ECF4 is 0; else helicopter when
   0x005729A0 says so; else car when 0x00572880 says so; else day or night: current time below the day start
   gives night, below the night start gives day, otherwise night (unsigned compares).

## 26. Set the day and night times (0x005EE9A0)

One argument (address of four ints: day hour, day minute, night hour, night minute). Each is held in range
so a value in range is kept, one above the top becomes the top, anything else 0 (hours 0 to 24, minutes 0 to 60) and
stored at 0x0082B40C, 0x0082B410, 0x0082B414, 0x0082B418 in turn. The day start (0x0082B43C) is
(hour times 60 plus minute) times 60,000 (0xEA60); the night start (0x0082B440) the same. Each is then set to
0 when above 86,400,000 (0x05265C00, unsigned).

## 27. Lure vocal condition (0x005EF2C0)

No arguments; no direct callers. Main character null gives false. The attacker set is the handle look-up of
the character's +0xE4; null gives false. An unsigned counter walks the set's 16-bit count (+0x38), each element
from +0x30 with the index sign-extended; the behaviour is the handle look-up of the element's +0xE8; when it is
non-null and 0x00501850 with the character's id (+0x10) is below the static at 0x0082B498 (signed), the
in-cover count (a local made by a push) goes up. The answer is twice that count above the set's count (signed).

## 28. Update before the simulation (0x005EEBD0)

One argument (address of the flow time). Frame handler 0x00717330.

1. Once (the byte at 0x0082B496, no thread guard): register the two tunable bools
   "gSoundPrototypeIsAlwaysRageShoot" and "gSoundPrototypeIsOnKillRageShoot" with 0x00491A10 (name, 4,
   address), 0x18 bytes cleaned together.
2. Call the time-of-day monitor 0x005EE540, then §25. The world-loading monitor is written in place: when in a
   vehicle and 0x0047EE30 is true a local byte is set; the whole word is pushed to 0x0049B290. Then §24, then
   the swimming monitor 0x005EEA80.
3. Camera manager (0x0055F0D0) null: go to the second far-away block. Camera (0x0055EFA0) null: go to the
   first. Otherwise the camera matrix (its virtual slot +0x40) gives row +0x30 as the position, passed to
   0x0049A830.
4. If the last-valid byte (0x0082B41D) is set and the flow time's +0xC is above 0.0: the velocity is the
   character's position (+0x64) minus the saved position (0x0082B474), formed z first, then y, then x into a
   local; 0x004496F0 (address of a temporary, the local, the seconds), cdecl, 0xC cleaned, result copied back.
   If its length (sum z, y, x, square root) is above 1000.0 (0x0072F9B4) it is cleared (z, y, x order). The
   length is taken again: at most 10.0 (the static at 0x007DA9E0) gives zero; above 10 with the smoothing byte
   (0x0082B448) set also gives zero, cleared x, y, z. 0x0049A840 with the local. Without last-valid, the local
   is zeroed and the same call is shared.
5. The saved position is copied from the character and last-valid becomes 1. The up row (+0x10) and the
   forward row (+0x20) of the matrix (the virtual slot called twice) go to 0x0049A890 (forward, up). The
   loader position is the character's +0x64 when there is one, otherwise the matrix's position row (slot
   called again), passed to 0x0049A8E0.
6. Time now is 0x006DC040. Elapsed since the last taunt (reusing the world-loading byte's slot) and since the
   last shot are formed. Gun out: character non-null and 0x005756A0 above 0 (a byte local). 0x00502140 is
   called with the character and its result is not used.
7. Two console variables "gAICombatTauntTime" and "gAICombatShotTime" are each registered once (flag bytes
   0x0082B495 and 0x0082B494): 0x00491F50 (name) reads any old text, 0x00491A10 (name, 2, address), and when
   the old text is non-empty 0x00491910 (name, text) puts it back.
8. In combat: gun out and either elapsed taunt below the first variable (10000 at start, 0x007DA9DC) or elapsed
   shot below the second (30000, 0x007DA9D8), unsigned. If that differs from the byte at 0x0082B428, it is
   stored and the evaluator runs the text made by 0x004C0D70 from "SoundSetGameStateName(\"%s\");" with
   "combat" or "explore".
9. Rage: as in the material, with the "rageshout_00" vocals; the kill case uses frame states 0 and 1, the
   shoot case 2 and 3, both vocal requests share one stack slot, and the request's +0x28 is set to 0 between
   pushing the mix argument and the call. The shot and kill counts are then reduced.
10. The far-away blocks (no camera): position (0, 1e8, 0) (the float word 0x4CBEBC20), zero velocity and the
    loader at (0, 1e8, 0). The first block uses one shared stack slot for all three vectors, the second puts the
    third in a different slot. Last-valid becomes 0.
11. Then 0x005EF470, then 0x005F0FC0 with the flow time (cdecl). The loading-music delete is in place: handle
    (0x0082B44C) non-null, state (0x0082B454) equal to 3 and the delete byte (0x0082B450) set call 0x0049AEC0
    with the handle and clear it. No timing code is present.

## 29. Find the best sound point (0x005F1240)

Static, one argument (a provoke flag). The listener position comes from 0x0049A860 into a local. The list
head is 0x0082B9C0; a node: +0 next, +8 template, +0xC position pointer, +0x10 enabled byte. A template:
+0x24 point type, +0x28 maximum distance, +0x2C provoke count, +0x30 charm count. For each node that passes
the enabled and count tests: the squared distance local starts at 0.0; when the maximum is not negative
(compare with 0.0 at 0x0072F994) and the position is non-null, the squared distance is summed z, y, x
inline and the point is skipped when it is above the maximum squared. Then: no best yet takes it; a lower type
(signed) takes it; an equal type checks the best's position pointer, forms the listener minus the best's
position into a separate local vector, calls the out-of-line squared length 0x00401880 and takes the new
point when its squared distance is smaller. The best's template is returned, or null.

## 30. A random locked track (`TapeTrackLibrary`, 0x005F1A80)

`this` in ECX, one argument (list), `ret 4`. Lists other than 0 and 1 give −1. The playlist object is at +0x40
and its virtual slot 0 (the track count) is called on every pass. Track `i` is read from the array at +0x30
with `i` sign-extended from 16 bits; when its 16-bit unlock list at +0x22 (sign-extended) equals the list and
its unlocked byte at +0x21 is 0, `i` is stored in a ten-`int` local array (at the bottom of the frame) and the
count goes up; the walk stops at ten. A count of 0 gives −1. The random number is written in place, from the
generator state pointed to by 0x00831660: first word becomes (low half times 0x9069) plus its high half;
second word becomes (low half times 0x4650) plus its high half; the value is the first word shifted left by
16 plus the low half of the second. The unsigned remainder by the count picks the entry to return.

## 31. Visibility reset (`CopSpawnObject`, 0x005F3FC0)

`this` in ECX, no arguments. Stores in this order: clear bit 0 of +0x13C; +0x100, +0x104, +0x108 become 0;
+0x11C becomes 0; +0x124 becomes 0; +0x140 and +0x144 become −1. If bit 0 of +0x150 is set: the `CVManager`
(0x00822AF8) gets 0x004E8800 with 1; bit 0 is cleared; bit 1 is read and passed to the static 0x005F7D30
(cdecl, one argument). Then the 10 by 5 table at +0x1B0 (12-byte records) gets −1 in the first word of each,
with a stepped pointer and two counters counting down. Finally, a non-null +0x14C is deleted through
`ScriptObject` delete (0x00444DE0) and +0x14C becomes 0.

## Main differences between the game and the material

- §4, §7, §8, §13, §17, §19, §25, §28: helper functions are written in place in the game where the material
  calls them.
- §5: the frame is set up but no state is stored.
- §8: the game's letter order for turf indexes 2 and 3 is "D" then "C".
- §15: there is no warning call; the item test is at least 10.
- §16: x stays on the FPU and is never stored back.
- §17: collision 'f' is 2 and 'w' is 1 in the game; the copy before the array construction happens as listed.
- §18: no key check on a found record; full means end equal to capacity.
- §21 and §22: the squared-sum orders are z, y, x and z, x, y; the fall-off multiplies the remainder by the
  damage, not the other way round.
- §28: no timing code; the far-away blocks place their vectors differently.

## What to check first when building

1. The two far-away blocks in §28 and their stack slots.
2. The 0x005E9610 call coming after the storage copy in §17.
3. Whether the deactivate erase in §13 needs the 16-bit counter.
4. The sum orders in §21 and §22.
5. The register argument to 0x005EE5B0 in §25.
6. The shared vocal slot in §28 step 9.
7. The heap number (1 in §1, 9 in §2).
