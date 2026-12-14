// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VarietyObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VarietyObject::vfunc_00 (0x004BB740, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VarietyObject::vfunc_00 (0x004BB740, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0081D6B0[];

class VarietyObject
{
public:
    virtual void* vfunc_00();
};

void* VarietyObject::vfunc_00()
{
    return DAT_0081D6B0;
}

// ============================================================================
// [VERIFIED] VarietyObject::vfunc_32 (0x004BB760, 59 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004BB760
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004BB760.cpp --va 0x004BB760 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@VarietyObject@@|vfunc_32@VarietyObject@' --size 59

// Same machine code as VarietyObject::vfunc_32 (0x000964C0), which was matched first;
// its addresses and names were swapped for this function's.
// VarietyObject::vfunc_32 (0x004BB760, 59 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_004B9D70(int);
    int sub_004BB0F0(int, int);
    int sub_00673C00();
};

extern "C" int DAT_0081D6A8;
extern "C" int __cdecl sub_00443700(void);
extern "C" int __cdecl sub_004B9900(void);

class VarietyObject {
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

void VarietyObject::vfunc_32() {
    int ptr, value;

    ptr = sub_004B9900();
    value = ((Object *)ptr)->sub_004B9D70(((Object *)sub_00443700())->sub_00673C00());
    DAT_0081D6A8 = ((Object *)ptr)->sub_004BB0F0(value, sub_00673C00());
}

// ============================================================================
// [VERIFIED] VarietyObject::vfunc_33 (0x004BB7A0, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VarietyObject::vfunc_33 (0x00096500), which was matched first;
// its addresses and names were swapped for this function's.
// VarietyObject::vfunc_33 (0x004BB7A0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0081D6A8;

class VarietyObject
{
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
    virtual void vfunc_33();
};

void VarietyObject::vfunc_33()
{
    DAT_0081D6A8 = 0;
}

// ============================================================================
// [VERIFIED] VarietyObject::vfunc_01 (0x004BB8C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VarietyObject::vfunc_01 (0x004BB8C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004BB750(void);
extern "C" void __cdecl sub_0043CE70(int);

class VarietyObject
{
public:
    virtual void vfunc_00();
    virtual VarietyObject* vfunc_01(int a1);
};

VarietyObject* VarietyObject::vfunc_01(int a1)
{
    sub_004BB750();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

