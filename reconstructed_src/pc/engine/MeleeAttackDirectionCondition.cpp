// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MeleeAttackDirectionCondition.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MeleeAttackDirectionCondition::vfunc_08 (0x0040F510, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040F510
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F510.cpp --va 0x0040F510 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@MeleeAttackDirectionCondition@@|vfunc_08@MeleeAttackDirectionCondition@' --size 25

// MeleeAttackDirectionCondition::vfunc_08 (0x0040F510, 25 bytes)

extern "C" int DAT_007B90B4[];

class MeleeAttackDirectionCondition {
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

int MeleeAttackDirectionCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B90B4[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] MeleeAttackDirectionCondition::vfunc_03 (0x0040FFC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeAttackDirectionCondition::vfunc_03 (0x0040FFC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F500(void);
extern "C" void __cdecl sub_006E9810(int);

class MeleeAttackDirectionCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual MeleeAttackDirectionCondition* vfunc_03(int a1);
};

MeleeAttackDirectionCondition* MeleeAttackDirectionCondition::vfunc_03(int a1)
{
    sub_0040F500();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

