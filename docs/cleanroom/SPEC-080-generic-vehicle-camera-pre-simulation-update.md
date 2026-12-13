# SPEC-080: `GenericVehicleCamera`, the pre-simulation update (0x005670B0)

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step below was then read again in the PC 1.00.2 game at
0x005670B0 (6,114 bytes, virtual slot 8, one argument, the callee removes it) and says what the game does.
Where the game and the material differ, the page says so and the game wins. No code was compiled for this
page; nothing here is confirmed by a match.

Members are named as in [SPEC-025 Part E, E.0](SPEC-025-game-objects-round-4.md); property, engine and static
offsets as in [LAYOUT-GenericVehicleCamera](LAYOUT-GenericVehicleCamera.md). "Step" means the seconds of this
update, the float at +0x0C of the record the argument points to. The function has no exception frame, reserves
0x13C bytes and saves four registers; two of them are saved only after section 2, which is ordinary for this
compiler.

## 0. Helpers, and which are called and which are expanded in place

Camera helpers, all free functions that the caller cleans up after:

| Address | Arguments, in source order | Result |
| :--- | :--- | :--- |
| 0x00561FF0 | address of a vector | its horizontal polar angle |
| 0x00562040 | address of a vector | its vertical polar angle |
| 0x00562110 | current value, wanted value, time constant, step | one step of an exponential filter |
| 0x00561850 | angle, lower bound | the angle wrapped into one turn starting at the bound |
| 0x0055DB80 | angle | the same with the bound −π; this is the out-of-line copy of a one-argument inline wrapper |
| 0x00561EB0 | blend, first angle, second angle, a fourth float | interpolation between two angles the short way round |
| 0x00566980 | address of the previous value, address of the wanted value, address of a speed variable, blend time, step | critically damped blend; returns the new value and updates the speed variable |
| 0x00561900 | address of a record of three floats (radius, horizontal angle, vertical angle), address of a vector to fill | polar to Cartesian |
| 0x00566DD0 | address of the result vector, address of the first vector, address of the second vector, weight | blend of two vectors |
| 0x00561BD0 | address of a vector | lifts the position above the water if needed |

The one-argument wrap is written the same way everywhere in the source. The compiler calls the out-of-line copy
0x0055DB80 in two places (sections 7.1 and 8) and expands the wrapper, pushing −π itself and calling
0x00561850, in three (sections 11, 14 and 16). That choice is the compiler's.

Members of the camera: 0x00566AD0 reads the controller into the inputs record; 0x00566D40 selects the next
camera; 0x00566A40 fetches the tunable data; 0x00566C30 (wanted angle, smoothing time, step) blends the
horizontal angle and returns it; 0x00566FF0 applies the right stick (SPEC-025 E.6).

Small maths helpers this function **calls** (they are not expanded here): clamp 0x00402990, minimum 0x004029D0,
maximum 0x004029F0. Each takes addresses of floats, so every constant bound is first stored in a stack
temporary. Nearly-equal 0x00402A40 takes (a, b, tolerance) by value and is true when the absolute difference is
less than or equal to the tolerance. Vector helpers called: scalar times vector 0x00402A70 (result address,
float, vector address); vector plus vector 0x004018E0 and vector minus vector 0x004012A0 (members; result
address, right-hand address); add-in-place 0x00401910 (member; right-hand address); cross product 0x00401840
(member of the result; two addresses); vector divided by float 0x004496F0 (result address, vector address,
float); normalise 0x00660640; `math::Vector::NormalizeSafe` 0x006605D0, which returns the old length.

Small helpers that **are** expanded in place, with their shapes:

- **Absolute value** is always done on a copy in a stack temporary by clearing the top bit, then the temporary
  is loaded. The source value is not changed.
- **Minimum** (one use, section 10): the first value is tested "less than" the second; when it is, the first
  is the result, otherwise the second.
- **Maximum** (one use, section 16): the first value is tested "less than" the second; when it is, the second
  is the result, otherwise the first.
