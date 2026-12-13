# SPEC-105: drawing layer: cameras, compressed quaternion channels, prim-group display, vertex-list allocation, and a triage of 45 open functions

Written by a reading session (examiner), separate from the writing session.
**Outside material: the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's computer
(marked `hnr-src-2003`).** From its drawing library this page used the sources and headers of the drawable
base, composite drawable, display list, geometry, prim groups, poly skin, the three cameras, the vertex
list, the animation channels, the vertex-animation object header, and the front-end library's language
class. No name from that tree appears below.
Every step was read again in the PC 1.00.2 game at the addresses given and says what the game does. No code
was compiled for this page; nothing here is confirmed by a match.

The 2003 source is three years older than Scarface. For this part of the drawing layer most of it no longer
applies: Scarface rebuilt the drawables around a container class the 2003 library does not have. The
functions written up below are the ones where the old source still accounts for the game's code.

## 0. Triage of the whole list

Verdicts: **explained** (the 2003 source accounts for the game's code; written up in the section named),
**changed** (a counterpart exists but the game's code is clearly different), **no counterpart** (nothing in
the 2003 libraries plays this role), **not examined** (a counterpart exists and the outline agrees, but the
function was not compared step by step).

| Address | Size | Filed under | Verdict | Note or section |
| :--- | ---: | :--- | :--- | :--- |
| 0x0069E760 | 109 | `pure3d::Camera`, slot 29 | explained | §1 |
| 0x00675510 | 142 | `pure3d::VectorCamera`, slot 30 | explained | §2 |
| 0x0068BA30 | 415 | `pure3d::PointCamera`, slot 30 | explained | §2 |
| 0x00671DB0 | 131 | compressed quaternion channel, 8-byte form, constructor | explained | §3 |
| 0x00671FF0 | 128 | the 6-byte form, constructor | explained | §3 |
| 0x00672260 | 129 | the 4-byte form, constructor | explained | §3 |
| 0x006724B0 | 124 | the 3-byte form, constructor | explained | §3 |
| 0x00671F00 | 233 | the 8-byte form, slot 5 | explained | §3 |
| 0x00672130 | 245 | the 6-byte form, slot 5 | explained | §3 |
| 0x006725F0 | 237 | the 3-byte form, slot 5 | explained | §3 |
| 0x006720A0 | 135 | the 6-byte form, unpack one key | explained in part | §3; rebuilding the fourth component is new |
| 0x00672560 | 135 | the 3-byte form, unpack one key | explained in part | §3; the same |
| 0x006A4780 | 231 | `pure3d::PrimGroupStreamed`, slot 8 | explained | §4 |
| 0x006A4E00 | 195 | `pure3d::PrimGroupSkinnedOptimized`, slot 8 | explained | §5 |
| 0x006AF6F0 | 771 | `pure3d::VertexList`, callers | explained, with many additions | §6 |
| 0x00693C20 | 116 | `pure3d::CompositeDrawable`, slot 12 | explained, with differences | §7 |
| 0x006A61A0 | 2,776 | the prim-group loader (filed under `pure3d::MatrixPaletteList`) | changed; written up from the game | §8.2 |
| 0x006A6C80 | 2,008 | the same | changed; written up from the game | §8.1 |
| 0x006A7460 | 1,896 | the same | changed; written up from the game | §8.3 |
| 0x00693840 | 209 | `pure3d::CompositeDrawable`, slot 8 | changed | the 2003 class keeps its own array of element objects; here the elements sit in a shared record at +0x44 or +0x48 and each gets its slot +0x20 called with the two arguments |
| 0x00686060 | 548 | `pure3d::DisplayList`, slot 7 | changed | the 2003 list is a plain array of (drawable, matrix, sort keys) sorted by the C library; here it is an `Entity` with 0x48-byte records holding two counted pointers, and it hands every primitive to a set of bins |
| 0x00686290 | 382 | `pure3d::DisplayList`, slot 8 | changed | the same |
| 0x00686450 | 131 | `pure3d::DisplayList`, callers | changed | only the idea of the old "empty the list" survives: release the counted pointers of each record and set the count to 0 |
| 0x0069CCE0 | 175 | `pure3d::Geometry`, constructor | changed | builds a geometry from another geometry; the 2003 class has no working constructor of that kind |
| 0x00695280 | 451 | `pure3d::PolySkin`, constructor | changed | builds a skin from another skin and binds a bone-matrix list to each prim group |
| 0x006A45A0 | 263 | `pure3d::PolySkin`, callers | changed | really a member of `pure3d::BoneMatrixList`. Its loop multiplies each joint's inverse rest matrix by the posed matrix, as the old skin display did, but it caches the pose, can blank a joint, and stores a per-bone value in the last float of each matrix |
| 0x006B71E0 | 432 | `pure3d::VertexOffsetList`, constructor | changed | copies another offset list; the 2003 constructor builds from a vertex list |
| 0x006AF5C0 | 86 | `pure3d::MatrixPaletteList`, callers | changed | really a member of `pure3d::VertexOffsetList`: allocates the colour-offset array of one colour set on first use and sets mask bit 0x40 shifted by the set number. The 2003 class has one colour-offset array |
| 0x006A4100 | 172 | `pure3d::Language`, constructor | changed | §9 |
| 0x006A4AD0 | 164 | `pure3d::BoneMatrixList`, constructor | no counterpart | the class is new |
| 0x00693D80 | 94 | `pure3d::CompositeDrawable`, slot 15 | no counterpart | stores a counted pointer at +0x0C and passes it to every element |
| 0x006940B0 | 376 | `pure3d::CompositeDrawable`, slot 14 | no counterpart | recomputes the box and sphere from the elements; in 2003 they are only loaded |
| 0x00694910 | 311 | `pure3d::CompositeDrawable`, constructor | no counterpart | built from another composite drawable through `pure3d::DrawableHierarchy` |
| 0x00694250 | 101 | `pure3d::CompositeDrawable::ActivePrimitiveList`, callers | no counterpart | the class is new |
| 0x00694780 | 310 | the same, constructor | no counterpart | |
| 0x006833C0 | 111 | `pure3d::DrawableContainer`, slot 8 | no counterpart | the class is new |
| 0x00683430 | 134 | the same, slot 9 | no counterpart | |
| 0x00683630 | 96 | the same, slot 28 | no counterpart | |
| 0x00683790 | 317 | the same, slot 14 | no counterpart | |
| 0x00683B10 | 88 | the same, callers | no counterpart | |
| 0x00683BA0 | 387 | the same, constructor | no counterpart | |
| 0x0069CE40 | 158 | `pure3d::DrawableHierarchy`, constructor | no counterpart | the class is new |
| 0x0069C5E0 | 44 | `pure3d::Geometry`, slot 8 | no counterpart | forwards two arguments to the object at +0x64 and then to the container's slot 8 |
| 0x00695010 | 44 | `pure3d::PolySkin`, slot 8 | no counterpart | the same shape with +0x6C |
| 0x006A4F80 | 326 | `pure3d::PrimGroupStreamed`, slot 13 | no counterpart | computes a box and sphere from the vertex positions |

Counts: 16 explained and written up (two of them in part); 13 changed, of which the three loading routines
of §8 are written up from the game; 16 no counterpart.

## 1. 0x0069E760: camera, view point to two camera-space points (slot 29)

Slot 29 of the tables of `pure3d::Camera`, `pure3d::VectorCamera` and `pure3d::PointCamera`. In the 2003
library this routine is not virtual. (The name the repository carries for slot 29 speaks of setting state;
the code is the conversion below.)

Three arguments, all pointers to three floats: the view-space point, a first result and a second result.
The callee removes 12 bytes. No frame, no locals in memory.

Members read: the near plane at +0x1C, the far plane at +0x20, the horizontal scale at +0x24, the vertical
scale at +0x28.

1. Two values are formed first and kept on the float stack: 1.0 divided by the near plane, and 1.0 divided
   by the far plane, in that order.
2. First result: x is the point's x divided by (the near reciprocal times the horizontal scale times 0.5);
   y is the point's y divided by (the near reciprocal times the vertical scale times 0.5); z is the near
   plane, copied as a word.
3. Second result: the same two expressions with the far reciprocal; z is the far plane.

Each product is formed reciprocal first, then the scale, then 0.5 (the float at 0x007644EC), and the point's
component is the dividend. This is the 2003 source statement for statement.

## 2. The cameras' update (slot 30)

Members, from the game: the world-to-camera matrix at +0x4C; the camera-to-world matrix at +0x8C, so its
fourth row is at +0xBC; the "up to date" bool at +0xCC; a counter at +0xD8. `pure3d::VectorCamera` adds the
position at +0xDC, the direction at +0xE8 and the up vector at +0xF4. `pure3d::PointCamera` adds the
position at +0xDC, the target at +0xE8, the up vector at +0xF4 and the twist angle at +0x100.

Helpers: 0x00660640 normalises a vector in place. 0x00660D10, called on a matrix with the addresses of a
heading and an up vector, fills the matrix's rotation from them. 0x006614D0, called on a matrix with the
addresses of two matrices, stores their product. 0x00660F70 inverts a rigid matrix in place.

Both functions differ from the 2003 source in the same two ways. The work is done only when the "up to
date" bool is false, and the bool is set to true whether or not the work was done. And the counter at +0xD8
goes up by 1 each time the work is done.

**0x00675510, `pure3d::VectorCamera`.** No arguments, no result, no locals.

1. When +0xCC is not 0: set it to 1 and return.
2. Normalise the direction (+0xE8), then the up vector (+0xF4).
3. 0x00660D10 on the camera-to-world matrix with (the address of the direction, the address of the up
   vector).
4. The fourth row of that matrix takes the position.
5. The world-to-camera matrix takes a copy of the camera-to-world matrix (sixteen words), and 0x00660F70 is
   called on the copy.
6. The counter goes up by 1 and +0xCC becomes 1.

The 2003 source declares one vector local it never uses; nothing of it is left.

**0x0068BA30, `pure3d::PointCamera`.** No arguments. 0x9C bytes of locals: a heading vector, a matrix, a
second matrix for the twist, and one temporary vector; all four are separate.

1. When +0xCC is not 0: set it to 1 and return.
2. `math::Matrix::Identity` on the first matrix.
3. The heading is the target minus the position, component by component in the order x, y, z; then it is
   normalised.
4. The dot product of the heading and the up vector is summed z, then y, then x, each product with the
   heading as the first factor.
5. **The game differs here.** The 2003 source tests the dot product for being exactly 1.0. The game takes
   the absolute value of the dot product, subtracts 1.0, takes the absolute value again, and tests the
   result as less than or equal to 0.00001 (the float at 0x0076A668). Each absolute value clears the sign
   bit of a stored copy with a mask held in a register.
6. When that test passes (the heading is along the up vector): the heading's y is compared with 0.0 for
   equality, then its z. When either differs from 0.0 the temporary is (1.0, 0, 0); when both are 0.0 it is
   (0, 1.0, 0). 0x00660D10 on the first matrix with (the address of the heading, the address of the
   temporary). The game has one copy of the call for both temporaries.
7. Otherwise: 0x00660D10 on the first matrix with (the address of the heading, the address of the up
   vector at +0xF4).
8. `math::Matrix::Identity` on the second matrix, then `math::Matrix::FillRotateZ` on it with the twist
   angle.
9. 0x006614D0 on the camera-to-world matrix with (the address of the second matrix, the address of the
   first).
10. The fourth row takes the position; the world-to-camera matrix takes a copy and is inverted with
    0x00660F70; the counter goes up by 1; +0xCC becomes 1.

## 3. The compressed quaternion channels

Scarface has four classes made from one template, differing only in how many bytes one key takes: 8, 6, 4
or 3. The 2003 library has only the 8-byte form (four 16-bit values). Their tables: 0x007693A8 (8 bytes),
0x007693C8 (6), 0x007693E8 (4), 0x00769408 (3).

Members, from the game: +0x04 "interpolate", tested as a whole word against 0; +0x0C a memory-block
object, or null; +0x10 the number of keys, an `int`; +0x14 the key frames, an array of signed 16-bit
values; +0x18 the keys. A quaternion here is four floats; the unpack routines fill them in the order they
read the key.

### 3.1 The constructors

0x00671DB0 (8), 0x00671FF0 (6), 0x00672260 (4), 0x006724B0 (3). Two arguments, a key count and a memory
block; the callee removes 8 bytes; returns `this`. No frame.

1. `pure3d::SimpleChannel::SimpleChannel` (0x00670410) with the two arguments.
2. The class's table is stored and +0x18 is set to null.
3. When the memory block (+0x0C) is null: the key count (+0x10) is read; `OperatorNew` is asked for the
   count times the key size. When it gives a block, the compiler's array-construction helper 0x00401A90 is
   called with (the block, the key size, the count, the empty function 0x0046D130) and +0x18 takes the
   block; when it gives null, +0x18 takes null.
4. Otherwise: the member 0x0066DED0 is called on the memory block with (the count times the key size, 3)
   and +0x18 takes its result.

The 2003 source also constructs each key in place after taking memory from the block; a key has nothing to
construct, and nothing of that loop is left. It also sets the channel's data kind in the body; the game's
constructors do not.

### 3.2 Slot 5: the rotation at a frame

0x00671F00 (8), 0x00672130 (6), 0x006725F0 (3). Two arguments, a float frame and a pointer to the result
quaternion; the callee removes 8 bytes. 0x28 bytes of locals: two `int`s (a start index and an end index)
and two quaternions in separate slots.

"Unpack key k into Q" below is the class's unpack member called on the address of key k (the keys' base
plus k times the key size) with the address of Q: 0x00671E70 for the 8-byte form (already matched),
0x006720A0 for the 6-byte form, 0x00672560 for the 3-byte form.

