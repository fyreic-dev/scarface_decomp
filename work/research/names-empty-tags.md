# Naming empty functions and type tags from usage context (HELP_WANTED §1.4)

Research lane: PC matched functions whose own bytes say almost nothing — empty
bodies, `return <constant>`, `return <own address>`, `return <global>` — named
(or deliberately left unnamed) from where they are used: vtable slot and
siblings, callers and comparisons in the matched PC code, script bindings,
RTTI class names.

**Rules followed.** Clean-room rule honoured: only material already published
in this repository was used (`reports/verified_registry.json`,
`reports/class_map_pc.json`, `reports/class_hints_pc.json`, `reports/names.json`,
`reports/script_bindings.json`, `reports/pairing_xb_pc.json`,
`reports/folded_functions.json`, `docs/function_guide.json` (the SPEC-006
"reported" PC part), and `reconstructed_src/pc/`). No leaked source or symbol
files were opened, searched or downloaded. Where a lead comes from published
research it is credited: scarface-p3d (by aap, MIT) reaches this report only
through the `source`/`note` columns of `reports/class_hints_pc.json`, and each
such use is marked. `docs/function_guide.json` entries are the clean-room
examiner's reported PC guide (SPEC-006 §4, marked **[reported]**, not
**[checked]**), so they are treated as one witness, never the only one.
Nothing was edited outside this file; no match is claimed (these functions are
already byte-matched in the registry — this report only proposes *names*).

A guessed name is worse than none (AGENTS.md rule 7). Where the evidence
fixes a function's *role* but not its original spelling, that is said
explicitly. Where it fixes neither, the entry says **leave unnamed** and
states what evidence would decide it.

## How the candidates were found

Scanning the `code` field of every PC entry in `reports/verified_registry.json`
for bodies that are empty, a single `return <constant>`, `return &self`, or
`return DAT_…`, restricted to `size ≤ 20`, gives 194 unnamed (or
`Class::vfunc_NN`-only) functions: 118 `return DAT_…`, 41 return-own-address /
other single returns, 21 "empty", 14 return-constant. Two corrections came
from reading the full matched code, and they matter:

* **Not every `return DAT_…` is an address.** A 6-byte body can be either
  `mov eax, imm32` (the *address* of a `.rdata`/vtable item) or
  `mov eax, [addr]` (a *load* of a global). The matched code's declared type
  of the `DAT_` and the neighbouring setter decide which. Most candidates
  below are global *getters* (loads), not type tags.
* **Nine of the 21 "empty" bodies are not empty.** The scanner read the
  first `{…}` in the file (a class declaration) instead of the function body.
  Those are one-line invokers of a stored member-function pointer
  (`(target->*m_Getter)()`). They are included below (§F) as reclassified
  entries, because their slot semantics *are* recoverable from the family
  pattern — but they are not empty functions.

For each candidate I cross-referenced, where present: the PC class-map row
(`reports/class_map_pc.json`, which gives class + vtable slot for `virtual`
rows), the class hint (`reports/class_hints_pc.json`, whose `note` says
whether scarface-p3d agrees), an Xbox twin through
`reports/pairing_xb_pc.json` plus that twin's entry in `reports/names.json`,
`reports/folded_functions.json` (PC and Xbox) for linker-folded bodies,
`reports/script_bindings.json` and `reports/script_typed_bindings.json` for
the Xbox twin (no candidate below is a script handler — all checks came back
empty), and every occurrence of `sub_XXXXXXXX` / `DAT_XXXXXXXX` in
`reconstructed_src/pc/` (2,043 files indexed). Current names below are the
registry `symbol` (usually `Class::vfunc_NN` or `sub_XXXXXXXX`).

**Totals:** 28 candidates examined. 7 high-confidence proposals (§A, §B),
9 medium (§C, §F — role/identity certain, original spelling inferred),
12 left unnamed (§D, §E, §G) with the deciding evidence stated.

---

## A. `renderer::` kind masks — return a single-bit constant at a fixed slot

