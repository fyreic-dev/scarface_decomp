# SPEC-118: the band 0x004E0580 to 0x004E8880: wheeled-vehicle engine code, wheel attribute records, driving-rewards engines and two manager helpers (triage)

Written by a reading session (examiner), separate from the writing session. Outside material consulted:
the game-object layer source in the contributor's own copy (the driving-rewards object, the nest spawn
object, the wheeled-vehicle templates and the automobile object). Every statement below was read in the PC
1.00.2 game. No scratch compiles; nothing here is confirmed by a match.

## 0. Result

The class map could not attribute any of these 34 functions, and no earlier page mentions them. None of
them is in the material. The band is not game-object code: it is the engine's wheeled-vehicle layer
(locomotion, wheel controllers, wheel attribute records), the engine's driving-rewards classes, and two
helpers of engine managers. The material only calls into this code. So this page gives the triage and a
short note per function from the game alone; there are no step-by-step sections.

One finding corrects the earlier sample: 0x004E6FC0 was guessed to be a helper in the material's
driving-rewards file. It is not. That file holds only the game-object wrappers (the global update, the
player-vehicle search, the constructors, destructors, apply-changes, update and set-player-vehicle members
of the three classes); the rewards logic they forward to is engine code, and 0x004E6FC0 belongs to it.

