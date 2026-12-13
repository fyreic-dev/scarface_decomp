# SPEC-114: HUD animation behaviours, subtitle and callout updates, error handler, image display, HUD manager update, the meter family, numeric text field, loading screen, timer, trackable, mission, target and weapon HUDs

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer. Every step was then read again in
the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for this page;
nothing here is confirmed by a match.

## Table of the 38 listed functions

| Address | Size | Real owner | What | Where |
| :--- | ---: | :--- | :--- | :--- |
| 0x005DB6D0 | 355 | `BehaviourAnimTranslate` | update (table slot 0) | §1.2 |
| 0x005DB840 | 896 | `BehaviourAnimScale` | update (slot 0) | §1.3 |
| 0x005DBBC0 | 232 | `BehaviourAnimFade` | update (slot 0) | §1.4 |
| 0x005D6DE0 | 464 | `HUDSubtitle` | slot 32, the element's update | §2.1 |
| 0x005D82B0 | 328 | `HUDCallout2` | slot 54, update the element | §2.2 |
| 0x005C31B0 | 296 | `HUDDebugInfo` | set the sub-zone text | §3 |
| 0x0043B260 | 221 | **not `HUDElement2`**: a sprite slot of the image streamer | fade step | §4, not in the material |
| 0x0043B660 | 197 | **not `HUDElement2`**: the same sprite slot | set or clear its image | §4, not in the material |
| 0x0043B870 | 372 | **not `HUDElement2`**: the image streamer | its update | §4, not in the material |
| 0x005C3930 | 202 | `ErrorHandlerHUD` | show the error dialog | §5.1 |
| 0x005C3B40 | 683 | `ErrorHandlerHUD` | data-broker notification (listener table, slot 0) | §5.2 |
| 0x005C41E0 | 196 | `HUDImageDisplay` | slot 61, the front-end object for an image number | §6.1 |
| 0x005C4330 | 224 | `HUDImageDisplay` | constructor | §6.2 |
| 0x005A6A90 | 300 | `HUDManager2` | slot 2, update | §7 |
| 0x005C6C10 | 339 | `HUDHeatMeter` | slot 59, create the meter | §8.2 |
| 0x005C6F90 | 198 | `HUDFrontMeter` | slot 35, set enabled | §8.5 |
| 0x005C7140 | 249 | `HUDFrontMeter` | slot 60, set the meter value | §8.6 |
| 0x005C7A40 | 799 | `HUDHealth` | data-broker notification (listener table, slot 0) | §8.7 |
| 0x005C7D60 | 395 | `HUDHealth` | slot 54, update the element | §8.8 |
| 0x005C7EF0 | 367 | `HUDBalls` | constructor | §8.9 |
| 0x005C83E0 | 667 | `HUDNPCHealthMeter` | slot 54, update the element | §8.10 |
| 0x005C8730 | 199 | `HUDNPCHealthMeter` | slot 31, make the restore data | §8.11 |
| 0x005C8C00 | 369 | `HUDHeatMeter` | bool: a gang member is hassling the player | §8.3 |
| 0x005C8D80 | 531 | `HUDHeatMeter` | slot 54, update the element | §8.4 |
| 0x005A6E10 | 333 | `NumericTextField` | build the digits | §9.1 |
| 0x005A6F60 | 726 | `NumericTextField` | slot 1, update | §9.2 |
| 0x005D60D0 | 519 | `HUDLoadingScreen` | slot 54, update the element | §10.1 |
| 0x005D62E0 | 692 | `HUDLoadingScreen` | make or destroy the image streamers | §10.2 |
| 0x005BD420 | 1,092 | `HUDTapePlayer` | slot 59, handle a button press | §11 |
| 0x005CF150 | 537 | `HUDTimer` | slot 54, update the element | §12 |
| 0x005CF430 | 320 | `HUDTrackable` (also slot 29 of `HUDCashReadout` and `HUDDrugsReadout`) | slot 29, relink | §13 |
| 0x00656274 | — | none | **not code** (see below) | — |
| 0x005B0090 | 808 | `MissionHUD` | slot 54, update the element | §14 |
| 0x005D4B00 | 343 | `TargetHUD` | constructor | §15.1 |
| 0x005D4C80 | 528 | `TargetHUD` | slot 54, update the element | §15.2 |
| 0x005D5070 | 424 | `TargetHUD` | data-broker notification (listener table, slot 0) | §15.3 |
| 0x005D5980 | 545 | `WeaponHUD` | slot 54, update the element | §16.1 |
| 0x005D5BB0 | 274 | `WeaponHUD` | data-broker notification (listener table, slot 0) | §16.2 |

**0x00656274 is not a function.** The class map takes it for slot 29 of `GOPoint`'s table at 0x0074F85C, but
that table has only 29 slots (0 to 28); the next word is not an entry. The address lies in the middle of an
instruction of another function. It should come out of the class map.

The size of 0x005C7D60 is 395 bytes (it ends at 0x005C7EEA; the list had no size for it).

## 0. Things these functions share

**The element base (`HUDElement2`).** Members used here: +0x28 an `int` that is −1 when no "out" state is
asked for; +0x44 the page; +0x4C the restore-data pointer; +0x50 the elapsed time, a float; +0x5C the image
streamer; +0x60 a flag byte (bit 0x01 "updates", 0x02 "flagged for destruction", 0x04 "enabled", 0x08
"active", 0x10 "visible"). Elements that listen to the data broker have a second table, the
`SubscriberInterface` part, at +0x64; in a notification function `this` is that part, so every member
offset is 0x64 lower there (this page gives the object's offsets and says "the listener's −0x64" once per
function).

Virtual slots of the element used below (offset in the table / slot): +0x7C/31 make the restore data;
+0x84/33 pause the game; +0x8C/35 set enabled (three bools); +0x90/36 set activated (two bools); +0x94/37
set visibility (two bools); +0xA8/42 "safe to activate"; +0xD8/54 update the element; +0xDC/55 "updates
while active"; +0xE0/56 "updates while enabled". Classes derived from `HUDMeterWithIcon` add +0xEC/59
create the meter, +0xF0/60 set the meter value (a float and a bool), +0xF4/61 set the meter's greatest
value (a float), and `HUDHeatMeter` adds +0xF8/62 update the pulse state.

**0x005A3990 is `HUDElement2`'s slot 54**, "update the element" (one flow-time pointer; the callee removes
it). The repository's present name for it speaks of a deleting destructor; that name is wrong.

**The flow-time record.** These functions read three things from it: the unsigned milliseconds at +0x04, a
float of milliseconds at +0x08, and a second float at +0x18.

**Front-end objects.** Virtual slots: +0x44 set visible (one bool); +0x74 set alpha (one value) on plain
objects; +0x78 read alpha into a byte through a pointer; +0x7C set colour (three values); +0x80 set alpha
on layers and group objects; +0x84 set position (x, y);
+0x88 read position through two pointers (on a layer: read visibility through one pointer); +0x8C set
size (width, height); +0x90 read size through two pointers; +0x94 on a text object reads visibility
through a pointer; +0x9C on a text object sets the text (text, a value, a bool) and on a 3D object reads
alpha through a pointer; +0xA8 on a text object returns the current item. `FindObjectByName` (0x00438F20,
caller cleans up) finds one by name.

**The data broker** is what 0x00430570 (no arguments) returns. On it: 0x00430580 with (key, 0) reads an
`int`; 0x00430590 with (key, 0) reads a float (returned on the floating-point stack); 0x004310C0 with
(key, an `int`, 0) posts an `int`; 0x00431110 with (key, a float, 0) posts a float; 0x00431160 with (key,
a bool, 0) posts a bool; 0x00430920 with (key, listener, 0) subscribes; 0x004309D0 with (key, listener)
unsubscribes. The listener passed is the object's +0x64 part, or null when the object pointer is null (the
null test is really in the code each time). A notification function receives (key, a pointer to the posted
record); the posted value is the word at +0x08 of that record, read as `int` or float.

**Other shared calls.** `Con::evaluate` is always called with (text, 0, 0, 0, −1). 0x004C05C0 turns its
result into a bool. 0x004C0D70 is the formatted-print-into-a-shared-buffer function (caller cleans up).
0x004A4500 plays a HUD sound by name (caller cleans up). 0x00437A40 with (an `int`, a prefix text, a
suffix text) returns a formatted number string (caller cleans up). 0x00437550 converts a float to an
`int` (caller cleans up). `_ftol2` (0x0070297C) is the compiler's float-to-integer helper. The flow
manager is the object whose pointer is at 0x0080AC04: its state is the `int` at +0x44, the next state at
+0x48, the sub-state at +0x50, and the "game is paused" byte at +0x177. The HUD manager is the object
whose pointer is at 0x00827508; 0x005A52B0 on it with an element number returns that element.

**The pulse description record** used when a `BehaviourAnimPulse` is made (§6 of SPEC-090 has the same
shape): ten words — the front-end object; a text object or null; a float rate; three `int`s (least alpha,
greatest alpha, idle alpha); four floats (scale step, least scale, greatest scale, idle scale). The new
object is 0x40 bytes from `OperatorNew`, and `BehaviourAnimPulse::BehaviourAnimPulse` takes the record by
value: the ten words are copied onto the stack.

**Integer clamp, expanded in place.** When the value is not less than the low bound and not greater than
the high bound, the value; otherwise, when it is greater than the high bound, the high bound; otherwise the
low bound. All compares are signed.

---------------------------------------------------------------------------------------------------

