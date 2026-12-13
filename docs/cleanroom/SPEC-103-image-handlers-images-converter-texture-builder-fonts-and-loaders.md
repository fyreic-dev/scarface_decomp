# SPEC-103: drawing layer, images and loading: the image-file handlers, the image classes, the image converter, the texture builder, the fonts, and two small loaders

Written by a reading session (examiner), separate from the writing session.
**Outside material:** the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's
computer (marked `hnr-src-2003`): the drawing library's image, image-file, converter, font, sprite, light,
camera, locator, shadow and loader sources. That game is three years older; it was used only as a lead.
Every step below was read again in the PC 1.00.2 game at the addresses given and says what the game does.
No name from that tree appears here except where the repository, Scarface's own run-time type information
or text in Scarface's files already carries it. No code was compiled for this page; nothing here is
confirmed by a match.

**For the implementer:** build from this page, the repository and your own copy of the game.

---------------------------------------------------------------------------------------------------

## A. Triage of the 77 listed functions

Verdicts: **written** = the 2003 source accounts for the game's code and the function is described below;
**outline** = the 2003 source accounts for it, read against the listing, but it is not written up here;
**changed** = a 2003 counterpart exists and the game's code clearly differs (the difference is named);
**lead only** = a 2003 counterpart exists by name and role, and the game's function was not compared step
by step; **none** = nothing in the 2003 libraries corresponds; **not code** = the address is not a function.

