# SPEC-081: `HelicopterAIBehavior`: steer, follow a path, chase

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members and records are named as in [LAYOUT-HelicopterAIBehavior](LAYOUT-HelicopterAIBehavior.md). "Step" is
the float at +0x0C of the record the update's argument points to.

| Address | Size | What | Declared in the class |
| :--- | :--- | :--- | :--- |
| 0x00555E30 | 1,538 | steer toward a heading at a speed while facing a direction | private, non-virtual, last of the private functions |
| 0x005578E0 | 971 | the follow-path update | private, non-virtual |
| 0x00556A30 | 3,548 | the chase update | private, non-virtual |

## 0. Shapes of the small helpers

All of these are expanded in place in the three functions unless a section says "called".

- **Absolute value**: a copy of the float is put in a stack slot, its top bit is cleared by an "and" with
  0x7FFFFFFF held in a register, and the slot is loaded. Where two absolute values are compared, each gets
  its own slot.
- **Nearly equal to zero**: the absolute value of the number compared with 0.00001 (0x00746568); "less than
  or equal" counts as equal. Nearly equal to another value subtracts that value first.
- **Minimum**: first tested "less than" second; when true the first, otherwise the second.
- **Maximum**: first tested "less than" second; when true the second, otherwise the first.
- **Clamp** (value, low, high): when the value is not less than low and not greater than high, the value;
  otherwise, when the value is greater than high, high; otherwise low. The value is compared up to three
  times.
- **Squash** (value, gain, low, high), an engine inline that the material uses but does not define. As the
  game has it at every use here: when the value is not less than high, the result is 1.0; otherwise, when the
  value is less than or equal to low, the result is −1.0; otherwise the result is the value times the gain.
  With gain 2.0 the multiplication is the value added to itself; with gain 4.0 it is a multiplication by the
  constant at 0x0074660C.
- **Dot product** of two vectors: the y and z products are added first and the x product last, except where a
  section says otherwise.
- **Random float between −1.0 and 1.0** (chase only): the two-word generator whose state pointer is at
  0x00831660 (described in LAYOUT-CopSpawnObject) makes a float in 1.0 … 2.0 by putting 23 random bits under
  the exponent of 1.0. The game subtracts 1.0, adds the result to itself, and subtracts 1.0 again.
- **Division by a constant** is a multiplication by its reciprocal: by 3.6 → 0.277778 (0x00745E2C), by 3.5 →
  0.285714 (0x00746624), by 1000.0 → 0.001 (0x0073CB48), by 700.0 → 0.00142857 (0x00746610).
- **Division by the same variable more than once**: the game computes one reciprocal and multiplies
  (section 1.4).

Vectors passed by value are copied onto the stack, twelve bytes each, last argument first.

## 1. 0x00555E30: steer

`void (vector heading, float speed, vector facing)`, a member; the callee removes 0x1C bytes. No exception
frame; 0x3C bytes of locals; three registers saved, the third only after step 1.2.

### 1.1 Set up

1. 0x004DC860 is called on the intention record (+0x44).
2. A local vector, the **level heading**, is (heading x, 0, heading z). When heading x is not nearly zero and
   heading z is not nearly zero, tested in that order, it is normalised with 0x00660640.
3. The source next copies the helicopter's position to a constant local; it is never used and the game has no
   code for it.
4. The motion state is the vehicle engine (+0x38) plus 0x1B8, held as a reference.
5. Two constant local vectors are copied from it: the **facing** (+0x64), then the **sideways** vector
   (+0x4C).
6. A constant local vector, the **velocity**, is copied from the address 0x00636EF0 returns for the active
   helicopter (+0x3C).
7. The source then builds a level velocity vector and takes its length; neither is used and the game has no
   code for them.
8. The control attributes pointer is the result of 0x004CA6B0 on the helicopter engine (+0x40).

### 1.2 Steering

1. A local float is the y part of the cross product: (the argument facing's z times the local facing's x)
   minus (the argument facing's x times the local facing's z). In the source the local facing's parts are
   the left operands; the game loads the argument's parts first.
