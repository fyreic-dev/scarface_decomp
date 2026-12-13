# SPEC-112: HUD long tail: game over, launder cash, mission complete, inventory selection, exotics, blackjack, poker, slot machine, the generic menu client and scroller, and the system dialog box (28 functions)

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer (the game-object layer's HUD sources and headers). Every step was then
read again in the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for
this page; nothing here is confirmed by a match.

## The functions

| Address | Size | Real owner | What | § |
| :--- | ---: | :--- | :--- | :--- |
| 0x005A1730 | 290 | `GameOverHUD` | set the death camera | 1.1 |
| 0x005A1CC0 | 780 | `GameOverHUD` | slot 54, update the element | 1.2 |
| 0x005A1FD0 | 534 | `GameOverHUD` | slot 44, `ActivateElement` | 1.3 |
| 0x005A4E00 | 442 | `LaunderCashHUD` | slot 44, `ActivateElement` | 2 |
| 0x005C60A0 | 169 | `GenericMenuClient` | `GenericMenuClient::GenericMenuClient` | 3.1 |
| 0x005C5230 | 229 | `GenericMenuClient` | move the menu up or down | 3.2 |
| 0x005C5600 | 1,872 | `GenericScroller` | slot 1, update | 4 |
| 0x005C8FA0 | 238 | `MissionCompleteHUD` | `MissionCompleteHUD::MissionCompleteHUD` | 5.1 |
| 0x005C9600 | 1,428 | `MissionCompleteHUD` | slot 44, `ActivateElement` | 5.2 |
| 0x005CA910 | 269 | `MissionCompleteHUD` | advance the update stage | 5.3 |
| 0x005CAAD0 | 540 | `MissionCompleteHUD` | slot 54, update the element | 5.4 |
| 0x005D09F0 | 305 | `InvSelectionHUD` | create or destroy the menu items | 6.1 |
| 0x005D0B30 | 314 | `InvSelectionHUD` | slot 44, `ActivateElement` | 6.2 |
| 0x005D9BB0 | 455 | `SystemDialogBox` | `SystemDialogBox::SystemDialogBox` | 7.1 |
| 0x005DA900 | 477 | `SystemDialogBox` | slot 54, update the element | 7.2 |
| 0x0059CA60 | 346 | `BlackjackHUD` | the constructor (listed as "vtable store") | 8.1 |
| 0x0059D3E0 | 500 | `BlackjackHUD` | show the result of a hand | 8.2 |
| 0x0059D5E0 | 770 | `BlackjackHUD` | slot 29, relink the resources | 8.3 |
| 0x0059D8F0 | 771 | `BlackjackHUD` | slot 30, update | 8.4 |
| 0x0059E4F0 | 209 | `ExoticsHUD2` | slot 54, update the element | 9.1 |
| 0x0059F240 | 407 | `ExoticsHUD2` | move up in the list | 9.2 |
| 0x0059F760 | 896 | `ExoticsHUD2` | slot 44, `ActivateElement` | 9.3 |
| 0x005BDDA0 | 330 | `PokerHUD` | `PokerHUD::PokerHUD` | 10.1 |
| 0x005BEAF0 | 290 | `PokerHUD` | show the result of a hand | 10.2 |
| 0x005BECC0 | 782 | `PokerHUD` | slot 29, relink the resources | 10.3 |
| 0x005BEFD0 | 618 | `PokerHUD` | slot 32, update | 10.4 |
| 0x005C11D0 | 240 | `SlotMachineHUD` | `SlotMachineHUD::SlotMachineHUD` | 11.1 |
| 0x005C1350 | 326 | `SlotMachineHUD` | slot 30, update | 11.2 |

All 28 are in the material and all are written up. Every listed owner is right.

## 0. Things many of these functions use

**Front-end objects.** `FindObjectByName` (0x00438F20; one text; caller cleans up) finds one. On any of them:
slot +0x44 sets visibility (one bool), +0x74 sets alpha (one value), +0x7C sets a colour (three values),
+0x84 sets position (x, y), +0x9C sets text (text, a value, a bool; the last two are defaults the source does
not always write). 0x00438190 on a sprite (one `int`) picks which of its images is shown.

**Text helpers.** 0x004C0D70 (caller cleans up) prints a format into a shared buffer and returns it.
0x00491A70 (caller cleans up) prints a format and evaluates it as script, returning the result text.
`Con::evaluate` is called with (text, 0, 0, 0, −1); the last four are defaults. 0x004C05C0 (caller cleans up)
turns a result text into a bool. The C library's text-to-integer function is the import at 0x0072F1F0 and its
case-blind compare the import at 0x0072F244. 0x00437A40 (caller cleans up) with (an `int`, a prefix, a
suffix) makes a formatted number text.

**Memory.** 0x0043CC30 (one text; caller cleans up) gives the allocator of a named heap. Every "new object"
below is `AllocateInHeap` with (size, allocator), a null test, the constructor when the block is not null,
and null otherwise; the pointer is stored either way and the next call on it is made **without** a null test.

**Data.** 0x00430570 (no arguments) returns the data broker; on it 0x00430580 with (key, 0) reads an `int`
and 0x004310C0 with (key, value, 0) posts one. 0x00431600 returns the player's total cash; 0x00431630 (one
`int`) changes it; 0x00431840 (one `int`) changes the gambling winnings (all three: caller cleans up).

**Numeric text field** (the object 0x005A6CE0 constructs, 0x60 bytes): slot +0x04 update (flow time), +0x08
"is counting", +0x0C set the value, +0x10 set the value at once, +0x18 the target value, +0x1C initialise
(object name, prefix, suffix). 0x005A6BF0 on it (one bool) sets visibility. The text "$" is at 0x0074C928 and
the empty text at 0x0072FC64.

**Sound.** 0x0049BE20 (one text) finds a mix; 0x0049BF00 with (mix, 500, 0, 3, 0) fades it in. For a sound
player handle H: 0x0049C3D0 (address of a description) creates one; 0x0049AFF0 (H) says whether its sound is
ready; 0x0049B020 (H) says whether it is diegetic; 0x0049AF50 (H, address of a layer name, that bool) starts
a layer; 0x0049CD30 (H, address of a sound name, 0, 0) sets its sound. All are plain functions where the
caller cleans up. A layer name is a temporary built on a local by the member 0x004182B0 with the text; a
sound name is built by the member 0x0043FEE0. **"Start the layer T"** below means, in this order: the
diegetic query, then the name temporary, then the start call. The sound description is a local of two words:
the byte at +0 is set to 1 and the word at +4 to 2.

**The callout HUD** is the object whose pointer is at 0x00829E88; 0x005D8470 on it with (5, text) shows a
reward callout. **The HUD manager** is the object whose pointer is at 0x00827508.

**Base element.** `HUDElement2::ActivateElement` is 0x005A3D20 (one bool). The element's flag byte is +0x60:
bit 0x01 "updates", bit 0x08 "active". The base update is 0x005A3990 (flow time). Flow time: +0x08 float
milliseconds, +0x0C float seconds, +0x18 float raw milliseconds.

**Scroller plumbing.** `GenericScroller` is 0x4C bytes, constructor 0x005C45F0; 0x005C4670 with (true, true,
false) binds its predefined action map (the last two are defaults); 0x005C4700 (one pointer) gives it the
scroller-interface part of its owner; 0x00517CC0 (one float) sets its time between samples.

---

## 1. `GameOverHUD` (table 0x0074D834)

