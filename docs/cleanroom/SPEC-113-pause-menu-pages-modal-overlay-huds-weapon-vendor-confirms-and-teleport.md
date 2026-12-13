# SPEC-113: pause-menu pages, modal overlay HUDs, weapon-vendor confirms and the teleport HUD, 29 functions

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer: the game-object layer source for the pause-menu pages, the three
modal HUD overlay files, and the locker, satellite-phone and teleport HUD files. Every step was then read
again in the PC 1.00.2 game at the addresses given and says what the game does. No code was compiled for
this page; nothing here is confirmed by a match.

## Triage: every function on the list

| Address | Size | Real owner | What it is | Section |
| :--- | ---: | :--- | :--- | :--- |
| 0x005E2380 | 508 | `PauseMenuPageController` | activate, slot 44 | 1.2 |
| 0x005E2860 | 529 | `PauseMenuPageControllerConfig` | activate, slot 44 | 1.2 |
| 0x005E3B20 | 492 | `PauseMenuPageKeyboardConfig` | activate, slot 44 | 1.2 |
| 0x005E3080 | 444 | `PauseMenuPageDebug` | activate, slot 44 | 1.2 |
| 0x005E6140 | 444 | `PauseMenuPageStats` | activate, slot 44 | 1.2 |
| 0x005E44C0 | 508 | `PauseMenuPageOptions` | activate, slot 44 | 1.2 |
| 0x005E2C70 | 310 | `PauseMenuPageCredits` | activate, slot 44 | 1.3 |
| 0x005E2DB0 | 187 | `PauseMenuPageCredits` | deactivate, slot 45 | 1.4 |
| 0x005E3610 | 739 | `PauseMenuPageHome` | activate, slot 44 | 1.5 |
| 0x005E3DF0 | 763 | `PauseMenuPageMain` | activate, slot 44 | 1.6 |
| 0x005E5280 | 666 | `PauseMenuPageRewards` | activate, slot 44 | 1.7 |
| 0x005E5990 | 503 | `PauseMenuPageSerialize` | activate, slot 44 | 1.8 |
| 0x005E5850 | 219 | `PauseMenuPageSerialize` | handle a pending delete | 1.9 |
| 0x005E5B90 | 377 | `PauseMenuPageSerialize` | refresh the four slots' status and text | 1.10 |
| 0x005E5D10 | 554 | `PauseMenuPageSerialize` | update the element, slot 54 | 1.11 |
| 0x005B4500 | 702 | `DrugWarsHUD` | activate, slot 44 | 2.1 |
| 0x005B09A0 | 234 | `DrugWarsHUD` | deactivate, slot 45 | 2.2 |
| 0x005B4AF0 | 803 | `ViceCopHUD` | activate, slot 44 | 2.3 |
| 0x005B3610 | 397 | `ViceCopHUD` | change the heat being bought off (one bool) | 2.4 |
| 0x005B5220 | 749 | `BusinessHUD` | activate, slot 44 | 2.5 |
| 0x005B4E40 | 644 | `BusinessHUD` | set the mission description and way-point | 2.6 |
| 0x005B8FB0 | 553 | `EmpireHUD` | activate, slot 44 | 2.7 |
| 0x005B92F0 | 545 | `PimpYourMansionHUD` | activate, slot 44 | 2.8 |
| 0x005BB6D0 | 882 | `StreetWeaponHUD` | confirm | 3.1 |
| 0x005BBBD0 | 1,058 | `LockerWeaponHUD` | confirm | 3.2 |
| 0x005BC000 | 686 | `LockerWeaponHUD` | take ammunition | 3.3 |
| 0x005BC450 | 914 | `SatPhoneWeaponHUD` | confirm | 3.4 |
| 0x005B27F0 | 219 | `TeleportHUD` | handle the open and close transition | 4.1 |
| 0x005B56F0 | 260 | `TeleportHUD` | commit the teleport | 4.2 |

All 29 are in the material and all are written up. None was already described in another page. The list's
owners are right for all of them. The locker and satellite-phone functions are filed in the material under
those classes' names, but their live code is in the second modal overlay file, not in the two classes' own
files (as SPEC-094 found for `GenericWeaponHUD`). The teleport functions are in the first modal overlay file.

## 0. Things these functions use

### 0.1 Plain functions (caller cleans up unless said)

| Address | Arguments | What |
| :--- | :--- | :--- |
| 0x0043CC30 | a heap name | gives the allocator of that name |
| `AllocateInHeap` | (size, allocator) | the placement form of `new`; every object below is made with it and constructed only when it is not null, the pointer being null otherwise |
| `FindObjectByName` | a text | a front-end object |
| 0x004C0D70 | (format, values...) | formats into a shared buffer and returns it |
| `Con::evaluate` | (text, 0, 0, 0, −1) | runs script text and returns the result text. The source writes one argument; the game pushes the four defaults |
| 0x00491A70 | (format, values...) | formats and runs script text, returns the result text |
| `IsNonEmptyNonExcludedName` | a text | used as "text to bool" |
| import at 0x0072F1F0 | a text | the C library's text-to-integer |
| import at 0x0072F200 | (buffer, format, values...) | the C library's formatted print into a buffer |
| 0x00437A40 | (an `int`, a prefix text, a suffix text) | a number as formatted text. The empty text is at 0x0072FC64; the dollar sign text is at 0x0074C928 |
| 0x00431600 | none | the player's total cash |
| 0x00431630 | an `int` | changes the player's total cash by that amount |
| 0x004A4500 | a sound name | asks for a HUD sound |
| `FrontendPlaySound` | a sound name | asks for a menu sound |
| 0x006DC190 | (a text, 0) | a key made from the text |

- The data broker is the object 0x00430570 returns. On it: 0x00430580 with (key, index) reads an `int`;
  0x00430590 with (key, index) reads a float; 0x004310C0 with (key, value, 0) posts. All three remove their
  own arguments.
- The HUD manager's pointer is at 0x00827508; setting bit 0x20 of its byte at +0x59 forces the map on.
- `MapHUD2`'s instance pointer is at 0x00827514; its byte at +0x164 is "the legend may be shown".
- The tutorial manager's pointer is at 0x00823508; 0x004F7630 on it with (5, a key) sends an event.
- On a front-end object: virtual slot +0x44 sets visibility (one bool); +0x9C sets text (text, an `int`, a
  bool).

### 0.2 Menu objects

- `GenericMenuClient` is 0x44 bytes; its constructor takes the allocator. Its embedded menu is at +0x14.
  The "selected entry number" is the `int` at +0x38 plus the `int` at +0x28, read in place. The byte at
  +0x3C is "wrap".
- On the client: 0x005C51E0 adds an entry; 0x005C5320 refreshes; 0x005DBF70 gives the number of entries;
  virtual slot +0x0C moves down (a bool and a sound name; the source writes only the bool, and the game
  pushes "toggle" as the default name); slot +0x1C gives the selected entry; slot +0x20 gives the entry of
  a number.
