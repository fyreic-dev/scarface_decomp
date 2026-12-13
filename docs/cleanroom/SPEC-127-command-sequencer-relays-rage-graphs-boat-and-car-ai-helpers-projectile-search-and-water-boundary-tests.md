# SPEC-127: command sequencer relays, rage-mode graphs, boat and car AI helpers, incoming-projectile search and water boundary tests

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the command sequencer and its helper
file, the rage-mode graph animation, the boat, car and helicopter AI behaviours, the call-for-boat task, the
vehicle AI base, the traffic intersection object, and the water files: shallow water, docks and the water
manager). Every step below was read again in the PC 1.00.2 game at the address given and says what the game
does. No code was compiled for this page; nothing here is confirmed by a match.

These 29 functions had no class in the class map and no page mentioned them. Members are given by offset. "Kept
in an argument's slot" means the compiler stores a local into the stack slot of an argument it no longer needs;
a build has to land the same reuse to match.

| § | Address | Size | Real owner | What it is | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1 | 0x00541FC0 | 280 | `AICommandSequencer` | relay "consider this task" to the current command and its modifiers | S, written |
| 2 | 0x005420E0 | 286 | `AICommandSequencer` | relay "task ended" to the current command and its modifiers | S, written |
| 3 | 0x00542200 | 348 | `AICommandSequencer` | per-frame update (called from the character, 0x00578650) | S, written |
| 4 | 0x005428C0 | 110 | sequencer helper file (free function) | give the character's enemy-car task its target | S, written |
| 5 | 0x00547EF0 | 535 | `RageModeGraphAnim` | start: find the graphs and save the screen settings | S, written |
| 6 | 0x00547BA0 | 134 | `RageModeGraphAnim` | stop: put the saved screen settings back | S, written |
| 7 | 0x00547C50 | 664 | `RageModeGraphAnim` | update: drive the screen settings from the graphs | S, written |
| 8 | 0x00549B20 | 276 | boat AI behaviour (0x00548xxx family) | desired position for circling a target | S, written |
| 9 | 0x00549C40 | 302 | boat AI behaviour | new chase path ahead of the player | S, written |
| 10 | 0x0054B450 | 1,538 | `BoatAITask_CallForBoat` (static) | choose where a called boat appears and where it goes | S, written |
| 11 | 0x0054D310 | 694 | `CarAIBehavior` | walk the road path forward to a look-ahead point | S, written |
| 12 | 0x0054D5D0 | 888 | `CarAIBehavior` | near and far look-ahead vectors | S, written |
| 13 | 0x0054ED60 | 1,583 | `CarAIBehavior` | avoid world collision ahead | S, written |
| 21 | 0x0054F720 | 2,197 | `CarAIBehavior` | check for car obstacles ahead (stopping distance, burning cars, lane change) | S, not yet written |
| 14 | 0x0054FFF0 | 78 | `CarAIBehavior` | remove one speed cap | S, written |
| 15 | 0x00553E40 | 614 | `CarAIBehavior` (static) | find characters in a probe box ahead | S, written |
| 21 | 0x00556440 | 561 | `HelicopterAIBehavior` | find the closest point on its road path (called from 0x00557810) | S, not yet written |
| 21 | 0x00556680 | 851 | `HelicopterAIBehavior` | walk its road path to a look-ahead point (called from 0x00557810) | S, not yet written |
| 16 | 0x005591A0 | 355 | `VehicleAI` | look for a projectile flying at a position | S, written |
| 17 | 0x005599A0 | 125 | `IntersectionObject` | is a point within the box plus a margin | S, written |
| 18 | 0x0055AA50 | 438 | water boundary (shoreline polygon) | is a 2-D point inside | S, written |
| 18 | 0x0055AC10 | 303 | water source file (free function) | 2-D segment against segment | S, written |
| 18 | 0x0055AD40 | 371 | water boundary | first crossing of a 2-D segment | S, written |
| 18 | 0x0055AEC0 | 390 | water boundary | closest point on the boundary | S, written |
| 19 | 0x0055BBB0 | 211 | boat path | append a path node | S, written |
| 19 | 0x0055BF10 | 506 | boat path | back-trace turning nodes from a target (recursive) | S, written |
| 20 | 0x0055C130 | 97 | 2-D vector helper | "not equal within 1e-5" | N |
| 21 | 0x0055C4A0 | 2,073 | boat path | try to add a path node (eight arguments, recursive through 0x0055CE50) | S, not yet written |
| 21 | 0x0055CE50 | 1,102 | boat path | path-to-target helper (nine arguments, recursive) | S, not yet written |

