# SPEC-096: `CameraManager`: constructor, the collision check, the camera shake, and the camera objects' verify

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [LAYOUT-CameraManager](LAYOUT-CameraManager.md).

| § | Address | Size | What | Belongs to |
| :--- | :--- | :--- | :--- | :--- |
| 1 | 0x0055F100 | 394 | constructor | `CameraManager` |
| 2 | 0x0055F9B0 | 1,944 | the collision check | `CameraManager` |
| 3 | 0x0055F600 | 462 | apply the camera shake | `CameraManager` |
| 4 | 0x00561590 | 163 | verify the camera | the camera objects' base class |

0x00560150, the fifth address on the list, is already described in SPEC-052 §5 (it fades what stands
between the player and the camera).

§4 is filed under the manager in the list, but it is a member of the base class of the camera objects and
is written in that class's own source file.

## 0. Things these functions use

- The manager's own camera is the `pure3d::Camera` at +0xB0; LAYOUT §6 says what is read on it.
- The player is the `CharacterObject` whose pointer is at 0x00825A78; its position is at +0x64.
- **The ray test** is the plain function 0x00561C20 (caller cleans up, 0x28 bytes of arguments): a start
  point by value, an end point by value, a bool, and the addresses of a float (distance), a vector (hit
  position) and a vector (hit normal). It returns a bool, true when something was hit.
- **Approach** is the plain function 0x00562210 (SPEC-021): five floats — current, wanted, greatest speed,
  time step, and one more — and a float result.

## 1. 0x0055F100: the constructor

`(const char* name, allocator)`; the callee removes 8 bytes; returns `this`. Exception frame with handler
0x00713E18; the state is set to 0 after the base constructor and is not changed again.

1. `GameSetObject`'s constructor (0x00442A90) with (name, allocator).
2. The table. Then, in this order: +0x30 = null; +0x34 = null; +0xB0 = null; +0xB4 = 1e12; the three
   handles at +0xB8, +0xBC and +0xC0, each built by 0x004BF590 with null; +0xE8 = 9; +0xEC = null;
   +0xF0 = null; +0xF4 = 1.5; +0xF8 = 1.75; the three bools at +0xFC, +0xFD, +0xFE = false. This is the
   order of declaration, not the order of the source's initialiser list.
3. Body. The class's instance pointer (0x008251A8) takes `this`.
4. The blend camera: `AllocateInHeap` with (0xF8, allocator); when that gives memory,
   `BlendCamera::BlendCamera` on it with ("BlendCamera", allocator); the result, or null, is stored at
   +0x30.
5. The dramatic camera: `AllocateInHeap` with (0x19C, allocator); `DramaticCamera::DramaticCamera` with
   ("DramaticCamera", allocator); stored at +0x34.
6. The manager's own camera: 0x006E97E0 (a different allocation function; caller cleans up) with (0xDC,
   allocator); `pure3d::Camera::Camera` with no arguments; stored at +0xB0.
7. A reference is added to that camera (its virtual slot 0). Then 0x0069E8E0 on it with true (turn on the
   field-of-view correction). Neither call tests the pointer for null.
8. The six durations of the shake records are set to 0, from the first record to the last.
9. The class's "set the renderer's cameras" member, expanded in place: the camera to render with is the
   fixed camera (the pointer at 0x008251AC) when that is not null, otherwise +0xB0; the plain function
   0x00464CA0 is called with it; then the plain function 0x00464D00 is called with +0xB0. The two arguments
   are removed from the stack together after the second call.

## 2. 0x0055F9B0: the collision check

`(int count, const vector* targets, flow-time pointer)`; the callee removes 12 bytes; returns a bool, true
when the camera was moved. No exception frame. 0xDC bytes of locals.

### 2.1 Set-up

1. When the count is neither 1 nor 2, return false.
2. A local **primary target** is a copy of the first target. A local **secondary target** is a copy of the
   second target when the count is at least 2, otherwise a copy of the primary target.
3. The address of the camera's matrix is fetched once (slot +0x40 of +0xB0) and kept for the whole
   function. A local **camera position** is a copy of its position row.
