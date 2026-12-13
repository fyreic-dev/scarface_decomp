# SPEC-100: graphics backend, part A: the base context, the Direct3D context, device, display, textures, primitive buffers and streams (54 open PC functions)

Written by a reading session (examiner), separate from the writing session.
**Outside material: the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's computer
(marked `hnr-src-2003`).** Read there: the graphics library's device-interface folder — the shared base
(context, shader, line font), the PC Direct3D back end (context, device, display, texture, primitive buffer,
primitive stream, state cache, the shader base, the error shader, the shader set-up file) and, for comparison,
the Xbox back end's context, device, display, texture and primitive files.
Every step below was read again in the PC 1.00.2 game at the addresses given and says what the game does. No
code was compiled for this page; nothing here is confirmed by a match. No name from the 2003 tree appears
below: classes carry Scarface's own run-time type names, everything else is an address.

[SPEC-014](SPEC-014-engine-functions-and-public-libraries.md) §2 already describes the context's state stacks
on the Xbox; this page refers to it and does not repeat it. SPEC-013 gives the 2003 build settings.

## 0. What the comparison shows

- **Scarface's PC back end descends from the 2003 PC back end, not from the Xbox one.** The texture-format
  preference table (§5.3), the device's display enumeration (§4.2), the ring of stream vertex buffers (§7)
  and the window handling all follow the PC files. Where the Xbox file differs from the PC file, the game
  agrees with the PC file.
- **It has been moved from Direct3D 8 to Direct3D 9.** The device's method slots are the version-9 ones
  (begin scene +0xA4, clear +0xAC, set transform +0xB0, set viewport +0xBC, get viewport +0xC0, set render
  state +0xE4, get render state +0xE8, set texture +0x104, set texture-stage state +0x10C, draw primitive
  +0x144, draw indexed primitive +0x148, draw primitive from memory +0x14C, set vertex declaration +0x15C,
  set flexible vertex format +0x164, set vertex shader +0x170, get vertex shader +0x174, set stream source
  +0x190, set indices +0x1A0, set pixel shader +0x1AC, get pixel shader +0x1B0, set render target +0x94, get
  render target +0x98, set depth surface +0x9C, get depth surface +0xA0, get creation parameters +0x24).
- **Checked results are dropped.** Where the 2003 source wraps a Direct3D call in its "verify" macro, the game
  passes the call's result to the empty function 0x005E1BB0 (one argument, caller cleans up). Where the
  source has no macro, the result is ignored. The steps below say "checked" for the first kind.
- **Statistics are compiled out.** None of the per-call counters of the 2003 source is left, except the
  frame number and frame time in the base context.
- **Asserts are compiled out.**

### 0.1 Layouts used (all read from the game)

**The base context** (`pure3d::pddiBaseContext`, table 0x007683FC; `pure3d::d3dContext`, table 0x00767A3C):

| Offset | Holds |
| :--- | :--- |
| +0x0C, +0x4C | two 4×4 matrices, both set to identity by the constructor (not in the 2003 class) |
| +0xCC | a third 4×4 matrix, set to identity at the end of the constructor |
| +0x110 | the display |
| +0x114 | the device |
| +0x118 | frame number (unsigned) |
| +0x11C | "inside a frame", a 32-bit 1 or 0 |
| +0x124 … +0x134 | five matrix-stack pointers (model-view, then four texture stacks) |
| +0x138 … +0x15C | the five state stacks and five current-state pointers (SPEC-014 §2.1) |
| +0x160 | an array of floats, the statistics: [0] frame number, [1] frame time in milliseconds |
| +0x200 | the line-font object (4 bytes: a pointer back to the context) |
| +0x204 | bool: show the statistics overlay |
| +0x205 | bool: do not count primitives |
| +0x208, +0x20C, +0x20D, +0x210 | cleared by the constructor; +0x20C, when true, makes "set the viewport" do nothing |

A matrix stack (`pure3d::pddiMatrixStack`, table 0x00768638; base `pure3d::pddiStack<math::Matrix>`, table
0x007683F4) is 0x10 bytes: table, +0x04 capacity, +0x08 index of the top, +0x0C the array of 0x40-byte
matrices.

**The view state** (current pointer at +0x14C): +0x04 clear colour, +0x08 clear depth, +0x0C clear stencil,
+0x10 projection mode (0 perspective, 1 orthographic, 2 device), +0x14 the view window (left, top, right,
bottom), +0x24 the camera (near, far, field of view, aspect).

**One light** (the lighting state, current pointer at +0x154, holds eight of 0x7C bytes starting at its
+0x04). With L the light's start: L+0x00 position (x, y, z, 1.0), L+0x20 direction (x, y, z, 0), L+0x40 red,
L+0x44 green, L+0x48 blue as floats, L+0x50 intensity as a float, L+0x54 one more float from the
description, L+0x58 three attenuation floats, L+0x64 the two cone angles and the fall-off, L+0x70 the type,
L+0x74 the colour, L+0x78 a bool "enabled".

**The Direct3D context** adds: +0x214 a counter raised after a device reset, +0x218 the state cache, +0x21C
the display (typed), +0x228 the default shader, +0x230 the Direct3D device, +0x238 a viewport record (x, y,
width, height, …), +0x250 the list of usable texture formats ended by −1, +0x2D0 the primitive stream,
+0x4E0 a bool "a light has changed", +0x4F4 … +0x534 extension objects (§2.5), +0x538 a bool "clear by
drawing a rectangle", +0x544 a bool with four floats at +0x548 … +0x554 (§2.7).

## 0.2 Triage of the 54 functions

"Explained" means the 2003 source, read against the game's instructions, accounts for what the game does,
with the differences stated in the section. "Changed" means a 2003 counterpart exists but the game's code is
clearly different. "No counterpart" means nothing in the 2003 libraries matches.

| Address | Size | Filed under | What it is | Verdict | § |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x0065ACC0 | 298 | `pddiBaseContext` | constructor | explained | 1.1 |
| 0x0065A430 | 515 | `pddiBaseContext` | slot 121: build the matrix stacks | explained | 1.2 |
| 0x00658E10 | 79 | `pddiBaseContext` | slot 4: begin the frame | explained | 1.3 |
| 0x00658D90 | 124 | `pddiBaseContext` | slot 126: draw the statistics overlay | explained (shortened) | 1.4 |
| 0x0065A0B0 | 86 | `pddiBaseContext` | slot 24: push a matrix stack and load | explained | 1.5 |
| 0x0065A110 | 118 | `pddiBaseContext` | slot 25: push a matrix stack and multiply | explained | 1.5 |
| 0x00659450 | 303 | `pddiBaseContext` | slot 45: set a whole light | explained | 1.6 |
| 0x00659660 | 211 | `pddiBaseContext` | slot 50: set a light's colour | explained | 1.6 |
| 0x00659840 | 119 | `pddiBaseContext` | slot 54: set a light's direction | explained | 1.6 |
| 0x0065AB20 | 409 | `pddiBaseContext` | slot 98: push the state stacks | explained; SPEC-014 §2.2 | 1.7 |
| 0x0065A2D0 | 93 | `pddiBaseContext` | the view state's assignment (compiler-made) | explained; SPEC-014 §2.1 | 1.7 |
| 0x00659200 | 222 | `pddiBaseContext` | slot 38: draw a string | explained, with changes | 1.8 |
| 0x006592E0 | 113 | `pddiBaseContext` | slot 39: begin a run of strings | no counterpart (built from §1.8) | 1.9 |
| 0x0065F380 | 651 | `pddiBaseContext` | the line font's print | explained | 1.10 |
| 0x0065F630 | 540 | `pddiBaseContext` | the line font's print into the open run | no counterpart (a copy of §1.10) | 1.10 |
| 0x0064F940 | 156 | `d3dContext` | slot 4: begin the frame | explained | 2.1 |
| 0x0064B490 | 226 | `d3dContext` | set the viewport | explained | 2.2 |
| 0x0064B5E0 | 85 | `d3dContext` | slot 32: begin primitives | explained | 2.3 |
| 0x0064B650 | 237 | `d3dContext` | slot 34: draw a primitive buffer | explained, with additions | 2.3 |
| 0x0064BC30 | 227 | `d3dContext` | slot 104: set the render target | explained | 2.4 |
| 0x0064BE30 | 284 | `d3dContext` | slot 100: get an extension | explained | 2.5 |
| 0x0064FF10 | 1,155 | `d3dContext` | slot 12: clear | plain path explained; rectangle path changed | 2.6 |
| 0x0064FA20 | 1,249 | `d3dContext` | slot 130: set up the projection | explained, with an addition | 2.7 |
| 0x0064AC70 | 1,340 | `d3dDevice` | the context's "initialise" (a `d3dContext` member) | explained | 2.8 |
| 0x00657C20 | 271 | `d3dContext` | the stream's "begin" (a `d3dPrimStream` member) | explained, with additions | 7.1 |
| 0x00702F70 | 107 | `d3dDevice` | destructor | explained | 4.1 |
| 0x00703020 | 728 | `d3dDevice` | slot 4: list the displays | explained | 4.2 |
| 0x007033A0 | 183 | `d3dDevice` | slot 10: make a texture | explained | 4.3 |
| 0x00704770 | 346 | `d3dDevice` | install the shader types (a plain function) | explained; the list is Scarface's | 4.4 |
| 0x00652AB0 | 135 | `d3dDevice` | make a shader by name (static of `pddiBaseShader`) | explained | 3.1 |
| 0x006529A0 | 96 | `pddiBaseShader` | slot 9: set a vector parameter | explained | 3.2 |
| 0x006524F0 | 140 | `d3dShader` | constructor | explained; the values are Scarface's | 3.3 |
| 0x00704920 | 226 | `d3dErrorShader` | slot 15: set up the pass | explained | 3.4 |
| 0x00655870 | 228 | `d3dDevice` | pick a pixel format (a file-local helper of the texture file) | explained | 5.3 |
| 0x00655B50 | 747 | `d3dDevice` | the texture's "create" (a `d3dTexture` member) | explained | 5.4 |
| 0x00655E40 | 655 | `d3dDevice` | the texture's "create volume" (a `d3dTexture` member) | explained | 5.5 |
| 0x00656220 | 257 | `d3dTexture` | constructor from the context | explained | 5.1 |
| 0x00655960 | 267 | `d3dTexture` | constructor from the context and an existing texture | explained | 5.1 |
| 0x006560E0 | 182 | `d3dTexture` | slot 13: lock a level | explained | 5.2 |
| 0x00703FF0 | 119 | `d3dDevice` | the buffer's "create" (a `d3dPrimBuffer` member) | explained | 6.1 |
| 0x00703A00 | 138 | `d3dPrimBuffer` | slot 4: lock the vertices | explained | 6.2 |
| 0x00703690 | 276 | `d3dPrimBuffer` | the buffer stream's "set the base pointer" (a `d3dPrimBufferStream` member) | explained | 6.3 |
| 0x00703C60 | 322 | `d3dPrimBuffer` | slot 15: draw | explained | 6.4 |
| 0x007040A0 | 263 | `d3dPrimBufferStream` | slot 1: write a normal | explained | 6.5 |
| 0x00703DE0 | 411 | `d3dPrimBufferStream` | re-base the stream after a device reset | no counterpart; described | 6.6 |
| 0x00657D30 | 251 | `d3dPrimStream` | slot 15: reset (lock the next buffer) | explained | 7.2 |
| 0x00657E40 | 356 | `d3dPrimStream` | slot 16: flush | explained | 7.3 |
| 0x00654130 | 454 | `d3dDisplay` | constructor | explained, with changes | 8.1 |
| 0x00654320 | 677 | `d3dDisplay` | slot 4 (four arguments) | changed: not written up | 8.2 |
| 0x006545D0 | 1,335 | `d3dDisplay` | slot 10: initialise the display from a record | changed: not written up | 8.2 |
| 0x00653190 | — | `d3dDisplay` | slot 20: swap the buffers | changed: not written up | 8.2 |
| 0x00654B20 | 433 | `d3dDisplay` | release what a device reset invalidates | no counterpart | 8.2 |
| 0x00654CE0 | 1,178 | `d3dDisplay` | re-create it after the reset | no counterpart | 8.2 |
| 0x00653560 | 2,695 | `d3dDisplay` | classify the video card from its identifier | no counterpart | 8.2 |