1. The member 0x0066F060 is called with (the frame, the address of the start index, the address of the end
   index). It returns a bool.
2. When it returns true and +0x04 is not 0:
   1. The difference is the frame minus the start key's frame (the 16-bit value converted to float; the
      game loads the converted value and subtracts it from the frame).
   2. When the difference equals 0.0: unpack the start key into the result, and return.
   3. Otherwise: the two frames are subtracted as integers (end minus start), the result is converted to
      float, and the difference is divided by it. The first local quaternion takes the unpacked start key
      and the second the unpacked end key, in that order. Then 0x00662BA0 is called on the result with
      (the address of the first, the address of the second, the quotient): the spherical blend.
3. Otherwise: unpack the start key into the result.

This is the 2003 source step for step.

### 3.3 Unpacking one key in the 6-byte and 3-byte forms

0x006720A0 (6 bytes) and 0x00672560 (3 bytes). Called on the key; one argument, the result; the callee
removes 4 bytes. One word of stack for the integer-to-float conversions.

1. The key's three values, signed 16-bit in the 6-byte form and signed 8-bit in the 3-byte form, are each
   converted to float and multiplied by a constant, and stored in the result's first, second and third
   floats in that order. The constant is 0.0000305185 (the float at 0x007F24EC, one over 32767) for the
   6-byte form and 0.00787402 (the float at 0x007F24F8, one over 127) for the 3-byte form.
