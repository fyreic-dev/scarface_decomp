# SPEC-124: enemy manager weapons and tunables, intention arbitrator resets and pedestrian navigation: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the enemy manager, henchman manager,
pedestrian navigation and intention arbitrator sources and headers under the AI folder). Every step was then
read again in the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for
this page; nothing here is confirmed by a match.

All 34 functions sit between 0x0051D490 and 0x00522000. The class map could not place them because none of
them is a virtual slot. Four are container template bodies that the material does not have; the rest have
a body in the material.

## The list

Verdict: S = the material has it; N = not in the material (the game alone); R = already on another page.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 2 | 0x0051D490 | 386 | enemy manager | create a character's first weapon | S |
| 3 | 0x0051D620 | 165 | enemy manager | pick a weapon key from a data text | S |
| 20 | 0x0051D780 | 58 | container of 12-byte records | close a gap: move the tail down | N |
| – | 0x0051D830 | 936 | enemy manager | find a firing location | S, not yet written |
| 4 | 0x0051DBE0 | 97 | enemy manager | reserve room for defined tunables | S |
| 5 | 0x0051DCB0 | 209 | enemy manager | choose and apply a character's tunables | S |
| 20 | 0x0051DDF0 | 139 | container of 12-byte records | resize | N |
| – | 0x0051DF30 | 736 | enemy manager | constructor | S, not yet written |
| 20 | 0x0051E210 | 135 | container of 60-byte records | resize | N |
| 6 | 0x0051EA20 | 50 | intention arbitrator | per-frame reset | S |
| 6 | 0x0051EBB0 | 59 | intention arbitrator | full reset | S |
| 7 | 0x0051F300 | 196 | pedestrian navigation (static) | turn a forward vector into one of four directions | S |
| 8 | 0x0051F5F0 | 157 | pedestrian navigation | drift the offset from the boundary | S |
| 9 | 0x0051F8F0 | 82 | pedestrian navigation | is the lure still valid | S |
| 10 | 0x0051FA70 | 315 | pedestrian navigation | is there a dead end behind the lure | S |
| 11 | 0x0051FC80 | 467 | file-local helper of pedestrian navigation | work out the aim points round a box | S |
| 12 | 0x0051FE60 | 333 | pedestrian navigation | closest edge to a position, starting from the lure | S |
| 13 | 0x0051FFB0 | 130 | pedestrian navigation (static) | the shared edge store, made on first use | S |
| 20 | 0x00520070 | 135 | navigation container of 60 triangles | constructor | N |
| – | 0x00520130 | 828 | pedestrian navigation (static) | find the closest edge with a filter | S, not yet written |
| 14 | 0x00520470 | 211 | pedestrian navigation | make the first lure edge | S |
| 14 | 0x00520550 | 288 | pedestrian navigation | fill the lure with successor edges | S |
| 14 | 0x00520670 | 193 | pedestrian navigation | drop the first n lure edges | S |
| 15 | 0x00520900 | 157 | pedestrian navigation (static) | find the nearest triangle of a surface type | S |
| – | 0x005209A0 | 487 | pedestrian navigation | find the nearest flanking edges | S, not yet written |
| 15 | 0x00520CC0 | 207 | pedestrian navigation | make a new lure using a filter | S |
| – | 0x00520D90 | 659 | pedestrian navigation | try to switch to the other side of the path | S, not yet written |
| 16 | 0x005211F0 | 167 | pedestrian navigation | swap direction | S |
| 16 | 0x005212A0 | 210 | pedestrian navigation | update the stuck status | S |
| 17 | 0x00521380 | 626 | pedestrian navigation | steer round other pedestrians | S |
| 18 | 0x00521600 | 278 | pedestrian navigation | turn away from the player when facing them | S |
| 19 | 0x00521760 | 249 | pedestrian navigation | update the lure | S |
| – | 0x00521860 | 1,821 | pedestrian navigation | avoid an obstacle by its bounding box | S, not yet written |
| – | 0x00521F80 | 1,497 | pedestrian navigation | update collision avoidance | S, not yet written |