- On the menu: 0x005C50B0 adds an item; 0x005C5ED0 initialises; 0x0058E810 gives the cursor object, on
  which 0x005C4980 sets the cursor's front-end object; 0x005C50E0 with (index, 0) selects an index; virtual
  slot +0x18 switches the menu on or off (one bool). "Switch the client's menu on or off" in the source is
  this slot called on the embedded menu, in place.
- On an entry: 0x005C4510 sets "selectable" (one bool); 0x00401260 reads it.
- A scroll bar is 0x28 bytes, constructor 0x005C4710; 0x005C4CE0 on it takes (top object, bottom object,
  number of entries, rows shown, 0). The source writes four arguments.
- A scroller is 0x4C bytes, constructor 0x005C45F0; 0x005C4670 takes three values (the source writes two;
  the third pushed is 0); 0x005C4700 takes the address of the element's scroller-interface part.

### 0.3 Shapes every activate shares

- **The base test.** Each activate first calls its base's activate with its own bool argument; when that
  returns true it returns true at once. Each returns false at the end. All take one bool and remove it.
- **Making an item.** The item's memory is allocated first. When it is not null, the front-end objects are
  found last argument first, each name being formatted from the loop's number and looked up straight away,
  and the item's constructor is called. The item, or null, is handed to 0x005C50B0. When the allocation
  gives null none of the finds is made.
- **The cursor and first refresh**: the cursor's front-end object is found by name and set; the menu is
  initialised; the client is refreshed.

## 1. Pause-menu pages

### 1.1 Layout used

All pages derive from the pause-menu page class: `HUDElement2`, then the scroller-interface part at +0x64.

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x60 | flag byte | bit 0x01 "updates", bit 0x08 "active", bit 0x10 "visible" (from `HUDElement2`) |
| +0x68 | `GenericMenuClient` pointer | the page's list |
| +0x6C | scroll-bar pointer | |
| +0x70 | scroller pointer | |
| +0x74 | `int` | the page's number |
| +0x78 | bool | the page is interactive |

The base activate is `PauseMenuPage::ActivateElement` (0x005E1C60) and the base deactivate is
`PauseMenuPage::DeactivateElement` (0x005E1CE0). The heap for everything a page makes is the one named
"Pause-Data-Heap". The plain entry class is `PauseMenuPage::PauseMenuPageItemData`: 0xC bytes, its
constructor (0x005E1ED0) takes the entry's number, which it keeps at +0x08.

### 1.2 The six list pages

All six have the same body. After the base test:

1. The allocator of "Pause-Data-Heap" is fetched and kept in a local.
2. A new `GenericMenuClient` is stored at +0x68; the address of its menu (the pointer plus 0x14, worked out
   even when the pointer is null) is kept in a local.
3. Script text is run (see the table), and the result of the "count" text, converted to an integer, is kept
   in a local.
4. A loop makes the items. Its number starts at 1 and goes up; a second register counts down from the
   number of rows. Each turn makes one item as in §0.3 and adds it to the menu.
5. A loop from 0 while less than the count (not entered when the count is not positive) makes one plain
   entry with the loop's number and adds it to the client.
6. The cursor and first refresh of §0.3.
7. A new scroll bar is stored at +0x6C, and 0x005C4CE0 is called on it with (the top object, the bottom
   object, the client's number of entries, the number of rows, 0). The arguments are worked out last to
   first: the number of entries, then the bottom object, then the top.

| | Controller 0x005E2380 | Controller config 0x005E2860 | Keyboard config 0x005E3B20 | Debug 0x005E3080 | Stats 0x005E6140 | Options 0x005E44C0 |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| Script run first | "PauseGetControllerValues();" | none here | none | none | none | "PauseGetOptionValues();" |
| Count text | "PauseGetControllerCount();" | "PauseGetConfigControllerCount();" | "PauseGetConfigKeyboardCount();" | "PauseGetCheatCount();" | "PauseGetStatCount();" | "PauseGetOptionCount();" |
| Rows | 8 | 10 | 10 | 8 | 10 | 10 |
| Item size, constructor | 0x48, 0x005E21F0 | 0x44, 0x005E26C0 | 0x44, 0x005E3990 | 0x44, 0x005E2FD0 | 0x44, 0x005E5F80 | 0x44, 0x005E4330 |
| Constructor arguments | 5 | 5 | 5 | 3 | 3 | 5 |
| Cursor | "pauseControllerCursor" | "pcConfigCursor" | "pcConfigCursor" | "pauseCheatMenuCursor" | "pauseStatsCursor" | "pauseOptionsCursor" |
| Scroll top | "pauseControllerMenuScrollTop" | "pcConfigMenuScrollTop" | "pcConfigMenuScrollTop" | "pauseCheatMenuScrollTop" | "pauseStatsMenuScrollTop" | "pauseOptionsMenuScrollTop" |
| Scroll bottom | "pauseControllerMenuScrollBottom" | "pcConfigMenuScrollBottom" | "pcConfigMenuScrollBottom" | "pauseCheatMenuScrollBottom" | "pauseStatsMenuScrollBottom" | "pauseOptionsMenuScrollBottom" |

The item constructors' arguments, first to last, are the objects of these formatted names:

- Controller: "pauseControllerBack%i", "pauseControllerItem%i", "pauseControllerItemValue%i",
  "pauseControllerMenuArrowLeft%02i", "pauseControllerMenuArrowRight%02i".
- Controller config and keyboard config (the same five): "pcConfigBack%i", "pcConfigItem%i",
  "pcConfigItemValue%i", "pcConfigMenuArrowLeft%02i", "pcConfigMenuArrowRight%02i".
- Debug: "pauseCheatMenuBack%i", "pauseCheatsMenuItem%i", "pauseCheatsMenuValue%i".
- Stats: "pauseStatsBack%i", "pauseStatsItem%i", "pauseStatsItemValue%i".
- Options: "pauseOptionsMenu%02i", "pauseOptionsMenuName%02i", "pauseOptionsMenuValue%02i",
  "pauseOptionsMenuArrowLeft%02i", "pauseOptionsMenuArrowRight%02i".

**Controller config differs at the start**: before the base test it runs "SetConfigControllerConfigActionMap(
true );" and then "PauseConfigControllerInit();". In the other five the base call is the first thing.

### 1.3 0x005E2C70: `PauseMenuPageCredits`, activate

Layout: +0x7C eleven text-object pointers; +0xA8 a smooth text scroller (0x58 bytes); +0x100 a sound-player
handle. 0x10 bytes of locals.

1. The base test. The allocator of "Pause-Data-Heap" is fetched and not used.
2. 0x005A2C10 on the scroller with 20 (the height of an item).
3. A loop of eleven turns, its number from 1 to 11; the count-down is kept in the function's own argument
   slot. Each turn: the object named by "pauseCreditsItem%i" is found and stored in the next pointer; its
   text is set to the result of formatting "Credits %d" with the number, with (0, true); 0x005A2D20 on the
   scroller with the pointer.
4. The number of lines is the integer value of the result of "PauseGetCreditsCount();". 0x005A2C20 on the
   scroller with (10, the number of lines, 20, true, 5000.0, 1). The source writes the first four.
