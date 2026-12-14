# SPEC-088: `AIBehavior`: constructor, destructor, and six constructors and destructors of its members

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [LAYOUT-AIBehavior](LAYOUT-AIBehavior.md).

| § | Address | Size | What | Really belongs to |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0x00508FC0 | 2,156 | constructor | `AIBehavior` |
| 2 | 0x00508740 | 471 | destructor | `AIBehavior` |
| 3 | 0x0050CEB0 | 191 | constructor | the compound stimulus table (member +0x388) |
| 3 | 0x00506850 | 99 | destructor | the same table's array |
| 4 | 0x0050B680 | 349 | constructor | the staggered stimulus queue (member +0x3EC) |
| 5 | 0x004F91D0 | 153 | constructor | the ambient gaze module (pointer +0x528) |
| 5 | 0x004F9270 | 126 | destructor | the ambient gaze module |
| 6 | 0x00521070 | 250 | constructor | pedestrian navigation (pointer +0x154) |

The six in §3 to §6 are filed under `AIBehavior` in the list, but each is a member of another class whose
source is its own file in the material; each is its own compilation unit.

## 0. Shapes shared by these functions

- **Making an allocator current for a block**: a local scoped object, `ScopedHeap::ScopedHeap` with the
  allocator number, undone by `ScopedHeap::~ScopedHeap` at the end of the block.
- **A container with its own allocator object** (used by §1, §3 and §4): four words (begin, end, a third
  pointer, capacity end, in the orders given below) and a pointer to a reference-counted allocator object.
  The object comes from `radMemoryGetAllocator` (an allocator number; caller cleans up); its virtual slot 0
  adds a reference, slot 1 (+0x04) releases one, slot 4 (+0x10) allocates a number of bytes, slot 5 (+0x14)
  frees a block.
  - *Default construction*: the allocator object for number 0 is fetched and referenced into a temporary,
    stored in the container and referenced again; the pointer words are zeroed; the temporary is released.
  - *Replacing the allocator*: the new object is fetched and referenced, the old one released, the new one
    stored.
  - *Reserve*: one allocation of (count times element size) bytes from the container's allocator. When it
    succeeds, begin and the "used" pointers take the block and capacity end takes the block plus the size;
    when it fails, the pointers are zeroed.
- **Clearing a vector** stores z, y, x in that order.

## 1. 0x00508FC0: `AIBehavior`'s constructor

`(const char* name, allocator)`; the callee removes 8 bytes. Exception frame with handler 0x00710BEE; the
state runs up to 0x11.

### 1.1 Bases and members with constructors

