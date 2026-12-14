// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DrivingRewardsObject.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DrivingRewardsObject::vfunc_04 (0x0063B6A0, 83 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DrivingRewardsObject::vfunc_04 (0x0021C4F0), which was matched first;
// its addresses and names were swapped for this function's.
// DrivingRewardsObject::vfunc_04 (0x0063B6A0, 83 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field108
{
    void sub_004E6AD0();
};

struct Field120
{
    void sub_004E6B10();
};

struct FieldD4
{
    void sub_004E6AF0();
};

struct FieldF0
{
    void sub_005E1BB0();
};

extern "C" void __stdcall sub_004444D0(int);

class DrivingRewardsObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    char m_pad04[0xD0];
    FieldD4 m_FieldD4; // +0xD4
    char m_padD5[0x1B];
    FieldF0 m_FieldF0; // +0xF0
    char m_padF1[0x17];
    Field108 m_Field108; // +0x108
    char m_pad109[0x17];
    Field120 m_Field120; // +0x120
    char m_pad121[0x17];
    Field120 m_Field138; // +0x138
    char m_pad139[0x17];
    Field120 m_Field150; // +0x150
};

void DrivingRewardsObject::vfunc_04(int a1)
{
    sub_004444D0(a1);
    m_FieldD4.sub_004E6AF0();
    m_FieldF0.sub_005E1BB0();
    m_Field108.sub_004E6AD0();
    m_Field120.sub_004E6B10();
    m_Field138.sub_004E6B10();
    m_Field150.sub_004E6B10();
}

// ============================================================================
// [VERIFIED] DrivingRewardsObject::vfunc_00 (0x0063B880, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// DrivingRewardsObject::vfunc_00 (0x0063B880, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082EBD4[];

class DrivingRewardsObject
{
public:
    virtual void* vfunc_00();
};

void* DrivingRewardsObject::vfunc_00()
{
    return DAT_0082EBD4;
}

// ============================================================================
// [VERIFIED] DrivingRewardsObject::vfunc_01 (0x0063BB50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DrivingRewardsObject::vfunc_01 (0x0063BB50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0063B890(void);
extern "C" void __cdecl sub_0043CE70(int);

class DrivingRewardsObject
{
public:
    virtual void vfunc_00();
    virtual DrivingRewardsObject* vfunc_01(int a1);
};

DrivingRewardsObject* DrivingRewardsObject::vfunc_01(int a1)
{
    sub_0063B890();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] DrivingRewardsObject::vfunc_29 (0x0063BE20, 54 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0063BE20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0063BE20.cpp --va 0x0063BE20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@DrivingRewardsObject@@|vfunc_29@DrivingRewardsObject@' --size 54

// DrivingRewardsObject::vfunc_29 (Proto 0x0063BE20, 54 bytes)

struct Field30 {
    int sub_004979A0();
    int sub_004E6DA0();
};

struct Object {
    void sub_004E7170(int, int);
};

extern "C" void __cdecl sub_0063BDC0(int);

class DrivingRewardsObject {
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
};

void DrivingRewardsObject::vfunc_29(int a1) {
    int value;

    if (m_Field30.sub_004979A0()) {
        value = m_Field30.sub_004E6DA0();
        sub_0063BDC0(value);
        ((Object *)value)->sub_004E7170(a1, (int)this);
    }
}

