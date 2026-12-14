# SPEC-134: mission-complete tallies, poker and slots input, the intimidation meter, the tape player, menu helpers and NPC health: 34 open functions

Written by a reading session (examiner), separate from the writing session, from the outside material: the
game-object layer source in the copy on the contributor's own computer (the HUD sources, the three overlay
sources and the HUD script-interface sources). Every step was then read again in the PC 1.00.2 game at the
addresses given and says what the game does. No code was compiled for this page; nothing here is confirmed
by a match.

Related pages: [SPEC-112](SPEC-112-hud-card-games-game-over-mission-complete-menus-scroller-and-system-dialog.md)
(§5 mission complete, §10 poker, §11 slots; the layouts used here),
[SPEC-113](SPEC-113-pause-menu-pages-modal-overlay-huds-weapon-vendor-confirms-and-teleport.md),
[SPEC-114](SPEC-114-hud-behaviours-meters-numerics-loading-screen-timer-target-and-weapon-huds.md),
SPEC-094 §6 (the weapon HUD's slot 62), [LAYOUT-IntimidationHUD](LAYOUT-IntimidationHUD.md).

## The list

Verdicts: S = the material has it (file named in the section); N = not in the material; R = already on
another page. *Not yet written* = S, but this page does not give the steps yet.

| § | Address | Size | Real owner | What | Verdict |
| :--- | :--- | ---: | :--- | :--- | :--- |
| 1.1 | 0x005C92A0 | 84 | `MissionCompleteHUD` | fade the current tally bar up to full | S |
| 1.2 | 0x005C9C20 | 407 | `MissionCompleteHUD` | stage 4, drugs | S |
| 1.3 | 0x005C9DC0 | 343 | `MissionCompleteHUD` | stage 5, bonus drugs | S |
| 1.4 | 0x005C9F20 | 579 | `MissionCompleteHUD` | stage 6, cash | S |
| 1.5 | 0x005CA190 | 396 | `MissionCompleteHUD` | stage 3, balls | S |
| 1.6 | 0x005CA320 | 385 | `MissionCompleteHUD` | stage 2, turf | S |
| 1.7 | 0x005CA4B0 | 393 | `MissionCompleteHUD` | stage 1, exotics | S |
| 2.1 | 0x005BDF80 | 150 | `PokerHUD` | toggle *hold* on one card | S |
| 2.2 | 0x005BE190 | 223 | `PokerHUD` | test for N of a kind | S |
| 2.3 | 0x005BE290 | 294 | `PokerHUD` | test for a straight | S |
| 2.4 | 0x005BE580 | 184 | `PokerHUD` | deal the cards not held | S |
| 2.5 | 0x005BF240 | 402 | `PokerHUD` | the X button | S |
| 3.1 | 0x005C17F0 | 184 | `SlotMachineHUD` | pay out or take the bet | S |
| 3.2 | 0x005C18B0 | 444 | `SlotMachineHUD` | the X button | S |
| 4.1 | 0x005B5920 | 912 | `IntimidationHUD` | timed fades between meter states | S |
| 4.2 | 0x005B5CB0 | 672 | `IntimidationHUD` | meter set-up | S |
| 4.3 | 0x005B5F50 | 159 | `IntimidationHUD` | idle pulse | S |
| 4.4 | 0x005B6D00 | 389 | `IntimidationHUD` | release pressed: score and first callback | S |
| 4.5 | 0x005B6EF0 | 235 | `IntimidationHUD` | wind-up | S |
| 4.6 | 0x005B8940 | 124 | `IntimidationHUD` | show the result | S |
| 4.7 | 0x005B91E0 | 203 | `IntimidationHUD` | release animation | S |
| 5 | 0x005BB4F0 | 81 | `GenericWeaponHUD` | show the error layer | S |
| 6.1 | 0x005BCCA0 | 403 | `HUDTapePlayer` | remove a song from a mix | S |
| 6.2 | 0x005BCE40 | 750 | `HUDTapePlayer` | add a song to a mix | S |
| 7 | 0x005C0160 | 193 | script call `HUD_Hide` | hide HUD groups | S |
| 8 | 0x005C0E30 | 214 | script call `TeleportHUD_TeleportCompensationVector` | push a point away from a teleport spot | S (from the game; not compared step by step) |
| 9 | 0x005C1FA0 | 598 | script call `CreateDockGroup` | build the dock markers | S, not yet written |
| 10 | 0x005C4740 | 331 | the menu scroll bar (no run-time type of its own) | size and place the thumb | S |
| 11 | 0x005C4BB0 | 104 | `GenericMenu` | find the next usable item | S |
| 12 | 0x005C4EE0 | 281 | `ScrollingTextBox` | set the text | S |
| 13.1 | 0x005C7540 | 185 | `HUDNPCHealthMeter` (static) | icon type for an object | S |
| 13.2 | 0x005C8800 | 381 | `HUDNPCHealthMeter` (static) | show or hide one NPC bar | S |
| 14 | 0x005B2D10 | 1,550 | `DrugWarsHUD` | update the front detail panel | S, not yet written |
| 15 | 0x005B40A0 | 370 | `BusinessHUD` | select | S |

Counts: S 34 (32 written, 2 not yet written), N 0, R 0. Owners: `MissionCompleteHUD` 7, `IntimidationHUD`
7, `PokerHUD` 5, `SlotMachineHUD` 2, `HUDTapePlayer` 2, `HUDNPCHealthMeter` 2, script calls 3, and one each
for `GenericWeaponHUD`, the menu scroll bar (no run-time type of its own), `GenericMenu`, `ScrollingTextBox`, `DrugWarsHUD`, `BusinessHUD`.

None of these has its own vtable slot. Most are reached through a jump table or a tail jump from a dispatcher:
§1.2–1.7 from the stage switch at 0x005CA860 (table 0x005CA8E0); §2.5 from the input handler 0x005BF400
(table 0x005BF44C); §6.1 and §6.2 from 0x005BD130, which compares the current client static at 0x00828960
with +0xA8 and jumps to §6.2 when they are equal, else to §6.1; §4.1–4.7 from the meter update 0x005B95F0
(table 0x005B9688).

## 0. Things many of these use

- **Script text.** 0x004922D0 runs a script line and returns its text; it is called with (text, 0, 0, 0, −1).
  0x00491A70 formats and runs. 0x004C05C0 turns the returned text into a bool. `atoi` is the import at
  0x0072F1F0, `stricmp` the import at 0x0072F244, `sprintf` the import at 0x0072F200. 0x004C0D70 formats
  into a shared buffer and returns it.
- **Numbers as text.** 0x00437A40 takes (value, prefix, suffix) and returns text; the caller removes 12
  bytes.
- **Elements.** Text *set text* is virtual +0x9C with (text, then two more). Visible +0x44; alpha +0x74 on an
  object and +0x80 on a layer; colour +0x7C; set position +0x84; get position +0x88; set size +0x8C; get size
  +0x90. 0x00438190 sets a sprite's current item.
- **The data broker.** 0x00430570 gives the instance. On it: 0x00430580 (key, 0) reads an int; 0x004310C0
  (key, value, 0) posts an int; 0x00431110 (key, value, 0) posts a float.
- **Cash helpers** (all static): 0x00431630 change the total; 0x00431600 read the total; 0x00431840 change
  the gambling winnings; 0x004318E0 *over the gambling limit*; 0x004315C0 change dirty cash; 0x004315E0
  change clean cash.
- **Sounds.** 0x004182B0 builds a layer-name temporary in a stack slot from one text (`this` is the slot);
  0x0049B020 (handle) tells whether the layer is diegetic; 0x0049AF50 (handle, name, diegetic) starts it and
  the caller removes 12 bytes. 0x004A4500 (text) plays a HUD sound; 0x004A44D0 (text) a front-end sound.
  Both are caller-cleaned.
- **Float to int.** 0x00437550 is a real call (one float argument, returns an unsigned); `_ftol2` is
  0x0070297C.
- The HUD manager's instance is at 0x00827508; the map HUD's at 0x00827514.

## Layout used

- `MissionCompleteHUD` (SPEC-112 §5): fields +0x64 rep, +0x68 exotics, +0x6C turf, +0x70 balls, +0x74 drugs,
  +0x78 cash; tally texts +0x7C to +0x90 (exotics +0x80, turf +0x84, balls +0x88, drugs +0x8C, cash +0x90);
  +0x94 value text; +0x98 the per-stage fade array; +0xB8 the bar fade; +0xE0 the icon sprite; +0xE8 the
  stage (0 rep … 8 done; 5 is bonus drugs, 7 bonus cash); +0xEC the sub-state. A field's *set value* is its
  virtual +0x0C, *initialise* its virtual +0x1C. A fade: 0x005DB310 (alpha) forces the start alpha;
  0x005DB220 (from, to, time, 0) sets it up; its virtual +0x08 with 0 plays it. 0x005CAA20 advances the
  sub-state.
- `PokerHUD` (SPEC-112 §10): hold texts +0x5C + 4i; count text +0x70; cash field +0xD0; held bytes +0xDC + i;
  pressed bytes +0xE1 + i; *dealt* byte +0xEB; sound-ready byte +0xF0; state +0xF4; cash +0xF8; bet +0xFC;
  bet step +0x100; cursor +0x104; deck +0x138; hand +0x13C. On a hand, 0x005DBF80 (i) gives card i;
  0x006E9820 gives a card's value; 0x005DC0F0 on the deck with (hand, i) moves a card. The repository names
  for these four addresses are misleading; use the addresses.
- `SlotMachineHUD` (SPEC-112 §11): reel sprites +0x34/+0x38/+0x3C; button text +0x40; cash field +0x4C;
  cash +0x50; bet +0x54; win byte +0x58; positions +0x78/+0x7C/+0x80; rolling bytes +0x84/+0x85/+0x86;
  sound-ready +0x8C; state +0x90.
- `IntimidationHUD`: as LAYOUT-IntimidationHUD. Layers +0x64 main, +0x68 text, +0x6C wind-up sprites, +0x70
  result meter, +0x74 wind-up meter; +0x78 danger tile; +0x7C instructions; +0x80 cursor; +0x84 the meter;
  +0x8C three sweet spots; +0xA0 fail text; +0xAC three wind-up sweet spots and +0xB8 a fourth; +0xC2 red,
  +0xC3 blue, +0xC4 green bytes; +0xCC meter state; +0xD0 set-up state; +0xD4/+0xD6 x/y shorts; +0xD8 width;
  +0xDA height; +0xDC fill target; +0xE0 poor start, +0xE2 poor width, +0xE4 average width, +0xE6 good width;
  +0xE8 score; results +0xEC low, +0xF0 medium, +0xF4 high, +0xF8 fail (the value 3 means *fail*); +0x414
  the type record; +0x418 elapsed; +0x41C wind-up time; +0x54C input allowed. The meter's virtuals:
  +0x08 force value, +0x0C get value, +0x10 set maximum, +0x14 get maximum, +0x20 visible, +0x28 alpha,
  +0x2C colour.
- the menu scroll bar (no run-time type of its own): +0 front, +4 back, +8 represented count, +0xC displayed count, +0x14 data offset,
  +0x18 orientation, +0x1C total height, +0x1E total width, +0x20 x, +0x22 y, +0x24 height, +0x26 width
  (all shorts from +0x1C).
- `HUDTapePlayer`: mix client +0xA4; library client +0xA8; title text +0x88. A client's selection is
  +0x38 plus +0x28. The mix store is a singleton from 0x005CD6D0; mix m's song bytes are at +0xC + m×108
  + i (signed, 0xFF = empty).

## 1. `MissionCompleteHUD` tallies (HUDMissionComplete.cpp)

Two shapes repeat in §1.2–1.7.

- **The tally line.** The number text is made first by 0x00437A40; only then is the tally text pointer
  tested for null; when set, its set-text is called with (that text, 0, 1).
- **The bar fade *with force*.** The bar fade at +0xB8: 0x005DB310 (0), then 0x005DB220 (0.0, 200.0,
  200.0, 0), then play (0). *Without force* leaves the first call out.

### 1.1 0x005C92A0 fade the bar up

1. A local index starts as the stage. If the stage is 7 it becomes 6; then the stage is read again and,
   if it is 5, the index becomes 4.
2. The fade at +0x98 + 4×index: 0x005DB220 (50.0, 255.0, 200.0, 0), then play (0).

### 1.2 0x005C9C20 drugs

1. The broker is fetched and read with key 0x12 (product), then key 0x11 (bonus), then key 8 (start), in
   that order. New = product less bonus. When *in the mansion* is true, new is 0.
2. A prefix local is "" by default, "+" (0x0074CF2C) when new is above the start, "-" (0x00733A08) when
   below.
3. When start and new differ: the value text +0x94, when not null, takes the formatted absolute difference
   (the absolute value is worked out only inside that null test). The icon +0xE0 gets the stage as its
   current item and is made visible. The drugs field +0x74 gets *set value* with new. Then the bar fade with
   force.
4. Otherwise 0x005CAA20 is called (a call, not written out in place).
5. Last, the broker is read again: key 0x12 less key 8 is the tally, written to +0x8C.

### 1.3 0x005C9DC0 bonus drugs

1. The bonus is key 0x11. When it is above 0: the value text gets the bonus with prefix "+" (no absolute
   value code; it is folded away); the element named "mcBonus" is made visible; the drugs field gets "set
   value" with key 0x12; the bar fade without force.
2. Otherwise 0x005CAA20.
3. The tally as in §1.2 step 5.

### 1.4 0x005C9F20 cash

1. The broker is read with keys 0x0D, 0x0C and 0x0E and the results are thrown away (the calls are real).
   Then key 9 gives the old value.
2. *In the mansion* is kept as a byte on the stack. When true, new is 0. Otherwise old becomes key 0x0E plus
   key 0x0D (read in that order) and new is key 0x10 plus that old.
3. Prefixes are "+$" (0x00754948) and "-$" (0x00754944); the rest of the change block is as §1.2 step 3, with
   the cash field +0x78.
4. A second difference: in the mansion it is key 0x0D less key 9 plus key 0x0E; else key 0x10.
5. When that difference is not 0 and not in the mansion: the script line
   "MM_GetLastFinishedMissionName();" is compared with "S05" by `stricmp`. Equal gives 0x004315E0 (clean)
   with the difference, otherwise 0x004315C0 (dirty). Then key 0x10 is posted as 0.
6. The tally goes to +0x90.

### 1.5 0x005CA190 balls

1. The broker instance is fetched again for each read: the key is pushed, then 0x00430570 is called, then
   0x00430580. New is key 0x4C, old key 7.
2. Prefix and change block as §1.2, field +0x70. Inside the change block the game works the prefix out a
   second time in a register and takes the absolute value with two branch forms.
3. Tally +0x88.

### 1.6 0x005CA320 turf

1. New is `atoi` of the script line "TOM_GetTurfOwnershipLevel( TOM_GetActiveTurf() );". Old is key 6.
2. As §1.2 with field +0x6C; tally +0x84.

### 1.7 0x005CA4B0 exotics

1. One broker fetch for both reads: new is key 0x31, old key 5.
2. The field +0x68 is first set up through its virtual +0x1C with ("mcValueText2", "", "/105"), then gets
   *set value*. The rest as §1.2; tally +0x80.

## 2. `PokerHUD` (pokerHUD.cpp)

### 2.1 0x005BDF80 toggle hold (one argument, `ret 4`)

1. held[i] becomes 1 when it was 0, else 0 (a compare-and-set). pressed[i] becomes 1.
2. The hold text +0x5C + 4i is made visible or hidden by the new held value.
3. The count is written out flat: 5 when held[0] is 0, else 4, less one for each of held[1] to held[4] that
   is set.
4. The count text +0x70 gets 0x004C0D70 ("%i", count) with (text, 0, 1).

### 2.2 0x005BE190 N of a kind (three arguments: N, *two pair* bool, *jacks or better* bool; `ret 0xC`)

1. The five card values go into five locals (each via 0x005DBF80 then 0x006E9820). A five-entry match
   array and a pair count are zeroed.
2. For each card the inner comparison with the other cards is fully unrolled; card 0's value stays in a
   register.
3. When N matches are found: with *jacks or better*, the result is true when the value is at least 10 or is
   0, otherwise the search goes on. With *two pair*: while the pair count is below 2 it goes up by one and
   the search goes on, else true. Without *two pair*: true.
4. False at the end.

### 2.3 0x005BE290 straight

1. The smallest value starts at 15. A *straight* bool lives in a stack byte; *one bigger* lives in `bl`.
2. The search for an ace jumps straight to the answer: when *straight* is already true, return true.
3. The smallest is found by an unrolled pass (each card replaces it when it is less).
4. A loop tests *count below 5* at the top and *one bigger* at the bottom, looking for the next value up
   among the five cards. Return *straight*.

### 2.4 0x005BE580 deal

1. Only when state is 1 and +0xEB is 0.
2. When +0xF0 is set, the sound "cards_flip" starts (the layer-name temporary lives in the slot of the
   pushed `ecx`).
3. "DebugPoker_IsOn();" is run; when false, for i from 0 to 4 with held[i] clear: the deck moves a card to
   (hand, i), then 0x005BDF00 (i) shows it.
4. +0xEB becomes 1.

### 2.5 0x005BF240 X button

- **State 0.** The total cash changes by minus the bet. +0xF8 = the total; the cash field +0xD0 gets "set
  value". A debug bool comes from "DebugPoker_IsOn();". For each card i: the deck moves a card to (hand, −1)
  (the −1 is a default really pushed). With debug on, the card's number and suit come from `atoi` of
  0x00491A70 with the formats `DebugPoker_getCards( %i, "num" );` and `DebugPoker_getCards( %i, "suit" );`; `atoi` runs before
  0x005DBF80 fetches the card; 0x00703300 sets the number, 0x005DC6A0 the suit. Then 0x005BDF00 (i). Last,
  0x005BE6D0 (1) sets the state.
- **State 1.** §2.1 with the cursor +0x104, then the sound.
- **State 2.** The cash is read. 0x005BE640 (close) runs when over the gambling limit, or when the cash is
  below the bet and below the step; both paths share one call. When the cash is below the bet but at least
  the step, the bet becomes the step and the state is set to 0. Otherwise the state is set to 0.

## 3. `SlotMachineHUD` (slotMachineHUD.cpp)

### 3.1 0x005C17F0 pay out

1. 0x005C16F0 tests whether the reels match.
2. Win: "slot_win" when sound-ready. +0x58 = 1. 100 times the bet is made with `lea` chains, twice (the bet is
   read again); the total cash and the gambling winnings each change by it, and one `add esp, 8` removes both
   arguments.
3. Lose: the winnings change by minus the bet, then "slot_loose".
4. Each branch ends with its own call to 0x005C1660 (new game).

### 3.2 0x005C18B0 X button

Switch on the state through table 0x005C1A5C (0 to 3). Each case has its own layer-name slot (esp+8, +0xC,
+0x10, +0x14).

- **State 0.** "slot_open". The total cash changes by minus the bet. +0x50 = the total; the cash field, when
  not null, gets *set value*. The state becomes 1, then +0x86, +0x85 and +0x84 are set to 1 in that order.
  The button text +0x40 gets "[SLOTMACHINE_STOP]" with (0, 0).
- **States 1 to 3.** "slot_bar". The reel's rolling byte is cleared; 0x005C14F0 with the address of that
  reel's position; the reel sprite takes the position as its current item. The state moves on to 2 or 3; in
  state 3 §3.1 is called instead.

## 4. `IntimidationHUD` (ModalsHUDOverlay1.cpp)

Constants: set-up time 500.0 (0x0074E834), wind-up 900.0 (0x0074E82C), release 500.0 (0x0074E828), the
difficulty divisor 20.0 (0x0074E86C), wind-up alpha byte 0xFF (0x0074E870), result alpha byte 0x64
(0x0074E871), colour table 0x007D42A4 (three rows of three floats; row 0 is 50.0 each).

### 4.1 0x005B5920 timed fades (argument: milliseconds)

Elapsed += ms, written back through the argument slot. Switch on (set-up state − 1), table 0x005B5CA0.

1. **State 1.** When elapsed is at least 500: elapsed 0, state 2, main layer 255, sprites the wind-up alpha
   byte, wind-up meter 255 (the last is a tail jump). Else alpha = 0x00437550 (elapsed/500 × 255) to the main
   layer and the wind-up meter; the sprites get 0x00437550 ((elapsed/500) × the wind-up alpha as an int,
   through the argument slot).
2. **State 2.** At least 400.0 (0x00750FA4): elapsed 0, state 3.
3. **State 3.** At least the wind-up time: elapsed 0, state 4; the result layer and sprites get the result
   alpha; the meter alpha 255.0; force 0; meter colour (+0xC2, +0xC4, +0xC3). Else the share p (in the
   argument slot): meter alpha p×80 + 60; force (maximum × p); a1 = 0x00437550 ((wind-up − result alpha as
   an int) × p) and the sprites get wind-up less a1 as a byte; a2 = 0x00437550 (p×255); when a2 is above
   255 less the result alpha (unsigned compare), the result layer gets a2 + result + 1 as a byte.
4. **State 4.** At least the wind-up time: elapsed 0, set-up 5, meter state 1, +0x54C = 1, sprites 0,
   result 255, text 255 (tail). Else p; a = 0x00437550 (p×255) to the text; when a is above the result alpha
   (unsigned), the result layer gets a; a2 = 0x00437550 (result × p); sprites result less a2.

### 4.2 0x005B5CB0 set-up

1. Return when the meter state is not 0. Set-up states 1 to 4 go to §4.1.
2. State 0: score 0. The meter's maximum is the width as a float (through the argument slot); force 0;
   visible 1. The cursor's size is read (x into the argument slot), then set to (0, y) and placed at (x, y).
3. For the three parts: a result of 3 sets the sweet spot and the wind-up sweet spot to alpha 0; otherwise
   both get a colour from the table row, each channel through `_ftol2`, the third channel converted first.
4. When the fail result is 0: the fourth wind-up sweet spot +0xB8 and the danger tile get alpha 0; the fail
   text takes row 0's colour; the low sweet spot is moved to (meter x, its y) and sized to (poor width + poor
   start, a short add; its height). Otherwise the item is 1 when the low result is 3, and 2 when the medium
   result is 3.