No function on the list is already on another page (no R).

## 0. Things many of these use

Layouts used. Only the members that these functions touch are given.

enemy manager (allocated as 0x340 bytes): +0x40 begin, +0x44 end and +0x48 capacity end of the defined
tunable name array (8-byte records); +0x50 the defined tunable data array (reserved through 0x0051D2E0).

intention arbitrator: +0x00 the facing intention (cleared by 0x00570BB0); +0x04 to +0x0B eight request
priorities, one byte each; +0x0C motion, +0x0D facing, +0x0E gun-up and +0x0F look priority bytes; +0x10 to
+0x2F thirty-two button priority bytes. "Unset" is the byte 0xFF.

pedestrian navigation (0x84 bytes):
- +0x00 the lure ring (below); +0x14 the "swap sides" timer, +0x18 the "flee the other way" timer, +0x1C the
  "switch lanes" timer, +0x20 the "last sidewalk triangle" timer;
- +0x50 0 while walking, 1 while fleeing; +0x54 the bonus look-ahead while avoiding (float); +0x58 the
  wanted offset from the boundary (float); +0x5C the owning character;
- +0x60 the stuck detector: +0x60 its last check status (0 means no problems), +0x64 its timer, +0x74 the
  position it last saw (12 bytes);
- +0x4C the number of flee swaps left before cowering (int); +0x81 the lure-is-valid byte; +0x82 the
  "drifting outwards" byte.

The owning character: +0x54 its facing direction, +0x64 its position.

The lure ring at +0x00 holds three edge pointers: +0x00 the front pointer, +0x04 the back pointer, +0x08 the
storage begin, +0x0C the storage end. The game uses it in these shapes, always written out in place:
- Element i: n = (end − front) / 4; when i < n the element is front[i], otherwise begin[i − n].
- Empty: front equals back.
- Push: only while back is below end. If back is non-null the pointer is stored there; back moves on by 4;
  if back now equals end it goes back to begin; if front now equals back, back is set to back + (end −
  begin), which puts it past end and marks the ring full.
- Pop the front: if back is at or past end it first takes the value of front; then front moves on by 4 and
  goes back to begin on reaching end.
- The last element: if back equals begin, end − 4; otherwise if back is past end, front − 4; otherwise
  back − 4.

A boundary edge is 16 bytes: +0x00 its sense (0 or 1), then a navigation triangle reference of 8 bytes at
+0x04, which counts as null when the word at +0x08 is 0. Edge helpers, called with the edge in ECX:
0x0051A3D0 flip the sense; 0x0051A430 default constructor; 0x0051A530 make the successor (hidden result
pointer, then 0); 0x0051A5F0 start point; 0x0051A650 centre point (hidden result); 0x0051A7F0 the edge's
direction (hidden result); 0x0051A8D0 signed distance from the edge towards the sidewalk (point pointer);
0x0051A980 "should the walker switch to me" (position pointer, offset, look-ahead, allowance);
0x0051AC20 "is aligned with a direction" (direction pointer, minimum dot); 0x0051A750 aim point (hidden
result, owner, offset, look-ahead); 0x0051ACD0 the triangle on the far side (hidden result).

The shared edge store (§13) is 16 bytes: +0x00 begin, +0x04 end, +0x08 capacity end of edge pointers. Its
push, written out in place: only while end is below capacity end; end moves on by 4 and the pointer is
stored at the old end if that was non-null. When the store is full nothing is pushed and nothing grows.

