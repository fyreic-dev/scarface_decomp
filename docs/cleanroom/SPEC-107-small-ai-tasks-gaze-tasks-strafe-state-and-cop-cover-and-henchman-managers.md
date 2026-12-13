# SPEC-107: small AI tasks, gaze tasks, the strafe state, and the cop, cover and henchman managers: 30 functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the contributor's own copy (the AI folder). Every step was then read again in the
PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for this page;
nothing here is confirmed by a match.

These are the 30 open functions of list A1 of the "long tail" (13 December 2026): functions in classes the
material defines that no earlier page mentioned. Six of them belong to another class than the one they are
filed under; the table says which.

| § | Address | Size | Real owner | What |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0x004F8340 | 527 | `AIActionTreeCreatingTask` (secondary table at +0x50) | run a custom logical effect |
| 2 | 0x004F94D0 | 269 | the base of the gaze tasks with a target (slot 4 of four classes) | find a target before starting |
| 3 | 0x004F8D60 | 432 | `GlanceAtVehicle` | the candidate passes the filter |
| 4 | 0x004F92F0 | 470 | the ambient gaze module, not `GlanceAbsentMindedly` | initialise for an owner |
| 5 | 0x0050C7E0 | 211 | `AIStimulusTable` | destructor |
| 6 | 0x0050D110 | 867 | `AIStrafeState` | the state function |
| 7 | 0x005117C0 | 278 | `AITask_PedTraffic` | the weight |
| 8 | 0x005122B0 | 204 | `AITask_PedFlee` | assume |
| 9 | 0x005124C0 | 569 | `AITask_ReactToStaggeredStim` | the weight |
| 10 | 0x00512700 | 261 | `AITask_ReactToStaggeredStim` | execute |
| 11 | 0x00513890 | 204 | `AITask_DummyInVehicle` | execute |
| 12 | 0x005144D0 | 310 | `AITask_Patrol` | assume |
| 13 | 0x005146D0 | 998 | `AITask_Patrol` | execute |
| 14 | 0x0050D840 | 454 | `AITask_BegForLife` | execute |
| 15 | 0x0050DA10 | 1,212 | `AITask_BegForLife` | the weight |
| 16 | 0x0050E130 | 253 | `AITask_ChallengeTony` | the weight |
| 17 | 0x0050E230 | 618 | `AITask_ChallengeTony` | execute |
| 18 | 0x0050FA70 | 671 | `AITask_FleeWhenOutGunned` | the weight |
| 19 | 0x00515CE0 | 461 | `AITask_InVehicle` | the weight |
| 20 | 0x00515F10 | 204 | `AITask_SlowDownCarForCorpses` (secondary table at +0x54) | a custom condition |
| 21 | 0x00517400 | 324 | `AITask_WaitWhenTonyIsNear` | the weight |
| 22 | 0x00517550 | 649 | `AITask_WaitWhenTonyIsNear` | execute |
| 23 | 0x00518220 | 289 | the attract-point template, not `AttractPointTemplateGroup` | make sure its own group exists |
| 24 | 0x0051AE00 | 360 | `CopManager` | the update |
| 25 | 0x0051BAF0 | 802 | `CoverManager` | the update |
| 26 | 0x0051B6C0 | 189 | `CoverManager`, not `CoverObject` | add a cover object |
| 27 | 0x005065E0 | 476 | `AIBehavior` (static), not `HenchmanManager` | the nearest living character of a set |
| 28 | 0x0051E450 | 1,477 | `HenchmanManager` | the update |
| 29 | 0x0051F0A0 | 399 | `PathGroup` | initialise |
| 30 | 0x0051F720 | 295 | `FilterOutEdgeDescendents` | the candidate passes the filter |

All 30 are written up. None was already in a spec page and all are in the material.

## 0. Things many of these functions use

- **A code task** (base `AITask_CodeAbstract`): +0x20 the character's handle and +0x24 the behaviour's
  handle, read through `LookUpHandle` (caller cleans up); 0x0050D6B0 on the task returns the character and
  0x0050D6C0 its `AIBehavior`; 0x0050D660 is "the task is active". In the task tables slot 37 is "assume",
  slot 40 "weight" and slot 41 "execute".
- **A character:** +0x10 its id; +0x54 its direction; +0x64 its position; +0xAC its alert status (0 dead, 2
  awake, 3 cautious, 4 attacking, 6 panicking). The player is the character whose pointer is at 0x00825A78.
- **Clocks:** the object whose pointer is at 0x0080AC04 has the frame's seconds as a float at +0x0C, a time
  in milliseconds at +0x28 and the game time in milliseconds at +0x2C. Differences of times are compared
  unsigned unless a step says signed.
- **Random float:** 0x004C10F0, no arguments, a float between 0 and 1.
- **A stimulus monitor of the full kind** is 0x5C bytes: 0x005292E0 on it with a number of milliseconds is
  "holds a stimulus not yet acknowledged that came in within that time"; its stimulus record is at +0x08 of
  it and 0x0050C1F0 on that record returns the source character's id; acknowledging stores 1 in the word at
  +0x58 of the monitor.
- **A console variable as an integer:** 0x004920B0 (caller cleans up) with (the name, 0).
- **Function statics** have a guard bit; the page gives the guard word, the bit, the static's address and,
  when the function has an exception frame, the frame state while the static is being made.
- **A push-back in place** on an array with begin, end and capacity-end pointers: when the end is below the
  capacity end (unsigned), the end moves on by one element and, when the old end was not null, the element
  is stored there. Nothing happens when the array is full.
- **A set of script objects:** a signed 16-bit count at +0x38 and an array of pointers at +0x30. The game
  sign-extends its loop index from 16 bits each time it reads the array.

## 1. 0x004F8340: `AIActionTreeCreatingTask`, run a custom logical effect

Slot 0 of the secondary table at +0x50 (0x0073E850; `AITask_IdleAction` and `AITask_MonitorCustomLoopState`
share the function), so `this` arrives pointing at +0x50 and the function forms the full object by
subtracting 0x50 where it needs it. One argument, an unsigned index; the callee removes it. Exception frame
with handler 0x007104AE. 0x7C bytes of locals.

Layout used (offsets from the full object): +0x5C the dialogue end time (a shared time value); +0x60 the
taunt stimulus monitor, whose "acknowledged" word is at +0xB8; +0xF4 the stimulus record of the gun-visible
monitor; +0x158 a bool "the saw-a-gun line and event are still owed"; +0x15C the saw-a-gun reaction timer.
0x0050D6B0 on the full object gives the character and 0x0050D6C0 gives its `AIBehavior`.

The game tests the index against 0 once; the non-zero case comes first in the code.

**Index not 0 (answer a taunt).**
1. The dialogue name: 0x005364A0 (caller cleans up) with (the address of the monitor at +0x60, the
   character, the behaviour). The behaviour is fetched first, then the character.
2. A local vocal record is built from that name by 0x0049BBA0 (caller cleans up; the address of the record,
   the name). The five arguments of these two calls are removed together. Frame state 3.
3. The record's handling word (+0x28) is set to 1.
4. A temporary name object is built by 0x006EB7A0 with (the text 0x00535FD0 returns, 1); it is assigned to
   the record's mix name (+0x10) by 0x006EB9D0; the temporary is destroyed by 0x006EBBD0. Frame state 4
   while the temporary lives.
5. The record's fade-in (+0x1C) and fade-out (+0x20) are 500 and its extension (+0x24) is 0.
6. When 0x0052C4A0 on the dialogue end time (+0x5C) is true (it is a read-only copy), 0x0052C310 on it
   makes it its own.
7. 0x0052CFC0 (caller cleans up) with (the character, the address of the vocal record, the address of the
   dialogue end time, true).