No function on this list was found on another page (no R).

## 0. Layouts used

Command sequencer: +0x20 handle of its character; +0x64 the command entries, 16 bytes each; +0x414 a spare
(backup) entry; bytes from +0x5C0: +0x5C0 number of commands (signed), +0x5C3 current index (signed), +0x5C4
next index (signed, -1 for none), +0x5C6 executing, +0x5C7 current command begun, +0x5C8 a task is running,
+0x5C9 waiting for the task to end, +0x5CA advance, +0x5CB error, +0x5CC abort, +0x5CD use the spare entry,
+0x5CF modifiers may change. In an entry, the command object's slot +0x14 is "consider task" and +0x20 is "task
ended"; in a modifier, +0x10 and +0x1C are the same two. The modifier range comes from 0x0053FAB0 (two out
pointers: first, end). 0x00541D90 ends execution (error flag, abort flag); 0x005415B0 begins the current
command; 0x005418A0 asks whether the current command is done; 0x00541680 updates it. The character's byte
+0x3D4 asks for the task process to be run again; byte +0x572 of the character's behaviour (0x00574010) is a
temporary high-priority flag.

"Current entry" (expanded in place in §1–§2): none when neither executing nor task running; the spare entry when
+0x5CD is set; none when the current index is below zero or at least the count; else +0x64 + 16 x index.
"Advance" (expanded in place in §2–§3): if the next index is zero or more the current index takes it, else the
current index goes up by one; the next index becomes -1.

Rage-mode graph animation (constructor 0x00548110, already matched): +0x20 time (float); graph handles +0x28
red, +0x2C green, +0x30 blue, +0x34 alpha, +0x38 zoom, +0x3C saturation, +0x40 contrast, +0x44 brightness, +0x48
contrast mid-point, +0x4C fog start, +0x50 fog end, +0x54 depth of field; +0x58 environment object, +0x5C
camera; +0x60 saved colour-effects byte; +0x64 saved colour record, 7 words (+0x64 saturation, +0x68
brightness, +0x6C contrast as floats; +0x70 mid-point, +0x74 red, +0x78 green, +0x7C blue as ints); +0x80
saved fog record, 8 words (+0x94 start, +0x98 end); +0xA0 saved depth-of-field record, 6 words (+0xB4 blur);
+0xB8 on flag.

Boat behaviour: +0x30 the boat, +0x5C/+0x60 desired 2-D position, +0x75 may use shallow water (byte), +0x78
circling distance (signed float).

Car behaviour: +0x28 desired speed (km/h); +0x30 avoidance mode (0 none, 1 simple, 2 full); +0x38 road path
array of 20-byte points (+0 position, +0xC navigation graph, +0x10 cell index, 16-bit); +0x40 point count
(16-bit); +0x94 vehicle; +0x98 engine; +0xC0 closest point index; +0xF8 lane shift; +0xFC greatest
acceleration; +0x144 time of the next world test (int); +0x158/+0x15C speed-cap array first/end; +0x168/+0x16C
collision mask (two words); +0x171 bit 0 at end of path, bit 1 avoiding.

Water boundary: +0x4/+0x8 box low x,y; +0xC/+0x10 box high x,y; +0x14 point array (8 bytes each); +0x18 point
count; +0x1C inverted (byte). Point index i is wrapped into 0..count-1 by adding or taking away the count in
small loops (not a divide). Boat path: twenty 2-D nodes from +0; +0xA0 node count (byte); +0xA1 first node
(byte). Its turning statics are written by 0x0055B610: 0x007CE65C turn cosine (starts at 1.0), 0x008250FC turn
sine, 0x007CE660 tightest turning radius (starts at -1.0).

