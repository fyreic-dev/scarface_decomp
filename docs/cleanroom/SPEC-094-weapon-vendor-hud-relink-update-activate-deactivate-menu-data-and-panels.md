# SPEC-094: `GenericWeaponHUD`: relink, update the element, activate, deactivate, build the list entries, and set the panel display

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [LAYOUT-GenericWeaponHUD](LAYOUT-GenericWeaponHUD.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x005A3390 | 340 | virtual slot 29: relink the front-end resources |
| 2 | 0x005A36B0 | 210 | virtual slot 54: update the element |
| 3 | 0x005BAA00 | 703 | virtual slot 44: `GenericWeaponHUD::ActivateElement` |
| 4 | 0x005BACC0 | 293 | virtual slot 45: `GenericWeaponHUD::DeactivateElement` |
| 5 | 0x005BADF0 | 1,124 | virtual slot 61: build one panel's list entries |
| 6 | 0x005BB420 | 199 | virtual slot 62: set the panel display |

The other two addresses on the list, 0x005BB2E0 and 0x005BB380 (slots 2 and 3 of the table at +0x64), are
already described in SPEC-051 §2 and are not repeated.

§1 and §2 are in the class's own source file. §3 to §6 are in the overlay source file the class shares with
the other weapon screens; in that file they come in the order §3, §4, §5, (up, down, scroll left, scroll
right, set the detail panels), §6.

## 0. Things these functions use

- `FindObjectByName` (0x00438F20, one text argument, caller cleans up) finds a front-end object.
- The print-to-a-shared-buffer function is 0x004C0D70 (a format and its values, caller cleans up); it
  returns the text. "The object named by F with (values)" below means `FindObjectByName` of that print.
- The script call with a format is 0x00491A70 (a format and its values, caller cleans up); it returns the
  script's answer as text. `Con::evaluate` takes (a text, 0, 0, 0, −1).
- Text to integer is the C library function reached through the import at 0x0072F1F0.
- The allocator for this screen is what 0x0043CC30 returns for the name "Front-end Modal" (caller cleans
  up). Every `new` below is `AllocateInHeap` with (a size, that allocator); when it gives null, the
  constructor is skipped and null is used in its place.
- On a front-end object: virtual slot +0x44 sets visibility (one bool); +0x7C sets a colour from three
  bytes (red, green, blue); +0x80 sets alpha (one value); +0x9C on a text sets its text (a text, 0, a
  bool).
- On a `GenericMenuClient`: 0x005DBF70 is the number of entries; 0x005C51E0 adds an entry; 0x005C54F0
  destroys all entries; 0x005C5320 refreshes the list; virtual slot 1 (+0x04) updates it. On its embedded
  menu: 0x005C50B0 adds an item and 0x005C5ED0 initialises the menu.

## 1. 0x005A3390: relink the front-end resources (slot 29)

No arguments, no exception frame.

1. `HUDElement2`'s slot 29 (0x005A3870) on `this`.
2. Eight objects are found and stored, in this order: "TopWeaponsLayer" into +0x6C, "BottomWeaponsLayer"
   into +0x70, "ErrorLayer" into +0x74, "WM_Title" into +0x78, "WM_CashValue" into +0x7C, "WM_XBUY" into
   +0x80, "WM_Drop" into +0x84, "WM_Upgrade" into +0x88. The eight arguments are removed together after
   the last call.
3. For a panel number from 0 to 1, six objects named with the panel number: "Panel%i_DetailText" into the
   detail text (+0x94), "Panel%i_Name" into the name text (+0x8C), "Panel%i_ClipSizeVal" into the clip size
   (+0x9C), "Panel%i_ClipCostVal" into the clip cost (+0xA4), "Panel%i_Rect" into the frame (+0xB4),
   "Panel%i_Icon" into the icon (+0xAC), in that order. The game walks one pointer from +0x8C in steps of
   4 and stores at fixed distances from it. Within a round the arguments of the first five finds and of
   all six prints stay on the stack and are removed together (0x44 bytes) just before the last find; the
   last find's own argument is removed after the store.
4. For a number from 1 to 5: the object named by "TonySlot_WeapRect0%i" with that number is stored in the
   slot frame for (the number minus 1), and made invisible, with no test for null; the call uses the
   value the find returned, not a re-read of the member. The three stack words of a round are removed
   before the store. (The source counts from 0 and adds 1 for the name.)

## 2. 0x005A36B0: update the element (slot 54)

One argument, a pointer to the flow-time record (its float milliseconds are at +0x08); the callee removes
it. No exception frame.

1. When bit 0x01 of +0x60 is clear, return.
2. When the current panel's list (+0xBC, indexed by +0xF8) is not null, and the scroller (+0xCC) is not
   null, and 0x005C4640 on the scroller with 4 (is the select button held) is false: the list's virtual
   slot 1 with the flow-time pointer. The current panel is read again for that call.
3. `HUDElement2`'s own slot 54 function (0x005A3990) on `this` with the flow-time pointer, called directly.
4. When the scroller is not null: its virtual slot 1 with (the flow-time pointer, 0).
5. When "the error is being shown" (+0x104) is true: the flow-time milliseconds are loaded, +0x100 is added
   to them, and the sum is stored at +0x100. When the sum is not less than 2000.0 (the float at
   0x0073EAE0):
   - +0x100 becomes 0.0 and +0x104 false;
   - the selected colour (+0x108) gets red 100, then green 0, then blue 0. The red is set on the whole word
     (an "and" with 0xFF64FFFF and an "or" with 0x00640000); the green and the blue are single byte stores
     to +0x109 and +0x108;
   - this element's slot 62 (§6);
   - the error layer (+0x74) is made invisible.

## 3. 0x005BAA00: `GenericWeaponHUD::ActivateElement` (slot 44)

One argument, a bool; the callee removes it. Returns a bool. No exception frame. 0xC bytes of locals.

1. `HUDElement2::ActivateElement` with the argument. When it is true, return true.
2. `Con::evaluate` with "SetBlockingActionMap(false);", then with "WeaponHUD_SetActionMap();".
3. The cash (+0xE4) takes the result of 0x00431600 (no arguments).
4. The allocator is fetched (§0). The stack of steps 2 to 4 is cleaned once, after this call.
5. **For a panel number from 0 to 1:**
   1. A new `GenericMenuClient` (0x44 bytes; `GenericMenuClient::GenericMenuClient` with the allocator) is
      stored in the panel's list pointer. Its "wrap around" byte (+0x3C) is set to false, through the
      pointer just stored and with no test for null. A local **menu** is the list's address plus 0x14.
   2. For a slot number from 0 to 4: a new list item (0x9C bytes) is built by 0x005B9980 with eleven
      arguments and handed to 0x005C50B0 on the menu. The arguments, first to last: null; then nine
      front-end objects; then the slot number. The nine objects are found last to first (the compiler's
      order for arguments), so the finds run in this order, each named with the panel number and a second
      value:
      - "Panel%i_UpgStar%02i" with the slot number plus 1 (the tenth argument);
      - "Panel%i_WeapStar%i3", "Panel%i_WeapStar%i2" and "Panel%i_WeapStar%i1" with the slot number (the
        ninth, eighth and seventh);
      - "Panel%i_WeapAmmo%02i", "Panel%i_WeapImage%02i", "Panel%i_WeapCount%02i", "Panel%i_WeapText%02i"
        and "Panel%i_WeapRect%02i" with the slot number plus 1 (the sixth down to the second).

      When the allocation gives null none of the finds is made and null is handed to 0x005C50B0. The game
      counts the loop from 1 to 5 and takes the slot number as the counter minus 1. Unlike §1, the four
      stack words of each print-and-find are removed straight after that find.
   3. This element's slot 61 (§5) with the panel number.
   4. 0x005C5ED0 on the menu; 0x005C5320 on the list.
   5. A new scroll bar (0x28 bytes, constructor 0x005C4710, no arguments) is stored in the panel's
      scroll-bar pointer. Then 0x005C4CE0 on it with five arguments, first to last: the object named by
      "Panel%i_ScrollFront" with the panel number; the object named by "Panel%i_ScrollBack" with the panel
      number; the list's number of entries (0x005DBF70); 5; 1. They are worked out last to first.
6. Bit 0x01 of +0x60 is set. The error layer (+0x74) is made invisible.
7. A new scroller (0x4C bytes, constructor 0x005C45F0, no arguments) is stored at +0xCC. On it: 0x005C4670
   with (true, false, true), called on the new pointer itself with the store to +0xCC placed between the
   pushes and the call; then, with the pointer read back from +0xCC each time, its byte at +0x3E is set to
   false; 0x005C4700 with the address of this
   object's +0x64 (the conversion to the interface is done without a null test, since `this` is never
   null).