Layout used (the `HUDElement2` part ends at +0x64, where the subscriber part's table sits):

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x68 | `int` | state, 0 to 11 |
| +0x6C | layer pointer | the game-over layer |
| +0x70, +0x74, +0x78 | text pointers | title, cash label, drugs label |
| +0x7C, +0x80, +0x84 | text pointers | "start tutorial" option, tutorial text, the other option's text |
| +0x88, +0x8C | sprite pointers | gangster logo, Tony |
| +0x90, +0x94 | numeric text field pointers | cash, drugs |
| +0x98 | float | timer |
| +0x9C, +0xA0, +0xA4 | `int` | cash, drugs, the mission's tracked value |
| +0xA8, +0xA9, +0xAA, +0xAB | bool | show the tutorial text; tutorial chosen; blackout death; auto restart |

### 1.1 0x005A1730: set the death camera

No arguments. Exception frame with handler 0x00715B28, for the local camera-transition record.

1. Locals: the camera manager (the pointer at 0x008251A8); its dramatic camera (0x0055EFB0 on it); the player
   (the pointer at 0x00825A78).
2. A local `CameraTransition`, built by `CameraTransition::CameraTransition`; then its word at +0x04 is set
   to 1, its word at +0x08 to 3 and its float at +0x0C to 2.0.
3. A local offset vector, separate from the record: z is stored 0, then x 0, then y 2.0.
4. When 0x0055F0C0 on the camera manager is true (it is in dramatic mode): 0x00560E90 on it with false.
5. 0x00563210 on the dramatic camera with ("CAM_TonyEndGameCam", "hud-modal", 0.0, 1.0, true, true). When it
   returns false, go to step 8.
6. 0x00562FB0 on the dramatic camera with (the player, the offset by value, true, 0.0, 8.0, −1.0, 0). The
   sixth value is the float −1.0. When it returns false, go to step 8.
7. 0x00561290 on the dramatic camera with (0, the address of the transition), then with (1, the address of
   the transition). 0x00560E90 on the camera manager with true.
8. The transition's destructor (0x005611F0).

The frame's state is 0 from the end of the transition's constructor and goes back to −1 just before its
destructor is called. The record is at the higher address of the two locals and the offset vector below it.

### 1.2 0x005A1CC0: update the element (slot 54)

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. When bit 0x01 of +0x60 is clear, return. The base update with the flow time.
2. When the cash field is not null, its slot +0x04 with the flow time; the same for the drugs field.
3. When the state is at least 2 (signed), the camera manager is not null and 0x00562440 on its dramatic
   camera is true: 0x004366C0 on the flow manager (the pointer at 0x0080AC04) with (true,
   "GameOverHUD::UpdateElement::DramaticCamera::IsFinished").
4. A jump table of twelve entries on the state (anything above 11 returns):
   - **0:** when "blackout death" is true the timer becomes 9.0, otherwise §1.1 is called. The state becomes
     1. (The game stores the state separately on each path.)
   - **1:** the timer becomes the flow time's seconds plus the timer (seconds loaded first). Then, when
     0x00572C90 on the player is true or the timer is greater than 10.0: the state becomes 2, the timer 0,
     and `Con::evaluate` runs "SetBlockingActionMap( false );" and then "GameOverHUD_SetActionMap();".
   - **2:** the layer is made visible. 0x00492080 with ("$LastDeathWasInAMission", 0) gives a bool; the state
     becomes 9 when it is true and 3 when false (worked out without a branch). The cash field's slot +0x10
     with 0; then the drugs field's slot +0x10 with 0, made as a tail jump that reuses this function's own
     argument slot.
   - **3:** the data broker's `int` for key 0x18. When it is not −1: 0x005A1940 with it, and the state
     becomes 4. Otherwise the state becomes 6.
   - **4:** when neither field is counting (slot +0x08 on the cash field, then on the drugs field), the state
     becomes 5.
   - **5:** the timer becomes seconds plus the timer. When it is greater than 3.0: 0x005A19E0; the state
     becomes 6; the timer 0; both fields' slot +0x10 with 0, the second as a tail jump as in state 2.
   - **6:** 0x005A1A20; the state becomes 7.
   - **7:** as state 4, with the state becoming 8.
   - **8:** the timer becomes seconds plus the timer. When it is greater than 3.0: 0x005A1AC0; the state
     becomes 9; the timer 0.
   - **9:** 0x005A1B00; the state becomes 10.
   - **10:** nothing.

   State 1 stores the new timer and loads it again for the compare; states 5 and 8 store it without popping
   and compare the value still on the float stack.
   - **11:** bit 0x80 of the HUD manager's byte at +0x59 is cleared; 0x005A1B40; then this element's slot
     +0x90 with (false, true).

### 1.3 0x005A1FD0: `ActivateElement` (slot 44)

One bool; the callee removes it; returns a bool. No exception frame.

1. The base activate with the argument; when it returns true, return true.
2. When the layer is not null it is made invisible.
3. Three "hide" members are expanded in place, each call with false:
   - cash label, cash field (0x005A6BF0), drugs label, drugs field;
   - title, cash label, cash field, drugs label, drugs field;
   - gangster, Tony, the tutorial option, the tutorial text.
4. 0x005D7DB0 on the callout HUD with −1 (a default). 0x005A5B60 on the HUD manager with (0x46, false).
5. From the data broker: +0x9C takes key 0x0E, +0xA0 key 0x12, +0xA4 key 0x16. Then key 0x24 is read and
   posted back plus 1.
6. "Tutorial chosen" becomes false and the state 0. `Con::evaluate` runs "MissionFailMenuMusic( );". The mix
   "duck_fail" is faded in.
7. When the tutorial option is not null its visibility is set to "show the tutorial text".
8. When "show the tutorial text" is true and the bool made from `Con::evaluate` of "IsInCombatTutorial();"
   is true: the text at +0x84 is set to "[GAMEOVER_SKIP]" (with 0, 0).
9. When "blackout death" is false: 0x004366C0 on the flow manager with (false,
   "GameOverHUD::ActivateElement").
10. Bit 0x01 of +0x60 is set. When the word at 0x008251AC is not 0, "blackout death" becomes false.
11. 0x004F2510 with true (caller cleans up); 0x005A1860 on `this` with true; 0x004F2510 with true again.
    Return false.

## 2. 0x005A4E00: `LaunderCashHUD::ActivateElement` (slot 44, table 0x0074DE9C)

Layout used: +0x68 sprite (icon), +0x6C text, +0x70 numeric text field (total), +0x74, +0x78, +0x7C three
texts, +0x88 float (the bank's percentage), +0x8C bool "advance the stage", +0x90 float elapsed time, +0x94
`int` update state.

One bool; the callee removes it; returns a bool.

1. The base activate; when true, return true.
2. **When the percentage is less than 0.0:** the layer "launderCashLayer" is found and 0x005A3D90 is called
   on `this` with (it, false). The update state becomes 3 and "advance the stage" true.
3. **Otherwise:**
   1. When +0x70 is null: a new numeric text field (0x60 bytes, allocator 0x17), stored at +0x70 and
      initialised with ("LC_TotalCashValue", "$", "").
   2. +0x74, +0x78, +0x7C, +0x68 and +0x6C are made invisible, in that order.
   3. When +0x70 is not null: it is made invisible (0x005A6BF0), and its slot +0x10 is called with the data
      broker's `int` for key 0x0D.
   4. The update state becomes 0, "advance the stage" false, the elapsed time 0.
   5. When bit 0x08 of the flag byte (+0x60) of the object 0x005D9BA0 returns is clear: `Con::evaluate` runs
      "SetBlockingActionMap( true );".
4. The button "LC_SaveContinue" is found. `Con::evaluate` of "GetCurrentMissionName();" is compared, case
   blind, with "S05".
5. When they differ: 0x005A5940 on the HUD manager with 0x0F and then with 0x10; then 0x00485140 on the
   object 0x00484EA0 returns, with 2. When that is true the button's text is set to
   "[LAUNDER_SAVECONTINUE]" and the function returns false.
6. In every other case the button's text is set to "[BUTTON_GRAPHIC_X][CONTINUE]". Return false.

The source keeps an "allow save" local; in the game the two set-text calls are simply the two ends of the
branches.

## 3. `GenericMenuClient` (table 0x00753CC0, 0x44 bytes)

Layout: +0x04, +0x08, +0x0C an array of data pointers (begin, end, capacity end); +0x14 the embedded
`GenericMenu`, whose own array of item pointers is at +0x18 (begin) and +0x1C (end) of the client and whose
selected index is at +0x28 of the client; +0x38 `int`, the offset from data index to item index; +0x3C bool
"wrap"; +0x40 the allocator.

### 3.1 0x005C60A0: the constructor

One argument, an allocator; the callee removes it; returns `this`. Exception frame with handler 0x0071645E.

1. The table. The three array words are zeroed. Exception state 0.
2. `GenericMenu::GenericMenu` on +0x14. State 1.
3. +0x38 becomes 0, +0x3C true, +0x40 the argument.
4. Body: a local scoped object makes the allocator current (`ScopedHeap::ScopedHeap` with the argument).
   State 2.
5. Room for 128 pointers is reserved in the array: `OperatorNew` of 0x200 bytes. When it succeeds, begin and
   end take the block and capacity end the block plus 0x200; when it fails, end and capacity end are zeroed
   (begin already holds the null).
6. State back to 1; `ScopedHeap::~ScopedHeap`.

### 3.2 0x005C5230: move the menu

One bool, "up"; the callee removes it; returns a bool. No exception frame.

Locals: **items**, the number of menu items ((+0x1C minus +0x18) shifted right by 2, signed); **data**, the
number of data records ((+0x08 minus +0x04) shifted right by 2). Both are worked out before the call of
step 1.

1. **next** is 0x005C4C20 on `this` with the bool. When it is less than 0, return false.
2. "Select item n" below is 0x005C50E0 on the menu (+0x14) with (n, false); the false is a default.
3. **Moving down** (the bool is false). Let sum be the selected index plus the offset (+0x38), read before
   anything changes.
   - When next is less than sum: when next is greater than items, select item (items minus 1) and the offset
     becomes next minus items plus 1; otherwise the offset becomes 0 and item next is selected.
   - Otherwise: when next is greater than (the offset plus items minus 1), select item (items minus 1) and
     the offset becomes next minus items plus 1; otherwise select item (next minus the offset).
4. **Moving up.**
   - When next is greater than sum: when next is less than (data minus items minus 1), select item 0 and the
     offset becomes next; otherwise the offset becomes 0 when data is less than items and (data minus items)
     when it is not (worked out without a branch), and item (next minus the new offset) is selected.
   - Otherwise: when next is less than the offset, select item 0 and the offset becomes next; otherwise
     select item (next minus the offset).
5. 0x005C4A90 on the menu (move the cursor); 0x005C5320 on `this` (refresh). Return true.

All compares are signed.

## 4. 0x005C5600: `GenericScroller`, update (slot 1, table 0x00753B60)

Layout: +0x04 float elapsed time; +0x08 float, the multiplier for the next action; +0x0C the action map;
+0x10 five callback pointers; +0x24 five floats, how long each direction has been held; +0x38 the callbacks'
object; +0x3C bool "apply to the analogue stick"; +0x3D bool; +0x3E bool "the select button accumulates";
+0x40 float, the time between samples; +0x44 `int`, the requested action (−1 none, 0 up, 1 down, 2 left,
3 right, 4 select); +0x48 the scroller interface (its slots 0 to 4 are up, down, left, right, select).

Two arguments: the flow-time pointer and a bool "ignore the analogue stick"; the callee removes 8 bytes.
Exception frame with handler 0x0071640B, for the guarded statics.

Function statics without guards: two floats with data values, 30.0 at 0x007D59F0 (least time) and 300.0 at
0x007D59F4 (greatest time), and a float starting at 0 at 0x008288B8, the **accumulated multiplier**.

1. The elapsed time becomes itself plus the flow time's raw milliseconds.
2. When the requested action is not −1: the threshold is (greatest minus ((greatest minus least) times the
   multiplier)), with the two statics read from memory (the greatest twice). When the elapsed time is not
   less than it:
   - when the callback for the requested action is not null, it is called with the callbacks' object (caller
     cleans up);
   - when the interface is not null, a jump table of five entries calls its slot for the action;
   - the requested action becomes −1 and the elapsed time 0, and the function returns. (The game has the
     two stores and the return once per table entry.)
3. When the action map is null, return.
4. Seven guarded statics, one guard word at 0x008288D8, made in this order by 0x006DC190 with (text, 0)
   (caller cleans up):

| Bit | Static | Text |
| :--- | :--- | :--- |
| 0x01 | 0x008288D4 | "AutoScrollUp" |
| 0x02 | 0x008288D0 | "AutoScrollDown" |
| 0x04 | 0x008288CC | "AutoScrollLeft" |
| 0x08 | 0x008288C8 | "AutoScrollRight" |
| 0x10 | 0x008288C4 | "AutoScrollX" |
| 0x20 | 0x008288C0 | "AutoScrollY" |
| 0x40 | 0x008288BC | "AutoScrollSelect" |

   While each is made the frame's state is 0, 1, 2, 3, 4, 5 and 6 in that order, and −1 again after each.

5. Five button states are read with 0x0042C740 on the action map (one key each), in the order up, down, left,
   right, select. Two floats are read with 0x0042C690, x and then y.
6. When all five states are 0 and the requested action is −1: the five held times are zeroed and the
   accumulated multiplier becomes 0. Then return when the bool argument is true; return when +0x3C is false;
   and return when the absolute value of x is less than 0.2 and the absolute value of y is less than 0.2.
   Each absolute value is taken by copying the float and clearing its sign bit with a mask.
7. When the elapsed time is less than the time between samples, or the requested action is not −1, return.
8. **When the interface is not null**, the first of these that applies runs. "Pressed" means the state is 2
   or 3.
   - Up pressed. There are three outcomes. When the up held time is less than 300.0 and at most 0.0, the
     interface's slot 0 is called. When it is less than 300.0 and greater than 0.0, nothing is called. When
     it is not less than 300.0, the requested action becomes 0. In all three the held time then becomes
     itself plus the raw milliseconds. The 300.0 here is a literal (0x00765278), not the static of step 2.
   - Down, left, right pressed: the same with held times +0x28, +0x2C, +0x30, slots 1, 2, 3 and actions 1,
     2, 3.
   - Select pressed. When +0x3E is true: as above with held time +0x34, slot 4 and action 4. When +0x3E is
     false: slot 4 is called if the held time equals 0.0 exactly. Either way the held time then grows by
     the raw milliseconds.

   Then, still only when the interface is not null, and whether or not anything was pressed: the accumulated multiplier becomes itself plus 0.1, then the
   smaller of itself and 1.0 (it is tested as less than 1.0; when it is, it stays, otherwise 1.0 is stored),
   and +0x08 takes it.
9. When +0x3C is true and the bool argument is false: a float **m** is y when the absolute value of y is not
   less than that of x, otherwise x.
   - When the requested action is −1, the absolute value of m is greater than 0.2 and not greater than 1.0:
     when m equals x, the action becomes 3 if m is greater than 0.0 and 2 if not; otherwise, when m equals
     y, the action becomes 0 if m is greater than 0.0 and 1 if not.
   - When the absolute value of m is greater than 0.2, +0x08 takes that absolute value (the masked copy),
     not m itself. This test is made whatever the requested action is.

## 5. `MissionCompleteHUD` (table 0x007545A4, 0xF8 bytes)

Layout used:

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x64 | six numeric text field pointers | rep, exotics, turfs, balls, drugs, cash |
| +0x7C | six text pointers | tally texts |
| +0x94 | text pointer | the mission value |
| +0x98 | eight fade-animation pointers | one per update stage 0 to 7 |
| +0xB8, +0xBC | fade-animation pointers | the highlight bar's fade; the tally layer's fade |
| +0xC0 | eight sprite pointers | the reputation letters |
| +0xE0 | sprite pointer | the mission value's icon |
| +0xE4 | bar-meter pointer | the reputation bar |
| +0xE8 | `int` | update stage, −1 to 8 (4 drugs, 5 bonus drugs, 6 cash, 7 bonus cash, 8 done) |
| +0xEC | `int` | sub-state, −1 to 3 |
| +0xF0 | float | elapsed time |
| +0xF4 | bool | force the stage to advance |

On a fade animation (0x24 bytes, constructor 0x005DB270): slot +0x04 update (flow time), slot +0x0C finish;
0x0041F630 "is playing"; 0x004C0380 (one pointer) gives it its object group; 0x005DB310 (one float) forces
the starting alpha; 0x005DB220 with (from, to, a duration, 0) sets its properties, the 0 being a default;
0x005DB1F0 (one value) resets it. An object group is 0x18 bytes; 0x005DBED0 with (a count, an allocator)
constructs one and 0x004ACC00 constructs an empty one; 0x005DBE20 (object, kind) and 0x005DADB0 (layer, kind)
add to it.

### 5.1 0x005C8FA0: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. No exception frame.

1. `HUDElement2::HUDElement2` with the two arguments.
2. Stores of 0, in this order: +0x94, +0xB8, +0xBC, +0xE0, +0xE4, +0xF0, the byte +0xF4. Then the table. Then
   −1 into +0xE8 and +0xEC.
3. The first loop, six rounds, expanded: +0x7C and +0x64, +0x80 and +0x68, and so on up to +0x90 and +0x78
   (the tally text first in each pair).
4. The second loop, expanded: +0xC0 to +0xDC rising.
5. The third loop, expanded: +0x98 to +0xB4 rising.

The order of step 2 is the order of the member declarations, not of the source's initialiser list.

### 5.2 0x005C9600: `ActivateElement` (slot 44)

One bool; the callee removes it; returns a bool. No exception frame. 0x18 bytes of locals.

1. The base activate; when true, return true. The data broker is fetched into a local.
2. "mcOK" is found and, when not null, made invisible. 0x005C93C0 on `this` (set the reputation letters).
3. A local bool **mansion**: the bool made from `Con::evaluate` of "IsInMansionMission();". It is kept in
   the function's own argument slot; the same slot is the round counter of step 9 once mansion is no longer
   needed. The 0x18 bytes of locals are the allocator of step 5, the countdown of step 6 and the array of
   step 4.
4. "mcText3" is found. When it is not null: the integer made from `Con::evaluate` of "TOM_GetActiveTurf();";
   a local array of four text pointers is filled ("[TURFTITLE_LittleHavana]", "[TURFTITLE_Downtown]",
   "[TURFTITLE_SouthBeach]", "[TURFTITLE_NorthBeach]"); when mansion is true the text is set to "[TURF]",
   otherwise to the buffer print of "%s [TURF]" with the array entry for the integer.
5. A local allocator: the heap named "Front-end Exotics". A new bar meter (0x2C bytes, constructor
   0x005A24A0) is stored at +0xE4 and its slot +0x30 is called with ("mcMeterTop", "mcMeterBack").
   0x005C9300 on `this` with true.
6. Six new numeric text fields are stored at +0x64 to +0x78.
7. The mission value (+0x94) and its icon (+0xE0) are made invisible when not null; "mcBonus" is found and
   made invisible when not null.
8. For each field that is not null, a value is read, the field is initialised, and its slot +0x10 is called
   with the value:
   - rep: key 4; ("mcValueText1", "", "").
   - exotics: key 5; key 0x30 is read too and its result not used; ("mcValueText2", "", "/105").
   - turfs: key 6; ("mcValueText3", "", "").
   - balls: key 7; ("mcValueText4", "", "").
   - drugs: when mansion is true, key 8. Otherwise key 0x12 is read first and key 8 second, and the value is
     the smaller: key 8's value when it is less than key 0x12's, otherwise key 0x12's.
     ("mcValueText5", "", "").
   - cash: when mansion is true, key 9; otherwise key 0x0E plus key 0x0D (read in that order).
     ("mcValueText6", "$", "").
9. A loop of eight rounds, i from 0. Each round: a new fade animation stored at +0x98 + 4·i; a new object
   group built with (3, the allocator); an art index that is 5 when i is 6 or 7 and i otherwise; with n the
   art index plus 1, three objects are found and added: "mcIcon%i" with kind 4, "mcText%i" with kind 3,
   "mcValueText%i" with kind 3; the group is given to the animation; the starting alpha is forced to 50.0;
   the properties are set to (50.0, 255.0, 200.0, 0). (The source also sets the art index to 4 for stages 4
   and 5, but the statement after it overwrites that, and nothing of it is left.)
10. The bar's fade (+0xB8): a new animation; a new group built with (1, the allocator); "mcHighlightPoly"
    added with kind 5; starting alpha 0.0; properties (0.0, 200.0, 200.0, 0).
11. The tally fade (+0xBC): a new animation; a new empty group; the layer "mcTallyLayer" added (0x005DADB0)
    with kind 7; starting alpha 0.0; properties (0.0, 255.0, 500.0, 0).
12. `Con::evaluate` runs "MissionFinishMenuMusic( );". The mix "duck_fail" is faded in. `Con::evaluate` runs
    "SetMissionCompleteActionMap( true );".
13. 0x004F0D90 on the object 0x004F1010 returns, with true. Return false.

### 5.3 0x005CA910: advance the update stage

No arguments. No exception frame. 0x20 bytes of locals (the array of step 3).

1. The stage goes up by 1 and is clamped between −1 and 8 with the integer clamp expanded in place: when the
   value is not less than −1 and not greater than 8, the value; otherwise, when it is greater than 8, 8;
   otherwise −1.
2. The mission value and its icon are made invisible when not null.
3. A local array of eight `int`s is filled: 270 for stage 0, 221 for stage 1, 186 for stage 2, 151 for
   stage 3, 116 for stages 4 and 5, and 67 for stages 6 and 7. "mcHighlightPoly" is found;
   when not null its position is set to (230, the array entry for the stage, passed as a 16-bit value). The
   stage is not checked against the array's size.
4. "mcBonus" is found and made invisible when not null.
5. The sub-state becomes −1. When the stage is 8: 0x005CA860; otherwise 0x005CAA20. "Force the stage to
   advance" becomes false (stored on each path).

### 5.4 0x005CAAD0: update the element (slot 54)

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. When bit 0x01 of +0x60 is clear, return.
2. Locals: **force**, a copy of +0xF4; **busy**, false.
3. For each of the six fields: when it is not null and is counting: when force is true, its slot +0x10 is
   called with its own target value (slot +0x18); otherwise busy becomes true and its slot +0x04 is called
   with the flow time.
4. A local **stage**: the update stage, with 7 replaced by 6 and 5 replaced by 4 (7 is tested first). It is
   kept in the function's own argument slot as well as in a register; the flow-time pointer has been copied
   to a register before that.
5. **When force is true:**
   1. 0x005DB1F0 on the bar's fade with 0. Slot +0x0C on the fade animation for the stage.
   2. When the sub-state is 0: 0x005CA860; then the loop of step 3 again in its "force" form.
   3. The sub-state becomes 2. 0x005C9BA0. Slot +0x0C on the stage's animation again. §5.3. Return.
6. When the reputation bar is not null and its slot +0x1C is true: busy becomes true; its slot +0x18 with
   the flow time.
7. For the bar's fade and then the tally fade: when not null and playing, busy becomes true and its slot
   +0x04 is called with the flow time.
8. When the stage is neither −1 nor 8 and its animation is not null: when the animation is playing, its slot
   +0x04 is called and busy becomes true; otherwise, when busy is false, 0x005CAA20.
9. The elapsed time becomes the flow time's milliseconds plus itself. When it is greater than or equal to
   1000.0, busy is false and the update stage (the member, not the local) is −1: §5.3, and the elapsed time
   becomes 0.

## 6. `InvSelectionHUD` (table 0x007558CC)

Layout used: +0x64 the scroller-interface part; +0x1B0 text (total cash); +0x1B4 bool; +0x1B8 float; +0x1BC
bool; +0x1C4 the menu client; +0x1C8 the scroller.

### 6.1 0x005D09F0: create or destroy the menu items

One bool; the callee removes it. No exception frame.

**When the bool is false:** when the menu client is not null, its slot 0 is called with 1 (the deleting
destructor) and the pointer becomes null.

**When the bool is true and the menu client is null:**

1. A new `GenericMenuClient` (0x44 bytes, allocator 1), constructed with 1, stored at +0x1C4. A local
   **menu** is that pointer plus 0x14, formed without a null test.
2. Five rounds, n from 1 to 5:
   - When menu is not null: a block of 0x38 bytes from allocator 1. When it is not null: the object named by
     the buffer print of "IS_SatText%i" with n is found first, then the one named by "IS_SatPhoneCellPoly%i"
     with n, and `InvSelectionHUD::InvMenuItem::InvMenuItem` is called on the block with (the second, the
     first). The item, or null, is registered with 0x005C50B0 on menu.
   - A new data record (8 bytes, allocator 1, `GenericMenuItemData::GenericMenuItemData`); 0x005C4510 on it
     with false; 0x005C51E0 on the menu client with it.
3. When menu is not null: "IS_SatPhoneCursor" is found; 0x0058E810 on menu returns its cursor; 0x005C4980 on
   the cursor with the found object.

### 6.2 0x005D0B30: `ActivateElement` (slot 44)

One bool; the callee removes it; returns a bool.

1. Return true when the base activate is true, or when 0x005A5190 on the HUD manager is true.
2. §6.1 with true. This element's slot +0x84 with ("InvSelectionHUD::ActivateElement", −1.0).
3. `Con::evaluate` runs "SetSatOptions();". When the menu client is not null: 0x005C5ED0 on its menu part,
   then 0x005C5320 on the client.
4. The class's own "sound on activate" member, expanded in place: the mix "duck_satphone" is faded in.
5. A new scroller (allocator 0x16) stored at +0x1C8; its predefined action map is bound; its time between
   samples is set to 150.0; it is given the address of +0x64, formed without a null test.
6. 0x005D07B0 on `this` with false.
7. The total-cash text is set to the formatted number of (the total cash, "$", ""), with (0, true).
8. +0x1BC becomes true, +0x1B4 false, +0x1B8 0. Return false.

## 7. `SystemDialogBox` (table 0x00756B2C, 0x494 bytes)

Layout:

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x64 | scrolling text box (0x80 bytes) | the body text; constructor 0x005C4DC0, update 0x005C48F0 |
| +0xE4 | text pointer | the header |
| +0xE8 | four option records of 0x14 bytes | each: +0x00 button text pointer, +0x04 bool "active", +0x08 script callback text, +0x0C key, +0x10 option value |
| +0x138, +0x13C | `int` | the current selection; the accepted selection |
| +0x140 | `int` | the selected option's index |
| +0x144, +0x148 | keys | "confirm" and "cancel" |
| +0x14C to +0x14F | bool | restore the pause state; process input; reset on closing; accept the start button |
| +0x150, +0x154 | float | the delay so far; the delay asked for |
| +0x158 | float | the "working" indicator's value |
| +0x15C | restore record, 0x338 bytes | |

Class statics: the action map pointer at 0x0082A2A4; the instance pointer at 0x0082A2A8.

### 7.1 0x005D9BB0: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x00716B6B.

1. `HUDElement2::HUDElement2`. State 0. The table.
2. The scrolling text box's constructor on +0x64. State 1.
3. The option array is constructed with the array-construction helper 0x0070284D with (+0xE8, 0x14, 4, the
   empty function 0x0046D130, the empty function 0x005E1BB0). The helper removes its own five arguments.
4. +0x138 and +0x13C become 0; +0x140 becomes −1; the four bools false; +0x150 and +0x154 become 0; +0x158
   becomes 255.0.
5. The restore record's constructor, expanded: 0xCE words of zero from +0x15C. State 2.
6. Body. +0x144 takes 0x006DC190 with (the text "X" at 0x007333FC, 0); +0x148 takes it with ("back", 0).
7. The option initialiser, expanded four times. Each time: the button is found by name, "active" becomes
   false, the callback null, then the key and the option value are stored:
   - "LL_DLG_OPT1": key +0x144, value 2;
   - "LL_DLG_OPT2": key +0x144, value 8;
   - "LL_DLG_OPT3": key +0x148, value 4;
   - "LL_DLG_OPT4": key +0x148, value 16.

   The key is read from the member again before each find.
8. "LL_DLG_HDR" is found and stored at +0xE4. The instance static takes `this`.

The nine words pushed for steps 6 to 8 are removed from the stack together at the end.

### 7.2 0x005DA900: update the element (slot 54)

One argument, the flow-time pointer; the callee removes it. Exception frame with handler 0x00716B8D, for the
guarded static.

1. When bit 0x08 of +0x60 is clear, return.
2. When the action-map static is null:
   - when the delay asked for is greater than 0.0, the delay so far becomes the flow time's milliseconds
     plus itself;
   - when the current selection is not 0, or the delay so far is greater than the delay asked for:
     0x005DA7F0 on `this` with true, and return.
3. 0x005D9DB0 on `this` with false. The text box's update with the flow time.
4. When "process input" is false: when the action-map static is not null, "process input" becomes true.
   Return.
5. When "accept the start button" is true: a function static key at 0x0082A2AC (guard bit 0x1 of 0x0082A2B0)
   is 0x006DC190 with ("start", 0). When 0x0042C740 on the action map with it gives 2: the data broker
   posts key 0xE2 with 0; 0x005DA7F0 with false; return.
6. When the current selection is 0, return.
7. For each of the two keys (+0x144, then +0x148): when the action map's state for it is 2: for each of the
   four options in order, when it is active and its key equals this key: `FrontendPlaySound` with "accept"
   (caller cleans up); +0x140 takes the option's index; +0x138 takes its option value; 0x005DA7F0 with true;
   return.

## 8. `BlackjackHUD` (tables 0x0074C8AC and, for the scroller-interface part at +0x28, 0x0074C890; 0x108 bytes)

Layout:

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x2C | sound player handle | |
| +0x30, +0x34 | layer pointers | betting layer; blackjack layer |
| +0x38, +0x3C | text pointers | house score; player score |
| +0x40, +0x44, +0x48, +0x4C | text pointers | confirm, stand, bet reminder, bet value |
| +0x50 | meter object (0x24 bytes) | the bet meter; constructor 0x005A2390 |
| +0x74 | scroller pointer | |
| +0x78, +0x8C | five sprite pointers each | the player's cards; the house's cards |
| +0xA0, +0xA4 | sprite pointers | the card back; the odds image |
| +0xA8, +0xAC | numeric text field pointers | cash; bet reminder |
| +0xB0 | `int` | game state (0 betting, 1 playing, 2 result) |
| +0xB4 | `int` | result code, 0 none to 7 |
| +0xB8, +0xBC, +0xC0, +0xC4 | `int` | cash, bet, bet step, winner |
| +0xC8, +0xDC | five floats each | the player's and the house's card timers |
| +0xF0, +0xF5 | five bools each | "this card is sliding in", player and house |
| +0xFC, +0x100, +0x104 | pointers | deck, house hand, player hand |

On the meter: slot +0x04 set the value (one float), +0x10 set the greatest value (one float), +0x18 update
(flow time), +0x20 set visibility, +0x24 initialise (one name), +0x2C set the colour (three values).

### 8.1 0x0059CA60: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x007159C3. The allocator argument is not used.

1. `MiniHUDElement::MiniHUDElement` with (name, the allocator of the heap named "Front-end MiniGame").
2. The empty scroller-interface table 0x0074C860 at +0x28; state 0; then this class's two tables.
3. Zero into +0x30, +0x34, +0x38, +0x3C, +0x4C. The meter's constructor on +0x50; state 1.
4. Zero into +0x74 and +0xA4; 2 into +0xB0; zero into +0xB4, +0xB8, +0xBC; 1000 into +0xC0; −1 into +0xC4;
   zero into +0xFC, +0x100, +0x104.
5. Body. The total cash is fetched; the bet takes the bet step; the cash takes the fetched value.
6. On the meter: initialise with "BJ_BetMeter"; set the value 0.0; set visible; set the colour (255, 255,
   255).
7. A sound player is created from a local description and stored at +0x2C. The mix "duck_games" is faded in.

### 8.2 0x0059D3E0: show the result

No arguments. No exception frame. Locals: a float **multiplier**, 500.0 at the start, and one slot for the
layer-name temporary.

1. A jump table of seven entries on the result code 1 to 7. Each entry shows a reward callout when the
   callout HUD is not null, and three change the multiplier:

| Code | Text | Multiplier |
| :--- | :--- | :--- |
| 1 | "[BLACKJACK_BLACKJACK]" | 2.5 |
| 2 | "[BLACKJACK_DEALERBLACKJACK]" | |
| 3 | "[BLACKJACK_WIN]" | 2.0 |
| 4 | "[BLACKJACK_LOSE]" | |
| 5 | "[BLACKJACK_PUSH]" | 1.0 |
| 6 | "[BLACKJACK_BUST]" | |
| 7 | "[BLACKJACK_DEALERBUST]" | 2.0 |

   The multiplier is stored whether or not the callout HUD is null. Codes 3 and 7 share their ending.
2. **When the code is 1, 3 or 7** (tested in that order): the bet is converted to float and multiplied by
   the multiplier; the C library's ceiling function (the import at 0x0072F21C, taking a double) is applied;
   the result is truncated to an `int`, the winnings. The total cash is changed by it, the gambling winnings
   are changed by it, the cash member takes the new total, and the layer "slot_win" is started.
3. **Otherwise, when the code is 5:** the total cash is changed by the bet (read from the member), the
   gambling winnings by the bet (read again), and the cash member takes the new total.
4. **Otherwise:** the gambling winnings are changed by minus the bet, and the layer "slot_loose" is started.
5. The cash field's slot +0x0C with the cash member (a one-line member expanded in place). The result code
   becomes 0. 0x0059CFD0 on `this` with 2.

### 8.3 0x0059D5E0: relink the resources (slot 29)

No arguments. No exception frame. 0x10 bytes of locals.

1. `MiniHUDElement`'s slot 29 (0x005AF720).
2. "BlackjackLayer" is found, stored at +0x34 and made visible. "BJ_odds" is found and stored at +0xA4. The
   word at +0x04 of the record 0x0067B9F0 returns is compared with 0xAACD and then with 0xACCD: the odds
   image is made visible when it equals either, and invisible otherwise.
3. Six objects are found and stored: "BJ_HouseScore" +0x38, "BJ_PlayerScore" +0x3C, "BJ_XIcon" +0x40,
   "BJ_Stand" +0x44, "BJ_BetValue" +0x4C, "BettingLayer" +0x30.
4. A local allocator: the heap "Front-end MiniGame". A new numeric text field at +0xA8, initialised with
   ("BJ_CashValue", "$", "") and set at once to the cash. A second at +0xAC, initialised with
   ("BJ_BetReminder", "$", "").
5. For i from 0 to 3 and j from 1 to 13: the object named by "BJ_Card%i%i" with (i, j) is found, stored at
   +0x78 (always the first card slot) and made invisible.
6. Five rounds, n from 1 to 5: "BJ_Card0%i" with n is found, stored in the player's card slot and made
   invisible; that card's timer becomes 0 and its bool false; "BJ_Card1%i" with n is found, stored in the
   house's card slot and made invisible; its timer becomes 0 and its bool false.
7. "BJ_CardBack" is found and stored at +0xA0; its position is set to (120, 245); it is made invisible.
8. The sound player's sound is set to "casino_games".
9. A local limit, 5000; when the bool made from `Con::evaluate` of "IsInvestmentOwned('Sports');" is true it
   becomes 50000. The meter's greatest value is set to the limit as a float.
10. `Con::evaluate` runs "Blackjack_Activate(true);".
11. A new scroller from the local allocator, stored at +0x74; its predefined action map is bound; it is given
    the address of +0x28.
12. 0x0059CFD0 on `this` with 0.

### 8.4 0x0059D8F0: update (slot 30)

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. The meter's update with the flow time.
2. When the cash field is not null, its update.
3. When the reminder field is not null and the cash field is not counting, the reminder field's update. (The
   cash field is used here without a null test.)
