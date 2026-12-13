# LAYOUT: `WallCover`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the header and source of the player's action states. Every offset, value and slot
below was read from the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. Four open functions are described in
[SPEC-091](SPEC-091-wall-cover-ray-casts-in-cover-locked-target-check-and-update.md); 0x0056BA20 and
0x0056BEC0 are in [SPEC-057](SPEC-057-ai-task-builders-reaction-checks-patrol-attract-points-path-groups-and-wall-cover.md) §5.

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the object that runs the player's wall cover: it casts rays from the player's shoulders
  to find a wall, holds the player against it, rolls the player out east or west to shoot and back in, and
  ends the cover when the wall is gone.
* **Bases**, from the game's type information: `GameSetObject` at +0x00 (it in turn: `ScriptObject`,
  `ConsoleObject`, at 0). One table, 0x0074757C. The class has no class record of its own: slot 0 is
  `GameSetObject::GetClassRep`.
* **Size:** 0xE8 (232) bytes: the place that creates it (near 0x004F009D) asks for 0xE8 bytes from allocator 9.
* **Constructor** 0x0056BDE0 (`WallCover::WallCover`, already matched; a name and an allocator, `ret 8`). **Destructor** 0x0056B7C0
  (`WallCover::~WallCover`, already matched); scalar deleting destructor 0x0056BEA0.
* **The one instance** is found through a static script-object pointer of the class.

## 2. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x30 | 4 | `int` | the stage (§3) | 0 |
| +0x34 | 4 | `int` | which ray is cast next: 0 left shoulder, 1 right shoulder, 2 centre, 3 the close-to-wall check | 0 |
| +0x38 | 4 × 0x1C | four ray records | one per ray kind, in that order. Each: +0x00 the hit point (three floats), +0x0C the wall's normal (three floats), +0x18 a bool "it hit" | reset by 0x0056B990 |
| +0xA8 | 12 | three floats | the direction the player had before leaving cover | (1, 0, 0) |
| +0xB4 | 12 | three floats | the position the player had before leaving cover | (0, 0, 0) |
| +0xC0 | 4 | float | shoulder height | 1.1 |
| +0xC4 | 4 | float | shoulder width | 1.3 |
| +0xC8 | 4 | float | ray length while in cover | 2.3 |
| +0xCC | 4 | float | ray length while out of cover | 1.7 |
| +0xD0 | 4 | float | distance kept from the wall | 0.3 |
| +0xD4 | 4 | `CharacterObject` pointer | the player, refreshed every update | null |
| +0xD8 | 4 | unsigned | milliseconds spent back in cover | 0 |
| +0xDC | 4 | unsigned | game time of the last fire request | 0 |
| +0xE0 | 4 | unsigned | milliseconds since rolling out began | 0 |
| +0xE4 | 1 | bool | ready to shoot (the shoulder on the open side is clear) | false |
| +0xE5 | 1 | bool | upper-body aiming is on | false |
| +0xE6 | 1 | bool | close to a wall | false |
| +0xE7 | 1 | bool | the next hit is the first one (take its normal unblended) | false |

So the records sit at +0x38 (left shoulder), +0x54 (right shoulder), +0x70 (centre) and +0x8C (close to
wall). The **wall's normal** used everywhere is the centre record's, at +0x7C; "a wall is nearby" is the
centre record's bool at +0x88; the shoulder bools are at +0x50 (left) and +0x6C (right).

## 3. The stage

| Value | Meaning |
| :--- | :--- |
| 0 | none |
| 1 | moving to the wall |
| 2 | in cover, facing west |
| 3 | in cover, facing east |
| 4 | out of cover, east |
| 5 | rolling out, east |
| 6 | rolling in, east |
| 7 | out of cover, west |
| 8 | rolling out, west |
| 9 | rolling in, west |
| 10 | leaving the wall |

"In the west" means stage 2, 7, 8 or 9; "in the east" means stage 3, 4, 5 or 6.

## 4. Virtual table (0x0074757C)

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 1 | 0x0056BEA0 | scalar deleting destructor | matched |
| 4 | 0x0056B7D0 | apply changes | matched |
| 8 | 0x0056D5D0 | update before the simulation | open, SPEC-091 §4 |

## 5. Small members the open functions call

| Address | What |
| :--- | :--- |
| 0x0056B830 | start aiming |
| 0x0056B860 | end aiming |
| 0x0056B8B0 | bool: the player's animation has finished |
| 0x0056B8D0 | retarget, with the addresses of a position and a direction |
| 0x0056BA20 | end the cover completely (SPEC-057) |
| 0x0056BEC0 | bool: the player is asking to swing out (SPEC-057) |
| 0x0056BF70 | set the collision offset |
| 0x0056BFE0 | the close-to-wall check |
| 0x0056C190 | the ray direction, returned through a vector pointer |
| 0x0056C5F0 | begin to end the cover |
| 0x0056C750 | set the locomotion type |
| 0x0056C970 | the "moving to the wall" step |
