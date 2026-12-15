Provenance

A matching decompilation is only worth something if everyone can see where it came from. These are the rules for what may go into the repository.

The short version. You may study and use anything you hold your own copy of: the game, its other builds, other games, development kits and their manuals. What you learn from it may come in; the files themselves stay out. Leaked material is different: leaked source code, symbol files and development files, which were never on any disc. It may inform the project only through the clean room. A reading session reads it and writes a spec, and a separate writing session that never saw it writes the code. No code or name from leaked material comes in directly. There is one recorded widening: since 2 December 2026, method names and class shapes from the 2003 Hit & Run reference pack are used, and each is marked (below).

Allowed sources
The retail files you own, in the accepted versions only (docs/GAME_VERSIONS.md): the US PC Scarface.exe 1.00.2, the US Xbox disc's default.xbe, the US PS2 disc's SLUS_211.11, and the April 2006 prototype game.xbe. Their machine code, RTTI type names, vtables and strings are what the project reconstructs.
Your own analysis: disassembly, debugger sessions, notes, and names you chose because of what the code does.
Public, licensed material: open-source libraries the game links against (with their license kept), public documentation and published research, credited in the pull request or commit.
Published tools and research about the game, including work whose author had leaked source at hand (scarface-p3d, the ToolKit). Anyone may read them. What they say counts only where the game agrees; they are credited in CREDITS.md; code is copied only where its licence allows, with the licence kept (a project with no licence may be learned from, not copied).
Other discs and kits you hold your own copy of: prototype, review and retail builds of this game or another one, and development kits with their libraries and manuals. Whatever such a disc or kit carries may be read and used by whoever holds it: its programs, the type names and text inside them, and a linker map or symbol table the build itself put on the disc. This is open to every contributor, not only the founder. Three conditions:
Check it against Scarface. A name or a fact from another build counts only where Scarface's own code agrees with it; the verifier still decides every function.
Record it. The build, the file and what was taken are listed in CLEAN_ROOM.md. Add a row in the same pull request.
Keep the files out. Nothing from the disc or kit is uploaded here or anywhere else in the project (issues, chat): no programs, maps, libraries or disc images. Contribute what you learned.
Specs from the clean room: what a reading session learned from leaked material, written as a spec in docs/cleanroom/ and checked before use (below).
Not allowed in the repository
Leaked material itself: leaked or stolen source code, leaked symbol files (PDB files and the like) and internal documents from the developer or its partners. The same goes for code, names or structures taken from them, except through a clean-room spec (below). There is one exception for names and structures: the 2003 Hit & Run reference pack. To tell leaked material from other material, ask where it came from. Did its owner put it on a disc or in a kit and hand it out, or is it the developer's own working files, which got out? Only the developer's working files count as leaked material.
Files from any disc or kit, as files: programs, link maps, libraries, disc images.
Code copied from other decompilation projects without a compatible license and credit.
Anything from the game files themselves other than what is needed to describe the code (no assets, no data dumps).

If you are unsure where something came from, leave it out and ask in an issue.

Leaked material: the clean room

Leaked material may be used, but only through the clean-room process in CLEAN_ROOM.md. This covers leaked source, symbol files and development files of this game or of other games on the same engine.

The reader (the examiner, or an AI reading session) reads the material and writes a spec in their own words. The spec has no code and no names from the material, and anyone must be able to check every statement in it on a copy of the game. The reader writes the spec and nothing else, and never supplies or confirms a name from the material.
The spec is checked before use. The check looks for code, for anything that reads as code with the words changed, and for any identifier that is not already in this repository or in the game's own files.
The writer (the implementer, or an AI writing session) has never opened the material. The writer builds from the spec, the repository and the game files.
The record of who read what is kept in CLEAN_ROOM.md.

Since 10 December 2026 the reader and the writer may be separate sessions of one contributor's AI assistant (CLEAN_ROOM.md). A session that has opened the material writes no code for what it covers.

The 2003 Hit & Run reference pack

Withdrawn on 15 December 2026. By the founder's decision the project no longer uses anything from the pack: its 211 names (188 function names, 23 data names) are out of `reports/names.json`, the 97 PC matches and 20 archived Xbox and prototype matches whose code carried a name or declaration from it are taken out of the registries to be written again from the disassembly alone (`reports/reopened_matches.json`, kind `cleanroom`), and code that called those functions by a pack name calls them by address. Do not use a name or class shape from the pack, or a name from the specs SPEC-099 to SPEC-106 that came from the 2003 tree. What follows is the record of how it was used.

On 2 December 2026 the founder widened the clean room for one body of material: the leaked 2003 development files of The Simpsons: Hit & Run. That game is on the same engine and three years older, and the files include source, linker maps, symbol files, tool schemas and design documents. One reader read them and wrote a reference pack: a letter and lookup tables holding method names, class layouts, chunk field lists and descriptions, all in the reader's own words. The pack holds no source code. The widening is in one stated way. Method names and class shapes cross the wall, and each is marked. Specs from other leaked material carry no name from it.

What may be used: a method name, a class layout, a chunk's field list or a description from the pack.
What it takes: Scarface's own code has to agree. The pack states its evidence for each name: identical code, near-identical code, behaviour read from the bytes, or slot order only, which stays a guess until it is checked. The verifier still decides every function.
How it is marked: every name or fact adopted from the pack carries hnr-src-2003 (in by in reports/names.json, and in the pull request). That way it can always be told apart from work based on the game alone, and it can be removed if the rule changes again.
What stays out: the leaked files themselves; any code copied or reworded from them; the pack and its tables (they live in the Mailroom, not in this repository or anywhere else in the project). The pack's widening does not reach leaked Scarface material: no name or class shape from it crosses. Leaked Scarface material reaches the project only as a reading session's spec (above).
Who reads what: contributors and AI agents may read the pack. Only its reader has opened the leaked files, and nobody else is asked to.
Code the reader wrote, 2 to 4 December 2026: by the founder's decision on 2 December, the session that read the files also wrote matching code. That code was written from the game's own file, its type information and the compiler, and anything taken from the pack was marked. Each such round is listed in the clean-room record. This code is not clean-room work. It is the least independent code in the project, and the record says so. Under the rule above, readers no longer write code.

The record is in CLEAN_ROOM.md.

Names

Function and class names come from RTTI in the retail binaries, from strings the code uses (the names the game registers its script commands under among them), or from what the code does. A name another project published under a licence that allows it may be used when it is checked against the code and the project is named as its source (by in reports/names.json, and in CREDITS.md). A guessed name is fine; say it is a guess in a comment if it is not obvious. Names are never taken from leaked material, not even through a clean-room spec. The one exception is the 2003 Hit & Run reference pack: a name from it is recorded with hnr-src-2003 and its evidence. A name from another build's own files (a linker map or symbol table on a disc someone holds) may be used when Scarface's code agrees with it and the build is recorded in CLEAN_ROOM.md.

AI tools

AI assistants may be used to draft code, and the portal can call your own AI key. The rules are the same as for anyone else:

The compiler decides. A function counts only when the verifier says VERIFIED: exact length and bytes, checked relocations, no hard-coded addresses, plain C++. A model saying it matches means nothing.
A person is responsible. Whoever submits the code is its author and answers for it: it must make sense, have reasonable names, and follow these provenance rules.
Say so. The portal records the tool used with each verified function (tool_used in reports/verified_registry.json). In pull requests, mention when code or comments were generated.
No bulk dumps. Large generated batches go through the same checks and review as everything else, in reviewable pieces.
Comments and names written by a model can be wrong; the machine code is the authority.
