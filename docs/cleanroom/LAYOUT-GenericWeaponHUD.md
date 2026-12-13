# LAYOUT: `GenericWeaponHUD`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the header and source of the weapon-vendor HUD element, the overlay source file
that holds most of its members, and the header of the HUD menus. Every offset, value and slot below was
read from the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. Six open functions are described in
[SPEC-094](SPEC-094-weapon-vendor-hud-relink-update-activate-deactivate-menu-data-and-panels.md). The two
scroll functions 0x005BB2E0 and 0x005BB380 are in
[SPEC-051](SPEC-051-hud-members-weapons-timer-trackables-and-dialogs.md) §2, and the destructor is in
[SPEC-060](SPEC-060-hud-menu-item-constructors-destructors-turf-items-rewards-and-confirm-labels.md).

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the shared part of the three weapon screens (the street vendor, the satellite-phone
  vendor and the weapon locker). It shows two panels, each a scrolling list of five weapon slots with a
  scroll bar: the top panel is what is on offer, the bottom panel is what the player carries. It keeps the
  cash figure, the detail texts and a short error display.
* **Bases**, from the game's type information: `HUDElement2` at +0x00 (it in turn: `ScriptObject`,
  `ConsoleObject`, at 0) and `GenericScrollerInterface` at +0x64. Two tables: 0x0074DC54 at +0x00 and
  0x0074DC3C at +0x64. The empty interface table stored first at +0x64 is 0x0074C860.
* **Size:** 0x110 (272) bytes; the last member is the four-byte colour at +0x10C.
  `reports/pc_class_sizes.json` agrees: one place creates the class on its own (the function at 0x005BFBA0
  asks `AllocateInHeap` for 0x110 bytes and calls the constructor). Its three derived classes
  (`StreetWeaponHUD`, `SatPhoneWeaponHUD`, `LockerWeaponHUD`) are each 0x114 bytes there.
* **Constructor** 0x005A3500 (`GenericWeaponHUD::GenericWeaponHUD`, already matched): a name and an
  allocator, `ret 8`, no exception frame. **Destructor** 0x005A35F0 (SPEC-060); scalar deleting destructor
  0x005A3790.
* **Class record:** `GenericWeaponHUD::GetClassRep` (0x005A35E0).
* **Two source files.** In the material the constructor, the destructor, "relink" and "update the element"
  are in the class's own source file; every other member is in a shared overlay source file with the other
  weapon screens. The addresses agree: the first group is near 0x005A3390, the second near 0x005BAA00.

## 2. Members used from the base

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x60 | flag byte | bit 0x01: the element updates |

## 3. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x64 | 4 | table pointer | the `GenericScrollerInterface` part | |
| +0x68 | 4 | `int` | which screen this is: 0 street vendor, 1 satellite phone, 2 locker | not written here (the derived class sets it) |
| +0x6C | 4 | front-end layer pointer | the top panel's layer ("TopWeaponsLayer") | null |
| +0x70 | 4 | front-end layer pointer | the bottom panel's layer ("BottomWeaponsLayer") | null |
| +0x74 | 4 | front-end layer pointer | the error layer ("ErrorLayer") | null |
| +0x78 | 4 | front-end text pointer | the title ("WM_Title") | null |
| +0x7C | 4 | front-end text pointer | the cash figure ("WM_CashValue") | null |
| +0x80 | 4 | front-end text pointer | the buy prompt ("WM_XBUY") | null |
| +0x84 | 4 | front-end text pointer | the drop prompt ("WM_Drop") | null |
| +0x88 | 4 | front-end text pointer | the upgrade prompt ("WM_Upgrade") | null |
| +0x8C | 2 × 4 | front-end text pointers | the weapon name of each panel | null |
| +0x94 | 2 × 4 | front-end text pointers | the detail text of each panel | null |
| +0x9C | 2 × 4 | front-end text pointers | the clip size of each panel | null |
| +0xA4 | 2 × 4 | front-end text pointers | the clip cost of each panel | null |
| +0xAC | 2 × 4 | front-end sprite pointers | the icon of each panel | null |
| +0xB4 | 2 × 4 | front-end rounded-rectangle pointers | the frame of each panel | null |
| +0xBC | 2 × 4 | `GenericMenuClient` pointers | the list of each panel (owned) | null |
| +0xC4 | 2 × 4 | scroll-bar pointers | the scroll bar of each panel (owned; 0x28 bytes each) | null |
| +0xCC | 4 | `GenericScroller` pointer | the input scroller (owned; 0x4C bytes) | null |
| +0xD0 | 5 × 4 | front-end rounded-rectangle pointers | the player's five slot frames | null |
| +0xE4 | 4 | `int` | the player's cash | 0 |
| +0xE8 | 2 × 4 | `int`s | the current weapon of each panel | 0 |
| +0xF0 | 2 × 4 | `int`s | the number of entries of each panel | 0 |
| +0xF8 | 4 | `int` | the current panel: 0 top, 1 bottom | 0 |
| +0xFC | 1 | bool | a purchase went through | false |
| +0x100 | 4 | float | milliseconds the error has been shown | 0.0 |
| +0x104 | 1 | bool | the error is being shown | false |
| +0x108 | 4 | colour | the selected panel's frame colour | red 50, green 0, blue 0 (the word 0xFF320000) |
| +0x10C | 4 | colour | the other panel's frame colour | 50, 50, 50 (the word 0xFF323232) |