4. When the scroller is not null, its slot +0x04 with (the flow time, false).
5. A loop over i from 0 to 4. "Both fields idle" means the cash field is not counting and then the reminder
   field is not counting.
   - **When the house's bool i is true and both fields are idle:**
     1. The house timer i becomes the milliseconds plus itself. The house card i is made visible.
     2. x is the truncation of (600.0 minus (the timer times 3.0)). The card's position is set to
        (x + 95·i + 120, 255).
     3. When i is 0: the card back is made visible and its position set to (x + 120, 255), x being kept in
        a 16-bit local between the two calls.
     4. When the timer is greater than 200.0: the card's position is set to (95·i + 120, 245); the card
        back's position to (120, 245), whatever i is; the layer "cards_flip" is started; the bool becomes
        false and the timer 0.
     5. Leave the loop.
   - **Otherwise, when the player's bool i is true and both fields are idle:**
     1. The player timer i becomes the milliseconds plus itself. The player card i is made visible.
     2. v is the truncation of ((the timer times 3.0) plus −600.0). The position is set to
        (95·i − v + 120, 90). (The house case subtracts from 600.0; this case adds −600.0 and subtracts the
        integer. The source has the same expression for both.)
     3. When the timer is greater than 200.0: the position is set to (95·i + 120, 80); "cards_flip" is
        started; the bool becomes false and the timer 0.
     4. Leave the loop.
