# SPEC-123: the attract-point manager and templates, boundary edges, the cover manager and the enemy manager: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the attract-point, boundary-edge,
cover-manager, cover-object and enemy-manager sources and headers of the AI folder). Every step was then
read again in the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled
for this page; nothing here is confirmed by a match.

Related pages: [SPEC-088](SPEC-088-ai-behavior-constructor-destructor-and-member-constructors.md) §3 (the same deque destructor shape),
SPEC-116 (format), LAYOUT-CopSpawnObject (the random-number shape).

## The list

The functions sit in the game in the order of the material's files: attract points (about 0x00518000 to
0x0051A240), boundary edges (to 0x0051AD50), the cover manager (0x0051AF70 to 0x0051BE50) and the enemy
manager (0x0051C850 to 0x0051E2A0).

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 32 | 0x00518970 | 99 | the manager's message deque (a container template) | destructor | N |
| 32 | 0x00518A40 | 84 | the suppression block list (a container template) | drop the entry that ends first | N |
| 1 | 0x00518AD0 | 251 | `AttractPointManager` | constructor | S |
| 2 | 0x00518C60 | 189 | `AttractPointManager` | find the pending message for an actor id | S |
| 32 | 0x00519060 | 111 | the suppression block list (a container template) | make sure a key is not blocking | N |
| 5 | 0x005191B0 | 182 | the suppression data (no type name in the game) | block a type for a random time between two bounds | S |
| 6 | 0x00519270 | 166 | the suppression data | block one object for a random time between two bounds | S |
| 7 | 0x00519370 | 165 | `AttractPointTemplateGroup` | suppress the type's desirability | S |
| 8 | 0x00519490 | 112 | `AttractPointTemplate` | make a new suppression entry | S |
| 11 | 0x00519640 | 447 | `AttractPoint` | refresh the cached "active" bit | S |
| 3 | 0x00519A10 | 109 | `AttractPointManager` | queue an activity for a newly spawned actor | S |
| 9 | 0x00519AD0 | 122 | `AttractPointTemplate` | is it suppressing | S |
| 10 | 0x00519B50 | 154 | `AttractPointTemplate` | a user finished the action | S |
| 4 | 0x00519C50 | 138 | `AttractPointManager` | store the greatest range for an actor | S |
| 12 | 0x00519CE0 | 239 | `AttractPoint` | snap a character into the "using" state | S |
| 13 | 0x00519E80 | 439 | `AttractPointManager` | pick a point at spawn time, random | S |
| 14 | 0x0051A040 | 359 | `AttractPointManager` | pick a point at spawn time, nearest | S |
| 15 | 0x0051A650 | 135 | the boundary edge (no type name in the game) | centre of the edge | S |
| 16 | 0x0051A750 | 148 | the boundary edge | point to aim at | S |
| 17 | 0x0051A8D0 | 164 | the boundary edge | distance from the edge, pavement side | S |
| 18 | 0x0051A980 | 512 | the boundary edge | should a walker switch to this edge | S |
| 19 | 0x0051AB80 | 156 | the boundary edge | is the edge on the road side | S |
| 20 | 0x0051AC20 | 130 | the boundary edge | is the edge lined up with a direction | S |
| 21 | 0x0051ACD0 | 133 | the boundary edge | the next edge along the border | S |
| 22 | 0x0051AF70 | 25 | `CoverManager` | has free entries | S |
| 23 | 0x0051B080 | 515 | `CoverManager` | mark covers near a point as obstructed | S |
| 24 | 0x0051B880 | 75 | `CoverManager` | occupy a cover | S |
| 25 | 0x0051B8D0 | 114 | `CoverManager` | reserve a cover | S |
| 26 | 0x0051C850 | 95 | the enemy manager (no type name in the game) | is the weapon text a plain number | S |
| 30 | 0x0051C8B0 | 744 | the enemy manager | find an attack slot round the player | S |
| 27 | 0x0051CC00 | 151 | the enemy manager | fill tunables from text | S |
| 28 | 0x0051CF40 | 262 | the enemy manager (static) | pick from a weighted text list | S |
| 31 | 0x0051D050 | 647 | the enemy manager | pick a weapon for a reputation level | S |
| 29 | 0x0051D3E0 | 162 | the enemy manager | set the tunables for a level and weapon type | S |

