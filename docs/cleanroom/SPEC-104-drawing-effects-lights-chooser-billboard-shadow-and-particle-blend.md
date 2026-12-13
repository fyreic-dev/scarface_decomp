# SPEC-104: drawing-layer effects against the 2003 engine: lights, the lights chooser, billboard quads, shadow volumes and particle blend ratios

Written by a reading session (examiner), separate from the writing session.
**Outside material:** the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's
computer (marked `hnr-src-2003`): the drawing library's light, lights-chooser, billboard, shadow and particle
sources and headers, and the game-side state-prop sources. No name from that tree appears below; names are
Scarface's own run-time type names, names the repository already has, or addresses.
**Checked against:** the PC 1.00.2 game's own code; every step below was read again in the game at the
address given and says what the game does. **Scratch compiles:** none. Nothing here is confirmed by a match.

The list for this page was 78 open `pure3d::` functions. The 2003 source explains few of them: the particle
system, the sprite emitter and the state prop were redesigned between the two games, and the ocean and the
effect manager are new. §0 gives a verdict for every function; §1 to §5 describe the 11 that are explained.

## 0. Triage of the whole list

"Explained" means the 2003 source, read against the disassembly, accounts for what the game does.
"Changed" means a 2003 function of the same role exists but the game's code is clearly different.
"No counterpart" means nothing in the 2003 drawing library (or its state-prop code) matches.

