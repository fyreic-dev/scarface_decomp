# SPEC-135: mission-complete rep tally, inventory selection texts, prompt messages, subtitles, callouts, NPC meter script commands, rage reticles, dialog options, the card games and two load-package lookups: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the HUD sources and headers for the
mission-complete screen, inventory selection, meters and their script commands, callouts and subtitles,
the prompt/message HUD, the target HUD and the system dialog; the mini-game card sources; the load-package
sources). Every step was then read again in the PC 1.00.2 game at the addresses given and says what the
game does. No code was compiled for this page; nothing here is confirmed by a match.

Related pages: [SPEC-112](SPEC-112-hud-card-games-game-over-mission-complete-menus-scroller-and-system-dialog.md)
(the mission-complete HUD layout and the fade-behaviour conventions, the system dialog),
[SPEC-114](SPEC-114-hud-behaviours-meters-numerics-loading-screen-timer-target-and-weapon-huds.md)
(0x005D7160 and the HUD behaviours), SPEC-059 (callouts, subtitles, HUD manager),
[LAYOUT-Targeting](LAYOUT-Targeting.md).

## The list

All 34 have the source in the material (verdict S); none is already described elsewhere.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x005CA640 | 508 | `MissionCompleteHUD` | update the rep line of the tally | S |
| 2 | 0x005D0600 | 137 | `InvSelectionHUD` | set the mission text | S |
| 3 | 0x005D06F0 | 176 | `InvSelectionHUD` | set a selection's text and callback | S |
| 4 | 0x005D1730 | 449 | script command | `Script::DisplayNPCHealth` | S |
| 4 | 0x005D1900 | 526 | script command | `Script::DisplayObjectDistance` | S |
| 4 | 0x005D1B10 | 711 | script command | `Script::DisplayFakeNPCHealth` | S |
| 5 | 0x005D45B0 | 371 | `TargetHUD` | place the rage reticle kept for an id | S |
| 6 | 0x005D6A70 | 432 | a `HUDSubtitle` line record (0xD0 bytes) | activate a line | S |
| 7 | 0x005D6FB0 | 156 | `HUDSubtitle` | deactivate all lines | S |
| 8 | 0x005D7050 | 272 | `HUDSubtitle` | activate a line in a row | S |
| 9 | 0x005D7470 | 179 | `HUDCallout2` | offset for a callout type | S |
| 10 | 0x005D7D30 | 114 | a `HUDCallout2` callout record | work out its vertical offset | S |
| 11 | 0x005D7EA0 | 718 | a `HUDCallout2` callout record | initialise (text, place, behaviours) | S |
| 12 | 0x005D89D0 | 201 | `PromptHUD` (static data) | find a duplicate message | S |
| 13 | 0x005D8AA0 | 221 | `PromptHUD` (static data) | constructor of the message store | S |
| 14 | 0x005D8BA0 | 273 | `PromptHUD` | refresh the triangle selection | S |
| 15 | 0x005D8D90 | 267 | `PromptHUD` | refresh visibility and texts | S |
| 16 | 0x005D8EA0 | 252 | `PromptHUD` | refresh after messages change | S |
| 17 | 0x005D9130 | 109 | `PromptHUD` (static) | suppress or allow message kinds | S |
| 18 | 0x005D91A0 | 294 | `PromptHUD` (static) | add a message | S |
| 19 | 0x005D92D0 | 225 | `PromptHUD` (static) | remove a message | S |
| 20 | 0x005D93C0 | 197 | `PromptHUD` (static) | reset all messages | S |
| 21 | 0x005DA1C0 | 295 | `SystemDialogBox` | lay out the option buttons | S |
| 22 | 0x005DA6A0 | 327 | `SystemDialogBox` | enable options and their texts | S |
| 23 | 0x005DBFA0 | 169 | card group (no run-time type) | destructor | S |
| 24 | 0x005DC050 | 159 | card group | add a card | S |
| 25 | 0x005DC0F0 | 232 | card group | move the top card to another group | S |
| 26 | 0x005DC1E0 | 420 | deck (a card group) | shuffle | S |
| 27 | 0x005DC390 | 203 | deck | fill with 52 cards | S |
| 28 | 0x005DC460 | 155 | deck | constructor | S |
| 29 | 0x005DC550 | 150 | hand (a card group) | blackjack total | S |
| 28 | 0x005DC5F0 | 143 | hand | constructor | S |
| 30 | 0x005DCD30 | 56 | `LoadPackage` | find its "LoadedObjects" group | S |
| 31 | 0x005DDCF0 | 49 | the load-package loading context (object at 0x0082A2C0) | object array kept for a package | S |

