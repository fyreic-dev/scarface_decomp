# SPEC-126: decision-tree evaluation, the code stack, the start of the tree-code interpreter, and command-sequencer execution: 26 functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the contributor's own copy (the AI decision-tree folder and the command-sequencer
folder). Every step was then read again in the PC 1.00.2 game at the addresses given and says what the game
does. No code was compiled for this page; nothing here is confirmed by a match.

These are the 26 open functions of list 126: functions no earlier page owned. Eighteen belong to the
decision-tree code (the per-character tree object, its state stacks, the shared code stack and the
interpreter `RunDecisionTreeCode`), seven to `AICommandSequencer`, and one is a member of an engine
container template.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :---: |
| 1 | 0x00537CE0 | 187 | decision tree | make the task for a task node | S |
| 2 | 0x00537DE0 | 209 | decision tree | constructor | S |
| 3 | 0x00537EC0 | 51 | tree state stack | copy (both copy-make and assign) | S |
| 4 | 0x00537F40 | 144 | decision tree (static) | the object an attribute is read from | S |
| 5 | 0x00537FD0 | 423 | decision tree | the common parent of two state stacks | S |
| 6 | 0x00538180 | 169 | decision tree | enter a new current state | S |
| 7 | 0x00538370 | 10,620 | `RunDecisionTreeCode` | the tree-code interpreter (cases 0 to 33 written, 34 to 169 not yet written) | S, partial |
| 8 | 0x0053AD60 | 167 | decision tree | leave the current state | S |
| 9 | 0x0053AE10 | 323 | decision tree | run the leaving codes up to the common parent | S |
| 10 | 0x0053AFD0 | 139 | engine dynamic array of 32-bit ids | set capacity | N |
| 11 | 0x0053B060 | 126 | decision tree | the invariants of a node and its parents | S |
| 12 | 0x0053B0E0 | 616 | decision tree | walk the tree for the heaviest choice | S |
| 13 | 0x0053B350 | 159 | decision tree | run the entering codes (recursive) | S |
| 14 | 0x0053B480 | 308 | decision tree | make a decision | S |
| 15 | 0x0053B650 | 692 | decision tree | evaluate (the per-update entry) | S |
| 16 | 0x0053BB90 | 142 | code stack | an entry as a truth value | S |
| 17 | 0x0053BC20 | 315 | code stack | two entries are equal | S |
| 18 | 0x0053BD60 | 152 | code stack | one entry is below another | S |
| 19 | 0x0053BE00 | 152 | code stack | one entry is at most another | S |
| 20 | 0x0053D2C0 | 227 | `AICommandSequencer` | reset (free every command, modifier and wait) | S |
| 21 | 0x0053FA50 | 82 | `AICommandSequencer` | the current command | S |
| 22 | 0x0053FCB0 | 331 | `AICommandSequencer` | the current waits and their count | S |
| 23 | 0x0053FE90 | 321 | `AICommandSequencer` | back up the current command | S |
| 24 | 0x005418A0 | 332 | `AICommandSequencer` | is the current command done | S |
| 25 | 0x00541CD0 | 184 | `AICommandSequencer::Execute` | start running | S |
| 26 | 0x00541D90 | 554 | `AICommandSequencer` | end the run of a command | S |

S: in the material and written step by step here. N: not in the material, written from the game alone.
Twenty-five are S, one is N, none is R. §7 is written for its frame, its loop and its first 34 cases; the
other 136 case bodies are listed with their addresses in §7.4 and marked "not yet written".

## 0. Layout used

### 0.1 The per-character tree object (0x18 bytes)

- +0x00 and +0x04: a 64-bit key (low word at +0, high word at +4).
- +0x08: the tree's data record (below).
- +0x0C: a bit field with one bit per node, used as scratch "marked" bits (§5).
- +0x10: a bit field with one bit per task class: "this task's weight is already known this update".
- +0x14: the execution state (below), filled in by the owner after construction.

A **bit field** here is a 32-bit bit count at +0 followed by the 32-bit words of bits. Bit *b* lives in word
*b* >> 5 at bit *b* & 31. Setting a bit is an OR of 1 shifted left by (b & 31) into that word; clearing all
bits is storing zero into each of the ((count + 31) >> 5) words.

### 0.2 The tree's data record (read only)

- +0x00: an array of 16-bit offsets, one per piece of code; +0x04: the base of the 32-bit code words. Piece
  *i* starts at base + 4 × offset[i]. Its first word is its length *n*; the *n* words after it are the code.
- +0x0C: the node array, 0x14 bytes per node; +0x10: the node count (16 bits).
- +0x14: the task-class array, 8 bytes each: +0 the class hash, +4 an offset into the text data, or −1 for
  "no script class"; +0x1C: the task-class count (16 bits).
- +0x18: the text data.

### 0.3 A node (0x14 bytes); 0xFFFF means "none" in every 16-bit index

- +0x00 parent index; +0x02 next sibling index; +0x04 a byte not used by these functions; +0x05 the type
  byte: 0 a choice node with children, 1 a task node, 2 a recursion node, 3 a link node.
- +0x06 the entering code, +0x08 the leaving code, +0x0A the invariant code, +0x0C the precondition code
  (each a 16-bit code index, 0xFFFF for none).
- +0x10: for a choice node its first child; for task and recursion nodes a 16-bit weight (signed use in §12).
- +0x12: for a task node the task-class index; for a link node the node it leads to.

There is one static root node at 0x00824C60, used when nothing has been chosen yet. Its "index" is taken as
0xFFFF where an index is needed.

### 0.4 A state stack (12 bytes)

+0: the number of frames (32 bits); +4: four 16-bit node indices, frame 0 first. The node of the last frame
(top − 1) is the **leaf**.

### 0.5 The execution state (pointer at +0x4A8 of the character's behaviour, copied into the tree at +0x14)

