// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionWaitForInterval.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionWaitForInterval::vfunc_05 (0x0052C970, 36 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052C970
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052C970.cpp --va 0x0052C970 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@AIActionWaitForInterval@@|vfunc_05@AIActionWaitForInterval@' --size 36

// unit: byte twin of xb 0x00120C30 (AIActionWaitForInterval::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AIActionWaitForInterval::vfunc_06 (Proto 0x00105690), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionWaitForInterval::vfunc_05 (Proto 0x00120C30, 36 bytes)

struct Unk_0052C970 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

extern "C" Unk_0052C970 *DAT_0080AC04;
extern "C" bool __cdecl sub_00401260(void);

class AIActionWaitForInterval {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int AIActionWaitForInterval::vfunc_05() {
    if (sub_00401260() && DAT_0080AC04->unk2C >= m_Field08) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] AIActionWaitForInterval::vfunc_02 (0x0052C9A0, 15 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052C9A0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052C9A0.cpp --va 0x0052C9A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@AIActionWaitForInterval@@|vfunc_02@AIActionWaitForInterval@' --size 15

// Same machine code as AIActionWaitForInterval::vfunc_02 (Proto 0x001056C0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionWaitForInterval::vfunc_02 (Proto 0x0052C9A0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0052C9A0 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

extern "C" Unk_0052C9A0 *DAT_0080AC04;

class AIActionWaitForInterval {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

int AIActionWaitForInterval::vfunc_02() {
    Unk_0052C9A0 *ptr = DAT_0080AC04;
    m_Field08 = ptr->unk2C + m_Field0C;
    return (int)ptr;
}