In this order (the order of the declarations, not of the source's initialiser list):

1. `ScriptObject::ScriptObject` with (name, allocator). The listener part's own table, then the two tables of
   this class. The listener's word at +0x24 is zeroed.
2. The character handle (+0x84), 0. The line-of-sight table (+0x88): 0x004C0260 with 10. The body-bag handle
   (+0x98), 0.
3. The move-away record (+0xA0), by its inline constructor (LAYOUT §3).
4. The move speed (+0xD0): 0x00570980 on it with (1, 0, 0), the "zero speed" request.
5. `AIStrafeState::AIStrafeState` on +0x120 with `this`. `AISteeringAvoidanceState::AISteeringAvoidanceState`
   on +0x17C with `this`.
6. The aim location (+0x1FC): five zero words. The handles +0x224, +0x244, +0x250 and +0x254: 0.
7. `AICoverState::AICoverState` on +0x2AC with `this`.
8. The weapon handle (+0x2F8) and the destroy-object handle (+0x31C): 0. The strafe speed (+0x334): the same
   "zero speed" request as step 4. The threat handle (+0x378): 0.
9. The compound stimulus table (+0x388): 0x0050CEB0 (§3).
10. The current stimulus (+0x39C): 0x0050C560 (caller cleans up) with its address, which fills it with the
    "null event".
11. The staggered stimulus queue (+0x3EC): 0x0050B680 with (`this`, allocator) (§4).
12. The stimulus detectors (+0x420): default construction of a container with its own allocator object (§0;
    this one has three pointer words and the allocator pointer at +0x42C).
13. The movement checks (+0x43C): the four flag bits are cleared (an "and" with 0xF0), the count byte is 0,
    the triangle index is 0xFFFF.
14. The next possible stumble time (+0x4A4), 0. The decision-tree state: 0x00409CE0 on +0x4AC and on +0x4B8;
    the three array words at +0x4C8 zeroed.
15. The action factory: 0x00409CE0 on +0x518. The attitude module: 0x005178A0 on +0x51C.
16. +0x524, +0x528 and +0x52C: 0. The elapsed timer (+0x530): 0x00401250. The panic vocal module (+0x538):
    0x0052C240 with 0, and then its +0x04 is set to 1000.
17. "Stimulus is read-only" (+0x571): false.

### 1.2 The body, first part

A scoped object makes the allocator argument current for the whole body.

1. 0x0051EBA0 on the line-of-sight table (it returns the table's address for a memory-tracking call that
   leaves nothing else).
2. The stimulus detectors' allocator is replaced by the one for the allocator argument, and room is reserved
   for 20 pointers (0x50 bytes).
3. The character's id (+0x28) is set to 0.
4. The path (+0x9C) is a new `Path`, made with the placement form of `new` that takes the allocator
   (`AllocateInHeap` with (0x1C, allocator)), and `Path::Path` with (11, 25).
5. Assignments in this order: +0x549, +0x54A, +0x54B and +0x54C false; +0xCC 0; +0x54D false; the move
   destination cleared; +0x54E false; the path node index −1 (an "or" with 0xFF on the byte at +0x544);
   +0x548 0; the last searched destination set to (−1000.0, −1000.0, −1000.0); the callback and its user
   data null; +0x540 false; +0x54F false; +0x550 true; the lagged move vector and the move direction
   cleared.
6. The random speed factor (+0xFC) is 0.95 plus (a random float, 0x004C10F0, times 0.05).
7. Two function statics, floats, with guard bits 0x1 and 0x2 in the word at 0x00823740: at 0x0082373C the
   result of 0x00492110 with ("gPedRandomLocomotionMinPercent", and a second argument 0 that is a default),
   and at 0x00823738 the same for "gPedRandomLocomotionMaxPercent". The exception state is 0xE and 0xF while
   each is made.
8. The random locomotion speed multiplier (+0x100) is the first static plus (a random float times (the
   second static minus the first)).
9. +0x551 false; +0x11C 0; +0x554 false; +0x553 true; the wall-test ticket (+0x1D8) −1; the vector at +0x1DC cleared (three stores, z, y, x) and the two words at +0x1EC and +0x1E8 cleared, in that order.
10. +0x556, +0x555, +0x557, +0x558 and +0x559 false; the head-tracking time 0; the head-track location
    cleared; the crouch time 0; +0x55A and +0x55B false.
11. The last attacker (+0x244) is assigned null (the script-pointer assignment 0x004BF5B0 with 0); the last
    attack time and the id of the target to engage 0; the first engage animation 1.
12. +0x55C, +0x55D and +0x55E false; +0x55F true; +0x560 false; +0x561 true; the fire button 11; the burst
    pause 0; the farthest engage distance the largest valid float; the fire time 0; the two vectors at
    +0x27C and +0x288 cleared; the largest-aim-error cosine 1.0.
13. +0x563, +0x564 and +0x541 false; the weapon to mount and its start time 0; the time the target was
    acquired 0; the wanted attack distance −1.0; the hits-per-second average 1.0; the last wanted hits per
    second −1.0; +0x566, +0x567 and +0x562 false; the firing location for the object to destroy cleared;
    +0x568 and +0x569 false; +0x56A true; the last target position and velocity cleared.
14. The weapon pick-up record: the weapon handle assigned null (0x004BF5B0), the move start time 0, "moving"
    false, "allowed" true. The weapon-range override's "active" byte false.

The game does not keep the stores in exactly this order inside a group; where two neighbouring stores do
not depend on each other the compiler has moved some of them (for example the three floats 1.0, −1.0, −1.0
of step 13 are stored after the flags that follow them in the source).

### 1.3 The body, second part

1. The next strafe time 0. "Strafe to the left" (+0x56B) is whether a random float is greater than 0.5. The
   strafe speed (+0x334) is assigned the request that 0x005709A0 builds from (ring 2, 1.0).
2. The defend state 0; the defend position cleared; the defend radius 0.
3. +0x56C false; the dodge-melee timer, the melee attack timer, the dodge-weapon time, the melee animation
   request and the handled incoming attack id 0; +0x56D and +0x56E false; the taunt animation request −1;
   the threat source assigned null (0x004BF5B0); the threat position cleared.
4. The two dialogue times and the dialogue type 0. +0x552 false; the two "stuck" vectors cleared.
5. +0x56F and +0x570 false; the two priority bytes 0; +0x572 false; the average microseconds 2000.0; the
   last full update time 0; +0x573 false.
6. The tunables of LAYOUT §2, in the order of their offsets: 0.5, 0.4, the six class statics, thirteen times
   0.5, and 0 for the sight distance.
7. The thirteen decision-tree register words are cleared with one memory-set of 0x34 bytes. The tree index
   is 0xFFFF and the task result 0.
8. The idle behaviour (+0x510) and the combat behaviour (+0x511) are both set to 1; the default command
   sequence id is 0; +0x574 false.
9. The ambient gaze module (+0x528) is a new object of 0x1C bytes, made with the placement form of `new`
   that takes the allocator, and the constructor 0x004F91D0 (§5).
10. A second scoped object makes current the allocator whose number is the class static at 0x007C8BE8. Inside
    it, pedestrian navigation (+0x154) is a new object of 0x84 bytes, made with the plain `OperatorNew`, and
    the constructor 0x00521070 (§6). The exception state is 0x10 while the scoped object lives and 0x11
    around the `new`.

## 2. 0x00508740: `AIBehavior`'s destructor

Plain return. Exception frame with handler 0x00710AF6; the state starts at 9 and counts down as the members
are destroyed.

The body, in order:

1. 0x004FE890 on `this` (the class's "clear the line-of-sight table" member).
2. While the line-of-sight table's count (the 16-bit value at +0x90) is greater than 0: a local pointer is
   the table's first entry; 0x004C03E0 on the table with that pointer removes it; the entry is deleted
   (`OperatorDelete`).
3. The path (+0x9C) is deleted: when it is not null, its virtual slot 0 with 1.
4. The ambient gaze module is deleted: when it is not null, 0x004F9270 on it and then `OperatorDelete`.
5. When "uses attack-slot information" (+0x562) is true: 0x0051CBA0, on the object whose pointer is at
   0x00823A20, with the character (`LookUpHandle` of +0x84); then the flag is set to false.
6. A scoped object of a second kind — constructor 0x0043C800 with the class static at 0x007C8BE8, destructor
   0x0043C820 — is alive while pedestrian navigation is deleted: when the pointer (+0x154) is not null,
   0x00520B90 on it and then `OperatorDelete`.

Then the members, in reverse order of declaration: the panic vocal module (0x0052C290 on +0x538); the
decision-tree array at +0x4C8 (end takes begin; when begin is not null, the allocator-numbered free
0x006DC430 with (10, begin)); the stimulus detectors (0x00501360 on +0x420); the staggered stimulus queue
(0x005086F0 on +0x3EC); the compound stimulus table (0x00506850 on +0x388, §3); `AICoverState::~AICoverState`
on +0x2AC; 0x0050BC50 on +0x17C and again on +0x120 (the steering-avoidance state and the strafe state share
one destructor body); the line-of-sight table (0x004C0290, then 0x004C03D0); and `ScriptObject::~ScriptObject`.

## 3. The compound stimulus table

A class without a virtual table: one container with its own allocator object (§0). Words: begin +0x00, the
two "used" pointers +0x04 and +0x08, capacity end +0x0C, allocator pointer +0x10. Size 0x14.

**0x0050CEB0, the constructor.** No arguments; returns `this`. Exception frame with handler 0x00710DBB.
Default construction of the container; then the body: the allocator is replaced by the one for number 10,
and room is reserved for 4 pointers (0x10 bytes).

**0x00506850, the container's destructor.** Plain return. Exception frame with handler 0x007109CB. Both
"used" pointers are reset: the word at +0x00 and the word at +0x04 take the value of +0x08; when that
value is not null, the allocator's slot 5 is called with it; then the allocator object is released (slot 1).
(The game first copies +0x04 to a local that is not used again.)

## 4. 0x0050B680: the staggered stimulus queue's constructor

`(AIBehavior* owner, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x00710CF4.

The class (no virtual table, size 0x34): +0x00 the owner; +0x04 a container of event records (words at
+0x04, +0x08, +0x0C, +0x10; allocator pointer +0x14); +0x18 a container of unsigned indices (words at +0x18,
+0x1C, +0x20, +0x24; allocator pointer +0x28); +0x2C the time of the last promotion; +0x30 the time the
last event was received.

1. The owner is stored. Both containers are default-constructed. The time of the last promotion is set to
   −1. (The time of the last receipt is not written.)
2. Body: a scoped object makes the allocator argument current.
3. The first container's allocator is replaced by the one for the allocator argument, and room is reserved
   for 0x2A0 bytes (8 records of 0x54 bytes).
4. The second container's allocator is replaced in the same way, and room is reserved for 0x20 bytes (8
   indices).

## 5. The ambient gaze module

A class without a virtual table, size 0x1C: +0x00 the owner; +0x04, +0x08, +0x0C an array of task pointers
(begin, end, capacity end); +0x14 the active task; +0x18 a timer object.

**0x004F91D0, the constructor.** No arguments; returns `this`. Exception frame with handler 0x007106A3.

1. The owner is null. The array's three words are zeroed. The active task is null. The timer is built by
   0x00409CE0.
2. Body: a scoped object makes allocator 10 current. Room is reserved in the array for 8 pointers: one
   `OperatorNew` of 0x20 bytes; when it succeeds, begin and end take the block and capacity end the block
   plus 0x20; when it fails, end and capacity end are zeroed.
3. 0x00401230 on the timer (its "make sure it has expired" member).

**0x004F9270, the destructor.** Plain return. Exception frame with handler 0x007106BB.

1. The class's "retire any active task" member, expanded: when the active task is not null, its virtual
   slot 3 (+0x0C) is called and the pointer is set to null.
2. While the array is not empty (begin differs from end): the last entry is deleted with `OperatorDelete`
   and the end moves back by one pointer.
3. The array's own destructor: end takes begin; when begin is not null, `OperatorDelete` on it.

## 6. 0x00521070: pedestrian navigation's constructor

No arguments; returns `this`. Exception frame with handler 0x00711BC8. The object is 0x84 bytes.

As the game has it, in order:

1. The array of lure-edge pointers at +0x00 (begin, then the words at +0x08, +0x0C and +0x04) is zeroed.
2. Four small objects are built by 0x00409CE0 at +0x14, +0x18, +0x1C and +0x20.
3. The ticket of the obstacle test (+0x48) is −1. The owner (+0x5C) is null.
4. Two timers are built by 0x00401250 at +0x64 and +0x6C.
5. From the "reset the navigation state" member, expanded here: the vector at +0x74 is cleared; 0x00401290
   on the timer at +0x6C; +0x60 is set to 0; 0x00401490 on the timer at +0x64.
6. "The lure is valid" (+0x81) is true. "Had an obstacle last time" (+0x83) is false.
7. 0x00520BF0 on `this` (the rest of the reset member).
8. The offset from the boundary (+0x58) is a random float between 0.8 and 1.6: a random float (0x004C10F0)
   times 0.8, plus 0.8 (0x007303C8).
9. Room is reserved in the lure-edge array for 3 pointers: `OperatorNew` of 0xC bytes; on success the three
   pointer words take the block and capacity end the block plus 0xC; on failure +0x04 is zeroed.

The source's initialiser list has four entries (owner null, lure valid, ticket −1, had-obstacle false) and
its body has three statements (the reset member, the offset, the reserve); the interleaving above is the
compiler's.

## 7. What to check first when building

- §1 is long but flat: one exception frame, no branches except the two guarded statics and the three `new`
  tests. The LAYOUT page gives every offset it writes.
- §3 to §6 are each in another class's source file. Build them there, not in the behaviour's file.
- The first-shot flag (+0x565) and a few floats are never written by the constructor.