2. The fourth float is rebuilt. The sum of squares of the three stored floats is taken first times first,
   then second times second, then third times third, and subtracted from 1.0. The remainder is stored in
   the fourth float. When the remainder is less than 0.0 the fourth float is then set to 0; otherwise it is
   replaced by its square root.

Step 1 is how the 2003 source unpacks its four 16-bit values (the same one-over-32767 constant). Step 2 has
no 2003 counterpart.

## 4. 0x006A4780: `pure3d::PrimGroupStreamed`, display (slot 8)

Also slot 8 of `pure3d::PrimGroupSkinnedStreamed`. No arguments. 0x0C bytes of locals.

Members, from the game: +0x38 a shader wrapper, whose +0x0C is the device shader; +0x3C the primitive type;
+0x4C a vertex-program handle; +0x50 the vertex list, whose +0x08 is the vertex format, +0x0C the vertex
count and +0x10 the index count. The device object is the one whose pointer is at 0x00831684.

1. A local format is the vertex list's format with the bits 0x180 cleared (the matrix-index and weight
   bits).
2. When the vertex-program handle is not 0: the device's slot +0x190 is called with 0x106 to fetch an
   extension; when that is not null, the extension's slot +0x18 is called with the handle.
3. The device shader is read in place: null when +0x38 is null, else the word at +0x0C of it. Its slot
   +0x2C gives the number of passes.
