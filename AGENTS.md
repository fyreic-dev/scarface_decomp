# For AI coding agents

You are helping with a matching decompilation of *Scarface: The World Is Yours* (2006). Each function of
the game is rewritten in C++ that compiles, with the game's own compiler (Visual C++ 2003), to exactly the
bytes of the original. A person owns this checkout and their copy of the game; you work for them.

A person can start you with one sentence: **"Read AGENTS.md in this repository and follow it."**

## Rules (these come first)

1. **Leaked material only through the clean room.** *Leaked material* means leaked source code, symbol files
   or development files of this game or of other games on the same engine. It may inform the project, but
   only as a written spec from a clean-room reading session ([docs/CLEAN_ROOM.md](docs/CLEAN_ROOM.md#roles)).
   No code, names or text from leaked material ever goes into the repository directly.
   - **If you are a reading session:** your only job is to read the leaked material the person gives you
     and describe it in a spec that follows the spec rules. You write the spec and nothing else: no project
     code, no work files, and no names copied from the material.
   - **If you are any other session:** never read, search for, download or open leaked material yourself.
     If a file or web page looks like leaked material, stop reading it and tell the person. You take only
     a reading session's spec from leaked material. A fact from a spec counts only where Scarface's own
     code agrees with it. When the person asks for a reading session, you may start one: hand it the
     folder and the spec rules, and take back only the spec.
   - **The 2003 Hit & Run reference pack is withdrawn** (15 December 2026): don't use a name, class shape or
     fact from it, and nothing marked `hnr-src-2003`. What follows is the record. It was one such spec. It is a letter and
     lookup tables (method names, class layouts, chunk field lists; no source code) written by a
     clean-room reader from the leaked 2003 development files of *The Simpsons: Hit & Run*. It reaches you
     through the Mailroom and is never kept in this repository. You may read it. A name or fact from the
     pack counts only where Scarface's own code agrees with it, and is recorded as `hnr-src-2003`
     ([docs/PROVENANCE.md](docs/PROVENANCE.md#the-2003-hit--run-reference-pack)).
   - **Published tools and research** about the game are not leaked material and are open to you, even
     where their authors had leaked source at hand (`scarface-p3d`, the ToolKit). Read them, check what
     they say against the game, credit them, and copy code only where their licence allows
     ([docs/PROVENANCE.md](docs/PROVENANCE.md)).
2. **No game files in the repository.** Never commit, upload or paste the game's files, or bytes of them
   beyond what `portal/agent.py packet` prints for the one function you are working on.
3. **Real C++ only.** No inline assembly, no `__declspec(naked)`, no emitted bytes, no hard-coded
   addresses. Two narrow exceptions, both checked by `portal/tools/cpp_policy.py`: the breakpoint
   `__asm { int 3 }`, and a short `__asm { }` block around `fsincos`, the one x87 instruction this compiler never
   emits from C++ (it makes `fptan`, `fpatan`, `f2xm1` and `fyl2x` itself from the `tan`, `atan2`, `exp` and
   `log` intrinsics, so those stay C++), holding only that instruction, loads and stores of named
   operands or `dword ptr [reg]`, `fxch` and `mov reg, name`. Put it in a small inline helper, as the game's
   math library did, and say in a comment which instruction it is for. A whole function in assembly is
   never allowed. Calls and globals are written `sub_XXXXXXXX` / `DAT_XXXXXXXX` (that name is how the address
   is checked), or by a name `reports/names.json` gives that address.
4. **Don't edit what is generated.** Not `reports/verified_registry.json`, `reports/progress.json`,
   `reconstructed_src/`, `docs/functions.json`, `docs/map.json`, `docs/badge.svg`, `docs/feed.xml`,
   `docs/sitemap.xml`. Only the portal writes those.
5. **No credentials.** Don't read `portal/private/` or any token file. Don't ask for, type or store the
   person's handle PIN or API keys. Recording a match is the person's step, not yours.
6. **Don't commit, push or open pull requests** unless the person asks you to.
7. **Say what you are.** In `// tool:` put the model that wrote the code. Names you choose come from what
   the code does, a string it uses, or the game's own class information; a guessed name is worse than
   `m_Field08`, and a name that only restates the offset or the stored value (`m_flag1C`, `m_wordInitFFFF`)
   is not a name: the portal counts it as a stand-in. Leave stand-ins where you don't know.
8. **A match is the compiler's verdict, not yours.** Never report a function as matched unless
   `portal/agent.py check` printed `MATCH`.

## Before you start

    python portal/doctor.py          # says what is missing: game files, the compiler

If the compiler or the game's program file is missing, tell the person what `doctor.py` said
(`docs/CONTRIBUTING.md` has the setup; you cannot download the game or the compiler for them), and offer
the work that needs neither: **writing descriptions** (below).

## The loop

    python portal/tools/similar.py rank                    # once per session: open functions by their nearest match
    python portal/agent.py next --bin pc --order similar --who NAME   # pick one: most like a matched function first
    python portal/agent.py packet pc 0x006B7390            # disassembly, bytes, classmates, starter file
    #   edit work/pc_006B7390.cpp
    python portal/agent.py check work/pc_006B7390.cpp      # compile and compare; repeat until MATCH
    #   fill in '// what:' and '// tool:' at the top of the file
    python portal/agent.py keep work/pc_006B7390.cpp       # copies it to reports/to_submit/

- **The PC game (`--bin pc`) is the only target for now.** The Xbox, prototype and PS2 matches are archived
  ([reports/archive/](reports/archive/README.md)): `packet` still shows them as help (an Xbox twin's C++, the nearest
  matched functions), but their functions aren't queued and `keep` turns them down.
- `--who` with the person's name (their Discord or GitHub handle) gives them an order of their own near the
  top of the list, so several people's agents don't all start on the same functions.
- `check` on the untouched starter first: for many small functions it already matches. With the compiler set up,
  `packet` compiles each reading of the instructions (whether eax is returned; whether a function that never
  touches ecx is a member handing its `this` on) and writes the one that comes closest. Direct3D calls
  (`this` pushed as the first argument) are written as `__stdcall` virtual functions, as COM interfaces are.
- When the object file holds more than one function (an inline helper, `<math.h>`, `delete`), `check`
  picks the one named `sub_XXXXXXXX` for the address. A template instantiation or a compiler helper
  is picked with `--match` (part of its compiled symbol, e.g. `--match '?$_Sort@'`); a unit built
  without one of the usual flags takes `--flags` (the function's own flags, fewer of them,
  `/arch:SSE`, or `/TC` for a public C library). `keep` writes both into the file's `// verify:` line, and recording uses them.
- `packet` prints `hint:` lines when the function's own instructions say how its source was written
  (an 8-byte-aligned local, double `sqrt()` next to SSE code); `docs/METHODOLOGY.md` section 5 explains them.
- On PC, `packet` prints one more `hint:` line when the function has a C++ exception frame
  (`reports/eh_frames_pc.json`, from `portal/tools/eh_frames.py`): the game's own record of the objects with
  destructors the source holds, in the order they are built (a local, a member of `this`, memory from `new`
  whose constructor may throw, a function-local `static`), whose destructor cleans each up, and the types its
  `catch` clauses take. That is exact: a match builds the same things in the same order. The starter reads the
  same record and writes the commonest shapes itself (a local object, a scope guard, `new`, a constructor
  with a base class, a destructor): `docs/COMPILER_NOTES.md`, "functions with an exception frame".
- `packet` prints a `lead:` line when published research ties a function with no class of its own to one
  (`reports/class_hints_pc.json` for 10,512 PC functions with no class in their name yet; 7,036 from the
  project's own class map, `portal/tools/class_map.py`, read from the game's run-time type information,
  virtual tables, constructors and callers, and the rest from scarface-p3d's coverage table, which agrees
  with the game's own reading for 87% of the functions both cover; `reports/class_hints_xb.json` for the
  archived Xbox ones, through the PC twin). It says how the tie was made. "Everything that calls it is a method of that class" often means a helper, not a member:
  check a lead against the code before you use it.
- A second `lead:` line says what ThirteenAG's Scarface Fusion Fix (MIT) does with the function, where it
  touches it (`reports/fusionfix_leads_xb.json`): the name the fix calls it by, or that the fix hooks or
  patches it, with the fix's file and line. The same file lists six of the game's variables the fix names.
  They are leads to what something is for, not names to record.
- A third `lead:` line says when the function is engine code that another of Radical's 2005 Xbox games has
  too, byte for byte apart from addresses, and where it is there (`reports/sibling_twins.json`, from
  `portal/tools/sibling_twins.py` on the founder's own copies of *Crash Tag Team Racing* and *The Incredible
  Hulk: Ultimate Destruction*). Those games have no names either. The same file lists the Microsoft library
  functions two of those programs number in their own `.XTLID` section, as found in Scarface.
- A fourth `lead:` line says what a bug report on the game's streaming code says the function's PC twin
  does (`reports/recomp_leads_xb.json`, explained in `docs/GAME_BUGS.md`). Leads, not names.
- `packet` prints up to three functions of the same class that are already matched, then up to three
  matched functions with the most similar instructions (score 0.6 to 1.0; 1.00 means the same
  instructions with other registers, offsets or addresses). Start from the nearest one and change what
  differs; use the same class shape, member names and style. `--order size` (the default) is smallest first.
- When `check` says how many bytes match, read the differing offsets against the disassembly and change
  one thing at a time. `docs/METHODOLOGY.md` section 5 lists what MSVC 7.1 does that surprises people
  (who cleans the stack, branch layout, `/G6` against `/G7` on PC, thunks that have no source).
- **On PC, three things explain most "nearly matches"** (`docs/COMPILER_NOTES.md`, "PC build: what rounds 1248
  and 1249 found"). (1) The game imports the C run-time library: put `#define _DLL` before the real header
  (`<stdio.h>`, `<string.h>`, `<math.h>`) and a run-time call becomes the game's 6-byte `call [slot]`. (2) The game
  has an exception frame (`push -1; push handler; mov eax,fs:[0]`) and your code has none: a function you call is
  declared `extern "C"`, which the compiler takes as "cannot throw"; declare it as an ordinary C++ function.
  (3) The function is one of a family: when the queue gives it a `lookalike_group`, match one member and the same
  text with the other members' addresses (and class names) matches the rest.
- **Give up honestly.** After about ten tries with no gain, stop on that function: leave the best version
  in `work/` with a comment at the top saying what you tried and where it is stuck, and take the next one.
  A note like that saves the next person the same hour.
- `// what:` is one plain sentence a player could understand ("Turns the car's headlights on or off").
  If you can't say what it does, say what it returns or changes, not a guess at its purpose.

## Through MCP

If the person set up `portal/mcp_server.py` in your MCP client ([docs/MCP.md](docs/MCP.md)), the same loop is a set
of tools: `next_function`, `get_function`, `claim`, `compile` (until it says MATCH), `save_and_release`. The portal
must be running. A match through `compile` is recorded under the person's name on their computer, so there is
no `keep` step; claims are checked with everyone else's, so a function claimed "(elsewhere)" is someone
else's: take another. The rules above still apply.

## When you have a batch

Tell the person how many files are in `reports/to_submit/` and that they record them with

    python portal/scripts/submit_matches.py

(with the portal running; it asks for their handle and PIN, verifies every file again and credits them).
Then they commit and push, or press **Submit your work** in the portal. Don't do those steps for them
unless they ask.

## No game files? Write descriptions

Every matched function should say in one plain sentence what it does, and thousands don't yet. This needs
no game files and no compiler: the matched C++ is in the repository.

    python portal/agent.py describe --who NAME                          # a batch, with what their calls do
    #   write work/descriptions_NAME.json (the command prints the format)
    python portal/agent.py describe-keep work/descriptions_NAME.json    # checked, ready to send

The batch comes in the call graph's order (`reports/callgraph_xb.json`, from `portal/tools/callgraph.py`):
script commands and functions that use text first, then each function after the ones it calls. It says
when a function is a script command (the name the scripts use for it) and which classes it checks with
dynamic_cast.

Read each function and what it calls (the batch shows the names and descriptions of its calls), and write
what it does in the game's terms. When you can't tell what it's for, say what it returns or changes. Skip
a function rather than guess. `describe-keep` turns down a sentence that is too long, only restates the
code, or is for a function that is already described. The person posts the kept file
(`reports/to_submit/descriptions_NAME.json`) in the Discord or a pull request; a maintainer sends it in with
`python portal/scripts/submit_descriptions.py`. Put your model in `"by"` ("Claude for NAME").

## Making matched code readable

A matched function can be improved without changing its bytes: better member names, parameters, types.
`python portal/agent.py packet` on a matched function writes its current text to `work/`; `check` tells
you it still matches and what is left to name. Keeping a better version of a function that is already
recorded is done in the portal (open the function, paste, **Compile & Verify**), by the person, or
in a batch: `agent.py keep` on a function that is already matched puts it in `reports/to_revise/`, and
`submit_matches.py` sends those after the new matches. The portal keeps a revision only when it still
matches and leaves fewer things to name.

## Other work

`docs/HELP_WANTED.md` lists everything else that is open: file formats, cutscenes in Blender, the tools
themselves. For changes to the tools, run `python -m pytest portal/tests -q` and
`python portal/scripts/check_repo.py` before you tell the person it is done.
