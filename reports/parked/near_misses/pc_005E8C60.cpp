// bin: pc
// va: 0x005E8C60
// verify: --match '?vfunc_04@EffectsObject@@'
// PARKED at 266/285 bytes (/G7; 72 of 93 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. EffectsObject::vfunc_04 (--match
// 'vfunc_04@EffectsObject').
// Left: `this` in ESI and &m_DC in EDI in the game, the other way round here; and the 0x2C/0x28 argument loads after
// the call are scheduled differently.
// Exact difference (jumps whose targets only shift left out):
//   +0xA game: mov esi,ecx
//        ours: mov edi,ecx
//   +0x11 game: cmp dword ptr [esi+0xa8],0
//         ours: cmp dword ptr [edi+0xa8],0
//   +0x1A game: mov ecx,[esi+0xdc]; lea edi,[esi+0xdc]; push ecx
//         ours: mov eax,[edi+0xdc]; lea esi,[edi+0xdc]; push eax
//   (9 more place(s) like these)
// Tried, do not repeat: doctor --apply (budget 12): no move helped; permuter 300 tries; autosteer (self = this): no
// change.
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// EffectsObject::vfunc_04 (PC 0x005E8C60, 285 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

#include <string.h>

struct Object
{
    void sub_004BF5B0(int);
};

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007D9B90[];
extern "C" char DAT_007D9BB0[];
extern "C" int DAT_00822AF8;
extern "C" int DAT_00825A78;
extern "C" void __stdcall sub_004430D0(int);
extern "C" int __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_00444540(int, int);
extern "C" void __cdecl sub_00462340(int);
extern "C" void __cdecl sub_004623D0(int, int);
extern "C" int __cdecl sub_00465840(int, int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class EffectsObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

void EffectsObject::vfunc_04(int a1)
{
    char local_40[64];
    int r_eax, r_ebx, r_ecx, r_edi, r_edx, r_esi;

    r_ecx = (int)this;
    r_eax = a1;
    r_esi = (int)this;
    sub_004430D0(a1);
    if (*(int*)(r_esi + 168)) {
        r_ecx = *(int*)(r_esi + 220);
        r_edi = r_esi + 220;
        r_eax = sub_00443A00(r_ecx);
        if (r_eax) goto L_60;
        r_eax = *(int*)(r_esi + 168);
        r_eax = sub_00444540(r_eax, 0);
        r_eax = sub_007027CC(r_eax, 0, (int)DAT_007B8C70, (int)DAT_007D9B90, 0);
        r_ecx = r_edi;
        ((Object*)r_ecx)->sub_004BF5B0(r_eax);
    }
L_60:
    if (!*(unsigned char*)(r_esi + 224)) goto L_115;
    r_eax = *(int*)(r_esi + 228);
    r_eax = sub_00444540(r_eax, 0);
    r_eax = sub_007027CC(r_eax, 0, (int)DAT_007B8C70, (int)DAT_007D9BB0, 0);
    r_edi = r_eax;
    if (!r_edi) goto L_115;
    r_esi += 232;
    if (*(int*)r_esi) {
        sub_00462340(r_esi);
    }
    r_edx = *(int*)(r_edi + 44);
    r_eax = *(int*)(r_edi + 40);
    r_eax = sub_00465840(r_eax, r_edx, 1);
    *(int*)r_esi = r_eax;
    r_ecx = DAT_00822AF8;
    r_edx = *(int*)(r_ecx + 64);
    r_edi = *(short*)(r_edx + 56);
    r_ecx = 0;
    if (r_edi <= 0) goto L_107;
    r_edx = *(int*)(r_edx + 48);
    r_ebx = DAT_00825A78;
    do {
        r_esi = (short)((unsigned short)r_ecx);
        r_esi = *(int*)(r_edx + (r_esi * 4));
        if (r_ebx) {
            if (r_esi == r_ebx) goto L_F8;
        }
        r_ecx += 1;
    } while (r_ecx < r_edi);
    goto L_106;
L_F8:
    r_esi += 52;
    r_ecx = 16;
    r_edi = (int)(&local_40);
    memcpy((void*)r_edi, (void*)r_esi, 64);
L_106:
L_107:
    r_edx = (int)(&local_40);
    sub_004623D0(r_eax, r_edx);
L_115:
    ;
}
