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
| float terms summed in the order z, y, x | For operands at **fixed places** (globals, fields of one local object, struct parameters passed by value) the source says `x + y + z`: the sum is worked out right to left, so write the terms in the reverse of the order you read them (0x004BF8A0). **Through pointers and references the order in the source does not show**: all six orders of a dot product's terms give the same bytes, so do not spend builds on it (measured 13 December 2026, see "Float math: reading the expression off the bytes"). |

## Objects, constructors and destructors

| The game has | The source is |
| :--- | :--- |
| `mov ecx,[global]; mov eax,[ecx+4] ..` (the global pointer loaded into ECX, not EAX) | The work is an **inline member** of the pointed-to class: `return g_list->Back();` |
| the vtable store **before** the member work, in a constructor or destructor written with plain stores | Put the member work in an inline member or inline template: `m_Block.Clear();` or `Release(m_Object);` with `template <class T> inline void Release(T*& p) { if (p) { p->vfunc_01(); p = 0; } }`. Plain stores get moved around the vtable store. |
| `je` skipping only the call, the clear always done | `if (p) p->vfunc_01(); p = 0;` |
| `mov ecx,[g]; test ecx,ecx; je; push esi; mov esi,ecx; call dtor; push esi; call free` | An inline `void Delete() { Destroy(); Free(this); }` member, used as `if (g) { g->Delete(); g = 0; }` |
| three `mov reg,[a+k]; mov [b+k],reg` pairs in a row | A 12-byte vector struct copied whole. Between two pointers the compiler's own copy and a hand-written `operator=` give the same three pairs, so try the plain struct first; they differ only where "The compiler's own copy against a hand-written one" says (a member copied out, two copies in a row, passing by value). A member copied out through a pointer (`*out = m_Pos;`) is not "between two pointers": the compiler's copy takes `lea eax,[esi+N]` first, a hand-written `operator=` reads the member at its offsets (0x0040CB30). More than six pairs in a row is never the compiler's block copy. |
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

## The research swarm (15 December 2026)

Ten studies of cl 13.10.3052 ran side by side on 15 December 2026: a census of where the starters stop, over
two lists of 887 open PC functions each, and eight studies of one subject each. All compiles used
`/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4` unless a row says otherwise. Every row names the game functions it
rests on; an address with no score after it was matched (`agent.py check` printed MATCH) with that spelling.
Rows marked "(compiles)" rest on test compiles only. Several rows below correct older text in this file;
each corrected place points back here.

### The census: what the starters get wrong first

For each of the 1,774 functions the starter was built as `agent.py packet` builds it (every reading, both
flag rows, the best kept) and the first differing block of instructions was named. "Bytes blocked" is the
function's size less the bytes the check found in place.

| Class of the first difference | Functions | Bytes blocked | Share |
| :--- | ---: | ---: | ---: |
| stack layout: frame size, a frame against none, slot offsets, the saved-register set, an aligned frame | 575 | 335,948 | 40.2% |
| exception frame: the game has one and the rebuild none, or both have one with another set-up or table | 373 | 249,865 | 29.9% |
| float/x87 | 160 | 70,175 | 8.4% |
| a missing or extra instruction | 225 | 61,481 | 7.4% |
| the starter does not compile | 70 | 46,179 | 5.5% |
| structural (another branch shape or layout) | 132 | 25,817 | 3.1% |
| instruction order | 88 | 19,961 | 2.4% |
| register choice | 82 | 17,272 | 2.1% |
| other: byte/word/dword width, `setcc` against a jump, call against jump, a wrong constant or callee | 26 | 5,985 | 0.7% |
| switch or jump table | 11 | 3,657 | 0.4% |
| matched (by the starter, or by hand during the census) | 32 | 0 | |
| **total** | 1,774 | 836,340 | |

The two halves were classed by two scripts that draw some lines differently (one counts a different set of
saved registers as a frame difference, the other as register choice; one splits exception frames more
finely). The table puts the saved-register set under the frame; read its first two rows together.

What the missing exception frames hold, in one half of the list (`reports/eh_frames_pc.json`):

| Objects in the game's frame | Functions | Bytes blocked |
| :--- | ---: | ---: |
| function-local statics only | 53 | 42,305 |
| locals with destructors only | 35 | 36,373 |
| locals and statics | 6 | 10,940 |
| `pointer` (a base or member with a destructor, in a constructor) | 21 | 9,089 |
| others (`delete`, mixed) | 24 | 14,075 |

What it means. Seven tenths of the bytes the starters miss sit behind a first difference in the prologue:
the frame's size or the exception frame. Either one puts every later `[esp+N]` off, so `matched_bytes` stays
near 0 however close the body is. In 274 functions the game has an exception frame and the starter declares
no object with a destructor at all, although it prints the note that a frame is there. Where only the frame
size differs, the starter's frame is nearly always the smaller one (139 of 173 in one half, 211 of 256 in the
other): temporaries, spills and by-value structs it folded into registers. The near misses (70% of the bytes
in place, or 0.95 instruction similarity with registers masked) hold only 2.8% of the blocked bytes. So the
lever is the starter, not the near misses: declare the objects the frame record names (locals, `new T`,
members and bases of constructors, statics of the right type), and size the frame from the game's `[esp+N]`
slots. With the frame masked, the next first differences spread out: exception frame 24%, float 14.5%,
instruction order 13.9%, structural 12.2%, frame slots 11.8%, a missing instruction 11.5%, registers 5.5%
(one half, by function size).

### Frames and exception frames

| The bytes show | The source has | Evidence |
| :--- | :--- | :--- |
| `push -1; mov eax,fs:[0]; push stub` (a third set-up order, besides `push -1; push stub; mov eax,fs:[0]` and `mov eax,fs:[0]` first) on a `sub esp` frame whose first block writes nothing to the frame | the first block pushes **all four** of EBX, EBP, ESI, EDI **and** copies ECX into one of them (`mov esi,ecx`): a member, or `__fastcall`, keeping `this` in a saved register. Fewer registers, or `this` only read from ECX, or a free function: `mov eax,fs:[0]` first. A first block that writes to the frame still gives `push -1; push stub` first | game: 26 of 26 with four registers and the copy, 257 of 257 others; frames with no locals: `fs` first, 169 of 169 |
| a frame over a page (`mov eax,N; call __chkstk`) | the same register scale, one step further: 0 to 2 saved registers, `mov eax,fs:[0]` first; 3 and `mov esi,ecx` (or a free function with 3 and an argument load), `push -1; mov eax,fs:[0]; push stub`; 4 and `mov esi,ecx`, `push -1; push stub; mov eax,fs:[0]`. Whether the first block writes to the frame does not matter here | 0x0046E420's set-up reproduced byte for byte (`int C::F(int x) { char b[6000]; .. }` with four live values) |
| `test byte ptr [g],1` (an immediate) as the **first instruction**, before `mov eax,fs:[0]`, then `or dword ptr [g],1` | an ordinary `static int s = f() + 1;` under `/G7`. The `mov eax,1; test [g],al` form of section 9 comes when the test sits after the set-up; lifted above the `fs:[0]` load, EAX is taken and the 1 stays an immediate | 0x004F7BA0 |
| a guard, a frame whose only objects are statics, and the starter's hand-written guard block | a real function-local static, typed from its store: `fstp dword ptr [s]` is `static float s = ...`, `mov [s],eax` an `int`. The checker ties a static and its guard by position, so `DAT_<s>` may stay its name | 0x004F7BA0; rewriting the guard blocks of 23 starters mechanically raised 18 (0x00535380 4 to 249/258, 0x005C8C00 6 to 335/369) |
| the static's address as the **first push** of a cdecl call, nothing stored after it (`push 0x3F5F66F3; push &s; S=0; call F; add esp,8`) | `static C s = F(0.87266463f);` where F returns C by value and C has a user-declared constructor (non-POD, so returned through memory, built straight into the static) | 0x004F8CA0 |
| a guarded static whose block calls a constructor, no `atexit`, the funclet clearing the bit | a static object of a class with an inline constructor that calls on and **no destructor**. A temporary of a class with a destructor passed by `const&` is built in a dead argument slot (funclet `lea ecx,[ebp+4]`) | 0x0056E350 |
| a local whose address is passed, stored in a dead argument's slot (`mov [esp+1Ch],eax`) | the local declared **inside a nested block** (`if (id != none) { T* x = ..; f(&x, 0, 0); }`); at function scope it gets a `push ecx` slot of its own | 0x0051D490 |
| `cmp; jne; xor eax,eax` and, with a frame, two full exits (`xor eax,eax` in one, `mov eax,esi` in the other) | `if (x == s) x = 0; return x;`: an assignment in the arm. `if (x == s) return 0; return x;` is if-converted (`sub/neg/sbb/and`), also with `goto`, `break` or an empty call in the arm | 0x0051D620 |
| an object's state going back to -1 right after one call | a block around that call: `{ Guard g(8); obj->vfunc_08(x, 0); }` | 0x00478070 |
| a frame around a base class copy constructor and member copies, a `test ebx,ebx; je` null check, no result | a construct helper, `new ((void*)p) T(v);`, with T's compiler-written copy constructor and an inline placement `operator new` | 0x004BAAD0 |
| the copy constructor called with a temporary's address, the temporary destroyed right after (three states) | `T local(Ref(T(a1, 1)));` with `inline const T& Ref(const T& x) { return x; }`. `T local(T(a1, 1))`, `= T(..)` and a cast are all elided | 0x004BCEE0: every byte, but its unwind entry is not tied (not accepted) |
| a frame bigger than the locals the code uses (0x28 where they add up to 0x18), stores to only some of its slots | one bigger struct local of which only two fields are written; cl keeps the whole struct's slot. The used fields' frame offsets give their offsets inside the struct | 0x0064AC70 (`struct { int a, b, adapter, deviceType, c, d; } info;`) |

The aligned frame (`push ebp; mov ebp,esp; and esp,-8`) for block fills and copies, measured exactly by
bisection (compiles). "Fill" is `T buf[N] = {0}` (`rep stosd`), "copy" a struct copied whole (`rep movsd`):

| The function | Fill: aligned from | Copy: aligned from |
| :--- | :--- | :--- |
| free, reads no stack parameter | `char[129]` / `int[33]` | 32 dwords (128 bytes) |
| the same, but reads a stack parameter anywhere | 2001 bytes | 500 dwords (2000 bytes) |
| a member using `this`, or `__fastcall` reading its ECX argument | `char[121]` | not measured |
| with a C++ exception frame | `char[121]` / `int[31]` | 32 dwords; 500 when a parameter is read |

A local with only a constructor changes nothing; other locals beside the array do not count; a loop that
only stores into the array never aligns (up to 400). The older "2000" rows of section 12 are the
parameter-read rows of this table.

The AI task family (function-local statics read from console variables) matched with one class layout,
that of 0x00510CD0: `call` right after `mov esi,ecx` with no ECX set is a **thiscall member**, not a
`__cdecl` free function; the console readers take a default argument 0 (`int a2 = 0`), which gives the
`push 0`/`push ebx` before the name; in a `bool` function `return a < s;` gives `mov eax,1`/`xor eax,eax`
and `result = a < s; return result;` gives `mov al,1`/`xor al,al`. Matched this way: 0x00512920,
0x00533630, 0x00535DE0, 0x004F8CA0, 0x004F7BA0, 0x0057C880, 0x0051D620, 0x00534CE0, 0x0050E130,
0x005326B0, 0x0052F460.

### Register arguments

The older count ("about 213 functions and 115 KB") is wrong. A scan for registers read on some path before
they are written counted four idioms as reads that are writes:

| Bytes | Why it is not a read |
| :--- | :--- |
| `or reg,0FFFFFFFFh` (`83 C8+r FF`) | the compiler's 3-byte `reg = -1`: the exception state -1 or a -1 result. 75 of the first 111 hits were this |
| `lea ebx,[ebx]`, `lea esp,[esp]`, `mov edi,edi` | `npad` filler before a loop |
| `mov bl,al` then `test bl,bl` | a byte register written whole |
| `or ax,0FFFFh` (`66 83 C8 FF`) | a `short` result of -1 (0x004BA880 is a plain thiscall returning `short`) |

With those fixed, 34 functions below 0x00650000 read EAX, EBX, EDX, ESI, EDI or EBP they were not given:
26 were matched and 8 open, of which the study matched 4 (0x00421700, 0x00421F40 and 0x00493740 among them,
and the caller 0x00421BA0). With their callers the whole family is about 12 callees and 20 callers, about
25 KB.

