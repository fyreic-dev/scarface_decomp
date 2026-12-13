# SPEC-122: the stimulus table and staggered queue, cover notices, panic flee, shark circling, attitude and attract-point helpers: 34 functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the contributor's own copy (the AI folder). Every step was then read again in the
PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for this page;
nothing here is confirmed by a match.

These 34 open functions sit in the game-object range, have no class in the class map and no earlier page
mentions them. Verdicts: S = the material has the function; N = the material does not have it; R = already on
another page (none here). Seven large `AIBehavior` members are identified but not yet written; their rows say
where the material keeps them.

Conventions used below. "Game time" is the word at +0x2C of the object whose pointer is stored at 0x0080AC04.
"Look up" is the handle resolver at 0x00443A00 (one argument, caller pops). "Allocate" is 0x0043CE20 (size,
heap number). "Random" is 0x004C10F0, a float in the unit range. "The empty text" is the byte at 0x0072FC64.
"Fixed text" is the 0x24-byte string of the engine: a null source gives the empty text, and assignment is
expanded in place as a byte copy loop that stops after the terminating zero.

## The table

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | 0x00509F40 | 117 | `AICoverState` | a damage notice: drop out of cover and set a wait | S |
| 2 | 0x0050A330 | 133 | `AICoverState` | ask to find cover with a given cover object | S |
| 3 | 0x0050B430 | 119 | staggered-event record (0x54 bytes) | copy constructor | S |
| 4 | 0x0050B7E0 | 125 | the staggered stimulus queue at `AIBehavior`+0x3EC | add one event | S |
| 5 | 0x0050B860 | 374 | the same queue | squeeze out the expired records | S |
| 6 | 0x0050B9E0 | 291 | the same queue | update before the tasks run | S |
| 7 | 0x0050BB10 | 223 | the same queue | update after the tasks run | S |
| 8 | 0x0050C300 | 106 | the event-data packet | constructor | S |
| 9 | 0x0050C3B0 | 114 | the stimulus event base | constructor | S |
| 10 | 0x0050C8D0 | 367 | `AIStimulusTable` | add an event entry | S |
| 11 | 0x0050CA70 | 219 | `AIStimulusTable` | find an event entry | S |
| 12 | 0x0050CC10 | 132 | the compound table at `AIBehavior`+0x388 | does any table have this sense | S |
| 13 | 0x0050CCA0 | 244 | the compound table | is there an entry with this reaction type | S |
| 14 | 0x0050F2F0 | 115 | `AITask_CodeAbstract` (static) | a position is inside the observer's near cone | S |
| 15 | 0x00511B30 | 756 | `AITask_PedFlee` | the panic-flee state machine | S |
| 16 | 0x00512C30 | 281 | shark task (static) | aim point for circling a target | S |
| 17 | 0x00512EF0 | 262 | shark task | circle the target | S |
| 18 | 0x00513000 | 479 | shark task with a swimmer | bite, or close in | S |
| 19 | 0x005178D0 | 320 | the pedestrian attitude module | attitude from reputation and the balls meter | S |
| 20 | 0x00517A40 | 96 | attract points (file-local) | make or fetch the manager's game group | S |
| 21 | 0x00517D20 | 146 | `AttractPointTemplate` | a character passes the script filter | S |
| 22 | 0x00518510 | 174 | `AttractPointManager` | find an existing point at a position | S |
| 23 | 0x005186B0 | 49 | `AttractPointTemplate` | set the "activate keying on nearest" text | S |
| 24 | 0x00508690 | 91 | deque of staggered-event records | destructor | N |
| 25 | 0x005153C0 | 760 | library sort over 8-byte records | partition loop | N |
| 26 | 0x005156C0 | 136 | library sort | insertion sort | N |
| 27 | 0x00515750 | 79 | library sort | heap sort fallback | N |
| 28 | 0x00506CB0 | 2742 | `AIBehavior` | turn the movement intention into motion (material aibehavior.cpp, around lines 6764 to 7044) | S, not yet written |
| 29 | 0x00507820 | 3185 | `AIBehavior` | sensing pass (material around lines 1230 to 1686) | S, not yet written |
| 30 | 0x00508930 | 903 | `AIBehavior` | pedestrian navigation (material around lines 7759 to 7898) | S, not yet written |
| 31 | 0x00508CC0 | 755 | `AIBehavior` | the per-frame behaviour step (material around lines 7908 to 8090) | S, not yet written |
| 32 | 0x00509D00 | 265 | `AIBehavior` | step while in a vehicle (material aibehaviorinvehicle.cpp, first function) | S, not yet written |
| 33 | 0x00509B40 | 435 | `AIBehavior` | step while in an undamaged vehicle (same file, second function) | S, not yet written |
| 34 | 0x00509850 | 741 | `AIBehavior` | step in a vehicle with a target to engage (same file, third function) | S, not yet written |

