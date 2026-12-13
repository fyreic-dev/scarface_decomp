# LAYOUT: `FightBettingHUD`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Class facts

- Bases: `MiniHUDElement` at +0x00 (constructor `MiniHUDElement::MiniHUDElement` 0x005AF6D0 with a name and
  an allocator), then `GenericScrollerInterface` at +0x28 (one pointer).
- Virtual tables: 0x0074D18C for the main base; 0x0074D174 for the scroller interface, five slots: 0 up
  (0x005A0630), 1 down (0x005A0750), 2 left (0x005A0870), 3 right (0x005A08A0), 4 an empty function.
- Size 0x238.
- Constructor 0x005A0160 `(const char* name, allocator)`; relink resources is slot 29 of the main table
  (0x0059FE10).

The four scroller functions receive the address of the interface part as `this`. In them every member offset
is 0x28 smaller than in the table below.

## 2. Members

| Offset | Size | Type | Purpose | Starting value |
| :--- | :--- | :--- | :--- | :--- |
| +0x2C | 0x24 | `GenericP3DMeter` (constructor 0x005A2390) | the bet meter | built |
| +0x50, +0x7C, +0xA8 | 0x2C each | `GenericBarMeter` (constructor 0x005A24A0) | first fighter: strength, toughness, speed | built |
| +0xD4, +0x100, +0x12C | 0x2C each | `GenericBarMeter` | second fighter: strength, toughness, speed | built |
| +0x158 | 4 | `GenericScroller*` | the scroller | null |
| +0x15C | 4 | pointer | the layer "FightbettingLayer" | not set |
| +0x160 | 4 | pointer | title text | not set |
| +0x164 | 4 | pointer | cash text | null |
| +0x168, +0x16C | 4 each | pointer | top bet text, bottom bet text | null |
| +0x170 | 4 | pointer | "place bet" text | null |
| +0x174, +0x178 | 4 each | pointer | the two name texts | not set |
| +0x17C, +0x180 | 4 each | pointer | the two fighter pictures | not set |
| +0x184, +0x188 | 4 each | pointer | top "increase" and "decrease" arrows | not set |
| +0x18C, +0x190 | 4 each | pointer | bottom "increase" and "decrease" arrows | not set |
| +0x194, +0x198 | 4 each | pointer | side highlighter, bet highlighter | not set |
| +0x19C, +0x1A0 | 4 each | pointer | top panel, bottom panel | null |
| +0x1A4, +0x1A5 | 1 each | `bool` | the fight is running; the fight is over | false |
| +0x1A8 | 4 | enum | intro state: 0 starting, 1 first fighter, 2 blending, 3 second fighter, 4 ending, 5 fighting | 0 |
| +0x1AC | 4 | enum | fight type: 0 cockfight, 1 blood sport | not set |
| +0x1B0 | 4 | `int` | the player's cash | 0, then the body's value |
| +0x1B4 | 4 | `int` | which fighter the bet is on (0 or 1) | 0 |
| +0x1B8 | 4 | `int` | bet step | 50, then 1000 in the body |
| +0x1BC | 4 | `int` | smallest bet | 0 |
| +0x1C0 | 8 | `int` ×2 | the fighters' numbers | not set |
| +0x1C8 | 0x40 | two buffers of 32 characters | the fighters' names | not set |
| +0x208 | 8 | `int` ×2 | the two bet amounts | 1000 and 0, in the body |
| +0x210 | 8 | `int` ×2 | the odds | 1 and 2, in the body |
| +0x218, +0x21C | 4 each | float | elapsed time; elapsed fight time | 0 |
| +0x220, +0x22C | 12 each | vector | the camera position and the camera target before the fight | not set (default-built, no code) |

The constructor stores the members that have a starting value in the order of this table, which is the order
they are declared in; the source's initialiser list is in a different order.

## 3. Members of other classes that the open functions call

**The bet meter** (virtual, by table offset): +0x04 set the value (float), +0x10 set the largest value
(float), +0x20 set visible (`bool`), +0x24 initialise from a name, +0x2C set the colour (three numbers, red
first).

**A bar meter**: +0x04 set the value, +0x10 set the largest value, +0x30 initialise from two names (top,
bottom); the non-virtual 0x00703300 (one `int`) sets its mode. (The repository's name on 0x00703300 is
another class's.)

**Front-end objects**: virtual +0x44 set visible (`bool`); +0x7C set the colour (red, green, blue); +0x84
set the position (two `int`s); the non-virtual 0x00438600 (two `int`s) sets an arrow's position.

**The scroller**: constructor 0x005C45F0 (size 0x4C); 0x005C4670 (three arguments) chooses the built-in
action map; 0x005C4700 (address of a scroller interface) sets who is told about input.

**The NIS camera** (0x00655AA0 on the camera manager, whose pointer is at 0x008251A8): 0x005612D0 (which
transition, kind, ease, seconds) sets a transition; `NISCamera::Clear`; 0x00568910 and 0x00568960 (address of
a vector) set the camera position and the target position; `NISCamera::SelectCamera2`; 0x00569520 and
0x005695A0 (object id, 0, address of an offset vector, 1, false) attach the camera or the target to an
object; 0x00568A10 (seconds, ease) sets the blend; 0x00568A40 (`bool`) sets collision; `NISCamera::Extend`;
`NISCamera::Start`. The camera manager's 0x0055EF80 returns the current game camera object (position +0x64,
direction +0x54) and its 0x005609C0 (four arguments) asks for NIS mode.

**The call-out** (instance pointer at 0x00829E88): 0x005D8470 (kind, text).

## 4. File statics

Three colours, four bytes each (blue, green, red, alpha in memory): at 0x007D3ED4 the top panel's (red 75,
green 0, blue 0), at 0x007D3ED8 the bottom panel's (0, 0, 100), at 0x007D3EDC the unselected one (128, 128,
128). They are constant objects with storage; the scroller functions read their bytes from memory.
