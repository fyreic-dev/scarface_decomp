# SPEC-092: `RepGainHUD`: constructor, three bar steps, the information steps, set the camera, and update the element

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members and states are named as in [LAYOUT-RepGainHUD](LAYOUT-RepGainHUD.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x005CB620 | 418 | `RepGainHUD::RepGainHUD` |
| 2 | 0x005CAF10 | 305 | bar step: slide under the letter |
| 3 | 0x005CB050 | 214 | bar step: swap the colours |
| 4 | 0x005CB130 | 308 | bar step: slide to the next letter |
| 5 | 0x005CB3C0 | 576 | the information steps |
| 6 | 0x005CBE40 | 263 | set the camera |
| 7 | 0x005CB7F0 | 1,041 | virtual slot 54: update the element |

0x005CBDB0, the eighth address on the list (slot 50, the activation sound), is already described in SPEC-051
§7.

## 0. Things these functions use

- On every front-end object: virtual slot +0x44 sets visibility (one bool); +0x7C sets colour (three
  `int`s: red, green, blue); +0x84 sets position (x, y); +0x88 reads position through two pointers to
  shorts; +0x8C sets size (width, height); +0x90 reads size through two pointers to shorts. On a text
  object, slot +0x9C sets the text; the game passes (the text, 0, 0).
- 0x004C0D70 (caller cleans up; a format and values) prints into a shared buffer and returns it.
- 0x004A4500 (caller cleans up; one text) asks for a HUD sound. `FrontendPlaySound` (0x004A44D0) asks for a
  menu sound.
- `Con::evaluate` is called with (a script text, 0, 0, 0, −1). 0x00491A70 is the formatted form (a format
  and values, caller cleans up).
- **Progress.** In §2, §3 and §4 a local float "progress" is the elapsed time (+0x124) times 0.00333333
  (the float at 0x00738334); the source divides by a class constant of 300.0. "Finished" means the progress
  is greater than or equal to 1.0; the game tests "less than" and skips.
- Float to short and float to `int` are plain conversions (the compiler's truncating helper).

## 1. 0x005CB620: `RepGainHUD::RepGainHUD`

A name and an allocator; the callee removes 8 bytes; returns `this`. No exception frame.

1. `HUDElement2::HUDElement2` with the two arguments.
2. With zero in a register, in rising order of offset: +0xC4, +0xC8, +0xCC, +0xD0, +0xD4, +0xD8, +0x10C,
   +0x110, +0x114, +0x118, the byte +0x11C, +0x124, +0x128, the eight shorts +0x12C to +0x13A, and +0x13C.
   (The source's initialiser list is in a different order; the stores follow the declaration order.)
3. The table. Then +0x120 becomes −1.
4. The eight letter pointers +0xA4 to +0xC0 become null (a loop of eight in the source, unrolled).
5. For a counter of 0, 1 and 2 (unrolled): the icon pointer at +0xDC and then the value-text pointer at
   +0xFC for that counter become null. So the stores go +0xDC, +0xFC, +0xE0, +0x100, +0xE4, +0x104.
6. The eight (x, width) pairs of the layout page are stored. Each pair is assigned from a temporary pair
   built by a two-argument constructor that is expanded in place; nothing of the temporary is left. The
   game stores, in order: +0x64, +0x6C, +0x68, +0x74, +0x70, +0x7C, +0x78, +0x84, +0x80, +0x8C, +0x88,
   +0x94, +0x90, +0x9C, +0x98, +0xA0. Equal values share a register load (30 is loaded once for the last
   two widths).

## 2. 0x005CAF10: slide the bar under the letter

One argument, a pointer to the flow-time record (not used); the callee removes it. 0xC bytes of locals.

1. Progress (§0). The index is the level (+0x128). A local **end width** is the pair's width for that index,
   converted to float; a local **end x** is the pair's x, converted to float. In the game only the progress and
   the end width are stored in the frame; the end x stays on the floating-point stack until it is used.
2. Two locals, the current x and the current width. When finished, they are the end x and the end width.
   Otherwise:
   - current x = the first x (+0x138, as a float) plus ((end x minus the first x) times progress);
   - current width = the first width (+0x134, as a float) minus ((the first width minus the end width)
     times progress).
3. When the bar (+0xC4) is not null: its position is set to (the current x as a short, the first y +0x13A);
   then, with the bar pointer read again, its size is set to (the current width as a short, the first
   height +0x136).
4. When finished: when the bar is not null, its position is read into +0x130 and +0x132, and (the pointer
   read again) its size into +0x12C and +0x12E. Then the update state becomes 2 and the elapsed time 0.

## 3. 0x005CB050: swap the colours

Same argument shape. 8 bytes of locals.

1. Progress. A product, progress times 50.0, is formed once. A local **bar red** is 100.0 minus the product;
   a local **letter red** is the product plus 50.0. (In the source the 50.0 of the product is the
   difference of two class constants, 100 and 50, converted to float; and the 100.0 and 50.0 are those
   constants converted.)
2. When finished: bar red becomes 50.0 and letter red becomes 100.0.
3. When the bar is not null: its colour is set to (bar red converted to an integer, 0, 0). The source
   narrows the value twice (to an unsigned 16-bit value and then to a byte); the game passes the converted
   integer as it is.
4. When the letter pointer for the level (+0xA4 plus four times +0x128) is not null: its colour is set to
   (letter red converted the same way, 0, 0).
5. When finished: the update state becomes 3 and the elapsed time 0.

## 4. 0x005CB130: slide the bar to the next letter

The same as §2 with three differences: the index is the level plus 1; the starting values are the bar's
current x (+0x130) and current width (+0x12C) in place of the first x and the first width; and the update
state becomes 4. The y and height passed in step 3 are still the first y (+0x13A) and the first height
(+0x136).

(The fourth bar step, 0x005CB270, already matched, has the same shape again: its end values are the first
width and the first x, and it sets the state to 5.)

## 5. 0x005CB3C0: the information steps

One argument, a pointer to the flow-time record (not used); the callee removes it. No locals.

1. A float, the elapsed time times 0.001 (the float at 0x0073CB48; the source divides by a local 1000.0).
2. When "confirm" (+0x11C) is true, it is set to false and the step below runs. Otherwise the step runs
   only when the float is greater than or equal to 1.0; if not, return.
3. A jump on the information step (+0x120) through a table of four entries for −1, 0, 1 and 2; any other
   value goes straight to step 4. The range test is one unsigned compare of (the step plus 1) against 3.
   - **−1:** when the backing's fade-in (+0x114) is not null, its virtual slot 2 (+0x08) with 0. The
     backing layer (+0xCC) and then the information layer (+0xD0) are made visible. The title text's
     (+0xD8) text is set to the print of "[REPGAIN_TITLE] %i!" with the level plus 1. The HUD sound
     "counter_click". `Con::evaluate` with "SetRepGainActionMap();".
   - **0:** the icon for the step (+0xDC plus four times the step) is made visible; the value text for the
     step (+0xFC plus four times the step, the step read again from the member) is made visible; its text
     is set to the print of "[REPGAIN_EXOTICS_%i]" with the level plus 1; the HUD sound "counter_click".
   - **1:** the icon is made visible; when the level is greater than 1, 0x00438190 with 1 is called on the
     icon; the value text is made visible; its text is set to the print of "[REPGAIN_SUPPLIER_%i]" with the
     level plus 1; the HUD sound "counter_click".
   - **2:** the icon is made visible; the value text is made visible; its text is set to the print of
     "[REPGAIN_WEAPONS_%i]" with the level plus 1; the menu sound "wi_select_autoshotgun"; the update state
     becomes 7 and the elapsed time 0.

   In every case the step number is read from +0x120 again for each use, and the text object's table is
   read before the print is called. Cases 0 and 1 share the code from the print onward.
4. The information step goes up by 1 and the elapsed time becomes 0.

## 6. 0x005CBE40: set the camera

One bool argument; the callee removes it. Returns a bool, always true. 0xC bytes of locals: one vector.

The camera manager is the object whose pointer is at 0x008251A8. Its member 0x005609C0 takes four values
and switches the scripted-camera mode.

**When the argument is false:** 0x005609C0 on the camera manager with (false, 0, 0, 0). Return true.

**When it is true:**

1. The scripted camera is fetched from the camera manager (the getter 0x00655AA0). The player is the
   `CharacterObject` whose pointer is at 0x00825A78.
2. `NISCamera::Clear` on the camera.
3. 0x005612D0 on the camera with (0, 1, 3, 4.0), then with (1, 1, 3, 3.0): the transitions in and out.
4. The local vector is set to (0, 0.5, 2.5). 0x00569520 on the camera with (the player's id, the word at
   +0x10 of the player; 0; the address of the vector; 1; true).
5. The same local is set to (0, 1.4, 0). 0x005695A0 on the camera with (the player's id, read again; 0; the
   address of the vector; 1; true). The source has two temporaries; the game uses one slot for both.
6. When 0x0055F0B0 on the camera manager (it is in the scripted-camera mode) is true: 0x005609C0 with
   (false, 0, 0, 0).
7. 0x00568A40 on the camera with true. `NISCamera::Start` on the camera.
8. 0x005609C0 on the camera manager with (true, false, true, 0). Return true.

## 7. 0x005CB7F0: update the element (slot 54)

One argument, a pointer to the flow-time record (its float milliseconds are at +0x08); the callee removes
it. Exception frame with handler 0x007165C8, for the temporary name in state 0.

1. When bit 0x01 of +0x60 is clear, return.
2. Two locals: the system dialog, the pointer at 0x0082A2A8; and the error-handler element, 0x005A52B0 on
   the HUD manager (the pointer at 0x00827508) with 0x4F. When the dialog is not null and bit 0x08 of its
   byte at +0x60 is set, return. When the error handler is not null and its byte at +0x71 is not 0, return.
3. When the backing's fade-in (+0x114) is not null, its virtual slot 1 (+0x04) with the flow-time pointer.
   The same for the letters' fade-in (+0x118).
4. The class's "update the camera" member, expanded in place: when the camera manager pointer (0x008251A8)
   is not null and 0x0055F0B0 on it is true, virtual slot +0x24 of the object 0x0055F0D0 returns is called
   with the flow-time pointer.
5. When the level (+0x128) is −1: this element's slot +0x90 with (false, true).
6. The elapsed time becomes itself plus the flow-time milliseconds (the game loads the milliseconds first).
   The game keeps a copy of the sum and compares the copy in states 5 and 9.
7. By the update state, tested as a chain of equality tests from 0 to 10:
   - **0:** go on when the camera manager is not null and 0x0055F070 on it (cameras are blending) is false,
     or when the elapsed time is greater than 5000.0; otherwise return. Then: the elapsed time becomes 0
     and the state 1; the letters are coloured (0x005CAEB0); the letters' layer (+0xC8) is made visible;
     when the letters' fade-in is not null, its virtual slot 2 (+0x08) with 0. Then, when the player is not
     null and 0x00572880 on it (in a vehicle) is false: a temporary name is made from "ReputationGain" by
     0x00668440 and `CharacterObject::PlayAnimation` is called on the player with (the name's address, the
     `int` at 0x007CF5B0, 0); the name's empty destructor (0x005E1BB0) runs.
   - **1:** §2 with the flow-time pointer. **2:** §3. **3:** §4. **4:** 0x005CB270.
   - **5:** when the elapsed time is greater than or equal to 300.0 (the float at 0x00754980): the state
     becomes 6 and the elapsed time 1000.0.
   - **6:** §5.
   - **7:** when "confirm" is true: it becomes false; the state becomes 8; the information layer is hidden;
     the extra text (+0xD4) is made visible; its text is set to the print of "[REPGAIN_EXTRA_%i]" with the
     level plus 1; the HUD sound "counter_click".
   - **8:** when "confirm" is true: it becomes false; the state becomes 9; the backing layer and then the
     information layer are hidden; `Con::evaluate` with "ClearRepGainActionMap();". When the level is
     greater than 0: the formatted evaluate with "'MainCharacter'.RequestCellPhoneAnswer(0);" and then with
     the format at 0x00754B98 (the "GlobalSoundPlay( 'sosa_phonecall', …" text) and the level plus 1; the
     game cleans up both calls' arguments together. Then the elapsed time becomes 0.
   - **9:** when the elapsed time is greater than or equal to 2000.0: the elapsed time becomes 0, the state
     becomes 10, and `Con::evaluate` with "RepGain_SetSosaCall(false);". (The source also has a local bool
     that is always false, joined to the test with "or"; nothing of it is left.)
   - **10:** this element's slot +0x90 with (false, true).

## 8. What to check first when building

- §2, §3 and §4 and 0x005CB270 are four separate members with near-identical bodies; the source does not
  share a helper between them.
- §5: a jump table of four for a `switch` whose first case is −1.
- §6: the two vectors passed by address are temporaries in the calls' argument lists.
- §7: the long `if` / `else if` chain on the state is not a `switch` in the game (eleven compares in a
  row).
