# SPEC-090: `MapHUD2`: relink, update the camera, update the icons, the maxi map update, and update the element

Written by a reading session (examiner), separate from the writing session, from the outside material in the
copy on the contributor's own computer. Every step was then read again in the PC 1.00.2 game at the addresses
given and says what the game does. No code was compiled for this page; nothing here is confirmed by a match.

Members are named as in [LAYOUT-MapHUD2](LAYOUT-MapHUD2.md).

| § | Address | Size | What |
| :--- | :--- | :--- | :--- |
| 1 | 0x005A9B20 | 505 | virtual slot 29: relink the front-end resources |
| 2 | 0x005AB890 | 702 | update the camera |
| 3 | 0x005AA630 | 1,312 | update the icons |
| 4 | 0x005ABB50 | 779 | `MapHUD2::UpdateMaxiMap` |
| 5 | 0x005ABE60 | 293 | virtual slot 54: update the element |

## 0. Things these functions use

- `FindObjectByName` (0x00438F20, one text argument, caller cleans up) finds a front-end object.
- On every front-end object: virtual slot +0x44 sets visibility (one bool); +0x74 sets alpha (one value);
  +0x78 reads alpha into a byte through a pointer; +0x84 sets position (x, y); +0x88 reads position or, on
  a layer, visibility, through pointers; +0x8C sets size (width, height); +0x90 reads size through two
  pointers.
- The player is the `CharacterObject` whose pointer is at 0x00825A78. Its position is at +0x64 and its
  direction at +0x54.
- Screen width is 0x00438F30 with 1; screen height is 0x00438F50 with 1 (both caller cleans up).
- Map helpers, all plain functions where the caller cleans up:

| Address | Arguments | Gives |
| :--- | :--- | :--- |
| 0x005AC0C0 | none | the active map mesh, a front-end 3D object, or null |
| 0x005AC0D0 | none | bool: the regional map data is loading |
| 0x005AC0E0 | none | bool: an interior map is active |
| 0x005ADC30 | none | updates the regional map manager |
| 0x005AD750 | one value | clears all regions |
| 0x005ADF80 | (camera, address of a position, address of an up vector, address of a direction) | aims the camera |
| 0x005ADFB0 | (sprite, angle, x, y, 1.0, 1.0; the last four floats) | turns an icon about a screen point |
| 0x005AE240 | (camera, address of a position, a float, a float) | moves the camera toward the position; bool, false when it has arrived |
| 0x005AE340 | (a vector by value, a vector by value, a float) | the angle between two directions, a float |
| 0x005AE480 | (sprite, camera, a position by value, angle, addresses of width, height, x, y, 1, 1, 0, 0) | puts an icon where a world position falls on the map; bool |
| 0x005AF2C0 | (x, y, width, height as `int`s, camera, focal x, focal y) | updates the way-points; returns the place name under the cross-hairs, or null |

- **Integer clamp**, expanded in place wherever a step says "clamped": when the value is not less than the
  low bound and not greater than the high bound, the value; otherwise, when it is greater than the high
  bound, the high bound; otherwise the low bound.

## 1. 0x005A9B20: relink the front-end resources (slot 29)

No arguments. Exception frame with handler 0x00715D2B, for the `new` in step 5.

1. `HUDElement2`'s slot 29 (0x005A3870) on `this`.
2. Six objects are found and stored, in this order: "MP_TB" into +0x74, "HUDMapBacking" into +0x70,
   "TonyDirection" into +0x68, "DL_NorthIcon" into +0x6C, "MapDescriptorTxt" into +0x78,
   "DL_MapDescriptorBack" into +0x7C. The six arguments are removed from the stack together after the last
   call.
3. +0x74 is made invisible. The alpha of +0x78 and then of +0x7C is set to 0.
4. When the pulse (+0x84) is not null it is freed with `OperatorDelete` (no destructor call) and the pointer
   is set to null.
5. "DL_map circle" is found and stored at +0x80; its alpha is read into a local byte. A local description
   record of ten words is filled: the circle; null; 0.5; the alpha byte widened; 255; the alpha again; zero for each of the three scale values; 1.0. A new object of 0x40 bytes (`OperatorNew`) is constructed by
   `BehaviourAnimPulse::BehaviourAnimPulse` with the record passed by value (copied onto the stack, ten
   words); the result, or null when the allocation failed, is stored at +0x84.