4. A local **move direction** is the primary target minus the camera position, then
   `math::Vector::NormalizeSafe`; the length it returns is kept as the **original distance**.
5. The move direction times 0.1 is subtracted from the primary target and from the secondary target. The
   game forms the three products once and uses them for both.

### 2.2 The four near-plane corners, kept between calls

Function statics: an array of four vectors at 0x008251B0 (guard bit 0x1 of the word at 0x008251EC; the bit
is set, and nothing else is done for it); three floats without guards, all starting at 0: the last field of
view at 0x008251E8, the last near plane at 0x008251E4, the last display aspect ratio at 0x008251E0.

1. Three locals, fetched in this order: the **field of view**, the float at +0x0C of the camera, read
   directly; the **near plane**, slot +0x28 of the camera; the **aspect ratio**, slot +0x64 of the display
   object whose pointer is at 0x00831680.
2. When the field of view differs from its static, or the near plane differs from its static, or the
   aspect ratio differs from its static (tested in that order, each as "not equal"):
   - the three statics take the new values;
   - the half width is the tangent of (0.5 times the field of view), times the near plane;
   - the half height is the half width divided by the aspect ratio, taken before the next step;
   - both are then multiplied by 1.1;
   - the four corners become (−width, −height, near), (+width, −height, near), (+width, +height, near)
     and (−width, +height, near).

### 2.3 The two rays from the player

Locals: a float **hit distance**, a vector **hit position**, a vector **hit normal**, and a bool **moved**,
false.

1. Only when the count is greater than 1: the ray test from the secondary target to the camera position,
   with false and the three addresses. When it hits:
   - moved becomes true;
   - the camera position becomes the hit position, with its y raised by (+0xF8 minus +0xF4) times (1.0
     minus (the hit distance divided by the original distance));
   - the dot product of the hit normal and the move direction is formed, summed z, then y, then x, each
     product with the normal as the first factor; when it is less than 0.0 the normal is negated;
   - the normal times 0.005 is added to the camera position.
2. The ray test from the primary target to the camera position, in the same way. When it hits: moved
   becomes true; the camera position becomes the hit position; the same dot product and negation; the
   normal times 0.005 is added.

### 2.4 Coming back out slowly

1. The **camera distance** is the length of (the primary target minus the camera position); the squares
   are summed x, then z, then y.
2. When it is greater than +0xB4: a **new distance** is Approach with (+0xB4, the camera distance, 10.0,
   the float at +0x0C of the flow-time record, 0.5). The camera position becomes the primary target plus
   (the camera position minus the primary target) times (the new distance divided by the camera
   distance); this is the vector class's "interpolate" member expanded in place, and the quotient is formed
   once. +0xB4 takes the new distance. Moved becomes true.
3. Otherwise, when moved is true: +0xB4 takes the camera distance.
4. Otherwise: +0xB4 takes 1e12.

### 2.5 The four corners

For each of the four static corners, in order (the game steps a pointer from 0x008251B0 by 12 bytes until
it reaches 0x008251E0):

1. A local **corner offset**: `math::Matrix::RotateVector` on the camera's matrix (the address kept from
   §2.1) with (the corner, the address of the local).
2. A local **corner point**: the camera position plus the corner offset.
3. The ray test from the camera position to the corner point. When it does not hit, go to the next corner.
4. A local **far point**: the primary target plus the corner offset, minus the near plane times the view
   direction (the matrix row at +0x20). The three products of near plane and direction are formed first.
5. The ray test from the far point to the corner point. When it hits: moved becomes true; the length of
   (the hit position minus the corner point) is taken, the squares summed x, then z, then y; the move
   direction times that length is added to the camera position.

Every ray test in this function passes false as its bool and the same three addresses.

### 2.6 Writing the result

When moved is true: the camera's matrix is fetched again (slot +0x40) and copied whole (sixteen words) into
a local matrix; the position row of the copy takes the camera position; slot +0x64 of the camera is called
with the address of the copy. Return moved.

## 3. 0x0055F600: apply the camera shake

One argument, a pointer to the flow-time record (its seconds, a float, are at +0x0C); the callee removes
it. Returns a bool, true when the camera was shaken. No exception frame.