A "ratchet" in this page is an 8-byte record: +0x00 the best value so far (float), +0x04 a byte that is
nonzero when the lowest value wins and 0 when the highest wins. The game writes its "offer a value" test out
in place each time: when lowest wins, the value replaces the best when it is less than it; when highest
wins, the value replaces the best when it is not less than it; the chosen number is stored back as the best,
and the test is true when the offered value equals the stored best (an exact float compare). Local-only
ratchets have no rule byte in memory; their start value is 9999999.0 (the bit pattern 0x4B18967F).

The game's distance-squared sums are not all in the same order; each section gives the order.

## 1. Heaps and memory used by the lure

The lure's edges are made and freed under a scoped heap whose heap number is read from the static word at
0x007C95A4 (it holds 10): 0x0043C710 constructs the scoped heap on a stack local with that number and
0x0043C730 ends it. Freeing uses a scoped deallocator on a stack local instead: 0x0043C800 with the same
number, ended by 0x0043C820. New blocks come from 0x0043CE00 (size, caller clean-up) and are freed by
0x0043CE70 (pointer, caller clean-up).

## 2. 0x0051D490: enemy manager, create a character's first weapon

This-call, one argument (the character), callee clean-up (returns 4). It has an exception frame
(handler 0x00711A37) for its three function statics, all kept in the guard word 0x00823A9C.

1. Static key A (guard bit 1, value at 0x00823A98): made once with 0x006DC230 (the text "initialWeapon", 0),
   caller clean-up. The frame state is 0 while it is made and −1 afterwards.
2. The character is read into a register. Its data-field text is fetched with 0x00444130 on the character
   with (key A, 0).
3. 0x0051C850 on this with that text: when true, the reputation level comes from 0x004317D0 and the weapon
   key from 0x0051D050 on this with (the reputation, the text). When false, the key is 0x006DC230 (the
   text, 0).
4. Static key B (guard bit 2, value at 0x00823A94): 0x006DC230 ("none", 0), frame state 1.
5. When the weapon key equals key B: the character's data field is set with 0x00444EA0 on the character
   with (key A, 0, the text "none" at 0x0073AC68). Return.
6. Otherwise, when the key is 0, it becomes static key C (guard bit 4, value at 0x00823A90): 0x006DC230
   ("WeaponTemplateColt45", 0), frame state 2.
7. The template is looked up with 0x004447B0 (the key), caller clean-up. The result is stored in the stack
   slot that held the character argument (the character is already in a register). When it is null,
   return.
8. 0x00572760 on the character with (the address of that slot, 0, 0): the game passes the address of the
   template pointer and two zeros.
9. 0x0058DB80 on the character's +0x2AC (fill the ammunition).
10. 0x0051CD80 on this with (the character, the template).
11. The template's name from 0x00673C00 on the template; then 0x00444EA0 on the character with (key A, 0,
    that name). Return.

Against the material: the type check on the found object is not a separate step in the game; the
material's assertion is gone; the inventory call takes three arguments where the material shows two.

## 3. 0x0051D620: enemy manager, pick a weapon key from a data text

This-call, one argument (the text), returns a key, callee clean-up (4). Exception frame 0x00711A5D.

1. 0x0051C850 on this with the text: true → 0x004317D0 for the reputation, then 0x0051D050 on this with (the
   reputation, the text); false → 0x006DC230 (the text, 0).
2. A function static "none" key, guard word 0x00823AA4 bit 1, value 0x00823AA0, made with 0x006DC230
   ("none", 0) under frame state 0.
3. When the key equals that static the result is 0; otherwise the key.

## 4. 0x0051DBE0: enemy manager, reserve room for defined tunables

This-call, one argument (count), callee clean-up (4). No exception frame.

1. When the count is not 0: 0x006DC390 (heap 10, count × 8 bytes), caller clean-up, stored at +0x40. When
   that is non-null, +0x44 takes the same pointer and +0x48 the pointer plus count × 8. When it is null,
   +0x40, +0x44 and +0x48 are 0.
2. When the count is 0: +0x40, +0x44 and +0x48 are set to 0.
3. Either way: 0x0051D2E0 on +0x50 with the count.

