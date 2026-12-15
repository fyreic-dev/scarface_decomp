// bin: pc
// va: 0x00493480
// PARKED at 136/141 bytes (/G7; 58 of 63 instructions in place), research swarm study "order and registers (T6)", 15
// December 2026, re-checked for this archive the same day. A cdecl text helper (0x48AA00, the import at 0x72F1F0).
// Left: scratch registers: `lea eax,[edi+1]; push eax` and `mov ecx,[ebp+4]; add ecx,esi; push ecx` in the game, ECX
// and EDX here.
// Exact difference (jumps whose targets only shift left out):
//   +0x4B game: lea eax,[edi+1]
//         ours: lea ecx,[edi+1]
//   +0x4F game: push eax
//         ours: push ecx
//   +0x55 game: mov ecx,[ebp+4]
//         ours: mov edx,[ebp+4]
//   (2 more place(s) like these)
// Tried, do not repeat: (T6) 8 neutral locals and 28 pairs of them (37 builds, all 135/141); (T0) permuter 400 tries
// (this file, 136).
// what:
// tool: Claude Opus 5.5 (research swarm, T6), through the permuter

// sub_00493480 (PC 0x00493480, 141 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

#include <string.h>

extern "C" int DAT_0072F1F0;
extern "C" int DAT_0072F204;
extern "C" char DAT_0072FC64[];
extern "C" char DAT_0073A270[];
extern "C" int __cdecl sub_0048AA00(int);
extern "C" void __cdecl sub_005E1BB0(int, int, int, int);

__forceinline int PermHelper1(int& r_eax, int a3)
{
    r_eax = *(int*)(a3 + 8);
    return DAT_0072F1F0;
}
int __cdecl sub_00493480(int a1, int a2, int a3)
{
    int r_eax, r_ecx, r_edi, r_esi;
    bool t3;

    r_edi = PermHelper1(r_eax, a3);
    r_eax = ((int (__cdecl*)(int))r_edi)(r_eax);
    r_esi = r_eax;
    r_eax = *(int*)(a3 + 12);
    r_eax = ((int (__cdecl*)(int))r_edi)(r_eax);
    if (r_esi >= 0) {
        if (r_eax < 0) goto L_73;
        r_ecx = strlen((const char*)(*(int*)(a3 + 4)));
        if (r_ecx < r_esi) goto L_84;
        r_edi = r_eax;
        r_eax += r_esi;
        if (r_eax > r_ecx) {
            r_ecx -= r_esi;
            r_edi = r_ecx;
        }
        r_eax = r_edi + 1;
        r_eax = sub_0048AA00(r_eax);
        r_ecx = *(int*)(a3 + 4);
        r_ecx += r_esi;
        ((void (__cdecl*)(int, int, int))DAT_0072F204)(r_eax, r_ecx, r_edi);
        *(bool*)(r_eax + r_edi) = false;
        r_eax = r_eax;
        return r_eax;
    }
L_73:
    sub_005E1BB0(2, (int)DAT_0073A270, r_esi, r_eax);
L_84:
    r_eax = (int)DAT_0072FC64;
    return r_eax;
}
