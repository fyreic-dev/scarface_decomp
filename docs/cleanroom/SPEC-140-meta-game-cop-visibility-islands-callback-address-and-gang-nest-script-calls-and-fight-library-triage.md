# SPEC-140: band 0x006409A0 to 0x0064C040: the meta-game manager's cop-visibility update and islands callback, two script calls, and a triage of the fight-script and graphics functions above them

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the contributor's own copy. Every step below was read again in the PC 1.00.2
game at the addresses given and says what the game does. No code was compiled for this page; nothing here
is confirmed by a match.

The list held 31 open functions that the class map does not attribute to a class. Four are game-object
code that the material has (§1 to §4). The other 27 sit above the game-object layer's last file: 24 belong to
the engine's fight-script library (the repository already names some of its members under `fight::` and
`choreo::ScriptReader`) and three to the graphics back end. The material has neither; they get short notes
from the game alone in §5.

## 0. Table

| Address | Size | Real owner | What it is | Verdict | § |
| :--- | ---: | :--- | :--- | :--- | :--- |
| 0x006409A0 | 869 | `MetaGameManager` (static member) | the cop-visibility update | S | 1 |
| 0x006418B0 | 96 | `MetaGameManager`'s source file (file-local function) | the stream-trigger callback that tracks whether the player is on the islands | S | 2 |
| 0x00641A00 | 492 | `AddressManager` script interface | the script method "GetAddress" | S | 3 |
| 0x00642490 | 72 | `MetaGameManager` script interface | the script function "MGM_GetGangNestSaveGameString" | S | 4 |
| 0x00643700 | 71 | fight-script library | release a reference-counted array of owned objects | N | 5 |
| 0x006447C0 | 292 | fight-script reader | read one condition | N | 5 |
| 0x006448F0 | 143 | fight-script reader | read one branch item | N | 5 |
| 0x006449C0 | 108 | fight-script library | replace an owned array | N | 5 |
| 0x00644D00 | 358 | fight-script library | tear-down of a node or track | N | 5 |
| 0x00644ED0 | 128 | fight-script library | destructor with an exception frame | N | 5 |
| 0x00645170 | 127 | fight-script library | build an array of 0x14-byte records | N | 5 |
| 0x00645220 | 92 | fight-script library | clear a list of 0x14-byte records | N | 5 |
| 0x00645330 | 204 | fight-script library | a track member with two float tests against 0.0 | N | 5 |
| 0x006456C0 | 284 | fight-script library | a recursive key test | N | 5 |
| 0x00645A20 | 727 | fight-script reader | read a bank | N | 5 |
| 0x00645DF0 | 1,853 | `choreo::ScriptReader` | the tokenizer (`choreo::ScriptReader::LoadToken` in the repository) | N | 5 |
| 0x006466F0 | 111 | fight-script reader | find a name in a table of 0x10C-byte entries | N | 5 |
| 0x00646760 | 111 | fight-script reader | find a name in a table of 0x208-byte entries | N | 5 |
| 0x006467D0 | 845 | fight-script reader | read a default declaration | N | 5 |
| 0x00646B20 | 141 | fight-script reader | find a float parameter in the current block | N | 5 |
| 0x00646BB0 | 239 | fight-script reader | read a float parameter | N | 5 |
| 0x00646CA0 | 141 | fight-script reader | find a text parameter in the current block | N | 5 |
| 0x00646D30 | 237 | fight-script reader | read a text parameter | N | 5 |
| 0x006484C0 | 98 | fight-script library | random float from two 16-bit generators | N | 5 |
| 0x006487C0 | 165 | fight-script library | make the "maybe" condition's factory | N | 5 |
| 0x00648C60 | 165 | fight-script library | make a `fight::AndCondition` | N | 5 |
| 0x00648D10 | 165 | fight-script library | make a `fight::OrCondition` | N | 5 |
| 0x00648DC0 | 165 | fight-script library | make a `fight::NotCondition` | N | 5 |
| 0x00648FC0 | 165 | fight-script library | make a `fight::FalseCondition` | N | 5 |
| 0x00649FC0 | 127 | `pure3d::d3dExtFramebufferEffects` area | a device-constant helper | N | 5 |
| 0x0064A260 | 1,885 | `pure3d::d3dExtFramebufferEffects` area | a large effect pass | N | 5 |
| 0x0064C040 | 152 | `pure3d::d3dExtInstancing` area | an instancing helper | N | 5 |

