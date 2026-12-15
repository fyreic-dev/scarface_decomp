# Naming empty / tag functions from usage context — batch #2 (HELP_WANTED 1.4)

Scope: PC matched functions that are empty or return a single constant / address / global, still
unnamed (or known only as `Class::vfunc_N`). Names are proposed **only** where caller/comparison
evidence pins what the value is; otherwise the entry says "leave unnamed" and what would decide it.
A guessed identifier is worse than none (AGENTS.md rule 7, docs/NAMES.md).

## Exclusions (previous lane)

`work/research/names-empty-tags.md` did not exist when this lane started; it appeared (from the
concurrent previous lane) while this file was being prepared, and was re-checked before finishing.
Its 28 headed candidates are exactly the exclusion set used here (first taken from that lane's
in-progress `work/research/_gather.py` `CANDS` list, then verified against the landed file's
headings A1–G5) — none of those 28 reappear as candidates below. Four VAs below (0x00439F90,
0x004B4420, 0x004B4430, 0x00678CC0) are mentioned in that file only in passing, as neighbours /
variants inside its C5/G2/G3 entries; they are not among its 28 headed candidates and are
examined in full here:

`0x0046D110 0x0046ED10 0x004707B0 0x0047AAA0 0x00470800 0x0047AAC0 0x006A4900 0x0050DF80
0x00488000 0x00488010 0x00488160 0x0041F6C0 0x00487FD0 0x0040A710 0x0040A720 0x00438CD0
0x00433D60 0x00677DA0 0x0041E8E0 0x005EC7B0 0x0041BA40 0x00599A40 0x00599A60 0x004462F0
0x004B4400 0x00678CB0 0x0072C940 0x00702F18`

## How candidates were found