## 0. Things many of these use

- **Visual objects** (`FETextObject`, `FESpriteObject`, all one interface): +0x44 set visible (bool), +0x74 set alpha (int), +0x7C set colour
  (three ints), +0x84 set position (two shorts pushed as ints), +0x88 get position (address of x, address
  of y, shorts), +0x8C set size (two shorts), +0x90 get size (address of width, address of height,
  shorts), +0x9C set text (text, a second word, a bool), +0xB4 a text's size (same shape as +0x90).
  0x004384D0 is "set text already parsed" (address of the text, 0). 0x00438220 resets the object's
  transform (load identity); 0x004381C0 translates it by two floats passed by value.
- **Text helpers**: 0x004C05C0 `IsNonEmptyNonExcludedName` turns script text into a bool; 0x004C0880
  turns text into a float (cdecl, one argument; the callers here leave its argument on the stack and
  store the float result over it with `fstp`, so that slot becomes the next call's argument); the import
  at 0x0072F1F0 is `atoi`, 0x0072F200 `sprintf`, 0x0072F1F4 `strstr`, 0x0072F244 a case-blind compare.
  0x006DE9B0 copies text with a limit (destination, source, 0x40; cdecl); 0x006DF660 copies bytes
  (destination, source, count; cdecl).
- **Heap**: `AllocateInHeap` 0x0043CE20 (size, heap 7 here), `OperatorNew` 0x0043CE00,
  `OperatorDelete` 0x0043CE70; `ScopedHeap` 0x0043C710/0x0043C730 with 0x0043CC30 looking a heap up by
  name.
- **HUD behaviours** (as SPEC-112 §5 and SPEC-114): 0x005DBED0 makes an object group (count, heap) of
  0x18 bytes; 0x005DBE20 adds an object to it (object, kind 3); 0x004073F0 empties it. 0x005DAF00 is the
  fade behaviour constructor (0x3C bytes), 0x005DAE40 translate (0x3C), 0x005DAEA0 scale (0x40);
  0x005DADC0 sets a behaviour's four timing values; 0x005DBEB0 starts it in a direction (0x10 forward,
  0x20 reverse; second argument true).
- **The HUD manager** pointer is at 0x00827508.

## Layout used

- `MissionCompleteHUD`: as SPEC-112 §5. Touched here: +0x64 rep numeric, +0x7C tally numeric, +0x94 the
  mission-value text, +0x9C its slot (see §1), +0xB8 the bar fader, +0xE0 the icon, +0xE4 the rep meter,
  +0xE8 the icon stage.
- `InvSelectionHUD`: +0x68 a table of callback texts, 0x40 bytes each; +0x1A8 the mission text, +0x1AC its
  backing; +0x1C0 the modal key; +0x1C4 the selection menu (its list at +0x14).
- `HUDSubtitle`: +0x64 the address of an array of four line records, 0xD0 bytes apart; +0x68 the
  backing. Line record: +0x00 fader, +0x04 object group, +0x08 text object, +0x0C a text buffer of
  0xA4 bytes (two leading characters, then the line), +0xB0 time shown so far, +0xB4 time to show, +0xB8
  in use (byte), +0xB9 dying (byte), +0xBC fade style, +0xC0 leading style, +0xC4 priority, +0xC8 id,
  +0xCC character count.
- `HUDCallout2` (the instance is at 0x00829E88): +0x68 / +0x6C begin and end of an array of callout
  record pointers. Callout record: +0x00 text object, +0x0C type, +0x10 translate behaviour / flow,
  +0x14 scale behaviour, +0x18 fade behaviour, +0x1C group, +0x20..+0x54 behaviour flows and timings
  (see §11), +0x2C callout number, +0x30 vertical offset (short). Callout types have descriptors at
  0x007D6D68, 0x60 bytes each: +0x04 x, +0x06 y, +0x08 width, +0x0A height (shorts), +0x0C a show time,
  +0x58 and +0x5C two counts.
- `PromptHUD`: +0x6C selection rectangle, +0x70 lock text (the message with no button), +0x74 circle
  text, +0x78 / +0x7C / +0x80 the three triangle texts, +0x84 triangle button, +0x88 circle button,
  +0x8C circle input map, +0x90 triangle input map, +0x94 selector input map (its byte +0x2A is the one
  pushed), +0x98 selected index, +0x9C selection active (byte). The singleton pointer is at 0x00829E90.
  Static message store at 0x00829E98: each message is 0x50 bytes (text 0x40, +0x40 callback, +0x44
  priority, +0x48 data, +0x4C id byte, +0x4D suppressed byte). The no-button message is at 0x00829E98,
  the circle message at 0x00829EE8, three triangle messages at 0x00829F38 onward, the three triangle
  pointers at 0x0082A028 and the suppress mask at 0x0082A034. A static bool at 0x0081C6DC says a circle
  prompt is up. "Free" is priority 0x7FFFFFFF.
