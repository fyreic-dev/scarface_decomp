# SPEC-132: the weapon object's attach, detach and selection steps, the fire pool, three gambling and shop HUDs, and the HUD manager's modal and game-over helpers: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the character folder's weapon state
source and header; the fire object source, header and script bindings; the HUD folder's manager, element,
card game, shop, fight betting, intimidation and map sources with their headers and script bindings; one
modal overlay source). Every step was then read again in the PC 1.00.2 game at the addresses given and says
what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Related pages: [SPEC-131](SPEC-131-vehicle-seat-state-character-script-calls-and-weapon-state-fire-reload-butt.md)
(the weapon object, its layout and its other steps), [SPEC-112](SPEC-112-hud-card-games-game-over-mission-complete-menus-scroller-and-system-dialog.md)
(§8 the card game HUD and §9 the shop HUD, with their layouts), [LAYOUT-FightBettingHUD](LAYOUT-FightBettingHUD.md),
SPEC-070 (the HUD manager's layout and bits), [LAYOUT-IntimidationHUD](LAYOUT-IntimidationHUD.md),
[LAYOUT-MapHUD2](LAYOUT-MapHUD2.md), [SPEC-090](SPEC-090-map-hud-relink-update-camera-icons-and-maxi-map.md).

As on SPEC-131, the **weapon object** is the character's weapon state: it has no name in the game and none
in this repository, no virtual table, and its per-frame step is at 0x0058E740, which calls §1, §2 and §6.

## The list

Every function on the list is in the material; none was already on another page.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x0058D630 | 418 | weapon object | thrown and fired weapons step | S |
| 2 | 0x0058D7E0 | 525 | weapon object | fire button step | S |
| 3 | 0x0058D9F0 | 357 | weapon object | detach a weapon by id | S |
| 4 | 0x0058DBC0 | 176 | weapon object | add a weapon template to the inventory | S |
| 5 | 0x0058DC70 | 516 | weapon object | attach a weapon by id | S |
| 6 | 0x0058E180 | 976 | weapon object | weapon selection step | S |
| 7 | 0x0059BCD0 | 306 | `FireObject` (static) | build the fire pool | S |
| 8 | 0x0059BFC0 | 511 | `FireObject` (static) | get a free fire object | S |
| 9 | 0x0059C2E0 | 118 | `FireObject` | start a fire from a template | S |
| 10 | 0x0059C390 | 80 | `FireObject` (static) | start a fire from a template at an object | S |
| 11 | 0x0059D300 | 215 | `BlackjackHUD` | the house draws | S |
| 12 | 0x0059DC00 | 1,573 | `BlackjackHUD` | the deal/hit button | S |
| 13 | 0x0059E230 | 101 | `BlackjackHUD` | button input | S |
| 14 | 0x0059E610 | 368 | `ExoticsHUD2` | load a category into the image streamer | S |
| 15 | 0x0059F3E0 | 414 | `ExoticsHUD2` | move down the list | S |
| 16 | 0x0059F580 | 386 | `ExoticsHUD2` | open or close a category | S |
| 17 | 0x0059FB30 | 440 | `ExoticsHUD2` | buy | S |
| 18 | 0x005A0050 | 124 | `FightBettingHUD` | close | S |
| 19 | 0x005A0930 | 371 | `FightBettingHUD` | set up the screen | S |
| 20 | 0x005A0AB0 | 446 | `FightBettingHUD` | a fighter won | S |
| 21 | 0x005A3DD0 | 179 | `HUDElement2` | wide-screen compensation | S |
| 22 | 0x005A50D0 | 102 | `HUDManager2` | element id from a name | S |
| 23 | 0x005A5140 | 66 | `HUDManager2` | force the HUD off or on | S |
| 24 | 0x005A53E0 | 72 | `HUDManager2` | find an id in the disabled list | S |
| 25 | 0x005A5690 | 256 | `HUDManager2` | show or hide elements | S |
| 26 | 0x005A5790 | 223 | `HUDManager2` | bury the HUD | S |
| 27 | 0x005A59E0 | 243 | `HUDManager2` | pause the game | S |
| 28 | 0x005A5CA0 | 89 | `HUDManager2` | reset elements | S |
| 29 | 0x005A5D00 | 1,188 | `HUDManager2` | the "lost" screen look on or off | S |
| 30 | 0x005A62C0 | 70 | `HUDManager2` | clear the restore records | S |
| 31 | 0x005A6890 | 337 | `HUDManager2` | toggle a modal element | S |
| 32 | 0x005A7860 | 113 | `IntimidationHUD` | set the other character's lines | S |
| 33 | 0x005A78E0 | 113 | `IntimidationHUD` | set the player's lines | S |
| 34 | 0x005A95C0 | 129 | `MapHUD2` | camera focal point | S |

Counts: 34 written, 0 not yet written, 0 N, 0 R.

## Layout used

- **Weapon object**: as SPEC-131's "Layout used", plus +0x29 a fire-wanted byte and +0x2D a byte that
  remembers a pushed mix. The character's intention block is at character +0x1B0; its button words used here
  are +0x10, +0x12, +0x14 (the three weapon-slot buttons: put away, previous, next) and +0x16 (primary fire).
  Button values: 0 up, 1 pressed, 2 held, 3 released. The character's engine object pointer is at +0x1AC. An
  inventory set (looked up from the weapon object's +0x00) keeps a 16-bit count at +0x38 and an array of
  object pointers at +0x30; its loops use a signed 16-bit index. A weapon's id is at +0x10 and its sound
  player is reached through the object at weapon +0xA8 (its slot 2, at +8).
- **`FireObject`**: a `GameObject` of 0x90 bytes; transform at +0x34, position at +0x64, the fire record at
  +0x74, the template as a script pointer at +0x8C. Statics: the pool group as a script pointer at 0x00827494;
  the point that the farthest test measures from at 0x00827460, 0x00827464, 0x00827468. A template's
  "loaded" byte is at +0x22 and its attribute block at +0x24. Fire record members: is active 0x0041A280,
  initialise 0x00435E40, start 0x00435EA0, stop 0x00435F00, set transform 0x00435F30, release 0x00435F80,
  set source object 0x00436000.
- **`BlackjackHUD`** and **`ExoticsHUD2`**: SPEC-112 §8 and §9. One more shop field: +0x74 is the open
  category index (−1 none). A shop menu row's data (got from the menu's slot at +0x1C) holds the category at
  +0x08 and the item at +0x0C (−1 for a category row).
- **`FightBettingHUD`**: LAYOUT-FightBettingHUD.
- **`HUDManager2`**: SPEC-070. The disabled-id list is the begin/end/capacity triple at +0x28/+0x2C/+0x30;
  the restore list is +0x38/+0x3C. An element's byte +0x60 holds bit 0x04 (enabled) and bit 0x08 (active);
  0x005DFA00 on an element gives its type id. The manager's member at 0x005A52B0 gives the element for an id.
- **`IntimidationHUD`**: LAYOUT-IntimidationHUD (the six 48-byte text buffers).
- **`MapHUD2`**: LAYOUT-MapHUD2 (camera position at +0xD4).

Shared helpers: `LookUpHandle` 0x00443A00 (caller removes 4 bytes); the script-pointer assignment
0x004BF5B0 (this = the pointer, one argument); text-to-bool 0x004C05C0; console evaluate with a format
0x00491A70 (caller cleans); text-to-int through the import at 0x0072F1F0; print to the shared buffer
0x004C0D70 (caller cleans); find a front-end object by name 0x00438F20; the game time in milliseconds is the
int at +0x2C of the object at 0x0080AC04; the player pointer is 0x00825A78; the call-out object is at
0x00829E88; the data broker getter 0x00430570 takes its first argument already pushed for the post member
0x00431160 that follows (so the post's three arguments go on the stack before the getter is called).

## 1. Thrown and fired weapons step (0x0058D630)

No arguments, plain return.

1. Look the weapon up. Null: return. Look it up again and call its slot at +0x134 (is this a fired weapon);
   false: return.
2. The state (+0x0C) must be 0 or 1; anything else returns.
3. Two stack bytes, "primary fired" and "secondary fired", start at 0.
4. The primary button is read in place first: when the character (+0x08) is the player, the short at +0x24;
   otherwise the short at +0x16 of the intention block (character +0x1B0, or a null base when the character
   is null). When it is 1, go to step 6. Otherwise the member 0x0058B940 (the same reading, called) — 2 also
   goes to step 6.
5. Otherwise the member 0x0058B970 (the alternate button) is called once for 1 and, failing that, again for
   2. Either: 0x00572610 and 0x00572620 on the character (the combat and phone-call timers), then
   0x0058BC60 (fire secondary); its bool goes to "secondary fired". Neither: skip to step 7.
6. Primary: the same two character calls, then 0x0058BBA0 (fire primary) into "primary fired".
7. When the character is the player and either byte is set: 0x00564F80 (the character camera). If
   non-null: a bool starts false and becomes true when "primary fired" is set and 0x0060D720 (is automatic)
   on the looked-up weapon is true; then 0x00563BF0 on the camera with the inverse of that bool.
8. The new state: primary fired and the weapon automatic (0x0060D720) gives 1; else secondary fired, the
   weapon's slot at +0x12C (has a second clip) false and the weapon automatic gives 1; anything else gives 0.
   The setter is 0x0058C140 with the state. A player with neither byte set goes straight to the setter with
   0.

## 2. Fire button step (0x0058D7E0)

No arguments, plain return. Only for the player: when 0x00825A78 is null or not equal to +0x08, return.

1. "Allowed" = 0x0058CEB0 (bool). Two stack bytes "primary allowed" and "secondary allowed" start at 0.
2. The fire delay: when 0x0058B9A0 (a fire request) or 0x0058B9F0 (an alternate request) or 0x005731B0 on the
   character (gun up) is true, and 0x0056BDC0 (the action state) is non-null and 0x0056B7B0 on it (a taunt)
   is false, nothing is delayed. In every other case +0x10 = the game time + the int at 0x007D1560 (200, a
   static that sits in the data with no guard).
3. Weapon looked up null: both bytes become 1 (fists) and go to step 5.
4. With a weapon and "allowed" true: when its slot at +0x12C (has a second clip) is true, 0x0060DBD0 (ammo in
   the clip) sets "primary allowed" and the slot at +0x130 (ammo in the second clip) sets "secondary
   allowed"; otherwise 0x0060DBD0 alone sets both. Then, for the player again, with "primary allowed" still
   0 and the primary fire word of the intention block (character +0x1B0, +0x16, null base for a null
   character) equal to 1: the weapon's sound player (weapon +0xA8, slot at +8) and "empty" go to 0x004A6450
   (caller removes 8). With "allowed" false both bytes stay 0.
5. "Primary pressed" = 0x0058CCB0 when "primary allowed", else 0. "Secondary pressed" = 0x0058CD60 when
   "secondary allowed", else 0.
6. The two button shorts (+0x24 primary, +0x26 secondary) are stepped in place, each the same way: pressed —
   from 0 or 3 it becomes 1, from anything else 2; not pressed — from 2 or 1 it becomes 3, from anything else
   0. The constants 2 and 3 sit in registers for both.

## 3. Detach a weapon by id (0x0058D9F0)

One argument (the id), callee removes 4 bytes, returns a bool.

1. The character (+0x08) null, or the weapon looked up null: return false.
2. 0x0060FA60 on the weapon (stop all firing). When the weapon's id (+0x10) differs from the argument:
   return false.
3. The result byte starts at 0. With the weapon non-null: its sound player (slot at +8 of weapon +0xA8);
   when non-null, 0x004A6450 with (it, "off") and then 0x004A4E10 with (it); the caller removes all twelve
   bytes at once.
4. When the argument is above 0 (unsigned) and the weapon's slot at +0x138 (mounted) is false:
   0x0058BDA0 (put-away sound); 0x00572390 on the character with the weapon (detach object); the weapon's
   slot at +0x44 with 0 (hide) and slot at +0x4C with 1 (sleep). The weapon pointer is set to null by the
   assignment helper, but only when it still looks up non-null. Then, for the player only: 0x0058B6C0 with
   null (post the weapon data), the int at +0x394 of the object at 0x00822AF8 becomes 4, and 0x006404A0 with
   0x51 (caller removes 4). These three come from the material's weapon setter, expanded in place. Then
   0x0058C140 with 0 (idle), the result becomes 1 and +0x28 becomes 0.
5. Return the result.

## 4. Add a weapon template to the inventory (0x0058DBC0)

Three arguments (the address of a template pointer, "no extra clip", "no pickup"), callee removes 12 bytes,
returns a bool. It is reached from a `CharacterObject` member at 0x00575420 that passes its +0x2AC.

1. When the character is the player: the template's name (0x00673C00), then the evaluate helper with
   `WUM_GetCurrentUpgradeTemplate( "%s" );` and that name. When the reply is non-null, its first byte is
   not zero, and an in-place byte compare with the template's name (read again) finds them different, the
   template pointer behind the first argument becomes the object found by name with (the reply, 0).
2. The template's slot at +0x74 makes the weapon; the weapon's slot at +0x118 is called with "no extra clip".
3. Tail: return 0x0058D010 with (the new weapon's id at +0x10, "no pickup").

## 5. Attach a weapon by id (0x0058DC70)

One argument (the id), callee removes 4 bytes, returns a bool. Two stack vectors: a position at the higher
address and a direction below it.

1. New weapon = `LookUpHandle` of the id, with no type check. Null: false. When 0x00572880 on the character
   (in a vehicle) is true and 0x0058BE50 with the new weapon (allowed in a vehicle) is false: false.
2. The result byte starts at 0. When the current weapon looks up null, +0x18 = the game time (the material
   also tests the new weapon, which the game knows is non-null).
3. When the current weapon is non-null and its id equals the new one's: go to step 7.
4. The no-argument detach is expanded: when the current handle (+0x04) is above 0 (unsigned), §3 with it.
5. 0x0058D5B0 with the new weapon (the weapon setter); the result becomes 1; the weapon's 0x0060E7E0 with the
   character (set owner).
6. When the weapon's slot at +0x138 (mounted) is false: the position is stored as (0, 0, 0), then the
   direction as (1, 0, 0); joint = 0x005723F0 on the character with 0x19. For the player, when 0x005865E0
   (rage) is true and 0x00586600 and 0x00586620 (its start and end) are both false, joint = 0x005723F0 with
   0x1A. 0x005722C0 on the character with (the id, the joint, the position's address, the direction's
   address). Then the weapon's slots at +0x44 with 1, +0xA8 with 0, +0x4C with 0, and 0x0058BD50 (the
   selection sound). Mounted or not, 0x0060FA60 on the weapon.
7. With a weapon and a non-null sound player: 0x004A6450 with (it, "ready").
8. 0x005729F0 on the character (reset the sniper state). Return the result.

## 6. Weapon selection step (0x0058E180)

No arguments, plain return. A 64-byte text buffer on the stack.

1. The character's engine pointer (+0x1AC) is read before anything. Return when the character is not the
   player, or the engine pointer is non-null and 0x004032A0 on it (in a locked node) is true.
2. The byte at 0x008272AC (a class static: "a weapon was chosen") becomes 0.
3. Return when: 0x005729C0 (sniping) or 0x005725B0 (on the phone) on the character; the weapon looks up
   non-null and its slot at +0x138 (mounted) is true; 0x0056C6E0 (wall cover) is non-null, 0x0056B9F0 on it
   (active) is true and 0x0056B9D0 on it (in cover) is false; the byte at 0x00825FE8 (selection switched off)
   is set; 0x005865E0 (rage) is true.
4. The intention block (character +0x1B0, or null) is kept in a stack slot. The state (+0x0C) must be 0 or 5.
5. The empty-clip switch: when the byte at 0x008272A4 is set and its time (the int at 0x008272A8) + 500 is
   below the game time: the byte becomes 0; then, when the time + 1000 is above the game time and neither
   request member (0x0058B9A0, 0x0058B9F0) is true, walk the inventory set (looked up from +0x00): the first
   non-null entry with 0x0060F3C0 (total ammo) above 0 and its slot at +0x13C (melee) false goes to
   0x0058DE80 with its id, and the function returns.
6. The buffer is cleared in full (first byte, then 15 dwords, a word and a byte).
7. The put-away button (+0x10 of the block) equal to 1: when the weapon looks up non-null, 0x0058BDA0 (sound)
   and 0x0058E060 (toggle). The buffer stays empty.
8. Otherwise the previous button (+0x12) equal to 1, or otherwise the next button (+0x14) equal to 1: the
   script call 0x00492520 (caller removes 20 bytes, or 24 in the second form) is made on the character with
   3, "GetPrevWeaponTemplate" or "GetNextWeaponTemplate", a name, and 0x004C0CE0 with 1 (int to text). With
   a weapon the order is: look the weapon up, call 0x004C0CE0 with 1, then 0x0060D730 on the weapon (its
   template) and 0x00673C00 on that (its name). Without a weapon the name is the empty text 0x0072FC64. The
   reply is copied into the buffer by an in-place byte loop.
9. The buffer's first byte compared with the empty text (a one-byte compare): empty returns.
10. When 0x005755D0 on the character (its vehicle) is null, or 0x00636940 on that vehicle (can shoot from
    it) is true: the static byte becomes 1; the inventory set is looked up; the object found by name with
    (the buffer, 0) through 0x00444540 (caller removes 12 with the look-up's 4) is the wanted template, with
    no type check; walk the set for the first non-null entry whose 0x0060D730 equals it and call 0x0058DE80
    with that entry's id.

## 7. Build the fire pool (0x0059BCD0)

Static, no arguments. Has an exception frame (handler 0x007158DE).

1. A scoped heap guard with heap 0xE (0x0043C710, released by 0x0043C730 on the way out).
2. The clean-up group (0x0059BA90). Null: done.
3. A new 0x40-byte group (0x0043CE00) built by 0x00441A40 with (the text pointer held at 0x007D3AA0, which is
   "GameFirePoolGroup", 0xE, the short at 0x007BE7EC sign-extended, the short at 0x007BE7F0) — the last two
   are default arguments the material leaves out; the frame state is 1 while it is built. The result goes
   into the pool pointer at 0x00827494 by the assignment helper.
4. When the pool looks up non-null: its slot at +0x1C (code init), then the clean-up group's slot at +0x74
   with the pool (add object).
5. Ten times, counted down: a new 0x90-byte object built by 0x0059BBA0 with ("", 0xE) (frame state 2); when
   non-null, its slot at +0x1C.

## 8. Get a free fire object (0x0059BFC0)

Static, no arguments, returns a fire object or null. Has an exception frame (handler 0x00715923); a scoped
heap guard with 0xE as in §7.

1. Pool looks up null: null.
2. The pool's 16-bit count (+0x38) below 10: a new object (as in §7 step 5, with its init) is the result.
3. Otherwise the first entry whose fire record is not active (0x0041A280 on entry +0x74) is the result.
4. None: the farthest one. Its distance is the square root of the sum, in the order x, y, z, of the squared
   differences between the entry's position (+0x64) and the point at 0x00827460. It is taken when no entry
   is held yet or the distance is greater than the best so far; the best starts at 0.0 and shares a stack
   slot with the new-object result of step 2.
5. The stop member is expanded on it: when the fire record is active and the template looks up non-null:
   when the template's loaded byte is set, the record's set source object with null; then the record's stop
   and release; then the template pointer becomes null through the assignment helper.

## 9. Start a fire from a template (0x0059C2E0)

One argument (template), callee removes 4 bytes, returns a bool.

1. When the record is active: 0x0059BF00 (stop).
2. Template null, or its loaded byte 0: false.
3. Initialise the record with the template's +0x24; start it with this +0x34. Not active afterwards: false.
4. Set the record's transform with +0x34; the template pointer becomes the template (assignment helper);
   true.

## 10. Start a fire from a template at an object (0x0059C390)

Static, two arguments (template, game object), caller cleans, returns a fire object or null.

The object (second argument) is tested first: null gives null. The template null: null (the material's
other start helper is expanded here). Then §8; null gives null; when §9 on the result with the template is
false: null. Otherwise the result's slot at +0x80 with the
object's +0x34, and return the result.

## 11. The house draws (0x0059D300)

No arguments; ends with a tail jump to 0x0059CE30 (show the scores).

1. While the house hand's sum (0x005DC550 on +0x100) is below 17 (tested at the top, and again at the
   bottom of each pass) and its card count (0x005DBF70) is below 5:
2. The deck (+0xFC) member 0x005DC0F0 with (the house hand, −1).
3. The card display is expanded: i = count − 1 (count read again); the card (0x005DBF80 on the hand with i);
   its suit (0x004979A0) and value index (0x006E9820) — the suit is read first; the object found by name for
   "BJ_Card%i%i" printed with (suit, value index + 1); stored at +0x8C + 4·i; its slot at +0x84 with
   (95·i + 120, 245) — the game makes 95·i as 3·i shifted left 5 less i; the byte at +0xF5 + i becomes 1.

## 12. The deal/hit button (0x0059DC00)

No arguments. Ends by writing the cash: the cash field's (+0xA8) slot at +0x0C with +0xB8.

- **State 2 (between hands)**: cash (+0xB8) = 0x00431600. When 0x004318E0 is true: close (0x0059CEC0).
  Otherwise, when cash is below the bet: below the bet step too closes; else the bet becomes the step and the
  state member 0x0059CFD0 is called with 0. Otherwise that member is called with 0 directly.
- **State 1 (player's turn)**: 0x005DC0F0 on the deck with (the player hand, −1); false ends. Debug flag =
  text-to-bool of the console evaluate (0x004922D0 pushed with the text, 0, 0, 0, −1) of
  `DebugBlackjack_IsOn();`. With the flag, for card n − 1: its value index is set (0x00703300) from
  text-to-int of the evaluate-with-format of the number text with n − 1, its suit is set (0x005DC6A0), and its
  points (0x004C0380) are 11 for index 0, otherwise index + 1 while that is below 10, else 10. Then the
  player card display, expanded as in §11 but with +0x78, y 80 and +0xF0. Sum above 21: result (+0xB4) 6.
  Otherwise five cards: §11 then 0x0059CDD0 (compare totals).
- **State 0 (deal)**: winner (+0xC4) = −1; 0x00431630 with minus the bet; cash −= bet; the debug flag is read
  once into a register. Four deals in the order house, player, house, player, each with the expanded display
  and, under the flag, the debug block with the constant index 0 for the first card of each hand and 1 for
  the second. Player sum 21: result 1; otherwise house sum 21: result 2; otherwise the state member with 1.

## 13. Button input (0x0059E230)

One argument (button), callee removes 4 bytes.

1. "Still dealing" is expanded: five passes, each testing the house flip byte (+0xF5 + i) then the player
   flip byte (+0xF0 + i); any set returns.
2. Button 0: §12. Button 1: when the state is 1, §11 then 0x0059CDD0. Button 4: close (0x0059CEC0).

## 14. Load a category into the image streamer (0x0059E610)

One argument (category), callee removes 4 bytes; 0x88 bytes of locals (two text buffers).

1. 0x0043B7C0 on the streamer (+0x5C) with 0.
2. A jump table at 0x0059E760 for categories 0..7 picks the prefix, in order: "EXOTICS_HIRELINGS_",
   "exotic_car_", "EXOTICS_BOATHOUSE_", "exotics_mansion_themes_", "exotics_mansion_unique_",
   "exotics_mansion_furniture_", "exotics_mansion_decor_", "exotics_investments_"; each is printed into the
   first buffer with 0x006DE930 (size 0x40); three cases share one tail.
3. Count = text-to-int of `EM_GetCountInCategory(%i);` with the category.
4. For i from 1 to the count: the second buffer gets "%s%02i" with (the prefix buffer, i) through 0x006DE930
   (size 0x44); 0x0043B600 with (it, i equal to 1); 0x0043AD80 with "./frontend/ExoticImages/"; 0x0043B3C0
   with ("ECDetailStreamImage0", "ECDetailStreamImage1", "ECDetailStreamImage2", 255) — a fourth argument
   the material leaves to its default.
5. Not in the material: state = text-to-int of `EM_GetExoticState( %i, %i );` with (category, 0); the
   alpha is 255 when the state is 2 or more and 75 otherwise, worked out without a branch; 0x0043B1A0 on
   the streamer with it.

## 15. Move down the list (0x0059F3E0)

One argument (a bool), callee removes 4 bytes.

1. Return unless the menu (+0x68), the scroll bar (+0x6C) and the streamer (+0x5C) are non-null, the menu's
   0x005DBF70 count is not 0, and the streamer's 0x0043AED0 (ready to swap) is true.
2. The menu's slot at +0x0C with (the bool, "toggle"); the row data from its slot at +0x1C.
3. Item −1 (a category row): +0xC0 = 0; the icon (+0x78) 0x00438190 with the category, its slot at +0x44
   with 1; the streamer layer (+0x80, when non-null) and the three swap images (+0x84, +0x88, +0x8C) each
   slot +0x44 with 0.
4. Otherwise: +0xC0 = 1; the icon hidden; the layer (when non-null) and the three images shown. Then, when
   the item differs from +0xBC and +0xBC is above −1: only when the bool is false, the alpha of §14 step 5 is
   worked out from `EM_GetExoticState( %i, %i );` with (category, item) — kept in the bool's own argument
   slot — and 0x0043BB20 on the streamer with (alpha, 15). Otherwise (same item, or +0xBC at most −1):
   0x0043AFE0 on the streamer with (0, 1) and, not in the material, +0xC2 = 1. In both cases +0xBC = item.
5. The scroll bar's +0x14 = the menu's +0x38; the scroll bar's 0x005C4D90 with the menu's +0x38 + +0x28
   (the selected data index, expanded).
6. 0x0059EE90 (detail panel), then 0x0059EE70 (info off).

## 16. Open or close a category (0x0059F580)

One argument (button: 0 left, 1 right, 2 select), callee removes 4 bytes. Reached from three small stubs at
0x0059FB00, 0x0059FB10, 0x0059FB20.

1. Unless the menu is non-null, the streamer is non-null and ready to swap: go to step 9.
2. 0x004A44D0 with "toggle" (caller removes 4). The row data from the menu's slot at +0x1C; state =
   text-to-int of `EM_GetExoticState( %i, %i );` with (category, item).
3. Return when: the row's category equals +0x74 and the button is 1; +0x74 is −1 and the button is 0;
   +0x74 differs from the category and the button is 0.
4. "Opened" starts false. Item −1: state not 2 returns. Same category as +0x74: 0x0059EC10 with −1, and,
   not in the material, +0xC2 = 0, then +0x74 = −1. Otherwise 0x0059EC10 with the row's category (read
   again), "opened" true, +0x74 = the category, and, not in the material, +0xC2 = 1.
5. A non-category row: +0xC2 = 0 (not in the material), 0x0059EC10 with −1, +0x74 = −1.
6. §15 with 1, as many times as the category (counted down); once more when "opened".
7. +0x74 above −1: +0xBC = 0 and §14 with +0x74. Otherwise +0xBC = −1 and the streamer's 0x0043B7C0 with 0.
8. +0xC0 = 0; the icon's 0x00438190 with the category and its slot at +0x44 with 1; when the scroll bar is
   non-null, its 0x005C4D90 as in §15 step 5.
9. 0x0059EE90; then "info off" expanded: the info layer (+0xA8), when non-null, slot +0x44 with 0, and
   +0xC1 = 0.

## 17. Buy (0x0059FB30)

No arguments. Nothing happens when the menu is null.

1. The menu's slot at +0x18 with (0, "accept") — the first is a default argument. The row data from its slot
   at +0x1C; state = text-to-int of `EM_GetExoticState( %i, %i );` with (category, item).
2. Item −1: success = text-to-bool of `EM_AttemptExoticPurchase( %i, %i );` with (−1, category); go to step 5.
3. Category 7 with state 2: return. Category 3 with state 2: text-to-bool of `SC_SwitchToTheme( %i );` with
   the item (result unused), then 0x004A4500 with "collapse", and return.
4. Otherwise success = text-to-bool of the purchase text with (category, item); false returns. For a category
   below 2: 0x004F7630 on the object at 0x00823508 with (5, the int at 0x00827504 for category 0 or the int
   at 0x00827500 otherwise).
5. No success: return. Success: the info layer hidden (when non-null) and +0xC1 = 0; 0x0059E840; 0x0059EE90.
   Points = text-to-int of `EM_GetExoticDataByIndex( %i, %i, 3 );` with (category, item); above 0:
   0x0059E8A0 with (1, points). The streamer's 0x0043B1A0 with 255.
6. A 64-byte sound name built from "tony" (0x0043FEE0) and a layer name from "generic_purchase_00"
   (0x004182B0). When 0x004A35E0 with (the name, the layer) is false: 0x004A45C0 with (the name, the layer,
   the mix found by 0x0049BE20 for "duck_phonecall", 0, 0, 1). Then 0x004A4500 with "cash".

## 18. Close (0x005A0050)

No arguments. The console evaluate (five pushes as in §12) of `SetBlockingActionMap( false );`, then of
`FightBetting_DoEndCleanup();`. The scroller (+0x158), when non-null, is deleted through its slot 0 with 1
and the field becomes null. +0x1A4 = 0; the layer (+0x15C) slot +0x44 with 0; 0x004F1C40 on the object at
0x00822C18 with 0; the data broker's 0x004310C0 (not the post used elsewhere on this page) with (0x9B, 0,
0), pushed before the getter. The two evaluate calls' 40 bytes are removed together after the second.

## 19. Set up the screen (0x005A0930)

No arguments.

1. 0x005A00D0. The cash text (+0x164) slot +0x9C with (0x00437A40 with (cash +0x1B0, "$", ""), 0, 1) —
   the 1 and the 0 are pushed before the formatting call.
2. Evaluate `FightBetting_Setup();`. Fight type (+0x1AC) 1: the title (+0x160) gets "[BLOODSPORT_TITLE]" with
   (0, 0); type 0: "[COCKFIGHT_TITLE]".
3. For fighter i = 0 and 1: id = text-to-int of the evaluate-with-format of the shared-buffer print of the
   fighter-info text with i; stored at +0x1C0 + 4·i. The fighter picture's 0x00438190 with i + 2 for type 1,
   else i. The name text gets the print of "[BLOODSPORT_FIGHTER_%i]" with the id, with (0, 1), and that text
   is copied (0x006DE9B0, 0x20 bytes) to +0x1C8 + 32·i.
4. The top panel (+0x19C) slot +0x7C with the colour bytes of the static at 0x007D3ED4, pushed blue first
   (byte 0), then green (byte 1), then red (byte 2); the bottom panel (+0x1A0) the same from 0x007D3EDC.

## 20. A fighter won (0x005A0AB0)

One argument (the winning fighter), callee removes 4 bytes.

1. +0x1A5 = 1. The camera object from 0x00655AA0 on the object at 0x008251A8: 0x005694C0, 0x00568910 with
   +0x220, 0x00568960 with +0x22C, 0x00568A10 with (4.0, 3), 0x0056A010.
2. A sound name from "cockfight_ambience"; a layer name from "blue_wins" when the argument is above 0, else
   "red_wins"; 0x004A45C0 with (the name, the layer, 0, 0, 0, 1).
3. When the argument equals +0x1B4 (the fighter bet on): with a call-out object, 0x005D8470 on it with (5,
   the shared-buffer print of the win text at 0x0074D590 with (the winner's name at +0x1C8 + 32·argument,
   0x00437A40 of the bet at +0x208 + 4·(+0x1B4) with "$" and "")). Then 0x00431630 and 0x00431840 with the
   bet, and cash (+0x1B0) += the bet. The bet is read again before each use.
4. Otherwise the same with the loss text at 0x0074D540, both calls with minus the bet, and cash −= the bet.

## 21. Wide-screen compensation (0x005A3DD0)

Three arguments (object, two bools), callee removes 12 bytes; `this` is not read and the bools are unused.

1. Width = the display object (0x00831680) slot +0x38, height = its slot +0x34, each turned into a float in
   place.
2. The object's slot +0x88 (position) and slot +0x90 (size) into stack shorts.
3. Position: slot +0x84 with (width × −1/6, height × −1/6), each through 0x0070297C; the height term is
   worked out first. The constant −0.166667 is at 0x0074DE68.
4. Size: slot +0x8C with (width + width, height + height), height again first.

## 22. Element id from a name (0x005A50D0)

One argument (text), callee removes 4 bytes; `this` is unused. For i from 0 to 79, compare the text with the
name pointer at 0x007D4108 + 4·i by an in-place byte-pair compare; equal returns i. None: −1.

## 23. Force the HUD off or on (0x005A5140)

One argument (bool), callee removes 4 bytes. When bit 6 of +0x59 already equals the bool, return. Set or clear
it, then 0x00464E00 with (2, the inverse of the bool), caller removes 8.

## 24. Find an id in the disabled list (0x005A53E0)

One argument (id), callee removes 4 bytes. −1 gives null. Otherwise walk the list (count from end minus begin
over 4, read again each pass, compared unsigned; the begin read once) and return the address of the first
equal entry, or null.

## 25. Show or hide elements (0x005A5690)

Five arguments (shown, list size, list of ids, invert, immediately), callee removes 20 bytes.

1. When bit 1 of +0x59 differs from the bool "shown", return. Bit 1 becomes the inverse of "shown".
2. Walk the element array (+0x08) with the count kept in the first argument's slot, counted down. For a
   non-null element: with a list size above 0 and "invert", call when the element's type differs from list
   entry i; without "invert", when it equals entry i; with no list, always. The call is the element's slot
   at +0x94 with ("shown", 0): the game passes 0 instead of the fifth argument.

## 26. Bury the HUD (0x005A5790)

No arguments.

1. Bit 4 of +0x59 set: return. The element count is taken.
2. Bit 6 of +0x58 set (a modal is up): the element for +0x48, its slot at +0x90 with (0, 1).
3. With a non-empty restore list: its count is kept on the stack; for every element (index compared unsigned
   with the count read again): a non-null element whose type matches the first word of any non-null restore
   record is skipped; otherwise its slot at +0x7C.
4. With an empty restore list: every non-null element's slot at +0x7C.

## 27. Pause the game (0x005A59E0)

Three arguments (name, time as a float, mix name), callee removes 12 bytes.

1. The element for 0x4B is fetched and not used.
2. When the time is at least 0.0 and 0x005CC150 with 3 is false: a colour-effect record (seven dwords)
   built by 0x00462000 on the stack; its +4 becomes −10.0 and then its +0 −60.0; 0x005CC7E0 with (time,
   −1.0, time, a copy of the record by value, 0); then the data broker post with (0xCF, 1, 0).
3. With a mix name and +0x54 null: +0x54 = 0x0049BE20 of it; when non-null its slot 0 (add a reference).
   0x0049BF00 with (+0x54, 500, 0, 3, 1), caller removes 20.
4. Bit 5 of +0x58 set: return. Set it; 0x004366C0 on the object at 0x0080AC04 with (1, the name); with a
   call-out object, 0x005D7530 on it with 1.

## 28. Reset elements (0x005A5CA0)

No arguments. When the disabled list is not empty, its end becomes its begin. §25 with (1, 0, null, 0, 0).
Every non-null permanent element (+0x18 array) gets its slot at +0x8C with (1, 1, 1).

## 29. The "lost" screen look on or off (0x005A5D00)

One argument (bool), callee removes 4 bytes. A stack table of 33 element ids, written out in full in each
branch, in this order: 0x35, 5, 6, 7, 8, 0x12, 0x13, 1, 2, 3, 4, 9, 0xA, 0xC, 0xB, 0xE, 0xF, 0x10, 0x11, 0x23,
0x1B, then 0x25 to 0x30 in steps of one.

**On** (bool true): when bit 2 of +0x59 is set, return. 0x004F6310 (the game state) is called up to three
times; unless it gives 0, 9 or 10, return. The material allows only the normal state; the game also allows
9 and 10. Set bit 2. Then, for each id (index kept on the stack, as is the id):

1. −1 skips; so does an id already in the disabled list (§24).
2. The disabling member is expanded: every non-null element whose type equals the id gets its slot at +0x8C
   with (0, 1, 1) and "found" becomes true. Only when nothing was found are the permanent elements walked
   the same way.
3. The id is added to the disabled list in place: when end is below capacity, end moves on 4 bytes and, when
   the old end was not null, the id is stored there. A full list is left as it is.

Then 0x005D6A00 on the call-out object with (1, kind) for the kinds 0, 2, 4, 5, 7, 9 in that order. A
colour-effect record is built as in §27; its +0 becomes −10.0, then +0x10 255, +0x14 and +0x18 230.
0x005CC7E0 with (1.0, −1.0, 1.0, the record by value, 0). Post (0xCF, 1, 0).

**Off** (bool false): when bit 2 is clear, return. Clear it. For each id, the manager's 0x005A5B60 with (the
id, 1) — here the member is called, not expanded. Then 0x005D6A00 with (0, kind) for the same six kinds, and
post (0xCF, 0, 0).

