# Unnamed TorqueScript command handlers — name recovery survey, batch #2

Research lane: script command / handler names (HELP_WANTED §1.3). Proposals only —
nothing here edits `reports/script_bindings.json` (generated) or `reports/names.json`.
All evidence is from this repo's own reports, matched C++ in `reconstructed_src/`,
and registration strings in the owner's own `binaries/Scarface.exe`.

Batch #1 (`script-names.md`) is fully excluded: its 17 PC proposals
(`GameGroup::Recurse` … `TeleportHUD::InTransition`) and the 7 shared stub handlers
(PC `0x005E1BB0`, `0x00652590`, `0x004918C0`, `0x005A4810`, `0x006936B0`, `0x00652580`,
`0x004B4250`, and every command on them) do not reappear below. Where a batch #1
handler is an address neighbour it is cited as a neighbour only.

## Survey (how this batch was found)

Batch #1 reached the unnamed PC handlers through the Xbox→PC pairing files. This
batch instead scans the PC side directly: every 6-argument script registration
call in `reconstructed_src/pc/engine/GlobalFunctions.cpp` (853 calls; registrar
method by return type — `sub_00491760` void ×516, `sub_004916C0` int ×136,
`sub_004917B0` bool ×120, `sub_00491670` string ×68, `sub_00491710` float ×13).
Resolving each call's two `DAT_…` string pointers in `binaries/Scarface.exe`
gives (class, name, handler VA, fewest, most) for all 853 — 819 match an Xbox
binding in `reports/script_bindings.json` by class+name+arity, 34 are the known
PC-only commands (`docs/SCRIPTS.md`, "Script commands only the PC game has").

Cross-checking those 853 against `reports/names.json` (`pc:<VA>`):

| Slice | Count |
|---|---|
| PC handlers (distinct VAs) | 821 for 853 registrations |
| No `names.json` entry at all | 25 VAs / 48 commands = batch #1's 17 + 6 unnamed stubs (its 7th stub, `0x004918C0`, is named `TypeInstanceLocation_getData`) **+ 2 new** (below) |
| Named, but not as `Script::…` | 4 registrations: batch #1 stub B3 ×3 + **1 new** (`VehicleObject::HasHealth`) |
| One handler registered under 2–3 commands | 9 VAs / 41 commands: 3 are batch #1 stubs, **6 are new here (13 commands)** — the handler's one recorded name covers the first alias only |

The 2 new unnamed and the 1 misnamed handler escaped batch #1 for a concrete
reason each: `TODObject::IsRaining`'s Xbox handler pairs (loose shape, 16 B) to
an unrelated named lookalike at PC `0x005D3930` (`Script::CanLegendBeUnshown`),
masking the real unnamed handler; `call` has no pairing twin and no Xbox binding
(PC-only); `VehicleObject::HasHealth`'s PC twin *was* paired and named — just
not under a `Script::` name. That accounts for the whole remaining pool: apart
from batch #1's stubs, this scan leaves no unnamed PC script handler.

### Script call sites: still not available in this checkout

`binaries/scripts_and_data/` and any decompiled `.cs` output are absent here
(checked; no `cement.rcf` source present), so as in batch #1 no call-site lines
are quoted. Identity below rests on the PC binary's own registration strings,
which are definitive; usage confirmation (args/result at call sites) remains
`python portal/tools/script_search.py <Name> --version pc` once scripts exist.

`reports/class_map_pc.json` has no row for any handler below (they are free
script functions, not class methods/vtable slots — checked for all 9 VAs and
their callees); class context comes from the registrar strings and the
reconstructed class declarations instead.

---

## Part A — 3 high-confidence proposals

Form follows the neighbouring already-named handlers (`Script::TODObject_IsUpdating`,
`Script::eval`, `Script::VehicleObject_IsPlayerControlled`):
add under `pc:<VA>` in `names.json` (A3 is a rename — see its note).

### A1. `TODObject::IsRaining` → `Script::TODObject_IsRaining`
- Current: PC `sub_005EC280` (16 B, no `names.json` entry). Xbox handler
  `0x001D3450`, named `Script::TODObject_IsRaining`; bool, 0 script args.
- Evidence: PC registrar (`GlobalFunctions.cpp:607709`, bool registrar
  `sub_004917B0`) resolves class `TODObject`, name `IsRaining`, arity (2, 2) —
  equal to the Xbox binding (2, 2), and in the same registration order on both
  builds (…`SetTime`, `IsRaining`, `IsUpdating`…). Body is a 16 B null-check
  then a call to `sub_005EC910` on the object, false when there is none.
  Neighbour `0x005EC290` (next registrar, `:607740`) is already named
  `Script::TODObject_IsUpdating` and differs only in calling `sub_005EC920`.