- `SystemDialogBox`: four option records from +0xE8, 0x14 bytes each (button +0x00, active +0x04,
  callback +0x08, key +0x0C, option bit +0x10); +0x138 current option bit; +0x140 selected index.
- Card group: +0x00 most cards, +0x04 begin, +0x08 end, +0x0C end of storage. Base constructor
  0x005DBF90 clears the three pointers. A `PlayingCard` (0x10 bytes; constructor 0x005DC680, arguments
  suit, name, value; table 0x00756E24): +0x04 value, +0x08 suit, +0x0C name; slot 0 is the deleting
  destructor. 0x00673C00 returns +0x04, 0x006E9820 returns +0x0C.
- `TargetHUD`: +0xC0 eight rage-reticle records of 8 bytes (sprite +0x00, object id +0x04).
- `LoadPackage`: its name through 0x00673C00 (+0x04). Root data group pointer at 0x0082A2BC; a group's
  id at +0x10.

## 1. 0x005CA640: mission-complete rep line

Plain `this` call, no arguments, no frame. Registers: the new rep total stays in ebp, the difference in
ebx, the loop counter in edi.

1. If the rep numeric at +0x64 is null, return.
2. New total: start at 0 and, for i = 0, 1, 2, add the data broker's integer for key 0x57 with index i.
   Each time the two arguments (0x57, i) are pushed first, then the broker is fetched with 0x00430570,
   then 0x00430580 is called on it.
3. `Con::evaluate` with "IsInMansionMission();" (0x007546B8), 0, 0, 0, −1; its result goes to
   `IsNonEmptyNonExcludedName`; when that is true the new total becomes 0.
4. Old total = broker integer (4, 0). Difference = new minus old.
5. A prefix pointer starts at the empty text 0x0072FC64; when the difference is above 0 it becomes "+"
   (0x0074CF2C), when below 0 it becomes "-" (0x00733A08); both tests come from one compare.
6. If old equals new, call 0x005CAA20 on `this` (move on to the next tally stage) and return.
7. Otherwise, if the mission-value text at +0x94 is not null: take the absolute value of the difference
   in place (test, keep if not negative, otherwise negate), call the cdecl formatter 0x00437A40 with
   (that value, prefix, empty text), caller removes 0xC, and hand the result to slot +0x9C of the object
   at +0x94 with (text, 0, 1); then slot +0x44 on it with 1.
8. The icon at +0xE0: 0x00438190 with the stage word at +0xE8, then visible 1.
9. The rep numeric at +0x64: slot +0x0C with the new total.
10. The rep bar is then set without animation, expanded in place: level R = 0x004317D0; the points for
    level R + 1 come from 0x00431790; D = broker integer (0x5A, R); X = 0x00431810 (rep points). On the
    meter at +0xE4: slot +0x2C with (0x96, 0, 0) — X − D is worked out and stored into a stack slot
    between those pushes and the call; then 0x005A2750 with (0x32, 0, 0); slot +0x10 with the float of
    the next-level points; slot +0x04 with the float of X − D.
11. The bar fade, expanded in place: if the fader at +0xB8 is not null, 0x005DB310 with 0; 0x005DB220
    with (0, 200.0, 200.0, 0); slot +0x08 with 0.
12. If the difference is not 0: absolute value again (same shape), 0x00437A40 with (value, prefix,
    empty), and if the tally numeric at +0x7C is not null, its slot +0x9C with (text, 0, 1).

Game versus material: the order of steps is the material's; the broker's index argument 0 for key 4 is
really pushed, and the bar and fade helpers are expanded in place as described.

## 2. 0x005D0600: inventory selection, set the mission text

`this` call, one argument (text), `ret 4`.

1. Two inline byte-wise compares (`repe cmpsb`): against the empty text (length 1) and against
   "[NOKEY]" (0x0074FD60, length 8).
2. If the text matches neither: alpha 0x50 on the backing at +0x1AC, alpha 0xF0 on the text at +0x1A8,
   then slot +0x9C on the text with (text, 0, 0).
3. Otherwise alpha 0 on the backing and alpha 0 on the text, the second as a tail jump.

The script thunk 0x005D3480 calls it.

## 3. 0x005D06F0: inventory selection, set a selection's text and callback