6. "MapLegendHelp" is found; when it is not null it is made invisible.
7. For a counter from 2 to 29 inclusive: a name is printed into a local buffer of 32 characters with the
   format "MIcon%02i" (the C library's formatted print, through the import at 0x0072F200); the object of
   that name is found; when it is not null it is made invisible.
8. The class's "set the cross-hairs" member (0x005A8CD0) with false, expanded in place: "MapCrossHairs" is
   found; when it is not null, its slot +0x88 is called with the address of a local bool that is not
   otherwise used, and then it is made invisible.
9. The class's "set the cross-hair alignment" member (0x005A8D10) with 1, the default.

## 2. 0x005AB890: update the camera

One argument, a pointer to the elapsed time (not used); the callee removes it. No exception frame.

1. A local **mesh** is 0x005AC0C0.
2. When the player is not null: the player's position is copied to +0xBC and its direction to +0xC8. Then,
   when "north is up" (+0x14C) is true, the camera's direction (+0xE0) becomes (0, 0, 1000.0); otherwise
   it becomes the third row (the three floats at +0x20) of the matrix returned by virtual slot +0x40 of
   the camera that 0x0055EFA0 returns when called on the object 0x0055F0D0 returns.
3. **When the mesh is not null:**
   1. +0x74 is made visible.
   2. The mesh's camera is read in place: when the mesh's pointer at +0x2C is not null, the pointer at
      +0x34 of that object, else null. It is converted with the run-time checked cast from `pure3d::Camera`
      to `pure3d::VectorCamera` and stored at +0x64.
   3. When the mode (+0x9C) is 1, the camera's position (+0xD4) is copied from the three floats at +0xDC of
      that camera.
   4. The mesh's slot +0x90 with the addresses of the width and the height; its slot +0x88 with the
      addresses of x and y.
   5. The screen width is fetched; the screen height is fetched too, but its result is not used: 480 stands
      in for it.
   6. The width is clamped between 0 and the screen width and stored. The height is clamped between 0 and
      480 and stored. x is clamped between 0 and (the screen width minus the new width) and stored. y is
      clamped between 0 and (480 minus the new height) and stored. All four are read sign-extended to `int`
      and stored back as shorts.
   7. The backing's (+0x70) position is set to (x, y) and its size to (width, height).
4. **When the mesh is null:** x becomes 34, y becomes 45, and the height and then the width become 90. When
   the camera (+0x64) is null:
   1. The inventory named "Front-end" is fetched (0x0047E710).
   2. A camera named "FE_CameraShape" is looked up in it: the name's key is 0x006DC230 with (the text, 0),
      and the inventory's slot +0x10 is called with (the address of a local caster object whose table is
      0x0074F2FC, the key).
   3. When nothing is found the function returns here. Otherwise the result is converted with the same
      checked cast and stored at +0x64.
5. A local vector (0, −1.0, 0) is the up direction. 0x005ADF80 with (+0x64, the address of +0xD4, the
   address of the local, the address of +0xE0).

## 3. 0x005AA630: update the icons

One argument, a pointer to the elapsed time in milliseconds; the callee removes it. No exception frame.
0x30 bytes of locals.

When the player is null everything up to step 6 is skipped.

1. **The player's direction.** When `CharacterObject::GetVehicleID` on the player is not 0, +0xC8 is
   copied from the direction (+0x54) of the vehicle 0x005755D0 returns. Otherwise, when the player's weapon
   (0x00575CE0) is not null and the weapon's virtual slot +0x138 (the weapon fetched a second time) is
   true, +0xC8 is copied from the camera's direction (+0xE0). Then the y of +0xC8 is set to 0.
2. A local **angle** is 0x005AE340 with (+0xE0 by value, +0xC8 by value, 1.0).
3. When the mode is 0, or the mode is 1 and the transition is not 0:
   - 0x005ADFB0 with the direction icon (+0x68), the angle, (x plus half the width), (y plus half the
     height), 1.0 and 1.0. Each half is a signed division by 2 of the sign-extended short, and each sum is
     converted from `int` to float. The game works out the y sum first.
   - A local vector **north point** is the player's position with 1000.0 added to z.
   - 0x005AE480 with the north icon (+0x6C), the camera, the north point by value, 0.0, the addresses of
     the width, the height, x and y, and then 1, 1, 0, 0.
