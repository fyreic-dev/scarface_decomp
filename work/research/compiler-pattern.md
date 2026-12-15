# One VC++ 7.1 pattern probed: a comparison against a non-zero constant empties EBX and pushes the zero register into EBP

Research lane: HELP_WANTED 1.12, first bullet (a reusable code-generation pattern, measured, not guessed).
Compiler: portal's cl 13.10.3052, flags `/nologo /c /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4`
(`/G7` spot-checked; one shape also without `/EHsc`). No `dumpbin.exe` exists in
`portal\tools\msvc71\bin`, so listings are cl's own `/FAcs` output (`work\research\compiler\out\*.cod`),
which is the probe the notes recommend. Behaviour only: no compiler internals were examined.
Nothing outside `work\research\` was touched; no function was checked with the portal, so nothing
below is a claimed match.

## The pattern chosen

The recurring "zero in EBX in the game, zero in EBP (or immediates) in the rebuild" cluster in
`reports/parked/PARKED.md` (0x00291E10, 0x00271180, 0x002720F0, 0x0028AED0, 0x002404C0, 0x0025A920).
`docs/COMPILER_NOTES.md` ("The register that holds 0", "Which value gets ESI, EDI, EBX or EBP") already
documents when a callee-saved zero register exists and how values rank for registers, but leaves two
holes open: how a tie in use counts is broken, and the "EBX empty, next value in EBP" case
(57 matched PC functions with EBP in use and EBX unused; 0x004872E0 and 0x005694C0 named as unsettled).
The probes below were aimed at that hole, using a miniature of the one parked function whose source
contains the suspect statement verbatim.

## The rule, in one sentence

**In a function that makes a callee-saved zero register, any `==`/`!=` comparison against a non-zero
constant (byte or dword operand, stored setcc result or `if` condition) makes the allocator skip EBX —
leaving it unused — so the zero register takes EBP instead of EBX; writing the same test against zero
(`!x`, `x != 0`, `x ? 0 : 1`) leaves EBX free and the zero register takes EBX, with the test borrowing
its low byte (`cmp dl,bl`).**

Precondition, from the already-documented zero-register study and confirmed here: the function must
make a callee-saved zero register at all (several stores of 0 across a call; 4+ in the shapes tried).
With no zero register there is nothing to push from EBX to EBP.

Inferred mechanism (behavioural reads only, consistent with two documented facts — "a byte use needs
EBX" and "a bool kept in a register takes EBX"): the setcc result of a comparison against a non-zero
constant is a byte/bool pseudo-value that ranks for EBX during allocation, but the finished code puts
it in AL (`setne al` / `sete al`) and compares with an immediate, so EBX ends up assigned to nothing
and the next callee-saved value — the zero register — takes EBP. Against zero there is no such
pseudo-value: the compare folds onto the zero register itself (`cmp dl,bl`), so EBX is the zero
register. This is an inference from outputs, not from the compiler's internals.

## Experiments

All files are under `work\research\compiler\`, each self-contained, each varying one thing from the
baseline `z2a_reset_baseline.cpp`: a reset-shaped function (several zero stores around a virtual call,
then a `Count()` loop, then a final zero store — the 0x00291E10 shape in miniature, made-up names,
no game addresses). Listings in `work\research\compiler\out\`.

| File | The one change vs z2a | Zero register | Flag test bytes |
|---|---|---:|---|
| z2a_reset_baseline.cpp | `m_Field18 = m_Field34 != 1;` | **EBP** (EBX unused) | `cmp dl,1; setne al` |
| z2e_flag_not.cpp | `m_Field18 = !m_Field34;` | **EBX** | `cmp dl,bl; sete al` |
| z2g_flag_ternary.cpp | `m_Field18 = m_Field34 ? 0 : 1;` | **EBX** | byte-identical to z2e |
| z2j_flag_ne0.cpp | `m_Field18 = m_Field34 != 0;` | **EBX** | `cmp dl,bl; setne al` |
| z2i_flag_eq1.cpp | `m_Field18 = m_Field34 == 1;` | **EBP** | `cmp dl,1; sete al` |
| z2k_flag_xor1.cpp | `m_Field18 = m_Field34 ^ 1;` | **EBX** | `movzx eax,…; xor eax,1` (different flag bytes) |
| z2f_no_flag_stmt.cpp | flag statement removed | **EBX** (control) | — |
| z2l_ne1_flag_first.cpp | `!= 1` statement moved before the first zero store | **EBP** | `cmp dl,1; setne al` (position irrelevant) |
| z2m_int_flag.cpp | flag source is `int`, still `!= 1` | **EBP** | `cmp edx,1; setne al` |
| z2n_bool_target.cpp | flag target member is `bool`, still `!= 1` | **EBP** | `cmp dl,1; setne al; mov byte [esi+8],al` |
| z2o_flag_condition.cpp | `if (m_Field34 != 1) … else …` | **EBP** | `cmp dl,1` + branch (condition, not stored, still skips EBX) |
| z2h_float_literals.cpp | float members assigned `0.0f` instead of `0` | **EBP** (unchanged) | float spelling irrelevant |
| z2c_reset_named_zero.cpp | one named `int zero = 0;` feeds every zero store | **EBP**, listing identical to z2a | "named zero local" is not the knob |
| z2b_reset_count_local.cpp | loop count taken into a local first | **EBP** (EBX = loop index) | count local irrelevant to the zero register |
| z2d_reset_pointer_walk.cpp | pointer-walk loop instead of index loop | **EBP** | loop shape irrelevant |

Flag rows: `/G7` gives the same flip (z2a → EBP, z2e → EBX, recompiled as `z2a_g7`/`z2e_g7`).
Sizes under `/G6`: z2a 96 bytes, z2e 95 bytes — the one byte is `cmp dl,1` (3) vs `cmp dl,bl` (2).

Instruction snippets (head of the function, `/G6`):

z2a (`!= 1`, zero in EBP, EBX empty):
```
push ebp; push esi; mov esi,ecx
mov dl,[esi+36] … mov ecx,[esi+40]
xor ebp,ebp; xor eax,eax; cmp dl,1
setne al … mov [esi+8],eax … call [edx+4]
mov [esi+4],ebp; mov [esi+16],ebp; mov [esi+24],ebp   (zero stores from EBP)
… mov [esi+44],ebp   (final zero store, after the loop)
```

z2e (`!flag`, zero in EBX — the game's shape for 0x00291E10):
```
push ebx; push esi; mov esi,ecx
mov dl,[esi+36] … mov ecx,[esi+40]
xor ebx,ebx; xor eax,eax; cmp dl,bl
sete al … mov [esi+8],eax … call [edx+4]
mov [esi+4],ebx; mov [esi+16],ebx; mov [esi+24],ebx
… mov [esi+44],ebx
```

## Which spelling matches the game's bytes, for the parked case

xb **0x00291E10** (ParticleController slot 25): the parked description is "the game keeps its zero in
EBX (pushed first), mine in EBP", and the parked source writes the flag as
`m_Field18 = m_Field34 != 1;` — exactly z2a, which measuredly gives EBP with EBX unused.
The `!m_Field34` spelling (z2e; the ternary z2g is byte-identical to it in the miniature) gives
`push ebx` first, zero stores from EBX, and `cmp dl,bl; sete al` — the game's register shape.

Honest boundary: this closes only the first of the two differences PARKED lists for 0x00291E10.
The second — the game stores the looping flag (+0x2C) right after the frame, the rebuild after the
system-count test — is unchanged by this knob in the miniature (both spellings schedule the count
calculation before the byte store). The parked worker also tried the ternary once (score 61), which
in the miniature flips the zero register, so that build's remaining gap was presumably the scheduling
half, not the register. No portal check was run from this lane, so 0x00291E10 is a candidate, not a match.

## Candidate VA list

- **xb 0x00291E10** — direct: stored `!= 1`, game zero in EBX, rebuild in EBP. One of its two listed
  differences is exactly this knob.
- **PC 0x004872E0, 0x005694C0** (named in COMPILER_NOTES under the unsettled "EBX empty" bullet) —
  to recheck: if their sources contain a comparison against a non-zero constant, this predicts the
  EBX-empty/EBP-used shape and gives a spelling to reproduce or remove it. Not verified here.
- Stored `== 1` sites in parked files, worth a look only if their diffs involve EBX/EBP:
  xb 0x00275950 and its PC twin pc 0x0066E680 (`m_Cyclic = file->GetUInt() == 1;`),
  pc 0x0069B1A0 (`flag = file->GetUInt() == 1;`). Their listed differences are layout/other, so these
  are low-priority candidates; the probe's bool-target variant (z2n) shows the skip can occur there too.

## Where the pattern does not apply (measured)

- The loader-constructor cluster (xb 0x00271180, 0x002720F0, 0x0028AED0, 0x002748E0) is a different
  cause. Probes z1a–z1k (`z1*_*.cpp`) modelled memset-clear + placement-new + inline `Assign`:
  pre-initialised local, ternary, if/else local, sibling block, inline helper, named zero local, and
  local-declared-before-memset all give the same registers for the single-allocation shape
  (memset zero in EAX, local in EDI, `test eax,eax`); the ternary/if-else forms differ only in putting
  `xor edi,edi` on the null path. The two-allocation generator shape (z1k) reproduces the parked
  rebuild exactly — shared zero in EBP with `cmp reg,ebp` tests and the handler in EBX — under `/G6`,
  `/G7`, with and without `/EHsc`. No stored non-zero comparison exists in that shape, so this pattern
  neither explains nor fixes it; there the documented ranking ("one register, one life") is the frame,
  and what lowers the shared zero's weight in the game is still open.
- xb 0x002404C0 makes no zero register at all in the rebuild (immediates/`test`), so the precondition
  fails; xb 0x0025A920's BL-held constant 1 is a different byte-value effect (its `== 1` is an `if`
  condition on a shader field; untested in that shape).

## Suggested COMPILER_NOTES.md text (draft only — not applied)

> | EBP in use, EBX empty, the callee-saved zero register in EBP | A comparison against a non-zero constant anywhere in the function: `x == 1` / `x != 1` (byte or dword, stored via setcc or in an `if`) reserves EBX for its byte result during allocation, the result ends in AL, EBX stays empty and the zero register takes EBP. Write the test against zero (`!x`, `x != 0`, `x ? 0 : 1`) and the zero register takes EBX, the test becoming `cmp dl,bl`. Measured on z2a–z2o (15 compiles, `/G6` and `/G7`): `!= 1`, `== 1`, int source, bool target, if-condition and flag-first all give EBP; `!x`, ternary, `!= 0`, `^ 1` and no flag statement give EBX. Named zero locals, count locals, pointer-walk loops and `0.0f` spellings do not move it. This is the EBX-empty class above (0x004872E0, 0x005694C0 to recheck); for 0x00291E10 it is the zero-register half of the gap — write the flag `!m_Field34`, not `m_Field34 != 1`. |

## Files

- Probes: `work\research\compiler\z1a_*.cpp` … `z1k_*.cpp` (constructor/allocator family),
  `z2a_*.cpp` … `z2o_*.cpp` (reset family, the pattern above); one spelling per file.
- Listings/objects: `work\research\compiler\out\` (`.cod` = `/FAcs` listing, `.obj`).
- This report: `work\research\compiler-pattern.md`.
