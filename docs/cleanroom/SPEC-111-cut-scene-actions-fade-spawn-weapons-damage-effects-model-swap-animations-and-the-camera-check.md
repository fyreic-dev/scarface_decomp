# SPEC-111: cut-scene actions (fade, state-prop spawn, weapon attach and fire, object position, sequence cue, character damage and effects, model swap, face and renderable animation) and the camera-check condition, 17 functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the cut-scene action source and the
cut-scene condition source of the fight tree). Every step was then read again in the PC 1.00.2 game at the
addresses given and says what the game does. No code was compiled for this page; nothing here is confirmed by
a match.

Earlier pages on the same family: [SPEC-038](SPEC-038-cut-scene-actions-fire-and-animation-pulse.md) (four
one-shot actions and the shared facts), [SPEC-052](SPEC-052-cut-scene-animation-actions-tracks-cameras-and-anim-behaviours.md)
(the character animation action; 0x00463440 and 0x0043E0B0), [SPEC-032](SPEC-032-active-vehicle-boat-and-cut-scene-vehicle-action.md).

## Every function on the list

| Address | Size | Real owner | What | § |
| :--- | ---: | :--- | :--- | :--- |
| 0x0058EBD0 | 345 | `NISFadeAction` | the shared update | 1 |
| 0x0058EF70 | 354 | `NISStatePropSpawnAction` | the shared update | 2 |
| 0x0058F470 | 253 | `NISWeaponAttachAction` | the shared update | 3 |
| 0x0058F630 | 265 | `NISWeaponFireAction` | slot 12, the simulation update | 4 |
| 0x0058FAF0 | 248 | `NISObjectPositionAction` | slot 7, the begin update | 5 |
| 0x0058FEC0 | 249 | `NISSequenceCueAction` | slot 7, the begin update | 6 |
| 0x005903F0 | 548 | `NISCharacterDamageAction` | the shared update | 7 |
| 0x005906A0 | 1,340 | `NISCharacterEffectAction` | the shared update | 8 |
| 0x00591E50 | 561 | `NISSwapModelAction` | slot 7, the begin update | 9 |
| 0x00592210 | 373 | **not** `NISExpAnimationAction`: a member of the cut-scene player's stream object (the object at +0xAC of the player) | find an expression mixer by key | 10 |
| 0x00592390 | 373 | the same stream object | find a poly skin by key | 10 |
| 0x005930E0 | 295 | `NISExpAnimationAction` | slot 7, the begin update | 11 |
| 0x00592510 | 255 | `NISRenderableAnimationAction` | set the next animation | 12 |
| 0x00592B80 | 252 | `NISRenderableAnimationAction` | slot 7, the begin update | 13 |
| 0x00592C80 | 199 | `NISRenderableAnimationAction` | slot 12, the simulation update | 14 |
| 0x00593830 | 575 | **not** `CheckCameraCondition`: a plain function of the condition's source file | the bounding box of a camera animation | 15 |
| 0x00593A70 | 533 | `CheckCameraCondition` | slot 15, the match test | 16 |

The two functions of §10 are instantiations of a member template that the material only calls; its body is in
an engine header the copy does not have. They are described from the game alone.

## 0. The shape all these actions share

- **The action object.** +0x00 its table; +0x08 a pointer to its **track** (the record of authored values;
  reference counted). Members of each action start at +0x0C and are given per section. Each track's own
  values start at +0x14.
- **The two update slots.** Slot 7 is the begin update and slot 12 the simulation update; both take one
  float (the elapsed seconds, unused here), are removed by the callee (`ret 4`) and return a `bool`: true
  means "call me again", false means "done". Where the table says "the shared update", the class's slots 7
  and 12 are one and the same small function — a call of the shared update followed by `ret 4` (for
  example 0x00590670 for the fade, 0x00591CA0 for the damage) — so the source has two one-line members
  that the linker folded. The shared update takes no arguments and returns the `bool`.
