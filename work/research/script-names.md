# Unnamed TorqueScript command handlers — name recovery survey

Research lane: script command / handler names (HELP_WANTED §1.3). Proposals only —
nothing here edits `reports/script_bindings.json` (generated) or `reports/names.json`.
All evidence is from this repo's own reports, matched C++ in `reconstructed_src/`,
and registration strings in the owner's own `binaries/Scarface.exe`.

## Survey (what "unnamed" actually means here)

`reports/script_bindings.json` (Xbox, 820 commands; prototype, 747):

| Slice | Xbox | Prototype |
|---|---|---|
| Command name is a bare hash (`stx…`/`ste…`/`sub_…`) | **0** — all 820 recovered from startup registration strings | **0** of 747 |
| Handler has a `reports/names.json` entry | 788 commands | 712 commands |
| Handler still address-named (`sub_…` / `vfunc_…` stand-in) | **32 commands → 7 distinct handlers** | 35 commands → 7 distinct handlers (same 7 stubs; + `Renderer_RoomHide/Replace/Show`) |

So on Xbox the script *names* are fully recovered; the gap is handler *function*
names in `names.json`. Cross-checking each Xbox handler against its PC twin
(`reports/pairing_xb_pc.json` ∪ `pairing_xb_pc_study.json`):

- 771 commands: PC twin already named in `names.json` (`pc:…`).
- 36 commands → 13 PC addresses unnamed (8 study-pairing-only `sub_` handlers + the PC twins of 5 stub handlers).
- 13 commands had no pairing twin at all.

For those 13, and to confirm the 8, I used the same method `script_commands.py`
used for Xbox, applied to PC: the matched PC registration call in
`reconstructed_src/pc/engine/GlobalFunctions.cpp` passes a name-string `DAT_…`
pointer; resolving that VA in `binaries/Scarface.exe` gives the exact registered
name (and class string for method commands). Every PC registration's
`(fewest, most)` pair also matches the Xbox binding. This resolved a PC handler
for all 13 unpaired commands. Total unnamed PC handlers found: **23 addresses
(49 commands)** — 17 unique `sub_` handlers with proposals below, and 7 shared
stubs (Part B).

### Script call sites: not available in this checkout

`binaries/scripts_and_data/` (and any decompiled `.cs` output) is absent here —
no `cement.rcf` source is present, so no script call-site lines could be quoted.
That does not block Part A: identity there rests on the PC binary's own
registration strings, which are definitive. Independent usage confirmation, once
scripts are extracted (`docs/SCRIPTS.md` step 1), is
`python portal/tools/script_search.py <Name> --version pc` — args/result use
should match the arity/return already recorded per entry below.

---

## Part A — 17 high-confidence PC name proposals

Proposal shape follows the existing convention of the adjacent, already-named
handlers (e.g. `Script::NME_SetWeaponPickerWeights` at PC 0x00528230,
`Script::UnloadAZoneInCode` at PC 0x0047BA60, `Script::TapePlayer_SetCanPlayLocked`
at PC 0x005F0720): add the `Script::…` name to `names.json` under `pc:<VA>`.
Confidence is **high** for all 17: the PC binary itself registers that handler
under that exact name with the Xbox binding's arity.

### A1. `GameGroup::Recurse` → `Script::GameGroup_Recurse`
- Current: PC `sub_00445E20` (1108 B, no `names.json` entry, no class-map row).
- Xbox: handler `0x0002CE80`, named `Script::GameGroup_Recurse`; binding void, 1–8 script args (fewest 3, most 10 incl. name/this).
- Evidence: study pairing by text (xb 1092 B ↔ pc 1108 B). PC registrar
  (`GlobalFunctions.cpp:576434`) resolves class string `GameGroup`, name string
  `Recurse`, arity (3, 10). Body copies up to 10 text args, sends them to the
  object, then to each child with `"Recurse"` prepended — the literal is in the matched C++.
- Confirm by: none needed for identity; script call sites should pass command arg lists.

### A2. `NME_SetAIDef` → `Script::NME_SetAIDef`
- Current: PC `sub_00528200` (42 B). Xbox handler `0x0011CF20`, named `Script::NME_SetAIDef`; void, 3 args.
- Evidence: study pairing by order (41 B). PC registrar (`:591640`) name string
  `NME_SetAIDef`, arity (4, 4). Body: `atoi` on first text arg, forwards it with
  two strings to the manager object at `DAT_00823A20`. Immediate neighbours at
  0x00528230/0x00528250 are already named `Script::NME_SetWeaponPickerWeights` /
  `Script::PickElementFromWeightedStringList`.