| Address | Size | Filed under | Verdict | Where / why |
| :--- | ---: | :--- | :--- | :--- |
| 0x00696F80 | 494 | `pure3d::BillboardCutOffQuad` | changed | in 2003 the cut-off is a mode inside the one quad class; the game has separate cut-off quad and group classes |
| 0x00697430 | 506 | `pure3d::BillboardCutOffQuadGroup` | changed | in 2003 the cut-off is a mode inside the one quad class; the game has separate cut-off quad and group classes |
| 0x006988C0 | 127 | `pure3d::BillboardCutOffQuadGroup` | changed | in 2003 the cut-off is a mode inside the one quad class; the game has separate cut-off quad and group classes |
| 0x006967C0 | 187 | `pure3d::BillboardQuad` | explained | §3: constructor; fewer members than in 2003 |
| 0x00697E60 | 1267 | `pure3d::BillboardQuad` | changed | works out the quad's bounding sphere and box; the 2003 quad has a calculation of the same role, but this one is float code on a different member set; not compared step by step |
| 0x006968B0 | 1616 | `pure3d::BillboardQuadGroup` | changed | the quad group's display family; the 2003 group has a display with fast paths, but the game's is split differently (visibility test, a builder, a per-quad emit); not compared step by step |
| 0x006971D0 | 594 | `pure3d::BillboardQuadGroup` | changed | the quad group's display family; the 2003 group has a display with fast paths, but the game's is split differently (visibility test, a builder, a per-quad emit); not compared step by step |
| 0x00698360 | 1067 | `pure3d::BillboardQuadGroup` | changed | the quad group's display family; the 2003 group has a display with fast paths, but the game's is split differently (visibility test, a builder, a per-quad emit); not compared step by step |
| 0x00698940 | 671 | `pure3d::BillboardQuadGroup` | changed | the quad group's display family; the 2003 group has a display with fast paths, but the game's is split differently (visibility test, a builder, a per-quad emit); not compared step by step |
| 0x00692090 | 1594 | `pure3d::DefaultParticleEmitterHandler` | changed | chunk handlers for emitters and the three generator kinds; the 2003 code reads the same kinds of data inside two loader functions, not in handler classes |
| 0x006926D0 | 264 | `pure3d::DefaultParticleEmitterHandler` | changed | chunk handlers for emitters and the three generator kinds; the 2003 code reads the same kinds of data inside two loader functions, not in handler classes |
| 0x00691810 | 219 | `pure3d::DefaultParticleGeneratorHandler` | changed | chunk handlers for emitters and the three generator kinds; the 2003 code reads the same kinds of data inside two loader functions, not in handler classes |
| 0x00691930 | 476 | `pure3d::DefaultParticleGeneratorHandler` | changed | chunk handlers for emitters and the three generator kinds; the 2003 code reads the same kinds of data inside two loader functions, not in handler classes |
| 0x00691B10 | 538 | `pure3d::DefaultParticleGeneratorHandler` | changed | chunk handlers for emitters and the three generator kinds; the 2003 code reads the same kinds of data inside two loader functions, not in handler classes |
| 0x00691D30 | 454 | `pure3d::DefaultParticleGeneratorHandler` | changed | chunk handlers for emitters and the three generator kinds; the 2003 code reads the same kinds of data inside two loader functions, not in handler classes |
| 0x00692020 | 100 | `pure3d::DefaultParticleGeneratorHandler` | changed | chunk handlers for emitters and the three generator kinds; the 2003 code reads the same kinds of data inside two loader functions, not in handler classes |
| 0x006893A0 | 174 | `pure3d::DirectionalLight` | explained | §1: the light's update; the game adds one argument |
| 0x00685240 | 244 | `pure3d::LightsChooser` | explained | §2: the chooser's light-list constructor |
| 0x00685700 | 342 | `pure3d::LightsChooser` | explained | §2: constructor; list sizes 8, 12, 12 and one new member |
| 0x00685860 | 351 | `pure3d::LightsChooser` | explained | §2: a second constructor with the list sizes as arguments; the 2003 class has only the first |
| 0x00689AF0 | 198 | `pure3d::Ocean` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x006A8040 | 215 | `pure3d::Ocean` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x00691F00 | 175 | `pure3d::ParticleAllocatorTemplate<pure3d::SpriteParticle>` | no counterpart | the particle renderer, updater and allocator classes are new; in 2003 this work is inside the emitter and the particle array |
| 0x00687000 | 364 | `pure3d::ParticleEmitter` | explained | §5: set the blend ratio; rewritten since 2003, small enough to describe from the game |
| 0x006AC2A0 | 315 | `pure3d::ParticleGenerator` | explained | §5: set the blend ratio; rewritten since 2003, small enough to describe from the game |
| 0x006AB900 | 1180 | `pure3d::ParticlePlaneGenerator` | changed | generate from a plane / a sphere: as the point generator, same reshaping |
| 0x006AC810 | 79 | `pure3d::ParticlePlaneGenerator` | changed | generator constructors that take a source object and make a blend-state object; the 2003 generators have only default constructors |
| 0x006AC860 | 290 | `pure3d::ParticlePlaneGenerator` | changed | generator constructors that take a source object and make a blend-state object; the 2003 generators have only default constructors |
| 0x006AB4B0 | 807 | `pure3d::ParticlePointGenerator` | changed | generate from a point: same idea (random angles, spherical to Cartesian, rotate, normalise) but five arguments, values read from members, the random generator expanded in place, and a blend between two transforms |
| 0x006AC670 | 266 | `pure3d::ParticlePointGenerator` | changed | generator constructors that take a source object and make a blend-state object; the 2003 generators have only default constructors |
| 0x006ABEC0 | 846 | `pure3d::ParticleSphereGenerator` | changed | generate from a plane / a sphere: as the point generator, same reshaping |
| 0x006ACA60 | 254 | `pure3d::ParticleSphereGenerator` | changed | generator constructors that take a source object and make a blend-state object; the 2003 generators have only default constructors |
| 0x0067D9B0 | 302 | `pure3d::ParticleSystem` | changed | the particle system is a drawable container here (copy constructor, display over 16-byte entries, a reference-counted member at +0x98); the 2003 class is laid out differently |
| 0x0067DC50 | 137 | `pure3d::ParticleSystem` | changed | the particle system is a drawable container here (copy constructor, display over 16-byte entries, a reference-counted member at +0x98); the 2003 class is laid out differently |
| 0x0067DBB0 | 56 | `pure3d::ParticleSystemLoader` | changed | filed under the loader but a member of the particle system: it swaps the reference-counted member at +0x98 and tells the new one its owner; no 2003 member does this |
| 0x00691370 | 1087 | `pure3d::ParticleSystemLoader` | changed | loads a particle system from its chunk; the 2003 loader reads factories, the game's builds the system through handler objects |
| 0x006895F0 | 170 | `pure3d::PointLight` | explained | §1: the light's update; the game adds one argument |
| 0x0045F110 | 593 | `pure3d::ShadowGenerator` | no counterpart | not a drawing-library function: the constructor of the game renderer's display list (table 0x00737738), which builds a shadow generator, a light group and a directional light inside itself |
| 0x0067F4D0 | 1110 | `pure3d::ShadowMeshImpl` | explained | §4.3: update the edge and cap lists |
| 0x0067F930 | 1347 | `pure3d::ShadowMeshImpl` | explained, written up | §4.5: draw the front and rear caps from the cap list |
| 0x0067FE80 | 929 | `pure3d::ShadowMeshImpl` | explained, written up | §4.4: draw the shadow volume from the edge list |
| 0x00680230 | 333 | `pure3d::ShadowMeshImpl` | explained | §4.2: guess the volume length |
| 0x00681670 | 2128 | `pure3d::ShadowMeshImpl` | no counterpart | builds the prebuilt buffer used by §4.1's extra mode |
| 0x00681EE0 | 360 | `pure3d::ShadowMeshImpl` | explained | §4.1: display; the game adds a prebuilt-buffer mode |
| 0x00680D50 | 243 | `pure3d::ShadowSkinImpl` | no counterpart | a constructor that copies from another skinned shadow; the 2003 class has only a default constructor |
| 0x00682050 | 2446 | `pure3d::ShadowSkinImpl` | changed | the skinned shadow's display with a pose; a 2003 function of the same role exists; not compared step by step (2,446 bytes of float code) |
| 0x00686920 | 267 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x00686D50 | 172 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x00686E00 | 85 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x00687E40 | 567 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x006880E0 | 260 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x006882F0 | 205 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x006883C0 | 497 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x006885E0 | 637 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x00688860 | 80 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x006888B0 | 404 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x00688A50 | 273 | `pure3d::SpriteParticleEmitter` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x006879E0 | 1114 | `pure3d::SpriteParticleEmitter::OverLifeAttributes` | changed | the sprite emitter: constructors, destructor, update and helpers; the 2003 emitter exists but the game's is a redesign (separate updater, renderer and allocator objects, an over-life attribute block) |
| 0x006ACC70 | 813 | `pure3d::SpriteParticleRenderer` | no counterpart | the particle renderer, updater and allocator classes are new; in 2003 this work is inside the emitter and the particle array |
| 0x006AB1E0 | 377 | `pure3d::SpriteParticleUpdater` | no counterpart | the particle renderer, updater and allocator classes are new; in 2003 this work is inside the emitter and the particle array |
| 0x006AB360 | 209 | `pure3d::SpriteParticleUpdater` | no counterpart | the particle renderer, updater and allocator classes are new; in 2003 this work is inside the emitter and the particle array |
| 0x0067BAF0 | 638 | `pure3d::prop::EffectManager` | no counterpart | the effect manager and effect queue; nothing of the kind in the 2003 drawing library or its state-prop code |
| 0x0067C960 | 107 | `pure3d::prop::EffectManager` | no counterpart | the effect manager and effect queue; nothing of the kind in the 2003 drawing library or its state-prop code |
| 0x0067CC00 | 479 | `pure3d::prop::EffectManager` | no counterpart | the effect manager and effect queue; nothing of the kind in the 2003 drawing library or its state-prop code |
| 0x0067C390 | 216 | `pure3d::prop::EffectQueue` | no counterpart | the effect manager and effect queue; nothing of the kind in the 2003 drawing library or its state-prop code |
| 0x0068ECF0 | 338 | `pure3d::prop::StateData` | changed | the 2003 state prop is a game-side class on another base; the game's is a drawing-library class with effect lists and a different update |
| 0x0069D660 | 342 | `pure3d::prop::StateProp` | changed | the 2003 state prop is a game-side class on another base; the game's is a drawing-library class with effect lists and a different update |
| 0x0069DCB0 | 121 | `pure3d::prop::StateProp` | changed | the 2003 state prop is a game-side class on another base; the game's is a drawing-library class with effect lists and a different update |
| 0x0069DD30 | 419 | `pure3d::prop::StateProp` | changed | the 2003 state prop is a game-side class on another base; the game's is a drawing-library class with effect lists and a different update |
| 0x0069DF00 | 697 | `pure3d::prop::StateProp` | changed | the 2003 state prop is a game-side class on another base; the game's is a drawing-library class with effect lists and a different update |
| 0x00655620 | 171 | `pure3d::win32OceanReflection` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x006AE260 | 308 | `pure3d::win32OceanReflection` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x006AE3F0 | 415 | `pure3d::win32OceanReflection` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x0069FAE0 | 933 | `pure3d::win32OceanRenderer` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x0069FE90 | 1697 | `pure3d::win32OceanRenderer` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x006A0940 | 304 | `pure3d::win32OceanRenderer` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x006A0E60 | 203 | `pure3d::win32OceanRenderer` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |
| 0x006A0FB0 | 523 | `pure3d::win32OceanRenderer` | no counterpart | the ocean and its PC renderer and reflection; no ocean code in the 2003 drawing library |