In a colour word, blue is the byte at +0, green at +1, red at +2, and the top byte is 0xFF.

The constructor stores the empty interface table at +0x64, then the table at +0x00, then the table at
+0x64, then the single members in rising order of offset (+0x6C to +0x88, +0xCC, +0xE4, +0xF8, +0xFC, +0x100,
+0x104, +0x108, +0x10C). Then it clears the paired members in one loop of two rounds; inside a round the
stores go to +0xE8, +0xF0, +0x94, +0x8C, +0xB4, +0xBC, +0xC4, +0xAC, +0xA4 and +0x9C, in that order, through
one pointer that starts at +0xF0 and steps by 4. Then the five slot frames, +0xD0 to +0xE0, as five separate
stores.

On a `GenericMenuClient`: the embedded menu starts at +0x14; the byte at +0x3C is "wrap around".
On a `GenericScroller`: the byte at +0x3E is "accumulate the select button".

## 4. Virtual tables

### 4.1 Primary table (0x0074DC54)

Slots this class fills itself:

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0 | 0x005A35E0 | `GetClassRep` | matched |
| 1 | 0x005A3790 | scalar deleting destructor | matched |
| 4 | 0x005A34F0 | apply changes | matched |
| 29 | 0x005A3390 | relink the front-end resources | open, SPEC-094 §1 |
| 44 | 0x005BAA00 | `GenericWeaponHUD::ActivateElement` | open, SPEC-094 §3 |
| 45 | 0x005BACC0 | `GenericWeaponHUD::DeactivateElement` | open, SPEC-094 §4 |
| 54 | 0x005A36B0 | update the element | open, SPEC-094 §2 |
| 59 | 0x005BB260 | up: go to the top panel | matched |
| 60 | 0x005BB2A0 | down: go to the bottom panel | matched |
| 61 | 0x005BADF0 | build one panel's list entries | open, SPEC-094 §5 |
| 62 | 0x005BB420 | set the panel display | open, SPEC-094 §6 |

The three derived classes keep slots 4, 29, 45, 54, 59, 60 and 61 and replace slots 44 and 62; their own
versions call the ones here (three callers each). Slots 59 and 60 each test the current panel, and when it
changes they store it, play the sound "toggle", call slot 62 and end with a tail jump to 0x005B96A0.

### 4.2 Scroller-interface table (0x0074DC3C, at +0x64, five slots)

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0, 1, 4 | 0x005E1BB0 | empty | matched |
| 2 | 0x005BB2E0 | scroll left (SPEC-051 §2) | open |
| 3 | 0x005BB380 | scroll right (SPEC-051 §2) | open |

## 5. Members the open functions call

| Address | What |
| :--- | :--- |
| 0x005B96A0 | set the detail panels (not matched; not on this class's list) |
| 0x005B9980 | the list item's constructor, eleven arguments |
| 0x005B9D70, 0x005B9DD0, 0x005B9E30, 0x005B9E90 | constructors of the four kinds of list entry (player's, street, satellite phone, locker), nine arguments each; each entry is 0x30 bytes |
