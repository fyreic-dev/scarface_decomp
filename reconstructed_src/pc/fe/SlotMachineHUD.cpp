// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/SlotMachineHUD.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SlotMachineHUD::vfunc_00 (0x005C12C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// SlotMachineHUD::vfunc_00 (0x005C12C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00828664[];

class SlotMachineHUD
{
public:
    virtual void* vfunc_00();
};

void* SlotMachineHUD::vfunc_00()
{
    return DAT_00828664;
}

// ============================================================================
// [VERIFIED] SlotMachineHUD::vfunc_01 (0x005C1530, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SlotMachineHUD::vfunc_01 (0x005C1530, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C12D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class SlotMachineHUD
{
public:
    virtual void vfunc_00();
    virtual SlotMachineHUD* vfunc_01(int a1);
};

SlotMachineHUD* SlotMachineHUD::vfunc_01(int a1)
{
    sub_005C12D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] SlotMachineHUD::vfunc_29 (0x005C1550, 261 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C1550
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C1550.cpp --va 0x005C1550 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@SlotMachineHUD@@|vfunc_29@SlotMachineHUD@' --size 261

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005C1550 (PC 0x005C1550, 261 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field4C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int, int, int);
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(int);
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
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39(int, int, int);
    void sub_0043FEE0(int);
    int sub_005A6CE0();
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_0073DDFC[];
extern "C" char DAT_0074C928[];
extern "C" char DAT_0074CAA4[];
extern "C" char DAT_007528B0[];
extern "C" char DAT_007528C4[];
extern "C" char DAT_007528D4[];
extern "C" char DAT_007528E0[];
extern "C" char DAT_007528EC[];
extern "C" char DAT_00752908[];
extern "C" char DAT_00752914[];
extern "C" char DAT_0075291C[];
extern "C" char DAT_00752924[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl sub_0043CC30(int);
extern "C" int __cdecl sub_0043CE20(int, int);
extern "C" void __cdecl sub_0049CD30(int, int, int, int);
extern "C" void __cdecl sub_005AF720(void);

class Class_005C1550
{
public:
    void sub_005C1550();
    char m_pad00[0x28];
    int m_Field28; // +0x28
    char m_pad2C[0x4];
    int m_Field30; // +0x30
    int m_Field34; // +0x34
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    int m_Field40; // +0x40
    int m_Field44; // +0x44
    int m_Field48; // +0x48
    Field4C* m_Field4C; // +0x4C
    int m_Field50; // +0x50
};

void Class_005C1550::sub_005C1550()
{
    char buf[8];
    int value;

    sub_005AF720();
    value = sub_00438F20((int)DAT_00752924);
    m_Field34 = value;
    value = sub_00438F20((int)DAT_0075291C);
    m_Field38 = value;
    value = sub_00438F20((int)DAT_00752914);
    m_Field3C = value;
    value = sub_00438F20((int)DAT_00752908);
    m_Field40 = value;
    ((Object*)value)->vfunc_39((int)DAT_007528EC, 0, 0);
    value = sub_00438F20((int)DAT_007528E0);
    m_Field44 = value;
    ((Object*)value)->vfunc_17(0);
    value = sub_00438F20((int)DAT_007528D4);
    m_Field48 = value;
    value = sub_0043CC30((int)DAT_0073DDFC);
    int ptr = sub_0043CE20(96, value);
    value = ptr ? (((Object*)ptr)->sub_005A6CE0()) : 0;
    m_Field4C = (Field4C*)value;
    ((Object*)value)->vfunc_07((int)DAT_007528C4, (int)DAT_0074C928, (int)DAT_0072FC64);
    m_Field4C->vfunc_04(m_Field50);
    value = sub_00438F20((int)DAT_007528B0);
    m_Field30 = value;
    ((Object*)value)->vfunc_17(1);
    ((Object*)((int)(&buf)))->sub_0043FEE0((int)DAT_0074CAA4);
    value = (int)(&buf);
    sub_0049CD30(m_Field28, value, 0, 0);
}