| Address | Size | Filed under | Verdict | Where / what |
| :--- | ---: | :--- | :--- | :--- |
| 0x0068CA20 | 289 | `pure3d::BMPHandler` | written | §1.5, the 24-bit reader |
| 0x0068CB50 | 416 | `pure3d::BMPHandler` | written | §1.2, the header reader |
| 0x0068CCF0 | 338 | `pure3d::BMPHandler` | written | §1.3, the 4-bit reader |
| 0x0068CE50 | 294 | `pure3d::BMPHandler` | written | §1.4, the 8-bit reader |
| 0x0068CF80 | 194 | `pure3d::BMPHandler` | written | §1.1, slot 10 |
| 0x00706D62 | – | `pure3d::BMPHandler` | not code | the word after the table's last slot (the table 0x00737934 has slots 0 to 16); the address is inside another function |
| 0x00698CE0 | 1,772 | `pure3d::BillboardObjectLoader` | lead only | the billboard quad group loader's load; the game also builds a cut-off quad group, which 2003 lacks |
| 0x0069BA80 | 430 | `pure3d::CameraLoader` | written | §10.1 |
| 0x006682B0 | 184 | `pure3d::CompositeDrawableLoader` | none | walks a pointer hash table with a checked cast to `pure3d::Entity`; the 2003 loader has no such step |
| 0x006A8B80 | 472 | `pure3d::DXTNHandler` | written | §5 |
| 0x0069C720 | 139 | `pure3d::GeometryLoader` | changed | constructor: the 2003 one only sets three members; the game's sets more and also creates a `pure3d::PrimGroupLoader` |
| 0x006A9430 | 306 | `pure3d::HDRConverter` | none | no high-dynamic-range image code in 2003; its shape parallels §7.1 (same three messages, its own file name string) |
| 0x0068B5F0 | 606 | `pure3d::HDRHandler` | changed | misfiled: it is the image factory's constructor (it creates the converter and the PNG, BMP, Targa, raw, DXTN and HDR handlers). 2003 has the constructor, with a different handler set |
| 0x006A8E10 | 775 | `pure3d::HDRHandler` | none | |
| 0x006A9120 | 530 | `pure3d::HDRHandler` | none | |
| 0x006A9340 | 202 | `pure3d::HDRHandler` | none | |
| 0x00467B60 | 2,306 | `pure3d::IgnoreLoader` | changed | misfiled: it installs the default loaders. 2003 has that function; the set of loaders, the handler extensions and the heap scoping differ throughout |
| 0x0068C000 | 219 | `pure3d::Image32` | written | §6.5, slot 9 |
| 0x0068C290 | 118 | `pure3d::Image32` | written | §6.7, `BlockCopy32Mask` |
| 0x0068C390 | 313 | `pure3d::Image32` | written | §6.8 |
| 0x0068C7C0 | 353 | `pure3d::Image32` | written | §6.6, slot 14 |
| 0x0068C190 | 101 | `pure3d::Image8` | written | §6.2 |
| 0x0068C200 | 140 | `pure3d::Image8` | written | §6.3 |
| 0x0068C700 | 190 | `pure3d::Image8` | written | §6.1, slot 14 |
| 0x006A95D0 | 416 | `pure3d::ImageConverter` | written | §7.1, `ImageToTexture` |
| 0x006A97D0 | 391 | `pure3d::ImageConverter` | written | §7.2, `ImageToVolumeTexture` |
| 0x006A9DF0 | 51 | `pure3d::ImageConverter` | written | §7.4 |
| 0x006A9E80 | 522 | `pure3d::ImageConverter` | written | §7.5, `UpdateImage` |
| 0x006AA140 | 264 | `pure3d::ImageConverter` | written | §7.3, `UpdateVolumeTexture` |
| 0x006994D0 | 107 | `pure3d::ImageFont` | written | §9.1, slot 12 |
| 0x00699690 | 92 | `pure3d::ImageFont` | written | §9.2, slot 18 |
| 0x006996F0 | 376 | `pure3d::ImageFont` | written | §9.3, slot 19 |
| 0x00699870 | 884 | `pure3d::ImageFontLoader` | lead only | 2003 has the loader's load; the game's uses the new loader interface of §10 |
| 0x006680D0 | 99 | `pure3d::ImageHandler` | none | copies the part of a path after its last slash or backslash; 2003 asks the file for its name instead |
| 0x0068AF80 | 553 | `pure3d::ImageHandler` | changed | the handler's load (slot 4, shared by all handlers). The three builder branches are 2003's; the stream, inventory and sprite-object handling around them are new |
| 0x0069B730 | 380 | `pure3d::LightGroupLoader` | lead only | |
| 0x00688E10 | 284 | `pure3d::LightLoader` | lead only | |
| 0x0069B1A0 | 1,352 | `pure3d::LightLoader` | lead only | |
| 0x0069B8B0 | 384 | `pure3d::LocatorLoader` | written | §10.2 |
| 0x00676E70 | – | `pure3d::PNGHandler` | not code | as 0x00706D62: the word after slot 16 of table 0x0076A52C |
| 0x006A8510 | 150 | `pure3d::PNGHandler` | written | §3.4 |
| 0x006A85B0 | 408 | `pure3d::PNGHandler` | written | §3.2 |
| 0x006A8750 | 309 | `pure3d::PNGHandler` | written | §3.3 |
| 0x006A8890 | 496 | `pure3d::PNGHandler` | written | §3.1, slot 10 |
| 0x006951D0 | 139 | `pure3d::PolySkinLoader` | changed | constructor: as 0x0069C720 |
| 0x006A8AC0 | 149 | `pure3d::RawImageHandler` | written | §4, slot 10 |
| 0x0067E850 | 94 | `pure3d::ShaderLoader` | none | compares a shader's type name with "layered" and "lightmap"; neither word is in the 2003 shader loader |
| 0x00680F50 | 1,753 | `pure3d::ShadowMeshLoader` | lead only | 2003 has the loader; the game builds a `pure3d::ShadowMeshTopology`, which 2003 lacks |
| 0x00682A30 | 2,197 | `pure3d::ShadowSkinLoader` | lead only | likewise, with `pure3d::ShadowSkinTopology` |
| 0x0068D680 | 199 | `pure3d::Sprite` | changed | draws one quad of the sprite through a primitive stream; in 2003 this is the body of the display loop, not a function |
| 0x0068DF20 | 299 | `pure3d::Sprite` | outline | builds one quad's corners and texture coordinates from a rectangle; float code |
| 0x0068E120 | 744 | `pure3d::Sprite` | lead only | the constructor that takes ready textures |
| 0x0068E410 | 726 | `pure3d::Sprite` | lead only | splits an image into sections and builds their textures |
| 0x0068E7E0 | 294 | `pure3d::Sprite` | outline | the constructor that takes an image: same statements in the same order as 2003, on a `pure3d::DrawablePrimitive` base |
| 0x0068DA60 | 490 | `pure3d::SpriteLoader` | lead only | slot 9 |
| 0x0068DC50 | 544 | `pure3d::SpriteLoader` | lead only | slot 10 |
| 0x00616774 | – | `pure3d::TargaHandler` | not code | as 0x00706D62: the word after slot 16 of table 0x007378BC |
| 0x00689E20 | 307 | `pure3d::TargaHandler` | written | §2.2 |
| 0x0068A080 | 325 | `pure3d::TargaHandler` | written | §2.4 |
| 0x0068A2E0 | 327 | `pure3d::TargaHandler` | written | §2.3 |
| 0x0068A430 | 157 | `pure3d::TargaHandler` | written | §2.1, slot 10 |
| 0x00677D30 | 103 | `pure3d::TextBible` | none | the 2003 run-time libraries have no text bible (only the front-end builder tool does) |
| 0x00677F00 | 289 | `pure3d::TextBible` | none | |
| 0x00678030 | 875 | `pure3d::TextBible` | none | |
| 0x006787F0 | 492 | `pure3d::TextBible` | none | |
| 0x0068A700 | 1,038 | `pure3d::TextureBuilder` | written | §8.1, slot 0 |
| 0x0068AB10 | 304 | `pure3d::TextureBuilder` | written | §8.2, slot 1 |
| 0x0068AC40 | 375 | `pure3d::TextureBuilder` | written | §8.3, slot 2 |
| 0x00699DF0 | 353 | `pure3d::TextureFont` | changed | draws one glyph quad; 2003's takes a glyph index and one x, the game's takes a glyph record and more values |
| 0x00699F60 | 68 | `pure3d::TextureFont` | none | a kerning lookup in a table of (code, amount) pairs; 2003 has no kerning |
| 0x00699FB0 | 397 | `pure3d::TextureFont` | changed | slot 16: per-texture glyph drawing with kerning |
| 0x0069A140 | 1,035 | `pure3d::TextureFont` | changed | slot 15: the line display; it is much larger than 2003's and starts with a stack probe |
| 0x0069A560 | 178 | `pure3d::TextureFont` | none | slot 19: a bit mask of the texture numbers a text uses |
| 0x0069A6A0 | 486 | `pure3d::TextureFont` | changed | slot 11: a width measure with kerning and a scale argument |
| 0x0069A8C0 | 109 | `pure3d::TextureFont` | written | §9.4, slot 26 |
| 0x0069AA20 | 1,908 | `pure3d::TextureFontLoader` | lead only | |
| 0x0068F290 | 2,888 | `pure3d::prop::StatePropDataLoader` | none | the 2003 run-time libraries have no state props |

Counts: written 36; outline 2; changed 10; lead only 12; none 14; not code 3.

## 0. Things the written functions share

- **The file object.** Three plain member functions are used on it: the reader 0x006EB050 with (a buffer,
  a count, a unit size, 1); "skip forward" 0x006EAFA0 with one byte count; "position" 0x0066E150 with no
  arguments. Reading one 32-bit value is the reader with (the address of a local, 1, 4, 1); one 16-bit
  value, (…, 1, 2, 1); one byte, (…, 1, 1, 1). These are small members of the file class expanded in place
  at every use.
