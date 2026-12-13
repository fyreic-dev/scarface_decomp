# SPEC-103: drawing layer, images and loading: the image-file handlers, the image classes, the image converter, the texture builder, the fonts, the sprite, the lights' loaders and the font loaders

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
| 0x00698CE0 | 1,772 | `pure3d::BillboardObjectLoader` | changed | §15: the billboard quad group loader's load; only the opening is 2003's |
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
| 0x00699870 | 884 | `pure3d::ImageFontLoader` | written | §14.1 |
| 0x006680D0 | 99 | `pure3d::ImageHandler` | none | copies the part of a path after its last slash or backslash; 2003 asks the file for its name instead |
| 0x0068AF80 | 553 | `pure3d::ImageHandler` | changed | the handler's load (slot 4, shared by all handlers). The three builder branches are 2003's; the stream, inventory and sprite-object handling around them are new |
| 0x0069B730 | 380 | `pure3d::LightGroupLoader` | written | §13.3 |
| 0x00688E10 | 284 | `pure3d::LightLoader` | written | §13.1; it is `pure3d::Light`'s "set the decay range", called from the loader |
| 0x0069B1A0 | 1,352 | `pure3d::LightLoader` | written | §13.2, slot 6 |
| 0x0069B8B0 | 384 | `pure3d::LocatorLoader` | written | §10.2 |
| 0x00676E70 | – | `pure3d::PNGHandler` | not code | as 0x00706D62: the word after slot 16 of table 0x0076A52C |
| 0x006A8510 | 150 | `pure3d::PNGHandler` | written | §3.4 |
| 0x006A85B0 | 408 | `pure3d::PNGHandler` | written | §3.2 |
| 0x006A8750 | 309 | `pure3d::PNGHandler` | written | §3.3 |
| 0x006A8890 | 496 | `pure3d::PNGHandler` | written | §3.1, slot 10 |
| 0x006951D0 | 139 | `pure3d::PolySkinLoader` | changed | constructor: as 0x0069C720 |
| 0x006A8AC0 | 149 | `pure3d::RawImageHandler` | written | §4, slot 10 |
| 0x0067E850 | 94 | `pure3d::ShaderLoader` | none | compares a shader's type name with "layered" and "lightmap"; neither word is in the 2003 shader loader |
| 0x00680F50 | 1,753 | `pure3d::ShadowMeshLoader` | changed | §15 |
| 0x00682A30 | 2,197 | `pure3d::ShadowSkinLoader` | changed | §15 |
| 0x0068D680 | 199 | `pure3d::Sprite` | changed | draws one quad of the sprite through a primitive stream; in 2003 this is the body of the display loop, not a function |
| 0x0068DF20 | 299 | `pure3d::Sprite` | written | §11.2 |
| 0x0068E120 | 744 | `pure3d::Sprite` | written | §11.3 |
| 0x0068E410 | 726 | `pure3d::Sprite` | written | §11.4 |
| 0x0068E7E0 | 294 | `pure3d::Sprite` | written | §11.1 |
| 0x0068DA60 | 490 | `pure3d::SpriteLoader` | written | §12.1, slot 9 |
| 0x0068DC50 | 544 | `pure3d::SpriteLoader` | written | §12.2, slot 10 |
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
| 0x0069AA20 | 1,908 | `pure3d::TextureFontLoader` | written | §14.2 |
| 0x0068F290 | 2,888 | `pure3d::prop::StatePropDataLoader` | none | the 2003 run-time libraries have no state props |

Counts: written 47; outline 0; changed 13; lead only 0; none 14; not code 3.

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

## 11. The sprite

`pure3d::Sprite` (table 0x0076A8EC) is built on `pure3d::DrawablePrimitive`. Members the functions below
touch, read from the game: the quad count +0x38; the vertex array +0x3C, four records of 0x18 bytes for each
quad (position, three floats, +0x00; colour +0x0C; two texture coordinates +0x10 and +0x14); the texture
pointer array +0x40; the shader +0x44; the colour +0x48; the height +0x4C; the width +0x50; the border
+0x54; the two native sizes +0x58 and +0x5C; the greatest section size +0x60; the least section size
+0x64; the two scales +0x68 and +0x6C; the box, low corner +0x70 and high corner +0x7C; the sphere, centre
+0x88 and radius +0x94; "one linear texture" (byte) +0x98; a byte at +0x99 that both constructors clear.
A section rectangle is six `int`s: top +0x00, left +0x04, bottom +0x08, right +0x0C, height +0x10, width
+0x14. A texture object keeps its back-end texture at +0x0C; on that, slot +0x14 gives the width and slot
+0x18 the height.