Counts: 45 explained and written up (two of them only by reference to SPEC-014; §5.5 was completed in a later
re-read from the game); 3 changed and not written up; 6 with no counterpart, of which 3 are described (§1.9, the second
function of §1.10, §6.6) and 3 are not (§8.2). No public-library code is on this list.

---------------------------------------------------------------------------------------------------

## 1. The base context (`pure3d::pddiBaseContext`)

### 1.1 0x0065ACC0: constructor

`(display, device)`; the callee removes 8 bytes; returns `this`. No exception frame.

1. `pure3d::pddiObject::pddiObject`. The table 0x007683FC.
2. The matrices at +0x0C and +0x4C are each copied, 16 words, from the constant identity matrix at
   0x007F1BF0.
3. Stores of zero: +0x114, +0x200, the bytes +0x204, +0x205, +0x20C and +0x20D, and +0x210.
4. +0x110 takes the display; its virtual slot 0 (add a reference) is called. +0x114 takes the device; its
   slot 0 is called.
5. The 0x48 bytes from +0x118 are cleared (18 words).
6. 0x0065A430 (§1.2), then 0x0065AA00 (the state stacks, already matched), both as direct calls.
7. The line font: `OperatorNew` of 4 bytes; when it succeeds, the constructor 0x006ECD80 with `this` (it
   stores its one argument; the address is shared with other identical functions); the result or null goes
   to +0x200.
8. Fourteen statistics are zeroed, in this order: +0x190, +0x194, +0x1D0, +0x1D4, +0x1D8, +0x1DC, +0x1E0,
   +0x1E4, +0x1E8, +0x1EC, +0x1F0, +0x1F4, +0x1F8, +0x1FC.
9. 0x00658C80 (reset the per-frame statistics, already matched).
10. +0x208 is set to 0 and `math::Matrix::Identity` is called on +0xCC.

Against 2003: the same shape (references, clear the state block, the two builders, the font, the statistics,
the reset). The three matrices, the bytes at +0x20C and +0x20D and the words at +0x208 and +0x210 are new, and
the two "show statistics" and "do not count" flags are now cleared before the references are taken.

### 1.2 0x0065A430: build the matrix stacks (slot 121)

No arguments. No exception frame. Five times over, for the pointers +0x124 (capacity 32) and +0x128, +0x12C,
+0x130, +0x134 (capacity 2 each):

1. `OperatorNew` of 0x10 bytes. When it fails the pointer member is set to null and the next one follows.
2. The matrix stack's constructor is expanded in place: the base table 0x007683F4 is stored; the array is
   `OperatorNew` of (capacity × 0x40) bytes — 0x800 or 0x80; +0x0C takes it; +0x08 (top) is 0; +0x04 takes the
   capacity; the table 0x00768638 is stored; then a loop from 0 while the counter is less than the capacity
   read back from +0x04 calls `math::Matrix::Identity` on each element. The loop's body runs before its first
   test (the capacity is a constant that is not 0).
3. The pointer member is stored.

The last stack's two outcomes each have their own function ending. In 2003 this member was not virtual.

### 1.3 0x00658E10: begin the frame (slot 4)

1. The frame number (+0x118) goes up by 1 and "inside a frame" (+0x11C) becomes 1 (the increment is written
   first).
2. Statistic [0] (+0x160) takes the frame number converted from unsigned to float (the conversion adds 2³²
   when the value read as signed is negative).
3. Statistic [1] (+0x164) takes the float returned by the context's slot 128 (+0x200, "end timing").
4. The context's slot 127 (+0x1FC, "begin timing") is reached by a tail jump.

The 2003 function is the same four statements; the per-frame statistics reset that follows them there only
exists when statistics tracking is compiled in, and the game does not have it.

### 1.4 0x00658D90: draw the statistics overlay (slot 126)

A local buffer of 128 characters. The C library's formatted print (import at 0x0072F200) writes into it with
the format "%.2fms (%2.0ffps)" and two doubles: the frame time (+0x164), and 1000.0 divided by the frame time
(the quotient is computed first). Then the context's slot 38 (§1.8) is called twice: with (the buffer, 10, 25,
the colour 0xFF141414, 1.0) and with (the buffer, 9, 24, 0xFF969696, 1.0).

Against 2003: the non-tracking variant there keeps a running average over 128 frames in function statics and
prints four numbers; none of that is in the game. The positions 10/25 and 9/24 are those of the tracking
variant.

### 1.5 0x0065A0B0 and 0x0065A110: push a matrix stack and load, or multiply (slots 24 and 25)

Both take `(stack number, a matrix pointer)`; the callee removes 8 bytes.

1. The stack is the pointer at +0x124 + number × 4. Its "push" is expanded in place: the top index goes up by
   1, and the new top element is copied (16 words) from the element below it.
2. Slot 24: the stack pointer is read again and the top element is overwritten with the argument matrix (16
   words).
   Slot 25: the stack pointer is read again; 0x006614D0 is called on a local 0x40-byte matrix with (the
   argument matrix, the address of the top element), and the local is then copied over the top element.
3. The context's slot 129 (+0x204, load the hardware matrix) with the stack number.

These are the 2003 functions with the stack's small members expanded.

### 1.6 The lights: 0x00659450, 0x00659660, 0x00659840 (slots 45, 50, 54)

All three do nothing when the light number is 8 or more (signed compare). L is the light's start (§0.1). The
last step of each is the context's slot 131 (+0x20C, set up the hardware light), which in the game takes
**two** arguments: the light number and one more value.

**Intensity**, expanded in place wherever a colour is stored: with r, g, b the colour's bytes (bits 16–23,
8–15, 0–7), it is ((r × 76) shifted right 8) + ((g × 149) shifted right 8) + ((b × 29) shifted right 8), each
product shifted separately (arithmetic shifts), converted to float. The game sums the green and red terms
first and adds blue last in slot 45, and sums blue and green first and adds red last in slot 50.