- **Linear interpolation** (fraction, from, to) is computed as (to minus from) times fraction, plus from.
- **Nearly-equal against zero** (one use, section 5): the subtraction of zero is folded away; what remains is
  the absolute value of the number compared with 0.00001 (0x00747260), "less than or equal" meaning equal.
- **Metres per second to km/h** multiplies by 3.6 (0x00737464). **Degrees to radians** multiplies by
  0.0174533 (0x0072F3C8).
- **Vector length** is the square root of the sum of the three squares.
- **Sine and cosine together** (one use, section 13.1) is the inline that takes two addresses and uses the
  single `fsincos` instruction; the two addresses are stored in stack slots first and read back.

## 1. Find the vehicle

1. The followed object is found from the snap id (+0x104) with the find template expanded in place:
   0x00443A30 with the id and a second argument 0, then a dynamic cast from `ScriptObject` to `GameObject`.
   When nothing is found the function returns.
2. The same pointer is used as the vehicle without any further cast or test.
3. 0x00636650 is called on it to get the active vehicle. When that is null the function returns. Both early
   returns share the function's single exit.
4. The engine pointer is the active vehicle plus 0x48, stored without a test.
5. The vehicle's position (+0x64) and direction (+0x54) are copied to two local vectors, position first. The
   game also keeps the address of the vehicle's direction row for section 13.6.
6. The heading is 0x00561FF0 of the direction copy and the pitch is 0x00562040 of the same copy, in that order.

## 2. Change of heading and the slow pitch

Two local floats, change of heading and change of pitch, are declared without a value.

- When the reset flag (+0x164) is set: both changes become 0, and the slow pitch (+0xFC) is set to the pitch.
- Otherwise: the change of heading is the heading minus the last heading (+0xF8). A new slow pitch is
  0x00562110 of (slow pitch, pitch, 1.0, step). The change of pitch is the new value minus the old slow
  pitch, and then the slow pitch member takes the new value.

After either arm the last heading (+0xF8) is set to the heading.

## 3. The static camera

This block runs when the static-camera flag (+0x17C) is set, the snap id is not 0, and the vehicle's engine,
fetched with the non-inline getter 0x00636740 on the vehicle, is not null. The tests are made in that order.
(The material also tests the vehicle pointer; it is known non-null, so the game has no such test.)

Locals of the block, in the order the source declares them: a vector of three zeros that is never used (the
game has no trace of it), a vector (0, 0, 1.0), a camera-position vector, a target-position vector and a 4×4
matrix.

1. 0x004D0C70 is called on that engine with (static locator (+0x180), address of the static offset (+0x184),
   address of the (0, 0, 1.0) vector, address of the matrix).
2. The camera position local takes the matrix's fourth row. Slot 29 (set position) is called with its
   address, and then the last position (+0x134) is set from it.
3. When the static-target flag (+0x190) is set:
   1. 0x004D0C70 is called again, with the static target (+0x194) in place of the offset.
   2. The saved target (+0x14C) is set from the matrix's fourth row. The game copies straight from the matrix;
      the target-position local needs no storage.
   3. The camera position local becomes the fourth row minus itself, component by component, and is
      normalised with 0x00660640.
   4. Slot 30 (set direction) is called with its address, and the last direction (+0x140) is set from it.
4. Otherwise:
   1. Slot 30 is called with the address of the matrix's third row, and the last direction is set from that
      row.
   2. The saved target becomes the last position plus 10.0 times the last direction. The game does this with
      two calls: scalar times vector (0x00402A70 with 10.0 and the address of the last-direction member), then
      vector plus vector (0x004018E0 on the last-position member). The scalar is the left operand of the
      multiplication and the position is the left operand of the addition.
5. In both arms the last roll (+0x158) is set to 0 and the function returns. Each arm has its own copy of the
   exit code.

## 4. Target, weapon, inputs, camera switch

1. The targeting object comes from 0x006112E0 (no arguments). A local flag, **locked**, is the result of
   0x00610E00 on it.