The repository's name at 0x0051A7F0 (a filter class destructor) is wrong: that function is the edge's
direction (§0), with a hidden result.

## 0. Things many of these use

- **Random float**: 0x004C10F0, no arguments, a float from 0 to 1 on the FPU.
- **Game time**: the flow object whose pointer is at 0x0080AC04; +0x2C is the game time in milliseconds
  (an `int`), +0x34 the frame count.
- **Scoped heap**: 0x0043C710 with a heap number builds one in a stack word, 0x0043C730 ends it.
- **The attract-point manager** is a function static: 0x00518E30 returns the address 0x008238F8, built on
  first use behind bit 0x1 of the word at 0x008239DC (constructor §1, exit handler 0x0072CE10).
- **Text helpers** (all caller cleans up): 0x004C0DB0 with (text, word number, separators, address of a
  start pointer, address of an unsigned length) finds one word; the separators are space, tab and new
  line, at 0x0073A264. 0x006DF640 with (destination, source, count) copies text. 0x004C0880 with a text
  gives a float.

**Layout used, `AttractPointManager`** (size 0xE4): +0x00, +0x40, +0x80 three object sets (0x40 bytes
each); +0xC0, +0xC4, +0xC8 an array of point pointers (begin, end, capacity); +0xD0 a ring deque of
messages: +0xD0 front, +0xD4 back, +0xD8 storage start, +0xDC storage end, +0xE0 its allocator. A message
is 0x14 bytes: +0x00 actor id, +0x04 a script pointer, +0x08 a template pointer, +0x0C a byte "snapped
to", +0x10 a float range.

**Layout used, `AttractPoint`**: +0x54 direction, +0x64 position, +0x84 its template, +0x8C the id of the
character that reserved it, +0x90 an `int` time of the next refresh, +0x94 a byte of bits: 0x04 cached
active, 0x08 being used.

**Layout used, `AttractPointTemplate`**: +0x3C the attract range (float), +0x50 a filter, +0x58 its activity
(whose +0x30 is a fight-node name), +0x5C its group.

**Layout used, `AttractPointTemplateGroup`**: +0x30 an `int` "number of users", +0x34 and +0x38 the two
`int` bounds of the blocking time in milliseconds, +0x3C a text key ("keys on another point" when not
empty). Its name is the word at +0x04, read through 0x00673C00.

**Layout used, the suppression data** (constructor 0x00519150): +0x00 a block list by name key,
+0x20 a block list by object id. A block-list entry keeps its key and, at +0x14, the `int` game time it
ends. 0x006E8E00 finds a key; 0x005190D0 with (key, milliseconds) blocks for that long; 0x00519010 with a
key blocks forever.

**Layout used, the boundary edge**: +0x00 the sense of travel (0 clockwise, 1 anticlockwise); +0x04 a
nav-mesh triangle (id word at +0x04, mesh pointer at +0x08 of the edge); +0x0C the edge index 0 to 2.
0x0051A450 with an index gives a corner. The start point is corner "edge" when the sense is 0 and corner
"(edge + 1) mod 3" otherwise; the end point is the other way round. The modulo is a signed division in
place. 0x0051A7F0 (hidden result) is the edge's direction. The pavement side is 2 when the sense is 0 and
1 otherwise (worked out with a negate, subtract-with-borrow and add 2); 0x0051F300 with (direction,
address of the result, side), caller cleans up, gives the normal on that side.

**Layout used, `CoverManager`** (pointer at 0x008239E8): +0x04, +0x08, +0x0C an array of 0x20-byte cover
records (begin, end, capacity): +0x00 occupier id, +0x04 position, +0x10 target direction, +0x18 spread,
+0x1C minimum distance. +0x14 the begin of a parallel array of 0x0C-byte records: +0x00 id, +0x04
reserver id, +0x08 a byte "locked", +0x09 "has a prop", +0x0A "destroyed", +0x0B a byte of flag bits
(0x02 obstructed by a near cover). A cover object's index is bits 4 to 10 of the word at its +0x74.

**Layout used, the enemy manager** (pointer in its static): +0x00 four rings, each a 0x10-byte dynamic array
of occupier ids (data pointer first); +0x40 to +0x5F the named-tunables arrays; +0x60 a table of 3 × 27
tunable pointers (level, weapon type); +0x1A4 a table of reputation weights, 10 floats (0x28 bytes) per
level; +0x30C ten weapon template name keys; +0x334 ten bytes, the inventory slot of each weapon. A
tunable set is 15 floats (0x3C bytes).

