// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CarAITask_CallForCar.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CarAITask_CallForCar::vfunc_00 (0x005547F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_CallForCar::vfunc_00 (0x005547F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824F58[];

class CarAITask_CallForCar
{
public:
    virtual void* vfunc_00();
};

void* CarAITask_CallForCar::vfunc_00()
{
    return DAT_00824F58;
}

// ============================================================================
// [VERIFIED] CarAITask_CallForCar::vfunc_30 (0x00554A00, 60 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00554A00
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00554A00.cpp --va 0x00554A00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@CarAITask_CallForCar@@|vfunc_30@CarAITask_CallForCar@' --size 60

// unit: same source as xb 0x001461C0 (CarAITask_CallForCar::vfunc_30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CarAITask_CallForCar::vfunc_30 (0x001461C0, 67 bytes)

struct Unk_00554A00 {
    char pad_00[0xB8];    /* off 0x0 */
    int unkB8;            /* off 0xB8 */
    int unkBC;            /* off 0xBC */
    char pad_C0[0x4];     /* off 0xC0 */
    bool unkC4;           /* off 0xC4 */
    char pad_C5[0xAC];    /* off 0xC5 */
    unsigned char unk171; /* off 0x171 */

    void sub_0054C210(int);
};

extern "C" Unk_00554A00 *__cdecl sub_00443A00(int);

class CarAITask_CallForCar {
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
    char m_pad04[0x24];
    int m_Field28; // +0x28
};

void CarAITask_CallForCar::vfunc_30() {
    Unk_00554A00 *ptr = sub_00443A00(m_Field28);

    ptr->sub_0054C210(2);
    ptr->unk171 |= 8;
    ptr->unkB8 = -1;
    ptr->unkBC = 0;
    ptr->unkC4 = true;
}

// ============================================================================
// [VERIFIED] CarAITask_CallForCar::vfunc_31 (0x00554A40, 26 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00554A40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00554A40.cpp --va 0x00554A40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@CarAITask_CallForCar@@|vfunc_31@CarAITask_CallForCar@' --size 26

// Same machine code as CarAITask_CallForCar::vfunc_31 (0x00146210), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_CallForCar::vfunc_31 (0x00554A40, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_0054C210(int);
};

extern "C" int __cdecl sub_00443A00(int);

class CarAITask_CallForCar {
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
    char m_pad04[0x24];
    int m_Field28; // +0x28
};

void CarAITask_CallForCar::vfunc_31() {
    int value;

    value = sub_00443A00(m_Field28);
    if (value) {
        ((Object *)value)->sub_0054C210(1);
    }
}

// ============================================================================
// [VERIFIED] CarAITask_CallForCar::vfunc_01 (0x00555570, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CarAITask_CallForCar::vfunc_01 (0x00555570, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00554800(void);
extern "C" void __cdecl sub_0043CE70(int);

class CarAITask_CallForCar
{
public:
    virtual void vfunc_00();
    virtual CarAITask_CallForCar* vfunc_01(int a1);
};

CarAITask_CallForCar* CarAITask_CallForCar::vfunc_01(int a1)
{
    sub_00554800();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

