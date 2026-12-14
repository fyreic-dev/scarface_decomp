// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AIStimulusMonitor.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIStimulusMonitor::vfunc_00 (0x00529380, 18 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00529380
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00529380.cpp --va 0x00529380 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@AIStimulusMonitor@@|vfunc_00@AIStimulusMonitor@' --size 18

// unit: byte twin of xb 0x0011E020 (AIStimulusMonitor::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AIStimulusMonitor::vfunc_00 (Proto 0x00102E50), which was matched first;
// its addresses and names were swapped for this function's.
// AIStimulusMonitor::vfunc_00 (Proto 0x0011E020, 18 bytes)

struct Unk_00529380 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

extern "C" Unk_00529380 *DAT_0080AC04;

class AIStimulusMonitor {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x4];
    int m_Field08;  // +0x08
    bool m_Field0C; // +0x0C
};

int AIStimulusMonitor::vfunc_00(int arg0) {
    Unk_00529380 *result;

    m_Field0C = true;
    result = DAT_0080AC04;
    m_Field08 = result->unk2C;
    return (int)result;
}

// ============================================================================
// [VERIFIED] AIStimulusMonitor::vfunc_02 (0x005293A0, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIStimulusMonitor::vfunc_02 (Proto 0x00102E70), which was matched first;
// its addresses and names were swapped for this function's.
// AIStimulusMonitor::vfunc_02 (Proto 0x005293A0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AIStimulusMonitor
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    char m_pad04[0x4];
    bool m_Field08; // +0x08
};

void AIStimulusMonitor::vfunc_02()
{
    m_Field08 = false;
}

