# SPEC-099: core layer: the Win32 drive, the drive's service, the cement library, the DirectInput controllers, string append and the two Doug Lea allocators, 27 functions

Written by a reading session (examiner), separate from the writing session.
**Outside material: the leaked 2003 development tree of *The Simpsons: Hit & Run*, on the founder's computer
(marked `hnr-src-2003`).** Read for this page: the core library's file layer (the Win32 drive, the drive base,
the cement library), its DirectInput controller file, its string file, its object files and its Doug Lea heap
file. Every step below was then read again in the PC 1.00.2 game at the addresses given and says what the
game does; where the game and the 2003 source differ, the game is described and the difference is stated.
No scratch compiles; nothing here is confirmed by a match. No name from the 2003 tree appears below: names
are the repository's, Scarface's own run-time type names, Windows import names in the game, or addresses.

Earlier pages this one builds on and does not repeat: SPEC-014 §1 and §5.4 (the allocator is Doug Lea's malloc
2.7.0 with five engine changes; Xbox addresses), SPEC-023 §4.2 (the PC allocator's member layout, its seven
globals, its "make current" member and its two get-memory members, compiled and verified).

## Triage of the list

| Address | Size | Class | Verdict | Section |
| :--- | ---: | :--- | :--- | :--- |
| 0x006E74F0 | 221 | `core::Win32Drive` | explained | §1.2 |
| 0x006E75D0 | 150 | `core::Win32Drive` | explained | §1.3 |
| 0x006E7670 | 186 | `core::Win32Drive` | explained | §1.4 |
| 0x006E7730 | 116 | `core::Win32Drive` | explained | §1.5 |
| 0x006E77D0 | 220 | `core::Win32Drive` | explained, with differences | §1.6 |
| 0x006E7AB0 | 178 | `core::Win32Drive` | explained | §1.7 |
| 0x006E7C00 | 140 | `core::Win32Drive` | explained | §1.8 |
| 0x006E6590 | 257 | `core::Drive` | explained, with differences | §2.1 |
| 0x006E6030 | 61 | filed under `core::IRefCount`; it is `core::Drive`'s destructor | explained | §2.2 |
| 0x006E6A80 | 194 | `core::CementLibrary` | changed; written up from the game | §3.1 |
| 0x006E6BE0 | 419 | `core::CementLibrary` | changed; written up from the game | §3.2 |
| 0x006DD7B0 | 1,187 | `core::ControllerDirectInput` | explained, with differences | §4.1 |
| 0x006DE200 | 272 | `core::ControllerDirectInput` | explained, with differences | §4.2 |
| 0x006DE3C0 | 393 | `core::ControllerSystemDirectInput` | explained, with differences | §4.3 |
| 0x006E02B0 | 293 | `core::String` | explained | §5 |
| 0x006E07C0 | 366 | `core::MemoryDlAllocator` | changed; written up from the game | §6.1 |
| 0x006E0940 | 159 | `core::MemoryDlAllocator` | no counterpart; written up from the game | §6.2 |
| 0x006E0BB0 | 200 | `core::MemoryDlAllocator` | changed; written up from the game (SPEC-023 §4.2 has a short note) | §6.3 |
| 0x006E0D40 | 1,149 | `core::MemoryDlAllocator` | public library (SPEC-014 §1, §5.4) | §6.4 |
| 0x006E1430 | 331 | `core::MemoryDlAllocator` | public library (SPEC-014 §1, §5.4) | §6.4 |
| 0x006E1B90 | 344 | `core::MemorySmallDlAllocator` | no counterpart; written up from the game | §7.2 |
| 0x006E1E00 | 229 | `core::MemorySmallDlAllocator` | no counterpart; written up from the game | §7.3 |
| 0x006E21D0 | 167 | `core::MemorySmallDlAllocator` | no counterpart; written up from the game | §7.4 |
| 0x006E3060 | 151 | `core::MemorySmallDlAllocator` | no counterpart; written up from the game | §7.4 |
| 0x006E2280 | 232 | `core::MemorySmallDlAllocator` | public library, Scarface's compact variant | §7.5 |
| 0x006E2370 | 2,613 | `core::MemorySmallDlAllocator` | public library, Scarface's compact variant | §7.5 |
| 0x006E3100 | 482 | `core::MemorySmallDlAllocator` | public library, Scarface's compact variant | §7.5 |

Counts: 13 explained and written up; 9 changed or without a counterpart, written up from the game; 5 public
library.

---------------------------------------------------------------------------------------------------

## 0. Things many of these functions use

- **The current-allocator global** is the `int` at 0x007F5A70. The base of every core object copies it into
  the object at +0x08 when constructed, and a destructor's base part stores the object's +0x08 back into it.
  The "new with an allocator" expression is, expanded in place: store the allocator in that global, then
  `radMemoryAlloc` (0x006DC390, caller cleans up) with (allocator, size), then the constructor when the
  result is not null, else null.
- 0x006DC430 (caller cleans up) frees with (allocator, pointer). 0x006DC3E0 allocates aligned with
  (allocator, size, alignment); 0x006DC450 frees aligned with (allocator, pointer).