2. When locked: the target is 0x005724F0 on the targeting object. Only when it differs from the stored target
   (+0x16C) does the game dynamic-cast it from `GameSimObject` to `HelicopterObject`, set the helicopter flag
   (+0x169) to whether the cast succeeded, and then store the target. When not locked: the stored target is
   set to null and then the helicopter flag to false.
3. A local flag, **has weapon**, is whether 0x00575CE0 on the main character (the pointer at 0x00825A78)
   returns non-null.
4. 0x00566AD0 is called on the camera.
5. When the forward input (+0xB4) is held, the step is added to the forward hold time (+0x160); otherwise the
   hold time is set to 0.
6. When there is no weapon, the switch input (+0xB7) is held and the last switch state (+0x166) is false, in
   that order, 0x00566D40 is called. Then the last switch state takes the switch input.
7. A local record of two pointers receives the tunable data: 0x00566A40 with (vehicle, address of the
   record). When it returns false the function returns.

From here on, "camera properties" is the record's first pointer and "category" its second.

## 5. Speed, acceleration, gear data

1. The motion state is the engine plus 0x1B8, held as a reference.
2. The blend weight 0.2 is a constant static inside the function; the game pushes the value directly. A local
   vector, the new smoothed velocity, is 0x00566DD0 of (smoothed
   velocity member (+0x10C), the motion state's velocity, 0.2).
3. Unless the step is nearly equal to zero (expanded, section 0), the smoothed acceleration (+0x118) becomes
   (new smoothed velocity minus smoothed velocity member) divided by the step. The subtraction is expanded
   into a temporary vector; the division is the call 0x004496F0.
4. The smoothed velocity member takes the new value.
5. The velocity heading is 0x00561FF0 of the smoothed velocity member.
6. The speed in km/h is the length of the smoothed velocity member (expanded) times 3.6.
7. The top speed is +0x04 of the result of 0x004D0920 on the engine.
8. A local flag, **turning**, is whether the absolute value of the motion state's +0x8C is greater than 0.01
   (0x0072FA30). The game sets the flag to 1 and then clears it when the test fails.
9. In this order the game then sets a **braking** flag to false, a wheeled-engine pointer to null, and
   default-constructs a local gear record with 0x004E3FE0.
10. When the vehicle type (+0x108) is 2:
    1. The wheeled engine is the result of 0x00636650 on the vehicle, plus 0x67C. No null test.
    2. The gear record is copied (0x3C bytes) from +0x04 of the result of 0x004C6B90 on the wheeled engine.
    3. A local flag, **airborne**, is true when all three hold, tested in this order: bit 5 of the wheeled
       engine's +0x60 is clear; bit 0 of the engine's +0x100 is clear; the byte at the engine's +0x52C is 0.
11. For any other type, airborne is false. The material also sets a reverse top speed in every arm (from the
    gear record, or 50.0) and copies the handbrake byte to a local; neither is used afterwards and the game
    has no code for them.

## 6. Wanted settings and the backing-up flag

1. Five local floats, in this order: wanted pitch is the category's +0x98 plus the camera properties' +0x2C;
   wanted distance is the category's +0x90 times the camera properties' +0x20; wanted Y offset is the
   category's +0x94 times the camera properties' +0x24; wanted pivot shift is the camera properties' +0x30;
   wanted roll factor is the camera properties' +0x34.
2. The forward speed in km/h is the motion state's +0x18 times 3.6.
3. When the reverse input (+0xB5) is held and the forward speed is less than −0.5 (0x0073C388), the
   backing-up flag (+0x168) is set. Otherwise, when the reverse input is not held and the forward speed is
   greater than or equal to 0, the flag is cleared. In every other case it keeps its value.

## 7. Cutting on reset or on the look-back button

A local flag, **cut**, starts false.

1. When the reset flag is set: the last horizontal angle (+0xE8) becomes 0x0055DB80 of (heading plus π) when
   the look-back input (+0xB6) is held, and the heading itself when it is not. Cut becomes true.
2. Otherwise, when look-back is held and the last look-back state (+0x165) is false: the same wrapped
   (heading plus π) is stored and cut becomes true. The game shares the code of this arm with the first half
   of step 1.
3. Otherwise, when look-back is not held and the last state is true:
   - With a locked target: a local vector is the target's position minus the vehicle position. The target is
     fetched again with 0x005724F0 and its position is at +0x64. The subtraction is expanded, component by
     component. When the dot product of that vector with the vehicle direction copy is greater than 0, cut
     becomes true.
   - With no locked target, cut becomes true.
   - When cut is now true, the last horizontal angle is set to the heading.
4. After all of this the last look-back state takes the look-back input.

π is the float at 0x00747254.

## 8. Keeping a locked target in view

This block runs when locked is true and the helicopter flag is false.

Two statics that are not constant: 2.5 at 0x007CE804 and −5.0 at 0x007CE800.

1. A reference to the target's position (0x005724F0 again, plus 0x64) and a reference to the vehicle's
   position (the vehicle plus 0x64, read from the object, not from the local copy).
2. A local vector is the first minus the second, by the call 0x004012A0.
3. The relative heading is 0x00561FF0 of that vector minus the last horizontal angle, then wrapped with
   0x0055DB80.
4. Its cosine is taken. A distance increase is 1.0 minus the cosine. A pitch increase is the maximum of the
   negated cosine and 0, by the call 0x004029F0 on two temporaries (the negated cosine first, the zero
   second).
5. The wanted distance is multiplied by the interpolation (distance increase, 1.0, the 2.5 static), which the
   game computes as (static minus 1.0) times the increase, plus 1.0. The game finishes this before it calls
   the maximum.
6. The wanted pitch has (pitch increase times the −5.0 static) added to it.

## 9. Smoothing the settings

The smoothing time is 0.2.

- When cut is true, the current pitch (+0xC8) and current distance (+0xCC) take the wanted values, pitch
  first.
- Otherwise each of the two becomes 0x00562110 of (itself, wanted value, 0.2, step), pitch first.
- Then, always, the same filter is applied to the current Y offset (+0xD0), pivot shift (+0xD4) and roll
  factor (+0xD8), in that order.

A local float, the **default pitch**, is the current pitch in radians. When cut is true the last vertical
angle (+0xEC) takes the default pitch and both angular speeds (+0xF0, +0xF4) are set to 0.

**Aim hold.** The aim-hold flag (+0x167) is cleared when all of these hold, tested in this order: look-back is
not held; the forward input is held; the forward hold time (+0x160) is greater than or equal to a threshold;
the forward speed is greater than the follow minimum speed (+0xC0). The threshold is the follow-forward button
time (+0xBC) when there is a weapon and 1.0 when there is none. The game loads the threshold through a
two-way choice and then makes one comparison against the hold time.

**The game differs from the material here.** In the material the hold-time test is skipped altogether when
there is no weapon. In the game the test is always made, against 1.0 in that case.

## 10. Field of view

1. When the category's curve exponent (+0x3C) is less than or equal to 0, the game writes 1.0 into it (into
   the properties object itself).
