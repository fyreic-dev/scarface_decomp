# SPEC-102: drawing-layer animation: channels, channel loaders, two controller updates, and a triage of 104 open functions

Written by a reading session (examiner), separate from the writing session.
**Outside material: the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's computer
(marked `hnr-src-2003`).** Read there: the animation folder of the drawing library (the channel, animation,
pose, skeleton, multi-controller, camera, light, shader, billboard, visibility, expression and vertex-animation
sources and headers) and the two chunk-number headers of its constants folder. The companion animation
libraries were only searched by class name.
Every step in §2 to §14 was read again in the PC 1.00.2 game at the addresses given and says what the game
does. §4.5, §4.6 and §7 to §14 were added in a second pass on 13 December 2026; for that pass the effects
folder's controller source and header were read as well. No code was compiled for this page; nothing here is confirmed by a match. No name from the 2003 tree
appears below: classes carry Scarface's own run-time type names, everything else is an address.

[SPEC-014](SPEC-014-engine-functions-and-public-libraries.md) measured this layer as heavily changed since
2003. This page agrees, with one exception: **the animation channels and their loaders are still the 2003
code**, with a handful of stated differences. Those are written up in full. The frame controllers were
redesigned; the character layer is new.

## 1. Triage of the whole list

Verdicts: **written** = the 2003 source explains the function and it is described below; **changed** = a
2003 counterpart exists and the game's code is clearly different; **none** = no counterpart found in the
2003 animation folder (class names were also searched in the headers of the drawing library and the two
companion animation libraries). A "changed" verdict followed by a section number means the function is
nevertheless written up, from the game. "Changed" and "none" verdicts marked † rest on the function's calls
and constants only, not on a full reading. (A first pass of this page also had "outline" and "not
determined" verdicts; the second pass resolved all of them.)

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
| 0x00671590 | 1,135 | load a vector channel (one, two or three free axes; chunk numbers 0x121102 to 0x121104) | written | 4.5 |
| 0x006729A0 | 2,116 | load a rotation channel (plain and four packed forms) | changed; the packed forms with 6, 4 and 3 bytes a key are newer than 2003 | 4.6 |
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
| 0x0066A580 | 116 | DefaultFrameControllerHandler | slot 4: is this controller type handled | written (§7.2): fourteen four-letter codes |
| 0x0066B4D0 | 122 | DefaultFrameControllerHandler | constructor | changed † |
| 0x0066B630 | 1,829 | DefaultFrameControllerHandler | slot 5: build the controller for a type | written (§7.3) |
| 0x0066A600 | 254 | FrameControllerLoader | slot 6: load | written (§7.1) |

### 1.4 Controllers that apply an animation to a target

| Address | Size | Class | What | Verdict | § |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x006A1700 | 170 | VertexAnimController | slot 9: update | written | 5 |
| 0x0069F6E0 | 159 | ExpressionAnimationController | slot 9: update | written | 6 |
| 0x0068FF90 | 76 | ExpressionGroup (not the controller it is filed under) | index of an expression by name | written | 13.2 |
| 0x00690760 | 89 | VertexOffsetExpressionMixer | update, one argument | changed | 13.4 |
| 0x0069EDF0 | 651 | CameraAnimationController | slot 30: update, one animation | written | 8.2 |
| 0x0069F080 | 1,075 | CameraAnimationController | slot 31: update, blended | written | 8.3 |
| 0x0069EBC0 | 356 | file-local helper of the camera controller's source | the camera-cut test | changed | 8.1 |
| 0x006A1CB0 | 425 | LightAnimationController | slot 30 | written | 9.1 |
| 0x006A1F10 | 2,013 | LightAnimationController | slot 31 | written | 9.2 |
| 0x006A2810 | 461 | ShaderAnimationController | slot 9 | written | 10 |
| 0x006A2CD0 | 601 | BillboardQuadGroupAnimationController | slot 9 | written | 11 |
| 0x0066F5F0 | 217 | Float2Channel (not the controller it is filed under) | value at a frame | written | 3 |
| 0x006A18E0 | 101 | CompDrawVisibilityAnimationController | slot 9 | changed | 12 |
| 0x006A1310 | 98 | ParticleController | slot 25: reset | changed | 14.1 |
| 0x006A13C0 | 252 | ParticleController | copy constructor | changed | 14.1 |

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
| 0x00690020 | 119 | ExpressionGroup | constructor | written (§13.1) |
| 0x006900A0 | 105 | ExpressionGroup | destructor | written (§13.1) |
| 0x0068FDE0 | 357 | ExpressionLoader | slot 6: load | written (§13.3) |
| 0x00690CC0 | 164 | VertexOffsetExpressionMixer | constructor | changed † |
| 0x00690B80 | 309 | VertexOffsetExpressionMixer | helper | changed † |
| 0x006AA280 | 115 | VertexAnimController | apply a key to the object | changed † (the 2003 function of this role is many times longer) |
| 0x006AA400 | 109 | VertexAnimObject | destructor | changed (§14.2) |
| 0x006AD300 | 165 | VertexAnimKeyFrame | destructor | changed (§14.3) |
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

**Counts (104):** written from the 2003 source and the game 44; changed 40, of which 8 are nevertheless
written up from the game (0x006729A0, 0x0069EBC0, 0x006A18E0, 0x00690760, 0x006A1310, 0x006A13C0, 0x006AA400
and 0x006AD300); none 20; outline 0; not determined 0; public library 0. Before the second pass the counts
were 29, 32, 21, with 17 in outline and 5 not determined.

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

All five take `(float frame, output pointer)`, remove 8 bytes, and have two `int` locals, begin and end.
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
| 0x0066F5F0 | Float2Channel, value at a frame (called from §11) | two floats from 8-byte elements at +0x18; in steps 2 and 3 the pair is copied as two plain words; in step 4 both floats are blended, the first then the second |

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

### 4.5 0x00671590: the vector loader

Same arguments and return as the others. 0x1C bytes of locals. The chunk number is fetched once (0x006EB350)
and 0x00121102 subtracted: 0 is the one-axis case, 1 the two-axis case, 2 the three-axis case; anything else
returns null. The compiled order is three-axis, two-axis, one-axis; each case is complete in itself (its own
reads, creation, sub-chunk loop and return), except that a case that finds no sub-chunk at all leaves
through the one-axis case's return.

Throughout, the version and the key count are read into the first argument's stack slot (the file pointer is
in a register by then), and the interpolation mode is later read into the third argument's slot (the block
is in a register).