Counts: 13 explained and written up; 44 changed; 21 no counterpart; no
public-library code.

Not compared step by step, and so only "changed" by role: 0x00697E60, the four quad-group display
functions, the two generators other than the point one, the generator constructors, the loader and handler
functions, and 0x00682050. For the point generator (0x006AB4B0), the particle system (0x0067D9B0,
0x0067DC50, 0x0067DBB0), the state prop's update (0x0069DF00, 0x0069DCB0) and the skinned shadow's
constructor (0x00680D50) the difference was read in the game.

## 1. The two lights' update: `pure3d::DirectionalLight::Update` 0x006893A0 and `pure3d::PointLight`'s slot 11, 0x006895F0

Both are virtual slot 11. One argument of four bytes; the callee removes it. No exception frame.

Members read (the first five belong to `pure3d::Light`):

| Offset | Type | What |
| :--- | :--- | :--- |
| +0x0C | bool | the light is active |
| +0x0D | bool | the light is enabled |
| +0x10 | 32-bit colour | the colour |
| +0x18 | three floats | the position |
| +0x24 | `int` | the light's slot number in the graphics context |
| +0x54 | three floats | directional light: the direction. Point light: the three attenuation terms |

The function builds a light-description record of 0x40 bytes on the stack:

| Offset | What | Directional | Point |
| :--- | :--- | :--- | :--- |
| +0x00 | byte: enabled | copy of +0x0D | copy of +0x0D |
| +0x04 | kind | 0 | 1 |
| +0x08 | colour | copy of +0x10 | copy of +0x10 |
| +0x0C | position, three floats | (0, 0, 0) | copy of +0x18 |
| +0x18 | direction, three floats | copy of +0x54 | (0, 0, 1.0) |
| +0x24 | three attenuation terms | (1.0, 0, 0) | copy of +0x54 |
| +0x30 | three words | 0 | 0 |
| +0x3C | float | 10,000,000.0 | 10,000,000.0 |