## 30. Clear the restore records (0x005A62C0)

No arguments. For each record (index compared unsigned with the count read again): when non-null, 0x005A37B0
on it and then the operator delete (0x0043CE70). Then end = begin.

## 31. Toggle a modal element (0x005A6890)

Two arguments (id, transition time), callee removes 8 bytes; 32 bytes of locals for a name.

1. When bit 6 of +0x58 (modal up) is set and the id differs from +0x48: return.
2. **Modal up**: when bit 7 of +0x58 (in transition) is clear and the element for +0x48 has 0x005A3E90 with
   (2, 0) true (it has an out transition; the 0 is a default argument): set bit 7 and return. When bit 7 is
   set and that element's +0x60 has bit 0x08 (active): return.
3. Clear bit 6; +0x48 = −1. When +0x4C is not −1: set bit 7 and return.
4. The map element (id 0x1B). Unless it is non-null with +0x9C equal to 1 (big map): 0x005A51C0 (unpause).
   Clear bit 7.
5. Bit 0 of +0x58 (created) set: when the map is non-null and active (+0x60 bit 0x08), return; otherwise
   0x005A6310 (unearth) and 0x005A5540 with 1. Bit 0 clear: 0x005A6740 (create the HUD).
6. **Modal not up**: unless the id is 0x4C, the name buffer gets "HUDManager2::ToggleModal%d" with the id
   through the import at 0x0072F200 (caller removes 12), and §27 with (the buffer, the time, null) — the
   null mix is a default argument.