## Layout used

`AICoverState` (see SPEC-025 C.0 and LAYOUT-AICoverState): +0x10 the owner behaviour, +0x18 the cover object
handle, +0x34 the time before which cover is not used, byte flags +0x41 (a task asked), +0x43 (the cover
object came from a task), +0x45 (a cover request is pending). 0x00673C00 returns the current state; 0x004ABE50
asks for a new state (SPEC-093).

Staggered-event record, 0x54 bytes: +0x00 the event table, +0x04 a three-word vector, +0x10 to +0x20 a
five-word smart position, +0x24 a fixed text, +0x48 a unique id, +0x4C a shared counted integer (copied by
0x0052C260, released by 0x0052C290, read by 0x0052C360), +0x4E a byte flag "may promote", +0x50 the time it
was posted.

The queue (at `AIBehavior`+0x3EC, see SPEC-088): a circular buffer of records with front +0, back +8, start
+0xC, end +0x10 (back at or past end means full); a circular buffer of unsigned indices (the "death list") with
front +0x18, back +0x1C, start +0x20, end +0x24; +0x2C last promotion time; +0x30 last add time; the owning
behaviour at +0 of each record's table. Popping the front: if back is at or past end, back takes the front value
first; then front moves one element on and wraps to start when it reaches end. Pushing an index: only when
back is below end; store, move back on, wrap; if front then equals back, back is moved past end by the buffer
length to mark it full.

`AIStimulusTable` (SPEC-061): +0x20 vector of entry pointers with a signed 16-bit count at +0x28; +0x30 vector
of 4-byte data copies with a signed 16-bit count at +0x38; +0x44 a bitfield whose words start at its +4.
An entry is 0x44 bytes: byte +0 priority, byte +1 sense, upper 16 bits of the first word packed as four
nibbles (from bit 16: sense alert, friend-or-foe, react, react alert), +4 fixed text (script sense), +0x24
fixed text (react).

Stimulus event base, 0x50 bytes: +0 table, +4 id, +8 fixed text, +0x2C time stamp, +0x30 smart position,
+0x44 position.

## 1. 0x00509F40 `AICoverState` damage notice

Eight bytes of locals, no arguments, plain return. If the current state is 2 or 1, it asks for state 0. Then
it stores at +0x34 a whole number made from two parts added as floats: Random times 5000.0 (the constant at
0x0073EFD0), plus game time plus 5000 converted as an unsigned value (the high-bit fix-up adds the constant at
0x007310A0). The rounding mode is forced to truncation for the store. The material spells this as a time plus
a range between a minimum and a maximum; the game folds it to the two terms above, Random term first.

## 2. 0x0050A330 `AICoverState` ask to find cover with an object

Arguments: the cover object, then a bool; callee pops 8. If the state is not 0 and the object looked up from
+0x18 is not the argument, it asks for state 0. It then looks up +0x18 again; if that is not null, it looks up
the owner's handle (owner +0x84) to get the character and calls 0x0051BF50 then 0x0051BFE0 on the old cover,
each with that character. Then +0x18 is set from the argument through 0x004BF5B0. The bool is written to
+0x43 and then to +0x41, and +0x45 is set to 1. The "request" helper is expanded in place and its override
test is gone because its default is false.

## 3. 0x0050B430 record copy constructor

Made by the compiler; one argument (the source), callee pops 4. Fields are copied in address order: table,
vector, smart position, the fixed text as nine whole words, unique id, the shared integer through 0x0052C260,
the flag byte, the posted time. It returns this.

## 4. 0x0050B7E0 queue: add an event

Arguments: the event, the finish time; callee pops 8; has an exception frame (handler 0x00710D08). Game time is
read first. Only if back is below end (unsigned) does it build a temporary record with 0x0050B580 from (event,
finish time, 1), push it at the back with 0x0050B610 (frame state 0), then set the frame state back to −1 and
release the temporary's shared integer. In every case +0x30 is set to the time. The material's log line leaves
no code.

## 5. 0x0050B860 queue: squeeze out expired records

No arguments. It takes the record count from 0x0050B340, reads the index at the front of the death list as
"next", and starts a counter at 0.

First loop, while next equals the counter: release the front record's shared integer and pop the record
list; pop the death list; next becomes 0 if the death list is now empty, else the new front index; add one to
the counter. After it, return if the death list is empty or the counter equals the count.