4. For each pass from 0 while less than that number (signed): the count is the index count when that is
   greater than 0 (unsigned), otherwise the vertex list's vertex count. The device's slot +0x80 is called
   with (the device shader, the primitive type, the local format, the count, the pass) and returns a
   stream. This object's slot +0x48 is called with the stream. The device's slot +0x84 is called with the
   stream.
5. When the vertex-program handle is not 0: the extension is fetched again the same way, and when it is
   not null its slot +0x18 is called with 0.

Against the 2003 source: the vertex-program steps were for one console only and are in the PC game too, now
with the null tests; the index count has moved from the prim group into the vertex list; the device
shader's null-checked read is new.

## 5. 0x006A4E00: `pure3d::PrimGroupSkinnedOptimized`, display (slot 8)

No arguments. 0x68 bytes of locals: one saved pointer and an array of 25 floats.

Members, from the game: +0x38 the shader wrapper as in §4; +0x4C the primitive buffer; +0x50 a bone-matrix
list, whose +0x08 is the base of its matrices (0x40 bytes each); +0x54 a palette object holding an array
of `int` bone numbers (begin at +0x08, end at +0x0C).

1. The hardware-skinning object is what 0x0067E810 returns when called on the object whose pointer is at
   0x00831690. Its slot +0x08 is called with no arguments.
2. The matrix count is the palette array's length (end minus begin, in words). The skinning object's slot
   +0x10 is called with it.
3. For each index i below the count: the bone number is the palette's entry i; the matrix is the base plus
   the bone number times 0x40. The skinning object's slot +0x14 is called with (i, the address of the
   matrix). Entry i of the local float array takes the last word of that matrix (the word at +0x3C of it),
   copied as 32 bits. The game reads the palette and the base through the members again on every pass.
4. The skinning object's slot +0x1C is called with (the count, the address of the local array).
5. The device shader is read as in §4 step 3. The skinning object's slot +0x18 is called with (the device
   shader, the primitive buffer).
6. The skinning object's slot +0x0C is called with no arguments.

Against the 2003 source: steps 2, 3 (the matrix call) and 5 are the old routine. The calls of steps 1 and 6
around the work, the per-bone float array and step 4 are new, and the palette holds bone numbers where the
old one held matrix pointers.

## 6. 0x006AF6F0: the vertex list's allocation

Filed under `pure3d::VertexList`; called from one place (0x006B744D). Three arguments: the vertex format,
the vertex count and the index count. The callee removes 12 bytes. 8 bytes of locals.

Vector arrays below are 12 bytes an element. "Constructed" means the block from `OperatorNew` is passed to
the array-construction helper 0x00401A90 with (the block, 12, the count, the empty function 0x0046D130)
when it is not null, and null is stored when it is null. "Plain" means the `OperatorNew` result is stored
as it is.

In order:

1. When the index count is greater than 0 (unsigned): +0x14 takes a plain block of the index count times 2
   bytes.
2. When the format has bit 0x2000: +0x18 (positions) takes a constructed vector array of the vertex count.
3. When it has bit 0x10: +0x1C (normals), the same.
4. When it has bit 0x800: +0x28 (binormals), the same.
5. When it has bit 0x1000: +0x30 (tangents), the same.
6. For each of four texture-coordinate sets, numbered from 0: +0x38 plus four times the number is set to
   null; when the number is less than the format's low four bits (unsigned), it takes a plain block of the
   vertex count times 8 bytes.
7. The number of colour sets is the format shifted right by 15 and masked with 7. For each of two sets:
   +0x48 plus four times the number is set to null; when the number is less than the number of sets, it
   takes a plain block of the vertex count times 4 bytes.
8. When +0x48 is still null and the format has bit 0x20: +0x48 takes a plain block of the vertex count
   times 4 bytes.
9. When the format has bit 0x80: +0x50 (matrix indices) takes a plain block of the vertex count times 4
   bytes.
10. When the format has bit 0x100: +0x54 (weights) takes a plain block of the vertex count times 12 bytes,
    and every element is then set to (1.0, 0, 0). The game's loop does four elements a pass and then the
    rest one at a time, reading +0x54 again before every store.
