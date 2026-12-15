// bin: pc
// va: 0x00520CC0
// PARKED at 194/207 bytes (/G7; 69 of 77 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. Class_00520CC0 (calls 0x520130 and 0x520900, returns
// bool).
// Left: EBP and EBX swapped: the game keeps the call result in EBP and zero in EBX, ours the other way round, so four
// pushes and one `lea` differ.
// Exact difference (jumps whose targets only shift left out):
//   +0x2A game: mov ebp,eax; mov ecx,ebp; xor ebx,ebx
//         ours: mov ebx,eax; mov ecx,ebx; xor ebp,ebp
//   +0x41 game: push ebp
//         ours: push ebx
//   +0x59 game: push ebx
//         ours: push ebp
//   (2 more place(s) like these)
// Tried, do not repeat: doctor --apply (budget 12), permuter 300 tries, autosteer (self = this and a store through a
// pointer): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// sub_00520CC0 (PC 0x00520CC0, 207 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    bool sub_004063F0();
    int sub_004493F0();
    void sub_0051A430();
    int sub_005731C0();
};

extern "C" char DAT_00741264[];
extern "C" void __cdecl sub_00449390(int, int);
extern "C" bool __cdecl sub_00520130(int, int, int, int, int, int, int);
extern "C" void __stdcall sub_00520670(int);
extern "C" bool __cdecl sub_00520900(int, int, int);

class Class_00520CC0
{
public:
    bool sub_00520CC0(int a1, int a2);
    void sub_00520470(int);
    void sub_00520550();
    void sub_00520820(int);
    char m_pad00[0x5C];
    int m_Field5C; // +0x5C
    char m_pad60[0x21];
    bool m_Field81; // +0x81
};

bool Class_00520CC0::sub_00520CC0(int a1, int a2)
{
    char local_10[16], local_18[8];
    int local_1C, r_ebx, r_edi, t3, t8;

    sub_00520670(3);
    m_Field81 = true;
    ((Object*)((int)(&local_10)))->sub_0051A430();
    r_edi = m_Field5C;
    t3 = ((Object*)r_edi)->sub_005731C0();
    r_ebx = 0;
    if (!((Object*)t3)->sub_004063F0()) goto L_C3;
    sub_00449390((int)(&local_18), t3);
    if (((Object*)((int)(&local_18)))->sub_004493F0() == 2) {
        if (!sub_00520900(r_edi, (int)(&local_18), 0)) goto L_70;
        r_ebx = (int)(&local_18);
    }
L_70:
    t8 = r_ebx;
    r_ebx = a2;
    local_1C = (int)DAT_00741264;
    if (sub_00520130(r_edi, a1, (int)(&local_1C), a2, (int)(&local_10), 12, t8)) {
        sub_00520470((int)(&local_10));
        sub_00520550();
        sub_00520820(a2);
        return true;
    }
L_C3:
    return false;
}
