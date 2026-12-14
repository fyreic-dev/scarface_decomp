// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionRepeatIndefinite.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionRepeatIndefinite::vfunc_01 (0x0052B880, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes a linked object in states zero or two and sets the local flag according to the resulting state, always returning one.
// ============================================================================
// bin: pc
// va: 0x0052B880
// what: Refreshes a linked object in states zero or two and sets the local flag according to the resulting state, always returning one.
// tool: gpt-6-luna
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052B880.cpp --va 0x0052B880 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_0052B880

// unit: same source as xb 0x00120650 (sub_00120650): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as sub_00105760 (Proto 0x00105760), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0052B880 (Proto 0x00120650, 80 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    virtual void vfunc_00();
    virtual int vfunc_01();
    void sub_00529510();
};

class Class_0052B880
{
public:
    int sub_0052B880();
    char m_pad00[0x8];
    Field08* m_Field08; // +0x08
    unsigned char m_Field0C:1;
    unsigned char rest:7; // +0x0C
};

int Class_0052B880::sub_0052B880()
{
    int t1;

    m_Field0C = 0;
    t1 = m_Field08->vfunc_01();
    if (!t1) {
        m_Field08->sub_00529510();
        m_Field0C = 1;
        return 1;
    }
    if (t1 == 2) {
        m_Field08->sub_00529510();
        m_Field0C = (m_Field08->vfunc_01() == 2);
    }
    return 1;
}

// ============================================================================
// [VERIFIED] AIActionRepeatIndefinite::vfunc_03 (0x0052B8D0, 37 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052B8D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052B8D0.cpp --va 0x0052B8D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@AIActionRepeatIndefinite@@|vfunc_03@AIActionRepeatIndefinite@' --size 37

// unit: byte twin of xb 0x0011FC60 (AIActionRepeatIndefinite::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// AIActionRepeatIndefinite::vfunc_03 (0x0011FC60, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_00529510();
    int sub_00529520();
};

class AIActionRepeatIndefinite
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int AIActionRepeatIndefinite::vfunc_03()
{
    if (!(m_Field0C & 1)) {
        if (m_Field08->sub_00529520() == 2) {
            m_Field08->sub_00529510();
        }
    }
    return 1;
}

// ============================================================================
// [VERIFIED] AIActionRepeatIndefinite::vfunc_00 (0x0052BC40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionRepeatIndefinite::vfunc_00 (0x0052BC40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052BC00(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionRepeatIndefinite
{
public:
    virtual AIActionRepeatIndefinite* vfunc_00(int a1);
};

AIActionRepeatIndefinite* AIActionRepeatIndefinite::vfunc_00(int a1)
{
    sub_0052BC00();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

