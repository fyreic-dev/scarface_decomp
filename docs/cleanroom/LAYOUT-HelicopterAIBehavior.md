# LAYOUT: `HelicopterAIBehavior`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Class facts

- Bases, outermost last: `HelicopterAIBehavior` → `VehicleAI` → `ScriptObject` → `ConsoleObject`.
- Virtual table 0x00746574, 38 slots. Size 0x6C (the last member is one byte at +0x69; padded to four).
- Constructor 0x00555D30 `(const char* name, allocator)`, callee removes two arguments, with an exception
  frame (the script-object pointer member has a destructor). It calls `VehicleAI::VehicleAI` 0x00558FA0 with
  the same two arguments.

`VehicleAI` members this class reads (checked in the three functions of SPEC-081): +0x20 the vehicle's id
(text name `vehicle` in `reports/script_fields_xb.json`), +0x24 the id of the target to engage, +0x28 the
wanted speed in km/h (float). The inline "wanted speed in metres per second" divides by 3.6; the game
multiplies by 0.277778 (0x00745E2C) instead.

## 2. Members

Starting values are what the constructor stores. The constructor writes them in the order the last column
gives, which differs from the order of the offsets.

| Offset | Size | Type | Purpose | Starting value | Written |
| :--- | :--- | :--- | :--- | :--- | :--- |
| +0x30 | 4 | enum | state: 0 none, 1 parked, 2 follow a path, 3 go to a position, 4 chase, 5 crashed | 0 | 1 |
| +0x34 | 4 | `HelicopterObject*` | the helicopter | null | 2 |
| +0x38 | 4 | pointer | the vehicle engine | null | 3 |
| +0x3C | 4 | pointer | the active helicopter object | null | 4 |
| +0x40 | 4 | pointer | the helicopter engine | null | 5 |
| +0x44 | 4 | pointer | the helicopter engine's intention record | null | 6 |
| +0x48 | 4 | script-object pointer to a `PathGroup` | the waypoints; built by 0x004BF590 with null | null | 7 |
| +0x4C | 4 | `int` | which version of the path | 0 | 11 |
| +0x50 | 4 | `int` | current waypoint | 0 | 12 |
| +0x54 | 4 | `int` | number of laps | 1 | 9 |
| +0x58 | 4 | `int` | current lap | 1 | 10 |
| +0x5C | 4 | float | highest sideways acceleration allowed | 40.0 | 16 |
| +0x60 | 4 | float | strafe timer | 0 | 13 |
| +0x64 | 4 | float | collision-avoidance timer | 0 | 14 |
| +0x68 | 1 | `bool` | avoiding a collision | false | 15 |
| +0x69 | 1 | bit field, bit 0 | got to the last point of the path | cleared with an "and 0xFE" | 8 |

The bit at +0x69 is declared as a one-bit `bool` field directly after the plain `bool` at +0x68, and it gets
its own byte.

Reading the script-object pointer as a pointer goes through `LookUpHandle` (0x00443A00) of the stored id
every time it is used; nothing caches the result.

## 3. Virtual slots this class supplies

| Slot | Address | What it does |
| :--- | :--- | :--- |
| 0 | 0x00555DC0 | returns the class's script class record |
| 1 | 0x00555DD0 | deleting destructor |
| 30 | 0x00557CB0 | process: state 2 calls the follow-path update 0x005578E0, state 4 calls the chase update 0x00556A30, every state returns true |
| 36 | 0x00555D00 | the engine's AI state type |
| 37 | 0x005569E0 | initialise the vehicle members (+0x34 … +0x44) from the vehicle id |

Slot 31 (0x00559000) is `VehicleAI`'s "process while sleeping", which returns false.

## 4. Records the open functions read

**Intention record** (at +0x44): +0x00 wanted steering factor, +0x04 wanted forward factor, +0x08 wanted
upward factor, +0x0C wanted sideways factor, all floats. 0x004DC860 resets the record.

**Control attributes** (result of 0x004CA6B0 on the helicopter engine): +0x38 top speed upward, +0x40 top
speed downward, +0x48 top speed forward, +0x50 top speed backward, +0x58 top speed sideways.

**Motion state** (vehicle engine +0x1B8; see also LAYOUT-GenericVehicleCamera): +0x10 speed along the
vehicle's own sideways axis, +0x18 speed along its forward axis, +0x4C the level sideways vector, +0x64 the
level heading vector (so the heading is at engine +0x21C).

**Block attributes** (result of 0x004D0B10 on the vehicle engine): +0x00 length forward, +0x04 length
backward, +0x08 half width, +0x10 total height.

**Others.** The helicopter's and the target's position is at +0x64 and direction at +0x54. 0x00636EF0 on an
active vehicle returns the address of its velocity vector. 0x00637370 on the active helicopter with a seat
role number returns the character in that seat or null. The helicopter's virtual slot 42 (+0xA8) takes one
`bool` and turns its collision on or off.
