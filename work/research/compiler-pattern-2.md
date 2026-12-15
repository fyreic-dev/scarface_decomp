# Second VC++ 7.1 code-generation pattern (HELP_WANTED 1.12, lane 2)

December 2026. Behaviour only: tiny self-written test files compiled with the game's own
`cl` 13.10.3052 and read back from its `/FAcs` assembly listings. Nothing in the
compiler was taken apart, no leaked material was used, and nothing outside
`work/research/` was touched. No function below is claimed matched: a match is
`portal/agent.py check`'s verdict, which was not run (it is the portal's step).
The applied copies in `compiler2/apply/` are candidates for that check.

## Pattern chosen

**A tail-position call that comes out as `call; ret` in the game but as a jump in a
rebuild.** The first lane's pattern (files `work/research/compiler/z1*`, `z2*`: a
zero-initialised local declared before other work, and the flag spellings around it)
is not repeated here. This lane's pattern recurs in five parked near misses, all
summarised in `reports/parked/PARKED.md` with the same symptom — the rebuild
rewrites the argument slot and jumps, the game pushes, calls and returns:

| VA | Game (as PARKED quotes it) | Parked best |
|---|---|---|
| xb 0x0015C6C0 | `mov ecx,[esp+4]; call 0x1527E0; ret` (10 B) | 8/10, mine jumps |
| xb 0x001EE240 | `mov ecx,[esp+4]; call 0x1EEEF0; ret` (10 B) | 8/10, mine jumps |
| xb 0x00098BE0 | `call 0x9A620; ret` (6 B) | 4/6, mine jumps |
| xb 0x00292320 | `push ecx; mov ecx,eax; call 0x29B080; pop esi; ret 4` | 29/41, mine jumps |
| xb 0x00260660 | `push eax; call [edx+B0]; ret 4` | 14/23, mine jumps |

`COMPILER_NOTES.md` ("What stops a final call from becoming a jump", and puzzle 4 in
"Open puzzles 1, 2 and 4") already records that many spellings of a tail call still
jump. The levers below are the two that were not in those lists, measured on
72 test files (144 compiles, `/G6` and `/G7` rows; the ending was the same on both
rows in every case).

## The rule

**A call in return position becomes a jump (`jmp callee`) only if both hold:
(1) caller and callee pop the same number of stack bytes (their `ret N` agree), and
(2) the result is not a `float`/`double` that was assigned to a named local before
being returned. Failing either gives `call; ret N`; a `float`/`double` result through
a named local is the second, previously unrecorded, way to keep the call.**

Notes on the two halves:

* (1) is the existing section's rule ("a call cannot become a jump when the callee
  pops more stack arguments than the caller received") with the direction completed
  and phrased by `ret N`, not by received bytes. Measured both ways: callee pops
  more (`ret 4` callee, `ret 0` `__cdecl` caller: `t_e13`…`t_e16`, `t_f12`;
  `ret 8` COM callee, `ret 4` member caller: `t_c2`) **and** caller pops more
  (`ret 4` member caller, `ret 0` callee, `t_e17`, `t_f3`, `t_f10`, `t_f11`).
  A `__cdecl` caller that received 12 bytes still has `ret 0`, so it calls a
  `ret 4` callee (`t_e15`); received bytes are not the quantity the compiler compares.
* (2) is new. Direct `return callee();` with a float/double callee jumps
  (`t_b1`, `t_e3`, `t_e6`, `t_f2`, `t_f6`, `t_g4`). Assigning the result to a named
  local first — initialised (`float r = f(); return r;`) or declared then assigned
  (`float r; r = f(); return r;`) — keeps `call; ret`, **with no `fstp`/`fld` in the
  output**: the local is folded away, only the jump is lost. It holds for a free
  callee (`t_e4`), a member callee (`t_b5`, `t_e5`), a virtual callee (`t_f1`), a
  `__fastcall` callee (`t_g5`), a `__stdcall` callee with matching `ret 4`
  (`t_g3`), a variadic callee (`t_h2`), a widened `double` local (`t_h1`), and
  inside an `if` branch (`t_f5`).
* The integer family does not do this: `int`, `unsigned`, `short`, `char`, `bool`,
  pointer and `__int64` callees through a named local still jump
  (`t_a4`, `t_e2`, `t_e10`, `t_e12`, `t_g1`, `t_g2`, `t_g6`, `t_f8`, `t_f9`, `t_d2`,
  `t_i9`). Only the x87-returning callees behave this way.

## Where it breaks (measured boundaries)

* **Shared, pre-initialised result local:** `float r = 0.0f; if (c) r = f(); return r;`
  jumps again, discarding the preset with `fstp st(0)` before the jump (`t_i1`).
  The rule needs the local to be assigned from the call in the returning arm.
* **Discarded float result:** a float call as a statement still gives
  `call; fstp st(0)` (already in COMPILER_NOTES; re-measured as `t_f13`).