Second loop, until the counter equals the count: if the counter equals next, pop the record list, pop the death
list, and if it is not empty read the new next. Otherwise copy the front record into a temporary (section 3,
frame state 0), release the front's shared integer, pop it, push the temporary at the back, set state −1 and
release the temporary's integer. Add one to the counter each pass. So the survivors are rotated round in their
old order.

## 6. 0x0050B9E0 queue: before the tasks run

No arguments. Locals: the time, the count, a "promoted" byte set to 0, and a running byte offset. It returns at
once when the count is 0. For each index, the record is at front plus the offset while that stays before end;
past that, it is at start plus (index minus the number of records before end) times 0x54. The divide by 0x54
is done by multiplying with 0x30C30C31 and shifting right 4.

For each record with the +0x4E flag set: due = the shared integer's value minus the time. If due is 300 or more
(signed) it is skipped. If the time minus the posted time (+0x50) is over 1000, the owning behaviour's byte
+0x572 is set to 1. If due is above 0 it is skipped. Otherwise the behaviour's 0x00501910 is called with the
record, the index is pushed on the death list and "promoted" is set. The offset grows by 0x54 and the loop
runs while the index is below the count.

After the loop, if promoted: +0x2C = the time, and if the death list is not empty the function tail-jumps to
section 5.

## 7. 0x0050BB10 queue: after the tasks run

Same walk as section 6, but with no flag test: any record whose shared integer value is at most the time
(signed) has its index pushed on the death list. With no records it goes straight to the last test. The slot
that held the time is reused as the offset. At the end, if the death list is not empty it tail-jumps to
section 5.

## 8. 0x0050C300 event-data packet constructor

Five arguments, callee pops 0x14: the table, the position (three words copied to +4), the smart position
(five words to +0x10), the text, the unique id. The text goes into the fixed text at +0x24 (null gives the
empty text) and the id into +0x48.

## 9. 0x0050C3B0 stimulus event base constructor

Six arguments, callee pops 0x18: the table, the position, the smart position, the text, the id, the time
stamp. Stores in this order: table at +0, id at +4, a zero byte at +8, the stamp at +0x2C, the smart position
at +0x30, the position at +0x44. Only after that, and only if the text is not null, is it copied into +8.

## 10. 0x0050C8D0 `AIStimulusTable` add an entry

Eight arguments, callee pops 0x20. The game first works out "has react data" (false when the react text is
null or empty) and keeps it in the slot of the argument that held the react script.

It allocates 0x44 bytes in heap 10 and builds the entry in place: bytes 0 and 1 zero, the first word masked to
its low 16 bits and ORed with 0xF00000, both fixed texts emptied. A null allocation is used as is.

It stores the priority byte, the sense byte, then the four nibbles into the top half of the first word, built as
react alert, then react, then friend-or-foe, then sense alert, each masked to 4 bits and shifted up 4 before the
next. The finished first word is also copied into the priority argument's slot; that copy is the 4-byte data
record. If the sense is 1 the script-sense text is copied to +4; if "has react data", the react text to +0x24.

Insertion: walking the entries up to the count at +0x28, at the first one whose priority byte is at most the
new one (unsigned), it inserts the pointer at that index with 0x004C0420 and the data with 0x0047CBD0 at the same
index. If none matched it appends the pointer with 0x004C04D0 and the data with 0x0047CBD0 at the index given
by the count at +0x38. Last, the bit for the sense is set in +0x44. The material's debug duplicate test and its
checks leave nothing.

## 11. 0x0050CA70 `AIStimulusTable` find an entry

Arguments: sense, alert, friend-or-foe, priority, text; callee pops 0x14. Null if the sense bit is clear, or if
the count at +0x38 is 0. For each entry in order (index taken as a signed 16-bit value): return null when its
priority is below the asked priority (signed); skip it when the sense differs, when the alert is below its
sense alert (unsigned), or when friend-or-foe differs; return it when its sense is not 1; for sense 1, skip
it when the text is null or its +4 text is empty, and return it when the stricmp import (0x0072F244) gives 0.
Null at the end.

## 12. 0x0050CC10 compound table: any table with this sense

One argument, callee pops 4. Walks the circular list of table pointers with a moving pointer, working out the
list size again on every pass, until a table has the sense bit set or the list ends. Returns the result in al.

## 13. 0x0050CCA0 compound table: an entry with this reaction type