2. A constant local flag, **turn back**, is whether the dot product of the local facing and the argument
   facing is less than 0. Here the dot product adds the y product, then the z product, then the x product.
3. When turn back is true: the float becomes −1.0 when it is less than 0, and 1.0 otherwise.
4. The intention's steering factor (+0x00) is set to the negation of squash (the float, 2.0, −0.5, 0.5).
   In the turn-back arm the game has folded the squash away: it loads −1.0 or 1.0 and goes straight to the
   negation.

### 1.3 Wanted speeds along the three axes

1. A local up vector is (0, 1.0, 0); it is folded into constants.
2. **Wanted up speed** is speed times the dot product of up and heading. The game computes (heading x times
   0) plus (heading z times 0), then adds heading y, then multiplies by speed.
3. **Wanted forward speed** is speed times the dot product of the local facing and heading.
4. **Wanted sideways speed** is speed times the dot product of the sideways vector and heading.
5. Two floats, top forward speed and top up speed, are declared without a value. **Top sideways speed** is
   the attributes' +0x58.
6. A local float is the dot product of the level heading and the local facing. When it is less than 0, top
   forward speed is the attributes' +0x50; otherwise +0x48.
7. When heading y is greater than 0, top up speed is the attributes' +0x38; otherwise +0x40.

### 1.4 Scale down when any axis asks for more than its top speed

1. A ratio is the maximum of the absolute value of (wanted forward over top forward) and the absolute value
   of (wanted sideways over top sideways), forward first.
2. The ratio becomes the maximum of itself and the absolute value of (wanted up over top up).
3. When the ratio is greater than 1.0, each of the three wanted speeds is divided by it, in the order
   forward, sideways, up. The game takes one reciprocal of the ratio and multiplies.

The game keeps one reciprocal for each top speed (sideways computed first, then forward, then up) and uses
them for every division by a top speed in 1.4 and 1.5.

### 1.5 The three thrust factors

A constant static 4.0 is the gain and a local 0.25 the bound (0.25 at 0x007652E4, −0.25 at 0x0073745C).
Four locals are reused for all three axes: wanted fraction, current fraction, difference, new thrust.

For each axis, in the order forward, sideways, up:

1. The wanted fraction is the wanted speed over the top speed.
2. The current fraction is the current speed over the top speed. The current speed is the motion state's
   +0x18 for forward, the motion state's +0x10 for sideways, and the local velocity's y for up.
3. The difference is the wanted fraction minus the current fraction.
4. The new thrust is squash (difference, 4.0, −0.25, 0.25).
5. When the absolute value of the new thrust is less than the absolute value of the wanted fraction, the
   intention's factor is set to clamp (wanted fraction, −1.0, 1.0); otherwise to clamp (new thrust, −1.0,
   1.0).

The factor written is +0x04 for forward, +0x0C for sideways and +0x08 for up. −1.0 is at 0x007495E8 and 1.0
at 0x00763FFC. For the last axis each of the clamp's outcomes ends with its own copy of the function's exit.

## 2. 0x005578E0: the follow-path update

`void (const flow-time record&)`, a member; the callee removes 4 bytes. No exception frame; 0x48 bytes of
locals.

Path-group members used (all called on the result of `LookUpHandle` of the waypoints id, looked up again for
every call): 0x0051ECA0 (version) returns the number of nodes; 0x0051EF50 (version, index) returns the
address of a node's position; 0x0051EE20 (version, index) returns the node object.