- Note: the PC match header cites Xbox twin `0x0011D480` (the real function the
  handler forwards to); the script handler on both builds is the 42 B wrapper.

### A3. `UnloadDZoneInCode` → `Script::UnloadDZoneInCode`
- Current: PC `sub_0047BA50` (5 B thunk). Xbox handler `0x00060860`, named `Script::UnloadDZoneInCode`; void, 1 arg.
- Evidence: study pairing by order (5 B). PC registrar (`:580315`) name string
  `UnloadDZoneInCode`, arity (2, 2). Body is a 5-byte call to `sub_0047F860`,
  distinct from the next handler (`Script::UnloadAZoneInCode`, PC 0x0047BA60 →
  `sub_0047F880`) — the AZone/DZone pair is disambiguated by both registrar
  string and target.

### A4. `StatePropObject::CarriedObjectIsSafeToDrop` → `Script::StatePropObject_CarriedObjectIsSafeToDrop`
- Current: PC `sub_006089C0` (9 B). Xbox handler `0x001EE310` (named), typed forward (`script_typed_bindings.json`) handler → `0x001EEEC0` (jmp); bool, 0 script args.
- Evidence: PC registrar (`:610689`, bool registrar) resolves class `StatePropObject`,
  name `CarriedObjectIsSafeToDrop`, arity (2, 2). Body: `mov ecx,[esp+4]; jmp` to
  PC `0x00609960`, which `names.json` already names `StatePropObject::CarriedObjectIsSafeToDrop`
  with a why-text citing this handler. Its callee returns a global-flag test (`== 0`).

### A5. `TapePlayer::Play` → `Script::TapePlayer_Play` · A6. `TapePlayer::Pause` → `Script::TapePlayer_Pause`
- Current: PC `sub_005F0700` / `sub_005F0710` (9 B each). Xbox handlers `0x001D7550` / `0x001D7560` (named), typed forwards → `0x001D8160` / `0x001D81B0`; void, 0 script args.
- Evidence: PC registrars (`:608746`, `:608777`) resolve class `TapePlayer`, names
  `Play` / `Pause`, arity (2, 2). Each body tail-jumps to a PC function already
  named in `names.json` (`TapePlayer::Play` @0x005F16F0, `TapePlayer::Pause`
  @0x005F1740) by the same "handler only passes the call on" rule. Neighbour
  0x005F0720 is already `Script::TapePlayer_SetCanPlayLocked`.

### A7. `VehicleObject::OnZeroHealthScript` → `Script::VehicleObject_OnZeroHealthScript`
### A8. `VehicleObject::ResetHealth` → `Script::VehicleObject_ResetHealth`
- Current: PC `sub_00635500` / `sub_006358B0` (21 B each, near-identical shape).
  Xbox handlers `0x00216140` / `0x002166A0` (named); void, 0 script args.
- Evidence: PC registrars (`:615748`, `:616275`) resolve class `VehicleObject`,
  names `OnZeroHealthScript` / `ResetHealth`, arity (2, 2). Bodies differ only in
  the final callee (`sub_00639120` vs `sub_00638FF0`); the registrar strings —
  not the code shape — are what assigns which is which. Neighbour 0x00635520 is
  already `Script::VehicleObject_SetZoneDamageScaler`.
- Confirm by: script call sites (health-zero callback vs explicit reset) if ever needed.

### A9. `BindTriggeredSlots` → `Script::BindTriggeredSlots`
- Current: PC `sub_004B4260` (5 B, no pairing twin found). Xbox handler `0x0008FBE0` (named); void, 0 args.
- Evidence: PC registrar (`:584787`) name string `BindTriggeredSlots`, arity (1, 1); body calls `sub_004B60E0()`. Sits in the same PC registrar block as `CancelAllStreaming`/`GetNumSubzones` (A10/A11).

### A10. `GetNumSubzones` → `Script::GetNumSubzones`
- Current: PC `sub_004B42B0` (5 B). Xbox handler `0x0008FC30` (named); int, 0 args.
- Evidence: PC registrar (`:584997`, int registrar) name string `GetNumSubzones`,
  arity (1, 1); body calls `sub_004B4CB0()` and returns its value through the caller convention.

### A11. `ForceWorldReload` → `Script::ForceWorldReload`
- Current: PC `sub_004F5AD0` (11 B). Xbox handler `0x00231190` (named); void, 0 args.
- Evidence: PC registrar (`:588587`) name string `ForceWorldReload`, arity (1, 1);
  body forwards to `sub_004F69C0()` on the object at `DAT_008234F4`.