6. The class's "is dealing" member is expanded in place twice (a loop over the five pairs of bools that
   stops at the first true one, house bool tested first in each pair).
   - When nothing is dealing and the game state is at least 1: 0x0059CE30 on `this`, and the player score
     (+0x3C) is made visible.
   - When nothing is dealing and the result code is not 0: §8.2.

95·i is formed as (3·i shifted left by 5) minus i. The 16-bit x of the house case and the layer-name
temporary both use the function's own argument slot; the flow-time pointer is held in a register until the
house case reuses that register for the card.

## 9. `ExoticsHUD2` (table 0x0074CC14)

Layout used:

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x5C | image-streamer pointer | a member of the `HUDElement2` part in this build |
| +0x64 | | the scroller-interface part |
| +0x68, +0x6C, +0x70 | pointers | the menu client, the scroll bar, the scroller |
| +0x78 | sprite pointer | the category icon |
| +0x80 | layer pointer | the image-streamer layer |
| +0x84, +0x88, +0x8C | sprite pointers | the three swap images |
| +0xA8, +0xAC | layer pointers | the info layer; the "rep gained" layer |
| +0xB0 | text pointer | the "rep gained" text |
| +0xB4, +0xB8 | numeric text field pointers | cash; reputation |
| +0xBC | `int` | the item index the streamer is showing |
| +0xC0 | bool | inside an expanded category |
| +0xC1 | bool | the info panel is shown |
| +0xC2 | bool | **not in the material**: the current image was forced and its alpha is still to be set |