The first array's reserve is written out in place and assumes the array is empty: nothing old is copied or
freed. The second one is a call.

## 5. 0x0051DCB0: enemy manager, choose and apply a character's tunables

This-call, one argument (the character), callee clean-up (4). Exception frame 0x00711A7D.

1. 0x0051DC50 on this with the character's word +0x0C (its hash key). Found → step 5.
2. When the character's word +0x08 (its script class text) is non-null: 0x006DC230 (that text, 0) and
   0x0051DC50 with the result. Found → step 5.
3. Call the character's first virtual slot; read +0x18 of the object it returns (the class hash);
   0x0051DC50 with that. Found → step 5.
4. A function static "Base" key (guard word 0x00823AAC bit 1, value 0x00823AA8, 0x006DC230 ("Base", 0)
   under frame state 0). 0x0051DC50 with it. Not found → return. Found → step 6 (no custom flag).
5. 0x00573430 on the character with 1 (has custom tunables).
6. 0x0051CCA0 on this with (the character, the record found). Return.

## 6. 0x0051EA20 and 0x0051EBB0: intention arbitrator, per-frame and full reset

Both this-call with no arguments.

The per-frame reset (0x0051EA20): 0x00570BB0 on +0x00; then the bytes +0x0C, +0x0D and +0x0E become 0xFF;
then the thirty-two button bytes become 0xFF, written as eight 4-byte stores of 0xFFFFFFFF from +0x10 to
+0x2C. The look byte +0x0F and the eight request bytes are left alone.

The full reset (0x0051EBB0): the same steps written out again, the look byte +0x0F also becomes 0xFF (stored
after the pointer to the object is loaded again), and the function ends with a tail jump to 0x005709F0 (clear
the look request).

## 7. 0x0051F300: pedestrian navigation, turn a forward vector into one of four directions

Static, plain call, caller clean-up, three arguments: (the forward vector pointer, the result pointer, the
direction number).

1. The forward vector is copied to the result; its y becomes 0.0; 0x006605D0 normalises the result in place
   (its float return is dropped).
2. A jump table at 0x0051F3B4 on the number: 0 leaves it; 1 gives (−z, 0, x); 2 gives (z, 0, −x); 3 negates all
   three; any number above 3 returns with the flattened vector.

## 8. 0x0051F5F0: pedestrian navigation, drift the offset from the boundary

This-call, one float argument (the elapsed time), callee clean-up (4).

1. The step is the argument × 0.004 (0x0073C458); the game keeps it in the argument's own stack slot.
2. A random float from 0x004C10F0; when it is below 0.1 (0x00730C8C) the +0x82 byte is toggled.
3. The sign is +1.0 (0x00763FFC) when +0x82 is set and −1.0 (0x007495E8) otherwise.
4. The new offset is sign × step + the float at +0x58.
5. When the new offset is below 0.8 (0x007303C8): +0x82 becomes 1 and +0x58 becomes 0.8. Otherwise, when the
   old +0x58 is above 1.6 (0x0073102C): +0x82 becomes 0 and +0x58 becomes 1.6. Otherwise +0x58 takes the new
   offset. (The upper test reads the member, not the new value: the game does this.)

## 9. 0x0051F8F0: pedestrian navigation, is the lure still valid

This-call, no arguments, returns a bool.

1. When +0x81 is 0, return false.
2. For i from 0 to 2: element i of the ring (the shape in §0, n worked out once before the loop). When that
   edge's word +0x08 is 0 (the triangle is null), return false.
3. Return the +0x81 byte.

## 10. 0x0051FA70: pedestrian navigation, is there a dead end behind the lure

This-call, no arguments, returns a bool.