`this` call, three arguments (index, text, callback), `ret 0xC`.

1. If the menu at +0x1C4 is null, return.
2. If the modal key at +0x1C0 is not zero: make a key of the text with 0x006DC190 (text, 0; cdecl). If it
   differs from the modal key, the callback becomes the empty text.
3. Item = 0x005DBF80 on the menu's list (+0x14) with the index; if not null, slot +0x9C on the item's
   text (+0x34) with (text, 0, 0).
4. If the callback is not null and an inline length of it is not zero (the length is kept in the text
   argument's stack slot): menu slot +0x20 with (index, 1), then 0x005C4510 on the result with no
   arguments; then 0x006DE9B0 with (this + 0x68 + index × 0x40, callback, 0x40).

The thunk 0x005D3450 calls it, turning the index with `atoi`.

## 4. 0x005D1730, 0x005D1900, 0x005D1B10: the three NPC meter script commands

All three are cdecl script commands (object, argc, argv); the object is not used.

Common start:

1. on-flag = `IsNonEmptyNonExcludedName`(A1); the result byte is stored into argv's own stack slot.
2. If on-flag is true and bit 0x01 of the byte at +0x58 of the HUD manager is clear, the command is put off:
   `sprintf` into the buffer at 0x007FCBC8 with the format at 0x00755BC4 —
   `DisplayFakeNPCHealth( "%s", "%s"` — A1, A2 (all three commands use this same text, as in
   the material). Then for i from 3 while i is below argc (signed): append `,"` (0x00755BC0, copied as a
   word then a byte), append Ai (find the end of the buffer, then the length of Ai, then copy
   with `rep movsd` / `rep movsb` including the terminator), append `" ` (0x00755BBC). After the loop
   append `);` (0x00736EE8). Then 0x00489B70 (cdecl) with (250, buffer, 0, 0), caller removes 0x10,
   and return. All the appends are inline string concatenation.
3. Otherwise call the meter function for argc. Notation: An is script argument n (A0 is the command
   name); I(…) is `atoi`, B(…) is `IsNonEmptyNonExcludedName`, F(…) is 0x004C0880; "integer" is I(A2).
   Each meter function is cdecl; its arguments are evaluated right to left.

**0x005D1730** calls 0x005C89F0 with five arguments, caller removes 0x14:
argc at most 3 → (on-flag, integer, "", 0, ""); 4 → (on-flag, integer, A3, 0, ""); 5 → (on-flag, integer,
A3, B(A4), ""); 6 → (on-flag, integer, A3, B(A4), A5). Other counts do
nothing. Case 5 is its own copy of the code.

**0x005D1900** calls 0x005C8B30 with seven arguments, caller removes 0x1C:
at most 3 → (on-flag, integer, "", "", 0, "", 0); 6 → (on-flag, integer, A3, A4, F(A5), "",
0); 7 → (…, F(A5), A6, 0); 8 → (…, F(A5), A6, B(A7)). Counts 4 and 5
do nothing.

**0x005D1B10** calls 0x005C8980 with ten arguments, caller removes 0x28. Defaults pushed: health 100.0
(0x42C80000), maximum −1.0, foe 0, then 7, 7, 0, "", 0:
at most 3 → (on-flag, integer, 100.0, −1.0, 0, 7, 7, 0, "", 0); 4 → (on-flag, integer, F(A3), −1.0, 0,
7, 7, 0, "", 0); 5 → (…, F(A3), F(A4), 0, 7, 7, 0, "", 0); 6 → (…, F(A4),
B(A5), 7, 7, 0, "", 0); 7 → (…, B(A5), I(A6), 7, 0, "", 0), where that
7 is the register still holding argc; 8 → (…, B(A5), I(A6), 7, 0, A7, 0). For
cases 7 and 8 the `atoi` import address is held in esi.

## 5. 0x005D45B0: target HUD, position the rage reticle of an id

`this` call, three arguments (object id, address of x, address of y), `ret 0xC`; two locals.

1. Look for a record among the eight at +0xC0 whose id (+0xC4 + i × 8) equals the id; a byte flag says
   found.
2. The width is zeroed in the id argument's stack slot and the height in a local (the material's two
   float positions set to 0 at the start are absent).
3. Found: if that record's sprite is null, return. Otherwise slot +0x90 with (address of width, address
   of height); slot +0x44 with 1. Half width = width ÷ 2 as a signed short (rounding toward zero), into a
   local; x position = *x minus that (loaded as an integer, `fsubr`), stored back into the same local.
   Half height = height ÷ 2 the same way, stored into the x-address argument slot; y position = half
   height plus *y minus the static 30.0 at 0x007D6C50, stored into that slot.
