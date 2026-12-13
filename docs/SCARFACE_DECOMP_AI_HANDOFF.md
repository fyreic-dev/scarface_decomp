# Scarface: The World Is Yours — brief for AI assistants

You are helping write C++ that compiles, with the original compiler, to exactly the same machine code
as a function in the 2006 game. The portal at `http://localhost:8085` serves this file at
`/download/ai-handoff`. The full rules are in `docs/METHODOLOGY.md`.

## What you are given for each function

* the target: binary (`pc` = `Scarface.exe` 1.00.2, `xb` = Xbox `default.xbe`), address, exact size
  in bytes;
* the original bytes and their disassembly;
* a symbol name, such as `content::Stats::vfunc_03` (class and vtable slot from RTTI) or
  `sub_001CDC80` (no name known);
* where the function calls or jumps to functions that are already matched, **how each of those is
  declared** in its own verified C++ (`int Class_004310C0::sub_004310C0(int a1, int a2, int a3)`): the
  number of arguments, member or free function, and the return type are known, not to be guessed.

## What to return

One ` ```cpp ` block containing a complete translation unit that compiles on its own:

* declare every type, global and callee the function needs (stub declarations are fine);
* define **the target function out of line**, with the given name, so it can be found in the `.obj`
  (`Stats::vfunc_03` must be a member `vfunc_03` of class `Stats` in namespace `content`);
* keep other functions out of line only if they are needed; inline helpers are fine.

## How it is checked

Compiled with `cl.exe` 13.10.3052 (Visual C++ Toolkit 2003, MSVC 7.1):
`/nologo /c /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4` (PC functions are also tried with `/G7`; Xbox functions that use `xmm` registers are also tried with `/arch:SSE`; Xbox functions are queued without `/EHsc` unless their bytes show an exception frame).
It counts as VERIFIED only if:

1. the compiled function has **exactly** the original's length and bytes, apart from the 4-byte fields
   the linker fills in;
2. those fields check out: internal jumps land at the same offsets, data you define has the same bytes
   as what the original points at, and a symbol named for an address (`DAT_00439DA4`,
   `sub_00412340`) is that address;
3. **no 2006 address appears as a number**. Write `extern "C" char DAT_00439DA4;` and use
   `&DAT_00439DA4`, not `0x00439DA4`;
4. it is **plain C++**: no `__asm`, `_emit`, `__declspec(naked)`, section/segment pragmas,
   `#pragma comment`, `__pragma`, `_Pragma`, or byte arrays standing in for code.

A partial match is reported as `matched / total` bytes with a per-byte diff; use it to iterate.

## Code generation facts (measured on this compiler)

* After a one-argument `__cdecl` call: `pop ecx` if the function returns nothing, `add esp, 4` if it
  returns the call's result. `f(x);` and `return f(x);` are different functions.
* Don't add `#pragma optimize("s")`: it makes the compiler push memory operands directly
  (`push dword ptr [ecx+8]`), which the game does not do.
* `/G7` (PC only) shows up as `add [mem], 1` instead of `inc`, `cmp [mem], 0` instead of
  load + `test`, and `lea esp,[esp+0]` padding before loops.
* A call with no `mov ecx, ...` before it is a free function, **unless the function is itself a member
  handing its own `this` on**. The sign: its arguments go through `eax` and `edx`, never `ecx`, before the
  call. Then write the function as a member of a class and the callee as another member of that class
  (`bool C::f(int a, int b) { return g(&b, 1, a, b) > 0; }`).
* Pushes above a call can belong to a **later** call: `f()->g(a, b, c)` pushes `c`, `b`, `a`, calls `f`,
  then `mov ecx, eax` and calls `g`. A function that ends in `call g; ret` where you would expect `jmp g`
  calls something that takes more stack arguments than the function itself received.
* A jump at the end (`jmp g`) hands on only as many arguments as `g` takes, which can be none: `g();`,
  not `g(a1);`, when `g` has no parameters.
* **A float comparison says its operator.** After `fnstsw ax`, when the jump skips the body: `test ah,5` +
  `jp` is `a < b`; `test ah,0x41` + `jp` is `a <= b`; `test ah,0x41` + `jne` is `a > b`; `test ah,1` + `jne`
  is `a >= b`; `fucompp` with `test ah,0x44` is `==` (`jp`) or `!=` (`jnp`). When the jump leaves on true
  (`if (x) return;`), the jump is the opposite one (`jnp`, `jnp`, `je`, `je`). The value loaded with `fld` is
  the **left** side: `a < b`, `b > a` and `!(a >= b)` are three different functions.
