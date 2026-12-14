// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/EffectsTemplate.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] EffectsTemplate::vfunc_00 (0x00615CF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// EffectsTemplate::vfunc_00 (0x00615CF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082CF24[];

class EffectsTemplate
{
public:
    virtual void* vfunc_00();
};

void* EffectsTemplate::vfunc_00()
{
    return DAT_0082CF24;
}

// ============================================================================
// [VERIFIED] EffectsTemplate::vfunc_11 (0x00615F00, 272 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00615F00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00615F00.cpp --va 0x00615F00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@EffectsTemplate@@|vfunc_11@EffectsTemplate@' --size 272

// unit: same source as xb 0x001FB5B0 (sub_001FB5B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// sub_00615F00 (0x001FB5B0, 266 bytes)

extern "C" void __cdecl sub_00462340(int);
extern "C" void __cdecl sub_004643B0(int, int);

class Class_00615F00 {
  public:
    void sub_00615F00();
    char m_pad00[0x22]; /* off 0x0 */
    bool m_Field22;     /* off 0x22 */
    char m_pad23[0x1D]; /* off 0x23 */
    int m_Field40;      // +0x40
    char m_pad44[0x4];  /* off 0x44 */
    int m_Field48;      // +0x48
    int m_Field4C;      // +0x4C
    int m_Field50;      // +0x50
    int m_Field54;      // +0x54
    int m_Field58;      // +0x58
    int m_Field5C;      // +0x5C
    int m_Field60;      // +0x60
    int m_Field64;      // +0x64
    int m_Field68;      // +0x68
    int m_Field6C;      // +0x6C
    int m_Field70;      // +0x70
    char m_pad74[0x8];  /* off 0x74 */
    int m_Field7C;      // +0x7C
    char m_pad80[0x4];  /* off 0x80 */
    int m_Field84;      // +0x84
};

void Class_00615F00::sub_00615F00() {
    m_Field22 = false;
    if (m_Field60) {
        sub_00462340((int)&m_Field60);
        m_Field60 = 0;
    }
    if (m_Field64) {
        sub_00462340((int)&m_Field64);
        m_Field64 = 0;
    }
    if (m_Field68) {
        sub_00462340((int)&m_Field68);
        m_Field68 = 0;
    }
    if (m_Field6C) {
        sub_00462340((int)&m_Field6C);
        m_Field6C = 0;
    }
    if (m_Field70) {
        sub_00462340((int)&m_Field70);
        m_Field70 = 0;
    }
    if (m_Field4C) {
        sub_004643B0(0, m_Field4C);
    }
    if (m_Field50) {
        sub_004643B0(1, m_Field50);
    }
    if (m_Field54) {
        sub_004643B0(2, m_Field54);
    }
    if (m_Field58) {
        sub_004643B0(3, m_Field58);
    }
    if (m_Field5C) {
        sub_004643B0(4, m_Field5C);
    }
    if (m_Field40) {
        sub_00462340((int)&m_Field7C);
        m_Field7C = 0;
    }
    if (m_Field48) {
        sub_00462340((int)&m_Field84);
        m_Field84 = 0;
    }
}