## 1. 0x00541FC0 — sequencer: consider a task (one argument, the task; callee clean-up, 4 bytes)

1. Look up the character from +0x20 (0x00443A00) first.
2. Take the current entry (§0). Call its command's slot +0x14 with (this sequencer, character, task).
3. When that says yes: fetch the modifier range with 0x0053FAB0, the first pointer into a local and the end
   pointer into the task argument's own slot. Walk the range in order calling each modifier's slot +0x10 with
   (sequencer, character, task); stop at the first no.
4. All yes: return true.
5. A no: if a task is running, set error (+0x5CB) and waiting (+0x5C9) to 1, set the behaviour's +0x572 to 1,
   and return false (the test of the repeat-request byte is folded away because error was just set). With no
   task running, call 0x00541D90(1, 0) and return false.

## 2. 0x005420E0 — sequencer: a task ended (one argument; callee clean-up, 4 bytes)

1. Character from +0x20 first. Current entry; its command's slot +0x20 with (sequencer, character, task).
2. Modifier range as in §1 (end pointer in the argument slot); each modifier's slot +0x1C, all of them, in order.
3. Read the waiting byte, then clear the task-running byte.
4. If it was waiting: clear waiting; call 0x00541D90(error, abort); if advance is set, do "advance" (§0) and
   clear advance; then, if still executing, call 0x005415B0.

## 3. 0x00542200 — sequencer per-frame update (no arguments)

1. Leave at once unless executing is set and waiting is clear (two separate tests).
2. Clear +0x5CF. Start a pass counter at 0.
3. Each pass: if error is clear: (a) if the command has not begun: if advance is set do "advance" and clear it,
   then call 0x005415B0; (b) advance = 0x005418A0(); (c) if advance is set: when the next index is at least the
   count (signed), set abort; otherwise, unless abort is already set, error = (0x00541680() is false).
4. If any of advance, error or abort is set: with a task running, set waiting, and when error is clear also set
   the character's byte +0x3D4 (character looked up from +0x20); with no task, set +0x5CF to 1, call
   0x00541D90(error, abort), then clear +0x5CF.
5. Stop the passes when executing has gone, when the command has begun, or when waiting is set. Otherwise add
   one to the counter and go again while it is at most 10 (`jle`).
6. On the way out set +0x5CF to 1.

## 4. 0x005428C0 — give the enemy-car task a target (two arguments: character, target id; caller clean-up)

1. Get (creating if needed) the character's car task: 0x005758F0 on the character with (1, the key held in the
   file static 0x00824D18, made at start-up from "CarAITask_Enemy"); then 0x005759B0(1, 1) gives the task.
2. Target: for id -1, take the behaviour (0x00574010) and ask 0x004FB7D0 for its engage target. Otherwise
   0x00443A30(id, 0) and a checked run-time cast to `CharacterObject` (0x007027CC).
3. Call 0x00554DF0 on the task with the target.

## 5. 0x00547EF0 — rage graphs: start (no arguments)

