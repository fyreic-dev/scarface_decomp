// bin: pc
// va: 0x004FA330
// PARKED at 95/97 bytes (/G7; 34 of 36 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. A stdcall helper: 0x442E30 of a1, then a 12-byte result
// through 0x444130.
// Left: one scratch register: `lea ecx,[esp+4]; push ecx` in the game, `lea eax` here (the hidden return slot).
// Exact difference (jumps whose targets only shift left out):
//   +0x3A game: lea ecx,[esp+4]; push ecx
//         ours: lea eax,[esp+4]; push eax
// Tried, do not repeat: (T1) a by-value Vec return type 79, a Vec with a hand-written operator= 69, the copy without
// the third load 93, `void` return 95, a struct local 95; permuter 300 tries; (T6) 8 variants, no code-neutral
// stepper for the scratch register (COMPILER_NOTES research swarm §5).
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// sub_004FA330 (PC 0x004FA330, 97 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00442E10(int);
    int sub_00442E30();
    int sub_00444130(int, int);
};

extern "C" int __cdecl sub_004C11A0(int, int);

int __stdcall sub_004FA330(int a1, int a2, int a3)
{
    char local_C[12];
    int r_eax;

    r_eax = ((Object*)a1)->sub_00442E30();
    if (r_eax) {
        r_eax = ((Object*)r_eax)->sub_00444130(a2, 0);
        if (!r_eax) goto L_3A;
        if (!*(unsigned char*)r_eax) goto L_3A;
        r_eax = sub_004C11A0((int)(&local_C), r_eax);
        goto L_46;
    }
L_3A:
    r_eax = ((Object*)a1)->sub_00442E10((int)(&local_C));
L_46:
    *(int*)a3 = *(int*)r_eax;
    *(int*)(a3 + 4) = *(int*)(r_eax + 4);
    r_eax = *(int*)(r_eax + 8);
    *(int*)(a3 + 8) = r_eax;
    return r_eax;
}
