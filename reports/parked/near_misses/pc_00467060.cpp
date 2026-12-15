// bin: pc
// va: 0x00467060
// PARKED at 214/427 bytes (/G7; 127 of 141 instructions in place; 407 bytes built), research swarm study "census,
// first half (T0)", 15 December 2026, re-checked for this archive the same day. A cdecl function with an exception
// frame.
// Left: the exception states: the game keeps the result in a frame slot and sets state 1/2/3 around three objects
// (`mov byte [esp+0x24],1/3`, `mov [esp+0x28],2`), ours has fewer states and a destructor call fewer (407 bytes for
// 427).
// Exact difference (jumps whose targets only shift left out):
//   +0x8 game: push 0x70c936
//        ours: push 0
//   +0xD0 game: mov [esp+0x10],eax; cmp eax,esi; mov byte ptr [esp+0x24],1
//         ours: test eax,eax
//   +0xF3 game: or edi,0xffffffff; lea ecx,[esp+0x14]; mov [esp+0x24],edi; call 0xfffd56d0
//         ours: (nothing)
//   (5 more place(s) like these; 6 jump(s) whose targets only shift)
// Tried, do not repeat: the permuter's best (400 tries, 203 -> 214; this file).
// Next: declare the objects of reports/eh_frames_pc.json's record in their scopes (COMPILER_NOTES research swarm:
// exception frames).
// what:
// tool: Claude Opus 5.5 (research swarm, T0), through the permuter

// sub_00467060 (PC 0x00467060, 427 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 4 object(s) with destructors (reports/eh_frames_pc.json).

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int, int);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    int sub_004675B0(int);
    bool sub_004676E0(int);
    int sub_0046F8E0(int, int, int, int, int);
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730
{
public:
    Class_0043C730(int a1) { sub_0043C710(a1); }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

extern "C" char DAT_007378B0[];
extern "C" int DAT_008111D0;
int __cdecl sub_00465500(int, int);
int __cdecl sub_006E97D0(int);

class Class_00461870
{
public:
    Class_00461870(int);
    char m_pad00[0xC];
};

int __cdecl sub_00467060(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    int local_18, local_4, r_ebp, r_ebx, r_edi, r_esi, t2, t7;

    if (0 <= a5) {
        if (!(a5 < 4)) goto L_19A;
        r_esi = a4;
        local_18 = (int)DAT_007378B0;
        t2 = ((Object*)r_esi)->vfunc_04((int)(&local_18), a1);
        r_ebp = t2;
        if (!r_ebp) {
            return t2;
        }
        r_ebx = 0;
        if (a2) {
            r_ebx = sub_00465500(r_esi, a2);
        }
        r_edi = 0;
        if (a3) {
            r_edi = sub_00465500(r_esi, a3);
        }
        if (((Object*)DAT_008111D0)->sub_004676E0(4)) {
            Class_0043C730 local_14(((Object*)DAT_008111D0)->sub_004675B0(4));
            r_esi = 0;
            t7 = sub_006E97D0(136);
            if (t7) {
                r_esi = ((Object*)t7)->sub_0046F8E0(r_ebp, r_ebx, r_edi, a6, a7);
            }
            r_edi |= -1;
            local_4 = r_edi;
            ((Object*)*(int*)(*(int*)(DAT_008111D0 + 4) + (a5 * 4)))->vfunc_01(r_esi);
            { ((Object*)r_esi)->vfunc_10();
            Class_0043C730 local_10(((Object*)DAT_008111D0)->sub_004675B0(10)); }
            r_esi = (int)(new Class_00461870(r_esi));
            local_4 = r_edi;
            return r_esi;
        }
        return 0;
    }
L_19A:
    return 0;
}
