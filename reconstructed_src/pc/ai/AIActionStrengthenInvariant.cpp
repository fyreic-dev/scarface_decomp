// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionStrengthenInvariant.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionStrengthenInvariant::vfunc_03 (0x0052B9A0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LocomotionAction::vfunc_06 (0x000E5480), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionStrengthenInvariant::vfunc_03 (0x0052B9A0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_00529520();
};

class AIActionStrengthenInvariant
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
};

void AIActionStrengthenInvariant::vfunc_03()
{
    m_Field08->sub_00529520();
}

// ============================================================================
// [VERIFIED] AIActionStrengthenInvariant::vfunc_01 (0x0052BC10, 33 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns a result from one component only when another permits it.
// ============================================================================
// bin: pc
// va: 0x0052BC10
// what: Returns a result from one component only when another permits it.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0052BC10.cpp --va 0x0052BC10 --bin pc --match 'sub_0052BC10'
// unit: byte twin of xb 0x00120500 (sub_00120500): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0052BC10 (0x00120500, 33 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    virtual void vfunc_00();
    virtual void* vfunc_01();
};

struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04();
};

class Class_0052BC10
{
public:
    void* sub_0052BC10();
    char m_pad00[0x8];
    Field08* m_Field08; // +0x08
    Field0C* m_Field0C; // +0x0C
};

void* Class_0052BC10::sub_0052BC10()
{
    void* result=0;
    if(m_Field0C->vfunc_04()) result=m_Field08->vfunc_01();
    return result;
}

// ============================================================================
// [VERIFIED] AIActionStrengthenInvariant::vfunc_00 (0x0052BED0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionStrengthenInvariant::vfunc_00 (0x0052BED0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052BEF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionStrengthenInvariant
{
public:
    virtual AIActionStrengthenInvariant* vfunc_00(int a1);
};

AIActionStrengthenInvariant* AIActionStrengthenInvariant::vfunc_00(int a1)
{
    sub_0052BEF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

