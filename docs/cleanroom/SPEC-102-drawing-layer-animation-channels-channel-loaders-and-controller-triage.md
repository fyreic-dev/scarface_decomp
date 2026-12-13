# SPEC-102: drawing-layer animation: channels, channel loaders, two controller updates, and a triage of 104 open functions

Written by a reading session (examiner), separate from the writing session.
**Outside material: the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's computer
(marked `hnr-src-2003`).** Read there: the animation folder of the drawing library (the channel, animation,
pose, skeleton, multi-controller, camera, light, shader, billboard, visibility, expression and vertex-animation
sources and headers) and the two chunk-number headers of its constants folder. The companion animation
libraries were only searched by class name.
Every step in §2 to §6 was read again in the PC 1.00.2 game at the addresses given and says what the game
does. No code was compiled for this page; nothing here is confirmed by a match. No name from the 2003 tree
appears below: classes carry Scarface's own run-time type names, everything else is an address.

[SPEC-014](SPEC-014-engine-functions-and-public-libraries.md) measured this layer as heavily changed since
2003. This page agrees, with one exception: **the animation channels and their loaders are still the 2003
code**, with a handful of stated differences. Those are written up in full. The frame controllers were
redesigned; the character layer is new.

## 1. Triage of the whole list

Verdicts: **written** = the 2003 source explains the function and it is described below; **outline** = the
2003 source gives the function's structure (same role, same channel codes or chunk layout) but it is not
written up here; **changed** = a 2003 counterpart exists and the game's code is clearly different;
**none** = no counterpart found in the 2003 animation folder (class names were also searched in the headers
of the drawing library and the two companion animation libraries); **not determined** = not read closely
enough to say. "Outline", "changed" and "none" verdicts marked † rest on the function's calls and constants
only, not on a full reading.

### 1.1 Channels (the channel classes of `pure3d`): all still 2003 code

| Address | Size | Class | What | Verdict | § |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x00670410 | 111 | SimpleChannel | constructor | written | 2.1 |
| 0x006706C0 | 89 | IntChannel | constructor | written | 2.2 |
| 0x006707A0 | 89 | Float1Channel | constructor | written | 2.2 |
| 0x00670880 | 131 | Float2Channel | constructor | written | 2.2 |
| 0x00670AE0 | 145 | Vector2DOFChannel | constructor | written | 2.2 |
| 0x00670BF0 | 132 | Vector3DOFChannel | constructor | written | 2.2 |
| 0x00670D60 | 126 | QuaternionChannel | constructor | written | 2.2 |
| 0x00670E50 | 149 | StringChannel | constructor | written | 2.3 |
| 0x00670F40 | 110 | EntityChannel | constructor | written | 2.2 |
| 0x00671000 | 110 | BoolChannel | constructor | written | 2.2 |
| 0x006710F0 | 129 | ColourChannel | constructor | written | 2.2 |
| 0x00670C80 | 101 | Vector3DOFChannel | destructor | written | 2.4 |
| 0x00670DE0 | 101 | QuaternionChannel | destructor | written | 2.4 |
| 0x00670510 | 112 | StringChannel | slot 1, clean-up | written | 2.4 |
| 0x00670EF0 | 79 | StringChannel | destructor | written | 2.4 |
| 0x00670FB0 | 79 | EntityChannel | destructor | written | 2.4 |
| 0x0066F810 | 196 | Vector1DOFChannel | slot 4, value at a frame | written | 3 |
| 0x0066F940 | 301 | Vector2DOFChannel | slot 4, value at a frame | written | 3 |
| 0x0066FAB0 | 232 | Vector3DOFChannel | slot 4, value at a frame | written | 3 |
| 0x0066FCB0 | 236 | QuaternionChannel | slot 5, quaternion at a frame | written | 3 |

### 1.2 Channel loaders (`pure3d::DefaultChannelHandler`)

The class name is new, but its functions are the 2003 channel loader's, one per channel kind.