5. A local description record of two words: a byte at +0 set to false and an `int` at +4 set to 2 (the
   record's own starting value). 0x0049C3D0 with its address gives the sound player's handle, stored at
   +0x100.
6. 0x0049C480 with "credits" looks the sound up; when it is found, the word at +0x24 of the result is set
   to 0x101.
7. A temporary name is built from "credits" by 0x0043FEE0, and 0x0049CD30 is called with (the handle, the
   name's address, 0, 0).

### 1.4 0x005E2DB0: `PauseMenuPageCredits`, deactivate

1. The base test with `PauseMenuPage::DeactivateElement`.
2. The eleven pointers at +0x7C are set to null, one store each, in rising order.
3. 0x005A2C70 on the scroller.
4. When the scroll bar (+0x6C) is not null: its empty destructor (0x005E1BB0) and `OperatorDelete`, and the
   pointer is cleared.
5. When the sound handle is not null: 0x0049AEC0 with it, and the handle is cleared.
6. 0x00491A70 with ("PauseMenuSetCurrentPage( false, %s );", the element's name from 0x00673C00). Return
   false.

### 1.5 0x005E3610: `PauseMenuPageHome`, activate

Layout: +0x7C the page selected last; +0x80 the page icon; +0x84 the page text; +0x88 the "no save" text;
+0x8C the home rectangle. The static bool "the opening sequence is on" is the byte at 0x00822C02, read in
place every time.

1. The base test. The allocator is fetched.
2. Four objects are found and stored, each followed at once by a visibility call: "pauseHomePoly" into
   +0x8C, made visible; "pauseHomePageIcon" into +0x80, "pauseHomePageText" into +0x84 and
   "pauseHomeNoSaveText" into +0x88, each made invisible.
3. A new `GenericMenuClient` is stored at +0x68.
4. A local `int` **no debug page** starts at 0 and becomes 1 when the result of "IsPauseDebugMode();" is
   not true.
5. A loop of eight turns, its number from 1 to 8. Each turn:
   - the text object named by "pauseHomeMenuText%i" is found first and kept;
   - an item of 0x38 bytes is allocated; when that works, the object named by "pauseHomeMenuPoly%i" is
     found and the constructor 0x005E34D0 is called with (that object, the text object); the item or null
     is added to the menu;
   - when the opening sequence is on and the text object is not null: on the first turn its text is set to
     "[PAUSE_OPTIONS]", on the second to "[PAUSE_LOAD]", each with (0, 0).
6. A loop from 0 while less than (8 minus "no debug page", the latter read as a 16-bit value): when the
   opening sequence is on, only the numbers 3 and 4 pass. For each that passes an entry of 0xC bytes is
   made by 0x005E3430 with the number and added to the client.
7. When "no debug page" is greater than 0 (as a 16-bit value) and the opening sequence is off: one more
   entry is made with the number 10 and added; then the object named "pauseHomeMenuText8" is found and,
   when it is not null, its text is set to "[PAUSE_QUIT]" with (0, 0).
8. The cursor ("pauseHomeMenuCursor") and first refresh.
9. When +0x7C is 0: 0x004310C0 on the broker with (0xD1, the menu's selected index, 0). The index is the
   `int` at +0x28 of the client, read in place.
10. The client's selected entry is fetched. While it is not null and its `int` at +0x08 differs from +0x7C:
    the client moves down with (true, "toggle") and the selected entry is fetched again.
11. 0x005E3370 on `this` (set the page icon). Return false.

### 1.6 0x005E3DF0: `PauseMenuPageMain`, activate

Layout: six text-object pointers at +0x80, +0x84, +0x88, +0x8C, +0x90 and +0x94 (reputation, exotics, turf,
balls, product, cash). 0x10 bytes of locals hold an array of four text pointers.

1. The base test.
2. A local bool **in the mansion mission** is the result of "IsInMansionMission();" as a bool.
3. The object named "pauseMainTurfText" is found. When it is not null: the integer value of
   "TOM_GetActiveTurf();" is taken; the local array is filled with "[TURFTITLE_LittleHavana]",
   "[TURFTITLE_Downtown]", "[TURFTITLE_SouthBeach]", "[TURFTITLE_NorthBeach]". In the mansion mission the
   text is set to "[TURF]"; otherwise to the result of formatting "%s [TURF]" with the array's entry for
   the turf. Both with (0, 0).
4. The allocator of "Pause-Data-Heap" is fetched and not used.
5. For each of the six pointers that is not null, a value is worked out and the text is set to
   0x00437A40's result with (0, true):
   - reputation: the sum of broker key 0x57 at indices 0, 1 and 2; in the mansion mission 20,032,016
     instead. Prefix and suffix empty.
   - exotics: broker key 0x31 (index 0), or 69 in the mansion mission. Then broker key 0x30 is read and the
     suffix is the result of formatting "/%i" with it. Prefix empty.
   - turf: 100 in the mansion mission; otherwise the integer value of
     "TOM_GetTurfOwnershipLevel( TOM_GetActiveTurf() );". Prefix and suffix empty.
   - balls: broker key 0x4C, or 1,000,000 in the mansion mission.
   - product: broker key 0x12, or 2,500,000.
   - cash: broker key 0x0E is read first and then key 0x0D, and the two are added; in the mansion mission
     65,884,703 instead. The prefix is the dollar-sign text.
6. Return false.

### 1.7 0x005E5280: `PauseMenuPageRewards`, activate

Layout: +0x7C a second `GenericMenuClient` (the cheat-entry letters); +0x80 which of the two is current
(1 the rewards list, 2 the entry); +0x84 the "deselected" layer; +0x88 the "selected" layer.

1. The base test.
2. "pauseCheatsSelectedLayer" is found into +0x88 and "pauseCheatsDeselectedLayer" into +0x84. The
   allocator is fetched.
3. A new client is stored at +0x68 and a second at +0x7C; the addresses of the two menus are kept in locals.
4. A loop of seven turns, its number from 1 to 7 (the count-down is in the argument slot). Each turn:
   - an item of 0x44 bytes, constructor 0x005E5040, with the objects of "pauseRewardsBack%i",
     "pauseRewardsItem%i" and "pauseRewardsItemValue%i", is added to the first menu;
   - an item of 0x84 bytes, constructor 0x005E5130, with the objects of "pauseCheatBar%i" and
     "pauseCheatLetter%i", is added to the second menu;
   - a plain entry with the number 0 is added to the second client.
5. 0x005E48D0 on `this` (build the entries). 0x005E4980 on `this` with 0x20 (fill the entry with spaces).
6. The cursor ("pauseRewardsCursor") is set on the first menu. Both menus are initialised, the first and
   then the second; both clients are refreshed in the same order.
7. A new scroll bar at +0x6C, with ("pauseRewardsMenuScrollTop", "pauseRewardsMenuScrollBottom", the first
   client's number of entries, 7, 0).
8. The class's "switch to a list" member with 1, expanded in place: +0x80 becomes 1. When both clients are
   not null: the second client's menu is switched off and the first's on; 0x005E4AD0 on `this`; and when
   both layers are not null, the "selected" layer is made invisible and the "deselected" one visible.
9. Return false.

### 1.8 0x005E5990: `PauseMenuPageSerialize`, activate

Layout:

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x7C | pointer | the save-game menu handler. It starts with four slot records of 12 bytes: an `int` status (0 empty, 1 filled, 2 damaged) and an 8-byte date |
| +0x80 | float | milliseconds since the last refresh |
| +0x84 | bool | no slot can be selected |
| +0x85 | bool | check the dialog's answer |
| +0x86 | bool | a load has completed |
| +0x87 | bool | first entry |
| +0x88 | bool | the status needs refreshing |
| +0x89 | bool | close the page |
| +0x8A | bool | saving was disabled on entry |
| +0x8C | `int` | slot waiting to be deleted, −1 none |
| +0x90 | `int` | new-profile state (1 requested, 3 saving) |

The save-game controller is what 0x00484EA0 returns. The system dialog is what 0x005D9BA0 returns; its
pointer is also the static at 0x0082A2A8, and "the dialog is active" is bit 0x08 of its byte at +0x60.

1. The base test.
2. 0x004F0D30 on the object 0x004F1010 returns (the player-profile manager is reset).
3. The allocator is fetched; a new client is stored at +0x68.
4. One loop of four turns, its number from 1 to 4: an item of 0x44 bytes, constructor 0x005E5960, with the
   objects of "pauseSaveMenuBack%i", "pauseSaveMenuItem%i" and "pauseSaveMenuValue%i", is added to the
   menu; then a plain entry with (the number minus 1) is added to the client.
5. The cursor ("pauseSaveCursor") and first refresh.
6. The object named "pauseLoadModeText" has its text set to "[ST_LOAD]" with (0, 0); it is not tested for
   null.
7. 0x00485100 on the controller gives the handler, stored at +0x7C. 0x004850B0 on the controller gives the
   bool stored at +0x8A. The controller's byte at +0x80 is set to 0 (the controller is fetched a third time
   for this).
8. `SystemDialogBox::OpenSystemDialog` on the dialog with eight values: (0, "[ACCESSING_CARD]", true, 0, 0,
   0, 0, 0). Then 0x005D9E90 on the dialog with 500.0. The material passes 3000.0 here; the game's value is
   500.0.
9. When the byte at 0x00822C14 is not 0: "SetBlockingActionMap( true );" is run.
10. +0x80 becomes 0.0, +0x87 and +0x88 true, +0x84 false, +0x8C −1. Return false.

### 1.9 0x005E5850: handle a pending delete

No arguments; returns a bool: whether +0x8C is still 0 or more at the end.

1. When +0x8C is less than 0, return false.
2. When 0x00484FE0 on the controller is false and the dialog is active: 0x005DA7F0 on the dialog with true;
   0x005DACC0 on the dialog with true; 0x00486400 on the controller with 0; +0x8C becomes −1.
3. Otherwise, when the dialog is not active: the answer is 0x005DACC0 on the dialog with false. When it is 2
   (yes), 0x00486450 on the controller with (0, 0, +0x8C). Otherwise, when it is 4 (no), 0x005DA7F0 on the
   dialog with true. Then +0x8C becomes −1 and 0x005DACC0 is called on the dialog with true.
4. The result is worked out from +0x8C read back, with "greater than or equal to 0".

Every use of the dialog and of the controller fetches it again by its getter.

### 1.10 0x005E5B90: refresh the four slots

No arguments. 0x90 bytes of locals: two text buffers of 64 characters, a copy of a date, a counter.

1. +0x84 becomes true.
2. For each of the four slots (the offset into the handler steps by 12, the slot number by 1):
   1. The status is read. A local bool **selectable** is whether it is not 0.
   2. The client's entry for the slot number is fetched (slot +0x20); when it is not null, 0x005C4510 on it
      with "selectable".
   3. When selectable, +0x84 becomes false.
   4. The message, printed into the first buffer: for status 2, "[DAMAGED_TEXT]"; for status 0,
      "[SAVESLOT_EMPTY]"; otherwise the date. The date's eight bytes are copied to a local; its fields are
      a 16-bit year at +0, then single bytes: month +2, day +3, hour +4, minute +5, second +6. The format
      is the text at 0x007595FC (three numbers separated by slashes, a dash, three separated by colons;
      the third is four digits wide, the others two). When the `int` at +0x04 of the object 0x0067B9F0 returns is
      0xACCD or 0xADCD the values are day, month, year, hour, minute, second; otherwise month, day, year,
      hour, minute, second. The two cases share the call.
   5. The class's "set an item's text" member, expanded in place: "pauseSaveMenuValue%i" is printed into
      the second buffer with (the slot number plus 1); that buffer is passed alone to 0x004C0D70 and the
      result to `FindObjectByName`; when the object is not null its text is set to the message with
      (0, true).
3. The client is refreshed.

The source also reads a "mission status" from the handler at the top of each turn; nothing of it is left.

### 1.11 0x005E5D10: `PauseMenuPageSerialize`, update the element

One argument, a pointer to the flow-time record (the float at +0x08 is the milliseconds); the callee removes
it. The dialog is read from the static at 0x0082A2A8 here, not through its getter.

1. When bit 0x01 of +0x60 is clear, return. The base update (0x005E1C10) with the argument.
2. When §1.9 returns true, return.
3. When the dialog is active: +0x85 becomes true; return.
4. The controller is fetched into a local.
5. **First entry (+0x87 true):** when the controller's `int` at +0x3C is 0 (its work is done): §1.10; then,
   when +0x84 is false, the first slot whose status is 1 is looked for, in order, and when one is found
   0x005C50E0 is called on the menu with (its number, 0); +0x87 becomes false. When the work is not done
   nothing happens in this step.
6. **Otherwise, when the controller's work is done:**
   1. The answer is 0x005DACC0 on the dialog with false. A local bool **retry** is whether it is 2 or 8.
   2. When +0x88 is true: it becomes false; §1.10; and when +0x84 is true: when "retry" is false +0x89
      becomes true, and when the answer is 0, 0x005E5930 (show the "no files" message).
   3. Otherwise, when +0x89 is true: the element's virtual slot +0x104 (go back) is called, +0x89 becomes
      false, and the function returns.
   4. Otherwise, when the answer is neither 2 nor 8: when +0x84 is true and the answer is neither 0x10 nor
      4, 0x005E5930. Then, when the answer is not 0, the controller's byte at +0x75 is false and
      0x00484D50 on the handler is true: +0x89 becomes true and the function returns. Otherwise 0x005DACC0
      on the dialog with true.
   5. When (+0x80 is greater than 1000.0, or "retry") and +0x89 is false: +0x80 becomes 0.0, +0x88 true,
      0x00486400 on the controller (fetched again) with 0, and 0x005DACC0 on the dialog with true.
   6. The milliseconds are added to +0x80; the game loads the milliseconds first and adds the member.
7. When +0x90 is 1 and +0x86 is true: the client's selected entry is fetched; when it is selectable
   (0x00401260), 0x00485790 on the controller with (2, the entry's number at +0x08); +0x90 becomes 3.

Step 7 also runs after step 5 and after a step 6 that did not return, and when the controller's work is not
done.

## 2. Modal overlay HUDs

All five derive from `HUDElement2` and one more one-pointer base at +0x64, with the scroller-interface part
at +0x68. The base activate is `HUDElement2::ActivateElement` and the base deactivate
`HUDElement2::DeactivateElement`. In the first overlay file the modal heap's name is read from the pointer
variable at 0x007D4514 and the scripted-event heap's name from 0x007D4504; the second overlay file has its
own pointer variable, 0x007D479C; `EmpireHUD` passes the text "Front-end Modal" directly.

### 2.1 0x005B4500: `DrugWarsHUD`, activate

Layout: +0x5C an image streamer; +0x6C the turf list; +0x70 the front list; +0x74 the current list; +0x78
the scroller; +0x98 two bar-meter pointers; +0xA8 the turf overlay layer; +0xAC four overlay pointers.

1. The map is forced on (§0.1). The base test.
2. The allocator of the modal heap is fetched.
3. A new image streamer of 0x270 bytes, constructor 0x0043BC60 with seven values: (the empty text, the
   scripted-event heap's name, 6, false, 0, true, 0), is stored at +0x5C. The source writes five.
4. A new client is stored at +0x6C; its menu's address is kept.
5. A loop of four turns, its number from 1 to 4:
   - when the menu's address is not null (tested every turn): an item of 0x68 bytes, constructor
     0x005B0EA0, is made with five arguments, first to last: the object of "DW_TurfMeterBack%i"; the object
     of "DW_MenuItem%i"; the formatted text "DW_TurfMeterTop%i" itself; the formatted text
     "DW_TurfMeterBack%i" itself; the object of "DW_TurfIcon%i". It is added to the menu.
   - an entry of 0x10 bytes, constructor 0x005B1210 with (the number minus 1, −1), is added to the client.
6. The cursor ("DrugWarsTurfCursor") is set on the menu reached again through +0x6C; the menu is
   initialised; the client is refreshed; the menu is switched off.
7. A loop of two turns, its number 1 and 2: a new bar meter of 0x2C bytes (constructor 0x005A24A0) is
   stored at the next pointer from +0x98. On it: virtual slot +0x30 with (the formatted text
   "DrugWarsStatBarTop%i", the formatted text "DrugWarsStatBarBottom%i"), the second formatted first;
   virtual slot +0x2C with (50, 0, 0); 0x005A2750 with (20, 20, 20).
8. On the first meter, virtual slot +0x10 with 1.5 and then again with 1.4.
9. 0x005B2A30 on `this` (switch to the turf list). 0x005B0AF0 on `this` (SPEC-050). When the layer at +0xA8
   is not null it is made visible.
10. "DrugWarsHUD_SetActionMap(true);" is run.
11. A new scroller is stored at +0x78; 0x005C4670 on it with (true, false, 0); 0x005C4700 with the address
    of +0x68.
12. The map's "legend may be shown" byte becomes true. Return false.

### 2.2 0x005B09A0: `DrugWarsHUD`, deactivate

1. The base test with `HUDElement2::DeactivateElement`.
2. 0x005AAB50 on the map instance with false. When the layer at +0xA8 is not null it is made invisible.
3. When the streamer (+0x5C) is not null: its destructor 0x0043BDD0, `OperatorDelete`, and the pointer is
   cleared.
4. The scroller (+0x78), the turf list (+0x6C) and the front list (+0x70), in that order: when not null,
   virtual slot 0 with 1, and the pointer is cleared.
5. The two meters at +0x98, in a loop: the same.
6. The four overlay pointers at +0xAC are cleared and +0x74 is cleared.
7. "DrugWarsHUD_SetActionMap( false );" is run. The map's "legend may be shown" byte becomes false. Return
   false.

### 2.3 0x005B4AF0: `ViceCopHUD`, activate

Layout: +0x6C the cash text; +0x74 the cash on entry; +0x78 the cash now; +0x7C a bool "the map is
suppressed"; +0x80 the list; +0x84 the scroller. An entry here is 0x18 bytes: +0x08 the heat on entry,
+0x0C the heat now, +0x14 the cash spent.

1. When +0x7C is false the map is forced on. The base test.
2. The allocator is fetched. A new client is stored at +0x80, and its "wrap" byte (+0x3C) is set to false
   without a null test. The menu's address is kept.
3. A loop of two turns, its number 1 and 2: when the menu's address is not null, an item of 0x50 bytes,
   constructor 0x005B37C0, is made with seven arguments, first to last: the objects of "PayHeatMenuItem%i",
   "PayHeatMenuBack%i" and "PayHeatIcon%i"; the formatted text "DL_PayHeatMeter%i" itself; the objects of
   "PayHeatCash%i", "PayHeatLeft%i" and "PayHeatRight%i". It is added to the menu.
4. Four broker `int`s are read in this order: key 0x20 (police heat), 0x22 (gang heat), 0x21 (police heat's
   greatest value), 0x23 (gang heat's greatest value).
5. Two entries are made by 0x005B16D0 and added to the client: first (police heat, its greatest value), then
   (gang heat, its greatest value).
6. The cursor ("PayHeatCursor") is set on the menu reached again through +0x80; the menu is initialised;
   the client is refreshed.
7. The total cash (0x00431600) is stored at +0x74 and +0x78.
8. The class's "update the display" member, expanded in place: when +0x6C is not null its text is set to
   0x00437A40's result with (the cash, the dollar-sign text, the empty text) and (0, true); the client is
   refreshed.
9. 0x00491A70 with ("ViceCopHUD_CreateActionMap( true, %s );", "true" when +0x7C is true, else "false").
10. A new scroller is stored at +0x84; 0x005C4670 on it with (true, whether +0x7C is not 0, 0); 0x005C4700
    with the address of +0x68.
11. "PayCopHeatConfirmLabel" and then "PayCopHeatHideLabel" are found. When +0x7C is true: the first is
    made invisible and the second's text is set to "[XCONFIRM]" with (0, 0).
12. The map's "legend may be shown" byte becomes true. Return false.

### 2.4 0x005B3610: `ViceCopHUD`, change the heat (one bool: give back)

The callee removes the argument. Its two callers are the scroller-interface "left" and "right" stubs at
0x005B4E20 and 0x005B4E30, which pass false and true.

1. When bit 0x10 of +0x60 is clear (not visible), return.
2. The selected entry number is 0, or the client's (read in place) when +0x80 is not null.
3. The reputation level is 0x004317D0's `int`. The **step** is broker float key 0x5B, index 0. The **rate**
   is the broker float of key 0x5C when the selected number is 0 and 0x5D otherwise, at the index given by
   the reputation level (converted to float and back to an unsigned integer by truncation). The **price**
   is the rate times the step.
4. The entry is the client's selected entry (slot +0x1C).
5. **Give back (argument true):**
   - when the heat now equals the heat on entry, return (the display is not updated);
   - when (the heat now, as a float, plus the step) is greater than the heat on entry: the heat now becomes
     the heat on entry;
   - otherwise the heat now goes up by the step truncated to an integer, the truncation done in place by
     switching the rounding mode;
   - the price is converted by the run-time helper `_ftol2`; +0x78 goes up by it and the entry's cash spent
     goes down by it.
6. **Pay (argument false):**
   - when the heat now is 0, return;
   - when +0x78, as a float, is less than the price: skip to step 8 (no sound);
   - when the heat now, as a float, is less than the step, the heat now becomes 0; otherwise it goes down
     by 0x00437550's result for the step (a float-to-integer function, caller cleans up);
   - the price is converted by `_ftol2`; +0x78 goes down by it and the entry's cash spent goes up by it.
7. When +0x80 is not null, the HUD sound "cash" is asked for.
8. 0x005B1480 on `this` (update the display).

### 2.5 0x005B5220: `BusinessHUD`, activate

Layout: +0x6C the list; +0x70 the scroller; +0x74 the number of generated missions; +0x79 a bool "opened
from the drug wars screen"; +0x7C the current player character (0 is the main one); +0x80 the mission
description text object.

1. The map is forced on. The base test. The allocator is fetched.
2. +0x7C takes broker `int` key 0x95 (index 0).
3. A new client is stored at +0x6C; the menu's address is kept.
4. A local bool **generated** is the result of "ML_IsMissionListGenerated();". +0x74 becomes 6 when it is
   true and 0 otherwise.
5. A loop of three turns, its number 1 to 3: when the menu's address is not null, an item of 0x3C bytes,
   constructor 0x005B1F00, with the objects of "BM_MenuItem%i", "BM_MenuBack%i" and "BM_MenuSprite%i", is
   added to the menu.
6. A loop of three turns from 0: an entry of 0x14 bytes, constructor 0x005B22B0 with (1, the number,
   "generated"), is added to the client.
7. When the menu's address is not null and +0x7C is 0:
   - an item of 0x50 bytes, constructor 0x005B2030, is made with (the object named "BM_HenchmenTitle", the
     object named "BM_MenuBack4", the text "BM_Henchmen", the text "BM_HenchmenBack"); "BM_MenuBack4" is
     found first;
   - when +0x7C is greater than 0 (signed; it cannot be here, but the test is in the game), the item's
     `int` at +0x4C becomes +0x7C minus 1;
   - the item is added to the menu;
   - an entry of 0x28 bytes, constructor 0x005B22E0 with (the item's +0x4C, "generated"), is made; when
     +0x7C is greater than 0 it is made not selectable; it is added to the client.

   Otherwise: the object named "BM_HenchLayer" is found and, when not null, made invisible.
8. The cursor ("BM_MenuCursor") is set on the menu reached again through +0x6C; the menu is initialised;
   the client is refreshed.
9. When "generated" is false, "MissionList_Generate();" is run. Otherwise 0x005B4270 on `this` (update the
   button labels) and then §2.6.
10. "BusinessHUD_SetActionMap(true);" is run. +0x79 becomes false.
11. A new scroller is stored at +0x70; 0x005C4670 with (true, false, 0); 0x005C4700 with the address of
    +0x68. The map's "legend may be shown" byte becomes true. Return false.

### 2.6 0x005B4E40: `BusinessHUD`, set the mission description

No arguments, no result. 0x28 bytes of locals: an array of three text pointers (used twice), a position
vector, a copy of the player's position, and three floats for the clamp.

1. When +0x80 is null, the object named "BM_MissionDesc" is found and stored there.
2. When 0x0063F050 (no arguments) is true: when +0x80 is not null its text is set to
   "[CANNOT_START_MISSION]" with (0, 0); return.
3. Locals: the **mission number**, −1; the **henchman**, −1. When the list (+0x6C) is not null, with N the
   selected entry number:
   - N less than 3: the selected entry is fetched; when its byte at +0x10 is true, the mission number is N;
   - otherwise: the selected entry is fetched; H is its `int` at +0x24; when its byte at +0x20 plus H is
     true, the mission number is H plus N and the henchman is H.
4. A local bool **available**, false. When the henchman is greater than −1 and less than 3: the array is
   filled with "Alternate_Driver", "Alternate_Enforcer", "Alternate_Assassin", and "available" is the
   result, as a bool, of 0x00491A70 with ("IsAlternateUnlocked(%s);", the array's entry).
5. A local bool **in Miami** is the result of "IsTonyInMiami();".
6. When +0x80 is not null:
   - the description is null, or, when the mission number is greater than −1, the result of 0x00491A70
     with ("ML_GetMissionDesc( %i );", the mission number);
   - when the henchman is in the range of step 4: the array is refilled with
     "[BUSINESS_ALT_DRIVER_PURCHASE]", "[BUSINESS_ALT_ENFORCER_PURCHASE]",
     "[BUSINESS_ALT_ASSASSIN_PURCHASE]". The text starts as the description, or as
     "[BUSINESS_ALT_UNAVAILABLE]" when not in Miami; then, when "available" is false, it is the array's
     entry instead;
   - otherwise the text is the description, or the empty text when the description is null;
   - the text is set with (0, 0).
7. When the henchman is greater than −1 and ("available" is false or "in Miami" is false):
   "SetDesiredWaypoint( false );" is run, and return.
8. Otherwise, when +0x74 is at least 6:
   - a position is read by 0x004C11A0 (the address of the result, the result text of 0x00491A70 with
     ("BusinessHUD_CreateWaypoint( true, %i );", the mission number));
   - the player's position (the `CharacterObject` at 0x00825A78, +0x64) is copied to a local;
   - the distance between them: the differences are position minus player, the squares summed z, then y,
     then x, then the square root; its absolute value is taken by clearing the sign bit, and it is
     multiplied by 4.0;
   - the position's y becomes the result of 0x00402990 with the addresses of three float locals: the
     distance, 400.0 and 2250.0. That is a real call to a clamp taking its three values by address;
   - 0x005A9750 on the map instance with (the position by value, 0.005, 1.0, true).

### 2.7 0x005B8FB0: `EmpireHUD`, activate

Layout: +0x6C the list; +0x70 the scroller; +0x78 the next modal screen (−1 none); +0x7C a bool "the exit
sound was played"; +0x7D a bool "in a distribution mission".

1. The map is forced on. The base test.
2. The allocator of the heap named "Front-end Modal" is fetched.
3. A new client is stored at +0x6C and its menu's address is kept; +0x7C becomes false. The game has two
   copies of these stores, one for the allocation that worked and one for null (where the kept address is
   the number 0x14).
4. A loop of three turns from 0:
   - when the menu's address is not null: an item of 0x3C bytes, constructor 0x005B6C40, with the objects
     of "E_MenuItem%i", "E_MenuBack%i" and "E_Icon%i" (each formatted with the number plus 1), is added to
     the menu;
   - a new entry of 8 bytes, `GenericMenuItemData::GenericMenuItemData`, is made;
   - on the first turn only, the result of "IsSatPhoneOwned();" as a bool is kept in a local byte and
     0x005C4510 is called on the entry with it (the entry is not tested for null);
   - the entry is added to the client.
5. The cursor ("E_MenuCursor") is set on the menu reached again through +0x6C; the menu is initialised;
   the client is refreshed.
6. "EmpireHUD_SetActionMap(true);" is run.
7. A new scroller is stored at +0x70; 0x005C4670 with (true, false, 0); 0x005C4700 with the address of
   +0x68.
8. +0x78 becomes −1. +0x7D takes the result of "IsInDistributionMission();" as a bool. 0x005B80F0 on `this`
   (update the text panel).
9. The map's "legend may be shown" byte becomes true. 0x004310C0 on the broker with (0x9A, 0, 0). Return
   false.

### 2.8 0x005B92F0: `PimpYourMansionHUD`, activate

Layout: +0x6C the list; +0x70 the scroll bar; +0x74 the scroller; +0x88 a float wait timer; +0x8C the cash.

1. The base test (first thing; the map is not forced on here).
2. When the player (the pointer at 0x00825A78) is not null, its virtual slot +0xF8 is called with (true, 1).
   The source writes only the bool.
3. Three script texts are run in this order: "SetCharacterContextsEnabled( false );",
   "SetBlockingActionMap(false);", "DEC_ON();".
4. 0x004366C0 on the object whose pointer is at 0x0080AC04 with (false,
   "PimpYourMansionHUD::ActivateElement").
5. The allocator of the modal heap is fetched through the pointer variable at 0x007D479C.
6. A new client is stored at +0x6C and its menu's address is kept (two copies of the stores, as in §2.7).
7. A loop of ten turns from 0: an item of 0x40 bytes, constructor 0x005B6730, is made with four arguments,
   first to last: the object of "PYM_MenuItem%02i", the object of "PYM_MenuText%02i" (both formatted with
   the number plus 1), null, and the number. It is added to the menu. Here the menu's address is not tested.
8. The cursor's object ("PYM_RedHighlight") is set.
9. The total cash (0x00431600) is stored at +0x8C. 0x005B7EC0 on `this` with −1 (build the entries).
10. The menu is initialised and the client refreshed.
11. A new scroll bar is stored at +0x70, with ("PYM_ScrollFront", "PYM_ScrollBack", the client's number of
    entries, 10, 0), worked out last to first.
12. The HUD sound "drugs". 0x005B8EA0 on `this` and then 0x005B65D0 on `this` (select the held item; update
    the cash text).
13. Bit 0x01 of +0x60 is set. +0x88 becomes 0.0.
14. A new scroller is stored at +0x74; 0x005C4670 with (true, false, 0); 0x005C4700 with the address of
    +0x68. Return false.

## 3. Weapon-vendor HUDs

Layout used (from LAYOUT-GenericWeaponHUD): +0xBC the two panels' lists (0 the vendor's, 1 the player's);
+0xE4 the cash; +0xF8 the current panel; in `SatPhoneWeaponHUD` +0xFC a bool "something was bought". A
panel entry: +0x0C the weapon's number; +0x10 the price; +0x14 the ammunition; +0x20 the clip size (−1 for
none); +0x2C a bool "is an upgrade".

On the element: virtual slot +0xF4 rebuilds one panel's entries (the panel number); slot +0xF8 sets the
button labels and is reached by a tail jump at every place below where it is the last call; 0x005B96A0
sets the detail panels; 0x005BB550 with (an entry, a panel number, a bool) says whether the weapon or
ammunition fits.

The script formats, by address: 0x00751F58 "WM_BuyUpgrade(%i, %i);"; 0x00751F18
"WM_ChangeInventoryData(%i, %i, %s, %i);"; 0x00751A88 "WM_SetInventoryData(%i, %i, %s, %i);"; 0x00751998
"WM_GetWeaponData( %i, %i, %s );" (with spaces); 0x00751FC8 "WM_GetWeaponData(%i,%i,%s);" (without);
0x00751E9C "WM_GetMaxCount(%i,%i,%i);"; 0x007519C0 "WM_GetAmmoIndexofWeapon(%i, %i);". The three field
names passed for `%s` are the texts at 0x00751AB0, 0x00751E2C and 0x007519B8: the words count, ammo and
price, each with a double-quote character before and after it inside the text. Below they are written
*count*, *ammo* and *price*. Every "moves down" is the client's slot +0x0C with (true, "toggle").

**The smaller of two**, used in §3.2 and §3.3: the first value is tested as less than the second; when it
is, the first is taken, otherwise the second.

### 3.1 0x005BB6D0: `StreetWeaponHUD`, confirm

No arguments. Its one caller is the forwarding stub at 0x005BD976.

**Panel 0.** Nothing unless the vendor's list (read directly from +0xBC) has more than 0 entries. E is the
selected entry of the current panel's list. Nothing unless the cash is at least E's price.

- *E is an upgrade:*
  1. 0x00491A70 with (the buy-upgrade format, 0, E's weapon number).
  2. The total cash is changed by minus the price, and +0xE4 goes down by the price.
  3. P is the vendor list's selected entry number minus 1, taken before the rebuild.
  4. Panel 0 is rebuilt and its list refreshed. The list moves down P times (not at all when P is not
     positive).
  5. Panel 1 is rebuilt and its list refreshed.
  6. The menu sound "wi_select_m16grenade"; the detail panels; the button labels.
- *Otherwise:* when 0x005BB550 with (E, 1, false) is false, or the cash is less than the price (tested
  again), the HUD sound "neg" is asked for. Otherwise:
  1. The change format with (1, the weapon number, *count*, 1).
  2. The integer value of the get-data format (with spaces) with (1, the weapon number, *ammo*); when it is
     0, the set format with (1, the weapon number, *ammo*, E's clip size).
  3. The total cash is changed by minus the price, and +0xE4 goes down by it.
  4. The current panel's list is refreshed; panel 1 is rebuilt and its list refreshed.
  5. With a counter from 0: the player's list's entry 0 is fetched (slot +0x20). While that entry's weapon
     number differs from E's: the player's list moves down; the counter goes up; when it is no longer less
     than the list's number of entries the loop ends; otherwise the entry of the counter is fetched.
  6. The same sound, detail panels and button labels as above.

**Panel 1.** Nothing unless the player's list (read directly from +0xC0) has more than 0 entries. E is the
selected entry of the current panel's list. Nothing when E's ammunition is 9999 or more, or its clip size
is −1. When 0x005BB550 with (E, the current panel, true) is false, the HUD sound "neg". Otherwise:

1. The ammunition's number is the integer value of the ammo-index format with (the current panel, the
   weapon number). The price is the integer value of the get-data format (with spaces) with (the current
   panel, that number, *price*).
2. When the cash is less than the price, return with no sound.
3. The total cash is changed by minus the price, and +0xE4 goes down by it.
4. The greatest count is the integer value of the max-count format with (the current panel, the weapon
   number, 1). E's ammunition goes up by its clip size; when it is then greater than the greatest count it
   becomes the greatest count.
5. The set format with (the current panel, the weapon number, *ammo*, E's ammunition).
6. The current panel's list is refreshed; the menu sound "wi_select_law"; the button labels.

### 3.2 0x005BBBD0: `LockerWeaponHUD`, confirm

No arguments. Its one caller is the stub at 0x005BD9D6. One 4-byte local.

**Panel 0.** When the locker's list has no entries, or 0x005BB550 with (E, 1, false) is false for the
selected entry E, the HUD sound "neg". Otherwise:

1. When E's weapon number is 6: the tutorial event with the key of "PurchasedUzi". The tutorial manager's
   pointer is read before the key is made.
2. The change format with (0, the weapon number, *count*, −1), then with (1, the weapon number, *count*, 1).
3. Three integer values: L from the get-data format (without spaces) with (0, the weapon number, *ammo*); T
   from the same with (1, ...); M from the max-count format with (1, the weapon number, 1). The amount is
   the smaller of L and (M minus T).
4. The change format with (0, the weapon number, *ammo*, minus the amount), then with (1, the weapon number,
   *ammo*, the amount).
5. **The grenade block**, when the weapon number is 11: T2 is the get-data value for (1, 12, *ammo*) and M2
   the max-count value for (1, 12, 1). When T2 is less than M2: L2 is the get-data value for (0, 12,
   *ammo*); the amount is the smaller of L2 and (M2 minus T2); the change format with (0, 12, *ammo*, minus
   the amount) and then (1, 12, *ammo*, the amount).
6. **The shotgun block**, when the weapon number is 10: the same with weapon number 8 in every call except
   the max-count call, which asks for 12 (as the material does).
7. The weapon number is kept. Both panels, 0 and then 1, are rebuilt and their lists refreshed, in a loop.
8. The search of §3.1 "otherwise" step 5, on the player's list, for the kept weapon number.
9. The menu sound "wi_select_uzi"; the detail panels; the button labels.

**Panel 1.** When the player's list has no entries, the HUD sound "neg". Otherwise, with E the selected
entry:

1. The change format with (1, the weapon number, *count*, −1).
2. The integer value of the get-data format (with spaces) with (0, the weapon number, *count*); when it is
   less than 9, the change format with (0, the weapon number, *count*, 1).
3. The weapon number is kept in the local. Both panels are rebuilt and refreshed as above.
4. The same search, on the locker's list (+0xBC).
5. The menu sound "wi_select_bat"; the detail panels; the button labels.

Any other panel value does nothing.

### 3.3 0x005BC000: `LockerWeaponHUD`, take ammunition

No arguments. Its one caller is the stub at 0x005BD9E6. Nothing unless the current panel is 1.

1. E is the selected entry of the current panel's list, fetched before the count test. When that list has
   no entries, or E's clip size is −1, or 0x005BB550 with (E, 1, true) is false: the HUD sound "neg".
2. The tutorial event with the key of "FillUzi".
3. L is the get-data value (without spaces) for (0, the weapon number, *ammo*); M the max-count value for
   (1, the weapon number, 1). The amount is the smaller of L and (M minus E's ammunition). E's ammunition
   goes up by the amount, stored before the next call.
4. The change format with (0, the weapon number, *ammo*, minus the amount), then (1, the weapon number,
   *ammo*, the amount).
5. The grenade block and the shotgun block of §3.2, unchanged.
6. S is the player's list's selected entry number. Both panels are rebuilt and refreshed. The player's
   list moves down S times.
7. The menu sound "wi_select_law"; the detail panels; the button labels.

### 3.4 0x005BC450: `SatPhoneWeaponHUD`, confirm

No arguments. Its one caller is the stub at 0x005BDA36.

**Panel 0.** When the vendor's list has no entries: the HUD sound "neg". E is the selected entry. When the
cash is less than E's price: nothing, and no sound.

- *E is an upgrade:* the six steps of §3.1's upgrade case, with +0xFC set to true after the sound and
  before the detail panels.
- *Otherwise:* when 0x005BB550 with (E, 1, false) is false, the HUD sound "neg" (the cash is not tested a
  second time here). Otherwise steps 1 to 3 of §3.1's other case; then panel 1 is rebuilt and its list
  refreshed (the current panel's list is not refreshed first); then the search, which here has no early
  end: after each move down the counter goes up, the entry is fetched again only while the counter is less
  than the number of entries, and the loop goes on as long as the last entry fetched has a different
  weapon number. Then the menu sound "wi_select_m16grenade", +0xFC true, the detail panels, the button
  labels.

**Panel 1.** E is the player's list's selected entry, fetched first. When the current panel's list has no
entries, or E's clip size is −1, or 0x005BB550 with (E, 1, true) is false: the HUD sound "neg". Otherwise
steps 1 to 5 of §3.1's panel 1 (a price too high returns with no sound), and then: S is the player's
list's selected entry number; panel 1 is rebuilt and its list refreshed; the list moves down S times; the
menu sound "wi_select_law"; +0xFC true; the detail panels; the button labels.

## 4. `TeleportHUD`

Layout: +0x68 a pointer to the array of locations (its begin pointer at +0, its end pointer at +4; each
record is 0x74 bytes: an image number, two texts of 32 characters, then four vectors at +0x44, +0x50,
+0x5C and +0x68); +0x70 the state (0 inactive, 1 opening, 2 closing, 3 shutting down, 4 idle); +0x74 the
teleport layer; +0x88 the current selection; +0x8C the map.

### 4.1 0x005B27F0: handle the transition

No arguments. By the state:

- **4 or 0:** nothing.
- **1:** the state becomes 4. "SetHudCameraPosition();" is run. The layer is made visible. 0x005B07D0 and
  then 0x005B2700 on `this` (make the fade behaviours; make the image stream). The map's "legend may be
  shown" byte becomes true.
- **2:** the map's "legend may be shown" byte becomes false. 0x005B2690 on `this` (remove the behaviours).
  The layer is made invisible. The state becomes 3. "MaxiMap_ModalShutDown();" is run.
- **3:** when 0x005A9840 on the map with true is false: +0x8C becomes null; the element's virtual slot
  +0x90 with (false, true); the state becomes 0.

The game tests for 4 first and then counts down through 1, 2 and 3.

### 4.2 0x005B56F0: commit the teleport

No arguments. The frame is set up with a frame pointer and the stack is aligned to 8 bytes; 0x27C bytes of
locals hold a copy of one location record and a text buffer of 512 characters.

1. When +0x68 is null, return.
2. The record for the current selection is copied to the local, 29 words.
3. The class's "remove the locations" member, expanded in place: the array's end pointer is set to its
   begin pointer; then the array is deleted: when the pointer (read again) is not null, its end is set to
   its begin once more, the storage is freed when it is not null (0x006DC430 with (22, the storage)), and
   the array object is freed with `OperatorDelete`. +0x68 becomes null.
4. The script text at 0x00750F2C (a call of TeleportHUDCommit with three quoted groups of three floats)
   is printed into the buffer with the
   nine floats of the copy's vectors at +0x50, +0x5C and +0x68, each passed as a double.
5. `Con::evaluate` with the buffer.

## 5. What to check first when building

- §1.2: one body, six sets of names. The loop over the rows counts a number up from 1 and a second register
  down; the controller page's item is 0x48 bytes, the others' 0x44.
- §1.8: the dialog's delay is 500.0 in the game.
- §1.11 reads the dialog from the static pointer; §1.9, called from it, uses the getter every time.
- §2.4: one float-to-integer conversion is done in place, one through `_ftol2`, and one through the plain
  function 0x00437550; the page says which is which.
- §2.6: the clamp is a call taking three addresses, not an in-place helper.
- §3: the two get-data formats differ only in their spaces; the page says which one each call uses.
- §4.2: the aligned frame comes from the nine doubles.