1. When the waypoints pointer (+0x48) is null, return.
2. **At the end of the path** (bit 0 of +0x69 set):
   1. A reference to the helicopter's position (the helicopter plus 0x64). The game forms this address before
      it tests the bit, because step 3 starts the same way.
   2. A local count is the number of nodes. A local vector, the destination, is a copy of the position of
      node (count minus 1).
   3. A local vector, the steering heading, is the destination minus the position. A local distance is the
      value `math::Vector::NormalizeSafe` returns for it.
   4. When the distance is greater than 2.0: a local speed is the distance; a local vector is (heading x, 0,
      heading z), passed to `math::Vector::NormalizeSafe`; steer (section 1) is called with (steering
      heading, speed, that vector).
   5. Otherwise: with a reference to the motion state, steer is called with (the motion state's heading, 0,
      the motion state's heading).
   6. Return. Each arm has its own copy of the exit.
3. **Otherwise**, in this order:
   1. The same position reference; a reference to the motion state; a constant local copy of the active
      helicopter's velocity (0x00636EF0); a local vector, the current heading, copied from it; a local speed,
      the value `math::Vector::NormalizeSafe` returns for the current heading. The game copies the velocity
      once, straight into the current heading.
   2. A local vector, the look-ahead point, without a value, and a local `int` 2. The member 0x00557810 is
      called with (the argument, the position reference, 2, address of the look-ahead point).
   3. A local vector, the steering heading, is the look-ahead point minus the position. A constant local,
      the goal distance, is the value `math::Vector::NormalizeSafe` returns for it.
   4. A local **steering speed** is the wanted speed (+0x28) in metres per second.
   5. A constant local is the dot product of the current heading and the steering heading (here z product,
      then y product, then x product).
   6. Unless that dot product is nearly equal to 1.0:
      - a constant local, the smallest turning radius, is speed times speed over the highest sideways
        acceleration (+0x5C); the game divides the speed by the acceleration first and then multiplies by
        the speed;
      - a constant local, the needed turning radius, is the goal distance times 0.5, over (1.0 minus the
        absolute value of the dot product);
      - when the smallest radius is greater than the needed radius, the steering speed becomes the square
        root of (the acceleration times the needed radius).
   7. The steering speed becomes the minimum of the wanted speed in metres per second and itself, the wanted
      speed first. The game computes the wanted speed once for steps 4 and 7.
   8. A local vector, the facing, is a copy of the motion state's heading (+0x64).
   9. When the absolute value of the steering heading's y is less than 0.95 (0x0073C724):
      1. The facing becomes the steering heading; its y is set to 0; it is normalised with 0x00660640.
      2. A local node pointer is set to null and then to the result of 0x0051EE20 with (version (+0x4C),
         current waypoint (+0x50)).
      3. A local text pointer is the node's dynamic attribute named "strafe": 0x004443C0 on the node with
         that text and eight further arguments that are all 0 (defaults).
      4. The text is compared without regard to case, through the imported C run-time function whose slot is
         0x0072F244. When it equals "right", the facing is replaced by its cross product with (0, 1.0, 0).
         Otherwise, when it equals "left", by its cross product with (0, −1.0, 0). The cross product is the
         one-argument `math::Vector::CrossProduct` 0x0044E320, **called** on the facing with the address of a
         temporary vector; the two arms share the call and differ only in the y they store.
   10. Steer is called with (steering heading, steering speed, facing).
   11. When bit 0 of +0x69 is set, and either the current lap (+0x58) is less than the number of laps (+0x54)
       or the number of laps is less than 0: the current lap goes up by one, the bit is cleared, and the
       current waypoint is set to 0. The game stores them in that order.

The helper 0x00557810 can set the bit, which is why step 11 tests it again.

## 3. 0x00556A30: the chase update

`void (const flow-time record&)`, a member; the callee removes 4 bytes. It has an exception frame (handler
0x0071390D) because of the guarded static in 3.3; 0x138 bytes of locals; four registers saved.

### 3.1 Statics and the target

1. Two function statics, unsigned 16-bit, starting at 0: at 0x00824DC8 and 0x00824DC4. Each, when it is 0,
   is set from 0x00421D50 (one text argument, caller cleans up): the first with "ShootThrough", the second
   with "SeeThrough". Their starting value is constant, so they have no guard.
2. A local target type without a value. The target is the result of the `VehicleAI` member 0x00559010 with
   (address of the type, the engage id (+0x24)). When it is null the function goes to its exit.

Everything below is inside the "target found" block.

### 3.2 Gunners, target motion, own motion

1. A local flag, **gunner on the left**: the active helicopter's 0x00637370 with role 5 returns non-null, or
   with role 2 returns non-null. The second call is made only when the first returned null.
2. A local flag, **gunner on the right**: the same with role 4, then role 3.
3. A reference to the helicopter's position (the helicopter plus 0x64).
4. A local vector, the target position, copied from the target's +0x64. A local target speed, 0. A local
   vector, the target heading, copied from the target's +0x54.
5. When the target type is 1 or 2: the target heading is replaced by a copy of the velocity of the target's
   active vehicle (0x00636650 on the target, then 0x00636EF0 on the result, no null test), and the target
   speed becomes the value `math::Vector::NormalizeSafe` returns for it.
6. A reference to the motion state. A local vector, the **facing**, copied from its heading (engine +0x21C).
   The game also keeps that address for 3.8 and 3.9.
7. The block attributes pointer is the result of 0x004D0B10 on the vehicle engine.
8. A constant local vector, the **velocity**, copied from 0x00636EF0 on the active helicopter. A local vector,
   the **level heading**, is (velocity x, 0, velocity z). A constant local speed is the value
   `math::Vector::NormalizeSafe` returns for it.
9. A local **braking distance** is the maximum of (speed times speed over 3.5) and 12.0 (0x00746620), the
   quotient first.

### 3.3 The collision mask

A function static, 64 bits wide, at 0x00824DB8 (low half) and 0x00824DBC (high half), guarded by bit 0 of
0x00824DC0. On first use it is set to the result of 0x004216C0 with the text
"CollisionAILineOfSightBehaviourGroup" (returned in two registers), with bit 63 set on top.

Before it in the source come four constant statics (20.0, 55.0, 20.0, 75.0: height and distance offsets for a
target on foot and for one in a vehicle) and after it a constant static 8.0; all five are folded into the
code.

### 3.4 Is the ground or a roof just below?

1. A local hit-result record is declared; it has no constructor code. Its byte at +0x2C is the surface type
   index.
2. The helicopter's slot 42 is called with false.
3. With "half length" meaning (length backward plus length forward) times 0.5:
   - a local vector, the box centre, is the position, minus the facing times the length backward, plus the
     facing times the half length;
   - its y becomes itself plus the total height, minus ((total height plus 8.0) times 0.5);
   - a local vector, the box extents, is (half width plus 2.0, (total height plus 8.0) times 0.5, half length
     plus 2.0).
4. A local flag, **move up**, is the result of 0x004249D0 (caller cleans up) with (address of the centre,
   address of the extents, address of the facing, address of the hit result, the 64-bit mask, then 0 and 1,
   which are defaults).
5. Move up stays true only when, in addition, the surface type index (the byte, widened without sign to 16
   bits) differs from the first static and differs from the second static.

### 3.5 Is something in the way ahead?

1. A local flag, **avoid**, false.
2. The box centre is assigned again: the position plus (braking distance times the level heading, and that
   times 0.5). Then 2.0 is added to its y.
3. The box extents are assigned again: (5.0, 5.0, braking distance times 0.5).
4. A local vector, left, without a value: its x is set to minus the level heading's z, its y to 0, its z to
   the level heading's x. It is passed to `math::Vector::NormalizeSafe`.
5. A local up vector (0, 1.0, 0); folded into constants.
6. A loop with an unsigned counter from 0 while it is less than 5, increasing by one:
   1. A local vector, start, is the centre minus (level heading times the extents' z).
   2. Start has added to it: left times (the extents' x times a random float between −1.0 and 1.0).
   3. Start has added to it: up times (the extents' y times a random float between −1.0 and 1.0). The game
      multiplies the scalar by 0.0 once and uses that product for both x and z.
   4. A local vector, end, is the centre plus (level heading times the extents' z); then the same two
      additions with two more random floats.
   5. 0x00424050 (caller cleans up) is called with (address of start, address of end, address of the hit
      result, the 64-bit mask, 0.0, true, true, a null pointer, true). When it returns true, avoid becomes
      true and the loop ends.

   The four random floats are drawn in the order start-left, start-up, end-left, end-up.
7. Move up becomes (move up or avoid).
8. The helicopter's slot 42 is called with true.

### 3.6 Where to fly to

1. The camera manager is the result of 0x0055F0D0 (no arguments); the game camera is the result of 0x0055EF80
   on it. The source copies the camera's position (unused; no code) and its direction (the camera plus 0x54).
2. A local vector is (direction x, 0, direction z), normalised with 0x00660640.
3. Two local floats, a height offset 20.0 and a distance offset 55.0.
4. A local vector, the **wanted position**, is the target position plus (the level camera direction times
   55.0, at 0x0074661C).
5. When the target type is greater than 0 (a signed test): the height offset becomes 20.0 and the distance
   offset 75.0; and when the target speed is greater than 5.0, the wanted position becomes the target
   position plus (the target heading times 75.0, at 0x00746618).
6. **When move up is true:**
   - when the avoiding flag (+0x68) is false, it is set and the avoidance timer (+0x64) is set to 0;
     otherwise the step is added to the timer;
   - a local delta is clamp (timer times timer, 0, 2.0);
   - when the velocity's y is less than −5.0 (0x0073BB80), clamp (velocity y times velocity y, 0, 5.0) is
     added to the delta;
   - the wanted position's y becomes the position's y plus the delta.
7. **Otherwise:** when the avoiding flag is true, it is cleared and the timer set to 0. Then the height
   offset (20.0, at 0x00746614) is added to the wanted position's y.

### 3.7 Drift

1. A local steering speed is the wanted speed (+0x28) in metres per second.
2. The game time in milliseconds is the `int` at +0x2C of the flow manager, whose pointer is at 0x0080AC04.
   It is converted to float once (as a signed integer) and used twice.
3. The wanted position has added to it: (0, 1.0, 0) times 1.6 (0x0073102C) times the sine of (time over
   1000.0).
4. The wanted position has added to it: the facing times 3.0 (0x0072F990) times the sine of (time over
   700.0). The facing is multiplied by 3.0 first and the result by the sine.

### 3.8 Heading and facing

1. A local vector, the steering heading, is the wanted position minus the position.
2. When avoid is true, its x and its z are set to 0.
3. A local distance is the value `math::Vector::NormalizeSafe` returns for it.
4. A local vector, the **goal facing**, is a copy of the motion state's heading.
5. When the steering heading's x is not nearly zero and its z is not nearly zero: the goal facing becomes
   (steering x, 0, steering z), normalised with 0x00660640.
6. When the distance is greater than or equal to 12.0: the step is subtracted from the strafe timer (+0x60),
   and when the timer is then less than 0 it is set to 0. Otherwise, when the distance is less than 8.0
   (0x00764000), the timer is set to 0.2.

### 3.9 Strafing

When the strafe timer is greater than 0:

1. A second local facing vector (declared inside this block, hiding the outer one) is copied from the motion
   state's heading. A local vector, the cross axis, is (0, 1.0, 0).
2. When there is a gunner on the left and none on the right, the cross axis becomes (0, −1.0, 0). The game
   keeps only its y, on the floating-point stack.
3. The goal facing becomes the position minus the target position; then its cross product with the cross
   axis, in place and expanded here: the new x is (y times 0) minus (z times the axis y), and the new z is
   (x times the axis y) minus (y times 0). Then its y is set to 0 and it is normalised with 0x00660640.
4. When there are gunners on both sides and the dot product of the inner facing and the goal facing is less
   than 0 (here z product, then x product, then y product), the goal facing is multiplied by −1.0, part by
   part (a multiplication by the constant at 0x007495E8).

### 3.10 Slow down when close, then steer

1. When the distance is less than 8.0: the steering speed becomes clamp (distance times distance, 0, the
   wanted speed in metres per second).
2. Steer (section 1) is called with (steering heading, steering speed, goal facing).

## 4. What to check first when building

- The exception frame of the chase update comes only from the guarded 64-bit static; the two 16-bit statics
  must be plain zero-initialised statics tested for 0, not guarded ones.
- In the steer function, the unused locals of 1.1 steps 3 and 7 leave no code, but they are part of what the
  material has.
- The three reciprocals of 1.4 are the compiler's; the source divides.
- In 2, step 3.9.4, the cross product is a call; in 3.9 the same member is expanded.
