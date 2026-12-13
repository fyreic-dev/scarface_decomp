# SPEC-106: sound, front end, content loading and movie code against the 2003 sister game: triage of 100 open functions, nine described

Written by a reading session (examiner), separate from the writing session.
**Outside material read:** the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's
computer (marked `hnr-src-2003`): its sound, music, front-end, content-loading and movie libraries, and two
files of its drawing library's loader. No name from that tree appears below; names are Scarface's own run-time
type names, names the repository already has, or addresses.
**Checked against:** the PC 1.00.2 game's own code. Every step below was read again in the game at the
address given and says what the game does. **Scratch compiles:** none. Nothing here is confirmed by a match.
**For the implementer:** build from this page, the repository and your own copy of the game. Do not open the
2003 tree.

SPEC-014 measured these four layers as "different code or noise" against 2003. Reading the source function
by function agrees with that: of the 100 open functions on this list, **nine** are explained by the 2003
source (seven fully, one in part, one in shape only), 30 have a 2003 relative that does the same job with
clearly different code, and 61 have no relative at all. The nine are described in §1 to §6.

## 0. Triage of every function on the list

Verdicts: **explained** — the 2003 source, read against the game's instructions, accounts for what the game
does, with the differences stated in the section; **changed** — a 2003 relative exists but the game's code is
clearly different, so the 2003 source is no guide to the bytes; **no counterpart** — nothing in the 2003
libraries has this role.