**Three free axes (0x00121104).**

1. Three 4-byte reads: the version (not used), the code (into a local), the count.
2. The channel is created as in §4.2 with 0x1C bytes and the constructor 0x00670BF0.
3. +0x08 takes the code. The frames are read (frame array, count, 2, 1). The values are read (the array at
   +0x18, three times the count, 4, 1).
4. The sub-chunk loop of §4.2 step 5.

**Two free axes (0x00121103).**

1. Reads: the version (4 bytes); the code (4); the fixed axis (2 bytes, kept sign-extended in a register);
   then the constant vector as three separate 4-byte reads into three neighbouring locals; then the count
   (4).
2. The channel is created with 0x2C bytes and the constructor 0x00670AE0.
3. +0x08 takes the code, +0x18 the fixed axis, +0x1C, +0x20 and +0x24 the constant vector. The frames are
   read. The values are read (the array at +0x28, twice the count, 4, 1).
4. The sub-chunk loop.

**One free axis (0x00121102).**

1. Reads: the version; the code; the free axis (2 bytes, sign-extended); the constant vector in **one** read
   of three 4-byte elements; the count.
2. The channel is created with 0x2C bytes and the constructor 0x00670A00
   (`pure3d::Vector1DOFChannel`'s, already matched).
3. +0x08 takes the code, +0x18 the axis, +0x1C to +0x24 the constant vector. The frames are read. The values
   are read (the array at +0x28, the count, 4, 1).
4. The sub-chunk loop.

The code and the constant vector of the one-axis case use other stack slots than those of the two-axis case
(the code of the one-axis case sits where the two-axis case keeps the constant's z), so each case declares
its own locals. As in §4.2, a null allocation leaves a null channel that is then used without a test.

Difference from 2003: the 2003 one-axis case reads the constant vector as three separate floats, the way the
game's two-axis case does; otherwise the three cases are the 2003 ones statement for statement.

### 4.6 0x006729A0: the rotation loader

Same arguments and return. 0x14 bytes of locals. The chunk number minus 0x00121105 is the case index; above
15 the result is null. A byte table of 16 entries at 0x006731D4 maps it to one of six jump targets (table at
0x006731BC): index 0 is the plain case; indices 12, 13, 14 and 15 (chunk numbers 0x00121111 to 0x00121114)
are the four packed cases; every other index returns null. Each case is complete in itself, with its own
copy of the sub-chunk loop of §4.2 step 5 and its own return.

In every case the channel object is 0x1C bytes, created as in §4.2, +0x08 takes the code, and the frames are
read as (frame array, count, 2, 1). The count is read into the first argument's slot, and the mode of the
sub-chunk into the third argument's slot.

| Case | Chunk | Constructor | Values read into +0x18 as (elements, element size) | After the read |
| :--- | :--- | :--- | :--- | :--- |
| plain | 0x00121105 | 0x00670D60 | (four times the count, 4) | reordered unless the version is 1 |
| 8 bytes a key | 0x00121111 | 0x00671DB0 | (four times the count, 2) | reordered unless the version is 1 |
| 6 bytes a key | 0x00121112 | 0x00671FF0 | (three times the count, 2) | nothing |
| 4 bytes a key | 0x00121113 | 0x00672260 | (the count, 4) | nothing |
| 3 bytes a key | 0x00121114 | 0x006724B0 | (three times the count, 1) | nothing |

The first three reads are the version, the code and the count. In the plain and the 8-byte cases the version
is kept in a local (and the code in the neighbouring one; the two cases use the two slots the other way
round); in the other three cases the version is read into the first argument's slot and overwritten by the
count.

**The reordering, plain case.** For every key, the four floats (a, b, c, d) of the element become
(b, c, d, a): the element is first copied to a local four-float temporary, and then its four members are
written from the temporary's second, third, fourth and first member. The first of these four stores is a
plain word move; the other three go through the float stack. The value pointer is read from the channel
again before every store. The compiler has unrolled this loop four keys at a time, with a remainder loop;
the source is one plain loop over the keys. The temporary lies over the version's slot and the three words above
it; the version has been tested by then.

**The reordering, 8-byte case.** For every key (an unsigned counter; skipped when the count is 0), the four
16-bit members (a, b, c, d) become (b, c, d, a) in the same sense: the key is read as two 32-bit words, and
the four 16-bit stores take the high half of the first word, the low half of the second, the high half of
the second, and the low half of the first. The value pointer is read again before every store. This loop is
not unrolled.

Differences from 2003: the 2003 rotation loader reads the plain keys into a scratch buffer, looks for a
"format" sub-chunk as well as the mode, and then builds the channel in one of two ways by that format. The
game reads straight into the channel, has no format sub-chunk, and uses the version word to decide on the
reordering. 2003 has only the plain and the 8-byte chunk numbers; the 6-, 4- and 3-byte ones are newer.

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

## 7. The frame-controller loader and its default handler

### 7.1 0x0066A600: `pure3d::FrameControllerLoader` slot 6, load

`(address for the object, address for its key, chunk file, store)`; the callee removes 16 bytes. No exception
frame. 0x110 bytes of locals, among them a 256-byte name buffer.

Members: +0x0C a status word, +0x14 the number of handlers, +0x18 the handler pointers, stored in the loader
itself one after another.

1. Reads (through 0x006EB050 as in §4): the version (4 bytes); a length byte; that many bytes into the name
   buffer; the controller type (4 bytes). The zero that ends the name is stored after the type read's
   arguments are pushed and before its call.
2. The result starts as null. For every handler, with an unsigned counter kept in a local and compared with
   +0x14 each pass: the handler's slot 4 (+0x10) is called with the type; when it returns exactly 1, the
   handler's slot 5 (+0x14) is called with (name buffer, type, version, chunk file, store), its result
   becomes the result, and the status word takes 1 when the result is null and 0 when it is not. The loop
   does not stop at the first handler that answers.
3. The result is stored through the first argument. The key of the name (0x006DC230, caller cleans up, with
   the buffer and 0) is stored through the second argument.

Differences from 2003: the 2003 loader first tries its own built-in type check and builder and only then
its handlers, returning at the first handler that accepts the type, and prints a message when none does.
In the game the built-in part has moved into the default handler (§7.2, §7.3), every handler is asked, the
builder also receives the version, and nothing is printed.

### 7.2 0x0066A580: `pure3d::DefaultFrameControllerHandler` slot 4, is this type handled

One argument, the type; the callee removes 4 bytes; returns a bool. It is true for fourteen four-letter
codes and false otherwise: 0x4E525450, 0x00584554, 0x00475142, 0x004D4143, 0x00505845, 0x00584645,
0x44414853, 0x4554494C, 0x53595350, 0x4E525453, 0x53495650, 0x53495653, 0x54525650 and 0x58545256. The
compiler has turned the switch into a tree of compares (two of them written as subtractions from the
running value); the source is one switch whose cases all return true.

Differences from 2003: the 2003 list has thirteen types. The game drops the animated-object type and adds
0x53595350 and 0x54525650.

### 7.3 0x0066B630: `pure3d::DefaultFrameControllerHandler` slot 5, build the controller

`(name, type, version, chunk file, store)`; the callee removes 20 bytes; returns the controller or null. No
exception frame. 0x20C bytes of locals, among them two 256-byte name buffers.

**The reads.**

1. Four bytes, a four-letter code, which is at once replaced in its local by a cycle-mode number:
   0x444C4F48 gives 1, 0x00445746 gives 2, 0x4B434142 gives 3, 0x4B424446 gives 4, 0x44464B42 gives 5,
   anything else 0.
2. A start value, kept in a register as an `int`. When the version argument is less than 1 (unsigned), four
   bytes are read as a float and converted by truncation; otherwise four bytes are read as an `int`. The
   version is compared first, then the read's three constant arguments are pushed, then the branch is
   taken, so the two branches share those pushes.
3. Four more bytes; when they are not 0, the start value becomes 0.
4. The target's name: a length byte, then that many bytes into the first buffer, then a zero after them.
5. The animation's name, the same way, into the second buffer.

**The animation.** It starts as null. Unless the type is 0x53595350 or 0x00584645, the second name is turned
into a key (0x006683B0, caller cleans up) and looked up in the store: the store's slot 4 (+0x10) with (the
address of a one-word caster object whose table is 0x0072FA08, the key). The result is not tested.

**The cases.** A switch on the type (again a compare tree). Every case creates its controller with
0x006E97D0 (the size) and the class's constructor; a null allocation gives a null pointer that is then used
without a test. Then, in this order, on the controller:

- slot 6 (+0x18) with the name argument;
- slot 26 (+0x68) with (the animation, 0, 0) — not in the particle case;
- slot 18 (+0x48) with the cycle-mode number;
- slot 20 (+0x50) with the start value;
- the target is found (see the table); when it is null the controller is returned as it is;
- the "set the target" member of the table is called with the target, and the controller is returned.

| Type | Size | Constructor | How the target is found | Set the target |
| :--- | :--- | :--- | :--- | :--- |
| 0x004D4143 | 0xB0 | 0x0069EB50 | 0x0066B570 (store, first buffer) | 0x0069ED30 |
| 0x00475142 | 0x38 | 0x006A2C90 | 0x0066B600 (store, first buffer) | 0x006A29E0, with the first word of the array whose pointer is at +0x44 of the target |
| 0x00505845 | 0x44 | 0x0069F590 | 0x0066B5A0 (store, first buffer) | 0x0069F620 |
| 0x00584554 | 0x38 | 0x006A2AA0 | 0x0046CAA0 (store, first buffer) | 0x006A29E0 |
| 0x44414853 | 0x38 | 0x006A27C0 | the store's slot 4 with a caster whose table is 0x00737850 and the key of the first buffer | 0x006A29E0 |
| 0x4E525450 | 0x3C | 0x0066D200 | 0x00471E90 (store, first buffer) | 0x0066DB60, with the result of the target's slot 13 (+0x34) |
| 0x4554494C | 0xB0 | 0x006A1C50 | 0x0066B5D0 (store, first buffer) | 0x006A1E60 |
| 0x53495650 | 0x50 | 0x006A19E0 | the store's slot 4 with a caster whose table is 0x00737858 and the key of the first buffer | 0x006A1BC0 |
| 0x58545256 | 0x38 | 0x006A16B0 | 0x00475900 (store, first buffer) | 0x006A1800 |
| 0x00584645 and 0x53595350 | 0x50 | 0x006A1380 | the store's slot 4 with a caster whose table is 0x00737890 and the key of the first buffer | 0x006A1560 |

The five finders with their own address are plain functions taking (store, name) where the caller cleans
up. Each caster object is a one-word local holding only a table pointer; all of them, and the start value's
conversion, use the same stack slot.

Any other type returns null; this includes 0x4E525453, 0x53495653 and 0x54525650, which §7.2 accepts.

Differences from 2003: the 2003 builder reads a float frame offset and the two names, and nothing else; the
cycle-mode code and the word of step 3 are newer. It returns null when the animation is not found and when
the target is not found; the game does neither (the controller is returned without a target). 2003 sets
the name, the target, the animation and the frame in that order; the game sets the animation before the
target and sets a cycle mode. The animated-object case is gone; the particle case covers two type codes.

## 8. `pure3d::CameraAnimationController`

Members: +0x1C the number of play entries; +0x20 the entries, 0x2C bytes each, with the frame (float) at
+0x00, the weight (float) at +0x14 and the animation at +0x28 of an entry; +0xA8 the camera kind (0 a
vector camera, 1 a point camera); +0xAC the camera. The entry's getters are tiny functions: 0x004D6DE0
(animation), 0x0066A130 (frame), 0x004E1420 (weight).

Channel look-up is 0x0066DF20 on a group with (code, kind), as in §5. The codes: 0x4E415254 translation,
0x4B4F4F4C look, 0x00005055 up, each of kind 0x54434556; 0x00564F46 field of view, 0x504C434E near plane,
0x504C4346 far plane, each of kind 0x31544C46.

Camera members used: on a vector camera 0x006756B0 (position), 0x006755D0 (direction) and 0x00675640 (up),
on a point camera 0x0068B950 (position), 0x0068B8E0 (target) and 0x0068B9C0 (up), each with the address of
a vector; on either, slot 8 (+0x20) reads the field of view and the aspect ratio through two pointers, slot
7 (+0x1C) sets them (two floats), slot 9 (+0x24) sets the near plane and slot 11 (+0x2C) the far plane.

### 8.1 0x0069EBC0: the camera-cut test

A file-local helper. The frame pointer is its one stack argument (the caller cleans up); the translation
channel arrives in `esi` and the look channel in `edi`. 0x24 bytes of locals. No result.

1. Two floats: the floor of the frame, and the floor of (the frame plus 1.0). Both go through the C
   library's double-precision floor (the import at 0x0072F20C); the 8 bytes for its argument are reserved
   once and used for both calls.
2. A bool starts false. A distance (kept in the argument's own stack slot, once the pointer is in a
   register) and a dot product start at 0.
3. When the translation channel is not null: its slot 4 (+0x10) gives the value at the first float and then
   at the second, into two local vectors. The second is subtracted from the first, component by component,
   in place. The length of the difference (the square root of the squares summed z, then y, then x) is
   stored as the distance; when it is greater than 4.0 the bool becomes true.
4. When the look channel is not null and the bool is still false: the two values are fetched the same way.
   The dot product is summed z, then y, then x, each product with the second value as the first factor;
   it is stored; when it is less than 0.0 the bool becomes true.
5. The end has two forms. When both channels are not null and the bool is false: the frame is replaced by
   the first float only when the distance is greater than 1.0 and the dot product is less than 0.866. In
   the other form (a channel is null, or the bool is true): the frame is replaced by the first float when
   the bool is true.

Constants: 4.0 at 0x0076B5F4, 1.0 at 0x0076B5F8, 0.0 at 0x0076B5FC, 0.866 at 0x0076B600.

Differences from 2003: the 2003 helper has one threshold (0.5) and tests the length of the difference for
the translation and for the look vector alike, snapping the frame as soon as either exceeds it. The game's
thresholds, the dot product and the combined test are newer.

### 8.2 0x0069EDF0: slot 30, update from one animation

No arguments. No exception frame. 0x30 bytes of locals.

1. From the first entry: the animation, then its group 0 (0x0066DF70 with 0), then the frame, copied to a
   local. A local vector V is set to (0, 0, 0).
2. Three look-ups in the group: translation, look, up. Then §8.1 with the frame's address.
3. By the camera kind:
   - **1 (point camera).** When the translation channel is not null: its value at the frame goes into V, and
     the camera's position is set from V. Then, still inside that test, when the look channel is not null: a
     second local vector is zeroed and filled with the look value; a third takes the look value plus V
     (component by component, the look value first); the camera's target is set from the third. After both
     tests, when the up channel is not null: its value goes into V and the camera's up is set from V.
   - **0 (vector camera).** Three independent tests, each putting the channel's value into V and calling the
     matching member: translation and position, look and direction, up and up.
   - Any other kind: nothing.
4. The field-of-view channel is looked up. When it is not null: 0x0066F280 on it with (frame, the address of
   V's first float); the camera's slot 8 with the addresses of two locals; then slot 7 with (V's first
   float, the aspect ratio just read). The two locals reuse the slots that held the camera pointer and the
   up channel.
5. The near-plane channel: when not null, its value goes into V's first float and slot 9 is called with it.
6. The far-plane channel: the same with slot 11.

The camera pointer is read from +0xAC again for each of steps 4 to 6.

Differences from 2003: the 2003 update returns when there is no camera, runs the position through an offset
matrix and the look and up vectors through its rotation part, and knows one kind of camera. The game has
no null test and no offset matrix, and has the point-camera branch, whose target is the position plus the
look vector.

### 8.3 0x0069F080: slot 31, update from several animations

No arguments. No exception frame. 0x5C bytes of locals.

1. Three local vectors (position, look, up) and three local floats (field of view, near, far) are zeroed,
   and so is a counter.
2. When the entry count (+0x1C) is not 0, for each entry (the entry pointer steps by 0x2C; the counter is
   compared unsigned with +0x1C, read again through the saved `this`):
   1. The animation and its group 0; the frame, copied to a local; the weight W; and a local K, 1.0 (the
      float at 0x0076B5F8) minus W. A local vector V is zeroed.
   2. Six look-ups, in the order translation, look, up, field of view, near, far. Then §8.1 with the
      frame's address.
   3. Translation, when its channel is not null: the position vector is multiplied by K in place; the
      channel's value goes into V; then V times W is added to it. Look and up are treated the same way with
      their own vectors.
   4. Field of view, when its channel is not null: its value goes into V's first float, and the local
      becomes (that value times W) plus (K times the local). Near and far the same.
3. By the camera kind:
   - **1.** Position from the position vector; a temporary that is the look vector plus the position vector
     (the look vector first), and the target from it; up from the up vector. The temporary lies over the
     loop's V.
   - **0.** Position, direction and up from the three vectors.
   - Any other kind: return.
4. In both kinds: slot 8 with the addresses of two locals; slot 7 with (the field-of-view local, the aspect
   ratio read); slot 9 with the near local; slot 11 with the far local. The compiler has kept two full
   copies of this tail, one for each kind.

Differences from 2003: 2003 adds each animation's value times its weight (the first animation always with
weight 1.0); the game blends, scaling what has been gathered so far by (1 − weight) before adding. The
camera-kind branch and the missing null test are as in §8.2.

## 9. `pure3d::LightAnimationController`

Members: the play entries as in §8; +0xA8 the light kind (1 a point light, 2 a directional light; anything
else is treated as ambient-like and gets no position, direction or attenuation); +0xAC the light, or null
for an animation of the ambient colour.

Channels, by (code, kind): colour (0x00524C43, 0x00524C43); parameter (0x4D524150, 0x54434556); direction
(0x00524944, 0x54434556); attenuation (0x4E545441, 0x54434556); cone (0x454E4F43, 0x54434556); enable
(0x4C424145, 0x4C4F4F42). Getters: 0x0066FFC0 for a colour and 0x0066FE00 for a bool, both with (frame,
output address); slot 4 for a vector.

Light members: 0x00688C20 sets the colour (one packed word), 0x00688C80 the enable flag (one word), slot 10
(+0x28) the position (address of a vector), 0x00689370 the direction (address of a vector), 0x00689580 the
attenuation (three floats). The ambient colour is set by 0x0067DD30 (one packed word) on the object that
0x004979A0 returns when called on the object whose pointer is at 0x00831690.

### 9.1 0x006A1CB0: slot 30, update from one animation

No arguments. No exception frame. 0x10 bytes of locals: one word that first holds the frame and later the
colour or the bool, and one vector.

1. The first entry's animation; the frame; the animation's group 0.
2. The light pointer is tested. The colour look-up's two arguments are pushed before the branch, and each
   branch makes the call itself.
3. **With a light:**
   - colour channel not null: the colour at the frame is read, and the light's colour set;
   - parameter channel not null: its value is read into the vector, and the light's slot 10 called;
   - direction channel not null: its value is read, and when the kind is 2 the direction is set;
   - attenuation channel not null: its value is read, and when the kind is 1 the attenuation is set from
     the vector's three floats;
   - the cone channel is looked up and nothing is done with it;
   - enable channel not null: the bool is read into the word, and the enable member is called with the
     whole word.

   The frame is kept in a register for all of these.
4. **Without a light:** when the colour channel is not null, the colour is read; the ambient object is
   fetched; when it is not null its colour is set.

Differences from 2003: 2003 looks all six channels up first and then tests the light; it sets the position
through a switch on the light kind (point or spot) with casts, where the game calls a virtual member for
every kind; it has spot lights (direction, attenuation, cone). The game has no spot light and leaves the
cone unused.

### 9.2 0x006A1F10: slot 31, update from several animations

No arguments. No exception frame. 0x8C bytes of locals.

1. Four local floats, the colour sums, are zeroed (the game writes the one at the highest address first).
   The light pointer is tested.
2. **With a light.** Four local vectors (parameter, direction, attenuation, cone) and a local float (the
   enable sum) are zeroed. When the entry count is not 0, for each entry:
   1. Group 0 of the entry's animation, the frame, the weight W, and K = 1.0 (the float at 0x00763FFC)
      minus W.
   2. Colour, when its channel is not null: the packed colour is read. Each of its four bytes, converted
      from `int` to float, is blended into one sum: the sum becomes (the byte times W) plus (K times the
      sum). The order is the byte at bits 16 to 23, then bits 8 to 15, then bits 0 to 7, then bits 24 to 31,
      into the sums at rising addresses. The `int` for each conversion is put in the frame's own stack slot
      (the frame is in a register).
   3. Parameter, when its channel is not null: the value is read into a temporary vector; the parameter
      vector becomes itself times K plus the temporary times W. Attenuation and cone are treated the same
      way, each with its own temporary. (The cone vector is gathered and never used afterwards.)
   4. Direction, when its channel is not null: the value is read into a temporary; the direction vector
      becomes **the temporary** times K plus the temporary times W. The direction gathered so far is not
      read, so the result is the last animation's value.
   5. Enable, when its channel is not null: the bool is read into a local byte; the enable sum becomes (K
      times the sum) plus (W times 1.0 when the byte equals 1, else times 0.0).

   The look-ups come one at a time, each just before its use, in the order colour, parameter, direction,
   attenuation, cone, enable.
3. After the loop, by the light kind: for 1, the light's slot 10 with the parameter vector's address and
   then the attenuation member with the attenuation vector's three floats (the light is read through the
   saved `this` again for the second call); for 2, the direction member with the direction vector's
   address.