Counts: S written 4, S not yet written 0, N 27, R 0.

## Layout used: the meta-game manager's static data

`MetaGameManager` keeps its state in a static record. The functions here touch:

| Address | Type | Purpose |
| :--- | :--- | :--- |
| 0x0082F430 | `int` | how many times the visibility system has been switched off (master-enable count) |
| 0x0082F434 | float | the visibility value |
| 0x0082F4C4 | bit 0x01 | the visibility system is enabled (count less than 1) |
| 0x0082F4CD | bit 0x01 | the player is on the islands |
| 0x0082F4CD | bit 0x02 | cops have told the player to leave his vehicle |
| 0x0082F4CE | bit 0x04 | the fast-talk tutorial has been shown |
| 0x0082FEA0 / 0x0082FEA4 | static script-object pointer and its word | the set of cops being fast-talked |
| 0x0082FEA8 / 0x0082FEAC | the same | the set of cops responding |
| 0x0082FEB0 / 0x0082FEB4 | the same | the set of cops in pursuit |
| 0x0082FEB8 / 0x0082FEBC | the same | the set of cops questioning the player |

Each set is looked up with 0x004BF5D0, called on the pointer's address with the following word pushed. A
set's member count is the 16-bit value at +0x38, and its member array is the pointer at +0x30.

Two helpers of the file are used: 0x006404A0 sends a meta trigger by number (one argument, the caller
removes it), and 0x00640680 updates the visibility system after an enable change.

## 1. 0x006409A0: the cop-visibility update

One argument, the flow-time pointer, which the function never reads; the caller removes it (the update at
0x00640D70 pushes it and adds 4 afterwards). No exception frame. 0xC bytes of locals: four bytes at +0x10
to +0x13, a moving-in-car flag at +0x10, in-car at +0x11, running at +0x12 and walking at +0x13, and one word,
the responding set kept for re-reading.

**How it ends.** Every path that sends a trigger sends exactly one, and it does so with a tail jump. The
function writes the trigger number into its own argument slot, restores its registers and stack, and jumps
to 0x006404A0. The numbers used are 0x1D (a cop engages), 0x1E (cancel the evade timers), 0x1F (evading
questioning in a vehicle), 0x20 (evading on foot, running), 0x21 (evading on foot, walking) and 0x24
(refusing to leave the vehicle). The material sets a local flag saying a trigger was sent and sends the cancel at
the end when it is false; the game reaches the same result by sending the cancel on every path that sends
nothing else. The one exception is step 6: when a set is missing the function returns with no trigger at all.

1. When the visibility (0x0082F434) equals 0.0 (the constant at 0x0072F994), bit 0x02 of 0x0082F4CD is
   cleared.
2. The player is the pointer at 0x00825A78, kept in a register. In-car is whether 0x005755D0 on the player
   (his vehicle) is not null. The other three flags start false.
3. **In a vehicle.** When the dword at player +0x2E8 is 8 and the dword at +0x2EC is 6, in-car becomes false.
   These are the seat object's state and next state, read directly (the material calls two getters; they are
   expanded in place). Otherwise 0x005755D0 is called again, then 0x00636650 on the vehicle gives its active
   object. When that is not null, 0x00636EF0 on it gives the address of its velocity. The squared length is
   summed x, then y, then z, and moving-in-car is whether it is greater than 9.0 (0x00746564).
4. **On foot.** 0x00572E60 on the player gives the address of his velocity. The squared length is summed in
   the same order. Running is whether it is greater than 16.0 (0x0072FA3C). Otherwise, walking is whether it
   is greater than 1.0 (0x00763FFC).
5. The four sets are looked up in this order: pursuit (kept in a register), responding (a register, also
   saved to the stack word), questioning (a register) and fast-talked (saved to the stack word, which now
   holds this one).
6. When any of the four is null, return without sending anything.
7. When 0x006E51D0 on the player is at most 0, send 0x1E. This is the player's health: the function reads
   the word at +0x15C, and the game shares its body with slot 32 of `core::File`.
