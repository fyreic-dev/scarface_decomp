# Semantic member names — `core::String` (batch #2)

Research only. No code changed, nothing recorded in `reports/names.json`.
Proposals below are for a maintainer to record (per `docs/NAMES.md`, "Naming a
class's members") after checking them; a member name changes no bytes.

## Lane / class choice

At the start of this lane `work/research/` contained **no** `member-names-*.md`
from the parallel batch-#1 lane (re-checked before writing this file), so no
class had to be excluded on that account. Per instructions I did not take
batch #1's suggested hunting grounds (`pure3d::pddiBaseContext`,
`pure3d::ShadowSkin`/`ShadowSkinImpl`, `pure3d::d3dPrimStream`). I took
**`core::String`** (`reconstructed_src/pc/core/String.cpp`): it is not thin —
19 matched functions there, plus constructor/destructor matched elsewhere,
with three stand-in members (`m_Field08`, `m_Field10`, `m_Field14`) recurring
across them.

## Sources checked

- All 19 matched `core::String` functions in `reconstructed_src/pc/core/String.cpp`
  (PC), plus the matched constructor `0x006DFFC0` and destructor `0x006E0570`
  (in `reconstructed_src/Original_Binary_Order_PC_1002.cpp`, as `unk*`/`m_Field*` text).
- `portal/agent.py packet` disassembly reads (not matches) for the four
  unmatched slots named in `reports/class_map_pc.json` —
  `vfunc_05` `0x006E0020`, `vfunc_09` `0x006E0210`, `vfunc_10` `0x006E0270`,
  `vfunc_17` `0x006E02B0` — and, for cross-checks, `core::Object::~Object`
  `0x0043C190`, `core::MemoryPool::MemoryPool` `0x006DC940`, the alloc/free
  wrappers `0x006DC390`/`0x006DC430`, and the wildcard-match helper `0x006DE7A0`.
- `reports/class_map_pc.json`: 26 `core::String` entries (slots 0–24, adjusted
  slot-0 thunk at `0x006E05C0`, constructor "after `core::IString`",
  destructor `0x006E0570`, helper `0x006DE7A0`).
- **Negative results (no game-registered names exist to copy):**
  `reports/fields_pc.json` has no `String`/`IString` class (209 classes);
  `reports/script_fields_xb.json` has none either; `reports/names.json`
  `"members"` (239 entries) has no `pc:core::String` entry. So every proposal
  below is semantic, read from the code — none is a registration name.
- Cross-class matched shapes with the same base skeleton:
  `reconstructed_src/pc/core/MemoryPool.cpp` ctor excerpt (packet print of
  `0x006DC940`), `reconstructed_src/pc/core/Drive.cpp` lines 381–459 and
  `CementLibrary.cpp` lines 408–436 (SPEC-017 "three base parts": `m_Allocator`
  at absolute `+0x08` in those layouts), and the `X_0043C520` cleanup in
  `reconstructed_src/pc/engine/GlobalFunctions.cpp` lines 55607–55618.

## Layout as read from the code (sizeof `0x18`)

| Offset | What | Source |
|---|---|---|
| `+0x00` | primary vptr (`core::IString` base) | ctor `0x006DFFC0`, dtor `0x006E0570` |
| `+0x04` | secondary vptr (Object-derived base) | ctor/dtor as above; adjustor thunk `0x006E05C0` jumps back 4 |
| `+0x08` | **allocator id** (base `core::Object` member at subobject `+0x04`) | §+0x08 |
| `+0x0C` | trailing dword of the secondary base, init 1 (candidate refcount) | §+0x0C |
| `+0x10` | `char*` buffer | §+0x10 |
| `+0x14` | capacity (bits 0–30) + is-null flag (bit 31) | §+0x14 |

No function of the class (matched, or packet-read unmatched) accesses
`+0x18` or beyond. `+0x00`/`+0x04` are vptrs, not nameable members.

One already-matched revision matters throughout: `vfunc_07` (`0x006E0140`,
"Cleaned up by: RRutherrfordd") writes the object as
`int pad4; int allocator; int padc; char* data; unsigned size:31; unsigned isnull:1;`
and matched byte-for-byte. The proposals for `+0x08`, `+0x10`, `+0x14` ratify
and extend those names with evidence from the other functions.

---

## +0x08 — current stand-in `m_Field08` → **PROPOSED `m_Allocator`** (high confidence)