8. 0x005B96A0 on `this` (set the detail panels). Return false.

## 4. 0x005BACC0: `GenericWeaponHUD::DeactivateElement` (slot 45)

One argument, a bool; the callee removes it. Returns a bool. No exception frame. 8 bytes of locals.

1. `HUDElement2::DeactivateElement` with the argument. When it is true, return true.
2. **When the screen kind (+0x68) is 1** (satellite phone), a sound is played. Two forms that differ only
   in one text: when "a purchase went through" (+0xFC) is true the layer text is "sold_00", otherwise
   "no_sale_00". In each form, in the game's order:
   - a temporary is built from "se_gunvendor" by 0x0043FEE0, in the function's own locals;
   - the mix is 0x0049BE20 (caller cleans up) with "duck_phonecall";
   - a second temporary is built from the layer text by 0x004182B0, which returns its address; the game
     builds it in the stack slot of the function's own argument, which is not needed any more;
   - 0x004A45C0 (caller cleans up) with six arguments: the address of the first temporary, the address of
     the second, the mix, 0, 0, 1. The last three are defaults.

   The three default values are pushed before the mix is fetched, so the order of events is: first
   temporary, push 1, 0, 0, the mix call, push the mix, second temporary, push its address, push the first
   temporary's address, the call. The six words are removed together (0x18 bytes). The test of +0xFC comes
   before the push of "se_gunvendor", and the branch is taken after that push.

   The game keeps the two forms as two separate copies of the whole sequence.
