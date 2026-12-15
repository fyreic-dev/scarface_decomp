// bin: pc
// va: 0x00501FE0
// PARKED at 223/259 bytes (/G7; 84 of 85 instructions in place; 261 bytes built), research swarm study "census,
// second half (T1)", 15 December 2026, re-checked for this archive the same day. Class_00501FE0 (returns int; calls
// 0x444310 and 0x51CD80).
// Left: one call result: the game pushes it at once (`push eax` at +0xDE), ours keeps it in EDI and pushes it later
// (`mov edi,eax` ... `push edi`): 261 bytes for 259, so the tail shifts by 2.
// Exact difference (jumps whose targets only shift left out):
//   +0xDE game: push eax
//         ours: mov edi,eax
//   +0xEE game: (nothing)
//         ours: push edi
//   (2 jump(s) whose targets only shift)
// Tried, do not repeat: doctor --apply (budget 12), permuter 300 tries, autosteer (self = this): no change.
// Next: the call written inside the argument list of the call that uses it (COMPILER_NOTES rule on nested calls and
// named locals).
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// sub_00501FE0 (PC 0x00501FE0, 259 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00444310(int, int);
    int sub_0051CD80(int, int);
    void sub_00572750(int);
    void sub_00572770(int);
    int sub_005729B0();
    void sub_005FCF50(int, int, int, int, int, int, int);
    void sub_0060D3C0(int);
    int sub_0060D730();
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_0073EDB4[];
extern "C" char DAT_0073EDC4[];
extern "C" int DAT_00823A20;
extern "C" int __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_005FCEF0(void);
extern "C" int __cdecl sub_006DC230(int, int);
extern "C" void __cdecl sub_006DF640(int, int, int);

class Class_00501FE0
{
public:
    int sub_00501FE0(int a1, int a2, int a3);
    int sub_004FFC10(int, int);
    char m_pad00[0x84];
    int m_Field84; // +0x84
    char m_pad88[0x4D9];
    unsigned char m_Field561; // +0x561
};

int Class_00501FE0::sub_00501FE0(int a1, int a2, int a3)
{
    char local_80[128];
    int r_eax, r_ebx, r_edi, r_esi, t3, t15;

    r_esi = a1;
    r_eax = *(int*)(r_esi + 208);
    r_ebx = 0;
    r_edi = *(int*)r_esi;
    if (r_eax) {
        r_ebx = *(int*)(r_eax + 16);
        r_eax = ((Object*)*(int*)(r_esi + 212))->sub_00444310((int)DAT_0073EDC4, 0);
        t3 = r_eax;
        r_eax = (int)(&local_80);
        sub_006DF640(r_eax, t3, 128);
    }
    ((Object*)a3)->sub_0060D3C0(r_edi);
    if ((unsigned int)r_ebx > (unsigned int)0) {
        r_eax = *(int*)(r_edi + 12);
        r_eax = sub_006DC230((int)DAT_0073EDB4, r_eax);
        ((Object*)sub_005FCEF0())->sub_005FCF50(r_eax, r_esi + 8, r_esi + 32, (int)(&local_80), (int)DAT_0072FC64, 0, -1);
        ((Object*)r_edi)->sub_00572770(r_ebx);
    }
    if (!m_Field561) {
        r_eax = ((Object*)r_edi)->sub_005729B0();
        if ((unsigned char)r_eax) goto L_B3;
        ((Object*)r_edi)->sub_00572750(0);
    }
L_B3:
    r_eax = sub_004FFC10(r_esi, a2);
    r_esi = *(int*)(r_esi + 208);
    if (r_esi) {
        r_eax = ((Object*)r_esi)->sub_0060D730();
        if (!r_eax) goto L_F6;
        r_esi = DAT_00823A20;
        t15 = r_eax;
        r_eax = m_Field84;
        r_eax = sub_00443A00(r_eax);
        r_eax = ((Object*)r_esi)->sub_0051CD80(r_eax, t15);
    }
L_F6:
    return r_eax;
}
