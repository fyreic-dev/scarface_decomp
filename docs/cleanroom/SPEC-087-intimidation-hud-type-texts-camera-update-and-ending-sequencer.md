# SPEC-087: `IntimidationHUD`: type texts, set the camera, update, ending sequencer

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members, states and the type record are named as in [LAYOUT-IntimidationHUD](LAYOUT-IntimidationHUD.md).

| § | Address | Size | What | Source file |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0x005A8330 | 268 | fill in the texts for the current type | the class's own file |
| 2 | 0x005A7960 | 470 | set the camera | the class's own file |
| 3 | 0x005A8440 | 950 | update (slot 54) | the class's own file |
| 4 | 0x005B81B0 | 1,108 | the ending sequencer | the shared overlay file of the modal HUD screens |
| 5 | 0x005A7330 | 1,165 | relink resources: already in SPEC-067 | the class's own file |

## 0. Calls used throughout

- **The data broker**: 0x00430570 () returns it. 0x00430580 (a key) reads an `int`. 0x00431160 (a key, a
  value, and a third argument 0 that is a default) posts a value.
- **Evaluate a script line**: `Con::evaluate` with the text and the defaults 0, 0, 0 and −1.
- **Format into the shared buffer**: 0x004C0D70 (format, values); returns the buffer.
- **The camera manager** is the pointer at 0x008251A8: 0x0055F0C0 is "in dramatic mode"; 0x00560E90 (`bool`)
  asks for dramatic mode on or off and returns a `bool`; 0x0055EFB0 returns the dramatic camera (the
  repository's name on that address is another class's).
- **The main character** is the pointer at 0x00825A78.
- **Set a text**: a text object's virtual slot 39 (+0x9C) with (text, and two more arguments whose defaults
  are 0 and false).
- **Play an animation by name on a character**: the character's inline that takes a text. Expanded, it
  builds a temporary name from the text (0x00668440), calls `CharacterObject::PlayAnimation` with (address
  of the temporary, the `int` at 0x00825B3C, false), and runs the temporary's destructor, an empty function
  (0x005E1BB0).

## 1. 0x005A8330: fill in the texts for the current type

`void (void)`, a member; plain return.

Everything runs only when the current type pointer (+0x414) is not null.

1. The icon sprite's 0x00438190 is called with the type's icon index.
2. When the type's number is not 0: set the type text (+0x98) to the type's context text.
3. Otherwise: a local `int` is the minimum of (the data broker's `int` for key 0x12, 100) — the first tested
   "less than" the second; when true the first, otherwise the second. The type text is set to the buffer
   formatted from the context text with that number.
4. 0x005B8610 is called with 2.
5. When the length of the type's fail text (the C `strlen`, expanded as a byte loop) is greater than 0: set
   the fail text (+0xA0) to it.
6. Otherwise: a local float is 0x005B7140 with the fail entry of the results (+0xF8). The fail text is set to
   the buffer formatted from the type's display format with that float (passed as a double), with the second
   argument 0 and the third true.

## 2. 0x005A7960: set the camera

`void (sequence state)`, a member; the callee removes 4 bytes. Exception frame (handler 0x00715CC8) for the
local transition record.

Locals, in order: the camera manager; the dramatic camera; the main character; a camera-transition record
(constructor `CameraTransition::CameraTransition` 0x005611D0, destructor 0x005611F0) whose type (+0x04) is
set to 1, blend mode (+0x08) to 3 and duration (+0x0C) to 0.8; an offset vector that is cleared; a `bool`
"success", true; a float −1.0.

A switch on the state (the game subtracts 1 and uses a byte table of 14 entries):

- **1:** when the manager is in dramatic mode, 0x00560E90 with false. Success becomes the result of
  0x00563210 on the dramatic camera with ("CAM_TestCam3", "hud-modal", 180.0, 1.0, true, true). 0x00561290 on
  the dramatic camera with (0, address of the transition). Then the common tail.
- **4:** 0x00560E90 with false. Success becomes the result of 0x00563210 with ("CAM_TestCam2", "hud-modal",
  180.0, 1.0, true, true). The transition's type is set to 0. 0x00561290 with (0, address of the
  transition). Then the common tail.
- **7:** 0x00560E90 with false. Success becomes the result of 0x00563210 with ("CAM_TestCam1", "hud-modal",
  180.0, 1.0, true, true). 0x00561290 with (1, address of the transition). Then the common tail.
- **14:** when the manager is in dramatic mode, 0x00560E90 with false.
- anything else: nothing.

**The common tail**, written out in each of the three cases in the source and merged by the compiler: when
success is true, success becomes the result of 0x00562FB0 on the dramatic camera with (the main character,
the offset vector by value, false, 0.0, 0.0, −1.0, 0.0); and when that is true, success becomes the result of
0x00560E90 with true.

The three camera names are file-level constant character arrays, used in the order third, second, first.

## 3. 0x005A8440: update

`void (const flow-time record&)`, virtual; the callee removes 4 bytes. 0x38 bytes of locals.

1. When the base's "update" bit is clear, return.
2. The base's update, 0x005A3990, with the argument.
3. When the flow manager's "game is paused" byte (+0x177 of the object whose pointer is at 0x0080AC04) is set
   and the sequence state (+0xC8) is not 3: 0x005B7420 and then 0x005B6230, each with the argument.
4. When the sequence state is greater than or equal to 3: 0x005B95F0 with the argument.
5. A switch on the sequence state (a byte table of 14 entries):

**State 0.**

1. The player (+0x424) takes the main character.
2. When the other character (the script pointer +0x4B8, converted) is not null and the player is not null:
   0x00573E60 on the player with the address of the other character's position (+0x64); then 0x00573E60 on
   the other character with the address of the player's position.