* **Callee body in the same file:** the rule stops applying — the callee may be
  inlined into the caller (`t_b2`, `t_d3`), and known register preservation changes
  the tail (`t_i10`/`t_i11`: `call; mov eax,ecx; pop esi; ret 4`;
  `t_i13`: a known-empty body is tail-jumped to). Keep the callee a declaration
  unless its matched body is genuinely in the file for another reason.
* Linkage (`extern "C"` vs C++ vs `throw()`), a callee body above the caller,
  `static` callee, variadic/`__stdcall`/`__fastcall` int callees and `/G6` vs `/G7`
  made **no** difference in shape A (`t_a1`…`t_a9`, all `jmp`): do not spend tries
  on them for this symptom.

## Test evidence (instruction endings, `/G6` and `/G7` agreed throughout)

Method: `cl /nologo /c /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4` (and the `/G7` row),
`/FAcs` listings parsed by `compiler2/run_probes.py`. (`dumpbin` is not shipped in
`portal/tools/msvc71/bin`; the `/FAcs` listing COMPILER_NOTES calls the most useful
switch was used instead.) One spelling per file under `compiler2/`; full listings
in `compiler2/results-probes.txt` (144 compiles) and applied copies in
`compiler2/results-apply.txt`.

The decisive pair (`t_b1` direct vs `t_b5` local, float member callee, all else equal):

```
t_b1:  mov ecx, DWORD PTR [esp+4]      t_b5:  mov ecx, DWORD PTR [esp+4]
       jmp  ClassB1::sub_b1                   call ClassB5::sub_b5
                                            ret  0
```

Float/double + local ⇒ call (representative outputs):

```
t_e4  float free callee, local:        call _callee_e4 / ret 0          (direct: t_e3 jmp)
t_e5  float member, uninit local:      mov ecx,[esp+4] / call / ret 0   (cf. t_b1 jmp)
t_e7  double member, local:            mov ecx,[esp+4] / call / ret 0   (direct: t_e6 jmp)
t_f1  float virtual, local:            mov ecx,[esp+4] / mov eax,[ecx] / call [eax] / ret 0
t_f5  float in if-branch, local:       push ecx / mov ecx,eax / call / pop esi / ret 4
t_g3  float __stdcall (ret 4/4), local: mov eax,[esp+4] / push eax / call / ret 4
t_h1  float callee into double local:  call / ret 0
```