## 1. 0x00518AD0: `AttractPointManager`'s constructor

No arguments; returns `this`. Exception frame, handler 0x00711840.

1. The object set at +0x00 is built by 0x00442410 with (the name "ActivityTemplates", 9, the 16-bit word at
   0x007BE7EC sign-extended, the 32-bit word at 0x007BE7F0) — the last two are default arguments really
   pushed. State 0.
2. The same at +0x40 with "APTemplates" (state 1), then at +0x80 with a null name.
3. The three words +0xC0, +0xC4, +0xC8 become 0.
4. The deque: state 3, then the allocator getter 0x006DC470 with heap 0 (caller cleans up); its first virtual slot (add a reference) is called while it is held in a stack temporary,
   the pointer is stored at +0xE0 and referenced again. +0xD0, +0xD8, +0xDC and +0xD4 become 0 in that
   order. The temporary's second slot (release) is called. State 4, then 7.
5. Returns `this`.

## 2. 0x00518C60: find the pending message for an actor id

One argument (the id); the callee removes 4 bytes. Returns the message's address or null.

1. Front (+0xD0) and back (+0xD4) are read once at the start; the storage start and end are read again
   where used. Element counts divide byte distances by 0x14 with the multiply-by-0x66666667 and shift-3
   form.
2. When front is at most back, the count is (back − front) / 0x14; otherwise it is (back − start) / 0x14
   plus (end − front) / 0x14.
3. For each i below the count: when i is less than (end − front) / 0x14 the element is front + i × 0x14
   (kept as a running offset), otherwise start + (i − that number) × 0x14. When its first word equals the
   id, its address is returned.
4. Null.

## 3. 0x00519A10: queue an activity for a newly spawned actor

`(actor id, template)`; the callee removes 8 bytes.

1. A message is built in the frame: the id; a script pointer from 0x004BF590 with 0; the template; the
   byte 0; the float −1.0.
2. The "add a message" step is written out in place: when the back (+0xD4) is not below the storage end
   (+0xDC) as unsigned values, the same test is made a second time and, when still true, the back becomes
   the front. Then, when the back equals the storage start, it becomes the storage end. The back goes down
   by 0x14.
3. 0x00518FB0 (push at the front) with the address of the message.

## 4. 0x00519C50: store the greatest range for an actor

`(actor id, float range)`; the callee removes 8 bytes.

1. §2 with the id. When found, its +0x10 takes the range and the function returns.
2. Otherwise a message is built as in §3 but with a null script pointer, template 0, byte 0 and the range,
   and is added the same way (the second test re-reads +0xD4 from memory), then pushed at the front.

## 5. 0x005191B0: block a type for a random time between two bounds

`(name key, int low, int high)`; the callee removes 12 bytes. Exception frame, handler 0x007118D8.

1. The random float is taken first. high − low + 1 is stored in the high argument's own slot and multiplied
   in as an integer by the FPU. The product is truncated in place (the control word is saved, set to round
   toward zero, the value stored to the low argument's slot, and the control word put back).
2. sum = that integer + low. The result is high when high is below the sum, else the sum.
3. A scoped heap (number 9) is built in the stack word pushed at entry; state 0.
4. When the result is greater than 0 (signed), 0x005190D0 on the list at +0x00 with (the key, the result);
   otherwise 0x00519060 on that list with the key.
5. The scoped heap ends (state −1).

## 6. 0x00519270: block one object for a random time between two bounds

`(object id, int low, int high)`; the callee removes 12 bytes. Exception frame, handler 0x007118F8.

1. The random part is as in §5.
2. The game keeps **low** when low is below the sum, else the sum, so the result is never more than low.
   (The bound used is the low one; the material does the same.)
3. Only when the result is greater than 0: a scoped heap (9) is built in the high argument's slot,
   0x005190D0 on the list at +0x20 with (the id, the result), and the heap ends. Nothing happens otherwise.

## 7. 0x00519370: `AttractPointTemplateGroup`, suppress the type's desirability

`(suppression data, int time, int mode)`; the callee removes 12 bytes; returns a bool.

1. When the mode is 2 (blocking for good): 0x00519010 on the data with the group's name (0x00673C00 on
   `this`); return true.
