// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/PrimGroupStreamed.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 6 functions matched (66.67%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PrimGroupStreamed::vfunc_07 (0x006A4770, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: pure3d::PrimGroupStreamed: Always returns 129.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A4770.cpp --va 0x006A4770 --bin pc --match 'vfunc_07@PrimGroupStreamed@pure3d@@|vfunc_07@PrimGroupStreamed@pure3d@'
// bin: pc
// va: 0x006A4770
// what: pure3d::PrimGroupStreamed: Always returns 129.
// how: twin
// unit: byte twin of xb 0x00292A40 (pure3d::PrimGroupStreamed::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::PrimGroupStreamed::vfunc_07 (Proto 0x0024F300), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PrimGroupStreamed::vfunc_07 (Proto 0x00292A40, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class PrimGroupStreamed
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
};

int PrimGroupStreamed::vfunc_07()
{
    return 129;
}

}

// ============================================================================
// [VERIFIED] pure3d::PrimGroupStreamed::vfunc_18 (0x006A4870, 20 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PrimGroupStreamed::vfunc_17 (Proto 0x0024F400), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PrimGroupStreamed::vfunc_18 (Proto 0x006A4870, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field50
{
    void sub_006B74A0(int, int, int);
};

namespace pure3d {

class PrimGroupStreamed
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
    virtual void vfunc_18(int a1);
    char m_pad04[0x4C];
    Field50* m_Field50; // +0x50
};

void PrimGroupStreamed::vfunc_18(int a1)
{
    m_Field50->sub_006B74A0(a1, 0, 0);
}

}

// ============================================================================
// [VERIFIED] pure3d::PrimGroupStreamed::vfunc_17 (0x006A4890, 20 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PrimGroupStreamed::vfunc_17 (Proto 0x0024F400), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PrimGroupStreamed::vfunc_17 (Proto 0x006A4890, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field50
{
    void sub_006B7570(int, int, int);
};

namespace pure3d {

class PrimGroupStreamed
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
    virtual void vfunc_17(int a1);
    char m_pad04[0x4C];
    Field50* m_Field50; // +0x50
};

void PrimGroupStreamed::vfunc_17(int a1)
{
    m_Field50->sub_006B7570(a1, 0, 0);
}

}

// ============================================================================
// [VERIFIED] pure3d::PrimGroupStreamed::vfunc_03 (0x006A6040, 82 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A6040
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A6040.cpp --va 0x006A6040 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@PrimGroupStreamed@pure3d@@|vfunc_03@PrimGroupStreamed@pure3d@' --size 82

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0076C07C[];
extern "C" char DAT_0076C16C[];
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class PrimGroupStreamed
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual PrimGroupStreamed* vfunc_03(int a1);
    void sub_00685FB0();
    char m_pad04[0x34];
    int m_Field38; // +0x38
    char m_pad3C[0x14];
    int m_Field50; // +0x50
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

PrimGroupStreamed* PrimGroupStreamed::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076C16C;
    Release_01(*(Object**)&(m_Field50));
    *(int*)this = (int)DAT_0076C07C;
    Release_01(*(Object**)&(m_Field38));
    sub_00685FB0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