- **The cut-scene player** is the object whose pointer is at 0x0080ECF4. **"Now"** is 0x00440FA0 called on
  its +0xA8; it returns a float, in milliseconds. Members of the player used below: 0x0043E020 returns the
  address of its transform matrix; 0x0043E8D0 is "has been cancelled"; 0x0043E8F0 with (a zone number, a
  float) records damage for the player character; 0x0043DF20 returns a 16-bit inventory id; +0xAC is its
  **stream object**; +0xCC is an allocator number; the byte +0x275 holds style flags.
- **"The start time"** of an action: the track's virtual slot 23 (+0x5C) returns a float frame number; it
  is multiplied by 33.333332 (the float at 0x0076B4C0) and stored in a local. The source divides by 30 and
  multiplies by 1000; one constant is left. Slot 25 (+0x64) gives the end frame in the same way.
- **"Not yet"**: now is compared with the stored start time, with now on the float stack and the start
  time as the memory operand; when now is less, the function returns true at once.
- **"Find by name"**, a macro in the source, expanded at every use: a key K is read from the track. When K
  differs from the word at 0x00827318 (the key of the player character's name), K is replaced by the result
  of 0x006DC230 (caller cleans up) with (the text pointer stored at 0x007D2754, which is "_NIS", and K).
  Then either 0x004447B0 (caller cleans up) with the key finds a script object, or, where a section says
  "through the character manager", 0x004EA5D0 called on the object whose pointer is at 0x00822AF8 with the
  key finds a character.
- **"Is the player character"** appears in two shapes, and the sections say which: *in place* (the pointer
  at 0x00825A78 is not null and equals the character) or *as a call* (0x004019A0 on the character).
- A character object's engine character is at +0x1AC; on it, +0xAC is the handle of its normal renderable
  and +0xB4 the handle of its cut-scene renderable. The character's template is at +0xB4 of the character
  object. 0x005723F0 on a character with a joint number gives a joint index, 0xFFFF when there is none;
  0x00572480 with a joint number gives the address of that joint's position.
- Joint helpers (caller cleans up): 0x004096A0 with the address of a name gives a joint number, 0x2B for
  "none"; 0x004092D0 with a joint number gives its zone number.
- Joint damage on a renderable (caller cleans up), four arguments (handle, joint index, a float, a bool):
  0x004634E0 for a cut-scene renderable and 0x00463140 for a normal one. They are always called in pairs,
  first with true and then with false, and the eight arguments of a pair are removed together.
- Matrix members used: `math::Matrix::Identity`; `math::Matrix::FillTranslate` with the address of a
  vector; 0x00660D10 with (the address of a direction, the address of an up vector) fills the heading;
  0x006614D0 with (the address of the destination matrix, the address of the other matrix) multiplies, and
  here it is always called on the same matrix that is passed first.

## 1. 0x0058EBD0: `NISFadeAction`, the shared update

Layout used: action +0x0C, a `bool` "fading out". Track: +0x14 fade-in frames, +0x18 hold frames, +0x1C
fade-out frames (floats); +0x20, +0x24, +0x28 red, green, blue (`int`s).

Frames become seconds by multiplying by 0.0333333 (the float at 0x0072FAB8); the source's small
frames-to-seconds function is expanded in place at every use.

1. The start time and now are both stored in locals (two float locals; the function has no "not yet"
   return at this point).
2. When the player has been cancelled (0x0043E8D0), return false.
3. When "fading out" is true: 0x005A52B0 on the HUD manager (the pointer at 0x00827508) with 0x4B gives the
   screen-effects element. When 0x005CC860 on it is false, return false. Otherwise, when 0x004F1D60 (no
   arguments) is true, return false; else return true.
4. When the start time is greater than now, return true. (The start time is loaded and compared with now;
   the branch is taken on "less than or equal".)
5. **The black case** holds when the hold frames are less than or equal to 0.0 and blue plus green plus
   red is 0 (the game tests the hold frames first and adds in that order).
   - When the fade-in frames are greater than the fade-out frames: 0x004F3940 (caller cleans up) with (the
     fade-in seconds, 0, 0, 1); "fading out" becomes true; return true. Only the first argument is in the
     source; the other three are defaults.
   - Otherwise: when the byte at 0x00822BFC is not 0, 0x004F2510 (caller cleans up) with 1. Then 0x005CD480
     with seven values: 0, 0, the fade-out seconds, 0, 0, 0, 0. (The first two are float parameters; the
     game pushes plain zero words.)
6. **Any other case:** 0x005CD480 with (fade-in seconds, hold seconds, fade-out seconds, red, green, blue,
   0). The game works out the fade-out seconds first, then the hold, then the fade-in.
7. After step 5's second branch and after step 6 (one shared tail): the seven arguments are removed; then
   0x00431160 on the object 0x00430570 returns, with (0xCE, 1, 0). Return false.

## 2. 0x0058EF70: `NISStatePropSpawnAction`, the shared update

Track: +0x14 the prop's name (text), +0x54 the template's name (text), +0xD4 a position, +0xE0 a direction.
Locals (0x15C bytes): a float, one 12-byte vector slot used twice, a second vector, a matrix, and a text
buffer of 255 characters.

1. The start time; "not yet".
2. The matrix is set to identity. The position is copied into the vector slot and `FillTranslate` is called
   with its address. Then the same slot is set to (0, 1.0, 0); the direction is copied into the second
   vector; 0x00660D10 with (the address of the direction copy, the address of the slot).
3. The matrix is multiplied by the player's transform (0x0043E020; 0x006614D0).
4. 0x006DC190 (caller cleans up) with (the template name's address, 0) makes a key; 0x005EA010 (caller
   cleans up) with the key makes the template. When it is null, return false.
5. The prop's name is copied into the buffer and "_NIS" is appended; both are expanded in place (a
   byte-by-byte copy; a scan for the end; then one four-byte store of the text at 0x00749E70 and one byte
   store of its terminator).