4. Not found: look for the first record whose id is 0; if there is none, return. Store the id there
   (before the null test); if its sprite is null, return; otherwise the same steps as 3 (a second copy).
5. Both paths join: the position helper is expanded in place on the sprite — 0x00438220, slot +0x84 with
   (0, 0), then 0x004381C0 with (x position, y position) by value.

Called from 0x00614508.

## 6. 0x005D6A70: subtitle line, activate

`this` is a line record. Seven arguments (leading style, text, character count, show time, priority,
id, fade style), `ret 0x1C`.

1. If the text is null or its first character is 0, return. If character count + 2 is above 0xA4
   (unsigned), return.
2. Text object (+0x08) visible 1; a 0 character is placed in the character-count argument's slot and
   0x004384D0 is called with its address and 0; colour (240, 240, 240).
3. +0xBC = fade style, +0xC0 = leading style.
4. Fade style 1 → alpha 0. Fade style 0 → alpha 0 too (the 0 comes from a register). Other values skip.
5. Leading 0: +0x0C = '-', +0x0E = ' '. Leading 1: both ' '. In both cases 0x006DF660 copies the text to
   +0x10 with count × 2 + 2 bytes (one shared copy). Other leading values copy nothing.
6. 0x004384D0 with (+0x0C, 0).
7. Stores: +0xC8 id, +0xB4 show time, +0xB0 = 0, +0xCC count, +0xC4 priority.
8. Group (+0x04): if null, `AllocateInHeap`(0x18, 7) and 0x005DBED0(1, 7) if that gave memory, else
   null; if not null, 0x004073F0 on it. Then 0x005DBE20 with (text object, 3).
9. Fader (+0x00): if null, `AllocateInHeap`(0x3C, 7) and 0x005DAF00 with (group, 2, 4, 1).
10. 0x005DADC0 on the fader with (255.0, 45.0, 0, 0x11); 0x005DBEB0 with (0x10, 1); +0xB8 = 1.

## 7. 0x005D6FB0: subtitles, deactivate all

`this` call, one bool, `ret 4`.

1. If the backing at +0x68 is not null, visible 0 on it.
2. For each of the four line records (byte offset 0 to 0x340 by 0xD0): if the argument is true, call
   0x005D6C20 on the record with it. Otherwise "start dying", expanded: if the record is in use, the
   fader gets 0x005DBEB0(0x20, 1) and +0xB9 = 1; if not in use, an immediate shut-down, expanded: alpha
   0, visible 0, 0x004384D0 with the address of a 0 character in the function's one local, +0xB9 = 0,
   +0xB8 = 0.

## 8. 0x005D7050: subtitles, activate a line in a row

`this` call, eight arguments (row, then the seven of §6), `ret 0x20`.

1. Test index = 2 when row is not 0, else 0 (`neg`/`sbb`/`and`).
2. If that record is in use or dying, the new index is the table at 0x00756670 {1, 0, 3, 2} for the test
   index; otherwise the test index.