- +0x00: the time the current state began (game milliseconds), −1 for none.
- +0x04: the current state stack (12 bytes); +0x10: the stack that was last left (12 bytes).
- +0x1C: a byte, "the task left last finished".
- +0x20, +0x24, +0x28: an array of 32-bit task ids, one per task class (begin, end, capacity end).

Other fields: the behaviour's +0x4DA is a 16-bit task result, cleared on entering a task node; the
behaviour's +0x571 is a byte "stimuli are read only" (set around §14 in §15). The character's +0xDC is the id
of its task group and +0xE0 the id of its current task. A task's +0x10 is its id and +0x28 its stored
weight. Task virtual slots used: +0x1C "code-side initialise", +0x78 "assume", +0x80 "weight", +0x84
"execute". The group's virtual slot +0x74 adds an object to it.

**The behaviour getter** is 0x00574010 on the character (filed in the repository under another name by
mistake; describe it by address). **Game time** is the 32-bit value at +0x2C of the object whose pointer is
at 0x0080AC04. **Task by id** is `LookUpHandle` (caller cleans up), giving null when the id is gone. **Task
is valid** is 0x0050D590 on the task with one 32-bit argument (0 or the weight pointer, see §12/§15).

**Node index from pointer**, where it is expanded in place: the root (0x00824C60) gives 0xFFFF; any other
node gives (node − node array) / 0x14, done as a signed multiply by 0x66666667, the high half shifted right
by 3, plus its own sign bit. 0x00537C60 is the same as a call (not on this list).

**Recursion depth of a stack at a position**, where it is expanded in place: count the frames below the
position whose node has type 2. 0x00537CA0 (tree, position) is the same as a call (not on this list).

**"Contains" on a state stack**, expanded in place: for each frame from 0 while below top (unsigned), true
when the frame's node index equals the one asked for.

### 0.6 The code stack (one static object)

The object is at 0x00824C5C (it holds no data itself). The top count is at 0x00824C88 and there are 16
entries of 8 bytes at 0x00824C90: +0 the type (1 integer, 2 float, 3 truth value, 4 text pointer), +4 the
value. An index below zero counts from the top (index + top). Helpers already done in the repository, all
`this` = 0x00824C5C: 0x0053B930 set top; 0x0053B940 pop *n*; 0x0053B950 push text; 0x0053B980 push integer;
0x0053B9B0 push float; 0x0053B9E0 push truth value (one byte passed in a full 32-bit slot); 0x0053BA10 push a
copy of entry *i*; 0x0053BA50 entry as text; 0x0053BAD0 entry as integer; 0x0053BB50 entry as float. The
float 0.0 used below is at 0x0072F994.

### 0.7 `AICommandSequencer` (0x5D0 bytes)

- +0x20 the character's handle; +0x24 the sequence name (64 bytes).
- +0x64: thirty command records of 0x10 bytes: +0 the command pointer, +4 the on-error kind, +8 the retry
  count byte, +0xC the index of its first modifier (byte), +0xD the index of its first wait (byte).
- +0x244: sixty modifier pointers; +0x334: forty wait pointers.
- The backup: +0x3D4 the old name (64 bytes), +0x414 the old record (0x10 bytes), +0x424 the old modifiers
  (60 pointers), +0x514 the old waits (40 pointers).
- +0x5B4 the start time; +0x5B8 the current id; +0x5BC the backed-up id.
- Bytes: +0x5C0 command count, +0x5C1 modifier count, +0x5C2 wait count, +0x5C3 current command, +0x5C4 next
  command (signed, −1 none), +0x5C6 executing, +0x5C7 the command has begun, +0x5C8 a task is running,
  +0x5C9 must wait for a task to end, +0x5CA advance, +0x5CB error, +0x5CC abort, +0x5CD use the backup,
  +0x5CE a run is queued.
- Static allocator object at 0x00824D10. Done helpers used: 0x0053F9C0 the current record (SPEC-065),
  0x0053FA10 the next record, 0x0053FAB0 the current modifiers (count through a pointer), 0x0053FE20 "should
  this error abort", 0x0053FFE0 clear the backup. `Abort` is at 0x00541B70.

A **wait** has a virtual slot +4 "is met" (sequencer, character), +0x08 "end" (used in §26); +4 of the wait
object is its kind (1 "and with the next", 11 "invert the next"), +8 the command to go to when met.
A **command** has slot +0xC "end" (sequencer, character); a **modifier** has slot +0xC "end". Slot 0 of
command and modifier is the deleting destructor.

**Record lookup**, where expanded in place: when neither "executing" (+0x5C6) nor "a task is running"
(+0x5C8) is set, null. Otherwise, with the backup flag (+0x5CD) set, +0x414; without it, the record at +0x64
+ 0x10 × current command when the current command (signed byte) is at least 0 and below the command count
(signed byte compare), else null. The game tests the backup flag a second time after the range test (always
clear there) and tests the record for null before using it.

## 1. 0x00537CE0: make the task for a task node

`this` is the tree; two arguments (the character, the node pointer); callee cleans up (8 bytes). Returns the
new task.

1. Find the character's task group: 0x00443A30 with (the group id at +0xDC of the character, 0), caller
   cleans up. Cast the result with `__RTDynamicCast` from `ScriptObject` (descriptor 0x007B8C70) to
   `GameGroup` (descriptor 0x007BBE3C), offset 0 and "not a reference" 0. The group pointer is kept in the
   stack slot the prologue made by pushing ecx.
2. The class index is the 16-bit value at +0x12 of the node; the class record is task-class array + 8 ×
   index.
3. The game pushes the four arguments of the second cast first (0, the `ScriptObject` descriptor, the
   `ConsoleObject` descriptor 0x007BBD38, 0), then calls 0x00495740 with the record's class hash (caller
   cleans up) to make an object from the hash, pushes that result and calls `__RTDynamicCast` (cast from
   `ConsoleObject` to `ScriptObject`). The result is the task.