Steps:

1. When "active" (+0x0C) is false, return.
2. The record is filled as in the table.
3. Virtual slot 45 (+0xB4) of the object whose pointer is at 0x00831684 (the graphics context) is called with
   (the slot number +0x24, the address of the record, the function's own argument).

Against the 2003 source: there the update takes no argument and the context call takes two. The record's
constructor and its "make this a directional light" or "make this a point light" member are both expanded in
place; no call to either is left, and the compiler has interleaved their stores with the argument pushes.

## 2. The lights chooser: the light-list constructor 0x00685240 and the two constructors 0x00685700 and 0x00685860

### 2.1 The light list (a helper class of 0x0C bytes, no virtual table)

| Offset | What |
| :--- | :--- |
| +0x00 | pointer to a `pure3d::LightGroup` |
| +0x04 | pointer to an array of light-information records, 0x20 bytes each |
| +0x08 | how many were allocated |

**0x00685240**, the constructor. One `int` n; the callee removes it; returns `this`. No exception frame.

1. n is stored at +0x08 first (it is the one member with an initialiser).
2. A light group is made: `OperatorNew_Lib` of 0x20 bytes; when that gives memory, the group's constructor
   0x006891C0 with n; otherwise null. The result is stored at +0x00, and its virtual slot 0 (add a reference)
   is called with no test for null.
3. The array is one `OperatorNew` of (n times 0x20) bytes, stored at +0x04. No element constructor runs.
4. For i from 0 while i is less than n (signed): the record's words at +0x00, +0x08 and +0x18 are set to 0.
   The array pointer is read from +0x04 again for every store. (The compiler has unrolled the loop four
   records at a time, with a second loop for the rest; the source is one plain loop.)

### 2.2 `pure3d::LightsChooser`

Table 0x00769EE8; base `pure3d::Entity`. Members the constructors write:

| Offset | What | Start |
| :--- | :--- | :--- |
| +0x0C | ambient colour | the word at 0x007F3058 (opaque black) |
| +0x10 | float, shadow contrast | 1.0 |
| +0x14 | `int` | 0 |
| +0x18 | `int`, greatest number of lights | first argument, not below 0 |
| +0x1C | `int`, greatest number of shadow casters | second argument, not below 0 |
| +0x20 | `int`, cache counter | 0 |
| +0x24, +0x28, +0x2C | three light lists | see below |
| +0x30 | a scratch light list | size (+0x18) + 1 |
| +0x34 | pointer to an object of 0x14 bytes | built by 0x006854C0 |
| +0x38 | pointer to a priority queue of 0x28 bytes | see step 6 |

**0x00685700.** Two `int` arguments; the callee removes 8 bytes; returns `this`. No exception frame.

1. `pure3d::Entity::Entity`; then the table.
2. Stores in this order: +0x0C, +0x10, +0x14, +0x20, then +0x18, then +0x1C.
3. "Not below 0" is written without a branch: when the argument is 0 or negative the result is 0,
   otherwise the argument. (The 2003 source uses a maximum of 0 and the argument.)
4. Three lists, at +0x24, +0x28 and +0x2C, with sizes 8, 12 and 12. Each is made the same way:
   `OperatorNew` of 0x0C bytes; when that gives memory, §2.1's constructor with the size, otherwise null; the
   result is stored in the member; then 0x00689200 (set the number of lights) is called on the list's group,
   read through the new pointer with no test for null, with 0.
5. The scratch list at +0x30 is made the same way with size (+0x18 read back) plus 1.
6. `OperatorNew` of 0x14 bytes; when that gives memory, 0x006854C0 on it with (+0x18, +0x1C), both read
   back from the members; the result, or null, is stored at +0x34.
7. `OperatorNew` of 0x28 bytes for the priority queue. When that gives memory its constructor runs in place:
   +0x24 is set to 1; the word at +0x04 to 0; the word at +0x08 to the colour at 0x007F3058; the word at
   +0x20 to the address of the queue's +0x04; the word at +0x00 to the same address. The pointer, or null,
   is stored at +0x38.

**0x00685860.** Five `int` arguments; the callee removes 0x14 bytes. It is the same function with one
change: the sizes of the three lists come from arguments. The list at +0x24 takes the fifth argument, the
list at +0x28 the third, and the list at +0x2C the fourth.

Against the 2003 source: there are four lists there (ambient, directional, point, spot), each of 128, plus
the scratch list; the game has three, of 8, 12 and 12. By the 2003 order the three would be the ambient,
directional and point lists, which also fits the argument order of the second constructor (third argument
directional, fourth point, fifth ambient), but the constructors alone do not prove which is which. The
member at +0x34 and the five-argument constructor do not exist in 2003. The queue's record there starts
with an intensity, a colour and, last, a "next" pointer, which is what the stores of step 7 fit.

## 3. `pure3d::BillboardQuad`'s constructor, 0x006967C0

No arguments; returns `this`. No exception frame. Base `pure3d::Entity`; table 0x0076AED8.

After `pure3d::Entity::Entity` and the table, the stores are, in this order:

1. byte +0x34 = 1; +0x38 = 0xFFFFFFFF.
2. +0x7C = 1.0; +0x80 = 1.0; +0x84 = 0; byte +0x88 = 1; +0x8C = 1; +0x90 = 0; +0xBC = 0; +0xC0 = 0.
3. `math::Matrix::Identity` on the matrix at +0x3C.
4. Eight floats from +0x94: 0, 0, 0, 1.0, 1.0, 1.0, 1.0, 0.
5. +0xB4 = 0; +0xB8 = 0.
6. +0x18, +0x1C, +0x20 = 0; then +0x0C, +0x10, +0x14 = 0.
7. +0x24, +0x28, +0x2C, +0x30 = 0.

Read with the 2003 constructor beside it, the members are: +0x34 visible; +0x38 the colour (white, opaque);
+0x3C the transform; +0x7C width; +0x80 height; +0x84 distance; +0x88 perspective; +0x8C the billboard mode
(1, all axes); +0x94 four texture-coordinate pairs (0, 0), (0, 1), (1, 1), (1, 0); +0xB4 a texture offset;
+0x18 and +0x0C the high and low corners of a bounding box, set in that order. The four words at +0x24 are
a bounding sphere (0x00697E60 writes the transform's translation and a radius there). +0x90, +0xBC and
+0xC0 are not identified.

Against the 2003 source: the 2003 constructor also sets a flip flag, an intensity, a cut-off mode and two
range values; none of those is written here (the game has separate cut-off classes). The 2003 body ends by
overwriting the last coordinate pair with (1, 1); the game does not: the last pair stays (1, 0).

## 4. `pure3d::ShadowMeshImpl`: display, volume length, edge lists

Members read by these functions:

| Offset | What |
| :--- | :--- |
| +0x28 | bounding sphere: centre (three floats) and radius (+0x34) |
| +0x3C | pointer to the topology object: its +0x0C is the triangle count, +0x10 an array of 12-byte triangle records, +0x14 an array of one "culled" byte per triangle |
| +0x40 | pointer to the vertex object: its +0x10 is an array of 12-byte positions, +0x14 an array of 12-byte face normals |
| +0x44 | float, the volume length in use |
| +0x48 | float, a volume length set from outside; 0 means none |
| +0x4C | bool, the light is a point light |
| +0x50 | the light in the object's space (three floats) |
| +0x5C | the light in world space (three floats) |
| +0x68 | bool, the prebuilt-buffer mode |
| +0x70 | pointer to the prebuilt buffer, reference counted |
| +0x84 | bool, the prebuilt buffer must be rebuilt |

A triangle record is six 16-bit values: three vertex numbers (+0x00, +0x02, +0x04) and three neighbour
triangle numbers (+0x06, +0x08, +0x0A), where 0xFFFF means no neighbour.

Statics shared by §4.3 and the two draw functions: the number of cap triangles, a word at 0x00831B3C; the
cap array at 0x00831B40, records of three 16-bit vertex numbers; the number of edges, a word at 0x00831B38;
the edge array at 0x00849B40, records of two 16-bit vertex numbers. The cap array has room for 16,384
records before the edge array starts (2,048 in 2003).

### 4.1 0x00681EE0: display (virtual slot 8)

No arguments. No exception frame. One local matrix.

A step used twice, **light to object space**: the address of the current world matrix comes from 0x0067E7E0
on the object whose pointer is at 0x00831690; the matrix is copied (16 words) into the local and inverted
(0x006618C0 on the local). When +0x4C is true, 0x006610F0 on the local with (the address of +0x5C, the
address of +0x50) transforms the light as a point; otherwise `math::Matrix::RotateVector` with the same two
arguments rotates it as a direction. Then §4.2 and §4.3 are called on `this`, in that order.

1. **When +0x68 is true** (this whole branch is not in the 2003 source):
   1. When +0x84 is true and +0x70 is not null: the buffer is released (its virtual slot 1), +0x70 is set to
      null and +0x84 to false. When +0x84 is true and +0x70 is already null, +0x84 is left as it is.
   2. When +0x70 is null: light to object space.
   3. 0x00681670 on `this`.
   4. +0x44 is set to 0. Return.
2. **Otherwise:** light to object space. Then two passes through the graphics context (the object whose
   pointer is at 0x00831684):
   1. Its slot 62 (+0xF8) with 2; its slot 82 (+0x148) with (0, 0, 3); then 0x0067FE80 and 0x0067F930 on
      `this`.
   2. Its slot 62 with 1; its slot 82 with (0, 0, 4); then 0x0067FE80 and 0x0067F930 again.
3. +0x44 is set to 0.

Against the 2003 source: the two "set up a pass" calls are expanded in place into the pair of context calls,
and take no shader argument.

### 4.2 0x00680230: guess the volume length

No arguments. No exception frame.

1. When +0x48 is not equal to 0.0: +0x44 takes +0x48, and return.
2. When +0x44 is not equal to 0.0, return.
3. An object V comes from 0x004979A0 called on the word at +0x04 of the object whose pointer is at
   0x0083168C. The camera is the pointer at +0x18 of V.
4. A local sphere is a copy of the four floats at +0x28. 0x0067E130 on V with (the sphere's centre passed
   by value, the address of the local centre) replaces the local centre. (The 2003 source does this in two
   calls, object to world and then world to camera.)
5. A local direction:
   - not a point light: the camera's virtual slot 15 (+0x3C) gives a matrix; `math::Matrix::RotateVector`
     on it with (the address of +0x5C, the address of the direction);
   - a point light: 0x0067DF40 on V with (the address of +0x5C, the address of a temporary); the direction
     is the local centre minus the temporary, then 0x00660640 (normalise) on it.
6. A counter starts at 1. Each turn: the direction is added to the local centre (each sum has the direction
   as its first term); the camera's virtual slot 19 (+0x4C) is called with (the address of the centre, the
   radius); when it returns false the loop ends; otherwise the counter goes up by 1 and the loop goes on
   while the counter is below 100.
7. +0x44 takes the counter converted to float as an unsigned value.

### 4.3 0x0067F4D0: update the edge and cap lists

No arguments. No exception frame. The triangle count, the triangle array, the culled array, the positions
and the normals are read once at the top into registers and locals.

1. **Culling, not a point light:** for every triangle, its culled byte is 1 when the dot product of its
   face normal with the light (+0x50) is less than 0.0, else 0.
2. **Culling, a point light:** a local copy of +0x50 is made first. For every triangle, a difference is
   the copy minus the position of the triangle's first vertex; the culled byte is 1 when the dot product of
   that difference with the face normal is greater than 0.0, else 0.
3. Both loops count with a 32-bit unsigned counter (16 bits in 2003). The compiler has unrolled each four
   triangles at a time, and the order of the three products differs from copy to copy; the source is one
   plain loop each.
4. Both counts (0x00831B3C and 0x00831B38) are set to 0.
5. For every triangle whose culled byte is 0:
   1. A cap record is written at the current cap count: the triangle's three vertex numbers in order. The
      cap count goes up by 1 and is stored back to its static at once.
   2. For each of the three neighbours in order: when the neighbour number is 0xFFFF, or the neighbour's
      culled byte is not 0, an edge record is written at the current edge count and the edge count goes up
      by 1 and is stored back at once. The record's second value (+0x02) is the edge's first vertex and its
      first value (+0x00) is the edge's second vertex, where the three edges are (first, second), (second,
      third) and (third, first) vertex of the triangle.

