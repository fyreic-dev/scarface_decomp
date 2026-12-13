# SPEC-110: the player's state objects (action, dance, head tracking, camera, rage, sniper), the animation loader, and three character types

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer (the game-object layer source: the character folder's action-state,
auxiliary-state, camera-state, rage-state, sniper-state, animation-loader and character-types files, and the
AI condition factory's header). Every step was then read again in the PC 1.00.2 game at the addresses given
and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

## The functions

| § | Address | Size | Real owner | What |
| :--- | :--- | ---: | :--- | :--- |
| 1.1 | 0x0056D3C0 | 528 | `ActionState` | virtual slot 8: update before the simulation |
| 1.2 | 0x0056C420 | 454 | `WallCover` (listed under `ActionState`) | start wall cover |
| 2 | 0x0056DAD0 | 245 | `AnimationLoaderObject` | virtual slot 4: apply changes |
| 3 | 0x0056E130 | 320 | `DanceState` | virtual slot 8: update before the simulation |
| 4 | 0x0056E9A0 | 373 | `PlayerHeadTracking` | look at the best target when the gun is out |
| 5.1 | 0x0056F020 | 348 | `CameraState` | work out the camera state |
| 5.2 | 0x0056F290 | 284 | `CameraState` | virtual slot 8: update before the simulation |
| 6.1 | 0x0052E550 | 211 | the AI condition factory (listed under `CriminalDealDefcon`) | make an interval-timer condition |
| 6.2 | 0x0052EA90 | 206 | the AI condition factory (listed under `CriminalDealDefcon`) | make a per-frame-cache condition |
| 6.3 | 0x0057DA80 | 602 | `CriminalDealDefcon` | constructor |
| 6.4 | 0x0057D1C0 | 299 | `CriminalDealDefcon` | virtual slot 0: update |
| 7 | 0x0057C6F0 | 264 | `GangMember` | constructor |
| 8 | 0x0057CCD0 | 800 | `DWHenchman` | start the command sequence for a state |
| 9.1 | 0x00586190 | 281 | `RageState` | constructor |
| 9.2 | 0x00586A60 | 177 | `RageState` | start rage mode |
| 9.3 | 0x00586BF0 | 732 | `RageState` | virtual slot 8: update before the simulation |
| 10 | 0x0058AF10 | 220 | `SniperState` | constructor |

All 17 are written. None was already in a spec page; all are in the material.

## 0. Things these functions use

- **The player** is the `CharacterObject` whose pointer is at 0x00825A78. Its id is at +0x10, its direction
  at +0x54, its position at +0x64, its alert status at +0xAC (0 is dead, 2 awake, 3 cautious, 4 attacking).
- **The player's intention record** starts at +0x1B0 of the character. Its button states are 16-bit words:
  0 up, 1 pressed, 2 held, 3 released. The ones read here, as offsets from the character:

| Character offset | Intention offset | Button |
| :--- | :--- | :--- |
| +0x1CC | +0x1C | taunt |
| +0x1DC | +0x2C | rage |
| +0x1E6 | +0x36 | dance |
| +0x1E8 | +0x38 | dance move |
| +0x1EA | +0x3A | wall cover |
| +0x1EC | +0x3C | sprint |

  Bit 0x04 of the intention's byte at +0xB9 is "gun up".
- **Game time**: the unsigned word at +0x2C of the object whose pointer is at 0x0080AC04. A flow-time record
  has its unsigned milliseconds at +0x04.
- **Character members** (all thiscall on the character, no arguments unless shown):

| Address | Gives |
| :--- | :--- |
| 0x00572C30 | bool: dead |
| 0x00572880 | bool: in a vehicle |
| 0x00572E30 | bool: swimming |
| 0x005729B0 | bool: on a mounted gun |
| `CharacterObject::IsSniping` | bool |
| 0x00572CA0, 0x00572CB0 | bool: fire request, alternate fire request |
| 0x0057A770 | bool: asking for a target lock |
| 0x0057A870 | bool: a target is locked |
| 0x0057A8B0 | bool: aiming by hand |
| 0x00572A70 | bool: holds a melee weapon |
| 0x005731B0 | bool: gun is up |
| 0x005778D0 | bool: has an engage target |
| 0x00574590 | bool: has a gun out |
| 0x00575670 (one weapon-type number) | bool: that weapon type is equipped |
| 0x00575CE0 | the weapon, or null |
| `CharacterObject::GetAnimationPriority` | `int` |
| `CharacterObject::PlayAnimation` (name address, priority, 0) | an `int` request id |
| 0x00577040 (status, 0) | sets the alert status |
| 0x00572750 (one `int`) | switches to that weapon slot |

- **The animation priority limit** is the `int` at 0x007CF5B0 (20); the "nothing playing" priority is the
  `int` at 0x007CF5B8 (100).
- **A name made once from text**: a function static name object with a guard bit. On first use it is built
  by 0x00668440 (thiscall on the static, with the text), or, where a step says "from an identifier", by
  0x006ECD80 on the static with the result of 0x006683B0 (text; caller cleans up); then a destructor stub
  is registered with `atexit`.
- **A static script-object pointer** is two words in the data; the object is fetched by 0x004BF5D0, called
  on the first word's address with the second word as its argument.
- **A counted pointer** (used in §6): one pointer to an object whose virtual slot 0 adds a reference and
  slot 1 (+0x04) releases one. Copying one stores null, then, when the source is not null, adds a reference,
  releases whatever the destination holds if that is not null, and stores the source. Destroying one
  releases it when it is not null.
- `Con` script call with an object: 0x00492520 (object, argument count, text…), caller cleans up. Without
  an object: 0x00491BF0 (argument count, text…). An integer console variable is 0x004920B0 (name, 0); a
  float one is 0x004920E0 (name, 0), result on the floating-point stack.

## 1. `ActionState` and the wall cover start

**Layout used (`ActionState`, table 0x00747504):** +0x30 `int` state (0 none, 1 wall cover, 2 taunt, 3 taunt
without an animation); +0x34 unsigned, game time of the last wall-cover press; +0x38 unsigned, taunt time
in milliseconds; +0x3C bool "firing is allowed during the taunt"; +0x3D bool "is firing during the taunt".
`WallCover`'s layout is in [LAYOUT-WallCover](LAYOUT-WallCover.md).

Members called: 0x0056C6E0 (no arguments) returns the wall-cover object or null; 0x0056C130 on it is "wall
cover is available"; 0x0056B940 is "is using a wall-cover weapon"; 0x0056C5F0 begins to end the cover;
0x0056BC00 on the action state with (legality, intention address, character) is "the taunt button was
pressed". "Check for a taunt" is a member expanded in place every time: when the taunt button word is 1,
call 0x0056BC00.

### 1.1 0x0056D3C0: update before the simulation (slot 8)

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. When the player is null, or dead (0x00572C30), return.
2. A local bool **swimming** from 0x00572E30; then 0x00572880 is called. When the player is in a vehicle or
   swimming: when swimming is true, check for a taunt with legality 2; then the state becomes 0; return.
3. A jump on the state through a table of four entries (states 2 and 3 share one entry); a state above 3
   returns.

**State 0.**
1. A local bool **available**, false. The wall-cover object is fetched; when it is not null and 0x0056C130
   on it is true, available becomes true.
2. The game time is read.
3. When available: when the wall-cover button word is 1, +0x34 takes the game time. Then, when (+0x34 plus
   250) is greater than the game time (unsigned) and the button word is 3: when the wall-cover object is
   not null, the state becomes 1 and §1.2 is called on it; either way the function returns here.
4. In every other case: check for a taunt with legality 0.

**State 1.** The wall-cover object is fetched; when it is null, return. Then three tests in order:
- when its stage (+0x30) is 0, the state becomes 0;
- when the wall-cover button word is 1, the state becomes 0 and 0x0056C5F0 is called on it;
- when 0x0056B940 on it is false, the state becomes 0 and 0x0056C5F0 is called on it.

**States 2 and 3.**
1. The flow-time milliseconds are added to +0x38.
2. When +0x3D is false and +0x38 is greater than or equal to a function static (unsigned): +0x3C becomes
   true; and when the player has a fire request or (tested second) an alternate fire request: +0x3D becomes
   true; 0x00574990 on the player with 0; the state becomes 3; and when the player's pointer at +0x1AC is
   not null and that object's pointer at +0x178 is not null, 0x0040B250 on the latter.
3. When the state is now 3: when +0x38 is greater than a second static, the state becomes 0. Otherwise
   (state 2): when +0x38 is greater than the second static and the player's animation priority is at least
   the "nothing playing" priority (signed), the state becomes 0.

The two statics are unsigned words without guards: 0x008258F0 (starts at 0, never written) and 0x007CF298
(1700 in the data).

### 1.2 0x0056C420: `WallCover`, start wall cover

No arguments. Exception frame with handler 0x0071407D, for the static name.

1. A local **normal**, a copy of the centre record's normal (+0x7C). The stage (+0x30) becomes 1. The
   normal's y is set to 0 and it is normalised with `math::Vector::NormalizeSafe`.
2. A local **position**, a copy of the centre record's hit point (+0x70); its y is replaced by the player's
   y (the character at +0xD4). Then normal times 0.5 is added to it. In the game the y term is worked out as
   (normal's y times 0.5) plus the player's y, without going through the copied y.
3. The class's retarget member, expanded in place: 0x00571640 (no arguments) returns an object; the
   position is stored at its +0x1CC and the normal at its +0x1C0.
4. A name made once from the identifier of "EnteringWallCover" (static at 0x008258CC, guard bit 0x1 of
   0x008258D0, stub 0x0072D420) is played on the player with the animation priority limit.
5. The camera-blend request, expanded in place: when 0x00564F80 (no arguments) is not null, 0x005632B0 on
   it.
6. +0xA8 takes the normal; +0xB4 takes the player's position.
7. The left and right shoulder records' "it hit" bools (+0x50, +0x6C) become true, and "first hit" (+0xE7)
   becomes true.
8. 0x00491BF0 with (1, "WallCoverStartedCallback").

The normal and the position are two separate locals.

## 2. 0x0056DAD0: `AnimationLoaderObject`, apply changes (slot 4)

One argument, a bool; the callee removes it. No exception frame.

**Layout used (table 0x007476CC):** +0x20 a 16-bit resource-list id; +0x24 a byte "loaded". The class's
static list of loaders is an object whose pointer is at 0x0082591C: +0x04 is its end pointer and +0x08 its
capacity end.

1. `ScriptObject`'s slot 4 (0x004444D0) with the argument.
2. An inventory id from 0x004F1D90 on the object whose pointer is at 0x00822C18. 0x0047E700 with the id
   looks the inventory up; when it gives null, 0x0047F040 with (the id, "Resource", 128) creates it.
3. A priority from 0x004B4400 (no arguments). A resource list is made by 0x0047FCE0 with (the text pointer
   stored at 0x007CF2A8, "Scripted Event Inventory"; the text pointer stored at 0x007CF2AC, "Script Event
   Heap"; the priority). Its result is the list id.
4. 0x0047F3C0 with (the list id, the function 0x0056DA30, null) sets the load-complete callback. The low 16
   bits of the list id are stored at +0x20.
5. `this` is appended to the static list, in place: when the end pointer is below the capacity end, the end
   moves up by one pointer, and when the old end was not null `this` is stored there. Nothing happens when
   the list is full.
6. A counter from 0. Repeatedly: the text "resource%d" is printed with the counter into the shared buffer
   at 0x007FCDC8 (the C library's formatted print, import 0x0072F200); 0x00444310 on `this` with (the
   buffer, 0) reads that attribute; when the result is null or an empty text the loop ends; otherwise
   0x0047FD90 with (the list id, the text) and the counter goes up.
7. +0x24 becomes 0. 0x004801D0 with the list id starts the load.

Every plain call here leaves its arguments for the caller, and the game removes them in batches.

## 3. 0x0056E130: `DanceState`, update before the simulation (slot 8)

One argument (not used); the callee removes it. Exception frame with handler 0x007141AA, for the two static
names.

**Layout used (table 0x0074777C):** +0x30 bool "is inside a dance volume"; +0x31 bool "is dancing".

1. When the player is null, return.
2. A local bool **dancing** is true when all three hold: +0x30 is true, the dance button word is 2, and the
   player's weapon is null.
3. When dancing is true and +0x31 is false: a name made once from "Dance" (static at 0x008259B0, guard bit
   0x1 of 0x008259B4, stub 0x0072D480); 0x00572140 on the player with (the name's address, 2); when that
   returns false, dancing becomes false.
4. When dancing is false and +0x31 is true: 0x00572150 on the player (no arguments); when that returns
   false, dancing becomes true.
5. +0x31 takes dancing.
6. When dancing, and the dance-move button word is 1 or 2: a name made once from "DANCE" (static at
   0x008259AC, guard bit 0x2 of the same word, stub 0x0072D470) is played on the player with the animation
   priority limit.

## 4. 0x0056E9A0: `PlayerHeadTracking`, look at the best target when the gun is out

One argument, the intention's address; the callee removes it. Returns a bool. No exception frame. 0x68
bytes of locals.

**Layout used:** +0x30 the id of the last target; +0x34 the game time until which it is kept. 0x0056DFE0
on the object with an id is "set the target".

1. When 0x00574590 on the player is false, return false.
2. A local **aim direction**, a copy of the vector 0x005601D0 (no arguments) points to; a local **eye
   position**, a copy of the vector 0x005601F0 points to.
3. A local iterator is built by 0x00442340 with the word at +0x40 of the object whose pointer is at
   0x00822AF8 (the set of characters). Its virtual slot 0 gives the next character or null.
4. A local float **best**, 0.0, and a local **winner**, null.
5. For each character that is not the player and whose alert status is not 0: a local vector is its
   position minus the eye position, normalised by 0x00660640 (the plain normalise, not the safe one). Its
   dot product with the aim direction is summed z, then y, then x; in the z and y terms the aim direction is
   the first factor, in the x term the local vector is. Then the "highest value" test, expanded in place:
   when the dot is not less than best, best takes the dot; then, when best equals the dot, the character
   becomes the winner. (So a dot equal to the best so far also wins.)
6. When the winner is null, return false.
7. A local target record of five words: the winner's id in the first, 0 in the fifth, then 0x004015D0 on
   it. A blend time from 0x005709D0 (no arguments, a float). 0x00571310 (caller cleans up) with (the
   address of a local look-request record, the address of the target record, the blend time) builds the
   request and returns its address; 0x00570F40 on the intention with that address sets it.
8. 0x0056DFE0 on `this` with the winner's id. Return true.

## 5. `CameraState`

**Layout used (table 0x007479AC):** +0x30 `int` state; +0x34 bool "the lock sound was played". States: 0
navigation, 1 navigation with the chain saw, 2 target locked, 3 melee target, 4 free look, 5 mounted gun, 6
sniper, 7 debug, 8 dead, 9 fixed direction. The character camera is what 0x00564F80 (no arguments) returns;
0x00564F30 on it with one `int` sets its mode.

### 5.1 0x0056F020: work out the camera state

No arguments; returns an `int`. No exception frame.

0x0055F0D0 (the camera manager) is called first; when it gives null, or the player is null, return 0. Then
the first test that holds decides:

1. dead → 8;
2. on a mounted gun → 5;
3. 0x00580920 on the player's member at +0x2E8 (seated in a vehicle) → 6;
4. 0x005865E0 (no arguments: rage mode is on) → 4;
5. `CharacterObject::IsSniping` → 6;
6. 0x00572CD0 (no arguments: the player is in wall cover) → 4;
7. 0x00575670 with 5 (the chain saw is equipped): 1 when the player is asking for a lock or 0x00570B60 on
   the intention with 11 (the fire button is down) is true; otherwise 0;
8. holds a melee weapon, and the intention's "gun up" bit is set, and asking for a lock, and has an engage
   target (tested in that order) → 3;
9. a target is locked → 2;
10. aiming by hand → 4, except that it is 0 when all three hold: the sprint button word is 2, 0x0057F5C0 (no
    arguments) is false, and the "gun up" bit is clear;
11. holds a melee weapon and the gun is up (0x005731B0) → 4;
12. otherwise 0.

The game has no debug-mode test (state 7 is never returned).

### 5.2 0x0056F290: update before the simulation (slot 8)

One argument (not used); the callee removes it. Exception frame with handler 0x00714238.

1. A scoped object whose constructor and destructor are both the empty function 0x005E1BB0: the
   constructor is called as a plain function with 5 (caller cleans up), the destructor with nothing. The
   frame's state is 0 while it lives. It is destroyed on both exits.
2. The character camera is fetched; when it is null, return.
3. The old state is +0x30. §5.1 gives the new state, which is stored at +0x30. 0x0056F180 on `this` with
   (the new state, the old state) handles the lock sounds.
4. A jump on the new state through a table of ten entries:
   - 0: 0x0056F1E0 on `this`;
   - 1: the camera is fetched again and its mode is set to 1, with no null test;
   - 2: 0x0056F230 on `this`;
   - 3: the camera is fetched again; when it is not null its mode is set to 2;
   - 4: 0x0056F250 on `this`;
   - 5: when the old state is not 5, 0x00563360 on the camera of step 2; then its mode is set to 5;
   - 6: mode 4; 8: mode 6; 9: mode 3, each on the camera of step 2;
   - 7: nothing.

Cases 1 and 3 are two small members of the class expanded in place; cases 0, 2 and 4 are real calls.

## 6. `CriminalDealDefcon` and two condition-factory functions

**Layout used (table 0x00749120, no base table slots before it; size 0x14):** +0x04 the owner, a
`CharacterObject`; +0x08 `int` level (0 unaware, 1 attract, 2 warning, 3 hostile); +0x0C a counted pointer
to the "warning conditions hold" condition; +0x10 a counted pointer to the "warning time has run out"
condition. A condition's virtual slot 4 (+0x10) gives its bool result.

### 6.1 0x0052E550: make an interval-timer condition

Plain function, caller cleans up: (address for the result, a counted pointer passed by value, an `int` of
milliseconds). Returns the result address. Exception frame with handler 0x0071243C (the same handler as
§6.2).

1. A local flag word is 0. Frame state 1 (the by-value argument is alive).
2. `OperatorNew` with 0x1C. Frame state 2. When it is not null:
   `AIConditionIntervalTimer::AIConditionIntervalTimer` is called on it with (a fresh by-value copy of the
   counted pointer, made directly in the argument area; the milliseconds). Otherwise the object is null.
3. Frame state 1. The result is built as a counted pointer to the object (null first, then the copy steps of
   §0).
4. The flag word becomes 1. Frame state 0. The by-value argument is destroyed.

### 6.2 0x0052EA90: make a per-frame-cache condition

The same shape with two arguments (address for the result, a counted pointer by value): `OperatorNew` with
0x14 and `AIConditionPerFrameCache::AIConditionPerFrameCache` with the copied pointer only.

Both belong to the condition factory's source file, not the character-types file.

### 6.3 0x0057DA80: the constructor

One argument, the owner; the callee removes it. Returns `this`. Exception frame with handler 0x00714B08.
0x40 bytes of locals.

1. The table is stored; +0x04 takes the owner; +0x08, +0x0C and +0x10 become 0. Frame state 0, then 1.
2. Two function statics behind guard bits of the word at 0x00825D90: bit 0x1, an `int` at 0x00825D8C from
   the integer console variable "gDealerWarningTimeBuildupToHostile" (frame state 2 while it is made);
   bit 0x2, a float at 0x00825D88 from the integer console variable "gDealerWarnTonyDistance", converted
   from `int` to float (frame state 3).
3. Two local target records (five words each: an id, then 0 in the fifth word, then 0x004015D0 on the
   record). The one for the player's id is built first, then the one for the owner's id.
4. 0x0052E960 (caller cleans up) with (the address of a local counted pointer, **in range**; the owner's
   record; the player's record; the distance static).
5. 0x0052EA30 (caller cleans up) with (the address of a second counted pointer, **has a gun**; the player).
   Frame state 4. The game keeps this second pointer in the function's own argument slot.
6. 0x0052E440 (caller cleans up) with (the address of a temporary counted pointer; a by-value copy of "in
   range"; a by-value copy of "has a gun"). The copy of "has a gun" is made first (frame state 5), then the
   copy of "in range" (state 6). The temporary sits in the argument area, so that it is at once the by-value
   argument of the next call.
7. §6.2 with (the address of a second temporary, the first temporary by value). Its result is assigned to
   +0x0C (frame state 7 while the reference is added: add a reference to the new object when not null,
   release the old +0x0C when not null, store). The second temporary is destroyed (state back to 5).
8. §6.1 with (the address of a temporary; a by-value copy of +0x0C; the `int` static). Its result is
   assigned to +0x10 in the same way (frame state 8), and the temporary is destroyed.
9. "Has a gun" is destroyed (state 4; its slot is set to null afterwards), then "in range" (state 1).

The two target records have no destructor.

### 6.4 0x0057D1C0: update (slot 0)

No arguments. Exception frame with handler 0x007149DD, for the static.

1. The old level is a copy of +0x08.
2. When the level is not 3:
   - the level becomes 0;
   - when the owner's alert status is at least 4 (signed), the level becomes 3;
   - otherwise: a function static float at 0x00825D50 (guard bit 0x1 of 0x00825D54) is made from the
     integer console variable "gDealerAttractTonyDistance", converted to float. When the condition at +0x0C
     gives true, the level becomes 2, and when the condition at +0x10 then gives true, it becomes 3. When
     the first gave false: 0x0050F370 (caller cleans up) with (the address of the owner's position, the
     static) — "the player is within range" — and when it is true the level becomes 1.
3. When the level differs from the old level:
   - when the old level is 1: the script call with (the owner, 2, "DealPossible", "false");
   - otherwise, when the new level is 1: the same with "true" (the game shares the call between the two);
   - then, when the level (read again from +0x08) is 3: the script call with (the owner, 1,
     "DealHasCollapsed").

## 7. 0x0057C6F0: `GangMember`'s constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x0071499F. It has three callers.

1. `CharacterObject::CharacterObject` with the two arguments. The byte at +0x430 becomes true. Frame state
   0. The table 0x00748B44 is stored.
2. Three function statics, floats, behind guard bits 0x1, 0x2 and 0x4 of the word at 0x00825D44, each from
   the float console variable named: 0x00825D40 from "$gGangMember_DefaultMaxFollowTonyDistance" (frame
   state 1 while made), copied to +0x434; 0x00825D3C from "$gGangMember_DefaultStandardReactDistance"
   (state 2), copied to +0x438; 0x00825D38 from "$gGangMember_DefaultIntimidatedDuration" (state 3), copied
   to +0x43C. Each member is assigned straight after its static.

The class derives from `ScriptCharacter`, whose constructor is expanded in place here: it is the call of
`CharacterObject::CharacterObject` plus the store of true into its one bool member at +0x430 ("needs the
mission manager's hooks"). `ScriptCharacter`'s own table is never stored.

## 8. 0x0057CCD0: `DWHenchman`, start the command sequence for a state

One argument, the state (0 follow the player, 1 combat, 2 taunt in melee, 3 pedestrian, 4 defend the
position); the callee removes it. No exception frame.

**Layout used:** +0x434 float, follow distance; +0x438 float, follow distance in combat; +0x440 a script
handle, the player's melee target; +0x444 the id of the running command sequence.

**Helpers.** 0x004C0CE0 turns an `int` into text (one argument, caller cleans up); "the player's id as
text" below means that function on the id at +0x10 of the player, and the result is always the first
argument of the sequencer call it is written inside. The sequencer members are named as the repository has
them; 0x0053DAE0 (registered as `AllocateNextSlot`) stands where the material calls the "can use a vehicle"
modifier.

1. 0x00574010 on `this` is called and its result not used; 0x00574150 on `this` gives the command
   sequencer, S. A local sequence id starts at −1.
2. A jump on the state through a table of five entries; a state above 4 goes straight to step 3.

**State 0.**
- Alert status 2 (0x00577040 with (2, 0)); weapon slot 0 (0x00572750 with 0).
- The id is `AICommandSequencer::Begin` on S with "HenchAI_FollowTony".
- `AICommandSequencer::Cmd_FollowActor` with (the player's id as text, 1.0, +0x434).
- `AICommandSequencer::Mod_Shoot` with (false, false). 0x0053DAE0.
- `AICommandSequencer::Wait_DistanceFromObject` with (−1, the player's id as text, +0x434, true).
- `Cmd_FollowActor` with (the player's id as text, 1.0, +0x434 added to itself).
- `Mod_Shoot` with (false, false). `AICommandSequencer::Mod_PedAmbient`. 0x0053DAE0.
- `Wait_DistanceFromObject` with (0, the player's id as text, +0x434 added to itself, false).

**State 1.**
- Alert status 4. The id is `Begin` with "HenchAI_Combat".
- `Cmd_FollowActor` with (the player's id as text, 1.0, +0x438).
- `Mod_Shoot` with (true, true). 0x0053DAE0. `AICommandSequencer::Mod_CanUse50Cal`.
- `AICommandSequencer::Wait_Indefinite`.

**State 2.**
- Alert status 3; weapon slot 0. The id is `Begin` with "HenchAI_TauntMelee".
- `AICommandSequencer::Cmd_MoveToObject` with (the player's id as text, 1.0, 4.0, 0).
- `AICommandSequencer::Wait_Completion` with −1. `AICommandSequencer::Cmd_Nil`.
- `AICommandSequencer::Mod_FaceObject` with the text of the id of the character `LookUpHandle` gives for
  +0x440 (no null test).
- `AICommandSequencer::Wait_Time` with (−1, a random float from 0x004C10F0 times 5.0, plus 1.0).
- `AICommandSequencer::Cmd_PlayAnimation` with ("taunt", the animation priority limit, 1).
- `Mod_FaceObject` as before (the handle is looked up again).
- `AICommandSequencer::Mod_RequestVocal` with ("combatattack_00", 0, 0).
- `Wait_Completion` with 0.

**State 3.**
- Alert status 2; weapon slot 0. The id is `Begin` with "HenchAI_Pedestrian".
- `AICommandSequencer::Cmd_PedTraffic`. `Mod_Shoot` with (false, false). `Mod_PedAmbient`. 0x0053DAE0.
- `Wait_Indefinite`.

**State 4.**
- Alert status 4; weapon slot 0. The id is `Begin` with "HenchAI_DefendPosition".
- `AICommandSequencer::Cmd_Engage` with "-1". `Mod_Shoot` with (true, true).
- `AICommandSequencer::Mod_DefendCurrentPosition` with 3.0. `Wait_Indefinite`.

3. +0x444 takes the sequence id. `AICommandSequencer::End` on S, then `AICommandSequencer::Execute` on S.

States 1, 3 and 4 share one `Wait_Indefinite` call at the end. Defaults the game really pushes: the second
bool of `Mod_Shoot`, the fourth argument of `Cmd_MoveToObject`, the third of `Mod_RequestVocal`, the second
of the alert-status call.

## 9. `RageState`

**Layout used (table 0x00749634):**

| Offset | Type | Purpose | Start |
| :--- | :--- | :--- | :--- |
| +0x30 | unsigned | state: 0 none, 1 intro, 2 on, 3 on and fading, 4 outro | 0 |
| +0x34 | unsigned | time the meter last hit its maximum | 0 |
| +0x38 | unsigned | intro and outro timer, milliseconds | 0 |
| +0x3C | float | meter maximum | 1000.0 |
| +0x40 | float | meter pulse level | 935.0 |
| +0x44 | float | decay while on | 3.0 |
| +0x48 | float | decay while off | 0.0 |
| +0x4C | float | least level that can trigger rage | 935.0 |
| +0x50 | float | time scale for the world | 0.75 |
| +0x54 | float | time scale for the player | 1.3 |
| +0x58 | float | fire-rate multiplier | 1.5 |
| +0x5C | float | damage multiplier | 2.5 |
| +0x60 | `int` | health bonus | 0 |
| +0x64 | `int` | health bonus per enemy killed | 200 |
| +0x68 | `int` | rage added per health level | 10000 |
| +0x6C … +0xD7 | nine vectors | weapon offsets, twelve bytes each | zeros |
| +0xD8 | unsigned | how long the rage button has been held | not written |
| +0xDC | unsigned | total time in rage | 0 |
| +0xE0 | bool | the "rage is ready" line was said | false |
| +0xE1 | bool | rage was started by script | false |
| +0xE2 | bool | a button hold is being timed | not written |

The class's static script-object pointer is at 0x00825F00 (second word 0x00825F04). "Rage mode is on", a
static member expanded in place wherever a step says so: the object is fetched through that pointer and its
+0x30 is tested as not 0, with no null test.

### 9.1 0x00586190: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. No exception frame.

`GameSetObject`'s constructor (0x00442A90) with the two arguments. Then, with 0 in a register, the stores in
this order: +0x30, +0x34, +0x38, +0x48 and +0x60 become 0; the table; +0x3C; +0x44; +0x50; +0x54; +0x58;
+0x5C; +0x64; +0x68; then 935.0 from a second register into +0x40 and +0x4C; then the 27 words +0x6C to
+0xD4 in rising order; then +0xDC; then the bytes +0xE0 and +0xE1. +0xD8 and +0xE2 are not written.

That is declaration order with the table store and the non-zero constants moved by the compiler; it is not
the order of the material's initialiser list.

### 9.2 0x00586A60: start rage mode

No arguments. No exception frame.

1. When rage mode is on (the test above), return.
2. The state becomes 1. 0x00436620 on the object whose pointer is at 0x0080AC04 with +0x50 pushes the time
   scale.
3. 0x004313A0 (caller cleans up) with (0x49, +0x3C) is called and its float result dropped. (The material
   also works out a second ratio that is only used in an assert; nothing of it is left.)
4. The state is stored as 1 a second time; +0x38 becomes 0.
5. 0x005EE6F0 (caller cleans up) with the player.
6. 0x005CD400 (caller cleans up) with ten values: 0.4, 0.1, 0.1, 255, 255, 255, the function 0x00586640, 0,
   0, 0. The last three are defaults the source does not write.
7. 0x00431160 on the object 0x00430570 returns, with (0xCE, 1, 0).
8. The script call with (`this`, 1, "RageStartedCallback").

The arguments of steps 3, 5 and 6 are removed together (0x34 bytes) after step 6.

### 9.3 0x00586BF0: update before the simulation (slot 8)

One argument, the flow-time pointer; the callee removes it. Exception frame with handler 0x00715160, for
the vocal record of state 0. 0x3C bytes of locals.

Members called: 0x00586510 "rage mode is available"; 0x00586430 "the meter is at the pulse level";
0x00586330 "the intro has finished"; 0x00586B70 "begin to end rage mode"; 0x005867F0 "end rage mode";
0x005867B0 "update the graph animation" (one argument); 0x005863B0 "update the meter" (SPEC-056).

1. When the player is null: 0x005867F0, and return.
2. When the player is in a vehicle, or its alert status is 0, or 0x00430580 on the object 0x00430570 returns,
   with (0x95, 0), is not 0: when rage mode is on (the expanded test), 0x005867F0; return.
3. A local float **meter** is 0x00430590 on the object 0x00430570 returns, with (0x49, 0).
4. When the state is not 0, the flow-time milliseconds are added to +0xDC.
5. A jump on the state through a table of five entries; a state above 4 goes to step 6.

**State 0.**
- When rage mode is available: when the rage button word is 2 and +0xE2 is false, +0xE2 becomes true and
  +0xD8 becomes 0. Then, when +0xE2 is true: the milliseconds are added to +0xD8; when +0xD8 is greater
  than 500 (unsigned), §9.2 is called and +0xE2 and +0xD8 are cleared; and when the rage button word is 3,
  +0xE2 and +0xD8 are cleared.
- When rage mode is not available: +0xE2 and +0xD8 are cleared.
- Then: when +0xE0 is false and the meter is at the pulse level: +0xE0 becomes true, and when 0x005EE430
  (no arguments) is true, a line is asked for:
  1. a local vocal record is built by 0x0041A5A0 (frame state 0);
  2. a temporary text object is built by 0x006EB7A0 with ("rageactive_00", 0) (state 1), assigned to the
     start of the record by 0x006EB9D0, and destroyed by 0x006EBBD0 (state 0);
  3. the record's word at +0x28 becomes 1;
  4. 0x00571F50 on the player with the record's address;
  5. the record is destroyed by 0x0041A6E0.
- Otherwise (the line was said already, or the meter is below the pulse level): when +0x4C is greater than
  the meter, +0xE0 becomes false.

**State 1.** The milliseconds are added to +0x38; when +0x38 is greater than the unsigned word at
0x007CF8D4 (500 in the data), 0x00586330.

**State 2.**
- When +0xE1 is false and the meter is less than 1.0: 0x00586B70.
- When the rage button word is 1: +0xE2 becomes true and +0xD8 becomes 0.
- When +0xE2 is true: the milliseconds are added to +0xD8; when it is greater than 500, 0x00586B70 and
  +0xE2 and +0xD8 are cleared; and when the rage button word is 3, they are cleared.

**State 3.** Nothing.

**State 4.** The milliseconds are added to +0x38; when +0x38 is greater than the unsigned word at
0x007CF8D8 (500 in the data), 0x005867F0.

6. 0x005867B0 with the flow-time pointer; then 0x005863B0.

## 10. 0x0058AF10: `SniperState`'s constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x007153B8, for the script pointer member.

**Layout used (table 0x00749A64):** +0x30 a script-object pointer to the character camera; +0x34 `int`
state; +0x38 float field of view; +0x3C float least field of view; +0x40 float greatest field of view;
+0x44 float zoom speed; +0x48 float zoom factor; +0x4C and +0x50 floats, camera speeds.

1. `GameSetObject`'s constructor with the two arguments. Frame state 0. The table is stored. The script
   pointer at +0x30 is built by 0x004BF590 with null.
2. Stores, in this order: +0x4C and +0x50 take 45.0; +0x34 takes 0; +0x38 takes 25.0; +0x3C takes 5.0;
   +0x40 takes 55.0; +0x44 takes 20.0.
3. The class's "set the field of view" member (0x0058AE70, SPEC-056) with (the field of view, false),
   expanded in place. The value 25.0 is loaded from the constant at 0x007495F0 and clamped between +0x3C
   and +0x40, both read back from the object: when the value is not less than the low bound and not greater
   than the high bound, the value; otherwise, when it is greater than the high bound, the high bound;
   otherwise the low bound. The result is stored at +0x38. The zoom factor (+0x48) is the tangent of the
   constant 0.4799655576546987 (a double at 0x00749A58: half of 55 degrees in radians, folded) divided by
   the tangent of (the clamped value times 0.0174533 times 0.5). Each tangent is the in-place x87 partial
   tangent. With the bool false, the part of the member that posts the value is absent.

## 11. What to check first when building

- §1.2 is a `WallCover` member and belongs with the functions of SPEC-091; §6.1 and §6.2 belong in the AI
  condition factory's file.
- "Check for a taunt" (§1.1), the camera-blend request and the retarget member (§1.2), "rage mode is on"
  (§9) and "set the field of view" (§10) are members expanded in place; cases 1 and 3 of §5.2 too.
- §6.3 depends on evaluation order: the player's record before the owner's, the copy of "has a gun" before
  the copy of "in range", and the nested factory result used directly as the next call's by-value argument.
- §9.1 and §10: the stores follow declaration order, not the initialiser lists.
- Statics without guards: the two taunt times of §1.1 and the two 500-millisecond words of §9.3. Statics
  with guards: the names of §1.2 and §3, the console values of §6.3, §6.4 and §7.
- The game has no debug-camera test in §5.1 and no second ratio in §9.2.