## 1. The animation behaviours

### 1.1 Layout used

`GenericAnimData` (base of the three; one table of one slot, the update): +0x04 target; +0x08 rate; +0x0C
blend rate; +0x10 current value; +0x14 current blend; +0x18 stop blend; +0x1C the object group; +0x20
animation properties; +0x24 direction (0x10 is "forward"); +0x28 screen-direction bits (1 right, 2 left, 4
up, 8 down); +0x2C x ratio; +0x30 y ratio; +0x34 and +0x36 the screen limits x and y, shorts; +0x38 bool
"clamp to the screen". `BehaviourAnimScale` adds +0x3C, its orientation bits (0xF is "centre").

The object group: +0x00 and +0x04 the begin and end of an array of 0x10-byte records; +0x10 a group object
or null. A record: +0x00 the front-end object; +0x04 its original width and +0x06 height, shorts; +0x0C its
kind (4 is a sprite). The group's size is (end − begin) shifted right by 4, arithmetically.

All three start by calling the base update 0x005DB540 on `this`; when it returns false they return false.
Their tables are 0x00756DA0 (translate), 0x00756DA8 (scale), 0x00756DB0 (fade). None takes an argument,
none has an exception frame.

### 1.2 0x005DB6D0: `BehaviourAnimTranslate`, update