**Slot 45, `(number, description, extra)`, removes 12 bytes.** From the description record: the byte at +0x00
to L+0x78; +0x04 to L+0x70; +0x08 to L+0x74. Red, green and blue floats are then formed from the colour just
stored at L+0x74 (bytes +0x76, +0x75 and the low byte) into L+0x40, L+0x44, L+0x48, and the intensity into
L+0x50. Then +0x0C, +0x10, +0x14 to L+0x00 … L+0x08 with 1.0 at L+0x0C; +0x18, +0x1C, +0x20 to L+0x20 …
L+0x28 with 0 at L+0x2C; +0x24, +0x28, +0x2C to L+0x58, L+0x5C, L+0x60; +0x30, +0x34, +0x38 to L+0x64, L+0x68,
L+0x6C; +0x3C to L+0x54. Slot 131 with (number, the third argument).

**Slot 50, `(number, colour)`, removes 8 bytes.** L+0x74 takes the colour. The lighting-state pointer is read
from the context again before each of the four float stores (red, green, blue, intensity). Slot 131 with
(number, 0).

**Slot 54, `(number, vector pointer)`, removes 8 bytes.** The vector is copied to a local, then to L+0x20 …
L+0x28, with a fourth word 0 written through a second local. Slot 131 is reached by a tail jump after the two
argument slots are rewritten to (number, 1).

Against 2003: the same statements. New in the game: the fourth components (1.0 and 0), the float at L+0x54
copied from the description's +0x3C, and the second argument of slot 131 (and the third of slot 45).

### 1.7 0x0065AB20 (slot 98) and 0x0065A2D0

Slot 98 is the "push" of SPEC-014 §2.2, with the same five blocks in the same order and the mask read once
into a byte register. PC details: the render-state push is a call to the out-of-line 0x0065A7A0 on the stack
(already matched); the view-state push is in place and calls 0x0065A2D0 with the address of the element below
the new top (new top minus 0x34); the lighting push is in place and calls 0x0065A330 (already matched) with
(new top minus 0x3EC); fog and stencil are wholly in place. The element sizes are those of SPEC-014 §2.1.

0x0065A2D0 is the view state's compiler-made assignment (SPEC-014 §2.1, the Xbox 0x29E9D0): four words at
+0x04 … +0x10, then the 16-byte member at +0x14 and the 16-byte member at +0x24, each copied as four words
from its own base. Do not write it by hand.

### 1.8 0x00659200: draw a string (slot 38)

`(text, x, y, colour, scale)`; the callee removes 20 bytes. 0x50 bytes of locals.

1. "Do not count primitives" (+0x205) becomes true.
2. A local takes the projection mode from the context's slot 27 (+0x6C).
3. The camera's four floats (view state +0x24 … +0x30) are saved in four locals. Then the camera's near value
   is set to half of itself and its far value to the old near value.
4. Slot 26 (+0x68, set the projection mode) with 2.
5. A local matrix is set to identity (`math::Matrix::Identity`) and never used.
6. Slot 23 (+0x5C, push the identity) with 0.
7. 0x0065F870 (caller cleans up) with (scale, 1.0): it stores the font's two scale statics.
8. The font's print (§1.10) on +0x200 with (text, x, y, the saved near value times 0.75, colour).
9. Slot 18 (+0x48, pop the matrix) with 0.
10. The four camera floats are restored. Slot 26 with the saved projection mode. +0x205 becomes false.

Against 2003: there the whole body is left out of release builds; in the game it is present. The 2003 body
also saves, replaces and restores the scissor rectangle, which the game does not; the game's camera change and
the scale argument are new; the depth passed to the print was "near plus 0.0001".

### 1.9 0x006592E0: begin a run of strings (slot 39)

No arguments. Steps 1 to 4 and 6 of §1.8, but the saved values go to statics instead of locals: the projection
mode to 0x008315BC, near to 0x008315C0, far, field of view and aspect to 0x008315B0, 0x008315B4, 0x008315B8.
Then, when the font pointer (+0x200) is not null, a tail jump to 0x0065F610 on it (already matched: it begins
a line stream of unknown length on the context and stores it in the static at 0x00831628).

### 1.10 0x0065F380 and 0x0065F630: the line font's print

`(text, x, y, depth, colour)`; the callee removes 20 bytes. The object's only member is the context at +0x00.
Statics: the x scale at 0x007F1930 and the y scale at 0x007F1934 (floats, 1.0 in the data). The glyph record
for a character c is 4 bytes at 0x007F1730 + c × 4 (the table itself starts at 0x007F17B0, for c = 32): a
16-bit index of the first stroke, a byte count of strokes, a byte count of vertices. A stroke is two signed
bytes (x, y) in the table at 0x007F0D80.

1. Locals: the baseline is the y scale times 10.0; the line step is the y scale times 5.0 plus the baseline;
   the x size is the x scale times 0.5; the y size is the y scale times 0.5. The pen's x is x as a float; the
   pen's y is (y as a float times the y scale) plus the baseline, stored back into the y argument's slot.
2. A first pass over the text adds up the vertex counts of every character that is not below 0x20 and not
   above 0x7F (unsigned byte compares).
3. When the total is not 0: the context's slot 32 (+0x80) with (null, 2, 0x2020, the total, 0) gives the
   stream.
4. A second pass, per character:
   - 10: the pen's x goes back to x as a float and the line step is added to the pen's y.
   - 9: the pen's x becomes ((its truncated integer value divided by 40) + 1) × 40, as a float.
   - below 0x20 or above 0x7F: skipped.
   - otherwise: the advance is (the absolute value of the first stroke's x, as an integer) times the x size,
     plus 0.5; the pen's x grows by the advance. Then for i from 1 while i is less than (stroke count − 1):
     when stroke i+1 has x equal to −50, i goes up by one extra; otherwise two vertices are sent through the
     stream's slot 14 (+0x38) with (the address of a local vector, colour): first (stroke i's x times the x
     size plus the pen's x, stroke i's y times the y size plus the pen's y, depth), then the same with stroke
     i+1 (the vector's third component is written once, before the first of the two). The stroke count is
     read from the glyph record again on every pass of the loop. Afterwards the pen's x grows by the advance
     again.
5. When the total was not 0: the context's slot 33 (+0x84) with the stream.

This is the 2003 function; the products are formed as "stroke times size, plus pen".

0x0065F630 has the same arguments and the same second pass, with no first pass and no begin or end: each
vertex goes to the stream held in the static at 0x00831628, which is read again before every call.

---------------------------------------------------------------------------------------------------

## 2. The Direct3D context (`pure3d::d3dContext`)

### 2.1 0x0064F940: begin the frame (slot 4)

1. When 0x00653160 on the display (+0x21C; "has the device been reset") returns true: +0x214 goes up by 1;
   0x0064AB30 (the default Direct3D state, already matched); 0x00656AC0 on the state cache (+0x218);
   0x006A08E0 (no arguments, not in 2003); the context's slot 123 (+0x1EC, synchronise the state) with −1.
2. §1.3 as a direct call.
3. The device's begin-scene slot.
4. §2.2 with (0.0, 0.0, the display's slot 14 (+0x38, width) as a float, the display's slot 13 (+0x34,
   height) as a float). The height is fetched first.
5. The word at 0x008309A0 goes up by 1.

Against 2003: the same, minus a "reset the vertex programs" call inside step 1, plus 0x006A08E0 and step 5.

### 2.2 0x0064B490: set the viewport

`(x, y, width, height)` as four floats; the callee removes 16 bytes. Nothing happens when the byte +0x20C is
true (new). Otherwise: the device's get-viewport slot with the record at +0x238; the four arguments are
converted to integers by truncation and stored at +0x238, +0x23C, +0x240, +0x244; the device's set-viewport
slot with the record. The record's address for the second call is pushed before the conversions.

### 2.3 0x0064B5E0 (slot 32) and 0x0064B650 (slot 34)

**Slot 32, begin primitives, `(shader, primitive type, vertex format, vertex count, pass)`; removes 20 bytes;
returns the stream.** When the shader is null the default shader (+0x228) is used. When "a light has changed"
(+0x4E0) is true: 0x0064B220 (upload the lights) with the result of the shader's slot 23 (+0x5C). Then §7.1
on the stream (+0x2D0) with (primitive type, vertex format, shader, vertex count, pass). The stream pointer is
read again for the return value.

Against 2003: the pass argument is now handed on, and the light upload takes a value from the shader.

**Slot 34, draw a primitive buffer, `(shader, buffer)`; removes 8 bytes.**

1. New: when the context's slot 107 (+0x1AC) returns true, its slot 19 (+0x4C) is called with (0, the result of
   slot 108 (+0x1B0)).
2. New: the shader is converted with the run-time checked cast from `pure3d::pddiShader` to
   `pure3d::d3dFBEffectsShader`; when that succeeds, 0x0065AE40 on the result with 0, and return.
3. Null shader → the default shader. Light upload as in slot 32.
4. A local vector takes light 0's direction through the context's slot 55 (+0xDC) with (0, its address). The
   shader's slot 9 (+0x24, §3.2) with (0x5654494C, the address of the vector).
5. New: when the shader's slot 23 returns true, its slot 25 (+0x64) is called.
6. The shader's slot 11 (+0x2C, number of passes) is called; when the result is greater than 0, a loop: the
   direct call 0x00652B40 on the shader; the shader's slot 12 (+0x30) with the pass number; the buffer's slot
   15 (+0x3C, §6.4); the pass number goes up; the loop continues while it is less than a fresh result of
   slot 11.

### 2.4 0x0064BC30: set the render target (slot 104)

`(texture)`; removes 4 bytes; returns 0. Two surface pointers: the first is the function's one local (made
by a single push of a register); the second lives in the texture argument's own stack slot, which is
overwritten once the argument has been read into a register.