On the image streamer: 0x0043AED0 "ready for a swap"; 0x0043B870 (one value) update; 0x0043B1A0 (one byte)
set the alpha; 0x0043BBB0 (alpha, 15) stream the previous image; 0x0043AFE0 (false, true) force the current
image to show. On the menu client: slot +0x04 update, +0x08 up (bool, a sound name), +0x1C "the selected
data record", whose category index is at +0x08 and item index at +0x0C; 0x005DBF70 the number of data
records.

**The alpha for an exotic** (used in §9.1 and §9.2): the integer made from the script print-and-evaluate of
"EM_GetExoticState( %i, %i );" with (category, item); the alpha is 255 when it is at least 2 and 75
otherwise, worked out without a branch.

### 9.1 0x0059E4F0: update the element (slot 54)

One argument, the flow-time pointer; the callee removes it.

1. When bit 0x01 of +0x60 is clear, return. The base update.
2. When the streamer is not null:
   - when +0xC2 is true and the streamer is ready for a swap: the selected data record is fetched, the alpha
     for its category and item is worked out, 0x0043B1A0 is called with it, and +0xC2 becomes false;
   - 0x0043B870 with 0 when +0xC0 is true and with 1 when it is false.
3. When not null, each with the flow time: the menu client's slot +0x04; the cash field's update; the
   reputation field's update; the scroller's slot +0x04 with (the flow time, false).