| Address | Size | What | Verdict | § |
| :--- | ---: | :--- | :--- | :--- |
| 0x00673410 | 345 | slot 5: pick the loader by chunk number | written | 4.1 |
| 0x00671200 | 300 | load an integer channel | written | 4.2 |
| 0x00671330 | 300 | load a one-float channel | written | 4.2 |
| 0x00671460 | 300 | load a two-float channel | written | 4.2 |
| 0x00671C60 | 300 | load a colour channel | written | 4.2 |
| 0x00671A00 | 289 | load a string channel | written | 4.3 |
| 0x00671B30 | 292 | load a bool channel | written; the bit packing is new | 4.4 |
| 0x00671590 | 1,135 | load a vector channel (one, two or three free axes; chunk numbers 0x121102 to 0x121104) | outline † | 4.5 |
| 0x006729A0 | 2,116 | load a rotation channel (plain and three compressed forms) | outline †; the compressed forms with 8, 6 and 4 bytes a key are newer than 2003 | 4.5 |
| 0x006700D0 | 328 | slot 6: stores 0, 0x2C or 0x1C through a pointer, by case; `ret 0x10` | none † | |

### 1.3 Frame controllers: redesigned

In the game a controller holds its own frame range and clamps the frame into it; the blend controller keeps
entries of 0x2C bytes that each carry a frame, a range and a cycle mode; after a frame is set, virtual slot
22 (+0x58) is called and its float result cached; cycle modes 3 and 5 clear a "running" byte. None of that
is in the 2003 controllers, which ask the animation to make a frame valid.

| Address | Size | Class | What | Verdict |
| :--- | ---: | :--- | :--- | :--- |
| 0x00669DD0 | 328 | AnimationFrameController | slot 22 (shared by every controller) | none † |
| 0x0066A7F0 | 104 | SimpleFrameController | slot 26: set the animation, with a start frame | changed: takes a reference to the new animation and releases the old; range becomes 0 to (frame count − 1), not below 0, through slot 16; then slot 14 with the start frame |
| 0x0066A8C0 | 148 | SimpleFrameController | slot 16: set the frame range | changed: returns when both ends are unchanged; stores them, clamps the frame (+0x28) into the range, caches slot 22's result at +0x1C, and sets the byte +0x2C to 0 for cycle modes 3 and 5, else 1 |
| 0x0066A160 | 334 | BlendFrameController | slot 8: advance | changed † (still multiplies the time by 0.001) |
| 0x0066AA00 | 398 | BlendFrameController | constructor | changed † |
| 0x0066AB90 | 491 | BlendFrameController | copy constructor | changed † |
| 0x0066ADF0 | 525 | BlendFrameController | slot 26: set the animation with a blend | changed † |
| 0x0066B000 | 111 | BlendFrameController | slot 14: set the frame | changed: acts on the last entry (count at +0x1C); clamps into that entry's range; same caching and cycle-mode byte as above |
| 0x0066B070 | 171 | BlendFrameController | slot 16: set the frame range | changed: the same on the last entry |
| 0x0066B160 | 296 | BlendFrameController | drop the oldest entry | changed † |
| 0x0066B290 | 255 | BlendFrameController | slot 32 | changed † |
| 0x006928C0 | 226 | MultiController | slot 14: set the frame | changed: frame based; clamps, then sets each track's frame scaled by the track's own length |
| 0x006929B0 | 271 | MultiController | slot 16 | changed † |
| 0x00692B60 | 324 | MultiController | slot 22 | changed † |
| 0x00693020 | 181 | MultiController | constructor | changed: three arguments (track count, a float length, a float rate) |
| 0x00692DB0 | 152 | MultiControllerLoader | helper | changed † |
| 0x0066A580 | 116 | DefaultFrameControllerHandler | slot 4: is this controller type handled | outline †: compares the type with eleven four-letter codes (0x4E525450, 0x584554, 0x475142, 0x4D4143, 0x505845, 0x584645, 0x44414853, 0x4554494C, 0x53595350, 0x54525650, 0x58545256) |
| 0x0066B4D0 | 122 | DefaultFrameControllerHandler | constructor | changed † |
| 0x0066B630 | 1,829 | DefaultFrameControllerHandler | slot 5: build the controller for a type | outline †: one case per type, as the 2003 loader has, each making the controller and binding its target |
| 0x0066A600 | 254 | FrameControllerLoader | slot 6: load | outline † |