6. 0x004AFDB0 (caller cleans up) with five values: the template name's address, the matrix's address, true,
   the buffer's address, 0. The last is a default the source does not write.
7. When the result is not null, 0x0043F250 on the player with it. Return false.

## 3. 0x0058F470: `NISWeaponAttachAction`, the shared update

Track: +0x14 the character's name key, +0x18 the weapon template's name key.

1. The character is found by name (key from +0x14). When it is null, return false. This comes before the
   time test.
2. The start time; "not yet".
3. **When the weapon key is greater than 0 (unsigned):** the template is 0x004447B0 with the key itself (no
   name macro). When it is null, return false. 0x00575420 on the character with (the template, false,
   true). When the character is the player character (in place): 0x00438400 on the player with the
   template — that function is empty in this build. Then the character's weapon (0x00575CE0): when it is
   not null, its float at +0xE0 becomes 0.25. Return false.
4. **Otherwise:** when the character has no weapon, return true. When it is the player character (in
   place), 0x00438400 on the player with null. Then 0x0058E060 is called on the character's +0x2AC (the
   character's "toggle the weapon" member, expanded to this one call). Return false.

## 4. 0x0058F630: `NISWeaponFireAction`, slot 12

Layout used: action +0x0C, a `bool` "the weapon was fired". Track: +0x14 the character's name key; +0x18 a
`bool` "secondary weapon". Three float locals: the start time, the end time, now.

1. The start time, then the end time (slot 25), then now, are stored.
2. The character is found by name.
3. When now is not less than the start time, and now is less than the end time, and the character is not
   null (tested in that order): 0x00570AC0 on the character's intention (+0x1B0 of the character) with (a
   button number, true), where the button is 0xC when "secondary weapon" is set and 0xB otherwise; then
   "the weapon was fired" becomes true. The `true` is pushed before the track's flag is tested, so the two
   button cases share one call.
4. When now is not greater than the end time, return true.
5. Otherwise: when "the weapon was fired" is true — if the character is not null, 0x00570AC0 on its
   intention with (the same choice of button, false) — the flag becomes false. Return false. Here the two
   button cases are two separate calls.

## 5. 0x0058FAF0: `NISObjectPositionAction`, slot 7

Track: +0x14 the object's name key, +0x18 a position, +0x24 a facing in degrees. Locals (0x58 bytes): a
direction vector, a second 12-byte slot used twice, and a matrix.