1. The device's get-depth-surface slot fills the first local.
2. **Texture null:** the second local is set to null; the device's get-render-target slot with (0, its
   address); set-render-target with (0, that surface); set-depth-surface with the first local; then each
   surface is released through its slot 2 (+0x08), the colour one first.
3. **Otherwise:** the Direct3D texture at +0x14 of the texture object is asked for its level-0 surface (its
   slot +0x48 with (0, the address of the second local)). When the surface is not null: set-render-target with
   (0, it), checked; set-depth-surface with the first local, checked. The surface is then released without a
   null test, then the depth surface.

Against 2003: the same branches. In Direct3D 9 the colour and depth surfaces are set by two calls, and the
"back buffer" of the null branch is fetched as render target 0.

### 2.5 0x0064BE30: get an extension (slot 100)

One argument, an identifier; removes 4 bytes. A switch returns one member pointer per identifier; any other identifier is
handed to `pure3d::pddiBaseContext::GetExtension` by a tail jump.

| Identifier | Member | Identifier | Member |
| :--- | :--- | :--- | :--- |
| 0x101 | +0x4F8 | 0x10B | +0x524 |
| 0x102 | +0x4F4 | 0x200200 | +0x520 |
| 0x103 | +0x50C | 0x200300 | +0x518 |
| 0x104 | +0x51C | 0x400001 | +0x534 |
| 0x106 | +0x508 | 0x400002 | +0x514 |
| 0x107 | +0x510 | 0x500001 | +0x4FC |
| 0x108 | +0x52C | 0x500004 | +0x500 |
|  |  | 0x500005 | +0x504 |
|  |  | 0x500006 | +0x528 |

The compiler splits it as: compare with 0x200200; below that, a jump table of eleven entries for 0x101 to
0x10B (0x105, 0x109 and 0x10A go to the default); above, compares against 0x500001 and subtractions for the
rest. The 2003 switch has six of these identifiers (0x101, 0x102, 0x103, 0x500001, 0x500004, 0x500005).

### 2.6 0x0064FF10: clear (slot 12)

`(buffer mask)`; removes 4 bytes. 0x90 bytes of locals.

**When "clear by drawing a rectangle" (+0x538) is false** (the 2003 else-branch): the mask is and-ed with the
display's slot 18 (+0x48); a flags word starts at 0 and gets bit 1, 2 or 4 for the mask's bit 1, 2 or 4; the
device's clear slot is called with (0, null, the flags, the view state's clear colour, clear depth, clear
stencil), checked.

**When it is true** (in 2003 this branch draws through the context's own stream; the game talks to the device
directly):

1. 0x00656AC0 on the state cache.
2. Saved from the context: slot 71 (+0x11C) as a bool, slot 73 (+0x124) as a bool, slot 69 (+0x114) as a word,
   slot 27 (+0x6C, the projection mode).
3. With D the Direct3D device held by the display (+0x10 of the display): the current vertex shader and pixel
   shader are fetched into two locals, and render states 0x16, 7, 0x0F, 0x1B and 8 into five locals.
4. Context slot 26 with 2; slot 68 (+0x110) with 1; slot 70 (+0x118) with 1 when the mask has bit 2, else 0;
   slot 72 (+0x120) with 1 when the mask has bit 4, else 0.
5. Four vertices of 20 bytes (x, y, 1.0, 1.0, the clear colour) at (−0.5, −0.5), (width − 0.5, −0.5),
   (−0.5, height − 0.5), (width − 0.5, height − 0.5). Width is the display's slot 14 and height its slot 13,
   each called twice; the clear colour is read from the view state four times, after the positions.
6. On D: set vertex shader null (checked); set flexible vertex format 0x44 (checked); set pixel shader null
   (checked); render states 0x16 = 1, 7 = 0, 0x0F = 0, 0x1B = 0, 8 = 3; draw from memory with (5, 2, the
   vertices, 20), checked.
7. Restored in this order: slot 72, slot 70, slot 68, slot 26; the five render states in the order of step 3;
   the vertex shader; the pixel shader. Then the two saved shader objects are released, each when not null.

### 2.7 0x0064FA20: set up the projection (slot 130)

No arguments. 0xA0 bytes of locals: a projection matrix set to identity first, and a second matrix used only
by step 4. Width is the display's slot 14 as a float and height its slot 13, fetched in that order.

1. A switch on the view state's projection mode.
   - **2, device:** element [0][0] is 2.0 divided by ((width − 0.5) − (−0.5)); [1][1] is 2.0 divided by
     ((−0.5) − (height − 0.5)); [2][2] is 1.0 divided by (far − near); [3][2] is minus ([2][2] times near);
     [3][0] is −1.0 and [3][1] is 1.0. Then §2.2 with (0, 0, width, height).
   - **1, orthographic:** with k = 1.0 divided by the aspect: [0][0] is the literal 2.0; [1][1] is 2.0 divided
     by ((k × 0.5) − (−0.5 × k)); [2][2] is 1.0 divided by (far − near); [3][2] is minus ([2][2] times near).
     Then the viewport call of step 2.
   - **0, perspective:** half-width is the tangent of (field of view × 0.5, as a double) times near; half-
     height is half-width divided by the aspect. Four "on-screen" factors, each replaced by 1.0 when it is
     greater than 1.0: left = 1 + (2 × window left) / (window right − window left); right = 1 − (2 × (window
     right − 1)) / (window right − window left); bottom = 1 + (2 × (window bottom − 1)) / (window top − window
     bottom); top = 1 − (2 × window top) / (window top − window bottom). Then r = right factor × half-width,
     l = −(left factor × half-width), t = top factor × half-height, b = −(bottom factor × half-height). The
     matrix rows are (2·near/(r − l), 0, 0, 0), (0, 2·near/(t − b), 0, 0), (−(l + r)/(r − l), −(b + t)/(t − b),
     far/(far − near), 1) and (0, 0, −(far/(far − near)) × near, 0). Then the view window is clamped in place:
     left to 0 when it is less than 0; right to 1.0 when greater than 1.0; bottom to 1.0 when greater than
     1.0; top to 0 when less than 0. Then step 2.
   - any other value: nothing.

   In the perspective case the sums are formed with l loaded first and r added, and with b first and t
   added; far/(far − near) is far minus near divided into far (a reversed divide).
2. For modes 0 and 1: §2.2 with (window left × width, window top × height, (window right − window left) ×
   width, (window bottom − window top) × height). The four are worked out last argument first; in the first
   two the width or height is the value loaded and the window value is the multiplier, in the last two the
   window difference is formed first and multiplied by the height or width.
3. The device's set-transform slot with (3, the matrix).
4. **New in Scarface.** When the byte +0x544 is true, a second matrix is built and set with the same slot.
   With p, q, u, v the floats at +0x548, +0x54C, +0x550, +0x554:
   - mode 0: A = (2 × half-width / width) × p and B = (2 × half-height / height) × q; the import reached
     through the thunk 0x00702F28 is called with (the second matrix, A − half-width, A × u + half-width,
     −half-height − B × v, half-height − B, near, far);
   - mode 1: X = p / width and Y = q / height; the import behind 0x00702F2E is called with (the second matrix,
     X − width × 0.5, X × u + width × 0.5, height × −0.5 − Y × v, height × 0.5 − Y, near, far);
   - mode 2: no call; the second matrix is passed as it is. It is never initialised (only the first matrix
     is set to identity), so in mode 2 the device receives whatever the stack held.

   The set-transform call for the second matrix uses the same transform number, 3. In both calls the last
   two arguments, near and far, are pushed first (far, then near), before the four computed floats.

Against 2003: steps 1 to 3 are the same function, expression for expression. The float code is x87 (the 2003
library was built for SSE), so only the expressions carry over, not the instructions.

### 2.8 0x0064AC70: initialise

No arguments; returns true. 0x28 bytes of locals.

1. The device's get-creation-parameters slot fills a local record (adapter, device type, …).
2. The colour-buffer format is the word at +0x180 of the display.
3. Twenty-two formats are tried in this order: 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1C, 0x29, 0x32, 0x33,
   0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x59565955, 0x32595559, 0x31545844, 0x32545844, 0x33545844, 0x34545844,
   0x35545844. Each test is the "check a device format" slot (+0x28) of the Direct3D object held by the
   display (+0x0C of the display) with (adapter, device type, the colour-buffer format, 0, 3, the format).
   When it returns 0, the format is stored at +0x250 + position × 4, −1 is stored in the next entry, and the
   position goes up. The first test writes position 0 directly.
4. The stream: `OperatorNew` of 0x164 bytes and `pure3d::d3dPrimStream::d3dPrimStream` with `this`; the result
   or null goes to +0x2D0.
5. The context's slot 120 (+0x1E0, the default state), then 0x0064AB30.