* **A frame smaller than the locals add up to** means two of them share a slot, which the compiler does only
  for locals of two sibling blocks or of two different functions expanded in place, never for two locals of
  the function's own block. Put the two in `__forceinline` helpers or sibling blocks.
* **One `add esp` after two `__cdecl` calls** where the first call's result goes to the second means two
  statements with a local between them (`T* o = f(a); g(o);`). An `add esp` between the two means the call
  is written inside the other's arguments (`g(f(a))`).
* **Two short arms and one shared tail after them**, often with a `push` above the branch that neither arm
  owns: the source has the tail in both arms, usually two inline helpers that end the same way, chosen with
  `?:`. Write the helpers; do not write the tail once after the branch.
* **Settle `/G6` or `/G7` before rewriting integer code.** `inc`/`dec`, `imul r,r,N` for small N, `shl r,1`,
  a member loaded and then `test r,r`, `or dword ptr [m],0x200`: all `/G6`. `add r,1`, `lea` chains,
  `add r,r`, `cmp dword ptr [reg+N],0`, `or byte ptr [m+1],2`: all `/G7`. `x++`, `++x` and `x += 1` are the
  same bytes; do not try them against each other.
* **Flags:** a one-bit bit-field and a flag word tested with `&` give the same bytes for test, set and clear.
  `xor`/`and mask`/`xor` against the member is a bit-field given a run-time value. `shl`/`sar` before a field
  is used means it is signed. Constant stores to fields of one storage unit merge into one `or`/`and`, in any
  source order; a call between them stops the merge.
* **0 or 1 results:** `xor eax,eax; cmp; setne al` is `return x != 0;`. The same without the `xor` is
  `if (x) return true; return false;`. `neg; sbb; neg` is `return f() != 0;`. `mov eax,1` in a `bool` function
  is `return a && b;`.
* **Integer compares keep the source's constant and order:** `x >= 1` is `cmp ..,1; jl`, `x > 0` is
  `test; jle`. Of two members the left one is loaded. A range test stays two compares unless the source wrote
  `(unsigned)(x - lo) <= n`. No `cmov` ever: min and max are compare, jump, `mov`.
* **A constant picked with `mov; jcc; mov`** was written `int r = B; if (c) r = A;`. `c ? A : B` with two
  constants has no jump (`setcc` + `lea`, or `neg; sbb; and; add`).
* **Two neighbouring instructions swapped, everything else right:** swapping the statements does nothing
  (the compiler sorts them again). If a float instruction just before reads a constant from an address
  (`fmul dword ptr [0x00746134]`), declare it `extern const float DAT_00746134;` and use the name instead of
  the number: a constant the compiler cannot see is costed differently and the order changes.
* **Exception frames** (the function starts `push -1; push handler` or `mov eax, fs:[0]`): the small numbers
  stored to the slot `push -1` made are one per object with a destructor, numbered in source order, bases then
  members in declaration order in a constructor. A frame you have and the game lacks: a callee needs
  `extern "C"` or `throw()`, or a destructor should be empty and inline, or a call belongs before the object is
  built. `mov eax, fs:[0]` first and then `sub esp`: nothing with a destructor is built before the first branch.
  A function-local `static` with a run-time start value wants `/G7`. Full rules: "PC build: reading an
  exception frame" in `docs/COMPILER_NOTES.md`.
* **Loops:** `for` and `while` are the same bytes (the test above the loop and again at the bottom); a test at
  the bottom only is `do { } while`; a test at the top with `jmp top` at the bottom means `||` or `?:` in the
  condition. `i++`/`++i`/`i += 1`, `n > i` for `i < n`, and `continue` against an `if` leave no trace: do not
  try them. The bottom jump gives the operator and the sign (`jl` `<`, `jle` `<=`, `jne` `!=`, `jb` unsigned or
  pointer). `cmp i, [mem]` at the bottom: compare with the member itself; `cmp i, reg`: a local copy of the
  bound. `sub r,1; jne` with the register never used as an index is an ordinary up-count. A pointer bumped by
  an element size over `sub r,1; jne` is `x[i].field` by index. `movsx` of the counter: a `short` counter.
  `jmp` over `lea esp,[esp+0]` into a loop is padding. Full tables: "Reading a loop off the bytes".