8. 0x004FE4B0 on the behaviour (it notes that the character answered the player's taunt).
9. The monitor's "acknowledged" word (+0xB8) is set to 1; this is the monitor's acknowledge member expanded
   in place.
10. The vocal record is destroyed by 0x0041A6E0 (frame state −1 first).

**Index 0 (the saw-a-gun reaction).** Nothing happens when the timer at +0x15C has expired (0x00401220 on
it is true) or the bool at +0x158 is false. Otherwise:
1. A second local vocal record is built by 0x0049BBA0 from the text 0x00534900 returns. Frame state 0. Its
   handling word is set to 1.
2. 0x00571F50 on the character with the address of the record (it asks for the vocal).
3. The character is fetched again and the result dropped (the source keeps an unused copy of the
   character's id).
4. A finish-time value is made directly in the argument slot of the constructor below: four bytes are
   reserved on the stack and 0x00529C40 (caller cleans up) is called with their address. Frame state 1.
5. A local `AIActionSendStimulus` is constructed (`AIActionSendStimulus::AIActionSendStimulus`) with (the
   character's id, read from +0x10 of the character fetched a third time; the source character id that
   0x0050C1F0 returns for the stimulus record at +0xF4; 0x1D; the finish-time value). The frame state is set back to 0 just before the constructor is called
   (the finish-time value now belongs to the callee) and becomes 2 once it returns.
6. The action's virtual slot 1 (+0x04) is called, then 0x00529520 on it.
7. The timer at +0x15C is set by 0x00401200 with 4000. The bool at +0x158 becomes false.
8. The action is destroyed (`AIActionSendStimulus::~AIActionSendStimulus`, frame state 0), then the vocal
   record (frame state −1).

Source shape: a `switch` with case 0 and a default; the vocal records and the action are locals of their
own case blocks.

## 2. 0x004F94D0: gaze tasks with a target character, "find a target before starting"

Slot 4 of `GlanceAtOvertakingPed` (0x0073E97C), `CheckOutToeToHead`, `GlanceAtVehicle` and
`WatchRunningPed`: one member of their common base. One argument, a pointer to the combined character
collections; the callee removes it; returns a bool. No exception frame.

Layout used: +0x04 the owner (`CharacterObject` pointer); +0x10 a script pointer to the target character.
A collection is 0x1C bytes: +0x08 and +0x0C the begin and end of an array of character pointers, +0x18 a
bool "the list is up to date". The pedestrians' collection is at +0x00 of the argument and the drivers' at
+0x1C.

1. The task's slot 8 (+0x20) returns a float, the greatest range; it is squared (the value times itself)
   and kept as the **best distance so far**.
2. A pointer to the owner's position (+0x64 of the owner). The winner starts as null.
3. The collection is the argument; when the task's slot 11 (+0x2C) returns true it is the argument plus
   0x1C.
4. When the collection's bool at +0x18 is false, 0x004F9030 on the collection (it refreshes the list). This
   is the collection's "get the characters" member expanded in place.
5. The count is (end minus begin) divided by 4, signed shift. For each index from 0, compared unsigned:
   - the candidate is the pointer at that index; its position is at +0x64;
   - the squared distance from the candidate to the owner is summed z, then x, then y, each difference
     taken as candidate minus owner;
   - the task's slot 9 (+0x24) is called with (the candidate, the address of its position);
   - when that is true, the ratchet step runs, expanded in place, in two parts. First the distance is
     tested as less than the best so far and, when it is, the distance is stored over the best so far (the
     best is a stack local and it is updated). Then the best so far is read back and compared with the
     distance for equality, and when they are equal the winner becomes the candidate. So the winner ends as
     the nearest accepted candidate inside the starting range, and a later candidate at exactly the same
     distance replaces an earlier one. The distance sits in its own stack local, written before slot 9 is
     called. (Corrected on the re-read of 13 December 2026: an earlier wording said the best was never
     updated.)
6. When the winner is not null it is assigned to the script pointer at +0x10 (0x004BF5B0).
7. Return whether the winner is not null.

## 3. 0x004F8D60: `GlanceAtVehicle`, "the candidate passes the filter"

Slot 9 of 0x0073E9E4. Two arguments, the candidate character and a pointer to its position; the callee
removes them; returns a bool. Exception frame with handler 0x00710677, for the three statics.

Three function statics, each a one-float cone record built by 0x0050F090 (caller cleans up; the address of
the static, an angle in radians), with guard bits in the word at 0x008236A4:
- bit 0x1, static at 0x008236A0, angle 1.4835299 (85 degrees), frame state 0 while it is made. It is made
  first, before anything else, and is never read in this function.
- bit 0x2, static at 0x0082369C, angle 1.5707964 (a quarter turn), frame state 1.
- bit 0x4, static at 0x00823698, angle 1.0471976 (60 degrees), frame state 2.

1. The result starts false. When the candidate's vehicle (0x005755D0) is null, return false.
2. The second static is made if needed.
3. A local position holder is built from the candidate by 0x004014A0; 0x0050EE50 (caller cleans up) is
   called with (the holder's address, the address of the owner's position (+0x64 of the owner at +0x04),
   the second static's float, 0). A bool **A** is true when the call returns false.
4. A second holder is built from the owner (in the same stack slot); 0x0050EE50 with (its address, the
   candidate's position pointer, the second static's float, 0) gives **B**.
5. When A differs from B: a third holder from the owner, and the result is 0x0050F200 (caller cleans up)
   with (the holder's address, the candidate's position pointer, 10.0, 25.0, 3). Return it.
6. Otherwise the third static is made if needed; a holder from the owner (in a different stack slot from
   the earlier ones); the result is 0x0050EE50 with (its address, the candidate's position pointer, the
   third static's float, 0). Return it.

## 4. 0x004F92F0: the ambient gaze module, "initialise for an owner"

Filed under `GlanceAbsentMindedly`, but it is a member of the ambient gaze module (the 0x1C-byte object of
SPEC-088 §5: +0x00 owner, +0x04/+0x08/+0x0C the begin, end and capacity end of the task-pointer array). Its
one caller is at 0x004FA7F3, on the module at +0x528 of an `AIBehavior`. One argument, the owning
character; the callee removes it. No exception frame.

1. The owner is stored at +0x00. A weight counter starts at 100.
2. Five tasks are made in turn, each from `AllocateInHeap` with (its size, 10), and each is then appended
   to the array by a push-back expanded in place: when the end pointer is below the capacity end
   (unsigned), the end pointer moves on by 4 and, when the old end pointer was not null, the task pointer
   is stored there. Nothing happens when the array is full. A failed allocation appends null.

| Order | Size | Class | How it is built |
| :--- | :--- | :--- | :--- |
| 1 | 0x18 | `WatchRunningPed` | a call of `WatchRunningPed::WatchRunningPed` with (owner, 100) |
| 2 | 0x1C | `CheckOutToeToHead` | in place |
| 3 | 0x18 | `GlanceAtOvertakingPed` | in place |
| 4 | 0x18 | `GlanceAtVehicle` | in place |
| 5 | 0x20 | `GlanceAbsentMindedly` | in place |

3. "In place" for tasks 2 to 4 is, in this order: the base table 0x0073E938 (`AmbientGazeTask`); the owner
   at +0x04; 0x00409CE0 on the timer at +0x08; the weight at +0x0C; 0x00401230 on the timer at +0x08 (make
   sure it has expired); 0 at +0x10 (the target script pointer); the class's own table (0x0073E9B0,
   0x0073E97C, 0x0073E9E4); 0x00409CE0 on the timer at +0x14. Task 5 is the base part the same way, then
   the table 0x0073E958 and 0x00409CE0 on the timer at +0x10; its glance vector (+0x14) is not written.
4. The weights are 100, 99, 98, 97 and 96. The counter goes down by one after each of the first four tasks,
   and each decrement sits inside the "allocation succeeded" branch, so a failed allocation would leave the
   counter unchanged.

## 5. 0x0050C7E0: `AIStimulusTable`'s destructor

Called from the scalar deleting destructor at 0x0050CE53. Plain return. Exception frame with handler
0x00710D66.

Layout used: +0x20 the event list (a pointer list whose first word is the entry array and whose 16-bit count
is at +0x28 of the object); +0x30 the event-data list (its array pointer at +0x30 and 16-bit words at +0x38,
+0x3A and +0x3E); +0x40 the override tables; +0x44 the sense-kind bit field.

1. The table 0x0073F07C is stored. Frame state 2.
2. While the count at +0x28 is greater than 0 (signed 16-bit): the first entry of the event list is read;
   0x004C03E0 on the list (+0x20) with that entry removes it; the entry is freed with `OperatorDelete`.
3. The pointer at +0x40 is freed with `OperatorDelete`, with no null test. The pointer at +0x44 is freed
   with `OperatorDelete` only when it is not null.
4. The event-data list's destructor, expanded in place: its array (+0x30) is freed with `OperatorDelete`,
   the pointer is set to null and the words +0x38, +0x3A and +0x3E to 0.
5. Frame state 3; 0x004C0290 on the event list. Frame state 0; 0x004C03D0 on it. Frame state −1;
   `ScriptObject::~ScriptObject`.

## 6. 0x0050D110: `AIStrafeState`, the state function

Slot 1 of 0x0073F108. Two arguments, the event and the state; the callee removes them; returns a bool. No
exception frame. 0x1C bytes of locals: two vectors (the vector to the team-mate and the cross product) in
separate slots; the collision-adjust copy reuses the first one.

Layout used (constructor in SPEC-056 §2): +0x10 the owning `AIBehavior`; +0x14 the process-data record;
+0x18 the timer; +0x1C the "clear line of fire" timer; +0x20 the strafe duration, seconds; +0x24 the strafe
vector; +0x30 a bool "strafe to the left"; +0x31 a bool "direction already switched". In the process
data: +0x08 the character's own position, +0x88 the vector to the target, +0xA8 the team-mate in the line
of fire. Events: 0 update, 1 enter, 2 exit. Asking for a state is 0x004ABE50 with the state.

Start, for every state:
1. The character is `LookUpHandle` of the handle at +0x84 of the behaviour. The frame's seconds are the
   float at +0x0C of the object whose pointer is at 0x0080AC04. (The source also reads the game time; no
   read is left.)
2. On update the timer becomes the seconds plus the timer (seconds loaded first). On enter the timer
   becomes 0.
3. A negative state returns false.

**State 0 (inactive).** On enter the strafe vector is cleared (z, y, x) and the function returns true; on
this one path the game does not load 1 but leaves the low byte of the event, which is 1, in the result
register. On
update and on exit it returns true. Any other event returns false.

**State 1 (strafing to clear the line of fire).**
- On enter: the "clear line of fire" timer becomes 0 and +0x31 false. The vector to the team-mate is the
  team-mate's position minus the character's own position from the process data (the subtract member
  0x004012A0 called on the team-mate's position). The cross product (0x00401840, on the result, with the
  vector to the target first and the vector to the team-mate second) is taken, and +0x30 becomes true when
  its y is greater than or equal to 0.0, else false. Return true.
- On update:
  1. When +0x1C is greater than 0.2 (0x0073F0F8), state 0 is asked for.
  2. +0x1C becomes the seconds plus +0x1C.
  3. When the timer is greater than 10.0 (0x0073F0FC): state 0 is asked for; return true.
  4. 0x0050CFB0 with the process data (work out the strafe vector, SPEC-056).
  5. When the behaviour's steering-avoidance state (+0x17C of the behaviour) is active (0x0050BCA0):
     - when +0x31 is true, state 0 is asked for;
     - otherwise +0x31 becomes true; a local copy is made of the vector whose address 0x00572EE0 on the
       character returns (last frame's collision adjustment); when its squared length
       (`math::Vector::MagnitudeSqr`, a call) is greater than 0.00001 (0x0073F100): its y is set to 0, it
       is normalised (`math::Vector::NormalizeSafe`), and its dot product with the strafe vector — summed
       z, then y, then x, the copy as the first factor — is compared with −0.707 (0x0073F110); when it is
       less, the strafe vector is scaled by −1.0 (0x00401970 on it) and +0x30 is inverted.
  6. Return true.
- On exit return true; any other event returns false.

**State 2 (strafing to evade).**
- On enter: +0x30 is whether a random float (0x004C10F0) is greater than 0.5. A second random float is
  drawn; the duration is ((it times (the float at 0x007C8BB8 minus the float at 0x007C8BB4)) times the
  behaviour's +0x70, plus the float at 0x007C8BB4) times 0.001. The two statics hold 3500.0 and 1500.0.
  Return true.
- On update: when the timer is greater than the duration, or the steering-avoidance state is active, state
  0 is asked for. Otherwise the collision adjustment is copied and tested exactly as in state 1; when the
  dot product is less than −0.707, state 0 is asked for; in every other case (too short, or not less)
  0x0050CFB0 with the process data. Return true. The source's "go inactive" bool leaves no storage.
- On exit return true; any other event returns false.

Any other state returns false.

## 7. 0x005117C0: `AITask_PedTraffic`, the weight

Slot 40 of 0x0073FAA4. No arguments; returns an `int`. Exception frame with handler 0x007111DA, for the two
statics.

1. Return 0 when `LookUpHandle` of the behaviour handle (+0x24) is null; then when `LookUpHandle` of the
   character handle (+0x20) is null; then when the character's alert status (+0xAC of the character, the
   handle looked up a third time) is greater than 4 (signed).
2. The behaviour is fetched with 0x0050D6C0 on the task, and 0x004FA490 on it is tested.
3. When that is true: a function static `int` at 0x0082381C, guard bit 0x1 of the word at 0x00823820, frame
   state 0 while it is made: 0x004920B0 (caller cleans up) with ("gAITW_IdleConvRespond", 0), plus 1. Return
   it. (On the first pass the game returns the value from the register without reading the static back.)
4. Otherwise: a second static at 0x00823818, guard bit 0x2 of the same word, frame state 1: 0x004920B0 with
   ("gAITW_PedTraffic", 0). Return it.

## 8. 0x005122B0: `AITask_PedFlee`, "assume"

Slot 37 of 0x0073F9EC. No arguments, no result, no exception frame.

Layout used: +0x4C the `AITask_DangerReactionTask` part; +0x50 the stimulus monitor (its stimulus record
at +0x58, its "acknowledged" word at +0xA8); +0xBC a byte, the alert status before the task; +0xC0 the game
time when the task was assumed; +0xC4 the highest reaction kind so far; +0xC8 the panic-flee state.

1. The character (0x0050D6B0) and then the behaviour (0x0050D6C0) are fetched.
2. +0xC8 becomes 0. +0xC0 takes the game time (the word at +0x2C of the object at 0x0080AC04).
3. 0x00520BF0 on the behaviour's pedestrian navigation (+0x154 of the behaviour).
4. The old reaction kind is read from +0xC4 and +0xC4 is set to 0. Then the class's "there may be a new
   highest reaction" member runs with the old kind, expanded in place: +0xC4 takes the old kind when it is
   not negative, else 0 (the game does this without a branch); and when the value is 8 or more (signed),
   the address of the +0x4C part is appended to the list 0x00511E30 (no arguments) returns — a push-back in
   place: when the list's end pointer (+0x04) is below its capacity end (+0x08), the end moves on by 4 and,
   when the old end was not null, the pointer is stored there.
5. When 0x005292E0 on the monitor (+0x50) with 5000 is true: 0x00512120 on the task; 0x0051EBA0 on the
   stimulus record (+0x58), result not used; 0x00501300 on the behaviour (the panic vocal); +0xA8 becomes 1.
6. 0x0050EFB0 on the task with true.
7. The byte +0xBC takes the low byte of the character's alert status. 0x00577040 on the character with
   (6, 0).

## 9. 0x005124C0: `AITask_ReactToStaggeredStim`, the weight

Slot 40 of 0x0073FC1C. No arguments; returns an `int`. Exception frame with handler 0x007112FB, for the
seven statics.

The queue is the staggered stimulus queue at +0x3EC of the behaviour (0x0050D6C0 on the task). On it:
0x0050B3A0 "has an event", 0x0050B3B0 "the most interesting event", 0x0050B330 "has processed at least
one", 0x0050C200 "time since the last one was processed", 0x0050B320 "time since the last event came in".
On an event: 0x0050C1B0 "is a conversation event", 0x0050C230 "the player is its source".

1. The result starts at 0. When the queue has no event, return 0.
2. Five function statics, `int`s, are made if needed, in this order, each by 0x004920B0 (caller cleans up)
   with (the text, 0). The guard word is 0x00823844.

| Guard bit | Static | Text | Frame state while made |
| :--- | :--- | :--- | :--- |
| 0x01 | 0x00823840 | "gAIConvRespIsSlowAfter" | 0 |
| 0x02 | 0x0082383C | "gAIConvRespIsMediumAfter" | 1 |
| 0x04 | 0x00823838 | "gAIConvSlowRespDelay" | 2 |
| 0x08 | 0x00823834 | "gAIConvMedRespDelay" | 3 |
| 0x10 | 0x00823830 | "gAIConvFastRespDelay" | 4 |

3. A local **response time** starts at 0. When the most interesting event is a conversation event, it
   becomes the slow delay (0x00823838); then, when the queue has processed at least one stimulus and the
   time since the last one was processed is less than the first static (signed), it becomes the fast delay
   (0x00823830) when that time is also less than the second static, else the medium delay (0x00823834).
4. When the time since the last event came in is less than the response time (signed), return 0.
5. Two more statics are made if needed: bit 0x20, 0x0082382C, "gAITW_MonitorStaggeredStim", frame state
   5; bit 0x40, 0x00823828, "gAITW_TonyIdleConvResp", frame state 6.
6. The most interesting event is fetched again. When the player is its source, return the static at
   0x00823828, otherwise the one at 0x0082382C.

## 10. 0x00512700: `AITask_ReactToStaggeredStim`, "execute"

Slot 41 of 0x0073FC1C. No arguments, no result, no exception frame. 0x2C bytes of locals.

1. The queue is +0x3EC of the behaviour that 0x00574010 returns for the character (0x0050D6B0 on the
   task). 0x0050B3F0 on the queue (it marks that event to be promoted).
2. The byte +0x572 of the behaviour (0x0050D6C0 on the task) is set to 1; this is the behaviour's "ask for
   a temporary high priority" member expanded in place.
3. The character's behaviour is fetched again through 0x00574010 and kept. The **position holder** is the
   record at +0x10 of the most interesting event (0x0050B3B0 on the queue).
4. A look request: 0x005709E0 (no arguments) returns a float; 0x00571310 (caller cleans up) is called
   with (the address of a local request record, the address of the position holder, that float) and
   returns the record's address; 0x0051EB30 on the object at +0x26C of the character with (4, that
   address).
5. A local float **angle** is what 0x0040AF70 (no arguments) returns.
6. A local bool **free roaming**: the word at +0x41C of the character equals the value at the address
   0x0041EB80 returns.
7. A local holder is built from the character by 0x004014A0. The position holder's value is read in place:
   when its word at +0x10 is not 0 or its word at +0x00 is not 0, 0x004015D0 on it first; the value is the
   vector at +0x04.
8. A temporary cone record is made by 0x0050F090 (the record's address, the angle); 0x0050EE50 with (the
   holder's address, the address of the value, the cone's float, 0). The six arguments of these two calls
   are removed together.
9. When that is false: when "free roaming" is false, 0x0050EDE0 on the task; then 0x004FB550 on the kept
   behaviour with (the address of the position holder, true).
10. When it is true nothing more happens: the source's "listening animation" branch contains a constant
    false and leaves no code.

## 11. 0x00513890: `AITask_DummyInVehicle`, "execute"

Slot 41 of 0x007401C4. No arguments, no result. Exception frame with handler 0x00711458, for the vocal
record.

Layout used: +0x4C the crash stimulus monitor, whose "not yet acknowledged" byte is at +0x58; +0x6C a
timer, "no yelling until".

1. When 0x005293B0 on the monitor with 2000 is false, return.
2. The byte +0x58 is set to 0 (the monitor's acknowledge member, expanded in place).
3. When the timer at +0x6C has not expired (0x00401220 false), return.
4. The character is 0x0050D6B0 on the task. Its vehicle is 0x005755D0; when null, return.
5. 0x00636650 on the vehicle gives its active object; 0x00637370 on that with 0 gives the driver. (The 0 is
   pushed before the first of these two calls.) When the driver is the character, return.
6. A local vocal record is built by 0x0049BB10 (caller cleans up; the record's address, "avoid_00"). Frame
   state 0. Its handling word (+0x28) is set to 1. 0x00571F50 on the character with the record's address.
7. 0x00401460 on the timer with (10000, 15000).
8. Frame state −1; the record is destroyed by 0x0041A6E0.

## 12. 0x005144D0: `AITask_Patrol`, "assume"

Slot 37 of 0x007403EC. No arguments, no result, no exception frame. 0x10 bytes of locals: the closest
distance and a copy of the character's position.

Layout used by §12 and §13: +0x4C the path group's id; +0x50 the path version; +0x54 the node count
(unsigned); +0x58 the move speed; +0x5C a `Path` (SPEC-046 §5); +0x78 bool "find paths between nodes";
+0x79 bool "backwards"; +0x7A bool "ping-pong"; +0x7B bool "repeat"; +0x7C bool "done"; +0x7D bool "move
directly"; +0x7E bool "arrived"; +0x80 the next node index, a signed 16-bit value. On a `PathGroup`,
0x0051EF50 with (version, index) returns the address of a node position.

1. The character is `LookUpHandle` of +0x20; the behaviour's handle (+0x24) is looked up too and the
   result not used. The path group is 0x00443A30 with (the id, 0), converted by the run-time checked cast
   from `ScriptObject` to `PathGroup`. The nine arguments of these four calls are removed together.
2. When the group is null or the node count is 0, return.
3. A local copy of the character's position.
4. **When +0x78 is true:** the closest distance starts at −1.0 and the closest node at −1. For each index
   from 0 while it is below the node count (unsigned): the distance is the length of (the copy minus the
   node's position), the squares summed z, then y, then x, followed by a square root in place; when the
   closest node is negative, or the distance is less than the closest distance, both are replaced. The
   next node index takes the closest node (its low 16 bits).
5. **Otherwise:** the next node index is 0 when "backwards" is true, else the node count minus 1 (16-bit
   arithmetic); then 0x005137F0 on the task with the group (set up the path object).
6. "Move directly" becomes false.

## 13. 0x005146D0: `AITask_Patrol`, "execute"

Slot 41 of 0x007403EC. No arguments, no result, no exception frame. 0x54 bytes of locals.

The move-options record is a local of 0x2C bytes built by 0x004FA510. The fields written here: +0x00 the
speed request (two words); +0x08 the tolerance; +0x15 a bool "move before the path is found"; +0x16 a bool
"slow down at the end of the path"; +0x1C a pointer to a path already found; +0x20 the completion
callback; +0x24 its user data. The game uses one stack slot for the record in all three places it is
declared. The callback is the function 0x004FA480 and its user data is the address of "arrived" (+0x7E).

A speed request for the "stick" form is 0x00570980 called on an 8-byte temporary with (1, 0, the speed),
whose two words are then copied into the record. The absolute height difference is (the y of the position
copy minus the y of the destination), stored, read back as an integer, masked with 0x7FFFFFFF and stored
again. The first time (step 2) both stores go to the one slot; the second time (step 5) the raw value goes to
a neighbouring slot and the masked value to the first slot.

1. Character, behaviour and path group as in §12 step 1 (the behaviour is kept this time). Return when the
   group is null or the node count is 0.
2. A local copy of the character's position. A local **destination**, a copy of the node position for (the
   version, the next node index sign-extended). The absolute height difference.
3. **When "arrived" is false:**
   1. 0x00501E90 on the behaviour with (the destination by value, true) — the three words are read again
      through the pointer the node-position call returned, not from the local copy; when it is true, 0x004F9C20 on
      the behaviour with the address of the destination; when that is true too, `AIBehavior::Stop` with
      (true, 0).
   2. The options record is built. When the move speed is greater than 1.0, the speed request is what
      0x005709A0 (caller cleans up) builds in a temporary from (3, the speed); otherwise the "stick" form.
   3. When the height difference is less than 2.0, +0x15 of the record becomes true. The tolerance is 0.5.
      When +0x78 is false, +0x1C of the record takes the address of the path at +0x5C.
   4. The callback and its user data are stored; "arrived" is set to false; 0x00501A30 on the behaviour
      with (the address of the destination, the address of the record).
   5. When "arrived" is still false, return.
4. "Move directly" becomes false. Then the next node index is advanced.
   - **Backwards:** the index goes down by 1.
     - When it is now negative: when "repeat" is false, "done" becomes true and the function returns.
       With "ping-pong": the index becomes 1 when the node count is above 1 and +0x78 is true, the node
       count minus 1 when the count is above 1 and +0x78 is false, and 0 when the count is 1 or less;
       "backwards" becomes false; when +0x78 is false the path object is set up again (0x005137F0 with the
       group). Without "ping-pong": the index becomes the node count minus 1, and when +0x78 is false
       "move directly" becomes true.
     - When it is not negative and +0x78 is false, the index becomes 0.
   - **Forwards:** the index goes up by 1 and is compared, sign-extended, with the node count as unsigned.
     - When it is not below the count: when "repeat" is false, "done" and return. With "ping-pong": the
       index becomes the node count minus 2 when the count is above 1 and +0x78 is true, else 0;
       "backwards" becomes true; when +0x78 is false the path object is set up again. Without "ping-pong":
       the index becomes 0, and when +0x78 is false "move directly" becomes true.
     - When it is below the count and +0x78 is false, the index becomes the node count minus 1.
5. The destination is read again for the new index, and the absolute height difference is worked out
   again.
6. **When "move directly" is true:** the options record is built; the "stick" speed; tolerance 0.5; the
   callback and user data; "arrived" false; 0x00501D00 on the behaviour with (the address of the
   destination, the address of the record). Return.
7. **Otherwise:** the options record; the "stick" speed; +0x15 true when the height difference is less
   than 2.0; tolerance 0.5; when +0x78 is false, +0x1C takes the address of the path, otherwise +0x16
   becomes false; the callback and user data; "arrived" false; 0x00501A30 as in step 3.

The source computes the whole difference vector before taking the absolute y; only the y subtraction is
left. Its constant 0.5 is a function-scope `static const` float that leaves no storage.

## 14. 0x0050D840: `AITask_BegForLife`, "execute"

Slot 41 of 0x0073F214. No arguments, no result. Exception frame with handler 0x00710DD8, for the temporary
animation name.

Layout used by §14 and §15: +0x4C the taunt stimulus monitor (its stimulus record at +0x54, its
"acknowledged" word at +0xA4); +0xD8 the "ally killed" stimulus monitor (record at +0xE0, "acknowledged"
word at +0x130); +0x144 the game time when begging began; +0x14C bool "begging"; +0x14D bool "the puddle
has been made". The player is the character whose pointer is at 0x00825A78. The character is
`LookUpHandle` of +0x20 and the behaviour `LookUpHandle` of +0x24; the game looks the handle up again at
every use.

**When "begging" is false:**
1. A local copy of the character's direction (+0x54). A local vector to the player: the player's position
   minus the character's, computed z, then y, then x; normalised (`math::Vector::NormalizeSafe`).
2. Their dot product, summed z, then y, then x with the direction as the first factor, is compared with
   0.95 (0x0073C724).
3. When it is less: a position holder is built on the stack in place (the player's id in its first word, 0
   in its word at +0x10) and refreshed by 0x004015D0; 0x004FB550 on the behaviour with (the holder's
   address, true). The holder reuses the stack slot of the direction copy. Return.
4. Otherwise: 0x00574990 on the character with 0. A temporary name is built from "Prone_KneeR_Slave"
   (0x00668440); frame state 0; `CharacterObject::PlayAnimation` on the character with (the name's address,
   20, 0); frame state −1; the name's empty destructor (0x005E1BB0). "Begging" becomes true and +0x144
   takes the game time.

**When "begging" is true:** when +0x14D is false and the game time minus +0x144 is greater than 3000
(unsigned): 0x005E86D0 on the object 0x005E8350 returns, with (the character, true); +0x14D becomes true.

## 15. 0x0050DA10: `AITask_BegForLife`, the weight

Slot 40 of 0x0073F214. No arguments; returns an `int`. Exception frame with handler 0x00710DFD, for the
first static. 0x30 bytes of locals.

Statics: the file's count of begging characters, an `int` at 0x008237B4; four function statics with guard
bits in the word at 0x008237C8:

| Guard bit | Static | Value |
| :--- | :--- | :--- |
| 0x1 | `int` at 0x008237C4 | 0x004920B0 with ("$gAITW_BegForLife", 0); frame state 0 while made |
| 0x2 | float at 0x008237C0 | 25.0, stored as a constant |
| 0x4 | float at 0x008237BC | the cosine, taken at run time, of the double at 0x00730DA8 (a quarter of pi) |
| 0x8 | float at 0x008237B8 | 225.0, stored as a constant |

The last three are made where they are first used, not at the top: the second just after the call in step
6.3 below, the third after the normalise in step 6.4, and the fourth inside the loop of step 6.5, where its
guard is tested on every pass.

**When the task is active (0x0050D660 on it is true):**
1. When "begging" is false, return 0x7FFFFFFF.
2. A local copy of the player's direction. A local vector from the player to the character (character
   minus player, computed z, y, x), normalised; the length `NormalizeSafe` returns is the distance.
3. When (the distance is greater than 15.0, or the dot product of the direction copy and the vector —
   summed z, y, x, the direction first — is less than 0.0) and the game time minus +0x144 is greater than
   2000 (unsigned): return 0. The distance test comes first and the dot product is skipped when it passes.
4. When 0x004FECD0 on the behaviour with the player is less than −3000 (signed): return 0.
5. When the game time minus +0x144 is greater than 15000 (unsigned): return 0.
6. Return 0x7FFFFFFF.

**When it is not active:**
1. When the count at 0x008237B4 is not 0, return 0.
2. The behaviour is kept in a local. When 0x004F9D50 on it (in cover) is true, return 0.
3. The first static is made if needed. A local weight starts at 0.
4. A local bool **full**: 0x00430590 on the object 0x00430570 returns, with (0x4A, 0), gives a float; the
   same with (0x49, 0) gives a second; the absolute value of (the second minus the first) is tested as not
   greater than 0.00001 (0x0073F1E0). The absolute value is taken by clearing the top bit of the stored
   float with a byte mask.
5. When 0x005292E0 on the taunt monitor with 2000 is true:
   - when the source id of its record (0x0050C1F0 on +0x54) equals the player's id: a local vector is the
     player's position minus the character's (the subtract member 0x004012A0 on the player's position);
     it is normalised and the length kept; then, when 0x00572CD0 (no arguments) is false, and the length is
     less than 10.0, and "full" is true, and the value 0x006E51D0 returns for the character is less
     (signed) than the value 0x00572720 returns for it, the weight becomes the first static. The four
     tests run in that order.
   - +0xA4 becomes 1 in either case.
6. When 0x005292E0 on the "ally killed" monitor with 2000 is true:
   - The following runs only when "full" is true and the weight is still 0; each failed test skips to the
     last line.
     1. The chance is ((the float at 0x008236AC minus the float at 0x008236B0) times the behaviour's
        +0x7C) plus the float at 0x008236B0. A random float (0x004C10F0) must be less than it.
     2. The killed character is `LookUpHandle` of the source id of the record at +0xE0. It must not be
        null; its word at +0x184 must equal the player's id; and 0x004FF030 on the behaviour with it must
        be false.
     3. The squared distance from the killed character to the character (0x0044E9A0 on the killed
        character's position with the address of the character's position) must be less than the second
        static.
     4. A local vector from the player to the character (0x004012A0 on the character's position with the
        player's position), normalised. Its dot product with the player's direction, summed z, y, x with
        the local vector first, must be greater than the third static.
     5. When the behaviour has an engage target (0x004FE480): the target is 0x004FE4A0; 0x00574060 on it
        gives a set whose signed 16-bit count is at +0x38 and whose pointer array is at +0x30. For each
        entry: when it is not the character itself and its alert status (+0xAC) is not negative, its
        squared distance to the character's position (0x0044E9A0) is tested against the fourth static;
        when it is less, the weight is left at 0 and the loop ends.
     6. Otherwise the weight becomes the first static.
   - +0x130 becomes 1 in either case.
7. Return the weight.

## 16. 0x0050E130: `AITask_ChallengeTony`, the weight

Slot 40 of 0x0073F34C. No arguments; returns an `int`. Exception frame with handler 0x00710EAD, for the
static.

1. The character is `LookUpHandle` of +0x20. When the player (the pointer at 0x00825A78) is null, return 0.
2. The distance is `VectorDistance` (caller cleans up) with the character's position and the player's
   position, both passed by value; the player's is pushed first.
3. 0x005723F0 on the player with 0x19 gives a joint index; 0x005723B0 on the player with that index gives
   a value; when it is above 0 (unsigned), return 0.
4. When the distance is less than 6.0 and greater than 1.0 (tested in that order): a function static `int`
   at 0x008237CC, guard bit 0x1 of the word at 0x008237D0, is 0x004920B0 with ("$gAITW_ChallengeTony", 0);
   the frame state is 0 while it is made and is not set back afterwards; return it. Otherwise return 0.

## 17. 0x0050E230: `AITask_ChallengeTony`, "execute"

Slot 41 of 0x0073F34C. No arguments, no result. Exception frame with handler 0x00710EE5. 0x70 bytes of
locals.

Layout used: +0x4C the step (0 the first provocation, 1 the later ones); +0x50 the time of the next step.

1. The character (`LookUpHandle` of +0x20), the player, and the behaviour (0x0050D6C0 on the task).
2. A local destination is the player's position plus the player's direction, added z, then y, then x.
3. In a block of its own: a move-options record (0x004FA510); a temporary speed request from 0x00570980
   with (1, 0, 0.5), copied to the record's first two words; the record's tolerance (+0x08) is 2.0;
   0x00501A30 on the behaviour with (the address of the destination, the address of the record).
4. The joint test of §16 step 3; when the value is above 0, return.
5. The time is the word at +0x28 of the object whose pointer is at 0x0080AC04 (not the game time at +0x2C).
   When it is below +0x50 (unsigned), return.
6. A function static `int` at 0x008237D4, guard bit 0x1 of the word at 0x008237D8, frame state 0 while
   made: 0x004920B0 with ("$gIdleTalkSpeakerPriority", 0).
7. **Step 0:**
   - When `CharacterObject::GetAnimationPriority` on the character is at least the static (signed):
     0x00574990 on the character with 0. The task's name is fetched with 0x00673C00 on the task; when it
     is null the empty text at 0x0072FC64 is used, otherwise the name is fetched a second time. 0x00491A70
     with (the format text at 0x0073F2F8, the name); 0x00491F50 with "$_result"; the three arguments are
     removed together. When the result is null or its first character is 0, the text is "Idle_Alert". A
     temporary name is built from the text (0x00668440; frame state 1), `CharacterObject::PlayAnimation`
     on the character with (the name's address, the static, 0), and the name's empty destructor runs.
   - A local vocal record is built by 0x0049BA80 (caller cleans up; the record's address, the value
     0x00533460 returns). Frame state 2. 0x00571F50 on the character with its address. The record is
     destroyed (0x0041A6E0).
   - The step becomes 1.
8. **Step 1:** when the animation priority is at least the static, 0x00574990 on the character with 0.
   Then a vocal record exactly as above, in a different stack slot, frame state 3.
9. In both steps +0x50 becomes the time plus 5000. Any other step does nothing.

## 18. 0x0050FA70: `AITask_FleeWhenOutGunned`, the weight

Slot 40 of 0x0073F6B4. No arguments; returns an `int`. Exception frame with handler 0x00710FBD, for the
static. 0x24 bytes of locals.

Layout used: +0x68 the "shot" stimulus monitor (record at +0x70, "acknowledged" word at +0xC0); +0xD4 the
"saw a character killed" monitor (record at +0xDC, "acknowledged" word at +0x12C); +0x140 bool "the first
check is done"; +0x141 bool "fleeing"; +0x142 bool "fleeing from a gun shot". On a weapon, virtual slot
+0x13C is "is a melee weapon" and 0x0060D710 returns its type; type 5 is the chain saw.

1. First of all the function static is made if needed: an `int` at 0x008237E8, guard bit 0x1 of the word
   at 0x008237EC, frame state 0 while made, from 0x004920B0 with ("gAITW_FleeWhenOutGunned", 0). Call it
   the **active weight**.
2. The character (`LookUpHandle` of +0x20) and the behaviour (`LookUpHandle` of +0x24). When the
   character's alert status is less than 4 (signed), return 0.
3. The target is 0x004FB7D0 on the behaviour. When it is null or its alert status is 0, return 0.
4. When +0x141 is true, return the active weight.
5. The character's weapon (0x00575CE0). When it is null: the character's weapon inventory set
   (0x00575F10); when that is not null and its 16-bit count (+0x38) is greater than 0, return 0.
6. The target's weapon. Return 0 when it is null, or when it is a melee weapon whose type is not 5.
7. When the character's own weapon is not null: return 0 when it is not a melee weapon, or when its type
   is 5.
8. A local weight starts at 0. The chance is ((1.0 minus the behaviour's +0x7C) times (the float at
   0x007C8BD4 minus the float at 0x008236A8)) plus the float at 0x008236A8. A local bool **roll** is
   whether a random float (0x004C10F0) is less than the chance.
9. When +0x140 is false: it becomes true, and when "roll" is true the weight becomes the active weight.
10. When 0x005292E0 on the shot monitor with 2000 is true: when the record's source id (0x0050C1F0 on
    +0x70) equals the target's id (read before the call) and "roll" is true, the weight becomes the active
    weight and +0x142 becomes true. +0xC0 becomes 1 in either case.
11. When 0x005292E0 on the second monitor with 2000 is true: the killed character is `LookUpHandle` of the
    source id of +0xDC; when it is not null, its word at +0x184 equals the target's id, 0x004FF030 on the
    behaviour with it is false, and "roll" is true, the weight becomes the active weight. +0x12C becomes 1
    in either case.
12. When +0x141 is false and the weight is greater than 0 (signed): a local position holder is built from
    the target by 0x004F7D90, and 0x0050F910 on the task is called with (the holder's address, 1.0,
    10000.0).
13. Return the weight.

The source's "out-gunned" bool leaves no storage: every later test of it is folded away because the
function has already returned when it is false.

## 19. 0x00515CE0: `AITask_InVehicle`, the weight

Slot 40 of 0x007405B4. No arguments; returns an `int`. Exception frame with handler 0x007115BA, for the two
statics.

Layout used: +0x4C the id of the stimulus response being answered; +0x50 that response's priority; +0x54 a
bool "may change the target to engage". The behaviour members are those of SPEC-089 §0.

1. A function static `int` at 0x008238C4, guard bit 0x1 of the word at 0x008238C8, frame state 0 while
   made: the C library's text-to-integer function (the import at 0x0072F1F0, whose address the function
   keeps in a register) applied to 0x00491F50 with "gAITW_FoundEnemy". Call it the **found-enemy weight**.
2. The behaviour is `LookUpHandle` of +0x24. The object to destroy is `LookUpHandle` of the handle at
   +0x31C of the behaviour. When it is not null:
   - when 0x005143A0 (caller cleans up) with it is false: +0x4C becomes 0; a second static at 0x008238C0,
     guard bit 0x2, frame state 1, is made the same way from "gAITW_DestroyObject"; return it;
   - otherwise 0x004FF6C0 on the behaviour with (null, 0, true).
3. A local target is 0x004FB7D0. The result starts at 0.
4. The response id is 0x004FAC30 and its kind 0x004FACB0. When the kind is 4:
   - the source id (0x004FAE30) is looked up with 0x00443A30 (the id, 0) and converted with the run-time
     checked cast from `ScriptObject` to `CharacterObject`;
   - when that gives a character whose alert status is greater than 0: +0x4C takes the response id; a
     value is fetched by a second call of 0x004FAE30 with the response id (the same getter, not the
     priority getter); when that value is greater than or equal to +0x50 (signed), or the target is null,
     or the target's alert status is 0, the target becomes the response's character and +0x50 takes the
     value.

   When the kind is not 4, +0x4C becomes 0.
5. When +0x54 is true and the target is not null and its alert status is greater than 0: the result is the
   found-enemy weight and 0x004FB760 is called with the target.
6. Otherwise: when 0x004FB7D0 (called again) gives a character whose alert status is greater than 0, the
   result is the found-enemy weight.
7. Return the result.

## 20. 0x00515F10: `AITask_SlowDownCarForCorpses`, a custom condition

Slot 0 of the secondary table at +0x54 (0x00740668), so `this` arrives pointing at +0x54. One argument, an
unsigned index; the callee removes it; returns a bool. No exception frame.

Layout used (offsets from the full object): +0x20 the character handle; +0x58 the speed advice; +0x5C a
bool "will stop for a body by choice".

- **Index 0:** true when the speed advice is 3, or when +0x5C is true and the advice is 2; otherwise
  false. The advice is tested for 3 first.
- **Index 1:** false unless 0x005775F0 on the character (0x0050D6B0 on the full object) is true and then a
  random float (0x004C10F0) is less than 0.25. Then the vehicle is 0x005755D0 on `LookUpHandle` of +0x20;
  0x00531A10 on the object 0x00531DC0 returns, with (the vehicle, the character's id), gives a beacon;
  when it is null the result is false; otherwise the result is 0x00531100 on the beacon with (the vehicle,
  the character). The character is fetched with 0x0050D6B0 three times.
- **Any other index:** false.

The source is a `switch` on the index with a bool result that starts false.

## 21. 0x00517400: `AITask_WaitWhenTonyIsNear`, the weight

Slot 40 of 0x00740C9C. No arguments; returns an `int`. Exception frame with handler 0x007116AD, for the
static.

Layout used by §21 and §22: +0x4C the next time to speak; +0x50 "suppressed until", a game time; +0x54 a
bool "walking toward the player".

1. When the player's virtual slot +0x48 (asleep) returns true, return 0.
2. The character is `LookUpHandle` of +0x20. The game time is read. When it is below +0x50 (unsigned) and
   (+0x50 minus it) is below 1000000 (unsigned), return 0.
3. +0x50 becomes 0. The behaviour is 0x0050D6C0 on the task. When the character's alert status is 3 or
   more (signed), return 0.
4. The distance is `VectorDistance` with the character's position and the player's position by value (the
   player's pushed first).
5. The time since the player was seen is 0x004FECD0 on the behaviour with the player.
6. When (that time is greater than −2000 (signed) and the distance is less than 30.0) or the distance is
   less than 5.0: a function static `int` at 0x008238DC, guard bit 0x1 of the word at 0x008238E0, is
   0x004920B0 with ("$gAITW_WaitWhenTonyIsNear", 0); return it.
7. Otherwise return 0.

## 22. 0x00517550: `AITask_WaitWhenTonyIsNear`, "execute"

Slot 41 of 0x00740C9C. No arguments, no result. Exception frame with handler 0x007116CB, for the temporary
animation name. 0x90 bytes of locals.

1. The character (`LookUpHandle` of +0x20) and the behaviour (0x0050D6C0).
2. A local **buffer distance** is 12.0, or 8.0 when +0x54 is true.
3. A local copy of the player's position. The distance is `VectorDistance` with the character's position
   and that copy by value (the copy pushed first); it is kept in a local.
4. **When the distance is less than the buffer distance:**
   - +0x54 becomes false; `AIBehavior::Stop` with (true, 0);
   - a position holder is built in place for the player's id (id in the first word, 0 at +0x10) and
     refreshed by 0x004015D0; 0x004FB550 on the behaviour with (its address, true);
   - when `CharacterObject::GetAnimationPriority` is greater than 90 (signed): a random float is drawn; the
     text is "Dealer_Beckon" when it is less than 0.1, else "Dealer_Idle"; a temporary name is built from
     it (0x00668440; frame state 0), `CharacterObject::PlayAnimation` with (its address, 90, 0), and the
     name's empty destructor runs.
5. **Otherwise:** 0x004F9C80 on the behaviour with true; 0x00574990 on the character with 0; in a block of
   its own, a move-options record (0x004FA510), a "stick" speed request from 0x00570980 with (1, 0, 0.6),
   tolerance 7.0, and 0x00501A30 on the behaviour with (the address of the position copy, the address of
   the record); +0x54 becomes true.
6. The time is the word at +0x28 of the object at 0x0080AC04. When it is above +0x4C (unsigned) and the
   distance is less than 30.0: a random float is drawn first; then (1.0 minus the distance times 0.0333333,
   the float at 0x0072FAB8) is formed; when the random float is less than it, +0x4C becomes the time plus
   10000 plus the truncated `int` of the C library's floor (the import at 0x0072F20C, a double argument)
   of (a second random float times 5000.0). The class's empty "deliver the vocal" member leaves no call.
7. A second position holder for the player's id is built and refreshed the same way, in its own slot. The
   character is fetched again (0x0050D6B0); 0x005709E0 returns a float; 0x00571310 (caller cleans up) with
   (the address of a local request record, the holder's address, the float) returns the record's address;
   0x0051EB30 on the object at +0x26C of the character with (4, that address).

## 23. 0x00518220: an attract-point template, "make sure its own group exists"

Filed under `AttractPointTemplateGroup` because it stores that class's table, but `this` is an attract-point
template (the callers at 0x00518683, 0x005186B3 and 0x00518AA3 are that class's members). No arguments, no
result. Exception frame with handler 0x00711798, for the scoped allocator object. 0x4C bytes of locals: the
scoped object and two character buffers of 36 bytes each.

Layout used: on the template, +0x5C the group pointer and +0x60 the group status (2 means "made here"). On
the group (0x60 bytes, base `GameSetObject`, table 0x00740E9C): +0x30 an `int`, +0x34 the least time until
wanted, +0x38 the greatest, +0x3C a bool.

1. When the status is 2, return.
2. A scoped object makes allocator 10 current (`ScopedHeap::ScopedHeap`; frame state 0).
3. The first buffer takes the template's name: 0x00673C00 on the template, or the empty text at 0x0072FC64
   when that is null, copied byte by byte up to and including the terminator.
4. The second buffer takes "Group", copied the same way. Its length is then counted, the end of the first
   buffer is found, and the second is appended to the first with its terminator (a block copy by words
   and then bytes). This is a small fixed-buffer string class: a constructor from text, a constructor of a
   temporary from "Group", and an append, all expanded in place.
5. The group is `AllocateInHeap` with (0x60, 9). When it is not null it is constructed in place: the
   `GameSetObject` constructor 0x00442A90 with (the first buffer, 9); the table 0x00740E9C; +0x30 = 1;
   +0x34 = 60000; +0x38 = 120000; the byte +0x3C = 0.
6. The group's virtual slot 7 (+0x1C) is called with no null test.
7. The template's +0x5C takes the group and its status becomes 2.
8. The scoped object is destroyed (frame state −1).

## 24. 0x0051AE00: `CopManager`, the update

Slot 2 of 0x00740FF8. Three arguments (a flow-time pointer, a state, a phase), none used; the callee removes
them. No exception frame.

Layout used: +0x04 the centroid of the cops, three floats.

1. The empty function 0x005E1BB0 is called with 0xB (caller cleans up); this is what is left of a "push a
   budget" call.
2. The set of cops is 0x004BF5D0 on the static script-object pointer at 0x0082FEC0 with the word at
   0x0082FEC4. Its signed 16-bit count is at +0x38 and its pointer array at +0x30.
3. When the count is greater than 0: a local vector starts at (0, 0, 0); the position (+0x64) of every
   entry is added to it, x, y and z; each component is then multiplied by one reciprocal, 1.0 divided by
   the count as a float, and the result is stored at +0x04. The game has unrolled the loop four entries at
   a time with a remainder loop; the entry index is sign-extended from 16 bits at every use.
4. 0x005E1BB0 again, with no argument.

Source shape: a plain loop adding positions into a local vector, a divide of the vector by the count, and
an assignment to the member.

## 25. 0x0051BAF0: `CoverManager`, the update

Slot 2 of 0x00741028. Three arguments, none used; the callee removes them. No exception frame. 0x80 bytes
of locals.

Layout used: +0x04 and +0x08 the begin and end of the cover-data array, records of 0x20 bytes (+0x00 the
occupier, +0x04 the position); +0x14 the extra-data array, records of 0x0C bytes (+0x00 the cover object's
id, +0x04 the reserver, +0x08 a byte, +0x0B the obstruction flags: bit 0x01 "blocked by a vehicle", bit
0x02 "blocked by a nearby cover object"); +0x24 a bool "a reservation was cleared". Two floats are read
from memory: 0x008239F4 (the greatest vehicle radius, squared) and 0x008239F0 (the nearness limit between
cover objects, squared).

1. 0x005E1BB0 with 0xB, as in §24.
2. The count is (end minus begin) shifted right by 5, signed. For each record the flag bit 0x01 is cleared.
3. When the count is greater than 0: the vehicle set is the pointer at +0xB4 of the object whose pointer is
   at 0x00822AF8 (signed 16-bit count at +0x38, pointer array at +0x30). For each vehicle:
   1. Skip it unless its type (+0xC8) is 1.
   2. Its active object is 0x00636650 on it. The forward speed is the float at +0x284 of the active
      object; its absolute value (the bits masked with 0x7FFFFFFF in a register) must be less than 1.0,
      else skip.
   3. A local bool "box ready" starts false. The transform is at +0x7C of the active object and its
      position row at +0x30 of that.
   4. For each cover record:
      - the squared distance from the cover's position to the transform's position row, summed z, then y,
        then x, must be less than the float at 0x008239F4;
      - 0x00632F40 on the active object with the cover's id must be false (the vehicle does not own it);
      - when "box ready" is false it becomes true and a local oriented box is filled: 0x004D0B30 on the
        object at +0x48 of the active object with the box's address; then the box's centre is transformed
        in place (0x006610F0 on the transform) and its three axis rows (at +0x0C, +0x18 and +0x24 of the
        box) are rotated in place (`math::Matrix::RotateVector`);
      - the cover object is `LookUpHandle` of the id; bit 0x02 of its byte at +0x1E must be set;
      - a local target point comes from 0x0051C330 on the cover object; 0x00662F10 on the box with (the
        address of the target, the address of an unused normal, the address of a distance);
      - when the distance is less than 0.25: the flag bit 0x01 is set; the cover's occupier becomes 0;
        and, when the reserver is not 0, the reserver becomes 0, the byte at +0x08 becomes 0 and +0x24 of
        the manager becomes true (the "clear the reservation" member, expanded in place).
4. When +0x24 is true: the count is taken again; for each record whose flag bit 0x02 is set, a local copy
   of its position is made and every other record with a non-zero reserver is tested: when the squared
   distance between the two positions (summed z, y, x) is less than the float at 0x008239F0 the bit is
   left alone and the search stops; when no such record is found the bit 0x02 is cleared. Then +0x24
   becomes false.
5. 0x005E1BB0 with no argument.

## 26. 0x0051B6C0: the cover manager, "add a cover object"

Filed under `CoverObject`, but `this` is the cover manager: the one caller, at 0x0051C1E1 at the end of
`CoverObject`'s constructor, passes the manager from the pointer at 0x008239E8. One argument, the cover
object; the callee removes it. No exception frame.

Layout used: the manager's arrays of §25, with the capacity ends at +0x0C (cover data) and +0x1C (extra
data) and the extra data's end pointer at +0x18. In the extra record the four bytes at +0x08 are, in
order, "reservation locked", "has a prop", "the prop is destroyed" and the obstruction flags. On the cover
object: +0x10 its id; +0x74 a bit-field word whose bits 4 to 10 (mask 0x7F0) hold its index in the manager.

1. The count is (end minus begin) shifted right by 5 and the capacity is (capacity end minus begin) shifted
   right by 5. When the count is not below the capacity (unsigned), return.
2. The count is written into bits 4 to 10 of the cover object's word at +0x74 (the other bits kept).
3. A local cover-data record: occupier 0; position cleared (z, y, x); the two floats at +0x10 and +0x14
   are 0.0 and 1.0; +0x18 is 0.707107 (bits 0x3F3504F7); +0x1C is 9.0. It is appended by a push-back in
   place: when the end pointer is below the capacity end, the end moves on by 0x20 and, when the old end
   was not null, the eight words are copied there.
4. A local extra record: the id, a reserver of 0, and four zero bytes. It is appended the same way to the
   second array (the end moves on by 0x0C; the id, the 0 and the four bytes as one word are stored).

The game stores the index into the cover object before building the first record; the source assigns it
between filling the record and appending it.

## 27. 0x005065E0: `AIBehavior`, "the nearest living character of a set to a position"

Filed under `HenchmanManager` because its two callers are in §28, but it is a static member of `AIBehavior`
(its source is in that class's file). Plain function: two arguments, a set and a pointer to a position; the
caller cleans up; returns a `CharacterObject` pointer or null. No exception frame.

1. The count is the set's 16-bit count (+0x38), sign-extended; the array of pointers is at +0x30. The best
   squared distance starts at the largest float (the constant at 0x00732B88) and the result at null.
2. For each entry (the index sign-extended from 16 bits when it is used): when its alert status (+0xAC) is
   greater than 0, the squared distance is taken from (the position minus the entry's position), summed
   z, then x, then y; when it is less than the best, the best and the result are replaced.
3. Return the result.

The game has unrolled the loop four entries at a time, followed by a remainder loop whose bound is compared
unsigned. The source is a single loop whose counter is an `int` and whose bound is an unsigned local.

## 28. 0x0051E450: `HenchmanManager`, the update

Slot 2 of 0x0074118C. Three arguments, none used; the callee removes them. No exception frame. 0x8C bytes
of locals.

Layout used: +0x04 a bool "the henchmen follow the player"; +0x08 how many attacking enemies are close by.
On a henchman (a character): +0x448 a bool "its AI is driven by script"; +0x449 a bool "may keep its gun
out"; 0x0057D8F0 on it with a number sets its henchman state; 0x0057CCC0 on it with a character sets the
player's melee target. The henchman states are 0 follow the player, 1 combat, 2 taunt during a melee, 3
act as a pedestrian, 4 defend a position.

Two function statics, floats, with guard bits in the word at 0x00823B44 and constant values: bit 0x1,
0x00823B40, 2500.0; bit 0x2, 0x00823B3C, 100.0.

**Before the loop over the henchmen:**
1. 0x005E1BB0 with 0xB (what is left of a "push a budget" call).
2. The henchman set is 0x004BF5D0 on the static script-object pointer at 0x0082FEE8 with the word at
   0x0082FEEC; its count is the signed 16-bit value at +0x38. The player is the pointer at 0x00825A78.
   When the count is 0, +0x04 becomes true.
3. A local copy of the player's position.
4. The camera object is 0x0055EF80 on the camera manager (the pointer at 0x008251A8); its transform is at
   +0x34. A local **forward** vector is the transform's third row (+0x20 of it) with y set to 0,
   normalised; a local **side** vector is its first row with y set to 0, normalised.
5. An array of two local vectors, the **defend positions**: the first is the player's position minus 4.0
   times the side vector, minus the forward vector; the second is the player's position plus 4.0 times
   the side vector, minus the forward vector. (The source multiplies the forward vector by a constant 1.0;
   no multiplication is left. The 4.0 is the float at 0x0074660C.)
6. The character set is the pointer at +0x40 of the object whose pointer is at 0x00822AF8. The first
   static is made if needed. A local count starts at 0; for every character of the set: when its
   behaviour (0x00574010 on it) is not null, its alert status is at least 4, 0x004FF030 on the behaviour
   with the player is true, and the squared distance from the player's position copy to it (copy minus
   character; summed x, then z, then y) is less than the first static, the count goes up by 1. +0x08 of
   the manager takes the count.
7. A local bool **melee** starts false and a local **melee target** null. The set of characters attacking
   the player is 0x00574060 on the player. When its count is exactly 1 (the game tests "greater than 0"
   and then "equal to 1"), and 0x00572A70 on the player is true and then 0x00572A70 on the set's first
   entry is true, "melee" becomes true and the melee target is that entry.
8. A local bool **fired lately**: the game time minus the word at +0x2C0 of the player is below 3500
   (unsigned).

**For each henchman** (index sign-extended from 16 bits):
1. Its position is at +0x64; its behaviour is 0x00574010 on it.
2. 0x004FDB50 on the behaviour with true when the henchman's +0x449 is true, else with whether the
   player's weapon (0x00575CE0) is not null.
3. A local target is 0x004FB7D0 on the behaviour. A local squared distance starts at the largest float.
   The second static is made if needed (here, inside the loop, before the target is tested).
4. When the target is not null: the squared distance becomes that from the henchman to the target
   (henchman minus target; summed x, z, y); then, when the target's alert status is 0, the target becomes
   null (the distance stays).
5. When "melee" is false: when the distance is not greater than the second static, step 6 is skipped as
   well. Otherwise the nearest attacker of the player is §27 with (the player's attacker set, the address
   of the henchman's position); when it is not null and (its squared distance from the henchman divided by
   the distance) is less than 0.25, it becomes the target and its squared distance becomes the distance.
6. When the distance is greater than the second static: the nearest attacker of the henchman is §27 with
   (0x00574060 on the henchman, the address of its position); when it is not null and (its squared
   distance divided by the distance) is less than 0.25, it becomes the target. (The source also updates
   the distance here; nothing reads it afterwards and no store is left.)
7. When the target is not null, 0x004FB760 on the behaviour with it.
8. A local bool "in a vehicle" is 0x00572880 on the henchman.
9. The new state:
   - when +0x04 of the manager is false: 4 when 0x0063ED90 (no arguments) is true or the count of step 6
     is greater than 0, else 3;
   - otherwise, when "melee" is true and "in a vehicle" is false: 0x0057CCC0 on the henchman with the
     melee target, and the state is 2;
   - otherwise, when the target is not null, or +0x08 of the manager is greater than 0 and "fired lately"
     is true: the state is 1;
   - otherwise 0.
10. When the state is 1 and the henchman's +0x448 is false: the nearer of the two defend positions is
    chosen. An index starts at −1 and a best squared distance at the largest float; for the first and then
    the second position, the squared distance to the henchman (position minus henchman; summed x, z, y) is
    tested as less than the best and, when it is, the best and the index are replaced. Then 0x004F9CD0 on
    the behaviour with (the chosen position by value, 3.0). The game writes the two iterations out and
    reads each position from a separate copy on the stack; the chosen one is read from the array.
11. 0x0057D8F0 on the henchman with the state. (The source skips this for a "none" state, which no path
    produces; no test is left.)

After the loop, 0x005E1BB0 with no argument.

## 29. 0x0051F0A0: `PathGroup`, "initialise"

Slot 13 of 0x007411C4. No arguments, no result, no exception frame.

Layout used: +0x30 the group's array of object pointers and +0x38 its signed 16-bit count (both from the
base); +0x44, +0x48 and +0x4C the begin, end and capacity end of the branch array, whose records are two
16-bit values (the index in the group, the number of alternatives); +0x54, +0x58 and +0x5C the begin, end
and capacity end of the array of path lengths, 16-bit values; +0x64 a byte, the number of versions.
0x0051EF90 on the group with an index returns the number of alternatives there; 0x0051ED80 with a version
counts the nodes of that version. A reserve is `radMemoryAlloc` (caller cleans up) with (11, the byte
count).

1. Locals: the number of branches, 0; the greatest number of alternatives, 0. When the count is not
   positive, go to step 4 with the number of versions 1.
2. First pass, an index from 0 while it is below the count (signed), the index sign-extended from 16 bits
   when the array is read: the entry is tested with the run-time checked cast from `ScriptObject` to
   `PositionObject`; when that gives null it is tested with the cast to `PathGroup`; when that is not
   null, the number of alternatives is fetched, it replaces the greatest when it is greater (signed), the
   index moves on by (the number minus 1), and the number of branches goes up by 1.
3. When there is at least one branch: the branch array is reserved for (branches times 4) bytes: the begin
   takes the block; when the block is not null the end takes it too and the capacity end takes the block
   plus the size, otherwise the end and the capacity end are null. Second pass over the group: every
   entry that the cast to `PathGroup` accepts gets a local record (the index and its number of
   alternatives as 16-bit values), which is appended by a push-back in place (when the end is below the
   capacity end, the end moves on by 4 and, when the old end was not null, the record's four bytes are
   stored there); the index moves on by (the number minus 1).
4. The number of versions is the larger of 1 and the greatest number of alternatives: the greatest is
   tested as greater than 1; when it is, it is taken, otherwise 1. Its low byte is stored at +0x64.
5. The lengths array is reserved for (versions times 2) bytes: +0x54 takes the block; when the block is
   not null, the capacity end is the block plus the size and the end is the block; otherwise both are
   null. When the number of versions is 0 the three pointers are simply set to null.
6. For a version from 0 while it is below the byte at +0x64 (read again each time and widened without
   sign): the node count from 0x0051ED80 is appended as a 16-bit value by the same kind of push-back (the
   end moves on by 2).

## 30. 0x0051F720: `FilterOutEdgeDescendents`, "the candidate passes the filter"

Slot 0 of 0x0074127C. One argument, a pointer to a candidate boundary edge; the callee removes it; returns
a bool. No exception frame. 0x40 bytes of locals: two edge copies and two temporaries, 16 bytes each, all
in separate slots.

Layout used: +0x04 a pointer to the first edge; +0x08 the number of descendants; +0x0C a pointer to the
character. A boundary edge is 16 bytes and is copied as four words. On an edge: 0x0051A620 returns the
address of its end point; 0x0051A3E0 with another edge is the equality test; 0x0051A530 with (the address
of a result, 0) makes its successor and 0x0051A590 with (the address of a result) its predecessor, each
returning the result's address.

1. The vector from the character's position to the candidate's end point is formed (end point minus
   position). Its dot product with the character's direction (+0x54), summed z, then y, then x with the
   difference as the first factor, is tested; when it is less than 0.0, return false.
2. Two local copies of the first edge: a **forward** edge and a **backward** edge. A counter is the number
   of descendants plus 1. When the counter is 0, return true.
3. Loop: the counter goes down by 1. When the forward edge equals the candidate, or the backward edge
   equals it, return false. The forward edge is replaced by its successor and the backward edge by its
   predecessor (each made in its own temporary and copied back). The loop repeats while the counter is not
   0.
4. Return true.

## 31. What to check first when building

- **Owners.** §4, §23, §26 and §27 belong in another class's source file than the list suggests (the gaze
  module, the attract-point template, the cover manager, `AIBehavior`). §1 and §20 are entered through a
  secondary table, so `this` is adjusted.
- **Statics.** §3, §7, §9, §15, §16, §17, §18, §19, §21 and §28 have guarded function statics; several
  share one guard word, and the order they are made in follows the order of the declarations in the source
  (§18 and §19 make their first static before anything else).
- **Members expanded in place.** The monitors' acknowledge, the collections' "get the characters", the
  push-backs, "ask for a temporary high priority" (§10), "there may be a new highest reaction" (§8), the
  cover manager's "clear the reservation" (§25), the small fixed-buffer string (§23) and the position
  holder built from an id (§14, §22).
- **Loops the compiler unrolled.** §24 and §27; write the plain loop.
- **Game against material.** §2: the ratchet does update its best value (see the corrected step 5). §10: the listening
  animation branch is gone. §14 and §15: the low-violence build switch is off. §19: the "priority" is
  fetched with the source getter. §22: the empty vocal member leaves nothing. §28: no "none" state test.