1. Base update; false ends it. When the group's size is 0, return false.
2. For each record, in order (the game counts a copy of the size down and steps an offset by 0x10; the
   group's begin is read again every time round):
   1. The direction scalar is 1.0 when +0x24 equals 0x10, otherwise −1.0. An `int` **delta** is the
      truncation of (the scalar times +0x14). This truncation is a plain cast (the control-word form), not a
      call.
   2. Two locals x and y, each kept in a 4-byte slot. The object's slot +0x88 reads the position into them
      (the address of x is the first argument).
   3. When bit 4 (up) of +0x28 is set: y is increased by the `_ftol2` of ((delta as a float) times +0x30).
      Otherwise, when bit 8 (down) is set: y is decreased by the same amount.
   4. When bit 2 (left) is set: x is decreased by the `_ftol2` of ((delta as a float) times +0x2C).
      Otherwise, when bit 1 (right) is set: x is increased by it. The additions are 32-bit adds on the
      slots.
   5. When +0x38 is true: x, read back as a sign-extended short, is clamped between 0 and +0x34; then y the
      same way between 0 and +0x36 (the integer clamp of §0).
   6. The object's slot +0x84 with (x, y).
3. Return true.

### 1.3 0x005DB840: `BehaviourAnimScale`, update

0x30 bytes of locals. Width, height, x and y are four locals in 4-byte slots; x and y are **not** given a
value before the loop.

1. Base update; false ends it. Size 0 returns false.
2. For each record: the scalar as in §1.2, kept in a local float; a float **delta** is the scalar times
   +0x14.
3. **When the record's kind is 4 (a sprite):**
   1. 0x004381F0 on the object with (delta, delta).
   2. The object's slot +0x90 reads the size (address of the width first).
   3. When +0x3C is 0xF: the object's slot +0x88 reads the position into x and y.
   4. Otherwise two `int`s: dx is the truncation of (((width minus the original width) divided by 2, as a
      signed division) as a float times the scalar); dy the same from the heights. Both are plain casts.
      Then: bit 4 of +0x3C set — y minus dy; else bit 8 set — y plus dy. Bit 1 set — x minus dx; else bit 2
      set — x plus dx.
4. **Otherwise:**
   1. Slot +0x90 reads the size. Two locals keep the old width and old height.
   2. When +0x28 has bit 4 or bit 8: the height is increased by the `_ftol2` of ((original height as a
      float) times delta times +0x30). When it has bit 1 or bit 2: the width is increased by the `_ftol2`
      of ((original width as a float) times delta times +0x2C).
   3. When +0x38 is true: the width becomes x clamped between 0 and +0x34, and the height becomes y clamped
      between 0 and +0x36 (the source really clamps x and y here, not the sizes; x and y may still be
      unset on the first record).
   4. Slot +0x8C with (width, height). Slot +0x88 reads the position.
   5. When +0x3C is 0xF: half is (the scalar times 0.5), worked out once. x is decreased by the `_ftol2`
      of ((the absolute value of (width − old width)) as a float times half); y by the same from the
      heights. The absolute value is "subtract; when negative, negate" on sign-extended shorts.
   6. Otherwise: when bit 4 of +0x3C is set, y is decreased by the `_ftol2` of (|height − old height| times
      the scalar); when bit 1 is set, x is decreased by the `_ftol2` of (|width − old width| times the
      scalar). The two tests are independent.
5. Both kinds end the same way: when +0x38 is true, x and y are clamped as in §1.2 step 5; then slot +0x84
   with (x, y).
6. Return true.

### 1.4 0x005DBBC0: `BehaviourAnimFade`, update

1. Base update; false ends it. When the group's size is 0 **and** the group object (+0x10 of the group) is
   null, return false.
2. For each record: the alpha is +0x10 passed through one of two in-place helpers, then `_ftol2`, then the
   object's slot +0x74.
   - When +0x24 is 0x10, the minimum of +0x10 and 255.0: +0x10 is tested as less than 255.0; when it is,
     +0x10 is taken, otherwise 255.0.
   - Otherwise the maximum of +0x10 and 0.0: +0x10 is tested as less than 0.0; when it is, 0.0 is taken,
     otherwise +0x10.
3. When the group object is not null: the same value is worked out again and passed to the group object's
   slot +0x80.
4. Return true.

---------------------------------------------------------------------------------------------------

## 2. Subtitles and callouts

### 2.1 0x005D6DE0: `HUDSubtitle` slot 32

One argument, the flow-time pointer; the callee removes it. No exception frame.

Layout used: +0x64 a pointer to an array of four subtitle records of 0xD0 bytes each (at +0x000, +0x0D0,
+0x1A0, +0x270); in a record +0x08 is its text object, +0xB8 the bool "in use", +0xB9 the bool "dying".
+0x68 is the backing object. A file static bool at 0x00829E8C ("was paused", no guard) starts false.

1. When bit 0x08 of +0x60 is clear, return.
2. When all eight bools are false — tested in the order record 0 in use, record 0 dying, record 1 in use,
   and so on — slot +0x90 with (false, true), and return.
3. **Paused** means: the flow manager's state is not 0x20, and 0x0049A980 with 1 (caller cleans up) is not
   0. (The source compares that count as "at most 0"; the game's test is unsigned, so it is
   "equals 0".)
4. When paused: the static becomes true. The backing, when not null, is made invisible. Each record's text
   object, when not null, is made invisible, in order; the last of these calls is a tail jump with the
   argument slot rewritten to 0. ("Make a record visible" is a small member of the record expanded in
   place: the null test and the slot +0x44 call.)
5. When not paused: when the static is true, the backing and the four text objects are made visible in the
   same way. Then 0x005D6CA0 is called on each of the four records in order, with the address of the float
   at +0x18 of the flow-time record. Then the static becomes false.

### 2.2 0x005D82B0: `HUDCallout2` slot 54

One argument, the flow-time pointer; the callee removes it. No exception frame.

Layout used: +0x64 bool "callouts paused"; +0x68 and +0x6C the begin and end of an array of callout
pointers; +0x78 an iterator (a pointer into the array) kept as a member; +0x7C a table of twenty `int`s,
"which kind uses this place", −1 when free. A callout object's kind is the `int` at +0x0C.

1. The iterator is set to the begin. While it differs from the end:
   1. The callout is the pointer it points at. When null, go to step 7.
   2. A local keeps its kind. When "callouts paused" is true and the kind is 9, 1, 3 or 6 (tested in that
      order), go to step 7.
   3. 0x005D6840 on the callout with the flow-time pointer. When it returns false, go to step 7.
   4. 0x005D7340 on the callout, twice (the second is the destructor's own call), then `OperatorDelete`.
   5. The iterator steps back by one pointer, and the array's erase is expanded in place: every pointer
      after the erased place is moved down by one, and the end steps back by one pointer.
   6. With a local bool "others exist" false: for every pointer in the array that is not null and has the
      same kind, the bool becomes true and 0x005D7160 is called on it with (the result of 0x00673EA0, which
      takes no arguments, called on the pointer at +0x28 of the object the callout's first word points
      to; and 0). When the bool is still false, every entry of
      the table at +0x7C that equals the kind is set to −1 (twenty entries).
   7. The iterator steps forward by one pointer.
2. When the array is empty (begin equals end): slot +0x90 with (false, true).

---------------------------------------------------------------------------------------------------

## 3. 0x005C31B0: `HUDDebugInfo`, set the sub-zone text

No arguments. No exception frame. One local buffer of 0x100 characters. The caller is the class's slot 54
(0x005C32E0).

1. 0x006DE9B0 (string copy; caller cleans up) with (the buffer, "Subzone: ", 0x100).
2. The current stream trigger is 0x004B4AE0 (no arguments). When null, go to step 6.
3. The trigger's name, a small member expanded in place and used twice: the byte at +0x34 of the trigger is
   an index; when it is 0xFF there is no name; otherwise the table is the first word of what 0x004B4A60
   with 1 returns, the entry is the pointer at (index times 4) in it, and the name is the first word of the
   entry (no name when the entry is null).
4. First use: when there is an entry and its name is not null, 0x006DEA00 (string append; caller cleans up)
   with (the buffer, the name, 0x100).
5. Second use: the package is `FindEntryByName` with (the name or null, 1). When it is not null:
   0x004B6D90 on it gives its prerequisite; when that is not null, " / " is appended and then the first
   word of the prerequisite (its name); then 0x004B6D90 on the prerequisite, and when that is not null the
   same two appends again.
6. The text object at +0x88: slot +0x9C with (the buffer, 0, true).

---------------------------------------------------------------------------------------------------

## 4. 0x0043B260, 0x0043B660, 0x0043B870: not in the material

These three are filed under `HUDElement2` because its functions call them, but they belong to the image
streamer, the object `HUDElement2` keeps at +0x5C (0x270 bytes; constructor 0x0043BC60, destructor
0x0043BDD0). The material's game-object layer only declares that class by name; its source is not there.
From the game alone, briefly:

- 0x0043B870 (one bool argument, callee removes it) is the streamer's update. It switches on a state at
  +0x218 (seven values, table at 0x0043B9C8) and, when the argument is false, calls 0x0043B260 on three
  0x18-byte sprite slots starting at +0x21C.
- 0x0043B260 is one sprite slot's fade step: +0x08 "in use", +0x0C a state (1 fading in, 2 fading out),
  +0x12 the alpha, +0x13 the greatest alpha, +0x14 the step.
- 0x0043B660 (a bool, a 16-bit inventory number and a pointer; callee removes 12 bytes) looks a sprite up in
  an inventory and gives it to the slot's front-end object, or takes it away again.

A page for them would have to be written from the game only.

---------------------------------------------------------------------------------------------------

## 5. `ErrorHandlerHUD`

Layout used (object offsets): +0x64 the listener part; +0x68 the system dialog; +0x6C the dialog's stored
state; +0x70 bool "an error is waiting"; +0x71 bool "the error is being shown"; +0x74 the error index;
+0x78 the error's key; +0x7C bool "a controller unplug is waiting". Keys: 0xE1 is the drive error, 0xE2
the unplugged controller.

### 5.1 0x005C3930: show the error dialog

No arguments. No exception frame.

1. When the index is less than 0, or the key is 0, return (tested in that order).
2. **Key 0xE1:**
   1. The loading screen is element 0x4E of the HUD manager. When it is not null and its "active" bit is
      set: its slot +0x94 with (false, false).
   2. 0x005D9F50 on the dialog with ("ResetLastDriveError();", "ResetLastDriveError();", the empty text at
      0x0072FC64, the same empty text).
   3. The message is the pointer at (index times 4) in the table at 0x007D5890.
      `SystemDialogBox::OpenSystemDialog` on the dialog with (0, the message, true, 8, "[RETRY]", 0, 0, 0).
3. **Key 0xE2:** only when the index is greater than 0, and not both of: the byte at 0x00822C14 is not 0
   and the flow manager's state is 0x10. Then `SystemDialogBox::OpenSystemDialog` with (0,
   "[NO_CONTROLLER_FOUND]", true, 8, 0, 0, 0, 0). The game shares the call instruction between the two
   keys.
4. Any other key does nothing in step 2 or 3. In every case that reached step 2: the index becomes −1 and
   "the error is being shown" becomes true.

The two-way switch is compiled as "subtract 0xE1, test for zero; subtract 1, test for zero".

### 5.2 0x005C3B40: the notification

`this` is the listener part (object offsets minus 0x64). Arguments (key, record); the callee removes 8
bytes. No exception frame. 0x18 bytes of locals.

1. The dialog is fetched (0x005D9BA0, no arguments) and stored at +0x68. When null, return.
2. **Key 0xE1.** The value is the record's `int`. The class's "an error was notified" member is expanded in
   place: when "being shown" is true, +0x6C takes the result of 0x005DAD20 on the dialog with +0x6C, and
   "being shown" becomes false; then the index takes the value, "waiting" becomes true, "being shown"
   becomes false, and the key member takes 0xE1 — stored in that order.
3. **Key 0xE2.** A local bool **unplugged** is whether the record's `int` equals 1. These are read into
   locals first: the presentation manager (pointer at 0x00822C18), the map HUD (0x00827514), the flow
   manager, the HUD manager, the data broker, the tutorial manager (0x00823508), the object at 0x0080ECF4,
   the camera manager (0x008251A8), and a screen-effects pointer that starts null. When the HUD manager is
   not null, element 0x4E is fetched (and not used) and the screen-effects pointer becomes element 0x4B.
4. When unplugged, the unplug is **put off** — "a controller unplug is waiting" becomes true and the
   function returns — as soon as one of these holds, tested in this order:
   1. the flow manager's sub-state is not 1;
   2. its state is neither 0x40 nor 0x80;
   3. the `int` at +0x270 of the object at 0x0080ECF4 is not 0, the state is 0x40 and the next state is
      also 0x40;
   4. the byte at +0x90 of the object whose pointer is at 0x008234F4 is not 0;
   5. element 0x4E has its "active" bit set;
   6. element 0x48 does not have its "active" bit set, the screen-effects pointer is not null, and
      0x005CC150 on it with 2 is true;
   7. the sign bit (0x80) of the HUD manager's byte at +0x58 is set;
   8. bit 0x40 of that byte is set, the element 0x005A53C0 returns (called on the HUD manager) has its
      "visible" bit clear, the map HUD is not null, and its bytes at +0x163 and +0x162 are both 0;
   9. the map HUD is not null and 0x005A9840 on it with false is true;
   10. the map HUD is not null and its `int` at +0x168 is not −1;
   11. the data broker's `int` for key 0x9A is 1;
   12. 0x004F1D60 (no arguments) is false;
   13. 0x004F1CA0 on the presentation manager is true;
   14. the byte at 0x00822C1C is not 0;
   15. 0x004F1C80 on the presentation manager with 2 is true and the data broker's `int` for key 0x9B
       is 1;
   16. the tutorial manager is not null, its `int` at +0x10 is not 0, and 0x004F7680 on it is false;
   17. the camera manager is not null, 0x0055F0B0 on it is true, and 0x004F1C80 on the presentation
       manager with 1 is false.
5. When unplugged and none held: the not-expanded "an error was notified" member 0x005C3A00 is called on
   the object (the listener minus 0x64) with (0xE2, the record's `int`).
6. When not unplugged and "a controller unplug is waiting" is true: it becomes false, and 0x004F75F0 with
   false is called on the tutorial manager (its pointer read again from 0x00823508).
7. Any other key returns.

The material has a third branch for "unplugged" after step 6; it can never be reached and is not in the
game.

---------------------------------------------------------------------------------------------------

## 6. `HUDImageDisplay`

Layout used: +0x64 the listener part (table 0x00753A30; main table 0x00753A3C); +0x68 the sprite being
shown; +0x6C an object group; +0x70 a fade behaviour; +0x74 and +0x78 two `int` timers; +0x7C the current
image number, −1 for none.

### 6.1 0x005C41E0: slot 61, the object for an image number

One argument; the callee removes it. Returns a pointer.

A name pointer starts null. For image numbers 0 to 5 a jump table (0x005C428C) picks a text, which is
passed through 0x004C0D70 (one argument): 0 "DL_HUDImage_LeftArrow", 1 "DL_HUDImage_RightArrow", 2
"controllerSprite_R", 3 "controllerSprite_L1", 4 "controllerSprite_R1", 5 "scarfaceSprite". Any other
number leaves the null. The result is `FindObjectByName` of that. Cases 0 to 4 each have their own find
call and return; case 5 and the default share one.

The game's text for image 5 differs from the material's.

### 6.2 0x005C4330: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x00716363.

1. `HUDElement2::HUDElement2` with both arguments. The `SubscriberInterface` table (0x0073D484) at +0x64.
2. The class's two tables. +0x68, +0x6C, +0x70, +0x74 and +0x78 become 0 and +0x7C becomes −1. (In the
   game the main table is stored, then the listener table, then the six members; the two arguments of the
   allocation in step 3 are pushed before these stores.)
3. The group: `AllocateInHeap` with (0x18, 0x16); state 0. When that gives memory, the group's constructor
   0x005DBED0 with (1, 7); otherwise null. The result is stored at +0x6C, and 0x004073F0 (empty the group)
   is called on it without a null test.
4. The fade behaviour: `OperatorNew` of 0x3C bytes; state 1. When that gives memory, the constructor
   0x005DAF00 with (the group, 2, 1, 1) and the result is stored at +0x70; otherwise +0x70 is set to 0.

---------------------------------------------------------------------------------------------------

## 7. 0x005A6A90: `HUDManager2` slot 2, update

Three arguments (flow-time pointer, state, phase); the callee removes 12 bytes. Exception frame with
handler 0x00715C88, for a scoped tracking object whose constructor and destructor are the empty function
0x005E1BB0 (called with 6 at the start, and with nothing at the end).

Layout used: +0x08 and +0x0C begin and end of the element array; +0x18 and +0x1C begin and end of the
permanent element array; +0x48 the current modal's number, −1 for none; +0x4C the next modal's number; +0x58
a flag byte whose bit 0x80 is "a modal transition is running".

1. When bit 0x80 of +0x58 is set:
   - when +0x48 is not −1: `HUDManager2::ToggleModal` with (+0x48, −1.0);
   - otherwise, when +0x4C is not −1: the element for +0x4C is fetched (0x005A52B0); bit 0x80 is cleared;
     +0x4C becomes −1; the element's slot +0x8C with (true, true, true); its slot +0x90 with (true, true).
2. The element count is taken (end minus begin, shifted right by 2). The player-profile manager is
   0x004F1010 (no arguments). The elements are updated when 0x004F0F80 on it is true, or its byte at +0x32
   is not 0, or 0x004F0FF0 on it is true, or the byte at 0x00822C14 is not 0 — tested in that order,
   stopping at the first that holds.
3. When they are: for each element pointer that is not null, its slot +0x80 with the flow-time pointer.
4. The permanent elements, always: the same loop over the second array.

---------------------------------------------------------------------------------------------------

## 8. The meter family

### 8.1 Layout used

`HUDMeterWithIcon`: +0x64 the listener part; +0x68 the meter; +0x6C the meter's name; +0x70 the layer;
+0x74 the layer's name; +0x78 the icon; +0x7C the icon's name; +0x80 and +0x84 the keys of the value and
of the greatest value; +0x88 the meter's alpha, a float; +0x8C, +0x90, +0x94 red, green and blue, `int`s.

The meter object's virtual slots: +0x04 set the value (a float); +0x08 force the value (a float); +0x0C
get the value (float result); +0x10 set the greatest value; +0x14 get the greatest value; +0x18 update
(flow-time pointer); +0x1C bool "is updating"; +0x24 initialise (a name); +0x28 set alpha (a float);
+0x2C set colour (three `int`s).

**The base's "update the element", expanded in place** in §8.8 and §8.10: when bit 0x01 of +0x60 is set or
+0x28 is not −1 — 0x005A3990 with the flow-time pointer; then, when the meter's slot +0x1C is true, the
meter's slot +0x18 with the flow-time pointer, otherwise bit 0x01 of +0x60 is cleared.

**The base's "set the meter value", expanded in place** in §8.6: the meter's slot +0x08 when the bool is
true, otherwise its slot +0x04, with the float; then bit 0x01 of +0x60 is set.

`HUDHeatMeter` adds: +0x98 the meter's 3D object; +0x9C the pulse behaviour; +0xA0 bool "pulse"; +0xA4
the pulse level; +0xA8 the kind (0 cops, 1 gangs); +0xAC the display time; +0xB0 the elapsed time.

`HUDHealth` adds: +0xA0 bool "flash the highlight"; +0xCC a fade animation object (its slot +0x04 is
update, slot +0x08 is play with one bool; 0x005DB220 sets its from-value, to-value and duration); +0xF0 and
+0xF4 two object groups; +0x100 the pulsing state (0 none, 1 finish this pulse, 2 pulse on); +0x104 bool
"shows vehicle health"; +0x105 bool "below the pulsing ratio".

`HUDBalls` adds: +0x98 a text object; +0x9C the meter's 3D object; +0xA0 the pulse behaviour; +0xA4 a bool;
+0xA8 a float level.

`HUDNPCHealthMeter` adds: +0xA0 and +0xA4 the icon numbers; +0xA8 bool "is a foe"; +0xB4 the meter's text
object; +0xC0 bool "is a distance meter"; +0xC1 bool "reversed"; +0xC4 and +0xC8 two script handles (objects
A and B).

### 8.2 0x005C6C10: `HUDHeatMeter` slot 59, create the meter

No arguments. Exception frame with handler 0x007164E6.

1. `OperatorNew` of 0x24 bytes; state 0; when not null the `GenericP3DMeter` constructor 0x005A2390,
   otherwise null. State −1. The result is used without a null test.
2. On the new meter: slot +0x24 with +0x6C; slot +0x28 with +0x88; slot +0x2C with (+0x8C, +0x90, +0x94).
   +0x68 takes the meter.
3. +0x98 takes `FindObjectByName` of +0x6C, converted with the run-time checked cast from `ScriptObject` to
   `FEP3DObject`.
4. A local byte takes that object's alpha (its slot +0x9C with the byte's address).
5. The pulse description: the object; null; 0.5; (alpha minus 50); 255; alpha; zero for each of the three scale values; 1.0. (The
   null is stored before the alpha is read.)