This is the 2003 function, format list included; the small validator object of the source leaves only the
expanded tests.

---------------------------------------------------------------------------------------------------

## 3. Shaders

### 3.1 0x00652AB0: make a shader by name

A plain function, caller cleans up: `(context, name, extra text)`. Statics: the count of installed shader
types at 0x00830A60 and a table at 0x00830A68 of 0x48-byte entries (a 64-character name, a function pointer at
+0x40, a text pointer at +0x44).

For each entry below the count, the name is compared with the entry's name by a string compare expanded in
place (two bytes a turn). On the first match the entry's function is reached by a tail jump with the third
argument replaced by the entry's text pointer when that is not null. When nothing matches, a tail jump to the
first entry's function with the arguments unchanged. Same as 2003.

### 3.2 0x006529A0: set a vector parameter (slot 9 of `pure3d::pddiBaseShader`)

`(parameter identifier, vector pointer)`; removes 8 bytes; returns a bool.

1. The shader's slot 20 (+0x50) returns its table of vector parameters, or null.
2. The table's entries are 0x18 bytes: the identifier at +0x00, and a pointer to a member function at +0x08
   with its `this` adjustment at +0x0C. The walk stops at an entry whose identifier is 0.
3. On a match: the member function is called on (`this` + adjustment) with the vector pointer. Then the
   static counter at 0x00830A58 goes up by 1; when it has become −1 it is set to 0; the shader's +0x0C takes
   the counter's value; the counter goes up by 1 again. Return true.
4. No table, or no match: return false.

This is the 2003 dispatch macro for the vector table.

### 3.3 0x006524F0: `pure3d::d3dShader`'s constructor

`(context)`; removes 4 bytes. `pure3d::pddiBaseShader::pddiBaseShader`; +0x10 takes the context; the table
0x00767C84; +0x14 takes the context's state cache (its +0x218). Then, in the game's order of stores:
0xFF000000 into +0x50, +0x54, +0x5C, +0x64, +0x68, +0x70; 0 into +0x3C, the byte +0x48, +0x60, +0x18, +0x1C,
+0x24, the byte +0x28, +0x38, the bytes +0x7C and +0x7D; 1 into +0x40, +0x44, +0x4C; −1 into +0x58 and +0x6C;
1 into +0x20; 5 into +0x2C; 0.5 into +0x30 and +0x34.

Against 2003: the same kind of constructor (weak pointers to the context and its state cache, then defaults);
the member list and the default colours are Scarface's own.

### 3.4 0x00704920: the error shader's "set up the pass" (slot 15)

One argument, the pass number, which is not used; removes 4 bytes. S is the state cache (+0x14 of the shader); S+0x04 is the
Direct3D device.

1. "No textures", the state cache's member expanded in place for four stages: for stage 0 to 3, when the
   cached texture (S+0x08, S+0x0C, S+0x10, S+0x14) is not null, it is set to null and the device's set-texture
   slot is called with (the stage, null).
2. When S+0x64 is not 1: it becomes 1 and the device's set-texture-stage-state slot is called with (0, 1, 1).
   When S+0x78 is not 1: it becomes 1 and the same slot is called with (0, 4, the value of S+0x64 read back).
3. The shader's "set up shading", expanded in place: when the shade mode (+0x4C of the shader) differs from
   S+0x48, S+0x48 takes it and the device's set-render-state slot is called with (9, the word at 0x007EC924 +
   mode × 4). Then 0x0065B2A0 on S with (the byte +0x48 of the shader, the byte +0x7C, the address of +0x50,
   the byte at 0x00830A37).

The 2003 body is those two calls ("no textures", "set up shading"); everything else is their expansion.

---------------------------------------------------------------------------------------------------

## 4. The device (`pure3d::d3dDevice`, table 0x007747EC)

Members: +0x08 last error, +0x0C the current context, +0x10 number of displays, +0x14 the display records,
+0x18 the Direct3D object. A display record is 0x11C bytes: +0x00 adapter number, +0x04 a description text,
+0x104 and +0x108 two identifier words, +0x10C a byte, +0x110 a word, +0x114 the number of modes, +0x118 the
mode array. A mode is 12 bytes: width, height, bits per pixel.

### 4.1 0x00702F70: destructor

The table. For each display record below the count, `OperatorDelete` of its mode array. `OperatorDelete` of
the records; +0x14 is set to null. The Direct3D object's slot 2 (release). The base table 0x007747AC; the
static instance pointer at 0x0085D5C0 is set to null; a tail jump to the base destructor 0x0065C9D0.

### 4.2 0x00703020: list the displays (slot 4)

`(address of a pointer)`; removes 4 bytes; returns the count. 0x598 bytes of locals.

When the records pointer (+0x14) is null:

1. The adapter count comes from the Direct3D object's slot +0x10. The records are `OperatorNew` of (count ×
   0x11C) bytes; the count member is 0.
2. For each adapter i: the adapter identifier is fetched (slot +0x14 with (i, 0, a local record)); the device
   capabilities are fetched (slot +0x38 with (i, 1, a local record)), and when that does not return 0 the
   adapter is skipped. Otherwise, in the record numbered by the count member (the count member is read again
   from the object for every store): the adapter number i; the description, by a string copy expanded in
   place from the identifier's second text (its +0x200); the identifier's word at +0x42C to +0x104 and its
   word at +0x428 to +0x108; the byte 0; the word 0.
3. The mode count comes from slot +0x18 with (i, 0x16). The mode array is `OperatorNew` of (count × 12)
   bytes. For each mode j, slot +0x1C with (i, 0x16, j, a local mode record); the width and height are copied
   to the next free entry; the bits per pixel come from the mode's format by a switch expanded in place (0x15
   and 0x16 give 32; 0x17, 0x18, 0x19, 0x1A and 0x3C give 16; 0x29 gives 8; anything else 0); the entry is
   kept (the "useful" counter and the write position go up) only when the bits are not 0.
4. The number of useful modes is stored at +0x114 and the count member goes up.

Then the records pointer is stored through the argument and the count member is returned.

Against 2003: the same function. Direct3D 9 needs a format for the two mode calls (0x16 here), and the
identifier flag is 0.

### 4.3 0x007033A0: make a texture (slot 10)

`(description)`; removes 4 bytes. The description record: +0x00, +0x04, +0x08 the three sizes, +0x0C bit
depth, +0x10 alpha depth, +0x14 mip-map count, +0x1C type, +0x20 usage, +0x24 a bool "volume".

1. `OperatorNew` of 0xFC bytes; when it succeeds, §5.1's first constructor with the current context (+0x0C).
2. When "volume" is true: §5.5 on the texture with (x, y, z, bit depth, alpha depth, mip-map count, type,
   usage). Otherwise §5.4 with (x, y, bit depth, alpha depth, mip-map count, type, usage). The last four
   pushes are shared by both calls.
3. When the call returns false: the device's last error (+0x08) takes the texture's slot 2 (+0x08) result; the
   texture's slot 3 (+0x0C) is called with 1; return null. Otherwise return the texture.

### 4.4 0x00704770: install the shader types

A plain function with one argument, the Direct3D object; caller cleans up. It fetches the device capabilities
of adapter 0 (slot +0x38 with (0, 1, a local record of 0x130 bytes)) and then calls
`pure3d::pddiBaseShader::InstallShader` (name, maker function, null) seventeen times, in this order:

"environment" (maker 0x00704530 when the capability word at +0x98 of the record is greater than 2, unsigned;
otherwise 0x00704500), "error" (0x007044D0), "simple" (0x00704500), "specular" (0x007045F0), "pointsprite"
(0x00704560), "layered" (0x00704590), "fbeffectsshader" (0x007045C0), "shadow" (0x007046B0), "decal"
(0x00704710), "foam" (0x00704500), "nightlight" (0x00704500), "untextured" (0x00704500), "character"
(0x00704620), "cbvlit" (0x00704650), "vehicle" (0x00704680), "shadowdecal" (0x007046E0), "vertexfade"
(0x00704740).

The stack is cleaned in batches (after the first call, after the next six, after the next six, and at the
end together with the locals). The 2003 function has the same shape and the same capability test for "environment", with that
game's own list of names; the makers are file-local functions, one per shader class.

---------------------------------------------------------------------------------------------------

## 5. Textures (`pure3d::d3dTexture`, table 0x00767FE4, 0xFC bytes)

Members read here: +0x08 last error, +0x0C context, +0x10 an existing Direct3D texture handed in from
outside, +0x14 the 2-D texture, +0x18 the volume texture, +0x1C a locked-rectangle record, +0x24 a locked-box
record, +0x30 a surface description, +0x50 a volume description, +0x6C a format word, +0x70 the lock-
information record that callers receive (its +0x08 depth, +0x10 pixel format, +0x44 the alpha mask), +0xC8
type, +0xCC usage hint, +0xD0 pixel format, +0xD4 width, +0xD8 height, +0xDC bits per pixel, +0xE0 alpha
depth, +0xE4 mip-map count, +0xE8 memory used, +0xEC bool "compressed", +0xED bool "linear", +0xEE bool
"render target", +0xEF bool "first", +0xF0 a bool set by §5.4, +0xF4 priority, +0xF8 a word.

### 5.1 The two constructors