8. **Pursuit.** When the pursuit set's count is greater than 0:
   - When the visibility is not less than 1000.0 (0x00765124), send 0x1E.
   - Otherwise, a loop over the members runs with a 32-bit counter, but each array index is taken from its
     low 16 bits sign-extended. For each member, the difference is the player's position (+0x64) minus the
     member's position (+0x64), and the squared length is summed z, then y, then x. When it is less than
     8100.0 (read from 0x0076534C), send 0x1D.
   - When the loop ends, send 0x1E.
9. **Questioning.** Otherwise the test is: the responding set's count is greater than 0, or the questioning
   set's count is greater than 0. When neither is, send 0x1E. When the fast-talked set's count is not 0, send
   0x1E.
10. **Line of sight.** A loop over the responding set, with a 16-bit index, re-reads the set and its array
    from the stack word on every pass. It calls 0x0063F1C0 with (member, player); the caller removes the
    two words. The first true result ends the search. When none is true, the same loop runs over the
    questioning set. When neither finds one, send 0x1E.
11. **Fast-talk tutorial.** When bit 0x04 of 0x0082F4CE is clear, the responding set's count (re-read) is
    greater than 0, and 0x0063F050 (the visibility is red) returns false: 0x00491F50 is called with
    "TType_Fast_Talk". Its result is pushed, then "DisplayTutorial", then 2, and 0x00491BF0 is called. All
    four words are removed together. Then bit 0x04 of 0x0082F4CE is set.
12. **The trigger.** When in-car is true: send 0x1F when moving-in-car is true. Otherwise send 0x24 when bit
    0x02 of 0x0082F4CD is set. Otherwise send 0x1E. When in-car is false: send 0x20 when running, 0x21 when
    walking, and 0x1E otherwise.

## 2. 0x006418B0: the islands callback

A function of the manager's source file, not a member. Its address is handed to the stream manager as a
callback (its address is pushed at 0x00641927, just after the flow client is constructed, and again at 0x0064193F). One argument, the stream trigger; the caller removes it.

1. The trigger is loaded from the argument slot into the object register, and 0x004B8710 is called on it
   with "islands_lod" (the callee removes the word). Its byte result says whether the trigger holds that
   package.
2. When the result equals bit 0x01 of 0x0082F4CD, return.
3. That bit is set to the result. The game merges it in place with an exclusive-or, an and with 1 and a
   second exclusive-or, so the other bits of the byte are kept.
4. The manager's member that switches the visibility system on or off is expanded here, called with the opposite of the result. The count
   at 0x0082F430 goes up by 1 when the player is on the islands and down by 1 when he is not. The game works
   the step out as twice the result minus 1. Bit 0x01 of 0x0082F4C4 is then set to whether the new count is
   less than 1 (signed), merged in the same way as step 3.
5. A tail jump to 0x00640680.

## 3. 0x00641A00: the script method "GetAddress" of `AddressManager`

Three arguments (the object, the argument count, the argument texts); the caller removes them. The object is
not used. No exception frame. 0x48 bytes of locals, holding the request record R and a temporary vector,
separate. The import pointer of the text-to-integer function (at 0x0072F1F0) is held in a register for the
whole function.

The request record is 0x3C bytes. Its constructor 0x0063D1F0 (called on R, no arguments) sets:

| Offset | What | Start |
| :--- | :--- | :--- |
| +0x00 | name text | 0 |
| +0x04 | condition type | 0 |
| +0x08 | parent object id | the empty-id word read from 0x0082ED40 |
| +0x0C | search position (three floats) | 0 |
| +0x18 | byte: want a unique address | 0 |
| +0x19 | byte: mark the address as used | 1 |
| +0x1C | result position (three floats) | not written |
| +0x28 | result direction (three floats) | not written |
| +0x34 | result parent object id | the empty-id word |
| +0x38 | address object id | the empty-id word |

1. R is constructed.
2. The texts are read from the array: the name is text 2, the condition type is the text-to-integer value of
   text 3, and the search position comes from text 4. The game pushes text 3 before it stores the name. The
   position is made by 0x004C11A0 with (the temporary vector, text 4), returning the temporary's address. Its
   three words are copied to +0x0C, +0x10 and +0x14; the stack is cleaned between the second and third copy.
3. When the count is greater than 5 (signed), +0x18 takes 0x004C05C0 (the text-to-bool helper, which the
   repository calls `IsNonEmptyNonExcludedName`) of text 5. When it is greater than 6, +0x19 takes the same
   of text 6. When it is greater than 7, +0x08 takes the text-to-integer value of text 7. The caller removes
   each word.