2. A speed ratio is the speed in km/h divided by the top speed. The same local is then replaced by the
   minimum of itself and 1.0 (expanded; shape in section 0). The game keeps the unclamped quotient as well and
   reuses it in section 11.
3. The curve value is the ratio raised to the exponent (the compiler's power intrinsic, 0x00702A26, with the
   ratio loaded first and the exponent second).
4. A local **new field of view** is the interpolation (curve, category +0x34, category +0x38). It is used
   again in section 13.5.
5. The net field of view is that times the camera properties' +0x28.
6. When the reset flag is set, the smoothed field of view (+0x100) takes the net value. Otherwise it becomes
   0x00562110 of (itself, net, 0.2, step).
7. The engine camera's slot 7 is called with (smoothed field of view in radians, the engine camera's own
   +0x14).

## 11. The heading the camera would like

1. A local, the **wanted heading**, starts as the heading. When look-back is held it becomes the wrap of
   (itself plus π); here the wrapper is expanded, so the game calls 0x00561850 with −π as second argument.
2. When the backing-up flag is false and look-back is not held, tested in that order:
   1. A speed fraction starts at 0. A range is the category's +0x2C minus +0x28. When the range is greater
      than 0, the fraction becomes (speed over top speed, minus +0x28) divided by the range. The quotient
      "speed over top speed" is the unclamped one kept from section 10.
   2. The fraction is clamped to 0 … 1.0 by the call 0x00402990.
   3. A blend is the category's +0x30 times the fraction.
   4. The wanted heading becomes 0x00561EB0 of (blend, wanted heading, velocity heading, 0).