Six functions, two hierarchy families. Every concrete `…Primitive` returns its
mask at **slot 7**; every concrete `…Container` at **slot 25**; the values are
distinct single bits (17–27 used across the ten known members; the other four
members — Skidmark/Vehicle piece and container — are in the table note below).
`docs/function_guide.json` (SPEC-006 §4, reported) describes each PC function
in exactly these terms ("Decal piece's kind mask", etc.). The parallel
hierarchy is documented checked-on-Xbox in SPEC-005 §4.3: each
`renderer::…Renderable` constructor stores a distinct *type mask* (0x2, 0x4,
0x8, 0x20, 0x40, …) at +0x54. No matched PC caller compares these constants
directly (callers go through the base-class slots), so the evidence is:
fixed slot per family + distinct single bit per class + the function-guide
identification + the SPEC-005 parallel. `reports/class_map_pc.json` and
scarface-p3d agree on class and slot for all six (class-hints note
"scarface-p3d agrees", source `game`).

Family table (all six candidates plus the remaining matched members):

| Function | VA | Class / slot | Returns | function_guide |
|---|---|---|---|---|
| `renderer::OceanPrimitive::vfunc_07` | 0x004707B0 | OceanPrimitive / 7 | 0x20000 (bit 17) | "Ocean piece's kind mask." |
| `renderer::OceanContainer::vfunc_25` | 0x00470800 | OceanContainer / 25 | 0x40000 (bit 18) | "Ocean container's kind mask." |
| `renderer::WakePrimitive::vfunc_07` | 0x0047AAA0 | WakePrimitive / 7 | 0x80000 (bit 19) | "Wake piece's kind mask." |
| `renderer::WakeContainer::vfunc_25` | 0x0047AAC0 | WakeContainer / 25 | 0x100000 (bit 20) | "Wake container's kind mask." |
| `renderer::InstancePrimitive::vfunc_07` | 0x0046ED10 | InstancePrimitive / 7 | 0x200000 (bit 21) | "Instanced piece's kind mask (0x200000)." |
| `renderer::DecalPrimitive::vfunc_07` | 0x0046D110 | DecalPrimitive / 7 | 0x400000 (bit 22) | "Decal piece's kind mask." |
| (matched, not a candidate) Skidmark piece | 0x004760D0 | see note | 0x1000000 (bit 24) | "Skid-mark piece's kind mask." |
| (matched, not a candidate) `renderer::VehicleContainer::vfunc_25` | 0x00478B20 | slot 25 | 0x2000000 (bit 25) | "Vehicle container's kind mask." |
| (matched, not a candidate) `renderer::SkidmarkContainer::vfunc_25` | 0x004760F0 | slot 25 | 0x4000000 (bit 26) | "Skid-mark container's kind mask." |
| (matched, not a candidate) Vehicle piece | 0x00478B10 | see note | 0x8000000 (bit 27) | "Vehicle piece's kind mask." |

