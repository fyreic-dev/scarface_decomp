// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VarietySlot.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VarietySlot::vfunc_00 (0x004BB7D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VarietySlot::vfunc_00 (0x004BB7D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0081D6DC[];

class VarietySlot
{
public:
    virtual void* vfunc_00();
};

void* VarietySlot::vfunc_00()
{
    return DAT_0081D6DC;
}

// ============================================================================
// [VERIFIED] VarietySlot::vfunc_29 (0x004BB7F0, 65 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004BB7F0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004BB7F0.cpp --va 0x004BB7F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@VarietySlot@@|vfunc_29@VarietySlot@' --size 65

// Same machine code as VarietySlot::vfunc_29 (0x00096520), which was matched first;
// its addresses and names were swapped for this function's.
// VarietySlot::vfunc_29 (0x004BB7F0, 65 bytes)

struct Object {
    int sub_004B9D70(int);
    int sub_004BA080(int, int, int);
    int sub_00673C00();
};

extern "C" int DAT_0081D6A8;
extern "C" int DAT_0081D6AC;
extern "C" Object *__cdecl sub_00443700(void);
extern "C" Object *__cdecl sub_004B9900(void);

class VarietySlot {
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
    int sub_00673C00();
};

void VarietySlot::vfunc_29() {
    Object *ptr = sub_004B9900();
    int value0 = ptr->sub_004B9D70(sub_00443700()->sub_00673C00());
    int value1 = sub_00673C00();
    DAT_0081D6AC = ptr->sub_004BA080(value0, DAT_0081D6A8, value1);
}

// ============================================================================
// [VERIFIED] VarietySlot::vfunc_30 (0x004BB840, 88 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004BB840
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004BB840.cpp --va 0x004BB840 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@VarietySlot@@|vfunc_30@VarietySlot@' --size 88

// Same machine code as VarietySlot::vfunc_30 (0x00096570), which was matched first;
// its addresses and names were swapped for this function's.
// VarietySlot::vfunc_30 (0x004BB840, 88 bytes)

struct Object {
    void sub_004B9D70(int);
    void sub_004BA130(int, int, int);
    int sub_00673C00();
};

extern "C" char DAT_0073C1B0[];
extern "C" int DAT_0081D6A8;
extern "C" int DAT_0081D6AC;
extern "C" int __cdecl sub_00443700(void);
extern "C" int __cdecl sub_004B9900(void);

class VarietySlot {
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
    int sub_00444310(int, int);
};

void VarietySlot::vfunc_30() {
    Object *ptr;
    const char *str;

    ptr = (Object *)sub_004B9900();
    ptr->sub_004B9D70(((Object *)sub_00443700())->sub_00673C00());
    str = (const char *)sub_00444310((int)DAT_0073C1B0, 0);
    if (str && *str) {
        ptr->sub_004BA130(DAT_0081D6A8, DAT_0081D6AC, (int)str);
    }
    DAT_0081D6AC = 0;
}

// ============================================================================
// [VERIFIED] VarietySlot::vfunc_01 (0x004BB8E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VarietySlot::vfunc_01 (0x004BB8E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004BB7E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VarietySlot
{
public:
    virtual void vfunc_00();
    virtual VarietySlot* vfunc_01(int a1);
};

VarietySlot* VarietySlot::vfunc_01(int a1)
{
    sub_004BB7E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