4. The four colour sums are each converted to `int` by truncation and clamped into 0 to 255 with the integer
   clamp (in range, the value; otherwise 255 when above 255, else 0). They are packed in the same byte
   positions they were taken from, and the light's colour is set.
5. When the enable sum is greater than 0.5 the enable member is called with 1, otherwise with 0.
6. **Without a light.** The same loop restricted to the colour (its own copy, with other stack slots and
   registers). Afterwards the four sums are converted and clamped, the ambient object is fetched, and when
   it is not null its colour is set from the packed word. The conversions come before the null test.

Differences from 2003: as in §8.3 the game blends where 2003 adds weighted values; the spot-light handling
is gone.

## 10. 0x006A2810: `pure3d::ShaderAnimationController` slot 9, update

No arguments. No exception frame. 0x60 bytes of locals: one for each kind of value below, none shared.

Members: +0x28 the frame, +0x30 the animation, +0x34 the target, whose +0x0C is the shader object the values
are set on and whose +0x10 holds the last texture.

1. Group 0 of the animation. Its channel count is the `int` at +0x0C of the group; when it is not positive,
   return.
2. For each channel index below the count (signed compare, the count read again each pass): the channel is
   0x0066DF10 on the group with the index; its kind is its slot 2 (+0x08); its code is its +0x08. By kind:

| Kind | Value read by | Set on the shader object by |
| :--- | :--- | :--- |
| 0x00544E49 | 0x0066F180 (frame, address of an `int`) | slot 6 (+0x18) with (code, the `int`) |
| 0x31544C46 | 0x0066F280 (frame, address of a float) | slot 7 (+0x1C) with (code, the float) |
| 0x54434556 | the channel's slot 4 (frame, address of a vector) | slot 9 (+0x24) with (code, the vector's address) |
| 0x00544F52 | the channel's slot 6 (+0x18) (frame, address of a matrix) | slot 10 (+0x28) with (code, the matrix's address) |
| 0x00544E45 | 0x0066FDC0 (frame, address of a pointer) | see below |
| 0x4C4F4F42 | 0x0066FE00 (frame, address of a byte) | slot 6 with (code, the byte widened without sign) |
| 0x00524C43 | 0x0066FFC0 (frame, address of a word) | slot 8 (+0x20) with (code, the word) |

   For kind 0x00544E45 the pointer read is converted with the run-time checked cast from `pure3d::Entity` to
   `pure3d::Texture`; the result is stored at +0x10 of the target; then the shader object's slot 5 (+0x14)
   is called with (code, the word at +0x0C of the texture) when the result is not null, and with (code, 0)
   when it is null. Any other kind does nothing.