| Address | Size | Filed under | Verdict | Section | Note |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x006F6C00 | 403 | `audio::ChannelSendVolumeFadeBehaviour` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F89F0 | 771 | `audio::ChannelVolumeFadeBehaviour` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EDE10 | 91 | `audio::Clip` | changed |  | the 2003 clip is a callback-driven state machine; the game loads by blocking loops and reports failure through a text callback |
| 0x006F2F30 | 451 | `audio::Clip` | changed |  | the 2003 clip is a callback-driven state machine; the game loads by blocking loops and reports failure through a text callback |
| 0x006F3100 | 143 | `audio::Clip` | changed |  | the 2003 clip is a callback-driven state machine; the game loads by blocking loops and reports failure through a text callback |
| 0x006F5260 | 298 | `audio::HalRadicalAdpcmDecodeStream` | explained | §6 | decodes whole ADPCM frames (already named `DecodeFrames` in the repository) |
| 0x006F5390 | 212 | `audio::HalRadicalAdpcmDecodeStream` | changed |  | same idea (a state switch around the decode) but polled, with the format packed into one word and no callback object |
| 0x006F3460 | 67 | `audio::HalRsdFileStream` | changed |  | the 2003 file data source is driven by file-completion callbacks; the game's is a polled state word with a pooled 0x1A4-byte header buffer |
| 0x006F36E0 | 255 | `audio::HalRsdFileStream` | changed |  | the 2003 file data source is driven by file-completion callbacks; the game's is a polled state word with a pooled 0x1A4-byte header buffer |
| 0x006F3820 | 155 | `audio::HalRsdFileStream` | changed |  | the 2003 file data source is driven by file-completion callbacks; the game's is a polled state word with a pooled 0x1A4-byte header buffer |
| 0x006ECA30 | 88 | `audio::LayerTemplate` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F0430 | 99 | `audio::LayerTemplate` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F6210 | 158 | `audio::Mix` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F6580 | 288 | `audio::Mix` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F6130 | 66 | `audio::MixStrip` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F62E0 | 163 | `audio::MixStrip` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F6390 | 160 | `audio::MixStrip` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EE680 | 99 | `audio::MixerMix` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EE6F0 | 150 | `audio::MixerMix` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EE790 | 99 | `audio::MixerMix` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F4DE0 | 117 | `audio::OggVorbisStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F5030 | 414 | `audio::OggVorbisStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EC540 | 175 | `audio::OmHalStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F6F00 | 214 | `audio::SeqActionChannelSendVolumes` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F72D0 | 43 | `audio::SeqActionChannelSends` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F8EE0 | 180 | `audio::SeqActionChannelVolumes` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FB9E0 | 380 | `audio::SeqActionClip` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FBB60 | 119 | `audio::SeqActionClip` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FBD60 | 472 | `audio::SeqActionClip` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FAFE0 | 86 | `audio::SeqActionCrossFade` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FB3B0 | 181 | `audio::SeqActionCrossFade` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FB4D0 | 288 | `audio::SeqActionCrossFade` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FB5F0 | 411 | `audio::SeqActionCrossFade` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FDEC0 | 146 | `audio::SeqActionCrossFade` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F86E0 | 187 | `audio::SeqActionPlayTrack` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FA6C0 | 113 | `audio::SeqActionSilence` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F83A0 | 335 | `audio::SeqActionStopTrack` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F2380 | 34 | `audio::SeqActionStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F23B0 | 51 | `audio::SeqActionStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F9E90 | 119 | `audio::SeqActionStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FA030 | 824 | `audio::SeqActionStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FA400 | 580 | `audio::SeqActionStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x00700C30 | 103 | `audio::SeqActionStream` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F79A0 | 232 | `audio::SeqActionWait` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F7C40 | 93 | `audio::SeqActionWaitBeat` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EBA60 | 94 | `audio::SeqCommandCondition` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F7710 | 213 | `audio::SeqCommandCondition` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FAE40 | 290 | `audio::SeqCommandLogicOr` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F6E60 | 93 | `audio::SeqEventChannelSendVolumes` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EC1E0 | 78 | `audio::SeqEventChannelSends` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EC230 | 76 | `audio::SeqEventChannelSends` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F88D0 | 93 | `audio::SeqEventChannelVolumes` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FBCA0 | 104 | `audio::SeqEventClip` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F59E0 | 119 | `audio::SeqEventContainer` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F5AC0 | 173 | `audio::SeqEventContainer` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F5C50 | 61 | `audio::SeqEventLogicOr` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FA950 | 153 | `audio::SeqEventLogicRepeat` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F6A80 | 130 | `audio::SeqEventNestTrack` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006FAC10 | 63 | `audio::SeqEventType<audio::SeqEventLogicRepeat>` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F5BB0 | 88 | `audio::SeqEventTypeBase` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006F7D20 | 86 | `audio::SeqEventWaitBeat` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006ED5C0 | 102 | `audio::Sequence` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006ED700 | 273 | `audio::Sequence` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006ED9A0 | 143 | `audio::Sequence` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006EDA30 | 110 | `audio::Sequence` | no counterpart |  | the 2003 sound and music libraries have no class of this role |
| 0x006E9340 | 96 | `content::LoadInventory` | explained | §3.2 | the hash iterator's "next" step (filed under the inventory by its one caller) |
| 0x006E9970 | 152 | `content::LoadInventory` | explained | §3.1 | constructor |
| 0x006EB510 | 110 | `content::LoadRequest` | changed |  | takes an options record and copies 0x114 bytes of it into the object; the 2003 constructor takes nothing |
| 0x006EAA70 | 108 | `content::LoadStream` | changed |  | takes an already-made file object and two mode values; the 2003 stream constructors take a file name or a buffer |
| 0x006EADF0 | 116 | `content::LoadStream` | changed |  | opens by name after skipping leading slashes and then tests the file; in 2003 the open is inside a constructor |
| 0x00467AA0 | 177 | `content::P3DFileHandler` | no counterpart |  | set-up code in the game: registers the "p3d" file handler and a sprite loader for chunk 0x19005 |
| 0x006E9B40 | 809 | `content::P3DFileHandler` | changed |  | same skeleton (stream, temporary store, loop over chunks, loader looked up by chunk id) with an observer, a cancel test and a loader cast that 2003 lacks |
| 0x007025A0 | 218 | `movie::BinkCallback` | explained | §1 | read-completion callback of the movie file reader |
| 0x00700FD0 | 135 | `movie::PlayerBink` | changed |  | a thin wrapper that builds a track record and calls slot 6; in 2003 one member does the whole load |
| 0x007017B0 | 802 | `movie::RenderStrategyBink` | explained | §2.3 | draws the tiles; the 2003 Windows branch with small changes |
| 0x00701AF0 | 154 | `movie::RenderStrategyBink` | explained | §2.1 | constructor |
| 0x00701BC0 | 746 | `movie::RenderStrategyBink` | explained in part | §2.2 | the tile set-up follows 2003; the two scale factors and the fit mode are new |
| 0x00678E60 | 61 | `pure3d::frontend::App` | explained in shape | §5 | deletes the one instance; the destructor body differs |
| 0x00673570 | 73 | `pure3d::frontend::Drawable` | changed |  | packed colour, alpha and flag bits; the 2003 constructor sets a colour, a float alpha and two float positions |
| 0x00674680 | 309 | `pure3d::frontend::Polygon` | changed |  | integer coordinates, a shared batch stream and a draw-order registration that the 2003 polygon does not have |
| 0x00674860 | 312 | `pure3d::frontend::Polygon` | changed |  | integer coordinates, a shared batch stream and a draw-order registration that the 2003 polygon does not have |
| 0x00674AA0 | 261 | `pure3d::frontend::Polygon` | changed |  | integer coordinates, a shared batch stream and a draw-order registration that the 2003 polygon does not have |
| 0x00674BB0 | 356 | `pure3d::frontend::Polygon` | changed |  | integer coordinates, a shared batch stream and a draw-order registration that the 2003 polygon does not have |
| 0x006770C0 | 348 | `pure3d::frontend::ProjectLoader` | changed |  | reads a binary stream through the content loader; the 2003 project loader parses project, screen and page files in stages |
| 0x00677800 | 327 | `pure3d::frontend::ProjectLoader` | changed |  | reads a binary stream through the content loader; the 2003 project loader parses project, screen and page files in stages |
| 0x00677950 | 764 | `pure3d::frontend::ProjectLoader` | changed |  | reads a binary stream through the content loader; the 2003 project loader parses project, screen and page files in stages |
| 0x00675010 | 176 | `pure3d::frontend::Pure3dObject` | changed |  | draw-order registration; no such step in 2003 |
| 0x00679DF0 | 149 | `pure3d::frontend::Pure3dObject` | changed |  | draw-order registration; no such step in 2003 |
| 0x006A3670 | 540 | `pure3d::frontend::RoundedRectangle` | no counterpart |  | the 2003 front end has no such element |
| 0x006A3890 | 1450 | `pure3d::frontend::RoundedRectangle` | no counterpart |  | the 2003 front end has no such element |
| 0x006A3F00 | 311 | `pure3d::frontend::RoundedRectangle` | no counterpart |  | the 2003 front end has no such element |
| 0x006A31A0 | 337 | `pure3d::frontend::Screen` | explained | §4 | draws the screen's children |
| 0x00675720 | 102 | `pure3d::frontend::Sprite` | changed |  | same reasons as the polygon; the 2003 sprite draws its own image directly |
| 0x00675CE0 | 188 | `pure3d::frontend::Sprite` | changed |  | same reasons as the polygon; the 2003 sprite draws its own image directly |
| 0x00675DA0 | 974 | `pure3d::frontend::Sprite` | changed |  | same reasons as the polygon; the 2003 sprite draws its own image directly |
| 0x0067A2B0 | 196 | `pure3d::frontend::Sprite` | changed |  | same reasons as the polygon; the 2003 sprite draws its own image directly |
| 0x00673D60 | 310 | `pure3d::frontend::Text` | changed |  | same reasons as the polygon; text layout is done differently |
| 0x00673F90 | 533 | `pure3d::frontend::Text` | changed |  | same reasons as the polygon; text layout is done differently |
| 0x00674200 | 338 | `pure3d::frontend::Text` | changed |  | same reasons as the polygon; text layout is done differently |
| 0x0067A380 | 417 | `pure3d::frontend::Text` | changed |  | same reasons as the polygon; text layout is done differently |

