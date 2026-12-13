# LAYOUT: `GenericVehicleCamera`

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer, and checked against the PC 1.00.2 game. No code. Names are ones the
repository already has, run-time type names stored in the game, or plain descriptions with an offset.

## 1. Where the member table is

The class's own members (+0xAC … +0x1A0), its base, its virtual table (0x0074726C, 45 slots) and the
conventions for finding the followed object are already written down in
[SPEC-025, Part E, section E.0](SPEC-025-game-objects-round-4.md). That table is complete; this page does not
repeat it. Total size: the last member, the static camera's target vector, starts at +0x194 and is 12 bytes, so
the object ends at +0x1A0.

Virtual slots the class's own code calls on itself (all inherited from `CameraObject`, SPEC-021):

| Slot | Table offset | What it does | Argument |
| :--- | :--- | :--- | :--- |
| 29 | +0x74 | set the camera's position | address of a vector |
| 30 | +0x78 | set the camera's direction (also aims the engine's camera) | address of a vector |
| 31 | +0x7C | set the camera's roll | one float, radians |

The base class member at +0x84 is the pointer to the engine's camera object. The update calls that object's
virtual slot 7 (+0x1C) with a field of view in radians and an aspect ratio, and reads the aspect ratio straight
from that object's +0x14.

## 2. Records the update reads that are not part of the camera

Every offset below is read by 0x005670B0 and was checked there.

For the two property classes, the repository already lists the text names the game registers for each field,
in `reports/script_fields_xb.json` (read from the Xbox build's own field registrations). The float offsets
there are the same as the ones found here in the PC game, so the writing session can take member names from
that file; the tables below say what each field is used for.

### 2.1 `VehicleCameraProperties` (per camera position)

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x20 | float | scale applied to the category's base camera distance |
| +0x24 | float | scale applied to the category's base Y offset |
| +0x28 | float | scale applied to the field of view |
| +0x2C | float | degrees added to the category's base pitch |
| +0x30 | float | pivot shift (−1 rear bumper, 0 centre, +1 front bumper) |
| +0x34 | float | roll factor |
| +0x3C | script-object pointer | the category properties (SPEC-025 E.0) |

### 2.2 `VehicleCameraCategoryProperties` (per vehicle category)

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x20 | float | time to smooth the horizontal angle, free driving |
| +0x24 | float | time to smooth the horizontal angle, target locked |
| +0x28, +0x2C | float | speed fraction where the slide effect starts; where it is at full strength |
| +0x30 | float | how far the camera turns toward the direction of travel in a slide |
| +0x34, +0x38 | float | field of view, degrees, at rest (text in the game: `FOVmin`) and at top speed |
| +0x3C | float | exponent of the field-of-view curve (`FOVCurveShape`) |
| +0x40 | float | zoom factor reached at the widest field of view |
| +0x44, +0x48, +0x4C | float | hard acceleration: zoom factor, zoom time, recovery time |
| +0x50 | float | how long the hard-acceleration zoom may last |
| +0x54 | float | top speed (km/h) at which hard acceleration may start the zoom |
| +0x58, +0x5C, +0x60 | float | hard braking: zoom factor, zoom time, recovery time |
| +0x64, +0x68 | float | lowest and highest vertical angle, degrees |
| +0x6C, +0x70, +0x74 | float | degrees of pitch added on hard acceleration, on hard braking, on a gear change |
| +0x78, +0x7C | float | degrees of pitch added while rising in a jump, while falling |
| +0x80, +0x84 | float | time to blend the vertical angle normally; while falling |
| +0x88, +0x8C | float | sideways offset per unit; its cap (`maxLateralOffsetFactor`) |
| +0x90 | float | base camera distance (`BaseCameraDistance`) |
| +0x94 | float | base Y offset (`BaseYOffset`) |
| +0x98 | float | base pitch, degrees (`BasePitch`) |

### 2.3 The followed vehicle and its engine

| Where | Offset | Purpose |
| :--- | :--- | :--- |
| the vehicle (`GameObject` part) | +0x44, +0x54, +0x64 | the up row, the direction row and the position of its transform |
| the active vehicle (from 0x00636650) | +0x48 | the embedded vehicle engine |
| the vehicle engine | +0x100, bit 0 | it is touching another object |
| the vehicle engine | +0x1AC | thrust factor, −1 full reverse to +1 full throttle |
| the vehicle engine | +0x1B8 | the motion-state record (below) |
| the vehicle engine | +0x52C | one byte: it is in water |
| the active vehicle, wheeled | +0x67C | the embedded wheeled engine: +0x10 wanted brake factor, +0x14 one byte "handbrake on", +0x60 bit 5 (mask 0x20) "some wheel touches the ground" |
| the active vehicle, boat | +0x678 | the boat engine's intention record (the engine itself is embedded at +0x660 and the record is its +0x18): +0x04 wanted thrust factor |
| the active vehicle, aeroplane | +0x678 | the embedded aeroplane engine: +0x10 air-brake factor |

The motion-state record: +0x00 velocity of the centre of mass (vector; +0x04 is its y), +0x0C speed,
+0x18 speed along the vehicle's own forward axis, +0x8C turn rate about the vertical axis, +0x98 the horizontal
angle between heading and travel (radians, signed).

The engine's physics attributes come from 0x004D0920 (on the vehicle engine); +0x04 of the result is the top
speed in km/h. The wheeled engine's attributes come from 0x004C6B90; +0x04 of that result starts a gear record
of 0x3C bytes whose default constructor is 0x004E3FE0. In the gear record, +0x0C, +0x10, +0x14 and +0x18 are
the speeds in km/h at which gears one to four are left.

## 3. Statics that belong to the update

All are plain data with a starting value in the image; none has a guard bit.

| Address | Type | Starting value | Purpose |
| :--- | :--- | :--- | :--- |
| 0x007CE804 | float | 2.5 | extra distance scale with a locked target at right angles |
| 0x007CE800 | float | −5.0 | extra pitch, degrees, with a locked target behind |
| 0x0082529C | float | 0 | hard-acceleration timer |
| 0x00825298 | float | 0 | speed (km/h) on the previous update |
| 0x00825294 | float | 0 | gear-change timer |
| 0x007CE7F8 | float | 0.1 | largest vertical offset of the gear-change effect |
| 0x007CE7FC | float | 0.25 | gear-change time before recovery |
| 0x00825290 | float | 0 | vertical offset of the gear-change effect (written, never read here) |
| 0x007CE7F4 | float | 14.0 | speed (km/h) where the sideways offset starts |
| 0x0082528C | float | 0 | previous sideways offset |
| 0x00825288 | float | 0 | speed variable of the zoom blend |

Read downward from 0x0082529C, the zero-initialised ones lie in the order in which the update first mentions
them. The ones with non-zero values lie downward from 0x007CE804 in the same way, with one exception: the
0.25 (time before recovery) is above the 0.1 (largest offset), so in the game's build the 0.25 static comes
first of those two.
