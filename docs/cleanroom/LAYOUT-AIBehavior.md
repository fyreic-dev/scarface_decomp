# LAYOUT: `AIBehavior`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, text stored in the game, or plain descriptions
with an offset.

## 1. Class facts

- Bases: `ScriptObject` at +0x00, then the LOS manager's update-listener interface at +0x20 (one pointer and
  one word at +0x24 that the constructor zeroes).
- Virtual tables: 0x0073EEE4 for the main base; 0x0073EED8 for the listener part.
- Size 0x578.
- Constructor 0x00508FC0 `(const char* name, allocator)`; destructor `AIBehavior::~AIBehavior` 0x00508740.

Every offset below is written by the constructor 0x00508FC0 (SPEC-088 §1) unless the last column says
otherwise; the meaning comes from pairing the constructor's stores with the order of the assignments in the
source and with the order and sizes of the declarations. Offsets that an earlier page checked in another
function are marked with that page.

## 2. Tunables and identity (+0x28 … +0x84)

| Offset | Type | Purpose | Starting value |
| :--- | :--- | :--- | :--- |
| +0x28 | `unsigned int` | the character's id | 0 |
| +0x2C, +0x30 | float | accuracy; accuracy in a vehicle | 0.5; 0.4 |
| +0x34, +0x38 | float | hit cone radius, X and Y | the class statics at 0x007C8B80, 0x007C8B84 |
| +0x3C, +0x40 | float | miss cone radius; in a vehicle | the statics at 0x007C8B88, 0x007C8B8C |
| +0x44, +0x48 | float | target extent, X and Y | the statics at 0x007C8B90, 0x007C8B94 |
| +0x4C … +0x7C | float ×13 | aggression; vehicle ramming aggression; perception; perception in a vehicle; perception of a vehicle target; reaction time; group attack; dodge frequency; smack talk; strafe; reckless attack; cover reaction (+0x78, SPEC-084); composure (+0x7C, SPEC-025 C.3) | 0.5 each |
| +0x80 | float | sight distance | 0 |
| +0x84 | script handle | the character (SPEC-025) | 0 |

## 3. Movement (+0x88 … +0x1FB)

| Offset | Type | Purpose | Starting value |
| :--- | :--- | :--- | :--- |
| +0x88 | small vector of pointers (0x10 bytes; constructor 0x004C0260 with an allocator number; its count is a 16-bit value at its +0x08) | the line-of-sight table | built with allocator 10 |
| +0x98 | script handle | the body bag set | 0 |
| +0x9C | pointer | the path object (SPEC-084) | a new one, §1.3 of SPEC-088 |
| +0xA0 | record of 0x2C bytes | "move away from a position": +0x00 active (byte, SPEC-025 B.3), +0x01 a second byte, +0x04 a vector, +0x10 a byte that starts true, then six words | false, false, zeros, true, zeros |
| +0xCC | `int` | time spent working out the path | 0 |
| +0xD0 | speed request, 8 bytes | move speed | the "zero speed" request (0x00570980 with (1, 0, 0)) |
| +0xD8 | float | move tolerance | not written |
| +0xDC | vector | move destination (SPEC-025 B.3) | cleared |
| +0xE8 | vector | last destination a path was searched for | (−1000, −1000, −1000) |
| +0xF4, +0xF8 | pointers | "move finished" callback; its user data | null |
| +0xFC | float | random speed factor | 0.95 plus 0.05 times a random float |
| +0x100 | float | random locomotion speed multiplier | SPEC-088 §1.3 |
| +0x104, +0x110 | vectors | lagged move vector; move direction | cleared |
| +0x11C | `unsigned int` | time the path search failed | 0 |
| +0x120 | `AIStrafeState` (0x34 bytes) | strafe state | built with `this` |
| +0x154 | pointer | pedestrian navigation (0x84 bytes) | a new one |
| +0x158, +0x164 | vectors | stuck: previous position; direction | cleared |
| +0x170 … +0x178 | float, `int`, float | stuck: previous distance, time, tolerance | not written |
| +0x17C | `AISteeringAvoidanceState` (0x5C bytes) | steering avoidance (SPEC-084) | built with `this` |
| +0x1D8 | `int` | ticket of the "facing a wall" sight test | −1 |
| +0x1DC | vector | position when that test was issued | cleared (z, y, x) |
| +0x1E8 | two floats | direction when that test was issued, stored flat (two words only: the constructor clears +0x1EC and then +0x1E8) | cleared |
| +0x1F0 | vector | wall normal (filled by the store at 0x00507DBA) | not written |