What stands behind the two large groups:

- **Sound (65 functions).** The 2003 sound library is a clip player, a stream player, data sources and a
  hardware layer; its music library is plain records driven by free functions. Neither has an event, action
  and command tree, a mixer with strips, layer templates, a compressed-stream class of the kind used here, or
  fade behaviours. So the 57 functions of those classes have no relative. Only the ADPCM frame decoder (§6)
  is the same code.
- **Front end (23 functions).** The 2003 front end keeps float positions, lets each element draw itself, and
  loads a project through staged file parsing. The game's keeps packed integer state, registers elements in
  a draw order held by the application object, draws through a shared batch stream, and reads one binary
  stream. Only the screen's draw (§4) and the deletion of the application object (§5) keep the 2003 shape.

---------------------------------------------------------------------------------------------------

## 1. 0x007025A0: the movie file reader's read-completion callback

Slot 4 of `movie::BinkCallback`'s table 0x007743DC (the table of its file-completion part, which sits at +8 of
the object). One argument, a pointer to Bink's I/O record; the callee removes it; the object pointer is not
used. No exception frame, no locals; two registers are saved.

Offsets in the record, as the game uses them. Bink's own fields: +0x20 read error, +0x24 a read is in
flight, +0x28 bytes read, +0x2C working, +0x30 total time, +0x38 idle time, +0x3C thread time, +0x44 the
highest buffer use, +0x4C the current buffer use. The reader's own fields: +0x54 the file object, +0x5C the
file position, +0x64 the position after the read, +0x68 the size asked for by the read, +0x6C the buffer
start, +0x70 the buffer end, +0x78 the back of the used part, +0x7C the empty space, +0x80 a "working"
counter, +0x84 a timer value, +0x88 a "stop reading" byte.

