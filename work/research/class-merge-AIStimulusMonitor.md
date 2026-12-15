# Class-merge diagnosis: AIStimulusMonitor (HELP_WANTED 2.6)

One class only, diagnosed read-only. Nothing outside `work/research/` and the scratch
`work/pc_<VA>.cpp` copies was touched; nothing was kept/recorded, and no merged class was
written to `reports/classes/`.

## Class

`AIStimulusMonitor` — the only size conflict in `reports/classes.json`
(`xb:AIStimulusMonitor` and `proto:AIStimulusMonitor`, 2 functions each, `proven: 0`):

```
+0x8: copies disagree on its size (bool m_Field08;, int m_Field08;)
```

Re-running the merge logic read-only (`portal/tools/class_merge.py:merge`, no files written)
on the current PC registry copies gives the identical conflict, so the PC twins are in the
same state (`reports/classes.json` predates the PC rows for this class). `merge()` drops the
conflicting member entirely (rendered as `char m_pad04[0x8]` with only `m_Field0C` left), so
neither function can compile against the rendered merged class as-is.

## Disagreeing copies (VA + declaration)

Two copies per binary; the PC bodies are the testable ones (xb/proto binaries are absent —
`portal/doctor.py` — and are recorded byte twins of the PC ones, same sizes 18/5 bytes).

### Copy A — `vfunc_00`, member at +0x08 typed `int`

| Bin | VA | Declaration of +0x08 / +0x0C | Body use |
|---|---|---|---|
| pc | `0x00529380` | `int m_Field08;` (+0x08), `bool m_Field0C;` (+0x0C) | `m_Field0C = true; result = DAT_0080AC04; m_Field08 = result->unk2C; return (int)result;` (`unk2C` is an `int` at +0x2C of the global object) |
| proto | `0x00102E50` | same | `m_Field08 = *(int*)(DAT_0045A0EC + 44);` |
| xb | `0x0011E020` | same | `m_Field08 = *(int*)(DAT_004879E8 + 44);` |

### Copy B — `vfunc_02`, member at +0x08 typed `bool`

| Bin | VA | Declaration of +0x08 | Body use |
|---|---|---|---|
| pc | `0x005293A0` | `bool m_Field08;` (+0x08), no +0x0C member | `m_Field08 = false;` |
| proto | `0x00102E70` | same | same |
| xb | `0x0011E040` | same | same |

Both copies also disagree secondarily on slot 0: copy B declares `virtual void vfunc_00();`,
copy A (the owner) declares `virtual int vfunc_00(int a1);`. `class_merge.merge` already
resolves this in the owner's favour, and the owner signature below compiles for both
functions, so it is not the blocker.

## Evidence per copy

Target bytes/disassembly from `portal/agent.py packet pc …` (game file present locally):

- **vfunc_00 (copy A, pc 0x00529380, 18 bytes)** —
  `C6 41 0C 01` `mov byte ptr [ecx+0xC],1`; `A1 04 AC 80 00` `mov eax,[0x80AC04]`;
  `8B 50 2C` `mov edx,[eax+0x2C]`; **`89 51 08` `mov [ecx+0x8],edx` (dword store)**;
  `C2 04 00` `ret 4`. The +0x08 store is a full 4-byte copy of a dword loaded from
  `global+0x2C`. A plain `bool` assignment of that int would need an int→bool conversion
  (test/setne + byte store) and the game bytes contain none.
- **vfunc_02 (copy B, pc 0x005293A0, 5 bytes)** —
  **`C6 41 08 00` `mov byte ptr [ecx+0x8],0`**; `C3` `ret`. A 1-byte store at +0x08.
  A plain `int` assignment of `false` would be an 8-byte dword-immediate store
  (`C7 41 08 00 00 00 00 C3`), which is not what the game has.
- **Constructor (not in the merge group — registry symbol `sub_00529320`, but
  `reports/class_map_pc.json` assigns pc `0x00529320` to `AIStimulusMonitor` as its
  constructor, and `reports/names.json` names it `AIStimulusMonitor::AIStimulusMonitor`)** —
  `33 C0` `xor eax,eax`; **`89 46 08` `mov [esi+0x8],eax` (dword store of 0)**;
  `88 46 0C` `mov [esi+0xC],al` (byte store of 0). Its recorded matched code types the
  members `int unk08` / `unsigned char unk0C` and assigns `unk08 = 0; unk0C = 0;`.
  The same dword-+0x08 / byte-+0x0C pairing appears in `sub_00529360` (`89 48 08` /
  `88 48 0C`, also assigned to this class in class_map). `docs/cleanroom/SPEC-035…` §C.2
  describes the constructor the same way: "+0x08 becomes 0 and the byte +0x0C becomes 0".
- **Registrations give no tie-break:** `AIStimulusMonitor` has no entry in
  `reports/fields_pc.json`, `reports/script_fields_xb.json`, or the `members` of
  `reports/names.json` (checked programmatically; all absent).
- **class_map** (`reports/class_map_pc.json`): `0x00529380` = slot 0, `0x005293A0` = slot 2
  of `AIStimulusMonitor`'s vtable — confirming both functions belong to this one class and
  the byte-vs-dword difference at +0x08 is inside one object layout, not two classes.

