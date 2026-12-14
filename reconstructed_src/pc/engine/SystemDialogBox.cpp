// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SystemDialogBox.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SystemDialogBox::vfunc_00 (0x005D9D80, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// SystemDialogBox::vfunc_00 (0x005D9D80, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082A21C[];

class SystemDialogBox
{
public:
    virtual void* vfunc_00();
};

void* SystemDialogBox::vfunc_00()
{
    return DAT_0082A21C;
}

// ============================================================================
// [VERIFIED] SystemDialogBox::vfunc_42 (0x005D9E50, 61 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D9E50
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D9E50.cpp --va 0x005D9E50 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_42@SystemDialogBox@@|vfunc_42@SystemDialogBox@' --size 61

// Same machine code as SystemDialogBox::vfunc_42 (0x001C3540), which was matched first;
// its addresses and names were swapped for this function's.
// SystemDialogBox::vfunc_42 (0x005D9E50, 61 bytes)

struct Object {
    bool sub_0055F0B0();
    bool sub_0055F0C0();
    void sub_005609C0(int, int, int, int);
    void sub_00560E90(int);
};

extern "C" int DAT_008251A8;

class SystemDialogBox {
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
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual bool vfunc_42();
};

bool SystemDialogBox::vfunc_42() {
    int value;

    value = DAT_008251A8;
    if (value) {
        if (((Object *)value)->sub_0055F0C0()) {
            ((Object *)value)->sub_00560E90(0);
        }
        if (((Object *)value)->sub_0055F0B0()) {
            ((Object *)value)->sub_005609C0(0, 0, 0, 0);
        }
    }
    return true;
}

// ============================================================================
// [VERIFIED] SystemDialogBox::vfunc_36 (0x005D9ED0, 110 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Starts or stops a sound with a timed transition before updating control state.
// ============================================================================
// bin: pc
// va: 0x005D9ED0
// what: Starts or stops a sound with a timed transition before updating control state.
// how: read
// tool: claude-haiku
// verify: python portal/verify.py reports/to_submit/pc_005D9ED0.cpp --va 0x005D9ED0 --bin pc --match 'sub_005D9ED0' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

extern "C" char DAT_0073E070[];
extern "C" int __cdecl sub_0049BE20(int);
extern "C" void __cdecl sub_0049B6A0(int, int, int, int);
extern "C" void __cdecl sub_0049BF00(int, int, int, int, int);

class Class_005D9ED0
{
public:
    void sub_005D9ED0(int a1, int a2);
    void sub_005A42F0(int, int);
};

void Class_005D9ED0::sub_005D9ED0(int a1, int a2)
{
    int z = 0;
    if ((unsigned char)a1) {
        sub_0049BF00(sub_0049BE20((int)DAT_0073E070), 500, 0, 3, z);
    } else {
        sub_0049B6A0(sub_0049BE20((int)DAT_0073E070), 500, 0, z);
    }
    sub_005A42F0(a1, a2);
}

// ============================================================================
// [VERIFIED] SystemDialogBox::vfunc_01 (0x005DA8E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SystemDialogBox::vfunc_01 (0x005DA8E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005DA610(void);
extern "C" void __cdecl sub_0043CE70(int);

class SystemDialogBox
{
public:
    virtual void vfunc_00();
    virtual SystemDialogBox* vfunc_01(int a1);
};

SystemDialogBox* SystemDialogBox::vfunc_01(int a1)
{
    sub_005DA610();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