1. The object is found by name. When it is null, return false.
2. The facing is multiplied by 0.0174533 (the float at 0x0072F3C8). The direction is set to (0, 0, 1.0).
   `choreo::RotateYVector` (caller cleans up) with (the angle, the direction's address).
3. The matrix is set to identity. The second slot is set to (0, 1.0, 0); 0x00660D10 with (the direction's
   address, the slot's address).
4. The position is copied into the same second slot; `FillTranslate` with its address.
5. The matrix is multiplied by the player's transform.
6. The object's virtual slot 32 (+0x80) with the matrix's address. Return false.

## 6. 0x0058FEC0: `NISSequenceCueAction`, slot 7

Layout used: action +0x0C, an `int` state. Track: +0x14 a name (the sound), +0x18 a name (the camera
animation), +0x1C the camera position, +0x28 the camera facing in degrees. Locals as in §5.

1. Steps 2 to 4 of §5 with this track's facing and position (the heading is filled before the
   translation). There is no multiplication by the player's transform.
2. On the player P: 0x0043E030 with the matrix's address; then 0x0043E0B0 (SPEC-052 §3) with the float the
   track's slot 23 returns; then the name-assignment member 0x00668370 on P's +0x210 with the address of the
   track's +0x18, and again on P's +0x214 with the address of the track's +0x14; then 0x0043E060 with no
   arguments.
3. The state becomes 0. Return true.

## 7. 0x005903F0: `NISCharacterDamageAction`, the shared update

Track: +0x14 the character's name key, +0x18 a joint name (its key is the first word), +0x1C the damage, a
float.

1. The start time; "not yet".
2. The character is found by name; when it is null, return false. Two locals: the normal renderable handle
   and the cut-scene renderable handle of its engine character.
3. **When the joint key is greater than 0 (unsigned):**
   1. The joint number comes from 0x004096A0 with the address of the track's +0x18. When it is 0x2B, return
      false.
   2. The joint index is 0x005723F0 with the joint number. When it is 0xFFFF, return false.
   3. When the cut-scene handle is not null: the damage is read; when the character is the player
      character (**as a call**), the zone is 0x004092D0 of the joint number and 0x0043E8F0 is called on the
      player with (the zone, the damage); then the pair of 0x004634E0 calls with (the handle, the index,
      the damage). Return false.
   4. Otherwise, when the normal handle is not null: the same with the pair of 0x00463140 calls. The game
      has the player-character part twice, once in each branch. Return false.
   5. Otherwise return false.
4. **Otherwise (every joint):**
   1. The joint count is the word at +0x0C of the object at +0x13C of the object at +0x178 of the engine
      character. The damage is read.
   2. When the character is the player character (**in place**): for a zone number from 0 to 7, 0x0043E8F0
      on the player with (the zone, the damage); the player pointer is read again on every pass.
   3. When the cut-scene handle is not null: for an unsigned index from 0 up to the count, the pair of
      0x004634E0 calls. Otherwise, when the normal handle is not null, the same loop with 0x00463140. Each
      loop is skipped when the count is 0. Return false.

## 8. 0x005906A0: `NISCharacterEffectAction`, the shared update

Track: +0x14 the character's name key, +0x18 the effect kind (0 to 5), +0x1C a joint name, +0x20 the
source character's name key. 0x74 bytes of locals; these are separate locals: the source position, the
joint position, the ray direction, the finish point, an up vector, a decal-triangle record and a
ray-result record (hit point at +0x08, as in SPEC-091).

The effects object is what 0x005E8350 (no arguments) returns; it is fetched again for every call.

1. The start time; "not yet". The character is found by name; null returns false.
2. The source position is (0, 0, 0) and the source character null. When the kind is not 5: the source
   character is found by name (key from +0x20); when it is null, return false; the source position is
   copied from 0x00572480 on it with joint 0xC.
3. The joint position is (0, 0, 0) and the ray direction (0, 0, 1.0). The joint number is 0x2B; when the
   joint name's key is greater than 0 (unsigned) it is 0x004096A0 with the name's address.
4. A jump table of six entries (0x00590BC4) on the kind; any other kind returns false. In kinds 0 to 4 the
   same five things happen first, each written out separately in the game: the joint position is copied
   from 0x00572480 on the character; the **joint index** is 0x005723F0 on the character; the ray direction
   is the joint position minus the source position; it is normalised (`math::Vector::NormalizeSafe`).
   - **0:** the joint number is 0xD for both calls, whatever step 3 gave. Then 0x005E8AF0 on the effects
     object with (the character, the ray direction's address).
   - **1:** 0x005E89F0 with the joint position's address.
   - **2:** 0x005E8A70 with the joint position's address.
   - **3:** 0x005E8B90 with (the character, the joint position's address, the ray direction's address,
     false).
   - **4:** the same call with true; the game shares the call with kind 3.
   - **5:** 0x005E86D0 with (the character, false); return false at once.
5. When the joint index is 0xFFFF, return false.
6. The two renderable handles are read. When the character is the player character (**as a call**): the
   joint number is worked out again from the track's joint name, its zone is taken, and 0x0043E8F0 is
   called on the player with (the zone, 1.0).
7. When the cut-scene handle is not null, the pair of 0x004634E0 calls with (the handle, the joint index,
   1.0); otherwise, when the normal handle is not null, the pair of 0x00463140 calls.
8. When the source character is null, return false.
9. The finish point is the joint position plus the ray direction times 15.0 (the float at 0x007644E4; the
   ray component is the first factor). 0x00424950 (caller cleans up) with seven values: the addresses of
   the joint position, the finish point and the ray result, then false, true, true, true. The source
   writes five; the last two are defaults. When it returns false, return false.
10. The weapon kind is 0x0058BA50 called on the character's +0x2AC; when it is 0 it becomes 9.
11. The decal-triangle record is built by 0x00425E30 on it with (the result's word at +0x04, the result's
    word at +0x24, 0). The up vector is set to (0, 1.0, 0). 0x005E7FD0 on the effects object with (the
    weapon kind, 4, the record's address, the address of the result's hit point, the up vector's address).
    Return false.

## 9. 0x00591E50: `NISSwapModelAction`, slot 7

Exception frame with handler 0x00715518, for the name object inside the local record. Track: +0x14 the new
model's name (text), +0x54 the character's name key.

A local **character-information record** of 0x18 bytes: +0x00 an allocator number, +0x04 the skeleton's
inventory, +0x08 the drawable's inventory, +0x0C a name object (the skeleton's name; built by 0x00409CE0,
destroyed by the empty 0x005E1BB0), +0x10 a text pointer (the drawable's name), +0x14 a key. Next to it one
more local word holds a caster object.

The shared text buffer is at 0x007FCDC8; the C library's formatted print is the import at 0x0072F200.

1. When the track pointer is null, return false. The character is found by name **through the character
   manager**; null returns false.
2. A `bool` "had normal internals": the normal renderable handle of its engine character is not null.
   Then 0x00576810 on the character with 0.
3. **When it had none:** 0x004E8730 on the character manager gives an allocator number; 0x0057ACF0 on the
   character with (that number, 0); 0x00401EB0 on the engine character with (0xF, true). Return false.
4. **When it had them:**
   1. When the character is the player character (in place): when bit 0x02 of the player's byte +0x275 is
      set, 0x005700F0 (caller cleans up) with the character. Then the text at +0xA4 of the character's
      template is printed into the buffer with the format "%sDrawable", and 0x00598A10 on the track with
      the buffer.
   2. The record's name object is built. The record's allocator number is the player's +0xCC.
   3. When the character is the player character (in place, tested again): the same print into the buffer
      a second time, and the record's text pointer is the buffer. Otherwise the text pointer is the address
      of the track's +0x14.
   4. The drawable's inventory is 0x0047E700 (caller cleans up) of the id 0x0043DF20 returns. The record's
      key is the word at 0x007FD2C4.
   5. A key is made from the drawable's name by 0x006DC230 with (the text, 0). The drawable is looked up with the inventory's virtual
      slot 4 (+0x10) with (the address of the caster local, whose table is 0x007376E0, and the key). When
      it is null, the name object is destroyed and the function returns false.
   6. The drawable's virtual slot 13 (+0x34) gives its pose; the skeleton is the pose's +0x08; the
      record's name is assigned (0x00668370) from the address of the skeleton's +0x08.
   7. When the word at +0x0C of the character's template equals the name's first word, the skeleton's
      inventory id is the 16-bit value at +0x20 of the template; otherwise it is 0x0043DF20 on the player
      again. The skeleton's inventory is 0x0047E700 of that id.
   8. 0x0057AD90 on the character with the record's address; 0x00401EB0 on the engine character with
      (0xF, true); 0x0043DFD0 on the player with (the drawable, the character).
   9. The name object is destroyed. Return false.

## 10. 0x00592210 and 0x00592390: find an object by key in the cut-scene streams

Two copies of one routine that differ only in the caster table used for the final type: 0x0074A22C
(`pure3d::VertexOffsetExpressionMixer`) in the first and 0x00737B80 (`pure3d::PolySkin`) in the second.
Thiscall on the player's stream object S; two arguments (a key, the address of a pointer to receive the
stream that held the object, or null); the callee removes them; returns the object or null.

"Look up K in inventory id N with table T" below means: 0x0047E700 with N; when that is not null, its
virtual slot 4 with (the address of a caster object whose table is T, K). The caster object is built in the
first argument's stack slot once the key has been copied to a register.

1. When the second argument is not null, the pointer it addresses is set to null.
2. Look up the key in the inventory whose 16-bit id is at S+0xA4. When found, return it (nothing is
   written through the second argument).
3. For every entry of the pointer list from S+0xA8 to S+0xAC: look up the key in the inventory whose id is
   the 16-bit value at +0x18 of the entry's object. When found, go to step 6.
4. Now is converted to an unsigned integer (a plain float-to-integer conversion) and kept in the
   function's one local.
5. For every entry of the pointer list from S+0xB8 to S+0xBC: let I be the pointer at +0x1C of the entry's
   object. The entry is skipped when I is null, when now is below I's +0x10, or when now is not below I's
   +0x14 (unsigned compares). Otherwise the key is looked up in the entry's inventory (id at +0x18) with
   the table 0x0074A224 (`NISStreamData`); when that gives a record, the word at its +0x04 is taken as a
   second key, the inventory is fetched again, and the second key is looked up with the final table. When
   found, go to step 6. When the lists are exhausted, return null.
6. When the second argument is not null, the pointer it addresses receives the list entry's object. Return
   the object found.

Callers go through a small wrapper expanded in place: the stream object is read from the player's +0xAC,
and when it is null the result is null without a call.

## 11. 0x005930E0: `NISExpAnimationAction`, slot 7

Layout used: action +0x0C the engine character, +0x10 the expression animation controller, +0x18 a `bool`
"finished". Track: +0x14 the character's name key, +0x1C the mixer's name object.

1. "Finished" becomes false. The character is found by name **through the character manager**; null
   returns false.
2. The engine character is stored at +0x0C; when it is null, return false.
3. When the character is the player character (in place): the text at +0xA4 of its template is printed into
   the buffer at 0x007FCDC8 with the format "%s_Face", and 0x006683C0 is called on the track's +0x1C with
   the buffer.
4. The mixer is §10's first function (through the wrapper) with (the first word of the track's +0x1C,
   null). When it is null, return false.
5. The skin is §10's second function (through the wrapper, the stream object read again) with (the word at
   +0x18 of the object at +0x0C of the mixer, null). When it is null, return false.