One argument, callee pops 4. Outer loop over the tables (size worked out each pass, the element found by index
in the circular buffer). Inner loop while the entry index is below that table's count at +0x28 and nothing is
found yet: take the react nibble (bits 24 to 27) and test it against the asked type with 0x0050C6C0 (caller
pops). On a match, it calls the compound find at 0x0050CB90 with the entry's sense, its sense alert, its
friend-or-foe, priority −1 and the entry's +4 text, ignores what that returns, and the result is the match
bool. The material tests the reaction a second time; the game only once.

## 14. 0x0050F2F0 `AITask_CodeAbstract` position near the observer

Static, caller pops. Arguments: the observer pair, the position, a distance, a cone passed by value, a direction.
It takes the pair's position minus the given one and sums the squares as (x² + z²) + y². If the sum equals 0.0
(0x0072F994) it returns true. If the sum is below distance times distance, the answer is 0x0050EE50 called with
(pair, position, cone, direction); otherwise false.

## 15. 0x00511B30 `AITask_PedFlee` panic-flee state machine

0x80 bytes of locals. The character getter 0x0050D6B0 is called twice; the first result is not used. The state
at +0xC8 drives a four-way jump table at 0x00511E14; above 3 nothing happens.

State 0: walk on with 0x00511740. If 0x00573230 says the character is on the pavement, the state becomes 1 and
+0xCC = the time plus 0x00511610(3000, 0.75); 0.75 is pushed first and the time is read before the call.

State 1: if the time is below +0xCC (signed), or Random is above 0.25 (0x007652E4), it walks on and returns.
Otherwise it asks 0x0050F3F0(first pair, 20.0, 4.0, 3), and if that fails 0x0050F3F0(second pair, 20.0, 4.0,
0); each pair is its own local made by 0x004014A0. If neither, it builds a cone with 0x0050F070(1.0) and asks
0x0050F3C0(third pair, 100.0, cone, 3); false means walk on. Let Tony's position be the main character
(0x00825A78) +0x64. If no pavement test passed, 0x0050EF00(fourth pair, Tony) true jumps to the right-side test.
Then 0x00575E70(1, 6.5) true gives a turn of −45.0. Otherwise, again only if no pavement test passed,
0x0050EF00(fifth pair, Tony) false means walk on; then 0x00575E70(2, 6.5) true gives +45.0, false means walk on.
The turn is multiplied by Random plus 0.5 (0x007644EC). +0xD0 takes the character's facing (+0x54), is turned
by 0x005119A0 with the turn times 0.0174533 (0x0072F3C8), scaled by 0x00401970 with 1000.0, the run is started
with 0x005119D0 and the state becomes 2.

State 2: 0x005119D0; if not on the pavement, state 3, 0x005207A0 on the behaviour's +0x154 (behaviour from
0x0050D6C0), then 0x004FA500 on the behaviour with 5.

State 3: on the pavement: state 0, 0x00511740, then 0x004FA500 with 0. Otherwise 0x005212A0 on the behaviour's
+0x154 with 3.5 and 1000 (1000 pushed first), then 0x005119D0.

## 16. 0x00512C30 shark: aim point for circling

Static, caller pops; arguments are the result, the pair, the target position, the wanted distance, a direction
flag; returns the result. To-target = target minus the pair's position. A local shift takes the pair's facing
(+0xC). The distance is the square root of z² + y² + x², kept in the target argument's slot. If the distance is
at most the wanted one, the result is the position plus the shift. Otherwise the shift becomes the to-target
vector and is normalised (0x00660640); a sign of 1.0, or −1.0 when the flag is not 0, is kept in the pair
argument's slot; the angle is asin (0x0070296E) of wanted over distance, times the sign; a rotation local is
filled by 0x006609D0 and applied by 0x00660720; the shift is scaled by the square root of distance² minus
wanted². The result is the position plus the shift, written x, y, z.

## 17. 0x00512EF0 shark: circle the target

Takes the shark's position (character +0x64). Calls section 16 with a local aim, the pair from 0x004014A0, the
target's position (look up +0x4C, then +0x64), the distance at +0x50 and the flag at +0x54. The step is aim
minus shark position, normalised, times 30.0 (0x00737760), added back to the shark position. Move options are
made by 0x004FA510, their speed from 0x005709A0(1, 1.0). The behaviour's 0x00501A30 gets the aim and the
options.

## 18. 0x00513000 shark with a swimmer: bite or close in