## 12. With a locked target

Three locals are set first: the **zoom factor** 1.0, the **zoom time** 0.25, the **sideways factor** 0.

This section runs when locked is true and look-back is not held; otherwise section 13 runs.

1. A local vector is the stored target's (+0x16C) position minus the vehicle position copy, expanded.
2. When the forward speed is greater than or equal to the lock forward speed (+0xB8), the horizontal angle
   (+0xE0) is 0x00561FF0 of the vehicle direction copy; otherwise of the target vector. The game chooses the
   address and makes one call.
3. The vertical angle (+0xE4) is set to the default pitch. When the helicopter flag is set, it is set again
   to the interpolation (0.5, default pitch, 0x00562040 of the target vector).
4. When the reset flag is set, both angular speeds are set to 0.
5. Otherwise the horizontal angle becomes 0x00566C30 of (itself, category +0x24, step), and then the vertical
   angle becomes 0x00566980 of (address of the last vertical angle, address of the vertical angle, address of
   the vertical speed (+0xF4), category +0x80, step). The game shares this last call with the one that ends
   section 13.8.

Control then goes to section 14.

## 13. Without a locked target

1. The horizontal angle becomes the change of heading plus the last horizontal angle. The vertical angle
   becomes the last vertical angle plus the change of pitch times the cosine of (horizontal angle minus
   heading).

### 13.1 With a weapon: an elliptical path

When has-weapon is true: the difference (horizontal angle minus heading) is a local; two uninitialised floats
x and y receive its cosine and sine through the two-address sine-and-cosine inline (sine's address first, then
cosine's). y is multiplied by 0.5 (0x007644EC). The zoom factor becomes the square root of (x times x plus y
times y).

### 13.2 The right stick

0x00566FF0 is called with (address of the horizontal angle, address of the vertical angle, step). When it
returns true the aim-hold flag is set and control goes to section 14.

### 13.3 Basic aim

When the aim-hold flag is false:

1. The horizontal angle is set to the wanted heading. The vertical angle is set to the default pitch plus the
   slow pitch times the cosine of (wanted heading minus heading).
2. When the reset flag is set or the fake-stick flag (+0x170) is set, in that order, both angular speeds are
   set to 0.
3. Otherwise the horizontal angle becomes 0x00566C30 of (itself, category +0x20, step), and then the vertical
   angle becomes 0x00566980 of (address of the last vertical angle, address of the vertical angle, address of
   the vertical speed, category +0x80, step).

When has-weapon is true, control now goes to section 14. The rest of section 13 runs only without a weapon,
whether or not aim hold was set.

### 13.4 Pitch while in the air

Two locals: a **pitch offset** in degrees, 0, and a **pitch blend time**, the category's +0x80.

When airborne is true:

- When the motion state's velocity y (+0x04) is greater than 0.1 (0x00730C8C), the category's +0x78 is added
  to the pitch offset.
- Otherwise, when it is less than −0.1 (0x0073AE8C), the category's +0x7C is added to the pitch offset and
  the pitch blend time is set to the category's +0x84.

Because the pitch offset is known to be 0 here, the game stores the property value directly in both cases.
Control then goes to section 13.6.

### 13.5 Braking, acceleration and zoom on the ground