**Evidence**

- Constructor `0x006DFFC0`: `[this+8] = DAT_007F5A70` (the dword read from
  global `0x007F5A70`), stored between the secondary base's two vtable stores
  (`0x73607C`, then `0x736084`) — i.e. inside that base's construction.
- `core::Object::~Object` (`0x0043C190`, packet read): standalone Object keeps
  the same global at its own `+0x04` (`mov eax,[ecx+4]; mov [0x7F5A70],eax`).
  String's destructor (`0x006E0570`) does the identical restore from `+0x08`
  (`mov ecx,[esi+8]; mov [0x7F5A70],ecx`) right before storing the Object
  vtable `0x736074` at `+0x04` — so the Object subobject sits at `+0x04` and
  `+0x08` is its allocator member. `Drive.cpp`'s `DestroyObject` does the same
  restore from `ObjectPart+0x04` and names that member `m_Allocator`; its
  `Drive` layout likewise puts `m_Allocator` at absolute `+0x08`.
- Every allocation/free goes through it as first argument:
  - `vfunc_07` `0x006E0140` (matched): `sub_006DC430(allocator, data)` frees;
    `sub_006DC390(alloc, …)` allocates.
  - `vfunc_23` `0x006E00D0` (matched): `sub_006DC390(Get08(), a1)`,
    `sub_006DC430(m_Field08, m_Field10)`.
  - `vfunc_17` `0x006E02B0` (packet): alloc/free calls pass `[ebx+8]`.
  - Destructor `0x006E0570`: `sub_006DC430([esi+8], [esi+0x10])`.
- The wrappers themselves (packet reads): `0x006DC390` takes the value,
  shifts it left 4, loads an allocator object from table `0x85A240`, calls its
  slot `+0x10` (allocate); `0x006DC430` calls slot `+0x14` (free). So the value
  is an allocator **index/id**, and `DAT_007F5A70` is "the allocator in use"
  (the name matched `core::MemoryPool`/`core::Object` texts already use).

**Type/width risk:** low. 4 bytes either way; matched texts differ on spelling
(`int m_Allocator` in the MemoryPool excerpt, `void* m_Allocator` in
Drive/CementLibrary). Given the `<<4` table indexing in `0x006DC390`, `int`
reads truer, but a maintainer recording one type should pick consistently with
`core::Object`'s own member.

**Ownership risk (recording key):** semantically this is `core::Object`'s
member at Object-relative `+0x04`; String only inherits it at `+0x08`. If
recorded per class for starter code, both `pc:core::String "+0x08"` and the
Object-relative name may be wanted — maintainer's call.

## +0x0C — current stand-ins `m_pad0C` / `unk0C` → candidate `m_RefCount`, **medium — recommend holding as `m_Field0C` for now**

**Evidence for a refcount**

- Constructor `0x006DFFC0` stores `1` at `+0x0C` *between* the secondary
  base's vtable store (`[+4] = 0x736084`) and String's own vtable stores,
  while String's own members (`+0x10 = 0`, `+0x14 = 0x80000001`) are stored
  *after* them. Store placement says `+0x0C` belongs to the secondary base's
  construction, as its trailing member (base subobject spans `+0x04..+0x0F`:
  vptr, allocator, this dword) — not to String itself, whose first own member
  is at `+0x10`.
- `core::MemoryPool`'s constructor (`0x006DC940`, packet read) has the
  identical skeleton — same globals/vtables `0x73607C`, `DAT_007F5A70`,
  `0x736084`, then `[+0xC]` (there `0`), then own vtable stores — and its
  matched text names that slot `RefCount::m_Count` (the Object-derived
  `RefCount` class of the MemoryPool excerpt: `Object { m_Allocator }`,
  `RefCount : Object { m_Count }`). The `X_0043C520` cleanup
  (GlobalFunctions.cpp:55614–55618) models the same shape with the same
  init `m_0c = 1` for a doubly-based class.

**Why only medium (counter-evidence / risk)**

- The parallel MemoryPool constructor inits the same slot to `0`, String to
  `1`. If both used one identical base constructor the init should match; the
  difference is unexplained (different base class, or a derived-side set).
- No function examined *uses* `+0x0C`: none of the 19 matched functions, nor
  ctor/dtor/slots 5, 9, 10, 17 packet reads, increments, decrements or reads
  it. Naming it from its init value/stor
...[truncated 6158 chars]