| Address | Size | Owner (as far as the game shows) | Verdict | Note |
| :--- | ---: | :--- | :--- | :--- |
| 0x004E0580 | 1,015 | vehicle plug-in behaviour layer | N | §1 |
| 0x004E0980 | 148 | vehicle plug-in behaviour layer | N | §1 |
| 0x004E0AF0 | 191 | vehicle layer | N | §1 |
| 0x004E0CC0 | 605 | vehicle layer, shared by active-vehicle code | N | §1 |
| 0x004E1560 | 123 | wheeled locomotion | N | §2 |
| 0x004E15E0 | 164 | wheeled locomotion | N | §2 |
| 0x004E1690 | 1,009 | wheeled locomotion | N | §2 |
| 0x004E1A90 | 96 | wheeled locomotion | N | §2 |
| 0x004E1DC0 | 371 | wheeled locomotion | N | §2 |
| 0x004E2020 | 286 | wheeled locomotion | N | §2 |
| 0x004E2530 | 3,198 | wheeled locomotion | N | §2 |
| 0x004E32F0 | 109 | wheeled locomotion (one wheel's spin angle) | N | §2 |
| 0x004E3770 | 320 | wheeled locomotion | N | §2 |
| 0x004E4040 | 245 | wheel attribute record | N | §3 |
| 0x004E4370 | 201 | wheel attribute record | N | §3 |
| 0x004E4440 | 718 | wheel attribute record | N | §3 |
| 0x004E4830 | 285 | wheel attribute record (curve) | N | §3 |
| 0x004E4950 | 285 | wheel attribute record (curve) | N | §3 |
| 0x004E4C50 | 219 | wheel attribute record | N | §3 |
| 0x004E51C0 | 216 | wheel attribute record | N | §3 |
| 0x004E5380 | 78 | wheel attribute record | N | §3 |
| 0x004E56F0 | 133 | wheel attribute record | N | §3 |
| 0x004E5900 | 623 | wheel-sphere attribute record | N | §3 |
| 0x004E6690 | 228 | wheeled locomotion | N | §2 |
| 0x004E6850 | 403 | wheeled locomotion | N | §2 |
| 0x004E6E50 | 367 | driving-rewards engine | N | §4 |
| 0x004E6FC0 | 122 | driving-rewards engine | N | §4 |
| 0x004E7120 | 80 | driving-rewards engine | N | §4 |
| 0x004E7370 | 93 | driving-rewards engine | N | §4 |
| 0x004E76B0 | 629 | driving-rewards engine | N | §4 |
| 0x004E7A30 | 169 | boat driving-rewards engine | N | §4 |
| 0x004E7AE0 | 199 | car driving-rewards engine | N | §4 |
| 0x004E8740 | 74 | engine id helper used by managers and characters | N | §5 |
| 0x004E8880 | 190 | state-prop manager side table | N | §5 |

Counts: S 0, N 34, R 0.

## 1. Vehicle plug-in behaviour layer

- **0x004E0580** (1,015 bytes): called only from 0x004E0BE4, inside the matched 0x004E0BB0. Large
  `this`-relative float work on +0x0C, with six calls through a function pointer passed on the stack.
- **0x004E0980** (148 bytes): called only from 0x004E0C53, also inside 0x004E0BB0; calls 0x00420B70
  twice and once through a pointer passed on the stack.
- **0x004E0AF0** (191 bytes): called from 0x004D15DE (boat locomotion area). Makes a heap current with
  `ScopedHeap`, allocates with `OperatorNew` twice and frees with `OperatorDelete` twice.
- **0x004E0CC0** (605 bytes, callee removes 0x18 bytes): called from six places in the active-vehicle
  engine code (0x004D1D8C, 0x004D5065, 0x004D5608, 0x004D6562, 0x004D6646 and one more). Calls
  `math::Matrix::RotateVector`, `math::Vector::NormalizeSafe`, the physics helpers 0x006C6FD0,
  0x006C7010 and 0x006C75B0, and 0x004E0CA0; has a scoped heap.

## 2. Wheeled locomotion

All are called from the wheeled-locomotion members around them (0x004E1490 to 0x004E3E20); none is called
from the game-object layer.

- **0x004E1560** (123 bytes): when bit 0x02 of the byte at +0x8B is clear, it notifies the object at +0x04
  (0x004D16F0, then 0x004D08B0 with 3); when its bool argument is set, it plays the effect named
  "explosion_small" at the position at +0x214 (0x004182B0, 0x004A45A0); then works the timer record at
  +0x110 (0x004DD0A0, 0x004DE9B0 with +0x1A4, 0x004DD0B0, 0x004DD0C0).
- **0x004E15E0** (164 bytes): when bit 0x01 of the byte at +0x8A is clear, sets the vector at +0x50 to
  zero (stores x, y, z from +0x58 down) and returns. Otherwise it copies a direction into +0x50: the
  vector at +0x54 of the object at +0x04 when that object exists, its float at +0x23C is greater than 0.0
  and its float at +0x1C4 is not greater than 6.94444 (0x0073CB3C, 25 km/h in metres per second);
  otherwise its own vector at +0x1C4. It then takes off the part along the axis at +0x70 (the dot product
  summed z, then y, then x, negated, times each axis component added back) and calls
  `math::Vector::NormalizeSafe` on +0x50, dropping the result.
- **0x004E1690** (1,009 bytes), **0x004E1A90** (96 bytes), **0x004E1DC0** (371 bytes, with a scoped
  heap), **0x004E2020** (286 bytes, callee removes 0x20 bytes; also called from the wheel-object
  collision broker at 0x0042B190), **0x004E3770** (320 bytes; called from 0x004C40FE), **0x004E6690**
  (228 bytes) and **0x004E6850** (403 bytes): locomotion steps on the vehicle's state block (+0x70 to
  +0x78, +0x88 to +0x8C, +0xA0 to +0xA4); they use the timer members 0x004DD040 to 0x004DD170 and the
  physics helpers 0x006C81F0, 0x006C8270 and 0x006C83E0.
- **0x004E2530** (3,198 bytes): the large locomotion update, called once from 0x004E3E9C. Uses
  `math::Vector::MagnitudeSqr`, `math::Vector::NormalizeSafe` and `math::Matrix::RotateVector`, the
  clamp call 0x00402990, and constants from 0.001 to 3.0.
- **0x004E32F0** (109 bytes): adds +0x60 times the elapsed time (the float at +0x0C of its argument) to
  the angle at +0x5C; when the result is greater than 2π (0x0073CB44) it takes 2π off, and when it is
  below −2π (0x0073CB90) it adds 2π; finally, when the absolute value is still greater than 2π, it sets
  the angle to 0. The absolute value is taken by clearing the sign bit of a copy.

## 3. Wheel attribute records

The same kind of engine attribute record as SPEC-115 §8, for the wheeled-vehicle templates. The material's
templates call their "update dependents" and "initialise" members but do not define them.