4. R's address is pushed first. Then 0x0063CEB0 (the instance, which reads 0x0082ED44) is called, and
   0x0063E6E0 is called on the instance with R.
5. When the result is false, the first byte of the shared text buffer (0x007FCDC8) is set to 0 and its
   address is returned. The material's copy of an empty text becomes this single store.
6. When it is true, the buffer is built:
   - 0x004C12D0 is called with (buffer, address of +0x1C), and the caller removes the two words.
   - A space is appended. Each append of a space is expanded in place: a byte loop finds the end of the buffer,
     then the 16-bit word at 0x007375B0 (a space and the terminator) is stored there.
   - 0x004C1250 is called with the address of +0x28 and returns a shared text. That text is appended: a loop
     measures it (with its terminator), a loop finds the buffer's end, and it is copied as words and then the
     left-over bytes.
   - A space, then 0x004C0CE0 (integer to text) of +0x34, appended the same way.
   - A space, then 0x004C0CE0 of +0x38, appended.
   - Return the buffer's address.

## 4. 0x00642490: the script function "MGM_GetGangNestSaveGameString"

The arguments are not read; the caller removes them. No frame.

1. 0x0063F380 (no arguments) gives the address of the gang-nest status words.
2. A loop writes six words. The output pointer starts at the shared buffer 0x007FCDC8 and steps by 8, and the
   loop ends when the pointer reaches 0x007FCDF8; the count of 6 is folded into that end address. On each
   pass, 0x006DE930 is called with (output pointer, 9, "%08x", the next status word), and the caller removes
   the four words. The status pointer steps by 4.
3. 0x006DF670 is called with (buffer, 0) and its result is not used. In the material that length only feeds
   an assertion; the call stays in the game.
4. Return the buffer's address.

## 5. The other 27, from the game alone (not in the material)

These are not in the Scarface material. The fight-script reader descends from the `choreo` library of the
2003 sister game (the repository's names for 0x00645DF0, 0x00646530, 0x00646560, 0x00646620, 0x006494F0 and
0x00649520 already carry that prefix); this page did not compare them with it.

- **0x00643700.** Two arguments: the address of an array pointer and the address of a count. The caller
  removes them. The count is decremented. When it reaches 0, each non-null entry of the zero-terminated array
  gets its virtual slot 0 with 1, the array is freed (0x0043CE70) and the pointer is set to null. Called
  from many parameter sites in the animation-action code (0x0040F5DA and others).
- **0x006447C0.** Reads one condition. It looks the condition up through several virtual slots on the
  reader, then adds it, and reports failures with "Unrecognized condition "%s"." / "Unrecognized condition
  "%X"." and "Failed to add condition "%s"." / "Failed to add condition "%X"." through 0x006465A0.
- **0x006448F0.** The callee removes 8 bytes. Reads one item of a branch. It goes through 0x00647DD0,
  0x00643E60, `_ftol2`, 0x006447C0 and the reader's error handler 0x00646620.
- **0x006449C0.** The callee removes 4 bytes. Frees the old array (`OperatorDelete`), allocates a new one
  (`OperatorNew`), then calls virtual slot 1.
- **0x00644D00.** A tear-down: 0x00645220, 0x00644080 and several virtual slots (+0x54, +0x28, +0x2C, slot 1).
  Called from 0x00434AA1, 0x0043514A and 0x004351E3.
- **0x00644ED0.** A destructor with an exception frame (handler 0x00719568). It calls 0x00645220, then
  0x00644C70, then three owned objects' slot 1, then 0x006451F0.
- **0x00645170.** The callee removes 4 bytes. Exception frame (handler 0x0071958B). Allocates with
  `OperatorNew`, then builds an array of 0x14-byte records through the array-construction helper 0x0070284D,
  with constructor 0x00644F50 and destructor 0x00645100.
- **0x00645220.** Clears a list of 0x14-byte records (count at +0x00, array at +0x08). For each record whose
  object pointer (+0x08) is not null: when bit 0x02 of +0x10 is set, the object's slot +0x20 is called. Then,
  if the pointer is still not null, slot 1 is called and the pointer is set to null. Finally the count and
  +0x0C are zeroed, and it returns true.
- **0x00645330.** Called from 0x00644B63. Walks a list, compares two floats with 0.0 (0x0072F994), and calls
  0x00644F60 and several virtual slots.
