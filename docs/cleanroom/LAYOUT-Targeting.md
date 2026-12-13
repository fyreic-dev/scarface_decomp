# LAYOUT: `Targeting`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the header and source of the targeting object and the header of its calculators.
Every offset, value and slot below was read from the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. The constructor is in
[SPEC-076](SPEC-076-targeting-constructor.md); 0x006134E0 and 0x00614520 are in SPEC-056 §7; six open
functions are in [SPEC-098](SPEC-098-targeting-controller-input-dead-target-select-raise-weapon-update-and-hud-update.md).

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the object that picks and holds the player's target. Each update it reads the right
  stick for a "flick", drops a target that is no longer valid, spends one ray cast on one of three jobs in
  turn, and sets the direction the player aims along.
* **Bases**, from the game's type information: `GameSetObject` at +0x00 (it in turn: `ScriptObject`,
  `ConsoleObject`, at 0). One table, 0x0075EA7C.
* **Size:** 0x148 (328) bytes: the one place that creates it (near 0x00610B08) asks `AllocateInHeap` for
  0x148 bytes.
* **Constructor** 0x00611420 (SPEC-076). Scalar deleting destructor 0x00610DB0 (matched).
* **Class record:** `Targeting::GetClassRep` (0x00610B70).
* **The one instance** is found through static script-object pointers (name "Targeting"); the HUD updater
  keeps its own such pointer at 0x0082CDF4 (with its word at 0x0082CDF8).

## 2. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x30 | 4 | float | best-target weight for angle | 1.0 |
| +0x34 | 4 | float | best-target weight for distance | 0.15 |
| +0x38 | 4 | float | best-target factor for mission targets | 2.0 |
| +0x3C | 0xA4 | the automatic target list, a member object | candidates and the best one | built by 0x00614520 (SPEC-056) |
| +0xE0 | 4 | script-object pointer | the target; read through `LookUpHandle` | null |
| +0xE4 | 4 | script-object pointer | the action map; read through `LookUpHandle` | 0 |
| +0xE8 | 12 | three floats | the target direction | (1, 0, 0) |
| +0xF4 | 12 | three floats | the point under the reticle | (1, 0, 0) |
| +0x100 | 12 | three floats | the direction to the reticle | (1, 0, 0) |
| +0x10C | 4 | `int` | which ray-cast job runs this update: 0 the target list, 1 raise the weapon, 2 line of sight to the current target | 0 |
| +0x110 | 4 | plain object pointer | the dead target being held | not written by the constructor |
| +0x114 | 4 | unsigned | game time when the held target died | 0 |
| +0x118 | 4 | unsigned | game time when the weapon last had to be raised | 0 |
| +0x11C | 4 | float | seconds a dead target is held | not written by the constructor |
| +0x120 | 4 | float | lock time: least distance | 5.0 |
| +0x124 | 4 | float | lock time: greatest distance | 20.0 |
| +0x128 | 4 | float | lock time: distance factor | 2.0 |
| +0x12C | 4 | float | lock time: vehicle factor | 0.1 |
| +0x130 | 4 | `int` | flick time in milliseconds | 450 |
| +0x134 | 4 | float | adjustment of the target direction toward the reticle | 0 |
| +0x138 | 4 | float | the same, with the reticle on the left | 0 |
| +0x13C | 4 | script-object pointer | the enemy under the reticle | 0 |
| +0x140 | 1 | bool | the reticle sits on an enemy | false |
| +0x141 | 1 | bool | the reticle is near an enemy | false |
| +0x142 | 1 | bool | the reticle is over a critical joint | false |
| +0x143 | 1 | bool | the locked target is visible | false |
| +0x144 | 1 | bool | the weapon is raised | false |
| +0x145 | 1 | bool | the point under the reticle is stale | true |
| +0x146 | 1 | bool | the direction to the reticle is stale | true |

## 3. The static controller-input record (0x0082CD70, 0x14 bytes)

| Address | Type | Purpose |
| :--- | :--- | :--- |
| 0x0082CD70 | float | right stick, x |
| 0x0082CD74 | float | right stick, y |
| 0x0082CD78 | `int` | flick state: 0 centred, 1 pushed right, 2 pushed left |
| 0x0082CD7C | unsigned | game time when the stick was last centred |
| 0x0082CD80 | bool | a flick to the left has happened |
| 0x0082CD81 | bool | a flick to the right has happened |

## 4. Virtual table (0x0075EA7C)

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0 | 0x00610B70 | `GetClassRep` | matched |
| 1 | 0x00610DB0 | scalar deleting destructor | matched |
| 4 | 0x00610B80 | apply changes (under a scoped allocator 10) | matched |
| 8 | 0x00612880 | update before the simulation | open, SPEC-098 §5 |
| 9 | 0x00610BE0 | update after the simulation: when the player exists, the HUD updater (0x00613670) is fetched and, when not null, SPEC-098 §6 is called on it; then +0x145 and +0x146 become true | matched |

## 5. Members the open functions call

| Address | What |
| :--- | :--- |
| 0x00610E00 | bool: has a locked target (the player exists, asks for a lock, and the target is not null) |
| 0x00611070 | acquire a target (one object pointer, may be null) |
| 0x00611130 | bool: the object is a valid target |
| 0x00611300 | advance the ray-cast job |
| 0x00611DC0 | the point under the reticle, returned through a vector pointer |
| 0x00612780 | set the target direction |
| 0x006134E0 | plain function: the object is alive (SPEC-056 §7) |
| 0x00614C20 | on the target list: update, with (the player, a direction choice) |
| 0x006131B0 | on the target list: the best target |
