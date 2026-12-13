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