This is the 2003 function statement for statement; only the count's width and the array sizes differ.

### 4.4 0x0067FE80: draw the shadow volume from the edge list

Added on a second pass, 13 December 2026. No arguments, no exception frame, 0x5C bytes of locals. The
"volume shader" is the object whose pointer is at 0x00859B48; its inner shader is the pointer at +0x0C of
it. The colour is the word at 0x007F2E70, read from memory afresh for every call that takes it.

1. A primitive stream is opened: slot 32 (+0x80) of the context (the object at 0x00831684) with (the inner
   shader, 0, 0x2020, six times the edge count, 0). The count is read before the registers are saved.
2. The inner shader, fetched again, has its slot 8 (+0x20) called with (the four-character code
   0x46464944, the colour).
3. The positions array (+0x10 of the vertex object) is kept in a register and also in a stack local.
4. **Not a point light** (+0x4C false):
   1. A local **shift** vector is the light (+0x50) times the volume length (+0x44). The length is copied
      to a stack local first and is the first factor of each product.
   2. For each edge record, with a 16-bit counter that is zero-extended for the compare against the edge
      count: the record's first and second 16-bit values, both read sign-extended, pick two positions P
      and Q. Four separate local vertices are filled: a copy of P; a copy of Q; P plus the shift; Q plus
      the shift. Each sum has the shift as its first term and is worked out z, then y, then x.
   3. Six calls of the stream's slot 14 (+0x38), each with (the address of a vertex, the colour), in the
      order: P's copy; P shifted; Q's copy; Q's copy; P shifted; Q shifted.