Note on the two shared-code rows: the class map attributes 0x004760D0 to
`renderer::DecalContainer` slot 25 and 0x00478B10 to
`renderer::InstanceContainer` slot 25 (both marked "also in unrelated tables:
shared code"), while the function guide attributes them by address cluster to
the Skidmark/Vehicle *pieces*. The six candidates above are not affected (both
sources agree on them); the discrepancy is recorded here because it bounds
what the class map alone can prove.

### A1. 0x0046D110 — `renderer::DecalPrimitive::vfunc_07`, 6 B, slot 7, returns 0x400000

Evidence: class map `virtual slot 7`; class hint agrees with scarface-p3d;
function guide "Decal piece's kind mask."; matched body and slot siblings in
`reconstructed_src/pc/engine/DecalPrimitive.cpp:13-27` (slot 3 deleting
destructor at :30-60 shows the class shape). Xbox twin 0x000517E0 (pairing by
table) is unnamed there too.
**Proposed: `renderer::DecalPrimitive::GetKindMask`. Confidence: high**
(role certain; exact spelling inferred from the guide's "kind mask" wording —
`GetTypeMask` is the plausible alternative).

### A2. 0x0046ED10 — `renderer::InstancePrimitive::vfunc_07`, 6 B, slot 7, returns 0x200000

Evidence: same pattern (`reconstructed_src/pc/engine/InstancePrimitive.cpp:13-27`;
guide gives the value explicitly). Xbox twin 0x00053470 unnamed.
**Proposed: `renderer::InstancePrimitive::GetKindMask`. Confidence: high** (same caveat).

### A3. 0x004707B0 — `renderer::OceanPrimitive::vfunc_07`, 6 B, slot 7, returns 0x20000

Evidence: class map + scarface-p3d agreement; guide "Ocean piece's kind mask.";
definition at `reconstructed_src/pc/engine/OceanPrimitive.cpp:65-72`. Sibling
slots of the same class: 8, 13, scalar deleting destructor at slot 3.
**Proposed: `renderer::OceanPrimitive::GetKindMask`. Confidence: high** (same caveat).

### A4. 0x0047AAA0 — `renderer::WakePrimitive::vfunc_07`, 6 B, slot 7, returns 0x80000

Evidence: as A3 (`reconstructed_src/pc/engine/WakePrimitive.cpp:17-24`).
**Proposed: `renderer::WakePrimitive::GetKindMask`. Confidence: high** (same caveat).

### A5. 0x00470800 — `renderer::OceanContainer::vfunc_25`, 6 B, slot 25, returns 0x40000

Evidence: container family slot 25 (see table); definition at
`reconstructed_src/pc/engine/OceanContainer.cpp:15-22`.
**Proposed: `renderer::OceanContainer::GetKindMask`. Confidence: high** (same caveat).

### A6. 0x0047AAC0 — `renderer::WakeContainer::vfunc_25`, 6 B, slot 25, returns 0x100000

Evidence: as A5 (`reconstructed_src/pc/engine/WakeContainer.cpp:15-22`).
**Proposed: `renderer::WakeContainer::GetKindMask`. Confidence: high** (same caveat).

---

## B. The time-of-day singleton getter

### B1. 0x005EC7B0 — `sub_005EC7B0`, 6 B, no vtable slot; returns global `DAT_0082B384`

Evidence (all in `reconstructed_src/pc/engine/GlobalFunctions.cpp`):

* Definition: :401943-401957 (`return DAT_0082B384;`).
* The global is written exactly twice elsewhere: `TODObject`'s constructor
  ends `DAT_0082B384 = this;` (:402318-402337, `extern TODObject* DAT_0082B384;
  // the time-of-day object` at :402295), and `TODObject`'s destructor clears
  it (:402042-402045). `TODObject::TODObject` is already named in
  `reports/names.json` (pc:0x005EC9B0) from its RTTI vtable store.
* Matched callers already declare it as the class's instance accessor:
  `static TimeOfDay* sub_005EC7B0(); // the instance` (:374115-374121), then
  call `…->sub_005EC890(…)` / `…->sub_005EC920()` on the result (:374292-374298).
* Neighbours null-check the same global directly (:401977, :402002).

Discrepancy recorded: the scarface-p3d caller hint for this address says
`VehicleSpawnObject` (`reports/class_hints_pc.json`, source `scarface-p3d`).
That lead is **rejected**: the game's own constructor/destructor and the
typed callers above fix the class as the time-of-day object. This is the
"every caller is a method of X ⇒ helper, not member" trap AGENTS.md warns
about, in reverse.

**Proposed: `TODObject::GetInstance`. Confidence: high.** (The matched code
also uses the alias class name `TimeOfDay` for the same object at :374115;
`TODObject` is the RTTI name and the script-command name, so it is preferred.)

---

## C. `CScript` type tags — return their own address, compared by pointer

Five functions of the form `return (const void*)&sub_XXXXXXXX;` (6 B each).
None sits in a class-map vtable; instead, each is *stored as a value*: the
constructors of `CScript::Method0/Function0/Function1<…>` put the tag
function's address into their own `function` local ("the return type; the
game keeps it in the argument's own slot") and pass it to 0x00488230, which
maps the pointer to a one-letter script type code. That mapping function
(0x00488230, `reconstructed_src/pc/engine/GlobalFunctions.cpp:117515-117543`)
is the decisive comparison site for all five:

```
if (function == sub_0041F6C0) return 'v';
if (function == sub_00439F90 || function == sub_00487FD0) return 'b';
…
if (function == sub_00488000) return 's';
if (function == sub_00488010) return 's';
…
if (function == sub_00488160 || function == sub_00488170) return 'f';
…
```

So each tag's *identity* (which C++ type it stands for) is fixed by the
constructor that uses it; only the original spelling is inferred. Proposed
names below are therefore **medium** confidence: identity high, spelling a
descriptive proposal, not a recovered original. Scarface-p3d caller hints
agree with the constructor evidence where present (credited per entry) but
are not needed for it.

### C1. 0x00488000 — `sub_00488000`, 6 B; 's' tag = `char*`

Evidence: `CScript::Method0<char*>::Method0` (0x005DFBF0, already named in
`reports/names.json`) stores it as its return type at
`GlobalFunctions.cpp:392777-392781`; the tag's own matched comment at
:392751-392753 says "A function that stands for a type: it returns its own
address, and 0x00488230 turns it into a one-letter code." Scarface-p3d hint
(source `scarface-p3d`): "CScript::Method0<char> by callers" — close; the
matched constructor fixes `char*` specifically.
**Proposed: `CScriptTypeTag_CharPtr`. Confidence: medium** (identity high).

### C2. 0x00488010 — `sub_00488010`, 6 B; 's' tag = `const char*`

Evidence: `CScript::Function0<const char*>::Function0` (0x004F5250) stores it
as its return type at `GlobalFunctions.cpp:204967-204971`. Scarface-p3d hint:
"CScript::Function0<char> by callers".
**Proposed: `CScriptTypeTag_ConstCharPtr`. Confidence: medium** (identity high).

### C3. 0x00488160 — `sub_00488160`, 6 B; 'f' tag = `float`

Evidence: `CScript::Function1<float, math::Vector>::Function1` (0x004BFD50)
stores it as its return type at `GlobalFunctions.cpp:159968-159972` (return
type `float`, size argument 4). Scarface-p3d hint: "CScript::Function1<float,math::Vector> by callers".
**Proposed: `CScriptTypeTag_Float`. Confidence: medium** (identity high).

### C4. 0x0041F6C0 — `sub_0041F6C0`, 6 B; 'v' tag = `void`

Evidence: the most-used tag in the program — 54 matched constructor sites
store it as the return type (`function = (void*)sub_0041F6C0; // the return
type…`, first at `GlobalFunctions.cpp:29179`, repeated throughout) and
0x00488230 maps it to `'v'` (:117518). Xbox twin 0x000111A0 by pairing
(`order`), unnamed there. No class-map row, no scarface-p3d hint.
**Proposed: `CScriptTypeTag_Void`. Confidence: medium** (identity high).

### C5. 0x00487FD0 — `sub_00487FD0`, 6 B; 'b' tag = `bool` (method variant)

Evidence: 0x00488230 maps it (with the function-variant tag 0x00439F90) to
`'b'` at `GlobalFunctions.cpp:117519`. No matched constructor usage was found
under its address name in the PC reconstructed code, and it has no class-map
row, hint or Xbox pairing — unlike C1–C4, identity rests on the single
comparison site plus its place in the dense 0x00487FD0…0x004881F0 run of
identical tag bodies (one per script type, in link order).
**Proposed: `CScriptTypeTag_Bool`. Confidence: medium-low** (the `'b'`
mapping is direct; which constructor family it serves is inferred).

---

## D. `pure3d::PrimGroup` slot 7 — a flags getter whose verb is not recoverable

### D1. 0x006A4900 — `pure3d::PrimGroupSkinnedPC::vfunc_07`, 6 B, slot 7, returns 0x101

Evidence: the only three slot-7 overrides in the `pure3d::PrimGroup`
hierarchy return flag combinations, not single bits — `PrimGroupStreamed`
0x006A4770 returns 129 (0x81), `PrimGroupSkinnedStreamed` 0x006A48B0 returns
385 (0x181), and this one returns 257 (0x101): a constant low bit plus
0x80 (streamed) / 0x100 (skinned-PC), additive in the combined class. The
class map and scarface-p3d agree on class+slot. Slot 8 of sibling
`PrimGroupSkinnedOptimized` is already named `::Display` (Fusion Fix via
`reports/names.json`), which confirms the slot numbering but not slot 7's
verb. No matched caller tests the bits, and `docs/FORMATS.md` documents no
PrimGroup type-flag word to match against.
**Leave unnamed — evidence insufficient for a name.** The flag decomposition
above is solid evidence for *what it returns*; `GetType` / `GetFlags` /
`GetPrimGroupType` would all be guesses. Deciding evidence: a matched caller
that tests bit 0x80/0x100, or the slot-7 name in a named sibling (the base
`pure3d::PrimGroup` slot 7 has no override in the registry, so the name would
have to come from the Xbox twin or a caller). **Confidence in the proposal
(none): —** (flag semantics: medium-high).

---

## E. Global getters (`return DAT_…` loads) — role clear, identity not

### E1. 0x0040A710 — `sub_0040A710`, 7 B; returns `unsigned short DAT_007B8F4C`

Evidence: the neighbouring setter 0x0040A6C0 (`GlobalFunctions.cpp:8158-8168`)
stores `DAT_007B8F4C = (unsigned short)sub_0047E690((int)DAT_0072F998)` on
both branches, and 0x0047E690 is matched as "Resolves a name to a short ID or
returns minus one" — so the global is a name-ID for the string at
DAT_0072F998, set during some object's construction. No matched caller of the
getter exists. Scarface-p3d hint (callers): `NISCharacterAnimationAction` —
a lead about its caller, not its identity. No class-map row.
**Leave unnamed.** Deciding evidence: a matched caller comparing the returned
ID (against what?), or the string at DAT_0072F998 identified through a
maintainer packet. A name like `Get…NameId` would only restate the stored
value. **Confidence: none proposed.**

### E2. 0x0040A720 — `sub_0040A720`, 7 B; returns `float DAT_007B8F50`

Evidence: definition at `GlobalFunctions.cpp:8203-8208`. Its neighbour pair
for the *next* global is explicit — 0x0040A730 returns `DAT_007B8F54` (:8220-8225)
and 0x0040A740 stores into the same address — so 0x0040A720 is the getter half
of a global-float pair whose setter is not in the matched code. The one
matched caller (`GlobalFunctions.cpp:47028-47034`) brackets calls to
0x0040A740(0) … `sub_0040A720()` (result discarded in the matched reading) …
0x0040A740(-1), i.e. it behaves like a saved/restored float setting around an
operation, but which setting is unknown. Scarface-p3d hint (callers):
`AnimationAction`.
**Leave unnamed.** Deciding evidence: the discarded return value in the
original caller (packet re-read), or the setter of DAT_007B8F50 matched.
**Confidence: none proposed.**

### E3. 0x00438CD0 — `sub_00438CD0`, 6 B; returns `int DAT_007BDA00`

Evidence: setter/getter pair at `GlobalFunctions.cpp:51335-51368` — the
setter (matched `what`: "Sets a global setting from a lookup of the given
value, falling back to 7 when the lookup fails") stores a looked-up setting
index, default 7; this function returns it. Class map: `callers` —
"every caller (1) is a method of HUDPresentationState" (that caller is not
in the matched code); scarface-p3d agrees. No matched caller, so what the
index *means* (which HUD presentation setting) is not in evidence.
**Leave unnamed.** Deciding evidence: the single HUDPresentationState caller
matched, or the lookup table behind 0x00438C90's `sub_0043D4F0` named.
**Confidence: none proposed.**

### E4. 0x00433D60 — `sub_00433D60`, 6 B; returns `DAT_007BD43C` (a heap pointer)

Evidence: immediate neighbours in `GlobalFunctions.cpp:44579-44631` — 0x00433D10
creates the global with `MemoryManager::CreateGameHeap(DAT_007BD440, 0x4000, heap, 0x10)`
(default pool 14), 0x00433D40 destroys it (`sub_0043CEC0(DAT_007BD43C)`) and
restores 14. So the *role* (return this subsystem's heap) is certain; the
*owning class* is not — the only attribution is the scarface-p3d caller hint
"ExplosionTemplate" (source `scarface-p3d`, no class-map row, no matched
caller). Naming it `ExplosionTemplate::GetHeap` on that basis alone would
record a guess as a class member.
**Leave unnamed — evidence insufficient for the class half of the name.**
Deciding evidence: any matched caller, or the Xbox twin's class context.
**Confidence: none proposed** (role alone: medium).

### E5. 0x00677DA0 — `sub_00677DA0`, 7 B; returns `unsigned short DAT_00831B10`

Evidence: definition only (`GlobalFunctions.cpp:497220-497238`); the global
is written nowhere in the matched PC code. Class map: `callers` —
"every caller (1) is a method of pure3d::TextureFontLoader" (unmatched
caller); scarface-p3d does not cover it. A ushort returned by a
TextureFontLoader-adjacent getter could be a glyph/count/format field, but
nothing in the repository distinguishes those.
**Leave unnamed.** Deciding evidence: the TextureFontLoader caller matched,
or another matched writer of DAT_00831B10. **Confidence: none proposed.**

### E6. 0x0041E8E0 — `sub_0041E8E0`, 6 B; returns the *address* `DAT_0072FC68`

Evidence: this one is an address-constant (6 B `mov eax, imm`), not a load —
the shared getter half of the fight-system string parameters. Static
initializers register it as the getter for many `fight::ParamString<…>`
conditions, e.g. `GlobalFunctions.cpp:571251-571253`:
`DAT_007FD45C.sub_0040FCF0((int)DAT_00730424, (int)sub_0041E8E0, (int)sub_0040FB60)`
where 0x0040FCF0 is matched as the constructor of
`fight::ParamString<UpperBodyAnimStateCondition>` (name in
`reports/names.json`); the same getter/setter pair recurs for
AnimationStateCondition, CharacterTypeCondition, … (:571408, :571439,
:571470, :571501, :571525). One other matched caller passes `this + 20` and
returns its result (:27204-27214), which the body ignores — consistent with
a getter that takes the object but returns a fixed item. What that item at
DAT_0072FC68 *is* (a string literal? a shared buffer?) cannot be read from
the repository, and guessing `GetString`-style names here would restate the
return type, which AGENTS.md rule 7 counts as a stand-in, not a name.
**Leave unnamed.** Deciding evidence: a maintainer packet for this function
(the bytes/item at DAT_0072FC68), or a named `fight::ParamString` getter
sibling establishing the slot's verb. **Confidence: none proposed**
(role as ParamString getter: high).

---

## F. Reclassified: not empty — one-line invokers of a stored pointer

These four were counted "empty" by the scanner (see Methodology) and are not.
Read in full, each is a 12–17 B virtual that calls a member-function pointer
stored in the object. Their *roles* are fixed by the bodies, the stored
pointer offsets, and the family pattern across sibling classes; the original
verbs are inferred, hence medium confidence.

### F1. 0x0041BA40 — `fight::ParamName<Animation360Track>::vfunc_06`, 12 B, slot 6

Body (matched): `return (target->*m_Getter)();` with `m_Getter` at +0x08;
matched `what`: "Invokes the Animation360Track member-function pointer at
+0x08 on the given track." Folded across 32 classes (ParamName/ParamBranch/
ParamConditionGroup instantiations, `reports/folded_functions.json` PC).
Family pattern: slot 5 applies a stored setter pointer at +0x08 with a value
argument (cf. `fight::ParamString<UpperBodyAnimStateCondition>` slot 5,
0x0041F170: "Calls the member function stored at +0x08 … with its second
argument"), slot 6 invokes the stored getter pointer and returns its value.
Scarface-p3d differs on the class (it says ParamBranch<ExitConditionTrack>);
the game's own class map (slot 6 of ParamName<Animation360Track>'s table)
and the matched template instantiation agree, so the class-map attribution
is used.
**Proposed: `fight::ParamName<Animation360Track>::Get`. Confidence: medium.**

### F2. 0x00599A40 — `fight::ParamEnum<SoundPlayTrack>::vfunc_05`, 17 B, slot 5

Body (matched): `(track->*m_Field08)(value);` — applies the stored setter
pointer at +0x08. Same family pattern as F1 slot 5.
**Proposed: `fight::ParamEnum<SoundPlayTrack>::Set`. Confidence: medium.**

### F3. 0x00599A60 — `fight::ParamEnum<SoundPlayTrack>::vfunc_06`, 12 B, slot 6

Body (matched): `return (target->*m_Getter)();` with `m_Getter` at +0x0C.
**Proposed: `fight::ParamEnum<SoundPlayTrack>::Get`. Confidence: medium.**

### F4. 0x004462F0 — `CScript::Method0<void>::vfunc_00`, 12 B, slot 0

Body (matched): `(obj->*m_Method)();` with the method pointer at +0x0C;
matched `what`: "Invokes the zero-argument void member-function pointer at
+0x0C on the given script object." This is the invoke slot shared by the
`CScript::Method0<T>` instantiations (their constructors are named in
`reports/names.json`, e.g. `CScript::Method0<void>::Method0`).
**Proposed: `CScript::Method0<void>::Invoke`. Confidence: medium**
(`Call` is the plausible alternative verb).

---

## G. Constant-returners and empties with no usable context

### G1. 0x0050DF80 — `Animation360Track::vfunc_32`, 6 B, slot 32, returns 1

Evidence *against* naming it: this body is linker-folded into **107 slots of
106 classes** (`reports/folded_functions.json` PC: AIActionLookAt slot 6,
AITask_* slot 43, Animation360Track slot 32, …) — it is the generic
`return 1` override, not a property of Animation360Track. The two matched
direct callers contradict each other and the constant: a count loop
(`int count = ptr->sub_0050DF80();` … `while (index < count)`,
`GlobalFunctions.cpp:112366-112377`, which would run exactly once) and a
three-way mode switch in `Script::SoundManagerGetOutputMode`
(`GlobalFunctions.cpp:131053-131064`, whose own `what` at :131041 describes
"the mode 0x2D69F0 gives (0, 2, anything else)" — always case 1 here). At
least one of those readings must be a misattribution of a virtual call to
this folded address; trusting either caller would manufacture a meaning.
**Leave unnamed.** Deciding evidence: a `packet` re-read of the two callers,
and the slot-32 bodies of the other *Track classes (the class map has no
other Track slot-32 row, because they share this address). **Confidence:
none proposed.**

### G2. 0x004B4400 — `sub_004B4400`, 3 B; returns 2

Evidence: three matched callers, none decisive — `Script::GetMissionCriticalPriority`
returns `(unsigned char)sub_004B4400()` (`GlobalFunctions.cpp:149317-149319`,
i.e. always 2); two allocation sites pass it as the `char` third argument to
0x0047FCE0 (`GlobalFunctions.cpp:383411`;
`reconstructed_src/pc/engine/AnimationLoaderObject.cpp:129-130`), matched as
"Initializes a named entry in the first free one of sixteen slots" — so `2`
is a slot/category index there. Its immediate neighbours are the same shape
(0x004B4420 returns 5, used as a `…-1` index and as a bounds value at
`GlobalFunctions.cpp:104851-104853`; 0x004B4430 returns 15, used at :152796),
but no class-map row exists for any of them; the only attributions are
scarface-p3d caller hints (AnimationLoaderObject for this one, PauseManager
for 0x004B4420 — inconsistent bases for a naming decision).
**Leave unnamed.** Deciding evidence: what the 0x0047FCE0 third argument
selects (named in a matched caller), or a class-map vtable row. **Confidence:
none proposed.**

### G3. 0x00678CB0 — `sub_00678CB0`, 6 B; returns 448

Evidence: sits in the `pure3d::frontend::App` cluster (0x00678C80 is
`pure3d::frontend::App::vfunc_00`; 0x00678CC0 next to it returns 640;
0x00678CD0 returns a global pointer). 640×448 is a plausible fixed frontend
size, which makes "width/height getter" a tempting guess — but no matched
caller, no class-map row for either function, no function-guide entry, and
the only attribution (scarface-p3d callers: `pure3d::frontend::Text`)
points at a different class than the address cluster does. Two weak,
conflicting leads do not sum to a name.
**Leave unnamed.** Deciding evidence: a matched frontend caller comparing
the result, or slot assignments for the App/Text vtables. **Confidence:
none proposed** (640×448 hypothesis: low).

### G4. 0x0072C940 — `sub_0072C940`, 1 B; empty

Evidence: none available in the repository. It is one of a cluster of twelve
1-byte `ret` bodies at 0x0072C940…0x0072EAC0 (0x0072CC00, 0x0072CC10,
0x0072CD30, 0x0072EA10…0x0072EAC0), each matched with the note "Same machine
code as sub_006DEDF0, which was matched first" — i.e. linker-folded empty
bodies (empty destructors / no-op overrides). No class-map row, no class
hint, no Xbox pairing, no matched caller (`sub_0072C940` occurs only at its
own definition, `GlobalFunctions.cpp:623770-623779`). Without a vtable slot
there is literally no context to name from; any name would be invented.
**Leave unnamed.** Deciding evidence: a vtable-slot attribution from the
class-map tooling (these addresses currently have none), or an Xbox twin
with a named slot. **Confidence: none proposed.**

### G5. 0x00702F18 — `sub_00702F18`, 3 B; returns 0

Evidence: none. Only occurrence in the matched PC code is its own definition
(`GlobalFunctions.cpp:567046-567053`). No class-map row, no hint, no pairing,
no script binding, no folded record. Included as the null case: a constant
returner about which the repository says nothing at all.
**Leave unnamed.** Deciding evidence: any caller or slot attribution.
**Confidence: none proposed.**

---

## Appendix: reusable listing script

A compact, runnable version of the candidate scan (candidates + class/slot
context). The report's counts above used stricter body patterns; this listing
also surfaces plain single-global getters, and shares the naive first-brace
flaw discussed in §Methodology — read the full matched code before trusting
any one line. Run from the repository root; read-only.

```python
"""List PC matched functions whose bodies say nothing: empty, return-constant,
return-own-address, return-global. Cross-references the class map.
Run from repo root:  python listing.py [maxsize]
"""
import json, re, sys
from collections import Counter

MAXSIZE = int(sys.argv[1]) if len(sys.argv) > 1 else 20

reg = json.load(open("reports/verified_registry.json", encoding="utf-8"))["entries"]
names = json.load(open("reports/names.json", encoding="utf-8"))["names"]
cmap = {r[0]: r for r in json.load(open("reports/class_map_pc.json", encoding="utf-8"))["functions"]}

def strip_comments(code):
    return "\n".join(l.split("//")[0] if "//" in l else l for l in code.splitlines())

def body(code):
    """Text between the braces of the LAST brace pair that closes at top level.
    (Naive first-brace extraction misreads class declarations as empty bodies;
    the fight::Param/CScript cases in the report are the cautionary tale.)"""
    c = strip_comments(code)
    # find the function definition: last '{' that starts a body at depth 0
    # fallback: first '{' ... matching '}'
    i = c.rfind("{")
    # safer: walk from the first '{' whose match is the final '}'
    starts = [m.start() for m in re.finditer(r"\{", c)]
    for s in starts:
        depth = 0
        for j in range(s, len(c)):
            depth += (c[j] == "{") - (c[j] == "}")
            if depth == 0:
                yield c[s + 1:j]
                break

def classify(code):
    for b in body(code):
        bn = re.sub(r"\s+", " ", b).strip()
        if bn == "":
            return "empty"
        m = re.fullmatch(r"return\s+([^;]+);?", bn)
        if m:
            e = m.group(1).strip()
            if re.fullmatch(r"-?\d+|0[xX][0-9A-Fa-f]+|true|false", e):
                return f"return_const:{e}"
            if e == "this":
                return "return_this"
            if re.fullmatch(r"\(const void\*\)&sub_[0-9A-Fa-f]+", e):
                return "return_own_address"
            if re.fullmatch(r"&?[A-Za-z_]\w*", e):
                return f"return_name:{e}"   # DAT_/global: check size/type for load vs address
            return f"return_other:{e[:40]}"
    return "other"

out = []
for key, e in reg.items():
    if e.get("bin") != "pc" or e.get("size", 999) > MAXSIZE:
        continue
    cat = classify(e.get("code", ""))
    if cat == "other" or cat.startswith("return_other"):
        continue
    nm = names.get(key, {}).get("name")
    if nm and "::vfunc_" not in nm:
        continue                      # already has a real name
    out.append((e["va"], e["size"], e.get("symbol"), cat, cmap.get(e["va"])))

print(Counter(c.split(":")[0] for *_, c, _r in [(o[0], o[1], o[2], o[3], o[4]) for o in out]))
for va, size, sym, cat, cm in sorted(out):
    print(f"{va} {size:>3}B {sym:55} {cat:35} {cm}")
print(f"{len(out)} candidates (names.json-real-name excluded)")
```

Caller evidence needs one more ingredient the listing cannot do: grep the
matched tree for `sub_XXXXXXXX` / `DAT_XXXXXXXX` (all caller and comparison
sites quoted above came from that index), plus the sibling-slot rows of the
same class from `class_map_pc.json` and the folded record in
`reports/folded_functions.json` before trusting any single attribution.
