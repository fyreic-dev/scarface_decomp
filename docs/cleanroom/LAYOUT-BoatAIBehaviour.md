# LAYOUT: `BoatAIBehaviour`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Where the member table is

The members (+0x30 … +0x14A), the base, the virtual table (0x00745E34, 38 slots) and the boat-path record
are already written down in [SPEC-025, Part D, sections D.0 and D.1](SPEC-025-game-objects-round-4.md).
This page does not repeat them. Total size 0x14C (the last member is one byte at +0x14A).

`VehicleAI` members used: +0x20 the vehicle's id, +0x24 the id of the target to engage, +0x28 the wanted
speed in km/h. The inline "wanted speed in metres per second" divides by 3.6; the game multiplies by 0.277778
(0x00745E2C).

## 2. Enumerations, as the game uses the numbers

| What | Values |
| :--- | :--- |
| state (+0x44) | 0 none, 1 go to, 2 attack, 3 patrol, 4 defend, 5 flee, 6 race, 7 crashed |
| attack type (+0x4C) | −1 none, 0 fixed mount, 1 swivel mount, 2 pull alongside |
| attack state (+0x50) | 0 none, 1 hold, 2 approach, 3 retreat, 4 circle |
| escort position (argument of 0x005490A0) | 0 none, 1 front, 2 right, 3 back, 4 left |
| target type (from 0x00559010) | 0 character, 1 car, 2 boat, 3 and 4 the other vehicles |

## 3. Members of this class and helpers the open functions call

| Address | Arguments | What it does |
| :--- | :--- | :--- |
| 0x00548990 | address of a 3-D heading vector, a speed | steer toward the heading at the speed |
| 0x00548C60 | address of a 2-D wanted position, `bool` stop at the destination (default false) | make the intention from a target — **open**, SPEC-083 §2 |
| 0x00549E00 | seconds | follow the path — **open**, SPEC-083 §3 |
| 0x005487D0 | none | make a path to the wanted position; returns `bool` |
| 0x005484F0 | none | check for crash collisions — **open**, SPEC-025 D.8 |
| 0x0054A140, 0x0054ADF0, 0x0054A1B0, 0x005488C0 | seconds | go to, patrol, defend, race (SPEC-025 D.4 … D.7) |
| 0x00548DF0 | seconds | flee — **open**, SPEC-083 §4 |
| 0x0054AC10 | seconds | attack — **open**, SPEC-083 §5 |
| 0x0054A630 | seconds, then five addresses of 2-D vectors | attack with a fixed mount |
| 0x0054AA40 | seconds, then five addresses of 2-D vectors | attack with a swivel mount |
| 0x00549880 | seconds, five addresses of 2-D vectors, a water-boundary pointer | attack a target that is ashore |
| 0x005490A0 | seconds, the target boat, an escort position | pull alongside — **open**, SPEC-083 §6 |
| 0x00559010 | address of a target type to fill, a target id | `VehicleAI`'s "get the target"; returns the object or null |

Boat-path members (called on the record at +0x8C): 0x0055B540 clears the path; 0x0055B570 (index) returns the
address of a node; 0x0055C350 (first node used, address of its position, last node used plus one, address of
the look-ahead position) records which part of the path is in use. The node count is the byte at the
record's +0xA0, so at this object's +0x12C.

Water manager: 0x0055C440 () returns it; 0x0055BDB0 (address of a 2-D position, `bool` shallow water allowed)
is true when the position is inside a water boundary; 0x0055BA40 (address of an array of boundary pointers,
its capacity, address of a 2-D position, `bool`) returns how many boundaries it found.

## 4. Records

**The boat engine's intention record**: at the boat engine's +0x18 (so +0x678 of the active boat object,
whose engine is at +0x660). +0x00 wanted steering factor, +0x04 wanted thrust factor, both floats. Its reset
is the shared two-float clear 0x004C8F10.

**Motion state** (vehicle engine +0x1B8): +0x4C the level sideways vector, +0x64 the level heading vector,
+0x84 the speed along the level heading (so engine +0x204, +0x21C and +0x23C).

**Block attributes** (0x004D0B10 on a vehicle engine): +0x00 length forward, +0x04 length backward, +0x08
half width.

**The boat's top speed**: 0x004C6B90 on the boat engine returns its physics attributes; the pointer at their
+0x04 leads to the speed attributes, whose +0x04 is the top speed.

**Statics**: a `bool` at 0x007CDFAA, starting true, "the boat is allowed to drive" (§2 of SPEC-083); a float
at 0x007CDFAC holding 0.0000000001, the threshold of the 2-D vector's inline safe normalise.