Integer family + local ⇒ still jump: `t_a4` (int free), `t_e2` (int member),
`t_g1`/`t_g2`/`t_g6` (short/unsigned/char), `t_f8` (bool), `t_f9` (`__int64`),
`t_e12` (pointer), `t_d2`/`t_i9` (in an `if` branch, member caller) — each a lone
`jmp` (or the branch's `pop` + slot rewrite + `jmp`) on both rows.

`ret N` mismatch ⇒ call, direct form included:

```
t_e13 float member(int), __cdecl caller:  push eax / call / ret 0    (callee ret 4)
t_e15 int   member(int), __cdecl caller:  push eax / call / ret 0
t_e17 float member(), member caller:      mov ecx,[esp+4] / call / ret 4   (callee ret 0)
t_f12 __cdecl caller, virtual thiscall:   push edx / call [eax+..] / ret 0
t_c2  member caller (ret 4), COM __stdcall virtual callee (ret 8):
      mov ecx,[ecx+4] / mov eax,[DAT] / mov edx,[eax] / push ecx / push eax / call [edx] / ret 4
```

Equal `ret N` + direct ⇒ jump, including float: `t_g4` (`__stdcall` float pair,
lone `jmp _callee_g4@4`), `t_f6` (float in branch: `pop esi / mov [esp+4],ecx /
mov ecx,eax / jmp`).

## The parked cases

Applied copies are in `compiler2/apply/` (single-spelling edits of the parked
files; compiled on both rows, endings identical). Verdicts are by instruction
shape and size against what PARKED quotes — **not** portal `check` verdicts.

| VA | Spelling applied | Compiled ending | Verdict |
|---|---|---|---|
| xb 0x0015C6C0 | `float r = object->sub_001527E0(); return r;` | `mov ecx,[esp+4]; call; ret 0` — 10 B | **Candidate, strong.** Byte shape and size exactly the game's quoted 10 bytes. |
| xb 0x001EE240 | same, on `sub_001EEEF0` | identical shape, 10 B | **Candidate, strong.** |
| xb 0x00098BE0 | retyped callee and caller to `float`, result through a local | `call; ret 0` — 6 B | **Candidate.** Shape/size exact, but it needs the retype: with an int callee every spelling jumps (`t_a1`…`t_a9`). A script command returning a float is plausible; the 6 game bytes cannot show the return type. |
| xb 0x00292320 | retyped callee/caller to `float`, branch result through a local, `return 0.0f` | `push ecx; mov ecx,eax; call; pop esi; ret 4` — exactly PARKED's quoted tail | **Candidate, one unresolved byte group.** Total is 45 B against the game's 41: the float else path (`fld [0.0]`+`pop`+`ret`, 10 B) is 4 B longer than an int else (`xor eax,eax`+`pop`+`ret`, 6 B). If the portal check shows the game's else is `fld`, this matches; if it is `xor`, the callee is integer and this case is still open (every integer spelling tested jumps: `t_d1`, `t_d2`, `t_i7` placement-new, `t_i9`, `t_i10`–`t_i13`). |
| xb 0x00260660 | callee declared COM-style: `virtual void __stdcall vfunc_44(int)` | `mov ecx,[ecx+10h]; mov eax,[DAT]; mov edx,[eax]; push ecx; push eax; call [edx+B0h]; ret 4` — 21 B | **Candidate, one unresolved size gap.** The quoted tail matches (`push eax` is the last push, then `call [edx+B0]; ret 4`), and `ret 8` vs the caller's `ret 4` is what blocks the jump. 21 B against PARKED's implied 23 B: the 2 missing bytes are plausibly a scheduling difference under the Xbox row (e.g. a `mov esi,ecx` the PC row does not emit; locals for object/arg changed nothing, `t_i4`–`t_i6`). Needs the portal check on the function's own flags. |

The already-matched twin of 0x00260660 fits the first half of the rule:
`pc_004474C0` in the registry is xb 0x0002DDB0 written as a `__cdecl` (ret 0)
function calling a thiscall virtual (ret 4) — a `ret N` mismatch, hence
`call; ret`, reproduced in miniature as `t_f12`.

## Candidate VAs unlocked (for the portal check, not yet matched)

* Strong (shape and size exact): **xb 0x0015C6C0, xb 0x001EE240** — and, by the same
  spelling, their twin xb 0x0011CA60 (0x15C6C0's).
* Candidate (shape exact, one assumption): **xb 0x00098BE0** (float retype; twin
  xb 0x00024AA0 likewise).
* Candidate (quoted tail exact, size caveat in the table): **xb 0x00292320**
  (twin xb 0x0011E640 likewise), **xb 0x00260660**.

## Suggested COMPILER_NOTES.md text (draft for a maintainer, not applied)

> **A float result kept in a named local does not become a jump** (lane 2, December
> 2026; 72 test files, `/G6` and `/G7` alike). `return f();` with `f` returning
> `float` or `double` ends in `jmp f`, but `float r = f(); return r;` — or
> `float r; r = f(); return r;` — ends in `call f; ret`, with no `fstp`/`fld`:
> the local is folded away and only the sibling jump is lost. It holds for free,
> member, virtual, `__fastcall`, `__stdcall` and variadic float/double callees,
> free or virtual, and inside an `if` arm. An integer-family result (int,
> unsigned, short, char, bool, pointer, `__int64`) through a local still jumps.
> Two limits: a shared pre-initialised local (`float r = 0; if (c) r = f();
> return r;`) jumps again (the preset is dropped with `fstp st(0)`); and none of
> this applies when the callee's body is in the same file (it may be inlined, or
> its known register preservation changes the tail). Open parked cases this
> addresses: xb 0x0015C6C0 and 0x001EE240 give the game's
> `mov ecx,[esp+4]; call; ret` exactly; xb 0x00098BE0 needs the callee and caller
> read as `float`. Separately, the `ret N` rule above is symmetric and is about
> the two `ret` immediates, not the bytes received: a `__cdecl` caller (ret 0)
> receiving 12 bytes still calls a `ret 4` callee, and a member caller (ret 4)
> calls a no-argument callee — checked in `t_e13`–`t_e18`, `t_f3`, `t_f10`, `t_f11`.
> On that reading xb 0x00260660's callee is a COM-style `__stdcall` virtual
> (`ret 8` against the caller's `ret 4`; the compiled tail matches the game's
> quoted `push eax; call [edx+B0]; ret 4`, 2 bytes shorter than the size PARKED
> implies — unresolved), and xb 0x00292320's `push ecx; mov ecx,eax; call;
> pop esi; ret 4` is a float callee through a local, whose `fld` zero on the
> else path is 4 bytes longer than the game's 41-byte total allows if its else
> is `xor eax,eax` — also unresolved. Probes and applied copies:
> `work/research/compiler2/` (`results-probes.txt`, `results-apply.txt`).

## Files

* `work/research/compiler2/t_*.cpp` — 72 one-spelling probes (shapes A–I in the
  file headers), `run_probes.py` driver, `results-probes.txt` (both rows),
  `out_g6/`, `out_g7/` (`.cod`/`.obj`).
* `work/research/compiler2/apply/apply_xb_*.cpp` — the five parked files with the
  single spelling change each; `make_applied.py` regenerates them;
  `results-apply.txt` has their compiled endings on both rows.