The frame, the target and the shader object are read from the members again for every channel.

Differences from 2003: this is the 2003 update almost statement for statement. The kind is now a
four-letter code from a virtual member instead of an enumeration; the animation, group and shader are not
tested for null; the texture case stores the texture in the target and also acts when the cast fails; the
values are set on an inner shader object by code, not on the shader itself.

## 11. 0x006A2CD0: `pure3d::BillboardQuadGroupAnimationController` slot 9, update

No arguments. No exception frame. 0x3C bytes of locals, one for each value read, none shared.

Members: +0x28 the frame, +0x30 the animation, +0x34 the quad group, whose quads are the pointers from
+0x84 to +0x88 of the group.

When the group has no quads, return. For each index (unsigned; the count is worked out from the group again
at the top and at the bottom of every pass, and the group pointer is read from +0x34 again):

1. The quad at the index: null when the index is not below the count (the range test of the group's getter,
   expanded in place), or when the stored pointer is null. Go on to the next index when it is null.
2. The animation's group for the quad: 0x0066DF80 on the animation with the word at +0x08 of the quad. Next
   index when null.
3. Nine look-ups by (code, kind), each followed at once by its use when the channel is not null:

| Code, kind | Getter | What is written |
| :--- | :--- | :--- |
| 0x00534956, 0x4C4F4F42 | 0x0066FE00 | the byte at +0x34 of the quad takes the bool |
| 0x4E415254, 0x54434556 | slot 4 | `math::Matrix::FillTranslate` on the matrix at +0x3C of the quad, with the vector's address |
| 0x00544F52, 0x00544F52 | slot 5 (+0x14) | `math::Matrix::FillRotation` on the same matrix, with the address of the four floats read |
| 0x00544457, 0x31544C46 | 0x0066F280 | +0x7C takes the value times 0.5 |
| 0x00544748, 0x31544C46 | 0x0066F280 | +0x80 takes the value times 0.5 |
| 0x54534944, 0x31544C46 | 0x0066F280 | +0x84 takes the value |
| 0x00524C43, 0x00524C43 | 0x0066FFC0 | +0x38 takes the colour |
| 0x00465346, 0x00544E49 | 0x0066F180 | +0xBC takes the value, or the limit at +0xC0 when the value is greater than that limit (unsigned compare) |
| 0x0046464F, 0x32544C46 | 0x0066F5F0 (§3) | +0xB4 and +0xB8 take the two floats |