### 1.4 Controllers that apply an animation to a target

| Address | Size | Class | What | Verdict | § |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x006A1700 | 170 | VertexAnimController | slot 9: update | written | 5 |
| 0x0069F6E0 | 159 | ExpressionAnimationController | slot 9: update | written | 6 |
| 0x0068FF90 | 76 | (expression group) | index of an expression by name | outline † | |
| 0x00690760 | 89 | (expression mixer) | update, one argument | not determined | |
| 0x0069EDF0 | 651 | CameraAnimationController | slot 30: update, one animation | outline †: reads translation, look-at, field of view and the two clip planes; the up vector the 2003 code reads is not looked up | |
| 0x0069F080 | 1,075 | CameraAnimationController | slot 31: update, blended | outline † | |
| 0x0069EBC0 | 356 | CameraAnimationController | helper (uses 0.866 and a C-library maths import) | none † | |
| 0x006A1CB0 | 425 | LightAnimationController | slot 30 | outline †: colour, parameter, direction, attenuation, cone, enable, as in 2003 | |
| 0x006A1F10 | 2,013 | LightAnimationController | slot 31 | outline † | |
| 0x006A2810 | 461 | ShaderAnimationController | slot 9 | outline † | |
| 0x006A2CD0 | 601 | BillboardQuadGroupAnimationController | slot 9 | outline †: visibility, translation, width, height, distance, colour, offset as in 2003; a rotation and one more float are new, the three "range" channels are gone | |
| 0x0066F5F0 | 217 | BillboardQuadGroupAnimationController | helper | not determined | |
| 0x006A18E0 | 101 | CompDrawVisibilityAnimationController | slot 9 | outline † | |
| 0x006A1310 | 98 | ParticleController | slot 25 | not determined (its 2003 counterpart would be in the effects folder, not read) | |
| 0x006A13C0 | 252 | ParticleController | constructor | not determined | |

### 1.5 Animation, skeleton, pose, expression and vertex-animation data

| Address | Size | Class | What | Verdict |
| :--- | ---: | :--- | :--- | :--- |
| 0x0066E680 | 1,295 | AnimationLoader | slot 6: load | changed †: sub-chunk numbers 0x121008 and 0x121401 are newer than 2003 |
| 0x0066E320 | 458 | AnimationLoader | helper (sub-chunk 0x121006) | changed † |
| 0x0066E160 | 446 | AnimationGroup | build a group | changed † |
| 0x00668EC0 | 1,431 | SkeletonLoader | slot 6: load | changed: chunk numbers 0x23001 to 0x23003, a range still free in 2003 |
| 0x00668C40 | 430 | Skeleton | constructor | changed: three arguments, several separate arrays |
| 0x00668BB0 | 97 | Skeleton | helper | changed † |
| 0x00669A20 | 146 | Pose | constructor | changed † |
| 0x00669680 | 144 | Pose | slot 11 | changed † |
| 0x0066D270 | 267 | PoseAnimationController | helper | changed † |
| 0x00690020 | 119 | ExpressionGroup | constructor | outline † |
| 0x006900A0 | 105 | ExpressionGroup | destructor | outline † |
| 0x0068FDE0 | 357 | ExpressionLoader | slot 6: load | outline † |
| 0x00690CC0 | 164 | VertexOffsetExpressionMixer | constructor | changed † |
| 0x00690B80 | 309 | VertexOffsetExpressionMixer | helper | changed † |
| 0x006AA280 | 115 | VertexAnimController | apply a key to the object | changed † (the 2003 function of this role is many times longer) |
| 0x006AA400 | 109 | VertexAnimObject | destructor | not determined |
| 0x006AD300 | 165 | VertexAnimKeyFrame | destructor | outline † |
| 0x006AD3B0 | 1,547 | VertexAnimKeyFrameList | load the offset lists | changed †: lists are told apart by four-letter tags |
| 0x006AD9C0 | 95 | VertexAnimKeyFrameList | helper | none † |
| 0x006ADA40 | 194 | VertexAnimKeyFrameList | destructor | none † |
| 0x006ADB10 | 435 | VertexAnimKeyFrameList | load (sub-chunk 0x121306) | none † |
| 0x006A5350 | 284 | VertexAnimPrimGroup | constructor | none |
| 0x006A5470 | 348 | VertexAnimPrimGroup | constructor | none |
| 0x006A5650 | 175 | VertexAnimPrimGroup | slot 8 | none |
| 0x006A5700 | 418 | VertexAnimPrimGroup | slot 13 | none |

