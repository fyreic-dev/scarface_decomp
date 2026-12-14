// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDManager2.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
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