5. **A point light:** the light's x and y are copied to locals (z was copied before the test of +0x4C).
   The counter is a 32-bit stack local that is truncated to 16 bits for the compare. For each edge:
   1. Copies of P and Q as above, in two separate locals.
   2. Two more locals: P minus the light and Q minus the light, each x, then y, then z.
   3. 0x00660640 (normalise in place, no result used) on the first and then on the second.
   4. Each is multiplied by the volume length (+0x44), read from the member once for each vector; the
      component is the first factor.
   5. Two more local vertices: the first scaled vector plus P, and the second plus Q (the scaled vector is
      the first term; z, then y, then x).
   6. The same six calls in the same order. The two arguments of the first call are pushed while step 4
      is being worked out.
6. Slot 33 (+0x84) of the context with the stream.

Against 2003: the same statements, except that the point-light branch scales by the volume length where
2003 scales by a constant 5.0, and the stream is opened with five values.

### 4.5 0x0067F930: draw the front and rear caps from the cap list

No arguments, no exception frame, 0x4C bytes of locals. A cap record is three 16-bit vertex numbers, read
sign-extended. On the stream, slot 4 (+0x10) with (the colour, 0) sets the colour and slot 0 with (x, y,
z) sends a position; every vertex below is that pair of calls, colour first.