- `radMemoryRoundUp` (0x006DEBB0, caller cleans up) takes (value, alignment).
- The drive's status results are numbers: 0 failed, 1 complete. The drive's error numbers, as far as these
  functions show them: 0 none, 1 file not found, 2 the device is not ready, 3 wrong disk, 4 no device,
  5 not formatted, 6 unrecognised volume, 7 disk full, 8 any other failure, 11 not a DOS disk.

---------------------------------------------------------------------------------------------------

## 1. `core::Win32Drive`

Bases, from the game's type information: `core::Drive` at +0 (with `core::IRefCount`), `core::Object` at +4,
`core::SafeRefCount` at +0xC. Tables 0x0077233C (+0), 0x00772330 (+4), 0x00772320 (+0xC). Size 0x110: the
factory at 0x006E7DE0 allocates 0x110 bytes with the "new with an allocator" expression of §0.

### 1.1 Members these functions use

| Offset | Type | Purpose |
| :--- | :--- | :--- |
| +0x78 | `int` | media record: state; 0 when the volume answered, 4 when not |
| +0x7C | unsigned | media record: free space in bytes |
| +0x80 | unsigned | media record: free files |
| +0x84 | unsigned | media record: sector size |
| +0x88 | 65 characters | media record: volume name |
| +0xCC | `int` | the drive's last error (a base member) |
| +0xD0 | pointer | the drive thread (a base member) |
| +0xD4 | unsigned | capability bits; bit 0x01 is "can be written" |
| +0xD8 | unsigned | the error mode Windows had before |
| +0xDC | unsigned | open files |
| +0xE0 | 17 characters | drive name |
| +0xF4 | unsigned | serial number |
| +0xF8 | 0x18 bytes | the lock, an object embedded in the drive |

A directory-information record has an `int` kind at +0x00 (0 a file, 1 a directory, 2 no more entries) and
the name, 257 characters, at +0x04.

### 1.2 0x006E74F0: read the volume's information

No arguments; returns the volume's serial number. No exception frame. Five locals in a frame of 0x20
bytes: a 4-character drive text, the serial number, and three 64-bit counters.

1. The drive name (+0xE0) is copied into the 4-character local with a string copy expanded in place, and a
   backslash is appended with a string append expanded in place (the end is found by a scan and the two
   bytes at 0x0077239C are stored there).
2. `GetVolumeInformationA` with (the local, the address of +0x88, 0x41, the address of the serial local, 0,
   0, 0, 0).
3. When it succeeds: the byte at +0xC8 (the last of the volume name) is set to 0; +0x78 is set to 0; +0xCC
   is set to 0. Then `GetDiskFreeSpaceExA` with (the local, and the addresses of three 64-bit counters:
   free to the caller, total, total free). When the high half of "free to the caller" is not 0, +0x7C is
   0xFFFFFFFF; otherwise it is the low half.
4. When it fails: the serial local is 0; +0x78 and +0xCC are both set to 4; +0x7C is 0; the first byte of
   +0x88 is 0.
5. +0x84 is set to 0x200 and +0x80 to (+0x7C shifted right by 9). The division by the sector size is
   folded; the game stores +0x80 after +0x84 but works the value out first.
6. Return the serial local.

*Difference from 2003:* the two stores to +0xCC are new.

### 1.3 0x006E75D0: build a full path

Arguments (file name, output text, output size); the callee removes them. No result. Locals: a 257-character
buffer and a `char*` initialised to null, in a frame of 0x108 bytes.

1. A local length is the string length of the drive name (+0xE0), expanded in place.
2. The drive name is copied into the buffer (string copy in place).
3. `strncpy` (the import at 0x0072F204) with (the buffer plus the length, the file name, 0x100 minus the
   length). The byte at index 0x100 of the buffer is set to 0.
4. `GetFullPathNameA` with (the buffer, the output size minus 1, the output text, the address of the
   `char*` local).
5. The byte at (output size minus 1) of the output text is set to 0.

### 1.4 0x006E7670: `core::Win32Drive::TranslateError`

One argument, a Windows error number; the callee removes it; returns the drive's error number. It does not
use `this`. A `switch`; the compiler made a byte table for 0 to 21 and compares for the rest.

| Windows error | Result |
| :--- | :--- |
| 0 | 0 |
| 2, 3, 15 | 1 |
| 34, 17 | 3 |
| 21 | 2 |
| 11, 27 | 5 |
| 112 | 7 |
| 1005 | 6 |
| 26 | 11 |
| 1167 | 4 |
| anything else | 8 |

The source's order of cases is the order of the rows.

### 1.5 0x006E7730: `core::Win32Drive::TranslateDirInfo`

Arguments (directory-information record, find-data record, pointer to the search handle); the callee removes
them; returns an error number.

1. When the handle pointed to is −1: the Windows error is fetched with `GetLastError`. When it is 18 or 2
   (tested in that order): the first byte of the record's name is set to 0, the kind is set to 2, and 0 is
   returned. Otherwise the result of §1.4 on that error is returned.