- Caution (deciding clue): the reconstructed header at `0x005EC280`
  (`GlobalFunctions.cpp:401493`) mislabels this body `TODObject_IsUpdating`
  and cites the Xbox `IsUpdating` source — a ported-twin copy error, duplicating
  `0x005EC290`'s text. The two bodies are the same shape; only the registrar
  strings (and the distinct callees `…910`/`…920`) assign which is which, and
  they are unambiguous. Record the `Script::` name from the registrar and fix
  that header/`--match` when recording.
- Confidence: **high**.

### A2. `call` → `Script::call`
- Current: PC `sub_00492E80` (25 B, no `names.json` entry, no Xbox binding —
  PC-only, one of the 34 in `docs/SCRIPTS.md`).
- Evidence: PC registrar (`:582950`, string registrar `sub_00491670`) resolves
  global name `call`, arity (2, 0) — `most = 0` is unique in the scan (variadic).
  Body forwards `(argc − 1, argv + 1 slot)` to `sub_00491B50`, whose matched
  header says it interns the first name, looks up its handler in the current
  context and returns its result: a generic call-by-name dispatcher, exactly
  what `call` should be. It sits in the lowercase TorqueScript-builtin block
  (`0x00492C70`–`0x00493390`: `Script::isFunction`, `Script::getFieldCount`,
  `Script::getRecordCount`, `Script::eval` …), and the very next registrar
  (`:582980`) is `Script::eval` at `0x00492EA0`.
- Confidence: **high** (registrar string + dispatcher body + neighbour form).

