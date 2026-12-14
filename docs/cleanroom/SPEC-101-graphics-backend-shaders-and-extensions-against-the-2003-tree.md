# SPEC-101: graphics back end, shader classes and extension classes: what the 2003 tree explains (63 open functions)

Written by a reading session (examiner), separate from the writing session.
**Outside material:** the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's
computer (marked `hnr-src-2003`): the Direct3D back ends of its drawing library (the shader sources, the
shader base class, the render-state cache, the context's extension classes and the vertex-program manager,
in both the PC and the Xbox variant). Every step below was then read again in the PC 1.00.2 game at the
addresses given and says what the game does. No code was compiled for this page; nothing here is confirmed
by a match. No name from the 2003 tree appears below; names are Scarface's own run-time type names, names
the repository already has, or addresses.

**The short result.** Of the 63 functions on this list, the 2003 tree explains **2** (the point-sprite
shader's constructor and its pass set-up, §2 and §3). **6** have a 2003 counterpart whose code has clearly
changed (§4). **55** have no counterpart at all: their classes, or the virtual slot they fill, did not exist
in 2003 (§5). What does carry over to all of them is the set of small helpers every pass set-up is built
from; §1 describes those shapes once, because the open pass set-ups of the other shaders use the same ones.

## 0. Triage of every function on the list

| Address | Size | Class | Verdict | Where |
| :--- | ---: | :--- | :--- | :--- |
| 0x007050F0 | 102 | `pure3d::d3dPointSpriteShader` | explained, written up | §2 |
| 0x007051A0 | 446 | `pure3d::d3dPointSpriteShader` | explained, written up | §3 |
| 0x0065BE70 | 1,295 | `pure3d::d3dSimpleShader` | changed | §4 |
| 0x0065B6B0 | 1,371 | `pure3d::d3dSimpleShader` | no counterpart (part of slot 25) | §5 |
| 0x0065C380 | 1,575 | `pure3d::d3dSimpleShader` | no counterpart (slot 25) | §5 |
| 0x00705C00 | 844 | `pure3d::d3dLayeredShader` | changed | §4 |
| 0x007054B0 | 109 | `pure3d::d3dLayeredShader` | no counterpart (part of slot 25) | §5 |
| 0x00705520 | 1,337 | `pure3d::d3dLayeredShader` | no counterpart (part of slot 25) | §5 |
| 0x00705FA0 | 927 | `pure3d::d3dLayeredShader` | no counterpart (part of slot 25) | §5 |
| 0x00706340 | 743 | `pure3d::d3dLayeredShader` | no counterpart (slot 25) | §5 |
| 0x00704B40 | 156 | `pure3d::d3dReflShader` | changed | §4 |
| 0x00704C70 | 977 | `pure3d::d3dReflShader` | changed | §4 |
| 0x0064DDF0 | 433 | `pure3d::d3dExtFramebufferEffects` | changed (constructor) | §4 |
| 0x00649D60 | 332 | `pure3d::d3dExtFramebufferEffects` | changed (destructor) | §4 |
| 0x0064A060, 0x0064A9C0, 0x0064DFD0, 0x0064E790, 0x0064EC20, 0x0064F4B0, 0x00650EA0, 0x00651330, 0x00651BE0 | 501 to 2,258 | `pure3d::d3dExtFramebufferEffects` | no counterpart | §5 |
| 0x0064DCE0 | 74 | `pure3d::d3dExtVertexProgram` | no counterpart (slot 2) | §5 |
| 0x00707980, 0x00707B30, 0x00707D90 | 417, 593, 58 | `pure3d::d3dCharacterShader` | no counterpart (class) | §5 |
| 0x00707F30, 0x00708350, 0x00708A00 | 463, 1,058, 1,058 | `pure3d::d3dVehicleShader` | no counterpart (class) | §5 |
| 0x007066B0, 0x00706AE0, 0x00706BE0, 0x00706E90 | 1,058, 147, 683, 1,067 | `pure3d::d3dSpecularShader` | no counterpart (class) | §5 |
| 0x007094D0, 0x00709A30, 0x00709CB0, 0x00709FA0 | 1,239, 629, 740, 66 | `pure3d::d3dVertexFadeShader` | no counterpart (class) | §5 |
| 0x007091B0 | 408 | `pure3d::d3dShadowDecalShader` | no counterpart (class) | §5 |
| 0x0065F910, 0x0065FE30, 0x00660110 | 1,058, 727, 947 | `pure3d::d3dSimpleCBVLitShader` | no counterpart (class) | §5 |
| 0x0064C0E0, 0x0064C210, 0x0064C8C0, 0x0064CDA0, 0x0064D3F0, 0x00650810 | 237 to 1,707 | `pure3d::d3dExtInstancing` | no counterpart (class) | §5 |
| 0x00655300, 0x0065D0F0, 0x0065DAD0 | 141, 1,499, 338 | `pure3d::d3dExtStaticShadowGen` | no counterpart (class) | §5 |
| 0x0065DF20, 0x0065E080, 0x0065E2A0, 0x0065E450, 0x0065E9E0, 0x0065EC50, 0x0065F0A0, 0x0065F190 | 111 to 1,011 | `pure3d::d3dExtWin32Control` | no counterpart (class) | §5 |
| 0x00649700, 0x006517B0, 0x006572A0 | 383, 1,027, 1,667 | `pure3d::d3dExtWin32Visibility` | no counterpart (class) | §5 |
| 0x0064D9A0 | 136 | `pure3d::d3dExtDisplayUserSettings` | no counterpart (class) | §5 |

No function on this list is public-library code.

## 1. The shapes every pass set-up is built from

These were read in the game inside the functions of §3 and §4. The 2003 tree explains why they look the
way they do: there, almost all of them are small members defined in headers (of the shader base class and
of the render-state cache), so the compiler expands them wherever they are used. In the game some are still
expanded in place and some have become ordinary members that are called.

**Objects.** In a shader object, +0x10 is the context and +0x14 is the render-state cache. In the cache,
+0x00 is the context and +0x04 is the Direct3D device. The display is the pointer at +0x21C of the context,
and the device is also the pointer at +0x10 of the display; the game reaches the device both ways.

**Device slots used** (offsets in the device's table): +0xE4 sets a render state (device, state number,
value); +0xE8 reads one; +0x104 sets a stage's texture (device, stage, texture); +0x10C sets one value of a
texture stage (device, stage, kind, value).

**Shader base members read here:** +0x1C the blend mode; +0x28 a bool, alpha test on; +0x2C the alpha
compare mode; +0x34 a float, the alpha reference; +0x40 the texture-address mode; +0x44 the filter mode;
+0x48 a bool, lit; +0x4C the shade mode; +0x50 the start of the five-word colour-and-shininess record;
+0x7C a bool, two-sided; +0x7D a bool, skin mode.

**Cache members read here:** +0x08 four cached texture pointers (stages 0 to 3); +0x18 four cached
texture-coordinate indices; +0x48 the cached shade mode; +0x64 the cached colour operation of each stage;
+0x78 the cached alpha operation of each stage; +0x8C and +0x9C the cached first and second colour
arguments; +0xEC the cached result argument; +0xFC four cached texture-transform flags; +0x10C a bool, lit;
+0x10D a bool, two-sided; +0x114 the cached texture factor; +0x11C the cached pixel shader.

1. **Bind N textures and close the chain** (expanded in place in §3 and in the simple and reflection
   shaders; a call to 0x0065BC40 with (N, four textures) in the layered shader). For stage 0 with a texture
   T: when T differs from the cached pointer, T is stored in the cache; then, when T is not null, T's
   virtual slot +0x54 is called with the stage number, and when it is null the device's +0x104 is called
   with (stage, null). Stages whose texture is a literal null shrink to: when the cached pointer is not
   null, store null and call the device's +0x104 with (stage, null). All four stages are always handled, in
   the order 0, 1, 2, 3. After them, for stage N: when the cached colour operation is not 1, store 1 and
   set kind 1 of stage N to 1; then, when the cached alpha operation is not 1, store 1 and set kind 4 of
   stage N to **the cached colour operation of stage N, read back from the cache**, not to the alpha
   operation. (The 2003 source passes the colour value in the alpha call too; the game still does.) The
   colour value is read from the cache before the 1 is stored in the alpha slot. Every one of these device
   calls takes the device from +0x04 of the cache afresh.
2. **Combine for one stage.** Two calls on the cache, each with (stage, operation, first argument, second
   argument): 0x0065B150 for colour and 0x0065B220 for alpha. Where the source asks for both at once the
   game makes the colour call and then the alpha call with the same four values.
3. **Texture sampling for one stage:** the shader member 0x0065B510 with (stage, transform flags). It sets
   the stage's texture-coordinate index to the stage number and its transform flags to the second
   argument, each through the cache with a compare first (when the cached value differs it is stored and
   the device's +0x10C is called for that stage with kind 0xB for the index and kind 0x18 for the flags),
   then calls 0x0065AFB0 on the cache with (stage, +0x40 of the shader) and 0x0065B020 with (stage, +0x44).
   The callee removes 8 bytes; the cache pointer (+0x14) is read again from the shader before each step. The layered shader has its own three-argument
   variant, 0x00705360, with (stage, coordinate set, transform flags): the same body, with the second
   argument compared with and stored as the index, and 0xC bytes removed.
4. **Shade mode** (expanded in place): when +0x4C of the shader differs from +0x48 of the cache, it is
   stored there and render state 9 is set to the entry for that mode in the table of words at 0x007EC924.
5. **Material:** the cache member 0x0065B2A0 with four values (callee removes 0x10 bytes): lit, two-sided,
   the address of the shader's +0x50 record, and one more bool. The other shaders pass the bytes +0x48 and
   +0x7C and the global byte at 0x00830A37 as the fourth. In the game this member keeps only the two cached
   bools and the cull mode, and never reads its third argument: it treats "two-sided" as (two-sided or
   the fourth value), worked out as 0 or 1; when that differs from the cached two-sided byte
   (zero-extended), or the lit value differs from the cached lit byte, it works the value out a second
   time, stores it, and either sets render state 0x16 to 1 (two-sided) or calls 0x0064B880 on the context
   (not two-sided). Then it stores the lit flag in the cached lit byte on every path except when the
   cached byte and the new value are both false. It sets no lighting render state and no device material, unlike its 2003 form.
6. **Alpha blend and alpha test:** the shader member 0x0065B4A0 (no arguments). It indexes a table of
   16-byte rows at 0x007EC848 with the blend mode (+0x1C) and calls 0x0065B340 on the cache with the row's
   four values (a bool, an operation, a source factor, a destination factor); then it calls 0x0065B3F0 on
   the cache with (the alpha-test bool +0x28, the compare mode +0x2C, the truncated `int` of +0x34 times
   255.0). The 2003 form sets the reference straight on the device; the game passes it as the third value.

## 2. 0x007050F0: `pure3d::d3dPointSpriteShader`, constructor

One argument, the context; the callee removes it; returns `this`. No exception frame. The object is 0xA4
bytes (the one place that creates it, near 0x00704560, asks `OperatorNew` for 0xA4).

1. `pure3d::d3dShader::d3dShader` (0x006524F0) with the context.
2. Stores, in this order: +0x80 (the texture) null; +0x8C (least size) 0.0; +0x98 and +0x9C (the second and
   third scale factors) 0.0; the table 0x00774AAC; the byte +0x84 (scale on) true; +0x88 (size) 1.0; +0x90
   (greatest size) 100.0; +0x94 (the first scale factor) 1.0; +0xA0 (the scale offset) 20.0.
3. Body: the base's texture-address mode (+0x40) is set to 1.

The source's initialiser list gives the nine members in declaration order (+0x80, +0x84, +0x88, +0x8C,
+0x90, +0x94, +0x98, +0x9C, +0xA0); the order above is the compiler's grouping of equal values (zeros
first, with the table stored after the zeros).