4. When the record's text offset is not −1: 0x004453D0 on the task with ("scriptClass" at 0x0073BB18, 0, the
   text data + offset).
5. The task's virtual slot +0x1C (no arguments). Then the group's virtual slot +0x74 with the task.
6. 0x0050D520 on the task with the character.
7. Store the task's id (+0x10) into the execution state's task-id array at the class index. Return the task.

## 2. 0x00537DE0: tree constructor

`this` is the new tree; three arguments (key low word, key high word, data record); callee cleans up 12
bytes. Has an exception frame (handler 0x007133D8).

1. Store the high word at +4, the low word at +0 and the record at +8.
2. Make a `ScopedHeap` local with heap 10 (frame state 0).
3. Make the node bit field: the count is the 16-bit node count (+0x10 of the record); words = (count + 31) >> 5;
   `OperatorNew` with words × 4 + 4; store the count at +0 of the new block and zero the words (a string
   store of zeros, only when words is above 0). Store the block at +0x0C. The game makes this inline, not
   through a call.
4. The same for the task-class count (+0x1C of the record), stored at +0x10.
5. Store null at +0x14. Frame state −1, then `~ScopedHeap` on the local. Return `this`.

## 3. 0x00537EC0: copy a state stack

`this` is the target, one argument (the source); callee cleans up 4 bytes. The same function is used for
copy-making and assignment. Copy the 32-bit top, then copy the four 16-bit entries one at a time in a loop
of four. Return `this`.

## 4. 0x00537F40: the object an attribute is read from

No `this`; three arguments (character, kind, node); callee cleans up 12 bytes. A jump table at 0x00537FB0
over kinds 0 to 7; a kind above 7 (unsigned) returns null.

- 0: the character.
- 1: the behaviour (0x00574010 on the character).
- 2: 0x00537F00 with (character, node).
- 3, 4, 5: 0x005759B0 on the character with two arguments, a type (1, 2 and 3 respectively) and then 1.
- 6: null.
- 7: the player, the pointer stored at 0x00825A78.

## 5. 0x00537FD0: the common parent of two state stacks

`this` is the tree; a hidden result pointer, then two stack pointers (first, second); callee cleans up 12
bytes. Returns the result pointer.

1. When either stack has top 0: the result gets top 1 and entry 0 = 0xFFFF; its other three entries are
   copied from an uninitialised local. Return.
2. Count the leading frames the two stacks share: start at 0; while the count is below first.top − 1 and
   below second.top − 1 (both unsigned compares) and the entries at the count are equal, add 1. The game
   keeps the count in the stack slot of the second argument.
3. Node A = first stack's entry at the count; node B = second stack's entry at the count (B kept in an
   argument slot).
4. Clear every word of the node bit field (inline, see §0.1).
5. From A, walk to each parent in turn (while not 0xFFFF), setting its bit.
6. From B, walk to each parent in turn: the first one whose bit is set is the common parent; when the walk
   reaches 0xFFFF, the parent is 0xFFFF.
7. A 12-byte local: its four entries copied from the first stack, its top = the count; entry[count] = the
   parent; then the result gets top = count + 1 and the local's four entries.

## 6. 0x00538180: enter a new current state

`this` is the tree; two arguments (character, the new stack); callee cleans up 8 bytes.

1. The leaf node = node array + 0x14 × the new stack's last entry.
2. Copy the new stack into the execution state's current stack (+4), with §3.
3. Store the game time at +0 of the execution state.
4. When the leaf's type is 1 (task):
   - store 16-bit 0 at +0x4DA of the behaviour (0x00574010 on the character);
   - the task is `LookUpHandle` on the stored id for the leaf's class; when null, make it with §1
     (character, leaf);
   - the task's virtual slot +0x78 (assume);
   - store the task's id (+0x10) at +0xE0 of the character.

## 7. 0x00538370: `RunDecisionTreeCode`, the tree-code interpreter

`this` is the tree; six arguments (character, code index, "the state has just begun" byte in a 32-bit slot,
recursion depth, node pointer, state stack pointer); callee cleans up 24 bytes. Returns a truth value. Has
an exception frame (handler 0x0071345E) and 0x174 bytes of locals.

### 7.1 Frame and loop

1. Set the code stack's top to 0 (0x0053B930 with 0). The tree pointer is kept in a stack local.
2. The code pointer: the 16-bit offset at index *code index* of the offset array (+0 of the data record),
   times 4, added to the code base (+4 of the data record).
3. The behaviour (0x00574010 on the character) is kept in a stack local.
4. A function static at 0x00824C7C, guard word 0x00824C80 bit 1: made the first time as 0x004920B0 with
   ("ECDTRegister_TreeCmdSeq" at 0x00744CF4, 0), caller cleans up; frame state 0 while it is made, −1 after.
5. *n* = the first code word; the instruction words follow it. A result byte (stack local) starts false; the
   instruction counter starts at 0.
6. When *n* is at most 0 (signed), return false.
7. Loop: the opcode is the word at the counter. Above 169 (unsigned) it does nothing; otherwise a jump table
   at 0x0053AA44 picks the body. Most bodies end at the **step** (0x0053AA12): counter + 1, and loop while the
   counter is below *n* (signed). Some end at the **pop-then-step** (0x0053AA06): pop 1 entry, then the step.
8. After the loop, return the result byte.

"The operand" below is the word after the opcode; reading it first moves the counter on by one. "Entry −1"
is the top entry, "entry −2" the one under it. Every push of a truth value passes one byte in a 32-bit
argument slot.

### 7.2 Cases 0 to 33

- **0, equal.** Equality test (§17) with (−2, −1), result saved in a byte local; pop 2; push that byte as a
  truth value. Case 3 jumps into this body after its own test.