Members called and not described here: 0x0068D7A0 with (a blend flag, a shader or null), which returns
the shader to use (the game shares two default shaders through statics; the 2003 code made a new one each
time); 0x0068D640 with one colour, "set the colour of every vertex"; 0x0068D050 with (a section table or
null, the address of the column count, the address of the row count), "work out the sections"; 0x0068D260
with seven arguments, "build one section's texture"; 0x0068D900, the vertex writer of §11.2.

### 11.1 0x0068E7E0: the constructor that takes an image

Six arguments (the image, a shader or null, a border, the first native size, the second native size, an
image converter or null); the callee removes 0x18 bytes; returns `this`. No exception frame. It follows
the 2003 constructor statement for statement; what differs is named.

1. `pure3d::DrawablePrimitive::DrawablePrimitive`; the table; the byte +0x99 is cleared.
2. +0x98 takes the class's "create linear" static, the byte at 0x00859BAC.
3. The border, a member expanded in place: when +0x98 is true the border becomes 0; otherwise, when the
   border argument is not negative it is stored, and when it is negative the member is stored onto itself
   (it has not been written yet). Then +0x60 becomes (slot +0x17C of the display interface at 0x00831684,
   no arguments) minus twice the border, and +0x64 becomes 32 minus twice the border. Twice the border is
   worked out before the interface call.
4. +0x58 and +0x5C take the two native sizes. One reciprocal, 1.0 divided by the first native size as a
   float, is stored in both +0x68 and +0x6C; the second native size is not used for a scale.
5. The box: the words +0x84, +0x78, +0x74 and +0x70 are zeroed, in that order. The high corner's x (+0x7C)
   is the image's width, as a float, times the scale; its y (+0x80) is the scale times the image's height.
6. The sphere: +0x88 is the high x times 0.5 and +0x8C the high y times 0.5 (multiplications, where 2003
   divides by 2); +0x90 is 0; the radius is the square root of (x times x, plus y times y).
7. The shader (+0x44) is the result of 0x0068D7A0 with (the image's "has alpha" byte widened through the
   argument's own stack slot, the shader argument). **In 2003 the choice was written out here.**
8. +0x4C takes the image's height and +0x50 its width.
9. §11.4 with (the image, the converter). 0x0068D640 with 0xFFFFFFFF.

### 11.2 0x0068DF20: build one quad

Six arguments (the quad number, the address of a section rectangle, the texture's width, the texture's
height, a border for the horizontal direction, a border for the vertical direction); the callee removes
0x18 bytes. Two float locals; the other values are kept in the argument slots as they stop being needed.
**The 2003 member has four arguments and one border, and fills the vertices itself; the game passes two
borders and hands the vertices to 0x0068D900.**

1. The four texture coordinates. When +0x98 is true: the left one is 0.0, the right one is the
   rectangle's width as a float, the upper one is the rectangle's height as a float, the lower one 0.0.
   Otherwise, with W and H the texture's width and height as floats:
   - a horizontal nudge, 1.0 divided by (W plus W);
   - a vertical nudge, 1.0 divided by (H times 4.0, the float at 0x0074660C);
   - left: (horizontal border as a float, divided by W) plus the horizontal nudge;
   - right: ((rectangle width plus horizontal border), added as `int`s, divided by W) plus the same nudge;
   - upper: 1.0 minus (vertical border divided by H), minus the vertical nudge;
   - lower: 1.0 minus ((rectangle height plus vertical border) divided by H), minus the vertical nudge.

   W stays on the floating-point stack for both horizontal divisions; H is stored as a float and the two
   vertical divisions read it from memory.
2. Four positions, each an `int` converted to float and scaled: x0 is the rectangle's left times +0x68;
   y0 is (the height member minus the rectangle's top) times +0x6C; the quad's width is (the rectangle's
   right times +0x68) minus x0; the quad's height is ((the height member minus the rectangle's bottom)
   times +0x6C) minus y0.
