// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ButtonEventCondition.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ButtonEventCondition::vfunc_08 (0x0040FCD0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040FCD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040FCD0.cpp --va 0x0040FCD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@ButtonEventCondition@@|vfunc_08@ButtonEventCondition@' --size 25

// Same machine code as UpperBodyAnimStateCondition::vfunc_08 (0x000DD100), which was matched first;
// its addresses and names were swapped for this function's.
// ButtonEventCondition::vfunc_08 (0x0040FCD0, 25 bytes)

extern "C" int DAT_007B9168[];

class ButtonEventCondition {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
};

int ButtonEventCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B9168[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] ButtonEventCondition::vfunc_03 (0x004107D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ButtonEventCondition::vfunc_03 (0x004107D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040FCC0(void);
extern "C" void __cdecl sub_006E9810(int);

class ButtonEventCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ButtonEventCondition* vfunc_03(int a1);
};

ButtonEventCondition* ButtonEventCondition::vfunc_03(int a1)
{
    sub_0040FCC0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

