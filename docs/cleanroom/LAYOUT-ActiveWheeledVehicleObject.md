# LAYOUT: `ActiveWheeledVehicleObject`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Where the member tables are

- The base class's members (+0x00 … +0x657) are in [LAYOUT-ActiveVehicleObject](LAYOUT-ActiveVehicleObject.md).
- The members this class adds (+0x658 … +0x7BC) and its constructor are in
  [SPEC-024, Part E, sections E.8 and E.9](SPEC-024-game-objects-round-3.md).

This page does not repeat them. Virtual table 0x00763D44, 20 slots. Total size 0x7C0.

Base members the open functions use: +0x08 a script handle to the vehicle object; +0x10 the locomotion
object; +0x14 the collision sound type (an `int`, negative until looked up); +0x18 the sound player handle;
+0x48 the embedded vehicle engine.

## 2. What the open functions read inside the embedded objects

**The vehicle engine** (this object's +0x48; offsets from the engine):

| Offset | Purpose |
| :--- | :--- |
| +0x34 | its transform: the up row is at +0x44 (so its y is +0x48), the direction row at +0x54, the position row at +0x64 |
| +0x180 | flag byte: bit 0 "is touching water", bit 1 "was touching water" |
| +0x1C8, +0x1D0 | the motion state's speed along the vehicle's own sideways axis and forward axis |
| +0x475 | one byte: the horn is on |
| +0x574 | a float: how much the body is scraping, for sound |
| +0x578 | the destruction state; 3 is "burning" |

0x004D08A0 on the engine returns its AI state type (0 and 1 are the player's and a mission's);
0x004D0B30 (address of a box record) fills the vehicle's local bounding box and returns a `bool`.

**The wheeled engine** (this object's +0x67C; offsets from it): +0x08 the intention record (+0x00 of the
record unused here, +0x04 wanted thrust factor, +0x08 wanted brake factor, +0x0C one byte "handbrake on");
+0x38 a float, the seconds the vehicle has been stopped (this object's +0x6B4); +0x60 a flag byte (this
object's +0x6DC): bit 2 "some wheel is sliding sideways", bit 3 "some wheel is slipping", bit 5 "some wheel
touches the ground". 0x004C6B90 returns its physics attributes: the pointer at their +0x00 is a wheel-info
provider whose virtual slot 1 (+0x04) takes a wheel number and returns the address of a record whose first
byte is "driven wheel"; their +0x04 starts the gear record.

**The locomotion object** (at +0x10; `WheeledLocomotion`, engine code): its +0x08 is a pointer to the
wheeled engine. Members called with a wheel number: 0x004C3640 "slipping either way" (`bool`), 0x004C3600
suspension stretch factor (float), 0x004C3560 "wheel touches something" (`bool`), 0x004C3590 spin of a
driven wheel (float), 0x004C3670 the surface type under the wheel (a pointer).

**The wheeled template** (through the handle at +0x658): 0x00630310 is "provides cover" (`bool`); 0x00630110
returns its cover properties, whose +0x20 is the cover type at the front and +0x24 the type at the rear (3
means none).

## 3. The record handed to the car sound player

Built on the stack by 0x0063AEC0 and passed by address to 0x004A11E0 (sound handle, address of the record;
the caller cleans up). The update leaves +0x0C unwritten.

| Offset | Type | What |
| :--- | :--- | :--- |
| +0x00, +0x04, +0x08 | pointers to vectors | position, velocity, direction |
| +0x10, +0x14 | float | throttle, brake |
| +0x18, +0x1C, +0x20 | float | suspension stretch, in-air factor, wheel spin |
| +0x24 | float | scrape |
| +0x28 | `int` | damage state (the health, truncated) |
| +0x2C | pointer | surface type |
| +0x30 | `bool` | horn |
| +0x34 | float | sideways speed |
| +0x38, +0x39, +0x3A | `bool` | slipping straight, sliding sideways, the player is steering |
| +0x3C | pointer | gear record |
| +0x40 | `unsigned int` | id of the vehicle object |
| +0x44 | `int` | destruction state |

## 4. Virtual slots covered by SPEC-085

| Slot | Address | What |
| :--- | :--- | :--- |
| 4 | 0x00632CF0 | find a place to get out |
| 17 | 0x0063AEC0 | update the sound |

## 5. Statics

| Address | Type | What |
| :--- | :--- | :--- |
| 0x007E9D88 | float, 2.5 | the debug float "gCarExitTestLength"; its one-byte "registered" flag is at 0x0082E2A1 |
| 0x0082E2B4 | guard word | bits 0x1, 0x2, 0x4, 0x8 for the four floats below, in this order |
| 0x0082E2B0 | float | value of the console variable "gAvoidVehicle_AlertedETA" |
| 0x0082E2AC | float | "gAvoidVehicle_MinSpeedForCloseShave" |
| 0x0082E2A8 | float | "gAvoidVehicle_SpeedForMaxCShaveDist" |
| 0x0082E2A4 | float | "gAvoidVehicle_CloseShaveMaxDist" |
| 0x0082E2BC | guard word | bit 0x1 for the float below |
| 0x0082E2B8 | float | cosine of 5 degrees, computed at first use from the double at 0x00737480 |