6. A new controller: 0x006E97E0 (caller cleans up) with (0x44, 10); when that is not null,
   `pure3d::ExpressionAnimationController::ExpressionAnimationController` on it. The result is stored at
   +0x10 and its virtual slot 0 is called without a null test.
7. 0x0069F620 on the controller with the mixer; the controller's virtual slot 7 (+0x1C) with the skin.
8. The class's "set the next animation" member, 0x005928B0. The function returns whether that returned
   non-zero.

There is no exception frame although step 6 is a `new` with a constructor.

## 12. 0x00592510: `NISRenderableAnimationAction`, set the next animation

Layout used: action +0x0C the stream that holds the current animation (a lock count is at its +0x24), +0x10
the renderable's handle, +0x14 the pose animation controller. Track: +0x14 the renderable's name object,
+0x18 the animation's name key. No arguments; returns a `bool`. Two float locals.

1. When +0x0C is not null, its lock count goes down by 1 and +0x0C becomes null.
2. When the controller is null, return false.
3. The animation is looked up through §10's wrapper with the animation instantiation 0x00592090 and (the
   key, the address of +0x0C). The wrapper's own "clear the output" is also present here, written as a
   null test of the address followed by the store. When the stream object is null or nothing is found,
   +0x0C becomes null and the function returns false.
