// bin: pc
// va: 0x00535380
// verify: --match '?vfunc_48@AITask_Cower@@'
// PARKED at 249/258 bytes (/G7; 75 of 79 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. AITask_Cower::vfunc_48 (function-local statics, --match
// 'vfunc_48@AITask_Cower').
// Left: `mov ecx,edi` scheduled before `push esi` in the game; and `add edi,0x58` in place (then `xor edi,edi; push
// edi`) where ours uses `lea eax,[edi+0x58]` and EAX.
// Exact difference (jumps whose targets only shift left out):
//   +0xB3 game: mov ecx,edi
//         ours: (nothing)
//   +0xB8 game: (nothing)
//         ours: mov ecx,edi
//   +0xCA game: add edi,0x58
//         ours: lea eax,[edi+0x58]
//   (2 more place(s) like these)
// Tried, do not repeat: static_fix.py (the hand-written guards as statics) 4 -> 249; a clean rewrite with real
// multiple inheritance for the null-checked `this+0x58` conversion: 25 (the 1 kept in EBX is lost).
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// AITask_Cower::vfunc_48 (PC 0x00535380, 258 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 2 object(s) with destructors (reports/eh_frames_pc.json).

struct Object
{
    int sub_0050D6B0();
    int sub_0050F040();
    void sub_005296A0(int, int, int);
    int sub_00529710(int);
    int sub_00529DD0(int, int);
    int sub_00534B40(int, int);
    int sub_00573200();
};

extern "C" char DAT_00743F88[];
extern "C" char DAT_00743FA0[];
extern "C" unsigned char DAT_00824B60;
int __cdecl sub_004920B0(int, int);
int __stdcall sub_005351A0(int, int);

class AITask_Cower
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48(int a1);
};

void AITask_Cower::vfunc_48(int a1)
{
    int local_4, r_eax, r_ebx, r_edi, r_esi, t8;

    r_esi = 0;
    r_ebx = 1;
    r_esi |= -1;
    r_edi = (int)this;
    static int DAT_00824B5C = sub_004920B0((int)DAT_00743FA0, 0);
    static int DAT_00824B58 = sub_004920B0((int)DAT_00743F88, 0);
    r_esi = DAT_00824B5C;
    r_eax = ((Object*)((Object*)r_edi)->sub_0050D6B0())->sub_00573200();
    if (!((unsigned char)r_eax)) {
        r_eax = ((Object*)r_edi)->sub_0050F040();
        if (!((unsigned char)r_eax)) goto L_A5;
    }
    r_esi = DAT_00824B58;
L_A5:
    r_eax = ((Object*)r_edi)->sub_0050F040();
    t8 = r_esi;
    r_esi = a1;
    if ((unsigned char)r_eax) {
        r_eax = ((Object*)r_edi)->sub_00534B40(a1, t8);
    } else {
        r_eax = sub_005351A0(a1, t8);
    }
    r_ebx = r_eax;
    if (r_edi) {
        r_edi += 88;
    } else {
        r_edi = 0;
    }
    r_eax = ((Object*)r_esi)->sub_00529710(((Object*)r_esi)->sub_00529DD0(r_edi, 0));
    ((Object*)r_esi)->sub_005296A0(r_ebx, r_eax, 2);
}