1. When the cap count (0x00831B3C) is 0, return at once. 2003 has no such test.
2. A local **shift** vector: the light (+0x50) is copied to the local and each component is then multiplied
   by the volume length (+0x44), the component being the first factor.
3. The stream is opened as in §4.4 step 1 with six times the cap count. No colour is set on the shader
   here.
4. **Not a point light:** for each cap record (16-bit counter, zero-extended for the compare): three
   separate local copies A, B and C of the positions picked by the record's first, second and third
   values. The front cap is sent in the order C, B, A. Then the shift is added to A, to B and to C in
   place (the shift is the first term; x, then y, then z), and the rear cap is sent in the order A, B, C.
5. **A point light:** the counter is a 32-bit stack local truncated for the compare. For each record:
   1. A, B and C are copied and the front cap is sent C, B, A, as above.
   2. Three more locals: A minus the light, B minus the light, C minus the light, the light read through
      a pointer to +0x50 kept in a register.
   3. 0x00660640 on each of the three, in that order.
   4. Each is multiplied by the volume length, read from the member once for each vector.
   5. Each is added to its position in place (the scaled vector is the first term).
   6. The rear cap is sent A, B, C.
6. Slot 33 of the context with the stream.

Against 2003: the same statements, plus the early return of step 1 and the three normalise calls of step
5.3, which the old routine does not have.