4. **When the mode is 0** (mini map):
   1. The camera's position (+0xD4) is copied from the player's position.
   2. Locals: the least height, from +0x138; the greatest height, from +0x13C; the speed, 0.0; a bool
      **indoors** from 0x005AC0E0. When indoors, the two heights are replaced by +0x130 and +0x134.
   3. When 0x005755D0 on the player is not null (the player has a vehicle): the vehicle is fetched again,
      and when its type (the `int` at +0xC8 of the vehicle) is 2, a boat, the two heights are replaced by
      +0x140 and +0x144. The vehicle is fetched a third time; 0x00636650 on it gives its active object;
      0x00636EF0 on that gives the address of its velocity, which is copied to a local vector. Its length
      is the square root of the sum of squares taken z, then y, then x. The speed is the larger of a
      function static and the length: the static is tested as less than the length; when it is, the length
      is taken, otherwise the static. The static is a float at 0x007D4358, initialised to 1.0 in the
      data, with no guard.
   4. Otherwise: when the player's weapon is not null and "indoors" is false, the least height is
      multiplied by 0.5. 0x00572E60 on the player is called and its result not used. When the y of the
      camera's position is at most the least height, the speed is the same static.
   5. The ratio is the speed times 0.0357143 (the float at 0x0074F1E4; the source divides by a local
      constant of 28.0), clamped in the range 0.0 to 1.0 with the float form of the clamp of §0.
   6. A local **new height** is (the greatest minus the least) times the ratio, plus the least.
   7. 0x00566980 (caller cleans up) with (the address of +0x150, the address of the new height, the address
      of a second function static, 75.0, the elapsed time read through the argument); its float result
      replaces the new height. The second static is a float at 0x0082751C, starting at 0, with no guard.
   8. The second static becomes the absolute value of (+0x150 minus the new height), divided by the
      elapsed time. The absolute value is taken by clearing the sign bit of the stored float.
   9. The new height is stored at +0x150 and at the y of the camera's position (+0xD8).
5. **When the mode is not 0:**
   - When the transition is 1: a local position is (the player's x, +0x150, the player's z). Two local
     vectors come from the members 0x005A9450 and 0x005A9530, each called with (the address of its
     result, +0x150), in that order. A temporary is the position plus the first plus the second.
     0x005AE240 with (the camera, the address of the temporary, 0.5, 0.5).
   - Otherwise, when the transition is 2 and no blend is running (+0x160 false): the y of the player's
     position (+0xC0) is set to +0x150, and 0x005AE240 is called with (the camera, the address of +0xBC,
     0.5, 0.5). The game shares the call between the two cases.
   - Then 0x005AE480 with the direction icon, the camera, the player's position by value, the angle, the
     addresses of the width, the height, x and y, and 1, 1, 0, 0. The direction icon is made visible when
     the result is false and invisible when it is true.
6. 0x005AF2C0 with (x, y, width, height, each sign-extended; the camera; the focal x and the focal y). Its
   result is passed to the member 0x005A91D0, which handles the place name.

## 4. 0x005ABB50: `MapHUD2::UpdateMaxiMap`

One argument, a pointer to the flow-time record; the callee removes it. No exception frame.

1. Virtual slot 0 of the scale behaviour (+0xAC) and then of the translate behaviour (+0xB0); no arguments.
2. **When the transition is 1 (opening):**
   1. The element's slot +0x84 with ("MapHUD2::UpdateMaxiMap (EMTState_ACTIVATING)", −1.0).
   2. When neither behaviour is playing (0x005DAE30 on the scale behaviour is false, and then on the
      translate behaviour is false):
      - 0x004F2510 with true (caller cleans up).
      - The transition becomes 0 and "input is allowed" false.
      - The action map (+0x94) becomes `FindObject` of ("MaxiMapActionMap", 0); this is the class's
        "reset the action map" member, expanded in place.
      - The "set the cross-hairs" member (0x005A8CD0) with true. The member 0x005AB800 with true (move to
        the focal point at once).
      - When the event (+0x168) is not −1: 0x004F7630 on the object whose pointer is at 0x00823508 with
        (5, the word at 0x00827518); then 0x004310C0 on the object 0x00430570 returns, with (the event,
        the parameter, 0); then the event becomes −1 and the parameter 0.