2. The low bound (+0x34) and high bound (+0x38) are read into registers.
3. When the mode is 0 (resetting): the user count is +0x30 minus 1. Otherwise (initialising): the low bound
   becomes −10000 − time (the constant 0xFFFFD8F0 is folded in; there is no call) and the high bound
   becomes high − time.
4. The count plus 1 is stored in the time argument's slot and loaded as an integer; p = 1.0 − 1.0 / that
   (both 1.0 from 0x00763FFC).
5. When p equals 0.0 (0x0072F994), or a random float is greater than p: §5 on the data with (the name, low,
   high) and the result is true. Otherwise false.

## 8. 0x00519490: `AttractPointTemplate`, make a new suppression entry

`(test time, suppression data, character, int time)`; the callee removes 16 bytes.

1. 0x00517D20 tests the character against the template's filter. The group is +0x5C.
2. False: the "block for good" branch is written out in place: 0x00519010 on the data with the group's
   name. Return.
3. True: the group's key text (+0x3C) is measured with a byte loop in place; the length is stored in the
   character argument's slot. When it is not 0, or the test time is 0 (while spawning): 0x00519060 on the
   data with the group's name (written out in place). Otherwise §7 on the group with (the data, the time,
   1).

## 9. 0x00519AD0: `AttractPointTemplate`, is it suppressing

`(test time, suppression data, character, int time)`; the callee removes 16 bytes; returns a bool.

1. The key is the group's name, kept in a local. 0x006E8E00 looks it up in the data's name list.
2. Not found: §8 with the same four arguments.
3. The "is blocked" test is written out in place: a second lookup, with the key now in the data
   argument's slot. True when found and the current game time is at most the entry's end (+0x14, signed);
   otherwise false.

## 10. 0x00519B50: `AttractPointTemplate`, a user finished the action

`(object id, suppression data)`; the callee removes 8 bytes.

1. When the group's key text is not empty, the interval is 10000.
2. Otherwise the group's suppression with "resetting" is written out in place: the user count +0x30 is
   loaded as a float (the minus 1 and plus 1 cancel and are folded away); p = 1 − 1/n. When p equals 0.0
   or a random float is greater than p: §5 on the data with (the group's name, +0x34, +0x38) and return.
   Otherwise the interval is 60000.
3. The per-object step is written out in place: §6 on the data with (the id, the interval, the interval).
   The material's "greater than 0" test is folded away.

## 11. 0x00519640: `AttractPoint`, refresh the cached "active" bit

`(int time now)`; the callee removes 4 bytes.

1. The group's key text is measured with a byte loop; the length and the key pointer are kept in two
   locals.
2. Empty: bit 0x04 of +0x94 is set, and +0x90 becomes 2 to the power 30, worked out with an integer
   power loop in place. Return.
3. Otherwise bit 0x04 is cleared. A best squared distance starts at 100.0 (0x42C80000) in a local.
4. The manager's point array (+0xC0 to +0xC4) is walked; 0x00518E30 is called for the begin and again for
   each end test; the iterator reuses the length local.
5. For each candidate, the "is of type" test is written out in place: the candidate template's name (null
   becomes the empty text at 0x0072FC64) is compared with the key two bytes per pass; when it does not
   match, the candidate's group name is compared the same way.
6. On a match: the squared distance from this point's position (+0x64) to the candidate's, summed z, then
   x, then y. When it is below the best, the best takes it. Then, when it equals the best, this point's
   bit 0x04 takes the candidate's bit 0x08 (shift, xor, and, xor).
7. +0x90 becomes the time now + 2000.

## 12. 0x00519CE0: `AttractPoint`, snap a character into the "using" state

`(character)`; the callee removes 4 bytes. Exception frame, handler 0x00711738.

1. 0x00518430 with (the address of a local direction, 0): the direction for "using", written out in place.
2. The character's slot at +0x74 (set position) with the address of +0x64; slot +0x78 (set direction)
   with the local direction.
3. 0x00571640 gives the character's animation object: +0x1CC to +0x1D4 take the position, +0x1C0 to +0x1C8
   the direction.
