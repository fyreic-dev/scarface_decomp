// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatDrivingRewardsObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatDrivingRewardsObject::vfunc_04 (0x0063B700, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatDrivingRewardsObject::vfunc_04 (0x0063B700, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0063B6A0(void);

class BoatDrivingRewardsObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void BoatDrivingRewardsObject::vfunc_04()
{
    sub_0063B6A0();
}

// ============================================================================
// [VERIFIED] BoatDrivingRewardsObject::vfunc_00 (0x0063B9C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatDrivingRewardsObject::vfunc_00 (0x0063B9C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082EC00[];

class BoatDrivingRewardsObject
{
public:
    virtual void* vfunc_00();
};

void* BoatDrivingRewardsObject::vfunc_00()
{
    return DAT_0082EC00;
}

// ============================================================================
// [VERIFIED] BoatDrivingRewardsObject::vfunc_01 (0x0063BB70, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// BoatDrivingRewardsObject::vfunc_01 (0x0063BB70, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0063B9D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class BoatDrivingRewardsObject
{
public:
    virtual void vfunc_00();
    virtual BoatDrivingRewardsObject* vfunc_01(int a1);
};

BoatDrivingRewardsObject* BoatDrivingRewardsObject::vfunc_01(int a1)
{
    sub_0063B9D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] BoatDrivingRewardsObject::vfunc_29 (0x0063BE60, 68 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0063BE60
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0063BE60.cpp --va 0x0063BE60 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@BoatDrivingRewardsObject@@|vfunc_29@BoatDrivingRewardsObject@' --size 68

// BoatDrivingRewardsObject::vfunc_29 (0x0063BE60, 68 bytes)

struct Field18C {
    void sub_004E7BB0(int);
};

struct Field30 {
    int sub_004979A0();
    int sub_004E6DA0();
};

struct Object {
    void sub_004E7170(int, int);
};

extern "C" void __cdecl sub_0063BDC0(int);

class BoatDrivingRewardsObject {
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
    virtual void vfunc_29(int a1);
    char m_pad04[0x2C];
    Field30 m_Field30; // +0x30
    char m_pad31[0x15B];
    Field18C m_Field18C; // +0x18C
};

void BoatDrivingRewardsObject::vfunc_29(int a1) {
    int value;

    if (m_Field30.sub_004979A0()) {
        value = m_Field30.sub_004E6DA0();
        sub_0063BDC0(value);
        ((Object *)value)->sub_004E7170(a1, (int)this);
    }
    m_Field18C.sub_004E7BB0(a1);
}