6. A new `BehaviourAnimPulse` (§0); state 1 around the construction. The result, or null, goes to +0x9C.

### 8.3 0x005C8C00: a gang member is hassling the player

No arguments; returns a bool. Exception frame with handler 0x00716594, used only while the statics are
made.

1. Four function statics, `int`s, with guard bits 0x1, 0x2, 0x4 and 0x8 in the word at 0x008288EC: at
   0x008288E8, 0x008288E4, 0x008288E0 and 0x008288DC. Each is the C library's text-to-integer function
   (import at 0x0072F1F0; the import's address is read into a register once at the top) applied to
   0x00491F50 with, in order, "ECDTRegister_Gang_State", "ECDTGangMemberState_IDLE",
   "ECDTGangMemberState_INTIMIDATED", "ECDTGangMemberState_FLEE_FROM_COPS". The exception state is 0, 1,
   2 and 3 while each is made.
2. The gang-member set is 0x004BF5D0 on the static script pointer at 0x0082FEC8 with the word at
   0x0082FECC. Its count is the 16-bit value at +0x38, sign-extended; its array of pointers is at +0x30.
3. For an index from 0 while it is less than the count (the index is used sign-extended from 16 bits):
   - the entry; null skips;
   - 0x00574010 on it gives its AI behaviour; null skips;
   - `AIBehavior::GetDecisionTreeRegister` with the first static; when the result differs from all three
     other statics (compared in the order second, third, fourth), return true.
4. Return false.

### 8.4 0x005C8D80: `HUDHeatMeter` slot 54, update the element

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. Go on only when bit 0x01 of +0x60 is set, or bit 0x08 is set and the element's own slot +0xDC returns
   true (called through the table).
2. 0x005A3990 with the flow-time pointer.
3. When the meter's slot +0x1C is true: the meter's slot +0x18 with the flow-time pointer, and go to
   step 8.
4. The **ratio** is the meter's value (slot +0x0C) divided by its greatest value (slot +0x14); the value is
   stored to a local first and the division is "greatest into value" reversed. A local bool **show** is
   false.
5. When the element's slot +0xA8 is false, or the flow manager's byte at +0x177 is not 0: the elapsed time
   becomes 0, slot +0x94 with (false, false), and go to step 8.
6. Otherwise:
   - when the ratio is greater than 0.8 (0x007303C8), show is true;
   - when the kind is 0: show becomes true when any of four sets has a 16-bit count (+0x38) greater than
     0. The sets are 0x004BF5D0 on the static script pointers at 0x0082FEA0, 0x0082FEA8, 0x0082FEB0 and
     0x0082FEB8, each with the word 4 bytes after it; the fourth is fetched and tested twice, as the
     source has it;
   - when the kind is 1: show becomes true when §8.3 returns true;
   - a local bool **override** is true when 0x0063ED90 (no arguments) is true or, failing that, 0x00461D40
     is true.
7. Then:
   - when show is true and override is false: slot +0x94 with (true, false);
   - otherwise, when the "visible" bit of +0x60 is set: when the elapsed time is not less than the display
     time, or override is true and (the elapsed time times 5.0) is not less than the display time — the
     elapsed time becomes 0 and slot +0x94 with (false, false); otherwise the elapsed time becomes (the
     float at +0x08 of the flow-time record plus the elapsed time).
8. The element's slot +0xF8 (no arguments). Then, when +0xA0 is true or the pulse behaviour's slot +0x04
   returns false: the pulse behaviour's slot 0 with the flow-time pointer, and bit 0x01 of +0x60 is set.

### 8.5 0x005C6F90: `HUDFrontMeter` slot 35, set enabled

Three bools; the callee removes 12 bytes; returns a bool.

1. 0x005A3AF0 (the base's version) with (the first argument, false, false). When it returns true, return
   true.
2. When the first argument is true: the data broker is fetched once; subscribe for key 0x89, then for key
   0xE0; then, when the broker's `int` for key 0x89 is greater than 0 (signed), slot +0x90 with (true,
   true).
3. Otherwise: unsubscribe for key 0x89 and then for key 0xE0; the broker is fetched afresh for each.
4. Return false.

### 8.6 0x005C7140: `HUDFrontMeter` slot 60, set the meter value

`(float value, bool force)`; the callee removes 8 bytes.

1. **When the value is not less than 0.0:**
   1. The layer (+0x70), when not null: its slot +0x80 with 255.
   2. The base's "set the meter value" (§8.1) with (value, force).
   3. When the meter's value (slot +0x0C) is greater than 0.0, and its value (fetched again) divided by its
      greatest value is not greater than 0.2 (0x007495EC): when `Con::evaluate` of
      "HUD_IsFrontAttackBeepingAllowed();", made a bool by 0x004C05C0, is true, the sound "beeper_start".
2. **Otherwise:** the layer, when not null: slot +0x80 with 120. The base's "set the meter value" with
   (0.0, force). The sound "beeper_stop".

### 8.7 0x005C7A40: `HUDHealth`, the notification

`this` is the listener part. (key, record); the callee removes 8. No exception frame. The switch is on
(key minus 0x25) through a byte table at 0x005C7D0C (0x53 entries) and a jump table at 0x005C7CF4: keys
0x25, 0x26, 0x27, 0x28 and 0x77 have cases; every other key returns.

- **Key 0x77 (the player entered or left a vehicle).** The data broker is fetched into a local B.
  - When the record's `int` is 0: "shows vehicle health" becomes false; slot +0xF4 with (the broker's
    `int` for key 0x26, as a float); slot +0xF0 with (the broker's `int` for key 0x25 as a float, true);
    for both reads the broker is fetched afresh. Then on B: unsubscribe 0x27, unsubscribe 0x28, subscribe
    0x25, subscribe 0x26.
  - Otherwise: "shows vehicle health" becomes true; slot +0xF4 with the broker's float for key 0x28; slot
    +0xF0 with (the broker's float for key 0x27, true). Then on B: unsubscribe 0x25, unsubscribe 0x26,
    subscribe 0x27, subscribe 0x28.
  - Then, when the icon (+0x78) is not null: 0x00438190 on it with B's `int` for key 0x78, and its slot
    +0x44 with true.
- **Key 0x25 (health).** Only when "shows vehicle health" is false:
  1. slot +0xF0 with (the record's `int` as a float, false);
  2. 0x00402A40 (caller cleans up; three floats; true when the absolute difference of the first two is
     not greater than the third) with (the record's word read as a float, the meter's value, 0.00001).
     When it returns false, "flash the highlight" becomes true. The 0.00001 is pushed before the meter is
     asked for its value;
  3. 0x005DB220 on the fade animation (+0xCC) with (0.0, 150.0, 250.0, 0); then its slot +0x08 with true.
- **Key 0x27 (vehicle health).** Only when "shows vehicle health" is true: the same test as step 2 comes
  first; then slot +0xF0 with (the record's float, false); then step 3 (the game jumps into the code of
  key 0x25 for it).
- **Key 0x26.** When the record's `int` is greater than 0: slot +0xF4 with it as a float.
- **Key 0x28.** When the record's float is greater than 0.0: slot +0xF4 with it.

### 8.8 0x005C7D60: `HUDHealth` slot 54, update the element

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. Go on only when bit 0x01 of +0x60 is set; or bit 0x08 is set and the element's slot +0xDC is true; or
   bit 0x04 is set and its slot +0xE0 is true.
2. The base's "update the element" (§8.1).
3. "Below the pulsing ratio" becomes whether (the meter's value divided by its greatest value) is less
   than 0.3 (0x00753CF0).
4. By the pulsing state:
   - 0: when below, the state becomes 2;
   - 1: 0x005C6880 with the flow-time pointer; then, when below, the state becomes 2; otherwise, when
     0x005C6920 (no arguments) is true, the state becomes 0;
   - 2: 0x005C6880 with the flow-time pointer; then, when not below, the state becomes 1.
5. When "flash the highlight" is true: the fade animation's slot +0x04 with the flow-time pointer. When
   0x0041F630 on the animation ("is playing") is false:
   - a local byte takes the alpha of the first object of the group at +0xF4 (0x005DB360 on the group with
     0 gives the record; the object's slot +0x78);
   - when it is 150 or more (unsigned): 0x005DB220 with (150.0, 0.0, 550.0, 0), then slot +0x08 with
     true; otherwise "flash the highlight" becomes false.

### 8.9 0x005C7EF0: `HUDBalls`, the constructor

`(name, allocator)`; the callee removes 8 bytes. Exception frame with handler 0x00716533.

1. `HUDMeterWithIcon::HUDMeterWithIcon` with both arguments; state 0. The tables 0x00753E6C and, at +0x64,
   0x00753E64. +0x98, +0x9C and +0xA0 become 0, the byte +0xA4 becomes 0, +0xA8 becomes −1.0.
2. +0x9C takes `FindObjectByName` of "SC_ballsMeterMesh", through the checked cast from `ScriptObject` to
   `FEP3DObject`. +0x98 takes `FindObjectByName` of "Rage_Available", through the checked cast to
   `FETextObject`; it is made invisible.
3. A byte takes the alpha of +0x9C (its slot +0x9C). The byte lives in the second argument's stack slot
   (the allocator's); the first argument's slot later holds the result of the allocation in step 5. The
   five arguments of the first find-and-cast are pushed before the member stores of step 1.
4. The pulse description: +0x9C; +0x98; 0.5; (alpha minus 50); 255; alpha; zero for each of the three scale values; 1.0.
5. A new `BehaviourAnimPulse`; state 1. The result, or 0, goes to +0xA0. Return `this`.

### 8.10 0x005C83E0: `HUDNPCHealthMeter` slot 54, update the element

One argument; the callee removes it. No exception frame. Objects A and B are always read through
`LookUpHandle` of +0xC4 and +0xC8, afresh at every use.

1. When bit 0x01 of +0x60 is clear, return.
2. **When "is a distance meter" is false and A is not null:** when the player's pointer (0x00825A78) is
   not null and A equals it, 0x005C7740 with (A, null).
3. **Otherwise, when "is a distance meter" is true and A and B are both not null:**
   1. The distance is the length of (A's position minus B's position); positions are at +0x64; the squares
      are summed z, then y, then x.
   2. The greatest distance is the data broker's `int` for key 0x82, as a float.
   3. The distance is clamped by a call, not in place: 0x00402990 (caller cleans up; three float pointers;
      float result) with (the address of the distance, the address of a local 0.0, the address of the
      greatest distance).
   4. The data broker (fetched afresh) posts the clamped distance as a float for key 0x81.
   5. 0x005C7740 with (A, B).
   6. When the text object (+0xB4) is not null: its slot +0x9C with (the string 0x00437A40 makes from three
      values — the clamped distance through 0x00437550, the empty text 0x0072FC64, and the one-letter
      text "m" at 0x00754520 — then 0, then true).
   7. The meter's colour (slot +0x2C); "the distance" here and in step 6 is the clamped one, read back
      from the slot the unclamped distance was in. The third colour value, 0, is pushed once before the
      tests. When "reversed": when (the greatest times 0.4) is less than the
      distance, (0, 150, 0); otherwise, when (the greatest times 0.2) is less than it, (150, 100, 0);
      otherwise (100, 0, 0). When not reversed: when (the greatest times 0.8) is less than the distance,
      (100, 0, 0); otherwise, when (the greatest times 0.4) is less than it, (150, 100, 0); otherwise
      (0, 150, 0). Each test loads the greatest distance first, multiplies, and compares against the
      distance in memory.
4. The base's "update the element" (§8.1).

### 8.11 0x005C8730: `HUDNPCHealthMeter` slot 31, make the restore data

No arguments.

1. `AllocateInHeap` with (0x1C, 7); when not null, `HUDNPCHealthRestoreData::HUDNPCHealthRestoreData` on
   it; otherwise null. The result R is used without a null test.
2. R+0x08 takes +0xA0 and R+0x0C takes +0xA4. Three one-bit fields in the byte R+0x18: bit 0 takes "is a
   foe", bit 1 "is a distance meter", bit 2 "reversed", each inserted with the "exclusive-or, mask,
   exclusive-or" shape a bit-field assignment gives.
3. When A is not null, R+0x10 takes A's id (the `int` at +0x10 of A); when B is not null, R+0x14 takes B's
   id.
4. +0x4C takes R. The function ends with a tail jump to `HUDElement2`'s slot 31, 0x005A40D0.

---------------------------------------------------------------------------------------------------

## 9. `NumericTextField`

Not an element. Table 0x0074E7EC. Size 0x60. Layout: +0x04 the text object; +0x08 the current value; +0x0C
the difference still to count; +0x10 the target value; +0x14 bool "counting"; +0x15 bool "a sound is
due"; +0x18 the prefix text; +0x1C the suffix text; +0x20 fifteen `int` digits; +0x5C the last place
changed.

Helpers: 0x004C0CE0 turns an `int` into text (caller cleans up). The length of a text is always counted in
place. **The number of places of a value**, a member expanded in place almost everywhere: the length of
its text, less 1 when the value is negative (0x005A6C10 is the same member, not expanded). 0x005A6C40 with
(a number, a place) gives that digit; 0x005A6C90 with (a place, a step) changes the digits from that place
on; 0x005A6DA0 returns the number the fifteen digits spell.

**"Write the text"**, expanded in place: when the text object is not null, its slot +0x9C with (0x00437A40
of (the value, the prefix, the suffix), 0, true).

### 9.1 0x005A6E10: build the digits

No arguments; returns a bool. No exception frame.

1. The text of the current value; its length L. When L is 15 or more, return false.
2. The fifteen digits are set to 0, lowest offset first.
3. The first place used is (15 − L). The number of places P of the difference (+0x0C); the first place to
   scramble is (15 − P). A two-character local buffer starts as two zero bytes.
4. For i from (15 − L) while less than 15: the buffer's first character takes the text's character at
   (i − (15 − L)); the digit at i takes the C library's text-to-integer of the buffer. When i is greater
   than (15 − P): a random number from 1 to 9 is added to the digit.
5. Return true.

The random number is the ranged random helper expanded in place on the generator whose pointer is at
0x00831660: its first word becomes ((itself and 0xFFFF) times 0x9069) plus (itself shifted right by 16);
its second word becomes ((itself and 0xFFFF) times 0x4650) plus (itself shifted right by 16); the draw is
(the first word shifted left by 16) plus (the second word and 0xFFFF); the result is (the draw modulo 9,
unsigned) plus 1.

### 9.2 0x005A6F60: slot 1, update

One argument (the flow-time pointer, not used); the callee removes it. No exception frame.

1. C is 0x005A6DA0 (the number the digits spell); T is the target.
2. **When C equals T and +0x5C is not greater than 0:** the current value takes C; the difference becomes
   0; "counting" becomes false; "write the text" with C. Then, when "a sound is due" is true: the prefix is
   compared with the one-character text "$" (0x0074C928) by a two-byte compare in place; equal plays the
   sound "cash", otherwise "drugs"; "a sound is due" becomes false. Return.
3. **Otherwise** a place S is chosen:
   - When the difference is greater than 0 and the places of T are more than the places of C: S is the
     places of C (worked out again). 0x005A6C40 is called with (T, S) and its result dropped, then with
     (C, S); when that digit is 9 or more and S is less than the places of T (here by the call
     0x005A6C10), S goes up by 1.
   - Otherwise: S is the larger of the places of T and the places of C — the places of T are tested as
     less than the places of C; when they are, the places of C are taken, otherwise the places of T. Then
     the digits of T and of C at S are fetched (two calls of 0x005A6C40), and while they are equal and S is
     greater than 0: S goes down by 1 and both digits are fetched again. Inside the loop the digit member
     is expanded in place: the text of the number, its length; when S is greater than the length the digit
     is 0; otherwise it is the text-to-integer of a two-character buffer holding the character at (length
     − S). The two expansions use two separate two-character buffers, and the second reads C back from
     the local it was saved in at the top. Before the loop the places of C are worked out first and the
     places of T second.
4. 0x005A6C90 with (S, 1 when the difference is greater than 0, otherwise −1). +0x5C takes S.
5. "Write the text" with a fresh 0x005A6DA0. The sound "counter_click". "A sound is due" becomes true.

---------------------------------------------------------------------------------------------------

## 10. `HUDLoadingScreen`

Layout used: +0x5C the base's image streamer; +0x64 the listener part; +0x68 a second ("surrogate")
streamer; +0x6C its swap time, a float; +0x70 three dot objects; +0x7C a text object; +0x84 the hint text
object; +0x88 a 16-bit inventory number; +0x8A a 16-bit resource-list number; +0x8C the current dot; +0x90
the elapsed time, a float; +0x94 a flag byte (bit 0x01 "fading out", bit 0x02 "deactivating").

Statics: the byte at 0x00822C02 is "the opening sequence is on"; the byte at 0x00829E58 is "the hint text
has finished loading"; the `int` at 0x00829E54 is the class's allocator choice.

### 10.1 0x005D60D0: slot 54, update the element

One argument; the callee removes it. No exception frame.

1. 0x005A3990 with the flow-time pointer. When bit 0x01 of +0x60 is clear, return.
2. 0x005D5FE0 (update the streamers) with the address of the float at +0x08 of the record. False returns.
3. When the opening sequence is not on and the hint text has finished loading: a local byte takes the hint
   text's alpha (slot +0x78). When bit 0x02 of +0x60 is clear and the alpha is 0: the key is
   `Con::evaluate` of "GetLoadingScreenHintTextBibleKey();"; the hint text's slot +0x74 with 145; its slot
   +0x9C with (the key, 0, 0); then `Con::evaluate` of "RemoveCodeBlock('script/gui/hints.cs');".
4. The elapsed time becomes itself plus the float at +0x08 of the record (the member is loaded first).
5. **When it is not less than 500.0** (0x00750FA8):
   - when "fading out": the three dots get alpha 0 (slot +0x74), the bit is cleared, the current dot
     becomes 0, the elapsed time becomes 0;
   - otherwise, when the current dot is 2: the elapsed time becomes 0 and "fading out" is set;
   - otherwise: the current dot's object gets alpha 255, the current dot goes up by 1, and the elapsed
     time becomes 0.

   Return in all three.
6. A local float is the elapsed time times 0.002 (0x0073C460; the source divides by a constant 500.0). The
   text object at +0x7C gets alpha 255.
7. When "fading out": one byte, the `_ftol2` of ((1.0 minus the fraction) times 255.0), is given to all
   three dots. Otherwise the current dot gets the `_ftol2` of (the fraction times 255.0).
8. When "deactivating" is set and 0x006E9EB0 on the object whose pointer is at 0x0085CE58 is false: the
   bit is cleared and slot +0x90 with (false, true).

### 10.2 0x005D62E0: make or destroy the streamers

One bool argument, **destroy**; the callee removes it. No exception frame. The function has a frame
pointer and aligns its stack to 8 bytes; 0x124 bytes of locals.

A local bool takes "the opening sequence is on" at the top.

**When the streamer (+0x5C) is null and destroy is false:**

1. The allocator-choice static becomes 0.
2. `AllocateInHeap` with (0x270, 1). When not null, the streamer constructor 0x0043BC60 with
   ("./frontend/AbstractImages/", "default", 1, false, 0, false, 0); otherwise null. Stored at +0x5C.
3. 0x0043B600 on it with ("HUDLoadingSprite", true). 0x0043B3C0 on it with ("LP_HUDLoadingSpr1",
   "LP_HUDLoadingSpr2", "LP_HUDLoadingSpr3", 255).
4. The game tests the static of step 1 against 1 although it has just been set to 0; the "equals 1" side
   skips step 5.
5. (Static not 1.) When the opening sequence is on, go to step 8. Otherwise the surrogate:
   `AllocateInHeap` with (0x270, 1), constructor with ("./frontend/AbstractImages/", "default", 3, false,
   0, true, "surrogateInv"), stored at +0x68. A random number R from 0x00401330 with (1, 9) (caller cleans
   up). For c from R while less than (R + 3): a 32-character local gets the formatted print of
   "loading_Image_%i" with c, and 0x0043B600 on the surrogate with (that text, whether c equals 1). Then
   0x0043B3C0 on the surrogate with ("LP_HUDSurrSpr1", "LP_HUDSurrSpr2", "LP_HUDSurrSpr3", 125), and the
   swap time becomes 0.
6. (On the "equals 1" side the opening-sequence test is made here instead, and "on" also goes to step 8.)
7. The hint text: the "finished loading" static becomes false. +0x88 takes 0x0047E690 with
   "HintsTextBible". +0x8A takes 0x0047FCE0 with ("HintsTextBible", "default", the result of 0x004B4400).
   A two-character local: the byte at 0x007F5A6C (the language letter) and a zero. A 256-character local
   that starts as "textbible/HINTS_textbible_" with the rest zeroed; the language text is appended to it
   (0x006DEA00 with a size of 0x100), then ".p3d". Then, all with the 16-bit number at +0x8A first:
   0x0047FD90 with the file text; 0x0047FD90 with "script/gui/hints.cs"; 0x0047F3C0 with (the function
   0x005D5F20, 0); 0x004801D0. All of these are plain functions and the caller cleans up: nothing pushed
   from the 0x0047E690 call on is removed until one adjustment of 0x44 bytes just before the argument of
   0x004801D0 is pushed. Return.
8. The "finished loading" static becomes true. Return.

**When the streamer is not null and destroy is true:**

1. The streamer is destroyed (0x0043BDD0, then `OperatorDelete`) and +0x5C becomes null.
2. When the opening sequence is not on: 0x0047FB70 with the 16-bit number at +0x88.
3. When the surrogate is not null: it is destroyed the same way and +0x68 becomes null.
4. The data broker posts false for key 0xCE.

In the two other cases (null with destroy, not null without) nothing happens.

---------------------------------------------------------------------------------------------------

## 11. 0x005BD420: `HUDTapePlayer` slot 59, handle a button press

One argument, the button number; the callee removes it. No exception frame. 12 bytes of locals.

The material's function for this slot is in the second modal overlay source, not in the tape player's own
file, and is a plain switch that calls one small member per button. In the game two of those members are
expanded in place — "move the cursor" (five copies in all) and "resize the menu" (once, for button 3) —
which is why the function is 1,092 bytes.

Layout and statics used: +0xA4 the mix menu client; +0xA8 the library menu client. Class statics: the
current menu client, a pointer at 0x00828960 (**M** below); the current scroll bar, a pointer at 0x00828964
(**B**); the expanded mix's number, an `int` at 0x007D5C9C that starts at −1 (**E**). On a menu client:
virtual slot +0x08 is "up" and +0x0C "down", each with (a bool, a sound name); slot +0x1C returns the
selected item's data; slot +0x20 with a number returns that item's data; +0x28 and +0x38 are two `int`s
whose sum is the selected data number, +0x38 alone being the number of the topmost item shown; 0x005DBF70
on it returns its count of data. An item-data record of the tape player has the mix number at +0x08, the
song's text number at +0x0C and the song's place in the mix at +0x10.

A jump table of eleven entries at 0x005BD838 picks the case; numbers above 10 return.

**"Move the cursor", as expanded** (direction up or down): M and B are read from the statics; when M is
not null, B is not null and 0x005DBF70 on M is not 0 — M's slot +0x08 (up) or +0x0C (down) with (false,
"toggle"); B's +0x14 takes M's +0x38; 0x005C4D90 on B with (M's +0x28 plus M's +0x38); and 0x005BA0A0 on
the element with M (set the detail panel).

- **Button 0:** move the cursor up. **Button 1:** move the cursor down. Each is its own full copy.
- **Button 2:** 0x005BD150 with 0.
- **Button 3:** "resize the menu" for the "contract" size, in the steps below.
- **Buttons 4, 5 and 6:** 0x005BA5E0, 0x005BD130 and 0x005BA590, no arguments.
- **Buttons 7 and 8:** 0x005BCAB0 with 0 and with 1. **Buttons 9 and 10:** 0x005BA440 with 1 and with 2.

### 11.1 Button 3, step by step

Locals: a bool **expanded**; an `int` **wanted**, the mix number; an `int` **before**, the old topmost
number; and a bool **moved**, which lives in the function's argument slot.

1. When M equals the library menu client (+0xA8), or M is null, return (tested in that order).
2. The selected data D is M's slot +0x1C, converted with the run-time checked cast from
   `GenericMenuItemData` to `HUDTapePlayer::HUDTapePlayerMenuItemData`. Wanted is D's mix number. When
   wanted differs from E, return; when E is −1, return. (The source's test has a third part, for the
   "expand" size; nothing of it is left here.)
3. Before is the mix menu client's +0x38. A bool **top was a mix**: the mix menu client's slot +0x20 with
   before gives a record, and the bool is whether that record's place in the mix (+0x10) is −1. Expanded
   becomes false. (The source also reads the menu's selected place into a local that is never used; no
   call is left for it.)
4. The menu data is rebuilt by 0x005BC8F0 on the element, whose second argument, 1, is pushed before the
   tests:
   - when D's song text number (+0x0C) is −1 and wanted differs from E (read again): 0x005BC8F0 with (D's
     mix number read from the record again, 1); E takes wanted; expanded becomes true;
   - in every other case: 0x005BC8F0 with (−1, 1) and E becomes −1. The two source branches that collapse
     share this one copy.
5. A current number **cur** is the mix menu client's +0x38 (the client pointer is read from +0xA4 again).
   Moved becomes false.
6. Only when "top was a mix" is true and cur differs from before, a loop:
   1. M is read. When moved is true and cur is 0, leave the loop.
   2. Move the cursor down.
   3. Cur is read again from the mix menu client. Moved becomes true when it already was, or when cur is
      not 0 (the game stores false and then true for the second case).
   4. Repeat while cur differs from before.
7. A direction: up when moved is true, otherwise down. (When step 6 did not run, it is down.)
8. A second loop, with M read from the static at each pass: the selected data is fetched and cast as in
   step 2; when its mix number equals wanted and its place in the mix is −1, the loop ends. Otherwise move
   the cursor in the direction of step 7 — here the expansion tests the direction as "0, then 1", calling
   slot +0x08 with (the direction register, "toggle") for up and slot +0x0C with (0, "toggle") for down —
   and go round again. When M or B is null in this copy the game goes straight back to the top of the
   loop.
9. When expanded is true: 0x005CD6D0 (no arguments) returns the mixes object; when the byte at (0x0C plus
   wanted times 0x6C) in it is not 0xFF, move the cursor down. In this last copy a null M skips to step 10
   with B already loaded, and a null B skips to the sound of step 10. (The source works out a second mix
   number in a local here; nothing of it is left.)
10. M and B are read again. When B is not null: 0x005C4D90 on it with (M's +0x38 plus M's +0x28 — the
    two terms in the other order from the cursor copies). Then `FrontendPlaySound` with "toggle" (the
    text at 0x0074D020, a different copy from the one the cursor uses at 0x00751908; caller cleans up).
    Then 0x005BA0A0 on the element with M, read once more from the static.

---------------------------------------------------------------------------------------------------

## 12. 0x005CF150: `HUDTimer` slot 54, update the element

One argument; the callee removes it. No exception frame.

Layout used: +0x70 the timer's rectangle; +0x74 its backing rectangle; +0x79 bool "the one-minute sound
has played"; +0x7A bool "the ten-second sound has played"; +0x7C the current time in milliseconds, an
`int`; +0x80 the finish time; +0x88 a scale behaviour; +0x8C a translate behaviour; +0x90 the count state
(0 none, 1 paused, 2 running); +0x94 the mode (0 counting up, 1 counting down).

1. When bit 0x01 of +0x60 is clear, or the flow manager's byte at +0x177 is not 0, return.
2. The data broker B. 0x005CEC80 (set the state) with B's `int` for key 0x9C. B posts the current time for
   key 0x9F.
3. **When the state is 2:**
   1. The timer has **finished** when the mode is 1 and the current time is not greater than 0, or the
      mode is 0 and the current time is not less than the finish time. Then: the sound "mission_timer_end";
      `Con::evaluate` of "Timer_Callback();"; and "set the state" with 0, expanded in place — when the
      state is not 0: it becomes 0, a freshly fetched broker posts 0 for key 0x9E and 0 for key 0x9F, and
      slot +0x90 with (false, true). Return.
   2. When the mode is 1 the unsigned milliseconds at +0x04 of the record are subtracted from the current
      time; when the mode is 0 they are added.
   3. B posts the current time for key 0x9F.
   4. When the current time is not greater than 60000 and greater than 10000: when "one-minute sound" is
      false, the sound "mission_timer_climax" and the bool becomes true. When it is not greater than
      10000: the same with "mission_timer_10secs" and the ten-second bool. In both: the rectangle's slot
      +0x7C with (50, 0, 0), then its slot +0x74 with 255. Above 60000 nothing.
4. When the state is not 0: 0x005CED60 (write the timer text) with B's `int` for key 0x9F.
5. When the translate behaviour and the scale behaviour are both not null (the translate one is tested
   first): 0x005DB370 on the scale behaviour, then on the translate behaviour; slot 0 of the scale
   behaviour, then of the translate behaviour; then, when 0x005DAE30 is false on the scale behaviour and
   false on the translate behaviour, the rectangle is made visible and the backing is made visible — the
   last by a tail jump with the argument slot rewritten to 1.

---------------------------------------------------------------------------------------------------

## 13. 0x005CF430: `HUDTrackable` slot 29, relink

No arguments. Exception frame with handler 0x00716696. `HUDCashReadout` and `HUDDrugsReadout` use the same
function.

Layout used: +0x74 the text object; +0x78 its name; +0x7C the icon's name; +0x84 the counter, a
`NumericTextField`; +0x88 the pulse behaviour; +0x8C the icon; +0x98 the text alpha, a float.

1. `HUDElement2`'s slot 29 (0x005A3870).
2. When the name (+0x78) is not null: +0x74 takes `FindObjectByName` of it.
3. When the pulse behaviour is not null: `OperatorDelete` on it (no destructor call) and the pointer
   becomes null.
4. When the icon's name is not null: +0x8C takes `FindObjectByName` of it. The pulse description: the
   icon; the text object; 0.5; A; 255; A; zero for each of the three scale values; 1.0, where A is one `_ftol2` of the text alpha
   used for both. A new `BehaviourAnimPulse`; state 0 around the construction; the result or null goes to
   +0x88. (The find's argument is still on the stack and is removed together with the allocation's.)
5. When the counter is null: `OperatorNew` of 0x60 bytes; state 1; when not null the `NumericTextField`
   constructor 0x005A6CE0; the result or null goes to +0x84.

---------------------------------------------------------------------------------------------------

## 14. 0x005B0090: `MissionHUD` slot 54, update the element

One argument; the callee removes it. No exception frame.

Layout used: +0x50 the base's elapsed time, a float; +0x64 the black layer; +0x68 the text layer; +0x6C the
start layer; +0x70 the large text; +0x74 the objective text; +0x78 the state (0 show, 1 fade the text in,
2 wait for the text, 3 fade to black, 4 fade out, 5 off); +0x7C a float timer; +0x80 a pulse behaviour;
+0x84, +0x88, +0x8C three `int` times: to show, to fade out of the screen, to fade the text in. A file
static bool at 0x00827BF4.

1. When bit 0x01 of +0x60 is clear, return.
2. M is the float at +0x08 of the record. +0x50 becomes (M plus +0x50). +0x7C becomes (M plus +0x7C); when
   that is not less than 2000.0 and the static bool is false, +0x7C becomes 0.
3. When the pulse behaviour is not null: its slot 0 with the flow-time pointer.
4. The states are tested in the order 3, 2, 1, 0, 4.
   - **3:** the state becomes 2, +0x50 becomes 0, the black layer's slot +0x80 with 255.
   - **2:** two local bools; only the second is given false first. The large text's slot +0x94 fills the
     first and the objective text's fills the second. When both are true the state becomes 1. Otherwise,
     when `Con::evaluate` of "Mission_IsTextbibleLoadComplete();" (through 0x004C05C0) is true: for the
     large text and then the objective text — 0x00676350 (caller cleans up) with (the text object's
     current item from slot +0xA8, the shared buffer at 0x007FCBC8, 0x200); 0x00677C70 (caller cleans up)
     with (the buffer, 0x5B, 0x5D); when that is true, the text object's slot +0x9C with (the buffer, 0,
     0) and its slot +0x44 with true. Then the state becomes 1. When the evaluation is false nothing
     changes.
   - **1:** the time at +0x8C as a float is compared with +0x50. When it is not greater than +0x50: the
     state becomes 0, +0x50 becomes 0, and the text layer and then the start layer get alpha 255 (slot
     +0x80). Otherwise one `int`, 0x00437550 of ((+0x50 divided by that time) times 255.0), is given to
     the text layer and then the start layer.
   - **0:** when +0x84 is greater than 0: when it, as a float, is greater than +0x50, nothing; otherwise
     the state becomes 4 and +0x50 becomes 0. When +0x84 is not greater than 0, +0x50 becomes 0.
   - **4:** `Con::evaluate` of "SetBlockingActionMap(true);". The time at +0x88 as a float against +0x50:
     when it is not greater, the state becomes 5, +0x50 becomes 0, the text layer, the black layer and the
     start layer get alpha 0 in that order, and `Con::evaluate` of (0x004C0D70 with ("MissionScreen_Activate(
     %s );", "false")). Otherwise the fraction is (+0x50 divided by that time), kept in a local; when the
     static bool is true the start layer gets 0x00437550 of ((1.0 minus the fraction) times 255.0); then
     the same value is worked out again once and given to the text layer and the black layer.

---------------------------------------------------------------------------------------------------

## 15. `TargetHUD`

Layout (tables 0x00755F4C and, at +0x64, 0x00755F40): +0x68 the rage page; +0x6C the target page; +0x70 the
reticule layer; +0x74 the sniper layer; +0x78 and +0x7C two more layers; +0x80 two reticule sprites; +0x88
the "no ammo" text; +0x8C the lock-on layer; +0x90 four bracket sprites; +0xA0 the sniper bar meter; +0xA4
and +0xA8 x and y; +0xAC and +0xB0 the secondary x and y; +0xB4 the target's health ratio; +0xB8 the state
(1 at start; 3 is "locked"); +0xBC the reticule kind (8 is "none"); +0xC0 eight records of a sprite pointer
and an id; +0x100 four corner x floats; +0x110 four corner y floats; +0x120 an elapsed time; +0x124 a flag
byte (bit 0x01 "no ammo is blinking", bit 0x10 "sniper mode"; three more bits between them).

### 15.1 0x005D4B00: the constructor

`(name, allocator)`; the callee removes 8 bytes. Exception frame with handler 0x00716A08.

1. `HUDElement2::HUDElement2`. The `SubscriberInterface` table at +0x64. The low five bits of +0x124 are
   cleared (one "and" with 0xE0), before the class's tables are stored.
2. The tables. Then zero stores in this order: +0x68, +0x6C, +0x70, +0x74, +0x78, +0x7C, +0x88, +0x8C,
   +0xA0, +0xA4, +0xA8, +0xB4; +0xB8 takes 1; +0xBC, +0x120, +0x80 and +0x84 take 0.
3. State 0. The eight sprite pointers at +0xC0, +0xC8, … +0xF8 are set to null.
4. The "reset the rage reticles" member, expanded in place: for each of the eight records, when its sprite
   is not null it is made invisible, and the record's id is set to 0.
5. Four rounds, unrolled: corner x, corner y and bracket pointer i are set to 0, for i from 0 to 3.
6. Return `this`. The secondary x and y are not written.

### 15.2 0x005D4C80: slot 54, update the element

One argument; the callee removes it. No exception frame.

1. When bit 0x01 of +0x60 is clear, return. When +0x68, +0x6C, +0x70 or +0x74 is null (tested in that
   order), return.
2. When "sniper mode" is set and the bar meter's slot +0x1C is true: the meter's slot +0x18 with the
   flow-time pointer, and bit 0x01 of +0x60 is set.
3. Two locals, a width and a height, in 4-byte slots, start at 0. For each of the two reticule sprites:
   1. the sprite's slot +0x90 reads its size (address of the width first);
   2. when the sprite's current item is 3 or more, the width becomes 64. The game's test reads the 16-bit
      item at +0x88 of the object at +0x28 of the sprite, multiplies it by 8 as a 16-bit value, and
      compares that with 0x18, signed;
   3. two floats: when the state is 3, (the secondary x minus half the width) and (the secondary y minus
      half the height); otherwise (x minus half the width) and (y minus half the height). Each half is a
      signed division by 2 of the sign-extended short, converted to float;
   4. the "adjust the position" member, expanded in place: 0x00438220 on the sprite; its slot +0x84 with
      (0, 0); 0x004381C0 on it with the two floats.
4. When the state is 3 and the reticule kind is not 8: for each of the four brackets, the not-expanded
   member 0x005D4100 with (the bracket, the address of its corner x, the address of its corner y). (The
   material also adjusts the reticule by the target's health in states 2 and 3; nothing of that is in the
   game.)
5. When "no ammo is blinking" is set: the elapsed time becomes (the float at +0x18 of the record plus
   itself); when it is not less than 1500.0 (0x00755F30), the bit is cleared and the elapsed time becomes
   0. The text's slot +0x44 with the bit. Then bit 0x01 of +0x60 takes the same bit, with the
   "exclusive-or, mask, exclusive-or" shape.
6. Otherwise bit 0x01 of +0x60 is cleared.

### 15.3 0x005D5070: the notification

`this` is the listener part. (key, record); the callee removes 8. The switch is on (key minus 0x2B)
through a byte table at 0x005D5164 (0xB4 entries) and a jump table at 0x005D514C.

- **Key 0xDE:** "no ammo is blinking" takes whether the record's `int` is not 0; the elapsed time becomes
  0; bit 0x01 of +0x60 is set.
- **Key 0x7A:** 0x005D4930 on the object with (whether the record's `int` is greater than 0); then
  0x005D41E0 on the object.
- **Key 0x7C:** 0x005D4FC0 on the object with the record's `int`; then 0x005D41E0.
- **Key 0x2B:** when "sniper mode" is set, the bar meter's slot +0x08 with (the record's float plus 10.0,
  the float at 0x00755F34).
- **Key 0x2C:** when "sniper mode" is set, the bar meter's slot +0x10 with the same sum.
- Every other key returns.

---------------------------------------------------------------------------------------------------

## 16. `WeaponHUD`

Layout (listener part at +0x64): +0x68 the weapon icon; +0x6C the clip text; +0x70 the clip's backing;
+0x74 three grenade objects; +0x80 the weapon layer; +0x84 the grenade layer; +0x88 the numbers layer;
+0x8C the reload layer; +0x90 the reload time, a float; +0x94 bool "reloading"; +0x98 the weapon type;
+0x9C the ammunition; +0xA0 the greatest ammunition; +0xA4 the secondary ammunition; +0xA8 its greatest.

### 16.1 0x005D5980: slot 54, update the element

One argument; the callee removes it. No exception frame.

1. When bit 0x01 of +0x60 is clear, return. When the page (+0x44) or the icon (+0x68) is null: bit 0x01 is
   cleared, return.
2. **When the weapon type is greater than 0:** the image number is 0x005D5770 with the type (`this` is
   still in `ecx`; the function keeps the icon pointer in `edx` across this call). The icon's number of
   items is read in place: (the end at +0x38 minus the begin at +0x34, shifted right by 2) of the object
   at +0x28 of the icon. When the image number is not greater than it: the weapon layer is made visible
   and 0x00438190 on the icon with the image number. Otherwise the weapon layer is made invisible.
   **Otherwise** the weapon layer, the numbers layer and the grenade layer are made invisible, in that
   order.
3. **When the weapon type is greater than 5:**
   1. When the ammunition is 999, or the greatest ammunition is 999, or the player (0x00825A78) is not
      null and 0x005729B0 on it is true: the clip text and then its backing are made invisible. Otherwise
      the backing and then the clip text are made visible, and the clip text's slot +0x9C with (0x004C0D70
      of ("%i/%i", the ammunition, the greatest ammunition), 0, true).
   2. The numbers layer is made visible; the grenade layer invisible.
   3. When the type is 14 or 12 (tested in that order): for i from 0 to 2, grenade i is made visible when i
      is less than the secondary ammunition (unsigned), otherwise invisible; then the grenade layer is
      made visible.

   **Otherwise** the numbers layer and the grenade layer are made invisible.
4. When "reloading" is true: the reload time becomes (the float at +0x08 of the record plus itself). When
   it is less than 1000.0 (0x0072F9B4): the reload layer is made visible and the weapon layer's slot +0x80
   with 100. Otherwise the reload layer is made invisible, the weapon layer's slot +0x80 with 255, and
   "reloading" becomes false.
5. When "reloading" is false (read again), bit 0x01 of +0x60 is cleared.

### 16.2 0x005D5BB0: the notification

`this` is the listener part. (key, record); the callee removes 8. The switch is on (key minus 0x7C)
through a byte table at 0x005D5C64 (0x5E entries) and a jump table at 0x005D5C48.

- **Key 0x7C:** 0x005D5740 on the object with the record's `int`.
- **Key 0x7D:** 0x005D5880 on the object with it.
- **Key 0x7E:** 0x005D58B0 on the object with it.
- **Key 0x7F:** a small member expanded in place: when the record's `int` differs from the secondary
  ammunition, the member takes it and bit 0x01 of +0x60 is set.
- **Key 0x80:** the same for the greatest secondary ammunition.
- **Key 0xD9:** bit 0x01 of +0x60 is set, "reloading" becomes true, and the reload time becomes 0.
- Every other key returns.

For keys 0x7C to 0x7E the object pointer is made by adding −0x64 to `this` and the call is an ordinary
call followed by the return, not a tail jump.

---------------------------------------------------------------------------------------------------

## 17. What to check first when building

- **Names to fix in the repository:** 0x005A3990 is `HUDElement2`'s "update the element" (slot 54), not a
  destructor. 0x0041F630 is used in §8.8 as the fade animation's "is playing". 0x004C05C0 is used as "text
  to bool".
- **Not this class:** §4's three functions belong to the image streamer; 0x00656274 is not code.
- **Where the material's file is not the function's home:** the tape player's button handler (§11) is in
  the second modal overlay source.
- **Members expanded in place** are named in each section; the biggest effects are in §5.2 ("an error was
  notified" expanded for one key and called for the other), §8.8 and §8.10 (the base's update), §9.2 (the
  digit member inside the loop only) and §15.2 ("adjust the position" expanded for the reticules and
  called for the brackets).
- **Notifications are compiled against the listener part**: every member offset in them is the object's
  minus 0x64, and calls back into the object subtract 0x64 from `this`.
- **Divisions by constants are multiplications** in §10.1 (0.002) and nowhere else on this page; §14
  really divides.
- §11: "move the cursor" is expanded five times and "resize the menu" once; both are ordinary members
  in the source.