- **The builder.** The object the handlers feed. Its virtual slots, by offset: +0x00 "begin an image" with
  six arguments (width, height, bits per pixel, a row-order flag where 1 means the file's rows run bottom
  to top, a palette pointer, the palette's size in bytes), returning a bool; +0x04 "take a 32-bit row"; +0x08
  "take an 8-bit row"; +0x0C "copy raw data" with (pointer, length); +0x10 "the image memory"; +0x14 "the
  palette memory"; +0x24 "set the texture type"; +0x28 "end the image". The 2003 "begin" has five
  arguments; the sixth is new.
- **Temporary memory.** `radMemoryAlloc` with (1, a size) and `FreeMemory` with the pointer, both caller
  cleans up.
- **Static helpers with register arguments.** Each file-format reader below is a file-local helper called
  from one place, and the game passes some of its arguments in registers. The registers are given with
  each one.
- **The image object** (`pure3d::Image` and its two kinds): width +0x0C, height +0x10, depth in bits
  +0x14, the colour key +0x18, the alpha depth +0x1C, the pixel memory +0x20, "has alpha" (byte) +0x24,
  "the key is on" (byte) +0x25. Virtual slots used: +0x2C "colour at (x, y)"; +0x38 "copy a region" (slot
  14); +0x40 "colours used"; +0x44 "set a palette entry"; +0x4C "palette entry"; +0x50 "the palette".
- **The lock record** of a texture level: width +0x00, height +0x04, depth in bits +0x08, volume depth
  +0x0C, pixel format +0x10, "native format" (byte) +0x14, a first table of four shifts +0x18 (red, green,
  blue, alpha), a second table of four shifts +0x28, four masks +0x38, the pitch in bytes +0x48, the size
  of one slice +0x4C, the pixel memory +0x50.
- **The verify call**: 0x006DED30 (caller cleans up) with (a message, a source-file string, a line number)
  returns a bool; when it is true the game executes a breakpoint instruction. The messages are given by
  address because the same text is in the 2003 source.

## 1. The BMP handler

### 1.1 0x0068CF80: make an image from a BMP file (slot 10 of table 0x00737934)

Arguments (the file, the builder); the callee removes them. 0x34 bytes of locals: the header record of §1.2.

1. Two bytes are read with one call, (the address of a two-byte local, 2, 1, 1); the local reuses the
   first argument's stack slot. When the first is not 0x42 or the second is not 0x4D, return.
2. The header is read by §1.2.
3. When the bit count (+0x1A, 16-bit) is none of 1, 4, 8, 24 (tested in that order), or the compression
   word (+0x1C) is not 0, return.
4. Bit count 4: §1.3. Bit count 8: §1.4. Bit count 24: §1.5. A count of 1 passes step 3 and then does
   nothing.

The 2003 source formats a message and asserts on each of the two failures; nothing of that is left.

### 1.2 0x0068CB50: read the header

Register arguments: the file in `edi`, the header record in `esi`. One 4-byte local receives every value.
Fields are read one at a time in this order and stored at these offsets: a 32-bit size +0x00; four single
bytes +0x04, +0x05, +0x06, +0x07; then 32-bit values at +0x08 (the offset of the pixels), +0x0C, +0x10
(width), +0x14 (height); 16-bit values at +0x18 and +0x1A (the bit count); then 32-bit values at +0x1C (the
compression), +0x20, +0x24, +0x28, +0x2C (the number of colours) and +0x30.

### 1.3 0x0068CCF0: the 4-bit reader

Plain stack arguments (the file, the header, the builder), caller cleans up. Locals: a palette of 16
words.

1. The palette is zeroed. The colour count is the header's +0x2C; when it is 0 it becomes 16.
2. The reader is called with (the palette, the count, 4, 1).
3. For each of those entries the top byte is set to 0xFF (an "or" on the byte). The game then reads the
   word and stores it back unchanged: a colour conversion that does nothing on this platform.
4. "Begin an image" with (width, height, 4, 1, the palette, 0x40).
5. The file skips forward by (the header's pixel offset minus the file's position).
6. Half the width is taken with a signed division by 2. The padding is 0; when (half the width) has either
   of its two low bits set, the padding is 4 minus those two bits.
7. Two temporary buffers: one of half the width, then one of the full width.
8. For each row, from 0 while less than the height: the reader with (the first buffer, half the width, 1,
   1); for each byte of it, the second buffer gets the high four bits (shifted down) and then the low four
   bits as two bytes; "take an 8-bit row" with the second buffer; skip forward by the padding.
9. Both buffers are freed, the first one first. "End the image".

### 1.4 0x0068CE50: the 8-bit reader

Register arguments: the file in `ebx`, the header in `esi`; the builder is the one stack argument. The
function has a frame pointer and aligns its stack to 8 bytes. Locals: a palette of 256 words.

Steps as §1.3 with these differences: the default count is 256; "begin" is called with (width, height, 8,
1, the palette, 0x400); the padding comes from the width itself (4 minus its two low bits when they are not
both clear); there is one buffer of the width; each row is read with (the buffer, the width, 1, 1) and
handed to "take an 8-bit row" directly.

### 1.5 0x0068CA20: the 24-bit reader

Register argument: the file in `edi` (still the caller's); stack arguments (the header, the builder),
caller cleans up.

1. "Begin an image" with (width, height, 24, 1, null, 0).
2. The padding is 0; when (three times the width) has either low bit set it is 4 minus those bits. The game
   tests the negated width instead of three times the width; the two agree in the low two bits.
3. One temporary buffer of four times the width.
4. For each row: for each pixel, three single bytes are read into the first three bytes of the pixel in
   file order and the fourth is set to 0xFF; when the width is not positive the pixel loop is skipped.
   Then the file skips forward by the padding, and "take a 32-bit row" is called with the buffer. (The skip
   comes before the row is handed over.)
5. The buffer is freed. "End the image".

## 2. The Targa handler

The header record is 0x14 bytes: id length (byte) +0x00; colour-map type (byte) +0x01; image type (byte)
+0x02; colour-map start (16-bit) +0x04; colour-map length (16-bit) +0x06; colour-map entry size (byte)
+0x08; x origin +0x0A and y origin +0x0C (16-bit); width +0x0E and height +0x10 (16-bit); bits per pixel
(byte) +0x12; the descriptor byte +0x13.

**Different from 2003 in every reader:** the row-order flag passed to "begin an image" is not a constant.
It is 1 when bit 5 of the descriptor byte is clear and 0 when it is set (the byte shifted right by 5,
inverted, and masked to one bit).

### 2.1 0x0068A430: make an image from a Targa file (slot 10 of table 0x007378BC)

Arguments (the file, the builder); the callee removes them.

1. The header is read by §2.2.
2. Return unless the image type is 1 or 2; unless the colour-map type is 0 or 1; unless the bits per pixel
   are 32, 24 or 8 (tested in that order); and return when the width or the height is above 4096
   (unsigned).
3. The file skips forward by the id length.
4. Image type 1: §2.3. Image type 2: §2.4.

### 2.2 0x00689E20: read the header

Register arguments: the file in `edi`, the header in `esi`. One 4-byte local. The twelve fields are read
one at a time in the order of the record above, bytes as single bytes and the 16-bit fields as 16-bit
values.

### 2.3 0x0068A2E0: the colour-mapped reader

Register arguments: the header in `esi`, the file in `ebx`; the builder is the one stack argument. Locals:
a palette of 256 words.

1. The count is the colour-map length. When it is less than 256, the palette entries from the count to the
   end are zeroed with one memory-set.
2. When the entry size is 24: for each entry three single bytes are read (blue, green, red, in file
   order) and the word stored is 0xFF in the top byte, then red, green, blue. Otherwise one read of (the
   palette, four times the count, 1, 1).
3. "Begin an image" with (width, height, 8, the row-order flag, the palette, 0x400).
4. One temporary buffer of the width. For each row: a read of (the buffer, the width, 1, 1), then "take an
   8-bit row". The width and the height are read from the header again on every pass.
5. The buffer is freed. "End the image".

### 2.4 0x0068A080: the true-colour reader

Register arguments: the header in `edi`, the builder in `ebx`; the file is the one stack argument.

1. "Begin an image" with (width, height, the header's bits per pixel, the row-order flag, null, 0).
2. One temporary buffer of four times the width.
3. When the bits per pixel are 32: for each row, a read of (the buffer, the width, 4, 1), then "take a
   32-bit row".
4. Otherwise, for each row: a pixel loop that runs the width times and tests its counter at the bottom, so
   it runs once even for a zero width; each pass reads three single bytes into the pixel in file order and
   sets the fourth to 0xFF. Then "take a 32-bit row".
5. The buffer is freed. "End the image".

## 3. The PNG handler

The library is libpng 1.2.8, already named in the repository (SPEC-014 §1); its functions are called with
the caller cleaning up.

### 3.1 0x006A8890: make an image from a PNG file (slot 10 of table 0x0076A52C)

Arguments (the file, the builder); the callee removes them. Two locals: the read structure and the info
structure.

1. `png_create_read_struct_2` with ("1.2.8", 0, the empty function 0x005E1BB0 as the error handler, the
   same empty function as the warning handler, 0, 0x006A84E0 as the allocator, 0x006A84F0 as the free
   function). When it gives null, return.
2. `png_create_info_struct`. When it gives null: `png_destroy_read_struct` with (the address of the first
   local, 0, 0), and return.
3. `png_set_read_fn` with (the read structure, the file, 0x006A84B0). `png_read_info`.
4. The channel depth is `png_get_bit_depth` and the colour type `png_get_color_type`, each widened from a
   byte. When the colour type is none of 3, 2, 6 (tested in that order): destroy the read structure only,
   and return.
5. When `png_get_interlace_type` is not 0: go to step 11.
6. When `png_get_valid` with 8 is not 0: `png_set_strip_alpha`.
7. When the channel depth is 16: `png_set_strip_16`.
8. `png_set_bgr`. When the byte at +0x1E of the info structure is not 32: `png_set_filler` with (0xFF, 1).
9. When the colour type is 3 and the channel depth is neither 4 nor 8: 0x006B8C40 (the library's
   "expand").
10. `png_read_update_info`. Then: depth 4 with colour type 3, §3.2; depth 8 with colour type 3, §3.3;
    anything else, §3.4.
11. `png_destroy_info_struct` with (the read structure, the address of the second local), then
    `png_destroy_read_struct` with (the address of the first local, 0, 0).

### 3.2 0x006A85B0: the 4-bit palette reader

The info structure arrives in `eax`; stack arguments (the read structure, the builder), caller cleans up.
The function has a frame pointer and aligns its stack to 8 bytes. Locals: a palette of 256 words.

1. The width and the height (`png_get_image_width`, `png_get_image_height`). A local count of 0 and a local
   pointer; `png_get_PLTE` fills both. The game removes the arguments of these three calls together.
2. The palette is zeroed. For each library entry (three bytes: red, green, blue) the word stored is 0xFF in
   the top byte, then red, green, blue.
3. When `png_get_valid` with 0x10 is above 0 (unsigned): `png_get_tRNS` with (the address of a pointer, the
   address of a count, 0); for each of that many entries the top byte of the palette word is replaced by
   the transparency byte.
4. "Begin an image" with (width, height, 4, 0, the palette, 0).
5. Two temporary buffers: one of `png_get_rowbytes`, one of the width.
6. For each row: `png_read_row` with (the first buffer, null); for each index below half the width (a
   signed division by 2, worked out once before the loop), the second buffer gets the high four bits and
   then the low four bits; "take an 8-bit row" with the second buffer.
7. Both buffers are freed, the first one first. "End the image".

### 3.3 0x006A8750: the 8-bit palette reader

Register arguments: the info structure in `eax`, the read structure in `esi`, the builder in `ebx`.

As §3.2 with these differences: the palette is not zeroed first; "begin" is called with (width, height, 8,
0, the palette, 0); there is one buffer of `png_get_rowbytes`; each row read is handed to "take an 8-bit
row" directly.

### 3.4 0x006A8510: the true-colour reader

Register arguments: the info structure in `eax`, the read structure in `edi`, the builder in `esi`.

1. The bits per pixel are 32 when `png_get_color_type` is 6, otherwise 24.
2. "Begin an image" with (width, height, that value, 0, null, 0).
3. One temporary buffer of `png_get_rowbytes`. For each row: `png_read_row`, then "take a 32-bit row".
4. The buffer is freed here with 0x006DC430 with (1, the buffer), not with `FreeMemory`.
5. "End the image" is a tail jump through the builder's slot.

## 4. 0x006A8AC0: the raw image handler's "make an image" (slot 10 of table 0x0076A57C)

Arguments (the file, the builder); the callee removes them. A header of seven words: the tag, the pixel
format, the width, the height, the bits per pixel, the palette size in bytes, the image size in bytes.

1. One read of (the header, 7, 4, 1). When the tag is not 0x49443350, return.
2. "Begin an image" with (width, height, bits per pixel, 0, null, the header's palette size).
3. When the palette size is above 0 (unsigned): "the palette memory"; when that is not null, a read of (it,
   the palette size, 1, 1).
4. "The image memory"; when that is not null, a read of (it, the image size, 1, 1).
5. "End the image".

## 5. 0x006A8B80: the DXTN file reader

Plain stack arguments (the file, the builder), caller cleans up; called from the DXTN handler's slot 10.
0x80 bytes of locals: the 4-byte tag and a surface description of 0x1F words (flags at +0x04 of it, height
+0x08, width +0x0C, pitch or linear size +0x10, the format code +0x50, the bit count +0x54).

1. The tag is read as one 32-bit value. When it is 0x44445320, the byte at +0x0F of the file object is
   flipped between 0 and 1 (its byte-order switch).
2. One read of (the description, 0x1F, 4, 1).
3. The format code is decoded by a helper expanded in place, a five-way comparison giving 11 to 15 for the
   codes 0x31545844, 0x32545844, 0x33545844, 0x34545844, 0x35545844 and 0 otherwise. A second switch (a
   jump table of five entries) turns 11 to 15 into the texture types 4 to 8; anything else returns.
4. "Set the texture type" with that type. "Begin an image" with (width, height, 2, 0, null, 0); when it
   returns false, return.
5. When bit 0x00080000 of the flags is set: "the image memory"; when it is null, return (without ending the
   image); otherwise a read of (it, the linear size, 1, 1).
6. Otherwise: the row length is (width times the bit count) shifted right by 3, unsigned. A temporary
   buffer of (pitch times height); when it is null, return. For each row (unsigned count against the
   height) a read of (the current position, the row length, 1, 1), the position moving on by the pitch.
   Then "copy raw data" with (the buffer, pitch times height), and the buffer is freed.
7. "End the image".

## 6. The image classes

### 6.1 0x0068C700: `pure3d::Image8`, copy a region (slot 14)

Arguments (source image, source x, source y, source width, source height, destination x, destination y);
the callee removes 0x1C bytes.

1. When the destination x is negative: it is added to the source x, subtracted from the width, and becomes
   0. The same for y with the height.
2. When destination x plus the width is greater than this image's width, the width becomes (this width
   minus destination x). The same for the height.
3. When the width or the height is less than 1, return.
4. When the source's pixel memory is null or this image's is null, return.
5. The destination pointer is this image's memory plus (this width times destination y) plus destination
   x.
6. When the source's "the key is on" is true: §6.3 with the source's colour key narrowed to a byte.
   Otherwise §6.2.

### 6.2 0x0068C190: copy 8-bit pixels

Register arguments: the source image in `ecx`, the first row in `eax`, the destination in `edx`. Stack
arguments (first column, width, height, destination stride), caller cleans up.

The source pointer is the image's memory plus (its width times the first row) plus the first column; the
source stride is its width. The image's "the palette" slot is called and its result is not used. Then for
each row a byte-by-byte copy of the columns; the source moves on by its stride and the destination by the
destination stride.

### 6.3 0x0068C200: copy 8-bit pixels except one value

Register arguments: the source image in `ecx`, the first row in `eax`. Stack arguments (destination, first
column, width, height, destination stride, the value to skip as a byte), caller cleans up.

As §6.2, but a byte is stored only when it differs from the value to skip.

### 6.4 Members used

See §0. The palette of the 8-bit kind is not touched by these functions.

### 6.5 0x0068C000: `pure3d::Image32`, change the size keeping the pixels (slot 9)

Arguments (new width, new height); the callee removes them.

1. The kept width is the smaller of the old and the new width: the old one is tested as less than the new
   one; when it is, the old one, otherwise the new one. The kept height likewise.
2. A new block of (new width times new height times 4) bytes from `OperatorNew`, zeroed with one
   memory-set.
3. When the old pixel memory is not null: for each kept row, a memory copy of (kept width times 4) bytes;
   the new pointer moves on by (new width times 4) and the old one by (the old width, read from the member
   each time, times 4). Then the width and height members take the new values and the old memory is freed
   with `OperatorDelete`.
4. The pixel memory member takes the new block.

### 6.6 0x0068C7C0: `pure3d::Image32`, copy a region (slot 14)

Same arguments as §6.1.

1. This image's "has alpha" byte takes the source's.
2. Clipping and the two early returns as §6.1 steps 1 to 4.
3. When the source's depth is 32: the source pointer is its memory plus ((its width times source y) plus
   source x) words; the destination pointer is this memory plus ((this width times destination y) plus
   destination x) words. When the source's key is on: §6.7 with the source's colour key. Otherwise
   `p3dBlockCopy` (0x0068C150) with a width of (width times 4), a source stride of (source width times 4)
   and a destination stride of (this width times 4).
4. Otherwise the destination pointer is formed the same way, and: when the source's key is on, §6.8;
   otherwise 0x0068C310, the plain per-pixel copy.

### 6.7 0x0068C290: `BlockCopy32Mask`

Register arguments: the height in `eax`, the source stride in words in `ecx`, the destination in `edx`.
Stack arguments (source, width, destination stride in words, the mask), caller cleans up.

For each row and each pixel: the source word with its top byte cleared is compared with the mask; when
they differ, the whole word is stored. Both pointers move on by their strides times 4 after each row.
Nothing happens when the height is not positive; a row with a width that is not positive stores nothing.

### 6.8 0x0068C390: copy through "colour at", except the key, blending by alpha

Register arguments: the first row in `eax`, the height in `edx`, the width in `ecx`. Stack arguments
(source image, destination, first column, destination stride in words, the mask), caller cleans up.

For each row from the first while less than (first plus height), and each column likewise:

1. The colour is the source's "colour at" slot with (column, row).
2. When the colour with its top byte cleared equals the mask, nothing is stored.
3. Otherwise the alpha is the top byte. When it is 255 the colour is stored. When it is 0 nothing is
   stored.
4. Otherwise the destination word is read, and for red, green and blue: ((source channel minus destination
   channel) times alpha), shifted right by 8 with sign, plus the destination channel. The new alpha is the
   sum of the two alphas, replaced by 255 when it is greater than 255. The stored word is alpha, red,
   green, blue from the top byte down.

The destination moves on by one word per column, and its row start by the stride times 4 per row.

## 7. The image converter (table 0x0076C52C)

Its source-file string in the game is at 0x0076C550. The device is the object whose pointer is at
0x0083167C; its slot +0x08 gives the last error.

### 7.1 0x006A95D0: `pure3d::ImageConverter::ImageToTexture` (slot 1)

Arguments (the image, a bool "linear"); the callee removes them.

1. A new `pure3d::Texture`: `OperatorNew_Lib` with 0x10, then `pure3d::Texture::Texture`; null when the
   allocation fails.
2. When the image is not null, its name is copied: 0x00668370 on the texture's +0x08 with the address of
   the image's +0x08.
3. The wanted type is 0; 1 when the image's depth is 8; then 11 when "linear" is true.
4. 0x0069BC70 on the texture with (width, height, depth, alpha depth, 0, the type, 0, 1).
5. When that is false, the last error is fetched. 1 is treated as success. 200: the verify call with the
   message at 0x0076A358 and line 0x3A. 201: the message at 0x0076A398 and line 0x3F. Anything else: the
   message at 0x0076A3D0 and line 0x44. In those three cases the texture is released (its slot +0x04) and
   null is returned.
6. When the texture is not null: T is its device texture (+0x0C). T's slot +0x34 with (0, 0) gives a lock
   record; this object's slot 7 is called with (the image, that record); T's slot +0x38 with 0.
7. The image is converted with the run-time checked cast to `pure3d::Image8`. When that succeeds and T's
   slot +0x10 gives 7 or 8 (the slot is called once for each test): the image's "the palette" slot, then
   T's slot +0x2C with (0x100, that palette).
8. Return the texture.

### 7.2 0x006A97D0: `pure3d::ImageConverter::ImageToVolumeTexture` (slot 2)

Arguments (an array of images, the count, the number of mip levels, the usage); the callee removes 0x10
bytes.

1. A new texture as §7.1 step 1; the name is copied from the first image when it is not null.
2. From the first image: width, height, alpha depth; when its depth is 8 the bits are 8 and the type 1,
   otherwise 32 and 0.
3. 0x0069BD00 on the texture with (width, height, the count, the bits, the alpha depth, the mip levels, the
   type, the usage).
4. Error handling as §7.1 step 5 with the lines 0x97, 0x9C and 0xA1. In the three failing cases the texture
   is released and the local pointer becomes null.
5. **Without a test for null**, the device texture is read from +0x0C of the local pointer; its slot +0x34
   with (0, 0) gives the lock record; for each image, this object's slot 6 is called with (the image, the
   record, the index); then the device texture's slot +0x38 with 0.
6. The first image is cast to `pure3d::Image8`; when that succeeds, its palette is set on the device
   texture with (0x100, the palette), with no test of the pixel format.
7. Return the texture.

### 7.3 0x006AA140: `pure3d::ImageConverter::UpdateVolumeTexture` (slot 6)

Arguments (the image, the lock record, the slice index); the callee removes them.

1. When the image's width differs from the record's, or its height differs: the verify call with the
   message at 0x0076C5E8 and line 0x103; return.
2. When the slice index is not less than the record's volume depth (signed): the verify call with the
   message at 0x0076C660 and line 0x109; return.
3. The record's pixel memory is saved and replaced by itself plus (the slice size times the index).
4. A jump on the pixel format minus 1 (a table of seven entries): formats 1 to 4, 0x006A9DC0 with (the
   image, the record); format 6, §7.4; format 7, 0x006A99E0; format 5 and anything outside 1 to 7, the
   verify call with the message at 0x0076C630 and line 0x122.
5. The saved pixel memory is put back.

### 7.4 0x006A9DF0: fill a 32-bit lock from an image

Arguments (the image, the lock record); the callee removes them; the object pointer is not used.

When the image's depth is 32: `ConvertImage32To32` (0x006A9BD0) with the image's pixel memory as its one
stack argument, the record's pixel memory in `eax` and the record in `ebx`. Otherwise 0x006A9CE0 with the
image as its one stack argument, the record's pixel memory in `eax` and the record in `esi`.

### 7.5 0x006A9E80: `pure3d::ImageConverter::UpdateImage` (slot 8)

Arguments (the lock record, the image); the callee removes them.

1. Three local shift amounts, for red, green and blue: (the first-table shift) plus twice (4 minus the
   second-table shift).
2. When the record's depth is 16: the stride is the pitch divided by 2 (signed); the source is the record's
   pixel memory read as 16-bit values and the destination the image's pixel memory.
3. When it is 32: the stride is the pitch divided by 4 (signed); the source is read as 32-bit values.
4. Any other depth: return.
5. For each row below the image's height and each column below its width, with the source pixel P and
   Mr, Mg, Mb = P masked by the red, green and blue masks: the stored word is the "or" of, in this order,
   ((Mb shifted right by the first-table blue shift) shifted left by the second-table blue shift); the
   same for green; the same for red; Mb shifted right by its local amount; Mg by its; Mr by its; and
   0xFF000000. The destination moves on one word per pixel and the source by the stride per row.

## 8. The texture builder (table 0x0076A32C)

Members: the texture +0x04; the palette +0x08; the lock record +0x0C; the row stride +0x10; the row
pointer +0x14; rows taken +0x18; the mip level +0x1C; the alpha depth +0x20; the mip count +0x24; the
texture type +0x28; the usage +0x2C; the wanted depth +0x30. Its source-file string is at 0x0076A428.

### 8.1 0x0068A700: begin an image (slot 0)

Arguments as §0; the callee removes 0x18 bytes; returns a bool.

1. When the texture member is null, a new texture is made (as §7.1 step 1) and stored, and "create"
   (0x0069BC70, eight arguments: width, height, bits, alpha depth, mip count, type, usage, a last value)
   is called according to the type member:
   - **0 or 1:** when the wanted depth is 16: (w, h, 16, alpha depth, mips, 0, usage, 1). Otherwise, when
     the wanted depth is greater than 8 or the image's bits are greater than 8: (w, h, 32, alpha depth,
     mips, 0, usage, 1). Otherwise, bits of 8: (w, h, 8, alpha depth, mips, 1, usage, 1), then the palette
     is set on the device texture with (0x100, the palette argument). Bits of 4: the same with 4 and
     (0x10, the palette). Any other bits: the verify call with the message at 0x0076A3FC and line 0x126,
     and no create.
   - **4, 5, 6, 7 or 8:** (w, h, 2, 0, mips, the type, usage, 1).
   - **13, 14, 15, 16, 17 or 28:** (w, h, the bits, 8, mips, the type, usage, the palette-size argument).
   - **18, 19, 22, 20 or 21** (tested in that order): (w, h, the bits, 8, mips, the type, usage, 1).
   - **30 or 31:** (w, h, the bits, alpha depth, mips, the type, usage, 1).
   - **29:** (w, h, 32, 29, mips, the type, usage, 1): the constant 29 stands where the alpha depth goes.
   - any other type: no create.

   2003 has only the first three groups, with other type numbers, and seven arguments to "create".