* **Float math:** `-` and `/` keep the source's order (`fld a; fsub b` is `a - b`; a value worked out and then
  `fsubr M`/`fdivr M` is `M - value`/`M / value`). `+` and `*` through pointers do NOT show the order: swapping
  the two sides, or the terms of a sum, gives the same bytes, so do not try it. It shows only for operands at
  fixed places (globals, fields of one local object, by-value struct parameters): there the right side is loaded
  and a sum runs right to left. `fld x; fmul [constant]` is a float literal, with no `volatile` and no `DAT_`
  variable; `fld [global]; fmul x` is an `extern float`. `x * 2.0f` and `x + x` are the same. Three values
  computed z, y, x and then three `fstp` in a row: one constructor call building the vector in place. Three
  `fstp` to the stack and then integer moves: a temporary assigned afterwards. `c = d = e` stores `d` first.
  Inline float-to-int (`fnstcw .. fistp`) is `/G7`; `call __ftol2` for `(int)` is `/G6`. An `int` in a float
  compare is the side loaded, so read that compare the other way round.
* **Copies and fills:** a struct of up to 24 bytes copies as load/store pairs, 28 and more as `rep movsd`;
  `*p = *q`, `memcpy(p, q, sizeof)` and a copy-initialised local are the same bytes, so do not try them against
  each other. `rep movsd` is never a loop; `rep stosd` is a `memset`, an initialiser or a plain fill loop
  (41 turns and more, or a run-time count). `mov [x],0` then `rep stosd` at x+4 with one dword less is
  `T x = {0};`; `mov byte [x],0` then a fill from x+1 is `char x[N] = "";`. Zeroing up to 40 bytes is
  `xor eax,eax` and stores. `strlen` with `inc` is `/G6`, with `add r,1` `/G7`.
* **Switches:** four or more compares give a jump table, fewer a chain of tests. With a table, write the case
  bodies in the order of the game's code and put the default anywhere (it always goes last). With a chain
  (`sub r,a; je; sub r,b; je`), the order you write the cases in does not matter: do not try it. `sub reg,0`
  before `je` is always a switch whose lowest case is 0. `cmp; jne next; body; jmp end` repeated is an
  `if`/`else if` chain, not a switch. The jump table and byte table count in the function's size.
* **A near miss within about ten bytes, instructions right but shifted:** before more hand edits, run
  `python portal/scripts/permute.py work/pc_XXXXXXXX.cpp -n 300`. It tries the reshapings these rules describe
  (blocks, `__forceinline` helpers, nested calls, float comparison spellings, two arms with one ending, a local
  between calls, `static` helpers and data, a named float constant) and writes the best version beside the file.
* **A read or a push on the wrong side of a store to a global**, with everything else right: declare that
  global `static` in the file (`static float DAT_007B8FE8;`) instead of `extern`. The compiler moves a read
  above a store only when the stored global is file-local and its address is never taken.
* **A value read and pushed at once**: in a scratch register (`eax`, then `ecx`) when the read is written
  inside the call, `f(argv[2])`; in the pointer's own register (`mov esi,[esi+8]`) when it went through a
  named local or an inline helper's parameter.
* **An argument in a register no convention gives** (`mov edx, <value>` or `mov eax, <value>` just before
  a call that is not a member call, and a callee that uses `eax`, `edx`, `esi` or `edi` without being given
  it): the callee is a file-local function. Write it `static __declspec(noinline)`, with its real body,
  above the caller in the same file, and call it as an ordinary function; never `__fastcall`. The
  compiler then picks the registers itself, as it did in the game. The callee is matched the same way,
  with one of its callers under it.
* `fld [arg]; fmul dword ptr [constant]`: the constant is a **literal** in the source (`x * 0.01f`). With
  an `extern` variable the compiler loads the variable first.
* In a constructor, stores that come **after** the vtable store belong to a member object with its own
  inline constructor (`struct V { float x, y, z; V() : x(0), y(1), z(0) {} };`); plain member
  assignments are moved above it. `a = b = c = 0;` stores `c` first.
* `lea esi,[ecx+N]` followed by work through `esi` is usually an inline method of the member object at
  `+N`.
* A `bool` result of `!f()` is `neg al / sbb eax,eax / inc eax`.
* `call [eax+N]` is vtable slot `N/4`; declare enough virtual functions before it for the slot to line
  up.
* A vtable's destructor slot is the scalar deleting destructor (`if (flags & 1) delete`).
* Field types decide instruction widths. Declare the struct with the right types and offsets instead of
  casting `this`.
* `test al,al / jns` with the "return 0" block first comes from `if (x & 0x80) return 0; return y;`.

## Do not

* invent results or claim a match: only the compiler's verdict counts;
* change the target's name or signature to make it "fit" another function;
* rely on PC addresses outside `0x006DDC00`–`0x0072EADC` when you have the official PC file alone (the
  rest is encrypted in it): use the Xbox copy of the function instead. With the accepted
  protection-removed copy beside it ([GAME_VERSIONS.md](GAME_VERSIONS.md#the-pc-games-encrypted-code))
  every PC address from `0x00401000` can be worked on.