7. Bits 6 and 7 cleared and bit 6 set in one store; +0x48 = the id. With bit 0 set: when the restore list is
   empty, or the element for the id has +0x60 bit 0x04 (enabled) clear, 0x005A5870 with (the id, 0, 0).

## 32. Set the other character's lines (0x005A7860)

Three arguments (vocal, talk, listen), callee removes 12 bytes. 0x006DE9B0 (caller removes 12) copies the
vocal to +0x4BC with size 0x30. The talk text, when its first byte is not that of the empty text 0x0072FC64
(a one-byte compare), is copied to +0x4EC; the listen text likewise to +0x51C.

## 33. Set the player's lines (0x005A78E0)

As §32 with +0x428, +0x458 and +0x488. The script call reaches this one first and §32 second.

## 34. Camera focal point (0x005A95C0)

Returns a vector through a hidden first argument; callee removes 4 bytes.

1. 0x005A9450 with (a stack vector, the camera height +0xD8) gives the horizontal offset; x = +0xD4 − its x,
   z = +0xDC − its z. Its y is not used.
2. 0x005A9530 with (another stack vector, +0xD8) gives the vertical offset; x and z are reduced by its x and
   z.
3. The result is written as (x, 0, z).

## 35. What to check first when building

- §1, §2, §6: the button reads and the intention block are expanded in some places and called in others
  (§1 reads the primary button in place once, then calls the member); keep them as listed.
- §3 has the weapon setter expanded with its player tail (post, a store of 4, a message 0x51); §5 calls it.
- §5 and §6 look a script object up with no type check, and §6 calls the int-to-text helper before the
  template's name.
- §7 and §14 push default arguments the material leaves out (two shorts; 255). §17, §27 and §31 do too.
- §14, §15 and §16 contain game-only steps (the streamer alpha; the +0xC2 byte).
- §29 accepts game states 0, 9 and 10, expands the disabling member in the "on" branch only, and adds to the
  disabled list without growing it.
- §25 passes 0 instead of the "immediately" argument.
- §8 and §15 reuse a stack slot for a second value.
- §21 computes the height terms before the width terms; §34 never computes y.