### A12. `SetNewObjectParentGroup` → `Script::SetNewObjectParentGroup`
- Current: PC `sub_00492F80` (50 B — the largest of the nine unpaired). Xbox handler `0x00070E40` (named); void, 1 arg.
- Evidence: PC registrar (`:581810`) name string `SetNewObjectParentGroup`, arity
  (2, 2). Body resolves a linked object (`sub_00444540` = FindObject shape),
  runtime-type-checks it, and forwards — consistent with setting a parent group.

### A13. `SubtitleManager_GetIsSubtitleEnabled` → `Script::SubtitleManager_GetIsSubtitleEnabled`
- Current: PC `sub_004BBDA0` (5 B). Xbox handler `0x000CA790` (named); bool, 0 args.
- Evidence: PC registrar (`:585472`, bool registrar) name string
  `SubtitleManager_GetIsSubtitleEnabled`, arity (1, 1); body calls `sub_004BC180()`.

### A14. `TraceFireInitialize` → `Script::TraceFireInitialize` · A15. `TraceFireTerminate` → `Script::TraceFireTerminate`
- Current: PC `sub_005EC450` / `sub_005EC460` (5 B each). Xbox handlers `0x001D35A0` / `0x001D35B0` (named); void, 0 args.
- Evidence: PC registrars (`:607921`, `:607951`) name strings
  `TraceFireInitialize` / `TraceFireTerminate`, arity (1, 1); bodies call
  `sub_005ED200()` / `sub_005ED340()` respectively.

### A16. `TSM_Cleanup` → `Script::TSM_Cleanup`
- Current: PC `sub_00528410` (11 B). Xbox handler `0x0011D130` (named); void, 0 args.
- Evidence: PC registrar (`:591880`) name string `TSM_Cleanup`, arity (1, 1);
  body forwards to `sub_00528960()` on `DAT_00824978`. Adjacent block to A2
  (PC 0x00528200 region), same naming family.

### A17. `TeleportHUD::InTransition` → `Script::TeleportHUD_InTransition`
- Current: PC `sub_005C0C80` (9 B). Xbox handler `0x001BF8D0` (named); bool, 1 arg (the object).
- Evidence: PC registrar (`:601067`, bool registrar) resolves class string
  `TeleportHUD` (`DAT_007D5320`), name `InTransition`, arity (2, 2); body
  tail-jumps to `sub_005C1EE0()` on the object.

---

## Part B — 7 shared stub handlers (32 Xbox commands): behavior certain, semantic name not proposed

Each address below is a folded constant/empty stub serving many unrelated
callers (vtable slots, console callbacks, script commands). Its Xbox and PC
forms are now both located (PC twins found via the same registrar-string method;
two were missing from pairing entirely). Behavior identification is high
confidence; a *semantic* `names.json` name is **insufficient evidence** — one
address can carry only one name (`reports/address_identities.json` states this
constraint explicitly), and picking e.g. `Script::AssertMsg` for the `ret`
address would misname every other use. Deciding clue for all seven: a maintainer
decision on which single use (if any) names the address — cf. PC `0x004918C0`,
already named `TypeInstanceLocation_getData` from its console-type use, and PC
`0x0046D130` (`pure3d::Entity::Clone`, 3 B). Until then the `vfunc_XX` stand-ins
in the verified registry are the honest names (AGENTS.md rule 7).