## 3. 0x007051A0: `pure3d::d3dPointSpriteShader`, pass set-up (virtual slot 15)

One argument, the pass number, not used; the callee removes it. No exception frame, no locals.

1. The device is read once through the display (+0x21C of the context, then +0x10) and kept.
2. Eight render states are set on it, in this order: state 156 to 1; state 157 to the byte +0x84,
   zero-extended; state 154 to the word at +0x88; state 155 to +0x8C; state 166 to +0x90; state 158 to
   +0x94; state 159 to +0x98; state 160 to +0x9C. The floats are passed as their raw 32 bits.
3. Shape 1 of §1 with N = 1 and the texture +0x80 at stage 0; stages 1, 2 and 3 take the null form.
4. Shape 3 with (0, 0).
5. Shape 2 for stage 0 with operation 4, first argument 0 and second argument 2.
6. The material member of shape 5 expanded in place with (false, false, null, false): when the cache's
   two-sided byte (+0x10D) is not 0 or its lit byte (+0x10C) is not 0, the two-sided byte is set to false
   and 0x0064B880 is called on the context (the cache's +0x00); then, inside the same branch, when the lit
   byte is not 0 it is set to false.
7. Shape 6.

The game keeps the 2003 order of the steps (sampling before the combine). The shade mode is not set by
this shader, and the scale offset (+0xA0) is never read here.

The class's other members are already matched: the text its "type" member returns is "pointsprite".

## 4. Functions with a 2003 counterpart that has changed

One line each on what differs; none is written up from the 2003 source, because it would mislead.

- **0x0065BE70, `pure3d::d3dSimpleShader` pass set-up (slot 15).** The 2003 function chooses among five
  ways of mixing two vertex-colour sets and otherwise does one modulate stage. The game's function has no
  trace of the vertex-colour mixing: it has a no-texture path (the texture is +0x80), a second alpha
  combine when the shader is lit and either alpha-tested or +0x18 is 1, an alpha path of its own keyed on
  +0x38 and +0x18, and further settings decided by global bytes (0x00830A18, 0x00830A30, 0x00830A31,
  0x00830A34, 0x00830A35, 0x00830A41, 0x00830A52, 0x008315AC). It does use shapes 1 to 6 of §1.
- **0x00705C00, `pure3d::d3dLayeredShader` pass set-up (slot 15).** The 2003 function has two short
  branches on one bool and a table that turns a blend mode into a stage operation. The game binds the two
  textures (+0x80, +0x84) in an order chosen by the lit byte, uses operation 3 on both stages, switches on
  the blend mode (+0x1C, values 1 to 7, a jump table at 0x00705F30) to build a third stage from the value
  at +0x38 — the switch is reached only when +0x38 is not 0 and the shader is not lit — and after the
  shade-mode and material steps it has two alpha paths: when lit with +0x38 not 0, its own blend call
  (0x0065B340 with (true, 1, 0xB, 0xC)), render state 0xC1 set to a colour packed from (255 minus +0x38),
  and its own alpha-test call; otherwise shape 6. It ends by setting a pixel shader through the cache's
  +0x11C and the device's +0x1AC (the word at 0x0085D748 when not lit, 0x0085D74C when lit) and, when not
  lit, one float constant through the device's +0x1B4. The blend-mode chooser of 2003 is not called.
- **0x00704C70, `pure3d::d3dReflShader` pass set-up (slot 15), and 0x00704B40 (slot 14).** The 2003 pass
  set-up is thirteen cache calls with a fixed texture factor, and its before-and-after members push and
  pop a texture matrix. The game computes the texture factor from +0x38 and three global floats
  (0x007EC4CC, 0x007EC4D0, 0x007EC4D4) with a clamp at 255; saves render states 27, 19 and 20 into +0x8C,
  +0x90 and +0x94 (the device's +0xE8, in that order) and sets them to 1, 8 and 2 (the sets run in the
  order 27, 20, 19); clears the pixel shader straight on the device (+0x1AC with null, not through the
  cache); sets render state 0x89 to 1; installs a material record built on the stack (four colours made by
  0x006495D0 from 0xFFC8C8C8, 0xFF808080, 0xFFC8C8C8 and 0xFF202020, then a float 10.0; the device's
  +0xC4); and, when the global byte 0x008315AC is not 1, sets it to 1 and sets render state 0x1D to 1.
  Slot 14 first calls the context's virtual slot +0x48 with 2, then puts the three saved states back
  (27, 19, 20, in that order); then, when the global byte 0x008315AC is not 0, it clears the byte and sets
  render state 0x1D to 0; last, when the cache's +0xEC is not 1, it stores 1 there and sets kind 0x1C of
  stage 0 to 1. No texture matrix is loaded in slot 15.
- **0x0064DDF0 and 0x00649D60, `pure3d::d3dExtFramebufferEffects` constructor and destructor.** The 2003
  class is a small motion-blur helper with seven members (a context, a shader, a texture, a bool, two
  floats, a bool) and three methods. The game's object is at least 0x140 bytes with some sixty members and
  a table of twenty slots; its destructor releases many more objects. Only the class's name carries over.

## 5. Functions with no 2003 counterpart

- **Virtual slot 25 of the shader classes and its helpers** (0x0065C380 and 0x0065B6B0; 0x00706340,
  0x007054B0, 0x00705520 and 0x00705FA0; and the slot-25 functions of the classes below). The 2003 shader
  base class has no such slot. In the game it loads vertex-shader constants (the device's +0x178) and
  chooses a pixel shader (the device's +0x1AC, through the cache's +0x11C): the programmable path that
  2003's fixed-function shaders did not have.
- **`pure3d::d3dExtVertexProgram` slot 2 (0x0064DCE0).** The 2003 class has six methods, none of this
  shape. From the game alone: five arguments (a shader, three values, a bool; the callee removes 0x14
  bytes). When the bool is true the shader's skin-mode byte (+0x7D) is set to true; the shader's virtual
  slot +0x60 is called with the three values; its result is passed to slot +0x218 of the context (+0x04 of
  the extension), whose table is read before the shader call; and when the bool is true the byte is set
  back to false.
- **Whole classes that are not in the 2003 tree** (checked by name and by role in the PC and Xbox back
  ends, and by the list of shader types the 2003 PC back end registers): `pure3d::d3dCharacterShader`,
  `pure3d::d3dVehicleShader`, `pure3d::d3dSpecularShader`, `pure3d::d3dVertexFadeShader`,
  `pure3d::d3dShadowDecalShader`, `pure3d::d3dSimpleCBVLitShader`, `pure3d::d3dExtInstancing`,
  `pure3d::d3dExtStaticShadowGen`, `pure3d::d3dExtWin32Control`, `pure3d::d3dExtWin32Visibility` and
  `pure3d::d3dExtDisplayUserSettings`. The 2003 Xbox back end has a visibility-test extension, but it is
  built on a console-only device call and shares nothing with the game's `pure3d::d3dExtWin32Visibility`
  beyond the idea.
- **The other nine `pure3d::d3dExtFramebufferEffects` functions.** See §4: the 2003 class draws one
  screen-sized quad from a snapshot texture; none of the game's nine functions corresponds to it.

For all of these the 2003 tree is no help beyond §1: the pass set-ups of the new shader classes (their
slot 15) are built from the same six shapes.

## 6. What to check first when building

- §2 and §3 are the only functions here to build from this page. §3 is one straight line of code: no
  branches except those inside the expanded shapes.
- In §3 the material step is the member 0x0065B2A0 with four constant values, expanded in place; every
  other shader calls it. The sampling, combine and alpha steps are calls.
- The alpha-operation store in shape 1 passes the colour operation's cached value; a source that passes
  the alpha value will not match.
