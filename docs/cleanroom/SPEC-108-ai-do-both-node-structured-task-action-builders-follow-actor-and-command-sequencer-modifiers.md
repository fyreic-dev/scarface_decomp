# SPEC-108: the "do both" action node, structured-task conditions and action builders, follow-actor, and command-sequencer commands and modifiers, 24 functions

Written by a reading session (examiner), separate from the writing session, from the outside material (the
game-object layer source in the copy on the contributor's own computer). Every step was then read again in
the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for this page;
nothing here is confirmed by a match.

Earlier pages on the same families: SPEC-030, SPEC-033 to SPEC-035, SPEC-046 and SPEC-057 (§2 has two action
builders in the same shape as the ones below).

## Coverage

| Address | Size | Real owner | What | § |
| :--- | ---: | :--- | :--- | :--- |
| 0x0052B380 | 481 | `AIActionDoBoth` | slot 1: test and update the path | 2 |
| 0x0052B570 | 477 | `AIActionDoBoth` | slot 3: execute | 2 |
| 0x0052FD30 | 222 | `AITask_BumpReflex` | slot 45: wanted before execution | 3 |
| 0x0052FE20 | 317 | `AITask_BumpReflex` | slot 48: build the action | 3 |
| 0x0052AF70 | 225 | the action factory (the builder of SPEC-057 §2; not the corpse task) | do something after a random wait | 4 |
| 0x005314B0 | 355 | `AITask_RunToAssistCorpse` | slot 48: build the action | 4 |
| 0x00532130 | 287 | the base shared by `AITask_DealerAttractTony` and `AITask_DealerWarnTony` | slot 48: build the action | 5 |
| 0x00532250 | 299 | `AITask_DealerAttractTony` | slot 52: the announcement | 5 |
| 0x00532380 | 453 | `AITask_DealerWarnTony` | slot 52: the announcement | 5 |
| 0x005326B0 | 264 | `AITask_FollowActor` | slot 40: weight | 6 |
| 0x005327C0 | 554 | `AITask_FollowActor` | slot 41: execute | 6 |
| 0x00533630 | 243 | `AITask_IdleChatResponseAbstract` | slot 45: wanted before execution | 7 |
| 0x00533850 | 272 | `AITask_IdleChatResponse` | slot 48: build the action | 7 |
| 0x00533B50 | 328 | the base shared by `AITask_IdleChatInitiate` and `AITask_ProvokeAnotherPed` | slot 48: build the action | 7 |
| 0x00534140 | 283 | `AITask_MonitorCustomLoopState` | slot 44: weight | 8 |
| 0x00534ED0 | 253 | `AITask_ReactToVisibleGun` | slot 48: build the action | 9 |
| 0x00536290 | 513 | `AISimpleAnimAndDialogueReaction` (shared by three derived tasks) | slot 48: build the action | 10 |
| 0x00536FB0 | 352 | `AITask_CarjackingResponse` | slot 48: build the action | 11 |
| 0x0053C980 | 209 | `AICommands::Cmd_ExitVehicle` | slot 4: is complete | 12 |
| 0x00541A60 | 233 | `AICommandSequencer` | constructor | 13 |
| 0x005439F0 | 491 | `AICommandMods::Mod_MaintainDistanceFromObject` | slot 6: task update | 14 |
| 0x00543DC0 | 246 | `AICommandMods::Mod_VehicleCatchUpLogic` | slot 2: update | 15 |
| 0x00543F80 | 495 | `AICommandMods::Mod_CanUse50Cal` | slot 2: update | 16 |
| 0x00544170 | 1,036 | `AICommandMods::Mod_Shoot` | slot 2: update | 17 |

All 24 are written up. One is misfiled on the list: 0x0052AF70.

## 1. Shared pieces

### 1.1 Things the tasks reach

- A structured task's character is 0x0050D6B0 on the task; its `AIBehavior` is 0x0050D6C0 on the task. A
  code task (§6) has handles instead: the character at +0x20 and the behaviour at +0x24, read through
  `LookUpHandle`.
- A character's id is the word at +0x10, its alert status the `int` at +0xAC (0 dead, 2 awake, 4 attacking,
  5 suicide attacker), its position the three floats at +0x64. The player is the character whose pointer is
  at 0x00825A78.
- The behaviour's attitude module is at +0x51C of the behaviour; 0x00517A10 on it returns the attitude level,
  and "respects" below means the level is at least 2 (signed).
- **A position record made from an id**: a local of 0x14 bytes; the id is stored at +0x00 and 0 at +0x10,
  then 0x004015D0 is called on it. Where a function needs it twice it builds it twice in the same slot.
- **The fast look blend time** is the float 0x005709E0 returns (no arguments).
- **A stimulus monitor** M (a member of the task; its offset is given per task): 0x005292E0 on M with a
  number of milliseconds is "holds a stimulus not yet acknowledged that came in within that time". The
  stimulus record is at M+0x08: 0x0050C1F0 on it gives the id of its source character, 0x0050C210 on it
  gives the address of its position record, 0x0050C2A0 is "its source character still exists", and
  0x0050C430 with the address of a result gives a position record that prefers the owner's position.
  Acknowledging is a member expanded in place: the word at M+0x58 is set to 1.
- **A timer** (the expiry timer of SPEC-025): 0x00401220 is "has expired", 0x00401200 with milliseconds
  sets it.