11. When the format has bit 0x80 or bit 0x100: +0x20 takes a plain block of the vertex count times 12
    bytes; then +0x24 takes one of the same size when bit 0x10 was set, +0x2C when bit 0x800 was set, and
    +0x34 when bit 0x1000 was set.

The members for arrays that are not allocated are not written by this function, except the texture and
colour slots of steps 6 and 7. The format and the count are not stored here.

Against the 2003 source: the order of the arrays (positions, normals, binormals, tangents, colours,
texture coordinates, matrix indices, weights) and the bit tests are the old routine's, with these changes:
the index array and the index-count argument are new; positions are now optional; there are two colour
sets where there were seven; the weights get a starting value; and the second copies of step 11, for
skinned lists, are new.

## 7. 0x00693C20: `pure3d::CompositeDrawable`, set the pose (slot 12)

One argument, the pose; the callee removes 4 bytes.

1. The pose is stored at +0x40 as a counted pointer: when the argument is not null its slot 0 is called;
   when the old value is not null its slot 1 is called; then the argument is stored.
2. When +0x4C is not null: 0x0066DB60 is called on it with the argument.
3. The elements are 8-byte records in an array owned by the shared record at +0x44 (begin at +0x24 of it,
   end at +0x28). Their number is taken as a 16-bit value. For each record whose first word, an element
   object, is not null: that object's slot +0x30 is called with the pose read back from +0x40.

Steps 1 and 3 are the 2003 routine (assign with counting, then pass the pose to every element that
exists). Step 2 is new, and the elements have moved out of the object into the shared record.

## 8. The three prim-group loading routines: 0x006A6C80, 0x006A61A0 and 0x006A7460

Added on a second pass, 13 December 2026. The three are filed under `pure3d::MatrixPaletteList` only because
they store that table when they make a palette. They are members of the prim-group loader. The 2003 library
has the same three jobs: a "streamed" loader, a loader for a software-skinned PC group, and the body of the
general load routine that fills a device primitive buffer. In Scarface the third is a routine of its own
and the general routine (near 0x006A7E53, not on this list) only chooses between the three.

**Verdict for all three: the 2003 skeleton survives; the details have changed.** The loop over sub-chunks,
the chunk numbers the old library already had, the format-bit tests, the "channel must be below the number
of sets" tests, the byte-reversed bone indices and the temporary 16-bit index array are the 2003 code. What
is new is listed in §8.5. Each routine below is described from the game's instructions.

### 8.0 Shared facts

- **The loader** (`this`): +0x08 the shader (reference counted); +0x0C the primitive type; +0x10 a byte
  whose low bit goes into the buffer description; +0x12 a 16-bit kind (§8.1 step 4); +0x14 a word of
  vertex-offset flags; +0x1C the vertex format; +0x20 the vertex count; +0x24 the index count; +0x28 a
  word copied into the buffer description.
- **Arguments**, the same five for all three; the callee removes 0x14 bytes: (A1, a value handed on to
  0x006838D0 and 0x006839E0; the chunk file; A3, handed on to 0x006839E0; the bone-matrix list, a
  reference-counted object whose count is at +0x1C, or null; A5, a name or null). None of the three sets a
  return value.
- **The chunk file:** 0x006EB110 is "more sub-chunks remain" (bool); 0x006EB150 enters the next sub-chunk
  and returns its number; 0x006EB300 leaves it; 0x006EB350 returns the current number again. 0x004494E0
  reads one 32-bit value and returns it; 0x00449540 reads three floats to an address; 0x00449520 reads one
  float and returns it on the floating-point stack. The raw read is 0x006EB050 on the object at +0x284 of
  the file, with (destination, element count, 4, 1); 0x0047BF90 on the file with (destination, byte count,
  1) reads bytes.
- **Two counts worked out first, in every routine:** the number of colour sets is 1 when the format has
  bit 0x20; otherwise, when it has bit 0x4000, bits 15 to 17 of the format; otherwise 0. The number of
  texture-coordinate sets is the low four bits of the format.
- **The switch:** a chunk number above 0x1001C goes to the "high" tests; equal to 0x1001C is its own case;
  otherwise 0x10003 is subtracted and values 0 to 19 go through a 20-entry jump table (0x006A7408,
  0x006A6C28 and 0x006A7B78 for the three routines). Numbers the table sends straight to "leave the
  sub-chunk": 0x10009 and 0x1000E to 0x10014 in the streamed and PC-skin routines; 0x10009 and 0x1000E to
  0x10011 in the buffered one.
- **Registering the group:** 0x006838D0 on the loader with (A1, the group). **Chunk 0x00121204:**
  0x006839E0 on the loader with (A1, the file, A3).
