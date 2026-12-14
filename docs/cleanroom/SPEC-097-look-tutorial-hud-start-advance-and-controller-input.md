# SPEC-097: `LookTutorialHUD`: start the tutorial, advance the stage, read the controller, and the constructor's source shape

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members, stages and statics are named as in [LAYOUT-LookTutorialHUD](LAYOUT-LookTutorialHUD.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x005B8B00 | 402 | start the tutorial |
| 2 | 0x005B76B0 | 382 | advance the stage |
| 3 | 0x005B7890 | 1,584 | read the controller; returns a bool |
| 4 | 0x005B7550 | 147 | the constructor: source shape only (bytes in SPEC-051 §1) |
| 5 | 0x004F16E0 | 422 | not this class, and not in the material |

In the material these functions are not in the tutorial's own source file; they are in the first modal HUD
overlay source, after the intimidation HUD's functions. They belong in whatever unit the repository builds
from that file.

## 0. Things these functions use

- The player is the `CharacterObject` whose pointer is at 0x00825A78.
- The camera manager is what 0x0055F0D0 (no arguments) returns.
- The HUD manager is the object whose pointer is at 0x00827508; 0x005A52B0 on it with an element number
  returns that HUD element.
- The callout HUD is the object whose pointer is at 0x00829E88; 0x005D7DB0 on it with −1 ends all callouts.
- The flow manager is the object whose pointer is at 0x0080AC04: its current state is the word at +0x44
  and its next state the word at +0x48; 0x40 is "in game" and 0x80 is "paused".
- `FindObjectByName` (0x00438F20, one text, caller cleans up) finds a front-end object; virtual slot +0x44
  of a front-end object sets its visibility.
- On the action map (+0x6C): 0x0042C740 with a key gives a button state as an `int` (0 not pressed, 1
  released, 2 pressed, 3 held); 0x0042C690 with a key gives the input's value as a float.
- On the system dialog (+0x64): 0x005D9F50 sets four script texts; `SystemDialogBox::OpenSystemDialog`
  opens it, with eight arguments.
- **The class's "go to a stage" member, expanded in place** wherever a step says "go to stage N": when N
  is greater than −2 and less than 7, the stage becomes N; 0x005B63F0; and when the layer (+0x8C) is not
  null, the layer is made visible when the stage (read again from the member) is not −1 and invisible when
  it is −1.

## 1. 0x005B8B00: start the tutorial

No arguments, no result, no exception frame. 0x24 bytes of locals.

1. Three locals of three floats each, all separate: a **position** (−3409.98, 19.401, −1704.21); a polar
   triple (1.0, the heading static 0x007D47C0, 0.0); and a **direction** that 0x00561900 (caller cleans up)
   fills when called with (the address of the polar triple, the address of the direction). In the source
   this is one call of a polar-to-vector helper with four arguments (1.0, the heading static, 0.0, the
   direction); packing the three numbers into a vector and passing two addresses on is what that helper
   does when it is expanded in place.
2. On the player: virtual slot +0x74 with the address of the position, then slot +0x78 with the address of
   the direction.
3. 0x0042CAF0 with −1 (all input allowed).
4. A local **map id**: the C library's text-to-integer function (the import at 0x0072F1F0) on the result of
   `Con::evaluate` with ("SetLookTutorialActionMap( true );", 0, 0, 0, −1).
5. "LT_WidescreenText" is found and, when it is not null, made invisible. The same for "LT_CircleButton".
   (The arguments of steps 3 to 5 up to the first find are removed from the stack together.)
6. The camera (+0x80) becomes the result of 0x0055EF80 on the camera manager. 0x005636A0 on it (recentre).
   +0x84 becomes the result of 0x00563570 on it. Its virtual slot +0x94 is called with the map id.
7. The action map (+0x6C) becomes `LookUpHandle` of the map id when the id is greater than 0 (signed), and
   null otherwise.
8. 0x005A5B60 on the HUD manager with (0x46, true). The dialog (+0x64) becomes HUD element 0x49.
9. 0x005B6450, then 0x005B6530. When the layer is not null it is made invisible.
10. Go to the current stage again: the stage member itself is passed as the argument.
11. The idle time (+0x74) becomes 0 and "the idle scene was asked for" (+0x88) false.
12. 0x004F2510 with true (caller cleans up); the true is a default argument.

## 2. 0x005B76B0: advance the stage

No arguments, no result, no exception frame, no locals.

1. The stage goes up by 1. When it is now −1 and the "start button has been pressed once" static
   (0x00827BFC) is true, the stage becomes 0.
2. 0x005B63F0, 0x005B6450 and 0x005B6530, in that order.
3. When the layer is not null it is made invisible.
4. Then by the stage:
   - −1: nothing more.
   - 0: 0x004310C0 on the object 0x00430570 returns, with (0xD6, 0, 0).
   - 7, and the dialog is not null: all callouts are ended; the dialog's script texts are set to
     ("LookTutorialSetVibration('true');", the empty text at 0x0072FC64, "LookTutorialSetVibration('false');",
     the same empty text); the dialog is opened with (the text pointer stored at 0x007D4780, which points
     to "[GENERAL_CONFIRMATION]"; "[LOOK_TUTORIAL_VIBRATION]"; false; 6; 0; 0; 0; 0).
   - 8, and the dialog is not null: the same with the script texts ("LookTutorialConfirmSuccessful", empty,
     "ResetLookTutorial", empty) and the message "[LOOK_TUTORIAL_CONFIRM]".
   - 9, and the dialog is not null: the same with ("OpeningSequenceTutorialComplete( true );", empty,
     "OpeningSequenceTutorialComplete( false );", empty) and "[LOOK_TUTORIAL_COMBAT]".
   - anything else (including 7, 8 or 9 with a null dialog): when the layer is not null it is made
     visible.

   The last four arguments of each dialog call are defaults. Each of the cases 0, 7, 8 and 9 has its own
   return.

## 3. 0x005B7890: read the controller

No arguments; returns a bool. No exception frame. 0x60 bytes of locals.

### 3.1 Start

1. When the action map (+0x6C) is null, return true.
2. Five button states are read from the action map, in this order, the map pointer read from the member
   again for each: left shoulder (key 0x00827C08), right shoulder (0x00827C0C), x axis (0x00827C00), y axis
   (0x00827C04), start (0x00827C10).
3. A local float **accept value**: 0x0042DB40 with 0 (caller cleans up; the 0 is a default).
4. Return false when all of these hold: the left shoulder, the right shoulder, the x axis and the y axis
   states are all 0, and either the start state is 0 or the accept value is less than 0.5.
5. The current in-game camera is the result of 0x006024A0 on the camera manager; its virtual slot +0x40
   returns a matrix, which is copied whole (16 words) into a local. A local vector **camera direction** is
   that copy's third row. (The source also copies the player's direction and declares five more locals that
   are never used; nothing of them is left.)
