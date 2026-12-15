// bin: pc
// va: 0x005A41E0
// verify: --match '?vfunc_42@ExoticsHUD2@@'
// PARKED at 239/263 bytes (/G7; 68 of 82 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. ExoticsHUD2::vfunc_42 (--match 'vfunc_42@ExoticsHUD2').
// Left: block order: the game calls slot 0x9C first and branches, then slot 0xA0; ours the other way round, so the
// vtable loads swap EAX/EDX and the final `mov al,1` exit moves.
// Exact difference (jumps whose targets only shift left out):
//   +0x2D game: (nothing)
//         ours: mov edx,[esi]; mov ecx,esi; call dword ptr [edx+0x9c]; test al,al; ...
//   +0x31 game: call dword ptr [eax+0x9c]; test al,al; jne 0x7c; mov edx,[esi]; ...
//         ours: call dword ptr [eax+0xa0]
//   +0x7C game: mov eax,[esi]
//         ours: mov edx,[esi]
//   (5 more place(s) like these; 11 jump(s) whose targets only shift)
// Tried, do not repeat: doctor --apply (budget 12), permuter 300 tries, autosteer (self = this): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// ExoticsHUD2::vfunc_42 (PC 0x005A41E0, 263 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    bool sub_004F1C80(int);
    bool sub_005A5230();
    bool sub_005A5260(int);
    int sub_005A52B0(int);
    bool sub_005A9840(int);
};

extern "C" char DAT_0074DD50[];
extern "C" int DAT_0080AC04;
extern "C" int DAT_0080ECF4;
extern "C" unsigned char DAT_00822BFC;
extern "C" int DAT_00822C18;
extern "C" int DAT_00827508;
extern "C" int __cdecl sub_0047E690(int);
extern "C" int __cdecl sub_0047E700(int);
extern "C" bool __cdecl sub_004F0690(void);

class ExoticsHUD2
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
    virtual bool vfunc_38();
    virtual bool vfunc_39();
    virtual bool vfunc_40();
    virtual void vfunc_41();
    virtual bool vfunc_42();
    char m_pad04[0x44];
    int m_Field48; // +0x48
};

bool ExoticsHUD2::vfunc_42()
{
    int t7, t8, t13;

    if (!((Object*)DAT_00827508)->sub_005A5260(m_Field48)) goto L_FF;
    if (((Object*)DAT_00827508)->sub_005A5230()) goto L_FF;
    if (!vfunc_39()) {
        if (vfunc_40()) goto L_7C;
        t7 = DAT_0080AC04;
        if (DAT_0080AC04) {
            if (*(unsigned char*)(t7 + 68) & 16) goto L_FF;
            if (*(unsigned char*)(t7 + 72) & 16) goto L_FF;
        }
        t8 = DAT_0080ECF4;
        if (!DAT_0080ECF4) goto L_7C;
        if (*(int*)(t8 + 624)) goto L_FF;
    }
L_7C:
    if (vfunc_38()) {
        if (sub_004F0690()) goto L_FF;
        if (!((Object*)DAT_00822C18)->sub_004F1C80(0)) goto L_FF;
        if (*(unsigned char*)(DAT_00827508 + 88) & 192) goto L_FF;
        t13 = ((Object*)DAT_00827508)->sub_005A52B0(27);
        if (t13) {
            if (((Object*)t13)->sub_005A9840(0)) goto L_FF;
        }
        if (!DAT_00822C18) goto L_DA;
        if (DAT_00822BFC) goto L_FF;
    }
L_DA:
    if (!vfunc_40()) goto L_103;
    if (!sub_0047E700(sub_0047E690((int)DAT_0074DD50))) goto L_103;
L_FF:
    return false;
L_103:
    return true;
}