## 4. Aiming and attack (+0x1FC … +0x387)

| Offset | Type | Purpose | Starting value |
| :--- | :--- | :--- | :--- |
| +0x1FC | smart position, 0x14 bytes | aim location (SPEC-025 B.1) | five zero words |
| +0x210 | `unsigned int` | head-tracking time | 0 |
| +0x214 | vector | head-track location | cleared |
| +0x220 | `unsigned int` | crouch time | 0 |
| +0x224 | script handle | the target being engaged (SPEC-084) | 0 |
| +0x228 | `unsigned int` | time the target was acquired | 0 |
| +0x22C, +0x238 | vectors | last target position; last target velocity | cleared |
| +0x244 | script handle | last attacker | 0, then assigned null (0x004BF5B0) |
| +0x248, +0x24C | `unsigned int` | last attack time; id of the target to engage | 0 |
| +0x250, +0x254 | script handles | target to engage; melee attack target | 0 |
| +0x258 | `int` | first animation when engaging | 1 |
| +0x25C | 0x10 bytes | attack-slot record | not written |
| +0x26C | enum | which button fires | 11 |
| +0x270 | `int` | pause between bursts | 0 |
| +0x274 | float | farthest engage distance | the bit pattern 0x5368D4A5 (the largest valid float) |
| +0x278 | `unsigned int` | time of the last shot | 0 |
| +0x27C, +0x288 | vectors | position fired at; last error vector | cleared |
| +0x294 | float | cosine of the largest aim error | 1.0 |
| +0x298, +0x29C | `int` | id of the weapon to mount; time it started | 0 |
| +0x2A0, +0x2A4, +0x2A8 | float | wanted attack distance; hits per second, moving average; last wanted hits per second | −1.0; 1.0; −1.0 |
| +0x2AC | `AICoverState` (0x4C bytes) | cover state (SPEC-025 C.0) | built with `this` |
| +0x2F8 | record | weapon pick-up: +0x00 script handle to the weapon, +0x04 time the move started, +0x08 "moving to the weapon" (byte), +0x09 "allowed to pick up" (byte) | null, 0, false, true |
| +0x304 | record of 0x18 bytes | weapon-range override; its "active" byte is at +0x318 | +0x318 false |
| +0x31C | script handle | object to destroy | 0 |
| +0x320 | float | its Y offset | not written |
| +0x324 | vector | where to fire from at that object | cleared |
| +0x330 | `unsigned int` | next strafe time | 0 |
| +0x334 | speed request, 8 bytes | strafe speed | zero request, then ring 2 at 1.0 in the body |
| +0x33C | enum | defend-position state | 0 |
| +0x340 | vector | defend position (SPEC-084) | cleared |
| +0x34C | float | defend radius (SPEC-084) | 0 |
| +0x350, +0x354 | `unsigned int` | melee attack timer; dodge melee timer | 0 |
| +0x358, +0x35C | `int`, `unsigned int` | melee animation request; id of the incoming melee attack already handled | 0 |
| +0x360 | `int` | dodge weapon time | 0 |
| +0x364 | `unsigned int` | time a taunt was asked for | not written |
| +0x368 | `int` | taunt animation request | −1 |
| +0x36C, +0x370 | `unsigned int` | when to deliver the next line; time of the last line | 0 |
| +0x374 | `int` | engage dialogue type | 0 |
| +0x378 | script handle | source of the threat | 0, then assigned null |
| +0x37C | vector | threat position | cleared |

## 5. Stimuli, scheduling and modules (+0x388 … +0x53F)