- **A shared integer** is a 2-byte object: constructor 0x0052C240 with a starting value, copy constructor
  0x0052C260 with the address of the source, destructor 0x0052C290.

### 1.2 The vocal record

A local of 0x2C bytes: a name object at +0x00, the priority word at +0x0C, a second name object (the mix
name) at +0x10; fade-in at +0x1C, fade-out at +0x20 and extend at +0x24 (milliseconds); the handling mode at +0x28
(1 is "interrupt"). The record's destructor, expanded in place at the end of each builder, destroys the
name at +0x10 and then the name at +0x00, each with 0x006EBBD0.

Builders, each a plain function where the caller cleans up, taking (the address of the record, a text):
0x0049BB10 (high priority, static text), 0x0049BBA0 (high priority, temporary text), 0x0049BA80 (normal
priority, static text). The record's four-argument constructor is the member 0x0049B310 with (text,
priority, handling, static-or-temporary); its default constructor is 0x0041A5A0 and its out-of-line
destructor 0x0041A6E0.

A name object is made from text by the member 0x006EB7A0 with (text, 1) and assigned by the member
0x006EB9D0 with the address of the source.

### 1.3 The action factory's members used here

F is the factory, the one argument of every "build the action" slot; all are members called on F, and the
callee removes the arguments.