| The bytes show | The source has | Evidence |
| :--- | :--- | :--- |
| the same callee code under every caller; callers move values into its registers (`mov esi,eax` before the call) | nothing in the caller decides it: the **callee alone** sets its registers. Match the callee first, from its own code; put it and every caller in one file. Callers added later leave the callee byte for byte the same | 0x00421700 with 0x00421790, 0x00421BA0 |
| a parameter pushed while the others travel in registers | an argument travels in a register only when the callee keeps it in ESI, EDI or EBX (or uses it in EAX/ECX/EDX at the entry); a parameter the callee keeps in EBP is pushed | 0x00421700: a named `short` count takes BX, the value goes to EBP and is pushed |
| a pointer parameter arriving in ESI, not EDI | written in the callee's body, not its signature: `Entry* e = DAT[id]; e->Register(p);` gives p ESI; `DAT[id]->Register(p)` gives EDI (parameter order, copies, `const`, early returns: no change) | 0x00421700 |
| the result buffer in EBX and an import pointer in EBP (or the reverse) | the tail of a static callee: an early return, `if (i == 0 && *s == 0) return out; ...; return out;`, gives `out` EBX; one `if (i \|\| *s) { ..; } return out;` gives it EBP | 0x00493740 |
| a register argument never pushed by the callee | an argument the callee keeps in EBX/ESI/EDI and never writes costs it no save: it stays the caller's register | 0x00421F40 |
| `mov ecx,[esi+48h]; mov edi,[esi+4Ch]; or ecx,eax; or edi,edx; mov [..],ecx; mov [..],edi` | `unsigned __int64 m = r->mask; r->mask = m \| mask;`; `r->mask \|= mask` gives `or [esi+48h],eax; or [esi+4Ch],edx` on `/G7` | 0x00421F40 (49 to 233/233) |
| a register-argument callee not yet matched | callers match against a `static __declspec(noinline)` stand-in that uses the parameter enough to keep it in the same register; only the caller's bytes are compared | callers of 0x004BC1B0 |
| `/G6` gives the game's registers, `/G7` the game's instructions | **`/G6` and `/G7` can choose different registers for one source** (0x00493740's earlier text: `out` EBX under `/G6`, EBP under `/G7`). Change the source, not the flag | 0x00493740 |

`__declspec(noinline)` is needed only on small helpers: a static callee stays out of line by itself with 12
or more calls, a loop with 5 calls, or any local with a destructor (compiles). `/GL` gave the same callee
code as `static` in every case tried (0x00493740, 0x00421700).

### Destructors and constructors

All 1,118 scalar deleting destructors in `class_map_pc.json` are in the registry, and no open function
below 0x00650000 contains `test byte ptr [esp+8],1`: the slot-3 functions are closed. Still open below
0x00650000: 96 constructors (34 KB), 29 functions that store a vtable (25 KB) and 19 destructors (5 KB).

| The bytes show | The source has | Evidence |
| :--- | :--- | :--- |
| a destructor ending `mov ecx,esi; call BaseDtor`, the starter's text a plain method | a real `virtual ~C()` of the class the type information names, the base declared `virtual ~Base();` out of line; the vtable stores and the base call are the compiler's (`--match '??1C@'`) | 0x0046D3A0 (19 to 30/30), 0x00470E40 |
| the vtable stored **before** a member is read (`mov [esi],vt; mov ecx,[esi+4]; test ..`) | the member is an object with its own inline destructor (`Ref m_Field04;`); written in the body, the load rises above the store | 0x0046D3A0 |
| no vtable store at the start, members destroyed last first, an expanded base with a new state number, `lea eax,[esi+k]; test eax,eax; je; add eax,4` before some vtable stores | the class declares **no destructor** (an empty constructor makes the compiler write it), its base neither; the null-checked `+4` stores are members of two-base classes with inline destructors | 0x004F8770 |
| `mov edi,[esi+N]; cmp edi,ebx; je; mov ecx,edi; call D; push edi; call 0x0043CE70; ..; mov [esi+N],ebx` | `if (m_p) { delete m_p; m_p = 0; }` where `m_p`'s class has a **non-virtual, out-of-line** destructor D (the delete is expanded, no `??_G` call) | 0x004DBD50 |
| two vtable stores at the start of a destructor, none at the end | the bases are interfaces that declare no destructor; the class's own `virtual ~C()` is a new slot. A base with `virtual ~B() {}` adds a store at the end | 0x004DBD50 |
| no state store around a scoped object whose constructor and destructor are real calls, the block only deleting and storing | `void operator delete(void*) throw();` | 0x004859A0 (state store gone; not matched) |
| a base destructor call whose target only stores `core::IRefCount`'s vtable | derive straight from `core::IRefCount` (`virtual ~IRefCount();`). Intermediate bases declared without destructors give the same bytes, but the funclet then calls the compiler's `??1Entity` and the handler stays unchecked | 0x004203B0 |
| a vector-like member destroyed in place, its end in EBP and `push ebp` first in the prologue | the member's inline destructor reads the end into a local: `Part* last = m_Last; for (Part* p = m_First; p != last; ++p) p->~Part();` | 0x00474930 (114 to 244/244) |
| through a pointer, an inline destructor's `mov ecx,[eax+4]; test ecx,ecx; mov [eax+8],ecx` | the member read once into a local (`void* first = m_First; m_Last = first; if (first) ..`); read twice it gives a dead `lea` | 0x00451EF0 |
| a destructor whose bytes are only member destruction | `C::~C() {}` with each member's destructor written in its class; entries that declare no destructor are expanded | 0x004BB4F0, 0x004ECB20 |
| a loop test `mov ax,[esi+28h]; xor ebx,ebx; cmp ax,bx; jle` above, `cmp [esi+28h],bx; jg` at the bottom | the condition through an inline getter: `while (m_List.Count() > 0)` with `short Count() const` | 0x0050C7E0 |
| constant stores right after a derived constructor's vtable store | member structs with inline constructors (`EffectHandle() : m_Id(-1), m_Index(-1) {}`); as plain init-list members they go above the vtable store | 0x00470D70 (to 191; the last step is the store barrier below) |
| `push size` of a `new` in the middle of a constructor's store run | the stores above the push include a member struct with its own inline constructor; plain members let the push rise to the top | 0x00458210 |
| a constructor reserving tables in place (`push size; push 0Fh; call 0x006DC390; mov [esi+4],eax; test; je ..`) | each table's inline constructor `T(int n) { m_First = (E*)alloc(15, n * sizeof(E)); if (m_First) { .. } else { .. } }`, the counts in the init list | 0x004BB420 |
| two zero stores kept at their place among other member stores | the two members are an array cleared by a loop (`int m_Field4C[2]; for (int i = 0; i < 2; i++) m_Field4C[i] = 0;`); the unrolled loop keeps its source place. Worth a try, not a default (1 match and 10 better of 79 blind variants, 4 worse) | 0x0054BB40, 0x00630D00, 0x006397D0 |
| a 60-byte `rep movsd`, 1.0 stored from ECX to +60/+68, then ECX reused for an argument stored to +74, zeros to +5C/+64/+6C, one store to +70 after the next call's pushes | +5C..+6C is one member struct with its own inline constructor, +74 an init-list entry after it, +70 the body's first statement. Stores of a register that is reused go first; a register-held store rises across plain stores but not across a member's inline constructor; a store after the pushes is a body statement | 0x004BEA90 |

The renderer families are one text each, matched on the first compile from two hand-written members: the
base named for both addresses (`Class_00474BA0_and_00474930`, `Class_00683B70_and_00683D30`; the type
information name does not tie the constructor call), plain `new`, and
`template <class T> inline void Assign(T*& slot, T* v) { if (v) v->vfunc_00(); if (slot) slot->vfunc_01(); slot = v; }`.
Containers 0x0046EA70, 0x0046F840, 0x00470A40, 0x0047B450; renderables 0x0046EB00, 0x0046F8E0, 0x00470AD0,
0x0047B4E0, 0x00476AD0; 0x00474BA0, 0x00476A30, 0x00470820, 0x00478490.

### Calls and jumps

**When a final call becomes a jump (`/Oy`).** As a jump, the pushes become stores into the caller's own
argument slots. So after the **first argument push** nothing may read an argument slot such a store has
replaced, nor a saved register (it is popped before the jump). A direct call loads ECX after its pushes, a
virtual call loads ECX and the vtable before them. In compiles (the first five rows with `this` kept in ESI
across an earlier call, the last two with no saved register):

| The last statement | Ending |
| :--- | :--- |
| `fv(7)`, `m_c->fv(7)` (direct, on `this` or an object reached through ESI) | `call; pop esi; ret 4` |
| `m_c->vf(7)`, `m_c->vf(m_Field10)` (virtual, through ESI) | `pop esi; mov [esp+4],x; jmp [eax]` |
| the **last** parameter from ESI (`t->fv(m_Field10)`, `t->fv2(7, m_Field10)`) | jump |
| any other parameter from ESI (`t->fv2(m_Field10, 8)`), or ESI itself pushed | call |
| no stack arguments (`m_c->f0()`) | `pop esi; jmp` (0x00403320, 0x0042EB50) |
| `((O*)a1)->g(m_04)` (direct, on an object passed as a stack parameter) | `mov ecx,[esp+4]; push; call g; ret 4`; virtual: jump |
| `m_08->g2(a1, a2)` (each parameter in its own slot); `m_08->g2(a2, a1)` | jump; call |

So `call f; pop esi; ret N` says: a direct call on `this` or on an object reached through it after an
earlier call, or a first (not last) argument computed from a value kept across that call. The matched
om::MetaAttrib readers that end `mov ecx,[esp+4]; push eax; call f; ret 4` (0x0051F690, 0x00530AC0,
0x00529010, 0x00476100, 0x004A7E90) are `((T*)a1)->f(m_Field)`.

| The bytes show | The source has | Evidence |
| :--- | :--- | :--- |
| `push eax; call [edx+N]; ret 4` with no saved register (open puzzle 4) | the plain one-liner `g->vfunc(m_Field10);` compiled **without frame-pointer omission**: `/Oy-`, or `#pragma optimize("y", off)` around it. It adds no `push ebp` to a function that needs no frame; its only visible effect is that no final call becomes a jump. `#pragma optimize("g", off)` gives an EBP frame, `"t"` off or `"s"` on give `push dword ptr [ecx+10h]` | xb 0x00260660 and xb 0x00292320, byte for byte (compiles). **No PC function needs it**: every PC `push ebp; mov ebp,esp` belongs to an aligned frame, and no open PC function ends `call; ret N` where the argument bytes would allow a jump (27 matched ones do; of the six read, four are the rule above and two keep a float result in a local, `float r = f(); return r;`, 0x004BF600, 0x0056A740) |
| `push ecx` at the top and every exit `call; pop ecx; ret` | a local whose address is taken anywhere blocks every tail jump in the function; a temporary that fits in a dead parameter slot does not (compiles) | in the game: 0x005C17F0, 0x005BF240 (375/402) |
| `fstp st(0); pop esi; jmp Get` in one arm, `call; fmul [esp+0Ch]` in another | one result variable assigned in the arms and returned once: `float v = g; if (..) { v = a->Get(i); if (m) v *= m->Get(i); } else if (m) v = m->Get(i); return v;`; two `return`s in the first arm give another shape. The same with `bool` | 0x004DD3A0, 0x0060A6C0 |
| `push ecx; fstp dword ptr [esp]` right after a call whose arguments were not cleaned up | the earlier callee is `__stdcall`; a bare `fstp [esp]` means it is `__cdecl` and its slot is reused | 0x00534CE0 |
| `lea ecx,[esp+N]` (a temporary's constructor) above `push eax` of an earlier call's result | that result is a 1-byte (`bool`) argument: the "1- or 2-byte parameter" rule, with the constructor's `this` as the object | 0x005C17F0 |
| `call get; mov ecx,[esi+N]; mov edx,[esi+M]; push; push; mov ecx,eax; call put` | `M* m = get(); m->Put(m_A, m_B);`. In one expression the members are pushed first and `get` is called between the pushes and the call | 0x00470E40 |
| `call get; lea ecx,[eax+N]; call f` | `B* b = get(); b->m.f();`. `get()->m.f()` gives `mov ecx,eax; add ecx,N` | 0x00512920 |
| `push imm; call inner; push eax` against `call inner; push 0; push eax` at different call sites of one function | a call written **inside** the argument list makes the arguments to its right be pushed before it; the same call in a named local first is followed by them. Read each call site on its own | 0x0049E970; one call site of 0x00445090 (183/267) |
| `mov ecx,[obj]; mov edi,eax; or eax,-1; push eax` | a one-word POD struct passed by value (`struct Index { int m_Value; }; Index none = { -1 }; m_14->f(none);`); an `int` or `char` gives `push -1` (compiles) | 0x004678E0 (17 to 45/102) |
| `push ecx` at the top and a later `mov eax,[esp]` with nothing stored there | an uninitialised local, assigned only in guarded arms and used after them | 0x00426FE0 |
| `cmp [esi+68h],2; mov ecx,[global]; jl` (the global loaded between the compare and its jump) | the global copied into a local first (`Cam* camera = DAT_008251A8;`) | 0x005A1CC0 |
| `mov dword ptr [esp+4],0; jmp [eax+10h]` at the end of a case | the compiler's own tail call: `m_Panel94->vfunc_04(0); break;`. A call to the base class's version of a virtual that names.json names otherwise ties when the base's matched body is written in the file as the real member | 0x005A1CC0 |

### Instruction order and registers

**`[index+base]` and `[base+index]` can be steered.** An array of structs reached through a pointer
(`e[i].f`, element size not 1, 2, 4 or 8) gives `index*size` in one register and the pointer in another, in
one address with no scale. Which register is written first is a whole-function property: every such operand
of the function flips together. It is a periodic function of how many compiler temporaries the function makes
before the access (period 4 in the test shape: in a grid of statements before the access, the other order came
exactly when `k_x + 3*k_m == 3 (mod 4)`, a `g(m[j])` statement counting 3, a `g(x+j)` statement 1, a call with
no argument 0). Functions before or after it in the file, every name, declaration order and the flags change
nothing (compiles). Steps that change nothing else in the bytes:

| Spelling | Step |
| :--- | :--- |
| `T* self = this;` and every member reached as `self->` | 2 or 3, by function |
| the tested field in a local (`int a = e[i].a; if (a == 4)`), or `bool c = e[i].a == 4; if (c)` | 1 |
| a non-const local for the constant (`int k4 = 4;`; `const int` does nothing), an inline accessor `int A(int i) { return e[i].a; }` | 1 |
| locals for call arguments, copies of a parameter, `this->`, casts, operand swaps | 0 |

Try `self` first, then the other steppers alone or in pairs. Matched: 0x0044CE50 (107 to 111/111) and
0x00472680 (659 to 660/660), both with `self`. Corpus: in 243 matched functions an offset computed in the
last 8 instructions is the base 217 times and the index 26 times. A 2-D member array (`m_Ids[i][j]`) gave
the game's `[edx+edi]` where flat pointer arithmetic gave `[edi+edx]` (0x004B9390).

**The same `self` re-ranks which of two added members is loaded first.** `x = m_A + m_B` with the members
in a callee-saved register: `self = this` with **every** member access through it closed 0x005A7330
(1163 to 1165/1165). Through `self` in only part of the function, or declared and unused: no change. It
needs a big function; small tests do not move.

**The store barrier.** A straight run of member stores, most of one register value (zeros in EDI, or a value
in ECX needed for `mov ecx,this` next), with one other store that the game keeps at its source place: the
rebuild groups the register's stores first. Store the odd member **through a named pointer or reference
local**: `int* mode = &m_Field48; *mode = 7;` or `int& r = m_Field48; r = 7;`. A store through a pointer
made from a member's address may alias every member, so nothing moves across it. `*(int*)&m = 7`,
`(&m)[0] = 7`, `this->m` and inline helpers taking `int&` do not do it: only a named local. The natural
spelling is often neighbouring members that are one struct set through its own inline method
(`m_Field78.Set(1.0f, 1.0f, 1.0f)`, or `= V(1, 1, 1)`). Matched: 0x00632090 (the `Set` form), 0x00470D70,
0x0054BB40, 0x004BEA90, 0x006397D0 (the barrier one store earlier than the first difference), 0x00630D00.
The last stores of a function follow the register pops (EDI, ESI, EBX, EBP) whatever the source order; a
named reference among them puts them before the pops in source order (compiles).

| The bytes show | The source has | Evidence |
| :--- | :--- | :--- |
| `add ebp,34h; push ebp` (a dead register bumped in place) where yours has `lea eax,[ebp+34h]; push eax` | the sum written in the argument (`p->use(0, &m34)`, `f(0, (int)this + 52)`); a variable assigned first (`r += 52; f(0, r);`) gets a scratch register | 0x004D2330 |
| a flag stored after an object pointer is loaded (`mov eax,[g]; .. mov ecx,[eax+F8h]; mov byte [ee01],1; jmp f`) | the load is a named local before the store: `Class* o = g->m_FieldF8; DAT_0082EE01 = true; o->f();` | 0x0063ECD0, 0x0063ED20 |
| a member re-read into ESI after `this` dies (`mov esi,[esi+10h]; push ..; push esi`) | a named local (`int id = m_Field10; f(id, 60000);`, or `CharacterObject* c = m_Character;` inside the branch); written in place it takes EAX | 0x004F8CA0 |
| the EAX/EDX order of seven forwarded argument loads one off | a named local for a pointer used once (`Inner* in = a1->m_Inner; if (in->m_Kind == ..)`): it moves the EAX/ECX/EDX round robin by one | 0x00463C90 |
| one register picked differently 0x40 bytes after an unrelated statement | a named local in that earlier statement (`int id = m_Field8C->m_10; f(r, 2, text, g(id));`); its bytes are the same both ways. The allocator's choices are not local | 0x00583120 |
| a member's copy taken above its store (`mov eax,edi` before `mov [esi+4],edi`) | the global counters updated after it declared file-local `static`; an `extern` global's read-modify-write holds the member store back | 0x00461870 |
| the zero taking AL first, the loop's loads in EAX/ECX/EDX in the game's order | `bool found = false;` defined **before** `int count = ..`: the order of definitions moves the registers | 0x004EBC50 |

### Floats

| The bytes show | The source has | Evidence |
| :--- | :--- | :--- |
| three values computed z, y, x, then `mov eax,[esp+4]; fstp [eax]; fstp [eax+4]; fstp [eax+8]` and `ret 8` (member) or `ret` | a 3-float struct **returned by value** through its inline constructor: `V V::f(const V& b) const { return V(x - b.x, y - b.y, z - b.z); }`, `V operator*(float s, const V& v)` | 0x004012A0, 0x004018E0, 0x004015A0, 0x00402A70, 0x004496F0 (`s = 1.0f / s;` then three products) |
| a sum of squares of computed locals in an order no term swap gives | the x87 order is "top of the stack first": every flat order squares the **last computed** local first. Only statements fix it: `d = dx*dx; d += dy*dy; d += dz*dz;` gives x, y, z; `d = dz*dz; d += dx*dx; d += dy*dy;` gives z, x, y | 0x00420C60, 0x0049D810 |
| z², x², y² ("ORDER B") from a by-value difference (`(a1 - m_Pos)`) | the parenthesised pair is computed first, the lone term last: `return y*y + (x*x + z*z);`. All six flat orders give z, y, x | 0x0049D810 (a second spelling that matches); likely the parked xb 0x00030910 |
| `push ..; call f; add esp,N; ret` in a function that returns floats elsewhere | the callee returns `float`; declared `int` it adds an `_ftol` round trip | 0x00415240 (19 to 76/76) |
| a frame of 0x18 for a script helper that pops a vector | the popped temporary in a block (`{ math::Vector temp; first = *pop(&temp); }`) so the returned vector's slot reuses it; `math::Vector r = fn(..); *result = r;` | 0x004BFCD0, 0x004BFAE0, 0x004BFFE0, 0x004BFDC0 |
| `fstp [esp+n]; mov edx,[esp+n]; mov [out],edx` per component, frame 0xC | `V r = m_Min + m_Max; r *= 0.5f; return r;` (only `*=` matched, of 25 spellings) | 0x0041FF60 |
| a member read again right after a store to the member beside it | the two handed to an inline helper by reference: `Next(m_Field00, m_Field04)` with `unsigned& z, unsigned& w` | 0x00418F80, 0x0060D800 |
| `xor eax,eax; fld [edx+eax*4]` (0 kept in a register for an index) | the index assigned 0 on one path and used after the join: `if (i < 0 \|\| i > last) { if (i > last) i = last; else i = 0; } return t[i];` | 0x0043BF00 |
| two identical store tails, the second with another register | the tail written three times in the source, once per inner arm and once at the end | 0x0040B6F0 |
| a register stored where the source has a constant (`cmp edx,1; jne ..; mov byte [m],dl`) | a common tail after an if/else, copied into the arm that ends in `ret`; there the constant comes from EDX | 0x0049E140 |
| `fstp [esp+m]; mov edx,[esp+m]; push edx` among integer pushes | the float in a named local passed on (`float length = (d->A() - d->B()) / 30.0f;`) | 0x00417E10 |
| `mov edx,[m]; mov [esp+4],edx; and byte ptr [esp+7],7Fh; fld [esp+4]` | an inline absolute value by masking: `inline float Abs(float x) { *(unsigned int*)&x &= 0x7FFFFFFF; return x; }` (`fabs` gives `fabs`). `/G7` gives `and byte ptr [slot+3],7Fh`, `/G6` `and dword ptr [slot],7FFFFFFFh`: a flag tell. The temporaries take the dead argument slots in the order the calls are made (`float ax = Abs(dx); return Abs(dy) * 40.0f + ax;`). 88 open functions below 0x00650000 contain it | 0x004E32F0, 0x00414A70 |
| `lea eax,[esi+N]; mov ecx,[eax]; mov [edi],ecx; ..` against `mov eax,[esi+N]; mov [edi],eax; mov ecx,[esi+N+4]` | a 12-byte member copied out through a pointer (`*out = m_Pos;`): the compiler's own copy takes the member's address first; a user `operator=` reads it at its offsets and lets other loads interleave | 0x0040CB30 (114 to 194/194) |
| `mov ecx,[m]; and ecx,0FF64FFFFh; or ecx,00640000h; mov [m],ecx` | a byte of a packed word set through an inline function's parameter (`SetByte2(100)` with `m = (m & 0xFF00FFFF) \| ((unsigned)v << 16)`); with the constant in place cl narrows it to `mov byte ptr [m+2],100` | 0x005A36B0: every byte, not accepted until `reports/numbers_not_addresses.json` has a row for 0x00640000 |
| `test dword ptr [m],0Fh` or `test dword ptr [m],20h` on a `/G7` function | a bit-field compared with 0 **on the left**: `if (0 == p->m_Field74)` (4 bits), `if (0 == c->m_Bit5)` (one bit). `!p->f`, `p->f == 0`, a mask, any plain member type, `/O1`, `/Os`: `test byte ptr` (40 compiles) | 0x004A53A0, 0x00414F70, 0x0049D780 |
| `xor al,al` before a switch's `sub ecx,0` chain, immediates for every other 0 | `bool result = false; switch (a) { .. result = x < s; return result; .. } return result;` | 0x0052F460 |
| `fadd dword ptr [c]` after the other operand is loaded, `c` in `.rdata` | a literal (`+ 0.3f`, `+ 1.0f`). Read the value of every `DAT_` float operand | 0x0062FFD0, 0x005326B0 |
| the classic fast `atan2` (`0.1963f*r*r*r - 0.9817f*r + PI/4`) | compiles as written; the constant first (`PI/4 + ..`) breaks it | 0x004BECF0 |

### Switches, loops and branch layout

| The bytes show | The source has | Evidence |
| :--- | :--- | :--- |
| a `sub` chain whose every target is its own copy of one tail storing a constant **from a register** | the switch sets a local, one store after it: `switch (mode) { case 0: op = K0; break; .. } code[p++] = op; return p;`. A store in each case gives immediates | 0x0048DA70 |
| EDX read again after a call inside a jump-table case (`push edx; call f; ..; push edx`) | the callee (a leaf that writes only EAX) defined in the same file; case bodies come out in source order, an absent case's entry is the switch's end | 0x004F1A90 |
| unnamed temporaries in different cases each in their own stack slot | unnamed temporaries are not overlapped across cases; a named local per case is (one `push ecx` slot) | 0x005C18B0 (420/444) |
| `push 0; push T; push S; push 0; push eax; call ___RTDynamicCast; add esp,1Ch` with the look-up's clean-up before the pushes | `ScriptObject* found = Find(..); G* g = dynamic_cast<G*>(found);`, the classes read from the type descriptors the pushes name (`.?AVName@@` at descriptor+8). A raw call to 0x007027CC can never match | 0x0061ADE0 |
| a function holding a `switch` declared `inline` and still called | cl does not expand such a function at its call site; a loop with early returns needs `__forceinline` too | compiles on 0x005694C0 (83/92) and 0x004A1CC0 (228/229) |
| no `npad` before a loop where yours has one, or the reverse | `npad` is inserted only when it takes at most 7 bytes (0x39 to 0x40 yes, 0x38 needs 8: no). A missing pad is an offset difference earlier in the function, usually one register making an instruction a byte shorter, not a flag | 0x00493610 and the other register-argument callees |
| `mov ebp,0` (5 bytes, not `xor`) between `sub`/`sar` and the `je` that guards a loop | the `for` loop's own `i = 0`, hoisted above the guard where the flags are live (`for (unsigned int i = 0; i < count; i++)`) | 0x004B9390 |
| `lea eax,[esi-0Ch]` (the element's address) above the `je` of a test in the loop | the member array indexed in every use (`m_Drops[i].m_On`, `f(&m_Drops[i])`); a reference or walking pointer puts the `lea` after the `je` | 0x00472AF0 |
| an exhausted search loop ending `mov eax,ecx` (the end pointer copied into the result) | an inline search that returns `last` when nothing is found: `for (; f != l; ++f) if (*f == v) return f; return l;`; the `break` form returns the loop's own pointer | 0x0043EE70 |
| `mov ecx,[esi+2Ch]; sub ecx,[esi+28h]; sar ecx,2` with the end re-read in the search loop | the three pointers as one member struct with inline `Size()`, `Begin()`, `End()` and a placement-new `Add` | 0x0045FC70 |
| `jne L; xor eax,eax; jmp J; L: movzx; imul; add; J: test eax,eax` | an inline helper with a result variable, the zero arm first: `int r; if (i == 0xFFFF) r = 0; else r = g_Base + i * g_Stride; return r;` | 0x00498D20, 0x00498D90 |
| `test eax,eax; jne L; xor eax,eax; jmp M; L: mov eax,[eax]; M:` (the zero arm first) | `r = !e ? 0 : *e;`; `e ? *e : 0` lays the load first | 0x005C31B0 |
| `and eax,[lo]; and edx,[hi]; test eax,eax; jne T; test edx,edx; je F` | an `__int64` tested with the constant on the left: `return 0 != (m_Flags & (1 << bit));`; every other spelling gives `or eax,edx; je` | 0x004444E0 |
| `movsx eax,byte [eax+14h]; cmp eax,1` (not `cmp byte [eax+14h],1`) | the `signed char` member read into an `int` local first | 0x00471EC0 (1980/1982) |
| `mov esi,[esi+284h]; push ..; mov ecx,esi; call read` (a dead object's member kept in ESI) | the inline reader copies the member into a local first (`DataStream* s = stream; s->Read(..)`) | 0x00471EC0 (288 to 1980/1982) |

### Flags map and file order

For automatic checks of ordinary PC game functions from 0x00401000 through 0x006433DF, try
`/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4` first. Keep `/G6` as the fallback. A verified result
stops the search. On equal unsuccessful scores, keep the old `/G6` diagnostic. Recorded flags,
explicit choices and other profiles keep their order.

With cl 13.10.3052 we compiled 304 previously matched sources in this range under both settings.
We excluded explicit source flags. Of 104 recent matches and 200 older ones (80 under 128 bytes,
120 larger), 162 passed only with `/G7`, 141 passed both ways and 0x005FB5C0 passed only with
`/G6`. With the usual two choices this takes 305 source compilations instead of 466. Batch size
and process startup affect elapsed time. Both settings still run on misses.

The same order now applies to automatic PC checks from 0x00649570 through 0x00702E14
when the target has no exception frame and the queue specifies the ordinary `/G6` flags.
Try `/G7` and `/G6` with `/EHsc`, then `/G6` and `/G7` without it. Leave the intervening
0x006433E0..0x0064956F range alone.
The command-line checker makes automatic choices from its queue. A local queue can
still list a recorded address as open. This changes the trial order on a fresh check
of that address. Explicit flags and re-verification of stored profiles keep their choices.

On 480 previously verified sources in this range, cl 13.10.3052 matched 295 only with
`/G7` and 185 with either tuning. All four profiles were tested. The sample included
400 functions of at least 128 bytes and 80 smaller ones. Reordering took the number
of profile checks for these successes from 775 to 480. Unsuccessful searches still
need all four checks. In a separate test of 20 functions recorded without `/EHsc`,
13 needed the fallback without it. Four functions appeared in both samples.

The following historical survey predates the change. At the time, the checker tried `/G6` first.
The registry reports the successful flags. If both settings match, the first success cannot tell
us which setting the original build used.

#### Passing a count into a buffer copy

For 0x00440120, 0x004B8270, 0x004BA5D0 and 0x006AD0A0, put allocation in an inline member returning
`bool`. After allocation, read the source range again. Pass `first, last - first, destination`
to the inline copy helper. In the loop, placement construction of a scalar or a guarded store
keeps the destination null check. An unconditional store lost that check on all four.

| PC address | Pass the end pointer, subtract inside copy | Pass the count, /G7 | Pass the count, /G6 |
| --- | ---: | ---: | ---: |
| 0x00440120 | 71/115 | 115/115 | 17/115 |
| 0x004B8270 | 77/122 | 122/122 | 27/122 |
| 0x004BA5D0 | 77/122 | 122/122 | 21/122 |
| 0x006AD0A0 | 89/112 | 112/112 | 33/112 |

The first two columns use `/G7`. Passing the end pointer changed register allocation even
where the length was right. The first three functions preserve capacity and store the final
destination. The last one allocates the active size and sets the end during allocation.
See also dnb4ever's allocation and copy examples at 0x006CFC70 and 0x00530EC0.

#### Historical survey

Tells checked against the records (functions below 0x00650000):

| Tell | Flag | In recorded-`/G7` (4,200) | In recorded-`/G6` (10,976) |
| :--- | :--- | ---: | ---: |
| `add/sub r32,1`, `add r,-1` | `/G7` | 1,290 | 0 |
| `add/sub dword [m],1` | `/G7` | 243 | 0 |
| `cmp [reg+N],0` (reg not ESP/EBP) | `/G7` | 1,397 | 1 (0x004D19E0, neutral) |
| inline float to int (`fnstcw`) | `/G7` | 82 | 0 |
| `inc/dec r32` (not the signed `% 2^n` form) | `/G6` | 0 | 54 |
| `imul r,r,N` (N < 6000) | `/G6` | 0 | 9 |
| `fcompp` against `fcomp st(1)`; `test ah,imm` | **not tells**: 44 `/G7` functions have `fcompp` and 17 `fcomp st(1)`, 15 `/G6` ones have `fcompp`; 6 `/G7` functions have `test ah` | | |

| Range | Flags | Evidence |
| :--- | :--- | :--- |
| 0x00401000..0x006433DF | `/G7 /EHsc`: all game code | 5,178 `/G7` proofs, no `/G6`; 2,724 exception frames, never more than 137 functions without one |
| 0x006433E0..0x0064956F | `/G6 /EHsc` (`fight::`, `UpperBodyAnimStateCondition`, `choreo::`); starts at `fight::Param::~Param` | 75 `/G6` tells, no `/G7` proof, 34 frames (last 0x00649400) |
| 0x00649570..0x006B763F | `/G7`, **no `/EHsc`** (pure3d) | 996 `/G7` proofs, no frame |
| 0x006B7640..0x006C4BEF | `/TC /G6`, no `/EHsc` (libpng, zlib) | 58 `/G6` tells |
| 0x006C4BF0..0x007026CF | `/G7`, no `/EHsc` (core, sound, om, movie) | 579 `/G7` proofs, no frame |
| 0x0070271E..0x00702F3F | the C run-time's own code (import thunks, `atexit`, `??_L`/`??_M`, `_ftol2`) | library flags; the only frames past 0x00649400 (0x00702E14, 0x00702E4F) |
| 0x00702F40..0x00709FE7 | `/G7` (pure3d device, shaders) | `/G7` proofs, no frame |
| 0x00719800..0x0072C6B0 | the static initialisers, in start-up table order, which is link order | `__xc` table at 0x007B7000: 1,814 pointers, strictly rising |

From 0x00649570 to 0x00702E14 there is **no exception frame in 4,442 functions**, 457 of which call a named
destructor. Those units were built without `/EHsc`. When the target in this range has no exception
frame, the PC check also tries the settings without `/EHsc`. C sources may still need `/TC`.
Matched this way: 0x0064AC70 (1,352 bytes with the frame, 1340/1340 without) and 0x00649D60. 130 open
functions (78.5 KB) in that range call `operator new` or a named destructor. No PC unit was built with
`/Oy-` or `/arch:SSE` (the one SSE-looking hit, 0x005A0C90, is a jump table).

The order of functions inside one object file (compiled and linked with link.exe 7.10, read from `/MAP`):

| What the file has | Where it lands |
| :--- | :--- |
| ordinary functions | source order |
| out-of-line copies of a plain class's **inline virtuals** (an inline virtual destructor, its scalar deleting destructor) | **first**, before the file's own functions |
| members of a class **template** (`Rep<Foo>::A`) | at the **end**, after every ordinary function |
| a function that, where it is defined, calls an inline whose body is not made yet (a template member, an inline defined later in the file, a compiler-made constructor used for the first time) | deferred to the end, after the template members, in source order |
| a function with an exception frame, a local with an out-of-line destructor, `new` of a class with a user inline constructor; `/EHsc` or not | not moved |

So a unit reads: its classes' inline virtuals, its functions in source order, then template members and the
functions that first used them. A run of `ConcreteClassRep<X>::..` sits in the tail of X's unit; small
inline-virtual-looking functions of another class right after such a run start the next unit (0x006433E0
`fight::Param::~Param` after 0x006433C0 is the start of the `/G6` fight unit). When two functions of one
file must be compiled together, put template users after the rest.

### Starter bugs found

Each one is a mistake in what `disasm_synth`/`starter_synth` write, not a compiler puzzle:

* A raw call to `___RTDynamicCast` (0x007027CC) instead of `dynamic_cast<To*>(named local)`: it can never
  match. 87 open functions below 0x00650000 call it (76,780 bytes). 0x0061ADE0.
* A symbol `sub_X = ns::Name` written as a thiscall member of a class `sub_X___ns` (`ret 10h` for a cdecl
  free function): write the free function or constructor the name says. 0x00649490, 0x006494C0,
  0x004AC0A0, 0x004C8F10, 0x0046D3A0; 29 open functions carry such a symbol, 6 below 0x00650000.
* A 3-float vector returned by value written as `int f(int a1, ..)` with stores through `a1`: 7 to 12 of 35
  bytes. 0x004012A0 and the rows under "Floats".
* Float callees declared `int`, which adds an `_ftol` round trip. 0x00415240.
* Once-only static floats written `static int s = (int)f(..);` and read as `*(float*)&s`; hand-written
  guard blocks instead of statics. 11 open functions have the float shape; 0x00533630 153 to 243/243.
* `bool` returns typed `void` or `int`: of 92 open functions (one half of the census) with both `xor al,al`
  and `mov al,1` exits, the starter declared 32 `void` and 13 `int`. 0x005C8C00. A function whose every exit
  ends `mov eax,reg` returns that register (0x0049C3D0, written `void`).
* `goto` across an initialisation (C2362, "initialization of 'local_X' is skipped by goto"): the commonest
  reason a starter does not compile, 16 of 35 in one half.
* Float literals written as `DAT_` variables (`+ DAT_0073050C` for `+ 0.3f`). 0x0062FFD0, 0x005326B0.
* The no-`/EHsc` flag row is missing for PC between 0x00649570 and 0x00702E14: `flag_options` adds it only
  for Xbox and prototype targets. 0x0064AC70.
* Register updates written `r_ebp += 52;` before the use (gives `lea`, 0x004D2330), `r_ebp = 0;` before
  the size computation (gives `xor`, 0x004B9390), and `ret 4` counted for 11 parameters where the bytes are
  the compiler's own tail call (0x005A1CC0).

### Still open

* **Which scratch register a short temporary gets** (EAX, ECX or EDX: `lea eax,[esi+0Ch]; push eax`
  against `lea edx,..`). A deterministic function of the earlier temporaries and of the layout (k = 0..8
  statements before the access gave `eax ecx ecx edx eax ecx edx eax ecx`), with no simple period, and no
  stepper that changes nothing else was found. 0x004A72C0 111/113, 0x004FA330 95/97, 0x00493480 135/141,
  0x0064C040 146/152, 0x0051DCB0 207/209, 0x004C91F0 90/92.
* **The 0x006487C0 family** (0x006487C0, 0x00648C60, 0x00648D10, 0x00648DC0, 0x00648FC0; 165 bytes each,
  `/G6`): `bool f(int a) { return AddToTable(new Class_00648660(a)); }` with the shared 128-entry table.
  The count and list as one struct give the game's two reloads after the store; best 96/165. Left: the
  `return false` block laid out first (`jl` to the success block) and `mov eax,[cnt]; inc eax; mov [cnt],eax`
  where cl gives `inc dword ptr [cnt]`. Next: the list and count as members of a global object reached
  through a pointer.
* Why four saved registers and `this` in a register move the `fs:[0]` load (the rule is exact on the game,
  the cost model is not); the formula behind the aligned-frame thresholds 120/128/2000.
* Why two `return out` paths flip EBX/EBP and a named receiver flips ESI/EDI (register arguments).
* When a known-constant pointer is threaded past a following null test (0x004A1CC0; a result variable in
  an inline helper stops it in 0x00498D20 but not there).
* After `cmp edi,1; jne`, cl 13.10 knows EAX = 1 and uses it (`and cl,al`); the game's compiler did not.
  The scratch rotation of later cases follows (0x00453BB0, 196/596).

Near misses each study left, with the best score reached (bytes in place of the function's size). Those
matched by another study the same day are left out (0x0051D490, 0x005C17F0, 0x0049D810, 0x0054BB40,
0x00470D70, 0x0064AC70, 0x00583120, 0x00463C90).

| Study | Near misses (best) |
| :--- | :--- |
| census, first half | 0x004A1CC0 228/229, 0x0043EFE0 380/394, 0x0044F710 177/186 (a map pointer in ESI), 0x0040A6A0 24/26, 0x00490F60 87/99, 0x00407EA0 434/506 (the zero in EDI, the game's in EBX), 0x00401B40 49/60, 0x004BA5D0 89/122, 0x004028F0 82/115, 0x00445090 183/267, 0x00461E60 45/56; no score: 0x004388F0 (a bit-field stored with a memory `xor`), 0x00441010 (`mov eax,[g]; test al,20h`); 0x004BCEE0 every byte but its unwind entry untied |
| census, second half | 0x004FA330 95/97, 0x004F5B80 103/107, 0x00528870 139/145, 0x00535380 249/258, 0x00615AE0 199/209, 0x005AFA00 223/235, 0x00520CC0 194/207, 0x005E8C60 266/285, 0x005A41E0 239/263, 0x005694C0 83/92, 0x00501FE0 223/259, 0x005E7300 236/283, 0x004F96F0 78/94, 0x005AECA0 99/120, 0x0059FE10 394/479, 0x004F29C0 52/65 |
| register arguments | 0x00423530 425/451, 0x004E6FC0 116/122 (`*out` stored before `out2` is loaded), 0x004BC4D0 132/266; 0x004E6850 a draft |
| exception frames | 0x004A72C0 111/113, 0x0051DCB0 207/209, 0x00534140 172/283 (the static's value forwarded at the join) |
| destructors and constructors | 0x004704C0 137/138 and 0x0046D780 188/190 (both `[base+index]` order), 0x004A1CC0 228/229, 0x004A72C0 111/113, 0x00630C00 101/115 (`this` and the container swapped), 0x0050CDA0 142/175, 0x004859A0 114/180; 0x00488200 (41 bytes, no score) |
| calls and jumps | 0x005BF240 375/402, 0x00461E60 49/56, 0x005E5760 (5 bytes short: the game keeps `sete al; test al,al; je`), 0x0043C250 54/91, 0x00531080 51/120, 0x004678E0 45/102, 0x00649520 23/75, 0x005D93C0 105/197 |
| order and registers | 0x00418450 1383/1384, 0x0048FF30 188/189 (both one `lea` operand order that no stepper moved), 0x00493480 135/141, 0x00568B30 342/408 (a `?:` tail layout) |
| floats | 0x004C91F0 90/92, 0x004C7490 142/145 (three `return b` exits merged in the game), 0x0064C040 146/152, 0x00495F60 108/123, 0x0040AF00 72/98, 0x004C71B0 68/151, 0x004C9080 57/176, 0x0040B330 104/188 (`v + (-floor(t)) * r` kept as `fchs; fmul; fadd`), 0x00464E40 9/92 (a fresh slot for the saved control word); 0x005A36B0 every byte, waiting for its `numbers_not_addresses.json` row |
| switches and loops | 0x00471EC0 1980/1982 (two `[base+index]` orders), 0x005C18B0 420/444 (the temporary's `lea ecx` before the pushes), 0x00442580 110/122 and 0x00442500 101/128 (the name in EBP under `/G7`), 0x00453BB0 196/596, 0x005704D0 85/200, 0x0048D310 34/119 |
| flags and file order | the 0x006487C0 family 96/165; 0x00649520 23/75 (register allocation, not flags) |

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
  With a jump table the case bodies come out in the order they are written, so write them in the order of
  the game's code (0x006FE310); the default goes last wherever it is written, and with a chain of tests
  instead of a table the order written does not matter at all (see "The order of the bodies"); `movzx eax, byte ptr [eax+bytes]; jmp [eax*4+table]` is a sparse switch, written the same way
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

1. Solved (14 December 2026, see "Open puzzles 1, 2 and 4" below): the two-vtable stores above: about a dozen functions, all with known class names.
2. Solved (14 December 2026, below): twelve `om::MetaAttrib<T>` readers and writers that load a member over `this`
   (`mov ecx,[ecx+14h]; mov eax,[esp+8]; add ecx,eax`).
3. Solved (December 2026): functions that keep a pointer chain in ECX
   (`mov ecx,[ecx+A]; mov edx,arg; mov ecx,[ecx+B]; mov eax,[ecx]; call [eax+N]`) have the call inside an
   inline member function of the object the first pointer leads to; see the last table of this file.
4. Solved (15 December 2026, see "The research swarm" above): the two thiscall functions that call where a jump
   is allowed (`push eax; call [edx+N]; ret 4`) were compiled without frame-pointer omission (`/Oy-`, or
   `#pragma optimize("y", off)`). No PC function needs it.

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
| a Pure3D function around 0x0066EF90..0x006A1380 with **no exception frame** where the usual flags give one (`push -1; mov eax,fs:[0]`), and a base destructor reached by `jmp` | The unit was built **without `/EHsc`**: the Xbox text unchanged under `/O2 /Ot /Oy /G6 /Gd /GR /Zp4` (`--flags`; `/G7` gives the same text, and `/G7` is the unit's real row: everything from 0x00649570 to 0x00702E14 is built `/G7` without `/EHsc`, see "The research swarm (15 December 2026)"). 9 of 9: 0x0066EF90, 0x0068E6F0, 0x00690B10, 0x00694040, 0x006948C0, 0x00698790, 0x0069C4E0, 0x0069CEE0, 0x006A1380. Try this row first on an open Pure3D function of that range. |
| a class registration (`ConcreteClassRep<T>`'s slot 2 and the field-registration bodies): global stores, `push 0x10`, a call of 0x0043CE20, a constructor call on the result when it is not null, then a seven-argument call of 0x00492270 | `stores; void* m = sub_0043CE20(0x10, 4); C* r = m ? ((C*)m)->ctor((int)arg) : 0; sub_00492270(nameA, nameB, f, (int)rep, f, k, k);` with the stores written **before** the allocation: the compiler puts them between `push 0x10` and the call, as the game has. The Xbox form passes the argument straight, without the record. 28 of 28. |
| a member or virtual slot a few bytes or one slot off the Xbox twin's | A layout difference of the whole class, not of the function: `core::Drive` has its library list at +0x3C (Xbox +0x40), so every later member is 4 lower; `core::DriveThread`'s thread object is 0x40 bytes (Xbox 0x4C), so later members are 0xC lower; the global device's get-by-id is slot 100 (Xbox 101). Fix the class once and its other functions follow. |

## PC build: what rounds 1248 and 1249 found (libraries and look-alike families)

Measured on 159 PC functions, each `MATCH` with every address checked.

| The game has | The source is |
| :--- | :--- |
| a call of the C run-time library as `call dword ptr [slot]` (6 bytes) in code whose source includes the real header | `#define _DLL` before the include. It is what the compiler's `/MD` option defines; with it the toolkit's headers declare the run-time library `__declspec(dllimport)`, and the import is checked by its name. It replaces hand-written `extern "C" __declspec(dllimport)` prototypes. The public libpng 1.2.8 and zlib 1.2.1 files match unchanged this way (`#define _DLL` + `#include "libpng-1.2.8/pngrtran.c"`, `--match '_png_do_read_transformations'`): 8 of 8. Without it the same text is one byte short per run-time call and reads as other code. |
| an exception frame (`push -1; push handler; mov eax,fs:[0]`) around a plain call, where your code has none | The callee is declared `extern "C"`. Under `/EHsc` that means "cannot throw", so no frame is needed. Declare it with C++ linkage (`void __cdecl sub_00480C30(int a1, int a2);`): 5 of 103 bytes became 103 of 103 on ten `om::EntityType<T>` constructors. Check every `extern "C"` prototype before anything else when the PC function has a frame and yours does not. |
| `push size; call 0x006E97D0`, a constructor call, and clean-up code that is `mov eax,[ebp-10h]; push eax; call 0x006E9810; pop ecx; ret` | `T* made = new T;` where T declares `static void* operator new(unsigned int size) { return OperatorNew_Lib(size); }` (inlined at the call) and `static void operator delete(void* object) { OperatorDelete(object); }` (the clean-up code calls the copy the compiler keeps out of line, and that copy is the five bytes at 0x006E9810). A global `operator new` defined in the file is inlined to the wrong target, wherever it is defined. 68 of 68 factory create functions. **Since issue #420 a plain `new T` (no class operators, nothing declared) also verifies**: reports/address_identities.json ties `??2@YAPAXI@Z` to 0x0043CE00 and 0x006E97D0 and `??3@YAXPAX@Z` to 0x0043CE70 and 0x006E9810 (86 of 136 such sources rewritten that way went from mismatch to match). |
| `test edi,edi; je` around a call that uses `this` | `if (this) { ... }`, written out. The compiler keeps the test. |
| `mov eax,[global]; test eax,eax; je L; add eax,4; push ..; push eax; call F; ...; L: xor eax,eax; push ..; push eax; call F` (both ways out call F) | A pointer passed where F takes a pointer to its **second base**: `F(DAT_00811D80, block)` with `struct Class_00811D80 : First, Second {}` and F taking `Second*`. The null check and the `+4` are the conversion. 10 of 10. |
| a constructor's stores in the order `+0x10`, vtable, `+0x08`, `+0x0C` | Assignments in the body in rising member order (`m_Field08 = a2; m_Field0C = a3; m_Field10 = a5;`). The six orders were tried; only that one gives the bytes. |
| a class's operator new and delete as real functions that many classes share (`om::MetaTypeBase`: 0x006EC7A0, 0x006EC7B0) | Declared in the class, not defined; `reports/names.json` gives each its compiled name (`decorated`), and `DAT = new om::MetaType<T>(a1, a2);` matches with the frame and its clean-up. 10 of 10. |
| a call to the constructor of a member whose class has no type information | Name the class for its constructor's address (`struct Class_0040E880 { Class_0040E880(); ... };`); the call is then checked against that address. |
| slot 3 of a vtable: destructor call, then `test byte [esp+8],1` and a free | The function the compiler writes for `delete` (`--match '??_GClassName@'`). Define a constructor in the file so the compiler writes the vtable and that function with it; give the class its inline `operator delete`. 5 matched then. Since 15 December 2026 every scalar deleting destructor `class_map_pc.json` lists (1,118) is in the registry and no open function below 0x00650000 has one: the 7 left open here are closed (see "The research swarm (15 December 2026)"). |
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

## PC build: reading an exception frame (compiler study, 13 December 2026)

A function with a frame starts `push -1; push handler; mov eax, fs:[0]; push eax; mov fs:[0], esp`. The `push -1`
makes a dword on the stack, the **state slot**. The compiler writes a small number into it whenever an object
with a destructor comes to life or dies. If something throws, the run-time reads the number and runs the
clean-up code ("funclets") listed for it in the function's table. So the stores to that slot, read in order,
say which objects the source has, in what order, and which is inside which.

How this was measured. About 260 small sources were compiled with cl 13.10.3052 and the game's flags
(`/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4`), 158 of them a second time with `/G6`. Every rule was then checked
against the game: its 2,737 functions with a frame (`reports/eh_frames_pc.json`), of which 1,784 are matched
byte for byte (`reports/verified_registry.json`). Each rule below gives both counts and every exception found.
Each rule is checked by `portal/tests/test_eh_frames.py` (30 tests, 38 with the `/G6` and `/G7` variants), which
compiles the cases again wherever the compiler can run.

The words used below: **S=k** is a store of k to the state slot. A **dword** store is
`mov dword ptr [esp+N], k` (8 bytes); a **byte** store is `mov byte ptr [esp+N], k` (5 bytes). The value can
also come from a register that holds 0 or -1 (`mov [esp+N], ebx` after `xor ebx, ebx`).

### 1. Finding the state slot

* Right after the set-up the slot is at `[esp + locals + 8]`, plus 4 for every register pushed since.
* At an exit, `mov ecx, [esp+N]` reads the saved `fs:[0]`. The slot is 8 bytes above it: `[esp+N+8]`.
* `eh_frames.py` counts from the frame: the slot is `[ebp-4]`, the saved `this` of a constructor is
  `[ebp-0x10]`, a local is `[ebp-0x10]` or lower, an argument is `[ebp+4]` or higher.

### 2. The set-up

| After `mov fs:[0], esp` comes | The function starts with | In the game |
| :--- | :--- | ---: |
| `push ecx` (the function has exactly four bytes of locals) | `push -1` | 1,956 of 1,956 |
| `sub esp, N`, and the first block writes to the frame | `push -1` | 341 of 341 |
| `sub esp, N`, and the first block does not write to the frame | `mov eax, fs:[0]` | 259 of 259 |
| neither: no locals at all | `mov eax, fs:[0]` | 146 of 147 |

* "The first block" is the code up to the first jump or jump target. "Writes to the frame" means a store
  `mov [esp+N], ..` there: a state store, a local, the saved `this`. Pushes do not count.
* Use it backwards. **`mov eax, fs:[0]` first and then `sub esp`: nothing with a destructor is built before the
  first branch.** The first object is inside an `if`, a loop or behind an early return. **`push -1` first and
  `sub esp`: something is stored before the first branch**, usually the first object's state.
* With `mov eax, fs:[0]` first, the next load may slip in before the link:
  `push eax; mov eax, [esp+0x10]; mov fs:[0], esp`. 97 game functions show this, and in 18 more one
  instruction (`test byte ptr [guard], 1`, `cmp [esp+N], 0`) stands even before the `mov eax, fs:[0]`.
* The four-byte local of `push ecx` is very often the saved `this` of a constructor or destructor:
  `push ecx; push esi; mov esi, ecx; mov [esp+4], esi`. The funclets read it back (`mov ecx, [ebp-0x10]`).
* A third order, `push -1; mov eax, fs:[0]; push stub`, comes on a `sub esp` frame whose first block writes
  nothing to the frame when that block pushes all four registers and copies `ecx` into one of them (26 of 26
  in the game; they were not in the frame list when the table above was counted). See "The research swarm
  (15 December 2026)".
* Registers are saved after the locals, always in the order `ebx, ebp, esi, edi` (1,784 of 1,784 matched).
* Free functions, members, constructors and destructors have the same set-up (19 kinds compiled).
* `/G6` and `/G7` give the same set-up, the same state stores and the same table in 158 of 158 sources.
  The one difference found is a function-local static (section 9).
* Rests on 69 sources compiled both ways, and on the 600 game functions with `sub esp` (154 matched, 446
  open): no exception. The one exception in the last row is 0x0046E420, whose locals are over a page
  (`mov eax, 0x1A8C; call __chkstk`). Settled since: over a page the order follows the number of saved
  registers (see "The research swarm (15 December 2026)").
* 13 game functions start `push ebp; mov ebp, esp; and esp, 0xfffffff8` before the `push -1`. A test with an
  eight-byte object inside a loop did the same. What exactly asks for it was not studied.

### 3. The way out

Every exit is `mov ecx, [esp+N]` .. `mov fs:[0], ecx` .. `add esp, locals + 12; ret`, with the register pops and
the result in between. `push ecx` counts as four bytes of locals, so `add esp, 0x10` means four bytes, `add
esp, 0xC` means none. 1,783 of 1,783 matched functions; 1,915 exits read.

### 4. The state number: what the source has and what the bytes show

| The source has | The bytes show |
| :--- | :--- |
| `A a; g();` | `call A::A; S=0; call g; S=-1; call A::~A` |
| `A a; B b(1); C c; g();` | `S=0` after a, `S=1` after b, `S=2` after c; then `S=1; ~C; S=0; ~B; S=-1; ~A` |
| `A a; { B b; g(); } g();` | b is state 1 and goes back to 0: `S=0 .. S=1 .. S=0; ~B .. S=-1; ~A` |
| `{ A a; g(); } { B b; g(); }` | two states that both go back to -1: `S=0; S=-1; S=1; S=-1`. A number is never used twice. |
| `if (x) { A a; .. } else { B b; .. }` | the same: state 0 and state 1, both back to -1 |
| a loop body with a local | one state for it, set and set back on every pass |
| `use(T(1));` (a temporary) | like a local that dies at the end of the statement: `T::T; S=k; use; S=back; T::~T` |
| `use(mk(1));` (a call that returns an object) | the same, the state store comes after `call mk` |
| two temporaries in one statement | the second goes back to the first |
| `const T& t = mk(1);` | a state that lasts to the end of the block |
| `new A(1)` | a state for the fresh memory (section 7) |
| a function-local `static` with a run-time start value | a state for it (section 9) |
| a `try` block | two states with no funclet (section 8) |

* **Numbers follow the source text, top to bottom.** The table (`back_to` in `eh_frames_pc.json`) gives the
  nesting: a state goes back to the state of the object it lives inside, or to -1.
* **The numbers follow the source even when the compiler moves the code.** In a `switch` whose last case was
  laid out first, the first store in the bytes is `S=2`. So the state numbers give back the source order of
  blocks that the bytes show in another order.
* A store sits after the constructor's call. It can slide down past the next instructions (pushes for the next
  call), but it is always before the next call.
* Rests on 38 sources. On the game: in 780 pairs of stores that follow each other in straight-line code of
  matched functions, 771 move one step (into a child, or back to the parent), 7 go to a sibling at once, and 2
  skip states whose stores were removed (0x0045D9A0, 0x005FB9E0). For 73 matched functions that mix locals,
  `new` and statics, the source was compiled again and the first mention of each in the text compared with
  its state number: 73 of 73 in order.

### 5. Dword or byte, and stores that are missing

| You see | It means |
| :--- | :--- |
| a dword store of 0 or more | the slot held -1 just before (in the source's order): an object at the outermost level, not inside another |
| a byte store | the slot held another number from 0 to 255: the object is inside another, or a destructor of an inner object follows |
| a dword store of -1 | the last object alive dies |
| `S=0` then, later, a **dword** `S=1` with no `S=-1` between | two blocks side by side at the top level. The `S=-1` between them was removed as a dead store. |
| no `S=-1` before the last destructor | that destructor cannot throw (declared `throw()`, or inline without a call that can throw) |
| the function returns with the slot not at -1 | normal for a constructor, for `return new T;` and for a function that returns an object |
| fewer stores than states in the table | a store that nothing could observe was removed: `I a; I b; I c;` with inline constructors gives `S=0; S=2`, and still three states |

* The width follows from the path the value takes through the tree of states: a dword when that path
  touches -1 (or passes 255), else a byte. 780 of 780 pairs in the matched functions; 14 sources.
* The first store of a function is always a dword (1,781 of 1,781).

### 6. When there is NO frame, and when an object gets no state

An object gets a state only if something that can throw runs **while it is alive**: after its constructor has
returned and before its destructor starts. A function gets a frame only if at least one object has a state.

| The source | Frame? |
| :--- | :--- |
| `A a;` and nothing else; `A a; G = 1;`; `g(); A a;` | no |
| `A a; g();` with `g` an ordinary C++ function | yes |
| the same with `g` declared `throw()`, `__declspec(nothrow)` or `extern "C"` | no |
| arithmetic, division, float code, pointer writes, `memcpy`, an inline function without calls | no |
| a call through a pointer or a virtual call, even one declared `throw()` or `extern "C"` | yes |
| `new`, `delete` of a plain pointer, `dynamic_cast` while the object is alive | yes |
| `A a; A b;` and nothing else | yes, but **one** state: a's. b's constructor can throw while a is alive; nothing can while b is. |
| a class with an empty inline destructor (`~T() {}`) or none | no state, whatever happens |
| a class whose inline destructor does something (`~T() { G = v; }`) | a state; its funclet calls the compiler's own copy of the destructor, the function has the code in place |
| the whole function declared `throw()` | no frame at all, even with `A a; g();` |
| `delete p;` | no frame |

So when your build has a frame and the game has none, look for: an `extern "C"` or `throw()` missing on a
callee, a destructor that should be empty and inline, or a call that belongs before the object's constructor
or after its destructor. When the game has a frame and yours has none, the reverse.

Rests on 50 sources. On the game it agrees with the rows already in these notes (0x006F05B0, 0x0042DBE0, the
`om::EntityType<T>` constructors); no new count was made, because the registry does not say which calls of a
matched source can throw.

### 7. Constructors and destructors

**A constructor.**

| The source has | The bytes show |
| :--- | :--- |
| a base class with a destructor | `call Base::Base; S=0`. Its funclet is `mov ecx, [ebp-0x10]; jmp Base::~Base` (no `add`). |
| members with destructors | one state each **in the order they are declared in the class**, after the bases. Funclet: `mov ecx, [ebp-0x10]; add ecx, offset; jmp ~Member`. The first member of a class without a base has no `add` either. |
| an initialiser list in another order (`: b(2), a(1)`) | no difference: declaration order |
| virtual functions | the vtable store comes after the base's constructor and its state store, and before the first member's constructor. Without a base it is the first thing. |
| plain fields in the initialiser list | their stores sit **between** the member constructors' calls, in declaration order |
| plain fields assigned in the body | their stores come **after** the last member's constructor and its state store |
| an empty body, or one that cannot throw | the last base or member gets **no** state. One part only: no frame at all. |
| a local, a temporary or a `new` in the body | more states after the members', going back to the last member's |

* The states only go up: 0, 1, .., n-1, the first a dword, the rest bytes. A constructor never stores -1.
  632 of 633 matched constructors have exactly these stores (the other one, 0x005FB9E0, has an array of
  members and stores left out). Every state goes back to the one before (633 of 633) and the offsets in
  `this` rise with the state (633 of 633). 22 sources.

**A destructor.**

| The source has | The bytes show |
| :--- | :--- |
| bases and members, a body that can throw | (vtable store,) `S=n-1` as a dword, the body, then for each member, last declared first: a byte store one lower and its destructor; `S=-1` and the base's destructor last |
| an empty body | one state fewer: the member destroyed first needs none. One part only: no frame. |
| a base or member whose destructor the compiler wrote itself (its class declares none) | that destructor is expanded in place and brings its own states. For a base: after the members a **dword** store of a new number that goes back to -1 (0x00514E00, 0x0052FB20, 0x0052FC40). For a member: a state more, with a second saved pointer at `[ebp-0x10]` and the outer `this` at `[ebp-0x14]` (0x0045D9A0, 0x0042C420). |
| a base or member whose destructor is inline and cannot throw | the store before it is left out (0x00441130: one store, no `S=-1`) |

* 274 of 300 matched destructors have exactly n-1, .., 0, -1. Of the other 26, 21 start at n-1 and fall with
  stores left out, and 5 have an expanded destructor of a base or member as in the row above. 15 sources.

**An array of members or a local array** goes through `eh vector constructor iterator` and one state for the
whole array. Its funclet is `push ~A; push count; push size; (lea or mov) eax, ..; push eax; call eh vector
destructor iterator; ret`.

### 8. `new`, temporaries, objects by value, `try`

**`new T(args)`.**

| The source has | The bytes show |
| :--- | :--- |
| `new A(1)` | `call operator new; add esp, 4; mov [slot], eax; test eax, eax; S=k; je null; .. call A::A`. The state store is the last thing before the jump. Funclet: `mov eax, [ebp-N]; push eax; call operator delete; pop ecx; ret`. |
| code after it | `S=back` at the join of the two paths |
| `return new A(1);` | no store after it: the function leaves with the state still set |
| a class with its own `operator new` and `operator delete` | the same shape; the funclet calls the class's delete |
| a constructor declared `throw()`, or inline without a call that can throw | **no state**, no frame from this `new` |
| `new (heap) A(1)` with no matching `operator delete(void*, Heap*)` | no state, no frame |
| `new (7) A(1)` with a matching delete | a state; funclet `push 7; mov eax, [ebp-N]; push eax; call operator delete; add esp, 8; ret` |
| `new A[n]` | one state around the `eh vector constructor iterator` call; the funclet frees the memory |
| `delete p;` | nothing |

In the game, 469 `new` states in matched functions are all stored at the null test (432 ordinary, 37
placement). 25 sources.

**Temporaries and objects by value.**

| The source has | The bytes show |
| :--- | :--- |
| `byval(T(1));` or `byval(mk(1));` | no state: the object is built in the argument's place and the callee destroys it |
| `T t(1); byval(t);` | a copy constructor call into the argument's place; only `t` has a state |
| a function that **takes** an object by value | `S=0` as its very first store, before any call; `S=-1; call ~T` at the end; funclet `lea ecx, [ebp+4]` or higher |
| `return T(1);` or `return mk(1);` | no state: built straight into the caller's place |
| `T t(1); ..; return t;` | the returned object is **state 0** and the local state 1, so the first store is `S=1`. After the copy: `S=0` (a byte) and `~T` of the local; the function leaves in state 0. Funclet 0 tests a flag: `mov eax, [ebp-N]; and eax, 1; je skip; and [ebp-N], 0xfffffffe; mov ecx, [ebp+4]; jmp ~T`. |
| a temporary that may not be built (`x ? val(T(1)) : 0`, the right side of `&&`) | the same flag test in its funclet, with `lea ecx, [local]`; the function sets the flag bit when it builds the object |

* A funclet `lea ecx, [ebp+N]` with N positive is not always a parameter. The compiler also puts a local or
  temporary of a nested block into the place of an argument that is no longer needed (130 of the game's 974
  local funclets are at a positive offset). A parameter by value has its state set at the very start.
* 110 funclets in the game test a flag first. 24 sources.

**`try` / `catch`.** The game has none (0 of its 2,737 frames have a try block). For completeness: the function
gets `push ebp; mov ebp, esp` before the `push -1`, always saves `ebx, esi, edi`, stores `esp` at
`[ebp-0x10]`, and uses `[ebp-4]` as the state slot. Each `try` takes two states without a funclet (one for
the block, one for its handlers). The catch block's code is placed right behind the function's `ret` and ends
`mov eax, <where to go on>; ret`. 12 sources.

### 9. Function-local statics, and one more `/G6` or `/G7` tell

`static A s;` or `static int s = f();` gives `test [guard], 1; jne done; or [guard], 1; S=k; <start it>; S=back`
with a funclet that clears the guard's bit again. That funclet differs by flag:

| Flag | Funclet | Guard test |
| :--- | :--- | :--- |
| `/G7` | `mov eax, [guard]; and al, 0xfe; mov [guard], eax; ret` | `mov eax, 1; test byte ptr [guard], al` |
| `/G6` | `mov eax, [guard]; and eax, 0xfffffffe; mov [guard], eax; ret` | `mov cl, [guard]; mov eax, 1; test al, cl` |

Under `/G7`, when the test is lifted above `mov eax, fs:[0]` to be the function's first instruction, it is
`test byte ptr [guard], 1` with an immediate instead (0x004F7BA0, 15 December 2026).

All 377 static funclets in the game that clear one of the low 16 bits have the `/G7` form (`and al` 359,
`and ah` 18). The 72 matched functions among them were all matched with `/G7`. So a function with a
function-local static wants `/G7`. 5 sources, both flags.

### 10. The funclets and the tables behind the function

* In the object file each function has a `.text$x` section: its funclets, then its handler stub
  `mov eax, <record>; jmp ___CxxFrameHandler`. A `.xdata$x` section holds the unwind map (8 bytes a state:
  the state to go back to, the funclet) and then the 28-byte record (magic 0x19930520, number of states, the
  map, the try blocks).
* In the game all funclets and stubs lie at the end of the code, 0x00709FF8 to 0x007197EB; the records are in
  `.rdata`. For 1,177 of 1,188 functions with a frame of their own, the funclets are packed one after
  another in state order and the stub follows the last one.
* **Funclets come in the order the code was laid out, not in state order.** Nearly always that is the same.
  It differs for 18 game functions; for 16 of them the funclet order equals the order of the first state
  stores in the code (the other two could not be read). So when the funclets are out of state order, the
  compiler moved blocks, and the state numbers still give the source's order (section 4).
* 1,546 of the 2,737 functions push a handler stub that another function pushes too. The linker folded
  frames that are identical. Two functions with the same handler address therefore hold the same objects:
  same destructors, same places in the frame, same nesting.

### 11. Reading a frame off the bytes: a short recipe

1. `reports/eh_frames_pc.json` gives the number of states, what each funclet destroys and `back_to`.
2. Read the stores to the state slot in order (section 1). The first positive number says which object is
   built first **in the code**; the numbers themselves say the order **in the source**.
3. Funclet kinds: `lea ecx, [ebp-N]` a local or temporary; `mov ecx, [ebp-0x10]` (`add ecx, off`) a base or
   member of `this`; `mov eax, [ebp-N]; push eax; call delete` a `new`; a flag test first, a temporary that
   may not exist or the returned object; a guard bit cleared, a static.
4. A state whose `back_to` is another state is inside that one: a nested block, a later declaration in the
   same block, or a temporary in an expression that uses the outer object's life.
5. States that go back to the same parent and follow each other are side by side: two statements with a
   temporary each, two blocks, the arms of an `if`.
6. Count the stores against the states (section 5) before deciding an object is missing: a store can be gone
   while the state is still in the table.
7. If the sizes differ by a whole frame (`A a; g();` is 74 bytes with it and 24 without), go to section 6.

### What stayed unsettled

* Why the first block decides between `push -1` first and `mov eax, fs:[0]` first. The rule is measured
  (600 of 600 game functions with `sub esp`), not explained. For frames over a page the order follows the
  number of saved registers instead (settled 15 December 2026, see "The research swarm (15 December 2026)").
* What asks for the aligned frame (`and esp, 0xfffffff8`) seen in 13 game functions.
* How many copies of the exit a function with several `return`s gets. Tests gave one or several.
* `new A[n]` called the plain `operator new` and `operator delete` in these tests (no headers). Whether the
  game uses the array forms was not looked at.
* The "no frame" rules of section 6 rest on test compiles and on single game functions named in older rows
  of these notes, not on a count over the registry.
* 937 open functions were read only up to their first `ret` (their sizes are not on record). There the walk
  and width rules hold for 814 of 825 pairs of stores; the 11 others were not looked at one by one.

### 12. The unsettled points of this study, settled (round 2, 14 December 2026)

About 120 more test compiles (`/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4`, some `/G6`), the game's bytes, and the
registry. Tests: `portal/tests/test_eh_frames_round2.py` (5 tests, in `tool.diff`).

**Frames over a page (`mov eax, N; call __chkstk`).** The game has 3. Section 2 counted one of them,
0x0046E420, under "no locals at all" by mistake. Its first block does write to the frame (`mov [esp+0x20], esi`),
so the "neither" row is 146 of 146.

| The frame | Starts with | Tests | Game |
| :--- | :--- | ---: | ---: |
| aligned (`push ebp; mov ebp, esp; and esp, -8`), any size | `push -1` after the `and`, whatever the first block holds | 7 of 7 | 13 of 13 |
| over a page, not aligned | by the saved registers, not the first block: up to two, `mov eax, fs:[0]` first; three and `mov esi, ecx`, `push -1; mov eax, fs:[0]; push stub`; four and `mov esi, ecx`, `push -1; push stub; mov eax, fs:[0]` (15 December 2026, see "The research swarm (15 December 2026)") | about 30 low-pressure tests, and the four-register one | 1 of 1 |

So the first-block rule of section 2 is for `sub esp` and `push ecx` frames only. 0x0046E420's set-up (`push -1`
first, over a page) is reproduced byte for byte by a member with four saved registers and `this` copied into
`esi`. Why the scheduler moves the `fs:[0]` load is still not explained.

**What asks for the aligned frame.** No flag. The compiler aligns by itself:

| The source | Aligned from |
| :--- | :--- |
| an **8-byte** local object, member calls on it | 13 calls (12 no). 4, 12, 16 to 120 bytes: never, even at 40 |
| `char buf[N] = {0};` / `= "";` | N = 124 with a frame, 132 without |
| a loop that zeroes a char array (becomes `rep stosd`) | N = 120 |
| `memset(buf, 0, n)` with n not constant | N = 2000 (1999 no): `n` is a parameter, and any read of a stack parameter gives 2000 |
| a struct copied local to local (`rep movsd`) | 128 bytes, with or without an exception frame (100 no); 2000 when the function reads a stack parameter. The older "with a frame 2000" was that case (see "The research swarm (15 December 2026)") |
| a `double` added up in a loop | yes. One `double` used straight through: no. `__int64`: no |

In the game: 59 aligned functions, 13 with a frame, all below 0x00650000. Of those 13, 5 fill a local array
(`rep stosd`), 3 copy one (`rep movsd`) and 5 hold 8-byte objects used many times (0x00409380: 60-odd calls,
now matched). `__declspec(align(8))` is never needed: taken out of the three matched sources that have it
(0x00643870, 0x006434A0, 0x004860F0), the bytes stay the same.

**`new A[n]`, `delete[] p`.** The game has no separate array operators. 4 heap `new A[n]` call OperatorNew
(0x0043CE00), 6 call AllocateInHeap (0x0043CE20, `new (heap) A[n]`), and all 12 `delete[]` call OperatorDelete
(0x0043CE70).

| Source | Calls |
| :--- | :--- |
| no header, no `operator new[]` declared | `??2` / `??3`: the checker ties them. **Write it this way.** |
| `#include <new>` or `operator new[]` / `delete[]` declared | `??_U` / `??_V`: the checker does not tie them |
| `new (3) A[n]` with only `operator new(unsigned, int)` declared | that operator. With no matching delete: no state (0x00494160) |

`??_L` (the `eh vector constructor iterator`, 0x0070284D) has no registry entry, so constructors that build
arrays fail on that one tie (0x00494160: 154 of 154 bytes).

**Section 6 on the whole game.** 540 functions below 0x00650000 destroy a local whose destructor a funclet
names. 532 have a frame. The other 8 (7 matched) all fit section 6. Between the constructor and the
destructor there is only: memory reads (0x00464310), a `delete` (0x00484DF0, 0x00493D50), or an inline push
into a vector, i.e. placement new (0x005C51E0, 0x005DBE20, 0x005E18A0). In 127 matched sources with no frame
that mention a destructor, taking out `throw()` and `extern "C"` gave no frame in any.

**Also found.** `eh_frames_pc.json` missed 29 functions that have a frame. 26 have the prologue `push -1; mov eax, fs:[0]; push stub` (0x0050A3E0), which `eh_frames.py` did not read until 14 December 2026; the other 3 (0x00540C50, 0x00541300, 0x00541410) were missing from the function list when the file was last made. The file now lists 2,763 (`portal/tests/test_eh_frames_tool.py`).

**Still open.** The exact cost rule behind the array sizes above (0x0046E420's prologue is settled, and the
thresholds are measured exactly, in "The research swarm (15 December 2026)").

## PC build: idioms from the Direct3D context class (rounds 1235, 1236)

All "pc:" (measured on PC functions that VERIFIED; not re-measured on Xbox).

| What the PC bytes show | What was written |
|---|---|
| `mov eax,[esp+4]; mov [eax],ecx; ret 4` with EAX = the caller's place on return (an extra first stack argument) | A small class **with a copy constructor** returned by value (`Colour GetClearColour() { return m_state->colour; }`); `return Colour(0);` is `mov dword ptr [eax],0`. |
| `add eax,14h; mov [eax],edx; mov [eax+4],edx; ..` (the base moved once, small displacements after) | The stores go through a pointer to the sub-object: `Four* f = &p->m_14; f->a = a; f->b = b; ..`. Direct `p->m_14.a = a;` keeps the big displacement on every store. |
| `lea eax,[edx+1]; mov esi,eax; shl esi,5; sub esi,eax; .. [eax+esi*4]` for element n of an array of 0x7C-byte elements | Plain `block->lights[n].enabled`: the compiler folds the member's offset into the index when offset + array start equals the element size. |
| `mov [esp+8],0; mov [esp+4],eax; jmp [edx+20Ch]` at the end of a member | An ordinary last statement `vfunc(n, 0);` whose arguments take the same bytes as the member's own: a tail call. With different argument bytes it is `push; push; call [..]; ret N`. |
| `push args; push obj; call [vtbl+off]` on an interface pointer | COM: the interface is a struct of pure virtual `__stdcall` methods in SDK order (`m_device->SetRenderState(state, value);`). |
| `fld [esp+8] .. fstp [mem]` for a float copy where an integer `mov` pair is usual | Both are `member = value;`; nothing to spell. In test compiles the copy goes through the FPU when the destination has an index register (`arr[i] = v`) or when two paths join before one store; an `if` around the store alone does not do it. |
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

The register choices below almost never come from switches: `/O1`, `/Ox`, `/G5`, `/G6`, `/G7` and `/Ob0` gave
the same registers for the same source in these tests. Not always: 0x00493740's earlier text puts two values in
EBX and EBP one way under `/G6` and the other way under `/G7` (see "The research swarm (15 December 2026)").
When a near miss differs only in registers, change the source, not the flag.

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
| `and edx, 0xf; cmp dl, 1` on a 4-bit field where yours shifts or masks differently (0x0049ACB0) | A bit-field compared as `1 == x->m_Kind`, the constant on the left. It is the order that does it: `field == 1` gives `and dl, 0xf`, one byte shorter. `int` and `unsigned` fields give the same bytes here (measured 13 December, see "Bit-fields wider than one bit"). |
| A constant kept in a register (`or ebp, -1` for two `-1` stores) loaded **just before its first use**, where yours loads it many stores earlier (0x00573870, the last 64 bytes of a 1,059-byte constructor) | The members from that first use on are **one sub-object with its own inline constructor** (`struct Field40C { ...; Field40C() : a(0), b(0), c(0xFFFFFFFF), d(-1.0f), e(-1) {} };`). As plain members of the class, the compiler hoists the load to the top of the straight run of stores. Try the groupings around the first use: here +0x40C..+0x418 gave 1059/1059, +0x410..+0x418 gave 1044 and +0x408..+0x418 gave 1050. |
| Every byte matches but check says an address in the exception frame `could not be tied` (0x00573870) | A destructor called from an unwind step belongs to a class with a plain name. Name that class for the destructor's address (`Class_00571570` for the base whose destructor the first unwind step jumps to) and say in a comment what the type information calls it. |
| A bitset cleared with `rep stosd` after `add ecx, 0x1f` / `shr ecx, 5` / `je` (0x004A17C0) | A plain `for` over the words with the count in a local: the compiler turns that fill into `rep stosd`. It stays a counted loop of `mov [p], 0` only when the count or the pointer is read from a member each time round (see "Loops that are not there any more"). |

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

None of these gives a bare `call; ret`, and neither does `/GL`; only `/Oy-` does (open puzzle 4, solved
15 December 2026; no PC function needs it). The answer for 0x004F1DF0 was simpler,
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
  `edx`; a small test helper gets all three (`ecx`, `edx`, `eax`) and is reached with a jump. An argument the
  callee keeps in EBP is always pushed.
* So a callee and its callers are one piece of work. Match the callee first, then every caller reuses
  its body.
* Others had found the caller half already: 22 matched functions call such a callee, each with a
  `static __declspec(noinline)` copy of it. For 28 open functions a body is therefore already in the
  registry, inside a matched caller's file. Most are stand-ins that only give the caller its shape, but
  0x004E4950 matches as it stands (from 0x004E52A0's file) and 0x004E6FC0 is 116 of 122 bytes.
* **How many:** about 12 callees and 20 callers, about 25 KB (see "The research swarm (15 December 2026)").
  An older count here said 213 functions and 115 KB: its scan took four writes for reads (`or reg,-1`, the compiler's
  `reg = -1`, mostly exception-state stores; `npad` filler such as `lea ebx,[ebx]`; `mov bl,al` before
  `test bl,bl`; `or ax,0FFFFh`). With those fixed, 34 functions below 0x00650000 read a register they were
  not given, 26 of them matched.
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
* **Except when one side is an `int`.** The int is the one loaded, whichever side it is on: `if (x < p->n)` is
  `fild n; fcomp x` with the mask and jump of `>`. Read such a compare the other way round.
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
Seen in all eleven variants of 0x0054CD70 that were compiled both ways. **In the game it is not a tell on its
own**: 44 functions proved `/G7` have `fcompp` and 17 have `fcomp st(1)`, and 15 recorded `/G6` have `fcompp`
(see "The research swarm (15 December 2026)"). Settle the flag from the integer tells. A helper that compiles
your file for a side-by-side view must use the flag the checker settled on, or it shows differences that are not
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

The same holds for a plain read of a global. 0x004223F0 calls a function and then reads a global: declared
`extern`, the compiler copies the call's result out of `eax` first; file-local, it reads the global first, as
the game does. **The portal's starter code now offers every reading a second time with its globals
file-local** (`disasm_synth.file_local_data`), so `agent.py packet` and the easy pass try it by themselves.
Tried on the 1,169 open PC functions of up to 160 bytes below 0x00650000, that alone matched functions the
plain starter does not (0x0048D470, 0x00636A90, 0x0047BFB0, 0x005776B0 among them).

**Which register a value that is read and pushed at once goes in** says where it was written:

| The source | Register |
| :--- | :--- |
| the read written inside the call, `f(argv[2])` | a scratch register: `eax` for the first call, `ecx` for the second |
| a named local of any type, or the parameter of an inline helper | the callee-saved register the pointer was in (`mov esi,[esi+8]`), when the pointer is not needed again |
| a named local while the pointer is still needed | scratch, but `eax` |

`eax` and then `ecx` means both reads are written inside their calls in the function's own body: no
locals, no inline helper taking the text.

### The order of two instructions that do not depend on each other

Inside one stretch of code with no jump in it, the compiler sorts the instructions again from what each
needs and from how slow it thinks each one is. **The order of two independent statements in the source
does not show, except for stores** (stores keep the source's order: see "The order of stores, pushes and loads in a straight run" below): about 40 pairs were swapped and every pair gave the same bytes. The one exception is a
store followed by a read that might touch the same memory; those keep the source's order (see the section
above).

What does change the order is how slow the compiler takes a float instruction to be. After a slow one it
moves ready integer instructions in front of whatever waits for the result. And **the same
`fmul dword ptr [address]` counts as slower or quicker by what the address is**:

| The float instruction before the compare reads | Order |
| :--- | :--- |
| a float literal (`* 0.125f`, `/ 8.0f`) | the integer `and` first, then `fcomp` |
| a `const` whose value this file gives (`static const`, a const table) | `and`, then `fcomp` |
| a member, or an argument on the stack | `and`, then `fcomp` |
| a global whose value the compiler cannot see (`extern float`, `extern const float`, a non-const `static`) | `fcomp`, then `and` |
| nothing (no arithmetic before the compare), or `fchs` | `fcomp`, then `and` |

Found on 13 December 2026 from 0x0054CD70 (the car AI's check for being stuck), which was 6 bytes short
for exactly this: the game compares first and masks the sign bit after. About 900 compiles. Changing the
helpers, the scopes, the keywords, the statement order and every switch left the order alone; reading the
0.125 as a variable (`extern const float DAT_00746134;`) gave the game's.

So when two neighbouring instructions are swapped and everything else is the game's, do not reorder
statements. Look at the float instruction just before: if it reads a constant from an address, declare that
address as an `extern const float` and use it by name instead of writing the number. The effect is relative:
one more or one fewer integer instruction in the same stretch can flip it as well, so check by compiling.

Every table in the sections above is checked by `portal/tests/test_compiler_facts.py`, which compiles
each case again wherever the compiler can run.

### Bit fields, flags and integer arithmetic

Measured on 13 December 2026 with cl 13.10.3052 under both flag rows (`/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4` and
the same with `/G6`): 292 compiles, about 5,500 small functions. Every rule was then looked for in the
9,956 matched PC functions that have their own source (6,027 recorded on the `/G6` row, 3,929 on `/G7`; most
`/G6` records are functions that give the same bytes both ways, inside `/G7` units: see "Flags map and file
order" in "The research swarm").
"Compiles" below counts test functions; "corpus" counts matched game functions or instructions in them.
Each rule is checked by `portal/tests/test_bits_and_ints.py` (45 tests), which compiles the cases again
wherever the compiler can run.

The first thing to take from this section: **most of what looks like a different way of writing a flag or
an increment is the flag row, not the source.** Settle `/G6` or `/G7` first, then read the source off the
bytes.

#### 1. /G6 or /G7, told from integer code

Same source, two rows. Seen in every test compile of the form; the corpus columns count instructions.

| The source | `/G7` | `/G6` | Corpus `/G7` | Corpus `/G6` |
| :--- | :--- | :--- | ---: | ---: |
| `x++`, `x += 1` on a register | `add eax, 1` | `inc eax` | 1,646 `add/sub r,1`; real `inc/dec r`: 4, all inside signed `% 2^n` | 796 `inc/dec`; 0 `add/sub r,1` |
| the same on a member or global | `add dword ptr [m], 1` | `inc dword ptr [m]` | 310; 0 `inc [m]` | 20 `inc/dec [m]`; 0 real `add [m],1` |
| `x--` on a register or through a pointer | `add ecx, -1`, `add dword ptr [ecx+4], -1` | `dec` | 92 + 86; 0 `sub [reg+N],1` | 0 |
| `x--` on a global or a stack local | `sub dword ptr [G], 1`, `sub dword ptr [esp+N], 1` | `dec` | 22 + 20 | 0 |
| `x * 2`, `x << 1` after another step | `add eax, eax` | `shl eax, 1` | 467 `add r,r`; 0 `shl r,1` | 10 `shl r,1`; 6 `add r,r` |
| `x * 7`, `x * 100`, `x * 1000` | `lea`/`sub`/`add`/`shl` chain | `imul eax, eax, 7` | 13 real `imul r,r,N`, every N is 6000 or more | 23 |
| `if (m == 0)`, `if (m < 0)`, member with an offset | `cmp dword ptr [ecx+4], 0` | `mov eax, [ecx+4]` / `test eax, eax` | 1,833 `cmp [reg+N],0` (stack slots not counted) | 0 byte or dword `cmp [reg+N],0`; 1,443 load + `test` |
| `if (flags & 0x80)` (bit 7 of a byte) | `test byte ptr [m], 0x80` | `mov al, [m]` / `test al, al` / `js` | 17 | 0 |
| `if (flags & 0x200)` on a dword | `test byte ptr [m+1], 2` | `mov eax, [m]` / `test ah, 2` | 1 `test ah` (a local copy, see 2) | 34 |
| `if (flags & 0x20000)` on a dword | `test byte ptr [m+2], 2` | `test dword ptr [m], 0x20000` | 0 dword tests in 326 | 14, all in libpng 0x006B8290..0x006BC960 |
| `flags \|= 0x200` on a dword | `or byte ptr [m+1], 2` | `or dword ptr [m], 0x200` | 0 dword `or`/`and` of one bit above bit 6 | 8 |
| two bits changed at once in a dword | `and al, 0xFD` / `or al, 1` | `and eax, 0xFFFFFFFD` / `or eax, 1` | | |
| `return a == b;` (two ints) | `xor edx,edx; cmp; sete dl; mov al,dl` | `sub eax,[b]; neg eax; sbb eax,eax; inc eax` | | |
| a bit-field or `unsigned char` read into an `int` | `mov al, [m]` / `and eax, 1` | `xor eax, eax` / `mov al, [m]` / `and eax, 1` | | 10 |
| a run-time value stored in a bit-field | `xor dl, [m]` / `and dl, 2` / `xor [m], dl` | `mov al, [m]` / `xor dl, al` / `and dl, 2` / `xor al, dl` / `mov [m], al` | | |

Exceptions found, all checked:

* `/G6` does compare in memory when the address is a bare register (`cmp dword ptr [ecx], 0`; corpus 72)
  and for every 16-bit compare (`cmp word ptr [m], 0`; corpus 24). Two more corpus cases use an index.
* `/G7` does use `imul r, r, N` when the chain would be too long: 6000, 7777, 10000, 18000, 100000 in test
  compiles (1000 is still a chain of 8). 59 constants up to 3600 compiled, none with `imul`.
* Bytes that are really a jump table (or the filler after a function) decode as `inc`/`dec`/`imul`/`add`:
  37 of the 41 `/G7` "inc/dec" hits, two `/G7` `imul` hits (0x004A6AF0, 0x0069E270) and the one `/G6`
  `add [m], 1` hit (0x006B8290) are that. The other 4 `/G7` hits are the signed `% 2^n` form.
* When the function already has the constant 1 in a register, the increment is `add [m], edi` (corpus
  0x00413B10, 0x00414120, 0x00596AA0, 0x006DE310), and a one-bit set is `or byte ptr [m], bl`
  (0x005503E0, 0x005CCD30).

`x++`, `++x`, `x += 1` and `x = x + 1` give the same bytes (4 spellings x 2 rows, and 4 spellings of the
decrement). The source cannot be told apart; do not spend tries on it.

#### 2. One-bit flags

A one-bit bit-field and a plain flag word tested with `&` give **the same bytes** for a test, a set and a
clear. What shows is the size of the declared type, not "bit-field or mask". Compiles: 55 declarations
(`bool`, `unsigned`, `int`, `unsigned char`, `char`, `unsigned short`, `short` bit-fields and `unsigned`,
`int`, `unsigned short`, `unsigned char` flag words, bit 0 to 31) x 13 operations x 2 rows = 1,430
functions.

| The source has | `/G7` bytes | Notes |
| :--- | :--- | :--- |
| `if (p->flag)`, `if (p->f & 4)`, any type | `test byte ptr [m + bit/8], 1 << bit%8` / `je` | 7 bit positions x 3 kinds, no exception. `/G6`: see table 1. |
| `if (!p->flag)` | the same with `jne` | |
| `p->flag = true`, `f \|= 4`; `bool`, `char`, `short` typed | `or byte ptr [m], 4` | |
| the same; `int` or `unsigned` typed, bit 0..6 | `or dword ptr [m], 4` (`83 49 xx 04`) | bit 7 and up: `or byte ptr [m+k], ..` |
| `p->flag = false`, `f &= ~4` | `and byte ptr [m], 0xFB` / `and dword ptr [m], 0xFFFFFFFB` | same split |
| `p->flag = b` (run-time `bool` or `int`) | `[shift b]` / `xor b, [m]` / `and b, mask` / `xor [m], b` | the xor-and-xor merge. The unit's top bit: `mov old,[m]` / `and old,0x7F..` / `shl b,N` / `or` / `mov [m]` |
| `if (b) f \|= 4; else f &= ~4;` | `test dl,dl` / `je` / `or ..` / `ret` / `and ..` | a branch, two endings |
| `f = (f & ~4) \| (b ? 4 : 0)` | `neg edx` / `sbb edx,edx` / `and edx,4` / `or` / `mov [m]` | |
| `p->flag = !p->flag` (bit-field) | `mov eax,[m]` / `mov edx,eax` / `not edx` / `xor edx,eax` / `and edx,mask` / `xor edx,eax` / `mov [m],edx` | 7 instructions |
| `f ^= 0x200` (flag word) | `xor dword ptr [m], 0x200` | not narrowed to a byte, on either row |
| `p->flag = q->flag`, unsigned or `bool` | `mov eax,[q]` / `xor eax,[p]` / `and eax,mask` / `xor [p],eax` | |
| the same, `int flag : 1` (signed) | `mov eax,[q]` / `shl eax,k` / `sar eax,k` / then the same | the shift pair is the sign |
| `return p->flag;` from a `bool` function, `bool` field | `mov al,[m]` / `shr al,k` / `and al,1` | bit 0: no `shr`; bit 7: no `and` |
| `if (p->flag) return false; return true;` | `mov al,[m]` / `shr al,k` / `not al` / `and al,1` | |
| `return p->flag;` as `int`, `unsigned` field | `mov eax,[m]` / `shr eax,k` / `and eax,1` | |
| `return p->flag;` as `int`, `int flag : 1` | `mov eax,[m]` / `shl eax,31-k` / `sar eax,31` | the value is 0 or -1 |
| `if (!p->b) { p->b = true; .. }`, `if (p->a) p->b = true;` | `mov al,[m]` / `test al,2` / `jne` / `or al,2` / `mov [m],al` | test and set of one unit with nothing between: the set is done in the register |

You see this, write that:

| The game has | Write |
| :--- | :--- |
| `or dword ptr [m], 4` (bit 0..6) | An `unsigned`/`int` bit-field or flag word. A `bool x : 1` cannot give it. |
| `or byte ptr [m], 4` where `[m]` is the first byte of the flags | A `bool`/`unsigned char` bit-field or a byte flag member (or a `short` one). On `/G7` an `unsigned` one would have been a dword `or`. |
| `or byte ptr [m+1], 2` on `/G7` | Either type; look at how bit 0..6 of the same flags are set elsewhere. |
| `or dword ptr [m], 0x200` (four-byte constant) | The `/G6` row and a dword flags member. |
| `test dword ptr [m], imm32` on a `/G7` function | The mask has bits in two different bytes (`f & 0x101`), or a bit-field is compared with 0 with the constant on the left (`if (0 == p->f)`: `test dword ptr [m], 0x20` for one bit, `0x0F` for four; 0x004A53A0, 0x00414F70). Otherwise one bit never gives it. |
| `xor/and/xor` against the member | A bit-field assigned a run-time value. A flag word needs `if/else` or `neg/sbb` to do the same. |
| `shl r,k` / `sar r,k` before a bit-field is used | The field is signed (`int x : n`). |
| `mov al,[m]` / `test al,al` / `js` on a `/G7` function | The flags were copied to a local first (`unsigned char v = m_Flags; if (v & 0x80)`), corpus 0x0049E4D0. Same for `mov eax,[m]` / `test ah, 9` (0x004B6920). |
| `or al, 2` / `mov [m], al` after a `test al, ..` | The set sits right after a test of the same flags, in one `if`. |
| `or byte ptr [m], bl` | A plain set; `bl` already holds the same constant for another use. |

Corpus, source by source (`corpus_bits.py` reads the bit-field declarations out of each matched source):
69 statements `field = true/false` on one-bit fields in matched functions. 34 are the single instruction
the table gives. 35 are merged with a neighbour or done in a register after a test; the 8 functions behind
them were read and all follow the rules of this section and the next. None has the other operand size.
48 conditions on one-bit fields: 32 are the byte test, 16 read the bit as a value (`shr`/`and`).

#### 3. Bit-fields wider than one bit

Compiles: 44 declarations x 14 operations x 2 rows = 1,120 functions (3 and 6 bits, at the bottom, the
middle and the top of `unsigned`, `int`, `unsigned char`, `signed char`, `unsigned short`, `short`).

| The source has | Bytes (`/G7`) |
| :--- | :--- |
| `return p->f;` unsigned | `mov eax,[m]` / `shr eax,pos` / `and eax,mask` (bottom field: no `shr`; top field: no `and`) |
| `return p->f;` signed | `mov eax,[m]` / `shl eax,32-pos-width` / `sar eax,32-width` |
| `if (p->f == 2)` | `mov eax,[m]` / `and al,mask<<pos` / `cmp al,2<<pos` : compared in place, never shifted. Signed and unsigned alike. |
| `if (2 == p->f)` | `and eax,mask` / `cmp al,..` : the `and` is on the whole register, one byte longer |
| `if (p->f == 0)`, `if (p->f)` | `test byte ptr [m+k], mask` |
| `if (0 == p->f)` (one bit or wider) | `test dword ptr [m], mask` on `/G7` too; used twice, the mask goes to a register (15 December 2026, 0x004A53A0) |
| `if (p->f > 2)` unsigned | `and al,mask` / `cmp al,2<<pos` / `jbe` |
| `if (p->f > 2)` signed | `and al,0xFC` / `shl eax,k` / `cmp eax,0x40000000` / `jle` |
| `if (p->f == v)`, two compares of one field, `switch (p->f)` | the field is taken out first (`shr`/`and`, or `shl`/`sar`), then `cmp` |
| `p->f = 0` | `and dword ptr [m], ~mask` |
| `p->f = 7` (all ones, unsigned) | `or dword ptr [m], mask` |
| `p->f = 3` (anything else) | `mov eax,[m]` / `and al,0xEF` / `or al,0x0C` / `mov [m],eax`: only the bits that must change (`/G6`: `and eax,0xFFFFFFEF` / `or eax,0x0C`) |
| `p->f = v` | `lea eax,[edx*4]` / `xor eax,[m]` / `and eax,mask` / `xor [m],eax` (top field: `and`/`shl`/`or`/`mov`) |
| `p->f++` | `lea edx,[eax+1]` / `xor edx,eax` / `and edx,7` / `xor edx,eax` / `mov [m],edx` |

Reading it backwards: `and al, 0x3F` / `cmp al, 2` is a field compared with a constant written
`field == 2`; `and eax, 0xF` / `cmp al, 1` is `1 == field`. The existing row on 0x0049ACB0 credits the
signed type and the order; in test compiles the order alone does it, and `int` and `unsigned` fields give
the same bytes for one equality test (2 declarations x 4 forms). The sign shows only where the value is
needed: a `<`/`>` test, two compares, a `switch`, a copy.

#### 4. Several fields stored in a row

Compiles: 4 base types x 24 cases x 2 rows, and 4 flag-word types x 32 cases x 2 rows = 414 functions.

* Constant stores to bit-fields of **one storage unit** are merged into one operation, in whatever order
  they are written: `a = 1; b = 1;` and `b = 1; a = 1;` and `a = b = 1;` are all `or dword ptr [m], 3`.
* All true: one `or`. All false: one `and`. Mixed: `mov r,[m]` / `and` / `or` / `mov [m],r`.
* The merge goes across an unrelated store between them. `/G7`: `or [m], 3` then the other store. `/G6`:
  `mov eax,[m]` / `or eax,3` / the other store / `mov [m],eax`. So a load and a store of the flags with a
  foreign store between them is the `/G6` row, not a local variable.
* A call between them stops the merge: two separate `or`s.
* `bool` and `char` bit-fields live in **one byte each unit**; fields in two bytes are two byte
  instructions (`mov al,1` / `or [m],al` / `or [m+1],al`). `unsigned` fields in two bytes of one dword
  are one `or dword ptr [m], 0x101`.
* A constant and a run-time value in one unit: the xor-and-xor merge, then `or al, 1`, one store.
* Flag words do the same: `f |= A; f |= B;` is `f |= A | B`; `f &= ~A; f |= B;` is `f = (f & ~A) | B`.
* `if (a || b)` on two one-bit fields is one `test byte ptr [m], 3`. `if (a && b)` is `mov al,[m]` /
  `test al,1` / `je` / `test al,2` / `je`.
* `(f & (A|B)) == A` is `mov eax,[m]` / `and al,3` / `cmp al,1`; `== (A|B)` is `and eax,3` / `cmp al,3`.

Corpus: 0x005A3A80 (`m_Flag2 = 0; m_Flag3 = 0; m_Flag4 = 0;` is one `and byte ptr [esi+0x60], 0xE3`),
0x0060B330 (a constructor's 27 fields become a handful of `and`/`or`), 0x0060A250 (test then clear in
`al`).

#### 5. Byte or dword access to the same flags: what decides

1. **The flag row first.** On `/G7` one bit is touched through its own byte, whatever the declaration, with
   one exception: a bit-field compared with 0 written `0 == p->f` is tested as a dword ("The research
   swarm", floats table). `test dword ptr [ecx+0x170], 0x8000` and `or dword ptr [m], 0x200` are `/G6` forms.
2. **Then the type's size**, and only for bits 0..6 of a set or clear: `or dword ptr [m], 4` says a 4-byte
   type; `or byte ptr [m], 4` says a 1- or 2-byte type.
3. **A mask across two bytes** (`0x101`, `0x18000`) is the one thing that gives a dword (or word) test or
   `or`/`and` on `/G7`. Two bits in one upper byte (`0x8100`) stay a byte: `test byte ptr [m+1], 0x81`.
4. `^=` is never narrowed: `xor dword ptr [m], 0x200`, `xor word ptr [m], 0x200` say the member's size.
5. A `short`-typed field: `or word ptr [m], 0x101` when the mask spans both bytes, bytes otherwise.

#### 6. A comparison as a 0-or-1 value; bool returns

Compiles: 52 expressions x 7 uses x 2 rows = 728 functions, plus 32 probes. `x` is an `int` member.

| The source has | Bytes (`/G7`) |
| :--- | :--- |
| `return x != 0;`, `return !!x;`, `return x ? 1 : 0;` (bool or int function) | `xor eax,eax` / `cmp [m],eax` / `setne al` |
| `if (x != 0) return true; return false;`, `return x ? true : false;` | `cmp [m],0` / `setne al` : no `xor` |
| `return x == 5;` | `xor eax,eax` / `cmp [m],5` / `sete al` |
| `return a == b;` two members, signed | `mov eax,[a]` / `xor edx,edx` / `cmp eax,[b]` / `sete dl` / `mov al,dl` (`int` function: `mov eax,edx`) |
| `return ua < ub;` unsigned | `mov eax,[a]` / `cmp eax,[b]` / `sbb eax,eax` / `neg eax` |
| `return ua >= ub;` | `cmp` / `sbb eax,eax` / `add eax,1` (`/G6`: `inc eax`) |
| `if (ua < ub) return true; return false;` | `cmp` / `setb al` (`seta`, `setae`, `setbe` likewise) |
| `return f() != 0;` (the value is already in `eax`) | `neg eax` / `sbb eax,eax` / `neg eax` |
| `return f() == 0;`, `return !f();` | `neg eax` / `sbb eax,eax` / `add eax,1` (`/G6`: `inc eax`) |
| `if (f()) return true; return false;`, `g(f() != 0)`, `m_Bool = f() != 0;` | `test eax,eax` / `setne al` |
| `return true;` / `return false;` in a `bool` function | `mov al,1` / `xor al,al` |
| `return 1;` / `return 0;` in an `int` function | `mov eax,1` / `xor eax,eax` |
| `return a && b;` in a `bool` function | branches, then `mov eax,1` / `xor eax,eax` : the full register |
| `if (a && b) return true; return false;` | branches, then `mov al,1` / `xor al,al` |
| `return m_Bool;` | `mov al,[m]` (`int` function: `movzx eax, byte ptr [m]`) |
| `return !m_Bool;` | `xor eax,eax` / `cmp byte ptr [m],al` / `sete al` |
| `return (f & C) != 0;`, `return !!(f & C);`, `(f & C) ? 1 : 0` | `mov eax,[m]` / `shr eax,8` / `and eax,1` |
| `if (f & C) return true; return false;` | `mov eax,[m]` / `shr eax,8` / `and al,1` |
| `if (f & C) return false; return true;` | `shr eax,8` / `not al` / `and al,1` |
| `return (f & C) == C;` | `and eax,C` / `xor ecx,ecx` / `cmp eax,C` / `sete cl` / `mov al,cl` (`/G6`: `sub`/`neg`/`sbb`/`inc`) |

So: `mov al,1` and `xor al,al` mean a `bool` (or `char`) result; `mov eax,1` in a `bool` function means a
`&&`/`||` expression was returned directly. `and al,1` at the end means `if (..) return true; return
false;`, `and eax,1` means the expression was returned. Corpus: 585 matched functions contain
`mov al, 1`; the source of all 585 has a `bool` or `char` in it. `xor r,r` / `cmp` / `setcc`: 160 on
`/G7`, 29 on `/G6`. `neg r` / `sbb r,r`: 54 and 19.

#### 7. Multiply, divide, remainder

Compiles: 884 functions. `int` and `unsigned` give the same bytes for every multiplication (232 pairs).

| The source has | Bytes |
| :--- | :--- |
| `x * 3`, `* 5`, `* 9` | `lea eax,[ecx+ecx*2]` (`*4`, `*8`) |
| `x * 7` | `/G7`: `lea eax,[ecx*8]` / `sub eax,ecx`. `/G6`: `imul eax,eax,7` |
| `x * 10` | `lea eax,[ecx+ecx*4]` / `add eax,eax` (`/G6`: `shl eax,1`) |
| `x * 100` | `/G7`: `lea eax,[ecx+ecx*2]` / `lea eax,[ecx+eax*8]` / `add eax,eax` / `add eax,eax`. `/G6`: `imul eax,eax,0x64` |
| `x * 16`, `x << 4` | `shl eax,4`. `/G7` writes a shift by 1, 2 or 3 as `add r,r` repeated, or `lea` |
| `x / 2` signed | `cdq` / `sub eax,edx` / `sar eax,1` |
| `x / 8` signed | `cdq` / `and edx,7` / `add eax,edx` / `sar eax,3` |
| `x / 8` unsigned, `x >> 3` unsigned | `shr eax,3` (`x >> 3` signed: `sar eax,3`) |
| `x / 10` signed | `mov eax,0x66666667` / `imul ecx` / `sar edx,2` / `mov eax,edx` / `shr eax,31` / `add eax,edx` |
| `x / 10` unsigned | `mov eax,0xCCCCCCCD` / `mul ecx` / `mov eax,edx` / `shr eax,3` |
| `x % 10` signed | `cdq` / `mov ecx,10` / `idiv ecx` / `mov eax,edx` : a real divide, no reciprocal |
| `x % 10` unsigned | `xor edx,edx` / `mov ecx,10` / `div ecx` |
| `x / 10` and `x % 10` both used | one `idiv` (or `div`) for both, corpus 0x0052BB80 |
| `x % 8` signed | `and eax,0x80000007` / `jns +5` / `dec eax` / `or eax,0xFFFFFFF8` / `inc eax` (also on `/G7`) |
| `x % 8` unsigned | `and eax,7` |
| `x / y`, `x % y` | signed: `cdq` / `idiv`. unsigned: `xor edx,edx` / `div` |
| a `short` or `char` divided | widened first (`movsx`, `movzx`); `unsigned short / 2` is `shr`, `unsigned short / 10` uses the signed constant (it is an `int` by then) |

Reciprocal constants seen (signed: constant, then `sar edx,n`; `+` means an `add edx,ecx` first):
3: `55555556`, none. 5: `66666667`, 1. 7: `92492493` +, 2. 10: `66666667`, 2. 60: `88888889` +, 5.
100: `51EB851F`, 5. 1000: `10624DD3`, 6. Unsigned (`mul`, then `shr eax,n`): 3: `AAAAAAAB`, 1.
5: `CCCCCCCD`, 2. 10: `CCCCCCCD`, 3. 60: `88888889`, 5. 100: `51EB851F`, 5. 1000: `10624DD3`, 6.

The sign of the operand shows as: `cdq` or `sar` or one-operand `imul` or `idiv` (signed) against `shr` or
`mul` or `xor edx,edx` / `div` (unsigned). Division forms are the same on both rows.

Corpus: 12 of 12 matched functions with `% N` (N not a power of two) in the source have `idiv`/`div`.
12 of 13 with an integer `/ N` have the one-operand multiply; the 13th is 0x0052BB80 above. Instruction
counts: constant + `imul r` 54, constant + `mul r` 4, `cdq`/`sub`/`sar 1` 24, `cdq`/`idiv` 33,
`xor edx,edx`/`div` 31.

#### 8. Comparisons

Compiles: 141 conditions x 2 rows = 282 functions, plus 14 probes.

* The jump over the body is the **opposite** of the operator, and its family is the sign: `<` gives `jge`
  signed and `jae` unsigned; `<=` `jg`/`ja`; `>` `jle`/`jbe`; `>=` `jl`/`jb`.
* Two members: the **left** one is loaded. `a < b` is `mov eax,[a]` / `cmp eax,[b]` / `jge`; `b > a` is
  `mov eax,[b]` / `cmp eax,[a]` / `jle`. Different bytes, like the float rule.
* A constant always ends up on the right: `5 < a` and `a > 5` are the same bytes.
* **The constant in the bytes is the constant in the source.** `x >= 1` is `cmp edx,1` / `jl`; `x > 0` is
  `test edx,edx` / `jle`. `x > -1` is `cmp edx,-1` / `jle`; `x >= 0` is `test edx,edx` / `jl`. The compiler
  does not turn one into the other.
* An unsigned `u > 0` is `cmp [m],0` / `jbe`, not `je`. A `jbe` or `ja` after a compare with zero says
  the source had `> 0` on an unsigned value; `u != 0` gives `je`.
* A range written as two compares stays two compares: `x >= 3 && x <= 7` is `cmp edx,3` / `jl` /
  `cmp edx,7` / `jg`. The single compare `add edx,-3` (or `sub eax,3` after a load) / `cmp edx,4` / `ja`
  comes only from `(unsigned)(x - 3) <= 4` in the source (or from a `switch`).
* `short` and `char`: two operands of the same narrow type are compared narrow (`mov ax,[m]` /
  `cmp ax,[m2]`; `cmp word ptr [m],5`; `cmp byte ptr [m],5`), the jump showing the sign. Against an `int`
  the narrow one is widened: `movsx` for `short`/`char`, `movzx` for the unsigned ones, and the jump is
  then **signed** even for `unsigned short` (it became an `int`). Against an `unsigned`: `movzx` and an
  unsigned jump.
* `s == -1` on a `short` is `cmp word ptr [m], -1` with a one-byte constant (`66 83 79 xx FF`);
  `us == 0xFFFF` on an `unsigned short` is `cmp word ptr [m], 0xFFFF` with a two-byte constant
  (`66 81 79 xx FF FF`). `c == -1` on a `char` is `cmp byte ptr [m], 0xFF`.
* `(short)x == -1` is `cmp dx,-1`; `(char)x == 0` is `test dl,dl`; `(x & 0xFF) == 5` is `cmp dl,5`;
  `(x & 0xFFFF) == 0xFFFF` is `and edx,0xFFFF` / `cmp edx,0xFFFF`.
* The sign bit: `c & 0x80` is a mask test (`test byte ptr [m],0x80` / `je` on `/G7`, `test al,al` / `jns`
  on `/G6`); `c < 0` on a signed `char` is a compare (`cmp byte ptr [m],0` / `jge` on `/G7`,
  `test al,al` / `jge` on `/G6`). `js`/`jns` means the source masked; `jl`/`jge` means it compared.

Corpus: 13 of 13 matched functions with `== 0xFFFF` or `!= 0xFFFF` in the source have a
`cmp .., 0xffff`. The other rules here were not tied to sources one by one; the zero-compare split of
table 1 was counted over the whole corpus.

#### 9. Small statements

Compiles: 298 functions x 2 rows, plus 30 probes.

| The source has | Bytes (`/G7`) |
| :--- | :--- |
| `return x + 1;` | `lea eax,[edx+1]` |
| `return p->b++;` | `mov eax,[m]` / `lea edx,[eax+1]` / `mov [m],edx` |
| `return ++p->b;` | `add [m],1` / `mov eax,[m]` (`/G6`: `mov eax,[m]` / `inc eax` / `mov [m],eax`) |
| `if (--p->b == 0)` | `add [m],-1` / `jne` : the flags of the `add` are used |
| `x = -x;` | `mov eax,[m]` / `neg eax` / `mov [m],eax` |
| `x = !x;` (`int`) | `xor eax,eax` / `cmp [m],eax` / `sete al` / `mov [m],eax` |
| `b = !b;`, `b = b ? false : true;`, `if (b) b = false; else b = true;` (`bool`) | `cmp byte ptr [m],0` / `sete al` / `mov [m],al` (`/G6`: `mov al,[m]` / `test al,al` / `sete al` / `mov [m],al`) |
| `b ^= 1;` | `xor byte ptr [m],1` |
| `abs(x)`, `labs(x)` | `cdq` / `xor eax,edx` / `sub eax,edx` : no branch |
| `x < 0 ? -x : x`, `if (x < 0) x = -x;` | `test eax,eax` / `jge` / `neg eax` |
| `x < y ? x : y`, `Min(x, y)` by value, `__min(x, y)`, `if (x < y) return x; return y;` | `mov eax,[y]` / `cmp edx,eax` / `jge` / `mov eax,edx` |
| `x > y ? x : y`, `Max(x, y)` | the same with `jle` |
| `if (a > 10) a = 10;` on a member | `cmp [m],10` / `jle` / `mov [m],10` : stores on one path |
| `a = Min(a, 10);` | `mov eax,[m]` / `cmp eax,10` / `jl` / `mov eax,10` / `mov [m],eax` : always stores |
| `a = Min(a, b);`, `a = a < b ? a : b;` | a store on each path (the compiler copies the store into both) |
| `x < 0 ? 0 : x`, `Max(x, 0)` | `xor eax,eax` / `test edx,edx` / `setl al` / `sub eax,1` / `and eax,edx` (`/G6`: `dec eax`) |

**`cmov` is never used:** 0 in 5,500 test functions and 0 in the 9,956 matched functions. A minimum or
maximum is a compare, a conditional jump and a `mov`; the jump says which operator and which operand order
the source had.

`abs()` was not found in any matched source and its `cdq`/`xor`/`sub` form in no matched function: that
row rests on 10 compiles only.

#### 10. `c ? a : b` with integers

Compiles: 62 forms x 2 rows, plus 16 probes.

| The two arms | Bytes (`/G7`), condition `x != 0` in `edx` |
| :--- | :--- |
| `1 : 0` | `xor eax,eax` / `test edx,edx` / `setne al` |
| constants 1, 2, 4 or 8 apart (`5 : 7`, `4 : 8`, `1 : -1`) | `xor eax,eax` / `test edx,edx` / `sete al` / `lea eax,[eax+eax+5]` |
| `2 : 1` | `setne al` / `add eax,1` (`/G6`: `inc eax`) |
| `A : 0` | `neg eax` / `sbb eax,eax` / `and eax,A` |
| `-1 : 0` | `neg eax` / `sbb eax,eax` |
| any other two constants (`12 : 30`) | `neg eax` / `sbb eax,eax` / `and al,0xEE` / `add eax,0x1E` (`/G6`: `and eax,0xFFFFFFEE`) |
| `y : 0` | `neg eax` / `sbb eax,eax` / `and eax,[y]` |
| `0 : x` on a signed compare | `xor eax,eax` / `test` / `setl al` / `sub eax,1` / `and eax,edx` |
| a variable and something else (`y : 5`, `y : p->a`) | a branch: `test edx,edx` / `mov eax,[y]` / `jne` / `mov eax,5` |
| two addresses (`flag ? "a" : "b"`) | a branch: `cmp` / `mov eax,offset A` / `jne` / `mov eax,offset B` (the existing row) |
| two floats | a branch and two `fld` |

* The condition changes the first half only: a signed compare gives `xor eax,eax` / `cmp` / `setge al`
  and the same tail; an unsigned compare gives `cmp` / `sbb eax,eax` / `and` / `add`; a `bool` member gives
  `mov al,[m]` / `neg al` / `sbb eax,eax`; a call returning `bool` gives `call` / `neg al` / `sbb eax,eax`.
* `if (x) return 5; return 7;`, `if (x) r = 5; else r = 7;` and `return x ? 5 : 7;` are the same bytes.
* `int r = 7; if (x) r = 5; return r;` is **not**: `test edx,edx` / `mov eax,7` / `je` / `mov eax,5`.
  So an integer picked with `mov` / `jcc` / `mov` was written as a default and a conditional overwrite.
* `(f & 4) ? 4 : 0` is just `and eax,4`; `(f & 4) ? 1 : 0` is `shr eax,2` / `and eax,1`.

Corpus: instruction counts only. `neg`/`sbb` 73, `setcc`/`sub 1 or dec`/`and` 13, `setcc`/`lea` 2.

#### 11. `__int64`

Compiles: 110 forms x 2 rows.

| The source has | Bytes or helper |
| :--- | :--- |
| `a + b`, `a - b` | `add eax,[lo]` / `adc edx,[hi]`; `sub` / `sbb` |
| `a + 1`, `-a` | `add eax,1` / `adc edx,0`; `neg eax` / `adc edx,0` / `neg edx` |
| `a++` on a member | `add [m],1` / `adc [m+4],0`; `a--`: `add [m],-1` / `adc [m+4],-1` |
| `a * b`, `a * 10`, `a * 2`, `(i64)x * 1000` | `__allmul` (four pushes) |
| `(i64)x * y`, both 32-bit | one-operand `imul [y]`, no call (unsigned: `mul`) |
| `a / b`, `a / 10`, `a / 2` signed | `__alldiv` |
| the same unsigned | `__aulldiv`; but unsigned `/ 2`, `/ 4096` are `shrd eax,edx,n` / `shr edx,n` |
| `a % b` | `__allrem`, unsigned `__aullrem`; unsigned `% 4096` is `and eax,0xFFF` / `xor edx,edx` |
| `a << n`, n constant 1..31 | `shld edx,eax,n` / `shl eax,n` in line |
| `a << 32` or more, `a << x`, `(i64)1 << x` | `__allshl`, the count in `cl` (`mov cl,0x20`) |
| `a >> n` signed, **any** n, even 1 | `__allshr` |
| `a >> n` unsigned, n constant 1..31 | `shrd eax,edx,n` / `shr edx,n` in line |
| `a >> 32` or more or `>> x`, unsigned | `__aullshr` |
| `(i64)someFloat`, `(u64)someFloat` | `fld` / `__ftol2` |
| `(float)a` | `fild qword ptr [m]`; from unsigned: `fild` and a sign fix-up |
| `i64 = int` | `cdq`; `i64 = unsigned`: `xor edx,edx` |
| `a == b` | low halves first: `mov eax,[lo]` / `cmp eax,[lo2]` / `jne` / `mov edx,[hi]` / `cmp edx,[hi2]` / `jne` |
| `a == 0`, `if (a)` | `mov eax,[lo]` / `or eax,[hi]` / `jne` |
| `a == -1` | `mov eax,[lo]` / `and eax,[hi]` / `cmp eax,-1` |
| `a < b` signed | high halves first with a signed pair, then low halves **unsigned**: `cmp hi` / `jg` / `jl` / `cmp lo` / `jae` |
| `a < b` unsigned | `cmp hi` / `ja` / `jb` / `cmp lo` / `jae` |
| `a < 0` | `cmp [hi],0` / `jg` / `jl` / `cmp [lo],0` / `jae` : the full compare, not just a sign test |

Corpus: `adc`/`sbb` with a carry appear in 26 matched functions; `shld`/`shrd` in none. The helper names
could not be counted in the corpus (the registry does not name the helpers), so this table rests on the
compiles, and on the existing rows for `__allshl` and for `mov eax,[x]` / `or eax,[x+4]`.

#### 12. What stayed unsettled

* Exactly when `/G6` compares a byte or dword with zero in memory: a bare register address and all 16-bit
  compares do; two corpus cases with an index do too. No rule beyond that.
* Where `/G7` goes back to `imul`: 1000 is still a chain, 6000 is `imul`. The boundary was not mapped.
* Signed `short` bit-fields at the top bit give odd code (`and eax,0xFFFF8000` / `test ax,ax`). The
  corpus has only 8 `unsigned short` bit-fields and no signed ones, so this was left alone.
* `abs()`, inline 64-bit shifts, and the `setcc`/`lea` choice have little or no corpus behind them (0, 0
  and 2 instructions).
* Register choices around these forms (`sete dl` / `mov al,dl` against `sete al`) depend on what else the
  function holds in registers. The tables show a small function with `this` in `ecx`.
* The comparison rules of section 8 were checked by compiling only, apart from `0xFFFF` and the zero
  compare.

### Reading a loop off the bytes

Measured on 13 December 2026 with cl 13.10.3052 and the project's flags, under both `/G7` and `/G6`:
about 1,750 small compiles, then every rule checked against the matched PC functions in
`reports/verified_registry.json` (1,886 loops in 1,367 functions; 845 functions have exactly one loop in
the C++ and one in the bytes, and most counts below come from those). Each rule says how many compiles and
how many matched functions it rests on. "Top" is the address the backward jump goes to. A backward jump to
a shared ending is not a loop: only jumps whose target leads back to the jump were counted.

Every table here is checked by `portal/tests/test_loops.py` (57 tests).

#### `for`, `while`, `do ... while`: two shapes, not three

| The source has | The bytes show |
| :--- | :--- |
| `for (i = 0; i < n; i++) body` | the test **twice**: once above the loop (`test n, n` / `jle past`), once at the bottom (`cmp i, n` / `jl top`) |
| `while (i < n) { body; i++; }` | the same bytes as the `for` |
| `for (;;) { if (i >= n) break; ... }`, `if (i < n) do { ... } while (i < n);`, a `goto` loop | the same bytes again |
| `do { body } while (i < n);` | the test **once**, at the bottom. Nothing above the loop jumps past it. |
| `for (i = 0; i < 16; i++)` (start and end both constants) | the test once, at the bottom: the compiler knows the first test passes |
| `while (f()) body` | `f` is called in two places: above the loop and at the bottom |
| a condition with a branch of its own: `a \|\| b`, `c ? x : y`, an inline function that holds an `if` | the test **once, at the top**, and the loop ends in `jmp top` |
| `for (;;)` with no way out | `jmp top` |

* So `for` and `while` cannot be told apart, and neither can `while (c)` and `if (c) do ... while (c)`. What
  can be told apart is "test above and below" (`for`/`while`) against "test below only" (`do`).
* The copy above the loop tests the start value, so it is often simpler than the one below: `test n, n`
  where the bottom has `cmp i, n`; `cmp [mem], 0` where the bottom has `cmp i, [mem]`.
* The copy above often sits **before the pushes** of the registers the loop needs (`test ecx, ecx` / `jle` /
  `push esi` / ...), and then jumps past the matching `pop`s. That is still the loop's own test.
* `a && b` is split, not kept at the top: `a` is tested above the loop and at the bottom, `b` at the top of
  the loop, and the loop still ends in a conditional jump. Only `||`, `?:` and an inline `if` give `jmp top`.
  A `volatile` operand does not.
* Rests on: 28 loops compiled both ways, 18 more for the `jmp top` shape. Corpus: of 268 `for`/`while` loops
  with a bound that is not a plain constant, 256 have the jump above the loop (213 land right after the loop,
  43 on a shared ending further down), 9 turned out to have constant bounds after all (casts, pointers into
  a global array) and 3 are the `jmp top` shape, each with a branch in the condition (0x00676300 `||`,
  0x006DEFE0 an inline `if`, 0x006ED6A0 an inline `?:`). All 94 `for` loops with constant start
  and end have no test above (in 10 a jump is there, and it is an `if` the source has). Of 282 `do` loops not
  written straight after an `if`, 157 have nothing above that jumps past the loop; the other 125 all have an
  `if` in the source just above. All 195 `do` loops written as `if (c) { do ... while }` have the jump.
* In the whole corpus 1,861 loops end in a conditional jump to the top and 25 end in `jmp`. Ten of the 25
  are in single-loop functions and were read: `||` or an inline `if`/`?:` in the condition (3), `for (;;)` or
  `while (true)` whose body starts with an `if` before the `break` (5), and
  `do { x = f(); if (x) {...} } while (x);` where the two tests of `x` became one (2).

#### Spellings that leave no trace

These ten give identical bytes (10 compiles, body `g(a[i])`): `i++`, `++i`, `i += 1`, `i = i + 1` in the
header; the increment as the last statement of the body; `g(a[i++])`; `while (i < n) g(a[i++])`;
`i = -1; while (++i < n)`; `n > i` for `i < n`; `!(i >= n)` for `i < n`.

`continue` is the same bytes as an `if` around the rest of the body, and `if (x) { A; continue; } B;` the
same as `if (x) { A; } else { B; }` (3 pairs compiled, all identical). Not checked on the corpus.

#### The jump at the bottom says the comparison and the type

| The source has | Above the loop | At the bottom |
| :--- | :--- | :--- |
| `int i`, `i < n` | `jle` | `cmp i, n` / `jl` |
| `int i`, `i <= n` | `jl` | `jle` |
| `int i`, `i != n` | `je` | `jne` |
| `unsigned i`, `i < n` | `jbe` | `jb` |
| `i <= n - 1` | `lea r, [n - 1]` first, then `jl` | `jle` (it is **not** turned into `i < n`) |
| `i <= 15` | none | `cmp i, 0xf` / `jle` (not `cmp i, 0x10` / `jl`) |
| a pointer: `p < end` | `jae` | `cmp p, end` / `jb` |
| a pointer: `p != end` | `je` | `jne` |

* Rests on 12 compiles. Corpus: 161 `for (int i ...; i < ...; i++)` loops end in `jl` (121) or in a
  count-down (see below, 39) or `jmp` (1, the `||` case); none in `jb`. 56 with an unsigned index end in `jb`
  (52) or a count-down (4); none in `jl`.
* The type that counts is the type of the comparison. `int i` against an `unsigned short` member is
  `movzx r, word [mem]` / `cmp i, r` / `jl`, with `jbe` above the loop.

#### Counting down

| The source has | The bytes show |
| :--- | :--- |
| an up-count whose index the body does **not** use: `for (i = 0; i < n; i++) h();` | a down-count: `mov r, n` ... `sub r, 1` / `jne top` (`dec r` under `/G6`). Above the loop `jle` for `<`, `je` for `!=`. |
| `for (i = n; i > 0; i--) h();`, `while (n-- > 0) h();` | the same bytes as the line above |
| `while (n--) h();`, `for (i = n; i != 0; i--)` | the same with `je` above |
| a constant count, index unused: `i < 8`, `i = 8; i > 0`, `i = 7; i >= 0`, `do ... while (--i)` | `mov r, 8` ... `sub r, 1` / `jne`: all four identical |
| the same up-count, but the bound is a member or a global and the body calls | it stays an up-count: `add i, 1` / `cmp i, [mem]` / `jl`. A bound that can change cannot be counted down. |
| a down-count that uses the index: `for (i = n - 1; i >= 0; i--) g(a[i]);` | `sub i, 1` / `jns top`, and `jl` (or `js`) above |
| `for (i = n; i > 0; i--) g(a[i]);` (signed) | `sub i, 1` / `test i, i` / `jg` |
| the same with `unsigned i`, or `i != 0` | `sub i, 1` / `jne` |

* So `sub r, 1` / `jne` at the bottom does not say the source counted down. Look at whether the register is
  used as an index in the body. `sub` / `jns` and `sub` / `test` / `jg` do say it.
* Rests on 32 compiles (16 loops, both flags). Corpus: all 5 loops with `i != n` and an unused index count
  down; of 4 with `i < n` and an unused index, 2 count down and 2 keep `jl`, and those 2 read the bound from a
  member each time round (0x005B5850, 0x006A99E0), as the rule says.

#### Where the bound lives

| The source has | The bytes show |
| :--- | :--- |
| the bound is a member or a global, and the body calls something or stores through a pointer | read again every time round: `/G7` `cmp i, [mem]`; `/G6` `mov r, [mem]` inside the loop, then `cmp i, r` |
| the same bound copied to a local first (`int n = m_Count;`) | one load above the loop, `cmp i, r` |
| a member or global bound, and the body stores nothing and calls nothing | loaded once above the loop, as if it were a local |
| a parameter or a local | `cmp i, r`, or `cmp i, [esp+N]` when the function has run out of registers |
| a call: `i < Count()` | called above the loop and again at the bottom |

* Use it backwards: `cmp esi, [edi+0xC]` at the bottom of a loop that calls means the source compared with
  the member itself; a register there means a local copy.
* Rests on 11 compiles. Corpus: all 35 loops with a member bound and a call read it from memory each time
  (22 as `cmp reg, [mem]`, 13 loaded inside the loop), and all 6 with a global bound and a call. Of 45 with
  a local or parameter bound and a call, none reads it from anything but a register or its own stack slot
  (29 `cmp reg, reg`, 7 a stack slot, 9 counted down). With a member bound and no call, 12 re-read it and 4
  load it once.

#### Index or walking pointer

`x[i]` keeps the index when the element is 1, 2, 4 or 8 bytes and the address mode can scale it
(`[base + i*4]`). Otherwise the multiplication is replaced by a pointer that is bumped by the element size.

| The source has | In the loop | The loop ends |
| :--- | :--- | :--- |
| `g(a[i])`, `int* a`, `i < n` | `[ebx + esi*4]` | `add esi, 1` / `cmp esi, edi` / `jl` |
| `g(a[i].b)`, 12-byte elements, `i < n` or `i < 16` | `add esi, 0xc` (the pointer starts at `&a[0].b`) | `sub edi, 1` / `jne`: the index is gone |
| `g2(a[i].b, i)`: the index is used for something else too | `add edi, 0xc` and `add esi, 1` | `cmp esi, ebx` / `jl` |
| `g(s->e[i].b)`, `i < s->n` (the bound must be re-read) | `add edi, 0xc` and `add esi, 1` | `cmp esi, [ebx]` / `jl` |
| `g(s->w[i])`, an `int` array inside the object, `i < 16` | `add esi, 4` | `sub edi, 1` / `jne` |
| `g(T[i])`, a global `int` array, `i < 16` | `mov esi, offset T` above; `add esi, 4` | `cmp esi, offset T + 0x40` / **`jl`** |
| `for (p = T; p < T + 16; p++) g(*p)` | the same | the same `cmp`, but **`jb`** |
| `g(T[i])`, global array, `i < n` | `[T + esi*4]` | `cmp esi, edi` / `jl` |
| `s += *a++` inside `for (i = 0; i < n; i++)`, or `while (n--) s += *a++` | `add ecx, 4` | `sub edx, 1` / `jne` |
| `for (p = a; p < a + n; p++)` | `lea end, [a + n*4]` above; `add p, 4` | `cmp p, end` / `jb` |

* A pointer compared with an end **address** comes from a pointer loop, or from an index loop over a global
  array with a constant count. The jump tells which: `jb`/`jne` for the pointer, `jl` for the index.
* A pointer bumped by the element size with `sub r, 1` / `jne` under it is an index loop over structs, not a
  hand-written pointer walk.
* Rests on 30 compiles. Corpus: of 35 loops whose C++ has `x[i].field`, 27 bump a pointer by a constant, 4
  scale the index in the address (elements of 2, 4 or 8 bytes), 2 multiply the index each time round (both
  have a `short` index, see below) and 2 are other shapes. Of 36 `i < n` loops that use the index and still
  count down, 35 bump a pointer.

#### `short` and `char` loop variables

| The source has | The bytes show |
| :--- | :--- |
| `short i`, bound a `short` member | 16-bit compares: `cmp word [mem], si` / `jle` above, `cmp si, word [mem]` / `jl` below; `movsx eax, si` before every use as an index |
| `int i`, bound a `short` member | `movsx edx, word [mem]` every time round, then `cmp esi, edx` / `jl`; no `movsx` of the index |
| `short i`, bound an `int` | `add esi, 1` / `movsx eax, si` / `cmp eax, edi` / `jl` |
| `unsigned short i` | `movzx eax, si`, `cmp si, word [mem]` / `jb` |
| `unsigned char i` / `char i` | the counter in a byte register: `add bl, 1`, `movzx eax, bl` (`movsx` for `char`), `cmp bl, byte [mem]` / `jb` (`jl`) |
| `short i` indexing structs `e[i].b`, the bound a `short` member or an `int` | **no walking pointer**: `movsx eax, si` / `lea eax, [eax + eax*2]` / ... every time round |
| the same with the bound a `short` parameter or local | a walking pointer and a count-down, as for `int` (the counter cannot pass a bound that does not change) |
| `short i` in a loop with no call and nothing stored (a plain sum) | only the test above the loop is 16-bit (`test dx, dx` / `jle`, then `movzx edx, dx`); the loop is a walking pointer and a count-down, as for `int` |

* A loop that sign-extends its own counter (`movsx r32, r16` of a register the loop steps) has `short` in
  its C++ in all 102 corpus loops that do it. This is the form the notes already describe for the small
  pointer lists (`At(short i)`).
* A `short` index against a member bound or an `int` bound is the usual reason an index over structs is
  multiplied every time round instead of a pointer walking (2 of 2 in the corpus: 0x0054E4C0, 0x0044D270).
* Rests on 18 compiles.

#### `break`, `continue`, `return`

| The source has | The bytes show |
| :--- | :--- |
| `return i;` inside a search loop, `return -1;` after it | the counter **is** `eax`; `or eax, -1` sits right after the loop; the hit jumps over it to the pops |
| `int r = -1; ... { r = i; break; } ... return r;` | `or eax, -1` **above** the loop; the counter in another register; after the loop a second ending with `mov eax, esi` and its own `ret` |
| `break` | a jump to the first instruction after the loop |
| `return` in a `void` function, or `goto out` to the end | a jump past the code after the loop, to the pops. `return` and `goto out` are the same bytes. |
| `for (;;) { A; if (c) break; B; }` (the way out is in the middle) | `A` and the test are there **twice**: once above the loop, once at its bottom. The loop itself starts at `B`. |
| `for (;;) { v = f(); if (!v) break; g(v); }` | the same bytes as `while ((v = f()) != 0) g(v);` |
| `while (1) { A; if (c) continue; B; if (d) break; }` | two backward jumps to one top |

* Rests on 27 compiles. The `return` against `break` rows agree with the rows the notes already have for
  0x0042C690 and 0x006DE7A0; the others were not checked on the corpus.

#### Nested loops, and a loop around a call

* A loop around a call keeps its values in the registers a call does not destroy. In a plain function the
  counter is `esi`, the bound `edi`, the array `ebx`, a fourth value `ebp` (4 compiles). In a member
  function `this` takes one of the first two, and which one depends on the body (`mov esi, ecx` when the body
  calls another member, `mov edi, ecx` when it calls a free function: 2 compiles). Do not read more into the
  choice than that.
* Under `/G7` the step comes before the stack clean-up (`call` / `add esi, 1` / `add esp, 4` / `cmp`); under
  `/G6` after it (`call` / `add esp, 4` / `inc esi` / `cmp`). A count-down is always after the clean-up,
  because the `jne` needs its flags.
* Nested: the inner loop's "test above" is inside the outer loop and runs every time round. Inner counter
  and bound `esi`/`ebx`, outer `edi`/`ebp` in the plain case.
* An inner loop with a small constant count is written out (see below), so a 4 x 4 loop over `a[i][j]`
  shows one loop with four copies of the body, and a 4 x 4 zero fill shows sixteen stores and no loop.
* `break` in the inner loop jumps to the outer loop's step; `return` and `goto done` out of both jump past
  the outer loop.
* Rests on 17 compiles. Not checked on the corpus beyond the padding rule below.

#### Loops that are not there any more

| The source has | The bytes show |
| :--- | :--- |
| a constant count of 10 or less, body with no call and no branch (a sum, a store, a copy, a float multiply) | the body written out that many times, no loop |
| the same with a count of 11 or more that has a small factor: 12, 16, 33 | a loop with the body 6, 4, 3 times and a counter of 2, 4, 11 |
| the same with a count that has none: 11, 13, 17 | a plain loop |
| a constant store `a[i] = 0` (or `= 7`) with a constant count | written out up to 40 stores; `rep stosd` from 48 (41 to 47 not tried) |
| **any** call or `if` in the body, even with a count of 2 | a loop |
| a store to a byte array next to a store to another array, count 3 | a loop |
| `for (i = 0; i < n; i++) a[i] = v;` with the pointer and the count both in registers (parameters, locals, a global array) | `test n, n` / `jle` / `rep stosd`. For bytes: `shr ecx, 2` / `rep stosd` / `and ecx, 3` / `rep stosb`. |
| the same fill with a member or global bound, or the pointer read through a member each time | a loop |
| a fill written `do *p++ = 0; while (--n);`, `for (; p != e; ++p) *p = 0;`, backwards, or to one field of a struct | a loop |
| a copy loop `a[i] = b[i]`, `*a++ = *b++`, any count | a loop (written out when the count is a constant of 10 or less). Never `rep movs`. |

* Rests on about 200 compiles. Corpus: all 80 `for` loops with a constant count and a call or a branch in
  the body are still loops. Of 15 constant-count fills, 10 with counts of 2 to 32 are stores written out, 3
  with counts of 64, 153 and 256 are `rep stos`, and 2 sit in functions with other loops and were not
  untangled. Of 8 constant-count loops of 10 or less with no call or branch in the body, 5 are written out
  and 3 are loops; those 3 store to a byte array and to another array in one body (0x00457800, 0x005B22E0,
  0x006E8530).
* 0x004A17C0 (the bitset clear) is such a fill: a plain `for` over a local count, and its bytes are
  `rep stosd`. An older row of these notes said the opposite and is corrected.

#### `/G6` or `/G7`: loops tell

| | `/G7` | `/G6` |
| :--- | :--- | :--- |
| stepping a register by one | `add r, 1`, `sub r, 1` | `inc r`, `dec r` |
| a memory operand in the loop | used as it is: `cmp esi, [edi]`, `add eax, [ecx+4]` | loaded first: `mov eax, [edi]` / `cmp esi, eax`; `mov edx, [ecx+4]` / `add eax, edx` |
| the step and `add esp, N` after a call | step first | clean-up first |

Of 170 loops compiled both ways only 16 are the same bytes: 71 differ only in `inc`/`dec`, 46 have the
same instructions in another order, 37 differ in the memory-operand way. Corpus: 270 loops in functions
matched with `/G6` step with `inc`/`dec` and none with `add`/`sub 1`; 1,095 loops in `/G7` functions do the
opposite; no loop has both. One `inc` or one `add r, 1` in a loop settles the flag for the function.

#### Padding before a loop

The compiler moves a loop's top to an address that is a multiple of 16, with instructions that do nothing.
`/G6` and `/G7` do it the same way. `need` is the number of bytes from where the loop would start to the
next multiple of 16.

| `need` | What is put in | When |
| ---: | :--- | :--- |
| 0 | nothing | |
| 1 | `90` `nop` | always |
| 2 | `8B FF` `mov edi, edi` | always |
| 3 | `8D 49 00` `lea ecx, [ecx+0]` | always |
| 4 | `8D 64 24 00` `lea esp, [esp+0]` | always |
| 5 | `EB 03` `jmp top`, then the 3-byte one | always |
| 6 | `8D 9B 00 00 00 00` `lea ebx, [ebx+0]` | always |
| 7 | `8D A4 24 00 00 00 00` `lea esp, [esp+0]` | always |
| 8 | `EB 06` `jmp top`, then the 6-byte one | only when it helps (below) |
| 9 | `EB 07`, then the 7-byte one | only when it helps |
| 10 to 13 | `EB nn`, the 7-byte one, then the 1-, 2-, 3- or 4-byte one | only when it helps |
| 15 | `EB 0D`, the 7-byte one, then the 6-byte one | only when it helps |

"When it helps": count the loop's first instructions that fit **whole** before the 16-byte line. Stop at
three; a jump or a call counts as enough by itself. If the loop would get a higher count starting on the
line than where it is, it is moved. So a loop 8 or more bytes short of a line is left alone when its first
three instructions, or its first instructions up to a jump or call, already fit in front of the line, and
also when they would not fit in 16 bytes anyway (`push esi` / an 11-byte `mov [mem], imm` / a `call`).

* So `jmp` over a few do-nothing instructions straight into a loop is padding, not a `goto`.
* An outer loop's top can sit a few bytes above the inner loop's padding; each top is judged by itself.
* The top of a function is already on a line, so a loop that starts at the first instruction has nothing.
* This is not something the source controls directly, but it explains bytes that shift: one instruction
  more or less above a loop can add or remove up to 15 bytes of padding, and so can a change in the loop's
  first three instructions.
* Rests on 1,836 loops in test compiles (918 sources, both flags), all as the rule says. Corpus: 1,868 loop
  tops reached by falling in from above; 1,864 agree. The 4 that do not: three instances of
  `std::sort_heap` (0x00425150, 0x004E0A60, 0x00603530), whose loop is 5 bytes short of a line and is left
  alone, and one address that is a jump target inside a loop rather than a loop top (0x004FEF6B). Compiling
  `std::sort_heap` here gives the same unpadded loop, so it is the compiler's doing; a hand-written loop of
  the same shape is padded.
* A loop top that cannot be reached by falling in (the instruction above it is a `jmp` to somewhere else)
  has no padding at all: 18 of 18 in the corpus, at every distance from 1 to 15. No test compile produced
  one, so this is a corpus observation only.
* `need` 14 was never seen moved (66 test loops and the corpus, all left alone).

#### You see this: write that

| The bytes show | Write |
| :--- | :--- |
| a test above the loop and the same test at the bottom | `for` or `while`. Not `do`. |
| a test at the bottom only, and the count is not a constant | `do { } while ();` |
| a test at the top only and `jmp top` at the bottom | the condition has `\|\|`, `?:` or an inline function with an `if` in it |
| a call (or a block) once above the loop and again at its bottom, the loop starting half-way | `for (;;) { A; if (c) break; B; }` |
| `jb` / `jbe` on the counter | an unsigned counter or bound (or a pointer) |
| `jle` at the bottom, `jl` above | `<=`. With `lea r, [n - 1]` above it: `i <= n - 1`. |
| `jne` at the bottom, `je` above, counting up | `i != n` |
| `sub r, 1` / `jne`, the register never used as an index | any loop that runs `n` times: write the natural `for (i = 0; i < n; i++)` (`jle` above) or `i != n` / `while (n--)` (`je` above) |
| `sub r, 1` / `jns` | `for (i = n - 1; i >= 0; i--)` using `i` |
| `sub r, 1` / `test r, r` / `jg` | `for (i = n; i > 0; i--)` using `i`, signed |
| `cmp i, [mem]` at the bottom (or `/G6`: the member loaded inside the loop) | compare with the member or global itself |
| `cmp i, reg` and one load of the member above the loop, body calls | a local copy of the bound |
| `add p, K` with K an element size, `sub r, 1` / `jne` | `x[i].field` in an index loop |
| `cmp p, offset` / `jl` | `i < CONST` over a global array, by index |
| `cmp p, end` / `jb` or `jne` | a pointer loop, `p < end` or `p != end` |
| `movsx r, si` (or `di`, `bx`) of the counter | a `short` counter, or an inline accessor that takes a `short` |
| `movsx r, word [mem]` each time round, 32-bit compare | an `int` counter against a `short` member |
| the index multiplied every time round (`lea r, [r + r*2]`, `shl`) | a `short` index over structs, compared with a member or with an `int` |
| `add bl, 1` / `cmp bl, [mem]` | a `char` or `unsigned char` counter |
| `or eax, -1` right after a search loop | `return i;` inside the loop |
| `or eax, -1` above the loop, `mov eax, esi` in a second ending | `r = i; break;` and `return r;` |
| the body repeated 2 to 10 times, no loop | a constant-count loop with no call or `if` in it |
| the body 3, 4 or 6 times in a loop with a small counter | a constant count of 11 or more with that factor |
| `rep stosd` after `test n, n` / `jle` | a fill loop over a local pointer and count |
| a fill that stayed a loop | the bound or the pointer is a member or a global, or it is a `do` / `!=` pointer loop |
| `inc`/`dec` in a loop | `/G6`; `add r, 1`/`sub r, 1`: `/G7` |
| `jmp` over `lea esp, [esp+0]` and the like, into a loop | padding; nothing to write |

#### Not settled

* Why `std::sort_heap`'s loop is not padded (3 corpus functions, reproduced; cause unknown).
* The exact count at which a constant fill changes from stores written out to `rep stosd` (between 41 and
  47), and whether the "10 or less" limit for other bodies is a count or a size (it held for bodies of 3 to
  10 bytes per round; larger bodies were not tried).
* What exactly stops a small constant-count loop from being written out besides a call and a branch: a byte
  array stored next to another array does (1 compile, 3 corpus functions), an `int` array next to a struct
  array does not (1 compile). No general rule.
* Which register gets the counter in a member function (two compiles, two answers).
* `break`/`continue`/`return` shapes and the nested-loop rows rest on test compiles only.
* Loop tops reached only by jumps are unpadded in all 18 corpus cases, but no test compile made one, so
  what in the source gives that layout is not known.

### Float math: reading the expression off the bytes (x87)

Measured on 13 December 2026 with cl 13.10.3052, `/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4` (and `/G6` where it says so):
about 1,550 small test compiles, then every rule checked against the 1,312 matched PC functions that contain
x87 code (`reports/verified_registry.json`), with about 860 more compiles of their sources. The rules are checked again by
`portal/tests/test_float_math.py` (57 tests), wherever the compiler can run. "Plain" below means a value that is simply read from memory: a member, an
argument, a global, a literal. "Computed" means anything that has to be worked out first: a sub-expression, a call
result, an int or a float that must be converted.

The short version:

* **`-` and `/` keep the order of the source.** The left side is loaded. Read them straight off the bytes.
* **`+` and `*` mostly do not.** The compiler picks which side to load by its own rule, so `a * b` and `b * a` are
  the same bytes in 97% of the cases tried on matched functions. Do not spend builds on swapping them, except where
  the table in section 2 says it matters.
* **A literal is the memory operand, a variable is loaded.** `fld [x]; fmul [K]` is `x * 0.5f`; `fld [K]; fmul [x]` is
  `x * someGlobal`. 36 matched functions that name such a constant as a variable (most of them forcing the order
  with `volatile`) compile to the same instructions with a plain literal.

#### 1. Minus and divide: the left side is the one loaded

| The source has | The bytes show |
| :--- | :--- |
| `a - b`, `a / b`, both plain (any mix of member, argument, global, literal) | `fld a; fsub b` / `fld a; fdiv b`. Never swapped. A literal on the left is loaded too: `1.0f - x` is `fld [1.0]; fsub [x]`. |
| `a - (b * c)`: plain on the left, computed on the right | the right side first, then `fsubr a` (`fdivr a` for `/`) |
| `(b * c) - a`: computed on the left, plain on the right | the left side first, then `fsub a` |
| `(a - b) - (c - d)`: both computed | the left side, then the right side, then `fsubp st(1)` / `fdivp st(1)` |
| `a - n`, `a / n` with `n` an `int` member | `fild n; fsubr a` / `fild n; fdivr a`: the int is loaded whichever side it is on |
| `1.0 / x`, `1.0 - x` (a **double** literal against a float) | `fld x; fdivr qword ptr [1.0]`: the float is loaded, the literal is the 8-byte operand. With `1.0f` it is `fld [1.0]; fdiv x`. |
| `a -= b`, `a /= b` | the same as `a = a - b`: `fld a; fsub b; fstp a`. `a -= b * c` is `...; fsubr a; fstp a`. |

| You see | Write |
| :--- | :--- |
| `fld A; fsub B` | `A - B` |
| a value worked out, then `fsubr M` / `fdivr M` | `M - (that value)` / `M / (that value)`. `fsqrt; fdivr [1.0]` is `1.0f / sqrtf(x)`. |
| `fild N; fdivr M` | `M / N` with N an int; `fild N; fdiv M` is `N / M` |
| `fld x; fdivr qword ptr [K]` | `K / x` where K is a double literal (`1.0`, not `1.0f`) |

Rests on: 254 test compiles (every pair of member, argument, global and literal, returned and stored, under `/G6`
and `/G7`: no exception). Matched functions: 87 `fsubr`/`fdivr` with a memory operand; in 78 the value on the stack
was computed just before, 6 are a float against a double literal (libpng), 3 follow the join of two paths. None
is `plain - plain` turned round. Where member names carry their offset, `fld [r+A]; fsub [r+B]` was `A - B` in the
source in 7 of 7 cases that could be read mechanically (the other 182 could not be paired with names).
`fsubrp` / `fdivrp` appear in no matched function; in tests they appear when a local is used twice
(`float d = a - b; return c * d - d;`).

**This bends the comparison rule.** "The value loaded is the left side" does not hold when one side is an `int`:
`if (x < p->n)` is `fild n; fcomp x` with the mask and jump of `>` (`test ah, 0x41` / `jne`). Read such a compare
the other way round.

#### 2. Plus and times: which side is loaded

For one `+` or `*` between two plain values, measured on 120 compiles:

| The two sides | Loaded (`fld`) | Memory operand |
| :--- | :--- | :--- |
| anything and a **literal** | the other one | the literal, always |
| a **global variable** and a member or argument | the global | the member or argument |
| an **argument** (or scalar local) and a member through a pointer | the argument | the member |
| two members of one object (`p->a`, `p->b`, also `this->`) | the one at the **higher offset** | the lower one |
| two members through two pointers | the higher offset; the same offset: the first pointer | |
| two float arguments | the **first** one | the second |
| a computed value and anything plain | the computed value stays on the stack | the plain one |

In every row above, **swapping the two sides in the source gives the same bytes.** So does the order of the terms
of a sum: all six orders of `a->x*b->x + a->y*b->y + a->z*b->z` through pointers give one code (z, y, x). The
compiler also regroups: `a + b + c + d`, `d + c + b + a` and `a + (b + (c + d))` are one code. Parentheses that
make two groups do show: `(a + b) + (c + d)` is different.

Where swapping **does** change the bytes: both sides are at fixed places. Then the **right** side is loaded and
a sum is worked out **right to left**:

| Both sides are | Swap changes the bytes? |
| :--- | :--- |
| two globals (`G1 * G2`), fields of global objects, elements of a global array | yes: `fld G2; fmul G1` |
| two fields of **one** local object or local array (`v.x * v.y`), also of a local copy (`V v = *p;`) | yes |
| fields of struct **parameters passed by value** (`Dot(Vector a, Vector b)`) | yes |
| fields of two **different** local objects | no |
| a local object's field and a member, argument, global or literal | no |

So the existing rule "a sum of float products is evaluated right to left; z, x, y in the bytes is `y*y + x*x + z*z`
in the source" is true for these fixed-place operands (0x004BF8A0, the by-value dot product: `a.x*b.x + a.y*b.y +
a.z*b.z` gives z first with `b` loaded). Through pointers and references it does not apply: there the order in the
source cannot be read from the bytes, and need not be guessed.

Three statements (`d = X; d += Y; d += Z;`) keep their order exactly for fixed-place operands. Through pointers
only the last statement's term is certain to come last.

Rests on: about 610 test compiles. Matched functions: **585 swaps of a float `+` or `*` in 220 functions: 567
left every byte the same.** Of the 18 that changed, 10 are operands the matcher had forced with a `volatile` cast,
7 are fields of struct objects (by-value parameters, locals), 1 is two members through two pointers
(0x005011B0). By kind: literal with anything 71 of 71 the same; plain name with plain name 145 of 146; through
a pointer on both sides 37 of 40.

**Unsettled: the key the compiler sorts by.** The table above is the plain case. The choice changes when a member
was already used earlier in the function (`c = b * x; return a + b;` loads `a`, not `b`), when it is the target of
the assignment (`b += a` is `fld a; fadd b`), and when the same members are used again further down (a dot
product followed by `a->x += t * b->x; ...` comes out x, y, z instead of z, y, x). Among matched functions, two
members of one object have the higher offset loaded in 32 of 45 places; through two pointers in 210 of 349. An
inline getter changes nothing in a plain statement, but inside the argument of a call that is itself made on a
call result (`Get()->Set(offset + GetHeight())`, 0x005F1D00) the getter's member is loaded first. When the bytes
have the other order than your build, the things that move it are: another use of the operand earlier or later,
the grouping, splitting into statements, a getter. Swapping the two sides is not one of them.

#### 3. Literal or variable

| The source has | The bytes show |
| :--- | :--- |
| `x * 2.5f`, `2.5f * x`, `x + 2.5f` | `fld x; fmul dword ptr [const]`: the literal is never loaded for `+` or `*` |
| `x * G` with `extern float G` or `extern const float G` | `fld [G]; fmul x`: the variable is loaded |
| `x * K` with `static const float K = 2.5f;` or `const float K = 2.5f;` in the same file | `fld x; fmul [K]`: ordered like a literal, but it reads K's own address, not the shared constant |
| `const float k = 2.5f;` or `float k = 2.5f;` as a local | the same as the literal |
| `x * 0.5` (double literal) | `fmul qword ptr [const]`; a compare with `0.1` is `fcomp qword ptr` |
| `K - x`, `K / x` | the literal is loaded: these follow section 1 |

| You see | Write |
| :--- | :--- |
| `fld [member or argument]; fmul/fadd [address in .rdata]` | a float literal with the value at that address. Not `x * DAT_...`, and no `volatile`. |
| `fld [address in .data]; fmul/fadd [member or argument]` | `extern float DAT_...` multiplied in |
| `fmul qword ptr` / `fadd qword ptr` / `fcomp qword ptr` | the constant is written without `f` |

Rests on: 206 test compiles. Matched functions, counting `fld; fmul/fadd` pairs by where the fixed address lies
(`.rdata` 0x72F000-0x7B7000, `.data` above): member or argument loaded with a `.rdata` constant as operand 145
times in 89 functions; `.data` variable loaded first 29 times in 11 functions; the other way round 7 times in 2
functions (0x00564A60, 0x00564B40) and a `.rdata` value loaded first 13 times in 8 functions (one read, 0x004C29D0:
the literal had been assigned to a local, `step = 3.1415927f; m += step;`). 48 matched functions name such a
constant as a variable although the bytes have the literal order, 38 of them with `volatile` or
`_ReadWriteBarrier` to get it. With the variable rewritten as a float literal, 36 of the 39 that could be compiled
give the same instructions, 26 of them with every `volatile` and barrier removed.

#### 4. Doubling, squares, folded constants, minus signs

| The source has | The bytes show |
| :--- | :--- |
| `x * 2.0f`, `2.0f * x`, `x + x` | all three: `fadd st(0), st(0)`. They cannot be told apart. |
| `x * x`, `x` an argument, a global or a local object's field | `fld x; fmul x` (read twice) |
| `v.x*v.x + v.y*v.y + v.z*v.z` on a local object | `fld z; fmul z; fld y; fmul y; faddp; fld x; fmul x; faddp`: right to left, each read twice |
| `a*a + b*b (+ c*c)` through a pointer, or of locals holding computed values | every value loaded first, then `fld st(0); fmul st(1); fld st(2); fmul st(3); faddp ...`, and one `fstp st(n)` / `fstp st(0)` per value left over at the end |
| `p->a * p->a` alone | `fld a; fld st(0); fmulp st(1)` |
| `x * 0.5f`, `x / 2.0f`, `x / 2` | all `fmul [0.5]`. A division by a literal is always a multiplication by its reciprocal (`x / 3.0f` is `fmul [0.33333334]`). |
| `x * 2.5f * 4.0f`, `2.5f * x * 4.0f` | one `fmul [10.0]`: literals are multiplied together wherever they stand. `x * 3.14159265f / 180.0f` is one `fmul [0.017453292]`. |
| `x + -1.0f` | `fsub [1.0]` |
| `x * 1.0f`, `x + 0.0f` | nothing |
| `x * -1.0f` | `fmul [-1.0]`, not `fchs` |
| `-x`, `0.0f - x` | `fchs` |
| `-(a * x)`, `-a * x`, `a * -x` | all: the product, then `fchs` |
| `-a - b` | `fld a; fchs; fsub b` |
| `a * b / c`, `a / c * b` | both `fld b; fdiv c; fmul a` |
| `a / b / c` | `fld [1.0]; fdiv b; fdiv c; fmul a` |
| `a /= s; b /= s; c /= s;` | `fld [1.0]; fdiv s` once, then three multiplications: the same bytes as `float inv = 1.0f / s; a *= inv; ...` |

Rests on: about 130 test compiles (both flag rows). Matched functions, by a loose text search of the source:
`fadd st(0), st(0)` 16 times, the source has a `* 2` or an `x + x` in 16; `fchs` 127 times, a minus sign that could
be it in 127. Counted in the bytes: `fld m; fmul m` 34 times;
`fld st(0); fmul st(1)` 79 times in 66 functions. `fld st(0); fmulp st(1)` is in no matched function. **There is no
`fldz` and no `fld1` for a constant:** `return 0.0f;` is `fld dword ptr [zero]`. In 1,312 matched functions `fldz`
never appears and `fld1` appears twice, both inside an inline `atan` or `exp`.

#### 5. Three-component vectors

`V` is `struct { float x, y, z; }` with an inline constructor `V(a, b, c)`.

| The source has | The bytes show |
| :--- | :--- |
| `o->x = a->x - b->x; o->y = ...; o->z = ...;` (member by member) | `fld; fsub; fstp` three times, in statement order. Written z, y, x it comes out z, y, x. |
| `return V(a->x - b->x, a->y - b->y, a->z - b->z);` or `return a - b;` through an inline `operator-` (the result built in the caller's place) | the three values computed **z, y, x** and left on the stack, then `fstp [eax]; fstp [eax+4]; fstp [eax+8]` |
| `*o = V(...)`, `*o = a - b`, `m_v = a - b` (a temporary, then assigned) | `sub esp, 0xC`; each value `fstp` into the temporary, x, y, z; then copied with integer moves (`mov eax,[esp]; mov [ecx],eax` ...) |
| `V d = a - b;` or `V d; d.x = ...;` then `use(&d)` (a named local) | `fld; fsub; fstp [esp+n]` three times, x, y, z, no copy |
| `V r; r.x = ...; r.y = ...; r.z = ...; return r;` | built in a local, then copied to the result with integer moves |
| a cross product member by member | per component: `fld; fmul; fld; fmul; fsubp st(1); fstp` |
| a cross product returned through the constructor | the three components computed z, y, x, then three `fstp` x, y, z |
| three float locals `x`, `y`, `z` computed, then three stores | all three computed first (not in declaration order), then `fstp; fxch st(1); fstp; fstp` |
| `o->x = a->x * s; ...` with `s` an argument | `fld s; fmul [a]; fstp` three times: `s` is loaded again each time |
| `a->x *= k; ...` with `k` a member | `fld [x]; fmul [k]; fstp [x]` three times |
| `sqrtf(x*x + y*y + z*z)` or `(float)sqrt(...)` | the sum of squares of section 4, then `fsqrt` |
| normalise: `inv = 1.0f / len; x *= inv; ...` or `x /= len; ...` | `fdivr [1.0]; fld st(0); fmul [x]; fstp [x]; fld st(0); fmul [y]; fstp [y]; fmul [z]; fstp [z]` |
| a dot product of two by-value or local vectors | section 2: right to left, the right side of each product loaded |

| You see | Write |
| :--- | :--- |
| three values computed z, y, x, then three `fstp` in a row to `[r]`, `[r+4]`, `[r+8]` | one constructor call (or an inline setter with three arguments) with the three expressions as arguments, building the object in place |
| `fstp [esp+n]` three times, then three integer `mov` pairs to the destination | a temporary vector assigned afterwards: `dst = Vector(...)` or `dst = a - b` |
| `fstp [dst]` after each component | member-by-member assignment, in the order of the stores |

Rests on: 68 test compiles (the same under `/G6`). Matched functions: three `fstp` in a row to consecutive
places occur in 15 functions; 12 have a three-argument constructor in the source and 1 an inline `set(a, b, c)`;
the other 2 were not explained (0x004BEC30 copies eight locals, 0x006C7D40).

#### 6. Stores and copies

| The source has | The bytes show |
| :--- | :--- |
| `c = d = expr;` | `fst [d]; fstp [c]`: the rightmost target first. Also seen as `fld st(0); fstp [d]; fstp [c]` (the value multiplied by a literal, or the destination pointer loaded after the arithmetic): the same order. |
| `c = expr; d = expr;` (the same expression twice) or `v = expr; c = v; d = v;` | `fst [c]; fstp [d]`: computed once, stored in statement order |
| `c = expr; return c;` or `c = expr; d = c + y;` | `fst [c]` and the value stays on the stack: no reload |
| `c = a;` (a plain float copy: member, argument, global) | `mov eax,[a]; mov [c],eax`. Not the FPU. `c = 2.5f` is `mov [c], 0x40200000`. |
| `h(a)` with a plain float | `mov eax,[a]; push eax` |
| `h(a * x)` | `push ecx; ...; fstp [esp]` |
| `arr[i] = v;`, `m[i] = v;` (the destination has an index register) | `fld v; fstp [base + index*4]`: this copy does go through the FPU |
| `c = cond ? a : b;` on an int condition | two integer copies |
| `c = (a < b) ? a : b;` as the last thing in the function | an integer copy in each arm, each with its own `ret` |
| the same with more code after it (0x00427080, six in a row) | `fld a; jmp; fld b; fstp c`: both arms load, one store after the join |
| `v = a; c = v; d = v;` (one local, two targets) | `fld a; fst c; fstp d` |
| a value needed after a call (`v = a * b; h(0); c = v * x;`) | `fstp [esp+n]` before the call, `fld [esp+n]` after it. If it is only stored afterwards: `mov eax,[esp+n]; mov [c],eax`. |
| `m += x; if (m > 1.0f) m = 1.0f;` | `fst [m]` then the compare on the stack value; the member is not read again |
| `float r = 0.0f; if (c) r = expr; return r;` | `fld [zero]` above the branch, `fstp st(0)` at the top of the arm that replaces it |
| `if (c) return expr; return 0.0f;` | two separate loads, no `fstp st(0)` |
| a float result nobody uses | `call f; fstp st(0)` |

Rests on: about 120 test compiles. Matched functions: a float copied through the FPU with nothing in between
(`fld m; fstp m2`) occurs 53 times: 33 are the join of two paths, 12 have an index register in the destination,
8 were not explained. A store followed at once by a load of the same place (`fstp m; fld m`) occurs 9 times in
1,312 functions (the four that were read: an `__asm` helper twice, libpng, a member updated and then handed to
an inline helper): it is not something ordinary float code does. `fxch` (93 functions) appears when two or more values are alive on the stack and are used in another
order than they were computed (`u + v` then `u - v`; three locals stored out of order).

#### 7. float and double

| The source has | The bytes show |
| :--- | :--- |
| a `float` local, a `double` local, a `(float)` or `(double)` cast in the middle of an expression | no difference at all, as long as the value stays on the stack: there is no store-and-reload to round it |
| a `double` local kept across a call | an 8-byte slot: `fstp qword ptr [esp+n]` ... `fmul qword ptr [esp+n]` (a float local: `dword`) |
| a function returning `double` and one returning `float` | the same bytes: the value is left in `st(0)` |
| `(float)gd()` stored, `h((float)gd())` | `call; fstp dword ptr [dst]`; straight into the pushed slot |
| `float v = (float)gd(); h(v);` (a named local) | `fstp [esp]; mov eax,[esp]; push eax` |
| a float passed to a `double` parameter | `sub esp, 8; fstp qword ptr [esp]` |
| `gd() * 2.5f` and `gd() * 2.5` (the call returns double) | both `fmul qword ptr`; `g() * 2.5f` with a float call is `fmul dword ptr` |
| a `double` member with a float | the float is loaded, the double is the `qword ptr` operand; on the left of `-` or `/` that gives `fsubr` / `fdivr` |

Rests on: 88 test compiles (both flag rows).

#### 8. Conversions

| The source has | `/G7` | `/G6` |
| :--- | :--- | :--- |
| `(int)x`, `(unsigned)x` | inline: `fnstcw; movzx eax,..; or ah,0Ch; fldcw; fistp; fldcw` | `call __ftol2` |
| `n = (int)x;` into an int member | `fistp dword ptr [member]` directly | call, then `mov [member], eax` |
| `(short)x`, `(unsigned char)x`, `(__int64)x` | `call __ftol2` | `call __ftol2` |
| `(int)floorf(x)` | `call _floor`, then as above | |

| The source has | The bytes show (both flag rows) |
| :--- | :--- |
| `(float)n`, `n` an int member, global or stack argument | `fild dword ptr [n]` in place |
| an int in a register (a register argument, a call result, `n + 1`) | `mov [esp], eax; fild dword ptr [esp]` |
| a `short`, `char`, `unsigned short`, `unsigned char` | `movsx` / `movzx` into a register, then through the stack. Never `fild word ptr`. |
| an `unsigned int` | `fild`, then `test eax,eax; jge; fadd dword ptr [4294967296.0]` |
| an `__int64` | `fild qword ptr` |
| `n * x`, `x * n`, `n + a`, `a - n`, `a / n` with a **plain** float | `fild n` first, then `fmul` / `fadd` / `fsubr` / `fdivr` with the float |
| `(a * x) + n`, `(a * x) - n`, `(a * x) / n`, `n * (a * x)` with a **computed** float | the int is a memory operand: `fiadd`, `fisub`, `fidiv`, `fimul dword ptr [n]` |
| `(a * x) * n` | regrouped: `fild n; fmul a; fmul x` |
| `x / 3`, `3 * x` (int literal) | a float constant: `fmul [0.33333334]`, `fmul [3.0]` |

Rests on: 122 test compiles. Matched functions: the inline conversion is in 62 functions and all 62 were matched
with `/G7`; the unsigned fix-up is in 14 and the source has an unsigned type somewhere in all 14 (a text search).

#### 9. Library functions (`/O2` turns intrinsics on)

| The source calls | The bytes show |
| :--- | :--- |
| `fabs`, `fabsf` | `fabs` |
| `sqrt`, `sqrtf` | `fsqrt` |
| `sin`, `sinf` / `cos`, `cosf` | `fsin` / `fcos`. The sine and cosine of one angle, tried once, gave two separate loads and no `fsincos`. |
| `tan`, `tanf` | `fptan; fstp st(0)` |
| `atan`, `atanf` | `fld1; fpatan` |
| `atan2(a, b)`, `atan2f(a, b)` | `fld a; fld b; fpatan`: the first argument is loaded first |
| `exp` | a long inline run: `fldl2e; fmulp; fld st(0); frndint; ...; f2xm1; fld1; faddp; fscale; fstp st(1)` |
| `log` | `fldln2; fxch st(1); fyl2x` |
| `floor`, `floorf`, `ceil` | a call (`_floor`), the argument stored as a double first |
| `acos`, `asin`, `pow`, `fmod` | a call to `__CIacos`, `__CIasin`, `__CIpow`, `__CIfmod` with the arguments on the float stack |
| `x < 0.0f ? -x : x` | a compare and `fchs`, not `fabs` |

`(float)sqrt(x)` and `sqrtf(x)` are the same bytes. A bare `extern "C" double __cdecl sin(double);` without
`<math.h>` or a pragma is inlined too.

Rests on: 68 test compiles (the same under `/G6`). Matched functions: `fsqrt` 48 times, `fcos` 21, `fsin` 2,
`fpatan` 6, `fptan` 2; the source calls the function every time.

#### 10. `/G6` or `/G7` in float code

Every test above was compiled both ways unless it says otherwise. The x87 instructions differ in two places only:
the float-to-int conversion of section 8, and the `fcompp` already in these notes (in test compiles; in the game
`fcompp` is not a reliable tell, see "/G6 or /G7: one more way to tell"). The arithmetic, the order of
loads, `fxch`, the vector shapes, the int-to-float conversions and the library functions are the same. (26 larger
test functions with loops, inline minimum, maximum and clamp, compares and conversions: only the float-to-int loop
differed; one other differed in which register holds a pointer. Around the float code the usual integer differences remain: `add x, 1` against `inc`, `cmp [m], 0`
against a load and `test`.)

#### What stayed unsettled

1. The key by which the compiler orders the two sides of `+` and `*` (section 2). The plain case is in the table;
   earlier and later uses of the same operand change it, and no rule was found that predicts those cases.
   0x004D2120 has a dot product in the order x, z, y with the loaded pointer changing from term to term; fourteen
   natural spellings were tried and none gives it without `volatile`.
2. In what order several float locals are computed when all are stored later (the cross product through three
   locals came out y, z, x).
3. The 13 places where a `.rdata` constant is loaded first, the 8 unexplained FPU copies and the 2 unexplained
   triple stores above were not read one by one.
4. Two members through two different pointers: "the higher offset is loaded" holds in tests but only in 210 of
   349 places in matched functions. Treat it as a tendency.

### Block copies and fills

Measured on 13 December 2026 with cl 13.10.3052 and the project's flags (`/G7`, and the same with `/G6`):
about 2,700 small test compiles, 93 matched functions compiled again with their case blocks moved, and the
19,146 matched PC functions as a check. "Corpus" means those matched functions, read against the game's own
bytes. Every table in this section and the next is checked by `portal/tests/test_copies_and_switches.py`
(64 tests), wherever the compiler can run.

#### A copy of a whole struct: moves up to 24 bytes, `rep movsd` above

The compiler cuts a block into pieces: dwords, then one word, then one byte. **Six pieces or fewer are plain
moves. Seven or more are `rep movsd`.** So 24 bytes is the last size done with moves (22 is too: five dwords
and a word), and 28 is the first with `rep movsd` (so are 23, 25, 26 and 27). `/G6` and `/G7` give the same
bytes. The type of the members does not matter: ints, floats, shorts and chars of one size copy the same way.
336 compiles (every size from 1 to 44, four places, both flags), no exception. Corpus: 171 `rep movsd` with
a constant count, none under 7 dwords.

| Size | `*p = *q` (p in `ecx`, q in `edx`) |
| ---: | :--- |
| 4 | `mov eax,[edx]` / `mov [ecx],eax` |
| 8 | first dword through `eax`, last through `edx` |
| 12, 16, 20, 24 | one pair `mov eax,[edx+k]` / `mov [ecx+k],eax` for each dword, low address first; the last pair uses `edx` |
| 28 and up | `push esi` / `push edi` / `mov edi,ecx` / `mov ecx,N/4` / `mov esi,edx` / `rep movsd` / `pop edi` / `pop esi` |
| not a multiple of 4 | after `rep movsd`: `movsw` for 2 left over, `movsb` for 1, `movsw` then `movsb` for 3 |

Where the copy is changes the registers, not the cut-off:

| Place | 12 to 24 bytes | 28 bytes and up |
| :--- | :--- | :--- |
| between two globals | three loads first, through `eax`, `ecx`, `edx`, then the stores; then the next three | `mov ecx,N/4` / `mov esi,offset B` / `mov edi,offset A` / `rep movsd` |
| into a local that is passed on | loads and stores mixed, through `eax`, `edx`, and `ecx` last | `mov esi,ecx` / `mov ecx,N/4` / `lea edi,[esp+..]` / `rep movsd` |
| into a member of `this` | an `add ecx,off`, then offsets from 0; pairs through `edx`, the last through `eax` | `lea edi,[ecx+off]` / `mov ecx,N/4` / `rep movsd` |

**These spellings give the same bytes** (7 sizes, both flags, 56 compiles): `*p = *q`,
`memcpy(p, q, sizeof(S))`, `S t = *q`, `S t(*q)`, `S t; t = *q`, `S t; memcpy(&t, q, sizeof t)`. You cannot
tell a struct assignment from a `memcpy` of a constant size.

#### What stops the block copy

| The source has | The bytes show |
| :--- | :--- |
| a struct with a member whose class has its own `operator=` | pairs of moves for every dword, however big (48 bytes: 12 pairs, no `rep movsd`) |
| a class **with a vtable** | never one block. The compiler's `operator=` copies **member by member**, from +4 (the vtable pointer is not copied) |
| .. its `int` and `float` members | one pair of moves each |
| .. a member that is a plain struct of 28 bytes or more | that member's own `rep movsd` (`lea esi,[edx+off]` / `lea edi,[eax+off]` / `mov ecx,N/4`), with the moves for the other members before and after it |
| .. a member that is a raw array (`int m[16]`) | **a loop, one element a turn** (`mov ecx,[esi+edx]` / `mov [edx],ecx` / `add edx,4` / `sub edi,1` / `jne`); up to ten elements are pairs of moves |
| a class without a vtable (a constructor, a destructor or a base class change nothing) | one block: 64 bytes are `mov ecx,0x10` / `rep movsd` |

So **more than six `mov reg,[a+k]` / `mov [b+k],reg` pairs in a row are not a compiler-made block copy**.
They are a member with a hand-written `operator=`, a class with a vtable copied member by member, or a
loop the compiler unrolled (ten turns or fewer). And a `rep movsd` that covers only part of an object, with
single moves round it, is `*this = other` on a class with a vtable. (When the compiler's `operator=` is big
it is also made as a function of its own and called.) 12 compiles.

#### The compiler's own copy against a hand-written one (12-byte vector)

A hand-written `operator=` or copy constructor that copies member by member gives the **same bytes** as the
compiler's own copy in the plain cases: pointer to pointer, global to global, a local copy that is passed on
(4 of 9 places tried). It differs here:

| Place | Compiler's own copy | Hand-written, member by member |
| :--- | :--- | :--- |
| a member copied out (`A = p->v`) | `add ecx,4` first, then offsets 0, 4, 8 | offsets 4, 8, 0xC from the object, no `add` |
| two copies in a row (`p[0] = q[0]; p[1] = q[1];`) | each copy steps the pointers (`add edx,0xC` / `add ecx,0xC`), offsets 0, 4, 8 twice | offsets run on: 0 to 0x14 |
| passed by value | the last two pieces are loaded, then stored: `mov edx,[ecx+4]` / `mov ecx,[ecx+8]` / `mov [eax+4],edx` / `mov [eax+8],ecx` | strictly load, store, load, store |
| three vectors in one struct (36 bytes) | `rep movsd` of 9 | nine pairs of moves |
| returned by value | the place to build it comes on the stack (`mov eax,[esp+4]` .. `ret 4`) | the place comes first, in `ecx` (the class is no longer plain) |

#### Floats: through an integer register, or through the FPU

The kind of copy does not decide this. A compiler-made copy, a member-by-member copy and a hand-written
`operator=` all move floats through integer registers. **A float goes through the FPU only when its value
has to wait**: it is read, and something else is stored before it is written. 44 compiles; not counted on
the corpus.

| The source has | The bytes show |
| :--- | :--- |
| `*p = *q`, or `p->x = q->x; p->y = q->y; p->z = q->z;` | `mov eax,[edx]` / `mov [ecx],eax` .. no FPU |
| a float argument stored, or passed on (`p->x = a;`, `g(a)`) | `mov eax,[esp+4]` / `mov [ecx],eax`, or `push eax` |
| an inline setter or constructor fed from another object: `p->Set(q->x, q->y, q->z)` | `fld [edx+8]` / `mov eax,[edx]` / `fld [edx+4]` / `mov [ecx],eax` / `fstp [ecx+4]` / `fstp [ecx+8]`: the first value through `eax`, the two that wait through the FPU |
| float locals read first, stored after | the same mix of `fld` and `mov` |
| one value stored in two places (`p->x = p->y = q->z;`) | `fld` / `fst` / `fstp` |
| `*p = V(a, b, c)` | a temporary built on the stack with integer moves, then copied with integer moves |
| a `double` member assigned | always `fld qword` / `fstp qword` |
| a struct of doubles assigned whole | integer moves, dword by dword |
| a float passed where a double is wanted | `fld dword` / `sub esp,8` / `fstp qword [esp]` |

#### Passing and returning a struct by value

| Size | Passed (`use(*q)`) | Returned (`return *q;`) |
| ---: | :--- | :--- |
| 4, 8 | pushed, high dword first: `mov eax,[ecx+4]` / `mov ecx,[ecx]` / `push eax` / `push ecx` | in `eax`, or `eax` and `edx`; no hidden argument. Only for a plain struct: with a constructor it is built through a pointer |
| 12 to 24 | `sub esp,N` / `mov eax,esp` / moves through `edx`, the last through `ecx` | through the pointer the caller passes; that pointer comes back in `eax` |
| 28 and up | `sub esp,N` / `mov ecx,N/4` / `mov edi,esp` / `rep movsd` (`esi` set before) | `mov edi,eax` / `mov ecx,N/4` / `rep movsd` |

`*p = g();` with a big struct: the callee builds it in a temporary on the caller's stack, and the caller
then copies it with `rep movsd` from `eax` into `p`. `M t = g();` copies it the same way.

#### `memcpy` and `memset` (intrinsics are on: `/O2` implies `/Oi`)

| The source has | The bytes show |
| :--- | :--- |
| `memcpy(p, q, K)`, K a constant | exactly what a struct copy of K bytes gives (above). Corpus: K of 28 and more, 27 of 27 are `rep movsd` with `ecx` = K/4; K of 24 and less, 3 of 3 are not |
| `memcpy(p, q, n)` | `mov ecx,n` / `mov eax,ecx` / `shr ecx,2` / `rep movsd` / `mov ecx,eax` / `and ecx,3` / `rep movsb`. The copy of n is in `edx` when `eax` is wanted for the result |
| `memcpy(p, q, n * 4)` | `mov ecx,n` / `rep movsd` only: no `shr`, no byte tail |
| `memmove` (constant or not) | a call |
| `memset(p, 0, K)`, up to ten pieces (40 bytes, or 38) | `xor eax,eax`, then one store for each piece through `eax` / `ax` / `al`, low address first. A lone dword is `mov [p],0` |
| `memset(p, 0, K)`, eleven pieces and more (39, 41, 44 ..) | `mov edi,p` / `mov ecx,K/4` / `xor eax,eax` / `rep stosd`, then `stosw` and `stosb` for what is left. Only `edi` is saved |
| `memset(p, 0, n)` | `mov ecx,n` / `shr ecx,2` / `xor eax,eax` / `rep stosd` / `mov ecx,n` / `and ecx,3` / `rep stosb` |
| `memset(p, 0xFF, K)` | the same with `or eax,0xFFFFFFFF` |
| `memset(p, c, K)`, c not a constant | the byte is spread first: `mov dl,al` / `mov dh,dl` / `mov eax,edx` / `shl eax,16` / `mov ax,dx`, then `rep stosd` |

The cut-off for a fill is ten stores, not six. 110 compiles, both flags the same. Corpus: 36 `rep stosd`
with a constant count, none under 12 dwords; `memset(x, 0, K)` with K of 44 and more, 13 of 13 have
`rep stosd` with `ecx` = K/4; with K of 40 and less, 5 of 5 have none.

#### Zeroing and initialisers

| The source has | The bytes show |
| :--- | :--- |
| `S x; memset(&x, 0, sizeof x);` (64 bytes) | `xor eax,eax` / `mov ecx,0x10` / `lea edi,[x]` / `rep stosd`: the **whole** size |
| `S x = {0};` or `int a[16] = {0};` | `mov dword ptr [x],0` (an immediate), then a fill of the rest: `mov ecx,0xF` / `lea edi,[x+4]` / `rep stosd`. **One dword less than the size, starting 4 bytes in** |
| `S x = {0};`, 12 to 44 bytes | `xor eax,eax`, register stores for all but the first member, and the first member as `mov [x],0` in among them (8 bytes: two register stores; 4 bytes: one immediate) |
| `char buf[64] = "";` or `= {0}` | `mov byte ptr [buf],0` / `mov ecx,0xF` / `lea edi,[buf+1]` / `rep stosd` / `stosw` / `stosb`: 63 bytes from buf+1. Corpus: 6 of 6 |
| `char buf[64] = "hello";` | the text copied from the string (`mov eax,[str]` / `mov cx,[str+4]` and their stores), then the rest zeroed: `mov ecx,0xE` / `lea edi,[buf+6]` / `rep stosd` / `stosw` |
| `char buf[] = "hello world";` | dword moves from the string, nothing zeroed |
| `char buf[64]; buf[0] = 0;` | `mov byte ptr [buf],0` and nothing else |
| `int a[16] = {1, 2, 3};` | `mov [a],1` / `mov [a+4],2` / `mov [a+8],3`, then a fill of the other 13 |
| `int a[8] = {1,2,3,4,5,6,7,8};`, `float a[4] = {1,2,3,4};` | one immediate store for each value, low address first; floats as their bit patterns (`0x3F800000`) |
| a `static const` table | no stores at all: the address of the data is used |

So `rep stosd` right after one immediate store to the address just below it is an `= {0}` or `= ""`
initialiser. The same count with no immediate store is a `memset`.

**Member-by-member stores of one constant.** One or two stores are immediates
(`mov [ecx],0` / `mov [ecx+4],0`). Three or more through a pointer usually load the constant into a register
first: `xor eax,eax` (or `mov eax,5`, or `or eax,-1`) and then `mov [ecx+k],eax` for each. The stores keep
the order of the source; `a = b = c = d = 0` stores right to left. Corpus: 920 places with `xor reg,reg` and
three or more stores of it.

This one has exceptions, and they are not settled. The same three stores stayed immediates when the
function's result was alive in `eax` across them (and four did; six took `edi`). Float constants written
into a **local** stay immediates (`mov [esp+k],0` three or twelve times in a row), while int zeros into a
local go through a register. Two stores to globals already use a register. Corpus: 24 runs of three
immediate zeros through a pointer, none of four or more; 27 runs of three to six into stack slots. Read
three or more immediates in a row as "a constructor or initialiser list filling a local, or no register was
free", and try both.

#### Loops that fill, loops that copy

| The source has | The bytes show |
| :--- | :--- |
| `for (i = 0; i < N; i++) p[i] = 0;` with N up to 40 | straight stores, one for each element (chars are joined into dwords: five chars are a dword and a byte) |
| the same with N of 41 and more | `mov ecx,N` / `xor eax,eax` / `rep stosd` (for chars, `ecx` = N/4 and a tail) |
| the same with a count only known at run time | `test n,n` / `jle` / `mov ecx,n` / `xor eax,eax` / `rep stosd` |
| filling with another value (`p[i] = v`, `p[i] = 1.0f`) | the same, with `mov eax,v` |
| `while (p < e) *p++ = 0;` | `rep stosd` too, the count worked out from the two pointers |
| a loop with three stores in the body (a vector), run-time count | stays a loop: `xor esi,esi`, three stores, `add`, `sub ecx,1` / `jne`. With a constant count of 4: twelve straight stores |
| a loop counting down (`for (i = n - 1; i >= 0; i--)`), run-time count | stays a loop |
| `for (i = 0; i < N; i++) p[i] = q[i];` | **never `rep movsd`**. Ten turns or fewer: pairs of moves. More, or a run-time count: a loop |

395 compiles. Corpus: loops in the source of 0x004A17C0, 0x006F7190, 0x006DE750 and 0x004CFE80 are
`rep stosd` in the game. So `rep stosd` is a `memset`, an initialiser, **or a plain loop**; `rep movsd` is a
struct copy or a `memcpy`, never a loop.

An array of vectors with a constructor that zeroes: 2 or 8 elements give immediate stores for every float;
16 give a loop of three stores. An initialiser list (`float m[16] = {1,0,0,0, ..}`) gives 16 immediate
stores in order. The same matrix as "loop of zeros, then the diagonal" gives `xor eax,eax`, 16 register
stores, then the four `0x3F800000`. As `memset` then the diagonal: `rep stosd`, then the four.

#### String functions

| The source has | The bytes show |
| :--- | :--- |
| `strlen(s)` | `lea edx,[ecx+1]` / `mov al,[ecx]` / `add ecx,1` / `test al,al` / `jne` / `sub ecx,edx`. **`/G6` has `inc ecx`** where `/G7` has `add ecx,1` |
| `strlen("hello")` | the number |
| `strcpy(d, s)` | `sub esi,eax` (d minus s) then `mov cl,[eax]` / `mov [esi+eax],cl` / `add eax,1` / `test cl,cl` / `jne` |
| `strcpy(d, "abc")` | `mov dword ptr [d],0x636261`; a longer text is dword moves from the string |
| `strcat(d, s)` | a `strlen` loop on s, a second byte loop to the end of d (`add ecx,-1` first; `dec ecx` under `/G6`), then `shr ecx,2` / `rep movsd` / `and ecx,3` / `rep movsb` |
| `strcmp(a, b)` | a loop that compares two bytes a turn (`add eax,2` / `add esi,2`), ending `xor eax,eax` on one side and `sbb eax,eax` / `sbb eax,-1` on the other |
| `strcmp(a, "hello") == 0` | `mov edi,offset text` / `mov ecx,6` / `xor eax,eax` / `repe cmpsb`: the length plus one. Corpus: 7 of 7 |
| `memcmp(a, b, 16) == 0` | `mov ecx,4` / `repe cmpsd`; with a run-time size `repe cmpsb` then `sbb eax,eax` / `sbb eax,-1` |
| `strncpy`, `strncmp`, `_stricmp`, `strchr`, `memmove` | calls |

* `inc` against `add reg,1` in the `strlen` loop tells `/G6` from `/G7`: corpus 79 of 79.
* In `strcmp`, `/G7` compares with memory (`cmp dl,[esi]`) and `/G6` loads first (`mov bl,[esi]` /
  `cmp dl,bl`, with `ebx` saved). Corpus 16 of 18: two `/G6` functions (0x006F5860, 0x005ABF90) have the
  memory form. The two-register form is a safe sign of `/G6`; the memory form is not a safe sign of `/G7`.
* `repne scasb` never came out of this compiler at `/O2` (0 of about 2,700 compiles), and the game's whole
  code has the byte pair once. Do not look for a source form that gives it.
* Built for size (`/O1`) nothing is expanded: `strlen`, `strcpy`, `memset` and `memcpy` are calls, and a
  12-byte struct copy is `movsd` / `movsd` / `movsd` with no `rep`. No matched function has a bare `movsd`.

#### You see this, write that

| The bytes show | Write |
| :--- | :--- |
| `mov ecx,N` / `rep movsd`, N of 7 and more, maybe `movsw` / `movsb` after | a struct assignment or `memcpy` of 4N (+2, +1) bytes. Either spelling works |
| `shr ecx,2` / `rep movsd` / `and ecx,3` / `rep movsb` | `memcpy` with a run-time size; after two byte loops it is `strcat` |
| up to six load/store pairs through `eax`, the last through another register | a struct of up to 24 bytes copied whole |
| seven or more pairs in a row | a member with its own `operator=`, or a short copy loop |
| `add reg,off` before the pairs, offsets from 0 | the compiler's own copy of a member; without the `add`, a hand-written one |
| `fld` / `fld` / .. / `fstp` / `fstp` with no arithmetic | values read before any is stored: an inline `Set(a.x, a.y, a.z)` or constructor |
| `xor eax,eax` / `mov ecx,N` / `rep stosd` | `memset(p, 0, 4N)`, or a loop of N zero stores (N of 41 and more) |
| `mov [x],0` then `rep stosd` at x+4 with one dword less | `T x = {0};` |
| `mov byte [x],0` then `rep stosd` at x+1, `stosw`, `stosb` | `char x[N] = "";` |
| `xor eax,eax` and up to ten stores of `eax` | `memset` of up to 40 bytes, or the members set to 0 one by one (the order of the stores is the order of the source), or a loop of up to 40 turns |
| `mov al,[r]` / `inc r` or `add r,1` / `test al,al` / `jne` | `strlen` (and it names the flag) |


### Switch statements

#### Which form a switch takes

Count the **compares the switch would need**: 1 for a case value on its own, 2 for a run of neighbouring
values that share one body (`case 1: case 2: case 3:`), however long the run.

| The switch has | The bytes show |
| :--- | :--- |
| fewer than 4 compares | a chain of tests, no table |
| 4 or more, and highest minus lowest is 254 or less | one jump table: `cmp reg,high-low` / `ja default` / `jmp [reg*4+table]` |
| the same, with many holes | a byte table as well: `movzx eax,byte ptr [reg+bytes]` / `jmp [eax*4+table]` |
| highest minus lowest is 255 or more | compares that split the values (`cmp reg,K` / `jg` / `je`), with a table or a chain for each part |

Whether there is a `default` makes no difference. `/G6` and `/G7` choose the same form. Corpus: the form
(none, plain table, two tables) worked out from the case values of the source is right for 124 of 124
matched functions with one switch (50 chains, 60 plain tables, 14 with a byte table), and the constant of
the bounds check is "highest minus lowest" for 74 of 74.

**Plain table or byte table.** With r = highest minus lowest plus one, and b = the number of different
case bodies (the default not counted): the byte table is used when **3r > 4(b + 3)**. That is the smaller
of the two in bytes (4r against r + 4(b + 1) + 8). 141 of 141 compiles with one body for each case, 31 more
with shared bodies; it is the rule the corpus check above uses.

| Cases | Form |
| :--- | :--- |
| 0, 1, 2, 3 | table of 4 |
| 0, 1, 2, 8 (4 bodies, r = 9) | plain table of 9: the holes point at the default |
| 0, 1, 2, 9 (r = 10) | byte table of 10, jump table of 5 |
| 8 bodies over 14 values / over 15 | plain / byte table |
| 12 bodies over 20 / over 21 | plain / byte table |
| `case 1: case 2: case 3:` one body, `case 4: case 5: case 6:` another (r = 6) | plain table of 6 |
| the same over 7 values | byte table of 7, jump table of 2 |
| 0, 1, 2, 3 and 254 | byte table of 255: the widest there is |
| 0, 1, 2, 3 and 255 | no table: compares |

#### The bounds check and the rebase

The value is moved so the lowest case is 0, then checked without sign: `cmp reg,N` / `ja default`, N being
highest minus lowest. With the lowest case 0 there is no rebase.

| Where the value is | Lowest case 5 | Lowest case 1 |
| :--- | :--- | :--- |
| just loaded (`mov eax,[esp+4]`, a global, a call's result) | `add eax,-5` | `/G7`: `add eax,-1`. `/G6`: `dec eax` |
| in a register that is kept (`this` in `ecx`, an argument in `ecx`) | `lea eax,[ecx-5]` | `lea eax,[ecx-1]` |
| lowest case negative (-2) | `add eax,2` | |
| lowest case 200 | `add eax,0xFFFFFF38` | |

No `sub` comes before a table: 0 in the compiles, and in the corpus 79 tables have `add reg,-N` (35),
`dec` (2, both `/G6`), `lea` (3) or nothing (39). `add reg,-1` is `/G7` only (15 of 15).

The type of the value shows in the load: `movsx eax,byte ptr` for `char`, `movzx eax,byte ptr` for
`unsigned char`, `movsx` / `movzx eax,word ptr` for the shorts, a plain `mov` for an `int` or an `enum`. A
bit-field is `shr` and `and` first (`shl` / `sar` when signed). The bounds check stays even when every
value has a case (`and eax,7` / `cmp eax,7` / `ja`). An `__int64` is checked in halves (`test eax,eax` /
`jl` / `jg`, then the low half).

#### Where the tables are, and the function's size

The jump table comes straight after the function's last instruction, on a 4-byte boundary. The gap is
filled with `nop` (1 byte), `mov edi,edi` (2) or `lea ecx,[ecx]` (3). With two tables the jump table is
first and the byte table follows it at once, with nothing after it.

**The tables are part of the function.** The registry's size runs to the end of the last table: corpus 87
of 87 functions with a jump table have it inside `[va, va+size)`, at an address that divides by 4, and the
size ends exactly where the last table ends (16 of 16 with a byte table end at "byte table + N + 1"). The
gap was 0 bytes 29 times, `nop` 13, `mov edi,edi` 25, `lea ecx,[ecx]` 20.

In the byte table the bodies are numbered by rising case value, and the default has the highest number, so
the default is the last entry of the jump table. The `ja` goes to the same place.

#### The order of the bodies

| Form | Order in the bytes |
| :--- | :--- |
| jump table (plain or with a byte table) | the case bodies **in the order of the source**; the **default body last**, wherever it is written |
| chain of tests | the default body first (it is what the last test falls into), then the cases **from the highest value down**. The order of the source does not matter |
| split by compares | part by part in rising order; inside a table part the source order, inside a chain part highest first |

* The default stays where it is written only when the case above falls into it. A default that falls into
  a case is moved to the end together with that case.
* Without a default the last test of a chain is `jne end`, and the highest case follows it.
* Corpus, by recompiling matched functions with their case blocks moved: with a table, moving the default
  left the bytes the same in 22 of 22, and reversing the cases changed them in 60 of 63 (the other three
  have one body besides the default's). With a chain, reversing the cases left the bytes the same in 30 of
  30, and moving the default in 11 of 11.
* In chains of the corpus the `je` targets fall as the tests go on in 27 of 34. The other seven have two
  cases with one body, a fall-through, or an empty case.

#### What each way of writing a case does

| The source has | The bytes show |
| :--- | :--- |
| `return x;` in each case | the same bytes as `r = x; break;` in each case and `return r;` after: each body ends in its own `ret` |
| `int r = 99;` before, no default | `mov eax,99` between the `cmp` and the `ja` |
| `case 0: case 1:` with one body | two entries with one target |
| the same code written twice in two cases | folded: also two entries with one target. You cannot tell which was written |
| a case that falls through | its entry points a little above the next body |
| `case 4: break;` at the top end, no default (or `default: break;`) | no entry: the table is one shorter |
| `case 4: default:` together | no entry for 4 |
| `case 4: f(); break; default: f(); break;` | an entry for 4 that goes where the default goes |
| `case 4: goto done;` with `done:` after the switch | an entry for 4 |
| `case 1: break;` in the middle | an entry that points at the end of the switch |

So a table one longer than the cases you can see has a last case with code of its own that matches the
default's, or a `goto`. (0x005DE3F0 and 0x005BD950 are like this in the corpus.)

#### A chain of tests: `sub` or `cmp`

The tests are in rising order of the case values, whatever the source order. The compiler takes the form
with fewer bytes and `cmp` on a tie: 680 of 680 pairs and triples.

| Cases | Tests |
| :--- | :--- |
| 0, 1, 2 | `sub eax,0` / `je` / `sub eax,1` / `je` / `sub eax,1` / `je`. `/G6`: `dec eax` for each `sub eax,1` |
| 5, 6, 7 | `sub eax,5` / `sub eax,1` / `sub eax,1` |
| 1, 5, 9 | `sub eax,1` / `sub eax,4` / `sub eax,4`: each test subtracts the gap |
| 10, 20, 30 | `cmp eax,10` / `cmp eax,20` / `cmp eax,30` |
| 0, 10, 20 | `test eax,eax` / `cmp eax,10` / `cmp eax,20` |
| 100, 200, 300 | `sub eax,100` three times (a `cmp` with 200 needs four more bytes) |
| -1, 0, 1 | `cmp eax,-1` / `test eax,eax` / `cmp eax,1` |
| `case 1: case 2: case 3: case 4:` one body | a range test: `test eax,eax` / `jle default` / `cmp eax,4` / `jg default` |

In short: neighbours (a gap of 1 or 2), or a first value of 1 or 2, give `sub`. Values further apart that
fit a byte give `cmp`.

* `sub reg,0` before a `je` is always a switch whose lowest case is 0: corpus 26 of 26 functions.
* `dec reg` in a chain is `/G6` and `sub reg,1` is `/G7`: corpus 47 of 47.
* Of 61 `sub` chains in the corpus, 53 are in functions with a `switch` in their text, 7 include a libpng
  file that has the switch, and one (0x005858C0) was matched with `r -= 1; if (r) ..` written out by hand.

#### A switch or an `if` chain

| | `switch` (no table) | `if (x == a) .. else if (x == b) .. else ..` |
| :--- | :--- | :--- |
| the tests | all first, each `je body` | each test is followed by its own body: `cmp` / `jne next` / body / `jmp end` |
| their order | rising value | the order of the source |
| the bodies | default first, then highest value down | the order of the source, the `else` last |
| the form of a test | `sub` chains where that is shorter; `sub reg,0` for 0 | always `cmp reg,K` (`test reg,reg` for 0) on the unchanged value |
| two values, one body | neighbours become a range test (`test` / `jle` / `cmp reg,2` / `jle body`) | `x == 1 \|\| x == 2` is `cmp reg,1` / `je` / `cmp reg,2` / `je` |
| a range | `test eax,eax` / `jle` / `cmp eax,4` / `jg` for cases 1 to 4 | `x >= 1 && x <= 4` is `cmp eax,1` / `jl` / `cmp eax,4` / `jg` |

A `cmp` chain alone does not say "switch": of 114 chains of two or more `cmp reg,K` / `je` on one register
in the corpus, 13 are in functions with a switch. Look at where the bodies are. The switch's range test for
cases 1 to 4 is the same bytes as `if (x > 0 && x <= 4)` (compiled both ways: identical).

#### You see this, write that

| The bytes show | Write |
| :--- | :--- |
| `cmp reg,N` / `ja D` / `jmp [reg*4+T]`, N+1 entries | a switch on values 0 to N; a hole is an entry equal to D |
| `add reg,-K` or `lea r2,[reg-K]` before it | the lowest case is K |
| `movzx r,byte ptr [reg+B]` / `jmp [r*4+T]` | the same switch with holes: read the byte table to get each value's body; the highest number is the default |
| bodies after the `jmp [..]` | your case blocks in that order; put the default anywhere |
| `sub reg,a` / `je` / `sub reg,b` / `je` .. | a switch of at most three compares; the cases are a, a+b, ..; the body after the last test is the default (or the highest case when the last jump is `jne`); the order you write them in does not matter |
| `cmp reg,K` / `jg` / `je` then more tests | a switch whose values are far apart; K is one of the cases |
| a table entry that goes where `ja` goes, at the top of the range | a case with its own copy of the default's code, or `goto` |
| `mov eax,K` between the `cmp` and the `ja` | `int r = K;` before the switch, no default |
| `cmp` / `jne next` / body / `jmp end`, again and again | an `if` / `else if` chain, not a switch |

#### Not settled (copies, fills and switches)

* When three or more stores of one constant stay immediates instead of going through a register (see
  "Zeroing"). It follows which registers are free; no rule that holds everywhere was found.
* Which case value becomes the `cmp reg,K` / `jg` / `je` of a split switch. It is the middle value when the
  parts are alike (10 cases in two groups: the first of the upper group), but with 0 to 5 and 500 it is 500.
  The five matched functions with values over 255 apart were left out of the corpus check.
* Chains with negative case values gave `cmp` in the two sets tried; the byte rule would say `sub`.
* The FPU rule for float copies comes from small test functions only (44 compiles).
* How many elements of an array of objects are constructed with straight stores before it becomes a loop
  (8 are, 16 are not).
* The 40-turn limit for a fill loop was measured with one store in the body.
* The register orders in the copy tables are for the simple functions shown; a busy function uses other
  registers, but the cut-offs and the order of the addresses stay.

### Tools

`python portal/scripts/listing.py work/pc_XXXXXXXX.cpp` prints the compiler's own listing for the target
function: each line of your C++ above the instructions it became, with a `*` where the game's byte differs.

The starter (`agent.py packet`, `disasm_synth.synthesize_cpp`) writes three of the forms above by itself
(15 December 2026): a `bool result` local for a bool function whose register exit is `mov al,bl` beside
constant exits; `memset` / `memcpy` for `rep stosd` / `rep movsd` with a constant count (with the
`stosw` / `stosb` tail); and the `/G7` control-word dance as one `(int)` conversion into a named local.
First starter only, 150 matched PC functions below 0x00650000: 7,372 to 7,628 bytes in place, 44 to 48
exact, none worse. All 178 matched functions with a `rep stosd`/`rep movsd`: 0 to 37 exact. Tried and
dropped (made the sample worse): every global file-local in the first starter (that stays a later
reading), and an early `return` in place of a `goto` to a shared `return` (the goto keeps the one exit).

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

**Moves added on 13 December 2026.** Each comes from one of the experiments above. They work on the
function under test (the one `--match` names, else `sub_<the address>`, else the last function in the
file); one time in seven they pick another function of the file instead. A move that cannot read the
source changes nothing, so odd C++ never stops a run.

* **Braces round a run of statements, and off again** (`r_wrap_block`, `r_unwrap_block`). `a; b; c;`
  becomes `a; { b; c; }`. It is for a frame that is one local too big: two locals share a stack slot only
  when they sit in sibling blocks ("When two locals share stack space"). A run is only wrapped when nothing
  it declares is used after it, and four times in ten a second run of the same block is wrapped in the same
  try, which gives the two siblings at once. Braces come off only when no name inside would clash with, or
  be seen by, the rest of the block.
* **A run of statements into a `__forceinline` helper** (`r_extract_helper`), **or two runs into two
  helpers** (`r_extract_two_helpers`). The helper is a member, written into the class just before the
  function's own declaration, when the function is a member; otherwise it goes above the function. It is
  given the locals the run reads (plain values for numbers and pointers, `const T&` for anything else, `T&`
  when the run assigns to it) and returns the one local of the run that is used afterwards. Only runs that
  declare a local of their own and hand on at most one, or that end by assigning one local of the function,
  are taken, and never one with a `return`, `break` or `continue` in it. Runs that end in the declaration
  of what they hand on (`T x = ...;` becomes `return ...;`) and need little passed in are chosen most often.
  It is for the same near miss as the braces, where the braces cannot say it: the locals of a helper that
  is expanded in place are laid out apart from the function's own. 0x0054EAD0 goes from 406 to 417 of 417
  this way. One helper is enough there, the one that finds the closest point and returns
  `closestPoint - position` directly; the same helper written as `Vector steerAt = ...; return steerAt;`
  scores 152.
* **A call inside another call's arguments, or in a local before it** (`r_nest_call`, `r_unnest_call`).
  `T* o = f(a); g(o);` becomes `g(f(a));` when `o` is read once, and back, with the local's type taken from
  the declaration of `f` in the file (or from the cast, for `dynamic_cast<T*>(x)` and its kin). It is for
  a stack clean-up in the wrong place: one `add esp` after both calls means a local between them, an
  `add esp` after each means one nested expression ("When the stack is cleaned up after a call").
* **The four spellings of a float comparison** (`r_float_compare`). `a < b`, `b > a`, `!(a >= b)` and
  `!(b <= a)`, and the same for `<=`, `>` and `>=`, with the whole of each operand moved (`p->x * 2.0f`,
  not just `x`). It is for a `test ah` mask or a jump that differs, or the wrong side loaded first
  ("Reading a float comparison off the bytes"). Comparisons that look like floats (a float literal, a name
  the file declares `float` or `double`) are picked most of the time, any other comparison otherwise. The
  older `flip a comparison` move only knew `a < b -> b > a` on single names.
* **Two arms given one ending** (`r_ternary_tails`). `T x = c ? f(a) : g(b); U y = h(x);` becomes
  `U y = c ? PermTail1(a) : PermTail2(b);` with two inline helpers that each make their call and then do
  `h`. It is for the sign described under "Two arms that end the same way are given one ending": something
  pushed before the conditional jump, two short arms, one long shared tail, and one `add esp` for the lot.
  0x0056A580 goes from 52 to 78 of 78 with it. It is only tried when both arms are single calls to
  functions the file declares (the helpers' parameter types come from those declarations), the next
  statement uses the result and no other local, and the result is not used again. When the next statement
  does use other locals, the tail is the widest call or cast round the result that uses none of them
  (`obj->Use(dynamic_cast<T*>(x), 0)` gives helpers that end in the cast), and the rest of the statement
  stays where it is.
* **An argument read into a local before an earlier statement, and back** (`r_hoist_arg`,
  `r_inline_local`). `a(); b(argv[2]);` becomes `const char* t1 = argv[2]; a(); b(t1);`, with the local
  put up to four statements earlier, never above the declaration of anything it reads. It is for a read or
  a push that the game does before the code of an earlier statement. The way back puts a local that is read
  once into the place where it is read (not into a loop, and not into the body of an `if`).
* **A stored value kept in a local too** (`r_local_for_store`). `G = e; f(G);` becomes
  `T v1 = e; G = v1; f(v1);` for a global or a member whose type the file declares. It is for a value the
  game keeps in hand (on the float stack, in a register) where yours is loaded again from memory. With the
  move above it gives the 66 of 68 form of 0x0040B2C0.
* **`static` on a `__declspec(noinline)` helper, on and off** (`r_static_helper`). A function nothing
  outside the file can call has no calling convention to keep, so the compiler hands it arguments in
  registers ("Functions that take an argument in a register"). It is for a call site that loads `edx` or
  `eax` where yours pushes, or the other way round. An `extern "C"` on the helper and on its earlier
  declaration is taken off when `static` goes on.
* **`extern` or `static` for address-named data** (`r_data_linkage`). `extern "C" float DAT_007B8FE8,
  DAT_007FD314;` becomes `static float DAT_007B8FE8, DAT_007FD314;` and back, one declaration or all of
  them at once. A store to an extern global holds back later reads through pointers, so the compiler will
  not move such a read above the store; a file-static global whose address is never taken does not hold
  anything back. It is for a read (`mov eax, [argv+8]`, a push) that the game does before a store and you
  do after. 0x0040B2C0 goes from 50 to 68 of 68 on this alone. Arrays, initialised data and anything the
  file takes the address of (`&DAT_...`) are left as they are: the move has no effect there.
* **A float literal given a name** (`r_named_constant`). `desired * 0.125f` becomes
  `desired * PERM_CONST_1` with `extern const float PERM_CONST_1;` near the top of the file, and
  `x / 8.0f` becomes either `x / PERM_CONST_1` or a multiply by the reciprocal. The compiler orders
  independent instructions by how slow it takes the float instruction before them to be, and a constant
  whose value it cannot see is costed differently from a literal. It is for one float instruction and one
  integer instruction in the other order, as in 0x0054CD70 (212 to 218 of 218, `fcomp` before an `and`).
  The check counts the constant's four address bytes as alike and says which address the game reads at
  that place, so the permuter renames `PERM_CONST_1` to `DAT_<that address>` by itself and checks once
  more; the literal's value stays in a comment on the declaration. When the check cannot give the address,
  the name stays, the permuter says so, and the result is not a match until a person renames it. Read a
  result that has such a constant: where the bytes are the same either way, the literal is the better C++.

**The walk changed with them.** One try in three now starts from the best version so far, or (half of
those) from the file as it was given, instead of from where the walk stands. The walk takes every equal
score, and the new moves give many of those (a block, a helper, a local that changes no byte), so within a
few tries it stood on a version where the one move that was needed no longer applied: on 0x0056A580 a
first run walked off after its first try and was stopped after ten minutes without a match. Starting
again from the best so far was not enough either: with seed 3 the second try scored 59 of 78, a shape the
two-arms move does not fit, and 300 tries from there found nothing. The file as given is the one place
every reshaping move was written for.

**What a result looks like.** Helpers are named `PermHelper1`, `PermTail1`, locals `t1`, `v1`: rename
them. A match can also carry a change that did nothing (a pair of braces, a returned value pulled into a
local in some other function): take those out and check again before `keep`.

The moves are unit-tested without the compiler in `portal/tests/test_permute_moves.py` (48 tests). Run on
the four near misses they were written for, the permuter finds each match by itself: 0x0054EAD0 from 406 of 417
in 5 tries, 0x0056A580 from 52 of 78 in 36, 0x0040B2C0 from 50 of 68 in 1, 0x0054CD70 from 212 of 218 in 39
(seed 7, one check at a time).

### The diff doctor (15 December 2026)

`python portal/scripts/doctor.py work/pc_XXXXXXXX.cpp` (not `portal/doctor.py`, the setup check) compiles the
near miss, disassembles the game's bytes and yours, lines them up and names the shapes of this page it sees, each
with the spelling that fixed it before. `--apply` tries those spellings (a few seeds each), diagnoses the best
results again and goes one step further; `permute.py --doctor` does the same before its walk, then gives half
of the walk's picks to the moves the doctor named. Nothing is recorded.

| Shape the bytes show | Moves tried first (`permute.py`, `DOCTOR_REWRITES`) | Seen in, reproduced |
| :--- | :--- | :--- |
| 1 a bool kept in BL (`mov al,bl` exits) against constant exits | `r_result_local` (early returns into one `result`), `r_result_and_chain`, `r_getter`, `r_early_return` | 0x0056C900 (1 check), 0x00534A50 (getter + result, 4), 0x00534FD0 (1): the registry's texts |
| 2 the same tests, a jump inverted (`jl` to an exit right after against `jge` to one laid out last) | `r_split_or_return`, `r_join_or_return`, `r_guard_exit`, `r_explicit_else` | 0x006487C0 (seen; still open) |
| 3 a run of 0 / -1 stores in another order or register | `r_store_struct` (member struct with inline constructor), `r_store_memset`, `r_store_loop` | 0x0044D820 (seen; still open) |
| 4 `_ftol2` against inline `fistp` | `r_cast_local` (a named local for the second use), `r_cast_twice` | 0x005C3050 (the rate local; 29 to 56% alike, still open) |
| 5 a read moved against a store to a global, or into another register | `r_data_linkage` (now drops `const` when it makes a global `static`), `r_global_local` | 0x0040B2C0 with its floats `extern` again (1 check), 0x00528870 (1) |
| 6 store then load in the game, load first here | `r_member_ref` (`T& r = o->m;`), `r_ref_helper` | 0x00438320 (1 check) |
| 7 members read again inside the game's loop | `r_vector_member` (first/last into a struct with `size()` and `operator[]`) | 0x005C5DF0 (1 to 4 of 98; the full fix also needs the search assigned to the member) |
| 8 two callee-saved registers exchanged | `r_bool_helper`, `r_unnest_call`, `r_hoist_arg`, `r_getter`, ... | 0x0055D9D0 (seen; still open) |
| 9 two constant multiplies against one folded | `r_split_fold`, the doctor's own `r_literal_constant` (the value read from the game) | 0x0058AE70 (8 checks: `float f1 = clamped * 0.017453292f;`, the registry's text) |
| 10 setcc / two-register compare against jumps / one test | `r_arms_store`, `r_bool_return`, `r_ternary_value` | 0x00461DC0 (1 check) |
| 11 the same address with base and index the other way round (`[esi+eax+0Ch]` against `[eax+esi+0Ch]`), or two member loads exchanged between the same two registers | `r_self_this` (`T* self = this;`, every member through `self->`; run again it takes the self out), `r_local_for_condition`, `r_pull_local` | 0x0044CE50, 0x00472680, 0x005A7330 (each 1 check with the self taken out) |
| 12 the same member stores in another order, or the next call's `push`/`lea` set up above them (surest in a constructor) | `r_store_via_ref` (one variant per member store, `int& ref1 = m_Field48; ref1 = 7;`, or a pointer; the stores where the order first differs first), `r_store_struct` | 0x00630D00 (1 check), 0x0054BB40 (5), 0x004BEA90 (10), 0x006397D0 (15), with the barrier taken out |

**Measured** on 37 near misses from the swarm's `near/` folders (every 4th or so of those up to 400 bytes;
three more do not compile as given), 3 minutes each, the plain permuter and `--doctor` side by side, seed 1:
plain 3 matches, 16 improved, 193 bytes gained; `--doctor` 5 matches, 20 improved, 422 bytes gained. Without
the two files the moves were written on (0x00461DC0, 0x0058AE70): 3 matches each (0x00489930 and 0x00528870,
new, both a file-local `static` global; 0x0051B880 again), 18 improved against 15, 413 bytes against 189 of the
2,249 missing; the doctor was ahead on 8 files, behind on 7. The big steps: 0x00492C70 187 to 300 of 303
(one `result` local), 0x00442500 30 to 95 of 128, 0x00485180 16 to 67 of 306 (plain 32), 0x005FA460 108 to 125
of 129. On the five near misses whose fix is known (rows 1, 5, 6), the plain permuter in 3 minutes matched only 0x0040B2C0 (and left 0x0056C900 at 96 of 106, 0x00534A50 at 92 of 113, 0x00534FD0 at 18 of 118, 0x00438320 at 57 of 63); `--doctor` matched all five in 1 to 4 checks. Where it loses, it saw no shape or the wrong one and spent its first 40 checks on it. The global-register
row was added after the measurement (0x00528870 then matches in 1 check); tests in
`portal/tests/test_diff_doctor.py`. Rows 11 and 12 (the two steering moves of the research swarm, 15 December 2026) were added
later; tests in `portal/tests/test_steering_moves.py`. The two moves are deterministic, so the doctor tries every
variant (up to 24, the stores it points at first) rather than a few seeds, and compiles them together.
`python portal/scripts/autosteer.py work/pc_XXXXXXXX.cpp` does only these two: it writes the `self` variant and one
variant per member store to `work/<name>.steer/`, checks them in one batch, and steps once more from the best.
On the eight swarm matches with the spelling taken out it found all eight (3 to 30 checks each). On ten open
constructors from their starters (0x00447F40 .. 0x0056FDF0) it matched none: those starters are held back by
the frame or the class, not the store order (bytes in place 420 to 432 of 1,182 with autosteer, 444 with
`doctor.py --apply`).

## Compiler study round 2 (14 December 2026)

Six studies, each resting on its own test compiles and counts over the matched PC functions below
0x00650000. The exception-frame part is section 12 of "Reading an exception frame" above.

### The register that holds 0 (`xor ebx,ebx; cmp al,bl; mov [esi+10h],bl; cmp edi,ebx`)

Compiler study, 14 December 2026. About 5,600 test functions (5,040 of them in one sweep of store orders), plus
the 13,502 matched PC functions below 0x00650000 read for the corpus counts. Flags: the game's own rows; `/G6`
and `/G7` gave the same answer every time it was checked.

**What makes a zero register.** Two things, and nothing else:

| The source has | The bytes show |
| :--- | :--- |
| several **stores of 0** into memory (`m_a = 0; m_b = 0; m_flag = false;`, the frame's state number 0 counts too) | `xor r,r` and every store is `mov [x],r` / `mov [x],rl` |
| a **local that is 0 on some path and is read there**: `T* p = 0; if (..) p = ..; use(p);`, `bool result = false; .. return result;`, a `new` (its null path) | `xor r,r` early, r used for every 0 while the local is still 0, then `mov r,eax` (the local takes its real value). No `xor` on the null path |

Compares with 0, `if (x)`, pushes of 0 and `return 0` never make one on their own (40 test functions: 1 to 5
compares, pushes or `== 0` tests and no stores never gave one). A local that is set to 0 but never read as 0
is dropped and makes nothing.

**How many stores.** Test functions where a call comes after the stores (so the register has to survive a call):

| Stores of 0 | 1 | 2 | 3 | 4 | 5+ |
| :--- | :--- | :--- | :--- | :--- | :--- |
| between two calls (`h(); m0=0;..; h(); if (q) ..`) | no | no | no | yes | yes |
| after `if (a) f(a);`, at the end | no | yes | **no** | yes | yes |
| before 2 to 4 `if (c) f();` tests | no | no | no | yes | yes |
| with no call after them | no | `eax` | `eax` | `eax` | `eax` |

The hole at exactly 3 showed up in all five families tried (int, byte, global, `== 0`, loop before). Corpus,
for functions that make a call: of those with 0/1/2/3/4/5/6+ zero stores, 1%/4%/9%/32%/78%/86%/99% have a
callee-saved zero register. 253 of the 266 constant zero registers found are stored at least once. Two stores
inside a loop body are enough (a loop counts extra). One test with the stores at the top of the loop body
instead of the bottom gave immediates.

**Once there is one, every 0 uses it:** `cmp [m],r` for `if (m)`, `m == 0` and `m > 0`, `push r` for an
argument 0, `cmp reg,r` for a variable. The one exception is a value that **dies at the test**: a call's result
used only by the `if` is `test eax,eax` / `test al,al`. If it is used again (stored, a `this`, an argument,
a later read, `b ? f() : false`), it is `cmp eax,r` / `cmp al,bl`. Test functions: 9 of 9 followed this rule.
Corpus: all 13 `cmp eax/al,zero` right after a call have the result used again.

**Which register.** No call in the way: a scratch one (`eax`, `ecx`). Otherwise it ranks with the other values
that have to survive calls, by how often each one is used: the most used gets ESI, then EDI, then EBX, then
EBP (12 of 12 test functions). A byte use (`mov [x],bl`, `cmp al,bl`) needs EBX whatever its rank. If two
values need EBX, the zero register gets a second `xor` in another register. Corpus: zero registers with a byte use
are all EBX (124); without one: EDI 65, ESI 37, EBX 30, EBP 10. With no call but EAX/ECX/EDX all busy, it is
still EBX (0x004E7120).

**One register, one life.** The zero register is a single value: any 0 used later in the function keeps it
alive to that point (a store, a compare, `f(0)`, `if (m)`; only `return 0` and a test on the local itself do not). This
is what the parked near misses with "zero in EBX, later EBX is something else" against "my zero in EBP for the
whole body" show. Test functions: `T* p = 0; void* m = alloc(8); if (m) p = new (m) T(a);` puts the zero and `p` in
one register (`cmp eax,edi; je; .. mov edi,eax`); the same with one `m_x = 0;` after it gives two registers
(zero in EBX for the whole body, `p` in EDI with its own `xor`), 13 of the 15 later uses tried did that.
Corpus: 37 functions where the zero register becomes another value; 34 of them have a local `= 0/NULL/false`
or a `new` in the source.

| You see this | Write that |
| :--- | :--- |
| `xor r,r`, 0 stored or compared through r, later `mov r,eax`, r read on a path that skipped it | `T* x = 0;` before, `x = ...` in the branch |
| one shared false exit `mov al,bl` / `mov eax,ebx`, other exits compute | `bool result = false; .. result = ..; return result;` (early `return false;` gives `xor al,al` and immediates: 0x00533E10) |
| a store before the first test that both branches need (`cmp [g],ebx; .. mov [esi+58h],ebx; jne`) | the same store in both branches; the compiler hoists the pair above the jump (0x00533E10) |
| immediates where the game has a zero register | count the zero stores (the 3 hole), add the `= 0` local, or remove a 0 the game does not have later |

`agent.py packet` names a PC function's zero register with its counts and what they say (the 3 hole, a later
value, the `mov al, bl` exit, `cmp eax, ZERO` after a call); the starter writes each use as the literal 0
(`portal/tools/round2_hints.py`, `starter_synth.zero_constants`).

**Not settled:** why exactly 3 stores make no register when 2 and 4 do; why stores at the top of a loop body
stayed immediates (one test); how a tie in use counts is broken between ESI, EDI and EBX.

Matched with it: 0x004E7120, 0x00436250, 0x005ADD50 (constructors and resets: the store count), 0x00533E10
(the `result` local).

### Which value gets ESI, EDI, EBX or EBP (compiler study, 14 December 2026)

A value that has to survive a call goes into one of the four registers a call keeps. Which value goes where
follows one plain rule. It explains most "two registers swapped" near misses, and five of them closed
once the source was written the way the rule needs.

#### The rule

* **Each value is given a weight.** The weight is about how many times the value appears as an operand in
  the finished code. `lea esi, [edi+edi*2]` counts `edi` twice. `a + a` counts once (it is folded first).
  A use inside a loop counts about eight times.
* **The heaviest value gets ESI, then EDI, then EBX, then EBP.** On a tie, the value **defined first** wins.
  `this` counts as defined at entry. A parameter counts as defined where it is first loaded.
* **None of these change the order:** the order of declarations (only the order of definitions counts),
  the order of first use after the definition, the `register` keyword, pointer or `int`, or a plain
  pass-through inline helper (`inline void U(int x) { h(x); }`).
* **A parameter weighs about one use less than a local.** A parameter beats `this` only with at least two
  more uses.
* **A `bool` kept in a register takes EBX** (it needs BL). The next value then goes to EBP even when ESI,
  EDI and EBX would otherwise do.

Rests on about 190 compiles of synthetic functions: 2 to 4 call results with use counts 1 to 8, `this`
against locals and against parameters (about 80 of them), loops, `if` arms, declaration and definition
order. Every one fits the rule. Two cases fit only roughly: one use in each arm of an `if`/`else` weighed
like 3 plain uses, not 2, and one use inside a loop weighed between 7 and 8.

#### Why the game and a rebuild swap two values

The weights are taken **before** some late clean-ups run. So source that the game's compiler cleaned up
afterwards still carries its old weight, even though nothing of it is left in the bytes. Five spellings
that do this, each confirmed with `check`:

| The game shows | The rebuild shows | Write this | Closed |
|---|---|---|---|
| `this` EDI, count EBX, size ESI, `lea esi,[ebx+ebx*2]` / `shl esi,4` | `this` EBX, count EDI | Put the allocation in an **inline member `bool Buy(n)`** and write `if (!Buy(n)) return false; Fill(m_First, n, v); return true;`. A plain bool flag tested after the join (`ok = true; goto done; ... done: if (!ok) return false;`) gives the same bytes. | 0x00474790 (66 to 94/94), 0x00468D60 |
| `this` ESI, the looked-up object EDI | swapped | The AddRef / Release / store as **`template<class T> inline void Assign(T*& slot, T* v)`** called with the member (`Assign(m_Allocator, a)`). The same code inline as a member function (`SetAlloc(a)`) does not swap them. | 0x0052BFE0, 0x00553DF0 |
| the list node in EBX, the item (`node - 0x1C`) in EDI | swapped | Read every field through the item (`it->m_Subs`, `it->m_Kind`), and use the node only to step. | 0x004A7020 |
| the sub-object (`this+0x5C`) in ESI, `this` in EDI | swapped | Call the sub-object's methods as `m_Route.X()`. Do not use a `Route&` or `Route*` local: that gives 148/154. | 0x005137F0 |
| the list head in EDI, the next node in EBX | swapped | Write `while (m_Head) { next = m_Head->m_Next; Delete(m_Head); m_Head = next; }`. The `do`/`while` the starter wrote gives the swap. | 0x004968F0 |

The permuter has a move for the first row (`r_bool_helper`, `portal/tests/test_permute_moves.py`): it moves
the tail of a bool function into an inline helper (or a flag tested after the join) and the work done on
success after it. From the plain spelling of 0x00474790 (70/94) it matched in 33 tries. `agent.py packet`
prints the rule for PC bool functions that keep two or more values in these registers.

**The multiply decides on its own, too.** In the allocate-and-fill family, `n * size` with a size that
needs `lea [n+n*k]` (12, 20, 24, 48, 80, 96) adds a use of `n`. So the plain spelling swaps `this` and `n`
for those sizes and not for 4, 8, 16, 32 or 64 (11 sizes, 33 compiles). The `Buy` spelling gives the
game's registers for all 11 sizes. It also still matches the recorded 16-byte member 0x00479DA0 (93/93).
`sizeof`, a size local, `48 * n`, `(n * 3) << 4`, `int` or `unsigned` count, `this->`, early-return or
`&&` shapes: about 30 spellings, none of them moves the registers.

**How much it takes.** In the 48-byte family, one extra use of `this` in the bytes flips the order back,
and one extra use of the count does not. The `Buy` form is worth more than one use and less than two.

#### Sweep

The 252 open PC functions under 0x00650000 whose starter scores at least 50% were compiled again. Each
was checked for whether renaming the four registers lifts the instruction match by 0.1 or more, to at
least 0.85. 11 qualify. Closed: the five above (0x0052BFE0, 0x00553DF0, 0x004968F0, 0x004A7020,
0x005137F0), plus 0x00474790 and 0x00468D60 from the same family. Left alone:

* 0x004E1560: a collision class.
* 0x004AEDB0: StatePropEngine, a secondary-base method.
* 0x004930F0 (`Script::strpos`): the difference there is /G6 against /G7, not registers.

Still open:

* **0x004872E0, 149/156.** The game has a parameter in EBP with EBX unused. That is the sign of a
  `bool` that sat in BL and was removed later. A `bool ok` gets EBP, but it keeps BL as well (91/156).
  None of the 9 flag or inline-`Begin()` spellings tried gives EBP without BL.
* **0x004ABAD0, 108/144.** An array resize: `this`, n, count and the new block are rotated through all
  four registers. 8 spellings tried (Size/Capacity inlines, a Copy or Set helper, `if`/`else` order).

#### Not settled

* What exactly the late clean-up is. Jump threading of the flag and folding `&m` into `[this+off]` are
  both consistent with the results, but neither was shown.
* The exact weight of a loop use, or of a use in each arm of an `if`/`else`. Only "about 8" and "a little
  over 1" were measured.

### The order of stores, pushes and loads in a straight run (compiler study, 14 December 2026)

Extends "The order of two instructions that do not depend on each other". That section is right about
**computations**: swapping two independent statements leaves the bytes alone. **Stores are different**:
they keep the order the source writes them in. About 800 compiles: synthetic files, registry functions
compiled with one change, and scans of the game's own bytes for the registry's functions below 0x00650000.

#### 1. Stores keep the source's order; everything else rises above them

| What | Where it lands |
| :--- | :--- |
| stores whose values are ready (literals, a register already loaded) | **in source order**. Swapping two adjacent store statements in 120 registry functions changed the bytes 113 times |
| loads of arguments and members, `xor r,r`, `mov r, imm`, `lea` | above the stores, at the top of the run |
| the pushes for the call that ends the run | after those set-ups and **before** the stores: `push 3; push 2; push 1; mov [ecx],0; mov [ecx+4],1; call`. 1,218 of 1,552 call sites in the game have every push above every store |
| constructor init list | always runs in **member order**, whatever order you write it in. Body assignments run in the order written. Stores out of offset order mean body assignments |

`/G6` and `/G7` order things the same way: 37 synthetic cases identical; of 48 registry functions compiled
both ways, 25 differ in their instructions (the known tells), none only in order.

#### 2. What holds a store or a push back

| The bytes show | Why, and the spelling |
| :--- | :--- |
| a store above a push, then a load (`mov eax,[global]`, `mov ecx,[ebx]`), then the rest | the load may read what the store wrote, so it stays below it, and the pushes that need the load stay below too. 243 of the 334 game call sites with a store above a push have such a load. Make the load provably separate (next table) and it rises |
| `push 0x4e2; mov [ecx+0x18],6; push 0x2ee; add ecx,0x14; call` | a member call on a sub-object: the **last push waits for `ecx` to be set**, after the stores that still use `ecx` as the base. 31 of 36 such call sites in the game; the two misses read were struct arguments copied to the stack, not member stores |
| a group of stores of one register value pulled ahead, then that register reloaded | the register is needed again: all its stores go first, the rest stay in source order. 0x004E4FC0, 0x004C4BB0, 0x00547040: three of the seven "swap changes nothing" cases above (of the rest: one float-slot case, one compare blind to relocations, 0x00528CB0 not explained) |
| the constant (`mov eax,4`) loaded at the top of the run, far from its first use | plain statements: constants rise to the top of the straight run, across stores and even across a fully unrolled loop. See 0x005A7C00 below |

**Loads that may pass a store** (synthetic, `/G7`, 17 cases):

| The store | The later load | Passes? |
| :--- | :--- | :--- |
| `this->a = ...` | `this->b` | yes |
| `this->a = ...` | `this->ptr->x`, or through any pointer | no |
| `p->x = ...` (any pointer) | `this->b` | no |
| an `extern` global | `this->b` | no; a file-local `static` global: yes (see "A store to a global holds later reads back") |
| `char` or `int` or `float` store | any of the above | **type makes no difference**: no type-based aliasing. A `char` store blocks exactly as an `int` store does |

Found on 0x0062E510 (parked): written with `*(int*)(r_esi + 72) = ...` and `*(int*)r_ebx` the handle's load
stays below the store to +0x48; declared as members (`m_Field48 = ...; ... m_Field98`) it rises, as in the
game: 904 -> 910 of 1011.

#### 3. Integer stores in a float calculation

Integer stores fill the waits of the first float chain, in their own source order, wherever they are
written relative to the float statements. Measured for 0 to 8 stores, identical for `fadd`/`fmul`, `/G6`/`/G7`:

`fld` [1] `fop` [3] `fstp` [1] `fld` [1] `fop` [up to 2] `fstp`

In the game, 72 of 77 `fld`/`fop`/`fstp` chains with integer work inside fit "at most one after `fld`, at
most three after the operation". So to move an integer store (a NUL, a flag) relative to a float store,
change the number or order of **integer stores ahead of it**, or which float statement comes first; moving
it among the float statements does nothing.

#### 4. Which of two added members is loaded first

`int r = m_D4 + m_E0;` (shorts, the sum kept in a register): one is loaded into a scratch register, the other
is the accumulator. Operand order, `+=`, locals, casts, inline helpers: 15 spellings, no change. What decides:
the member **touched first earlier in the function** (a store or read that makes code) is loaded first;
with neither touched, the lower offset is. 0x005A7330 (parked) needs `m_E0` first, but nothing in its bytes
touches `m_E0` earlier: a folded-away test (`if (m_E0 > 40000) k = 1;`) also counts in a small test, which
is not a plausible spelling. Settled 15 December 2026: `T* self = this;` with every member reached through
`self->` re-ranks the members of a big function and closed 0x005A7330 (see "The research swarm (15 December 2026)").

#### Matched with this: 0x005A7C00 (HUD element constructor, 1797 bytes)

Game: `... mov [ebp+0x94],ebx; mov eax,4; push 0x30; four stores of eax; lea eax,[ebp+0x428]; push; push eax;
four stores of ebx; call`. The +0xEC (4s) and +0xAC (zeros) runs written as **one loop**,
`for (i < 4) { m_FieldEC[i] = 4; m_FieldAC[i] = 0; }`: the 4s go before `eax` is reused and the zeros
sink below the pushes. Two separate loops, plain statements, or the eight mixes of the two put the push
or `mov eax,4` elsewhere (1775/1797).

#### Unsettled
* Why the first push sometimes splits from the rest around a held-back load (`push 3; stores; load; push 2; push 1`).
* Which constants get a register: `a=0;b=1;c=0;d=1` puts 1 in a register and 0 not; `a=1;b=0;c=1;d=0` the reverse.
* 0x0062E510's `ebx`/`edi` swap (typed handle members did not change it). (0x005A7330's operand order is
  settled: `self = this`, see "The research swarm (15 December 2026)".)

### Which arms share an ending, how many exits, and where a jump lands (14 December 2026)

Extends "Two arms that end the same way are given one ending". About 450 test compiles (`/G7` and `/G6`
give the same here) and three scans of the matched PC functions.

#### Which arm is merged with which

Two arms share code only from the point where their last instructions are **byte for byte the same**,
registers and stack clean-up included. What decides the registers: every short-lived value (a reload,
an argument worked out into a register) takes the **next of `eax`, `ecx`, `edx` in turn**, counting through
the function in the order the code is laid out. An arm that ends `mov R,[esi+4]; push R; call f` therefore
only shares that reload with the arm whose count lands on the same register.

| Arms, each `other(k); keep(o->p);` | Registers of the reload, in layout order | What is shared |
| :--- | :--- | :--- |
| 2 or 3 | eax, ecx (, edx) | only `call keep` |
| 4 | eax, ecx, edx, eax | arm 1 jumps into the last arm at its `call other` |
| 5 | eax, ecx, edx, eax, ecx | arm 2 jumps into the last arm; arms 1 and 4 (both eax) stay apart |
| 3, one more value in arm 2 (`other(o->q)`) | eax, ecx+edx, eax | arm 1 jumps into the else |

The rule predicted the shared part in **78 of 78** random 3- and 4-arm chains and switches (arms using 0, 1
or 2 extra values, same bytes pushed). Arms that push a different number of bytes never share the call (the
`add esp` differs). Two arms whose **source** is the same are joined before any of this (`je` straight into
the other's body).

So when the game merges a different arm with the `else` than your build does (as parked `xb_00294D90`
says), the count of short-lived values between the two arms is off by one or two: add or drop one in an arm
(a member read into a local, an argument computed in place, `o->next->p` for `p`).

**Layout order:** `if` chains, `else if`, `else { if }` and early `return`s: the order of the source.
A switch tested by a chain: default first, then highest case down, whatever the source order (10 compiles).
A switch with a table: the cases in source order, default last (4 compiles).

#### The spellings of a chain

`if / else if / else`, `if / else { if / else }`, separate `if`s on the same value, and early `return`s
that each repeat the tail all give the same arms and the same merges. One difference: with the tail
written in each arm (early returns) the stack clean-up of the arm's calls and the tail's is one
`add esp, 0x14` at the end; written once after the join it is `add esp, 8` at the join, then `add esp, 0xC`.

#### How many copies of the exit

| The source | The bytes |
| :--- | :--- |
| `return 0; ... return 1; ... return 2;` | one full exit (pops, destructors, `fs:0`, `ret`) per **different** value: 8 returns gave 8 `ret`s |
| the same value returned twice | one exit, the earlier `jne` goes to the later copy |
| `int r; ... r = 1; ... return r;` | the same as one `return` per value |
| `if (c) return;` in a `void` function | a conditional jump to the one shared exit |
| a short tail after the last join (up to about 20 bytes: two calls, or one call and a value) | copied into each arm; 26 bytes or more: one copy and `jmp`s |
| `mov eax, K` | sits just before the **last** `pop`; `mov eax, reg` just before `pop reg` |

Matched PC functions with two or more `return`s and no loop or switch: the number of exits (`ret` plus
jumps out) equals the number of different returned expressions in **1,026 of 1,234**. The rest are mostly
`return true/false` folded into `setcc`, the same value after different stack clean-ups, and final calls
turned into jumps.

#### A jump before or after a reload

When a branch skips a loop and both paths meet at a test (`if (images)` after the loop), the path out of
the loop reloads the value it spilled (`mov esi,[esp+..]`). The skipping branch enters **after** that
reload when the value is already in the same register at the branch, and **at** it when it is not.

| `images` at the branch is | The skipping `jle` goes to |
| :--- | :--- |
| a call's result kept in a local, a member or global read into a local, an `inline` helper's result | `test esi,esi` (after) |
| a parameter used before the branch | `test esi,esi` (after) |
| a parameter not used before it, a copy of one, a local whose address was taken | `mov eax,[esp+..]` (at) |

So the game entering after the reload means the source had the value in a register before the branch:
read it into a local, or use it, above the test. In the matched functions the "at" shape is common (85
places; both samples read were parameters); the "after" shape is rare.

#### `f(c ? a : b)` or one call per arm

| The source | The bytes |
| :--- | :--- |
| `f(c ? p[1] : str)`, also `T s = c ? ..; f(s);` | the value in `eax` in each arm (`mov eax, offset str`), one `push eax` |
| `f(c ? 2 : 1)` | no branch: `neg / sbb / add` |
| `if (c) f(p[1]); else f(str);` | each arm pushes (`push offset str`), `jmp` into the other's `call` |
| `if (c) obj->f(2); else obj->f(1);` | `mov ecx, obj` above the branch, `push 2 / jmp / push 1 / call` |

`push ..; jmp L` with `L: call` in matched PC functions: 14 of 17 have two calls in the source. This closed
0x00439D10 (92 to 102 of 102) and 0x005B0E10, and 0x00484D60 (a switch whose cases 2 and 4 share their last call) matched at the first build.

The permuter has a move for it (`r_call_arms`, `tool.diff`): it splits `f(x, c ? a : b);` into two calls
and joins two calls that differ in one argument. From the `?:` version of 0x00439D10 it matches in 3 tries;
without it, nothing in 60.

#### Not settled

* Partial merges were only ever seen into the arm laid out **last**, except once (3 arms, the first with
  the longest code): there the last arm jumped back into the first, which kept the tail.
* The exact size limit for copying a tail into the arms (20 bytes copied, 26 not; 5 shapes).
* The round-robin was checked on synthetic chains only, not counted in the matched functions.

### Open puzzles 1, 2 and 4: what the compiler does (round cs2, December 2026)

All numbers below are real compiles (cl 13.10.3052, game flags) and `agent.py check` runs.

#### Puzzle 2: `mov ecx,[ecx+14h]; mov eax,[esp+8]; add ecx,eax` (om::MetaAttrib readers and writers)

| The game has | The source is |
| :--- | :--- |
| `mov ecx,[ecx+14h]; mov eax,[esp+8]; add ecx,eax; push ecx; mov ecx,[esp+8]; push ecx; call` | The offset read through an **inline getter**, the address made by pointer arithmetic: `return Read(stream, (T*)((char*)object + GetOffset()));` with `int GetOffset() const { return m_Offset; }`. A named local (`int offset = m_Offset;`) gives the same bytes. |
| `mov ecx,[ecx+14h]; mov eax,[esp+8]; mov ecx,[ecx+eax]` / `mov cl,[ecx+eax]` | The same, the value passed (`*(const T*)((const char*)object + GetOffset())`). The bool one needs /G7 (/G6 gives `movzx`). |
| `mov eax,[ecx+14h]; add eax,[esp+8]` | `m_Offset` read directly in the expression. |

Held 12 of 12 (the ten 26-byte readers/writers, 0x4A7C40, 0x4A7D40) with the getter; 0 of 12 with `m_Offset`
direct (6/26 and 20/27 bytes). `int base = m_Offset; f(a, base + b)` with **int** arithmetic does not give it:
the add has to be `char* + int`. The registry's copies use `volatile`; clearer texts are in `revisions/`.
Exception in the same class: 0x4A8330 (MetaAttrib<ArrayFixed<float,32>>::vfunc_01, open, now matched) reads
`m_Offset` directly and hands the array to an inlined reader; cl 7.1 will not expand an inline function with a
loop and an early `return false` on its own (9 spellings stayed calls), so that reader is `__forceinline`.
Unsettled: one template text that gives both shapes (6 spellings tried).

#### Puzzle 1: two vtables stored to one slot

| Where the slot is | cl drops the first store when | cl keeps it when |
| :--- | :--- | :--- |
| `[reg]` (offset 0) | only stores lie between (member or global): 5 of 5 probes | a **read** from memory lies between (a global, `*arg`, a `++global`): 7 of 7 probes |
| `[reg+N]` (a second base) | never seen | in every compile (5 probe classes, the 10 game functions below), also with nothing at all between (0x609830's `[ecx+20h]` pair) |

So a kept slot-0 store means the base's inline constructor/destructor reads memory there
(core::Object reads the current-object global; DynAttr reads `*id`; ~CharacterFightTreeTemplate's `--count`).
Write the base's real inline body; no `volatile`. A scan of all known PC functions below 0x650000 found 61
pairs; every one has a read or a nonzero offset, so none needs a trick. Closed with it: 0x43C520, 0x49BDC0,
0x629430, 0x60B2C0, 0x5369F0, 0x52FB80, 0x512060, 0x52FA40, 0x5308F0 (and 0x609830 rewritten).
Two side rules: an `extern "C"` callee is taken as not throwing, so the state store after the last
member vanishes (use C++ linkage); a word and a member object stored after the vtables in the game are one
member struct with its own inline constructor (0x60B2C0).

#### Puzzle 4: `push eax; call [edx+N]; ret 4` where a jump would do

Both are engine functions (xb 0x260660 and its twin); no PC function outside the engine has the pattern.
About 40 spellings under /O2 (return types, parameter types, throw(), inline wrappers, locals, /G6, no /EHsc) all tail-jump (`mov [esp+4],eax; jmp [edx+N]`) unless they add code (float result:
`fstp st(0)`; bool to int: `movzx`; destructible by-value parameter: a frame). Only `/O1` or `/Os` call and
return, but they push from memory (`push dword ptr [ecx+10h]`). Solved 15 December 2026: the plain one-liner
under `/Oy-` (or `#pragma optimize("y", off)`) gives both functions byte for byte (see "The research swarm
(15 December 2026)").

#### Two vtable stores in one slot, applied to 12 open constructors (round cs2, vt2, December 2026)

The rule from puzzle 1 (cl drops the first vtable store at offset 0 only when nothing but stores lies
between; it keeps it when a memory read lies between or the slot is at a nonzero offset) was applied to 12
open PC functions. All numbers are real compiles (cl 13.10.3052) and `agent.py check` runs.

| Function | Slot(s) stored twice | Rule held | Result |
| :--- | :--- | :--- | :--- |
| 0x5D02C0 InvSelectionHUD | +0x64 | kept by itself | MATCH, first compile |
| 0x5C4330 HUDImageDisplay | +0x64 | kept by itself | MATCH |
| 0x5D0160 VehicleSelectionHUD | +0x64, +0x68 | kept by itself | MATCH (see 1 below) |
| 0x4858C0 SaveGameObject | +0x30 (base with inline ctor: vtable, -1, 0) | kept | MATCH (see 2) |
| 0x535580 AITask_WatchDangerSource | +0x54, +0x58 | kept | MATCH (see 1) |
| 0x4F8640 AIActionTreeCreatingTask | +0x4C, +0x50, +0x54 | kept | MATCH |
| 0x59CA60 BlackjackHUD | +0x28 | kept | MATCH, first compile |
| 0x4AE3C0 StatePropEngine | +0x04..+0x14 kept; +0x00 dropped | both halves of the rule | MATCH, first compile |
| 0x5D4B00 TargetHUD | +0x64 | kept | MATCH (/G7; see 3) |
| 0x5A0160 FightBettingHUD | +0x28 | kept | near miss, 1178/1186 (see 4) |
| 0x5F4D70 (spawns a cop/SWAT) | none: string fields of a local | n/a | MATCH |
| 0x508FC0 (AIBehavior, 2156 bytes) | +0x20 | n/a | not attempted (size) |

The rule held in 10 of 10 functions with a pair; it never needed a trick. The work was elsewhere:

1. **A constant store that cl moves.** Plain int members set to -1 among zeroed ones: cl schedules the
   `or eax,-1` stores to the front (0x5D0160: 5 of 5 flat spellings) or to the very end (0x535580: 3 of 3).
   When the zeroed words before them are a member object with its own inline constructor, the -1 stores
   stay after that object, as in the game (0x5D0160: 4 of 4 struct spellings; 0x535580: 3 of 3).
   Rule of thumb: a run of zero stores that the -1 stores do not cross is one member struct.
2. **A file-local static counter.** `++count` and `if (count == 0)` around calls: with `extern int` (also
   extern "C", unsigned, or a plain non-static definition), 31 spellings kept the read and the `add [g],1` where written; `static int` (address never taken, so cl
   knows no call can change it) gave the game's order at once (found by the permuter in 2 tries). A heap
   chosen by `cond ? 1 : 7` gives `neg/sbb`; if/else with a ScopedHeap in each branch gives the branches.
3. **An array of objects with an inline constructor** is built with an unrolled pointer walk
   (`add eax,8`); the game's `mov [esi+0xC8],edi ...` comes from zeroing the field in a body loop.
4. **Unsettled:** `fsqrt; fld 1.0; fdiv st,st(1); fstp k; fstp st(0)` (a length kept live then dropped).
   16 spellings (1.0f/sqrtf, double, named locals, /= , inline InvSqrt/Recip/Div/Length, extern const 1.0f,
   a Normalize member, forced inline) all give `fdivr [1.0]`. No matched PC function below 0x650000 has
   the pattern. Everything else in 0x5A0160 matches (pow(x,2.0f) float overload: x+y+z order).

Other small facts met on the way: a struct with `bool` then a one-byte member packs at +1 (pad by hand);
`x == 3` forcing the top level is its own `if (...) level = 2;` (an `||` in the test gives three stores).

### Rules found by the matching swarm (14 December 2026)

Each closed at least one PC function (`agent.py check` printed MATCH); the address is the one that showed it.

| The bytes show | The source has |
| :--- | :--- |
| `fld 1.0; fdiv st,st(1); fstp; fstp st(0)`, then three `fmul` | three divisions by one value (`x/len, y/len, z/len`); writing `1.0f/len` by hand gives `fdivr` (0x005A0160) |
| a run of zero, -1 or call-result stores that a hoisted constant does not cross | one member struct with its own inline constructor (0x00573870, 0x0051EBB0) |
| a struct loop whose walking pointer points at the second field the body stores | the plain loop; an inline setter (`Vector::Set`) moves the pointer to the first field (0x0047AE10) |
| one copy of a return laid out first, later identical returns jumping back to it | `if (!o) { return 0; } else { ... }` with the explicit `else` (0x00580470) |
| one set of stores from `al` after an if/else | both arms store to the same targets (0x00461DC0) |
| `memset` with -1 copying the fill into its own register (`mov ecx,eax`) | `memset(p, -1, n)` (0x0051EBB0) |
| one field's store sinking below a call's pushes | a struct passed by value to an inline helper (0x0051B880) |
| a global read rising above member stores | a file-local `static` global (the checker ties it) |
| a temporary in dead argument slots, no frame slot | `f(Name(text), ..)` written as a temporary; a named local takes a frame slot (0x005B81B0) |
| `mov reg,[import]; call reg` hoisted | the C-library import declared `extern "C" __declspec(dllimport)` (atoi, strncpy; 0x00445E20 family). A function-pointer `DAT_` is not hoisted |
| a float constant loaded from data after the other operand | a literal (`10.0f`), not an `extern DAT_` (0x004B8B70) |
| `mov edx,[esp+8]; push edx; mov edx,[esp+8]; push edx` (one register reloaded per argument) | a member argument read through an inline getter (0x006459A0, 0x005DCD30) |
| after a call, `mov ecx,esi` before `push eax` | a `bool` or `unsigned char` argument, e.g. a colour channel from `(unsigned char)f` (0x005C6B50, 0x005DBCF0) |
| loads staying below a bitfield store | an inline `Size()` on the member array; the same reads written flat rise above it (0x005A5540) |
| the count reloaded after each array store | arrays and their count in one global struct; separate extern arrays give no reload (0x0063F810) |
| an exception frame with no state store | a member's inline constructor holding a call that folds away (0x005DEFD0) |
| one exit per returned value | an inline helper with early returns; a `result` local merges them (0x005FEE80) |

Names: the checker does not tie nested-class names (`A::B::B`) from `names.json`; name such a class
`Class_<constructor address>`. A class whose destructor sits elsewhere can be named
`Class_<ctor>_and_<dtor>` to tie its exception frame (0x005A0160, 0x00573870).

## Compiler study round 3 (14 December 2026, evening)

Six studies of the walls the matching swarm kept hitting; each rests on its own test compiles and counts over
the matched PC functions below 0x00650000.

#### A caller that knows what its callee leaves alone (compiler study cs3, 14 December 2026)

Signs: `this` or a value kept in `ecx`/`edx` across a call (`mov edx,ecx ... call X ... mov eax,[edx+4]`),
no `push esi; mov esi,ecx` where a call should force one, `mov eax,ecx` straight after a call.
It looks like link-time code generation. It is not: **cl 13.10 does it inside one file, with the ordinary flags.**

#### The rule (synthetic compiles, `/O2 ... /G7`, callee `__declspec(noinline)`)

| The callee is | Caller keeps `this` in a scratch register across the call |
|---|---|
| defined in the same file, above **or below** the caller, and makes no call | yes, 18 of 18 (3 bodies x 2 places x 3 callers), and for a plain `__cdecl` function too |
| the same, calling only such functions (one level checked) | yes, 4 of 4 |
| only declared (body in another file) | no, 0 of 15 |
| defined here but calls anything else: an `extern` function, a virtual, a function pointer, an import (`atoi`) | no, 0 of 16 |
| defined here but `inline`, in the class body, or a template member (COMDAT copies) | no, 0 of 3 |
| converts float to int: `/G7` inlines the conversion (no call) | yes (`this` in `edx`, as 0x005A2B50) |
| the same under `/G6` (`call __ftol`) | no |

Which scratch register: whichever the callee's body does not write. A callee that writes `eax` and `ecx`
leaves `edx`, hence `mov edx,ecx` at the top of the caller.

**Spelling:** put the callee's real body in the file (copy it from its registry entry), as an ordinary
out-of-line member, not inside the class. When the callee is open, a stand-in body that writes the same
registers and calls nothing works the same way; an empty body is thrown away along with the call, so give
it a store. Inline assembly is refused by the policy, so the footprint has to come from C++.

#### /GL with /LTCG (link.exe 7.10 from `portal/tools/msvc71` under Wine)

Caller and callee in two files, both `/GL`, linked `/LTCG`: the caller now relies on the callee's registers
across files, and the callee's convention changes: a non-virtual member whose address is not taken gets
`this` in **eax** (even when an exported function also calls it), and a template member got `this` in
**esi**. Without `/GL` the same two files give `push esi; mov esi,ecx` and `this` in `ecx`.

#### The game: no sign of /LTCG

Scan of every function below 0x650000 (open and matched) for `ecx`/`edx` set before a direct call and read
after it, padding, `push ecx` stack slots and `__int64` returns filtered:

| | open | matched |
|---|---|---|
| reads the register after a callee that makes no call, callee within 0x8000 bytes (same file) | 4 | 20 |
| reads it after a callee that calls something | 0 (the 22 candidates were all `push ecx` slots) | 0 |
| reads it after the C library's stack probe (0x00702810, does it by design) | 3 | 0 |

Every one fits the one-file rule; 20 of the 21 matched ones already carry the callee's body (none uses
`/GL`). Strong open ones: 0x004C2450, 0x004C22B0 (callee 0x004C2250), 0x0055BF10 (0x0055B640),
0x0064B220 (0x006495D0). A member taking `this` in `eax`, the /LTCG mark, was not found; the functions
that read a register at entry are `static` helpers next to their callers (the 95 counted here still held `npad`
filler, `mov bl,al` and `or ax,0FFFFh`; without them there are 34: see "The research swarm (15 December 2026)").
**Treat the game as built without /GL**; `static` (registers as arguments) and "callee body in the file"
explain what was seen.

#### Registers as arguments: which argument gets one

0x00493610 (`static`, args in `ecx` and `eax`) was 122/293 with a local `cur` walking the string: the
string went on the stack. Walking **the parameter itself** and keeping a copy (`const char* start = s;`)
put it in `ecx`, as the game has (248/293); `--count;` before the `strcspn` call and
`unsigned prefix = s - start; strncpy(buf, start, prefix);` closed it. The callers still match.

#### Matched with this
0x005A2B50 (callee 0x005A27E0's body in the file; `this` in `edx`), 0x00493610.

#### Not settled
Whether a stand-in's footprint must equal the real callee's exactly, or only cover the registers the caller
uses. The `/GL` check (ltcg_verify) cannot tie a file-local `static` global: 0x005A2B50 gives 95/95 under
`/GL` but reports `__fltused` at the global's place.

#### Frames the rebuild could not give, and helpers the checker could not tie (round cs3, eh3, 14 December 2026)

All "pc:", cl 13.10.3052, `/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4` and the same tests again with `/G6` (same result
every time). About 60 test compiles. 12 open functions closed (list at the end).

#### 1. A frame whose only state store is `S=-1`

`push -1 .. call Ctor` and later `mov dword ptr [esp+N], -1; call Dtor`, with **no** `S=0` after the constructor,
and nothing between the two that can throw (0x00462E70, 0x004635D0, 0x00463340).

| The source | Frame |
| :--- | :--- |
| `A a(1); if (x) G = 1;` / `if (x) G = 1; return;` (return as the last statement) / one `return r;` | none |
| `A a(1); if (x) return; G = 1;` (an exit out of the object's scope before its end) | yes, `S=-1` only |
| the same with `return 1; .. return 0;`, `goto` out of the block, `break`, `continue`, a return in an `else` | yes |
| `A a(1); if (0) g();`, or `if (p) g();` with `p` known to be 0 | yes, `S=-1` only |
| `if (x) return; A a(1); ..` (the exit before the object) | none |
| the class's destructor inline and empty | none, whatever the exits |

So: **an early `return` (or `goto`/`break`/`continue`) while a local with a destructor is alive gives it a state even
when nothing can throw; `S=0` is then removed as a dead store and only `S=-1` before the destructor stays.** A call
that the optimizer removes later (`if (0) g();`) does the same. 10 of 10 exit spellings, 3 of 3 dead calls, 5 of 5
controls without. In the game (walk of 2,604 frames below 0x00650000): 4 functions store only `-1`, all four have
an early exit in their source (0x005DC050 matched with two `return`s; the three open ones above, now matched).

#### 2. One state more for the last member of an inline base constructor (0x0050CEB0)

The last member built in an inline constructor gets a state only if something that can throw follows it in that
constructor. A call that folds away counts: `Base(..) : m_Alloc(a) { Init(); Clear(); }` with
`Clear() { if (m_Field00) { m_Alloc.Free(m_Field00); Init(); } }` (m_Field00 is 0 after Init) gives the game's
4 states; without `Clear()` 3. The same as 0x005DEFD0 in "Rules found by the matching swarm".

#### 3. cl 7.1 never expands a function that owns an object with a destructor

| The `inline` / `__forceinline` function has | Expanded? |
| :--- | :--- |
| a local, temporary (`G = A(x).m`) or `static` of a class with a user-declared destructor, even an empty inline one, even one that needs no state | **no**, called |
| `new A(x)`; returning a local by value | no |
| a local of a class whose member has a destructor | no |
| only parameters by value, pointers, or objects without a destructor | yes |

18 of 18 spellings in the first three rows were called, 5 of 5 in the last expanded, both flags.

Constructors are the exception: a base's or member's inline constructor is expanded with its states (0x0050CEB0;
bigger ones need `__forceinline`, see `om::EntityType<T>`). So a scope object you see built in the middle of a
function was written there, not in a helper.

#### 4. Compiler helpers the checker did not tie

| Symbol | Why it failed | Fix |
| :--- | :--- | :--- |
| `_$E2`, the atexit thunk of a function-local static (0x005FD1F0 and 3 twins) | The checker ties it already (`same_checked_code_there`: same bytes, the static by agreement), but the game's thunk at 0x0072DE10 has the **destructor expanded in it** (26 bytes), the rebuild had `mov ecx, s; jmp ~Buffer` (10 bytes) because `~Buffer()` was only declared | Write the destructor inline: `~Buffer() { m_Cur = m_Begin; if (m_Begin) sub_006DC430(9, m_Begin); }`. Of 45 atexit thunks pushed by open functions, these 4 are the only expanded ones. |
| `??_L` (eh vector constructor iterator) | No registry entry at 0x0070284D (`registry_vouches`) and no names.json record. `??_M` is tied only because names.json gives 0x0070290D its decorated name | One names.json record, `pc:0x0070284D`, decorated `??_L@YGXPAXIHP6EX0@Z1@Z` (`tool.diff`). No code change: the checker already ties exact decorated names, and nothing else gets looser (`??_U`/`??_V` stay untied). 33 calls in 28 game functions, always five pushes and no clean-up. |
| the element's destructor (0x00645100) | class named for the constructor only | `Class_<ctor>_and_<dtor>` |

**Unsettled.** 48 frames the walk read with no state store at all were not looked at one by one (some are walk
failures: 0x004350F0). Why a dead call counts but `if (x) G = 1;` does not: the state is given before the
optimizer runs, so any call written inside the object's life counts.

#### A bool kept in BL, and how long a zero lives (compiler study cs3, 14 December 2026)

About 230 compiles: synthetic functions plus the 10 near misses named below. Flags: the game's rows; `/G6` and
`/G7` gave the same bytes in every case tried. Extends "The register that holds 0" and "Which value gets ESI,
EDI, EBX or EBP".

#### Which exits return `mov al,bl` and which return a constant

The `bool result` local stays in BL only for the paths where its value comes from more than one place.
On the paths where the compiler can see the value, it copies the return into that arm and writes the constant:
`xor al,al` or `mov al,1`, together with its own `pop`s.

| The game shows | Write this | Closed |
| :--- | :--- | :--- |
| `mov bl,1` at the top, `xor al,al; pop ebx; ret` in one arm, a shared `mov al,bl` | `bool result = true;` then **every arm assigns `result`** (`result = m_x;`, `result = t->f();`, `result = false;`), with no early `return` and one `return result;` | 0x0056C900 (96 to 106/106) |
| `xor bl,bl` at the top, a `mov al,1` exit, a `sete al` exit and a `mov al,bl` exit | `bool result = false; if (t) { if (a \|\| b) result = true; else result = (k == 10); } return result;` | 0x00534A50 (92 to 113/113) |
| `xor al,al` exits **before** `push ebx`, then `push ebx; mov bl,1`, and every later exit `mov al,bl` | `bool result = a && (b \|\| c) && !d; if (result) { ... } return result;` | 0x00534FD0 (16 to 118/118) |

What breaks it, from the same compiles:
* An early `return false;` / `return x;` in one arm: `result` folds to a constant and BL goes away (0x0056C900: 6/106).
* Only one arm assigns (`result = false;` under `bool result = true;`): `xor bl,bl` falls into the shared `mov al,bl` (96/106).
* `bool result = false; if (a && b && c) { result = true; ... }`: the false paths share BL as well (16/118). Testing the
  local itself (`if (result)`) is what gives the separate `xor al,al` exits.

Corpus: of the 56 matched PC functions below 0x00650000 with a `mov al,bl` exit next to a constant exit, 49 return a
`bool` local by name (46 start it at `true`/`false`, 3 at an expression). The other 7 have no bool local.

Side rule from 0x00534A50: a short-lived value takes the next of `eax, ecx, edx` in layout order. `push [p->m_x]` written
directly used EAX, so the later bitfield test got CL. An **inline getter** for that argument (`p->GetB8()`) moves the
count back, and the test becomes `mov al,[eax+3]; and al,0Fh; cmp al,0Ah; sete al`. Seven spellings of the bitfield test
itself (masks, casts, locals, inline `IsKind`) all gave CL.

#### A zero that does not join the zero register: a fully unrolled loop

The swarm problem: the game clears a run of fields through a fresh `xor ecx,ecx` / `xor eax,eax`, and the later
`m_p = 0` stores use EBX or immediates. A rebuild puts every zero in one callee-saved register.

| The source | The zero of the run |
| :--- | :--- |
| separate stores, `a = b = c = 0`, a `float z` local, an inline `Set(v)`, a `Pair` temporary | joins the function's zero register (or the store count decides, as before) |
| `for (int i = 0; i < N; i++) m_v[i] = 0;` with **N 11 or more** | its own short-lived `xor` (EAX/ECX by the round-robin). It is unrolled after the zero register is chosen, so its stores do not count |
| the same loop with N 10 or less | the same as separate stores (4 contexts × 6 counts: 24 of 24) |
| `memset(&m, 0, 44)` | `rep stosd` |

Closed: 0x005E2DB0 (an inline `Clear()` with an 11-float loop, 42 to 187/187). Also 0x005B09A0 (a 4-int loop, 173 to 234/234),
even though N is 4 there. So below 11 the context also decides. In that function the loop and separate stores give
different bytes; in the synthetic functions they never did.

#### Not settled

* **EBX empty, next value in EBP** (0x004872E0, 0x005694C0). Matched functions with EBP in use and EBX not
  used (57): the skipped EBX goes with a byte value that ended up somewhere else. That can be a `bool` parameter
  read from its stack slot (0x0055DE10), a bool whose address is taken (0x004D0010), a bool in a stack slot
  (0x004E7500), or a loop flag in AL (0x005F7CF0). Loops cover 21 of the 57. For 0x005694C0, `bool result = true;
  ... case 0: case 3: return false;` gives every byte but the register (EBX, not EBP). 0x004872E0 gets EBP from a
  `do { } while (!loaded)` retry loop (54/58), but that adds a loop-alignment `nop`.
  About 40 other spellings did not get EBP: flags, inline helpers, bool parameters, bitfields, copy forms.
* 0x00519AD0: the bool needs its own EBX while `this` is still alive, but the `xor bl,bl` sits before the second
  call. 14 spellings gave one or the other (47/48 with `bool result = false;` at the top), never both.
* 0x004841B0 (`xor edx,edx` for two stores in a leaf) and 0x00488200: no spelling found (14 tried). A 2-iteration
  loop stays immediates.

#### Float to int: inline `fistp` or a call to `_ftol2` (compiler study round 3, 14 December 2026)

The inline form is `/G7` and nothing else. No flag, intrinsic, helper or macro is behind it. Under `/G7`, cl 13.10 still
calls `_ftol2` in two cases, and both can be told from the bytes.

#### What the flags do (`int f(float)`, `(short)`, `(unsigned char)`, `(__int64)`, `(unsigned)`, `(int)double`, member stores)

| Flags | `(int)x`, `(long)x`, `(unsigned)x` | `(short)`, `(unsigned char)`, `(__int64)` |
| :--- | :--- | :--- |
| `/G6` | `call _ftol2` | `call _ftol2` |
| `/G7` | `fnstcw; movzx eax,..; or ah,0Ch; fldcw; fistp; fldcw` | `call _ftol2` |
| `/QIfist` (either `/G`) | `fistp qword ptr [esp]`, no control-word change | the same |
| `/arch:SSE`, `/arch:SSE2` | `cvttss2si` (`(unsigned)` and `(__int64)` still as above) | `(short)` `cvttss2si`, `(unsigned char)` call |

`/fp:` does not exist in 13.10. `(int)` of a **double** under `/G7` is the same inline dance with `fistp qword ptr`.

Game image below 0x00650000 (engine classes left out): no `fistp` without the dance (the one hit is jump-table
data at 0x0048DC3C), and no `cvttss2si` or `cvttsd2si` at all. So the game used neither `/QIfist` nor `/arch:SSE`.

#### The rule: when `/G7` still calls `_ftol2`

1. **The target type is narrower than int, or is `__int64`.** A call is followed by `mov word ptr [..], ax`,
   `movsx`/`movzx` of `ax`/`al`, or `push eax` to an `unsigned char` parameter.
2. **The compiler must keep the converted value for a second use that the source doesn't give a name.** This covers
   the same cast written twice, a stored member read back, or the value of an assignment:

| Source (`/G7`) | Bytes |
| :--- | :--- |
| `p->n += (int)x; q->m -= (int)x;` | `call _ftol2; add [..],eax; sub [..],eax` |
| `p->n = (int)x; return p->n;` / `.. p->m = p->n;` / `total += p->h[4];` | call |
| `return p->n = (int)x;`, `int v = p->n = (int)x;`, `p->n = p->m = (int)x;` | call |
| `(int)x * (int)x` | `call _ftol2; imul eax,eax` |
| `int d = (int)x; p->n += d; q->m -= d;`, `p->n = v = (int)x; p->m = v;` | inline, `fistp [esp]`, `mov ecx,[esp]` |
| `p->n = (int)x;` alone, `p->n += (int)x;`, `x += (int)(a*b)` (any local), a global stored then read | inline |

When the game shows the dance but a natural spelling gives a call, put the value in a named local.

3. **Where the inline result goes.** `int` member `= (int)expr` gives `fistp dword ptr [esi+34h]` straight into
   the member. An **`unsigned int`** member `= (unsigned)expr` gives `fistp [esp]; mov ecx,[esp]; mov [esi+34h],ecx`,
   and so does the value kept for a return (`int a = (int)..; m = a; return a;`).

Rests on about 180 test compiles: 23 predicted calls, 23 calls; 52 predicted inline, 52 inline; 9 member-store
spellings; 90 for the flag and type tables.

#### In the game (0x00401000-0x0064FFFF, outside engine classes, 183 functions with a conversion)

| Form | Matched | Open |
| :--- | :--- | :--- |
| inline dance only | 65, all `/G7` | 58 |
| inline dance and `_ftol2` calls | 2, `/G7` | 7 |
| `_ftol2` only | 11 `/G6`, 6 `/G7` | 34 |

Every matched function with the dance is `/G7` (67 of 67). All 13 `_ftol2` call sites in matched `/G7` functions are
narrow casts (`(short)`, `(unsigned short)`, `(unsigned char)`): 8 of 8 functions. The checker already tries `/G7`
for every PC function, so the flag was never the problem for the 65 open ones. Their sources were.

Closed with this: 0x00509F40 (an `unsigned` member), 0x0052F8A0 (a guarded static: `float`-returning reader,
`* 1000.0f`), 0x00532EE0 (`!flag ? 0 : (int)(a * 0.7f)`).

#### Not settled

- 0x005DB6D0 and 0x005DB840 (`BehaviourAnimTranslate/Scale`) call `_ftol2` for `x += (int)(size * m_30)` into a
  local whose address is taken. Every rebuild (casts, inline helpers, `switch`, `?:`, a double) inlines it.
- 0x005C3050: the two conversions are explained (a local for the rate, an `unsigned` average). The register choice
  in the five-element shift is not (36 of 155 bytes).
- 0x005B3610: the cast written twice gives the game's three calls. It reaches 393 of 397 bytes; two locals are in
  each other's stack slots.

#### Address operands, member arrays and increments (compiler study cs3, addr, 14 December 2026)

All from real compiles (`/O2 /Ot /Oy /G7` and `/G6`, plus `/O1`, `/G5` where said) and a scan of the matched
PC functions below 0x00650000. Probe scripts: `/home/claude/cs3_addr/probe/`, scans: `/home/claude/cs3_addr/tools/`.

#### 1. A member whose own method is called later keeps `lea ecx, [esi+N]`

| The bytes show | The source has |
| :--- | :--- |
| in a constructor, `lea ecx,[esi+4]`, the member's inline constructor stored through `ecx` (`mov [ecx],eax; mov [ecx+4],-1; mov word [ecx+8],ax ..`), and later a `call` with no `mov ecx,..` before it | the constructor ends by calling a **method of that member**: `m_Nodes.sub_0044D270(a2);`. `ecx` is that member's `this` from the inline constructor to the call. Calling a method of the outer class (or a free function) gives the stores as `[esi+N]` |

* 2 of 2 synthetic compiles. Closed 0x0044D360 (Path constructor, 61/121 -> 121/121): the near miss called
  `sub_0044D270` as a Path method, but the matched 0x0044D270 is a method of the 16-byte node array
  (`{data, heap, short count, short cap}`).
* Corpus: only 3 other matched functions store twice or more through a `lea ecx,[reg+N]`, none of them
  reaching a call (vector inline constructors); this form is rare.

#### 2. A one-byte member with its own inline constructor is stored before the frame's state store

In the same constructor the game stores `mov [esi+14h],al` **before** the state store `mov [esp+10h],eax`
(state 0 after the node array is built). A plain `unsigned char m_Field14;` set in the body or the initializer
list (6 spellings, `bool` too) always comes after the state store (114/121). `struct Flag { unsigned char v;
Flag() : v(0) {} } m_Field14;` puts it first: 121/121. Making the next byte part of it (`{a, b}`) goes back to
114; all four flag bytes in one struct gives 106. Same idea as "a member struct with its own inline
constructor" above, now seen across an exception state store.

#### 3. `[offset + pointer]` or `[pointer + offset]` (settled 15 December 2026)

An array of structs whose pointer is reloaded each time (`p->items[i].f`, elements not 1/2/4/8 bytes) gives
`index*size` in a register and the pointer reloaded; the two go into one address with no scale.

| What | Order |
| :--- | :--- |
| one use (`return e[i].a;`) | offset first `[edx+eax+60h]` (4 of 4 compiles) |
| offset kept in a register, field at +0 | offset first `[esi+eax]` (every compile) |
| offset kept in a register, field at +N | pointer first `[eax+esi+60h]` in most small functions |

* The source's own grouping does **not** matter: `a[i]`, `i[a]`, `a + i`, `i + a`, `(char*)a + i*sizeof`,
  `i*size + (char*)a`, `(off + 0x60) + p`, a reference-returning accessor: identical bytes (14 spellings).
  Flags do not matter either (`/G5`, `/G6`, `/G7`, `/O1` give the same order).
* It is a whole-function property: all accesses flip together. Flipped to offset-first by changes far
  from the access: a second `else if` arm (0x00483980's source, 3 vs 1 arms), `int s = m_Other; ...;
  g(s);` (a member read into a local used after the call), `bool c = e[i].a == 4; if (c)`,
  `int s = e[i].a; if (s == 4)`. Not flipped by: a parameter or global read into a local, more statements
  (1 to 13 uses), a local for the element pointer.
* Corpus (matched, below 0x00650000): offset-register base with a loaded pointer as index 125 operands in 98
  functions; the other order 52 in 40. Some functions (0x004837A0, 0x00483E70) mix them as in the table.
* Tried on the near misses 0x0044CE50 (107/111) and 0x004427E0 (101/113): 15 + 6 spellings, including the
  flip spellings above, and 250 permuter tries on 0x0044CE50: no change then. Settled since: the order is a
  periodic function of how many compiler temporaries the function makes before the access, and it can be
  steered with `T* self = this;` (every member through `self->`), a local for the tested field or a non-const
  local for the constant. 0x0044CE50 and 0x00472680 matched with `self` (see "The research swarm (15 December 2026)").

#### 4. `mov eax,[m]; inc eax; mov [m],eax` instead of `inc dword ptr [m]` (`/G6`)

| The source has | `/G6` gives |
| :--- | :--- |
| `m = m + 1;` / `m++` / `+= 1`, value unused (13 spellings: types, accessors, static, `t = m + 1; m = t;`) | `inc dword ptr [m]` |
| the new value used (`return ++m;`, the starter's `t = m + 1; m = m + 1; return t;`) | load / `inc eax` / store (0x006485C0, 0x006492D0) |
| `volatile int m` | load / inc / store, but every compare is then `cmp [m],..` |
| `int n = m;` earlier, `n` **live across a call**, then `m = m + 1;` | load / inc / store with the value dead (0x00644BF0; 2 of 2 synthetic); without the call: `inc [m]` |

* Corpus: 256 read-modify-write increments of a dword; 7 load/inc/store, 6 with the value unused.
* `/G7` gives `mov eax,1; add [m],eax` where `/G6` gives `inc [m]` in these tests.
* Not settled: the fight-registry adders 0x006487C0, 0x00648C60, 0x00648D10, 0x00648DC0, 0x00648FC0 (all five
  open, one text). 44 placements of a count local plus inline `Add` helpers: 96/165 at best (97 with `&&`).
  Their second difference is the layout: without an exception frame `cmp ecx,80h; jl ok; xor al,al; ret`
  (the game's order) comes for free, but with the frame from `new` the shared false exit goes last. (Still
  open on 15 December 2026; the count and list as one struct give the reloads: "Still open" in "The research
  swarm".)

#### What cl 13.10 thinks may alias, and when it reads memory again (compiler study cs3, 14 December 2026)

About 330 test compiles (`/G7`; the scripts are in `/home/claude/cs3_alias/t/`), the near misses named below and a
scan of the 431 registry matches below 0x00650000 that use `volatile`. Extends "Loads that may pass a store".

#### 1. A pointer made from a member's address is not told apart from the other members

A load can rise above an earlier store to the same object when **both are plain member accesses** (`o->a = ..; .. o->b`).
It stays below the store when one side goes **through the member's address**:

| The load (or read-modify-write) of `o->b` is written | Rises above the store to `o->a`? |
| :--- | :--- |
| `o->b`, `o->sub.b`, `o->sub.Get()` (inline, by value) | yes (48 of 48 unless the store is through a pointer local, below) |
| `T& c = o->b;`, `const T& c = o->b;`, `T* c = &o->b;` | **no** (60 of 60) |
| an inline helper taking `T&` or `T*` (`SetTopByte(o->b, x)`) | **no** (40 of 40) |
| an inline member of a member sub-object (`o->colour.SetAlpha(x)`: its `this` is `&o->colour`) | **no** (20 of 20) |

Store side: a store through a `T*`/`T&` local holds even plain loads back (12 of 12); a store made inside an inline (helper
parameter, member of the object or of a sub-object) does not (0 of 24). The type of the store does not matter: `char`, a `(char*)` cast, a union member and a
bit-field all behave as a plain store (0 of 18 held). `o` a pointer local or `this`: the same. A **global** object
(`&g_F`): every load rises (0 of 90 held): its addresses are known. `const` changes nothing.

Bytes: `mov [eax+10h],bl; mov ecx,[eax+14h]; and ecx,0FFFFFFh; ...` (store first) = the colour changed through a
reference or an inline that takes one. Closed 0x00438320 and 0x004386C0 (FEObject/FEP3DObject::vfunc_29, both bytes
exact; they still need a `reports/numbers_not_addresses.json` row each for the mask 0x00FFFFFF, "the low 24 bits of a
colour, keeping the alpha byte apart").

#### 2. A repeated test is dropped only when it tests the same variable

`int mode = m_Mode; if (mode == 1) ..call..; if (mode == 0) ..call..;`: cl threads the second test away (it knows
`mode == 1` there). The game keeps both tests when the first tests **the member** and the second **a local copy of it**,
although both end up in one register (`cmp ebp,1` .. `test ebp,ebp`). Usually the first is an inline getter:
`int mode = m_Mode; int i = m_Index; const Vector& a = GetStart(); if (mode == 0) ..`. Spellings that still thread
(10 tried): both via locals, both via inline helpers taking `mode` by value or by `const int&`, `switch`, `!=`, `<=`,
`unsigned`. `f(c ? a : b)` is not threaded either, but it puts the value in `edx` (`mov edx,edi`) instead of a push in
each arm. Closed 0x0051A650 and 0x0051A7F0.

#### 3. Members read again inside a loop

| The bytes show | The source has |
| :--- | :--- |
| the vector's first pointer read again before the loop (`mov ebp,[ecx+4]`) after the count used it | a vector-like member (`first, last, end`) with inline `size()` and `T& operator[]`: each inline member call on the member sub-object reads it afresh |
| a member compared from memory at every test in the loop (`cmp edx,[esi+14h]`) | the search is an inline function whose result is **assigned straight to that member** (`m_Current = Find(false);`). Assigned to a local first, the member is kept in a register |

Closed 0x005C4BB0 (the out-of-line `Find`) and 0x005C5DF0. The registry's twin 0x005C5E60 matches the same way with no
`volatile` (`m_Current = sub_005C4BB0(true)`). Rule 3b holds in this family (3 of 3); in 8 small synthetic loops the
assignment target made no difference, so it is a register-allocation outcome, not an alias rule.

#### 4. Constant folding (0x0058AE70)

`x * 0.017453292f * 0.5f` is folded into one constant; `float r = x * 0.017453292f;` then `r * 0.5f` in the next
statement keeps both `fmul` (also `0.5f * (x * k)`). Closed 0x0058AE70.

#### `volatile` in the registry

Of 431 matches below 0x00650000 that use `volatile`, **104 still match with every `volatile` deleted**
(list: `volatile_not_needed.txt`); 324 change, 3 do not compile. 0x005C5E60 needs rule 3 instead.

#### Not settled
* 0x005A7330 (1163/1165): `m_E0` still loaded first only if something touches it earlier; references, pointers and
  inline helpers on the store or the sum (13 spellings) change nothing. Matched since with `T* self = this;`
  (see "The research swarm (15 December 2026)").
* 0x0050C3B0 (107/114): `push esi` one store too early; Name/Shape/Vector inline forms (11 spellings) do not move it.