Exception frame, handler 0x007113D8. The target position is looked up from +0x4C (+0x64); the cone comes from
0x0050F070(0.3). If section 14 holds for (pair, target, 3.0, cone, 0): a checked cast (0x007027CC) turns the
target into a `CharacterObject`; when it is one, the behaviour looked up from +0x24 gets 0x004FB760, 0x004FF480
and 0x004FE540, each with the target. Then the name "SHARK_ATTACK" is made with 0x00668440, the animation is
played with 0x00576FC0 (name, the int at 0x007CF5B0, 0), the name is destroyed with 0x005E1BB0, and 0x00512D50
turns the kill urge off. Else, if the squared distance (z² + y² + x²) is below 9.0 (0x00746564): section 17,
then 0x00512D50. Else: options with a run speed 0x005709A0(2, 1.0) and 0x00501A30 with the target position
looked up again. The material asks for the animation; the game plays it directly.

## 19. 0x005178D0 the pedestrian attitude module (no run-time type name in the game; this +0 template, +4 character) attitude from reputation and balls

Exception frame, handler 0x0071171A. this: +0 the template, +4 the character. Two statics share the guard word
0x008238EC. Bit 1 guards the float 0x008238E8 = 0x00492110("gAIPedWillNotDisrespectABP", 0) (frame state 0);
bit 2 guards 0x008238E4 = 0x00492110("gAIPedWillRespectABP", 0) (state 1).

Reputation = 0x004317D0(); balls = 0x004313C0(0x49, 0x4A), 0x4A pushed first. Return 3 when the reputation is
at least the signed byte at template +0xA2, the character's +0xB0 is not 3, and 0x004FEFC0 on the object from
0x00574010 (the character) with the main character is false. Else return 0 when the reputation is below the
signed byte +0xA1 and balls is below the first static. Else return 2 when balls is at least the second static,
otherwise 1. No callers were found.

## 20. 0x00517A40 attract points: the manager group

A plain static pointer at 0x008238F0 with no guard. When null: allocate 0x40 in heap 9 and run the `GameGroup`
constructor 0x00441A40 with ("AttractPointManagerGroup", 9, the signed word at 0x007BE7EC, the word at
0x007BE7F0), pushed last to first; a null allocation gives 0. The static is stored, its virtual slot +0x1C is
called, and the object at [0x00822BC4]+4 gets its virtual slot +0x74 with the group. Returns the static.

## 21. 0x00517D20 `AttractPointTemplate` the character passes the filter

One argument, callee pops 4. The info: +0 character, +4 id, +8 template id. If the character is not null and
+0x54 is not 2, it returns false unless 0x005733E0(character) equals (+0x54 is 0). The object to ask is +0x5C
when +0x60 is 1, else this, kept only if 0x004444E0(0x20) holds; when there is none it returns true. Otherwise
0x004C0CE0 turns the template id and then the id into texts, and 0x00492520(object, 3, "SatisfiesFilter", id
text, template text) runs the script; 0x004C05C0 reads its bool. Caller pops 0x18.

## 22. 0x00518510 `AttractPointManager` find an existing point

Three arguments (position, direction, name), callee pops 0xC; only the position is used. For each point from
+0xC0 to +0xC4 it takes the absolute difference (sign bit masked off) with the point's +0x64, +0x6C, +0x68, in
that order x, z, y, each kept in the position argument's slot, and returns the point when each is at most
1e−5 (0x00740D88). Null at the end. The checks on direction and name in the material are gone.

## 23. 0x005186B0 `AttractPointTemplate` set the nearest-keying text

One argument, callee pops 4. Calls 0x00518220 (make sure the group exists, SPEC-107), then copies the text into
the group (+0x5C) at +0x3C (null gives the empty text); the setter is expanded. No callers.

## N functions (not in the material, from the game alone)

24. 0x00508690: destructor of the record deque; handler 0x00710A2B. It clears the elements with 0x00507780,
frees the buffer at +8 through the allocator at +0x10 (slot +0x14) when +0 is not 0, then releases the
allocator (slot +4). Called from the queue destructor 0x005086F0.

25 to 27. 0x005153C0, 0x005156C0, 0x00515750: a library sort over 8-byte records ordered by the float at +4: the
partition loop, the insertion sort (calls 0x00515040) and the heap-sort fallback (calls 0x005151B0). Driven
from around 0x00515790.

## What to check first when building

- Section 10: the nibble order and the copy of the packed word into the priority slot.
- Sections 6 and 7: signed versus unsigned tests and the tail jumps into section 5.
- Section 5: the two loops and the rotation through a temporary copy.
- Section 1: the two-term sum and truncation.
- Section 15: the double getter call, the push order of the 0.75/3000 and 3.5/1000 pairs, and five separate pair locals.
- Section 16: the sum order z, y, x and the reuse of argument slots.
- Section 19: one guard word for both statics.