When airborne is false. A static float, the hard-acceleration timer, is at 0x0082529C.

1. The braking flag is worked out by vehicle type.
   - Type 1 (boat): the boat engine's intention record is the result of 0x00636650 on the vehicle, plus
     0x678 (the engine is at +0x660 and the record at its +0x18; SPEC-083). Braking is true when its +0x04 is less than −0.5 and the forward speed is greater than 0.
   - Type 2 (wheeled): braking is true when the wheeled engine's +0x10 is greater than 0.5, or when turning
     is false and the byte at its +0x14 is non-zero.
   - Type 3 (aeroplane): the aeroplane engine is the result of 0x00636650 on the vehicle, plus 0x678. Braking
     is true when its +0x10 is greater than 0.5.
   - Any other type leaves braking false.
2. When braking is true and the motion state's speed (+0x0C) is greater than 0.1: the zoom factor is set to
   the category's +0x58 and the category's +0x70 is added to the pitch offset (again stored directly).
3. The thrust factor is the engine's +0x1AC. When it is greater than 0.9 (0x0075F8FC):
   - the effect applies when the timer is greater than 0 and less than the category's +0x50, or when the
     timer is exactly 0 and the speed in km/h is less than the category's +0x54;
   - when it applies, the game adds the category's +0x6C to the pitch offset, sets the zoom factor to the
     category's +0x44 and adds the step to the timer, storing in that order.

   When the thrust factor is not greater than 0.9, the timer is set to 0.
4. The zoom time. When the zoom factor equals the category's +0x58, it is the category's +0x5C. Otherwise,
   when the zoom factor equals the category's +0x44, it is the category's +0x48. Otherwise, when the last
   zoom factor (+0x15C) is greater than or equal to 1.0, it is the category's +0x4C; else the category's
   +0x60. The two equality tests load the property first and the zoom factor second.
5. A field-of-view ratio starts at 0. A range is the category's +0x38 minus +0x34. When the range is greater
   than 0, the ratio becomes (new field of view from section 10, minus +0x34) divided by the range.
6. The zoom factor is multiplied by the interpolation (ratio, 1.0, category +0x40).

### 13.6 Gear changes and the vertical angle

A static float, the previous speed, is at 0x00825298. A local flag, **gear went up**, starts false.

1. Only when the vehicle type is 2: the flag becomes true when both of the following hold.
   - For at least one of the four gear speeds of the local gear record (+0x0C, +0x10, +0x14, +0x18, tried in
     that order), the previous speed is less than it and the speed in km/h is greater than it.
   - The zoom factor is less than 1.05 (0x00747324), turning is false, the absolute value of the motion
     state's +0x98 is less than 0.05 (0x0073C524), and braking is false, tested in that order.
2. The previous-speed static takes the speed in km/h.
3. Four more statics: a timer at 0x00825294 (0), a largest offset at 0x007CE7F8 (0.1), a time before recovery
   at 0x007CE7FC (0.25) and a vertical offset at 0x00825290 (0). The previous-speed static and the flag come before them.
   The addresses say that in the game's build the time before recovery is declared before the largest offset
   (see the LAYOUT page, section 3); the material has those two the other way round.
   - **First case:** gear went up, or the timer is greater than 0 and less than the time before recovery.
     The category's +0x74 is added to the pitch offset; the step is added to the timer; the vertical offset
     becomes the largest offset divided by the time before recovery, times the timer.
   - **Second case:** otherwise, when the timer is greater than 0 and less than twice the time before
     recovery (the game doubles it by adding it to itself). The step is added to the timer; the vertical
     offset becomes (time before recovery minus timer) divided by the time before recovery, times the largest
     offset.
   - **Otherwise** the timer is set to 0 and the vertical offset is left alone.

   The game multiplies and divides in exactly the orders given. Both cases store the vertical offset through
   one shared instruction.
4. A local vector takes the vehicle's direction row (read from the object again) and is passed to
   `math::Vector::NormalizeSafe`; the returned length is discarded.