- **The vertex-program extension** is the object returned by slot +0x190 of the object at 0x00831684 with
  0x106. On it: slot +0x10 with (the shader's type name, the pointer at +0x0C of the shader; a bool) asks
  whether a program exists; slot +0x08 with (that name, the primitive type, a format, a value, a bool)
  returns a handle; slot +0x14 with (a primitive buffer, a handle) attaches it.
- **Making a palette** (chunk 0x1000D, same code in all three): one value N is read; a new
  `pure3d::MatrixPaletteList` of 0x14 bytes comes from `OperatorNew` and is built in place (+0x04 zero, the
  table 0x0076C29C, +0x08 and +0x0C zero; null when the allocation failed); its array at +0x08 is sized to
  N; N 32-bit bone numbers are read one at a time into the array. Then the bone-matrix list argument gets a
  reference (slot 0) when it is not null, the group's old list is released (slot 1) when not null, and the
  argument is stored; the same three steps follow for the new palette. The stores are +0x54 and +0x58 in
  the streamed skinned group, +0x50 and +0x54 in the other two.
- **Bounds chunks**, the same in all three: 0x10003 reads three floats to +0x10 of the group and three to
  +0x1C; 0x10004 reads three floats to +0x28 and one float to +0x34.

### 8.1 0x006A6C80 (2,008 bytes): the streamed loader

0x5C bytes of locals; no exception frame.

1. The two counts of §8.0.
2. When the bone-matrix list is not null and its count is above 0: a block of 0x5C bytes from 0x006E97D0;
   when it is not null, `pure3d::PrimGroupStreamed::PrimGroupStreamed` with (the format, the vertex count,
   the index count), then the table 0x0076C1BC and zero at +0x54 and +0x58. This is the skinned group, kept
   in a second local as well. Otherwise: a block of 0x54 bytes and the same constructor; the second local
   stays null.
3. The group's slot +0x28 with the loader's shader. +0x3C of the group takes the primitive type.
4. The 16-bit kind at +0x12 of the loader:
   - **1:** a wrapper of 0x54 bytes (0x006E97D0) is built by 0x006A5350 with the group. A vertex-offset
     list of 0x30 bytes (`OperatorNew`) is built by 0x006AF480 with the vertex count; it is stored at +0x50
     of the wrapper and given a reference. +0x48 of the wrapper takes the loader's +0x14. Then, by the bits
     of +0x14: bit 0x10, 0x006AF4C0 on the list; bit 0x20, 0x006AF510; for i from 0 to 3, when bit
     (1 shifted left by i) is set, 0x006AF560 with i; for i from 0 to 1, when bit (0x40 shifted left by i)
     is set, 0x006AF5C0 with i. Then 0x006AE7D0 on the list. The wrapper is what gets registered. The
     wrapper pointer is not tested before use.
   - **2:** +0x48 of the group takes the loader's +0x14; the group is registered.
   - **anything else:** a new shader of 0x18 bytes (0x006E97D0) is built by `pure3d::Shader::Shader` with
     ("error", 0) and given a reference; the loader's old shader is released; the loader's +0x08 takes the
     new one; the group's slot +0x28 is called with it; the group is registered.
5. The extension of §8.0. When it is not null and its slot +0x10 with (the shader's type name, 0) is true:
   +0x4C of the group takes its slot +0x08 with (the type name, the primitive type, the format with bits
   0x180 cleared, 0, 0).
6. A local **list** is the group's vertex list, the pointer at +0x50 of the group.
7. While sub-chunks remain, enter one and switch on its number:
   - **0x10003, 0x10004:** the bounds of §8.0.
   - **0x10005 (positions),** only when the format has bit 0x2000: a count is read; then count times three
     floats are read in ONE call into the list's array at +0x18. Then, when the format has bit 0x80 and
     the list's pointer at +0x20 is not null: (the list's +0x0C times 12) bytes are copied from +0x18's
     array to +0x20's, a block copy expanded in place.
   - **0x10006 (normals),** bit 0x10: a count, then count times three floats in one call into +0x1C.
   - **0x10016,** bit 0x800: the same into +0x28. **0x10015,** bit 0x1000: the same into +0x30.
   - **0x10008 (colours),** bit 0x20: a count, then count 32-bit values in one call into +0x48.
   - **0x10007 (texture coordinates),** only when the low four format bits are not 0: a count and a
     channel are read; when the channel is below the number of sets (unsigned), count times two floats are
     read in one call into the array at +0x38 plus four times the channel.
   - **0x1000A (indices):** a count; then one 32-bit value is read per index and its low 16 bits stored
     into the array at +0x14.
   - **0x1000C (weights),** bit 0x100: a count; then three floats per vertex, one call each, into the
     array at +0x54 at 12 bytes a vertex.
   - **0x1000B (bone indices),** bit 0x80: a count; per vertex one 32-bit value is read and its four bytes
     stored highest first into the array at +0x50 at four bytes a vertex. The game reads the list's
     pointer again before each byte store.
   - **0x1000D (palette),** bit 0x80: §8.0, on the skinned group.
   - **0x1001C (extra colour sets),** bit 0x4000: a count and a channel are read; when the channel is
     below the number of colour sets, count 32-bit values are read in one call into the array at +0x48
     plus four times the channel.
   - **0x00121204:** §8.0.
   Then leave the sub-chunk.

### 8.2 0x006A61A0 (2,776 bytes): the loader that fills a primitive buffer

0xE0 bytes of locals; no exception frame.

1. The two counts of §8.0.
2. When the bone-matrix list is not null and its count is above 0: 0x58 bytes from 0x006E97D0 and
   `pure3d::PrimGroupSkinnedOptimized::PrimGroupSkinnedOptimized` with (the format, the vertex count); kept
   in a second local too. Otherwise: 0x50 bytes, and the plain optimised group's constructor expanded in
   place: `pure3d::DrawablePrimitive::DrawablePrimitive`; +0x38 and +0x3C zero; +0x40 the format; +0x44 the
   vertex count; +0x48 −1; the table 0x0076C0DC; +0x4C zero.
3. The group's slot +0x28 with the shader; +0x3C takes the primitive type; the group is registered (§8.0).
4. A local **buffer description** is filled. Read from the stores, relative to its start: two zero words;
   a name field of 0x18 bytes of which only the first eight are written, seven spaces and a terminator
   (as single bytes: the fourth, third, second and first, then the fifth to the eighth); four zero words; the format; the vertex count; the
   index count; a zero word; a word that step 5 fills; then a byte holding the primitive type and a flag
   byte in which bits 1 and 2 are cleared and bit 0 is set. When A5 is not null, 0x0046D160 is called on
   the name with A5.
5. Bit 1 of the flag byte is made equal to the low bit of the loader's byte +0x10. The word left open
   takes the loader's +0x28.
6. The primitive buffer is slot +0x2C of the device (the object at 0x0083167C) with the description's
   address. It gets a reference when not null; the group's old buffer (+0x4C) is released when not null;
   the new one is stored at +0x4C.
7. The extension of §8.0. A local bool **skinned** is "the bone-matrix list is not null". When the
   extension is not null and its slot +0x10 with (the shader's type name, skinned) is true, and either bit
   0x02 of the byte at +0x16 of the shader is clear or the format has bit 0x10: the handle is slot +0x08
   with (the type name, the primitive type, the format, 1, skinned), and slot +0x14 is called with (the
   buffer, the handle).
8. While sub-chunks remain, enter one and switch. "A stream pass" below means: a count is read with
   0x004494E0; the buffer's slot +0x10 gives a stream; for each element the data is read into a local, a
   stream slot is called with it, and then the stream's slot +0x60 (next vertex); afterwards the buffer's
   slot +0x14 is called with the stream. Each kind of element has its own local for the read.
   - **0x10003, 0x10004:** the bounds of §8.0.
   - **0x10005 (positions),** bit 0x2000: a stream pass with three floats and stream slot 0 with (x, y,
     z), but WITHOUT the "next vertex" call.
   - **0x10006 (normals),** bit 0x10: three floats, slot +0x04.
   - **0x10016,** bit 0x800: three floats, slot +0x24. **0x10015,** bit 0x1000: three floats, slot +0x28.
   - **0x10008 (colours),** bit 0x20: one 32-bit value, slot +0x2C with (the value, 0).
   - **0x10007 (texture coordinates),** low four bits not 0: a count and a channel are read with
     0x004494E0; when the channel is not below the number of sets the case ends without locking;
     otherwise a stream pass with two floats and slot +0x34 with (u, v, the channel).
   - **0x1000A (indices):** a count N; a temporary block of 2N bytes from `radMemoryAlloc` with (1, 2N);
     N 32-bit values are read and their low 16 bits stored; the buffer's slot +0x24 with (the block, N);
     `FreeMemory` with the block.
   - **0x1000C (weights),** bit 0x100: three floats, slot +0x48.
   - **0x1000B (bone indices),** bit 0x80: one 32-bit value, slot +0x44 with its four bytes, the highest
     byte first.
   - **0x1000D (palette),** bit 0x80: §8.0, on the skinned group of step 2.
   - **0x1001C (extra colour sets),** bit 0x4000: a count and a channel are read with the raw read; when
     the channel is below the number of colour sets, a stream pass with one 32-bit value and slot +0x2C
     with (the value, the channel).
   - **0x10022,** only when the format has bit 0x100000: a count by the raw read, then a stream pass with
     three floats and slot +0x1C. **0x10023,** same bit: slot +0x20.
   - **0x10012 and 0x10014 (a memory image of vertices):** three values are read with 0x004494E0; the
     second is P and the third is S. The buffer's slot +0x34 with (the current chunk number from
     0x006EB350, P); its slot +0x2C with S gives an address; S bytes are read there (0x0047BF90 with
     (the address, S, 1)); its slot +0x30. The two table entries are two copies of the reading part that
     join before the slot +0x34 call.
   - **0x10013 (a memory image of indices):** the same three reads and the slot +0x34 call; slot +0x1C
     gives the address; S bytes are read; slot +0x20 with the loader's index count.
   - **0x00121204:** §8.0.
   Then leave the sub-chunk. The constant 0x100000 is reloaded into a register at the top of every pass.
9. After the loop (also when it never ran): the buffer's slot +0x18.

### 8.3 0x006A7460 (1,896 bytes): the software-skinned PC loader

0x6C bytes of locals; no exception frame.

1. The two counts of §8.0.
2. A block of 0x5C bytes from 0x006E97D0 and `pure3d::PrimGroupSkinnedPC::PrimGroupSkinnedPC` with (the
   format, the vertex count, the index count); null when the allocation failed, and not tested again.
3. The group's slot +0x28 with the shader; +0x3C takes the primitive type; +0x48 takes the loader's
   +0x14; the group is registered.
4. The buffer description as in §8.2 step 4, with two differences: the format stored in it has bits 0x180
   cleared, and bit 1 of the flag byte is cleared outright. Its open word takes the loader's +0x28. The
   name is set from A5 when A5 is not null.
5. The primitive buffer is made, referenced and stored at +0x4C as in §8.2 step 6. The game keeps the
   buffer pointer in A5's stack slot from here on.
6. The extension: when it is not null and slot +0x10 with (the type name, skinned) is true, the handle is
   slot +0x08 with (the type name, the primitive type, the masked format, 1, skinned) and slot +0x14 is
   called with (the buffer, the handle). There is no test of the shader's +0x16 here.
7. A local **list** is the pointer at +0x58 of the group.
8. While sub-chunks remain, enter one and switch. Every vertex case reads its count with 0x004494E0 and
   then reads ONE ELEMENT PER CALL straight into the list's array (the streamed loader reads the whole
   array in one call):
   - **0x10003, 0x10004:** the bounds of §8.0.
   - **0x10005,** bit 0x2000: three floats each into +0x18's array. **0x10006,** bit 0x10: into +0x1C's.
     **0x10016,** bit 0x800: into +0x28's. **0x10015,** bit 0x1000: into +0x30's.
   - **0x10008,** bit 0x20: one 32-bit value each into +0x48's array.
   - **0x10007,** low four bits not 0: a count and a channel; when the channel is below the number of
     sets, two floats each into the array at +0x38 plus four times the channel.
   - **0x1000A:** the temporary 16-bit block exactly as in §8.2, handed to the buffer's slot +0x24.
   - **0x1000C,** bit 0x100: three floats each into +0x54's array.
   - **0x1000B,** bit 0x80: byte-reversed into +0x50's array as in §8.1.
   - **0x1000D,** bit 0x80: §8.0.
   - **0x1001C,** bit 0x4000: a count and a channel by the raw read; when the channel is below the number
     of colour sets, one 32-bit value each into the array at +0x48 plus four times the channel.
   - **0x00121204:** §8.0.
   Then leave the sub-chunk.