3. 0x0068D900 with (the quad number, x0, y0, the quad's width, the quad's height, left, upper, right,
   lower); it removes 0x24 bytes. It writes the four vertices of that quad: colour 0xFFFFFFFF in all four;
   vertex 0 at (x0 plus width, y0 plus height) with (right, lower); vertex 1 at (x0, y0 plus height) with
   (left, lower); vertex 2 at (x0 plus width, y0) with (right, upper); vertex 3 at (x0, y0) with (left,
   upper); every z is 0. That is the 2003 vertex order.

### 11.3 0x0068E120: the constructor that takes ready textures

Nine arguments (the texture array, a width, a height, the texture count, a shader or null, a border, the
two native sizes, an image converter that is not used); the callee removes 0x24 bytes; returns `this`. The
whole frame, 0x18 bytes, is one section rectangle. It follows the 2003 constructor; the differences are
in steps 4, 7 and 8.

1. The base constructor; the table; +0x99 and +0x98 are cleared.
2. The border as in §11.1 step 3 without the "linear" case; +0x60 and +0x64 likewise; +0x58, +0x5C and
   the two scales as in §11.1 step 4.
3. The shader is 0x0068D7A0 with (1, the shader argument).
4. **New:** when the height argument is 0 it is replaced by the first texture's height, and when the width
   argument is 0 by the first texture's width. +0x4C and +0x50 take the results.
5. The box and the sphere as in §11.1 steps 5 and 6, from the width and the height. +0x40 takes the
   texture array.
6. The vertex array is `OperatorNew` of (count times 4 times 0x18) bytes, with no construction of the
   elements; +0x38 takes the count.
7. Two locals take the border, one for each direction. When the first texture's height is not less than
   the height and its width is not less than the width, the border member and both locals become 0.
   **(2003 tests for equality.)**