`reports/verified_registry.json` (PC entries, `bin: pc`) scanned for bodies that are empty or a
single `return` of a constant, own address `(const void*)&sub_…`, or a single `DAT_…` global
(last top-level brace block of the matched code, so template class braces don't fake empties),
size ≤ 40, filtered to unnamed / `vfunc_N`-only in `reports/names.json`, cross-referenced with
`reports/class_map_pc.json`, `reports/class_hints_pc.json`, `reports/pairing_xb_pc.json`,
`reports/script_typed_bindings.json` (PC typed list), `docs/function_guide.json`, and every
occurrence in `reconstructed_src/pc`. None of the 20 below is a script-command handler in
`script_typed_bindings.json` (PC), and none has a real name in `reports/names.json` today.

Key finding for this batch: the `&sub_…` tag family is the CScript type-token system.
`sub_00488230` (GlobalFunctions.cpp:117515ff) maps a descriptor's handler pointer to a one-letter
type code, and matched `CScript::FunctionN/MethodN` constructors store a tag function's address
(not a call) and feed it to `sub_00488230` to get their return type's code. Where such a
constructor's template parameters are known from the game's RTTI (stated in its matched `// what:`),
the tag's type is pinned exactly.

## Summary

| VA | Size | Now known as | Returns | Proposal | Confidence |
|---|---|---|---|---|---|
| 0x00439F90 | 6 | sub_00439F90 | own address | `BoolTypeTag` | High |
| 0x00446640 | 6 | sub_00446640 | own address | `IntTypeTag` | High |
| 0x004469F0 | 6 | sub_004469F0 | own address | `UnsignedIntTypeTag` | High |
| 0x00447790 | 6 | sub_00447790 | own address | `ScriptObjectPtrTypeTag` | High |
| 0x004463A0 | 6 | sub_004463A0 | own address | leave unnamed | — |
| 0x00487FE0 | 6 | sub_00487FE0 | own address | leave unnamed | — |
| 0x00488020 | 6 | sub_00488020 | own address | leave unnamed | — |
| 0x00488050 | 6 | sub_00488050 | own address | leave unnamed | — |
| 0x004B4420 | 3 | sub_004B4420 | 5 | leave unnamed | — |
| 0x004B4430 | 3 | sub_004B4430 | 15 | leave unnamed | — |
| 0x00678CC0 | 6 | sub_00678CC0 | 640 | leave unnamed | — |
| 0x006E3DD0 | 6 | fight::ParamEnumConstList<…>::vfunc_01 | 5 | `GetKind` (ParamValueEnum) | Medium |
| 0x0041C260 | 6 | fight::ParamVector<…>::vfunc_01 | 6 | `GetKind` (ParamValueVector) | Medium |
| 0x006E4150 | 6 | GangSpawnObject::vfunc_45 | 16 | `GetSpawnKind` | Medium |
| 0x00680D40 | 6 | CopSpawnObject::vfunc_45 | 32 | `GetSpawnKind` | Medium |
| 0x006EEC00 | 6 | om::EntityType<audio::Mix>::vfunc_02 | DAT_0085CEDC | `om::EntityType<audio::Mix>::GetMetaType` | High |
| 0x00481860 | 6 | om::EntityType<CarSound>::vfunc_02 | DAT_00811DB4 | `om::EntityType<CarSound>::GetMetaType` | High |
| 0x00481950 | 6 | CarSound::vfunc_12 | DAT_00811D84 | leave unnamed | — |
| 0x0050E560 | 6 | AITask_Chicken::vfunc_40 | 100 | leave unnamed | — |
| 0x00438400 | 3 | Animation360Action::vfunc_10 (cm: ScriptObject slot 5) | empty | `SetName` (class prefix unsettled) | Medium |

High-confidence proposals: **6** (4 CScript type tags, 2 EntityType slots). Medium: 5. Leave unnamed: 9.

---

## CScript type tags (`return (const void*)&sub_…`, 6 bytes each; no vtable — free functions)

Classifier for all of them: `sub_00488230` at GlobalFunctions.cpp:117515–117544. Constructors use
the pattern `function = (void*)sub_…; m_Field09 = sub_00488230(&function, size);` — the tag's
address is stored, never called for its return value.

### 0x00439F90 — `sub_00439F90`, 6 B, returns own address
- Evidence: `CScript::Function1<bool, char*>::Function1` (0x0043AAC0) uses it as the return-type
  tag, GlobalFunctions.cpp:54072; same in `Function1<bool, const char*>` (0x004F4FD0, :204749),
  `Function0<bool>` (0x004F51D0, :204925), `Method1<bool, unsigned int>` (0x00522EF0, :234961),
  `Method0<bool>::Method0` (0x005885F0, :321177). Classifier groups it as `'b'` (:117519, with the
  previous lane's 0x00487FD0). No Xbox pair, no class-map row, no script binding.
- Proposed: **`BoolTypeTag`** — High. Every matched user is a `bool`-returning CScript wrapper.

### 0x00446640 — `sub_00446640`, 6 B, returns own address
- Evidence: `CScript::Method0<int>::Method0` (0x004467F0, GlobalFunctions.cpp:65529),
  `Function0<int>` (0x004928D0, :124220), plus 0x004479B0 / 0x00492950 / 0x005F0140 (:67243,
  :124265, :404930). Classifier: `'i'` group (:117532). Paired xb 0x0002D5B0 (order), also unnamed there.
- Proposed: **`IntTypeTag`** — High.

### 0x004469F0 — `sub_004469F0`, 6 B, returns own address
- Evidence: all three matched users are constructors whose `// what:` (from RTTI) names an
  `unsigned int` return: `Method0<unsigned int>` (0x00446AB0, :65855),
  `Method1<unsigned int, int>` (0x00523170, :235137),
  `Method1<unsigned int, const char*>` (0x00544890, :265966). Classifier puts it in the same
  `'i'` group as the plain-`int` tag (:117532) — unsigned int marshals with the int letter.
- Proposed: **`UnsignedIntTypeTag`** — High.

### 0x00447790 — `sub_00447790`, 6 B, returns own address
- Evidence: `CScript::Method0<ScriptObject*>::Method0` (0x005889B0, :321509) and
  `Function2<ScriptObject*, const char*, unsigned int>` (0x004478B0 :67141 and 0x0059C670) use it
  as return-type tag. Classifier: `'o'` (:117537, with 0x004881A0).
- Proposed: **`ScriptObjectPtrTypeTag`** — High.

### 0x004463A0 — `sub_004463A0`, 6 B, returns own address — LEAVE UNNAMED
- Evidence: return-type tag (size 12) in `CScript::ScriptFunction::ScriptFunction`
  (0x004BFC40, :159924) and `CScriptFunction1` (0x004BFF50, :160085) — neither template spells a
  C++ type. Also passed in `GameObject::initPersistFields` (0x00446430, :64953–64954) as arg 3
  with type-id 19 and size 12 at offsets 84/100; console type 19 is TypePoint3F (12 bytes,
  `reports/names.json` pc:0x00495C30). Classifier letter is `'w'` (:117540), shared with
  0x004881D0. 12-byte evidence points at a vector/point type, but `'w'` is unattested anywhere
  else and the two ScriptFunction constructors don't name their return type either.
- Deciding evidence: a matched `MethodN<T,…>`/`FunctionN<T,…>` constructor (T from RTTI) using
  this tag as its return type, the way the four tags above are pinned.

### 0x00487FE0, 0x00488020, 0x00488050 — contiguous tag run — LEAVE UNNAMED (all 6 B, own address)
- Evidence: only the classifier references them in matched code: 0x00487FE0 alone → `'B'`
  (:117520; 0x00487FF0 also alone → `'B'`), 0x00488020 → `'S'` (:117524, grouped with
  0x00488030/0x00488040), 0x00488050 → `'c'` (:117527, grouped with 0x00488060–0x00488080).
  No constructor in `reconstructed_src/pc` stores them as a return-type tag, so their C++ types
  are not pinned — several distinct handlers share each letter, so the letter alone cannot name
  the type. (The run continues through 0x004881F0 with the same pattern; 0x00488000/10/60-batch
  neighbours were in the previous lane or excluded above.)
- Deciding evidence: a matched CScript constructor/descriptor registration that stores one of
  these addresses alongside a stated template type or a stated field type (as
  `GameObject::initPersistFields` does for 0x004463A0), or the registration table that fills
  ValueDescriptor handler fields for field types.

## Constant returns, free functions (no class)

### 0x004B4420 — `sub_004B4420`, 3 B, returns 5 — LEAVE UNNAMED
- Evidence: lower bound in `sub_0047CF40` (GlobalFunctions.cpp:104851–104854: a field at +0x44
  tested `>= 5 && <= 15`); `(sub_004B4420() - 1)` = 4 passed to the threshold/sentinel check
  `sub_0047F9C0(char)` (sentinel 255 = "list empty", its code at 0x0047F9C0) throughout
  `State::sub_004F0840` in PauseManager.cpp:186/189/194, and to `sub_0047EE10` under
  `mode==0x80` (GlobalFunctions.cpp:203778, inside sub_004F45F0). Class hint ties it to
  PauseManager (scarface-p3d, via class_hints_pc). The previous lane took its neighbour
  0x004B4400 (returns 2). Nothing labels *what* 5 bounds.
- Deciding evidence: a name for the +0x44 field ranged 5–15 in sub_0047CF40, or for DAT/min-max
  pair in the settings structure these three accessors (2/5/15) read from.

### 0x004B4430 — `sub_004B4430`, 3 B, returns 15 — LEAVE UNNAMED
- Evidence: upper bound of the same 5–15 range (GlobalFunctions.cpp:104852); base value in
  `sub_004B7A20` (:152796: `kind = sub_004B4430() - DAT_0073BD0A`, then +2/+1 by which text
  marker matches, else 0 or `sub_004B43C0()`).
- Deciding evidence: as for 0x004B4420 (the pair is one range), plus what DAT_0073BD0A is.

### 0x00678CC0 — `sub_00678CC0`, 6 B, returns 640 — LEAVE UNNAMED
- Evidence: none in usage. No occurrence in `reconstructed_src/pc` outside its own definition
  (GlobalFunctions.cpp:497471), no class-map row, no class hint, no function-guide entry.
  Xbox pair 0x0024E1F0 (`shape`), also unnamed. Its neighbour 0x00678CB0 (448) was the previous
  lane's; the pair look like size-of getters, but no caller survives in matched code to say
  size of *what*.
- Deciding evidence: an (unmatched) caller using the return as an allocation/size, or a vtable
  slot assignment for its Xbox twin.

## fight::Param kind constants (vtable slot 1 of the ParamValue* bases)

Each subclass returns a *different* small constant from slot 1 — the classic per-subclass
type-id shape. Family (class_map_pc): ParamValueBool/Float/String/… slot 1; attested values
include 2 (ParamFloatConstRange<SpeedCondition> 0x00532090-based twin), 3, 5, 6, 9, 10.
No same-slot function in the family carries a real name in `reports/names.json` (all slots
checked), and no matched caller compares the result, so the identifier is inferred.

### 0x006E3DD0 — `fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01`, 6 B, returns 5
- Class map: `fight::ParamValueEnum`, slot 1 (shared code). Hint: game + scarface-p3d agree
  (published research corroborates the *class*, not a name). Paired xb 0x000DD640.
- Proposed: **`fight::ParamValueEnum::GetKind`** — Medium (semantics: unique-per-subclass kind
  id; identifier inferred).

### 0x0041C260 — `fight::ParamVector<AnimationRetargetingTrack>::vfunc_01`, 6 B, returns 6
- Class map: `fight::ParamValueVector`, slot 1. Extra evidence: its address is stored as a
  function-pointer field (+0x0C) in a registration descriptor built in `sub_0041F1B0`
  (GlobalFunctions.cpp:28491) and again in sub_0059A510 (:339268), alongside two other handlers
  — consistent with a kind/type-id handler stored in a param-type descriptor.
- Proposed: **`fight::ParamValueVector::GetKind`** — Medium.

## SpawnObject kind bits (vtable slot 45)

### 0x006E4150 — `GangSpawnObject::vfunc_45`, 6 B, returns 16; 0x00680D40 — `CopSpawnObject::vfunc_45`, 6 B, returns 32
- Evidence: slot 45 returns a single bit per spawn class: DealerSpawnObject = 8 (0x006E3EB0),
  CallForVehicleSpawnObject = 64 (0x006A4970), and the non-constant sibling
  `AddressSpawnObject::vfunc_45` (0x005F9D80, AddressSpawnObject.cpp:232–251) returns
  64 by default, overridden to 4/16/32 by three flag fields. The decisive caller:
  `sub_004E9370` tests `m_FieldA0 & ((Object*)a1)->vfunc_45()` (GlobalFunctions.cpp:195641) —
  a mask-membership test, not an equality/index use.
- Proposed (both): **`GetSpawnKind`** — Medium (bit-kind semantics certain; exact identifier
  inferred). Note the class-map "scarface-p3d differs" hints for these two VAs name unrelated
  shared-code classes; not used as evidence.

## om::EntityType slot 2 — returns the type's MetaType record global

### 0x006EEC00 — `om::EntityType<audio::Mix>::vfunc_02`, 6 B → DAT_0085CEDC = `gMixMetaType`
### 0x00481860 — `om::EntityType<CarSound>::vfunc_02`, 6 B → DAT_00811DB4 = `gCarSoundMetaType`
- Evidence: class map slot 2 of `om::EntityType<T>` for every instantiation; each returns the
  DAT global that `reports/names.json` (data section) names `g<T>MetaType` from the game's own
  type information (e.g. pc:0x0085CEDC gMixMetaType, pc:0x00811DB4 gCarSoundMetaType), and the
  matching `Create<T>MetaType` functions (e.g. 0x00480C30ff) build those records. This is the
  same shape NAMES.md records as `Class::GetClassRep` for class-record getters. Slot 3 returns a
  different unnamed DAT per instantiation (left alone here). Hints: scarface-p3d agrees on class.
- Proposed: **`om::EntityType<audio::Mix>::GetMetaType`** / **`om::EntityType<CarSound>::GetMetaType`** — High.

### 0x00481950 — `CarSound::vfunc_12`, 6 B → DAT_00811D84 (unnamed data) — LEAVE UNNAMED
- Evidence: slot 12 of the sound classes each returns a distinct global in the block
  DAT_00811D80+4·i, immediately before the `g*MetaType` block at 0x00811DB0. Caller chain in the
  sibling class: `GlobalVehicleSound::vfunc_05` (GlobalVehicleSound.cpp:207) does
  `((Object*)vfunc_12())->vfunc_02()` then `->vfunc_01(a1, this)` — i.e. slot 12 returns an
  object whose slot 2 (the EntityType→MetaType getter above) returns another object. So slot 12
  very likely returns this sound's EntityType record, but DAT_00811D84 has no name in
  `reports/names.json` data and no matched caller states the type.
- Deciding evidence: naming DAT_00811D84 (e.g. as `gCarSoundEntityType`) from its writer, or a
  caller typed as `om::EntityType<CarSound>*`.

## AITask slot 40

### 0x0050E560 — `AITask_Chicken::vfunc_40`, 6 B, returns 100 — LEAVE UNNAMED
- Evidence against a quick name: slot-40 siblings describe *different* roles in their matched
  `// what:` lines — priority (AITask_FleeFromPosition 0x0050F950: "Gives fleeing top priority…"),
  a tuning/time value (AITask_PedFlee 0x005116B0: civilian retreat time or 0), a cached id
  (AITask_BasicInVehicle 0x00515BB0: id for "gAITW_BasicInVehicle"), and INT_MAX for never-run
  AITask_Dummy (0x00514B30). The one clear consumer, `AIActionTreeCreatingTask::vfunc_32`
  (0x0050F140, AIActionTreeCreatingTask.cpp:645/649), just stores `vfunc_40()` into a generic
  `m_Field28` or 0. Constant 100 for Chicken fits several of these readings.
- Deciding evidence: a name for `m_Field28` from its other uses, or a caller comparing slot-40
  values across task types.

## Empty virtual

### 0x00438400 — `Animation360Action::vfunc_10`, 3 B, empty
- Vtable context conflicts: registry symbol says Animation360Action slot 10; class map says
  ScriptObject slot 5 (shared code in unrelated tables). Class hint (scarface-p3d) says
  "StmtNode" and *differs* from the game reading — not relied on.
- Evidence: `docs/function_guide.json` (from SPEC-006, repo clean-room spec work) describes pc
  0x00438400 as "An entity's name setter that does nothing (the released game keeps no names)."
  Matched callers pass a single argument and discard it, e.g. ActiveWheeledVehicleObject.cpp:51,
  AirplaneLocomotion.cpp:356, BoatAITask_Enemy.cpp:236. Paired xb 0x00022710.
- Proposed: **`SetName`** — Medium. The no-op name-setter role is documented in-repo; the class
  prefix (`ScriptObject::` vs `Animation360Action::`) is unsettled, so a maintainer should fix
  the prefix from the vtable layout before recording.

---

Sources checked and credited where used: in-repo matched code (`reconstructed_src/pc`,
`reports/verified_registry.json`), the game's RTTI-derived class map (`reports/class_map_pc.json`),
scarface-p3d agreement flags in `reports/class_hints_pc.json` (class corroboration only, no names
taken), data names in `reports/names.json`, and SPEC-006 via `docs/function_guide.json` for
0x00438400. No leaked material consulted.