So the +0x08 width evidence is 3 dword uses (vfunc_00's copy, the constructor, and
`sub_00529360`'s zeroing) against 1 byte use (vfunc_02). Copy B's `bool` typing is what its
own one-line body needs; it is a starter-code transcription choice, not evidence that the
whole field is one byte.

## Compile results per candidate

Candidates are in `work/research/classmerge/` (`vfunc00_<cand>.cpp`, `vfunc02_<cand>.cpp`).
Each uses one merged shape — `virtual int vfunc_00(int a1); virtual void vfunc_01();
virtual void vfunc_02(); char m_pad04[0x4]; <candidate at +0x08>; bool m_Field0C;`
(for 1-byte candidates a `char m_pad09[0x3]` keeps `m_Field0C` at +0x0C) — with the
function body verbatim from its registry copy, except the two `*_intbody`/`*_bytebody`
variants noted. All 13 files compile cleanly with
`portal/tools/msvc71/bin/cl.exe /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 /c` (exit 0, `.obj` beside
them). Byte-exactness (game flags above) via `portal/verify.py … --va … --bin pc`, and
confirmed with `portal/agent.py check` on `work/pc_<VA>.cpp` scratch copies for the
int/bool/custom/byte-body cases (MATCH / not-MATCH agreed in every case).

| Candidate typing of +0x08 | vfunc_00 (pc 0x00529380, target 18 B) | vfunc_02 (pc 0x005293A0, target 5 B) |
|---|---|---|
| `int` | **MATCH 18/18** (`89 51 08` dword store) | FAIL — compiles to 8 bytes, `C7 41 08 …` dword-imm store (3/5) |
| `unsigned int` | **MATCH 18/18** (indistinguishable here) | FAIL — 8 bytes, as `int` |
| `bool` (+pad09) | FAIL — 23 bytes: adds `85 D2 0F 95 C2 88 51 08` (test/setne/byte store) (12/18) | **MATCH 5/5** (`C6 41 08 00`) |
| `unsigned char` (+pad09) | FAIL — 18 bytes but `8A 50 2C 88 51 08` (byte load/store truncation) (16/18) | **MATCH 5/5** |
| `int`, vfunc_02 body → `*(bool *)&m_Field08 = false;` | — (body unchanged) | **MATCH 5/5** |
| `int`, vfunc_02 body → `*(unsigned char *)&m_Field08 = 0;` | — | **MATCH 5/5** |
| `bool` (+pad09), vfunc_00 body → `*(int *)&m_Field08 = result->unk2C;` | **MATCH 18/18** | — |
| 4-byte struct with `operator=(int)` (dword) + `operator=(bool)` (byte), bodies verbatim | **MATCH 18/18** | **MATCH 5/5** |

Baselines first confirmed: each original copy still passes `agent.py check` (MATCH 18/18
and 5/5) under its own contradictory typing, as recorded.

**Conclusion from the compiles:** no plain scalar typing makes *both verbatim bodies*
byte-exact — `int`/`unsigned int` fail only vfunc_02, `bool`/`unsigned char` fail only
vfunc_00. The only verbatim-for-both candidate is the overloaded-assignment struct, which
works purely by dispatching on the right-hand side's type; it is not recommended (see below).

## RECOMMENDED unified declaration

Type +0x08 as `int` (the 3-vs-1 width evidence, the constructor's dword-zero next to a
byte-zero at +0x0C, and vfunc_00 copying a whole int from `global+0x2C` all point the same
way), and revise vfunc_02's one-line body — the single byte store — to store through a byte
view. That is a body revision, not just a declaration swap: `merge_classes.with_class`
keeps bodies verbatim, so under the current tooling this class stays unproven until
vfunc_02's recorded text is revised (a person's portal step) to:

```cpp
class AIStimulusMonitor
{
public:
    virtual int vfunc_00(int a1);
    virtual void vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x4];
    int m_Field08;    // +0x08
    bool m_Field0C;   // +0x0C
};
```

with vfunc_02 written as `*(bool *)&m_Field08 = false;` (tested MATCH 5/5; the
`unsigned char … = 0` spelling also matches). vfunc_00 stays verbatim (tested MATCH 18/18
under this declaration). The struct-with-overloaded-`operator=` alternative also matches
both verbatim, but is rejected: no evidence the game field was such a type, it hides the
width difference instead of stating it, and `class_merge`'s parser cannot represent it
(`type_size` rejects non-scalar member types), so it would defeat the 2.6 merge it is
meant to feed.

## Residual risk

- **Signedness is undecidable from these bodies:** `unsigned int` compiles identically to
  `int` for both functions (all uses are stores). `int` is recommended only because the
  source value in copy A is itself typed `int` (`*(int*)(…+44)` / `unk2C`); a future
  sign-sensitive use of +0x08 could flip this.
- **+0x08 may be the head of an embedded record, not a plain int.** In the derived
  `AIFullStimulusMonitor` constructor (pc `0x005293F0`, SPEC-035 §C.2) the address of +0x08
  is handed to a builder call (`lea eax,[esi+8]` … `call`) as a "stimulus record at +0x08"
  in an object of size 0x5C, and vfunc_02's byte clear could be clearing a bool first byte
  of such a record. If a later matched function treats +0x08 as a sub-object, the flat
  `int` header will need replacing by that sub-object's type (and `class_merge` will
  report it unreadable until then). The flat header also already abstracts the real
  two-vptr layout (vptrs at +0x00 and +0x04, per the constructor/destructor copies) as
  `m_pad04`; that limitation predates this conflict and is unchanged by the recommendation.
- **Only the PC twins were byte-tested here.** xb/proto binaries are not present locally;
  their copies are recorded byte twins (18/5 bytes, identical declarations and bodies
  modulo the DAT address), so the recommendation should transfer, but a
  `merge_classes.py --verify` run by the owner (which also regenerates `reports/classes.json`,
  currently lacking the pc row) is still needed to prove it on all three binaries.
- vfunc_01 has no matched function; its `virtual void vfunc_01();` stand-in is carried over
  unchanged and is untested by either function.
