# LAYOUT: `RepGainHUD`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the header and source of the reputation-gain HUD element. Every offset, value and
slot below was read from the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. Seven open functions are described in
[SPEC-092](SPEC-092-reputation-gain-hud-constructor-bar-steps-info-steps-camera-and-update.md); slot 50 is
in SPEC-051 §7; slot 29 and the letter colouring are in SPEC-024 Part F.

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the HUD element shown when the player's reputation goes up a level. It points a scripted
  camera at the player, slides a bar under the letter of the old level, swaps the colours of the bar and
  the letter, slides the bar on to the next letter, widens it again, then shows what the new level
  unlocks, one line at a time, and ends with a phone call.
* **Bases**, from the game's type information: `HUDElement2` at +0x00 (it in turn: `ScriptObject`,
  `ConsoleObject`, at 0). One table, 0x00754994.
* **Size:** 0x140 (320) bytes: the one place that creates it (near 0x005D2788) asks `AllocateInHeap` for
  0x140 bytes.
* **Constructor** 0x005CB620 (`RepGainHUD::RepGainHUD`, open; SPEC-092 §1). Scalar deleting destructor
  0x005CB7D0.
* **Class record:** `RepGainHUD::GetClassRep` (0x005CAD00).

## 2. Members used from the base

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x60 | flag byte | bit 0x01: the element updates. On other elements bit 0x08 is "active" |

## 3. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x64 | 8 × 8 | eight pairs of `int`s | for each of the eight letters, the bar's x (+0x00) and width (+0x04) when it sits under that letter | see below |
| +0xA4 | 8 × 4 | front-end sprite pointers | the eight letters ("rgRep1" to "rgRep8") | null |
| +0xC4 | 4 | front-end box pointer | the bar ("rgMeterTop") | null |
| +0xC8 | 4 | front-end layer pointer | the letters' layer ("repGainLayer") | null |
| +0xCC | 4 | front-end layer pointer | the backing layer ("repGainBackLayer") | null |
| +0xD0 | 4 | front-end layer pointer | the information layer ("repGainInfoLayer") | null |
| +0xD4 | 4 | front-end text pointer | the extra text ("REP_Extra") | null |
| +0xD8 | 4 | front-end text pointer | the title text ("REP_Title") | null |
| +0xDC | 4 × 4 | front-end sprite pointers | the item icons; three are used | the first three null, the fourth not written |
| +0xEC | 4 × 4 | front-end text pointers | item titles; never used | not written |
| +0xFC | 4 × 4 | front-end text pointers | the item value texts; three are used | the first three null, the fourth not written |
| +0x10C | 4 | pointer | the group holding the backing layer | null |
| +0x110 | 4 | pointer | the group holding the letters' layer | null |
| +0x114 | 4 | pointer | the fade-in of the backing | null |
| +0x118 | 4 | pointer | the fade-in of the letters | null |
| +0x11C | 1 | bool | the player pressed "confirm": go on to the next step | false |
| +0x120 | 4 | `int` | the information step, −1 to 3 (SPEC-092 §5) | −1 |
| +0x124 | 4 | float | milliseconds spent in the current state | 0 |
| +0x128 | 4 | `int` | the reputation level being left, counted from 0 (the stored level minus 1) | 0 |
| +0x12C | 2 | short | the bar's width now | 0 |
| +0x12E | 2 | short | the bar's height now | 0 |
| +0x130 | 2 | short | the bar's x now | 0 |
| +0x132 | 2 | short | the bar's y now | 0 |
| +0x134 | 2 | short | the bar's first width | 0 |
| +0x136 | 2 | short | the bar's first height | 0 |
| +0x138 | 2 | short | the bar's first x | 0 |
| +0x13A | 2 | short | the bar's first y | 0 |
| +0x13C | 4 | `int` | the update state (§4) | 0 |

The eight (x, width) pairs the constructor stores: (201, 29), (231, 30), (257, 40), (295, 36), (331, 30),
(355, 40), (391, 30), (423, 30).

## 4. The update state

| Value | Meaning |
| :--- | :--- |
| 0 | the camera is moving in |
| 1 | the bar slides under the old level's letter |
| 2 | the bar and the letter swap colours |
| 3 | the bar slides to the next letter |
| 4 | the bar widens back to its first size |
| 5 | done with the bar; a short wait |
| 6 | the information lines appear one at a time |
| 7 | all information is shown; waiting for "confirm" |
| 8 | the extra text is shown; waiting for "confirm" |
| 9 | the phone call |
| 10 | back to the game camera |

## 5. Virtual table (0x00754994)

Slots this class fills itself:

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0 | 0x005CAD00 | `GetClassRep` | matched |
| 1 | 0x005CB7D0 | scalar deleting destructor | matched |
| 4 | 0x005CADF0 | apply changes | matched |
| 29 | 0x005CAD10 | relink the front-end resources (SPEC-024 F.1) | matched |
| 35 | 0x005CBC10 | set enabled | matched |
| 44 | 0x005CBF50 | `RepGainHUD::ActivateElement` | matched |
| 45 | 0x005CC040 | `RepGainHUD::DeactivateElement` | matched |
| 50 | 0x005CBDB0 | the activation sound (SPEC-051 §7) | open |
| 51 | 0x005CAE80 | the deactivation sound | matched |
| 54 | 0x005CB7F0 | update the element | open, SPEC-092 §7 |

A slot of the base this class calls on itself: +0x90 (slot 36), "set activated", with two bools.

## 6. Other members

| Address | What | State |
| :--- | :--- | :--- |
| 0x005CAEB0 | colour the letters (SPEC-024 F.2) | matched |
| 0x005CAF10 | bar step: slide under the letter | open, SPEC-092 §2 |
| 0x005CB050 | bar step: swap the colours | open, SPEC-092 §3 |
| 0x005CB130 | bar step: slide to the next letter | open, SPEC-092 §4 |
| 0x005CB270 | bar step: widen back | matched |
| 0x005CB3C0 | the information steps | open, SPEC-092 §5 |
| 0x005CBE40 | set the camera | open, SPEC-092 §6 |