5. Elapsed 0; wind-up = 900 (a plain integer store of the float's bits).
6. When the type (the first word of +0x414) is none of 8, 0, 6: base 1.0, or 1.12 (0x3F8F5C29) for type 3;
   the wind-up is divided by (reputation/20 + base), the reputation converted through the argument slot.
7. Set-up state 1.

### 4.3 0x005B5F50 idle pulse

The pulse length is 500.0 (0x00750FA8); a phase = elapsed × 0.002. Up to 500: alpha 255 less the byte of
`_ftol2`; below 1000: alpha `_ftol2`; else 255 and elapsed 0.

### 4.4 0x005B6D00 release pressed

1. The cursor size into (w, h) by address; size (0, h); placed at (+0xD4, +0xD6).
2. Target = `_ftol2` of the meter's value, into +0xDC.
3. The score: when the target is at least the start, (target − start)/(width − start); else −((start −
   target)/start). The int-to-float temporaries share slots.
4. The result (not adjusted) is worked out in place, including an add of the good width whose result is not
   used; then 0x004922D0 with 0x004C0D70 ("IntimidationHUD_ExecuteFirstCallback( %i );", result).
5. +0x60 gets bit 0x01; elapsed 0; meter state 3; HUD sound "intimidate_release".

### 4.5 0x005B6EF0 wind-up (argument: ms)

1. Return when bit 0x08 of +0x60 (a dialog) is set, or when the error handler (object ID 0x4F) has its byte
   +0x71 set.
2. An equality test picks one of two ways: on its *equal* side elapsed takes ms, copied in as a word; on
   the other side elapsed += ms. This page does not record which two values are compared; read them at
   the start of the function.
3. When elapsed is at least the wind-up: the larger of (wind-up × 0.95) and (900 × 0.5, worked out at run
   time), picked with an *a below b gives b* shape, the temporary in the argument slot; this is stored as the
   wind-up and as elapsed.
4. Value = maximum × (elapsed/wind-up), divide first; a tail call to force (+0x08) with it in the argument
   slot.

### 4.6 0x005B8940 show the result

The result is worked out in place with *adjusted* true (after the first test, width below x gives *high*;
the dead good-width add is there too), then 0x005B8610 with that result word.

### 4.7 0x005B91E0 release animation

1. At least 500: 0x005B6E90 (stop), then §4.6.
2. Else p: the cursor gets size (`_ftol2` of sin(p × π/2, the constant at 0x00750F98) × target, the int
   target multiplied in with an integer multiply on the float stack; height +0xDA), the height pushed first. Force ((1 − p) × target). The
   instructions get alpha `_ftol2` (255 − p×255).

## 5. 0x005BB4F0 `GenericWeaponHUD` show the error layer (ModalsHUDOverlay2.cpp)

+0x104 = 1; +0x74 is made visible; the colour bytes +0x108 red, green and blue become 0x32, each by a whole
word read, mask and store. A tail jump to virtual +0xF8 (slot 62, SPEC-094 §6).

## 6. `HUDTapePlayer` (ModalsHUDOverlay2.cpp)

**Moving the cursor down** is written out in place several times: the client is +0xA4, or the static at
0x00828960 when that is null; the scrollbar is the static at 0x00828964. When both are set and 0x005DBF70
(count) is not 0: the client's virtual +0x0C with (0, "toggle"); the scrollbar's +0x14 takes the client's
+0x38; 0x005C4D90 on the scrollbar with (+0x28 + +0x38); 0x005BA0A0 with the client.

### 6.1 0x005BCCA0 remove

1. The mix client +0xA4; its selected data (virtual +0x20 with the selection).
2. *Writable* is tested in place: the mix index is 9 to 12 and the song index (+0x10) is not −1.
3. The selected-mix static 0x007D5C9C. The song bytes are shifted down by one, counting i down from 107; the
   mix store is fetched twice per pass.
4. 0x005BC8F0 (mix, 1). Then the cursor move twice, in down-counting loops. Then the front-end sound
   "tape_delete".

### 6.2 0x005BCE40 add

1. The library client +0xA8 and its selected data. "IsInvestmentOwned('RECORDS');" is run; the song is then
   checked against an unrolled list of indices (in hex, in the order the game compares them: 0x05, 0x0D, 0x15, 0x16, 0x42, 0x49, 0x4A, 0x52, 0x5A, and 0x42 again), with the
   song-unlocked static byte 0x00828956 and the index 11.
2. Return unless the mix's last byte (store + mix×108 + 0x77) is 0xFF.
3. The selected-mix static takes the mix. When the song index is −1: a local slot starts at 0 and steps up
   while the byte is not 0xFF and below 107. Otherwise: slot = index + 1, the byte there is kept, and for
   each later byte up to 108 the bytes move up one (each pass fetches the store twice).
4. The new song byte is stored in the slot; 0x005BC8F0 (mix, 1).
5. The cursor move: once per mix index in a loop, once per slot in a second loop, then once more.
6. "tape_select", then the title text +0x88 gets "[TAPE_PLAYER_ADD]" with (0, 1).

## 7. 0x005C0160 script `HUD_Hide` (the HUD manager script-interface source)

1. With one argument: 0x005A5870 (−1, 0, 0) on the HUD manager.
2. When the second is "NIS" (a four-byte compare): 0x005A5690 (0, 7, a local array {0x35, 5, 6, 7, 8,
   0x12, 0x13}, 1, 1).
3. When it is "MissionOver" (twelve bytes): when 0x005A59D0 is false, 0x005A5870 (0xD, 0, 0).

## 8. 0x005C0E30 script `TeleportHUD_TeleportCompensationVector` (the teleport HUD script-interface source)

From the game: 0x004C11A0 reads argument 1 into a vector; the index is `atoi` of argument 2; the entry is
at the map HUD's instance + 0xEC + 12×index. The difference (entry − vector) is normalised by 0x00660640,
scaled by 200.0 (0x0073EB60) and added to the vector; 0x004C1250 returns it as text. Not compared step by
step with the material.

## 9. 0x005C1FA0 script `CreateDockGroup`

Not yet written. It uses the texts "islanddock_%d", "miaim_dock_%d", "image" and "direction".

## 10. 0x005C4740 the menu scroll bar (no run-time type of its own) size the thumb (HUDMenu.cpp)

1. The share displayed/represented is worked out once, before the orientation test, from local copies.
2. Vertical: height = `_ftol2` (share × total height) into +0x24; set size (width, height); offset =
   `_ftol2` ((total height / the represented member) × data offset); y = y0 − offset − height + total
   height; set size again; set position (x, y).
3. Horizontal: width into +0x26; set size (width, total height); x = `_ftol2` (…) + x0; set size; position
   (x, y0).
4. When the represented count is above the displayed: front and back made visible, each null-tested; else
   both hidden.

## 11. 0x005C4BB0 `GenericMenu` next item (one argument, `ret 4`)

Count = (+8 − +4) / 4. From the current +0x14, step by +1 or −1; below 0 wraps to count − 1, then a signed
remainder by count. Loop while the index is not the current one and the item's byte +5 is 0 and byte +4 is 0.

## 12. 0x005C4EE0 `ScrollingTextBox` set the text (HUDMenu.cpp)

1. The text +0x78 gets (text, 0, 0). 0x00673980 (+0x7C) on the text's +0x28; 0x00674510 tells whether it
   needs to scroll.
2. Scrolls: "ScrollingTextBox_SetActionMap( true );"; +0x38 = the object "HUDScrollingTextBoxActionMap"
   (0x00438F20 with 0); +0x74 = this; the scrollbar (+4)'s +8 takes 0x00673EA0, update; +0x10 takes +0x7C,
   update; +0x18 = 0 with no update; front and back visible (tail).
3. Does not: +0x38 = 0. The game does not store null into the interface member the material clears here.
   The false line is run; the text's byte +0x11 goes to 0x00678E30 (callee-cleaned), then 0x00678D50,
   0x0067A590; +4 and +8 hidden (tail).

## 13. `HUDNPCHealthMeter` statics

### 13.1 0x005C7540 icon type

Null gives 7. When 0x00612C10 says character: car 1, boat 4, plane (0x00572990) 5, helicopter (0x005729A0)
3, else 0 (a `neg/sbb/and 3` shape). Else 0x00612C30 stateprop 2, 0x00612C40 car 1, 0x00612C70 boat 4,
0x00612CD0 helicopter 3, 0x00612CA0 plane 5, else 7 (`neg/sbb/and 0xFE/add 7`).

### 13.2 0x005C8800 show one bar (cdecl, ten arguments)

1. The bar is 1 to 4 (signed). Health below 0 returns; a maximum below 0 becomes the health (in the
   argument slot).
2. Tables: IDs 0x00753D14, maximum keys 0x00753D04, value keys 0x00753CF4, each + 4×bar.
3. On: post the maximum, then the health (floats). Icons, B first then A; 0x005C7600 (name, icon A, icon B,
   foe). Bytes +0xC0 and +0xC1; +0xC4 = A and +0xC8 = B through 0x0055F0E0.
4. Off: post −1.0 to the maximum key; the bytes 0; 0x004BF5B0 (0) on +0xC4 and +0xC8.
5. Then virtual +0x90 (on, 1). With no meter and off: post −1.0.

## 14. 0x005B2D10 `DrugWarsHUD` front detail (Overlays.cpp)

Not yet written.

## 15. 0x005B40A0 `BusinessHUD` select (Overlays.cpp)

1. 0x0063F050 first; *visible* is bit 0x10 of +0x60; the menu is +0x6C; *load complete* is +0x74 at least 6.
2. Map HUD: 0x005A9150; the bytes +0x163 and +0x162 compared with `bl`; +0x164 = 0.
3. The menu's virtual +0x1C. Type 1: 0x005B1ED0 (+0xC); when +0x7C is 0, `sprintf` into a 64-byte local and
   run it.
4. Type 2: select again; the index +0x24 in −1 to 3 with a local table of names; two script tests; both
   true give 0x005B1ED0 (+0x14 + 4×index).
5. 0x005A42F0 (0, 1); "counter_click"; "MaxiMap_ModalShutDown();". The failing henchmen path skips the
   sound.

## 16. What to check first when building

- §1: the extra discarded broker reads in §1.4, and the separate instance fetch per read in §1.5.
- §1.2/§1.3: the drugs path calls 0x005CAA20 rather than writing it out.
- §2.5 and §3.1: shared calls (one close call; one stack clean-up for two cash calls).
- §4: many float temporaries go through the argument slot; unsigned byte compares in §4.1.
- §6: the cursor move is written out in place three times in §6.2 and twice in §6.1.
- §12: the game lacks the material's null store of the interface member.
- §9 and §14 are not yet written.