6. A jump on the stage plus 1 (a table of eight entries, for stages −1 to 6); any other stage returns
   true.

Three endings are shared. **Advance and click**: §2, then 0x004A4500 with "counter_click" (caller cleans
up), then return true. **Return true** with nothing more. The **retry dialog**: the dialog is opened with
(the empty text at 0x0072FC64, "[LOOK_TUTORIAL_ERROR]", false, 8, 0, 0, 0, 0), and return true.

"Nearly equal" below is 0x00402A40 (three floats: a value, a target and a tolerance; caller cleans up;
returns a bool). The absolute value of an input value is taken by clearing the sign bit of a copy.

### 3.2 Stage −1: the start button

When the start state is 2, or the accept value is greater than 0.5: §2; then the "pressed once" static
becomes true; then the click and return true. Otherwise return true.

### 3.3 Stage 0

Return true.

### 3.4 Stage 1: look up

- When the up answer has not been taken (+0x78 false) and the y axis state is 3:
  1. A local **value** is the y axis's input value.
  2. When its absolute value is greater than 0.0: 0x004483A0 (caller cleans up) with the bool "the value is
     greater than 0.0" (sets whether the y axis is inverted).
  3. The pitch is 0x00562040 (caller cleans up) with the address of the camera direction. When it is not
     nearly equal to the pitch-limit static (0x007D47B8) within 0.01, return true.
  4. Otherwise +0x79 becomes whether the value is less than 0.0, +0x78 becomes true, and return true. (The
     game has the two outcomes as two separate returns.)
- When the answer has not been taken and the y axis state is not 3, return true.
- When the answer has been taken: when the y axis state is 1, advance and click; otherwise return true.

### 3.5 Stage 2: look down

- When the down answer has not been taken (+0x7A false) and the y axis state is 3: as §3.4 with these
  changes. The bool passed to 0x004483A0 is "the value is less than 0.0". The pitch is compared with the
  negative of the pitch-limit static (negated at run time). +0x7B becomes whether the value is greater than
  0.0, and +0x7A true.