1. If on (+0xB8) return. Find the object "RageGraphGroup" (second argument 0); if none, return.
2. Set the on flag (the store sits after the next call's arguments are pushed). Using the group's id (+0x10) as
   the second argument for each find, in this order: "CharacterCamera" to +0x5C; "environment" to +0x58;
   then the graph handles, each stored with 0x004BF5B0: "graphs_tint_red" +0x28, "graphs_tint_blue" +0x30,
   "graphs_tint_green" +0x2C, "graphs_saturation" +0x3C, "graphs_contrast" +0x40, "graphs_brightness" +0x44,
   "graphs_contrastmidpoint" +0x48, "graphs_fogstart" +0x4C, "graphs_fogend" +0x50, "graphs_dof" +0x54,
   "graphs_blur_zoom" +0x38, "graphs_blur_alpha" +0x34. (The camera and environment finds pass 0 as their
   second argument.)
3. Save: +0x60 = 0x00462050(); the colour record from 0x004620A0(&temporary), 7 words; the fog record from
   0x00461F50(&temporary), 8 words; the depth-of-field record from 0x00461F70(&temporary), 6 words. Time = 0.

## 6. 0x00547BA0 — rage graphs: stop (no arguments)

Only when on: 0x00462030(saved byte +0x60); 0x00462060 with the colour record passed by value (7 words, the
copy laid over the previous argument's slot); 0x00461B50(1); 0x00464E40 with the fog record by value (8
words); 0x00464EA0 with the depth record by value (6 words); clear the on flag. The callers' stack clean-up is
deferred and done by one add at the end.

## 7. 0x00547C50 — rage graphs: update (one argument, the flow-time record; callee clean-up, 4 bytes)

No direct caller and no table slot was found for it.

1. Work only when on and the byte at +0x22C of the display object held at 0x00831680 is set.
2. 0x00461B50(0); 0x00462030(1).
3. Copy the saved colour record to a local. Each graph value is 0x0043BF00 on the looked-up graph with the raw
   time word. Red, green and blue: value times the saved int (+0x74, +0x78, +0x7C), turned back to int by an
   in-place truncation (control-word switch). Saturation: value x -100.0 (0x0073CA60) + saved. Contrast: value x
   100.0 (0x0072FA40) + saved +0x6C. Brightness: value x 100.0 + saved +0x68. Mid-point: value x 128.0
   (0x00745D18) + saved int, truncated. Send with 0x00462060 by value.
4. Fog: copy of the saved record; start = value x saved +0x94; end = value x saved +0x98; 0x00464E40 by value.
5. Depth: copy; blur = value x 5.0 (0x00764544) + saved +0xB4; 0x00464EA0 by value.
6. Time += the float at +0x0C of the flow record.

## 8. 0x00549B20 — boat: circling desired position (four pointer arguments: position, direction, target position, direction to target; returns bool; callee clean-up, 16 bytes)

1. Keep the old desired position (x in a register, y in a local).
2. Sideways = (-d.y, d.x) of the direction. Cross = sideways.x x d.y - sideways.y x d.x, times the circling
   distance (+0x78); when that is below 0.0 both sideways parts are multiplied by -1.0 (0x007495E8).
3. Desired = position + sideways x 100.0 (each part: product first, then the add).
4. v = desired - target; normalise it with 0x004E8C80 (return value dropped). Desired = target + v x |circling
   distance| (absolute value by masking the sign bit of a copy).
5. Water test: the water manager (0x0055C440) then 0x0055BDB0(&desired at +0x5C, byte +0x75). If it says true,
   put the old desired position back and return false; else return true.

## 9. 0x00549C40 — boat: new chase path (no arguments; returns bool)

1. Player from 0x00825A78; none: return false. Target = player x (+0x64) and z (+0x6C); heading = player
   +0x54 and +0x5C, each times 10.0 (0x00763E28).
2. When the player's vehicle (0x005755D0) exists and its type (+0xC8) is 2: if 0x00636650 says active, the
   target is the vehicle's +0x64/+0x6C and the heading is the x and z of the velocity from 0x00636EF0.
3. Boat position = the boat's +0x64/+0x6C. r = 0x0042B070 on the random source at 0x00831660 with the range
   1.0 to 8.0 (8.0 pushed first).
4. Meet point = target + heading x r. Desired = (meet + meet) - boat position (the doubling is an add to itself).
5. Water test as in §8 step 5; true returns false. Otherwise call 0x005487D0 with the desired position and
   return true.

## 10. 0x0054B450 — call-for-boat: pick spawn and destination (static; three arguments: search position, search direction (not read), cache flag; caller clean-up; returns bool)

Local result record of 0x34 bytes: +0x00 spawn position, +0x08 spawn direction, +0x10 destination, +0x18
destination direction, +0x20 dock offset direction (all 2-D), +0x28 dock, +0x2C dock index, +0x30 valid,
+0x31 update position. Its constructor is expanded: ten zero words, dock 0, index -1, both bytes 0. The 2-D
search point is (x, z).

1. Player swimming (0x00572E30): camera manager (0x0055F0D0), its direction (0x005601D0) copied, y = 0,
   normalised (0x00660640). 0x004507A0 (caller clean-up 0x28) with the search point by value, the direction by
   value, 45.0 (0x007CE038), 2 pi as an immediate, 6, and an out pointer. Found: spawn = (out.x, out.z);
   direction = search - out (3-D) normalised, its x and z to the spawn direction; valid and update set.
2. Else, player y (+0x68) below 5.0 (0x007CE034): dock = 0x0055BAD0(&search, 6.0 (0x007CE030), false); when
   found but its byte +0x14 is clear, dock = 0x0055BAD0(&search, 12.0 (0x007CE02C), true).
   - With a dock: 0x0055B390 on the dock (&destination, &offset, &index, &search; callee clean-up).
     Destination direction = (-offset.y, offset.x). Point = (dest.x + offset.x x 8.0, 0, dest.y + offset.y x
     8.0) with 8.0 at 0x00764000. Direction = (destdir.x, 0, destdir.y) normalised. Look for open water with
     the point, the negated direction, 24.0 (0x007CE028), pi/8 as an immediate, 2. Found: spawn = (x, z),
     spawn direction = 0x0051B360 normalise of (destination - spawn), valid. Not found: try again with the
     direction itself; found: spawn, negate the destination direction, spawn direction as before, valid.
   - No dock: if player y is below 1.3 (0x007CE024) and 0x0055BA40(&boundary local starting 0, 1, &search,
     true) gives more than 0 (signed): 0x0055AEC0 on that boundary (&index, &scratch, &point, &search, 12.0
     (0x007CE020)). A local copy of the search point is replaced by (point.x, 0, point.y) when the index is zero
     or more. Spread = a guarded static at 0x00824D78 (guard bit 1 of 0x00824D7C) set once to 0x3FF1463B (0.6
     pi). Camera direction, y = 0, normalised. Open-water search with that point, the direction, 45.0
     (0x007CE01C), the spread, 3. Found: spawn = (x, z); direction = normalise(point - spawn) (0x0051B360) to
     the spawn direction; destination = point - direction x 12.0 (0x007CE018); destination direction = spawn
     direction; valid.
3. Exit: if the cache flag is set, copy the 13 words to the static record at 0x007CE03C. Return valid (the
   found paths return a literal 1).

## 11. 0x0054D310 — car: walk the road path to a look-ahead point (seven arguments: start index, &look distance, &distance along, &closest index out, &look-ahead vector out, &parameter out, &at-end out; callee clean-up, 28 bytes; no calls)

1. At-end = 0. The distance along is copied into the third argument's slot; the look distance stays on the FPU.
   The closest index out gets the start (32-bit store).
2. If |along| is at most 1e-5 (0x007460F0, absolute by a masked copy in the seventh slot): the distance behind =
   length of (vehicle +0x64 minus the point's position), summed z, y, x before the root; look = look minus
   that, but never below 0.0.
3. Index reads are 16-bit sign-extended and "index + 1" is formed as a 16-bit add. P1 = point[i], P2 =
   point[i+1]; length = |P2 - P1| (z, y, x) kept in the seventh slot; left = length - along. Last = count - 2
   (count read as 16-bit).
4. While look is more than left and the index is below last (signed, 32-bit): index + 1 stored out, look -=
   left, along = 0, reload P1 and P2, new length, left = length.
5. If look is still more than left and the index equals last: parameter = 1.0, vector = P2, at-end = 1.
6. Else: inverse = 1.0 / length, worked out once and kept in the second and seventh slots; s = look + along
   (look first); vector = (P2 - P1) x inverse x s + P1, part by part; parameter = s x inverse.

## 12. 0x0054D5D0 — car: near and far look-ahead (six arguments: flow time, position, look-ahead count, &near out, &far out, &closest point out; callee clean-up, 24 bytes)

1. Local along = 0. 0x0054D110 (position, count, &this+0xC0, &distance, &point, &along; callee clean-up); copy
   the point out. If the path count (16-bit) is 0, return.
2. If the closest point's navigation graph (+0xC) is set and 0x0044ED80(graph) says yes, call 0x0044A080 on
   the graph with (its 16-bit cell index, &local); the result is not used.
3. Speed = engine +0x23C. t = speed x (speed / +0xFC). Bonus = (+0xFC - 14.0 (0x007460CC)) x 0.121951
   (0x0074613C).
4. Near = t x 0.5 + bonus + 2.0 (0x00764008), held in [0, 32.0], kept in the second slot. Far = t x 0.75
   (0x00746138) + bonus + 3.0 (0x007460BC), held in [0, 64.0], kept in the sixth slot. The hold: below 0 gives
   0 (but a value that is also above the top gives the top); otherwise a value at most the top stays, else the
   top.
5. Two calls of §11 from the closest index (32-bit): near (&near, &along, &near index, near vector, &parameter,
   &at-end) then far likewise.
6. +0x171 bit 0 = at-end (xor-mask write).
7. If |lane shift +0xF8| is more than 1e-5: v = point[index+1] - point[index] (16-bit indices); cross with
   (0, 1, 0) written out with real multiplies by 0.0 (x' = y x 0 - z, y' = z x 0 - x x 0, z' = x - y x 0);
   normalise (0x00660640); times the lane shift; add to the near vector. Same again for the far vector.

## 13. 0x0054ED60 — car: avoid world collision (one argument, &to-goal; callee clean-up, 4 bytes; returns bool)

1. Mode 0: return false. Time = word +0x2C of the object at 0x0080AC04. Time below +0x144 (signed): return
   bit 1 of +0x171.
2. Position = vehicle +0x64; engine; block = 0x004D0B10(engine); heading = engine +0x21C; speed = engine +0x23C.
3. Ray length = speed x (speed / +0xFC) x 0.5, held between (block length forward + 10.0 (0x00763E28)) and
   50.0 (0x0074612C), same hold shape as §12.
4. Box centre = heading x (length x 0.5) + position; its y = (block height x 0.5 + y) + 0.25 (0x007652E4).
   Half sizes = (half width + 8, height x 0.5, length x 0.5). Slot +0xA8 of the vehicle is called with 0 (the
   push sits early, in the middle of the sums). 0x004249D0 (caller clean-up 0x20) with &centre, &sizes, heading,
   &result, mask low, mask high, 0, 1. Hit and |normal y| at most 0.1 (absolute in place): set bit 1 of +0x171,
   else clear it. Slot +0xA8 with 1.
5. If avoiding:
   - Mode 1: v = hit distance - length forward - 2.0. Speed s = v > 0 ? (km/h / length x v) x 0.277778
     (0x00745E2C) : 0. If to-goal is zero (0x006607E0) steer (0x0054C900, a vector pointer and a float) along
     the heading with s, else along to-goal.
   - Mode 2: right and left = (heading + lateral) and (heading - lateral) times 0.707107 (0x007460E8), the
     lateral being engine +0x204. Start = position with y + 0.3 (0x0073050C). Length = ray length x 1.41421
     (0x007460E4) + 0.5. Thin ray 0x004258B0 (caller clean-up 0x1C: &start, &dir, length, mask low, mask high,
     &result, 1), right then left; each counts only when 0x00402A40(normal y, 0.0, 0.1) says yes (a real call
     here, unlike the box test). Both hit: m = +0x28 x 0.277778; right distance at most left distance steers
     left with -m, else right with -m. Otherwise s = m, negated when the front hit distance is below length
     forward + 10.0; right hit steers left with s, left hit steers right; neither: to = hit point - position
     (0x00401940 on a copy), side = to.x x h.z - to.z x h.x; above 0 steers left, else right.
6. Not avoiding, mode 2 and to-goal non-zero: centre = to-goal copy scaled by 0x00401970(length x 0.5) then
   0x00401910 add of the position (real calls), y as in step 4; the same box test with to-goal as the axis;
   write bit 1; if now avoiding, steer along the heading with +0x28 x 0.277778.
7. Next time = time + 200 x int(1.0 + 0.5 x 0x004C10F0()) (in-place truncation; the x200 is a chain of
   address adds) into +0x144. Return bit 1 of +0x171.

## 14. 0x0054FFF0 — car: remove a speed cap (one float; callee clean-up, 4 bytes)

Scan first..end for an exactly equal float. On a match: end -= 4; if the match is below the new end
(unsigned), copy the last word into it; then 0x0054D010 (work out the lowest cap). No match and an empty array
also end with 0x0054D010, each through its own copy of the call.

## 15. 0x00553E40 — car: characters in the probe box (static; six arguments; caller clean-up; returns int)

1. The array is 0x00553D50's static array; clear it (end = first).
2. Forward = probe direction copy with y = 0, normalised (0x006605D0, result dropped). 0x0051F300(&forward,
   &sideways, 1). Start = centre + forward x shift.
3. Fear = radius + 0.5 (0x007644EC), kept in the radius slot; stop = fear + 0.25 (0x007652E4), kept in the
   probe-direction slot. Walk the character set at word +0x40 of 0x00822AF8 with iterator 0x00442340 (next is
   slot 0). Cull = (length + stop) squared.
4. For each: skip when |y - start y| is not below 3.0 (0x007460BC), when the distance squared (z, y, x) is more
   than cull, or when 0x005755D0 gives a vehicle. to = position - start; along = to.z f.z + to.y f.y + to.x
   f.x; skip when below 0 or more than the length. Side = |s.z to.z + s.y to.y + s.x to.x| (sideways
   first); skip when more than stop. Within = side at most fear.
5. The player (0x00825A78): within gives 2; otherwise 0x00573230 (on a pavement) true skips, false gives 2.
   Others: within gives 1, else skip. Add the character with 0x00448670 only while end differs from capacity
   (+4 against +8). Result takes the larger value (signed). Return it.

## 16. 0x005591A0 — vehicle AI: projectile flying at a position (four arguments: position, direction (not read), &incoming direction out, &shooter out; callee clean-up, 16 bytes; returns bool)

1. Set = word +0x20 of the object at 0x00822BC4; count = its 16-bit +0x38; the loop index is read 16-bit for
   the array (+0x30) but compared 32-bit with the count.
2. Each entry: checked cast to `TraceFireObject`; none skips. Shooter = 0x00443A30(projectile +0xE0, 0) cast
   to `CharacterObject`, written straight to the out pointer (even when none). If the shooter has a vehicle
   (0x005755D0) whose id (+0x10) equals this +0x20, skip.
3. v = position - projectile +0x64; normalise (0x006605D0). Dot with the projectile's +0x54 direction (z, y, x
   order); above 0.85 (0x0073C5D8): copy v to the out direction and return true.
4. None: return false. (The threat position in the material is not kept by the game.)

## 17. 0x005599A0 — intersection: near a point (two arguments: point, margin; callee clean-up, 8 bytes; no calls)

Copy the object's position (+0x64, three words). True when x - half x (+0x74) - margin is at most point x, x +
half x + margin is at least point x, and the same two tests on z with +0x7C; the first failure returns false.
Called from 0x00449FE0.

## 18. Water boundary tests

**0x0055AA50 — inside (one argument; callee clean-up, 4 bytes).** Outside the box (point x more than low x,
below high x, y the same; any failing test) returns the inverted byte. Else count = 0 (local) and for each i
from 0 while below the point count: a = point(i-1), b = point(i); d1 = a.x - p.x; d2 = b.x - p.x; m = d2 x d1.
If m is below 0: c = d1 below 0 ? 1 : -1. Else if |m| at most 1e-5 (0x00746BE4): test 0x00402A40(d1, 0, 1e-5);
take d2 if it says yes, else d1; c = that value above 0 ? 1 : -1. Else go on. With c set: slope = (a.y -
b.y) / (a.x - b.x); cut = b.y - slope x b.x; height = slope x p.x + cut; add c to the count when height is above
p.y. End: inverted gives (count == 0), else (count != 0).

**0x0055AC10 — segments (six arguments: &s out, &t out, A, B, C, D; caller clean-up).** v1 = B.x - A.x, v2
= A.x - C.x, v3 = B.y - A.y, v4 = A.y - C.y (locals); v5 = D.x - C.x kept in A's slot, v6 = D.y - C.y kept
in C's slot. s = (v5 v4 - v6 v2) / (v6 v1 - v5 v3), kept in B's slot. s below 0 or above 1: false. If |v6| is
above 1e-5: t = (s v3 + v4) / v6. Else if |v5| at most 1e-5: false. Else t = (s v1 + v2) / v5 (the near-zero
tests are written in place, by masking). t below 0 or above 1: false. Else write s, then t, return true.

**0x0055AD40 — first crossing (five arguments: &s out, &index out, &t out, start, end; callee clean-up, 20
bytes).** Reject (false) when both ends are below low x, both above high x, both below low y or both above
high y, tested in that order. Best s = 1.0, best index = -1, best t = 1.0. For each i: §18 segment test with
(start, end, point(i-1), point(i)), s written into the start argument's slot and t into a local. A hit with s
below best and above 0 takes s, i and t. After: index -1 gives false; else write s, then t, then the index, and
return true.

**0x0055AEC0 — closest point (five arguments: &index out, &parameter out, &point out, position, limit;
callee clean-up, 20 bytes).** Best = limit x limit, kept in the limit slot. Index out = -1. For each i: a =
point(i-1), b = point(i); dy = b.y - a.y, dx = b.x - a.x; u = -((a.x - p.x) dx + (a.y - p.y) dy) / (dx dx +
dy dy) (no guard against a zero length). Hold: inside [0, 1] stays; otherwise at most 1 gives 0.0, above gives
1.0. Point = a x (1 - u) + b x u, part by part. Distance squared (dy first). Below best: best, index, u and the
point are written out. Return index out at least 0.

## 19. Boat path nodes

**0x0055BBB0 — append (one argument, &position; callee clean-up, 4 bytes; returns int).** With nodes present,
last = (first + count - 1) wrapped into 0..19 by an unsigned divide-by-multiply (a separate shape for a negative
sum); if the distance squared from the last node to the position (y part squared first) is below 90.25 (0x00746C34), return the count. Else slot = (first + count) wrapped
the same way, store the position there, return the old count and add one to it. 90.25 is (10 - 0.5) squared,
folded.

**0x0055BF10 — back-trace (six arguments: node array, &number, position, target, target direction, shallow
flag; callee clean-up, 24 bytes; returns bool).** Number at least 19: false. Store the target at
array[number] and add one. v = position - target, normalised by 0x004E8C80 (dropped). Dot with the target
direction; not below the turn cosine (0x007CE65C): return true. Sideways = (-dir.y, dir.x); left = (sideways.y
v.y + sideways.x v.x) above 0, written into the target argument's slot. Centre = target + sideways x radius
(0x007CE660) for left, target - sideways x radius for right. New position = target, new direction = target
direction. Segment = 10.0, kept in the number argument's slot; when the radius squared is more than |centre -
position| squared, 5.0. 0x0055B640(&new direction, sine 0x008250FC, cosine, left) with caller clean-up.
Normalise the new direction in place (y squared first; one reciprocal, then two multiplies). New position +=
direction x segment. Call itself with (array, &number, position, &new position, &new direction, flag), result
not used, and return true. The material's debug sphere is not in the game.

## 20. 0x0055C130 — two-component inequality (two pointers; caller clean-up)

Not in the material, from the game alone (the material only uses it, from the path-usage update 0x0055C350).
Returns false when both |a.x - b.x| and |a.y - b.y| are at most 1e-5 (0x00746C30), true otherwise; the result
is built by setting a byte from a test of a constant 1 or 0.

## 21. Not yet written

0x0054F720 (car obstacles; read up to the burning-car tests: stopping distance with 70000.0 or 25000.0 when
state +0xA8 is 2, floor 3.5, ten-entry loop from 0x0076435C), 0x00556440, 0x00556680, 0x0055C4A0 and
0x0055CE50 need their own reading pass.

## What to check first when building

1. §1–§3: the argument-slot reuse for the modifier end pointer, and the `jle` against 10 in the update loop.
2. §7: in-place truncation for the colour ints and the order of the constants (-100, 100, 128, 5).
3. §11–§12: 16-bit index reads and 16-bit "+1", the 32-bit comparison with count - 2, and the clamp shape.
4. §13: real calls in mode 2 (0x00402A40, 0x00401940/70/10) against inlined forms elsewhere; the early push
   of 0 for slot +0xA8.
5. §18: the index wrap by add/subtract loops, results written into argument slots, and the order of writes.
6. §19: statics at 0x007CE65C/0x007CE660 are variables, not constants.