2. Otherwise: `strncpy` with (the record's name, the find-data's file name at +0x2C, 0x100); the byte at
   +0x104 of the record is set to 0; the kind is (the low byte of the find-data's attribute word, read as a byte and widened without sign, shifted right by 4, and 1),
   which is 1 for a directory and 0 for a file — the source has an if and an else, the game has no branch.
   Return 0.

### 1.6 0x006E77D0: the constructor

Arguments (drive name, allocator); the callee removes them; returns `this`. No exception frame.

1. `core::Drive::Drive`. The three tables. +0xDC is set to 0 and +0xF4 to 0.
2. 0x006DEC00, no arguments (result not used).
3. `SetErrorMode` with 0x8001; the result is stored at +0xD8.
4. 0x006DF050 (caller cleans up) with the address of the lock (+0xF8).
5. The drive thread: the "new with an allocator" expression of §0 with 0xC0 bytes and
   `core::DriveThread::DriveThread` with (the address of the lock, the allocator). The result is stored at
   +0xD0.
6. `strncpy` with (+0xE0, the drive name, 16); the byte at +0xF0 is set to 0.
7. `GetDriveTypeA` with the drive name. When it is 5, +0xD4 is 0x26. Otherwise +0xD4 is 0x37 when it is 2 and
   0x33 when it is not; the game has no branch for this second choice.

*Differences from 2003:* the lock was a separate object created through a pointer and the allocator; here it
is embedded and step 4 takes only its address. Step 2 is new.

### 1.7 0x006E7AB0: write to a file (slot 15)

Nine arguments, removed by the callee: (handle, file name, buffered state, position, data, byte count,
pointer to the count written, pointer to the file's size, memory space). Returns a status. Arguments 2, 3
and 9 are not used.

1. When bit 0x01 of +0xD4 is clear, return 0.
2. When (position plus byte count) is greater than the size pointed to (an unsigned compare): `SetFilePointer` with (handle, that
   sum, 0, 0), then `SetEndOfFile` with the handle.
3. `SetFilePointer` with (handle, position, 0, 0). When its result equals the position: `WriteFile` with
   (handle, data, byte count, the pointer to the count written, 0); when that is not zero: the size pointed
   to takes `GetFileSize` with (handle, 0); +0xCC is set to 0; return 1.
4. Otherwise +0xCC takes §1.4 of `GetLastError`, and 0 is returned.

The address of `SetFilePointer` is loaded into a register once and both calls go through it. `this` is
saved in the function's one stack slot (made by a push of a register) and read back from there for the
stores to +0xCC.

### 1.8 0x006E7C00: find the next directory entry (slot 21)

Arguments (pointer to the search handle, directory-information record); the callee removes them; returns a
status. Locals: a find-data record and one handle, in a frame of 0x144 bytes.

1. When the handle pointed to is −1: +0xCC is set to 1 and 0 is returned.
2. `FindNextFileA` with (that handle, the address of the find-data local).
3. When it fails, a local handle is set to −1 and §1.5 is called with (the record, the find-data, the
   address of the local handle). When it succeeds, §1.5 is called with (the record, the find-data, the
   handle pointer argument). The game has one call with two ways of pushing the arguments.
4. +0xCC takes the result. Return 1 when +0xCC is 0, else 0 (the member is read back for the test).

---------------------------------------------------------------------------------------------------

## 2. `core::Drive`

Tables 0x00772204 (+0), 0x007721F8 (+4), 0x007721E8 (+0xC). The part at +0xC is the lock interface: its
slot 0 locks and its slot 1 unlocks.

### 2.1 0x006E6590: service the finished callbacks (slot 4)

No arguments, no result, no exception frame. SPEC-014 §3 has a one-line role for the Xbox twin (0x2AC8C0).
Members used: +0x50 head of the list of finished callback requests; +0x54 its tail; +0x64 the error
callback; +0x68 a value given with it; +0x6C a bool "in error"; +0x70 an object pointer; +0x75 a bool "the
error callback is running"; +0xCC the last error. A request's next pointer is at +0x04 of the request.

1. A local **thread** is 0x006DF3A0 (no arguments), the running thread.
2. Lock.
3. Two locals: a pointer to a request pointer, starting at the address of +0x50, and an "end" request,
   starting at null. While the request pointed to is not null:
   - when 0x006DF720 on the request with the thread is true: the request is taken as a local; the pointed-to
     pointer takes the request's next; unlock; the request's virtual slot 7 (+0x1C), no arguments; lock; the
     request is deleted (its virtual slot 0 with 1);
   - otherwise: the end local takes the request; a second local takes the request's next, and the pointer
     is made to point at that local.
4. +0x54 takes the end local.
5. When "in error" equals 1 and the error callback is not null, and +0x75 is false:
   - +0x75 becomes true; unlock;
   - a value is formed by two virtual calls on the object at +0x70: its slot 5 (+0x14) with +0x68, and then
     its slot 6 (+0x18) with that result;
   - the error callback's slot 0 is called with (+0xCC, the drive's name from this object's virtual slot 5
     (+0x14), the value);
   - 0x006E6250 on `this` with the callback's result;
   - +0x75 becomes false.
6. In every other case: unlock.

*Differences from 2003:* the 2003 code also required the running thread to be the thread registered with
the error callback, and chose between two values for the callback's third argument with a test for null.
Neither test is in the game; the third argument is formed as in step 5.

### 2.2 0x006E6030: `core::Drive`'s destructor

No arguments. The source body is empty in a release build; what the game has is the compiler's:

1. The three tables of `core::Drive`.
2. 0x006E68F0 on the member at +0x14 (its list of cement libraries).
3. The base parts, expanded in place: the `core::SafeRefCount` table (0x007721D8) at +0xC; the
   current-allocator global takes +0x08; the `core::BaseObject` table (0x00736074) at +4; the
   `core::IRefCount` table (0x0073523C) at +0.

---------------------------------------------------------------------------------------------------

## 3. `core::CementLibrary`

The 2003 class has the same skeleton (a drive, a data file, a status, a completion callback, a step number
passed back through the file's completion callback), but Scarface's library file has another layout and the
steps differ, so both functions are described from the game.

Tables 0x007722F4 (+0), 0x007722DC (+4), 0x007722D4 (+8), 0x007722C4 (+0x10). Members used, from the start
of the object: +0x0C the object's allocator; +0x18 the drive; +0x1C the data file; +0x20 the status
(0 pending, 1 ready, 2 error); +0x24 a header record of 0x3C bytes read from the file; +0x48 a file position
and +0x4C a byte count, both inside that header; +0x58 a count inside it; +0x60 the entry buffer; +0x6C the
completion callback and +0x70 its value; +0x74 a bool; +0x78 the allocator of the entry buffer.

The data file's virtual slots used: +0x04 release; +0x10 read (buffer, size, a third value 1); +0x18 set
position; +0x44 (one value); +0x48 cancel; +0x4C add a completion callback (callback interface, value);
+0x5C last error; +0x60 is open; +0x7C (one bool).

### 3.1 0x006E6A80: the destructor

1. The four tables.
2. When the status is 0: the data file's cancel (+0x48).
3. Otherwise, when the status is 1:
   - when +0x58 is greater than 0 (unsigned): a record R is 0x006E6420 on the drive (no arguments). When the `int` at
     +0x34 of R is 1: 0x006DC450 with (the word at +0x38 of R, the word at +0x2C of R), and +0x2C and +0x30
     of R are set to 0. Then +0x34 of R goes down by 1.
   - 0x006E6410 on the drive with `this`.
4. The data file is released (slot 1) and its pointer set to null; then the same for the drive.
5. When the entry buffer (+0x60) is not null: 0x006DC450 with (+0x78, the buffer).
6. The base parts in place: the `core::SafeRefCount` table at +0x10; the current-allocator global takes
   +0x0C; the `core::BaseObject` table at +8; the `core::IRefCount` table at +4 and at +0.

### 3.2 0x006E6BE0: the file's completion callback (slot 4 of the table at +4)

Called on the part at +4 of the object; one argument, the step number; the callee removes it. Offsets below
are from the start of the object. "Finish with status S" means 0x006E67D0 on the object with S, except in
step 1 where it is expanded in place.

1. When the status is 1: the status becomes 2; when the completion callback is not null, its slot 4 (+0x10)
   is called with +0x70, it is released (slot 1), and +0x6C and +0x70 are set to null. Return.
2. **Step 0.** When the file's "is open" is false: finish with status 2. Otherwise: the file's slot +0x7C
   with true; set position with 0; read with (the address of +0x24, 0x3C, 1); add a completion callback with
   (this object as the callback interface, 1).
3. **Step 1.** When the file's last error is not 0, return (the status is not changed). When 0x006E6790 on
   the object (a bool, the header check) is false: finish with status 2. Otherwise: +0x60 takes 0x006DC3E0
   with (+0x78, +0x4C, 16); set position with +0x48; read with (+0x60, +0x4C, 1); add a completion callback
   with (this object, 2).
4. **Step 2.**
   - When the bool +0x74 is true: when the file's "is open" is false, finish with status 2; else when
     0x006E6790 is false, finish with status 2; else go on.
   - When it is false: when the file's last error is not 0, finish with status 2; else go on.
   - Going on: the file's slot +0x7C with false. When +0x58 is greater than 0: 0x006E6A40 is called on the
     record 0x006E6420 returns for the drive, with (the object's allocator +0x0C, the result of the file's
     slot +0x44 called with 16). Then 0x006E6400 on the drive with the object, and finish with status 1.
5. Any other step number: return.

The callback interface passed to "add a completion callback" is the part at +4 of the object, formed with
the null-checked conversion from the object pointer.

---------------------------------------------------------------------------------------------------

## 4. The DirectInput controllers

The 2003 file has both classes, declared and defined in one source file with every member function inside
the class body. Scarface keeps the flow but has replaced the object-list members by intrusive lists, has no
timer objects, and has dropped the steering-wheel case.

Globals of the file: the one system object, a pointer at 0x0085AE78; the system's allocator, an `int` at
0x0085AE7C; a bool at 0x0085AE80, true only while a keyboard's objects are being enumerated.

### 4.1 0x006DD7B0: `core::ControllerDirectInput`'s constructor

Arguments (pointer to a device-instance record of 0x244 bytes, a DirectInput interface pointer passed by
value as a counted reference); the callee removes them; returns `this`. No exception frame; 0x30 bytes of
locals.

Members: +0x08 allocator and +0x0C reference count (bases); +0x10 input buffer size; +0x14 input buffer;
+0x18 the device-instance record (0x244 bytes); +0x25C the DirectInput interface; +0x260 the device;
+0x264, +0x268, +0x26C the list of input points (first, a second word, count); +0x270, +0x274, +0x278 the
list of output points (the same three); +0x27C the location text, a `core::String` reference. An input
point's next pointer is at +0x174 of the point; an output point's is at +0x19C.

On the device (a COM interface; every call pushes the device first): slot 3 of the DirectInput interface
creates a device; on the device, slot 4 enumerates objects, slot 5 gets a property, slot 6 sets a property,
slot 7 acquires, slot 8 un-acquires, slot 9 reads the device state, slot 11 sets the data format, slot 13
sets the cooperative level.

1. Base parts in place: the interface table and the `core::Object` table; +0x08 takes the
   current-allocator global; the `core::RefCount` table at +4; +0x0C is 0. Then this class's tables
   0x00771854 (+0) and 0x0077184C (+4). +0x10 and +0x14 are 0. +0x25C takes the interface argument, and
   when it is not null a reference is added (its slot 1).
2. The eight words +0x260 to +0x27C are set to 0. The record at +0x18 is zeroed (0x91 words).
3. Everything else runs only when +0x25C and the record argument are both not null.
4. The record is copied to +0x18 (0x91 words). The interface's slot 3 with (the interface, the address of
   the identifier at +0x04 of the record argument, the address of +0x260, 0).
5. Everything else runs only when the device (+0x260) is not null.
6. The keyboard bool takes "the device-class text equals "Keyboard"": the text comes from
   `core::ControllerDirectInput::GetTypeString` (0x006DCC90) and the two are compared over 9 bytes by a
   compare expanded in place. The device's slot 4 with (the device, the function 0x006DD670, `this`, 0).
   The keyboard bool is set to false. When the result is negative, go to step 17.
7. A data-format record of six words is zeroed and filled: size 0x18; object size 0x10; flags 2 when the
   device-class text equals "Mouse" (6 bytes) and 1 when it does not; data size four times the input-point
   count (+0x26C); object count that count; and an array of (count times 16) bytes from `radMemoryAlloc`
   with allocator 1.
8. For each input point from +0x264, following +0x174, with a counter of byte offsets starting at 0 and
   going up by 4: in the array entry, the first word is 0; the second word is the offset; the fourth word
   is 0; the third word is 0 and then takes the point's virtual slot 13 (+0x34). The array pointer is read
   from the record for every store. The offset counter is kept in the stack slot of the first argument
   (the record pointer, which is dead by then), not in a register or a new local; the same slot held the
   device pointer in step 6 and holds the "exclusive" bool in step 12 and the text pointer in step 13.
9. The device's slot 11 with (the device, the address of the data-format record). When the result is not
   negative: +0x14 takes `radMemoryAlloc` with (the system's allocator, the data size), and +0x10 takes the
   data size.
10. The array is freed: 0x006DC430 with (1, the array).
11. A local counted reference to the platform object: 0x006DF490 (no arguments). When it is null, go to
    step 14. Otherwise a reference is added (its slot 0).
12. A local bool **exclusive** is whether the output-point count (+0x278) is greater than 0. When the
    device-class text is not "Mouse" and exclusive is false: the device's slot 13 with (the device, the
    platform's slot 4 (+0x10), 6); when its result is not negative, go on to step 13. In every other case,
    and when that call failed: the device's slot 13 with (the device, the platform's slot 4, 5); when its
    result is negative, go to step 14.
13. - When the output-point count is greater than 0: a property record of five words (0x14, 0x10, 0, 0, 0)
      and the device's slot 6 with (the device, 9, the record's address).
    - `radStringCreate` with (the address of +0x27C, the system's allocator). When +0x27C is not null:
      - when the device-class text equals "Joystick" (9 bytes): a second property record (0x14, 0x10, 0, 0;
        its fifth word is not written); the device's slot 5 with (the device, 15, the record's address);
        the text's slot 17 (+0x44) with "Joystick"; then, when the property call's result is not negative,
        the text's slot 15 (+0x3C) with the record's fifth word, otherwise the text's slot 17 with "?";
      - else when it equals "Mouse" (6 bytes): slot 17 with "Mouse0";
      - else when it equals "Keyboard" (9 bytes): slot 17 with "Keyboard0";
      - else: slot 17 with "Unknown Location".
    - `core::ControllerDirectInput::iSetBufferTime` (0x006DCDD0) on `this` with (32, 16), called directly.
