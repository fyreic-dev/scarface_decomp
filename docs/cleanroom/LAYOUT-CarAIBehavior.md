# LAYOUT: `CarAIBehavior`

**Examiner:** Claude (AI assistant), reading session, for RRutherrfordd, 2026-12-13.
**Outside material read:** the game-object layer C++ source of this game in the copy on the contributor's own computer;
this page used the car AI's header and source. Every offset, value and slot below was read from
the game, not from the material.
**Checked against:** the PC 1.00.2 game's own code, disassembled from the contributor's `Scarface.exe` 1.00.2
and the accepted protection-removed copy put together as `portal/tools/pc_reference.py` does.
**Scratch compiles:** none.
**For the implementer:** the whole member list, the constructor (0x00550610), the destructor (0x005508D0) and
the virtual table are already in **SPEC-025 Part A, A.0 to A.2**, and they still hold: this page does not
repeat them. It adds what the functions of SPEC-077 need: the parts of the embedded road path, the intention
record, the engine vehicle and the vehicle object that they read, and the file's statics. Names are the game's
run-time type names, names `reports/names.json` already has, or addresses; members are named by offset.

---------------------------------------------------------------------------------------------------

## 1. Class facts (unchanged from SPEC-025 A.0)

* Base `VehicleAI` (+0x00 to +0x2F). Size 0x174. Virtual table 0x0074619C, 38 slots; the run-time type
  descriptor name is `.?AVCarAIBehavior@@`.
* Slot 19 (+0x4C) "set sleeping" 0x00550970 and slot 30 (+0x78) "process" 0x00554390 are described in SPEC-077.

## 2. The embedded road path (`RoadPath`, this +0x34, 0x48 bytes)

The class's own functions reach into the path through inline getters. Offsets inside the path, and the same
member as an offset of `this`:

| Path offset | This offset | Type | Use |
| :--- | :--- | :--- | :--- |
| +0x00 | +0x34 | vtable pointer | slot 1 (+4) "is valid", slot 2 (+8) "start a new path" (both virtual; a call on the member goes through the table, a call on a local `RoadPath` is direct: 0x0044CFA0 is slot 1) |
| +0x04 | +0x38 | pointer | the element array; one element is 0x14 bytes: position (3 floats, +0x00), nav mesh pointer (+0x0C) |
| +0x0C | +0x40 | `short` | element count; every getter returns it as a `short`, and the element operator takes a `short` index (the game sign-extends the low word of the index, and "count − 1" and "index + 1" are worked out in 16 bits) |
| +0x1C | +0x50 | `int` | start intersection |
| +0x20 | +0x54 | `int` | first sub-zone intersection (−1 when the path does not cross a sub-zone) |
| +0x24 | +0x58 | `int` | second sub-zone intersection (same) |
| +0x28 | +0x5C | `int` | end intersection |
| +0x2C | +0x60 | `int` | first step cell |
| +0x30 | +0x64 | `int` | lane number |
| +0x34 | +0x68 | `int` | lanes in my direction |
| +0x38 | +0x6C | `bool` | one-way street |
| +0x3C | +0x70 | pointer | the start intersection's nav mesh |

Inline getters the functions use: "crosses a sub-zone" is (+0x20 `>= 0` `&&` +0x24 `>= 0`); "the end
intersection's nav mesh" is the mesh pointer of element [count − 1]; "current lane" (a `CarAIBehavior` inline)
is −1 unless the path's "is a valid street" (0x0044D460, non-inline) is true, and then the smaller of the lane
number and the lanes in my direction, compared as signed `int`s.

Out-of-line members of the path the functions call (`this` = the path): 0x0044D460 "is a valid street"
(`bool`); 0x0044D820 "clear" (`bool`, the callers always push 0); 0x0044DCC0 "copy from" (`const RoadPath*`);
0x0044DE70 "add a waypoint" (`const vector&`, then two parameters that the callers never write: the game pushes
0 and the 16-bit value 0xFFFD); 0x0044DDA0 "reverse" (`bool`, the caller pushes 1; returns `bool`); 0x0044D580
"shift to lane" (an `int` **by reference**); 0x0044D7C0 "road width at a waypoint" (an `int` **by reference**,
returns float). The path's constructor 0x0044DBC0 takes (allocator, capacity); a local path declared with no
arguments is built with (0x0B, 0x19); its destructor is 0x0044DC10.

