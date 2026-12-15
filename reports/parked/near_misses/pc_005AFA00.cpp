// bin: pc
// va: 0x005AFA00
// PARKED at 223/235 bytes (/G7; 71 of 75 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. Class_005AFA00 (calls through the object at +0x84).
// Left: `mov ecx,[esi+0x84]; mov eax,[ecx]` in the game, `mov eax,[esi+0x84]; mov eax,[eax]` here; and a `push 0`
// placed before a `jne` in the game, after it here (with `mov edx,[ecx]` after the join).
// Exact difference (jumps whose targets only shift left out):
//   +0x91 game: mov ecx,[esi+0x84]; mov eax,[ecx]
//         ours: mov eax,[esi+0x84]; mov eax,[eax]
//   +0xC9 game: push 0
//         ours: (nothing)
//   +0xCF game: (nothing)
//         ours: push 0
//   (2 more place(s) like these; 1 jump(s) whose targets only shift)
// Tried, do not repeat: doctor --apply (budget 12), permuter 300 tries, autosteer (self = this): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// sub_005AFA00 (PC 0x005AFA00, 235 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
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
    virtual void vfunc_17(int);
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
    virtual void vfunc_39(int, int, int);
};

extern "C" char DAT_0074F990[];
extern "C" char DAT_0074F9A8[];
extern "C" char DAT_0074F9C8[];
extern "C" char DAT_0074F9E0[];

class Class_005AFA00
{
public:
    void sub_005AFA00();
    char m_pad00[0x68];
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
    char m_pad90[0x10];
    unsigned char m_FieldA0; // +0xA0
};

void Class_005AFA00::sub_005AFA00()
{
    int r_eax, r_ecx;

    r_ecx = (int)this;
    r_ecx = m_Field8C;
    ((Object*)r_ecx)->vfunc_17(0);
    r_ecx = m_Field6C;
    ((Object*)r_ecx)->vfunc_17(0);
    r_ecx = m_Field70;
    ((Object*)r_ecx)->vfunc_17(0);
    r_ecx = m_Field74;
    ((Object*)r_ecx)->vfunc_17(0);
    r_ecx = m_Field78;
    ((Object*)r_ecx)->vfunc_17(0);
    r_ecx = m_Field7C;
    ((Object*)r_ecx)->vfunc_17(0);
    r_ecx = m_Field80;
    if (!(m_FieldA0 & 16)) {
        ((Object*)r_ecx)->vfunc_39((int)DAT_0074F9E0, 0, 0);
    } else {
        ((Object*)r_ecx)->vfunc_17(0);
        r_ecx = m_Field8C;
        ((Object*)r_ecx)->vfunc_17(1);
        r_ecx = m_Field68;
        ((Object*)r_ecx)->vfunc_39((int)DAT_0074F9C8, 0, 0);
    }
    r_ecx = m_Field84;
    r_eax = *(int*)r_ecx;
    if (!(m_FieldA0 & 2)) {
        ((void (__stdcall*)(int, int, int))*(int*)(r_eax + 156))((int)DAT_0074F9A8, 0, 0);
        r_ecx = m_Field84;
        ((Object*)r_ecx)->vfunc_17(1);
    } else {
        ((void (__stdcall*)(int))*(int*)(r_eax + 68))(0);
    }
    r_ecx = m_Field88;
    if (!(m_FieldA0 & 4)) {
        ((Object*)r_ecx)->vfunc_39((int)DAT_0074F990, 0, 0);
        r_ecx = m_Field88;
    }
    ((Object*)r_ecx)->vfunc_17(1);
}