| Offset | Type | Purpose | Starting value |
| :--- | :--- | :--- | :--- |
| +0x388 | compound stimulus table (0x14 bytes; constructor 0x0050CEB0) | the stimulus tables | SPEC-088 §3 |
| +0x39C | stimulus event (0x50 bytes) | the current stimulus | the "null event" (0x0050C560 fills it) |
| +0x3EC | staggered stimulus queue (0x34 bytes; constructor 0x0050B680) | queued stimuli | SPEC-088 §4 |
| +0x420 | array with its own allocator pointer (begin, end, capacity end, allocator at +0x42C) | stimulus detectors | room for 20 pointers |
| +0x430 | float | average microseconds per update | 2000.0 |
| +0x434, +0x435 | `unsigned char` | default base priority; base priority | 0 |
| +0x438 | `int` | time of the last full update | 0 |
| +0x43C | record of 0x68 bytes | movement checks: four one-bit flags in the low bits of +0x43C, a count byte at +0x43D, a 16-bit triangle index at +0x43E, then a triangle, five vectors and a time | bits cleared, 0, 0xFFFF; the rest not written |
| +0x4A4 | `int` | next time a stumble is possible | 0 |
| +0x4A8 … +0x4D7 | record | decision-tree execution state: two small objects built by 0x00409CE0 at +0x4AC and +0x4B8, and an array (begin, end, capacity end) at +0x4C8 that the destructor frees with allocator 10 | built; the array empty |
| +0x4D8, +0x4DA | 16 bits each | the decision tree's index; its task result | 0xFFFF; 0 |
| +0x4DC | thirteen words | decision-tree registers | cleared |
| +0x510, +0x511 | bytes | idle behaviour; combat behaviour | 1; 1 |
| +0x514 | `unsigned int` | default command sequence id | 0 |
| +0x518 | action factory, 4 bytes | | built by 0x00409CE0 |
| +0x51C | attitude module, 8 bytes | | built by 0x005178A0 |
| +0x524 | `int` | last time the player was identified in the forward cone | 0 |
| +0x528 | pointer | ambient gaze module (0x1C bytes) | a new one |
| +0x52C | `int` | "get clear" timer | 0 |
| +0x530 | elapsed timer, 8 bytes | last reaction to the player's taunt | built (0x00401250) |
| +0x538 | panic vocal module, 8 bytes | | built by 0x0052C240 with 0; its +0x04 set to 1000 |

## 6. Flags (+0x540 … +0x574)

One byte each unless noted. "SPEC" marks offsets an earlier page read in another function.

| Offset | Purpose | Starting value |
| :--- | :--- | :--- |
| +0x540 | separation is disabled | false |
| +0x541 | allowed to use the mounted gun | false |
| +0x544 | path node index, an 8-bit signed field | −1 |
| +0x548 | number of times the path was adjusted for a collision (SPEC-025) | 0 |
| +0x549 | moving to a destination (SPEC-025, SPEC-084) | false |
| +0x54A | using an external path | false |
| +0x54B | teleport back to the path when stuck | false |
| +0x54C | a path is being worked out (SPEC-084) | false |
| +0x54D | move-to is a reservation | false |
| +0x54E | the move was asked for by a task (SPEC-025, SPEC-084) | false |
| +0x54F | move before the path is found | false |
| +0x550 | slow down at the end of the path | true |
| +0x551 | the path search failed (SPEC-025) | false |
| +0x552 | stuck while moving | false |
| +0x553 | first hit of the "facing a wall" test | true |
| +0x554 | facing a wall | false |
| +0x555 | the aim was asked for by a task (SPEC-025) | false |
| +0x556 | use the aim location (SPEC-025) | false |
| +0x557, +0x558 | gun-up asked for by a task; has a gun-up request from a task | false |
| +0x559, +0x55A | head-tracking asked for by a task; crouch asked for by a task | false |
| +0x55B | press reload | false |
| +0x55C | moving within the wanted range | false |
| +0x55D | firing a non-automatic weapon | false |
| +0x55E | wants to fire | false |
| +0x55F | firing is enabled (SPEC-084) | true |
| +0x560 | press fire | false |
| +0x561 | permitted to draw a weapon | true |
| +0x562 | uses attack-slot information | false |
| +0x563, +0x564 | reckless attack; stealthy reckless attack | false |
| +0x565 | first shot | not written |
| +0x566 | moving to attack range | false |
| +0x567 | use the vehicle's extents for accuracy | false |
| +0x568, +0x569, +0x56A | use the firing location for the object to destroy; has sight of it; needs sight of it to shoot | false, false, true |
| +0x56B | strafe to the left | random (SPEC-088) |
| +0x56C | dodge a melee attack | false |
| +0x56D, +0x56E | taunt requested; use the flank animation | false |
| +0x56F, +0x570, +0x571 | stimulus handled; stimulus expired; stimulus is read-only | false |
| +0x572 | a temporary high-priority request is pending | false |
| +0x573 | needs a regular full update | false |
| +0x574 | may shoot at interiors from a helicopter | false |