The first half of step 2 is not in the material.

### 9.2 0x0059F240: move up

One bool, "suppress the sound"; the callee removes it.

1. Nothing happens unless all of these hold, tested in this order: the menu client is not null; the scroll
   bar is not null; the streamer is not null; the menu client has data records; the streamer is ready for a
   swap.
2. The menu client's slot +0x08 with (the bool, "toggle"). The selected data record is fetched; locals
   **item** (its +0x0C) and **category** (its +0x08).
3. **When item is −1:** +0xC0 becomes false; the icon's image is set to category and it is made visible; the
   streamer layer is made invisible when not null; the three swap images are made invisible.
4. **Otherwise:** +0xC0 becomes true; the icon is made invisible; the layer is made visible when not null;
   the three swap images are made visible. Then:
   - when item differs from +0xBC: when the bool is false, the alpha for (category, item) is worked out and
     0x0043BBB0 is called on the streamer with (it, 15);
   - when item equals +0xBC: 0x0043AFE0 on the streamer with (false, true), and +0xC2 becomes true.

   +0xBC takes item.
5. The scroll bar's word at +0x14 takes the menu client's +0x38. 0x005C4D90 on the scroll bar with (the menu
   client's +0x38 plus its +0x28).
6. 0x0059EE90 on `this`, then 0x0059EE70 on `this`.

### 9.3 0x0059F760: `ActivateElement` (slot 44)

One bool; the callee removes it; returns a bool.

1. The base activate; when true, return true.
2. A local allocator: the heap "Front-end Exotics". The mix "duck_menu" is faded in.
3. The number of categories is the integer made from `Con::evaluate` of "EM_GetNumberCategories();". A local
   **most**, 0. For i from 0 while less than that number: the integer made from the script print-and-evaluate
   of "EM_GetCountInCategory(%i);" with i; most becomes the larger: when most is less than the count, the
   count, otherwise most.
4. A new image streamer (0x270 bytes), built by 0x0043BC60 with ("", "Front-end ImageStream", most, true, 0,
   true, 0), stored at +0x5C. A new `GenericMenuClient` built with the allocator, stored at +0x68. A local
   **menu** is that pointer plus 0x14.
5. Eight rounds, n from 1 to 8. A block of 0x44 bytes; when it is not null, three objects are found in this
   order: "ECArrow%i", "ECMenuItem%i", "ECBack%i", each with n, and
   `ExoticsHUD2::ExoticsHUDMenuItem::ExoticsHUDMenuItem` is called with (the back object, the menu-item
   object, null, the arrow object, n minus 1). The item, or null, is registered with 0x005C50B0 on menu.
6. "ECCursor" is found and given to the menu's cursor (0x0058E810, then 0x005C4980).
7. 0x0059EC10 on `this` with −1. 0x005C5ED0 on menu. 0x005C5320 on the menu client.
8. A new scroll bar (0x28 bytes, constructor 0x005C4710) stored at +0x6C. 0x005C4CE0 on it with (the object
   "ECScrollFront", the object "ECScrollBack", the number of data records, 8, 0); the count is fetched
   first, then the back object is found, then the front one.
9. A new numeric text field at +0xB4, initialised with ("ECCashAmount", "$", "") and set at once to the total
   cash. A second at +0xB8, initialised with ("ECRepAmount", "", ""); the sum of the data broker's `int` for
   key 0x57 with second argument 0, 1 and 2 is set on it at once.
10. Three members expanded in place:
    - "force the info off": the info layer is made invisible when not null, and +0xC1 becomes false;
    - then 0x0059E840 and 0x0059EE90 on `this`;
    - "show rep gained" with false: the layer at +0xAC is made invisible when not null; when the text at
      +0xB0 is not null it is set to the formatted number of (100, "+", ""), with (0, true).
11. `Con::evaluate` runs "EC_SetActionMap( true );".
12. A new scroller stored at +0x70; its predefined action map is bound; it is given the address of +0x64.
13. "Force the info off" again, expanded. The data broker posts key 0x9A with 0. Return false.

## 10. `PokerHUD` (table 0x00752204, 0x140 bytes)

Layout:

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x28, +0x2C, +0x30 | layer pointers | poker layer, betting layer, button layer |
| +0x34 | text pointer | the bet value |
| +0x38 | nine text pointers | the pay-table values |
| +0x5C | five text pointers | the "hold" texts |
| +0x70, +0x74, +0x78 | text pointers | "number of cards", "start game", "deal" |
| +0x7C | meter object | the bet meter |
| +0xA0, +0xA4 | sprite pointers | the arrows |
| +0xA8, +0xBC | five sprite pointers each | the cards; the hold buttons |
| +0xD0, +0xD4 | numeric text field pointers | cash; bet reminder |
| +0xD8 | scroller pointer | |
| +0xDC, +0xE1, +0xE6 | five bools each | card held; button being pressed; card sliding in |
| +0xEB | bool | a winner check is wanted |
| +0xEC | sound player handle | |
| +0xF0 | bool | the sound is ready |
| +0xF4 | `int` | game state |
| +0xF8, +0xFC, +0x100, +0x104 | `int` | cash, bet, bet step, selected card |
| +0x108 | five `int`s | press counts |
| +0x120 | float | animation time |
| +0x124 | five floats | card timers |
| +0x138, +0x13C | pointers | deck; hand |

The class has one table. Its own virtual members follow the base's 30 slots: slot 30 is 0x005BE450 (left),
slot 31 is 0x005BE4D0 (right), slot 32 is the update. `BlackjackHUD` and `SlotMachineHUD` have their update
at slot 30.

### 10.1 0x005BDDA0: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x00716013. The allocator argument is not used.

1. `MiniHUDElement::MiniHUDElement` with (name, the allocator of "Front-end MiniGame"). State 0. The table.
2. Zero into +0x28, +0x2C, +0x30, +0x34, +0x70, +0x74, +0x78. The meter's constructor on +0x7C; state 1.
3. Zero into +0xA0, +0xA4, the byte +0xEB, +0xF8, +0xFC; 1000 into +0x100; zero into +0x104, +0x120, +0x138,
   +0x13C.
4. Body, as §8.1 steps 5 to 7, with the cash at +0xF8, the bet at +0xFC, the meter name "PK_BetMeter" and
   the handle at +0xEC.

### 10.2 0x005BEAF0: show the result

One `int`, the winning hand's index or −1; the callee removes it. The layer-name temporary is built in the
argument's own stack slot.

1. **When it is −1:** the gambling winnings are changed by minus the bet; when the callout HUD is not null,
   a reward callout "[POKER_LOSE]"; when the sound is ready, the layer "slot_loose" is started.
2. **Otherwise:** when the callout HUD is not null, a reward callout with the buffer print of
   "[POKER_HAND%i]" with the index; when the sound is ready, "slot_win" is started. The total cash is
   changed by (the table entry for the index times the bet) and the gambling winnings by the same product,
   which is worked out a second time. The table of nine `int`s is at 0x007521D0: indices 0 to 4 hold 1 to 5,
   index 5 holds 9, index 6 holds 50, index 7 holds 100 and index 8 holds 750. The cash member takes the new total; the cash field's slot +0x0C is called with it; the pay-table
   text for the index has its colour set to (100, 0, 0).

### 10.3 0x005BECC0: relink the resources (slot 29)

No arguments. No exception frame.

1. `MiniHUDElement`'s slot 29.
2. "PokerLayer" is found, stored at +0x28 and made visible. "BettingLayer" → +0x2C; "PK_ButtonLayer" →
   +0x30; "PK_BetValue" → +0x34.
3. A local allocator ("Front-end MiniGame"). A new numeric text field at +0xD0: ("PK_CashValue", "$", ""),
   set at once to the cash. A second at +0xD4: ("PK_BetReminder", "$", ""), set at once to the bet.
4. For i from 0 to 8: "PK_TableHandValue%i" with i → the pay-table slot i.
5. "PK_ButtonArrowLeft" → +0xA0; "PK_ButtonArrowRight" → +0xA4.
6. For i from 0 to 3 and j from 1 to 13: "PK_Card%i%i" with (i, j) is found, stored at +0xA8 (always the
   first card slot) and made invisible.
7. Five rounds, n from 1 to 5: "PK_Card0%i" with n → the card slot; its position is set to (95·n − 57, 95);
   it is made invisible; "PK_HoldButton%i" → the hold-button slot; "PK_Hold%i" → the hold-text slot; the
   "button being pressed" bool becomes false.
8. Five more rounds: the two finds of the hold button and the hold text are done again; "button being
   pressed" and "card sliding in" become false; the card timer becomes 0.
9. "PK_NumCards" → +0x70; "PK_StartGame" → +0x74; "PK_Deal" → +0x78.
10. The sound player's sound is set to "casino_games". The limit and the meter's greatest value as in §8.3
    step 9. `Con::evaluate` runs "Poker_Activate(true);". 0x005BE6D0 on `this` with 0.

### 10.4 0x005BEFD0: update (slot 32)

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. When the sound is not ready and the handle is not null: "the sound is ready" takes 0x0049AFF0 with the
   handle.
2. The meter's update. The cash field's update when not null. When the reminder field is not null and the
   cash field is not counting, the reminder field's update.
3. A loop over the five buttons. When the button's "being pressed" bool is true: the animation time becomes
   the milliseconds plus itself; when it is greater than 30.0:
   - the hold button's current image number is read in place: the 16-bit value at +0x88 of the object at
     +0x28 of the sprite, with its top three bits dropped and the remaining 13 sign-extended; the image is
     set to (that plus 1) modulo 4, signed;
   - the press count goes up by 1; the animation time becomes 0;
   - when the count is at least 2, the bool becomes false and the count 0.
4. A second loop over i from 0 to 4.
   - **When the card's "sliding in" bool is true and both fields are idle** (as in §8.4): the card timer
     becomes the milliseconds plus itself; the card is made visible; v is the truncation of ((the timer
     times 3.0) plus −600.0); the position is set to (95·i − v + 38, 105). When the timer is greater than
     200.0: the position is set to (95·i + 38, 95); when the sound is ready, "cards_flip" is started; the
     bool becomes false and the timer 0. Then return.
   - **Otherwise, when i is 4 and "a winner check is wanted" is true:** the animation time becomes the
     milliseconds plus itself; when it is greater than 100.0: §10.2 with the result of 0x005BE9D0 on `this`;
     0x005BE6D0 with 2; the bool becomes false and the animation time 0.

## 11. `SlotMachineHUD` (table 0x00752814, 0x88 bytes)

Layout: +0x28 sound player handle; +0x2C bool "the sound is ready"; +0x30 layer; +0x34, +0x38, +0x3C the
three roller sprites; +0x40, +0x44, +0x48 texts (confirm, feedback, price); +0x4C cash field; +0x50 cash;
+0x54 bet; +0x58 bool "winner"; +0x5C float feedback time; +0x60 bool "flash is on"; +0x64 float flash time;
+0x68 slot state; +0x6C, +0x70, +0x74 the three rollers' symbols; +0x78, +0x7C, +0x80 the three rollers'
positions; +0x84, +0x85, +0x86 three bools "rolling".

### 11.1 0x005C11D0: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x00716298.

1. `MiniHUDElement::MiniHUDElement` with the two arguments as given. State 0. The table.
2. In rising order of offset: the byte +0x2C false; +0x30 to +0x48 zero; +0x50 zero; +0x54 takes 50; the
   byte +0x58 false; +0x5C zero; +0x64 to +0x74 zero; +0x78, +0x7C and +0x80 take 1; the three bytes from
   +0x84 false. +0x4C and +0x60 are not written.
3. Body: +0x50 takes the total cash; a sound player is created from a local description and stored at
   +0x28; the mix "duck_games" is faded in.

### 11.2 0x005C1350: update (slot 30)

One argument, the flow-time pointer; the callee removes it. No exception frame.

1. The "sound is ready" step of §10.4 step 1, with the handle at +0x28 and the bool at +0x2C.
2. For each roller whose "rolling" bool is true: its position becomes (itself plus 1) modulo 21, signed.
3. When the first roller sprite is not null: the three sprites' images are set to the three positions; the
   second and third sprites are not tested.
4. When the cash field is not null, its update.
5. When "winner" is true:
   - the price text is made invisible and the feedback text visible;
   - the feedback time becomes the milliseconds plus itself, and then the flash time the same;
   - when the flash time is greater than 200.0: the feedback text's alpha is set to 0 when "flash is on" is
     true and 255 when false (without a branch); "flash is on" is inverted; the flash time becomes 0;
   - when the feedback time is greater than 4000.0: the price text is made visible and the feedback text
     invisible; "winner" becomes false; both times become 0.

## 12. What to check first when building

- **Game versus material.** `ExoticsHUD2` has an extra bool at +0xC2 and its streamer pointer sits in the
  base part (§9); the image streamer's constructor and its "stream previous" take more values than the
  material's calls show. The smaller differences are noted in each section.
- **Defaults that are really pushed:** `Con::evaluate`'s last four values; set-text's last two; the callout
  terminate's −1; the scroller's (true, true, false); the fade properties' fourth value 0; the scroll bar
  initialiser's fifth value 0; the fade-in's fifth value 0.
- **Members expanded in place:** the three "hide" members in §1.3; "sound on activate" in §6.2; the option
  initialiser in §7.1; "set the text elements" in §8.2; "is dealing" twice in §8.4; "force the info off"
  twice and "show rep gained" in §9.3.
- **Evaluation order.** Arguments are evaluated right to left: in §5.2 the drugs minimum reads key 0x12
  before key 8; in §6.1, §9.3 the last-named object is found first; in the sound layer start the diegetic
  query comes before the name temporary.
- **Constructors** store in declaration order. §8.1 and §10.1 ignore their allocator argument and look the
  heap up by name instead; §11.1 does not.
- **Tail jumps** in §1.2 (states 2 and 5) come from a virtual call written as the last statement of a case.
- **Guarded statics:** seven keys with one guard word in §4, one key in §7.2. The three floats of §4 have no
  guard.
