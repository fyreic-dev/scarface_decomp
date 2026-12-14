# LAYOUT: `IntimidationHUD`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Class facts

- Base: `HUDElement2`; this class's own members start at +0x64. Virtual table 0x0074E87C. Size 0x550.
- Base members used: bit 0 of the byte at +0x60 is "update this element". The base's update is 0x005A3990 (the
  repository's name on that address is wrong); virtual slot 36 (+0x90) is "set activated" (two `bool`s).
- Slots filled by the functions of SPEC-087 and its neighbours: 29 relink resources (0x005A7330, SPEC-067),
  54 update (0x005A8440).
- Earlier pages on this class: [SPEC-025 Part H](SPEC-025-game-objects-round-4.md) (two functions),
  [SPEC-067](SPEC-067-intimidation-hud-layout-near-miss-0x005A7330.md) (relink resources and the members
  +0xC0 … +0xF8), SPEC-068 (the constructor).

## 2. Members

"Checked" means the offset was read in the game in one of the functions of SPEC-087, SPEC-067 or SPEC-025
Part H. The other rows follow from the order and sizes of the declarations between two checked offsets.

| Offset | Size | Type | Purpose | Checked |
| :--- | :--- | :--- | :--- | :--- |
| +0x64 … +0x74 | 4 each | pointers ×5 | layers: main, text, wind-up sprites, result meter, wind-up meter | |
| +0x78 | 4 | pointer | danger tile sprite | |
| +0x7C | 4 | pointer | instructions text | |
| +0x80 | 4 | pointer | forward cursor box | |
| +0x84 | 4 | `GenericP3DMeter*` | the meter | |
| +0x88 | 4 | pointer | meter background box | |
| +0x8C … +0x94 | 4 each | pointers ×3 | sweet-spot boxes: low, medium, high | |
| +0x98 | 4 | pointer | type text | yes |
| +0x9C | 4 | pointer | result text | |
| +0xA0 | 4 | pointer | fail text | yes |
| +0xA4 | 4 | pointer | large result text | |
| +0xA8 | 4 | pointer | icon sprite | yes |
| +0xAC … +0xB8 | 4 each | pointers ×4 | wind-up sweet-spot sprites | |
| +0xBC | 4 | pointer | start triangle box | |
| +0xC0 … +0xC4 | 1 each | `unsigned char` ×5 | background alpha, tile alpha, red, blue, green | yes (SPEC-067) |
| +0xC8 | 4 | enum | sequence state (§3) | yes |
| +0xCC | 4 | enum | meter state | |
| +0xD0 | 4 | enum | init state | |
| +0xD4 … +0xDE | 2 each | `short` ×6 | meter x, y, width, height, fill target, tile count | yes (SPEC-067) |
| +0xE0 … +0xE6 | 2 each | `const short` ×4 | poor start, poor width, average width, good width | yes (SPEC-067) |
| +0xE8 | 4 | float | score | |
| +0xEC | 16 | `int` ×4 | results: low, medium, high, fail (+0xF8) | yes |
| +0xFC | 0x318 | 11 type records of 0x48 bytes | the intimidation types (§4) | |
| +0x414 | 4 | pointer to a type record | the current type, or null | yes |
| +0x418, +0x41C | 4 each | float | elapsed time; wind-up time | |
| +0x420 | 4 | float | seconds spent waiting for a line of speech | yes |
| +0x424 | 4 | `CharacterObject*` | the player | yes |
| +0x428, +0x458, +0x488 | 48 each | text buffers | the player's vocal, talk animation, listen animation | +0x458, +0x488 |
| +0x4B8 | 4 | script-object pointer | the character being intimidated (every use is a `LookUpHandle`) | yes |
| +0x4BC, +0x4EC, +0x51C | 48 each | text buffers | that character's vocal, talk animation, listen animation | +0x4EC, +0x51C |
| +0x54C | 1 | `bool` | user input is allowed | |
| +0x54D | 1 | bit field | bit 0 "end with a beating"; bit 1 "end with a fade-out" | yes |

## 3. The sequence states

−1 none; 0 start; 1 camera one; 2 wait for camera one; 3 meter; 4 camera two; 5 start the player's line;
6 the player's line; 7 camera three; 8 start the other character's line; 9 the other character's line;
10 start the ending; 11 ending with a beating; 12 ending with a fade-out; 13 normal ending; 14 back to the
game camera.

## 4. The type record (0x48 bytes)

| Offset | Size | Type | Purpose |
| :--- | :--- | :--- | :--- |
| +0x00 | 4 | enum | the type; 0 is the drug dealer |
| +0x04 | 10 | text | the name scripts use for it |
| +0x0E | 16 | text | context text (a format, for the dealer) |
| +0x1E | 20 | text | fail text |
| +0x32 | 20 | text | display format |
| +0x46 | 2 | `short` | icon index |

## 5. Other members of this class that the open functions call

| Address | Arguments | What |
| :--- | :--- | :--- |
| 0x005A7960 | a sequence state | set the camera — SPEC-087 §2 |
| 0x005A8330 | none | fill in the texts for the current type — SPEC-087 §1 |
| 0x005B81B0 | flow-time record, a sequence state | the ending sequencer — SPEC-087 §4 |
| 0x005B95F0 | flow-time record | update the meter |
| 0x005B7420, 0x005B6230 | flow-time record | update the characters' animations; update the camera |
| 0x005B6050 | `bool` adjusted (default false) | the meter result (SPEC-025 H.2) |
| 0x005B8610 | a result number | set the result text |
| 0x005B7140 | a result number | the value shown for a result (float) |
| 0x005B72F0 | none | ask for the player's line; `bool` |
| 0x005B6100 | a character | ask for that character's line; `bool` |