- **1, not equal.** The same test; pop 2; push true when the test gave false.
- **2, below.** §18 with (−2, −1) ("entry −2 is below entry −1"), byte local; pop 2; push it. Case 5 jumps
  into this body after its own test.
- **3, at most.** §19 with (−2, −1), then case 0's pop and push.
- **4, above.** §18 with (−1, −2); pop 2; push it.
- **5, at least.** §19 with (−1, −2), then case 2's pop and push.
- **6, and.** Truth value of entry −1 (§16), kept in a register; truth value of entry −2, kept in a byte
  local; pop 2; push true when both are true, otherwise jump to a shared "push false" body at 0x0053A4CA.
- **7, or.** The same two reads and pop 2; push false when both are false, otherwise push true.
- **8, not.** Truth value of entry −1; pop 1; push its inverse.
- **9, jump.** The counter becomes the operand − 1 (the step then adds 1).
- **10.** Move to the operand; truth value of entry −1; when true, counter = operand − 1. Then pop-then-step.
- **11.** As 10, but the jump is taken when the value is false.
- **12, 13.** As 10 and 11 but ending at the plain step (no pop).
- **14, add.** f1 = entry −1 as a float, f2 = entry −2 as a float (each saved to a float local in that call
  order); pop 2; push f2 + f1 (the game loads f2 first and adds f1).
- **15, subtract.** The same reads; push f2 − f1.
- **16, multiply.** Push f2 × f1. **17, divide.** Push f2 ÷ f1.
- **18, negate.** Entry −1 as a float; pop 1; push its negation.
- **19, drop.** The jump table points straight at pop-then-step.
- **20.** Push a copy of the entry whose index is the operand (0x0053BA10).
- **21.** Push the operand as an integer. **22.** Push the operand's 32 bits as a float.
- **23.** Push text: the text data (+0x18 of the data record) + the operand.
- **24.** Push a truth value: the operand is not 0.
- **25, bit test.** bit = the operand; v = entry −1 as an integer; pop 1; push the integer v AND (1 shifted
  left by bit).
- **26, return.** The result byte = truth value of entry −1; pop 1; counter = *n* − 1, so the loop ends.
- **27.** Push the "state has just begun" argument as a truth value. **28.** Push its inverse.
- **29.** Push the recursion-depth argument as an integer.
- **30, "this recursion node is on the given stack below a frame".** In the game:
  1. *x* = the node argument's index (0x00537C60 on the tree with the node), zero-extended.
  2. A position starts at 0. While the **instruction counter** is below the stack argument's top (signed),
     compare the stack's entry 0 with *x*; when equal, position = −1 and stop; else add 1 to the
     instruction counter and repeat. (The game walks the interpreter's own counter and always reads entry
     0; the material shows the same slip. A writer matching the game must leave the counter moved on.)
  3. When the position equals the top, position − 1.
  4. *y* = the 16-bit value at stack + 4 + 2 × position (for position −1 this is the upper half of the top
     field).
  5. Push true when the execution state's current stack contains *y* (§0.5, expanded in place), else false,
     each through a byte local pushed as a 32-bit value.
