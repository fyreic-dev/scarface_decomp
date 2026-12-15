// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDManager2.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDManager2::vfunc_01 (0x005A5480, 177 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards the input to every nonnull primary child and, when enabled, every secondary child, then returns 4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A5480.cpp --va 0x005A5480 --bin pc --match sub_005A5480@Owner
// bin: pc
// what: Forwards the input to every nonnull primary child and, when enabled, every secondary child, then returns 4.
// va: 0x005A5480
// tool: gpt-6.1-sol
// how: read

#define VS(n) virtual void s##n();
class Elem {
public:
VS(0) VS(1) VS(2) VS(3) VS(4) VS(5) VS(6) VS(7) VS(8) VS(9)
VS(10) VS(11) VS(12) VS(13) VS(14) VS(15) VS(16) VS(17) VS(18) VS(19)
VS(20) VS(21) VS(22) VS(23) VS(24) VS(25) VS(26) VS(27) VS(28) VS(29)
VS(30) VS(31)
    virtual void s32(int a);
};

void __cdecl sub_005E1BB0(...);

class Guard {
public:
    Guard() { sub_005E1BB0(6); }
    ~Guard() { sub_005E1BB0(); }
};

class Owner {
public:
    char pad0[8];
    Elem** begin2;
    Elem** end2;
    char pad1[0x18 - 0x10];
    Elem** begin1;
    Elem** end1;
    char pad2[0x58 - 0x20];
    unsigned char flags;
    int sub_005A5480(int a1, int a2);
};

int Owner::sub_005A5480(int a1, int a2)
{
    {
        Guard g;
        int n = (int)(end1 - begin1);
        for (int i = 0; i < n; i++) {
            Elem* e = begin1[i];
            if (e) e->s32(a1);
        }
        if (flags & 1) {
            int m = (int)(end2 - begin2);
            for (int i = 0; i < m; i++) {
                Elem* e = begin2[i];
                if (e) e->s32(a1);
            }
        }
    }
    return 4;
}

// ============================================================================
// [VERIFIED] HUDManager2::vfunc_00 (0x005A6A20, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes whether the argument equals one to a related object when the message code matches a fixed value.
// ============================================================================
// bin: pc
// va: 0x005A6A20
// what: Passes whether the argument equals one to a related object when the message code matches a fixed value.
// tool: claude-haiku
class Other_005A6A20
{
public:
    void sub_005A6470(bool flag);
};

class Arg_005A6A20
{
public:
    char m_pad00[8];
    int m_08;
};

class Class_005A6A20
{
public:
    void sub_005A6A20(int a1, Arg_005A6A20* b);
    char m_pad00[4];
};

void Class_005A6A20::sub_005A6A20(int a1, Arg_005A6A20* b)
{
    if (a1 == 0x79) {
        Other_005A6A20* o = (Other_005A6A20*)((char*)this - 4);
        o->sub_005A6470(b->m_08 == 1);
    }
}

// ============================================================================
// [VERIFIED] HUDManager2::vfunc_00 (0x005A6A70, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDManager2::vfunc_00 (0x005A6A70, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A6680(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDManager2
{
public:
    virtual HUDManager2* vfunc_00(int a1);
};

HUDManager2* HUDManager2::vfunc_00(int a1)
{
    sub_005A6680();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] HUDManager2::vfunc_02 (0x005A6A90, 300 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Closes an active modal when required and forwards an update to HUD object lists according to the current game state.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A6A90.cpp --va 0x005A6A90 --bin pc --match sub_005A6A90@HUDManager2
// bin: pc
// what: Closes an active modal when required and forwards an update to HUD object lists according to the current game state.
// va: 0x005A6A90
// tool: gpt-6.1-sol
// how: read

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005A6A90 (PC 0x005A6A90, 300 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Object {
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
    virtual void vfunc_32(int);
    virtual void vfunc_33(int, int, int);
    virtual void vfunc_34();
    virtual void vfunc_35(bool,bool,bool);
    virtual void vfunc_36(bool,bool);
    bool sub_004F0F80();
    bool sub_004F0FF0();
};

extern "C" bool DAT_00822C14;
int __cdecl sub_004F1010(void);
void __cdecl sub_005E1BB0(...);

class Class_005E1BB0 {
  public:
    Class_005E1BB0(int a1) {
        sub_005E1BB0(a1);
    }
    ~Class_005E1BB0() {
        sub_005E1BB0();
    }
    char m_pad00[0x4];
};

class HUDManager2 {
  public:
    void sub_005A6A90(int a1, int a2, int a3);
    int sub_005A52B0(int);
    void ToggleModal(int,float);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    char m_pad10[0x8];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
    char m_pad20[0x28];
    int m_Field48;           // +0x48
    int m_Field4C;           // +0x4C
    char m_pad50[0x8];
    unsigned char m_Field58; // +0x58
};

void HUDManager2::sub_005A6A90(int a1, int a2, int a3) {
    int count, index, value, ptr;
    Class_005E1BB0 scope(6);
    if (m_Field58 & 128) {
        value = m_Field48;
        if (value != -1) {
            ToggleModal(value,-1.f);
        } else if (m_Field4C != -1) {
            ptr = sub_005A52B0(m_Field4C);
            m_Field58 &= 127;
            m_Field4C = -1;
            ((Object *)ptr)->vfunc_35(true,true,true);
            ((Object *)ptr)->vfunc_36(1, 1);
        }
    }
    count = (m_Field0C - m_Field08) >> 2;
    index = sub_004F1010();
    if (((Object *)index)->sub_004F0F80() || *(bool *)((char *)index + 0x32) || ((Object *)index)->sub_004F0FF0() ||
        DAT_00822C14 != ((unsigned char)0)) {
        index = 0;
        if (count > 0) {
            do {
                value = *(int *)(m_Field08 + (index * 4));
                if (value) {
                    ((Object *)value)->vfunc_32(a1);
                }
                index += 1;
            } while (index < count);
        }
    }
    count = (m_Field1C - m_Field18) >> 2;
    index = 0;
    if (count > 0) {
        do {
            value = *(int *)(m_Field18 + (index * 4));
            if (value) {
                ((Object *)value)->vfunc_32(a1);
            }
            index += 1;
        } while (index < count);
    }
}