1. The bytes read are +0x64 minus +0x5C.
2. When that is not 0x4000: the file object's virtual slot +0x44 (no arguments) gives its best read size;
   `radMemoryRoundUp` is called with (+0x68, that size). When the bytes read differ from the result too,
   +0x24 is set to 0 and +0x20 to 1, and the function returns.
3. +0x28 goes up by the bytes read. +0x5C takes +0x64. +0x78 goes up by the bytes read, and when it is then
   not below +0x70 (unsigned) it is set to +0x6C. +0x7C goes down by the bytes read. +0x4C goes up by the
   bytes read, and when it is then greater than +0x44 (unsigned), +0x44 takes +0x4C (read again from the
   record). In the game's order the add to +0x78 comes between the read of +0x64 and its store to +0x5C.
4. The timer function behind the import at 0x0072F2F4 (called through the thunk 0x0070271E) is read; +0x84
   becomes that minus the old +0x84; +0x30 goes up by the new +0x84.
5. When +0x80 is not 0 or +0x2C is not 0, +0x3C goes up by +0x84; otherwise +0x38 goes up by +0x84.
6. +0x24 is set to 0 and 0x00702090 is called to start the next read. That helper is a file-local function
   that takes the record in a register (`esi`), not on the stack. The game has two copies of this tail, one
   per branch of step 5.

Against 2003: the same statements in the same order. The record has four more bytes before the reader's
fields than the 2003 layout would give, so take the offsets from this page.

## 2. `movie::RenderStrategyBink`

Tables 0x00774370 (primary, ten slots) and 0x00774368 (the reference-count part at +4). Members as the game
uses them:

| Offset | Type | Purpose | Start |
| :--- | :--- | :--- | :--- |
| +0x08 | word | copied from the global at 0x007F5A70 | |
| +0x0C | `int` | reference count | 0 |
| +0x10 | `pure3d::Shader` pointer | the shader the tiles are drawn with | a new one |
| +0x14, +0x18 | `int` | where the picture starts on the display, x and y | 0 |
| +0x1C, +0x20 | unsigned | the movie's width and height | 0 |
| +0x24, +0x28 | float | horizontal and vertical scale | 1.0 |
| +0x2C | unsigned | number of tiles | 0 |
| +0x30 | unsigned | the tile being filled | 0 |
| +0x34 | 15 × 0x14 | tiles: +0x00 a `pure3d::Texture` pointer, +0x04 and +0x08 the tile's place in the movie (x, y), +0x0C and +0x10 its width and height | zero |
| +0x160 | bool | a tile is locked | false |

The 2003 class has one scale, at most nine tiles, and a fixed depth of 5.0 for the picture.

### 2.1 0x00701AF0: the constructor

No arguments; returns `this`. No exception frame.

1. Base parts: the table 0x0077433C at +0x00; the table 0x0073607C at +0x04; +0x08 takes the word at
   0x007F5A70; the table 0x00736084 at +0x04; +0x0C is 0.
2. +0x24 and +0x28 are set to 1.0. Then the class's own tables: 0x00774370 at +0x00 and 0x00774368 at +0x04.
3. +0x10, +0x14, +0x18, +0x1C, +0x20, +0x2C and +0x30 are zeroed, then the byte +0x160. The 0x4B words from
   +0x34 are zeroed with one block fill (the tiles).
4. A shader is made: `OperatorNew_Lib` with 0x18; when it gives memory, the `pure3d::Shader` constructor
   0x0067E8E0 (no arguments); otherwise null. The result is stored at +0x10 and its virtual slot 0 (add a
   reference) is called; the game keeps that call on the null path too.

### 2.2 0x00701BC0: set the movie's size (slot 7)

Four arguments: width, height (both unsigned), a fit mode (`int`), and a float that scales the movie's
shape; the callee removes 0x10 bytes. No result. No exception frame.