2. When the texture's device texture (+0x0C) is null: the last error is fetched and dispatched through a
   byte table: 1, nothing; 200, the message at 0x0076A358, line 0x153; 201, 0x0076A398, line 0x158; 202,
   0x0076A46C, line 0x15D; anything else, 0x0076A3D0, line 0x162. In the four failing cases the texture is
   released and the member set to null.
3. When the texture member is null, return false.
4. The lock record is the device texture's slot +0x34 with (the mip level, 0). The row pointer is the
   record's pixel memory, rows taken is 0, and the stride is the record's pitch.
5. When the row-order argument is 1: the row pointer moves on by (stride times (height minus 1)) and the
   stride is negated.
6. The palette member takes the palette argument. Return true.

### 8.2 0x0068AB10: take a 32-bit row (slot 1)

One argument, the source row; the callee removes it. Nothing when the texture member is null.

- Record depth 16: for each pixel below the record's width, the 16-bit value stored is the "or" of four
  parts made from the source word C: ((C and 0xFF) shifted right by the second-table blue shift, then left
  by the first-table blue shift); ((C and 0xFF0000) right by the second-table red shift, left by the
  first-table red shift); ((C and 0xFF000000) right by the second-table alpha shift, left by the
  first-table alpha shift); ((C and 0xFF00) right by the second-table green shift, left by the first-table
  green shift), combined in that order. This is the record's colour-packing member expanded in place.
