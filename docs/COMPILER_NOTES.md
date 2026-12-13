# Compiler notes: what C++ gives which bytes

For anyone matching functions (by hand or with an AI). The Xbox game was built with Visual C++ 2003
(cl 13.10.3052), flags `/O2 /Ot /Oy /G6 /Gd /GR /Zp4` for most units. Two spellings of the same idea
often compile to different instructions, and only one is what the game has. This page lists the cases
found so far, so nobody has to find them twice.

Every line here was **measured**: the compiler was run on a small test file and the listing read. None
of it is a guess, and none of it comes from leaked source ([CLEAN_ROOM.md](CLEAN_ROOM.md)).

Before you start: [CONTRIBUTING.md](CONTRIBUTING.md). Open puzzles: [HELP_WANTED.md](HELP_WANTED.md) and
[the parked list](../reports/parked/PARKED.md).

## The method that works

1. Read the function's instructions (the portal shows them).
2. If you are unsure how to write a line, **test it first**: put two or three spellings in a scratch
   file with made-up names, compile it yourself with the same flags and `/FAs`, and read the listing.
   Keep scratch files out of the repository, and put no addresses from the game in them.
3. Only then build in the portal, with the spelling whose listing equals the game's.
4. Two portal builds without a match: write a one-line note in the parked list and move on.

Families repeat. Script commands, script bindings, class registrations and entity types are each one
text stamped out many times: get one right, then copy it and change the addresses.

## Calls and returns

| The game has | The source is |
| :--- | :--- |
| `push ..; call f; add esp,N` or `pop ecx; ret` where a `jmp f` would do, and `f` takes stack arguments | The function has **more parameters than it uses**. A cdecl call is turned into a jump only when caller and callee take the same number of argument bytes. A script command `(object, argc, argv)` that passes on only `object` calls and returns. |
| `jmp f` from a function with unused parameters | `f` takes **no** stack arguments: then it is always a jump. |
| `mov eax,[esp+0Ch]; mov eax,[eax+4]; push eax` (the argument register reused for the load) | The value goes through an **inline wrapper**: `inline int TextToInt(const char* s) { return atoi_at_that_address(s); }` then `TextToInt(argv[1])`. A direct call gives `mov ecx,[eax+4]; push ecx`. |
| `call conv; mov ecx,esi; push eax; call method` (object loaded **before** the push) | The method's parameter is a **1- or 2-byte type** (`bool`, `char`, `short`). With `int` the push comes first. |
| `mov [esp+N],al; mov eax,[esp+N]; push eax` or `fstp [esp+N]; mov eax,[esp+N]; push eax` | A `bool` or `float` kept in a **named local** before the call: `bool value = conv(text); object->Set(value);` |
| `fstp [esp]` straight into the pushed slot, then the call | The float is passed directly: `f((float)atof_there(argv[1]))`. |
| `call atof; fmul dword ptr [c]` | The converter is declared returning **float** and multiplied by a float literal. Declared `double` it becomes `fmul qword ptr`. |
| `push ecx; mov eax,esp; push a; push eax; call make; add esp,8; mov ecx,esi; call use` | `use(make(a))` where the value's class has a **declared copy constructor** (it is built straight in the argument slot). |
| `sub esp,0Ch; .. lea edx,[esp+4]; push edx; call f; fld [esp+8]` | A plain local filled through a pointer: `Vector v; f(&v, text); return v.x;` |
| `xor ecx,ecx; push ecx; mov eax,OFFSET fn; push eax` | A pointer to a member function of a class with **two base classes**, passed by value (two words). |
| a member loaded into ECX ahead of a byte member in EDX, before the pushes (`mov ecx,[esi+0Ch]; xor edx,edx; mov dl,[esi+24h]`) | That member is read through an **inline getter** (`GetOwner()`), and a call result used as another argument sits in a named local. Read directly, the registers swap. |
| `mov edi,[global]` **before** the virtual call that computes the argument, then `mov ecx,edi` | The global pointer is taken into a **local first**: `Manager* m = g_manager; m->Tell(0, IsOn() ? 1 : -1);` |
| `call find` and then, with no clean-up between, `push 0; push OFFSET target; push OFFSET source; push 0; push eax; call ___RTDynamicCast; add esp,1Ch` | The found object is a **named local** before the cast: `ScriptObject* o = Find(name, 0); T* t = dynamic_cast<T*>(o);`. Written in one expression, the cast's constants are pushed before the look-up. Name the cast result too when the game computes the receiving member's address after the cast. |
| `test esi,esi; je L; lea eax,[esi+64h]; jmp M; L: xor eax,eax; M:` once, and a bare `lea edx,[esi+64h]` later | `this` passed as its **second base class**. The compiler checks for null only until `this` has been read through once; write plain `this` both times. |
| `lea edx,[esp+4]; push edx; call conv` and later `lea edx,[esp]; push edx` (no copy of three floats) | The vector type has a **declared copy constructor**, so `Vector v = TextToVector(text);` is built in place and `f(TextToVector(text))` passes the returned address. |
| `cmp argc,3; jle E; ..pushes..; jmp T; E: push 0; ..pushes..; T: call` (two argument set-ups running into one call) | An `if / else` with **two whole calls** that differ in one argument: `if (argc > 3) db->Post(a, b, atoi(argv[3])); else db->Post(a, b, 0);`. A `?:` inside one call computes the value first (`xor eax,eax` .. `push eax`). |
| `mov eax,[g]; test eax,eax; jne L; push size; call alloc; ..; call ctor; mov [g],eax` in front of the real work, the tail of the function repeated after `xor eax,eax; mov [g],eax` | The object is **made on first use** by an inline getter: `inline T* Get() { if (!g) { void* m = alloc(size); g = m ? ((T*)m)->Init() : 0; } return g; }` then `Get()->Work(n);`. A value converted **before** the test (`call atoi; mov esi,eax; mov eax,[g]`) is a named local declared ahead of the call. |
| `call alloc; test eax,eax; je Z; mov [eax],edi; mov ecx,eax; jmp N; Z: xor ecx,ecx; N: mov eax,[esi+28h]; cmp eax,[esi+2Ch]; jae E; test eax,eax; lea edx,[eax+4]; mov [esi+28h],edx; je E; mov [eax],ecx` | An item built with placement `new` and appended by an inline member: `T* item = memory ? new (memory) T(value) : 0; list->Add(item);` with `void Add(T* const& x) { if (m_next < m_end) new (m_next++) (T*)(x); }` and `inline void* operator new(unsigned int, void* p) { return p; }`. |

## Values and tests