Locals: an array of six floats, the **shake values**; two bools, **in use** and **rotates**, both false; a
vector; a matrix.

1. For each of the six shake records, index 0 to 5:
   1. The shake value for the index is set to 0.0.
   2. The rest of this pass runs only when the record's duration is greater than 0.0.
   3. A value is the sine of (the frequency times the elapsed time times 6.28319, the float at
      0x00746E68).
   4. When the record's random amount is not equal to 0.0: a random float between 0 and 1 is drawn from the
      generator whose pointer is at 0x00831660 (its "get a float" member expanded in place, as described in
      LAYOUT-CopSpawnObject: the two state words are stepped, 23 bits are put under the exponent of 1.0,
      and 1.0 is subtracted), multiplied by the random amount, and added to the value.
   5. The decay is e raised to the power ((−1.0 divided by the duration) times the elapsed time times
      3.0). The operations are done in that order in the game; the material writes the same quantity as
      (minus three times the elapsed time, divided by the duration). The exponential is the compiler's
      in-place form, not a call.
   6. The shake value is the decay times the amplitude, and that times the value of steps 3 and 4.
   7. The flow-time seconds are added to the record's elapsed time (the seconds are loaded first), and the
      sum is stored. When the new elapsed time is greater than the duration, the duration is set to 0.
   8. "In use" becomes true; when the index is 3 or more, "rotates" becomes true.
2. When "in use" is false, return false.
3. The local matrix is made the identity (`math::Matrix::Identity`).
4. When "rotates" is true: `math::Matrix::FillRotateXYZ` on it with the shake values 3, 4 and 5, each
   multiplied by 0.0174533 (the float at 0x0072F3C8, degrees to radians).
5. The local vector is a copy of the shake values 0, 1 and 2. `math::Matrix::FillTranslate` on the matrix
   with the address of the vector.
6. The matrix member 0x006614D0 is called on the local matrix with (the address of the local matrix, the
   address of the camera's matrix from slot +0x40 of +0xB0): the local matrix is multiplied by the
   camera's matrix into itself.
7. Slot +0x64 of the camera with the address of the local matrix. Return true.

## 4. 0x00561590: verify the camera (a member of the camera objects' base class)

No arguments, no result, no exception frame. Two local vectors in separate slots.

The object's own `pure3d::Camera` is the pointer at +0x84.

1. The camera's matrix is fetched twice (slot +0x40, the pointer at +0x84 read again for the second call).
   The position row of the first result and the direction row of the second are the two things tested.
2. The plain function 0x00561450 (caller cleans up, one pointer to a vector) says whether a vector is
   usable. It is called with the position; when that is usable it is called with the direction; when both
   are usable the function returns.
3. Otherwise, when the player is null, return.
4. A local **safe position**: the player's x; the player's y plus 1.0; the player's z minus 5.0 (the game
   subtracts the float 5.0 at 0x00764544). The object's virtual slot +0x74 (set the position) is called
   with its address.
5. A second local, (0, 0, 1.0), is filled after that call. The object's virtual slot +0x78 (set the
   direction) is called with its address.

**0x00561450, the test of a vector** (98 bytes; not on the list, and not yet matched). It
returns 1 or 0 in the whole result register. For x the test is written out in place: false when all eight
exponent bits of the float are set; false when x is less than −1e12 (the float at 0x0073C3D0); false when x
is greater than 1e12 (0x00746F80). For y and then z it calls the already matched 0x00561400, which makes the
same three tests on one float passed by value.

## 5. What to check first when building

- §1: one exception state for the whole body; the three `new` results are tested for null before each
  constructor, but the camera is then used without a test.
- §2: the camera position, the two targets, the move direction, the hit position, the hit normal, the
  corner offset and the local matrix are separate locals. The game keeps the corner point in the stack
  slot of the secondary target, which is dead by then.
- §2.2: only the corner array has a guard bit; the three "last" floats are plain statics.
- §3: the shake values, the vector and the matrix are three separate locals. Of the two bools, the game
  keeps "in use" in a register and "rotates" on the stack; the flow-time argument is read again in every
  pass of the loop.
- §4 belongs in the source file of the camera objects' base class.