4. When +0x0C is not null, its lock count goes up by 1.
5. The least frame is 0x00591A50 (caller cleans up) with (now, +0x0C, the animation); it returns a float.
   The greatest frame is the animation's float at +0x0C minus 1.0. When the least is greater than the
   greatest, it becomes the greatest.
6. On the controller: slot 26 (+0x68) with (the animation, 0, 0); slot 14 (+0x38) with the least frame;
   slot 16 (+0x40) with (the least, the greatest); slot 18 (+0x48) with 2; slot 20 (+0x50) with 1. Return
   true.

## 13. 0x00592B80: `NISRenderableAnimationAction`, slot 7

Exception frame with handler 0x0071553B, for the `new`. A matrix local.

1. The handle is 0x0043DF90 on the player with the address of the track's +0x14; it is stored at +0x10.
   When it is null, return false.
2. The pose is 0x00463440 (SPEC-052 §3) with the handle. When it is null, return false.
3. A new controller: `OperatorNew_Lib` with 0x3C; when that is not null,
   `pure3d::PoseAnimationController::PoseAnimationController` on it. The result is stored at +0x14. When
   it is not null: its virtual slot 0, then 0x0066DB60 on it with the pose.
4. The matrix is set to identity and multiplied by the player's transform. 0x00462370 (caller cleans up)
   with (the handle, the matrix's address).
5. Return §12's result. (The source's check of the animation against the pose leaves nothing.)