| The game has | The source is |
| :--- | :--- |
| `test al,al; setne al` after a call | The callee returns `bool`; the caller says `if (f()) return true; return false;` |
| `cmp ..; setb al` / `seta al` | `if (a < b) return true; return false;` (`return a < b;` gives `xor eax,eax; cmp; sbb; neg`) |
| `test byte ptr [ecx+N],mask; jne L; xor eax,eax; ret; L: mov eax,1; ret` | Two neighbouring one-bit bitfields: `if (m_FlagA \|\| m_FlagB) return 1; return 0;` |
| `mov al,[ecx+N]; not al; and al,1` | `if (m_Flag0) return false; return true;` on a one-bit bitfield |
| `mov al,[ecx+N]; and al,1` | `return m_Flag0;` (a one-bit bitfield returned as `bool`) |
| `test al,al; mov eax,1; js` | `if (!(c & 0x80))` on a `char` (`c >= 0` gives `jl`) |
| `mov eax,A; jne L; mov eax,B` | `return flag ? A : B;` (for `je`, write `!flag ? A : B`) |
| the range check jumps on `jae` | `if (i < 10) return t[i]; return 0;` The game's branch direction is the source's: write the test the way the jump reads. |
| `xor eax,eax; test edx,edx; je; ..; jmp [eax+N]; ret` (a stray `ret` after the jump) | `int r = 0; if (m) r = m->Get(); return r;` |
| `movsx edx,word ptr [g1]; xor ecx,ecx; mov cx,[g2]` | `g1` is a `short` passed as `int`; `g2` an `unsigned short` passed as `unsigned short`. |
| `test ecx,ecx; jl Z; mov eax,1; xor edx,edx; jmp __allshl` | `if (bit >= 0) return (__int64)1 << bit; return 0;` |
| `xor eax,eax; xor ecx,ecx; test al,al; sete cl; mov al,cl` (and the same after `mov eax,1`) | An inline `bool Calm() { return !(a != 0 && b > 0); }` used as `return !Calm();` |
| `shr cl,6; and cl,1; cmp cl,al` and the same byte **loaded again** for the store, `this` kept in ESI | A one-bit `bool` bitfield read and written through **inline members** of its class: `if (p->GetFlag() != value) { p->SetFlag(value); .. }` |
| `cmp eax,2; jne A; call f; jmp B; A: test eax,eax; sete al; B: test al,al; je` | `bool ok = (state == 2) ? f() : (state == 0); if (ok) ..` (the test written straight into the `if` drops the `sete`). |
| `or ebp,0FFFFFFFFh` kept for every exit but one, which ends `mov eax,edi` | One result variable and one `return`: `int result = -1; .. { result = i; break; } .. return result;` (`return i;` inside the loop loses the register). |
| `fld [c]; fcompi st(1); fstp st(0)` or `fild; fxch; fcompi` after a call that returns a float | The unit was built with `/arch:SSE` (the plain flag row gives `fcomp; fnstsw ax; test ah,..`). See "SSE code" below. |
| `mov edi,OFFSET text; mov ecx,N; xor edx,edx; repe cmpsb; jne` (N = the text's length + 1) | `strcmp(name, "Text") == 0` against a **string literal**, with `#pragma intrinsic(strcmp)`. `memcmp` of the same length compares words (`repe cmpsd`); a call to the library `strncmp` stays a call. |
| the same compare followed by `je Z; sbb eax,eax; sbb eax,-1; Z: test eax,eax; jne` | The `strcmp` result is kept in an **int variable** before the test: `int r = strcmp(text, "stereo"); if (r == 0) ..`. A later `push eax` where a 0 is passed is that variable handed on (`SetMode(r)`). |
| `xor edi,edi` early and one exit `mov eax,edi`, the other exits computing their own value | One result variable set in an `if / else if` chain and a single `return count;` (also when the value is a pointer: `mov eax,[ebx+4]` with EBX still 0 is `return entry->name;` after the chain). |
| float terms summed in the order z, y, x | The source says `x + y + z`: a sum of float products is evaluated right to left, so the order in the bytes is the source order reversed. This is also why vector lengths and camera distances read "backwards": the game's z, x, y is the source's `y*y + x*x + z*z`. Write the terms in the reverse of the order you read them. |

## Objects, constructors and destructors

| The game has | The source is |
| :--- | :--- |
| `mov ecx,[global]; mov eax,[ecx+4] ..` (the global pointer loaded into ECX, not EAX) | The work is an **inline member** of the pointed-to class: `return g_list->Back();` |
| the vtable store **before** the member work, in a constructor or destructor written with plain stores | Put the member work in an inline member or inline template: `m_Block.Clear();` or `Release(m_Object);` with `template <class T> inline void Release(T*& p) { if (p) { p->vfunc_01(); p = 0; } }`. Plain stores get moved around the vtable store. |
| `je` skipping only the call, the clear always done | `if (p) p->vfunc_01(); p = 0;` |
| `mov ecx,[g]; test ecx,ecx; je; push esi; mov esi,ecx; call dtor; push esi; call free` | An inline `void Delete() { Destroy(); Free(this); }` member, used as `if (g) { g->Delete(); g = 0; }` |
| three `mov reg,[a+k]; mov [b+k],reg` pairs in a row | A vector struct with a **hand-written** `operator=` copying one member at a time. |
| `mov eax,[ebp+10h]; mov edx,[ebp+0Ch]; ..` three pushes of the three argument slots, no jump | One **12-byte struct passed by value**, its three members passed on. |
| `rep movsd` of 16 words into `this` | `*this = other;` on a 64-byte class. |
| a deleting destructor (`test byte ptr [esp+8],1; je; push esi; call free`) | A real `virtual ~Class()` with a class `operator delete` works when the class has run-time type information; match on the `??_G..` name. |

## Start-up tables and once-only blocks

| The game has | The source is |
| :--- | :--- |
| a long run of `push constant`, `call f`, `mov [global],constant`, and an `add esp,N` only every few calls | A **registration function**: write it in instruction order, one call per `call` with its arguments in source order (`(int)DAT_x` or `(int)sub_x` for an address, a plain number for a small constant), and each constant store as an assignment placed just before the next call after it. The compiler interleaves the pushes, places the stores and batches the `add esp` clean-ups the game's way without help. |
| `mov cl,[guard]; mov eax,1; test al,cl; jne L; or [guard],eax; mov [t],7; mov [t+4],OFFSET names; L:` | A **static local with a constructor** (`static Table table(7, names);`), run once. The checker cannot tie the guard and the static to addresses, so write it as `if (!(1 & DAT_guard)) { DAT_guard \|= 1; DAT_t = 7; DAT_t4 = (int)DAT_names; }` with the **bit first** in the test (`DAT_guard & 1` gives `test cl,al`), pass the table as `(int)&DAT_t`, and say in a comment that the block reads as a static local. Further once-only blocks in the same function use bits 2, 4, .. of the same guard. |

## Families with a ready text

Look at a verified file of the family in `reports/to_submit/` and copy its shape, or let the small
scripts in [portal/scripts/families](../portal/scripts/families/README.md) write the files for you (they also hold
`dump.py` and `probe.py` for the method above):

- **Script commands** (`Script::Something(object, argc, argv)`): convert one or two text arguments, call
  a method or a plain function. Text to number, text to true/false and text to float each have their own
  converter address; the callee's parameter type decides the instruction order (see above).
  In a command, `push esi; mov esi,argv` with the first conversion before the other loads means that conversion
  is a **named local** (`int id = atoi(argv[2]); object->Play(id, argv[3]);`), and `mov esi,[global]; test esi,esi`
  means the global was taken into a local before the test.
  Optional arguments: `mov edi,500; xor esi,esi; mov byte ptr [flag],0` in that order is the declaration order of the
  locals (`int time = 500; int a3 = 0; bool flag = false;`), each followed by its own `if (argc > n)`. A `bool` or pointer
  local whose address is needed lands in a dead parameter slot only when the plain `const char* name = argv[2];` is
  declared **before** it; declared after, the compiler adds `push ecx` for a slot of its own. Any converter can sit behind
  an inline wrapper (`mov eax,[esi+8]; push eax` instead of `mov ecx,..`), not only the number and flag ones.
- **Script bindings** (`CScript::Method1/2/3`, `Function1/2/3`): load the stored method pointer first,
  take every argument off the script stack into a **named local**, then call. The class the method
  belongs to must be fully declared before the pointer type.
- **Class registrations** (`ConcreteClassRep<T>::vfunc_02`, and `vfunc_01` which makes one object).
- **Entity types** (`om::EntityType<T>::vfunc_01`): take memory from the type's pool, run the base
  set-up, store the vtable, set up members.
- **Start-up constants**: `global = (float)cos(constant);` with `#pragma intrinsic(cos)`.

## Do not spend time on these (yet)

They cannot match until something else is fixed. Skip them and say why in one word.

- **Half functions.** The function list sometimes records the last instruction or two of a function
  (`ret`, `xor eax,eax; ret`) as a function of its own. If a conditional jump goes to the entry's end or
  past it, the entry is one of these: neither half can match.
- **Register arguments: matchable, and no longer on this list.** A callee that reads EAX, EDX or EDI it
  was never given on the stack is a file-local (`static`) function, and the ordinary compile gives it its
  registers: see "Functions that take an argument in a register" below.

## Solved (December 2026)

- **A call and then a register the call should have changed** (`call f; mov eax, ecx; ret` in a member that
  returns `this`): the callee never touches ecx, and the compiler knew, because the callee's body was in the
  same source file, above the caller. Put the callee's body in your file (its matched C++, or anything that
  leaves the same registers alone, marked `__declspec(noinline)` if it is small) and it matches without any
  special flag (0x004CF4E0).
- **Call-and-return to a callee without arguments** (`call f; ret` with nothing between): the value pushed
  before `f` was not `f`'s argument but the next call's: `Get()->Put(x)` pushes x, calls Get, then Put. The
  starter now reads each callee's own `ret N` from the game to tell whose arguments the pushes are.
- **Two vtables stored to one slot** with nothing read between (constructors and destructors of classes
  with an inlined base): the compiler removes the first store, the game keeps it.
- **SSE code** (`movss`, `comiss`): needs the `/arch:SSE` flag row; ask before building.
- **x87 compares, `je`/`jne` against `jp`/`jnp`** after `fnstsw ax; test ah, 41h`: MSVC writes `a > b` with je/jne
  and `a <= b` with jp/jnp, so the two are not each other's opposite in the bytes. A jne that skips a block is
  `if (a > b) {...}`; a jnp is `if (!(a <= b)) {...}`, and a jne to a label is `if (!(a > b)) goto`. The starter
  now keeps the operator the jump came with (0x00577750, 0x0043E950).
- **Small things worth trying first on a near miss**: an argument only read as `cmp byte ptr [esp+N], 0` is a
  `bool`; `mov eax, [x]; or eax, [x+4]` is an `__int64` member tested for zero; a call whose `edx` is stored right
  after it returns an `__int64`; `mov eax, [x]; and al, 3Fh; cmp al, 2` is a 6-bit bitfield; stores to one object
  that come out in another order are often written in member order in the source (0x006E7390).
- **Inline string loops**: `mov cl, [eax]; inc; test cl, cl` loops are `strlen` / `strcpy` from `<string.h>`; the
  compiler expands them itself (0x0048AAE0). A two-pointer `*d++ = *s++` loop compiles to other code.
- **A vector member**: the compiler's `std::vector` is 16 bytes, `{allocator, first, last, end}`. A struct laid out
  that way with inline `size()` / `clear()` keeps the stores where the game has them (0x006741B0, 0x006025A0).
- **Destructors**: plain vtable store first, then the work through small inline helpers
  (`template <class T> inline void Release(T*& p) { if (p) { p->vfunc_01(); p = 0; } }`); written out by hand the
  compiler moves the stores (0x0066E5F0, 0x0066AD80, 0x0069ED30).
- **A chain of `sub eax, 1; je`** on one value is a `switch` (0x0067D4C0).
- **A jump table** (`cmp eax, N; ja D; jmp [eax*4+table]`) is a `switch` with real case bodies and `break`
  (0x005542D0, 0x0054BC40). A table entry that goes where the default goes is a case in the source too: write it
  as `case 4: case 5: goto done;` with `done:` after the switch, or the compiler drops it and the table shrinks
  (0x00555190). A result set to 0 before the `cmp` is `int r = 0; switch ... return r;` (0x00537F40).
  Case bodies come out in the order they are written, so write them in the order of the game's code
  (0x006FE310); `movzx eax, byte ptr [eax+bytes]; jmp [eax*4+table]` is a sparse switch, written the same way
  (0x004092D0, 0x004BC080). An explicit case that does what the default does still keeps its own entry
  when the table gives it one: write the case as well as the default (0x00586460). Two cases with the same
  code that stay separate in the game (`jmp sub_X` twice) called two functions the linker later folded into
  one address: call the second through another type, `((Alias_X*)this)->sub_X()`, so the compiler cannot
  merge them (0x00484C10). Cases that fill one struct come out right through a small inline setter
  (`p->Set(0.0f, m_A, m_B, 0.0f)`), not member by member (0x0069E270).
- **Calls in one expression.** `push 0; call Get; mov ecx, eax; call Put` is `Get()->Put(0)` written in one
  expression: the compiler pushes Put's arguments before it calls Get. Split into `r = Get(); r->Put(0);` it
  calls Get first (0x004F1590). The same for `call f; push eax; call g` with g's other arguments pushed
  before f: `g(f(), x)` (0x005DEB50). A pushed value read from memory before a call that is not part of the
  expression is read into a local first: `int v = m_Field10; Get(m_Field160)->Put(v);` (0x00510990). The other
  way round, a call made before such a read stays a statement: `int t = A(); B(t)->Put(m_Field0C);`
  (0x0052CCB0). A script command returns what it calls (`return f(argv[1], argv[2], atoi(argv[3]));`): as a
  `void` the registers come out different (0x00493070).
- **`mov eax,[x]; mov ecx,[y]; cmp ecx,eax; jge; mov eax,ecx`** (both loaded, then compared) is an inline
  function taking its arguments by value, `static inline int Min(int a, int b) { return a < b ? a : b; }`;
  written as `a < b ? a : b` in place it compares with memory (0x0054C110).
- **A loop over a vector followed by `last = first`** re-reads `first` on the empty path: write the loop as a
  `for` and the store after it, not the store in both branches (0x005FDD00).
- **`delete[]` of objects with a destructor, inlined without `__ehvec_dtor`**: the loop is in the source,
  `T* p = a + n; while (--n >= 0) (--p)->~T();` then the free of `(int*)a - 1` (0x0069A930).
- **`shr ecx, 1Dh; and ecx, 1`** and `or byte ptr [x+13h], 20h` on the same dword are one bit of a bitfield
  (`unsigned int m_Flag : 1` at bit 29), compared and set as a member (0x004B2110).
- Addresses that are not on a 16-byte boundary, and anything your function list does not have.

## Open puzzles (solving one unlocks a group)