4. The activity is the template's +0x58. When its word at +0x30 is not 0: a temporary name is built from 0
   by 0x006ECD80 in the function's own argument slot (state 0), and 0x005756C0 is called with (the node
   name at activity + 0x30, the address of the temporary, 0.0). The material passes the float 0.0 where
   the game builds a name from 0 and adds a frame 0.0 default. The temporary is destroyed by 0x005E1BB0
   (state −1).
5. The "snapped at spawn time" message is written out in place: 0x00519960 on the manager (0x00518E30)
   with (the character's id at +0x10, `this`, 0).

## 13. 0x00519E80: pick a point at spawn time, random

`(character)`; the callee removes 4 bytes; returns a point or null. Exception frame, handler 0x00711948,
0x74 bytes of locals.

1. A suppression data object is built in the frame (0x00519150, state 0), then a set of rejected templates
   (0x006E8DE0, state 1). The result is null. The frame count (+0x34 of the flow object) is read. The end of
   the point array is cached.
2. For each point:
   - skip when its reserver (+0x8C) is not 0;
   - the attract-range test is written out in place: the character's position (through its +0x0C) minus
     the point's, summed x, y, z; the template's range (+0x3C) is squared by multiplying it by itself;
     reject when the squared range is below the squared distance;
   - 0x00519DD0 with (the character, the address of the suppression data, 0, 0) must be true;
   - 0x004E95D0 on the `CVManager` (pointer at 0x00822AF8) with (the position, the frame count) must be true;
   - the template is looked up in the rejected set (the key is in a local); when present, skip;
   - the template's "a new guy would use it if in range" is written out in place: 0x00517BA0 on the group
     with the template's +0x50. True: the point is the result and the loop stops. False: the template is
     inserted into the set by 0x005189E0.
3. On the way out the set is destroyed (state 0), then the data's two lists, +0x60 of the frame (state 2)
   and +0x40 (state −1), with the callback 0x005105B0.

## 14. 0x0051A040: pick a point at spawn time, nearest

`(character)`; the callee removes 4 bytes. Exception frame, handler 0x00711970.

1. The address of the character's position is stored back into the argument's own slot. The best
   squared distance starts at 9999999.0 (0x4B18967F). A suppression data object is built in the frame.
   The end of the array is cached.
2. For each point: the same range test as §13 (the point's fields are read directly) and 0x00519DD0 with
   (the character, the data, 0, 0). Then the squared distance from the character to the point, summed x,
   y, z. When it is below the best the best takes it; then, when it equals the best, the point becomes the
   result.
3. The data's lists are destroyed (state 1, then −1). The result is returned.

## 15. 0x0051A650: the boundary edge, centre of the edge

Hidden result pointer; the callee removes 4 bytes. The end point is worked out first, then the start
point, both in place (§0). The centre is (start + end) × 0.5 (0x007644EC); z is held in a local and the
result is stored x, y, z.

## 16. 0x0051A750: the boundary edge, point to aim at

`(result, walker, offset, anticipation)`; the callee removes 16 bytes.

1. 0x004014A0 with the walker gives a position-and-facing pair in a local.
2. 0x005737D0 on it with (the address of a temporary, the anticipation) moves it along its facing; the
   six words are copied back.
3. The end point in place.
4. 0x00512C30 (caller cleans up) with (the result, the pair, the end point, the offset, the sense).

## 17. 0x0051A8D0: the boundary edge, distance from the edge, pavement side

`(target)`; a float in st(0).

1. The start point in place. The offset target − start is kept in a local.
2. The side (§0). The direction (0x0051A7F0) goes into a local; 0x0051F300 with (that direction, the
   address of a local normal, the side). The normal is copied over the direction local.
3. The dot product, normal first, summed z, x, y.

## 18. 0x0051A980: the boundary edge, should a walker switch to this edge

`(walker position, offset, anticipation, allowance)`; the callee removes 16 bytes; returns a bool.

1. The start point is copied to a local; end − start goes to a second local.
2. length = anticipation + 3.0 (0x0072F990).
3. The second local is normalised by 0x00660640; the start moves back by it × anticipation (the three
   axes interleaved).
4. The pavement-side normal is written out in place into one local and copied to another.
5. The walker's position minus the start; the dot product is z and y with the normal first, then x with
   the difference first.
6. When the distance is below −allowance (the sign is flipped with `fchs`): false.
7. half width = offset + anticipation, but 0.5 when that sum is not above 0.5. It is stored in the
   anticipation argument's slot.
8. When the distance is below 0.0: when the half width is below the allowance it takes the allowance.
9. A position-and-facing pair is built in place in the frame (it shares the normal's bytes).
10. 0x0050F200 (caller cleans up) with (the pair, the walker position, the length, the half width, 0); its
    low byte is returned.

## 19. 0x0051AB80: the boundary edge, is the edge on the road side

No arguments.

1. §15 into a local.
2. The pavement-side normal in place, copied to a second local; then multiplied by −1.0 (0x007495E8) into
   a third local, x, y, z.
3. 0x0044AD80 on the triangle (+0x04) with (the centre, the reversed normal, 6.0 (0x40C00000)).
4. True when it returns 2 (road).

## 20. 0x0051AC20: the boundary edge, is the edge lined up with a direction

`(direction, float least dot)`; the callee removes 8 bytes; returns an `int` 0 or 1.

1. The edge's direction into a local; its y becomes 0; 0x006605D0 normalises it (the returned length is
   dropped).
2. The given direction is copied (stores z, y, x), its y set to 0, and normalised the same way.
3. The dot product, the given direction first, summed z, x, y.
4. 0 when it is below the least dot, else 1.

## 21. 0x0051ACD0: the boundary edge, the next edge along the border

Hidden result; the callee removes 4 bytes.

1. A neighbour triangle is built in a local by 0x0044AB30.
2. 0x0044AB80 on the triangle with (the edge index, the neighbour, the address of a reversed index); its
   result is ignored.
3. An edge is built in the frame: sense 0, the neighbour's two words, the reversed index.
4. This edge's direction; §20 on the new edge with (that direction, 0.0 — a default really pushed).
5. When false the new sense becomes 1 (the "flip" is folded to the constant).
6. The four words are copied to the result.

## 22. 0x0051AF70: `CoverManager`, has free entries

No arguments. (end − begin) shifted right 5 is compared, unsigned, with (capacity − begin) shifted right
5 (both arithmetic shifts); true when the first is below.

## 23. 0x0051B080: `CoverManager`, mark covers near a point as obstructed

`(int index, position)`; the callee removes 8 bytes.

1. count = (end − begin) shifted right 5, kept in a local.
2. A loop unrolled four times runs while i is below count − 3 (signed); a counter i + 2 is kept in the
   position argument's slot. A plain loop does the rest.
3. For each i other than the index: the squared distance from the cover's position to the given one,
   summed x, z, y. When it is below the float at 0x008239F0 (a static set at start-up to 1.0), bit 0x02
   of the extra record's +0x0B is set.
4. The unrolled copies keep address calculations whose results are not used.

## 24. 0x0051B880: `CoverManager`, occupy a cover

`(cover object, character)`; the callee removes 8 bytes. The occupier becomes the character's id (+0x10).
The cover's position is copied to a local (stores x, z, y), then §23 with (the cover's index, the local).
The material's validation call is not in the game.

## 25. 0x0051B8D0: `CoverManager`, reserve a cover

`(cover object, character, bool evict)`; the callee removes 12 bytes. The extra record's +0x04 takes the
id and +0x08 the evict byte. When evict is true and the occupier is not the id, the occupier becomes 0.
Then the copy and §23 as in §24.

## 26. 0x0051C850: the enemy manager, is the weapon text a plain number

`(text)`; the callee removes 4 bytes; `this` is not used.

1. Null or empty text: true.
2. 0x004C0DB0 with (the text, 0, the separators, the address of the pushed local, the address of the
   text argument's own slot) — the length is written over the argument.
3. For each character of the word (unsigned index, tested at the bottom, skipped for length 0): when it is
   below '0' or above '9' (signed compares), false.
4. True.

## 27. 0x0051CC00: the enemy manager, fill tunables from text

`(tunable set, text)`; the callee removes 8 bytes. The set pointer is moved to a register; its slot then
holds the length, and the text slot holds the start pointer. A 16-byte buffer is local.

For i from 0 while i is below 15:

1. 0x004C0DB0 with (the current start, 0, the separators, the text slot, the set slot).
2. When the length is above 0: n = length + 1, but 16 when that is above 16. 0x006DF640 with (the buffer,
   the start, n); 0x004C0880 with the buffer; both cleaned up together. The float goes to entry i. The
   start moves on by the length, and by one more when the character there is not 0.
3. Otherwise entry i becomes −1.0 (written as a constant word) and the start stays where it was.

## 28. 0x0051CF40: the enemy manager, pick from a weighted text list (static)

`(text)`; caller cleans up; returns an `int`. 0x9C bytes of locals: 32 floats, a 16-byte buffer, a total,
the start pointer and the length.

1. The total starts as the integer 0; the start is the text. 0x004C0DB0 with word number 1. When the length
   is 0, −1 is returned at once.
2. Loop, tested at the bottom on the length: when the count is not below 32 (unsigned) leave. n is the
   length + 1, but 16 when above 16; copy; convert; the float is stored to entry count and added to the
   total. The count goes up. The start moves on by the length and by one more when the character there
   is not 0. 0x004C0DB0 again with word number 1.
3. When the count is at most 0, −1.
4. r = a random float × the total, stored over the total. A running sum starts at 0.0. For i below the
   count: the sum takes entry i; when r is at most the sum, return i.
5. −1.

## 29. 0x0051D3E0: the enemy manager, set the tunables for a level and weapon type

`(unsigned level, weapon-type text, tunable text)`; the callee removes 12 bytes. `this` is kept in the
pushed local.

1. Nothing happens unless the level is below 3 (unsigned).
2. The weapon-type table: its size is the word at 0x007DF750 and its entries (8 bytes: a value, then a
   label) start at the pointer at 0x007DF754, re-read after every call. The type starts at −1. For every
   entry (no early exit, so the last match wins) the C library's case-blind compare (import at 0x0072F244)
   with (the text, the label); on 0 the type takes the entry's value.
3. Only when 0 ≤ type < 27: the entry is this + 0x60 + (level × 27 + type) × 4 (level × 27 worked out as
   ((level × 8 − level) × 2 × 2) − level). When it is null: 0x0043CE20 with (0x3C, 10), caller cleans up;
   the pointer is stored (no constructor, no null test) and §27 is called on `this` with (it, the tunable
   text).

## 30. 0x0051C8B0: the enemy manager, find an attack slot round the player

`(character, float wanted distance, bool has chainsaw, address of the chosen distance, address of the slot
information)`; the callee removes 20 bytes. No exception frame.

Tables: ring distances at 0x007410F8 (2.5, 5.0, 20.0, then the largest float); ring slot counts at
0x007410E8 (unsigned); the tolerance cosines at 0x00823A68 (one float per ring); the slot directions at
0x00823A28 (a 0x10-byte dynamic array per ring, 12-byte vectors).

1. The chosen distance takes the wanted distance first.
2. The ring is −1. For r from 0 while r is below 4 (unsigned): when the wanted distance is below the ring
   distance, the ring is r and the search stops. The ring is kept in a register and a local; there is no
   check that one was found.
3. The address of the player's position is the player's pointer (0x00825A78) + 0x64, kept in a local.
4. The loop:
   - the tolerance cosine of the ring goes to a local; the slot count to a register (the angular width
     the material works out is not used);
   - the vector from the player to the character: x to a local, y is set to 0 in its local while the
     y difference stays on the FPU, z to a local. The squared distance is summed z, x, then y, and kept;
   - 0x006605D0 normalises the local vector (the length is dropped). When its squared length (summed z,
     x, y) is below 0.00001 (0x00741148) it becomes (0, 0, 1);
   - the slot index is −1. When the count is above 0: the threshold cosine − 0.00001 is worked out once;
     for each slot (unsigned index) the dot product, the local vector first, summed z, y, x; when it is not
     below the threshold that slot is taken and the search stops;
   - the slot's occupier id is looked up by 0x00443A00 (caller cleans up). The occupier distance starts as
     the largest float; when found it is the squared distance from the player, summed z, y, x;
   - the factor is a function static: with the chainsaw, 0.81 at 0x00823A7C behind bit 0x1 of the word at
     0x00823A80; without, 0.25 at 0x00823A78 behind bit 0x2. Both are stored as finished constants;
   - when the character's squared distance is at most factor × occupier distance: the slot is emptied
     (evict) and taken;
   - otherwise, when the count is above 1: the farthest offset is count / 2 for ring 3 and count / 4
     otherwise (unsigned shifts). For i from 1 while i is at most that (signed): the slot (slot + i) mod
     count, then (slot − i + count) mod count (unsigned divides); the first that holds 0 is taken. The
     ring's data pointer is read once before this search;
   - when a slot was taken: the slot information takes the slot's direction (three words) and the
     tolerance cosine at +0x0C; the slot takes the character's id (+0x10); return;
   - otherwise the next ring's start sum = distance[ring] + 5.0 (0x00764544); when it is above
     distance[ring + 1] it is replaced by that. The chosen distance becomes (that + distance[ring]) × 0.5;
     the ring goes up by one and the loop repeats. There is no check on the last ring.

## 31. 0x0051D050: the enemy manager, pick a weapon for a reputation level

`(int reputation, text)`; the callee removes 8 bytes; returns a 32-bit name key in `eax`. Exception frame,
handler 0x007119FD (only for the static key).

1. 0x004C0DB0 with (the text, 1, the separators, the start, the length). When the length is above 0
   (unsigned):
   - §28 with the text; its argument and the following call's five are removed together (0x18 bytes);
   - 0x004C0DB0 with (the text, the result × 2, …); when the length is above 0: n = length + 1, but 16 when
     above 16, and 0x006DF640 copies into a 16-byte local buffer; otherwise the buffer's first byte is 0;
   - the text becomes the buffer.
2. The inventory slot is −1 when the text's first character is 0, else the C library's text-to-integer
   (import at 0x0072F1F0) of the text.
3. The weights are this + 0x1A4 + reputation × 0x28. The total is a float held in the text argument's slot,
   starting at 0.
4. The ten weapons are written out one after another (no loop): when the slot is −1 or byte i of +0x334
   equals it, weight i is added to the total (load, add, store each time).
5. When the total is above 0.0: r = a random float × the total, stored in the same slot. A sum starts at
   0.0 on the FPU. For i from 0 while i is below 10 (signed), for the same weapons: the sum takes weight i;
   when r is below the sum, i is picked and the loop stops. When a pick was made and it is at least 0 (the
   test is kept), the result is the key at +0x30C + i × 4.
6. Otherwise a function static: behind bit 0x1 of the word at 0x00823A8C, the key at 0x00823A88 is made by
   0x006DC230 (caller cleans up) with ("WeaponTemplateSuper38", 0) — the 0 is a default really pushed —
   with the exception state 0 while it is made. The key is returned.

## 32. Not in the material

- **0x00518970**: the destructor of the manager's message deque, a container template; the same shape as
  SPEC-088 §3 (0x00506850). Exception frame 0x007117DB; when the storage is not null it is freed through
  the allocator's slot 5, then the allocator's slot 1 releases it. Called from the manager's destructor
  for +0xD0.
- **0x00518A40**: a block-list template member: walks the list (0x006F2450 / 0x006F2470), finds the entry
  with the smallest end time (+0x14, kept on a "not greater or equal" test), erases it (0x006E9040) and
  frees the node with 0x006DC430 (10, node).
- **0x00519060**: a block-list template member, "make sure a key is not blocking": when the key is found
  its end time becomes now − 1; otherwise, when the count (+0x14) equals the capacity (+0x1C), 0x00518A40
  first, then 0x00518610 inserts (the key, now − 1).

## 33. What to check first when building

- §5 and §6 differ only in which bound the clamp keeps; §6 keeps the low one, so an object is never
  blocked longer than the low bound.
- §7 and §10 fold the "time when initialising" virtual and the minus-1/plus-1 pair to constants; there are
  no calls for them.
- §11 works out 2 to the power 30 with an integer loop; the ratchet sets the best first and then tests
  for equality.
- §12 builds a name from 0 where the material passes a float; the frame 0.0 is a default really pushed.
- §13 and §14 build a suppression data object in the frame and destroy its two lists by hand.
- §18's two clamps keep the constant 0.5 and the allowance respectively; check the comparison sides.
- §21 pushes the least-dot default 0.0; §31 pushes the key maker's default 0.
- §23 is unrolled four times with a counter kept in an argument slot.
- §26, §27 and §31 put the length or the start pointer in argument slots.
- §29 has no early exit from the table search and no constructor after the allocation.
- §30 has no checks on the ring index at either end; the two factors are function statics with guard bits.
- The repository's name for 0x0051A7F0 should be the edge's direction.