8. y starts at minus the vertical border; the texture index starts at 0. While y is less than (height
   minus 1) **and the index is less than the count**: x starts at minus the horizontal border; while x is
   less than (width minus 1) and the index is less than the count:
   - the texture's width and height are fetched (the width is fetched a second time for the test below,
     the height likewise);
   - the rectangle's left is x plus the horizontal border and its top is y plus the vertical border;
   - its width is the whole width when the texture's width is greater than the whole width, otherwise the
     texture's width minus twice the horizontal border; its height likewise with the vertical border;
   - its right is left plus width and its bottom top plus height;
   - §11.2 with (the index, the rectangle, the texture's width, the texture's height, the horizontal
     border, the vertical border);
   - the index goes up by 1 and x by (the texture's width minus twice the horizontal border).

   After the inner loop y goes up by (the last texture height read, minus twice the vertical border).
9. 0x0068D640 with 0xFFFFFFFF.

### 11.4 0x0068E410: split an image into sections and build their textures

Two arguments (the image, an image converter or null); the callee removes 8 bytes. No exception frame. It
is the 2003 member statement for statement.

1. The section counter is 0. +0x38 takes 0x0068D050 with (null, the address of the column count, the
   address of the row count).
2. A table of column pointers is `radMemoryAlloc` with (1, columns times 4); each column is
   `radMemoryAlloc` with (1, rows times 0x18). 0x0068D050 again with (the table, the two addresses).
3. +0x40 is `OperatorNew` of (quad count times 4) bytes and +0x3C `OperatorNew` of (quad count times 4
   times 0x18) bytes; the two size arguments are removed from the stack together.
4. When the converter argument is null it becomes the address of a function static converter at
   0x00859BC0: guard bit 0x1 of the word at 0x00859BC4, built by
   `pure3d::ImageConverter::ImageConverter`, destructor stub 0x0072E960 registered with `atexit`.
5. A working image. When +0x98 is true: a new `pure3d::Image32` (`OperatorNew_Lib` with 0x28), and its
   "the key is on" byte is copied from the image's. Otherwise by the image's depth: 8 gives a new
   `pure3d::Image8` (0x42C bytes) whose slot +0x48 is called with (the image's palette from its slot
   +0x50, 256); 32 gives a new `pure3d::Image32` with the key byte copied; any other depth leaves it null.
   The game does not test the working image for null anywhere.
6. The working image's "has alpha" byte and alpha depth are copied from the image's; its slot 0 (add a
   reference).
7. Twice the border is taken once. For each column, and in it each row, with R the section's rectangle:
   the texture's width is R's width plus twice the border when R's width is greater than +0x64, otherwise
   32; the texture's height likewise from R's height. 0x0068D260 with (the counter, R, those two sizes,
   the image, the working image, the converter); §11.2 with (the counter, R, the two sizes, the border,
   the border), the border member being read afresh for this call; the counter goes up by 1. Both loops
   count down from their totals.
8. The working image's slot +0x04 (release). Each column is freed with `FreeMemory`, then the table.

## 12. The sprite loader's two image readers

Slots 9 and 10 of table 0x0076A93C. Each takes (the chunk file, a depth that is not used) and removes 8
bytes; no exception frame; 0x18C bytes of locals holding a name buffer of 128 characters and a file-name
buffer. The loader's image factory is the pointer at +0x1C; its wanted depth is the word at +0x8C of it.
Reads and names go as in §10. Both are the 2003 members with the differences named.

### 12.1 0x0068DA60: read an image (slot 9)

1. The name is read. Then seven 32-bit values, into two locals only: the version, the width, the height
   and the depth one after another into the first (so only the depth survives), then the "has a palette"
   value and the "has alpha" value into the second. A bool is set when that last value is 1; then the
   format is read into the second local.
2. The factory's wanted depth takes the depth.
3. While sub-chunks remain, the next is entered:
   - id 0x19002: the data size is read (into the first local); the inner file is 0x006EB360 on the chunk
     file; the image is 0x0068B260 on the factory with (the inner file, the format); then 0x00438400, an
     empty function, is called on the chunk file with the inner file. **2003 also passes the name here.**
   - id 0x19003: a file name is read into the second buffer; the image is 0x0068B1B0 on the factory with
     the file name only.
   - then the sub-chunk is left.
4. When an image was made: its slot +0x18 with the name (**new: the name is set here**), and its "has
   alpha" byte takes the bool. The image, or null, is returned.

### 12.2 0x0068DC50: read a texture (slot 10)

1. The name and the same seven values are read, without the bool. The factory's wanted depth takes the depth.
2. A jump on the format (a table of five entries at 0x0068DE5C for formats 11 to 15):
   `tImageFactory::SetTextureHints` with (8, 0, T, 0), where T is 13 for format 11, 14 for 12, 16 for 14
   and 17 for 15; format 13 and every other format make no call.
3. The loop of §12.1 step 3, with the texture from 0x0068B3C0 on the factory with (the inner file, the
   data size, the format) for id 0x19002, and from 0x0068B2D0 with the file name for id 0x19003.
4. When a texture was made, its slot +0x18 with the name. It, or null, is returned.

## 13. The lights

### 13.1 0x00688E10: `pure3d::Light`, set the decay range

Filed under the light loader, but it is a member of the light: two arguments (the address of the inner
range, the address of the outer range); the callee removes 8 bytes. It is the 2003 member.

1. Each component of the outer range goes to +0x38, +0x3C, +0x40 through a maximum with 0.0, expanded in
   place: 0.0 is loaded and compared with the component; when 0.0 is less than the component, the
   component is taken, otherwise 0.0.
2. Each component of the inner range goes to +0x2C, +0x30, +0x34 through a clamp between 0.0 and the outer
   value just stored, expanded in place: when the component is not less than 0.0 and not greater than the
   outer value, the component; otherwise, when it is greater than the outer value, the outer value;
   otherwise 0.0. The last component is moved as an integer word in its "in range" and "above" cases.

### 13.2 0x0069B1A0: the light loader (slot 6 of table 0x0076B21C)

The four-argument interface of §10. 0x174 bytes of locals. It follows the 2003 loader; **the game has no
spot light case, gives the direction a starting value, and reads vectors with one call each.**

1. The name is read; its key (0x006DC230 with (the name, 0)) is stored through the second argument at
   once.
2. Seven 32-bit reads: the version, the kind, the colour, the three attenuation floats, and "enabled",
   which becomes a bool (not equal to 0). The version's local is reused for the first attenuation float.
3. Starting values: the direction (0, −1.0, 0); the position, the inner range and the outer range all
   zeros; the rotation 0.0; "casts shadows" false (it lives in the byte that held the name's length); the
   illumination kind 0; the decay kind 0.
4. While sub-chunks remain: the next is entered and its id fetched with 0x006EB350. A jump on (id minus
   0x13001), a table of eight entries at 0x0069B6C8:
   - 0x13001: the direction, one read of three floats;
   - 0x13002: the position, one read of three floats;
   - 0x13003: four floats are read one at a time and not used;
   - 0x13004: one value; "casts shadows" is whether it is 1;
   - 0x13006: one value gives the decay kind (1, 2 and 3 are kept; anything else gives 0); the inner
     range and the outer range are each one read of three floats; then, while this chunk has sub-chunks,
     each is entered, and when its id is 0x13007 one float is read into the rotation, and it is left;
   - 0x13008: one value gives the illumination kind (1 and 2 are kept; anything else gives 0);
   - 0x13005 and 0x13007 do nothing here.

   Then the sub-chunk is left.
5. By the kind:
   - **0:** a new `pure3d::AmbientLight` (`OperatorNew_Lib` with 0x54, constructor 0x00689450);
   - **1:** a new `pure3d::PointLight` (0x64 bytes, constructor 0x006894F0);
   - **2:** a new `pure3d::DirectionalLight` (0x60 bytes, constructor 0x006892A0);
   - **anything else:** null is stored through the first argument and the function returns.

   None of the three tests the allocation before using it.
6. On the new light, in this order: slot +0x18 with the name; 0x00688C20 with the colour, and then the
   colour is also stored at +0x14 directly; the position (slot +0x28 with its address for kinds 0 and 2,
   slot +0x24 with its three floats by value for kind 1); for kind 2, 0x00689310 with the direction's
   three floats by value; 0x00688C80 with "enabled"; for kind 1, 0x00689580 with the three attenuation
   floats; 0x0068A6F0 with the decay kind (a one-word setter of +0x28); §13.1 with (the address of the
   inner range, the address of the outer range); for kinds 1 and 2, the byte +0x0E takes "casts shadows";
   `pure3d::Light::SetDecayRotationY` with the rotation; 0x00517CE0 with the illumination kind (a one-word
   setter of +0x4C). Kinds 1 and 2 share the instructions from the decay kind onward.
7. The light is stored through the first argument.

### 13.3 0x0069B730: the light group loader (slot 6 of table 0x0076B23C)

The four-argument interface of §10; here the fourth argument, the inventory, is used. It follows the 2003
loader; **the group's "current count" ends as the number of lights found.**

1. A new `pure3d::LightGroup` (`OperatorNew_Lib` with 0x20, `pure3d::LightGroup::LightGroup`), or null; it
   is stored through the first argument straight away and not tested.
2. The name is read; the group's slot +0x18 with it; its key is stored through the second argument.
3. The count is read and stored at +0x0C and +0x10. 0x00468D60 on the pointer array at +0x14 with (the
   count, the address of a local word holding 0).
4. A found counter and an index, both locals, start at 0. While the index is less than +0x0C (signed): a
   name is read into the same buffer; its key is 0x006683B0 with the name; the inventory's slot +0x10 is
   called with (the address of a local caster object whose table is 0x00768FB8, the key) and the result
   stored in the array at the index; when the stored pointer, read back, is not null, the found counter
   goes up and the light's slot 0 is called.
5. +0x10 takes the found counter (0 when the count was not positive).

## 14. The font loaders

Both are slot 6 with the four-argument interface of §10. Both fetch another loader the same way: 0x006EA150
on the object whose pointer is at 0x0085CE58, with a chunk id, then the run-time checked cast from
`content::ObjectLoader`; its slot 0 is called at once and its slot +0x04 after the chunk loop.

### 14.1 0x00699870: the image font loader (table 0x0076B130)

It is the 2003 loader, with the font's constructor expanded in place.

1. The version is read and not used.
2. A new `pure3d::ImageFont` (`OperatorNew_Lib` with 0x34): `pure3d::Entity::Entity`, the table
   0x0076B0DC, +0x0C to +0x1C zeroed, +0x20 set to −1, +0x24 to +0x30 zeroed. Not tested for null later.
3. The name is read; the font's slot +0x18 with it. Four 32-bit reads into one local go to +0x0C, +0x10,
   +0x14 and +0x18.
4. The image loader is fetched with id 0x19001 (cast to `pure3d::ImageLoader`).
5. While sub-chunks remain, the next is entered:
   - id 0x19001: the image is 0x0068C4D0 on the image loader with (the chunk file, 32). When it is not
     null its slot 0 is called; when the font's image (+0x24) is not null, that one's slot +0x04; then
     +0x24 takes the new image.
   - id 0x22003: when the glyph array (+0x30) is not null it is freed with `OperatorDelete` of (the
     pointer minus 4). The count is read and stored at +0x2C. The new array is `OperatorNew` of (count
     times 12, plus 4) bytes: the count is stored in the first word and each record's six 16-bit words
     are zeroed in a loop (the glyph record has a constructor); +0x30 takes the address after the count,
     or null. Then for each glyph: five 16-bit reads, each into its own local, go to +0x00, +0x02, +0x04,
     +0x06 and +0x08 of the record; one 32-bit read goes, as its low 16 bits, to +0x0A. The array pointer
     is read again from the font before every store, and the loop's count test is unsigned.
   - then the sub-chunk is left.
6. The image loader is released. The font is stored through the first argument and the name's key
   through the second.

### 14.2 0x0069AA20: the texture font loader (table 0x0076B1E0)

The 2003 loader is the skeleton; **the test for an existing font, the two extra chunks and the stand-in
glyph search are new.** 0x260 bytes of locals with two buffers of 256 characters. Glyph records are 0x30
bytes: four floats at +0x00 (left bearing), +0x04 (right bearing), +0x08 (width) and +0x0C (advance); the
16-bit code +0x10; a 16-bit value +0x12; a word at +0x14 whose low 31 bits are the texture number; four
texture-coordinate floats +0x18 to +0x24; a pair count +0x28; a first-pair index +0x2C. Font members: the
four size floats +0x0C to +0x18; the texture count +0x28; the texture array +0x2C; the stand-in glyph's
index +0x30; the glyph count +0x34; the glyph array +0x38; a parallel array of 16-bit codes +0x3C; the
pair table +0x40.

1. The version is read and not used. The name is read.
2. **New:** the inventory (the fourth argument) is asked for a font of that name: its slot +0x10 with (the
   address of a local caster object whose table is 0x007694B8, the name's key from 0x006DC230 with (the
   name, 0)). When one is found the function returns at once and stores nothing through its arguments.
3. A new `pure3d::TextureFont` (`OperatorNew_Lib` with 0x44, `pure3d::TextureFont::TextureFont`), not
   tested for null; its slot +0x18 with the name.
4. The shader's name is read into the second buffer and looked up: the key is 0x006683B0 with the name,
   and the inventory's slot +0x10 is called with a caster whose table is 0x00737850. When nothing is
   found: a new `pure3d::Shader` (0x18 bytes, constructor 0x0067E8E0), and on its back-end shader (+0x0C)
   slot +0x18 is called four times with a four-character code and a value: (0x0054494C, 0), (0x444D4C42,
   1), (0x444D4946, 1), (0x54535441, 0).
5. The font's slot +0x64 with the shader.
6. Four 32-bit reads into one local go to +0x0C, +0x10, +0x14 and +0x18 as plain words. A fifth gives the
   texture count (+0x28). The texture array is `OperatorNew` of (count times 4) bytes, stored at +0x2C
   and cleared with a memory-set expanded in place.
7. The texture loader is fetched with id 0x19000 (cast to `pure3d::TextureLoader`).
8. While sub-chunks remain (a local byte offset into the texture array is set to 0 on entering the loop),
   the next is entered:
   - **id 0x19000:** the texture is 0x0069C2A0 on the texture loader with the chunk file. When it is not
     null its slot 0 is called; when the array's entry at the offset is not null, that one's slot +0x04;
     the offset goes up by 4; the entry takes the new texture.
   - **id 0x22001, the glyphs:** when the glyph array is not null it is deleted as an array of objects
     with destructors (the empty function 0x005E1BB0 is called for each record from the last to the first,
     then `OperatorDelete` of the pointer minus 4), and the code array is freed. The count is read
     (+0x34). The new glyph array is `OperatorNew` of (count times 0x30, plus 4) bytes with the count in
     front, its records built by the array-construction helper 0x00401A90 with (the first record, 0x30,
     the count, `pure3d::Glyph::Glyph`); +0x38 takes it or null. The code array is `OperatorNew` of (count
     times 2) bytes. Then for each glyph, ten reads, each through its own local: the texture number, which
     is put into the low 31 bits of +0x14 leaving the top bit (the game does the bit-field store twice in
     a row); four floats to +0x18, +0x1C, +0x20, +0x24; four floats to +0x00, +0x04, +0x08, +0x0C; the
     code, whose low 16 bits go to +0x10 and are then read back from the record into the code array.
   - **id 0x22006 (new):** a count is read; for each entry two 32-bit values are read, a code and a value.
     The code is looked up in the code array by a binary search expanded in place (low starts at 0 and
     high at the glyph count minus 1; the middle is the sum shifted right by one, arithmetically; the
     16-bit compare is unsigned; an equal entry ends it). When it is found, the value's low 16 bits are
     stored at +0x12 of that glyph.
   - **id 0x22007 (new):** a count N is read. A table of N records of two 16-bit words is `OperatorNew` of
     (N times 4) bytes. A "last code" local starts at −1 and a glyph index at 0. For each i below N, four
     32-bit values are read: a first code, a second code, an amount, and a fourth that is not used. When
     the second code differs from the last code: the glyph index becomes the font's glyph search
     (0x00699DB0 with the second code), the last code becomes the second code, and that glyph's +0x2C
     takes i (sign-extended from 16 bits). The table's record i takes (the first code, the amount), 16
     bits each, and the current glyph's +0x28 goes up by 1. After the loop +0x40 takes the table.
   - then the sub-chunk is left.
9. The texture loader is released.
10. **New, in place of 2003's fixed stand-in character:** 0x00677DA0 (no arguments) returns a 16-bit code,
    the word at 0x00831B10. The same binary search finds it in the code array; when it is found, +0x30
    takes its index.
11. The font is stored through the first argument and the name's key through the second.

## 15. Three loaders the 2003 source no longer explains

Compared with the 2003 loaders this time, not only by name.

- **0x00698CE0, the billboard quad group loader's load.** 2003 reads a header and a list of quad chunks
  through a second member. The game's function reads the quads in place and handles chunk ids 2003's does
  not (0x17005, 0x17007, 0x1700A to 0x1700C, 0x121204, 0x122000, 0x10003), builds rotation and translation
  matrices, tests four-character codes (0x48544F42, 0x54524556, 0x545A5248) and can make a
  `pure3d::BillboardCutOffQuadGroup`. Only the opening (name, shader lookup, four header values) is
  shared.
- **0x00680F50, the shadow mesh loader.** The header reads and the chunk loop (ids read with 0x006EB350)
  are 2003's, but the data goes into two shared, reference-counted objects (`pure3d::ShadowMeshTopology`
  and `pure3d::ShadowMeshVertices`) that 2003 lacks, and about two thirds of the function, after the
  loop, has no 2003 counterpart beyond the face-normal idea.
- **0x00682A30, the shadow skin loader.** Likewise, with `pure3d::ShadowSkinTopology`, a skeleton lookup,
  a pose and a matrix array built in the function.

## 16. What to check first when building

- The readers of §1 to §3 and the copy helpers of §6 are file-local helpers with register arguments; a
  static helper is enough to get that shape. The handlers' slot 10 functions are ordinary members.
- "Begin an image" has six arguments everywhere. The sixth is the palette's byte size in the BMP and Targa
  colour-mapped readers and in the raw handler, and 0 in the PNG readers even when a palette is passed.
- The three "not code" addresses should be removed from the class map: each table has 17 slots.
- §7.2 really has no test for null before the lock; §9.1 really does not step over the line break.
- In §8.1 the type groups share the tail of one call: the game pushes the differing values in each group
  and jumps to common pushes of the height and the width.
- §11: the sprite's two constructors use one reciprocal of the first native size for both scales, and
  the shader choice is a call. §11.2 takes two borders and leaves the vertices to 0x0068D900.
- §12 to §14: the loaders use the four-argument interface, read whole vectors with one call, and do not
  test their allocations for null. The light loader has no fourth kind.
- §14.2 returns without storing anything when a font of the same name is already in the inventory.