### 1.6 The character layer: new in Scarface

No class of these names or roles is in the 2003 drawing library or its two companion animation libraries.

| Address | Size | Class | What | Verdict |
| :--- | ---: | :--- | :--- | :--- |
| 0x0066BD90 | 100 | CharacterAnimationLayer | constructor | none |
| 0x0066C4F0 | 331 | CharacterAnimationLayer | slot 10 | none |
| 0x0066CC40 | 362 | CharacterAnimationLayer | helper | none |
| 0x0066E0F0 | 93 | CharacterAnimationLayer | helper | none |
| 0x0066CA80 | 123 | CharacterController | constructor | none |
| 0x006697B0 | 123 | CharacterPose | slot 7 | none |
| 0x00669910 | 176 | CharacterPose | slot 11 | none |
| 0x00669C50 | 248 | CharacterPose | constructor | none |
| 0x0066CDE0 | 564 | CharacterPoseAnimationController | helper | changed †: descends from the 2003 pose controller's blended update |
| 0x0066D0F0 | 266 | CharacterPoseAnimationController | helper | changed † |
| 0x0066D780 | 939 | CharacterPoseAnimationController | slot 31 | changed † |
| 0x0066BF90 | 159 | HeadTrackingLayer | constructor | none |
| 0x0066C640 | 157 | HeadTrackingLayer | slot 5 | none |
| 0x0066C6E0 | 659 | HeadTrackingLayer | slot 6 | none |

**Counts (104):** written 29; outline, not written up 17; changed 32; none 21; not determined 5; public
library 0.

---------------------------------------------------------------------------------------------------

## 2. The channel classes

### 2.0 Layout and shared helpers

Every channel begins:

| Offset | Type | Meaning | Start |
| :--- | :--- | :--- | :--- |
| +0x00 | table pointer | | |
| +0x04 | `int` | interpolation word; not 0 means "interpolate between keys" | −1 |
| +0x08 | unsigned | the channel's four-letter code | 0 |
| +0x0C | pointer | the animation's memory block, or null when the channel owns its arrays | argument |
| +0x10 | unsigned | number of keys | argument |
| +0x14 | pointer to shorts | the key frames, one signed 16-bit frame number a key | allocated |

Tables: `pure3d::Channel` 0x0076922C, `pure3d::SimpleChannel` 0x0076923C, `pure3d::IntChannel` 0x00769268,
`pure3d::Float1Channel` 0x00769278, `pure3d::Float2Channel` 0x00769288, `pure3d::Vector1DOFChannel`
0x007692B4, `pure3d::Vector2DOFChannel` 0x007692D0, `pure3d::Vector3DOFChannel` 0x007692EC,
`pure3d::QuaternionChannel` 0x00769328, `pure3d::StringChannel` 0x00769348, `pure3d::EntityChannel`
0x00769358, `pure3d::BoolChannel` 0x00769368, `pure3d::ColourChannel` 0x00769378.