3. §6 on the new record with the other seven arguments.
4. Fade style 1: partner = the table entry for the new index; if the partner is in use or dying,
   0x005D6D50 on it and return; else nothing. Fade style 0: the partner is shut down immediately (as in
   §7, the 0 character placed in the row argument's slot).

## 9. 0x005D7470: callouts, offset for a type

`this` call, one argument (type), `ret 4`.

1. Count = (end − begin) shifted right by 2 (arithmetic). If 0, return 0.
2. Locals: offset (bp, short), last height (eax), others-exist (a short local written as a whole word
   1).
3. Loop c from 0 while c is below the count (unsigned; begin and count re-read each pass): record =
   begin[c]; if not null and its type (+0x0C) equals the argument: others-exist = 1; v = its +0x30 short,
   absolute value in place; if the offset is at most that value (signed 16-bit compare), offset = the
   absolute value (worked out again) and last height = 0x00673EA0 on the record's text object's +0x28.
4. After the loop, if others-exist: for type 4, 0, or 14 to 17 (signed), last height (sign-extended,
   stored in the argument slot, `fild`) × 0.8 (0x007303C8), `_ftol2`, added to the offset; for other
   types the last height is added as it is.
5. Return the offset sign-extended.

## 10. 0x005D7D30: callout record, work out its offset

`this` call, no arguments; returns a short.

1. offset = §9 on the instance at 0x00829E88 with this record's type; y = −offset.
2. Types 4 and 0 negate it back. If the type is not 0, return y.
3. Type 0 with y equal to 0 (16-bit): the cdecl 0x004313C0(0x49, 0x4A) gives a float ratio compared with
   1.0 (0x00763FFC); when it is not below 1.0, on the player (0x00825A78): if 0x00572CC0 is not zero and
   0x00575620 returns −1, return 25 straight away.
4. Return y.

Game versus material: the material's extra test for warning or statement types is gone (always true);
the 25 is returned directly.

## 11. 0x005D7EA0: callout record, initialise

`this` call, one argument (text), `ret 4`.

1. Descriptor = 0x007D6D68 + type × 0x60.
2. Text object = `FindObjectByName` of 0x004C0D70("CalloutText%02i", callout number +0x2C), one caller
   clean-up of 0xC for both calls; stored at +0x00.
3. +0x30 = §10 (short).
4. Extra (ebp) = 0; type 8: HUD manager 0x005A52B0(0x16); if not null and bit 0x08 of its +0x60 is set,
   extra = −25.
5. Set text (text, 0, 0).
6. Colour: type at least 10 and below 19 (signed) and not 14 to 17 → (100, 0, 0); otherwise (255, 255,
   255).
7. Position: x = descriptor +0x04; y = descriptor +0x06 + offset + extra (16-bit adds).
8. Size: descriptor +0x08, +0x0A. Alpha 255; visible 1.
9. Set text again: type 19 → (text, 0, 1), else (text, 0, 0).
10. Lines = text height ÷ the original height (signed, sign-extended); at least 3 → size (width,
    height − 2).
11. If descriptor +0x5C or +0x58 is above 0 (unsigned): absolute value of extra in place; above 0 →
    0x005D7160(height, 0), otherwise (height, +0x30).
12. +0x20 = descriptor +0x0C.
13. If `strstr`(text, "<SOS>") is not null: +0x20 = 20000.0 and return.
14. If the flows at +0x10, +0x28 and +0x40 are all 1, return.
15. Group: `AllocateInHeap`(0x18, 7), 0x005DBED0(1, 7), into +0x1C; 0x005DBE20(text, 3) with no null test.
16. Translate when its flow is not 1: `AllocateInHeap`(0x3C, 7), 0x005DAE40(group, +0x10, +0x18) into
    +0x10; 0x005DADC0(+0x1C, +0x20, +0x24, +0x14), not null-tested.
17. Scale: `AllocateInHeap`(0x40, 7), 0x005DAEA0(group, +0x28, +0x30, 0x0F) into +0x14; timing (+0x34,
    +0x38, +0x3C, +0x2C).
18. Fade: `AllocateInHeap`(0x3C, 7), 0x005DAF00(group, +0x40, +0x48, 1) into +0x18; timing (+0x4C,
    +0x50, +0x54, +0x44).

## 12. 0x005D89D0: prompts, find a duplicate message

cdecl (text, button kind). Button 1: the no-button message; if its priority is below 0x7FFFFFFF
(signed) and the case-blind compare finds the texts equal, return its id sign-extended. Button 2: the
same with the circle message. Button 4: walk the three triangle pointers; stop at the first whose
priority is 0x7FFFFFFF; on a text match return its id. Otherwise return −1.

## 13. 0x005D8AA0: prompts, message store constructor

The message constructors are expanded in place (stores in the listing's order); the storage loop for
the three triangle messages is unrolled. The no-button message is not given id −1 first (that store is
absent; it gets 3 below). Then mask = 0, the three pointers point at the storage with ids 0, 1, 2, the
no-button id is 3 and the circle id 4.

## 14. 0x005D8BA0: prompts, refresh the triangle selection

`this` call, one bool (force), `ret 4`.

1. Count the active triangle messages, expanded (stop at the first free one). Fewer than 2 → selected
   index −1.
2. Index below 0 and (selection not active or force): active = 0; rectangle visible 0; triangle button
   position (30, 360); `ActionMap::Pop` with the selector byte pushed; return.
3. Index above −1 and (active or force): rectangle visible 1, alpha 150, position from the table at
   0x007568FC — (35, 347), (35, 327), (35, 307); triangle button position from the table at 0x00756908
   — (30, 360), (30, 340), (30, 320).

Game versus material: the base button position (30, 360) is the game's.

## 15. 0x005D8D90: prompts, refresh visibility and texts

1. §14 with 1.
2. No-button message active → lock text set to its text (0x00829E98, 0, 0) and visible 1; else visible 0.
3. Circle active → circle text set and visible, circle button visible 1; else both 0.
4. Triangle loop, counter 3 down to 0 (ebp holds 0x00829FB0 − this to walk both arrays): active →
   visible 1 then set text, flag = 1; else visible 0. Then the triangle button visible with the flag
   (a whole word from its stack slot).

## 16. 0x005D8EA0: prompts, refresh after a change

`this` call, one bool (sound), `ret 4`. Any message active → slot +0x90 with (1, 1), else (0, 1). With
sound, 0x004A4500 with "nuetral" (0x0074C92C, the game's spelling). Push or pop the circle input map and
the triangle input map by whether those messages are active (`ActionMap::Push` / `ActionMap::Pop`), then
§15, in two copies.

## 17. 0x005D9130: prompts, suppress kinds

cdecl (mask, suppress). Suppress true ORs the mask in, false clears those bits. Bits 0, 1 and 2 are then
written to the suppressed bytes of the no-button message, the circle message and (unrolled over the three
pointers) the triangle messages. If the singleton exists, §16 with 0.

## 18. 0x005D91A0: prompts, add a message

cdecl (text, button, priority, callback, data); returns an id.

1. §12; an id above −1 is returned as it is.
2. Triangle: if the active count (0x005D8990 with 1) is at least 3, return −1. Insert position = the first
   i whose message priority is above the new priority. Take the record from the last pointer, copy the
   text with 0x006DE9B0 (0x40), store data, priority, callback. Shift pointers up with a do-while from 2
   while above the insert position; put the taken record at the insert position; id = its id.
3. Other buttons: pick the no-button or circle message; if its priority is below 0x7FFFFFFF it is busy:
   −1. Copy the text, store priority, callback, data; id = its id; for the circle, the static at
   0x0081C6DC = 1.
4. If the singleton exists, §16 with 1. Return the id.

## 19. 0x005D92D0: prompts, remove a message

cdecl (id, refresh).

1. No-button or circle id: priority = 0x7FFFFFFF (circle also clears 0x0081C6DC).
2. Triangle: find the pointer with that id; not found → return without the refresh. Priority =
   0x7FFFFFFF; the "index below 0" test is still there. When the index is below 2, `rep movsd` moves
   (2 − index) pointers down; the last pointer = the removed record. Only this path then tests the
   callback: if it is 0x005D86C0 and data is not null, `OperatorDelete` the data and clear it.
3. If the singleton exists and refresh is true, §16 with 0.

## 20. 0x005D93C0: prompts, reset

Remove (§19 with refresh 0) the no-button message, the circle message and each storage triangle message
(esi from 0x00829F84 by 0x50 up to 0x0082A074) that is active. Then the suppress step for mask 6, false,
expanded (AND with 0xFFFFFFF9, loop over the pointers, singleton → §16 with 0); then singleton → §16 with
0 again.

## 21. 0x005DA1C0: system dialog, lay out the options

`this` call, one argument (address of four option bits), `ret 4`.

c runs from 3 down while not negative. Each pass looks up "LL_DLG_BG" (0x00756C4C) with
`FindObjectByName`. On the first pass (c = 3) four locals are zeroed; the background's position (slot
+0x88) and size (slot +0x90) are read, the button text's size (slot +0xB4); width = 0x00673A10; the text's
position is read; set position (background width + background x, text y); x offset (ebp) = background
width + background x, y offset kept in the background-x slot. Later passes take the width of that
option's text. When the option bit is not 0, x offset += −20 − width; set position (x offset, y offset)
by slot +0x84.

## 22. 0x005DA6A0: system dialog, enable options

`this` call, two arguments (option mask, address of four texts), `ret 8`.

Locals: the bits {2, 8, 4, 0x10} and four texts: for c = 0 the yes text at 0x0075036C
("[BUTTON_GRAPHIC_X][YES]"), for c = 1 the retry text at 0x00756D30 ("[BUTTON_GRAPHIC_X][RETRY]"), for
c = 2 the no text at 0x00756D10 ("[BUTTON_GRAPHIC_TRIANGLE][NO]"), for c = 3 the cancel text at
0x00756CEC ("[BUTTON_GRAPHIC_TRIANGLE][CANCEL]"). Records are reached by pointer
difference (the offset kept in an argument slot). For each c: active = 0, then visible 0. If the mask has
that bit: active = 1, visible 1, selected = c (stored between the push and the call); if texts[c] is not
null and not empty, set its text (expanded); else for a mask of exactly 0x10, "[BUTTON_GRAPHIC_TRIANGLE][CLOSE]"
(0x00756CC8); else the name for c. If the mask lacks the bit, that
local bit becomes 0. After the loop: mask 0 → +0x138 = 0 and return; else §21 with the bits, +0x140 = the
selected index, +0x138 = bits[index].

## 23. 0x005DBFA0: card group, destructor

Exception frame (handler 0x00716BD3). `ScopedHeap` for 0x0043CC30("Front-end MiniGame") in a local;
state 1. For i while i is below the size (recomputed, unsigned): non-null card → slot 0 with 1. End =
begin. State 0; `~ScopedHeap`. Then the array's own destructor, expanded: end = begin; if begin is not
null, `OperatorDelete` it.

## 24. 0x005DC050: card group, add a card

`this` call, one argument, `ret 4`; exception frame (0x00716BE8), the same scoped heap. If the size is
below the maximum (unsigned): push back, expanded — when end is below the storage end, end += 4 and the
card is stored at the old end if that address is not null; when it is not, nothing (no growth) — return
1; otherwise 0. State −1 before each `~ScopedHeap`.

## 25. 0x005DC0F0: card group, move the top card

`this` call (target group, replace index), `ret 8`. Index −1: §24 on the target with the last card; true
→ end −= 4 and return 1; else 0. Otherwise, expanded: the last card; the target's begin[index], if not
null, gets slot 0 with 1; the last card is stored there; end −= 4; return 1.

## 26. 0x005DC1E0: deck, shuffle

No exception frame. An 8-byte random state local set up by 0x006604D0 with `radTimeGetSeconds`. 52 passes,
unrolled four at a time (byte offset 0 to 0xD0 by 0x10). Each pass: w1 = (w1 & 0xFFFF) × 0x9069 +
(w1 >> 16); w2 = (w2 & 0xFFFF) × 0x4650 + (w2 >> 16); value = (w1 << 16) + (w2 & 0xFFFF); r = value mod
52 (unsigned); swap cards[i] and cards[r], begin re-read. The fourth copy stores w2 before w1.

## 27. 0x005DC390: deck, fill

Exception frame (0x00716C13). For i while below the maximum (re-read, unsigned): suit = i ÷ 13, name =
i mod 13; value 11 when name is 0, else name + 1 capped at 10. `OperatorNew`(0x10) with state byte 1, then
the card constructor (suit, name, value) or null; state 0; §24 on `this` (from a saved copy).

## 28. 0x005DC460 / 0x005DC5F0: deck and hand constructors

Exception frames 0x00716C30 / 0x00716C50. Base constructor 0x005DBF90; state 0; scoped heap as above,
state 1; maximum = 52 (deck) or 5 (hand), stored after the state. Reserve, expanded: `OperatorNew`(0xD0
or 0x14) into begin; if not null, end = begin and storage end = begin + size; else both 0. The deck then
calls §27. State 0; `~ScopedHeap`; return `this`.

## 29. 0x005DC550: hand, blackjack total

Sum the values (0x00673C00) of all cards (unsigned loop). At most 21 → return it. Otherwise loop: count
the aces (0x006E9820 equals 0); if that count is at most the aces already used (signed), stop; used + 1;
sum − 10; repeat while sum is above 21 (unsigned).

## 30. 0x005DCD30: load package, its "LoadedObjects" group

`this` call, no arguments. Root = 0x0082A2BC; null → 0. Data group = `FindObject`(name of `this` via
0x00673C00, root +0x10), cdecl, 8 removed; null → 0. Result = `FindObject`(the text pointer at 0x007D7924,
"LoadedObjects", data group +0x10); return it or 0. Both lookups in the material's two steps are expanded
here into one body. Called from 0x005DDBB8 (`ResourceManagerFlowClient`).

## 31. 0x005DDCF0: loading context, object array for a package

`this` call (package), `ret 4`. Through the first word of `this` reach a vector (begin, end); walk the
element pointers until one whose +0x04 equals the package; not found → 0; found → the element's first
word. The material's search with an optional index pointer is expanded without the index. Caller
0x005DDA70 (the lock step) stores +0x50 = 1, +0x00 package, +0x0C = 0x14, +0x04 = this result, clears
byte +0x10, and +0x08 = the array's first word when not null.

## What to check first when building

1. §4: the default arguments really pushed (ten for the fake-health call), case 7 reusing argc as 7, and
   the float results written over their own argument slots.
2. §1: the three-entry rep sum and the expanded bar and fade steps; the stack slot store between pushes.
3. §5 and §21: which locals share argument slots (width in the id slot; half height in the x-address
   slot; y offset in the background-x slot).
4. §9 and §10: the 16-bit compares and the folded return of 25.
5. §13–§20: static message store addresses, the absent −1 id store, the unrolled triangle loops.
6. §23–§28: exception-frame state numbers and the push back with no growth path.
7. §26: the unrolled shuffle and the swapped store order in its fourth copy.