**0x00656220, `(context)`, removes 4 bytes.** `pure3d::pddiObject::pddiObject`; the table; zero into +0x70,
+0x74, +0x78, +0x7C, +0x80, the byte +0x84, +0xB8, +0xBC, +0xC0, +0x94, +0x90, +0x8C, +0x88, +0xA4, +0xA0,
+0x9C, +0x98, +0xB4, +0xB0, +0xAC, +0xA8 (the lock-information record's own constructor, in that order); the
context to +0x0C; zero into +0x14, +0x18, +0x10, +0xF8, +0xC8, +0xD0, +0xD4, +0xD8, +0xDC, +0xE0, +0xE4, the
bytes +0xEC, +0xED, +0xEE, +0xF0, and +0xE8; 1 into +0xCC; 15 into +0xF4; true into +0xEF.

**0x00655960, `(context, existing texture)`, removes 8 bytes.** The same record constructor; the context;
zero into +0x14 and +0x18; the existing texture into +0x10, and when it is not null its slot 1 (+0x04, add a
reference) is called; then 1 into +0xCC, true into +0xEF, zero into +0xF8, +0xC8, +0xD0, +0xD4, +0xD8, +0xDC,
+0xE0, +0xE4, the bytes +0xEC, +0xED, +0xEE, and +0xE8; 15 into +0xF4. It does not write +0xF0.

Both are the 2003 constructors (the local lock-information record that the source declares and clears leaves
nothing). The members at +0xF0 and +0xF8 are new.

### 5.2 0x006560E0: lock a level (slot 13)

`(mip level, rectangle pointer)`; removes 8 bytes; returns the address of +0x70 in every case. The rectangle
is not used.

- When +0x10 is not null: nothing more.
- When the 2-D texture is not null: its slot +0x44 with (level, the address of +0x30), checked; its slot +0x4C
  with (level, the address of +0x1C, null, 0), checked; then `FillLockInfo` (0x00656630, caller cleans up)
  with (the address of +0x30, the address of +0x1C, the address of +0x70, true).
- Otherwise, when the volume texture is not null: the same three steps with +0x50, +0x24 and the volume form
  0x006566D0.

### 5.3 0x00655870: pick a pixel format

A file-local helper that the game keeps out of line with its arguments in registers: the texture type in
`ecx`, the bit depth in `edx`, the context in `edi`, and the alpha depth as the one stack argument (caller
cleans up). Returns a Direct3D format or 0.

1. A switch on the type (twelve cases, anything else gives the row −1):
   - 0: by the alpha depth — 0 gives row 0 when the bit depth is 16 or less, else row 3; 1 gives row 1, else
     row 5; any other gives row 2, else row 4;
   - 1: row 6; 2: row 7; 3: row 8;
   - 4, 5, 6, 7, 8: return 0x31545844, 0x32545844, 0x33545844, 0x34545844, 0x35545844 at once;
   - 9 and 10: the row stays −1; 11: row 4.

   Row −1 is not tested for: the row address is formed all the same (row number shifted left 5, plus the
   table's address), so for types 9, 10 and anything above 11 the search of step 2 reads the 32 bytes just
   before the table, at 0x007EC638.
2. The row is 32 bytes (eight formats) in the table at 0x007EC658. Its entries are tried in order until a 0
   entry: each is passed to 0x0064AC20 on the context (is the format usable); the first usable one is
   returned. When none is, return 0.

The table's nine rows are: (0x17, 0x18, 0x19, 0x1A, 0x14, 0x16, 0x15, 0), (0x19, 0x1A, 0x15, 0x17, 0x18,
0x14, 0x16, 0), (0x1A, 0x15, 0x19, 0x17, 0x18, 0x14, 0x16, 0), (0x14, 0x16, 0x15, 0x17, 0x18, 0x19, 0x1A, 0),
(0x15, 0x1A, 0x19, 0x14, 0x16, 0x17, 0x18, 0), (0x15, 0x19, 0x1A, 0x14, 0x16, 0x17, 0x18, 0), (0x29, 0, …),
(0x32, 0, …) and (0, …). They are the 2003 table value for value. The case for type 11 is new.

### 5.4 0x00655B50: create a 2-D texture

`(x size, y size, bit depth, alpha depth, mip-map count, type, usage hint)`; removes 28 bytes; returns a bool.

1. Two locals: a Direct3D usage word, 0, and a pool number, 1.
2. By the type:
   - 12 (render target): usage becomes 1 and pool 0. When x and y are both powers of two (the test "value and
     (value − 1) is 0", expanded in place) the type becomes 0, otherwise 11. "Render target" (+0xEE) becomes
     true in both cases.
   - 0: when x or y fails that power-of-two test, the last error is 0xC8 and the function returns false.
3. When x or y is greater than the context's slot 95 (+0x17C, the largest texture dimension; called once for
   each), the last error is 0xC9 and it returns false.
4. Type 1 becomes type 0 with a bit depth of 32.
5. The format is §5.3. When it is 0, or when "render target" is true and the format is not one of 0x15 to
   0x18, the last error is 0xCA and it returns false.
6. Stores: the usage hint (+0xCC), the type (+0xC8), pixel format 0 (+0xD0), the mip-map count (+0xE4), the
   width and height. "Compressed" (+0xEC) is whether the type is 4, 5, 6, 7 or 8; "linear" (+0xED) is whether
   it is 11.
7. The texture is created, its pointer going to +0x14. When the pool local is not 0: through the device's
   slot +0x5C (the device is +0x10 of the display at +0x21C of the context) with (x, y, mip-map count + 1,
   usage, format, pool, the address of +0x14, null), checked. When it is 0 (the render-target case): +0xF0 is
   set to true and the plain function 0x00655180 is called with seven values (x, y, levels, usage, format, the
   address of +0x14, null), caller cleans up.
8. The level-0 description is read into a local (the texture's slot +0x44, checked). The texture's own slot 18
   (+0x48, set the priority) with +0xF4. `FillLockInfo` with (the local description, null, the address of
   +0x70, true).
9. The pixel format is copied from +0x80 to +0xD0 and the depth from +0x78 to +0xDC. The alpha depth (+0xE0)
   is `BitCount` of the alpha mask (+0xB4; the argument travels in `edx`).
10. Memory used: +0xE8 starts at 0. The factor is 0.5 when compressed, otherwise (bits per pixel divided by 8
    as a signed integer division, then converted to float). For each of (mip-map count + 1) levels: (width ×
    height, as an unsigned product converted to float) times the factor, truncated, is added to +0xE8, and
    the width and height are each shifted right by one (unsigned). The product is formed as height times
    width, both read from the members once before the loop; the level count (mip-map count + 1) is read from
    the member again on every pass, and the loop is skipped when it is not greater than 0.
11. `pddiMemRegAlloc` (caller cleans up) with (the Direct3D texture held at +0x14, not this object, and the
    memory used). Return true.

Against 2003: the same function. The render-target creation has moved into 0x00655180; the statistics at the
end are gone; type 11 reaches the format picker through its own case.

### 5.5 0x00655E40: create a volume texture

`(x, y, z, bit depth, alpha depth, mip-map count, type, usage hint)`; removes 32 bytes; returns a bool. 0x1C
bytes of locals, all of them the level-0 volume description of step 6. No exception frame.

1. Each of x, y and z, in that order, must pass the power-of-two test of §5.4 ("value and (value − 1) is 0");
   the first that fails sets the last error (+0x08) to 0xC8 and the function returns false.
2. The context's slot 95 (+0x17C) is called three times, the context being read from +0x0C before each call;
   x, then y, then z is compared with the result, and the first that is greater (signed) sets the last error
   to 0xC9 and returns false.
3. The format is §5.3, with the type in `ecx`, the bit depth in `edx`, the context in `edi` and the alpha
   depth pushed. The result is stored at +0x6C before it is tested; when it is 0 the last error is 0xCA and
   the function returns false. Unlike §5.4 there is no render-target case and type 1 is not turned into
   type 0.
4. Stores, in the game's order: the mip-map count (+0xE4), the type (+0xC8), the usage hint (+0xCC), pixel
   format 0 (+0xD0), x as the width (+0xD4), y as the height (+0xD8). z is not stored in the object.
   "Compressed" (+0xEC) is whether the type is 4, 5, 6, 7 or 8 (five compares in that order); "linear" (+0xED)
   is whether it is 11.
5. The volume texture is created through slot +0x60 of the Direct3D device (the device is +0x10 of the
   display at +0x21C of the context) with (x, y, z, mip-map count + 1, the usage hint, the format, 1, the
   address of +0x18, null), checked. The usage hint itself is passed where §5.4 passes its usage word.
6. The level-0 description is read into the local (the volume texture's slot +0x44 with (0, the local's
   address), checked). The object's own slot 18 (+0x48) with the priority (+0xF4). 0x006566D0 (caller cleans
   up) with (the local's address, null, the address of +0x70, true).
7. The pixel format is copied from +0x80 to +0xD0 and the depth from +0x78 to +0xDC. The alpha depth (+0xE0)
   is `BitCount` of the alpha mask (+0xB4, passed in `edx`).
8. Memory used: +0xE8 is set to 0. The factor is 0.5 when "compressed" is true; otherwise the bits per pixel
   just copied, divided by 8 as a signed integer division, converted to float. The width and height are read
   from the members once, and the depth is read from the z argument's stack slot. When (mip-map count + 1) is
   greater than 0, a loop with a counter from 0: the product depth × height × width (formed in that order,
   as integers) is converted to float as an unsigned value (2³² is added when it reads as negative), times
   the factor, truncated and added to +0xE8; the width, the height and the depth are each shifted right by
   one (unsigned); the loop goes on while the counter is less than (mip-map count + 1), the count being read
   from the member again on every pass. The integer product and the saved control word use the y argument's
   stack slot, and the truncated value uses the z argument's slot.
9. `pddiMemRegAlloc` (caller cleans up) with (the Direct3D volume texture held at +0x18, the memory used).
   Return true.

The three error exits are three separate function endings, in the order 0xCA (inside the body), 0xC9, 0xC8
at the end.

---------------------------------------------------------------------------------------------------

## 6. Primitive buffers

`pure3d::d3dPrimBuffer` (table 0x00774894): +0x0C the Direct3D device, +0x10 the Direct3D primitive type,
+0x14 the engine's primitive type, +0x18 the vertex format, +0x1C the vertex count, +0x24 the index count,
+0x28 a "use only this many" count, +0x2C the index buffer, +0x30 the vertex buffer, +0x34 bool "vertices
locked", +0x38 the context, +0x3C the vertex program, +0x40 a bool given at creation, +0x48 the address
returned by the last lock.

A vertex program record: +0x08 its vertex format, +0x10 its stride, +0x14 the Direct3D shader, +0x20 the
vertex declaration.

`pure3d::d3dPrimBufferStream` (table 0x007748DC, 0x60 bytes; four static instances from 0x0085D5C8): +0x04
bool "locked", +0x08 vertex program, +0x0C base pointer, +0x10 vertices written, +0x14 capacity, +0x18 stride,
+0x1C number of colour sets, +0x20 number of texture-coordinate sets, +0x24 position cursor, +0x28 normal
cursor, +0x2C packed-normal cursor, +0x30 colour, +0x34 specular, +0x38 texture coordinates, +0x3C, +0x40,
+0x44, +0x48, +0x4C further cursors, +0x50 skin indices, +0x54 skin weights, +0x58 the owning buffer, +0x5C
bool "re-based".

**The number of colour sets**, expanded in place in §6.3, §6.6 and §7.1: 1 when the format has bit 0x20;
otherwise, when it has bit 0x4000, bits 15 to 17 of the format; otherwise 0.

### 6.1 0x00703FF0: create

`(primitive type, vertex format, an unused value, vertex count, index count, program name, a bool)`; removes
28 bytes.

1. +0x10 takes the word at 0x007FB554 + type × 4 (the five entries are 4, 5, 2, 3, 1). +0x14 takes the type
   and +0x18 the format.
2. The program name starts as the empty static text at 0x0085D5C4. When the format has bit 0x80 it is "skin"
   when the format also has bit 0x100, otherwise "skin_onebone". When the name argument is not null it
   replaces either.
3. The vertex program is the context's slot 134 (+0x218) with (name, type, format, 1); it goes to +0x3C.
4. The byte +0x40 takes the last argument.
5. 0x007038D0 with the vertex count, then 0x00703980 with the index count.

Same as 2003 apart from the two skin names, the extra bool and the missing statistics.

### 6.2 0x00703A00: lock the vertices (slot 4)

No arguments; returns a buffer stream.

1. A local base pointer, null. The vertex buffer's lock slot (+0x2C) with (0, 0, the local's address, flags),
   checked; the flags are 0 when the byte +0x40 is true and 0x2000 otherwise.
