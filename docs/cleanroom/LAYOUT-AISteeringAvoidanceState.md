# LAYOUT: `AISteeringAvoidanceState`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

**For the implementer:** this page is the class declaration. The two open functions are described in
[SPEC-093](SPEC-093-steering-avoidance-state-machine-and-path-adjustment-around-a-vehicle.md). The object is
the member at +0x17C of `AIBehavior` ([LAYOUT-AIBehavior](LAYOUT-AIBehavior.md)).

## 1. Class facts

* **What it is:** the small state machine that steers a walking character sideways along an obstacle it keeps
  bumping into, gives up after a while, and counts how often it has given up.
* **Bases**, from the game's type information: `StateMachine` at +0x00. One table, 0x0073F064, with two
  slots.
* **Size:** 0x5C (92) bytes; the last member is the byte at +0x58, and `AIBehavior`'s next member starts
  0x5C bytes after this one.
* **Constructor** 0x0050BBF0 (`AISteeringAvoidanceState::AISteeringAvoidanceState`, already matched): one
  argument, the owning `AIBehavior`; `ret 4`; no exception frame. It runs `StateMachine::StateMachine`,
  stores the starting values of §3 and the table, and clears each of the four vectors z first. The order of
  the stores is +0x10, +0x14, +0x4C, +0x50, +0x54, +0x58, the table, +0x48, then the vectors at +0x18, +0x24,
  +0x30 and +0x3C.
* **Destructor** 0x0050BC50 (already matched): it only stores the `StateMachine` table. `AIStrafeState`
  shares this body and also the scalar deleting destructor 0x0050D0F0 (slot 0 of both tables).

## 2. Members of the base

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x00 | table pointer | |
| +0x04 | `int` | the current state; the getter is the shared 0x00673C00 |
| +0x08 | `int` | the state asked for; 0x004ABE50 with one `int` asks for a state |
| +0x0C | byte | "a state has been asked for": set to 0 by the base constructor and to 1 by 0x004ABE50, which stores this byte before the state |

The states: 0 inactive, 1 active, 2 failed.

## 3. Members added by this class

| Offset | Size | Type | Purpose | Start |
| :--- | :--- | :--- | :--- | :--- |
| +0x10 | 4 | `AIBehavior` pointer | the owner | the constructor's argument |
| +0x14 | 4 | pointer | the per-frame process data ([LAYOUT-AICoverState](LAYOUT-AICoverState.md) §2); set from outside | null |
| +0x18 | 12 | three floats | the direction the character wants to go, flat and of length 1 | (0, 0, 0) |
| +0x24 | 12 | three floats | the direction to steer in while active | (0, 0, 0) |
| +0x30 | 12 | three floats | the steering direction from the last update that had a collision | (0, 0, 0) |
| +0x3C | 12 | three floats | the character's position when the state became active | (0, 0, 0) |
| +0x48 | 4 | float | seconds in the current state | 99999.0 |
| +0x4C | 4 | float | seconds without a collision while active | 0 |
| +0x50 | 4 | float | seconds spent steering against the wanted direction | 0 |
| +0x54 | 4 | unsigned | how many times it has failed (at most 5) | 0 |
| +0x58 | 1 | bool | it is steering to the right of the obstacle | false |

## 4. Virtual table (0x0073F064)

| Slot | Address | What | State |
| :--- | :--- | :--- | :--- |
| 0 | 0x0050D0F0 | scalar deleting destructor (shared with `AIStrafeState`) | matched |
| 1 | 0x0050BCF0 | the state function | open, SPEC-093 §1 |

## 5. Small members (all already matched)

| Address | What |
| :--- | :--- |
| 0x0050BC60 | set the wanted direction: one vector by value (`ret 0xC`); it is copied to +0x18, the y is set to 0, and `math::Vector::NormalizeSafe` is called on it |
| 0x0050BC90 | bool: the state is 2 |
| 0x0050BCA0 | bool: the state is 1 |
| 0x0050BCB0 | float: +0x48 when the state is 1, otherwise 0.0 |
| 0x0050BCD0 | the address of +0x24 |
| 0x0050BCE0 | add 1 to +0x54 when it is below 5 |

## 6. What the open functions read elsewhere

Every offset was checked in 0x0050BCF0 or 0x005059C0.

**The character** (`CharacterObject`, `LookUpHandle` of the owner's +0x84): 0x00572EE0 returns the address
of the vector by which collisions moved it last frame; +0x194 is the id of the vehicle it is colliding with
(0 for none); +0x1AC is its engine object, whose three floats at +0x15C are the fall-correction vector.

**The per-frame process data** (beyond the table in LAYOUT-AICoverState): +0x08 this character's position;
+0x58 the target's position; +0x104 the move vector.

**The path object** (the owner's +0x9C): +0x04 the array of nodes, each 0x14 bytes with its position in the
first 12; +0x0C the node count, 16 bits, signed. Members: 0x0044CBF0 "still pending"; virtual slot 1
"valid"; 0x0044D3E0 (an index) removes a node; 0x0044DA30 (the address of a position, an index, 0, 0xFFFD)
inserts a node before that index.

**The box record** (0x3C bytes): +0x00 the centre; +0x0C three axis vectors; +0x30 three half-sizes.
0x004D0B30 on a vehicle's engine fills one in the vehicle's own space; 0x00662EE0 on a box with (the address
of a result vector, a corner number) gives one corner in world space.

**The clock** (the object whose pointer is at 0x0080AC04): the float at +0x0C is the seconds of this frame.