5. The vertical angle becomes 0x00562040 of that vector plus (current pitch plus pitch offset) in radians.
   The game works out the radians and stores them before the call.

### 13.7 Sideways offset in a turn

A static float at 0x007CE7F4 holds 14.0. When the speed in km/h is greater than it, and the absolute value of
the motion state's +0x98 is less than 1.05:

1. The sideways factor becomes (1.0 minus the cosine of the motion state's +0x98) times (speed minus the
   static) times the category's +0x88.
2. When it is greater than the category's +0x8C, it is set to that value.
3. When the motion state's +0x98 is greater than 0, it is multiplied by −1.0 (a multiplication by the
   constant at 0x007495E8, not a negation).

A static float, the previous sideways factor, is at 0x0082528C. The sideways factor becomes 0x00562110 of
(that static, sideways factor, 0.32, step), and the static takes the result.

### 13.8 Blend the vertical angle

When the reset flag is set, the vertical speed (+0xF4) is set to 0. Otherwise the vertical angle becomes
0x00566980 of (address of the last vertical angle, address of the vertical angle, address of the vertical
speed, pitch blend time, step).

## 14. Limits on the angles and the new direction

1. The horizontal angle becomes its own wrap (expanded: 0x00561850 with −π).
2. The vertical angle is clamped, by the call 0x00402990, between the category's +0x64 and +0x68, each
   converted to radians. The game converts the upper bound first.
3. The last horizontal angle takes the horizontal angle and the last vertical angle takes the vertical angle.
4. A local vector, the **new direction**, is filled by 0x00561900 from a record of (1.0, horizontal angle,
   vertical angle).
5. A local vector, the **camera's right**, is the cross product of the up vector (0, 1.0, 0) with the new
   direction, expanded in place with the up vector as a constant. The game keeps the multiplications by 0:
   x is direction z minus (direction y times 0); y is (direction x times 0) minus (direction z times 0);
   z is (direction y times 0) minus direction x. It is then passed to `math::Vector::NormalizeSafe`.

## 15. Zoom, pivot and aim point

1. A static float, the zoom's speed variable, is at 0x00825288. The zoom factor becomes 0x00566980 of
   (address of the last zoom factor (+0x15C), address of the zoom factor local, address of the static, zoom
   time, step). The last zoom factor takes the result.
2. A local camera distance is the current distance (+0xCC) times the zoom factor.
3. A local pivot offset is ((current pivot shift plus 1.0) times the front distance (+0x12C), plus (current
   pivot shift minus 1.0) times the rear distance (+0x130)), times 0.5.

## 16. Scaling the pivot offset by the view angle

1. An angle difference is the absolute value of the wrap (expanded) of (horizontal angle minus heading). Here
   the absolute value is done by masking a general register and storing it back.
2. A scale is the maximum (expanded; shape in section 0) of (1.0 minus the difference times 0.63662, the
   constant at 0x00747320) and 0. The division by half of π in the source is that multiplication.
3. The scale becomes ((−2.0 times scale) plus 3.0) times scale times scale.
4. The pivot offset is multiplied by the scale.

## 17. Aim point and new position

1. A local vector, the **aim point**, is a copy of the vehicle's position (read from the object).
2. To it is added the centre height (+0x128) times the vehicle's up row (+0x44), and then the pivot offset
   times the vehicle's direction row (+0x54). Both additions are expanded.
3. The current Y offset (+0xD0) is added to its y. The saved target (+0x14C) takes the aim point.
4. The camera distance has (pivot offset plus rear distance) added. The game adds the pivot offset first and
   the rear distance second.
5. A local vector, the **new position**, is the aim point plus the sideways factor times the camera's right,
   minus the camera distance times the new direction, all expanded.

## 18. Roll

A local roll starts at 0. Only when the vehicle type is 2:

1. A local vector is a copy of the smoothed velocity member, passed to `math::Vector::NormalizeSafe`.
2. A second local vector is the cross product, by the call 0x00401840, of the smoothed acceleration member
   and the first vector.