1. The two-vtable stores above: about a dozen functions, all with known class names.
2. Twelve `om::MetaAttrib<T>` readers and writers that load a member over `this`
   (`mov ecx,[ecx+14h]; mov eax,[esp+8]; add ecx,eax`).
3. Solved (December 2026): functions that keep a pointer chain in ECX
   (`mov ecx,[ecx+A]; mov edx,arg; mov ecx,[ecx+B]; mov eax,[ecx]; call [eax+N]`) have the call inside an
   inline member function of the object the first pointer leads to; see the last table of this file.
4. Two thiscall functions that call where a jump is allowed (`push eax; call [edx+N]; ret 4`).

Each has a file and a note in [the parked list](../reports/parked/PARKED.md). If you find the spelling,
add a row to the tables above.

## PC build: what was probed (round 1233)

The PC game is built with C++ exceptions on (`/EHsc`) and x87 floats; the Xbox game has neither. Each line below was
measured with `families/probe.py` by building one source with the Xbox row and with the PC row.

| Idiom (number from the mail rounds) | pc: |
|---|---|
| I218 `dynamic_cast` of a found object, named local | holds (same listing) |
| I230 / I231 `strcmp` against a literal, result tested or kept in an int | holds |
| I232 object made on first use through an inline getter | holds |
| I233 placement `new` append | holds |
| I234 `if / else` with two whole calls joined by a jump | holds |
| I235 inline wrapper around a converter, I236 parameter slots as locals, I237 one result variable | holds |
| optional-argument ladders, first-letter ladders, `%d %s %d` result printing | holds |
| any function with a local that has a destructor | differs: gets an exception frame (below) |
| function-local `static` with a run-time initializer | differs when the initializer can throw (I239) |

All of the "holds" lines were measured with callees declared `extern "C"` AND with C++ linkage: without a destructible
local or a guarded static the PC row adds nothing, whatever the callees are.

**The frame rule (pc).** A local whose class has a destructor, plus at least one call that can throw (C++ linkage)
while it is alive, gives `push -1; push handler; mov eax,fs:[0]; push eax; mov fs:[0],esp` (the first two may come after
the `mov eax,fs:[0]`), a state store `mov dword ptr [esp+N],0` after the first constructor, `mov byte ptr [esp+N],1`
after the second (states count up in **declaration order**; the stores are a full dword for state 0 and for -1, a byte
for the ones between), then on the way out the destructors in reverse order with the state counting back down
(`mov byte ptr [..],0` before the second-declared object's destructor, `mov dword ptr [..],-1` before the first's), and
`mov ecx,[esp+N]; mov fs:[0],ecx`. The unwind stubs behind the `ret` (`lea ecx,[ebp-N]; jmp destructor`) follow the
same declaration order. Swapping two declarations swaps the constructor order, the destructor order and the stubs, and
nothing else. With every callee `extern "C"` there is no frame at all.

**Constructors and destructors with a frame (pc).** The frame's unwind functions are checked too
(docs/METHODOLOGY.md), so the class has to be right, not only the bytes. What has held so far (pc 0x0041F8F0,
0x00410CD0, 0x00410D50, 0x004F85F0 and their look-alikes):

| The game has | The source is |
| :--- | :--- |
| a constructor whose unwind function is `mov ecx,[ebp-10h]; jmp X` (no `add ecx,N`) | X is the destructor of a **base class at offset 0**, so the base has the vtable. A base without virtual functions, or a member, gives `add ecx,N` first: same constructor bytes, another unwind function. |
| member stores, then `mov [esp+N],esi` (the saved `this`), then the base's own stores, one vtable store | The first stores are a **member object's inline constructor** (no destructor), the rest the base's constructor body. The base's and the root's vtable stores are gone (nothing between them and the class's own). |
| a destructor with **no vtable store**: member destructors, then the base's | The class **declares no destructor**: the compiler's own. A declared one, even `~T() {}`, stores the vtable first. To make the compiler write it out, the file defines a constructor for the class and says that it is not the game's. |
| `mov [esi],vtable(D); ...; mov [esi],vtable(B); call ~Root` | B's destructor is written **in the class** (`virtual ~B() {}`) and expanded here. |
| an unwind function that jumps to a five-byte `jmp ~Root` shared by many classes | The direct base **adds nothing**: its compiler-written destructor is that one jump, and the linker kept one copy for every such class. |
| `return new (place) T;` with state 0 set before the null test and an unwind function calling the one-byte empty function with `(place, place)` | Placement `operator new` is inline; the matching `operator delete(void*, void*)` is **declared and empty** in the game. Without a matching delete there is no frame at all. |
| a call with nothing loaded into ECX right after `mov esi,ecx` | Either a function without arguments or a member function of `this`: the bytes are the same. Say which in a comment only when the callee shows it (it reads ECX or it does not). |

**A local with an empty destructor (both builds).** Declare the destructor and do not define it (`~T();`): the call
lands on the game's shared one-byte function (xb 0x002A9290, pc 0x005E1BB0, each one byte of `ret`) and the checker
accepts it. A constructor that takes arguments is written as a plain member call right after the declaration with the
comment `// ctor-as-call: 0x........`. Two such locals in the two arms of an `if / else`, each used for one call, share
one slot (often a dead parameter slot) and the calls are joined: `int r; if (..) { T n; n.Init(a); r = o->F(n, x, 0); }
else { T n; n.Init(a); r = o->F(n, y, 0); } return r;`. Members with destructors inside a plain struct are destroyed
in reverse member order by the struct's implicit destructor (`lea ecx,[esp+1Ch]; call; lea ecx,[esp+18h]; call`).

**The text-to-vector function is reference-returning (xb 0x0009A6D0).** `Vector& f(Vector& out, const char* text)` with
a plain three-float `Vector`. At a call site that ignores the result the bytes equal the hidden-return-pointer form, but
where the vector is then passed **by value** the caller copies through the returned pointer kept in a register
(`mov edi,eax` .. `mov edx,[edi]; mov eax,[edi+4]; sub esp,0Ch; mov ecx,esp; mov [ecx],edx; ..`):
`Vector t; g(n, f(t, argv[2]), a, b);`. The reference-returning calls are made first, right to left, before the other
arguments are evaluated. `Vector p; f(p, text); p.y = ..; o->Set(p, a, b, flag);` copies from the local instead.

## PC build: carrying a verified Xbox twin over (Lane B, 165 functions)

Measured by the implementer on 165 PC functions written from the verified source of their Xbox twins
(`reports/pairing_xb_pc.json`), each checked again by the examiner with every address tied.