3. **Otherwise, when the transition is 2 (closing):**
   1. The slot +0x84 with ("MapHUD2::UpdateMaxiMap (EMTState_DEACTIVATING)", −1.0). "Input is allowed"
      becomes false.
   2. When no blend is running and neither behaviour is playing (tested in that order):
      - The "set the cross-hairs" member with false. 0x004F2510 with true.
      - 0x00491A70 with ("SetBlockingActionMap( %s );", "false").
      - The scale behaviour is freed with `OperatorDelete` and its pointer set to null; then the same for
        the translate behaviour. Neither is tested for null and no destructor is called.
      - 0x004073F0 on the scaling group (+0xB4) empties it. Then the group is deleted: when the pointer is
        not null, 0x0055C110 on it and `OperatorDelete`. The pointer is set to null.
      - The transition and the mode become 0.
      - `Con::evaluate` with ("DestroyLegend();", 0, 0, 0, −1). 0x005AD750 with 0.
      - The north icon (+0x6C) is made visible. The action map pointer becomes null.
      - On the HUD manager (the object whose pointer is at 0x00827508): 0x005A6310 with no arguments, then
        0x005A5540 with true; then the bit 0x20 of its byte at +0x59 is cleared.
      - When the close-down script text (+0x170) is not null: `Con::evaluate` with (the text, 0, 0, 0,
        −1); the text is freed with `OperatorDelete`; the pointer is set to null.
      - "North is up" becomes false; the event becomes −1 and the parameter 0.
      - 0x005A52B0 on the HUD manager with 0x1C gives a HUD element; when bit 0x08 of its byte at +0x60 is
        clear, this element's slot +0x88 is called.
4. **Otherwise, when "input is allowed" is true:** the member 0x005AACB0 (apply the map input).
5. When a blend is running (+0x160): the progress (+0x154) becomes itself plus the step (+0x158); the game
   adds with the step as the first term. 0x005AE240 with (the camera, the address of +0x110, the new
   progress, the factor +0x15C). When it returns false: "a blend is running" becomes false, "input is
   allowed" true, the progress 0; and when the transition is 2, 0x005DBEB0 with (0x20, true) on the scale
   behaviour and then on the translate behaviour.
6. §2 and then §3 are called, each with the address of the float at +0x08 of the flow-time record.

## 5. 0x005ABE60: update the element (slot 54)

One argument, a pointer to the flow-time record; the callee removes it. No exception frame.

1. When bit 0x01 of +0x60 is clear, return.
2. 0x005ADC30. When 0x004F1D60 (no arguments) is false, return.
3. When the pulse (+0x84) is not null, its virtual slot 0 with the flow-time pointer.
4. When the mode is 0: the class's "update the mini map" member, expanded in place: §2 and then §3, each
   with the address of the float at +0x08 of the record.
5. Otherwise: when 0x005AC0D0 is true, return; else §4 with the flow-time pointer.
6. The screen width is fetched and converted to float; the screen height is fetched and its result not
   used.
7. Four floats are worked out. One divided by the screen width is formed once and reused.
   - left: x, as a float, times that reciprocal;
   - right: (x plus the width) times that reciprocal;
   - bottom: y times 0.00208333 (the float at 0x007376EC; the source divides by 480.0);
   - top: (y plus the height) times the same constant.

   The shorts are sign-extended and added as `int`s before conversion.
8. 0x00678DD0 on the object 0x00678E30 returns, with (left, right, 1.0 minus top, 1.0 minus bottom).

## 6. What to check first when building

- §2 and §3 are called from two places each (§4 and §5) and are not expanded in place; the mini-map member
  that calls both is.
- §3 has two function statics without guards; one has a starting value in the data.
- In §1 the description record is passed to the constructor by value.