The frame is read from +0x28 again before every getter.

Differences from 2003: the first seven uses that 2003 also has (visibility, translation, width, height,
distance, colour, offset) go through quad members there; the game writes the quad's fields itself and
halves width and height. The rotation and the limited integer are newer. The three "range" channels of 2003
are gone. 2003 walks the quads with a signed index and tests the animation and group for null first.

## 12. 0x006A18E0: `pure3d::CompDrawVisibilityAnimationController` slot 9, update

No arguments. No exception frame. One byte of locals.

Members: +0x28 the frame, +0x30 the animation, +0x34 the composite drawable, +0x38 an array of bool-channel
pointers and +0x44 an array of 16-bit element numbers, both indexed by the animation's group index.

The group count is the word at +0x24 of the animation, read once. For each index below it (signed): skip
when the 16-bit number at the index is 0xFF or the channel pointer at the index is null. Otherwise the bool
at the frame is read from the channel (0x0066FE00) into the local byte; the element is the 8-byte record at
(that number) in the array whose pointer is at +0x24 of the object at +0x44 of the drawable; and bit 0 of
the element's byte at +0x06 is made equal to bit 0 of the bool, leaving the other bits. The game does this
with an exclusive-or of the two bytes, a mask with 1, and an exclusive-or into the element.

