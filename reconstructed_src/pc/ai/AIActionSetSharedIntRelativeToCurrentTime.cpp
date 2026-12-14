// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionSetSharedIntRelativeToCurrentTime.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionSetSharedIntRelativeToCurrentTime::vfunc_06 (0x0052CAD0, 39 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052CAD0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052CAD0.cpp --va 0x0052CAD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@AIActionSetSharedIntRelativeToCurrentTime@@|vfunc_06@AIActionSetSharedIntRelativeToCurrentTime@' --size 39

// Same machine code as AIActionSetSharedIntRelativeToCurrentTime::vfunc_07 (Proto 0x00105770), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionSetSharedIntRelativeToCurrentTime::vfunc_06 (Proto 0x0052CAD0, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0052CAD0 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

struct Field08 {
    void sub_0052C390(int);
};

struct Field0A {
    int sub_0052C360();
};

extern "C" Unk_0052CAD0 *DAT_0080AC04;

class AIActionSetSharedIntRelativeToCurrentTime {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06();
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
    char m_pad09[0x1];
    Field0A m_Field0A; // +0x0A
};

int AIActionSetSharedIntRelativeToCurrentTime::vfunc_06() {
    int value = DAT_0080AC04->unk2C;
    m_Field08.sub_0052C390(m_Field0A.sub_0052C360() + value);
    return 1;
}

// ============================================================================
// [VERIFIED] AIActionSetSharedIntRelativeToCurrentTime::vfunc_00 (0x0052D4B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionSetSharedIntRelativeToCurrentTime::vfunc_00 (0x0052D4B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052D4D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionSetSharedIntRelativeToCurrentTime
{
public:
    virtual AIActionSetSharedIntRelativeToCurrentTime* vfunc_00(int a1);
};

AIActionSetSharedIntRelativeToCurrentTime* AIActionSetSharedIntRelativeToCurrentTime::vfunc_00(int a1)
{
    sub_0052D4D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