3. **Otherwise, when the screen kind is 2** (locker): `FrontendPlaySound` with
   "wi_select_semiautoshotgun".
4. When the scroller (+0xCC) is not null: its virtual slot 0 with 1 (the deleting destructor), and the
   pointer is set to null.
5. For each of the two panels: when the list pointer is not null, its virtual slot 0 with 1, and the
   pointer is set to null; when the scroll-bar pointer is not null, the scroll bar's empty destructor
   (0x005E1BB0) is called on it, it is freed with `OperatorDelete`, and the pointer is set to null. The
   game walks one pointer from +0xC4 and reaches the list 8 bytes below it, counting down from 2.
6. Return false.

## 5. 0x005BADF0: build one panel's list entries (slot 61)

One argument, the panel number (0 top, 1 bottom); the callee removes it. No exception frame. 0x20 bytes of
locals.

1. The allocator is fetched (§0), before anything else. When the panel's list is null, return.
2. 0x005C54F0 on the list. The panel's number of entries (+0xF0, indexed) becomes the integer value of the
   script call "WM_GetWeaponCount(%i);" with the panel number.
3. **For a row number from 0 while it is less than that number of entries** (signed; the member is read
   again at the end of each round). Nine values are fetched, each the integer value of a script call, in
   this order:
   - the weapon number: "WM_GetInventoryData( %i, %i, %s );" with (the panel number, the row number, the
     text at 0x00751E58, which is the word image inside double quotes);
   - the price: the same call with the text at 0x007519B8 (price, in double quotes);
   - the ammunition: the same call with the text at 0x00751E2C (ammo, in double quotes);
   - the ammunition kind: "WM_GetAmmoType(%i);" with the weapon number;
   - the ammunition's row: "WM_GetAmmoIndexofWeapon(%i, %i);" with (the panel number, the weapon number);
     this value is used only for the next call;
   - the ammunition price: "WM_GetWeaponData( %i, %i, %s );" with (the panel number, the ammunition's row,
     the text at 0x007519B8);
   - the clip size: the inventory call with the text at 0x00751E0C (clipsize, in double quotes);
   - the count: the inventory call with the text at 0x00751AB0 (count, in double quotes);
   - the upgrade level: the inventory call with the text at 0x00751E00 (upgLevel, in double quotes).