Differences from 2003: the 2003 visibility controllers look the channel up by code in each group on every
update and call "set visibility" on the element; the game has the channels and element numbers cached in
the two arrays and writes the flag bit itself.

## 13. Expressions

### 13.1 0x00690020 and 0x006900A0: `pure3d::ExpressionGroup`'s constructor and destructor

Members: +0x0C and +0x10 the begin and the end of an array of expression pointers; +0x18 a word (the target's
key); +0x1C and +0x20 the begin and the end of a second array of words (the stages).

**The constructor** takes the expression count and removes 4 bytes; returns `this`; no exception frame. It
runs `pure3d::Entity::Entity`, stores the table 0x0076AAA0, and builds the first array: when the count is
greater than 0 (unsigned), `OperatorNew` of four times the count; when that is not null, the end takes the
block plus that size; when the count is 0 or the allocation is null, begin and end are null. +0x18 takes 0.
The second array is built the same way. Neither array's elements are written, and +0x14 is not written.

**The destructor** takes nothing. It stores the table; for each element of the first array (unsigned index;
the count is worked out from the two pointers again each pass) that is not null, it calls the element's
slot 1 (+0x04) and stores null in its place; it frees the second array and then the first with
`OperatorDelete`, each when not null; and it ends with a tail jump to the base destructor at 0x0043D6E0.

Differences from 2003: the same two arrays and the same release loop. The 2003 constructor also fills every
stage with its first value; the game leaves the stages unwritten. 2003 keeps a separate count; the game
derives it from the pointers.

### 13.2 0x0068FF90: `pure3d::ExpressionGroup`, the index of an expression by name

One argument, the address of a name; removes 4 bytes; returns an `int`. For each element of the first array
(signed index), 0x00668380 is called on the address 8 bytes into the expression with the name; when it
returns true the index is returned. When none matches, or the array is empty, the result is −1. The array's
begin and the count are read from the members again each pass; the very first emptiness test masks the byte
difference with 0xFFFFFFFC and compares it with 0 as a signed number.

Difference from 2003: the 2003 member returns the expression and gives the index through a pointer.

### 13.3 0x0068FDE0: `pure3d::ExpressionLoader` slot 6, load

Same four arguments and clean-up as §7.1. No exception frame. 0x108 bytes of locals with a 256-byte name
buffer.