## 14. 0x00592C80: `NISRenderableAnimationAction`, slot 12

One float local, used first for now and then for the frame.

1. When the controller is null, return false.
2. When +0x0C is not null: now is stored; the controller's slot 27 (+0x6C) gives its animation; the frame
   is 0x00591A50 with (now, +0x0C, the animation), stored in the same local. The controller's slot 14 with
   the frame; its slot 9 (+0x24); then 0x0055EFB0 on the controller gives the pose, and the pose's slot 6
   (+0x18) is called with 0. The controller's slot 13 (+0x34) returns a float count of frames; the file's
   frame-time static (the float at 0x007D159C, 0.0333333, read from memory) times 0.5 is subtracted from
   it; when the result is greater than the frame, return true.
3. §12. When it returns true, return true.
4. Otherwise return whether the stream object's +0xCC is below its +0xC8 (unsigned), the same test as
   SPEC-038 §1 step 3.

## 15. 0x00593830: the bounding box of a camera animation

A plain function, caller cleans up, eight arguments: an animation, the address of a focus point, and the
addresses of six floats (least x, greatest x, least y, greatest y, least z, greatest z). Returns a `bool`.
Exception frame with handler 0x007155CE.

1. A scoped object makes allocator 1 current for the whole function (`ScopedHeap::ScopedHeap`).
2. The six floats are set from the focus point: both x floats from its x, both y floats from its y, both z
   floats from its z. The result starts false.
3. A camera: `OperatorNew_Lib` with 0x100, then `pure3d::VectorCamera::VectorCamera` when not null. A
   controller: `OperatorNew_Lib` with 0xB0, then
   `pure3d::CameraAnimationController::CameraAnimationController` when not null. The frame state is 1 and 2
   around the two constructors.