| Address | Arguments, in order | Makes |
| :--- | :--- | :--- |
| 0x00529590 | (first, then) | "then, if complete", two actions |
| 0x00529600 | (first, second, third) | the same with three |
| 0x005296A0 | (left, right, mode) | "do both"; mode 2 is "until the left finishes" |
| 0x00529710 | (action) | repeat for ever |
| 0x005297D0 | (means, end) | means and end, two actions |
| 0x00529840 | (address of a position record, tolerance, address of a speed request, policy) | move towards |
| 0x005299A0 | (address of a vocal record, a 0-or-1 "suppress the player interrupting" value) | start a line and do not wait |
| 0x00529BE0 | (milliseconds) | wait for an interval |
| 0x00529C70 | (target id, source id, sense number) | send a stimulus, naming the source |
| 0x00529CE0 | (sense number, range, a shared integer by value) | broadcast a stimulus at the time the shared integer holds |
| 0x00529DD0 | (address of the task's "custom effect" part, index) | run the task's custom effect |
| 0x00529EB0 | none | ask for the task to be processed again |
| 0x00529F10 | (address of a position record, blend time, action) | aim at the position while doing the action |
| 0x00529FB0 | (milliseconds, action) | time limit on the action |
| 0x00529FD0 | (address of a shared integer, address of a second one) | set the first to "now plus the second" |
| 0x0052A040 | (address of a shared integer, least, greatest) | set it to a random value |
| 0x0052A0B0 | (address of a shared integer, address of an `int`) | set it from the `int` |
| 0x0052A120 | none | leave the vehicle |
| 0x0052A250 | none | cry out in alarm and do not wait |
| 0x0052A2E0 | none | wait for ever |
| 0x0052A6F0 | (action, a condition pointer by value) | do the action only while the condition holds |
| 0x0052A840 | (a condition pointer by value) | wait for a condition |
| 0x0052ABA0 | (state name, 0) | enter a looping state for ever |
| 0x0052ACD0 | (address of a position record, tolerance) | wait until aiming at it |
| 0x0052AD90 | (address of a shared integer) | wait until the time it holds |
| 0x0052AF50 | (action) | do the action after making sure of the free-roaming mode |
| 0x0052AF70 | (least, greatest, action) | §4 |
| 0x0052B120 | (recipient id, address of a vocal record, sense number, animation name, suppress value) | say a line with a stimulus and an animation |
| 0x0052B210 | (address of a vocal record, animation name, extra wait in milliseconds, suppress value) | say a line with an animation |

**Conditions** come from plain functions (caller cleans up) whose first argument is the address that
receives a counted pointer to the new condition: 0x0052E700 (result, address of a shared integer: "game
time has reached it"), 0x0052E790 (result, a character: "no line is playing on it"), 0x0052E8D0 (result, a
character, address of a position record, tolerance: "facing it"), 0x0052E960 (result, address of a position
record, address of a second one, distance: "within that distance").

**Passing a condition by value.** When a condition goes straight into 0x0052A840, the game reserves the
argument slot first (one push of `ecx`), keeps the stack pointer in a local, and has the condition function
build its result in that slot; nothing else is done to it. SPEC-057 §2 describes the same shape.

## 2. `AIActionDoBoth`: 0x0052B380 (slot 1) and 0x0052B570 (slot 3)

Table 0x00742614. Layout used: the left child at +0x08, the right child at +0x0C, a status byte at +0x10
and the mode byte at +0x14 (0 "until either finishes", 1 "until both finish", 2 "until the left finishes").
A status is 0 "cannot complete", 1 "can complete", 2 "finished". The status byte holds both branches: the
left branch's status is the byte divided by 3 and the right branch's is the remainder, both worked out on
the sign-extended byte with signed division. Storing the left status writes (new status times 3) plus the
old remainder; storing the right writes (old quotient times 3) plus the new status.

Both functions take no arguments, return a status and have no exception frame. They are the same routine
with two differences, given at the end. In slot 1's words:

The result starts at 1.

1. **Mode 2** (tested first). The result is the left child's virtual slot 1. When it is 1 and the right
   branch's status is 1: the right child's virtual slot 1 is called, its result is stored as the right
   status, and when that result is not 1 the right child is cancelled (0x00529510 on it). Return the result.
2. **Mode 0** (tested second). The **branch update** is done for the left branch and then for the right:
   when the branch's status is 1, the child's virtual slot 1 is called, the result is stored as that
   branch's status, and when it is not 1 the child is cancelled. Then: when the left status is 2 or the
   right status is 2 the result is 2; otherwise, when both are 0, the result is 0; otherwise it stays 1.
3. **Any other mode.** The same two branch updates. Then: when both statuses are 2 the result is 2;
   otherwise, when the left is 0 or the right is 0, the result is 0; otherwise 1.

The branch update is a member of the class taking a branch number; it is expanded in place five times, and
the "pick the right or the left child" inside it has folded to a direct read each time. The two status
readers differ in instruction shape: the left status before a left update is taken with the multiply form
of a signed divide by 3, the right status before a right update with a real divide, and the final tests use
one real divide for both.

**Slot 3 (0x0052B570)** differs only in this: where slot 1 calls a child's virtual slot 1, slot 3 calls the
non-virtual 0x00529520 on the child; and a child is cancelled only when the result is 0, not whenever it
is not 1.

## 3. `AITask_BumpReflex`

Table 0x00743074. Layout used: the stimulus monitor at +0x54 (so its record is at +0x5C and its
"acknowledged" word at +0xAC) and a timer at +0xC0.

### 3.1 0x0052FD30, slot 45: wanted before execution

No arguments; returns a bool. No exception frame. The result starts false.

1. When 0x0050F040 on the task (it is in a sitting loop state) is true, return false.
2. When the monitor holds nothing new within 1500 ms, return false.
3. When the timer at +0xC0 has expired:
   1. The player's pointer and its id are read. The stimulus's source id is fetched.
   2. When the source id equals the player's id, and the behaviour's attitude is "respects", and 0x004F9AE0
      on the behaviour with 4000 is true: the stimulus is acknowledged and the function returns false from
      here (its own copy of the ending). The behaviour getter is called twice, once for the attitude and
      once for 0x004F9AE0.
   3. Otherwise the result is true. When `CharacterObject::CanShootPeds` on the player is true: the game
      set of henchmen is looked up (0x004BF5D0 on the static pointer object at 0x0082FEE8 with the word at
      0x0082FEEC); when its count (the 16-bit value at +0x38) is greater than 0, the result becomes whether
      0x00442580 on the set with this character's id returns null.
4. The stimulus is acknowledged (also when the timer had not expired). Return the result.

The material tests the opposite of a "is the player the main story character" member in step 3.3; the game
calls `CharacterObject::CanShootPeds` and enters the block when it is true.

### 3.2 0x0052FE20, slot 48: build the action

One argument F; the callee removes it. Exception frame with handler 0x007126B0, for the vocal record.

1. A vocal record is built by 0x0049BB10 from "bumped_00"; its handling is set to 1.
2. A = 0x0052B210 with (the record, "talkingState", 100, 1).
3. B = "then" of (A, 0x00529EB0).
4. A facing condition is made for 0x0052A840 in a reserved slot: 0x0052E8D0 with (the slot, this character,
   the stimulus's position record, 0.15). C = that wait.
5. D = a wait of 200 ms.
6. E = 0x00529C70 with (this character's id, the stimulus's source id, 0x17).
7. G = the three-action "then" of (C, D, E).
8. H = "do both" of (B, G, 2).
9. The result is 0x00529F10 with (the stimulus's position record, the fast look blend time, H). The record
   is destroyed and the result returned.

The blend time is fetched after H is made and before the position record is fetched a second time.

## 4. Corpse beacon

### 4.1 0x0052AF70: the action factory, do something after a random wait

Three arguments (least, greatest, action); the callee removes 12 bytes. Exception frame with handler
0x00712000, for two shared integers.

1. Two local shared integers, each constructed with 0: a **timer** first and a **random** second.
2. A = 0x0052A040 with (the random, least, greatest).
3. B = 0x00529FD0 with (the timer, the random).
4. C = a wait for the condition 0x0052E700 makes from the timer (in a reserved slot). This is the
   factory's own "wait until" member expanded in place.
5. The result is "then" of ("then" of ("then" of (A, B), C), the action argument).
6. The random is destroyed, then the timer.

### 4.2 0x005314B0: `AITask_RunToAssistCorpse`, slot 48

Table 0x00743354. One argument F; the callee removes it. Exception frame with handler 0x00712848, for one
counted condition pointer. Layout used: the target beacon pointer at +0x58; on the beacon, the corpse's
position record at +0x04 and an array of helpers with begin at +0x2C and end at +0x30.

1. A speed request is built by the plain function 0x005709A0 with (a local, ring 2, 0.8). A = 0x00529840
   with (the corpse's position record, 2.0, that request, 1). A is wrapped by 0x0052AF50.
2. A position record is made from this character's id. A local counted pointer P receives the condition
   0x0052E960 makes from (that record, the corpse's position record, 2.0).
3. The number of helpers is (end minus begin) shifted right by 2 arithmetically. When it is below 2
   (unsigned), B = 0x0052ABA0 with ("H_DS", 0); otherwise B = 0x0052A2E0.
4. C = 0x00529F10 with (the corpse's position record, the fast look blend time, B).
5. P is copied into a reserved argument slot: the slot starts null, and when P is not null its object is
   given one more reference (virtual slot 0). D = 0x0052A6F0 with (C, that copy).
6. E = 0x005297D0 with (the wrapped A, D).
7. G = §4.1 with (0, 2000, 0x0052A250's result).
8. The result is "do both" of (E, G, 2). P is released (virtual slot 1 when not null).

## 5. The dealer's announcements

Layout used: the next time the dealer is willing to announce, an `int` at +0x58; the task's "custom effect"
part at +0x54.

### 5.1 0x00532130: slot 48 of both dealer tasks

Tables 0x007435AC and 0x007436AC. One argument F; the callee removes it. Exception frame with handler
0x00712A38, for one shared integer.

1. A local shared integer S, constructed with 0.
2. A = 0x0052A0B0 with (S, the address of +0x58). B = 0x0052AD90 with S. C = "then" of (A, B).
3. D = 0x00529DD0 with (the address of +0x54, or null when `this` is null, and 0).
4. E = this task's virtual slot 52 with F.
5. G = the repeat-for-ever of the three-action "then" of (C, E, D).
6. A position record is made from the player's id. H = 0x0052ACD0 with (it, 0.15). I = "then" of (H, G).
7. The position record is made again. The result is 0x00529F10 with (it, the fast look blend time, I).
8. S is destroyed.

### 5.2 0x00532250: `AITask_DealerAttractTony`, slot 52

One argument F. Exception frame with handler 0x00712A66. 0x98 bytes of locals.

1. A local text buffer of 36 bytes is filled with a 36-byte copy of the object 0x00533390 returns (the
   name of the ordinary person-to-person line).
2. When the behaviour's attitude is "respects": 0x00535B50 (plain, caller cleans up) with the address of a
   temporary returns a text; a null result is replaced by the empty text at 0x0072FC64; the text is copied
   into the buffer by a string copy expanded in place.
3. A second 36-byte buffer receives the text that 0x00492520 (plain, caller cleans up) returns for (this
   character, 1, "AttractTonyAnim"), with the same null replacement and the same copy in place.
4. A vocal record is built by 0x0049BBA0 from the first buffer.
5. The result is 0x0052B210 with (the record, the second buffer, 0, 0). The record is destroyed.

### 5.3 0x00532380: `AITask_DealerWarnTony`, slot 52

One argument F. Exception frame with handler 0x00712A96. 0x80 bytes of locals.

1. A local shared integer S, constructed with 0. A temporary shared integer T, constructed with 1000.
   A = 0x00529FD0 with (S, T). T is destroyed at once.
2. A copy of S is constructed in a reserved argument slot. B = 0x00529CE0 with (0x21, 20.0, that copy).
3. A 36-byte text buffer receives "harassed_00" by a copy in place. When the attitude is "respects", the
   text 0x00534900 returns (no arguments; null replaced by the empty text) is copied over it.
4. A vocal record is built by 0x0049BBA0 from the buffer; its handling is set to 1.
5. A second buffer receives the text 0x00492520 returns for (this character, 1,
   "RefuseToDealWithTonyAnim"), as in §5.2.
6. C = 0x0052B210 with (the record, the second buffer, 0, 0).
7. The result is the three-action "then" of (A, B, C). The record and then S are destroyed.

## 6. `AITask_FollowActor`

Table 0x007437AC. Members: +0x4C the target's handle (also used as its id), +0x50 the distance to keep
(float), +0x54 the speed (float), +0x58 "aim at the target", +0x59 "running", +0x5A "in range".

### 6.1 0x005326B0, slot 40: weight

No arguments; returns an `int`. Exception frame with handler 0x00712ACD, only for the function static.

1. A function static `int` at 0x00824A40 (guard bit 0x1 of 0x00824A44): the C library's text-to-integer
   function applied to the result of 0x00491F50 with "gAITW_FollowActor".
2. The target is `LookUpHandle` of +0x4C. When it is null, return 0.
3. When +0x58 is true, return the static.
4. The squared distance from the target to the character (`LookUpHandle` of +0x20): the differences are
   the character's position minus the target's; the squares are summed z, then y, then x.
5. When 0x0050D660 on the task (it is active) is true and +0x5A is false, the limit is +0x50; otherwise it
   is +0x50 plus 1.0 (the float at 0x00743788).
6. When the squared distance is greater than the limit squared, return the static; otherwise 0.

### 6.2 0x005327C0, slot 41: execute

No arguments, no exception frame. 0x50 bytes of locals.

1. The character, the behaviour and the target are read with three `LookUpHandle` calls (+0x20, +0x24,
   +0x4C); their arguments are removed later, together with the cast's.
2. The distance is the length of (the character's position minus the target's), the squares summed z, y, x.
3. Two local flags: **standing still**, true; **should walk**, false.
4. The target is converted with the run-time checked cast from `GameObject` to `CharacterObject`. When
   that succeeds and the pointer at +0x1AC of the target is not null: the locomotion ring is 0x0040AA00 on
   the object at +0x178 of that pointer. When the ring is 1 or 0, "should walk" becomes true if (+0x50
   plus 3.0) is greater than the distance. When the ring is not 0, "standing still" becomes false.
5. When "should walk" is false, +0x59 is set to true.
6. **Whether to stop.**
   - Standing still, and +0x5A true: stop when (+0x50 plus 1.0) is greater than the distance.
   - Standing still, and +0x5A false: stop when the distance is less than +0x50.
   - Not standing still: stop when (+0x50 minus 1.0) is greater than the distance.
7. **Stopping:** +0x5A becomes true, +0x59 false, and `AIBehavior::Stop` is called with (true, 0).
8. **Not stopping:** when 0x004F9BB0 on the behaviour (a move is being processed) is true, the rest of
   this step is skipped and the function goes on to step 9.
   Otherwise +0x5A becomes false and a move-options record is built by 0x004FA510. Its speed request (the
   first two words) comes from 0x00570980 on a temporary with (1, 0, +0x54) when +0x59 is true, and
   otherwise from the plain function 0x005709A0 with (a temporary, ring 1, 1.0). Its tolerance (+0x08) is
   the smaller of (+0x50 minus 1.0) and 2.0: the first is tested as less than 2.0; when it is, the first
   is taken, otherwise 2.0. Its byte at +0x15 is set to true. 0x00501A30 on the behaviour with (the
   address of the target's position, the record).
9. When +0x58 is true: a position record is made from the word at +0x4C. 0x004FB550 on the behaviour with
   (the record, 1). A look request is built by the plain function 0x00571310 with (a local, the record,
   the fast look blend time), and 0x0051EB30 is called on the character's member at +0x26C with (4, that
   request). The look request is built in the stack slot the move-options record of step 8 used; the
   position record has a slot of its own.

The material finds the target by id and converts it; the game reads it straight through `LookUpHandle`.

## 7. Idle conversation

Layout used: the response tasks' stimulus monitor at +0x58 (record at +0x60, "acknowledged" word at +0xB0);
the initiating tasks' target id at +0x58.

### 7.1 0x00533630, slot 45 of `AITask_IdleChatResponseAbstract` (tables 0x00743B9C, 0x00741B5C)

No arguments; returns a bool. Exception frame with handler 0x00712BED, only for the function static.

1. Return false when the character's alert status is greater than 2.
2. Return false unless the monitor holds something new within 1500 ms, the plain function 0x00401410 with
   the stimulus's source id is true, and the source character still exists (tested in that order).
3. Three calls whose results are not used are left from a log line: the behaviour getter, 0x00673C00 on
   the stimulus record, and the behaviour getter again.
4. A function static float at 0x00824AF4 (guard bit 0x1 of 0x00824AF8): 0x00492110 with
   ("gAIIdleChatResponsePercentageChance", 0).
5. A random float (0x004C10F0) is drawn. When it is less than the static, the result is true (and the
   behaviour getter is called once more, unused).
6. This task's virtual slot 52 with 1. The stimulus is acknowledged. Return the result.

### 7.2 0x00533850, slot 48 of `AITask_IdleChatResponse`

One argument F. Exception frame with handler 0x00712C30, for the vocal record.

1. T = the stimulus's source id. The line's name is 0x005334A0 on the task with (0x005333D0 on the task
   with T). A vocal record is built from it by 0x0049BA80.
2. A = 0x0052B120 with (T, the record, 0x18, "talkingState", 0).
3. B = a wait of 1500 ms. C = 0x00533730 on the task with (F, T). D = "do both" of (B, C, 2).
4. E = "then" of (A, D).
5. A position record is made from T. G = 0x00529F10 with (it, the fast look blend time, E).
6. The result is 0x00529FB0 with (15000, G). The record is destroyed.

### 7.3 0x00533B50, slot 48 shared by `AITask_IdleChatInitiate` and `AITask_ProvokeAnotherPed`

One argument F. Exception frame with handler 0x00712C58.

1. T = the word at +0x58. A vocal record is built by its default constructor.
2. A temporary name is made (0x006EB7A0) from (this task's virtual slot 59, 1) and assigned to the record's
   first name; the temporary is destroyed.
3. The record's word at +0x0C is set to 0 and its handling to 1.
4. A = 0x0052B120 with (T, the record, this task's slot 60, this task's slot 61, 0). Slot 61 is called
   before slot 60.
5. B = a wait of (this task's slot 62) ms. C = 0x00533730 on the task with (F, T). D = "do both" of
   (B, C, 2). E = "then" of (A, D).
6. As §7.2 steps 5 and 6: aim at T while doing E, under a 15000 ms time limit.

## 8. 0x00534140: `AITask_MonitorCustomLoopState`, slot 44, weight

Table 0x00743CB4. No arguments; returns an `int`. Exception frame with handler 0x00712D0D, only for the
function static. Layout used: the tree action at +0x58, the activity template pointer at +0x180, a timer at
+0x184.

1. When the timer has not expired, return 0.
2. When +0x180 is null and bit 0x01 of the character's byte at +0x423 is clear: +0x180 becomes 0x00518F90
   on the attract-point manager (`GetInstance`, 0x00518E30) with the character's id.
3. A function static `int` at 0x00824B10 (guard bit 0x1 of 0x00824B14): 0x004920B0 with
   ("gAITW_MonitorCustomLoop", 0).
4. The result starts at 0. When +0x180 is not null: when +0x58 is null the result is the static;
   otherwise, when 0x004F7C30 on the task returns 1 the result is the static, and when it does not the
   timer is set to 2000 ms.
5. When the result is greater than 0 and 0x004F7B80 on the task is true, return what 0x004F7BA0 on the
   task returns. Otherwise return the result.

## 9. 0x00534ED0: `AITask_ReactToVisibleGun`, slot 48

Table 0x0074428C. One argument F. Exception frame with handler 0x00712EB0. The stimulus record is at
+0x60.

1. W = the plain function 0x00511610 with (1000, 0.5).
2. A vocal record is built by 0x0049BBA0 from "gunvisible_00" (the material fetches the text through a
   member; the game has the literal); its handling is set to 1. A = 0x005299A0 with (the record, 0).
3. B = 0x00529C70 with (this character's id, the stimulus's source id, 0x1D).
4. C = the three-action "then" of (A, a wait of W ms, B). The wait is made after B.
5. A local position record is filled by 0x0050C430 on the stimulus record.
6. The result is 0x00529F10 with (that record, the fast look blend time, C). The vocal record is destroyed.

## 10. 0x00536290: `AISimpleAnimAndDialogueReaction`, slot 48

Tables 0x0074454C, 0x0074464C, 0x00744744, 0x0074483C. One argument F. Exception frame with handler
0x00713125. The stimulus record is at +0x5C.

1. T = the stimulus's source id.
2. A function static float at 0x00824BD8 (guard bit 0x1 of 0x00824BDC): 1.0 minus the cosine of
   (0x004920E0 with ("gNPCConversationToleranceAngle", 0), times 0.0174533). The cosine is the `fcos`
   instruction in place.
3. A position record is made from T. A = 0x0052ACD0 with (it, the static).
4. When this task's virtual slot 59 is true: A becomes "then" of (A, a wait for the condition 0x0052E790
   makes from the player).
5. X = this task's virtual slot 52 with F. When X is not null, A becomes "then" of (A, X).
6. A vocal record is built by 0x0049BBA0 from the text buffer at 0x00824B9C (a static of the class); its
   handling is set to 1.
7. The record's mix name is assigned from a temporary name made from (slot 54, 1). Its fade-in, fade-out
   and extend take slots 55, 56 and 57, called in that order.
8. B = 0x0052B210 with (the record, "talkingState", 1990, 1 when slot 60 returns true and 0 when not).
9. C = "then" of (A, B). The position record is made from T again. The result is 0x00529F10 with (it, the
   fast look blend time, C). The record is destroyed.

Stack slots: the temporary name of step 7 is built where the position record of step 3 was; the position
record of step 9 is a second local in a slot of its own, just above it.

## 11. 0x00536FB0: `AITask_CarjackingResponse`, slot 48

Table 0x00744A4C. One argument F. Exception frame with handler 0x00713220. "The effect part" is the
address of +0x54, or null when `this` is null.

1. **When the player's weapon (0x00575CE0 on the player) is not null:** the result is "then" of
   (0x00529DD0 with (the effect part, 1), 0x0052A120). No vocal record exists on this path and the
   function returns from its own ending.
2. **Otherwise, when the attitude is "respects":** a vocal record is constructed by 0x0049B310 with (the
   text 0x00576E10 on this character returns, 1, 1, 1). A = 0x005299A0 with (the record, 1). The result is
   the three-action "then" of (A, 0x00529DD0 with (the effect part, 1), 0x0052A120).
3. **Otherwise:** a second vocal record, in its own stack slot, is constructed with ("carjackfail_00", 1,
   1, 0). A = 0x005299A0 with (it, 0). The result is "then" of (A, 0x00529DD0 with (the effect part, 0)).
4. Paths 2 and 3 share the ending, which destroys whichever record was built with 0x0041A6E0.

## 12. 0x0053C980: `AICommands::Cmd_ExitVehicle`, slot 4, is complete

Table 0x0074510C. Two arguments (the sequencer, the character); the callee removes 8 bytes. Returns a
bool. No exception frame. The "who should leave" value is at +0x08: 6 the driver, 0 seat 0, 7 the
passengers, 8 everyone, anything else a seat number.

1. The vehicle is 0x005755D0 on the character. When it is null, return true. Its active object is
   0x00636650 on it.
2. When the value is 6 or 0 (tested in that order): return whether the character's vehicle, fetched again,
   is null.
3. When it is 7: for seats 1 to 5, the occupant is 0x00637370 on the active object with the seat; when an
   occupant is not null and its vehicle is not null, return false. After the loop return true.
4. When it is 8: the same loop for seats 0 to 5.
5. Otherwise: the occupant of that seat; when it is null return true, else return whether its vehicle is
   null.

## 13. 0x00541A60: `AICommandSequencer`'s constructor

Two arguments (name, allocator); the callee removes 8 bytes; returns `this`. No exception frame. Table
0x007452DC. The object is 0x5D0 bytes (the allocation near 0x00544868).

1. `ScriptObject::ScriptObject` with the two arguments; then the table.
2. Stores, in this order: the character handle +0x20 = 0; +0x5B4, +0x5B8 and +0x5BC = 0; the bytes +0x5C0
   and +0x5C3 = 0; +0x5C4 = −1; +0x5C5 to +0x5CE = 0, one by one; +0x5CF = 1. The bytes +0x5C1 and +0x5C2
   are not written.
3. Six blocks are zeroed, each with its own fill: 0x78 words at +0x64; 0x3C words at +0x244; 0x28 words at
   +0x334; the four words at +0x414, stored one by one; 0x3C words at +0x424; 0x28 words at +0x514.
4. The bytes +0x24 and +0x3D4 (the first character of the two 64-character names) are set to 0.

## 14. 0x005439F0: `Mod_MaintainDistanceFromObject`, slot 6, task update

Table 0x00745678. Three arguments (the sequencer, the character, the task); the callee removes 12 bytes;
always returns true. No exception frame. Members: +0x08 the object's id (−1 means "the target to engage"),
+0x0C the least distance, +0x10 the greatest.

1. The behaviour is 0x00574010 on the character.
2. The object: when the id is −1, 0x004FB7D0 on the behaviour; otherwise 0x00443A30 with (the id, 0)
   converted with the run-time checked cast from `ScriptObject` to `GameObject`. When it is null, return.
3. The flat squared distance: the object's position minus the character's, x and z only, summed z then x.
4. **When it is less than the least distance squared:**
   1. A local **wanted distance**: the smaller of (least plus 2.0) and ((greatest plus least) times 0.5).
      The first is tested as less than the second; when it is, the first is taken, otherwise the second.
   2. A move-options record (0x004FA510) whose speed request comes from 0x00570980 with (1, 0, 1.0).
   3. A local record of four words (0x10 bytes): the wanted distance; the smaller of the wanted distance
      and 20.0 (the wanted distance tested as less than 20.0, taken when it is); 100.0; a byte 0.
   4. Directly above it, a separate local of 0x14 bytes laid out like the position record of §1.1 with
      the position filled in: a word 0, then a copy of the object's position (three floats at +0x04),
      then a word 0 at +0x10.
   5. 0x004FB120 on the behaviour with (the address of that 0x14-byte local, the options record, the
      four-word record). The 100.0, the byte and the two zero words are stored after the three
      addresses have been pushed.
5. **Otherwise, when it is greater than the greatest distance squared:**
   1. The wanted distance is the larger of (greatest minus 2.0) and ((least plus greatest) times 0.5): the
      first is tested as less than the second; when it is, the second is taken, otherwise the first.
   2. A move-options record whose tolerance (+0x08) is the wanted distance and whose speed request is as
      above; the tolerance is stored before the speed request is built. 0x00501A30 on the behaviour with (the address of the object's position, the record).

The wanted distance lives in the stack slot of the third argument.

## 15. 0x00543DC0: `Mod_VehicleCatchUpLogic`, slot 2, update

Table 0x007457E0. Two arguments; the callee removes 8 bytes; always returns true. No exception frame.
Members: +0x08 least speed, +0x0C greatest speed, +0x10 least distance, +0x14 greatest distance.

1. The vehicle is 0x005755D0 on the character; nothing more when it is null or its vehicle AI (the
   pointer at +0xCC) is null.
2. A local copy of the player's position. The distance is the length of (that copy minus the vehicle's
   position), the squares summed z, y, x.
3. The wanted speed: when the distance is greater than +0x14, +0x08; otherwise, when it is less than
   +0x10, +0x0C; otherwise (1.0 minus ((distance minus +0x10) divided by (+0x14 minus +0x10))) times
   (+0x0C minus +0x08), plus +0x08.
4. It is multiplied by the smaller of the float at 0x007C8BE0 and 1.0: that float is tested as less than
   1.0; when it is, it is the multiplier, otherwise 1.0 is, and the game really multiplies by the 1.0.
5. The product is stored at +0x28 of the vehicle AI (a setter expanded in place).

## 16. 0x00543F80: `Mod_CanUse50Cal`, slot 2, update

Table 0x007454C8. Two arguments (the sequencer, the character); the callee removes 8 bytes; always returns
true. No exception frame. "Allowed" below is the behaviour's byte at +0x541.

1. The behaviour is 0x00574010 on the character. The current command is 0x00541550 on the sequencer.
   Nothing more unless its type (the word at +0x04) is 6.
2. The actor is 0x00443A30 with (the command's word at +0x08, 0), converted with the checked cast from
   `ScriptObject` to `GameObject`. The distance D is the command's float at +0x10.
3. Nothing more when 0x005729B0 on the character (it is on a mounted gun) is true.
4. When the actor is not null and 0x004FF3D0 on the behaviour with (the address of the actor's position,
   D) is false, "allowed" is set to false.
5. The mounted gun G is the plain function 0x0060FBC0 with (the address of the actor's position, D minus
   2.0). The actor is not tested for null here. Nothing more when G is null, when G's byte at +0x160 is
   false, when 0x00575460 on G (its owner) is not null, or when 0x0060E7F0 on G (the character trying to
   mount it) is neither null nor this character.
6. A local copy of G's position. A local difference vector is (that copy minus the character's position),
   and its squared length (`math::Vector::MagnitudeSqr`) is kept in the stack slot of the second argument,
   which held D until now. G itself is kept in the slot of the first argument.
7. When 0x004FE480 on the behaviour (it has an engage target) is true: the set of attackers is
   `LookUpHandle` of the handle at +0xE4 of the object 0x004FE4A0 returns. When that set is not null, for
   each member (count: the 16-bit value at +0x38; array: the pointer at +0x30): skip this character; skip
   a member whose behaviour is not null and either has "allowed" false or is itself on a mounted gun; for
   the others, the difference vector is reused for (the gun copy minus the member's position), and when its
   squared length is less than the kept one, the function returns at once. The loop index is a 16-bit
   value, sign-extended for the array read, and the count is read from the set again on every pass.
8. "Allowed" is set to true and 0x004FDA10 on the behaviour is called with G.

## 17. 0x00544170: `Mod_Shoot`, slot 2, update

Table 0x00745708. Two arguments (the sequencer, the character); the callee removes 8 bytes; always returns
true. No exception frame. Members: +0x0C "shoot", +0x0D "attack any attacking enemy". B is the behaviour
(0x00574010 on the character). "Set both" below means 0x004FB760 on B (the target to engage) and then
0x004FF480 on B (the engage target), each with the same character.

**When "shoot" is false:** set both to null, and return.

1. T = 0x004FB7D0 on B. R = 0x004FAC30 on B. K = 0x004FACB0 on B with R. A local **responder** starts null.
2. When K is 4 or 5: the responder is 0x00443A30 with (0x004FAE30 on B with R, and 0), converted with the
   checked cast from `ScriptObject` to `CharacterObject`; then 0x004FAEC0 on B with R.
3. **When the character is on a mounted gun (0x005729B0):**
   1. G = the character's weapon (0x00575CE0); the gun's position is +0x64 of the weapon fetched a second
      time. T is fetched again.
   2. The target is acceptable when T is not null, T's alert status is not 0, and 0x0060E2F0 on G with the
      address of T's position is true — unless all four of these hold: B has an engage target; the object
      0x004FE4A0 returns is T; 0x004FA2A0 on B is greater than 5000; and 0x004FECD0 on B with T is less
      than −5000 (both signed).
   3. When it is not acceptable: a local **best** starts null. The set of all characters is the pointer at
      +0x40 of the object whose pointer is at 0x00822AF8 (count at +0x38, 16 bits; array at +0x30). For
      each member in order: skip the character itself, T, and anyone whose alert status is 0; skip anyone
      for whom 0x004FF030 on B is false; for the first one left for whom 0x0060E2F0 on G with the address
      of its position is true, the loop ends: the difference (gun position minus its position, by the
      subtract member 0x004012A0) has its squared length compared with the largest float (0x00732B88),
      and when it is less, best is that member. Then 0x004FB760 on B with best. The count is read once
      before the loop and kept in a local; the index is sign-extended from 16 bits for the array read.
      (Step 4.4's loop has the same two properties.)
   4. 0x004FF480 on B with (0x004FB7D0 on B).
4. **Otherwise:**
   1. When T is null: when the responder is not null and its alert status is greater than 0, set both to
      the responder.
   2. When T is not null and the responder is null or is T: when T's alert status is greater than 0,
      0x004FF480 with T alone; otherwise set both to null.
   3. When T is not null and the responder is someone else: the new target is the responder when T's alert
      status is 0, or when 0x004FECD0 with T is less than −4000 and 0x004FECD0 with the responder is at
      least 0; otherwise it is T. Set both to it.
   4. When +0x0D is true and 0x004FB7D0 on B is null: locals **closest**, the largest float, and
      **chosen**, null. For each member of the set of all characters: skip the character itself; skip a
      member whose alert status is neither 4 nor 5 or for whom 0x004FF030 on B is false. The squared
      distance is taken from (the member's position minus the character's), summed z, y, x. A function
      static float at 0x00824D24 (guard bit 0x1 of 0x00824D28, tested inside the loop after the distance
      is worked out) is stored as the constant 2500.0. When the distance is less than the static and less
      than closest, closest and chosen are updated. After the loop, when chosen is not null, set both to
      it.
5. **Afterwards**, when 0x004FB7D0 on B is null and the character's word at +0xB0 is 1: the targeting
   object is 0x006112E0; when it has a locked target (0x00610E00), its target is 0x005724F0 on it. When
   that is not null:
   - when the checked cast from `GameSimObject` to `CharacterObject` succeeds: set both to it when its
     alert status is greater than 0 (the cast's result is only tested; the alert status and both calls use
     the uncast pointer);
   - otherwise, when the plain function 0x005143A0 with it is false: 0x004FF6C0 on B with (it, 0, 1).

In step 3.3 the material keeps a running least distance; because the loop ends at the first possible
target, the game compares against the largest-float constant directly.

## 18. What to check first when building

- §2: the two slots are one routine written twice in the source, with a small member expanded five times
  in each; the division shapes differ between the left and right readers.
- §3 to §11: each builder creates its actions in the order given; that order, and the reserved-slot shape
  for a condition passed by value, decide the bytes. Shared integers are 2 bytes each.
- §4.1 belongs in the action factory's file.
- §5.1 and §7.3 are members of base classes shared by two tasks each; §10 by four.
- §13: the byte members at +0x5C1 and +0x5C2 have no initialiser.
- §14: the minimum and maximum shapes are spelled out; the wanted distance reuses an argument slot.
- §17: one function static with a guard, tested inside the loop.