2. "Vertices locked" becomes true.
3. The four static streams are searched in order for one whose "locked" byte is 0 (the "get a free stream"
   helper, expanded in place; with none free the result is null and the next step writes through it, as in
   2003).
4. The stream's "locked" byte becomes 1. §6.3 on it with (the base pointer, the vertex program, the vertex
   count, 0, this buffer).
5. +0x48 takes the base pointer. Return the stream.

### 6.3 0x00703690: the buffer stream's "set the base pointer"

`(base, vertex program, capacity, an unused offset, owning buffer)`; removes 20 bytes.

1. In the game's order: +0x14 takes the capacity, +0x0C the base, and +0x10 becomes 0. Zero into +0x28, +0x30, +0x44, +0x34,
   +0x38, +0x3C, +0x40, +0x48, +0x4C, +0x54, +0x50. +0x58 takes the owner and +0x08 the vertex program.
2. With F the program's format, stored in this order: +0x24 takes the base; the number of colour sets goes
   into +0x1C and (F and 0x0F) into +0x20; +0x18 takes the program's stride.
3. A cursor starts at base + 12 and each present component takes the cursor and moves it on, in this order:
   bit 0x100 → +0x54, 12 bytes; bit 0x80 → +0x50, 4; bit 0x10 → +0x28, 12; bit 0x20 → +0x30, 4, or else, when
   bit 0x4000 is set and the colour-set count is greater than 0, +0x30 and 8 bytes; bit 0x40 → +0x34, 4; a
   non-zero coordinate-set count → +0x38, 8 bytes per set; bit 0x4000 with more than 2 colour sets → +0x44,
   (count × 4 − 8) bytes; bit 0x800 → +0x3C, 12; bit 0x1000 → +0x40, 12; bit 0x100000 → +0x48 takes the
   cursor and +0x4C the cursor + 12.

The 2003 function, with Scarface's extra components (everything after the texture coordinates, and the fixed
8 bytes for the second colour form).

### 6.4 0x00703C60: draw (slot 15)

No arguments.

1. When "use only this many" (+0x28) is not 0: when the index count is greater than 0, a local keeps it and
   the member takes the limit; otherwise the same swap is done on the vertex count.
2. **Index count greater than 0:** the device's set-indices slot with the index buffer. Then, when the byte
   at 0x00830A28 is 0: the set-vertex-declaration slot with the program's +0x20, and the set-vertex-shader
   slot with the result of 0x00657930 on the program. The set-stream-source slot with (0, the vertex buffer,
   0, the program's stride). The draw-indexed slot with (the Direct3D primitive type, 0, 0, the vertex count,
   0, `VertsToPrims` of the index count).
3. **Otherwise:** the same declaration, shader and stream steps, then the draw slot with (the Direct3D
   primitive type, 0, `VertsToPrims` of the vertex count).
4. The swap of step 1 is undone.

`VertsToPrims` (0x00703640) takes the engine's primitive type in `eax` and the count in `ecx`. No result is
checked here.

### 6.5 0x007040A0: write a normal (slot 1 of the buffer stream)

`(x, y, z)` as three floats; removes 12 bytes. §6.6 is called first.

- When the packed-normal cursor (+0x2C) is not null: the length is the square root of (the squares of x, y and z, summed
  in that order) times 1.001 (the float at 0x00774944); 1.0 divided by it stays on the float stack and scales
  each component. A scaled component is multiplied by 2147483648.0 (the float at 0x00774940) and truncated to
  an integer. The game does y first: its integer is shifted right 21 (arithmetic) and masked with 0x7FF. Then
  z: its integer is shifted right 22, shifted left 11 and or-ed into the y field, and the pair is shifted left
  11. Then x: shifted right 21, masked with 0x7FF and or-ed in. So the word is the x field in bits 0 to 10,
  the y field in bits 11 to 21 and z in bits 22 to 31. It is stored through the cursor.
- Otherwise the three floats are stored at the normal cursor (+0x28), the cursor being read from the object
  again before each store.

The 2003 function is the same packing: 11, 11 and 10 bits.

### 6.6 0x00703DE0: re-base the stream after a device reset

No arguments. Nothing in 2003 matches; the function is called at the top of every writing member of the
buffer stream.

1. Return unless 0x00653160 on the object whose pointer is at 0x00831680 returns true, and "re-based" (+0x5C)
   is false.
2. 0x00703C20 on the owning buffer (+0x58) with the address of +0x0C: it locks the buffer again and stores
   the new base.
3. The cursors are set up from the new base exactly as in §6.3 steps 2 and 3 (the same order and sizes; the
   members other than the cursors are not cleared first).
4. With D = vertices written (+0x10) × stride: the position cursor becomes base + D, and each of the cursors
   +0x2C, +0x28, +0x30, +0x34, +0x38, +0x3C, +0x40, +0x44, +0x48, +0x4C, +0x54, +0x50 (in that order) that is
   not null has D added.
5. "Re-based" becomes true.

---------------------------------------------------------------------------------------------------

## 7. The primitive stream (`pure3d::d3dPrimStream`, table 0x007681B4, 0x164 bytes)

Members read here: +0x04 stride, +0x08 position cursor, +0x0C normal cursor, +0x10 colour cursor, +0x14
texture-coordinate cursor, +0x18 most vertices a buffer holds, +0x1C vertices written, +0x20 vertices to
carry over, +0x24 the carried-over vertices, +0x124 the context, +0x128 the Direct3D device, +0x12C the ring
of vertex buffers, +0x130 the current buffer, +0x134 bool "locked", +0x138 Direct3D primitive type, +0x13C
the engine's primitive type, +0x140 the vertex format, +0x144 ring index, +0x148 colour sets, +0x14C
coordinate sets, +0x150 the shader, +0x158 the vertex program, +0x15C vertices expected.