4. One entry is made and added to the panel's list with 0x005C51E0. Each entry is 0x30 bytes and its
   constructor takes (the weapon number, the price, the ammunition, the ammunition kind, the ammunition
   price, the clip size, the count, the upgrade level, false). Which kind:

   | Screen kind (+0x68) | Top panel | Bottom panel |
   | :--- | :--- | :--- |
   | 0 | street entry (0x005B9DD0) | player's entry (0x005B9D70) |
   | 1 | satellite-phone entry (0x005B9E30) | locker entry (0x005B9E90) |
   | 2 | locker entry (0x005B9E90) | player's entry (0x005B9D70) |

   For any other screen kind no entry is added. The kind is tested as 0, then 1, then 2. The game has one
   copy of the "player's entry" code, used by kinds 0 and 2. In the top-panel cases the list is read from
   +0xBC directly and the "false" is the panel number itself.
5. When the screen kind is 0 or 1 and the panel number is 0: the truth value (0x004C05C0, caller cleans up)
   of the script call "WM_IsNextUpgradeAvailable(%i, %i);" with (the panel number, the weapon number) is
   taken. When it is true: a new price is the integer value of "WM_GetNextUpgradePrice(%i, %i);" with the
   same two values; the screen kind is read again; and for kind 0 a street entry, for kind 1 a
   satellite-phone entry, is made with (the weapon number, the new price, the ammunition, the ammunition
   kind, the ammunition price, the clip size, the count, the upgrade level plus 1, true) and added to the
   top panel's list.
   Where the values live: the weapon number and the price are kept in registers for the whole round (the
   upgrade price of step 5 replaces the price in its register); the ammunition, the ammunition kind, the
   ammunition price, the clip size and the count are five separate stack locals; the upgrade level is kept
   in the stack slot of the function's own argument, the panel number having been copied to a register at
   the start; the row number, `this` and the allocator are locals too. The text-to-integer import pointer
   is loaded into a register once, before the loop, and every conversion calls through that register.
6. After the loop: when the panel's scroll bar is not null, 0x005C4DB0 on it with the list's number of
   entries (0x005DBF70). Then 0x005C5320 on the list.

## 6. 0x005BB420: set the panel display (slot 62)

No arguments, no exception frame.

1. When the current panel (+0xF8) is 0: the top layer's (+0x6C) alpha is set to 255 and the bottom layer's
   (+0x70) to 225. Otherwise the top layer's is set to 225 and the bottom layer's to 255. The game shares
   the second call between the two cases.
2. The frame of the current panel (+0xB4, indexed) gets the selected colour: its slot +0x7C with (the byte
   at +0x10A, the byte at +0x109, the byte at +0x108), that is red, green, blue.
3. The frame of the other panel (index 1 when the current panel is 0, else 0) gets the other colour in the
   same way from +0x10E, +0x10D and +0x10C.
4. When the cash text (+0x7C) is not null: 0x00437A40 (caller cleans up) with (the cash +0xE4, the text
   "$", the empty text at 0x0072FC64) gives a formatted number; the cash text's slot +0x9C is called with
   (that text, 0, true).

## 7. What to check first when building

- §3: the order of the nine finds follows from writing them as arguments of one constructor call inside the
  `new`; the same holds for the scroll bar's five arguments.
- §4: the two sound forms are written out twice in the source too (an if and an else with the whole call).
- §5: nine named locals are filled in the order given; the entry constructors take them in the order of
  the list in step 4, not in the order they were fetched.
