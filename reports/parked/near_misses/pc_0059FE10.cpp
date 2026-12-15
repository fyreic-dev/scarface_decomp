// bin: pc
// va: 0x0059FE10
// verify: --match '?vfunc_29@FightBettingHUD@@'
// PARKED at 394/479 bytes (/G7; 127 of 129 instructions in place; 476 bytes built), research swarm study "census,
// second half (T1)", 15 December 2026, re-checked for this archive the same day. FightBettingHUD::vfunc_29 (--match
// 'vfunc_29@FightBettingHUD').
// Left: one argument: the game has `lea ecx,[esi+0x2c]` and pushes the string 0x73DDFC where ours pushes 0 (476 bytes
// for 479), so everything after +0x189 shifts by 3.
// Exact difference (jumps whose targets only shift left out):
//   +0x189 game: lea ecx,[esi+0x2c]
//          ours: (nothing)
//   +0x193 game: push 0x73ddfc
//          ours: push 0
//   (2 jump(s) whose targets only shift)
// Tried, do not repeat: doctor --apply (budget 12), permuter 300 tries, autosteer (15 variants): no change.
// Next: read the call at +0x193 from the game: a member call on `this+0x2C` with the text at 0x73DDFC.
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// FightBettingHUD::vfunc_29 (PC 0x0059FE10, 479 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field158
{
    void sub_005C4700(int);
};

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
    int sub_005C45F0();
    void sub_005C4670(int, int, int);
};

extern "C" char DAT_0073DDFC[];
extern "C" char DAT_0074C934[];
extern "C" char DAT_0074D208[];
extern "C" char DAT_0074D228[];
extern "C" char DAT_0074D23C[];
extern "C" char DAT_0074D254[];
extern "C" char DAT_0074D268[];
extern "C" char DAT_0074D280[];
extern "C" char DAT_0074D298[];
extern "C" char DAT_0074D2AC[];
extern "C" char DAT_0074D2C0[];
extern "C" char DAT_0074D2D0[];
extern "C" char DAT_0074D2E0[];
extern "C" char DAT_0074D2FC[];
extern "C" char DAT_0074D318[];
extern "C" char DAT_0074D334[];
extern "C" char DAT_0074D350[];
extern "C" char DAT_0074D36C[];
extern "C" char DAT_0074D384[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl sub_0043CC30(int);
extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);
extern "C" int __cdecl sub_004C05C0(int);
extern "C" int __cdecl sub_004C0D70(int, int);
extern "C" void __cdecl sub_005AF720(void);

class FightBettingHUD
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
    char m_pad04[0x24];
    int m_Field28; // +0x28
    int m_Field2C; // +0x2C
    char m_pad30[0x128];
    Field158* m_Field158; // +0x158
    int m_Field15C; // +0x15C
    int m_Field160; // +0x160
    int m_Field164; // +0x164
    int m_Field168; // +0x168
    int m_Field16C; // +0x16C
    int m_Field170; // +0x170
    char m_pad174[0x8];
    int m_Field17C; // +0x17C
    char m_pad180[0x4];
    int m_Field184; // +0x184
    int m_Field188; // +0x188
    int m_Field18C; // +0x18C
    int m_Field190; // +0x190
    int m_Field194; // +0x194
    int m_Field198; // +0x198
    int m_Field19C; // +0x19C
    int m_Field1A0; // +0x1A0
};

void FightBettingHUD::vfunc_29()
{
    int local_4, r_eax, r_ebp, r_ebx, r_edi;

    sub_005AF720();
    r_eax = sub_00438F20((int)DAT_0074D384);
    m_Field160 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D36C);
    m_Field164 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D350);
    m_Field168 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D334);
    m_Field16C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D318);
    m_Field170 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D2FC);
    m_Field194 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D2E0);
    m_Field198 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D2D0);
    m_Field184 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D2C0);
    m_Field188 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D2AC);
    m_Field18C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D298);
    m_Field190 = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D280);
    m_Field19C = r_eax;
    r_eax = sub_00438F20((int)DAT_0074D268);
    m_Field1A0 = r_eax;
    r_ebx = 1;
    r_edi = (int)(&m_Field17C);
    r_ebp = 2;
    do {
        r_eax = sub_00438F20(sub_004C0D70((int)DAT_0074D254, r_ebx));
        *(int*)(r_edi + -8) = r_eax;
        r_eax = sub_00438F20(sub_004C0D70((int)DAT_0074D23C, r_ebx));
        *(int*)r_edi = r_eax;
        r_edi += 4;
        r_ebx += 1;
        r_ebp -= 1;
    } while (r_ebp);
    r_eax = sub_00438F20((int)DAT_0074D228);
    m_Field15C = r_eax;
    ((Object*)r_eax)->vfunc_17(1);
    sub_004922D0((int)DAT_0074D208, 0, 0, 0, -1);
    local_4 = 25000;
    r_eax = sub_004C05C0(sub_004922D0((int)DAT_0074C934, 0, 0, 0, -1));
    if ((unsigned char)r_eax) {
        local_4 = 0x3D090;
    }
    r_eax = m_Field2C;
    ((void (__stdcall*)(float))*(int*)(r_eax + 16))((float)local_4);
    int mem1 = sub_0043CE20(76, sub_0043CC30((int)DAT_0073DDFC));
    r_eax = mem1 ? (((Object*)mem1)->sub_005C45F0()) : 0;
    m_Field158 = (Field158*)r_eax;
    ((Object*)r_eax)->sub_005C4670(1, 1, 0);
    m_Field158->sub_005C4700((int)(&m_Field28));
}