## 5. Setting a blend ratio: `pure3d::ParticleGenerator` slot 12, 0x006AC2A0, and `pure3d::ParticleEmitter` slot 25, 0x00687000

One float argument; the callee removes it. No exception frame. The two functions are the same except for
member offsets, one constant's address, and the emitter's ending.

| | Generator | Emitter |
| :--- | :--- | :--- |
| stored ratio | +0x10 | +0x98 |
| number of blend states (unsigned) | +0x18 | +0x8C |
| lower state index | +0x1C | +0x90 |
| fraction between two states | +0x14 | +0x94 |
| a bool | +0x0C | +0x9C |
| the float 0.00001 | 0x0076C724 | 0x00769FB8 |

1. The argument is clamped to the range from 0.0 to 1.0: when it is not less than 0.0 and not greater than 1.0 it
   is kept; otherwise, when it is greater than 1.0, it becomes 1.0; otherwise 0.0. Both compares are made
   before either branch.
2. When the absolute value of (the clamped ratio minus the stored ratio) is at most 0.00001,
   go to step 6. The absolute value is taken by clearing the sign bit of a stored copy.
3. When the number of blend states is 1 or less: the lower state index becomes 0, the stored ratio 0, the
   bool true and the fraction 0. Go to step 6.
4. Otherwise: a value T is (the number of states minus 1), converted from signed `int` to float, times the
   ratio. The C library's floor (through the import at 0x0072F20C, on T widened to double) and then the
   float-to-integer helper give the lower state index. The stored ratio takes the clamped ratio; the lower
   state index is stored; the fraction is T minus the index converted to float, and is stored.
5. When the absolute value of (the fraction minus 1.0) is at most 0.00001: the lower state
   index goes up by 1 and is stored again, the bool becomes false and the fraction 0. Otherwise the bool
   becomes true when the absolute value of the fraction is greater than 0.00001, and false when it is not.
6. The generator's function returns here. The emitter's goes on: when its generator pointer (+0x80) is not
   null, it ends with a tail jump to that generator's slot 12 with the emitter's stored ratio (+0x98, read
   back after the steps above) as the argument. This happens on every path, the early exit of step 2
   included.

Against the 2003 source: the purpose and the first lines are the same (clamp; leave when unchanged; scale by
the number of states less one; floor). The rest was rewritten: the 2003 code compares for exact equality,
keeps two state indices (floor and ceiling) and reconnects its animations when either changes, and the
emitter passes the ratio to its generator before its own work and only when the ratio changed.

## 6. What to check first when building

- §1: the two functions differ only in which members feed the record; write the record type once.
- §2: the second constructor is a second source constructor, not a default-argument form of the first (the
  first has its three sizes as constants in the code).
- §4.3: the statics are file-level arrays and counters, shared with the two draw functions.
- §5: build the generator's function first; the emitter's adds only the ending.