1. Reads: the version (4 bytes, not used); a length byte; that many bytes into the buffer; a zero after
   them (stored after the allocation's argument is pushed).
2. The expression is a new object of 0x18 bytes from 0x006E97D0: `pure3d::Entity::Entity`, the table
   0x0076AA40, and +0x10 and +0x14 set to null. A null allocation gives a null pointer that is used without
   a test.
3. Its slot 6 (+0x18) with the buffer's address.
4. Four bytes are read, the key count, stored at +0x0C. Two arrays of four times the count come from
   `OperatorNew`: the first is stored at +0x14, the second at +0x10; the count is read from the member again
   for the second, and both arguments are removed from the stack together.
5. For each key (unsigned, against +0x0C): four bytes are read and stored into the +0x14 array as a float
   (through the float stack). Then, in a second loop, four bytes are read for each key and stored into the
   +0x10 array as a word.
6. The expression is stored through the first argument and the key of its name (0x006DC230 with the buffer
   and 0) through the second.

Differences from 2003: the 2003 loader also counts the negative and the positive key values and builds two
more arrays from them; none of that is in the game, whose expression object has only the count and the two
arrays.

### 13.4 0x00690760: `pure3d::VertexOffsetExpressionMixer`, update with a target

One argument; removes 4 bytes. No exception frame, no locals.

1. 0x00690360 on the mixer, no arguments.
2. 0x006AA250 called on the argument.
3. 0x00690640 on the mixer with the argument.
4. For each 16-byte record of the array from +0x28 to +0x2C of the mixer (unsigned index; skipped when
   empty; the count worked out again each pass): the plain function 0x00690510 with (the record's address,
   the argument), the caller cleaning up.

The 2003 mixer's update takes no argument and is one long function that resets its sums, weighs every
expression and writes the offsets itself; the game has split that work into the three members and the
per-record function above, none of which was read for this page. Verdict: changed.

## 14. Three more destructors and the particle controller

### 14.1 `pure3d::ParticleController`: 0x006A1310 (slot 25) and 0x006A13C0 (copy constructor)

The class derives from `pure3d::SimpleFrameController`. Members of its own: a byte at +0x34, a float at
+0x38, words at +0x3C and +0x40, and an array of pointers from +0x44 to +0x48.

**Slot 25, reset.** No arguments. +0x24 takes +0x38; +0x14, +0x20 and +0x28 take 0; +0x18 takes 1 when the
byte +0x34 is not 1, else 0; the float result of the controller's own slot 22 (+0x58) is stored at +0x1C;
the byte +0x2C takes 1. Then slot 21 (+0x54) is called on every pointer of the array (unsigned index, count
worked out again each pass). Last, +0x40 takes 0.

**The copy constructor** takes the other controller and removes 4 bytes; returns `this`.

1. 0x0066A730 (the base class's constructor from another controller) with the argument; the table
   0x0076B7D4; +0x34, +0x38, +0x3C and +0x40 are copied.
2. The array: when the other's array is not empty, `OperatorNew` of its size in bytes; when that is not
   null the end takes the block plus the size; otherwise begin and end are null.
3. For each element of the new array (unsigned): the element is first set to null; the other's element at
   the same index is read; when it is not null its slot 0 is called (a reference); when the new element is
   not null its slot 1 is called (never the case here); the pointer is stored.
4. The same resetting as in slot 25, except that the value stored at +0x1C is +0x38 itself, or the largest
   float (0x0076B7C8) when the byte +0x34 equals 1, with no virtual call; and the array is not walked.
   +0x40 takes 0 at the end although step 1 copied it.

Verdict: changed. The 2003 class of this role holds one effect, a speed and a time sum, derives from the
plain frame-controller base, and its reset simply resets the effect and the sum.

### 14.2 0x006AA400: `pure3d::VertexAnimObject`'s destructor

No arguments. It stores the table 0x0076C6C8. For each pointer of the array from +0x0C to +0x10 (the count
is worked out once, before the loop): when not null, its slot 1 is called and null stored in its place.
Then the pointer at +0x08: when not null, its slot 1 is called and null stored. Then the array itself is
freed with `OperatorDelete` when not null, and the table 0x0073523C is stored.

Verdict: changed. The 2003 destructor releases two objects (the active geometry and one offset holder); the
game holds the offset lists in an array of its own.

### 14.3 0x006AD300: `pure3d::VertexAnimKeyFrame`'s destructor

No arguments. One word of locals, a counter. It stores the table 0x0076C8F4. Then, from the highest member
down:

1. Two arrays of 12-byte records, first the one whose begin and end are at +0x68 and +0x6C, then the one at
   +0x5C and +0x60: when begin is not null, the empty function 0x005E1BB0 is called on the address 4 bytes
   into every record from begin to end, and begin is freed with `OperatorDelete`.
2. Four plain arrays, whose pointers are at +0x50, +0x44, +0x38 and +0x2C in that order: each freed when not
   null.
3. The pointers at +0x20 and then +0x14: each freed when not null.
4. The table 0x0073523C is stored.

Steps 1 and 2 are loops over member arrays of two and of four containers, walked backwards.

Verdict: changed. The 2003 key releases reference-counted lists (colour, position, normal and four texture
coordinate lists); the game's key owns plain arrays.

## 15. What to check first when building

- The channel family is the safest part of this page: thirteen constructors, five clean-up functions and four
  readers with no float expression more complicated than a linear blend.
- §4.2's three identical loaders should come from one piece of source written three times (or once, as a
  template over the channel class).
- §1.3 and §1.6 need to be read from the game alone; the 2003 source will mislead there.
- §7.3 is long but regular: ten cases of the same six steps. The compare tree is the compiler's; write one
  switch.
- §8.1 takes two of its three inputs in registers, so it has to be a file-local helper next to its two
  callers.
- In §8.3 and §9.2 the weights blend (old sum times one minus the weight, plus value times weight); in §9.2
  the direction's blend reads the freshly read value where the other three read the sum. Reproduce that.
- §4.6's plain reordering loop is one loop in the source; the four-at-a-time form is the compiler's.