### A3. `VehicleObject::HasHealth` → `Script::VehicleObject_HasHealth` (rename)
- Current: PC `0x006358D0` (35 B) is named `InnerQueryOrFalse` — a behavioural
  description, the only PC script handler not carrying a `Script::` name
  (batch #1's B3 stub aside). Xbox handler `0x002166C0` *is* named
  `Script::VehicleObject_HasHealth`; bool, 0 script args.
- Evidence: PC registrar (`:616306`, bool registrar) resolves class
  `VehicleObject`, name `HasHealth`, arity (2, 2) = Xbox binding. Body:
  null-checks the object returned by the owner's getter (`sub_00636650()`),
  forwards to that object's bool query (`sub_00636FC0()`), false when null —
  i.e. "the VehicleObject's inner object reports it has health". Its immediate
  neighbours are the same shape with `Script::` names:
  `0x006358B0` (batch #1 A8, `ResetHealth`, excluded) and `0x00635900`
  (`Script::VehicleObject_IsPlayerControlled`, whose header notes the same
  machine code as `0x006358D0`). No other C++ caller of `0x006358D0` exists in
  `reconstructed_src/pc/` (definition + registrar only), so nothing competes
  with the script identity.
- Confidence: **high** for identity. This is a *rename*, not an addition: the
  deciding clue is a maintainer choice between the founder's behavioural name
  and the uniform `Script::VehicleObject_HasHealth` (cf. batch #1 B3, where the
  non-script use kept the name). If renamed, keep the InnerQueryOrFalse reason
  in the `why` text.

---

## Part B — 6 shared handlers (13 commands): alias identity certain, no new name proposed

Each handler below is registered under 2–3 commands in both builds (same Xbox
handler VA, same PC handler VA), and `names.json` already records the first
alias as its name with an "Also registered as …" why-text. One address carries
only one name, so the extra commands *cannot* each get a `Script::…` proposal;
identity of every alias is nevertheless certain from the registrar strings.
Deciding clue for all six: the maintainer alias policy already applied in those
why-texts — keep the first-registered alias as the handler name. (Unlike
batch #1's stubs, these addresses have no non-script use: in
`reconstructed_src/pc/` each is referenced only by its definition and its
registrar calls.)

| # | PC handler | Recorded name | Alias commands (PC registrar arity) | Body |
|---|---|---|---|---|
| B1 | `0x0041F860` (132 B) | `Script::CastWorldLOS` | `CastWorldLOS` (2 script args) + `CastLOS` — string registrar, (3, 3), lines 571996/572026 | Parses two text vectors, casts a world LOS query, outputs the hit point or a zero vector |
| B2 | `0x00446E90` (48 B) | `Script::GameObject_SetPosition` | `GameObject::SetPosition` + `PositionObject::SetPosition` — void, (3, 3), lines 576494/576951 | Text→vector handed to the object's virtual slot 29 (polymorphic: one handler serves both classes) |
| B3 | `0x005BFAF0` (37 B) | `Script::StreetWeaponHUD_Input` | `StreetWeaponHUD::Input` + `SatPhoneWeaponHUD::Input` + `LockerWeaponHUD::Input` — void, (3, 3), lines 599653/599713/599773 | `atoi` on the text argument → object's virtual slot 63. Next function in the file is `ConcreteClassRep<GenericWeaponHUD>` (`0x005BFB20`): the three HUDs share that base |
| B4 | `0x005DE230` (9 B) | `Script::LoadPackage_ReloadPackage` | `LoadPackage::ReloadPackage` + `LoadPackage::Load` — void, (2, 2), lines 604728/604790 | Forwards the object to `sub_005DCA20()`. Typed Xbox forwards also give both names the same handler→function jump. **Distinct** from batch #1's B2 *global* `ReloadPackage` stub (`0x00652590`, excluded) |
| B5 | `0x005E63C0` (12 B) | `Script::PauseMenuPage_RefreshMenu` | `PauseMenuPage::RefreshMenu` + `StatePropObject::DestroyPropObject` — void, (2, 2), lines 606068/610534 | Tail-calls virtual slot 66 on the object. Typed Xbox forwards: slot 66 of two unrelated vtables — the most unrelated pair here; the recorded name is the first alias only and describes just one use |
| B6 | `0x006094E0` (27 B) | `Script::StatePropObject_SetPriorityScale` | `StatePropObject::SetPriorityScale` + `WeaponStateProp::SetPriorityScale` — void, (3, 3), lines 610844/611359 | Stores `atof`-converted third argument at `+0xE0` of the object (shared layout/offset in both classes) |

Xbox side is identical in shape: each pair/triple shares one Xbox handler
(`0x00011340`, `0x0002D330`, `0x001BCAB0`, `0x001C7170`, `0x001CE090`,
`0x001EEA90` respectively), already named there under the same first alias.
No script evidence can split these — the registrar strings are the whole
story, and they say "one handler, several names" on both builds.

---

## Part C — checked during the survey, not candidates

- `SaveGameController::EnforceReleaseAssert`: the only Xbox binding with no PC
  registrar call in `reconstructed_src/`, but its PC handler `0x00487C50` is
  already named `Script::SaveGameController_EnforceReleaseAssert` (startup
  `0x0071D1F0`, per `names.json`); the PC registrar function itself is simply
  not among the matched functions in `GlobalFunctions.cpp`. Not unnamed.
- `GameSimObject::SetInvincible` (PC handler `0x004469A0`, already named
  `Script::GameSimObject_SetInvincible` on both builds): the scan's single
  arity mismatch (PC 3–4 vs Xbox 3–3), already documented in `docs/SCRIPTS.md`.
  A binding difference, not a naming gap.
- Batch #1's 7 stubs and their 32 commands reappear in the scan exactly as
  counted there (25 unnamed VAs = its 17 + 6 stubs + A1 + A2 above) — confirming
  the exclusion and that the unnamed pool is now exhausted.

---

## Summary

- Surveyed comprehensively: all 853 PC script registrations (819 Xbox-matched +
  34 PC-only) against `reports/script_bindings.json` and `reports/names.json`.
- Batch #2 entries: **16 commands on 9 PC handler addresses** — 3 in Part A,
  13 alias commands on 6 shared handlers in Part B (batch #1's 17 proposals +
  7 stubs / 32 stub commands excluded throughout).
- **High-confidence proposals: 3** — `Script::TODObject_IsRaining`
  (`pc:0x005EC280`, new; registrar definitive, reconstructed header mislabelled),
  `Script::call` (`pc:0x00492E80`, new; PC-only generic dispatcher in the
  lowercase builtin block), `Script::VehicleObject_HasHealth` (`pc:0x006358D0`,
  rename of `InnerQueryOrFalse`; same-shape neighbours are all `Script::VehicleObject_*`).
- No new name is proposable for the 13 Part B alias commands (one name per
  address; existing first-alias names stand, deciding clue = alias policy
  already recorded in their `names.json` why-texts).
- Not done (by scope): no generated file edited; no script call-site lines
  quoted (extracted scripts absent in this checkout — see caveat above);
  recording any of these names is a maintainer step.