- Record depth 32: when the record's "native format" byte is set, one memory copy of (width times 4)
  bytes; otherwise, for each pixel, `pddiLockInfo::MakeColour` on the record with the source word.
- Any other depth: nothing is written.

In every case the row pointer then moves on by the stride and rows taken goes up by 1.

### 8.3 0x0068AC40: take an 8-bit row (slot 2)

One argument, the source row of palette indices. Nothing when the texture member is null.

- Record depth 16: as §8.2's first case, with C read from the palette member at the index.
- Record depth 32: for each pixel, `pddiLockInfo::MakeColour` with the palette entry at the index.
- Record depth 8: one memory copy of the width in bytes.
- Record depth 4: a loop over the width in steps of 2; each stored byte is (the second index shifted left
  by 4) "or" (the first index's low four bits).
- Any other depth: nothing is written.

Then the row pointer and rows taken move on as in §8.2.

## 9. The fonts

`pure3d::ImageFont` members used: the font height +0x14; the base line +0x18; the glyph image +0x24; the
index of the stand-in glyph +0x28; the glyph array +0x30, in records of 12 bytes: x origin +0x00, left
bearing +0x02, right bearing +0x04, width +0x06, advance +0x08, all 16-bit. The glyph search is 0x006995F0
(one 16-bit code; it returns an index or −1). Text is 16-bit characters ending in 0; 0x0A ends a line.

### 9.1 0x006994D0: text width (slot 12)

One argument, the text; returns an unsigned count. Null text gives 0. Otherwise, starting at the first
character and while the current character is not 0: the line width of the text from there (this object's
slot 18) replaces the greatest so far when it is greater (unsigned); then the position moves on to the
next 0 or 0x0A. **The game does not step over the 0x0A**, as the 2003 image font does not either.

### 9.2 0x00699690: line width (slot 18)

One argument, the text; returns the sum of advances. 0 when the text is null or its first character is 0
or 0x0A. Otherwise, for each character up to the 0 or 0x0A: the glyph search; when its result is negative
the stand-in index is used; the glyph's advance is added.

### 9.3 0x006996F0: draw a line into an image (slot 19)

Arguments (destination image, x, y, the text, formatting bits); the callee removes 0x14 bytes.

1. Return when the text is null or starts with 0 or 0x0A.
2. When the destination's depth is 8: the count is the glyph image's "colours used"; for each index below
   it, the destination's palette entry is set from the glyph image's.
3. When bit 0 of the formatting is set: x is moved left by half the line width (slot 18; the half is a
   signed division by 2, negated afterwards). y is increased by (font height minus base line).
4. For each character up to the 0 or 0x0A: the glyph search; **when the result is 0** the stand-in index is
   used (a result of −1 is not replaced here; 2003 has the same test). Then three "copy a region" calls on
   the destination, each from the glyph image with the font height as the height and (x, y) as the place:
   from (0, 0) with the left bearing as the width; from (x origin, 0) with the glyph's width; from (0, 0)
   with the right bearing. After each, x moves on by the width just used.

### 9.4 0x0069A8C0: `pure3d::TextureFont`, line width (slot 26)

One argument, the text; returns a float on the floating-point stack. 0.0 when the text is null or starts
with 0 or 0x0A. Otherwise the sum starts at 0.0, and for each character up to the 0 or 0x0A: the glyph
search 0x00699DB0; when its result is not negative, that glyph's advance is added, otherwise the stand-in
glyph's (index at +0x30). The glyph array is at +0x38, in records of 0x30 bytes with the advance, a float,
at +0x0C.

## 10. Two loaders

Both are slot 6 of their tables. The interface is not 2003's: four arguments (a pointer that receives the
object; a pointer that receives the object's name key; the chunk file; a fourth that is not used), and the
callee removes 0x10 bytes. The chunk file's inner file object is the pointer at +0x284 of it; reads go
through that with the reader of §0. A name is read as one length byte followed by that many bytes into a
local buffer of 256 characters, and a terminating 0 is stored after them. The key is 0x006DC230 with (the
name, 0), caller cleans up. On the chunk file itself: 0x006EB110 is "sub-chunks remain", 0x006EB150 "enter
the next sub-chunk" (it returns the chunk's id) and 0x006EB300 "leave it".

### 10.1 0x0069BA80: the camera loader (table 0x0076B2D4)

1. The name is read. A new `pure3d::VectorCamera` (`OperatorNew_Lib` with 0x100, then its constructor);
   its slot +0x18 with the name.
2. Five 32-bit values are read one at a time: the version, the field of view, the aspect ratio, the near
   plane, the far plane.
3. **When the version is not greater than 2, the aspect ratio is replaced by 1.0.** (2003 tests the
   display for wide screen here instead.)
4. Three vectors are read, each with one call of (the vector, 3, 4, 1): the position, the look direction,
   the up vector.
5. The camera's slot +0x1C with (field of view, aspect ratio); slot +0x24 with the near plane; slot +0x2C
   with the far plane; 0x006756B0 with the address of the position; 0x006755D0 with the look direction;
   0x00675640 with the up vector.
6. The object pointer and the key are stored through the first two arguments.

### 10.2 0x0069B8B0: the locator loader (table 0x0076B298)

1. The name is read; then the version (not used); then the position as one read of three floats.
2. A new object of 0x28 bytes: `pure3d::Entity::Entity`, the table 0x0076B278, the three words at +0x18,
   +0x1C and +0x20 zeroed (stored in the order +0x20, +0x1C, +0x18) and +0x24 set to 1.0. This is the
   locator's constructor expanded in place. Its slot +0x18 with the name.
3. The position is copied to +0x0C, +0x10 and +0x14 (through a second local vector).
4. **New since 2003:** while sub-chunks remain, the next is entered; when its id is 0x14001, four floats
   are read with one call and copied (through a second local) to +0x18 … +0x24; the sub-chunk is left.
5. The object pointer and the key are stored through the first two arguments.

## 11. What to check first when building

- The readers of §1 to §3 and the copy helpers of §6 are file-local helpers with register arguments; a
  static helper is enough to get that shape. The handlers' slot 10 functions are ordinary members.
- "Begin an image" has six arguments everywhere. The sixth is the palette's byte size in the BMP and Targa
  colour-mapped readers and in the raw handler, and 0 in the PNG readers even when a palette is passed.
- The three "not code" addresses should be removed from the class map: each table has 17 slots.
- §7.2 really has no test for null before the lock; §9.1 really does not step over the line break.
- In §8.1 the type groups share the tail of one call: the game pushes the differing values in each group
  and jumps to common pushes of the height and the width.
