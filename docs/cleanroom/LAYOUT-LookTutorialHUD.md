# LAYOUT: `LookTutorialHUD`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the look tutorial's header and the first modal HUD overlay source, which holds the
class's functions (the tutorial's own source file in that copy holds only an older draft, commented out).
Every offset, value and slot below was read from the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. The open functions are described in
[SPEC-097](SPEC-097-look-tutorial-hud-start-advance-and-controller-input.md); the constructor's bytes are in
[SPEC-051](SPEC-051-hud-members-weapons-timer-trackables-and-dialogs.md) §1 and the help-text member
0x005B63F0 in SPEC-050.

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the HUD element that runs the camera tutorial at the start of a new game. It asks the
  player to press the start button, checks for a saved profile, has the player look up, down, left and
  right (working out from the answers whether each look axis should be inverted), then press the two
  shoulder buttons, and ends with three yes-or-no dialogs. When the player does nothing for 30 seconds it
  plays the opening scene again.
* **Bases**, from the game's type information: `HUDElement2` at +0x00 (it in turn: `ScriptObject`,
  `ConsoleObject`, at 0). One table, 0x00750FBC.
* **Size:** 0x90 (144) bytes: the one place that creates it (near 0x005D1688) asks `AllocateInHeap` for
  0x90 bytes.
* **Constructor** 0x005B7550 (`LookTutorialHUD::LookTutorialHUD`; SPEC-051 §1 and SPEC-097 §4).
  **Scalar deleting destructor** 0x005B75F0. **Class record:** `LookTutorialHUD::GetClassRep` (0x005B6280).

## 2. Members used from the base

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x4C | pointer | the restore-data record (made by slot 31) |
| +0x60 | flag byte | bit 0x08: the element is active |

## 3. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x64 | 4 | `SystemDialogBox` pointer | the system dialog element (HUD element 0x49) | null |
| +0x68 | 4 | `int` | the stage (§4) | −2 |
| +0x6C | 4 | pointer | the tutorial's action map | not written by the constructor |
| +0x70 | 4 | float | elapsed time | 0 |
| +0x74 | 4 | float | idle time, in milliseconds | 0 |
| +0x78 | 4 × 2 | four answer records | one per look direction, in the order up, down, left, right. Each: byte 0 "an answer was taken", byte 1 "the answer was inverted" | all false |
| +0x80 | 4 | pointer | the character camera in use | null |
| +0x84 | 4 | unsigned | the camera's action-map id before the tutorial | 0 |
| +0x88 | 1 | bool | the idle scene was asked for | false |
| +0x8C | 4 | pointer | the front-end layer "looktutorial" | null |

So the answer bytes are: up +0x78 and +0x79, down +0x7A and +0x7B, left +0x7C and +0x7D, right +0x7E and
+0x7F.

## 4. The stage

| Value | Meaning |
| :--- | :--- |
| −2 | beginning |
| −1 | waiting for the start button |
| 0 | the saved-profile check |
| 1 | look up |
| 2 | look down |
| 3 | look left |
| 4 | look right |
| 5 | the left shoulder button |
| 6 | the right shoulder button |
| 7 | the vibration question |
| 8 | the confirm question |
| 9 | the combat-tutorial question |

## 5. Statics of the source file

All are in initialised data and none has a guard.

| Address | Type | Value | Purpose |
| :--- | :--- | :--- | :--- |
| 0x007D47B8 | float | 0.383972 (22 degrees) | pitch limit |
| 0x007D47BC | float | 1.22173 (70 degrees) | heading limit |
| 0x007D47C0 | float | −1.5708 (−90 degrees) | the heading the player faces |
| 0x00827BFC | bool | false | the start button has been pressed once |
| 0x00827C00 | 32-bit key | made at start-up from "LookTutorial_InputRightXAxis" | look, x axis |
| 0x00827C04 | 32-bit key | from "LookTutorial_InputRightYAxis" | look, y axis |
| 0x00827C08 | 32-bit key | from "LookTutorial_InputRightL1" | left shoulder button |
| 0x00827C0C | 32-bit key | from "LookTutorial_InputRightR1" | right shoulder button |
| 0x00827C10 | 32-bit key | from "LookTutorial_InputX" | start |

## 6. Virtual table (0x00750FBC)

Slots this class fills itself; all are already matched:

| Slot | Address | What |
| :--- | :--- | :--- |
| 0 | 0x005B6280 | `GetClassRep` |
| 1 | 0x005B75F0 | scalar deleting destructor |
| 30 | 0x005B6290 | copies the answers and the stage back from the restore record |
| 31 | 0x005B7610 | makes the restore record (0x14 bytes, `LookTutorialRestoreData`) and fills it |
| 44 | 0x005B92B0 | `LookTutorialHUD::ActivateElement`: finds "looktutorial" and calls SPEC-097 §1 |
| 45 | 0x005B7680 | `LookTutorialHUD::DeactivateElement` |
| 54 | 0x005B89C0 | update the element: calls SPEC-097 §2 and §3 |

## 7. Small members the open functions call

| Address | What |
| :--- | :--- |
| 0x005B63F0 | update the help text (SPEC-050) |
| 0x005B6450 | update the controller picture |
| 0x005B6530 | set the camera's tutorial limits for the stage |