Helpers:

- **Block allocation**: 0x0066DED0, a member of the memory block, with (size in bytes, an alignment mask).
  The mask is 3 for arrays and 7 for a channel object.
- The memory block is reference counted: its virtual slot 0 adds a reference and slot 1 (+0x04) releases one.
- **Array construction**: 0x00401A90 (caller cleans up) with (array address, element size, count, the
  element's constructor). For the plain-data elements the constructor passed is the empty function
  0x0046D130.
- **Bracketing keys**: 0x0066F060, a member of the channel, with (the frame as a float, the address of a
  begin index, the address of an end index); it returns true when the frame lies strictly between two
  keys. It is not on this page's list.

Differences from 2003 that hold for the whole family: the memory block is reference counted (2003 only
kept the pointer); the constructors zero the frame array; where 2003 constructs each element in place after
a block allocation, the game leaves nothing for plain-data elements.

### 2.1 0x00670410: `pure3d::SimpleChannel`'s constructor

`(key count, memory block)`; the callee removes 8 bytes; returns `this`. No exception frame.

1. +0x04 takes −1 and +0x08 takes 0; the table 0x0076923C is stored; +0x0C takes the block, +0x10 the count,
   +0x14 null. (The base class's own table is never stored separately.)
2. When the block is null: the frame array is `OperatorNew` of (count times 2) bytes. Otherwise it is the
   block allocation of (count times 2, 3), and after storing it the block's slot 0 is called through +0x0C
   (one reference for the channel).
3. The frame array is filled with zero bytes over (the count at +0x10, read again, times 2) bytes; the fill
   is expanded in place as a word fill and a byte fill.

### 2.2 The typed constructors

All take `(key count, memory block)`, remove 8 bytes, return `this`, and have no exception frame. Each
calls §2.1 with both arguments, stores its own table, sets its value pointer to null, and then allocates
the value array: with the block null, from `OperatorNew`; otherwise by the block allocation with mask 3.
The value pointer is at +0x18 except where the table says otherwise.

| Address | Class | Bytes a key | With no block | With a block | Extra |
| :--- | :--- | :--- | :--- | :--- | :--- |
| 0x006706C0 | IntChannel | 4 | plain allocation | plain | |
| 0x006707A0 | Float1Channel | 4 | plain allocation | plain | the same instructions as the integer one but for the table |
| 0x00670880 | Float2Channel | 8 | allocation, then array construction (8, count, the empty constructor) when the allocation is not null; a null allocation is stored as null | plain | |
| 0x00670AE0 | Vector2DOFChannel | 8 | as Float2Channel | plain | before allocating: +0x18 (the fixed axis) = 0, +0x1C, +0x20, +0x24 (the constant vector) = 0; the value pointer is at +0x28 |
| 0x00670BF0 | Vector3DOFChannel | 12 | allocation, then array construction (12, count, the empty constructor) | plain | |
| 0x00670D60 | QuaternionChannel | 16 | allocation, then array construction (16, count, the empty constructor) | plain | |
| 0x006710F0 | ColourChannel | 4 | allocation, then array construction (4, count, the empty constructor) | plain | |
| 0x00670F40 | EntityChannel | 4 | plain allocation | plain | afterwards, in both cases, the array is zero-filled over (count times 4) bytes |
| 0x00671000 | BoolChannel | see right | plain allocation | plain | the array is a bit set: the word count is ((count − 1) shifted right by 5, unsigned) plus 1, the size 4 times that; afterwards the array is zero-filled over that size |

In the block case the sizes are formed by repeated doubling of the count read from +0x10. In the Float2,
Vector2DOF, Vector3DOF, Quaternion and Colour constructors the count is read once into a register before the
allocation and reused for the array construction.

The bool channel differs from 2003, which keeps one start state and no value array (see §4.4).

### 2.3 0x00670E50: `pure3d::StringChannel`'s constructor

Same shape. The elements are 4-byte name objects whose constructor is 0x00409CE0.

- With no block: `OperatorNew` of (count times 4, plus 4) bytes. When it is not null, the count is stored in
  the first word and array construction runs on the address after it with (4, count, 0x00409CE0); the value
  pointer (+0x18) is that address. When it is null the value pointer is null.
- With a block: the block allocation of (count times 4, 3) is stored; then a loop over the keys (unsigned
  compare against +0x10) constructs each element in place with 0x00409CE0, skipping an element whose address
  is null.

The 2003 string channel ignores the memory block; the game's does not.

### 2.4 Clean-up and destructors

**0x00670510, `pure3d::StringChannel` slot 1.** No arguments. When the block (+0x0C) is null and the value
pointer is not null: the element count is read from the word before the array; the elements are destroyed
from the last to the first by the empty function 0x005E1BB0; the allocation (the address 4 bytes before the
array) goes to `OperatorDelete`. The value pointer is set to null. Then the base part, expanded in place:
when the block is null, the frame array goes to `OperatorDelete` and +0x14 is set to null; otherwise, when
the block is not null, its slot 1 is called and +0x0C set to null, and +0x14 is set to null.

**0x00670EF0, `pure3d::StringChannel`'s destructor.** Stores its own table, calls 0x00670510, stores the
table 0x0076923C, runs the same base part a second time (expanded in place again), then stores 0x0076922C.

**0x00670FB0, `pure3d::EntityChannel`'s destructor.** The same with its own table and its own slot 1,
0x00670580.

**0x00670C80, `pure3d::Vector3DOFChannel`'s destructor, and 0x00670DE0, `pure3d::QuaternionChannel`'s.**
The two have the same instructions but for the table and the final jump. The own table is stored. When the
block is null, the value array goes to `OperatorDelete`. The value pointer is set to null. Then the base
part as above (both of its branches end the function), each branch ending in a tail jump to the base
class's destructor: `pure3d::VectorChannel::~VectorChannel` (0x00670990) and
`pure3d::RotationChannel::~RotationChannel` (0x00670CF0).

## 3. Reading a value at a frame

All four take `(float frame, output pointer)`, remove 8 bytes, and have two `int` locals, begin and end.
None has an exception frame. The common shape:

1. 0x0066F060 with (frame, address of begin, address of end).
2. When it returns false, or the interpolation word (+0x04) is 0: the output is the value at the begin
   index. (The index is read from the local again.)
3. Otherwise the difference is (frame minus the begin key's frame, converted from the 16-bit number). When
   the difference equals 0.0 (an unordered-aware compare of a copy against the constant), the output is the
   value at begin.
4. Otherwise a factor is formed, the difference divided by (the end key's frame minus the begin key's
   frame); the two frame numbers are subtracted as integers and the result is used as an integer divisor.
   Each output component is (the end value minus the begin value) times the factor, plus the begin value.

| Address | Class | Particulars |
| :--- | :--- | :--- |
| 0x0066FAB0 | Vector3DOFChannel, slot 4 | three components from 12-byte elements at +0x18, written x, y, z |
| 0x0066F810 | Vector1DOFChannel, slot 4 | first the output takes the constant vector (+0x1C, +0x20, +0x24); then only the component whose index is at +0x18 is written, from 4-byte elements at +0x28 |
| 0x0066F940 | Vector2DOFChannel, slot 4 | first the output takes the constant vector; the two free components are chosen through a table of three index pairs at 0x007F24D0, indexed by the fixed axis at +0x18 (fixed axis 0 leaves components 1 and 2 free; fixed axis 1 leaves 0 and 2; fixed axis 2 leaves 0 and 1); elements are 8 bytes at +0x28. The members are read again from the object for every store |
| 0x0066FCB0 | QuaternionChannel, slot 5 | elements are 16 bytes at +0x18; in step 4 the output is made by 0x00662BA0 called on the output with (address of the begin value, address of the end value, the factor) |

Differences from 2003: in the one-axis channel the 2003 expression divides the value difference by the key
distance and multiplies by the frame difference; the game forms the factor first, as the other channels do.
The pair table of the two-axis channel is a static table in the data, not a local array built on the stack.

## 4. The channel loaders

All are members of `pure3d::DefaultChannelHandler` taking `(chunk file, a second pointer, memory block)`
and removing 12 bytes. They return the new channel. No exception frames.

Reading from the file: 0x006EB050, called on the object at +0x284 of the chunk file, with (destination,
element count, element size, 1). 0x006EB350 on the chunk file gives the current chunk's number; 0x006EB110
says whether sub-chunks remain; 0x006EB150 enters the next sub-chunk and returns its number; 0x006EB300
leaves it.

### 4.1 0x00673410: slot 5, pick the loader

The chunk number minus 0x00121100 is the case index; above 0x14 the result is null. A byte table of 21
entries at 0x00673554 maps the index to one of ten jump targets:

| Index | Loader |
| :--- | :--- |
| 0 | 0x00671330 (one float) |
| 1 | 0x00671460 (two floats) |
| 2, 3, 4 | 0x00671590 (vector) |
| 5 and 0x11 to 0x14 | 0x006729A0 (rotation) |
| 6 | 0x00671A00 (string) |
| 7 | 0x00673260 (entity; already matched) |
| 8 | 0x00671B30 (bool) |
| 9 | 0x00671C60 (colour) |
| 0x0E | 0x00671200 (integer) |
| 0x0A to 0x0D, 0x0F, 0x10 | none: null |

Each case passes the three arguments on unchanged and returns at once (each has its own return). The 2003
dispatcher has one compressed-rotation chunk number (index 0x11); indices 0x12 to 0x14 are newer.

### 4.2 0x00671200, 0x00671330, 0x00671C60 and 0x00671460

The integer, one-float and colour loaders have identical instructions but for the constructor called
(0x006706C0, 0x006707A0, 0x006710F0).

1. Three 4-byte reads: a version (not used), the channel code, the key count. The version and the count
   are read into the same place (the first argument's stack slot, free once the file pointer is in a
   register); the code goes to the function's one local.
2. The channel: when the block argument is null, `OperatorNew` of 0x1C bytes and the constructor with (count,
   null); otherwise the block allocation of (0x1C, 7) and the constructor with (count, block). When either
   allocation gives null the channel pointer is null, and the game goes on to use it without a test.
3. The channel's +0x08 takes the code.
4. The frames are read: (the frame array, count, 2, 1). The values are read: (the value array, count, 4, 1).
5. While sub-chunks remain: enter the next; when its number is 0x00121110, two 4-byte reads follow (a
   version, not used, and a mode) and the channel's +0x04 takes the mode; leave the sub-chunk.
6. Return the channel.

The two-float loader 0x00671460 differs in one place: the values are read with an element count of twice
the key count (constructor 0x00670880).

### 4.3 0x00671A00: the string loader

0x10C bytes of locals, among them a text buffer of 256 bytes.

1. The same three reads, the same channel creation with the constructor 0x00670E50.
2. +0x08 takes the code. The frames are read as in §4.2.
3. For each key (unsigned compare): one byte is read, the length; that many bytes are read into the buffer;
   a zero is stored after them; 0x006683C0 is called on the key's element (value array plus 4 times the
   index) with the buffer's address.
4. Return the channel. There is no sub-chunk loop.

### 4.4 0x00671B30: the bool loader

1. Reads: a version (4 bytes), the code (4), a start value (2), the count (4). A flag is "the start value
   equals 1"; the game computes it between the third and the fourth read.
2. The channel is created as in §4.2 but with **count plus 1** keys (constructor 0x00671000).
3. +0x08 takes the code. The frames are read into the frame array starting at its second entry: (frame
   array plus 2 bytes, count, 2, 1). The first entry is then set to 0xFFFF.
4. For each of the (count plus 1) keys in order: when the flag is true, the bit for that key is set in the
   bit array (bit number counted from 0 in each 32-bit word, moving to the next word after bit 31); then the
   flag is inverted.
5. Return the channel. No sub-chunk loop.

So the game stores the state after every key, as one bit each, with an extra first key at frame −1 holding
the start state. The 2003 channel stores only the start state and counts keys when asked. The constructor
(§2.2) and the reader of a bool channel follow from this and differ from 2003 in the same way.

### 4.5 The two long loaders (not written up)

0x00671590 (vector) and 0x006729A0 (rotation) begin and end like §4.2 (the reads, the two ways to create
the channel, the 0x00121110 sub-chunk). The vector loader chooses among the three constructors by the
chunk number (0x00121102 has one free axis). The rotation loader chooses among the plain constructor
0x00670D60 and three compressed ones. Neither was read instruction by instruction.

## 5. 0x006A1700: `pure3d::VertexAnimController` slot 9, update

No arguments, plain return, no exception frame. 0x18 bytes of locals: a begin index, a first frame (float), a
first key (pointer), an end index, a second frame, a second key, at rising addresses in that order.

Members: +0x28 the frame, +0x30 the animation, +0x34 the vertex-animation object.

1. The animation's group 0: 0x0066DF70 on the animation with 0. In that group the channel with code
   0x58545256 and kind 0x00544E49: 0x0066DF20 with (code, kind). When there is none, return.
2. 0x0066F060 on the channel with (frame, address of the begin index, address of the end index); its result
   is not used.
3. 0x0066F150 on the channel with (the begin index, address of the first frame, address of the first key).
4. 0x006AA280 on the object with (the first key, 1).
5. When the begin index equals the end index, return.
6. 0x0066F150 with (the end index, address of the second frame, address of the second key).
7. A factor: (frame minus the first frame) divided by (the second frame minus the first frame).
8. 0x006AA300 on the object with (the second key, the factor, the channel's interpolation word +0x04).

Differences from 2003: the 2003 update walks every group of the animation and passes each group's number
on; the game uses group 0 only and passes 1. The 2003 code first makes the frame valid through the
animation and returns when there is no animation or no object; the game does neither. The 2003 code finds
both end keys with one call; the game finds the indices first and then fetches each key.

## 6. 0x0069F6E0: `pure3d::ExpressionAnimationController` slot 9, update

No arguments, plain return, no exception frame. 8 bytes of locals (the value read, and a copy of it).

Members: +0x28 the frame, +0x30 the animation, +0x34 the expression mixer, +0x38 a value handed to the mixer,
+0x3C a count and +0x40 an array of that many words.

1. The array at +0x40 is zeroed, one word a step, over the count at +0x3C (signed compare; both members are
   read again each step).
2. The group count is the word at +0x24 of the animation. For each group index below it (signed):
   - the group is 0x0066DF70 on the animation with the index;
   - the channel with code 0x00455453 and kind 0x31544C46 is looked up in it (0x0066DF20); when there is
     none, go on to the next group;
   - 0x0066F280 on the channel with (frame, address of the value);
   - the value is copied to the second local;
   - 0x0068FF90 on the object at +0x0C of the mixer with (the group's address plus 4) gives an index;
   - the copied value is stored at that index of the float array at +0x10 of the mixer.
3. 0x00690760 on the mixer with the word at +0x38.

Differences from 2003: the 2003 controller has separate "one animation" and "blended" updates and sets each
state on the mixer by name; the game has this one update, clears a per-controller array first, writes the
states straight into the mixer's array, and passes an extra value to the mixer's update.

## 7. What to check first when building

- The channel family is the safest part of this page: thirteen constructors, five clean-up functions and four
  readers with no float expression more complicated than a linear blend.
- §4.2's three identical loaders should come from one piece of source written three times (or once, as a
  template over the channel class).
- §1.3 and §1.6 need to be read from the game alone; the 2003 source will mislead there.