## 3. The intention record (pointer at this +0xA0)

| Offset | Type | Use |
| :--- | :--- | :--- |
| +0x00 | float | steering, −1 … 1 |
| +0x04 | float | thrust, −1 … 1 |
| +0x08 | float | brake, 0 … 1 |
| +0x0C | `bool` | emergency brake |
| +0x0D | `bool` | want to reverse |
| +0x10 | float | desired speed in km/h |

Its non-inline "reset" is 0x004E6470. Every store to a field re-reads the pointer at +0xA0, so the source
writes each field through the member pointer, one statement per field.

Two `CarAIBehavior` members wrap it. **Reset the intention** (non-inline, 0x0054BF50): reset; thrust `= 0`;
brake `= 1.0f`; emergency brake `= true`, in that order. The game sometimes calls it and sometimes has it
expanded in place; SPEC-077 says which at every use. **Set the car-AI state** (non-inline, 0x0054C210) is
usually expanded; with a constant argument other than 3, 4, 5 and 8 it folds to three stores (state +0xA8, state
timer +0x118 `= 0`, ram timer +0x12C `= 0`), and with 8 it first tests the old state against 2 (SPEC-025
A.12, step 8).

## 4. What the functions read elsewhere

* **The engine vehicle** (pointer at +0x98): +0x28 its rigid body (inline getter); +0x48 the float the
  crashed branch of "process" compares with 0.9 (the second row's y of its transform); +0x23C the heads-up
  speed along z (inside the motion state, inline getter returning a reference). Non-inline: 0x004D15F0 "reset
  motion", 0x004D0AB0 "current health" (float), 0x004D0B10 "block attributes" (a pointer to a record: +0x00
  length forward, +0x04 length backward, +0x08 half width, +0x10 total height).
* **The rigid body**: +0x4C linear velocity (3 floats, inline getter returning a reference); 0x006C8030
  "reset movement", 0x006C7BF0 "set transform" (`const matrix&`).
* **A vehicle object**: +0x34 transform (rows at +0x34, +0x44, +0x54, 16 bytes apart; +0x54 is also the
  direction), +0x64 position, +0xC8 vehicle type (1 wheeled), +0xCC its vehicle-AI pointer (inline getter),
  bit 2 of the byte +0xE9 "is a police vehicle" (inline). Virtual slots used: +0x74 set position, +0x78 set
  direction (both `const vector&`), +0xA8 enable or disable collision (`bool`). Non-inline: 0x00636740 "engine
  vehicle", 0x00636650 "active object", and on the active object 0x00636EF0 "velocity" (returns a reference).
* **Another engine vehicle**: +0x52C a `bool` (true while it is in water), read by the chase update.
* **The road-graph singleton**: returned by the non-inline getter 0x00454250 (called afresh at nearly every
  use). Its `unsigned short` +0x0E is the number of road-graph cells; its `bool` +0x2C is "the race has
  started" (inline getter).
* **The game clock**: the global pointer 0x0080AC04; its `int` +0x2C is the game time in milliseconds.
* **The main character**: the global pointer 0x00825A78; position at +0x64.
* **The car-AI manager**: `CVManager`, instance pointer 0x00822AF8 (inline getter); 0x004E8990 "put a vehicle
  to sleep".

## 5. Statics of the source file that the game shows

| Address | Type | Value / use |
| :--- | :--- | :--- |
| 0x007CE090 | `int`, initialised data (no guard) | 2: how many frames to reset motion after waking (SPEC-077 §3, last step) |
| 0x00824D90 | `int`, zero-initialised | the wake-up spreading counter (SPEC-077 §3) |
| 0x00824D94 / 0x00824D98 | function-scope `const static float` with a guard bit 0 | 100.0f: the squared stop distance of the traffic update (SPEC-077 §6); it has a guard because its initialiser is a call to the math library's inline square, so the compiler builds it at run time with the folded constant |
| 0x0082EA78 | an 8-byte script-object pointer to a `GameSet` (the active cars); its handle is at 0x0082EA7C | read through its non-inline conversion 0x004BF5D0 (`this` = 0x0082EA78, one argument: the handle); the set's count is the `short` at set +0x38, its element array the pointer at set +0x30 |

All other function-scope `const static float`s of SPEC-077 are folded into constants by the compiler (the game
reads them as plain constants with no guard).