14. The device's slot 7 is called again and again while its result is 0x80070005.
15. A local array of (count times 4) bytes from `radMemoryAlloc` with allocator 1. The device's slot 9 with
    (the device, count times 4, the array). When the result is not negative: for each input point, with an
    offset going up by 4 from 0, the point's virtual slot 14 (+0x38) with (the offset, the array's word at
    that offset).
16. For each output point from +0x270, following +0x19C: its virtual slot 8 (+0x20) with the device. The
    array is freed (0x006DC430 with (1, the array)). The local platform reference is released (its slot 1)
    when not null.
17. The interface argument is released when not null (its slot 2). Return `this`.

*Differences from 2003:* no list objects are created (the lists are the six words above); a mouse always
takes the second cooperative-level call; there is no steering-wheel text; the local platform reference
lives to the end of step 16.

### 4.2 0x006DE200: `core::ControllerDirectInput`'s destructor

1. The two tables.
2. The list of input points is emptied in place: when the first is not null, each point is released (its
   slot 1) after its next pointer (+0x174) has been read; then +0x264, +0x268 and +0x26C are set to 0.
3. The same for the output points, following +0x19C; then +0x270, +0x274 and +0x278 are set to 0.
4. When the device is not null: its slot 8 with the device.
5. When the input buffer (+0x14) is not null: 0x006DC430 with (the system's allocator, the buffer), and
   +0x14 is set to null.
6. Member destructors, each "when not null: set the member to null, then release": the location text
   (+0x27C, slot 1), the device (+0x260, its slot 2), the DirectInput interface (+0x25C, its slot 2).
7. Base parts in place: the current-allocator global takes +0x08; the `core::BaseObject` table at +4; the
   `core::IRefCount` table at +0.

*Difference from 2003:* steps 2 and 3 are new (the 2003 lists were objects that released themselves).

### 4.3 0x006DE3C0: `core::ControllerSystemDirectInput`'s constructor

Arguments (a connection-change callback, an allocator); the callee removes them; returns `this`. No exception
frame.

Members: +0x08 allocator; +0x0C reference count; +0x14 a bool "the client uses virtual time"; +0x18 a time
adjustment; +0x1C the event buffer time in milliseconds; +0x20 the connection-change callback; +0x24 the
DirectInput interface; +0x28 the first controller and +0x2C a second word of that list; +0x30 the capture
interval in milliseconds. A controller's next pointer is at +0x280 of the controller.

1. Base parts in place, with the reference count set to 1; tables 0x007718B8 (+0) and 0x007718B0 (+4).
2. +0x14 false; +0x18 0; +0x1C 16; +0x20, +0x24, +0x28 and +0x2C null.
3. 0x006DEC00 (no arguments). `CoInitialize` with 0.
4. The system-object global takes `this`; the allocator global takes the allocator argument.
5. A local counted reference to the platform object (0x006DF490). When it is null, return `this`.
   Otherwise a reference is added (its slot 0).
6. `CoCreateInstance` with (the class identifier at 0x0077477C, 0, 1, the interface identifier at
   0x0077476C, the address of +0x24). When the result is not negative: the interface's slot 7 (+0x1C) with
   (the interface, the platform's slot 5 (+0x14), 0x800).
7. When +0x24 is not null: its slot 4 (+0x10) with (the interface, 0, the function 0x006DE310, `this`, 1).
8. When the callback argument is not null and +0x20 is null, +0x20 takes the callback.
9. 0x006DCD40 on `this` with (0, 0), called directly.
10. "Set the buffer time" with 0, expanded in place: +0x14 false; this object's virtual slot 8 (+0x20) with
    (0, 0); +0x1C becomes 16; a local takes +0x30 — which nothing has written yet; for each controller from
    +0x28, following +0x280, its virtual slot 18 (+0x48) with (+0x1C read again, the local).
11. "Set the capture rate" with 10, expanded in place: +0x30 becomes 10; when +0x14 is true, this object's
    virtual slot 7 (+0x1C) with +0x1C.
12. When the callback argument is not null: for each controller from +0x28, the callback's slot 0 with the
    controller.
13. The platform reference is released (its slot 1). Return `this`.

*Differences from 2003:* no timer list and no timer are created; the capture interval is a member; the
controller list is intrusive; step 8 is one test and one store.

---------------------------------------------------------------------------------------------------

## 5. 0x006E02B0: `core::String`, append text (slot 17)

One argument, a `const char*`; the callee removes it. Members: +0x08 allocator; +0x10 the buffer; +0x14 one
word holding the reserved size in its low 31 bits and "is null" in its top bit. The game reads and writes
that word in the shapes the compiler gives for two bit-fields in one word (the top bit is read by a shift
right of 31 and a test of bit 0; the size is written by an exclusive-or, a mask with 0x7FFFFFFF and a second
exclusive-or; the top bit is cleared by a byte "and" with 0x7F at +0x17).

1. When the argument is null, return.
2. When "is null" is set: this object's virtual slot 7 (+0x1C, copy text) with the argument, and return.
3. A local **needed** is the string length of the argument plus the string length of the buffer plus 1
   (both lengths in place, the argument's first).
4. When needed is greater than this object's virtual slot 24 (+0x60, the reserved size), compared
   unsigned:
   - the size bits take needed;
   - a new buffer from `radMemoryAlloc` with (+0x08, the reserved size from a second call of slot 24);
   - the old buffer is copied into it (string copy in place) and the argument is appended (string append in
     place: a length, a scan for the end, a block copy);
   - 0x006DC430 with (+0x08, the old buffer);
   - "is null" is cleared, and +0x10 takes the new buffer.
5. Otherwise: the argument is appended to the buffer in place, and "is null" is cleared.

*Difference from 2003:* the free takes the allocator as well as the pointer.

---------------------------------------------------------------------------------------------------

## 6. `core::MemoryDlAllocator`

Table 0x00771AD4 (+0): slot 4 is get-memory 0x006E0C80 and slot 7 aligned get-memory 0x006E13B0 (both in
SPEC-023 §4.2); slots 5 and 8 are free-memory 0x006E0BB0; slot 11 is 0x006E0940. Table 0x00771AC8 at +4.
Members and the seven globals are as SPEC-023 §4.2 gives them; this page adds +0x0C (the break word's
starting value), +0x38 and +0x39 (two bools from the constructor), +0x3C (set to 0), +0x40 (an `int` from the
constructor) and +0x44 (a bool "start the heap state at once").

The 2003 class is a small wrapper: its constructor took a size or a block and zeroed a state structure held
inside the object. Scarface's constructor and its reset are different code, so §6.1 to §6.3 are from the
game.

**The reset block.** Three functions contain the same statements, called "the reset block" below:

1. The state block S is +0x24. Its second word (the pointer to the fast bins) is kept in a local, S is
   zeroed (0x114 words, 0x450 bytes), and the second word is put back.
2. The fast bins (the block that S's second word points to, read again from S) are zeroed: (+0x20 times 4)
   bytes, with the general inline form (words, then the last bytes).
3. When +0x44 is true: the "make current" member of SPEC-023 §4.2; 0x006E0680 (caller cleans up) with S;
   then the first word of S becomes ((itself and 2) or 9).

### 6.1 0x006E07C0: the constructor

Nine arguments, removed by the callee; returns `this`. No exception frame. In order: a bool (to +0x38), an
`int` (to +0x40), a bool (to +0x39), the start of the memory, its size, a sixth argument that is not read,
an alignment, a bool (to +0x44) and a bool (to +0x45).

1. Base parts in place: the `core::IMemoryAllocator` table and the `core::Object` table; +0x08 takes the
   current-allocator global. Then this class's two tables.
2. +0x40, +0x38 and +0x39 from the arguments; +0x28, +0x2C and +0x30 are 0; +0x44 and +0x45 from the
   arguments; +0x3C is 0.
3. The alignment (+0x34): when the argument is greater than 8 (unsigned), the argument; otherwise 8.
4. +0x18 takes the size; +0x14 takes the start plus the size; the global 0x0085CD50 takes the alignment;
   +0x10 takes the start.
5. The number of fast bins (+0x20), from the alignment A: a mask is the complement of (A minus 1); a least
   chunk size is ((A plus 15) and the mask); a padded size is (A plus 0x53); when the padded size is not
   less than the least chunk size, the value is (the padded size and the mask), otherwise it is the least
   chunk size; +0x20 is (the value shifted right by 3) minus 1. This is the public allocator's
   fast-bin-count formula for a request of 80 bytes with the alignment taken at run time.
6. Four `radMemoryRoundUp` calls, each with 8 as the alignment: S is the start rounded up; the fast bins
   are (S plus 0x450) rounded up and rounded up again; the first break is (the fast bins plus +0x20 times
   4) rounded up. The eight arguments are removed from the stack together.
7. +0x24 takes S; S is zeroed (0x114 words); S's second word takes the fast bins; the fast bins are zeroed
   as in the reset block.
8. +0x0C and the break word (+0x1C) take the first break.
9. When +0x44 is true: the "make current" member in place; 0x006E0680 with S; the first word of S becomes
   ((itself and 2) or 9).

### 6.2 0x006E0940: reset the heap (slot 11)

No arguments. The break word (+0x1C) takes +0x0C; the reset block; then +0x28, +0x2C and +0x30 are set
to 0.

### 6.3 0x006E0BB0: free memory (slots 5 and 8)

One argument, the block; the callee removes it.

1. When the block is null, return.
2. The "make current" member in place.
3. "Bytes in use" (+0x2C) goes down by the word just before the block with its two low bits cleared.
4. 0x006E0AD0 (caller cleans up) with the block.
5. The count (+0x28) goes down by 1. When it has reached 0: the break word takes +0x0C, then the reset
   block — with one difference in shape: here step 3 of the block calls the out-of-line copy of "make
   current" (0x006E0780 on `this`) and then reads S back from the global 0x0085CD3C.

*Difference from 2003:* 2003 had only steps 1, 2 and 4 and the decrement.

### 6.4 0x006E0D40 and 0x006E1430

These are the public allocator's allocate (one argument, the size) and aligned allocate (alignment, size),
both `__cdecl`, with the engine's changes that SPEC-014 §5.4 lists (Xbox twins 0x28ED30 and 0x28F460). They
come from the public source compiled with those changes, not from this page. Facts read on PC: the state
pointer is the global 0x0085CD3C; the allocate calls 0x006E0680 in three places and 0x006E11C0 once; the
aligned allocate calls 0x006E0D40 twice and 0x006E0AD0 twice.

---------------------------------------------------------------------------------------------------

## 7. `core::MemorySmallDlAllocator`

Nothing in the 2003 tree corresponds to this class. It is a second copy of the same allocator in which
chunk sizes and chunk links are 16-bit values, so its heap can be at most 256 KB. Its wrapper members are
the twins of §6 and of SPEC-023 §4.2, with their own globals and their own copies of the public functions.

Table 0x00771B24 (+0): slot 4 get-memory 0x006E21D0; slots 5 and 8 free-memory 0x006E1E00; slot 7 aligned
get-memory 0x006E3060. Table 0x00771B18 at +4. The members have the same offsets as §6.

### 7.1 What differs from §6

- **Globals**, in data order: 0x0085CD58 state pointer; 0x0085CD5C start; 0x0085CD60 size; 0x0085CD64 end;
  0x0085CD68 pointer to the break word; 0x0085CD6C alignment (+0x34); 0x0085CD70 (+0x20). "Make current" is
  the same seven assignments to these; its out-of-line copy is 0x006E1B50.
- **The state block** is 0x250 bytes (0x94 words), and the number of fast bins (+0x20) is the constant 11.
- **The helpers**: 0x006E1820 initialises the state (in place of 0x006E0680); 0x006E1EF0 is the public
  free (in place of 0x006E0AD0).
- **The size of a block**, an inline helper used wherever §6 reads the word before the block: the 16-bit
  value W at the block minus 2 is read. When W is 0 the size word is 0. Otherwise V is (W minus 1) as a
  16-bit value, and the size word is ((V shifted right by 1) times 8) or (V and 1). As in §6 the two low
  bits are then cleared.
- **A link** between chunks is a 16-bit value too: 0 is null; otherwise the chunk is at (the start global
  plus four times the value, minus 4).

### 7.2 0x006E1B90: the constructor

The same nine arguments and the same steps as §6.1, with these differences: step 5 is the single store of
11 to +0x20; in step 4 the game stores +0x18, then +0x10, then +0x14, then the global 0x0085CD6C; in step 6
the fast bins are (S plus 0x250); S is zeroed with 0x94 words; step 9 uses the globals and the initialiser
of §7.1.

### 7.3 0x006E1E00: free memory (slots 5 and 8)

The same as §6.3 with: the size helper of §7.1 in step 3; 0x006E1EF0 in step 4; 0x94 words in the reset
block; 0x006E1B50, the global 0x0085CD58 and 0x006E1820 at the end.

### 7.4 0x006E21D0 and 0x006E3060: get memory and aligned get memory (slots 4 and 7)

The same source shape as SPEC-023 §4.2's two members.

- **0x006E21D0** (one argument, the size): "make current"; the block is 0x006E2370 with the size; when it
  is not null: "bytes in use" (+0x2C) goes up by the size helper's value with its two low bits cleared; the
  high-water mark (+0x30) becomes "bytes in use" when that is greater than the mark, otherwise it keeps its
  value; the count (+0x28) goes up by 1; and when +0x45 is false, 0x006E2280 is called with the block and
  its result dropped. Return the block.
- **0x006E3060** (size, alignment): the same with 0x006E3100 called with (alignment, size), and without the
  last call.

### 7.5 0x006E2370, 0x006E3100 and 0x006E2280

The public allocator's allocate, aligned allocate and "usable size" functions, all `__cdecl`, in the compact
variant of §7.1: where the public source reads or writes a chunk's size or a link, the game has the 16-bit
forms above, partly through small helpers that are already matched (0x006E1680, 0x006E16B0, 0x006E16D0,
0x006E1700, 0x006E1730, 0x006E1750, 0x006E1780). Facts read in the game:

- 0x006E2370 rejects a request of 0xFFFFFFF0 or more, pads a request as (request plus 11) with the low
  three bits cleared and a least value of 8, and treats sizes below 0x1F8 as small-bin sizes.
- 0x006E3100 hands an alignment of 8 or less straight to 0x006E2370; otherwise an alignment with more than
  one bit set is rounded up to the next single-bit value, counting up from 16 by doubling.
- 0x006E2280 returns 0 for a null block; otherwise the block's size with the two low bits cleared, minus 8
  when bit 1 of the size word is set, or minus 4 when the next chunk's size word has bit 0 set, and 0
  otherwise. The next chunk's 16-bit value is read at (the block, plus the size word with only bit 0
  cleared, minus 2). The size helper is expanded five times.

These three are to be built from the public source with the compact accessors, not from the 2003 tree,
which has no such variant.

---------------------------------------------------------------------------------------------------

## 8. What to check first when building

- §1 is the closest copy: seven functions whose statements are one-to-one with what the game does. The
  class's other members are already matched, so the layout in §1.1 can be checked against them.
- §4.1 is long but has one shape throughout: nested "when not null" and "when not negative" blocks, each
  ending at the same two places (steps 14 and 17).
- §4.3 step 10 reads +0x30 before anything has written it; that is what the game does.
- §6 and §7: the reset block and "make current" are inline members; SPEC-023 §4.2 says how the seven
  globals have to be declared for the store order to come out.
- §3: the two functions are in the cement library's own file; the callback interface is a base at +4, so
  §3.2 is entered with the adjusted pointer.