1. The leading edge is element 0 of the ring. The owner's position is the owner + 0x64.
2. The test direction: 0x0051A7F0 on the leading edge into a stack local.
3. A 16-byte copy of the leading edge is flipped with 0x0051A3D0.
4. Seven tries (the counter is decremented before each try's first call):
   1. 0x0051A530 on the copy with (a result local, 0); the result is copied back over the copy.
   2. Its start point from 0x0051A5F0, kept in a separate local.
   3. 0x0051AC20 on the copy with (the test direction, 0.93 given as the bits 0x3F6E147B). When true: the
      absolute value of 0x0051A8D0 on the leading edge with the start point; when that is below 8.0
      (0x00764000), return true.
   4. The squared distance from the start point to the owner (owner minus start), summed z, x, y. When it is
      above 625.0 (0x00741290), return false.
5. After seven tries, return false.

## 11. 0x0051FC80: work out the aim points round a box

A static function of the navigation source file. Plain call, caller clean-up, seven arguments in this order:
the box (low corner at +0x00, high corner at +0x0C), the two edges (16 bytes each), the two "highest" ratchets,
the two "second" ratchets, the two best points (12 bytes each), the two second points, and two bools.

Three loops: the x choice 0 to 1 (outer), the z choice 0 to 1, then the edge e 0 to 1 (inner).

1. The corner: x is the box's low x when the x choice is 0 and its high x otherwise; z likewise from low z or
   high z; y is low y + 0.5 (0x007644EC).
2. For each edge e:
   1. The old best of highest-ratchet e is kept in a stack local.
   2. The distance is minus 0x0051A8D0 on edge e with the corner.
   3. When it is at most 0.0, bool e becomes true.
   4. The distance is offered to highest-ratchet e (the in-place test from §0).
   5. When that wins: second point e takes best point e (x and y, then z); the kept old best is offered to
      second-ratchet e and the answer is not used; best point e takes the corner.
   6. When it does not win: the distance is offered to second-ratchet e; when that wins, second point e takes
      the corner (z is written first, then x and y).

The game finds second-ratchet e and second point e by adding the gap between the argument pointers to the
running pointers, so only four pointers walk in the loop. This matches the material in effect.

## 12. 0x0051FE60: pedestrian navigation, closest edge to a position, starting from the lure

This-call, a hidden result pointer, then (the position pointer, the depth), callee clean-up (0x0C). Returns
the result pointer.

1. The result starts as a copy of the leading edge (ring element 0). One local ratchet (lowest wins) starts
   at 9999999.0 and is shared by both passes.
2. Two passes, sense 0 then 1. Each pass copies the leading edge into a local and, in pass 1, flips it.
3. Then the depth count of steps (none when the depth is at most 0): the centre from 0x0051A650 on the
   local copy; the squared distance from the position to it (centre minus position), summed z, y, x; offer it
   to the ratchet; when it wins, the result takes the local copy.
4. The local copy is never moved on inside that loop, so every step measures the same edge (the game does
   this, as the material does).
5. The 16 bytes are written to the result pointer.

## 13. 0x0051FFB0: pedestrian navigation, the shared edge store

Static, no arguments, returns the store pointer. A static pointer at 0x00823B90 without a guard bit (null
means not made yet). Exception frame 0x00711B0B.

1. When the pointer is non-null, return it.
2. 0x006DC360 (heap 10) and 0x0043CE00 (16) are cleaned up together by one stack adjustment.
3. When the block is null the static becomes 0. Otherwise, under frame state 0, 0x0051FBD0 on the block with
   (three times the word at 0x0073CC78, which holds 20, so 60; the address of a one-byte stack local); the
   static takes the result.
4. Return the static. Nothing restores the heap afterwards.

## 14. 0x00520470, 0x00520550 and 0x00520670: making and dropping lure edges

### 0x00520470: make the first lure edge

This-call, one argument (an edge pointer), callee clean-up (4). Exception frame 0x00711B68.

1. The scoped heap from §1 (frame state 0).
2. 0x0043CE00 (16). When non-null, the 16 bytes of the argument are copied in; otherwise the pointer is null.
3. The store from §13 is fetched and the pointer pushed onto it (§0 shape).
4. Then the pointer is pushed onto the lure ring (§0 shape). When the ring is full it is not pushed, but it
   is already in the store.
5. The scoped heap ends (state −1).

### 0x00520550: fill the lure with successor edges

This-call, no arguments. Exception frame 0x00711B93.

While the ring's back pointer is below its end:
1. The scoped heap from §1.
2. 0x0043CE00 (16), with frame state 1 while the block is in flight.
3. When non-null: the last element of the ring (§0 shape; the game writes the call out three times, once per
   branch of that shape) gets 0x0051A530 with (the new block, 0), so the successor is built straight into
   the block. When null, the pointer stays null.
4. The pointer is pushed onto the ring, then onto the store (the other order from 0x00520470).
5. The scoped heap ends; the loop tests the back pointer again.

### 0x00520670: drop the first n lure edges

This-call, one argument (n), callee clean-up (4). Exception frame 0x00711BA8.

1. The scoped deallocator from §1 (frame state 0).
2. n times (nothing when n is 0): when the ring is empty, stop. Otherwise take the front pointer and pop the
   front (§0 shape). Search the store from begin to end for that pointer; when found, end moves back by 4 and,
   when the found slot is below the new end, the last pointer is moved into it. Then 0x0043CE70 frees the
   edge.
3. The deallocator ends.

## 15. 0x00520900 and 0x00520CC0: nearest triangle of a type, new lure

### 0x00520900: find the nearest triangle of a surface type

Static, plain call, caller clean-up, three arguments: (the owner, the result triangle pointer, the surface
type). Returns a bool.

1. The owner's engine object from 0x005731C0. When 0x004063F0 on it is false, return false.
2. The triangle under it from 0x00449390 (a hidden result local, the engine object), caller clean-up. Its
   surface type from 0x004493F0. When that equals the wanted type, the 8 bytes are copied to the result and
   the answer is true.
3. Otherwise a local edge is default-constructed (0x0051A430) and 0x00520740 is called with (the owner, the
   address of that edge, the type), caller clean-up. When true, 0x0051ACD0 on the edge gives a triangle
   reference into a local, and its two words at +0x04 and +0x08 go to the result. The answer is what
   0x00520740 returned.

### 0x00520CC0: make a new lure using a filter

This-call, two arguments (a filter object pointer, a position-and-facing pair pointer), callee clean-up (8).
Returns a bool.

1. 0x00520670 on this with 3, then +0x81 becomes 1 (the material's "drop the lure data" in place).
2. A local edge is default-constructed. The override triangle pointer starts null.
3. The owner's engine object; when it is not standing on a navigation triangle (0x004063F0 false), return
   false. The lure has already been dropped and +0x81 left at 1.
4. The triangle under it and its surface type (as in 0x00520900). When the type is 2, 0x00520900 is called
   with (the owner, a local triangle, 0); when that is true, the override pointer is the address of that
   local.
5. A local sidewalk flood-fill filter (only its table pointer 0x00741264 is written).
6. 0x00520130 with (the owner, the filter argument, the flood-fill filter, the pair argument, the local edge,
   12, the override pointer), caller clean-up. False → return false.
7. 0x00520470 on this with the edge, then 0x00520550, then 0x00520820 on this with the override pointer.
   Return true.

## 16. 0x005211F0 and 0x005212A0: swap direction, stuck status

### 0x005211F0: swap direction

This-call, no arguments.

1. A 16-byte copy of the leading edge (ring element 0).
2. 0x00401670 (a hidden result local, the owner), caller clean-up: a position-and-facing pair with the facing
   turned round.
3. A local "no filter" object (its table pointer 0x0074125C). 0x00520CC0 on this with (that object, the
   pair).
4. When the ring is now empty: the copy is flipped (0x0051A3D0), then 0x00520470 with it and 0x00520550.
5. The +0x18 timer is set with 0x00401460 (1500, 2800).
6. +0x54 becomes 0.0.

### 0x005212A0: update the stuck status

This-call, two arguments (the minimum distance as a float, the allowed time as an int), callee clean-up (8).

1. The owner's position is copied into a local.
2. When 0x00572270 on the owner is false: the detector's timer (+0x64) is reset with 0x00401490 and +0x74
   takes the position. Return.
3. 0x0051F4E0 on the detector (+0x60) with (the position, the distance, the time). False → return.
4. When fleeing (+0x50 is 1) and 0x00573230 on the owner is false: the owner's behaviour from 0x00574010, then
   0x005085D0 on it; then, when the ring is not empty, +0x81 becomes 0. Return.
5. Otherwise: 0x005211F0 on this; the detector's timer is reset (0x00401490) and +0x74 takes the position.

## 17. 0x00521380: pedestrian navigation, steer round other pedestrians

This-call, two arguments (the position pointer, the direction pointer, changed in place), callee clean-up
(8).

1. The reach is 6.0 (0x00746164) when fleeing, 2.5 (0x00764004) otherwise; its square is kept in a local.
2. The sideways vector is (−z, 0, x) of the direction, then normalised with 0x006605D0 (return dropped).
3. The character set is the static at 0x00822AF8, then its +0x40; the count is the 16-bit word at +0x38
   (sign-extended) and the array pointer at +0x30. The best ratchet (lowest wins) lives on the FPU stack and
   starts at the squared reach. The closest character is null; its sideways distance starts at 0.0.
4. For each character (the index is used as a 16-bit number):
   1. The squared distance from the character to the position (position minus character), summed z, y, x; it
      is stored in the stack slot of the direction argument. When it is above the best, skip.
   2. The offset to the character is character minus position, x and z only.
   3. The ahead test: offset z × direction z + offset x × direction x + direction y × 0.0 (the game really
      multiplies by 0.0 at 0x0072F994). When it is at most 0.0, skip.
   4. The sideways distance: offset z × sideways z + offset x × sideways x + sideways y × 0.0. Its absolute
      value is taken by clearing the sign bit of a copy kept in the position argument's slot. When that is
      above 0.75 (0x00746138), skip.
   5. The ratchet test, in place: a lower distance replaces the best; the character wins when its distance
      equals the best (so on a tie the later one wins). A winner sets the closest character, its sideways
      distance, and the stored offset (x, 0.0, z).
5. When there is no closest character, return.
6. Its facing (+0x54, +0x58, +0x5C) dotted with the direction, summed z, y, x. When it is above 0.707
   (0x00737E04), 0x00521170 on this (try to switch lanes).
7. The sign is +1.0 when the sideways distance is below 0.0 and −1.0 otherwise.
8. The direction becomes the stored offset + sideways × 0.75 × sign (each part scaled by 0.75 first, then by
   the sign), written z, x, y, and is normalised in place with 0x006605D0.

## 18. 0x00521600: pedestrian navigation, turn away from the player when facing them

This-call, one argument (the player position pointer), callee clean-up (4).

1. When the ring is empty, return.
2. The squared distance from the owner to the player (player minus owner), summed x, z, y. Unless it is below
   900.0 (0x0074811C), return.
3. 0x004420E0 on the owner with the player position. Unless that is above 0.35 (0x007412AC), return.
4. The look-ahead is 1.0 while fleeing and 0.1 otherwise, kept in the argument's own slot. The aim point comes
   from 0x0051A750 on ring element 0 with (a local, the owner, +0x58, the look-ahead).
5. 0x004420E0 on the owner with that aim point. Unless it is above 0.0, return.
6. When 0x0051FA70 is true, the +0x18 timer is set with 0x00401460 (3000, 4000); otherwise 0x005211F0.
7. +0x4C is decreased by 1; when it is at most 0, the owner's behaviour (0x00574010) gets 0x005085D0.

## 19. 0x00521760: pedestrian navigation, update the lure

This-call, one float argument (the obstacle allowance), callee clean-up (4).

1. The stuck update is written out in place: the distance is 1.0 while fleeing and 0.5 otherwise; the time is
   2500 when the detector status (+0x60) is nonzero and 1500 when it is 0. 0x005212A0 on this with (the
   distance, the time).
2. A safety count starts at 5. While it is above 0:
   1. For the ring index 2, then 1 (counted with i = 1, 2 and the index 3 − i):
      1. The look-ahead is the larger of +0x54 and the constant (1.5 at 0x0073EB58 while fleeing, 0.1 at
         0x00730C8C otherwise); when they are equal the member is used.
      2. 0x0051A980 on that ring element with (the owner + 0x64, +0x58, the look-ahead, the allowance).
      3. When true: 0x00520670 with the index, then 0x00520550; the safety count drops by i; go back to the
         safety test.
   2. When neither index triggers, return.

## 20. The four container bodies (not in the material, from the game alone)

- 0x0051D780: on a container of 12-byte records (+0x04 its end), arguments (the destination, the source),
  callee clean-up (8). Copies records from the source up to the end down onto the destination, then stores
  the new end. Not in the material, from the game alone.
- 0x0051DDF0: resize for the same 12-byte records. When storage is null it first reserves the count
  (0x0051D340). Growing past capacity goes through 0x0051D390, otherwise the new records are filled by
  0x006AD060. Not in the material, from the game alone.
- 0x0051E210: the same resize for 60-byte records (reserve 0x0051D2E0, grow 0x0051DE80, fill 0x0051DEC0). Not
  in the material, from the game alone.
- 0x00520070: constructor of a navigation container holding 60 triangles of 12 bytes. It moves 0x2D0 bytes
  from +0x2DC down to +0x0C, then builds the 60 triangles at +0x2DC with their float +0x08 set to 0.0. Not in
  the material, from the game alone.

## 21. Not yet written

0x0051D830 (find a firing location), 0x0051DF30 (the enemy manager's constructor), 0x00520130 (find the closest
edge with a filter), 0x005209A0 (nearest flanking edges), 0x00520D90 (switch to the other side of the path),
0x00521860 (avoid an obstacle by its bounding box) and 0x00521F80 (update collision avoidance) have a body in
the material but no section on this page yet. A few facts already read in the game, for whoever writes them:
- 0x0051DF30 is the constructor of the 0x340-byte object made by 0x0051E2A0 (static pointer 0x00823A20),
  exception frame 0x00711AAE; it clears 0x51 words from +0x60 and 0x5A words from +0x1A4, and for ten
  entries writes 0 to the word array at +0x30C and 0xFF to the byte array at +0x334.
- 0x00520130 is a plain call with seven arguments, uses an 8-aligned frame, exception frame 0x00711B56.
- 0x00521F80 uses the text "PedestrianCollisionProbeGroup".

## 22. What to check first when building

- §0: the ring and store shapes are written out in place every time; nothing is a call. The store never grows.
- §2: the found template is kept in the character argument's stack slot and its address is passed on.
- §4: only the first array's reserve is written out, and it assumes the array is empty.
- §6: the full reset ends in a tail jump; the per-frame reset leaves +0x0F alone.
- §8: the upper bound test reads +0x58, not the new value.
- §12: the inner loop never moves to another edge.
- §14: the first-edge maker pushes onto the store before the ring; the successor filler does the reverse.
- §15: a failed new lure still leaves the old lure dropped and +0x81 set.
- §17 and §18: the sums run in different orders (z, y, x; then x, z, y); §17 multiplies by 0.0 for real.
- §19: equal look-aheads take the member; the safety count drops by the loop counter, not by 1.