- When it has not been taken and the state is not 3, return true.
- When it has been taken and the y axis state is not 1, return true.
- When it has been taken and the state is 1: the two answers disagree when exactly one of +0x79 and +0x7B
  is true.
  - **They disagree:** +0x79, +0x78, +0x7B and +0x7A become false, in that order. 0x005636A0 on the camera
    (+0x80). When the flow manager's current state differs from its next state, or its next state is
    "paused", return true. Otherwise go to stage 1 (the range test is folded away, since 1 is a constant)
    and end with the retry dialog.
  - **They agree:** 0x005636A0 on the camera, then advance and click.

### 3.6 Stage 3: look left

- When the left answer has not been taken (+0x7C false) and the x axis state is 3:
  1. The value is the x axis's input value.
  2. When its absolute value is greater than 0.0: 0x00448370 (caller cleans up) with the bool "the value is
     greater than 0.0" (sets whether the x axis is inverted).
  3. The heading is 0x00561FF0 (caller cleans up) with the address of the camera direction. The heading
     static (0x007D47C0) is subtracted from it, and the difference is passed to 0x0055DB80 (one float,
     caller cleans up), which wraps it to the shorter way round. When the result is not nearly equal to the
     negative of the heading-limit static (0x007D47BC, negated at run time) within 0.01, return true.
  4. Otherwise +0x7D becomes whether the value is greater than 0.0, +0x7C becomes true, and return true.
- When it has not been taken and the state is not 3, return true.
- When it has been taken: when the x axis state is 1, advance and click; otherwise return true.

### 3.7 Stage 4: look right

- When the right answer has not been taken (+0x7E false) and the x axis state is 3: as §3.6 with these
  changes. The bool passed to 0x00448370 is "the value is less than 0.0". The wrapped difference is
  compared with the heading-limit static itself. +0x7F becomes whether the value is less than 0.0, and
  +0x7E true.
- When it has not been taken and the state is not 3, return true. When it has been taken and the x axis
  state is not 1, return true.
- When it has been taken and the state is 1: the two answers disagree when exactly one of +0x7D and +0x7F
  is true.
  - **They disagree:** +0x7D, +0x7C, +0x7F and +0x7E become false, in that order. 0x005636A0 on the camera.
    When the flow manager's current state differs from its next state, return true (there is no "paused"
    test here). Otherwise go to stage 3 and end with the retry dialog.
  - **They agree:** 0x005636A0 on the camera, then advance and click.

### 3.8 Stages 5 and 6: the shoulder buttons

Stage 5: when the left shoulder state is 2, advance and click; otherwise return true. Stage 6: the same
with the right shoulder state.

### 3.9 How the source differs in shape

The source keeps a local "play the sound" flag, sets it before each call of §2, and plays the click once at
the end; the compiler has turned that into the shared "advance and click" ending. In the start-button case
the source sets the "pressed once" static after calling §2, and the game keeps that order. The "disagree"
test is written as two cases joined by "or": (not the first and the second) or (the first and not the
second).

The PC build differs from the other platforms in one place: for the y axis the bool given to 0x004483A0 is
the opposite of what the other platforms use (the material marks this as a PC-only branch). What is written
in §3.4 and §3.5 is the PC form, as the game has it.

## 4. 0x005B7550: the constructor's source shape

SPEC-051 §1 gives the bytes. What the source looks like, for an implementer whose attempt is close:

- The base is initialised with the first argument and the allocator that 0x0043CC30 returns for the text
  "Front-end Tutorial"; the second argument is not used.
- The initialiser list names the dialog (null), the stage (−2), the elapsed time (0), the idle time (0),
  the original map id (0), the camera (null), "idle scene asked for" (false) and the layer (null). The
  action map is not in the list. The game stores them in declaration order, which differs from the list's
  order.
- The four answer records are a member array of a two-bool record type that has its own constructor,
  setting "taken" and then "inverted" to false. That is the run of eight byte
  stores between the idle time and the camera.
- The body is one call of the class's "reset the answers" member, expanded in place: a loop of four that
  sets "inverted" and then "taken" to false. That is the final loop, and it is why the second byte of each
  pair is written before the first there.

## 5. 0x004F16E0: not this class

The list files it here because its one caller is this class's update (0x005B89C0, at stage 0). It is a
member of the player-profile manager: `this` comes from 0x004F1010, and it calls
`PlayerProfileManager::RequestState` on itself. It returns a bool that tells the tutorial the profile check
has finished. The material does not contain that class, so it is not described here.

## 6. What to check first when building

- §3 is one function with a jump table; §2 and "update the help text" are real calls, "go to a stage" is
  expanded in place twice.
- The three angle statics are read from memory at run time (they are not folded into the code), and two of
  the compares negate one at run time.
- §1 has three separate three-float locals.
