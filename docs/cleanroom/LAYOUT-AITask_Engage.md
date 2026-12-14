# LAYOUT: `AITask_Engage`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the header of the sundry AI tasks. Every offset, value and slot below was read from
the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. The open functions are described in
[SPEC-089](SPEC-089-engage-task-weight-and-execute-and-the-dodge-and-dive-roll-requests.md). The
constructor is in [SPEC-046](SPEC-046-ai-tasks-ped-flee-shark-engage-patrol-and-corpse-tasks.md) §4. The
conventions are those of [LAYOUT-AITask_Chicken](LAYOUT-AITask_Chicken.md).

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the task in which a character fights the target it has locked on to. It picks the target
  from the stimulus response the behaviour is holding, and while it runs it dodges, dive-rolls, crouches,
  asks for cover, taunts, and walks over to a dead target.
* **Bases**, from the game's type information: `AITask_CodeAbstract` at +0x00 (it in turn: `AITask`,
  `ScriptObject`, `ConsoleObject`, all at 0). There is one table, 0x0074027C, with 44 slots.
* **Size:** 0xD8 (216) bytes. The one place that creates it (near 0x00524FA8) asks `AllocateInHeap` for
  0xD8 bytes.
* **Constructor** 0x00514BC0 (`AITask_Engage::AITask_Engage`, already matched; SPEC-046 §4).
* **Destructor** 0x00514C60 (`AITask_Engage::~AITask_Engage`, already matched). The scalar deleting
  destructor is 0x00514F60.
* **Class record:** `AITask_Engage::GetClassRep` (0x00514C50) returns 0x00823DC8.

## 2. Members used from the base

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x20 | script handle | the character; read through `LookUpHandle` |
| +0x24 | script handle | the character's `AIBehavior`; read through `LookUpHandle` |
| +0x28 | `int` | the task's current weight |

## 3. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x4C | 4 | `int` | id of the stimulus response being answered | 0 |
| +0x50 | 4 | `int` | that response's reaction kind | 0 |
| +0x54 | 4 | `int` | that response's sense kind | 0 |
| +0x58 | 4 | `int` | that response's priority | 0 |
| +0x5C | 4 | `int` | the alert status that response asks for | 0 |
| +0x60 | 64 | characters | that response's script reaction text | first byte 0 |
| +0xA0 | 4 | unsigned | game time, in milliseconds, when a live target was last found (the "taunt" time) | 0 |
| +0xA4 | 4 | unsigned | game time when it last set off toward a dead target (the "pause" time) | 0 |
| +0xA8 | 4 | unsigned | game time before which it will not ask to crouch again | 0 |
| +0xAC | 12 | three floats | where the last near miss came from | (0, 0, 0) |
| +0xB8 | 12 | three floats | the direction to dive-roll or dodge along | (0, 0, 0) |
| +0xC4 | 4 | `int` | near misses counted toward a dive-roll | 0 |
| +0xC8 | 4 | unsigned | game time of the last counted near miss | 0 |
| +0xCC | 4 | unsigned | game time when the task was assumed | 0 |
| +0xD0 | 4 | `int` | alert-status timeout in milliseconds; not positive means none | −1 |
| +0xD4 | 1 | bool | the task may change the behaviour's target to engage | true |

## 4. Virtual table (0x0074027C, 44 slots)

All slots but these are inherited from `AITask_CodeAbstract`:

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0 | 0x00514C50 | `GetClassRep` | matched |
| 1 | 0x00514F60 | scalar deleting destructor | matched |
| 37 | 0x00513960 | "assume": stops the behaviour (`AIBehavior::Stop` with (true, 0)), stores the game time at +0xCC, clears the engage target (0x004FF480 with null), and calls 0x004FA500 with 10 | matched |
| 39 | 0x005139B0 | "retire": stops the behaviour, clears the engage target, sets +0x58 to 0 | matched |
| 40 | 0x005139F0 | "weight" | open, SPEC-089 §1 |
| 41 | 0x00513CB0 | "execute" | open, SPEC-089 §2 |
