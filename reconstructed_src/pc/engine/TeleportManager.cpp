// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TeleportManager.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TeleportManager::vfunc_00 (0x004F6B00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TeleportManager::vfunc_00 (0x004F6B00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F67D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class TeleportManager
{
public:
    virtual TeleportManager* vfunc_00(int a1);
};

TeleportManager* TeleportManager::vfunc_00(int a1)
{
    sub_004F67D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TeleportManager::vfunc_02 (0x004F7120, 118 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs one of two update paths according to the component's active flags.
// ============================================================================
// bin: pc
// va: 0x004F7120
// what: Runs one of two update paths according to the component's active flags.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_004F7120.cpp --va 0x004F7120 --bin pc --match sub_004F7120@Class_004F7120
extern "C" char DAT_007103B8[];
void __cdecl sub_005E1BB0();

class Class_004F7120
{
public:
    void sub_004F7120(int a1, int a2, int a3);
    void sub_004F6B20();
    void sub_004F6FE0(int);
    char m_pad00[0x90];
    unsigned char m_Field90;
    char m_pad91[0x1];
    unsigned char m_Field92;
};

struct Guard {
    Guard() { ((void (__cdecl*)(int))sub_005E1BB0)(6); }
    ~Guard() { sub_005E1BB0(); }
};

void Class_004F7120::sub_004F7120(int a1, int a2, int a3)
{
    Guard g;
    if (m_Field90 && !m_Field92) {sub_004F6B20();}
    else if(m_Field90) {sub_004F6FE0(a1);}
}