3. The roll is that vector's y times the current roll factor (+0xD8) times 0.002 (0x0073C460).
4. When the reset flag is set, the last roll (+0x158) takes it. Otherwise the last roll becomes 0x00562110 of
   (itself, roll, 0.3, step).
5. The roll becomes the last roll clamped, by the call 0x00402990, between minus and plus 0.174533 (ten
   degrees, folded; bit patterns 0xBE32B8C3 and 0x3E32B8C3).
6. The roll is multiplied by the dot product (expanded) of the normalised velocity and the new direction.

## 19. Height limits

1. A relative height is the new position's y minus the vehicle position copy's y. A lowest height is the roof
   height (+0x124) plus 0.1.
2. A needed change starts at 0.
   - When (airborne is false or locked is true) and the relative height is less than the lowest height, the
     change is the lowest height minus the relative height.
   - Otherwise, when the maximum height (+0xC4) is not 0 and the relative height is greater than it, the
     change is the maximum height minus the relative height.
3. Only when the change is not 0:
   1. A local vector is a copy of the vehicle position copy with (roof height plus 2.0) added to its y. The
      game adds the roof height first and 2.0 (0x00764008) second.
   2. A move direction is that vector minus the new position (expanded). A distance is the value returned by
      `math::Vector::NormalizeSafe` on it.
   3. Unless the move direction's y is nearly equal to 0 (the call 0x00402A40 with tolerance 0.00001):
      a move distance is the change divided by the direction's y; it is replaced by the minimum, by the call
      0x004029D0, of itself and (distance minus 1.0); and when it is greater than 0, the new position has
      (move distance times move direction) added, by 0x00402A70 and then 0x00401910.

## 20. Apply

1. 0x00561BD0 is called with the address of the new position.
2. The last position (+0x134) takes the new position.
3. Slot 29 is called with the address of the new position, slot 31 with the roll, slot 30 with the address of
   the new direction, in that order.
4. The reset flag (+0x164) is cleared.

## 21. Stack use, for checking

Offsets from the stack pointer after the four register saves; the argument is at +0x150. The compiler reuses
slots freely once a value is dead, so two values in one slot does not mean they share a block in the source.

| Slot | Holds, in order of use |
| :--- | :--- |
| +0x16, +0x17 | the braking flag; the cut flag |
| +0x21, +0x22, +0x23, +0x2F | has weapon; locked; airborne; turning |
| +0x18 | wanted pitch, then zoom time, then roll |
| +0x24 | wanted Y offset, then wanted heading, then pitch offset |
| +0x28 | wanted pivot shift, then zoom factor |
| +0x30 | top speed, then the unclamped speed ratio |
| +0x34 (vector) | new smoothed velocity; target vector; direction copy of 13.6; aim point; velocity copy; the point above the vehicle |
| +0x40 | wanted roll factor, then sideways factor |
| +0x44, +0x48 | the tunable record; +0x44 later holds the new field of view, then the pivot offset |
| +0x50, +0x54, +0x58 | heading; wanted distance then default pitch; speed in km/h |
| +0x5C, +0x7C, +0x88, +0xB4 | vehicle; motion state; engine; wheeled engine |
| +0x60 (vector) | vehicle position copy; the move direction of section 19 overwrites it |
| +0x6C, +0xB0 | change of pitch, then pitch blend time; change of heading |
| +0x8C, +0x98, +0xA4, +0xB8 (vectors) | new position; new direction; vehicle direction copy; camera's right |
| +0xC4 | the static camera's matrix |
| +0x104 | the gear record (0x3C bytes) |

## 22. What to check first when building

- The three wraps that are expanded and the two that are called (section 0).
- The aim-hold threshold of section 9, which is not what the material has.
- Minimum expanded once (section 10) and maximum expanded once (section 16), while the other minimum, maximum
  and clamps are calls.
- The shared final call between sections 12 and 13.8, and the shared store in 13.6; both are the compiler
  merging identical tails, not something the source asks for.