4. The work runs only when the animation, the camera and the controller are all not null (tested in that
   order):
   1. Virtual slot 0 of the camera, then of the controller.
   2. The step is 1000.0 (the float at 0x0072F9B4) divided by the animation's float at +0x10.
   3. On the controller: slot 26 with (the animation, 0, 0); slot 28 (+0x70) with the animation, result
      not used; slot 18 with 2; slot 20 with 1; 0x0069ED30 with the camera.
   4. While the controller's slot 24 (+0x60) returns false (tested before the first pass and after every
      pass): slot 8 (+0x20) with (the step, 1); slot 9; the camera's position (three floats at +0xDC) is
      copied to a local vector; then six updates, in the order least x, greatest x, least y, greatest y,
      least z, greatest z. A "least" is replaced when the component is less than it (the component is
      loaded and compared with the stored value); a "greatest" is replaced when it is less than the
      component (the stored value is loaded and compared with the component).
   5. The result becomes true.
5. The camera, when not null, is released through its virtual slot 1; then the controller likewise. (When
   the camera is null the game skips its release test by jumping straight to the controller's.)
6. The scoped object is destroyed. Return the result.

## 16. 0x00593A70: `CheckCameraCondition`, slot 15

Thiscall; two arguments (a context pointer, a `bool` that is not used); the callee removes them; returns a
`bool`. No exception frame. Layout used: +0x10 the key of the camera animation's name. 0x78 bytes of
locals: six floats, the centre, the direction and the half-lengths (three separate vectors), a ray-result
record and one word for a caster object.

1. The animation: 0x0047E690 with "Animation", then 0x0047E700 with its result (both caller cleans up, the
   two arguments removed together). When that inventory is not null, its virtual slot 4 with (the address
   of the caster local, whose table is 0x0072FA08, and the key); otherwise the animation is null.
2. The character is the word at +0x0C of the context, or null when the context is null.
3. When either is null, return false.
4. The result becomes true. A function static vector at 0x00827324, guard bit 0x1 of the word at
   0x00827330, is set to (0, 1.3, 0) on first use (no destructor and no exception frame).
5. §15 with (the animation, the static's address, the addresses of the six floats).
6. Each half-length is the absolute value of (greatest minus least), times 0.5, plus a second function
   static, the float at 0x007D1CE0 (0.2, in the data, no guard). The absolute value is taken by masking the
   stored difference with 0x7FFFFFFF; the three differences are stored and masked before the first
   half-length is finished.
7. The centre's components are (least plus greatest) times 0.5, the least loaded first.
8. The direction is a copy of the three floats at +0x54 of the character, with y set to 0, then normalised.
9. The rotation is 0x004BED80 (caller cleans up) with (the direction's x, the direction's z); it returns a
   float. `choreo::RotateYVector` with (the rotation, the centre's address).
10. The character's position (the three floats at +0x90 of the character) is added to the centre.
11. 0x004249D0 (caller cleans up) with eight values: the addresses of the centre, the half-lengths, the
    direction and the ray result, then 0, 0x80000000, 0 and 1. The source writes the first four; the rest
    are defaults. All the arguments pushed since step 9 are removed together after this call.
12. When it returns true, return false; otherwise return true.

The character here is the engine character (its direction is at +0x54 and its position at +0x90), not the
character object of §0.

## 17. What to check first when building

- The shared updates (§1 to §3, §7, §8) are ordinary members; each class's slots 7 and 12 are two one-line
  members calling it, folded into one by the linker.
- The name macro is expanded at every use, always with the same shape (compare with the player key, make
  the "_NIS" key, find).
- "Is the player character" is a call in §7 step 3 and §8, and in place in §3, §7 step 4, §9 and §11.
- §5 and §6 reuse one vector slot for the up vector and then the position; §2 reuses one for the position
  and then the up vector.
- §10's two functions belong with the engine's cut-scene manager header, not with these actions; a
  template member in a header gives them.
- §15 is a plain function at the end of the condition's source file; §16 calls it with a `::` prefix.
- Default arguments the calls really push: §1 (three), §2 (one), §8 (two), §12 and §15 (two zeros after
  the animation, and the 1 after the step), §16 (four).