- **31.** Push a float: (game time − the execution state's start time), converted from a signed integer.
- **32.** Push the execution state's byte at +0x1C ("the task left last finished") as a truth value.
- **33.** Push as an integer the result of 0x0063F7B0 (no arguments).

### 7.3 Things for cases 34 to 169 seen while reading the frame

None of cases 0 to 33 reads the function static of step 4 or the behaviour local of step 3; later cases do.
Case 169 (0x0053A9FA) reads entry −1 as text and then falls into pop-then-step. Cases 151, 154 and 168 go
straight to the step (they do nothing). Cases 47 and 48 share one body.

### 7.4 Cases 34 to 169: not yet written

The bodies are listed here so the next page can pick them up. "Bytes" is the distance to the next body in
address order, a size hint only (shared tails are not counted).

| Case | Body at | Bytes to the next body | Note |
| ---: | :--- | ---: | :--- |
| 34 | 0x00538A00 | 44 |  |
| 35 | 0x00538A2C | 21 |  |
| 36 | 0x00538A41 | 31 |  |
| 37 | 0x00538A60 | 35 |  |
| 38 | 0x00538A83 | 6 |  |
| 39 | 0x00538A89 | 21 |  |
| 40 | 0x00538A9E | 6 |  |
| 41 | 0x00538AA4 | 49 |  |
| 42 | 0x00538AD5 | 21 |  |
| 43 | 0x00538AEA | 45 |  |
| 44 | 0x00538B17 | 45 |  |
| 45 | 0x00538B44 | 33 |  |
| 46 | 0x00538B65 | 73 |  |
| 47 | 0x00538BAE | 37 | same body as case 48 |
| 48 | 0x00538BAE | 37 | same body as case 47 |
| 49 | 0x00538BD3 | 96 |  |
| 50 | 0x00538C33 | 103 |  |
| 51 | 0x00538C9A | 86 |  |
| 52 | 0x00538CF0 | 109 |  |
| 53 | 0x00538D5D | 98 |  |
| 54 | 0x00538DBF | 118 |  |
| 55 | 0x00538E35 | 107 |  |
| 56 | 0x00538EA0 | 124 |  |
| 57 | 0x00538F1C | 54 |  |
| 58 | 0x00538F52 | 61 |  |
| 59 | 0x00538F8F | 47 |  |
| 60 | 0x00538FBE | 67 |  |
| 61 | 0x00539001 | 39 |  |
| 62 | 0x00539028 | 57 |  |
| 63 | 0x00539061 | 36 |  |
| 64 | 0x00539085 | 40 |  |
| 65 | 0x005390AD | 40 |  |
| 66 | 0x005390D5 | 78 |  |
| 67 | 0x00539123 | 46 |  |
| 68 | 0x00539151 | 14 |  |
| 69 | 0x0053915F | 45 |  |
| 70 | 0x0053918C | 35 |  |
| 71 | 0x005391AF | 63 |  |
| 72 | 0x005391EE | 90 |  |
| 73 | 0x00539248 | 62 |  |
| 74 | 0x00539286 | 66 |  |
| 75 | 0x005392C8 | 117 |  |
| 76 | 0x0053933D | 25 |  |
| 77 | 0x00539356 | 47 |  |
| 78 | 0x00539385 | 32 |  |
| 79 | 0x005393A5 | 47 |  |
| 80 | 0x005393D4 | 68 |  |
| 81 | 0x00539418 | 47 |  |
| 82 | 0x00539447 | 47 |  |
| 83 | 0x00539476 | 68 |  |
| 84 | 0x005394BA | 43 |  |
| 85 | 0x005394E5 | 40 |  |
| 86 | 0x0053950D | 129 |  |
| 87 | 0x0053958E | 94 |  |
| 88 | 0x005395EC | 239 |  |
| 89 | 0x005396DB | 57 |  |
| 90 | 0x00539714 | 25 |  |
| 91 | 0x0053972D | 40 |  |
| 92 | 0x00539755 | 76 |  |
| 93 | 0x005397A1 | 83 |  |
| 94 | 0x005397F4 | 57 |  |
| 95 | 0x0053982D | 57 |  |
| 96 | 0x005398A6 | 114 |  |
| 97 | 0x00539866 | 64 |  |
| 98 | 0x00539918 | 109 |  |
| 99 | 0x00539985 | 111 |  |
| 100 | 0x005399F4 | 111 |  |
| 101 | 0x00539A63 | 94 |  |
| 102 | 0x00539AC1 | 10 |  |
| 103 | 0x00539ACB | 30 |  |
| 104 | 0x00539AE9 | 49 |  |
| 105 | 0x00539B1A | 96 |  |
| 106 | 0x00539B7A | 96 |  |
| 107 | 0x00539BDA | 96 |  |
| 108 | 0x00539C3A | 102 |  |
| 109 | 0x00539CA0 | 27 |  |
| 110 | 0x00539CBB | 22 |  |
| 111 | 0x00539CD1 | 60 |  |
| 112 | 0x00539D0D | 33 |  |
| 113 | 0x00539D2E | 57 |  |
| 114 | 0x00539D67 | 53 |  |
| 115 | 0x00539D9C | 14 |  |
| 116 | 0x00539DAA | 162 |  |
| 117 | 0x00539E4C | 162 |  |
| 118 | 0x00539EEE | 90 |  |
| 119 | 0x00539F48 | 63 |  |
| 120 | 0x00539F87 | 63 |  |
| 121 | 0x00539FC6 | 19 |  |
| 122 | 0x00539FD9 | 14 |  |
| 123 | 0x00539FE7 | 48 |  |
| 124 | 0x0053A017 | 73 |  |
| 125 | 0x0053A060 | 80 |  |
| 126 | 0x0053A2BC | 36 |  |
| 127 | 0x0053A6BE | 19 |  |
| 128 | 0x0053A0B0 | 25 |  |
| 129 | 0x0053A0C9 | 18 |  |
| 130 | 0x0053A0DB | 37 |  |
| 131 | 0x0053A100 | 154 |  |
| 132 | 0x0053A19A | 18 |  |
| 133 | 0x0053A1AC | 231 |  |
| 134 | 0x0053A293 | 16 |  |
| 135 | 0x0053A2A3 | 25 |  |
| 136 | 0x0053A2E0 | 64 |  |
| 137 | 0x0053A320 | 35 |  |
| 138 | 0x0053A343 | 43 |  |
| 139 | 0x0053A36E | 47 |  |
| 140 | 0x0053A39D | 157 |  |
| 141 | 0x0053A43A | 47 |  |
| 142 | 0x0053A469 | 48 |  |
| 143 | 0x0053A499 | 67 |  |
| 144 | 0x0053A4DC | 24 |  |
| 145 | 0x0053A4F4 | 74 |  |
| 146 | 0x0053A53E | 131 |  |
| 147 | 0x0053A5C1 | 40 |  |
| 148 | 0x0053A5E9 | 95 |  |
| 149 | 0x0053A648 | 64 |  |
| 150 | 0x0053A688 | 28 |  |
| 151 | 0x0053AA12 | — | none (goes straight to the step) |
| 152 | 0x0053A6A4 | 17 |  |
| 153 | 0x0053A6B5 | 9 |  |
| 154 | 0x0053AA12 | — | none (goes straight to the step) |
| 155 | 0x0053A6D1 | 66 |  |
| 156 | 0x0053A713 | 45 |  |
| 157 | 0x0053A740 | 43 |  |
| 158 | 0x0053A76B | 43 |  |
| 159 | 0x0053A796 | 91 |  |
| 160 | 0x0053A7F1 | 135 |  |
| 161 | 0x0053A878 | 21 |  |
| 162 | 0x0053A88D | 29 |  |
| 163 | 0x0053A8AA | 48 |  |
| 164 | 0x0053A8DA | 28 |  |
| 165 | 0x0053A8F6 | 31 |  |
| 166 | 0x0053A915 | 31 |  |
| 167 | 0x0053A934 | 198 |  |
| 168 | 0x0053AA12 | — | none (goes straight to the step) |
| 169 | 0x0053A9FA | 12 |  |

## 8. 0x0053AD60: leave the current state

`this` is the tree; two arguments (character, "the task finished" byte); callee cleans up 8 bytes.

1. When the current stack's top is not 0:
   - store the "finished" byte at +0x1C of the execution state;
   - the leaf = node array + 0x14 × the current stack's last entry;
   - when the leaf's type is 1, call 0x00572560 on the character (no arguments);
   - when the leaf's leaving code (+8) is not 0xFFFF: the game pushes the stack (the current stack) and the
     node first, then works out the depth with the call 0x00537CA0 (tree, top − 1) on that stack, then
     pushes depth, 0 and the code index and calls §7 with (character, leaving code, 0, depth, leaf, current
     stack).
2. In every case: copy the current stack into the left stack (+0x10) with §3; set the current top to 0;
   store −1 at +0 (start time) of the execution state.

## 9. 0x0053AE10: run the leaving codes up to the common parent

`this` is the tree; three arguments (character, the left stack, the common-parent stack); callee cleans up
12 bytes.

1. pos = left.top − 1. Loop while pos is at least common.top − 1 (signed):
   1. cur = the left stack's entry at pos; when pos is left.top − 1, cur = cur's parent instead (the leaf's
      own leaving code already ran in §8).
   2. The stop node: when pos is common.top − 1, the common stack's last entry; else when pos is above 0, the
      parent of the node the previous frame's link leads to (node[node[entry[pos − 1]].+0x12].parent); else
      0xFFFF.
   3. depth = the count of type-2 nodes among the left stack's entries below pos (expanded in place).
   4. While cur is not the stop node: when cur's leaving code is not 0xFFFF, call §7 with (character, leaving
      code, 0, depth, cur's node pointer, the left stack); cur = cur's parent.
   5. pos − 1.

## 10. 0x0053AFD0: set capacity of a 32-bit dynamic array (N)

Not in the material, from the game alone. A member of the engine's dynamic-array template for 32-bit
elements (begin, end, capacity end), called only from 0x0053B5C0 (not on this list) for the task-id array.
When the new capacity equals the old one it does nothing; otherwise it allocates with `radMemoryAlloc` (heap
10, new capacity × 4), copies the smaller of the new capacity and the old element count (skipping when the
block is null, in which case both counts become 0), frees the old block with 0x006DC430 (10, block) when
there was one, and stores the new begin, end and capacity end. Build it from the template.

## 11. 0x0053B060: the invariants of a node and its parents

`this` is the tree; six arguments (character, a node index read as 16 bits, a stop index compared as 32
bits, "just begun", depth, the update time); callee cleans up 24 bytes. Returns a truth value.

1. When the node's parent is not the stop index, call this function on the parent with the same other
   arguments; when that gives false, return false.
2. When the node's invariant code (+0x0A) is not 0xFFFF, return §7 with (character, invariant code,
   "just begun", depth, the node pointer, the execution state's current stack). Otherwise return true.

The update-time argument is passed on but not used.

## 12. 0x0053B0E0: walk the tree for the heaviest choice

`this` is the tree; eight arguments (character, node pointer, the new stack, the heaviest stack, a pointer
to the heaviest weight (16 bits), link depth, recursion depth, update time); callee cleans up 32 bytes.

1. For a node of type 2 or 1: when its index (expanded in place, §0.5) is on the execution state's current
   stack (expanded "contains"), skip both checks in step 2.
2. Otherwise: when its precondition code (+0x0C) is not 0xFFFF, run §7 with (character, precondition, 0,
   recursion depth, node, the new stack); false → return. Then the same with the invariant code (+0x0A).
3. By type:
   - **0, choice:** child = +0x10; while child is not 0xFFFF: call this function on node array + 0x14 ×
     child with the same other arguments, then child = that child's +2 (next sibling).
   - **1, task:** task = 0x00537F00 (a call) with (character, node). When the task-weight bit for the class
     (+0x12) is set, weight = the task's +0x28 and go straight to the comparison below. Otherwise: call
     0x0050D590 on the task with the 16-bit heaviest weight (zero-extended); when it gives true, call the
     task's virtual slot +0x80 (its return value is not used), else store 0 at the task's +0x28; set the
     class's bit with the call 0x0040A2A0 on the bit field; weight = the task's +0x28; when both the weight
     and the node's 16-bit +0x10 are not 0, weight = the node's +0x10; store the weight at the task's +0x28.
     Then the comparison below.
   - **2, recursion:** weight = the node's 16-bit +0x10, zero-extended.
   - **The comparison** (types 1 and 2): when weight is above 0 and above the heaviest weight (the 16-bit
     value zero-extended; both signed 32-bit compares): heaviest.top = link depth; heaviest.entry[link depth] = the
     node's index (0x00537C60); heaviest.top + 1; *heaviest weight = weight.
   - **3, link:** copy the heaviest stack into a 12-byte local with §3; local.top = link depth; local.entry
     [link depth] = the node's index (call); local.top + 1. Call this function on node array + 0x14 × the
     node's +0x12, with link depth + 1 and the local in place of the heaviest stack. When local.top is above
     link depth + 1 (unsigned), copy the local back into the heaviest stack with §3.

## 13. 0x0053B350: run the entering codes (recursive)

`this` is the tree; four arguments (character, new stack, common-parent stack, level); callee cleans up 16
bytes.

1. When level is above new.top − common.top (signed), return.
2. Call this function with level + 1 first.
3. pos = new.top − level − 1. The root: common's last entry when pos is common.top − 1; else when pos is
   above 0, the parent of the node the previous frame's link leads to; else 0xFFFF.
4. depth = the call 0x00537CA0 (tree, pos) on the new stack.
5. 0x0053ACF0 with (character, node pointer of new.entry[pos], new stack, root, depth).

## 14. 0x0053B480: make a decision

`this` is the tree; a hidden result pointer, then (character, update time); callee cleans up 12 bytes.

Locals: a 16-bit heaviest weight; a new stack (top and four entries); a heaviest stack (top and four
entries).

1. new.top = 0. Loop:
   1. root = the static root node when new.top is 0, else the node the last frame's link leads to
      (node[node[entry[top − 1]].+0x12]).
   2. depth = 0 when new.top is 0, else (count of type-2 entries below top − 1, expanded) + 1.
   3. Push the eight arguments, then store 0 into the heaviest top and the heaviest weight, then call §12
      with (character, root, &new, &heaviest, &weight, 0, depth, update time).
   4. When heaviest.top is 0, leave the loop.
   5. Append each heaviest entry to new (signed loop); when the new leaf's type is 1, leave the loop;
      otherwise repeat.
2. When new equals the execution state's current stack (same top and same entries), set new.top = 0.
3. Copy new to the result.

## 15. 0x0053B650: evaluate (once per update)

`this` is the tree; two arguments (character, update time); callee cleans up 8 bytes.

1. Store the execution state (behaviour +0x4A8) at +0x14 of the tree.
2. Clear every word of the task-weight bit field (expanded).
3. For each frame of the current stack, in order: stop = the parent of the node the previous frame's link
   leads to (0xFFFF for frame 0); depth counted in place; call §11 with (character, the frame's node,
   stop, 1, depth, update time). On false: §8 with (character, 0) and leave the loop.
4. Behaviour (getter called again) +0x571 = 1.
5. When the current stack is not empty and its leaf is a task node: task by id, or made with §1. When
   0x0050D590 on it with 0 gives true, call its slot +0x80 (return value not used), else store 0 at +0x28;
   weight = +0x28, the node's +0x10 overriding as in §12, stored back at +0x28; when the weight is 0, §8
   with (character, 1); otherwise set the class's bit (expanded in place, unlike §12).
6. Make a decision (§14) into a local; then +0x571 = 0.
7. When the new top is not 0:
   - when the current stack is not empty, §8 with (character, 0);
   - §5 with (left stack, new) into a second local (the common parent);
   - when the left stack is not empty, §9 with (character, left stack, common);
   - set the left top to 0 (the store comes after the argument pushes of the next call);
   - §13 with (character, &new, &common, 0); then §6 with (character, &new).
8. Finally, when the current stack is not empty and its leaf is a task node: task by id or made with §1;
   its virtual slot +0x84 (execute).

## 16. 0x0053BB90: an entry as a truth value

`this` is the code stack; one argument (index); callee cleans up 4 bytes. A negative index has the top added
once. By the entry's type: 3 → its value byte; 1 → the integer is not 0; 2 → the 0.0 constant (0x0072F994)
is loaded first and compared with the float, giving true unless they are equal (an unordered result counts
as true); 4 → `_stricmp` (0x0072F244, caller cleans up) of the text with "true" (0x0073BB10) gives 0; any
other type → false.

## 17. 0x0053BC20: two entries are equal

`this` is the code stack; two arguments (index 1, index 2); callee cleans up 8 bytes. The top is read once
and added to each negative index.

1. Type tests, in this order: type 1 is 2, type 2 is 2 (either → the float path); type 1 is 1, type 2 is 1
   (either → the integer path); type 1 is 3, type 2 is 3 (either → the truth path); otherwise the text path.
2. **Float path:** each side is read as a float in place (the negative-index adjustment applied again: a
   float as is, an integer converted, anything else 0.0), side 1 first; equal floats give true (an unordered
   result gives false).
3. **Integer path:** 0x0053BAD0 on index 2 first, then on index 1; true when equal.
4. **Truth path:** §16 on index 1, then on index 2; true when the two bytes are equal.
5. **Text path:** `_stricmp` of the two entries' texts (side 1, side 2) gives 0.

## 18. 0x0053BD60: one entry is below another

`this` is the code stack; two arguments (index 1, index 2); callee cleans up 8 bytes. The top is read once.
Both indices are adjusted, and then each is adjusted again where it is read (harmless, since an adjusted
index is no longer negative). Side 1 as a float (float as is, integer converted with a signed load, else
0.0), then side 2 the same. True when side 1 is below side 2; equal or unordered gives false.

## 19. 0x0053BE00: one entry is at most another

The same as §18 in every step, except that true is given when side 1 is below or equal to side 2 (an
unordered result gives false).

## 20. 0x0053D2C0: sequencer reset

`this` is the sequencer; no arguments. Has an exception frame (handler 0x007134D8).

1. A scoped-allocator local made with 0x0043C800 from the static allocator object at 0x00824D10 (frame
   state 0).
2. Command, modifier and wait counts (+0x5C0, +0x5C1, +0x5C2) = 0.
3. For each of the 30 records: when the command is not null, its virtual slot 0 with 1 (delete), then null
   it; on-error kind = 1; the retries byte, the first-modifier byte and the first-wait byte = 0xFF.
4. For each of the 60 modifiers: when not null, slot 0 with 1, then null.
5. For each of the 40 waits: when not null, plain `OperatorDelete` (caller cleans up; no destructor runs),
   then null.
6. Frame state −1; 0x0043C820 on the local (restores the allocator).

## 21. 0x0053FA50: the current command

`this` is the sequencer; no arguments. Record lookup in place (§0.7); null record gives null; otherwise the
record's first word (the command pointer).

## 22. 0x0053FCB0: the current waits and their count

`this` is the sequencer; one argument (pointer to a 32-bit count); callee cleans up 4 bytes. Returns a
pointer to the first of the waits.

1. Record lookup in place. When the record is null, or its first-wait byte is 0xFF: count = 0, return null.
2. With the backup flag set: count the leading non-null pointers among the 40 old waits at +0x514 (the game
   tests five at a time, giving at most 40); store the count; return +0x514.
3. Otherwise: next = 0x0053FA10 (the next record). Count = (next's first-wait byte when next is not null,
   else the wait count byte) − this record's first-wait byte (all signed bytes). Return +0x334 + 4 × this
   record's first-wait byte.

## 23. 0x0053FE90: back up the current command

`this` is the sequencer; no arguments.

1. 0x006DF640 (caller cleans up) with (+0x3D4, +0x24, 0x40): copy the name into the old name.
2. Record lookup in place. The game copies the four words of the record to +0x414 and stores null in the
   record's first word without testing the record for null.
3. Modifiers: 0x0053FAB0 with two pointers to locals (first index, end index) gives the modifier array; each
   pointer from first to end (signed) is moved, in order, to +0x424 onward and nulled in the array. When
   (end − first) is below 60, a null is stored after the last one moved.
4. Waits: §22 with a count local; each of the count pointers is moved to +0x514 onward and nulled; when the
   count is below 40, a null after the last.
5. +0x5BC = +0x5B8; +0x5CD = 1.

## 24. 0x005418A0: is the current command done

`this` is the sequencer; no arguments. Returns a truth value.

1. The character = `LookUpHandle` on +0x20. The waits = §22 with a count local.
2. Locals: next = −1; done = false; "and" = false; "invert" = false (kept in a register).
3. For each wait in order (index signed, while below the count):
   - when its kind (+4) is 1: "and" = true, go on to the next wait;
   - when its kind is 11: "invert" = true, go on to the next wait;
   - otherwise: met = its virtual slot +4 with (sequencer, character); when "invert", met = not met.
   - When met: if "and" is set and done is false, nothing; if "and" is set and done is true, or "and" is not
     set and done is true, next = the wait's +8 only when next is still −1; if neither, next = the wait's +8.
   - Then: with "and" set, done = done and met; without it, done = done or met. Clear "and" and "invert".
4. When done is true and the next-command byte (+0x5C4) is below 0 (signed): when next is below 0, store
   0xFF; otherwise store next, limited to at most 127.
5. Return done.

## 25. 0x00541CD0: `AICommandSequencer::Execute`

`this` is the sequencer; no arguments.

1. The character = `LookUpHandle` on +0x20. When 0x00572C30 on it is true (dead), tail-jump to `Abort`.
2. When +0x5C9 is set, store 1 at +0x5CE (queued) and return.
3. When the command count (signed byte) is at most 0, return.
4. Store 0 into +0x5C3, +0x5C7, +0x5CA, +0x5CB, +0x5CC (in that order); +0x5C4 = 0xFF; +0x5C6 = 1; +0x5B4 =
   game time.
5. The character again (`LookUpHandle`). The name (+0x24) is pushed before the branch, shared by both calls.
   When 0x004444E0 on the character with 0x1B is true: 0x00492520 (caller cleans up) with (character, 2,
   "OnCommandSequenceStarted" at 0x0073A418, name). Otherwise the character's virtual slot +0x118 with the
   name.

## 26. 0x00541D90: end the run of a command

`this` is the sequencer; two arguments (error, abort) as bytes in 32-bit slots; callee cleans up 8 bytes.

1. The character = `LookUpHandle` on +0x20.
2. When the command has begun (+0x5C7):
   - the record (0x0053F9C0); its command's virtual slot +0xC with (sequencer, character);
   - the modifiers (0x0053FAB0 with two index locals): each from first to end, slot +0xC with (sequencer,
     character);
   - the waits (§22): each, slot +8 with (sequencer, character);
   - the character again (`LookUpHandle`); 0x00542360 with (character, 0), caller cleans up, and when not
     null its slot +0x88; then 0x00542540 with (character, 0) and when not null its slot +0x88. (The game
     has this cleanup in place.)
   - +0x5C7 = 0; when error is set and abort is not, abort = 0x0053FE20 (stored into the abort argument).
3. Reached the end = error clear, next (+0x5C4) below 0 (signed) and the current command equals the command
   count − 1 (signed bytes). +0x5CB = 0.
4. When neither abort nor the end: return.
5. +0x5C6 = 0, +0x5CA = 0. The name: with the backup flag, the old name (+0x3D4), then 0x0053FFE0 and
   +0x5CD = 0; else +0x24.
6. When aborted: when 0x004444E0 on the character with 0x1D is true: the error text = 0x004C0610 (error) is
   made first, then the current-command text = 0x004C0CE0 (current command, signed byte), then 0x00492520
   with (character, 4, "OnCommandSequenceAborted" at 0x0073A3E0, name, current text, error text); otherwise
   the character's slot +0x120 with (name, current command, error), the error being pushed before the
   branch.
7. Otherwise (the end): when 0x004444E0 with 0x1C is true, 0x00492520 with (`LookUpHandle` on +0x20 again,
   2, "OnCommandSequenceCompleted" at 0x0073A3FC, name); otherwise slot +0x11C with the name.
8. When queued (+0x5CE): clear it, call `Execute`, return. Otherwise, when not executing (+0x5C6), call §20.

## 27. What to check first when building

- **Partial interpreter.** §7 is written for its frame and cases 0 to 33 only; the other bodies are listed
  in §7.4. Keep the jump-table order (0 to 169) and the two exits (plain step and pop-then-step).
- **Case 30 of §7.** The game steps the interpreter's own counter while searching and reads the stack's
  upper half of the top field when the search succeeds; match it, do not tidy it.
- **Operand order.** Add, subtract, multiply and divide load entry −2's value first; the integer path of §17
  reads index 2 before index 1; §26 makes the error text before the command text.
- **Expanded in place against called.** §8 and §13 call 0x00537CA0 for the recursion depth; §9, §14 and §15
  count it in place. §12 sets the weight bit with a call; §15 sets it in place. 0x00537C60 is called in §7
  and §12, but the node index is expanded in §12's first test.
- **Return values ignored.** The weight slot (+0x80) of a task returns nothing the game uses; the weight is
  read back from the task's +0x28.
- **Waits are freed without a destructor** in §20; commands and modifiers through slot 0.
- **No null test** on the record in §23.
- **Owners.** §10 is the engine container template, not decision-tree code. 0x00574010 and 0x006DC430 are
  registered under wrong names in the repository; call them by address until renamed.
