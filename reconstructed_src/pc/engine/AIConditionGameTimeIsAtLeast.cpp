// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AIConditionGameTimeIsAtLeast.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIConditionGameTimeIsAtLeast::vfunc_04 (0x0052DAC0, 28 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052DAC0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052DAC0.cpp --va 0x0052DAC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@AIConditionGameTimeIsAtLeast@@|vfunc_04@AIConditionGameTimeIsAtLeast@' --size 28

// Same machine code as AIConditionGameTimeIsAtLeast::vfunc_04 (Proto 0x001062A0), which was matched first;
// its addresses and names were swapped for this function's.
// AIConditionGameTimeIsAtLeast::vfunc_04 (Proto 0x0052DAC0, 28 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0052DAC0 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

struct Object {
    int sub_0052C360();
};

extern "C" Unk_0052DAC0 *DAT_0080AC04;

class AIConditionGameTimeIsAtLeast {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual bool vfunc_04();
};

bool AIConditionGameTimeIsAtLeast::vfunc_04() {
    int value = DAT_0080AC04->unk2C;
    return value >= ((Object *)(int)this + 8)->sub_0052C360();
}

// ============================================================================
// [VERIFIED] AIConditionGameTimeIsAtLeast::vfunc_03 (0x0052E300, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIConditionGameTimeIsAtLeast::vfunc_03 (0x0052E300, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052E320(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIConditionGameTimeIsAtLeast
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual AIConditionGameTimeIsAtLeast* vfunc_03(int a1);
};

AIConditionGameTimeIsAtLeast* AIConditionGameTimeIsAtLeast::vfunc_03(int a1)
{
    sub_0052E320();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

