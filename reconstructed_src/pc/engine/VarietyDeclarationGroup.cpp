// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VarietyDeclarationGroup.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VarietyDeclarationGroup::vfunc_00 (0x004BB6E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VarietyDeclarationGroup::vfunc_00 (0x004BB6E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0081D708[];

class VarietyDeclarationGroup
{
public:
    virtual void* vfunc_00();
};

void* VarietyDeclarationGroup::vfunc_00()
{
    return DAT_0081D708;
}

// ============================================================================
// [VERIFIED] VarietyDeclarationGroup::vfunc_32 (0x004BB700, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004BB700
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004BB700.cpp --va 0x004BB700 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@VarietyDeclarationGroup@@|vfunc_32@VarietyDeclarationGroup@' --size 29

// Same machine code as VarietyDeclarationGroup::vfunc_32 (0x00096490), which was matched first;
// its addresses and names were swapped for this function's.
// VarietyDeclarationGroup::vfunc_32 (0x004BB700, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004BB2C0(int);
};

extern "C" int __cdecl sub_004B9900(void);

class VarietyDeclarationGroup {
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
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    int sub_00673C00();
};

void VarietyDeclarationGroup::vfunc_32() {
    int value;

    value = sub_004B9900();
    ((Object *)value)->sub_004BB2C0(sub_00673C00());
}

// ============================================================================
// [VERIFIED] VarietyDeclarationGroup::vfunc_01 (0x004BB8A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VarietyDeclarationGroup::vfunc_01 (0x004BB8A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004BB6F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VarietyDeclarationGroup
{
public:
    virtual void vfunc_00();
    virtual VarietyDeclarationGroup* vfunc_01(int a1);
};

VarietyDeclarationGroup* VarietyDeclarationGroup::vfunc_01(int a1)
{
    sub_004BB6F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