Statics: the buffer size at 0x007F019C (8,192), the ring length at 0x007F01A0 (8), the primitive-type table
at 0x007F0174 (4, 5, 2, 3, 1) and the carry-over table at 0x007F0188 (0, 2, 0, 1, 0).

### 7.1 0x00657C20: begin

`(primitive type, vertex format, shader, vertices expected, pass)`; removes 20 bytes.

1. +0x15C takes the expected count.
2. The vertex program is the context's slot 134 with (the result of the shader's slot 24 (+0x60), the
   primitive type, the vertex format, 0); it goes to +0x158.
3. When the shader's slot 23 returns true, its slot 25 is called.
4. When the **old** vertex format (+0x140, not yet overwritten) has bit 0x80: 0x00650420 on the context with
   the shader.
5. Colour sets (§6) into +0x148; (format and 0x0F) into +0x14C.
6. +0x18 takes ((the buffer size divided by the program's stride, unsigned) divided by 6, signed) times 6.
7. In the game's order: +0x140 takes the format; +0x138 the entry of the primitive-type table; +0x13C the
   type; +0x20 the entry of the carry-over table; +0x1C becomes 0; +0x150 takes the shader. The format is
   read from its argument slot again for step 5 (after the calls of steps 2 to 4).
8. The shader's slot 12 with the pass.
9. The stream's own slot 15 (§7.2) with false.

Against 2003: steps 1, 2, 5, 6, 7 and 9. There the program is looked up under an empty name; here the shader
supplies the name. Steps 3, 4 and 8 are new.

### 7.2 0x00657D30: reset (slot 15)

`(a bool: carry vertices over)`; removes 4 bytes.

1. A local pointer, null. The current buffer's lock slot with (0, 0, its address, 0), checked. "Locked"
   becomes true.
2. When the argument is true and the carry-over count (+0x20) is greater than 0: (stride × count) bytes are
   copied from +0x24 to the buffer (a block copy expanded in place); the pointer moves past them; the count is
   added to "vertices expected" and stored as "vertices written". Otherwise "vertices written" becomes 0.
3. The position cursor takes the pointer; the stride becomes 12; the pointer moves 12.
4. With F the program's format: bit 0x10 → the normal cursor, stride 24, 12 more bytes; otherwise the normal
   cursor is null. Bit 0x20 → 4 is added to the stride and the colour cursor takes the pointer, 4 more bytes;
   or else, when bit 0x4000 is set and the colour-set count is greater than 0, (count × 4) is added to the
   stride and the colour cursor is set, that many more bytes; otherwise the colour cursor is null. A non-zero
   coordinate-set count → the coordinate cursor, and (count × 8) is added to the stride; otherwise that
   cursor is null.

The 2003 function, except that the game nulls the unused cursors.

### 7.3 0x00657E40: flush (slot 16)

No arguments. A local pointer, null.

1. When "locked": the current buffer's unlock slot (+0x30); "locked" becomes false.
2. With n the vertices written: when n is not greater than 0, or the Direct3D primitive type is 5 and n is
   not greater than 2, or it is 3 and n is not greater than 1 — n is subtracted from "vertices expected",
   "vertices written" becomes 0, and the function returns.
3. The device's current vertex shader is fetched into the local.
4. The set-vertex-declaration slot with the program's +0x20.
5. The program's "get the Direct3D shader", expanded in place: when its +0x14 is null and its byte +0x28 is
   false, the shader is created through the device's slot +0x16C (the device reached through the program's
   context at its +0x18) with (the program's +0x24, the address of its +0x14), checked. Then the
   set-vertex-shader slot with the program's +0x14.
6. The set-stream-source slot with (0, the current buffer, 0, the stride). The draw slot with (the Direct3D
   primitive type, 0, `VertsToPrims` of n).
7. The ring index goes up by 1 and wraps to 0 when it equals the ring length; the current buffer is taken
   from the ring.
8. n is subtracted from "vertices expected"; "vertices written" becomes 0.
9. When the local of step 3 is not null it is released (slot 2).

Against 2003: steps 1, 2, 6, 7 and 8. There the draw sits in a loop over the shader's passes, each pass
setting the material first; the game draws once and does not touch the shader here.

---------------------------------------------------------------------------------------------------

## 8. The display (`pure3d::d3dDisplay`, table 0x00767E44)

### 8.1 0x00654130: constructor

`(display record, Direct3D object)`; removes 8 bytes. 0x44C bytes of locals (one adapter-identifier record).
No exception frame.

1. `pure3d::pddiObject::pddiObject`; the table.
2. Stores, in the game's order: +0x1A4 = 640, +0x1A8 = 480, +0x1AC = 32, +0x1B0 = 7, +0x1B8 = 0, bytes
   +0x1C0 = 0 and +0x1C2 = 0, +0x1BC = 1, byte +0x1C1 = 1, +0x1B4 = 2 (these ten are an initialisation record
   at +0x1A4 with its own inline constructor); +0x1C4 = the display record; +0x0C = the Direct3D object;
   +0x1DC = 2; +0x1D8 = the record's adapter number; +0x10 = 0; +0x198 = 0; +0x1C8 = 0; +0x1D0 = 0;
   +0x1D4 = 0; +0x1E0 = 1; +0x1E4 = 1; +0x1E8, +0x1EC, +0x1F0 = 0; bytes +0x1CC = 0, +0x1CD = 0, +0x1CE = 1,
   +0x1CF = 0, +0x1F5 = 0, +0x1F4 = 0, +0x1F6 = 0, +0x22C = 1; +0x1F8 = 0; +0x1FC, +0x200, +0x204 = 1.0.
3. The Direct3D object's slot +0x20 with (the adapter number, the address of +0x188): the desktop's display
   mode. Its slot +0x38 with (the adapter number, 1, the address of +0x4C): the device capabilities.
4. Bytes +0x19C = 0, +0x208 = 0, +0x209 = 1; +0x17C = 0; +0x1A0 = 0; +0x224 = 0; +0x228 = 0; the 16-bit
   +0x20C = 0; +0x210, +0x220, +0x21C, +0x218, +0x214 = 1.0.
5. The adapter identifier is fetched into the local record (slot +0x14 with (the adapter number, 0, the
   record)). When that returns 0: 0x00653560 with the record's address, and its result goes to +0x230.

Against 2003: the same constructor up to step 3 (members, the desktop mode, the capabilities). The 2003 tail
tests the identifier's vendor and device numbers in a switch and sets one global bool; the game hands the
whole record to 0x00653560 instead. Many members are new.

### 8.2 Not written up

- **0x00654320 (slot 4), 0x006545D0 (slot 10) and 0x00653190 (slot 20)** are the display's two "initialise"
  members and its "swap the buffers". Each has a 2003 counterpart in the PC display file, but the game's code
  is different work: the Direct3D 9 presentation parameters, the window-style handling and, in the swap, a
  loop that waits for a lost device (its texts "******* SwapBuffers : Present failed!" and "******* WAITING
  FOR DEVICE" are in the game) are not in the 2003 file. They need a description from the game alone.
- **0x00654B20 and 0x00654CE0** release and re-create what a device reset invalidates; **0x00653560** sorts
  the video card into a class from its identifier. Nothing in the 2003 libraries matches them.

---------------------------------------------------------------------------------------------------

## 9. What to check first when building

- Every file here is one of the back end's own source files: the base context and font; the Direct3D
  context; the device; the display; the texture file (which also holds §5.3 as a file-local helper); the
  primitive-buffer file (buffer, buffer stream, `VertsToPrims`); the primitive-stream file; the shader base;
  the error shader; the shader set-up file. The to-do list files several of them under the class of their
  caller.
- §5.3 and `VertsToPrims` take arguments in registers; a file-local (static) helper is enough for that.
- The stacks' and state objects' small members, the "verify" macro and the colour's intensity are all
  expanded in place; write them as members defined in the class body.
- The float-heavy functions (§1.10, §2.2, §2.7, §5.4 step 10, §6.5) are x87 code with truncating conversions
  that save and restore the control word; expect the operand order given in each section to matter.

## 10. Not verified

- A later pass re-read §1.1, §1.3 to §1.6, §1.8 to §1.10 (the first print), §2.1 to §2.8, §3.1 to §3.4, §4.1
  to §4.4, §5.1 to §5.5, §6.1 to §6.6, §7.1 to §7.3 and §8.1 against full listings, from the game alone. The
  second print function of §1.10, the tail of §1.2 and the two functions of §1.7 were only spot-checked.
- The roles given to context slots by number (27, 26, 23, 18, 55, 68 to 73, 95, 107, 108, 120, 123, 127 to
  131, 134) come from how these functions use them and from the matching 2003 calls; their bodies were not
  read here.
- What 0x006A08E0, 0x00650420, 0x0065AE40, 0x00652B40, 0x00655180 and 0x0065B2A0 do was not read.
- The meaning of the description's float copied to L+0x54 (§1.6), of +0x20C and +0x544 … +0x554 (§2.2, §2.7)
  and of the extension identifiers that 2003 does not have (§2.5) is not known from this reading.
