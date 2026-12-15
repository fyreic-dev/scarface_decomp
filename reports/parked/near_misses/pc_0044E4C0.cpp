// bin: pc
// va: 0x0044E4C0
// PARKED at 145/155 bytes (/G7; 60 of 65 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. A cdecl function over the table at 0x80FC44 (0x44B100),
// clears *a7 first.
// Left: register choice: the game keeps a3/a4 in EBP/EBX for the loop's call, the rebuild a4/a6, so the argument
// loads and one push swap places.
// Exact difference (jumps whose targets only shift left out):
//   +0x10 game: mov ebx,[esp+0x20]; mov ebp,[esp+0x1c]
//         ours: mov ebx,[esp+0x28]; mov ebp,[esp+0x20]
//   +0x2B game: mov eax,[esp+0x28]
//         ours: mov eax,[esp+0x1c]
//   +0x34 game: push eax; mov eax,[esp+0x1c]
//         ours: (nothing)
//   (1 more place(s) like these)
// Tried, do not repeat: removing the starter's dead `r_eax = a6`, passing a3/a4 directly, swapping the two copies: no
// change; permuter 328 tries.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

// sub_0044E4C0 (PC 0x0044E4C0, 155 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_0044B100(int, int, int, int, int, int);
};

extern "C" int DAT_0080FC44[];

bool __cdecl sub_0044E4C0(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int r_eax, r_ebp, r_ebx, r_edi;

    r_eax = 0;
    if (a7) {
        *(int*)a7 = 0;
    }
    r_ebx = a4;
    r_ebp = a3;
    r_edi = 0;
L_20:
    if (DAT_0080FC44[r_edi] == r_eax) goto L_51;
    r_eax = a6;
    r_eax = a1;
    r_eax = ((Object*)DAT_0080FC44[r_edi])->sub_0044B100(a1, a2, r_ebp, r_ebx, a6, a7);
    if ((unsigned char)r_eax) {
        if (!a7) goto L_4F;
        if (*(int*)a7 > 1) goto L_87;
    }
L_4F:
    r_eax = 0;
L_51:
    r_edi += 1;
    if (r_edi < 4) goto L_20;
    if (a7 != r_eax) {
        *(int*)a7 = r_eax;
        *(int*)(a7 + 4) = r_eax;
        *(int*)(a7 + 8) = r_eax;
        *(int*)(a7 + 12) = r_eax;
        *(int*)(a7 + 28) = r_eax;
        *(int*)(a7 + 32) = r_eax;
        *(int*)(a7 + 36) = r_eax;
        *(int*)(a7 + 16) = r_eax;
        *(int*)(a7 + 20) = r_eax;
        *(int*)(a7 + 24) = r_eax;
        *(int*)(a7 + 44) = r_eax;
        *(int*)(a7 + 40) = r_eax;
    }
    return false;
L_87:
    *(int*)a5 = DAT_0080FC44[r_edi];
    return true;
}