3. Otherwise, when the player is not null and 0x00571620 on it returns true: 0x0040B950, on the player's
   character animation (0x00571640), with (address of the player's direction (+0x54), 0, 0.0).
4. When the player is not null:
   1. A local intention pointer, the address of the player's +0x1B0; the game keeps a null test of it.
   2. When it is not null: 0x00571000 on it. A local character pointer is the other character. When that is
      not null: a local record built by 0x004F7D90 from the character; 0x00570F40 on the intention with the
      look request that 0x00571310 (caller cleans up) builds in a temporary from (address of the record,
      0.0).
   3. Six words are set to 0 at +0x10C of the object at +0x178 of the player's +0x1AC (an inline reset of a
      velocity record).
5. The sequence state becomes 1.

**State 1.** The data broker posts (0xC6, true). 0x005A7960 with 1. The sequence state becomes 2.

**State 2.** A local, the camera manager. When it is not null and it is in dramatic mode: a local, the
dramatic camera; when that is not null and 0x00562440 on it returns true, the sequence state becomes 3.
Otherwise (the manager is null or not in dramatic mode) the sequence state becomes 3.

**State 3.** Nothing.

**State 13.** The data broker posts (0xC6, false). Slot 36 with (false, and a second argument true that is a
default). The script line formatted from "IntimidationHUD_ExecuteLastCallback( %i );" with the result of
0x005B6050 (default argument false) is evaluated.

**State 12.** The data broker posts (0xC6, false). The script line "SetBlockingActionMap(true);" is
evaluated. 0x005CD480 (caller cleans up) with (0.5, 1.0, 0.5, 0, 0, 0, the buffer formatted from
"IntimidationHUD_ExecuteLastCallback( %i );" with the meter result). The data broker posts (0xCE, true). Slot
36 with (false, true).

**State 11.** "SetBlockingActionMap(true);" is evaluated. The line formatted from
"IntimidationHUD_ExecuteLastCallback( %i );" with the meter result is evaluated. 0x005CD480 with (0.5, 0.0,
0.5, 0, 0, 0, the buffer formatted from "IntimidationHUD_ExecuteBeatingCallback( %i );" with the meter
result). The data broker posts (0xCE, true), then (0xC6, false). Slot 36 with (false, true).

**Any other state.** 0x005B81B0 with (the argument, the sequence state).

In the source the three ending cases are written in the order 13, 12, 11, after the four numbered ones.

## 4. 0x005B81B0: the ending sequencer

`void (const flow-time record&, sequence state)`, a member; the callee removes 8 bytes. Exception frame
(handler 0x00715F70) for the four temporary names; 8 bytes of locals. "Step" is the float at +0x0C of the
first argument. "The other character" is the script pointer at +0x4B8, looked up again at every use.

A switch on the state argument (the game subtracts 4 and uses a jump table of seven entries at 0x005B85E8):

**State 4.**

1. When the player is not null and the player's talk-animation buffer (+0x458) is "not null": play that
   animation on the player. The second test is a test of a member array's address; the game keeps it.
2. When the other character is not null and its listen-animation buffer (+0x51C) is "not null": play that
   animation on the other character.
3. 0x005A7960 with 4. The sequence state becomes 5.

**State 5.** When `CharacterObject::CanShootPeds` (the repository's name for 0x00572A80) on the main
character returns false, and then 0x005B72F0 on `this` returns true: the waiting seconds (+0x420) are set to
0 and the sequence state becomes 6. In every other case the sequence state becomes 7.

(The material writes the first test as "the main character is Tony". In the game that is the call above with
the opposite sense; whatever the inline is, the result is as stated.)

**State 6.** The step is added to the waiting seconds. When the player is not null, and 0x005720D0 on it
("is speaking") returns true, and the waiting seconds are less than 8.0: nothing more. Otherwise the waiting
seconds are set to 0 and the sequence state becomes 7.

**State 7.** When the player is not null, 0x00574990 on it with one argument 0 (a default). When the other
character is not null, the same on it. 0x005A7960 with 7. The sequence state becomes 8.

**State 8.**

1. When the player is not null and the player's listen-animation buffer (+0x488) is "not null": play that
   animation on the player.
2. When the other character is not null:
   - when its talk-animation buffer (+0x4EC) is "not null", play that animation on it;
   - when 0x005B6100 with the other character returns true, the waiting seconds are set to 0 and the
     sequence state becomes 9; otherwise the sequence state becomes 10.
3. Otherwise the sequence state becomes 10.

**State 9.** The step is added to the waiting seconds. When the other character is not null, and is speaking,
and the waiting seconds are less than 8.0: nothing more. Otherwise the waiting seconds are set to 0 and the
sequence state becomes 10.

**State 10.**

1. The same two calls of 0x00574990 as state 7.
2. When "end with a beating" (bit 0 of +0x54D) is clear: when "end with a fade-out" (bit 1) is set,
   0x005A7960 with 14 and the sequence state becomes 12; otherwise 0x005A7960 with 14 and the sequence state
   becomes 13.
3. Otherwise 0x005A7960 with 14 and the sequence state becomes 11.

**Any other state.** Nothing.

The exception state is 0, 1, 2 and 3 around the four animations, in the order they appear above. Most cases
end in their own copy of the function's exit.

## 5. 0x005A7330: relink resources

[SPEC-067](SPEC-067-intimidation-hud-layout-near-miss-0x005A7330.md) already covers this function and the
one place where the parked attempt differs; this session has nothing to add to it.

## 6. What to check first when building

- §4 lives in a different source file from §1 to §3, so it is a different compilation unit.
- The tests of member arrays against null in §4 are real instructions in the game.
- §2's three cases share one tail only because the compiler merged them.
- §3 state 0 looks the other character up four times.
