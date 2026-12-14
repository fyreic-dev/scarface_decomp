// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AIConditionIntervalTimer.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIConditionIntervalTimer::vfunc_04 (0x0052E0C0, 63 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052E0C0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052E0C0.cpp --va 0x0052E0C0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@AIConditionIntervalTimer@@|vfunc_04@AIConditionIntervalTimer@' --size 63

// unit: same source as xb 0x00121D50 (AIConditionIntervalTimer::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AIConditionIntervalTimer::vfunc_04 (Proto 0x001066C0), which was matched first;
// its addresses and names were swapped for this function's.
// AIConditionIntervalTimer::vfunc_04 (Proto 0x00121D50, 71 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0052E0C0
{
    char pad_00[0x2C]; // +0x00
    int field_2C;      // +0x2C
};

struct Field08
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
};

extern "C" Unk_0052E0C0* DAT_0080AC04;

class AIConditionIntervalTimer
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    unsigned char m_Field18; // +0x18
};

int AIConditionIntervalTimer::vfunc_04()
{
    int value = DAT_0080AC04->field_2C;
    if (value != m_Field14) {
        int result = m_Field08->vfunc_04();
        if ((unsigned char)result) {
            if (m_Field18) {
                m_Field0C = m_Field0C + (m_Field10 - value);
            }
            m_Field10 = value;
        }
        m_Field18 = (unsigned char)result;
        m_Field14 = value;
    }
    return m_Field0C <= 0;
}

