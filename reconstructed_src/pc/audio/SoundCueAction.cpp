// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SoundCueAction.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SoundCueAction::vfunc_07 (0x0041A810, 23 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041A810
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041A810.cpp --va 0x0041A810 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@SoundCueAction@@|vfunc_07@SoundCueAction@' --size 23

// unit: same source as xb 0x000E6380 (SoundCueAction::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as SoundCueAction::vfunc_06 (Proto 0x000D3F60), which was matched first;
// its addresses and names were swapped for this function's.
// SoundCueAction::vfunc_07 (Proto 0x000E6380, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_0041EF40();
};

class SoundCueAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual bool vfunc_07(int a1);
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

bool SoundCueAction::vfunc_07(int a1)
{
    if (m_Field0C && m_Field08) {
        m_Field08->sub_0041EF40();
    }
    return true;
}

// ============================================================================
// [VERIFIED] SoundCueAction::vfunc_12 (0x0041A830, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041A830.cpp --va 0x0041A830 --bin pc --match 'vfunc_12@SoundCueAction@@|vfunc_12@SoundCueAction@'
// bin: pc
// va: 0x0041A830
// unit: same source as xb 0x000E63A0 (SoundCueAction::vfunc_12): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as SoundCueAction::vfunc_11 (Proto 0x000D3F80), which was matched first;
// its addresses and names were swapped for this function's.

// SoundCueAction::vfunc_12 (Proto 0x000E63A0, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class SoundCueAction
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
    virtual bool vfunc_12(float a1);
    char m_pad04[0xC];
    float m_Field10; // +0x10
};

bool SoundCueAction::vfunc_12(float a1)
{
    m_Field10 = a1 + m_Field10;
    return true;
}

// ============================================================================
// [VERIFIED] SoundCueAction::vfunc_03 (0x0041ABB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SoundCueAction::vfunc_03 (0x0041ABB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0041A7A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class SoundCueAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SoundCueAction* vfunc_03(int a1);
};

SoundCueAction* SoundCueAction::vfunc_03(int a1)
{
    sub_0041A7A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