- **0x004E4370** (201 bytes) and **0x004E4440** (718 bytes): "update dependents" style conversions:
  degrees to radians (0.0174533 at 0x0072F3C8) and km/h to metres per second (0.277778 at 0x0073CB9C).
- **0x004E4830** and **0x004E4950** (285 bytes each, callee removes 0x14 bytes): curve evaluations on two
  stored ranges; 0x004E4950 has ten callers.
- **0x004E4040** (245 bytes, callee removes 0xC bytes; constants 250.0 at 0x0073CBA4 and 5.0 at
  0x00764544), **0x004E4C50** (219 bytes, removes 0x10; 0.01 and 0.277778), **0x004E51C0** (216 bytes,
  removes 0x18), **0x004E5380** (78 bytes) and **0x004E56F0** (133 bytes, removes 0xC): small members of
  the same records, called from wheel-control code.
- **0x004E5900** (623 bytes, callee removes 8 bytes): the initialise member of the wheel-sphere attribute
  record. Its one caller, 0x0062F7DA, is inside 0x0062F7C0, the art template's attribute set-up, whose
  material counterpart calls the wheel-sphere record's initialise with the art-model attributes and the
  physics properties. It names each wheel with the format "w%d" (0x0073CBAC), looks the joint up,
  stores one float per wheel, and when their sum is greater than 0.0 multiplies each by one over the sum
  (the loop is unrolled four at a time by the compiler).

## 4. Driving-rewards engines

The engine-side rewards classes that the material's `DrivingRewardsObject`, `BoatDrivingRewardsObject`
and `CarDrivingRewardsObject` hold as members and forward to.

- **0x004E6E50** (367 bytes, callee removes 0xC): a shared reward step with four callers (0x004E744F,
  0x004E74E8, 0x004E7558, 0x004E7ACF); calls 0x004E6D20 and an import through 0x0072F20C.
- **0x004E7A30** (169 bytes, removes 0xC): the boat engine's wipe-out test; called from 0x004E7BE7 inside
  0x004E7BB0; ends with a call of 0x004E6E50 on +0x0C.
- **0x004E7AE0** (199 bytes, removes 0xC): the car engine's matching test, with the threshold −0.001
  (0x0072F54C); both its exits are tail jumps to 0x004E6E50.
- **0x004E6FC0** (122 bytes): direction between two vehicles (positions at +0x64 and +0x1B8 of its
  arguments), normalised; called from 0x004E70AC and 0x004E7252.
- **0x004E7120** (80 bytes, no direct callers), **0x004E7370** (93 bytes) and **0x004E76B0** (629
  bytes): further members of the same engines.

## 5. Manager helpers

- **0x004E8740** (74 bytes): when the word at +0x1C is not 0, returns false. Otherwise it advances the
  16-bit counter at 0x007C7AA8, clears the upper half, sets the upper 16 bits to 0xABAB, stores the
  result at +0x1C, through its pointer argument and back into 0x007C7AA8, calls virtual slot +0xF8 of the player character (the
  pointer at 0x00825A78) with (1, 8), and returns true. Eleven callers in engine managers and character
  code (0x0043EB63, 0x004EA206, 0x004F020D, 0x004F70C0, 0x0056FF7E, 0x00583746 and others).
- **0x004E8880** (190 bytes, callee removes 8 bytes): looks through 25 records of 0x1C bytes starting at
  +0xC8 (position at +0x00, a second vector at +0x0C, a "used" byte at +0x18) for the first that is
  unused, or whose position is more than 250 units from the position at +0xA4 (squared distance, summed
  z, then y, then x, against 62500.0 at 0x0073BA7C). It marks that record used and copies the two vector
  arguments into it; when none of the 25 qualifies it stores nothing. Called from the state-prop manager side (0x004B375B).

## 6. What to check first when building

- None of these belongs in the game-object source files. They are engine code and have to be matched from
  the disassembly alone, or from another source if one turns up for the engine's vehicle layer.
- The material's driving-rewards, nest-spawn and wheeled-template files were read to make sure; their
  functions are elsewhere and mostly matched already.