| The game has | The source is |
| :--- | :--- |
| `call dword ptr [slot]` (6 bytes) where the Xbox twin has a 5-byte `call` to its own copy of the C run-time library | The PC build imports the C run-time library (`MSVCR71.dll`): `extern "C" __declspec(dllimport) int __cdecl atoi(const char*);` with the import's own name. The PC function is one byte longer per such call, so its size is the PC list's, never the pair's. 84 of 84. |
| `mov edi,[slot]; call edi; call edi` where the import is called twice | Only a real `__declspec(dllimport)` declaration lets the compiler keep the import's address in a register; a global function pointer (`DAT_0072F1F0`) is read again for every call (0x0047BAB0). |
| One byte differs: a field offset, a count, a block size | The class or the constant differs between the builds; read the PC value from the PC bytes (0x004A61A0: +0x4C for +0x10; 0x006E5250: block size 0x200 for 0x800; 0x005D2810: element 0x4B for 0x49). |
| The Xbox source builds an object by hand in a local and calls its "destructor" at the end; the PC function is longer and starts with an exception frame | On the PC the object has a real destructor: declare the class and the local (`Class_0043C730 heap(5);`), and declare what it calls without `extern "C"` (0x00439BE0, 0x0049A330). |
| a Pure3D function around 0x0066EF90..0x006A1380 with **no exception frame** where the usual flags give one (`push -1; mov eax,fs:[0]`), and a base destructor reached by `jmp` | The unit was built **without `/EHsc`**: the Xbox text unchanged under `/O2 /Ot /Oy /G6 /Gd /GR /Zp4` (`--flags`; `/G7` gives the same text). 9 of 9: 0x0066EF90, 0x0068E6F0, 0x00690B10, 0x00694040, 0x006948C0, 0x00698790, 0x0069C4E0, 0x0069CEE0, 0x006A1380. Try this row first on an open Pure3D function of that range. |
| a class registration (`ConcreteClassRep<T>`'s slot 2 and the field-registration bodies): global stores, `push 0x10`, a call of 0x0043CE20, a constructor call on the result when it is not null, then a seven-argument call of 0x00492270 | `stores; void* m = sub_0043CE20(0x10, 4); C* r = m ? ((C*)m)->ctor((int)arg) : 0; sub_00492270(nameA, nameB, f, (int)rep, f, k, k);` with the stores written **before** the allocation: the compiler puts them between `push 0x10` and the call, as the game has. The Xbox form passes the argument straight, without the record. 28 of 28. |
| a member or virtual slot a few bytes or one slot off the Xbox twin's | A layout difference of the whole class, not of the function: `core::Drive` has its library list at +0x3C (Xbox +0x40), so every later member is 4 lower; `core::DriveThread`'s thread object is 0x40 bytes (Xbox 0x4C), so later members are 0xC lower; the global device's get-by-id is slot 100 (Xbox 101). Fix the class once and its other functions follow. |

## PC build: what rounds 1248 and 1249 found (libraries and look-alike families)

Measured on 159 PC functions, each `MATCH` with every address checked.

| The game has | The source is |
| :--- | :--- |
| a call of the C run-time library as `call dword ptr [slot]` (6 bytes) in code whose source includes the real header | `#define _DLL` before the include. It is what the compiler's `/MD` option defines; with it the toolkit's headers declare the run-time library `__declspec(dllimport)`, and the import is checked by its name. It replaces hand-written `extern "C" __declspec(dllimport)` prototypes. The public libpng 1.2.8 and zlib 1.2.1 files match unchanged this way (`#define _DLL` + `#include "libpng-1.2.8/pngrtran.c"`, `--match '_png_do_read_transformations'`): 8 of 8. Without it the same text is one byte short per run-time call and reads as other code. |
| an exception frame (`push -1; push handler; mov eax,fs:[0]`) around a plain call, where your code has none | The callee is declared `extern "C"`. Under `/EHsc` that means "cannot throw", so no frame is needed. Declare it with C++ linkage (`void __cdecl sub_00480C30(int a1, int a2);`): 5 of 103 bytes became 103 of 103 on ten `om::EntityType<T>` constructors. Check every `extern "C"` prototype before anything else when the PC function has a frame and yours does not. |
| `push size; call 0x006E97D0`, a constructor call, and clean-up code that is `mov eax,[ebp-10h]; push eax; call 0x006E9810; pop ecx; ret` | `T* made = new T;` where T declares `static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }` (inlined at the call) and `static void operator delete(void* object) { OperatorDelete(object); }` (the clean-up code calls the copy the compiler keeps out of line, and that copy is the five bytes at 0x006E9810). A global `operator new` defined in the file is inlined to the wrong target, wherever it is defined; one that is only declared has nothing to check its address against. 68 of 68 factory create functions. |
| `test edi,edi; je` around a call that uses `this` | `if (this) { ... }`, written out. The compiler keeps the test. |
| `mov eax,[global]; test eax,eax; je L; add eax,4; push ..; push eax; call F; ...; L: xor eax,eax; push ..; push eax; call F` (both ways out call F) | A pointer passed where F takes a pointer to its **second base**: `F(DAT_00811D80, block)` with `struct Class_00811D80 : First, Second {}` and F taking `Second*`. The null check and the `+4` are the conversion. 10 of 10. |
| a constructor's stores in the order `+0x10`, vtable, `+0x08`, `+0x0C` | Assignments in the body in rising member order (`m_Field08 = a2; m_Field0C = a3; m_Field10 = a5;`). The six orders were tried; only that one gives the bytes. |
| a class's operator new and delete as real functions that many classes share (`om::MetaTypeBase`: 0x006EC7A0, 0x006EC7B0) | Declared in the class, not defined; `reports/names.json` gives each its compiled name (`decorated`), and `DAT = new om::MetaType<T>(a1, a2);` matches with the frame and its clean-up. 10 of 10. |
| a call to the constructor of a member whose class has no type information | Name the class for its constructor's address (`struct Class_0040E880 { Class_0040E880(); ... };`); the call is then checked against that address. |
| slot 3 of a vtable: destructor call, then `test byte [esp+8],1` and a free | The function the compiler writes for `delete` (`--match '??_GClassName@'`). Define a constructor in the file so the compiler writes the vtable and that function with it; give the class its inline `operator delete`. 5 matched; where the class has no destructor of its own the compiler's choice between calling the base's destructor and a copy of the derived one is still open (7 functions). |
| a destructor that is only `mov [ecx+k], vtable` stores (k = 0 first, then the other bases' offsets in rising order) and `jmp` to the base's destructor; sometimes one store to a global between them | `virtual ~D(); D::~D() {}` (or with the one statement, e.g. the singleton pointer set to 0xDDDDDDDD) for a class whose bases are declared at the offsets the type information gives: the first base with an out-of-line `virtual ~B();`, every other base as a one-virtual interface class with padding up to its offset. The compiler writes every vtable store itself. The jump's target is checked by the type information of the base destructor's own vtable store, so real class names bind. 218 of 230 on the first build (round 1251, the implementer). |

**Families.** 274 groups of open PC functions have the same instructions and differ only in addresses, a size
or a class name (`lookalike_group` in the queue). Match one member by hand, then carry the text to the others:
compile it, read each relocation's target out of the look-alike's bytes, replace the addresses, replace the
class name from the look-alike's type information, check again. 151 functions came from 7 hand-written members
this way; about 760 functions in 268 groups are still open.

## PC build: functions with an exception frame (what the starter now writes)

About a quarter of the open PC functions start with `push -1; push handler; mov eax,fs:[0]`. The frame says the
function holds something with a destructor, and `reports/eh_frames_pc.json` says what and in which order. Since
December 2026 the starter (`portal/tools/starter_synth.py`) reads that record and writes the C++ for the
commonest shapes; `check` then compares the frame's own data (handler, states, clean-up code) too. All "pc:".

| What the bytes show | What is written |
|---|---|
| the frame's own instructions: three pushes, `mov fs:[0],esp`, `mov [esp+n], state`, `mov ecx,[esp+n]; mov fs:[0],ecx` | Nothing. They come from the objects below. |
| any call inside a function with a frame | Declared **without** `extern "C"` (`void __cdecl sub_006DF3F0(int);`): an `extern "C"` function "cannot throw" and the frame is left out. |
| `lea ecx,[local]; push 6; call C` ... `lea ecx,[local]; call D` before every way out (0x004ABBD0) | A local object: `Class_<D> local_10(6);`. The class is **named for its destructor's address**, the one name from which the checker reads where the destructor is (`names.json`'s `X::~X` names the deleting destructor). Its constructor is an inline one that calls on: `Class_0043C730(int a1) { sub_0043C710(a1); }`, which compiles to the same call and is checked like any call. |
| `push 5; call F; add esp,4; state = 0` ... `state = -1; call G` with no `ecx`, and the frame's destructor is only `jmp G` (0x004EFA70) | A scope guard with inline constructor and destructor: `class Class_<dtor> { Class_<dtor>(int a1) { F(a1); } ~Class_<dtor>() { G(); } };` and `Class_<dtor> local_10(5);`. |
| the object is in an argument's place and alive from the start; its destructor is called at the end (0x00529A50) | A class **passed by value**: `void f(int a1, Class_<D> a2)`. The callee destroys it. |
| `push n; call 0x0043CE00; mov [slot],eax; test eax,eax; state = k; je null; mov ecx,eax; call C; ..; null: xor eax,eax` and the frame frees `[slot]` with 0x0043CE70 (0x00529D70) | `new Class_<C>(args)`: one expression, the class named for its **constructor's** address with `char m_pad00[n]`. The global `operator new` and `operator delete` need no declaration; the checker ties them to the functions `names.json` calls OperatorNew and OperatorDelete. Another allocator is the class's own inline `operator new`. |
| the same `new` with another allocator and the frame freeing through another function (0x006E97D0 and 0x006E9810, the engine libraries' pair; 0x00595B30) | The class's own operators, in a base class **named for where its operator delete is**: `class Class_006E9810 { static void* operator new(unsigned int n) { return (void*)sub_006E97D0(n); } static void operator delete(void* p); };` and `class Class_<C> : public Class_006E9810`. The clean-up code calls operator delete as a real function, so it is declared, not inline; operator new is inline and calls on. |
| in that `new`: the constructor's call, then a vtable stored into the new object (0x004359C0) | `new Derived_<C>()` with `class Derived_<C> : public Class_<C> { Derived_<C>() {} };`: the derived class's constructor is written in its class, so the compiler put it there. Constants stored into the object after the vtable are that constructor's body: `Derived_<C>(int a1) : Class_<C>(a1) { m_Field08 = (int)sub_006E6420; }` (0x0059B5B0). |
| `if (p) { m_x = p->Ctor(..); return; } m_x = 0;` around such an allocation (0x006328A0) | `m_x = new Class_<C>(..);` in a function that returns nothing. |
| a destructor calls F on a member, and the frame destroys that member through another function G (0x004E22E0) | The member's class has its destructor written in the class (`class Class_<G> { ~Class_<G>() {} Class_<F> m_Field00; };`): the frame calls the compiler's own copy of it, the function calls what it does. |
| in a constructor: `call B` with `ecx` still `this`, `state = 0`, the vtable store, members, `mov eax,esi` (0x0041EE80) | `class Class_<va> : public Class_<base's destructor>` and `Class_<va>::Class_<va>() { body }`. The base is `class __declspec(novtable) Class_<D> { Class_<D>() { sub_<B>(); } void sub_<B>(); ~Class_<D>(); virtual void vfunc_00(); };`: `novtable` keeps the inline constructor from storing a vtable of its own (the game's base constructor does that inside the call). The vtable store and `return this` are the compiler's. |
| plain member stores between the base constructor's call and `state = 0` (0x0052D730) | They belong to the **base's** inline constructor: `Class_<D>(int b1) { sub_<B>(); m_Field08 = b1; }` with the member declared in the base. Written in the derived class the compiler places them after the vtable store. |
| `lea ecx,[esi+n]; call C` on a member the frame knows, in a constructor | A member with a destructor: `Class_<member's destructor> m_Field20;`, with arguments an entry of the initializer list; every plain store before it is an entry too (`: m_Field1C(0), m_Field20(a2)`). |
| in a constructor: `push arg; lea ecx,[esi+n]; call C` for a member the frame knows, the push **before** the `lea` (0x0052CA60, 0x00514EB0) | The member's constructor is called as the real function it is: `class Class_<C>_and_<D> { Class_<C>_and_<D>(int); ~Class_<C>_and_<D>(); };`, the class **named for both addresses**. The inline constructor that forwards to `sub_<C>` gives `lea ecx` first. The starter writes this as a second set of readings (`real_ctors`), for locals and a base without stores as well. |
| `mov eax,[esi+0x6c]; push eax; call 0x0043CE70` where a plain call gives `mov ecx,..; push ecx` (0x0043D730) | A **delete-expression**: `delete (char*)(m_Field6C);`. It calls the same operator delete, but the compiler takes the pointer through eax. The starter adds this reading for every plain call to the function names.json calls OperatorDelete (not the deleting destructor's `OperatorDelete(this)`). |
| `mov edx,[esp+0x18]; mov ecx,[esi]; push edx; push ecx` where the plain reading loads the member first into edx (0x00529E40 and five functions beside it) | The member is read through the class's **inline getter**: `new Class_<C>(Get00(), a1)` with `int Get00() { return m_Field00; }`. Same value, another order of registers. The starter adds this reading for members that are whole arguments of a call. |
| `om::EntityType<T>::vfunc_01`: memory from the type's pool (`call 0x006EE870`), then the base constructor, the vtable and the members' constructors with a state for each, the handler freeing through a function of the type's own (0x004816D0, 0x00481EF0) | `return new T(a1);` where T has its **own operator new and delete** (in a base named for the delete function, so the handler's call is checked) and an inline constructor `__forceinline T(int a1) : Entity(a1) {}`; base and members are real classes named `Class_<ctor>_and_<dtor>`. T carries its real name: the checker ties the vtable through the game's type information. Without `__forceinline` the compiler calls the constructor instead of expanding it, which is the right reading for the 110-byte ones (0x00482100): there the constructor is a function of its own. |
| `push pool; call 0x006EE870; test eax,eax; je ..` then the object's fields set in place and no exception frame (`audio::SeqEvent...::vfunc_02`, 0x006FAC50) | A **placement new from a pool**: `inline void* operator new(unsigned int, void* pool) { return sub_006EE870(pool); }` and `list->Add(new (DAT_<pool>) Command(this));`. There is no matching operator delete, so no frame. The command's inline constructor is written out as stores; their order in the source is the base's fields, the table, then the class's own (0x006F7E10). |
| `mov ecx, offset X; call dword ptr [0x0072F1B4]` with the result dropped (0x004A8020, 0x0049BD80) | `typeid(T).name()`: the import is `type_info::name`. Written as a call through the import slot as a pointer to member: `extern "C" void (Class_<X>::*DAT_0072F1B4)(); (DAT_<X>.*DAT_0072F1B4)();`. The `{size, 4}` pair built on the stack right after it is the allocator's request, in the type's own operator new or delete. |
| A `new` of a class with its own operator new, and **no** exception frame (0x006F05B0, 92 bytes against 127 for 0x004A8020) | Nothing in the constructor can throw: declare what it calls `throw()`. With a plain declaration the compiler adds the frame that frees the memory. |
| A function near the end of the code (0x0072A000 on) that only stores constants into one global: a function's address, three zeros, the next one 24 bytes on, and `0,0,0,-1` for an empty one (0x0072A950 and 42 more) | The **start-up code of a table of member functions**, keyed by four-letter codes (`'CLRE'`, `'UPDT'`, `'TINT'`): `struct Row { unsigned int m_Key; int m_Field04; void (C::*m_Function)(); };` with `Row` declared while `C` is only forward-declared, which gives the member pointer its general 16-byte form (`{function, 0, 0, 0}`; null is `{0, 0, 0, -1}`). The table is defined in the file under its address name with keys and functions: `extern "C" { Row DAT_007F0518[3] = { { 0x45524C43, 0, &C::sub_00705470 }, ..., { 0, 0, 0 } }; }`. The keys become plain data and only the functions need code; the compiler writes that function and calls it `_$E1`. The checker takes it as the file's target and compares the keys with the game's bytes at the table's address. `pure3d::pddiBaseShader::SetTexture` (0x00652820) is one of the functions that walk such a table. |
| a destructor: its vtable store first, the body, `lea ecx,[esi+n]; call D` for each member (last member first), `mov ecx,esi; call BaseD` | `Class_<va>::~Class_<va>() { body }`; the members are `Class_<D> m_FieldNN;` and the base `class Class_<BaseD> { ~Class_<BaseD>(); virtual void vfunc_00(); };`. None of those calls is written. |
| the same without the vtable store at the start (0x00536C40) | The class declares **no destructor**: the compiler writes it. The base gets `virtual ~Class_<BaseD>();`, the file defines an empty constructor only to make the compiler write the destructor out, and a `// verify:` line picks it (`--match '??1Class_<va>@@'`). |
| such a destructor ending in a vtable store instead of the base's call (0x0052D4D0) | The base's destructor is inline: `virtual ~Class_<BaseD>() {}`. |

Which of the two a function is: names.json's name for it when it has one (`X::X`, `X::~X`); else a function
that calls a destructor the frame names is a destructor; else a constructor hands `this` back in eax and a
destructor does not (0x004A33A0).

`check` picks the constructor or destructor of `Class_<va>` for the address when nothing is called `sub_<va>`,
and the one function called `vfunc_NN` when the queue names the function by its slot and the class is written
another way.
| `mov eax,1; test [guard],al; jne L; or [guard],eax; state = 0; <x = f()>; state = -1; L:` and a frame that clears the guard's bit again (0x0041EB80, 0x00499320) | A **function-local static**: `static int s_0081C6E4 = sub_006DC230((int)DAT_0073AB30, 0);`. An object whose constructor the block calls is `static Class_<C> s_x(args);` (0x004A2C20), named for its destructor instead when the block also registers one with `atexit`. Several statics of one function share the guard, one bit each in the order they are declared. The checker ties a static and its guard **by agreement**: every reference, the clean-up code's too, must reach one address, which must be data. That replaces the older advice to write the guard test out by hand. |

What the starter does not write yet: objects whose constructor is inline (plain stores, then the state),
arrays of objects, `try` blocks.

## PC build: idioms from the Direct3D context class (rounds 1235, 1236)

All "pc:" (measured on PC functions that VERIFIED; not re-measured on Xbox).

| What the PC bytes show | What was written |
|---|---|
| `mov eax,[esp+4]; mov [eax],ecx; ret 4` with EAX = the caller's place on return (an extra first stack argument) | A small class **with a copy constructor** returned by value (`Colour GetClearColour() { return m_state->colour; }`); `return Colour(0);` is `mov dword ptr [eax],0`. |
| `add eax,14h; mov [eax],edx; mov [eax+4],edx; ..` (the base moved once, small displacements after) | The stores go through a pointer to the sub-object: `Four* f = &p->m_14; f->a = a; f->b = b; ..`. Direct `p->m_14.a = a;` keeps the big displacement on every store. |
| `lea eax,[edx+1]; mov esi,eax; shl esi,5; sub esi,eax; .. [eax+esi*4]` for element n of an array of 0x7C-byte elements | Plain `block->lights[n].enabled`: the compiler folds the member's offset into the index when offset + array start equals the element size. |
| `mov [esp+8],0; mov [esp+4],eax; jmp [edx+20Ch]` at the end of a member | An ordinary last statement `vfunc(n, 0);` whose arguments take the same bytes as the member's own: a tail call. With different argument bytes it is `push; push; call [..]; ret N`. |
| `push args; push obj; call [vtbl+off]` on an interface pointer | COM: the interface is a struct of pure virtual `__stdcall` methods in SDK order (`m_device->SetRenderState(state, value);`). |
| `fld [esp+8] .. fstp [mem]` for a float argument stored inside an `if`; integer `mov` when the store is unconditional | Both are `member = value;`; nothing to spell. |
| `mov ecx,[esp+8]; lea eax,[state+idx+4]; mov edx,[eax]; mov [ecx],edx; mov edx,[eax+4]; ..` (address formed first, three loads through it) | A plain three-float struct copied through a **pointer to the source**: `const Vector* from = &block->lights[n].position; *out = *from;`. `*out = block->lights[n].position;` loads the first word with the full address before forming the pointer. |
| `xor ecx,ecx; mov [eax+8],ecx; mov [eax+4],ecx; mov [eax],ecx` | `out->x = out->y = out->z = 0.0f;` (the chain stores right to left). |
| `mov [g],eax` after `test eax,eax; je Z; mov ecx,eax; call init` with the rest of the function emitted twice | The made-on-first-use shape also appears for a plain create: `g = memory ? ((T*)memory)->Init() : 0; Use(this); return g;`. |
| `fnstcw word ptr [esp+8]; fld ..; movzx eax,word ptr [esp+8]; or ah,0Ch; mov [esp],eax; fldcw word ptr [esp]; fistp dword ptr [esp]; mov eax,[esp]; fldcw word ptr [esp+8]` | **Solved (SPEC-024 0.2):** a plain `(int)f` cast built with **`/G7`** (`--flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'`); under `/G6` the same cast gives `jmp __ftol2`. Checked by compiling `int f(float x) { return (int)x; }` both ways. Class "inline-ftol" is open again. |
| `or [guard],1; state = 0; push 0; push text; call F; ..; state = -1` around a guarded static (0x005766C0) where your build has no state store | The function the static is initialised from must be a **C++ function**, not `extern "C"`: under `/EHsc` an `extern "C"` function is assumed not to throw, so the static's initialisation gets no exception state. `static const unsigned int key = sub_006DC230("MainCharacter");` with `unsigned int __cdecl sub_006DC230(const char*, int = 0);`. |
| `lea ecx,[esi+N]; push eax; call C` where your build gives `push eax; lea ecx,[esi+N]` (a member built or assigned from a value just computed: 0x00638970, 0x00577F20) | The member's type forwards through an **inline** member to the out-of-line one: `Class_004BF590(void* p) { sub_004BF590(p); }` for a constructor, `X& operator=(ScriptObject* p) { sub_004BF5B0(p); return *this; }` for an assignment (`m_Attackers = dynamic_cast<GameSet*>(set);`). The forwarder fixes `this` before its argument is pushed; a direct call pushes first. |


## PC build: idioms from the drawing, core and sound layers (hand matches, December 2026)

Most of `pure3d::d3d*`, `core::` and `audio::` on PC is compiled for the Pentium 4 (`/G7`: `cmp byte ptr [mem], 0`
instead of `mov al,[mem]; test al,al`, `add eax,eax` three times for `<< 3`, `sub ecx,1` for `--`). The checker
tries `/G7` by itself; the notes below are about what the source has to look like.

| What the original shows | What the source was |
|---|---|
| A 12-byte point copied with the destination in `eax` and the source in `edx` (the plain copy has them the other way round) (0x00657B50, 0x007043E0) | The point has its **own member-by-member assignment**: `Vector& operator=(const Vector& o) { x = o.x; y = o.y; z = o.z; return *this; }`. |
| `push 1` (or any first argument) **above** a branch, then the rest of the call in both arms (0x0065E890) | The **same call is written in both arms** of the `if`: `if (a) { X = 0; p->f(1,1,1,1); } else { p->g(1); p->f(1,1,1,1); }`. Written once after the `if`, the push stays below it. |
| `x * a[i] + z * b[i]` evaluated x-first whatever order the source has (0x006A0BC0) | The two floats are **one struct passed by value** (`struct Point { float x, z; }; f(Point where, int n)`). Two separate `float` parameters are always taken second-first. |
| `xor ebx,ebx; mov edi, offset text; mov ecx, len+1; repe cmpsb` with nothing reading `ebx` (0x006E6790) | `strcmp(buffer, "literal") != 0`, tested only for zero. `memcmp` of the same length compiles to `repe cmpsd`. |
| `mov eax,[x+n]; shr eax, 11; test al, 1` where a plain test would be `test byte ptr [x+n+1], 8` (0x006FDB80) | A **one-bit bitfield read through an inline function that returns `bool`**: `unsigned m_Low : 11; unsigned m_Bit : 1; bool Bit() const { return m_Bit; }`. |
| `fld [param]; fmul dword ptr [constant]` (0x0066BE80) | The constant is a **literal** (`time * (1.0f / 33.3f)`). With an `extern` variable in its place the compiler loads the variable first. |
| A destructor calls the grandparent's destructor directly, but the exception frame's last unwind step goes to a one-instruction `jmp` to it (0x00576160) | A class in between (here `InventoryOwner`, seen in the type information) that **declares no destructor**. Declaring an empty one inline puts its vtable store into the body. |
| `lea` of two locals stored to two stack slots, `fld angle; fsincos; mov edx,[slot]; fstp [edx]` twice (0x00561990, 0x00660970 and 17 more) | The math library's inline sine-and-cosine helper: `inline void SinCos(float a, float* s, float* c) { __asm { fld a  fsincos  mov edx, c  fstp dword ptr [edx]  mov edx, s  fstp dword ptr [edx] } }` (AGENTS.md rule 3's one x87 exception). The order the two locals are declared in decides which stack slot each gets. |
| An angle computed once, kept on the x87 stack (`fld st(0)`) for `tan`, and only later stored for `fsincos` (0x0069E970) | No local for it: `tan(m_FOV * 0.5f)` and `SinCos(m_FOV * 0.5f, ..)` written out twice; the compiler shares the product. A named local is stored at once. |
| A 12-byte copy through a register holding the source pointer (`mov ecx,eax; mov edx,[ecx]; ..`) while the plain form copies straight from `eax` (0x004C29D0) | Copy construction from a derived object: `math::Vector local = *spin;` (the vector has no declared copy constructor), not assignment. |
| A product of floats in an order no operand swap produces (0x0069E970) | Parentheses: `(t * (a / b)) / a * w` compiles differently from the same expression without the outer pair. |
| A member of an object two pointers away loaded with the object in `ecx` (`mov ecx,[eax+0x50]; mov eax,[ecx+0xb8]`) where a plain field read uses `eax` twice (0x0040D150) | An **inline accessor** on that object: `GetOwner()->GetKey()`, not `GetOwner()->m_Key`. |
| A local array's stack slot shared between two exclusive branches (0x00563860) | Both arrays live in **inline functions** (here a `Heading(v)` helper and the expanded "get angles"); two arrays declared directly in the two branches get their own slots. |
| A getter called before the addresses of its call's arguments are formed (0x00563860) | The result is taken into a **local first** (`Gun* gun = c->GetGun(); gun->Limit(&h, &v);`); the chained form evaluates the arguments first. |
| A clamp that compares the value with the low bound first, then the high bound in each arm, and keeps a member value in memory (0x00564150) | `template <class T> T Clamp(const T& value, const T& low, const T& high) { return (value >= low && value <= high) ? value : (value > high ? high : low); }`: the value by reference, one conditional expression. |
| An inlined vector length whose x87 code is the standalone function's (`fsqrt; fstp st(3); fstp st(0); fstp st(0)`) (0x00563D30, 0x005645E0) | `<math.h>`'s `sqrtf(x*x + y*y + z*z)`; `(float)sqrt(...)` gives the same bytes only out of line. |
| Statics read from memory with the code around them scheduled differently from an `extern` (0x0060A5B0) | **File-scope `static` variables with their initial values** in the same file (`static int step = 25;`), named `DAT_XXXXXXXX` so the checker ties them. |
| A 12-byte stack temporary zeroed and never read in a constructor (0x005710A0) | A member built from a vector temporary through an inline converting constructor: `m_Position(math::Vector(0.f, 0.f, 0.f))`. |
| A guarded static's value stored as an already-folded float (`or [guard],1; mov [static],0x420BA058`) (0x005636F0, 0x00563860) | A real **function `static const float s = DegreesToRadians(2000.0f);`**; each one in its own block when two have the same value. |
| `fld x; fcomp 0; test ah,5; jnp` to the store of the limit, then `fld x; fstp x` on the other path (0x00565060) | An inline "larger of" written `a < b ? b : a` with `const T&` parameters and a by-value result, called as `x = Larger(x, 0.0f)`. "Smaller of" is `a < b ? a : b`. |
| Degrees-to-radians constants one bit away from `x * (π/180)` (0x00564FA0) | `degrees * 3.14159265f / 180.0f`: the compiler folds the two steps the way the game's inline helper does. |
| Two byte stores of 0xFF written as two immediates, not through one `mov al, 0xFF` (0x006A3000) | The two members have **different types**: `signed char a = -1; unsigned char b = 0xFF;`. Same type, and the compiler shares the register. |
| A list walk that keeps `je`/`xor reg,reg`/`jmp`/`test reg,reg` for the next entry instead of jumping straight back (0x006F5B70) | The next entry goes through a **local**: `Entry* next = entry->Next(); entry = next;`, with `Next()` an inline `m_Next ? (Entry*)((char*)m_Next - 4) : 0`. |
| Two float arguments pushed through registers and also stored to two dead locals, before a call on a global object (0x006F90F0) | An **inline wrapper with float parameters** (`inline float Random(float low, float high) { return g->f(low, high); }`) called with locals read high-first: `Data* d = m_Data; float high = d->m_High; float low = d->m_Low; Voice* v = player->m_Voice; v->m_Value = Random(low, high);`. |
| A constructor whose **vtable store sits in the middle** of its member stores (0x0069CDF0, 0x006ACA20) | Under `/G7` the vtable store slides down past the plain assignments of the body and **stops where the first inlined call begins**. So the stores after it belong to a member's inline function (`m_Field10.Clear();`), the ones before it are plain `m_x = 0;` lines of the body. |
| The vtable store **first**, before `xor eax,eax` and the member stores (0x006F6020, 0x006A3490) | The first member set is a **member with its own inline constructor** (`Pair m_Field28;` with `Pair(int a, int b)`, or a three-value array class). |
| The vtable store **last**, after every member store and after an immediate store such as `-1` (0x006A4CD0) | The stores belong to a **class in between** whose constructor is inline: `class Skinned : public Base { Skinned(a, b) : m_x(0), ... {} };` `class SkinnedOptimized : public Skinned { SkinnedOptimized(a, b); };`. Its own vtable store is dropped as dead. |
| `delete entry` that calls the member's destructor by address and then a free function, not the entry's own destructor (0x006ED6A0) | Written out: `entry->m_Event.sub_006F5C50(); sub_006F5CC0(entry);`. A class with an implicit destructor gets a call to that destructor instead. |
| **A pointer chain kept in ECX** (`mov ecx,[ecx+0x5C]; mov edx,[esp+4]; mov ecx,[ecx+0x0C]; mov eax,[ecx]; ... call [eax+0x1C]`), open puzzle 3 above (0x00478EE0, 0x005313F0, 0x005616B0) | The call sits in an **inline member function of the object the first pointer leads to**: `struct Material { Shader* m_Shader; void SetFade(int f) { m_Shader->vfunc_07('FADE', f); } };` and the function says `m_Field5C->SetFade(fade);`. An inline getter that only returns the next pointer does not do it; the inline has to make the call. |
| `xor eax,eax` (or `or eax,-1`) **before** the null tests, and one exit (0x00401AE0, 0x004D1850) | A **result variable** set first: `int result = 0; if (p && n >= 0) result = p->f(n); return result;`. `return 0;` after the `if` tests first and clears later. |
| `mov [esp+4], edx` storing an argument back into its own slot before a tail jump (0x00401AE0) | The argument is a **one-word struct passed by value** and passed on by value: `struct Index { int m_Value; }; f(Index i) { ... return p->g(i); }`. |
| `call X; lea ecx,[eax+0x1B0]; jmp Y` where the plain form gives `mov ecx,eax; add ecx,0x1B0` (0x005115E0) | The object goes through a **local** first: `Owner* owner = Find(); return owner->m_Part.Ask();`. |
| `push 0` above a branch whose arms are `f(dynamic_cast<T*>(Find(n, 0)))` and `f(0)` (0x00561500) | The two arms really do start with the same push (Find's second argument, and the null argument); nothing special in the source. Read the look-up's argument count off the `add esp` after `___RTDynamicCast`: 0x1C is seven words, two of them the look-up's. |
| A count of things in a list of lists that loads the outer end first and re-reads the begin for the loop (Xbox 0x0025A7E0, PC 0x00683600) | The outer count is a **local**: `unsigned int count = m_End - m_Begin; for (unsigned int i = 0; i < count; i++) total += m_Begin[i].m_End - m_Begin[i].m_Begin;` with an `int` total and no inline `Count()`. |
| A loop over one of the game's small pointer lists (`{items, ?, short count}`) that sign-extends the index for every access (`movsx ecx, di; mov esi,[edx+ecx*4]`) (0x0042D620, 0x0042CE00, 0x0042F2F0, 0x0042ECE0, 0x0042D7A0) | The list's element access is an **inline function taking a `short`** (`T*& At(short i) const { return m_Items[i]; }`), the loop variable is an `int`, and the list is read through its global every time. The count decides the opening: `int count = list->m_Count;` gives `movsx eax, word ptr [eax+8]`, `short count = list->Count();` (an inline returning `short`) gives `mov cx,[edx+8]; movsx ecx,cx`, and `i < list->m_Count` in the loop test gives `cmp word ptr [ecx+8], di` the first time round. |
| `mov eax,[g]; cmp eax,ebp; jne found` twice in a row, the second at the top of a counted loop (0x0042F2F0) | An `if (!g)` around a `for` whose body starts `if (g) break;`. |
| A function that calls itself last and comes out as `mov eax,[esp+4]; mov [esp+4],eax; jmp <its own start>`, where writing `return Self(next);` gives a loop (0x0042C540, 0x0042C580) | The call's result is **assigned to the result variable and that is returned**: `if (state == 0 && next < 0xFF) { state = Self(next); } return state;`. |
| A loop that passes two arguments on: one kept in a register, the other loaded from its stack slot every time round (0x0042C620) | The reloaded one is **a byte** (`unsigned char`, `bool`): a byte argument is pushed from its slot as a whole word. It tells you the width of an argument the callee only reads the low byte of. |
| `add eax, 0xFFFF` then `movzx ecx, ax` (0x006E1700, 0x006E1680) | A **16-bit variable** counted down: `unsigned short index = m_Packed; ... index -= 1;` (or the `unsigned short` parameter itself). `(unsigned short)(m_Packed - 1)` gives `add eax, -1`. |
| `shr eax,1` followed by three `add eax,eax`, where `(x >> 1) << 3` merges into `and al,0xFE; shl` (0x006E1700) | A shift, then a **multiplication**: `(x >> 1) * 8`. |
| Zero stored as `xor ecx,ecx; mov [eax],cx` in the branch where the parameter in `edx` is already known to be zero (0x006E16D0, 0x006E1750) | The value goes through **a local of the member's type**: `unsigned short packed; if (value == 0) packed = 0; else packed = ...; m_Packed = packed;`. Assigning the member in both arms stores `dx`. |
| A constructor with a base that has a destructor, and no exception frame where the original has one (0x0042DBE0) | The functions it calls were declared `extern "C"`: under `/EHsc` those cannot throw, so no frame is made. Declare them with C++ linkage. |
| `mov eax, ecx` first and `eax` still holding it at the `ret`, with the zero register and the loop counter in `ecx` (0x0042E830) | It is a **constructor** (it returns the object). Members set in asm order that is not declaration order can still be a member-initialiser list. |
| A search loop whose "not found" answer is placed after the "found" return, with the empty-list case jumping straight to it (0x0042C690) | The loop **breaks** and the answer is chosen after it: `if (found) return value; return -2.0f;`. A `return` inside the loop puts the two tails the other way round. |
| Text appended with the source read as `[from - length + i]` (`sub ebx, ecx` before the loop) (0x006DEA00) | `int i = strlen(to); from -= i; while (from[i] != 0 && i < size - 1) { to[i] = from[i]; i++; }`. |
| A `core::` destructor or a function with `new` around 0x006DC000..0x006E0000 with **no exception frame** where the usual flags give one (0x006DE6C0, 0x006DE310) | Like the Pure3D row above, the unit was built **without `/EHsc`**: put `--flags '/O2 /Ot /Oy /G7 /Gd /GR /Zp4'` on the `// verify:` line. |
| `cmp eax,4; sete al; ret` where `return button == 4;` gives `xor ecx,ecx; cmp; sete cl; mov al,cl` (0x006DED30, 0x006DE7A0) | `return button == 4 ? true : false;`, or the comparison kept in a `bool` local first. |
| A loop whose "return false" block sits right after the loop and before a long tail that the loop jumps into (0x006DE7A0) | The loop **breaks** to that tail (`if (p == '*') break;` ... `if (p == 0) return ...;` then the tail) instead of holding the tail inside an `if` in the loop. |
| A list append with no test of the list's head, straight after the object is set up (0x006DF220), next to a twin that has the test (0x006DF190) | Both call the same inline append; here the head was set to zero just before with nothing in between, so the test folds away. Write the zeroing and the inline call; do not write the stores by hand. |

## Probing the compiler itself, and a permuter (December 2026)

Everything here comes from what cl 13.10.3052 prints and produces. Nothing takes the compiler apart: its
licence restricts that, and its output is all a match needs.

### Switches: what 13.10.3052 has

| Switch | What it does here |
|---|---|
| `/FAcs /Fa<file>.cod` | **The most useful one.** An assembly listing with each source line printed above the instructions it became, with the bytes. When a near miss has the wrong order, this shows which line of yours produced which instruction. Documented, and it changes nothing in the code. |
| `/Bd` | Prints the commands `cl` passes to its two halves. It shows what `/O2` is: `-Og -Oi -Ot -Oy -GF -Gs` to the front end (`c1xx.dll`), `-Ob2 -Gy -Gs4096` to the code generator (`c2.dll`). |
| `/Bv`, `/Bt` | The version of every part (all 13.10.3052, `link` 7.10.3052) and how long each took. |
| `/d1reportSingleClassLayout<Class>`, `/d1reportAllClassLayout` | **Not in this compiler** (error C1007). The class-layout printout came later. Class layouts still have to be read from the code. |
| `/d1<name>`, `/d2<name>` | An option the front end (`d1`) or code generator (`d2`) doesn't have stops with `fatal error C1007: unrecognized flag`, so a guess can be tested in a second. Accepted with no visible effect: `/d1PP`, `/d1Binl`, `/d2Ob2`. Refused: `/d1keepComments`, `/d1nodatetime`, `/d1reportTime`, `/d1templateStats`, `/d2Zi+`, `/d2cgsummary`, `/d2noftol3`, `/d2SSAOptimizer-`, `/d2FH4`, `/d2epilogunwind`, `/d2Qvec-report`. |

The register choices below do not come from switches: `/O1`, `/Ox`, `/G5`, `/G6`, `/G7` and `/Ob0` all give
the same registers for the same source. When a near miss differs only in registers, change the source.

### Idioms found on the small PC functions (December 2026)

| What the original shows | What the source was |
|---|---|
| The arguments go into `eax` and `edx`, never `ecx`, and nothing loads `ecx` before a call (0x0055BDB0, 0x004950C0, 0x005185C0) | **`this` passed straight through**: the function is a member, and the call is to another member of the same object (`return sub_0055BA40(&a2, 1, a1, a2) > 0;` inside the class). `ecx` holds `this` the whole time, so the compiler can't use it. A free `__stdcall` function with the same body compiles to `ecx`, and so does a member that calls a free function. No compiler switch changes this. |
| The same, and the portal's starter did not find it | Fixed in December 2026: the starter's `this`-handed-on reading used to give up when `ecx` was written anywhere in the function; it now only looks above the call. `packet`, **Match the easy ones** and the workbench's starter all get it. A scan of the 280 open PC functions of that shape (up to 400 bytes) matched three more from the starter alone: 0x0040EFA0, 0x00541560 and 0x0068B510. |
| A register other than `ecx` for the first value in a function that has no reason to avoid `ecx` (0x004AEDF0) | A member function whose `this` is unused. Same idea, weaker: try it when the one above doesn't fit. |
| `fld [param]; fmul [constant]` where yours loads the constant first (0x0054C020, 0x004AC050, 0x004CC6B0) | The constant is a **literal** (`41.0f`, `0.1f`, km/h to m/s `0.27777779f`, degrees to radians `0.017453292f`), not an `extern` variable at its address. |
| A constructor whose member stores come **after** the vtable store (0x004CC830, 0x004DB640, 0x00528420) | Those members are a small struct with its **own inline constructor** (`Vector(0, 1, 0)`, an identity quaternion, four zeroed words). Plain assignments are moved above the vtable store. |
| Three zero stores in the order z, y, x (0x004DB710, 0x006C8030) | `x = y = z = 0.0f;`: a chained assignment stores the rightmost first. Separate statements store in order. |
| `fcom; ...; mov [x], ...` that stores the value it already had (0x004E6AD0, 0x004CD230) | A conditional that assigns the member to itself: `m_v = (1.0f < m_v) ? m_v : 1.0f;`. `if (m_v <= 1.0f) m_v = 1.0f;` drops the self-store. |
| `new (heap) T(this)` with no exception frame (0x0057DCE0) | The placement `operator new(size, heap)` has **no matching `operator delete`** declared. Declaring one, even empty, adds the frame. |
| `dynamic_cast` of a looked-up handle with the look-up called first and one `add esp, 0x1c` (0x0050C2D0, 0x0050C2A0) | The looked-up pointer goes into a local (or an inline template helper) before the cast. Written inside the cast, the cast's own arguments are pushed first. |
| `and edx, 0xf; cmp dl, 1` on a 4-bit field where yours shifts or masks differently (0x0049ACB0) | A **signed** bit-field (`int m_Kind : 4`), compared as `1 == x->m_Kind`. The order of the two sides changed the bytes too; the permuter found both. |
| A constant kept in a register (`or ebp, -1` for two `-1` stores) loaded **just before its first use**, where yours loads it many stores earlier (0x00573870, the last 64 bytes of a 1,059-byte constructor) | The members from that first use on are **one sub-object with its own inline constructor** (`struct Field40C { ...; Field40C() : a(0), b(0), c(0xFFFFFFFF), d(-1.0f), e(-1) {} };`). As plain members of the class, the compiler hoists the load to the top of the straight run of stores. Try the groupings around the first use: here +0x40C..+0x418 gave 1059/1059, +0x410..+0x418 gave 1044 and +0x408..+0x418 gave 1050. |
| Every byte matches but check says an address in the exception frame `could not be tied` (0x00573870) | A destructor called from an unwind step belongs to a class with a plain name. Name that class for the destructor's address (`Class_00571570` for the base whose destructor the first unwind step jumps to) and say in a comment what the type information calls it. |
| A bitset loop that clears words with `mov [p], 0` in a counted loop (0x004A17C0) | A plain `for` over the words; MSVC 7.1 does not turn it into `rep stosd`. |

### What stops a final call from becoming a jump (probed, December 2026)

A function whose last statement is a call normally ends in `jmp callee`. Fourteen variants of one function
(0x004F1DF0's shape: `f(a, b, c)->g();` as the last statement) were compiled to see what keeps the `call`:

| Variant | Ending |
|---|---|
| callee returns `void`, `int`, `__int64`, a pointer; caller returns the same type; callee virtual; call through an inline wrapper; the address of a parameter taken earlier | `jmp` |
| callee returns `float` or `double` and the caller is `void` | `call; fstp st(0); ret` |
| callee returns `bool`/`char`, caller returns `int` | `call; movzx eax, al; ret` |
| callee returns a struct by value | `call; add esp, 8; ret` |
| a local object with a destructor, or a `try` block | the frame's epilogue after the call |

None of these gives a bare `call; ret`, and neither does `/GL`. The answer for 0x004F1DF0 was simpler,
and it is the rule to remember: **a call cannot become a jump when the callee pops more stack arguments
than the caller received.** The three pushes above the first call belonged to the *second* call: the code
was `sub_00430570()->sub_004310C0(0xD8, on != 0, 0)`, a member function taking three arguments (it returns
with `ret 0xC`), called on the object a no-argument function returns. Read as `f(0xD8, on, 0)->g()` it
matched 44 of 45 bytes.

**Before writing a call, look up what it calls.** When the callee is already matched, its verified C++ in
`reports/verified_registry.json` says how many arguments it takes, whether it is a member function and what
it returns (`python portal/agent.py packet` prints its code when you ask for the callee's address). Four
near misses were wrong only in that: 0x004F1DF0 (44/45), 0x004EF680 (4/30: the last callee takes no
argument), 0x00491E50 (7/33: the same) and 0x005DCB40 (36/49: the callee is a member function of the object
at +0xC, not a free function).

**The starter now does that look-up itself** (December 2026): two more readings (`synthesize(use_shapes=True)`,
`starter_synth.callee_shape`) read each matched callee's definition from the registry. A jump to a matched
function hands on as many arguments as that function takes, instead of all of the caller's, and a call to a
function matched as a member, made with `ecx` as it came in, is written as a call on `this`. 0x004EF680 and
0x00491E50 match from the starter as it is. Measured on the 4,084 open PC functions of up to 300 bytes: the
new readings differ from the old ones for 242 of them, and four of those match outright (0x006429B0,
0x00642CC0, 0x0062F280 and 0x007011F0). In a sample of 14 of the rest, two came closer (one from 15 to 64 of
71 bytes), six were the same and six were further off, which costs nothing: the closest reading is the
one kept. A callee that is not matched, is variadic, or takes a `double`,
an `__int64` or an object by value is left to the old readings.

The `/GL` check itself (portal/tools/ltcg_verify.py) needs the `pefile` package, now in
`portal/requirements.txt`. It runs on Windows, and on Linux under Wine: `apt install wine wine32:i386`
(with the i386 architecture added), then `SCARFACE_USE_WINE=1`. Under wibo 1.2.0 the 2003 linker stops at
`lstrcmpiA`. Wine 9.0, like wibo, fails at once with "free(): invalid pointer" when `TMPDIR` is set: unset it.

### Functions that take an argument in a register

Worked out on 13 December 2026. The script commands getWord (0x00493800), getField (0x004938E0) and
getRecord (0x004939C0) each do this:

```
push  atoi(argv[2])
push  argv[1]
mov   edx, <the separators>      ; a third argument, in a register
call  0x00493510
add   esp, 0xC                   ; two arguments on the stack, plus atoi's
```

and 0x00493510 uses `edx` without ever being given it on the stack. No calling convention a programmer
can write does that. The compiler does it by itself for a function with internal linkage: nothing outside
the file can call a `static` function, so it has no convention to keep, and a value the callers have ready
in a register stays there. It needs nothing special: the ordinary flags, under wibo or on Windows.

```cpp
static __declspec(noinline) const char* sub_00493510(const char* s, int index, const char* sep)
{
    const char* start;
    unsigned len;
    sub_004C0DB0(s, index, sep, &start, &len);
    if (len == 0)
        return DAT_0072FC64;
    char* buf = sub_0048AA00(len + 1);
    strncpy(buf, start, len);
    buf[len] = 0;
    return buf;
}

extern "C" const char* __cdecl sub_00493800(int a1, int argc, const char** argv)
{
    const char* a2 = argv[2];
    return sub_00493510(argv[1], atoi(a2), DAT_0073A264);
}
```

All four match byte for byte from this one file (the callee with `--match 'sub_00493510@'`).

What to know when writing one:

* **The caller** needs the callee's real body above it: which register an argument lands in comes from
  the callee's code. `__declspec(noinline)` keeps it a call. Never write `__fastcall`.
* **The callee** needs a caller below it in the same file: a `static` function nobody calls is not
  compiled at all. One real caller was enough here; when a register differs, add the game's other callers.
* How many arguments travel in registers is the compiler's choice: 0x00493510 gets one of its three in
  `edx`; a small test helper gets all three (`ecx`, `edx`, `eax`) and is reached with a jump.
* So a callee and its callers are one piece of work. Match the callee first, then every caller reuses
  its body.
* Others had found the caller half already: 22 matched functions call such a callee, each with a
  `static __declspec(noinline)` copy of it. For 28 open functions a body is therefore already in the
  registry, inside a matched caller's file. Most are stand-ins that only give the caller its shape, but
  0x004E4950 matches as it stands (from 0x004E52A0's file) and 0x004E6FC0 is 116 of 122 bytes.
* **How many:** 113 open PC functions read a register they were not given the usual way (a few of them
  are the C runtime's own helpers, which do it by design), and 102 more open functions call one: about
  213 functions and 115 KB, 6% of the code still open.
* **Whole-program builds** (`--flags "... /GL"`) give the same registers to a function that is not
  `static`, when nothing outside the program calls it. The check builds the function under test as the
  program's root first; when that does not match and the file has other functions, it builds once more
  from those, so the function is only what they call ("built as a function only the file's other
  functions call"). Use it for what `static` cannot say, such as a class's member; for a plain function,
  `static` is simpler and runs everywhere.
* Neither changes anything else about a function: a near miss that is about the order of instructions,
  or a register inside one function, is not helped.

### Reading a float comparison off the bytes

Measured on 13 December 2026 by compiling every operator in four uses (an `if` with a store, `if`/`else`,
an early return, a value picked with `?:`) and five pairs of operands: 120 compiles, no exceptions. After
`fnstsw ax` the mask and the jump say which operator the source had:

| The source has | Jump over the body when it is false | Jump away when it is true (`if (x) return;`, the left side of `\|\|`) |
| :--- | :--- | :--- |
| `a < b` | `test ah, 5` / `jp` | `test ah, 5` / `jnp` |
| `a <= b` | `test ah, 0x41` / `jp` | `test ah, 0x41` / `jnp` |
| `a > b` | `test ah, 0x41` / `jne` | `test ah, 0x41` / `je` |
| `a >= b` | `test ah, 1` / `jne` | `test ah, 1` / `je` |
| `a == b` | `fucompp`, `test ah, 0x44` / `jp` | `test ah, 0x44` / `jnp` |
| `a != b` | `fucompp`, `test ah, 0x44` / `jnp` | `test ah, 0x44` / `jp` |

* **The left side is the one loaded.** `fld a` then `fcomp b`: the compiler does not swap the two to suit
  itself, so `a < b` and `b > a` are different bytes, and so are `a < b` and `!(a >= b)`. (`==` and `!=` load
  both, the right side first, then `fucompp`.)
* The exception is a value picked between two things already on the float stack (an inline minimum or
  maximum): there the one that stays loaded can come first. Read the mask and the jump, then see which value
  is kept on each path.
* `==` or `!=` against a constant other than zero is not a float compare at all: `cmp dword ptr [mem],
  0x41200000` with `jne` or `je`.
* This is how 0x0054C6E0 went from 207 to 538 of 538 bytes. Its inline maximum is "first less than second,
  then the second, else the first" (`test ah, 5` / `jp` on the first), and its inline clamp tests "at or
  above the low end and at or below the high end" (`test ah, 1` / `jne`, then `test ah, 0x41` / `jnp`) before
  it picks "above the high end, then the high end, else the low end". Written with `>` and `<` the other way
  round, the same clamp is 331 bytes away.

### When two locals share stack space

A function's frame can be smaller than its locals add up to: the compiler puts two of them in the same
slot. Measured the same day with two address-taken vectors (12 bytes each):

| Where the two are | Frame |
| :--- | ---: |
| the same block, one after the other | 24 |
| two sibling blocks, `{ a } { b }` | **12** |
| each in its own inline function | **12** |
| two temporaries | **12** |
| one in a nested block, the other in the block around it (either order) | 24 |
| one in an inline function, the other in the caller | 24 |
| a temporary and a named local | 24 |

So a slot is shared only between two things that are both out of the function's own scope: two sibling
blocks, the locals of two different expanded functions, or two temporaries. A local of the function itself
never shares, however short its life.

Use it backwards. When the game's frame is one local smaller than yours, two of your locals belong in
sibling blocks or in two helpers that are expanded in place. 0x0054EAD0 was 406 of 417 bytes with a frame
of 0x28 against the game's 0x1C: the closest point and the test vector share +0x14 in the game. With the
part that finds the closest point in one `__forceinline` member and the part that tells which side the
heading is on in another, it matches. (A member defined in the class is not always expanded; when the
bytes show no call, write `__forceinline`.)

### When the stack is cleaned up after a call

The caller of a `__cdecl` function takes the arguments off the stack (`add esp, N`), and the compiler
often waits and does several calls' worth at once. Where it waits says how the source was written.
Measured on 13 December 2026:

| The source | What comes out |
| :--- | :--- |
| `v2(x, 1); v2(x, 2); v2(x, 3);` | three calls, then one `add esp, 0x18` |
| `int r = a2(x, 1); v2(r, 2);` (the result in a local, used in the next statement) | two calls, then one `add esp, 0x10` |
| `v2(a2(x, 1), 2);` (the call inside the other call's arguments) | `call; add esp, 8; call; add esp, 8` |
| a `__cdecl` call, then a member call | cleaned up before the member call |
| a `__cdecl` call, then an `if` or a loop | cleaned up before the branch |

So one `add esp` after two calls where the first feeds the second means two statements with a local
between them, and an `add esp` between them means one nested expression.

### Two arms that end the same way are given one ending

When both arms of an `if` or a `?:` end in the same instructions, the compiler keeps one copy after the
join, and lifts an instruction both arms start with above the branch. The sign in the bytes: something
pushed before the conditional jump that neither arm seems to own yet, two short arms, and one long shared
tail. The source has the whole tail in each arm, usually because each arm calls an inline helper that ends
the same way.

0x0056A580 (the script command `CameraManager::Request_ObjectControl`) finds an object by number or by
name and casts it. Written as one lookup picked with `?:` and one cast after it, it stayed at 59 of 78
bytes whatever was tried: the cleanup came out as `add esp, 8` and `add esp, 0x14` where the game has one
`add esp, 0x1C`. Written as two inline helpers, one that looks up by number and casts and one that looks
up by name and casts, with `?:` choosing between them, it matches: each arm then holds a lookup and a
cast in one statement, the two casts are identical, and the compiler folds them into one.

### /G6 or /G7: one more way to tell

Comparing two values that are both on the float stack, `/G7` pops both in the compare (`fcompp`) and `/G6`
compares, reads the flags and pops afterwards (`fcomp st(1)`, `fnstsw ax`, `fstp st(0)`), two bytes longer.
Seen in all eleven variants of 0x0054CD70 that were compiled both ways. A helper that compiles your file
for a side-by-side view must use the flag the checker settled on, or it shows differences that are not
there.

### A store to a global holds later reads back, unless the global is file-local

Between two calls the compiler moves an integer instruction that is ready up into the wait behind a slow
float instruction (`fmul`, `fcos`). One thing stops it: a read through a pointer never moves above a store
it might overlap. A store to an ordinary global might overlap anything. A store to a `static` global whose
address is taken nowhere in the file cannot, and the read moves past it.

Found on 13 December 2026 from 0x0040B2C0 and its twin 0x0040B270, which store two angles and their
cosines. The game reads the second text and pushes it before the first angle is stored. About 200
compiles, `/G6` and `/G7` always agreeing:

| The four floats are declared | Where `mov ecx,[esi+8]; push ecx` lands |
| :--- | :--- |
| `extern`, `extern "C"`, defined without `static`, in an unnamed namespace, static members of a class | after the stores (50 of 68 bytes) |
| `static` at file level, or members of one `static` struct object | right after `fmul`, above the stores: **the game** |
| `static`, but `&` taken of one anywhere in the file, or one passed by reference | below the store of that one |
| elements of a `static` array | after the stores (an array counts as address-taken) |

It holds for integer stores as well as float ones. So when your instructions are the game's but a read
or a push sits on the wrong side of a store to a global, declare that global `static` in the file
(`static float DAT_007B8FE8;`). The checker still ties a static `DAT_` variable to its address: swapping
two of the names makes the check fail.

**Which register a value that is read and pushed at once goes in** says where it was written:

| The source | Register |
| :--- | :--- |
| the read written inside the call, `f(argv[2])` | a scratch register: `eax` for the first call, `ecx` for the second |
| a named local of any type, or the parameter of an inline helper | the callee-saved register the pointer was in (`mov esi,[esi+8]`), when the pointer is not needed again |
| a named local while the pointer is still needed | scratch, but `eax` |

`eax` and then `ecx` means both reads are written inside their calls in the function's own body: no
locals, no inline helper taking the text.

Every table in the sections above is checked by `portal/tests/test_compiler_facts.py`, which compiles
each case again wherever the compiler can run.

### Tools

`python portal/scripts/listing.py work/pc_XXXXXXXX.cpp` prints the compiler's own listing for the target
function: each line of your C++ above the instructions it became, with a `*` where the game's byte differs.

### The permuter

`python portal/scripts/permute.py work/pc_XXXXXXXX.cpp` tries small rewrites of a near miss and keeps whatever
the project's own check scores at least as well, like the N64 projects' decomp-permuter. It swaps
neighbouring statements and the two sides of `+ * & | == !=`, flips comparisons, changes types within a
family (`int`/`unsigned`, `char`/`bool`, ...), rewrites increments, inverts `if`/`return` pairs and `?:`,
pulls a returned expression into a local, toggles `const`, turns `return c ? x : y` into an `if` and back,
chains or unchains assignments (`a = b = 0`), regroups sums, takes the left side of a comparison into a local, and turns a `__stdcall` function into a member
together with the functions it calls (the `this` pass-through above). It found 0x0055BDB0 from 30/34 in ten
tries. It writes the best version to `work/<name>.perm.cpp` and never records anything: read the result,
tidy it, then `check` and `keep` it as usual. `-n` sets the number of tries, `--seed` makes a run
repeatable, `--match` and `--flags` work as for `agent.py check`.