| # | Xbox handler (size) | PC handler | Matched behavior | Script commands on it (binding arity) |
|---|---|---|---|---|
| B1 | `0x002A9290` (1 B) | `0x005E1BB0` | Empty function (`ret`). `CollisionBehaviourTypeGroup::vfunc_10`; PC class-map: `core::IMemoryAllocator` slot 11, "shared code". PC registrar e.g. `AssertMsg` (`:581390`, 3–63) | 22: `AssertMsg`, `DebugMsg`, `Echo`, `WarningMsg`, `SlowEcho`, `setEchoFileLoads`, `PrintFreeMemory`, `ShowLoadingList`, `CharacterObject::OnAlertStatusChanged`, and 13 `Overlay*` commands (`OverlayActivateItem`, `OverlayDeactivateAll/Item`, `OverlayNextItem`, `OverlayNextParentedItem`, `OverlayPrevItem`, `OverlayPrevParentedItem`, `OverlaySetCurrentItem`, `OverlaySetItemPersistent`, `OverlaySetParentItem`, `OverlaySetTitle`, `OverlayToggleCurrentItem`, `OverlayToggleMenu`) — all void, args ignored |
| B2 | `0x00022720` (3 B) | `0x00652590` | Always returns 0/false. `Collidable::vfunc_04`; PC class-map: `ScriptObject` slot 18, "shared code". PC registrars: `OverlayIsItemActivated` (`:577973`, bool), `ReloadPackage` (`:584907`, bool) | 3: `OverlayIsItemActivated` (bool, 0–1 args), `OverlayIsMenuEnabled` (bool, 0), `ReloadPackage` (bool, 1) — note a distinct class-scoped `ReloadPackage` also exists on PC (different handler `0x005DE230`); the global command above is the stub |
| B3 | `0x0029A2E0` (6 B) | `0x004918C0` | Returns pointer to a fixed global char buffer (`DAT_0039D520` xb / `DAT_0072FC64` pc) — same string for every caller. `pure3d::d3dShader::vfunc_23/24`; PC class-map: `pure3d::d3dShader` slot 24. PC registrars (string registrar): `OverlayGetItemParent` (`:577853`), `OverlayGetFirstItemName` (`:578183`), `OverlayGetNextItemName` (`:578213`) | 3: `OverlayGetFirstItemName`, `OverlayGetItemParent`, `OverlayGetNextItemName` — all string, always the same returned buffer |
| B4 | `0x0006F990` (3 B) | `0x005A4810` | Always returns true. `core::IMemoryAllocator::vfunc_13`; PC class-map: `Animation360Action` slot 5, "shared code". PC registrar `ExportObject` (`:581420`, bool, 3–5) | 1: `ExportObject` (bool, 2–4 args) — the only script command, but the address is also the allocator's yes/no default |
| B5 | `0x0027A200` (6 B) | `0x006936B0` | Always returns 4. `FourWheelerPhysicsTemplate::vfunc_00` ("always returns 4"); PC class-map: `ConcreteWheeledVehiclePhysicsTemplate<4>` slot 0, "shared code". PC registrar `GetMaxNumOptions` (`:603374`, int, 1–1) | 1: `GetMaxNumOptions` (int, 0 args) — sole script command; a name like `ReturnFour` would only restate the constant (rule 7), and the physics use wants its own meaning |
| B6 | `0x001284A0` (3 B) | `0x00652580` | Always returns 0. `CollisionBehaviourTypeGroup::vfunc_27`; PC class-map: `FightAction` slot 14, "shared code". PC registrar `OverlayCreateItem` (`:578063`, int, 2–2) | 1: `OverlayCreateItem` (int, 1 arg) |
| B7 | `0x0008FBD0` (5 B) | `0x004B4250` | Tail-call to the 1-byte empty function (effectively no-op). `pure3d::d3dLayeredShader::vfunc_13` (xb) / `pure3d::d3dSimpleCBVLitShader::vfunc_13` (pc); PC class-map: `d3dSimpleCBVLitShader` slot 13, "shared code". PC registrar `CancelAllStreaming` (`:584757`, 1–1) | 1: `CancelAllStreaming` (void, 0 args). Neighbours `BindTriggeredSlots`/`GetNumSubzones` (A9/A10) are *not* this stub — their PC handlers call real functions |

Prototype note: the same seven stubs account for all 35 unnamed prototype
handlers (proto `0x001B7A10` = B1, plus `Renderer_RoomHide/Replace/Show` void
2–29 args on B1). No separate proposals arise there.

What would settle a name for B1–B7: nothing in the scripts can — script usage
only ever feeds the already-known command name. It is a `names.json` policy
choice (name the address from one use, as at PC 0x004918C0, or leave the
`vfunc_XX` stand-in), to be recorded with its reason when `Names` (§1.3) work
picks it up. If a generic behavioral label is ever wanted, B1 is `EmptyStub`,
B2/B6 are return-zero, B4 return-true, B5 return-four, B3 return-shared-empty-string,
B7 no-op thunk — but per AGENTS.md rule 7 those are descriptions, not names,
and are **not** proposed for `names.json`.

---

## Summary

- Surveyed: all 820 Xbox script commands (747 prototype cross-checked). Bare-hash command names: **0**.
- Unnamed handlers: 32 Xbox commands → 7 folded stub addresses (Part B); PC side 49 commands → 23 unnamed addresses.
- **High-confidence name proposals: 17** (Part A) — each is a PC `names.json`
  addition of the form `Script::<Class>_<Name>` / `Script::<Name>` at the
  listed PC VA, proven by the PC binary's own registration string + arity +
  matched body, following the naming already used by the neighbouring named
  handlers.
- Insufficient evidence for a semantic name: the 32 stub commands (Part B),
  with the deciding clue named per handler.
- Not done (by scope): no generated file edited; no script call-site lines
  quoted (extracted scripts absent in this checkout — see caveat above);
  recording any of these names is a maintainer step.