The display object is the one whose pointer is at 0x00831680: its slot +0x38 gives the display's width,
+0x34 its height, +0x64 a float, the display's shape (width over height).

**The scale (new since 2003).**

1. The display's width, height and shape are fetched, in that order.
2. The width and the height are converted to float as unsigned values. The **movie shape** is width divided
   by height, times the fourth argument.
3. A factor by the fit mode: for mode 0, the movie shape divided by the display shape, capped at 1.0 (1.0 is
   tested as less than the quotient; when it is, 1.0 is taken, otherwise the quotient); for mode 2, the same
   quotient without the cap; for any other mode, 1.0.
4. +0x24 is (the display's width, as unsigned, divided by the movie's width) times the factor.
5. +0x28 is (the display's height, as unsigned, times the display shape) divided by (the movie's height
   times the movie shape), times the factor.
6. When both scales are within 0.001 of 1.0, both are set to exactly 1.0. Each test takes the absolute
   value of (the scale minus 1.0) by clearing the sign bit of a stored copy and passes when that is not above 0.001.
   The horizontal scale is tested first, from the value still on the floating-point stack; the vertical one
   is tested only when the first passed, from a copy kept in a local. The mask 0x7FFFFFFF is held in a
   register for both.
7. +0x14 is the truncation of ((the display's width, fetched again and converted as signed) minus (the
   movie's width times +0x24)) times 0.5. +0x18 is the same with the display's height, the movie's height
   and +0x28.

**The tiles (the 2003 Windows branch).**

8. When the width equals +0x1C and the height equals +0x20, return.
9. The number of columns is (width + 255) shifted right by 8, and the number of rows the same from the
   height. +0x1C and +0x20 take the new size; +0x2C takes rows times columns.
10. For each row (y going 0, 0x100, …) and, inside it, each column (x going 0, 0x100, …), walking the tiles
    in order:
    - when the tile's texture is not null, it is released (slot +0x04) and the pointer set to null;
    - a new texture: `OperatorNew_Lib` with 0x10 and `pure3d::Texture::Texture`, or null when there is no
      memory; stored in the tile; its slot 0 (add a reference) is called, on the null path as well;
    - 0x0069BC70 on the texture with (0x100, 0x100, 0x20, 0, 0, 0, 0, 1);
    - the tile's place is (x, y);
    - the tile's width is 0x100, unless x + 0x100 is greater than the movie's width (unsigned), when it is
      the movie's width masked with 0xFF; its height likewise from y and the movie's height. The movie's
      width and height are read back from +0x1C and +0x20 for these tests.

    Nothing is done when the number of rows is 0, and a row with no columns is skipped; both loops count
    down a copy of their count.

Against 2003: there the counts are the size divided by the tile size, plus one, and the remainders are taken
with a modulo; the create call is written with fewer values.

### 2.3 0x007017B0: draw (slot 9)

No arguments; returns true. No exception frame. 0x34 bytes of locals.

The drawing interface is the object whose pointer is at 0x00831684. Its slots, as used here: +0x188 and
+0x18C save and restore state (one mask argument); +0x5C pushes an identity matrix (a matrix kind); +0x48
pops it; +0x68 sets the projection mode; +0xF8 sets the cull mode; +0x7C reads the camera into four floats;
+0x80 starts a batch of primitives and returns a stream; +0x84 ends it. On the stream: slot +0x10 sets a
colour (a packed colour and 0), slot +0x14 a texture coordinate (u, v, 0), slot 0 a position (x, y, z).

1. State is saved with −1. An identity matrix is pushed for kind 0. The projection mode is set to 2 and
   the cull mode to 0. The camera is read into four locals; only the first, the near distance, is used.
2. On the shader's inner object (the pointer at +0x0C of the shader), slot +0x18 (set an integer by a
   four-character code) is called three times: ('BLMD', the word 0x444D4C42, with 0); ('UVMD', 0x444D5655, with 1); and 'FIMD' (0x444D4946) with 0 when +0x24 and
   +0x28 both hold exactly 1.0 (compared as bit patterns), else with 1.
3. For each tile below +0x2C:
   - the texture's inner object (its +0x0C) gives the texture's width (slot +0x14) and height (slot +0x18);
   - **u2** is the tile's width (as unsigned) divided by the texture's width; **v2** is 1.0 minus (the
     tile's height, as unsigned, divided by the texture's height);
   - **x** is the tile's x times +0x24, plus +0x14; **y** is the tile's y times +0x28, plus +0x18; **z** is
     the near distance plus 0.01;
   - **x2** is the tile's width times +0x24, plus x; **y2** is the tile's height times +0x28, plus y;
     the tile's x and y are converted as signed values and +0x14 and +0x18 are added as integers; the
     tile's width is converted to float twice (for u2 and again for x2), but the height only once: the
     float made for v2 stays on the floating-point stack and is the one multiplied for y2;
   - the shader's word at +0x10 takes the tile's texture, and the inner object's slot +0x14 is called with
     ('TEX', the word 0x00584554, and the texture's inner object or null when the texture is null);
   - a batch is started with (the shader's inner object, 0, 0x2021, 6, 0);
   - six corners are sent, each as colour 0xFFFFFFFF, then texture coordinate, then position:
     (0, v2) at (x, y2); (u2, v2) at (x2, y2); (u2, 1.0) at (x2, y); (0, v2) at (x, y2); (u2, 1.0) at
     (x2, y); (0, 1.0) at (x, y); every position with z;
   - the batch is ended.
4. The matrix is popped (kind 0) and state restored with −1.

Against 2003: the same order of work as the Windows branch there. New in the game: the two scales, the
depth taken from the camera, the 'UVMD' setting, and the filter setting being written in both cases (2003
only sets it when the scale is not 1).

## 3. `content::LoadInventory` and its hash table

The table object (0x18 bytes, no virtual table) as the game uses it: +0x00 the array of object pointers,
+0x04 the array of keys, +0x08 a word whose address marks a deleted entry, +0x0C the table size (16 bits, a
power of two), +0x10 the number of deleted entries (16 bits), +0x12 the most deleted entries allowed (16
bits), +0x16 a flag byte whose bit 0x01 is "repack by itself". In 2003 these counts are full words and the
table is reference-counted; here it is neither.

### 3.1 0x006E9970: the inventory's constructor

One argument, a starting size; the callee removes it; returns `this`. No exception frame.

1. Bits 0x01 and 0x02 of the byte +0x12 are set with one "or" (repack by itself; test for collisions). +0x04
   (the reference count) is 0. The table 0x007723EC is stored. +0x0C is 0 and the 16-bit word +0x10 is 0.
2. A table object is allocated with `OperatorNew` (0x18 bytes). When that gives memory:
   - the size is rounded up to a power of two: when the argument is not 0 and has a single bit set (the
     argument "and" itself minus one is 0), it is used as it is; otherwise it is 1 shifted left by (the
     result of 0x00662D80 on the argument, plus 1). 0x00662D80 gives the index of the highest set bit;
   - the table's constructor 0x006E9550 is called with (that size, 90, 100).

   Otherwise the pointer is null.
3. The pointer is stored at +0x08.
4. The table's "repack by itself" bit is made equal to this object's bit 0x01 (the game does it with an
   exclusive-or, a mask of 1 and a second exclusive-or, the shape of a one-bit field assignment). Then, when
   the table's bit is set and its +0x10 is greater than its +0x12 (unsigned 16-bit), 0x006E9660 (repack) is
   called on the table. This is a small member of the table expanded in place. The game does not test the
   pointer for null before it.

Against 2003: the same three statements (two flags, make the table from the rounded size, pass the repack
setting on). The 2003 power-of-two helper loops; the game's uses the bit-index function. 2003 passes no
density or limit (its defaults are 80 and 100) and adds a reference to the table.

### 3.2 0x006E9340: the hash iterator's "next"

Filed under the inventory because its one caller (at 0x006E989F) is the inventory's. It is a member of the
table's iterator: +0x00 the table, +0x04 the key looked for, +0x08 the current position, +0x0C the step. No
arguments; returns an object pointer or null. No locals.

1. A probe count starts at 0. The position goes up by the step.
2. Loop: the position is masked with (the table size minus 1) and stored. The entry at the position is read.
   - When the entry is not null and its key differs from the key looked for: probe again (step 3).
   - Otherwise, when the entry's address value equals the address of the table's deleted-entry marker
     (table + 8): probe again.
   - Otherwise return the entry (read again from the array); this includes returning null for an empty
     entry.
3. Probe again: the probe count goes up by 1; when it is then greater than (the table size minus 1,
   unsigned), return null; otherwise the position becomes the masked position plus the step (stored without
   masking) and the loop goes round.

Against 2003: statement for statement the same; only the size being 16 bits is new.

## 4. 0x006A31A0: `pure3d::frontend::Screen`, draw (slot 11 of table 0x0076BC5C)

No arguments, no result. No exception frame. One 4-byte local.

The drawing interface is the object at 0x00831684 (slots as in §2.3, plus +0x118 and +0x110, each taking one
value, and +0x78, set the camera). The matrix stack is the object the pointer at 0x00831688 points to: its
first word is an object whose slot +0x44 pushes, +0x3C loads the identity and +0x48 pops (each with one
argument, 0); 0x00683E00 on the stack object translates by three floats.

1. When this object's own slot +0x38 (no arguments) returns false, return. (Not in 2003.)
2. State is saved with 1 and then with 2. Slot +0x118 with 0. Slot +0x110 with 1 (not in 2003).
3. A float **shape** comes from 0x00678CD0 called on the application object (0x00678E30 returns it). In
   2003 the same value is worked out here as screen width over screen height.
4. The camera is set with (0.1, 10.0, 1.5707964, the shape). The projection mode is set to 0 and the cull
   mode to 0.
5. The matrix stack is pushed and loaded with the identity, then translated by (−0.5, −0.5 divided by the
   shape, 0.5).
6. For each child (an array of pointers from +0x14 to +0x18): when the child's slot +0x24 returns false and
   the child's byte +0x13 is not 0, the child's slot +0x2C is called. The count is taken afresh from the two
   pointers on every pass.
7. The matrix stack is popped. State is restored with 1 and then with 2.

Against 2003: the same frame around the children. 2003 has an optional scale before the translation, an
update call, and leaves the loop to the base class.

## 5. 0x00678E60: delete the front end's application object

A plain function, no arguments. When the pointer at 0x00831B1C is not null: the destructor of
`pure3d::frontend::App`, expanded in place — the table 0x00769850 is stored, 0x006DC120 is called with the
object (caller cleans up), and the five words +0x14 to +0x24 are zeroed — then `OperatorDelete` on the
object, and the pointer is set to null. The two calls' arguments are removed from the stack together.

Against 2003: the "delete the instance, clear the pointer" function is the same; the destructor's body is
different, so only the outer shape carries over.

## 6. 0x006F5260: `DecodeFrames`

A plain function (caller cleans up) with four arguments: the output buffer (16-bit samples), the ADPCM
data, the number of ADPCM frames, and the number of channels. No result. 0x48 bytes of locals: an array of
16 channel states of two 16-bit values each (an index and a previous sample), the frame size, and the end
of the current frame.

1. The frame size is the number of channels times 20. The end of the data is the data pointer plus the
   frame size times the number of frames; the game keeps it in the third argument's stack slot. When the
   data pointer is not below it, return.
2. For each frame: the frame's end is the data pointer plus the frame size.
   - For each channel in turn, the channel's index and then its previous sample are read as 16-bit values
     from the data, which moves on by 4 bytes a channel.
   - While the data pointer is below the frame's end: for each channel, one byte is read. The **first
     nibble** is its low four bits; the **second** is the byte shifted right by 4 (arithmetically, as a
     signed byte) and masked to four bits. Two `int` locals take the channel's index and previous sample,
     sign-extended; they live in the first two arguments' stack slots. `inlRadicalAdpcmDecode` (0x006F51D0,
     a real call here, not expanded) is called with (the first nibble, the address of the index, the
     address of the previous sample) and its result is stored as a 16-bit sample at the output pointer; it
     is called again with the second nibble and the result is stored one row further on (the output
     pointer plus twice the number of channels, in bytes). The two locals are stored back into the
     channel's state as 16-bit values, and the output pointer moves on by one sample. The arguments of both
     calls are removed from the stack together.
   - After the channels, the output pointer moves on by twice the number of channels again, in bytes
     (skipping the row the second nibbles filled).

Against 2003: the same function. Its byte totals that nothing reads leave no instructions.

## 7. What to check first when building

- §1: the next-read helper is file-local and takes its argument in a register.
- §2.2 and §2.3 are float code; the 2003 libraries were built for SSE and Scarface's were not (SPEC-013 §5),
  so only the order of operations given here, not the 2003 build, says anything about the instructions.
- §3.2 and §6 are the two on this list closest to their 2003 form.
