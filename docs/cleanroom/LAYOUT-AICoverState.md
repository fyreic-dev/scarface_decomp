# LAYOUT: `AICoverState`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Where the member table is

The class's members (+0x10 … +0x49), its base, its virtual table (0x0073EFD8) and its states (0 not in
cover, 1 finding a path, 2 moving to cover, 3 in cover, 4 in cover and shooting) are already written down
in [SPEC-025, Part C, section C.0](SPEC-025-game-objects-round-4.md). This page does not repeat them. Total
size 0x4C.

Base-class members used by the state function: 0x004ABE50 (one `int`) asks for a new state; 0x004979A0 (no
arguments) returns the state being moved to. The repository's names on those two addresses come from other
classes that share the code.

## 2. What the state function reads elsewhere

Every offset was checked in 0x0050A3E0.

**The owner behaviour** (`AIBehavior`, at this object's +0x10):

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x78 | float | how readily this character ducks back when shot at (0 … 1) |
| +0x84 | script handle | the character |
| +0x9C | pointer | the path object; 0x0044CBF0 on it is "still pending"; its virtual slot 1 (+0x04) is "valid" |
| +0xDC | vector | where the current move ends |
| +0x17C | embedded record | steering avoidance: 0x0050BCA0 "active", 0x0050BCB0 "seconds active" |
| +0x224 | script handle | the target being engaged |
| +0x340 | vector | the position being defended |
| +0x34C | float | the defend radius |
| +0x549 | `bool` | keep moving to the destination |
| +0x54C | `bool` | a path is being worked out |
| +0x54E | `bool` | the current move was asked for by a task |
| +0x55F | `bool` | firing is enabled |

Behaviour members called: 0x00501A30 (address of a position, address of a move-options record) starts a move;
0x004FF3D0 (address of a position, a tolerance) is true on arrival; `AIBehavior::Stop` 0x004FB480 (`bool`
task request, and a second argument 0); 0x004FB5A0 (milliseconds, `bool`) crouches for a while; 0x005017E0
records line-of-sight information (six arguments, SPEC-084 §4.3). Class statics: two floats at 0x007C8BC4
(0.01) and 0x007C8BC8 (0.11), the lowest and highest chance of ducking back; an `int` at 0x007C8B7C (2000),
the time in milliseconds for which a lost line of sight is tolerated.

**The move-options record** (default constructor 0x004FA510): +0x00 a speed request of 8 bytes, +0x08
tolerance, +0x0C a pointer to a point to avoid, +0x10 the avoid distance, +0x17 "is a task request" (byte),
+0x29 "is a move to cover" (byte). 0x005709A0 (address of the 8-byte result, a ring number, a float) builds
a speed request and returns that address.

**The per-frame process data** (at this object's +0x14):

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x04 | pointer | the intention arbitrator |
| +0x08 | vector | this character's position |
| +0x20 | vector | this character's direction |
| +0x94 | `int` | time since the target was last seen (negative while it is not seen) |
| +0xD4 | pointer | this character's weapon template; its +0x24 is the weapon type |
| +0xE4, +0xEC | float | longest weapon range; longest wanted range |
| +0xFB, +0xFE, +0xFF | `bool` | the weapon is a melee weapon; facing has been set; movement has been set |

The table of `int`s at 0x007BC450, indexed by weapon type, gives the weapon group; group 4 is two-handed.

Arbitrator members, each taking a request-type number first (0 for cover): 0x0051EB00 (type, `bool`) gun up;
0x0051EB60 (type, button number, `bool`) button state, button 11 being fire; 0x0051EAD0 (type) no facing
direction; 0x0051EAA0 (type, address of a vector) facing direction.

**The character**: +0x10 its id, +0x64 its position, +0xB4 its template (whose byte +0x9B is "acrobatic"),
+0x2D8 a byte "infinite ammunition", +0x41C its fight-tree physical mode. 0x0041EBE0 () returns the address
of the "in cover" mode value. 0x005729B0 is "is in the mounted gun"; 0x005726B0 returns the seconds spent
attacking; 0x00571640 returns the character animation, on which 0x0040B480 and 0x0040A910 force the lower
and the upper body to face a direction; virtual slot 30 (+0x78) sets the direction.

**`CoverObject` members** (beyond SPEC-025 C.4 … C.6): 0x0051BEF0 occupy, 0x0051BF50 vacate, 0x0051BF80
reserve (character, `bool` lock), 0x0051BFE0 unreserve, 0x0051C010 "is obstructed", 0x0051C040 type (0
crouch, 1 lean left, 2 lean right), 0x0051C050 the target vector (fills a vector, returns its address),
0x0051C0D0 the smallest distance, 0x0051C330 the place the character stands (fills a vector, returns its
address).

## 3. The cover manager

Its instance pointer is at 0x008239E8.

| Offset | What |
| :--- | :--- |
| +0x04, +0x08 | begin and end of the array of cover data records (0x20 bytes each) |
| +0x14 | begin of the array of extra records (0x0C bytes each), same indices |

Cover data record: +0x00 id of the character occupying it (0 none), +0x04 position (vector), +0x10 the
direction it covers against (2-D vector), +0x18 cosine of the spread, +0x1C square of the smallest distance
to the target.

Extra record: +0x00 the cover object's id, +0x04 id of the character that reserved it, +0x08 "reservation is
locked", +0x09 "has a prop", +0x0A "the prop is destroyed", +0x0B obstruction flags (four bytes in all).

## 4. Statics of the state function (0x0050A3E0)

One guard word at 0x00823798; the bits are given in the order the function first reaches each static.

| Bit | Address | What | Value |
| :--- | :--- | :--- | :--- |
| 0x1 | 0x00823794 | animation name | "CrouchCover" |
| 0x2 | 0x00823790 | animation name | "LeanLeftCover" |
| 0x4 | 0x0082378C | animation name | "LeanRightCover" |
| 0x8 | 0x00823788 | animation name | "StartShooting" |
| 0x10 | 0x00823784 | animation name | "StopShooting" |
| 0x20 | 0x00823780 | animation name | "ExitCover" |
| 0x40 | 0x0082377C | constant float | cosine of 10 degrees, computed at first use from the double at 0x0073EFE8 |
| 0x80 | 0x00823778 | name key | the key of "Dive_N" (0x006DC230 with the text and 0) |
| 0x100 | 0x00823754 | vector | (0, 0.6, 0) |
| 0x200 | 0x00823760 | vector | (−0.5, 0, 0) |
| 0x400 | 0x0082376C | vector | (0.5, 0, 0) |

Each animation name is built by 0x00668440 with its text and has a destructor registered with `atexit`
(0x0072CDF0, 0x0072CDE0, 0x0072CDD0, 0x0072CDC0, 0x0072CDB0, 0x0072CDA0 in the same order).

File-level constant floats that have storage because they are passed by address or shared: 0.5 at
0x0073EFBC, 3.0 at 0x0073EFC0, 2.5 at 0x0073EFC4. The class static "action priority" `int` is at 0x007CF5B0
(SPEC-025 C.2).