9. After the loop: the number of palette entries is (the palette's +0x0C minus its +0x08), shifted right
   by 2 (arithmetic), the palette being the group's +0x54. The buffer's slot +0x10 gives a stream. When
   the number is not 0, 0x006B7570 is called on the list with (the stream, the group's +0x50, the group's
   +0x54); when it is 0, with (the stream, 0, 0). Then the buffer's slot +0x14 with the stream. The game
   has two copies of this ending, one for each case.

### 8.4 Stack and shape notes

- In all three, `this` is saved in a stack slot and reloaded from it inside the cases; the group and the
  skinned group are separate locals.
- Every count, channel and element read has its own stack local; they are not shared between cases.
- §8.1 and §8.3 pass the destination address computed from the list each time round a loop; §8.1's
  one-call reads compute (count times 3) or (count times 2) with an address calculation, not a multiply.
- The palette's array is sized by 0x00468D60 with (N, the address of a zero local) in §8.1 and by
  0x004242F0 with N in §8.2 and §8.3.

### 8.5 What differs from the 2003 routines

- Streamed: the whole-array reads replace per-vertex loops; the skinned copy of positions is a block copy
  into a second array of the list; weights are not preset to (1, 0, 0) here (the list's allocation does
  it, §6); the kind word, the vertex-offset wrapper and the "error" shader replacement are new; the
  vertex-program handle is taken on PC too.
- Buffered: the buffer is made once before the loop from a description with a name, not lazily at the
  first vertex chunk; there are no temporary positions for deformation; chunks 0x10015, 0x10016, 0x1001C,
  0x10022, 0x10023 and 0x00121204 and the bounds chunks are handled; the instance-information chunk is
  not; the palette is a list of bone numbers held by reference, with the bone-matrix list held beside it.
- PC skin: the 2003 routine keeps its own per-vertex records; here the data goes into the shared vertex
  list and one call (0x006B7570) writes the buffer after the loop.
- The assertions on counts leave nothing.

## 9. 0x006A4100: `pure3d::Language`, constructor (changed)

The counterpart is the front-end library's language class, not the drawing library. Its members map
across: a language letter (+0x0C here), a modulo (+0x10), a string count (+0x14), an array of hashes
(+0x18), an array of offsets (+0x1C) and a text buffer of 16-bit characters (+0x20). The 2003 constructor
takes only a name and leaves the arrays null for the loader to fill; Scarface's takes (a name, a string
count, a buffer size in bytes) and allocates in the constructor, so only the member roles carry over.

What the game does, for the record: `pure3d::Entity::Entity`; the table 0x0076BE08; +0x0C is set to 0 (the
2003 one starts as a space); +0x10, +0x18, +0x1C and +0x20 are set to 0 and +0x14 to the string count;
when the name is not null, 0x006683C0 is called on +0x08 with it; then two blocks of the string count
times 4 bytes are taken with `OperatorNew` and filled with zero, for +0x18 and +0x1C; then a block of the
buffer size rounded down to an even number is taken for +0x20, and the buffer size as given, not rounded,
is filled with zero. The callee removes 12 bytes.

## 10. What to check first when building

- §1 to §3 are small and certain; the 2003 source gives their statement order.
- §2: write the update so that the flag is set after the conditional block, not inside it.
- §3: the four channel classes are one template; the 8-byte unpack routine is already matched and shows
  the shape the 6-byte and 3-byte ones follow before their extra step.
- §6: the vector arrays that go through the array-construction helper are the first four only.