- **0x006456C0.** The callee removes 4 bytes. Compares a key with the statics at 0x00830458 and 0x0083043C,
  makes a key with 0x006683B0, and calls itself.
- **0x00645A20.** The callee removes 8 bytes. Exception frame (handler 0x00719606). Reads a bank: makes a
  `fight::Bank` (0x006482A0) through 0x006E97D0 and nodes through `fight::Node::Node`. Reports "Failed to
  append %s, possible duplicate name." and "Unexpected token "%s"." / "Unexpected token "%X".".
- **0x00645DF0.** The tokenizer. It returns the texts "<EOF>", "<ERROR_UNTERMINATED_STRING>",
  "<ERROR_NEWLINE_IN_STRING>" and "<ERROR_OUT_OF_MEMORY>", treats the four punctuation tokens of brace,
  closing brace, semicolon and full stop separately, and copies tokens with 0x006494F0.
- **0x006466F0 and 0x00646760.** The callee removes 4 bytes. Each searches a table from its last entry down
  for a name equal to the argument, with the string compare expanded in place, and returns the index or −1.
  The first uses entries of 0x10C bytes at +0x330, with the count at +0x324. The second uses entries of
  0x208 bytes at +0x444, with the count at +0x438.
- **0x006467D0.** Reads a default declaration. Its messages are "Unexpected token "%s", expected value.",
  "Inconsistent type for default "%s"; see previous declaration on line %d.", "Ran out of space for default
  strings!", "Ran out of space for default floats!" and "Unexpected token "%s", expected semicolon".
- **0x00646B20 and 0x00646CA0.** The callee removes 4 bytes. Each is the same search as 0x006466F0, but it
  stops at the first entry whose block number (the word just before the entry) differs from the current one
  (+0x21C). The first uses entries of 0x110 bytes at +0x654 (count +0x648); the second uses 0x114 bytes at
  +0x4A5C (count +0x4A50).
- **0x00646BB0 and 0x00646D30.** Read a float parameter and a text parameter. Their messages are "Float
  param "%s" already set to %g.", "Unexpected token "%s", expected float.", "String param "%s" already set to
  "%s".", "Unexpected token "%s", expected string." and "Unexpected token "%s", expected semicolon.". The
  float is converted with the import at 0x0072F1E0.
- **0x006484C0.** No direct callers. A random float in [0, 1). It uses two
  16-bit multiply-with-carry generators kept in 0x00830884 and 0x00830888, with multipliers 36969 and
  18000. Their low halves are joined, the low 23 bits are put under the exponent of 1.0, and 1.0 is
  subtracted.
- **0x006487C0, 0x00648C60, 0x00648D10, 0x00648DC0 and 0x00648FC0.** Each makes one object through
  0x006E97D0 under an exception frame, then calls a constructor: the "maybe" condition factory's (0x00648660),
  `fight::AndCondition`'s, `fight::OrCondition`'s, `fight::NotCondition`'s and `fight::FalseCondition`'s.
  They are called from the fight-tree factory registration at 0x00435D0A to 0x00435D32.
- **0x00649FC0.** The callee removes 8 bytes. Called five times from 0x0064A0D1 to 0x0064A128. Sets device
  constants through the Direct3D device's slot +0x1A8 and an import thunk at 0x00702F22.
- **0x0064A260.** One effect pass of the framebuffer-effects extension, called from 0x0064A9F0. It uses
  device slot +0x1A8, the C library imports at 0x0072F0E4 and 0x0072F204, and the text at 0x007675D0.
- **0x0064C040.** No direct callers. It uses the object at 0x00831690 through
  0x004979A0 (a shared getter), then slot +0x3C twice and 0x006610F0.

## 6. What to check first when building

- §1 is written so that every send is a tail call, with the trigger number passed as the only argument. The
  source should keep the single-flag structure, and the compiler folds it. When in doubt, compare the six
  ending sequences.
- The pursuit loop's index is sign-extended from 16 bits while its counter is 32-bit. The two line-of-sight
  loops use a 16-bit index throughout.
- §2 is a file-local function (not a member), and the master-enable member is expanded in it.
- §3: pushing R before the instance call is argument-evaluation order. The four appends are the library's
  string-append expanded in place, and each append of a space is a single 16-bit store.
- §4's loop end address replaces the count. The length call stays even though nothing uses its result.
