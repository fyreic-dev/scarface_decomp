# LAYOUT: `CameraManager`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13; a reading session
separate from the writing session.
**Outside material read:** the game-object layer C++ source in the copy kept on the contributor's own
computer; this page used the header and source of the camera manager. Every offset, value and slot below
was read from the game, not from the copy.
**Checked against:** the PC 1.00.2 game's own code.
**Scratch compiles:** none.
**For the implementer:** this page is the class declaration only. Three open functions of the class and one
of the camera objects' base class are described in
[SPEC-096](SPEC-096-camera-manager-constructor-collision-check-shake-and-camera-verify.md). 0x0055F5A0 and
0x00560150 are in [SPEC-052](SPEC-052-cut-scene-animation-actions-tracks-cameras-and-anim-behaviours.md) §5.

---------------------------------------------------------------------------------------------------

## 1. Class facts

* **What it is:** the one object that decides which camera object drives the view. Every update it lets
  the current camera object work, copies its result into a camera of its own, pulls that camera forward
  when something blocks the view of the player, fades what is in the way, and adds camera shake.
* **Bases**, from the game's type information: `GameSetObject` at +0x00 (it in turn: `ScriptObject`,
  `ConsoleObject`, at 0). One table, 0x00746E7C.
* **Size:** 0x100 (256) bytes. The one place that creates it (near 0x0056A658) asks `AllocateInHeap` for
  0x100 bytes.
* **Constructor** 0x0055F100 (open, SPEC-096 §1). **Destructor** 0x0055EEE0
  (`CameraManager::~CameraManager`, already matched); scalar deleting destructor 0x0055F290.
* **Class record:** `CameraManager::GetClassRep` (0x0055EF70).
* **Statics of the class:** the instance pointer at 0x008251A8; a fixed ("static") camera pointer at
  0x008251AC, null when there is none.

## 2. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x30 | 4 | `BlendCamera` pointer | the camera object that blends between two others | made in the constructor |
| +0x34 | 4 | `DramaticCamera` pointer | the camera object for dramatic shots | made in the constructor |
| +0x38 | 6 × 0x14 | six shake records | one per kind of shake, in the order: along x, along y, along z, pitch, yaw, roll (§3) | each duration 0 |
| +0xB0 | 4 | `pure3d::Camera` pointer | the manager's own camera, the one handed to the renderer | made in the constructor |
| +0xB4 | 4 | float | the camera's distance from the player after the last collision check; 1e12 when collision is not holding the camera | 1e12 (bits 0x5368D4A5) |
| +0xB8 | 4 | script handle | the current action map | 0 |
| +0xBC | 4 | script handle | the object under control | 0 |
| +0xC0 | 4 | script handle | the vehicle under control | 0 |
| +0xC4 | 9 × 4 | nine camera-object pointers | one per control state (§4) | not written by the constructor |
| +0xE8 | 4 | `int` | the current control state; 9 means none | 9 |
| +0xEC | 4 | function pointer | called when a camera has finished | null |
| +0xF0 | 4 | pointer | the data handed to that function | null |
| +0xF4 | 4 | float | height on the player the collision test aims at | 1.5 |
| +0xF8 | 4 | float | height on the player the camera moves along | 1.75 |
| +0xFC | 1 | bool | the alternate action map is in use | false |
| +0xFD | 1 | bool | end the scripted camera by itself | false |
| +0xFE | 1 | bool | a blend is in progress (the blend camera drives the view) | false |

The debug-camera members the material's header has are not in this build.

What was checked where: the offsets, sizes and starting values are from the constructor (0x0055F100); the
uses of +0x30, +0xB0, +0xB4, +0xC0, +0xC4, +0xE8, +0xF4, +0xF8 and +0xFE are from the functions of SPEC-096
and from slot 9. The purposes given for +0xB8, +0xBC, +0xEC, +0xF0, +0xFC and +0xFD, and the meanings of
the control-state values 0 to 8 in §4, follow the order of the material's declarations and were not traced
in the game for this page.

## 3. A shake record (0x14 bytes)

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x00 | float | seconds elapsed |
| +0x04 | float | duration in seconds; 0 or less means idle |
| +0x08 | float | frequency in cycles per second |
| +0x0C | float | peak amplitude (metres for the first three kinds, degrees for the last three) |
| +0x10 | float | how much random noise is added, 0 to 1 |

The six durations are at +0x3C, +0x50, +0x64, +0x78, +0x8C and +0xA0 of the manager.

## 4. The control states

| Value | Meaning |
| :--- | :--- |
| 0 | on foot, following |
| 1 | on foot, locked on a target |
| 2 | on foot, free look |
| 3 | on foot, gun out |
| 4 | on foot, dead |
| 5 | wheeled vehicle |
| 6 | boat |
| 7 | scripted scene |
| 8 | dramatic |
| 9 | none |

## 5. Virtual table (0x00746E7C)

Slots this class fills itself:

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0 | 0x0055EF70 | `GetClassRep` | matched |
| 1 | 0x0055F290 | scalar deleting destructor | matched |
| 4 | 0x0055F2B0 | apply changes | matched |
| 8 | 0x005610C0 | update before the simulation | matched |
| 9 | 0x00560210 | update after the simulation | matched |

Slot 9 is the only caller of the three members SPEC-096 and SPEC-052 describe: it calls 0x0055F9B0 (the
collision check), then 0x00560150, and at the end 0x0055F600 (the shake).

## 6. What the manager reads on a camera object

A camera object (the common base of the blend, dramatic, scripted-scene and player cameras) keeps its own
`pure3d::Camera` pointer at +0x84. On a `pure3d::Camera`: virtual slot 0 adds a reference; slot +0x28
returns the near plane (a float); slot +0x40 returns the address of its camera-to-world matrix (rows of
four floats: the view direction is the row at +0x20 and the position the row at +0x30); slot +0x64 sets
that matrix from a pointer; the float at +0x0C is the field of view after correction for the display.
