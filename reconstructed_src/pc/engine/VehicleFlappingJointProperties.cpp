// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleFlappingJointProperties.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleFlappingJointProperties::vfunc_00 (0x0062B210, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleFlappingJointProperties::vfunc_00 (0x0062B210, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DA04[];

class VehicleFlappingJointProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleFlappingJointProperties::vfunc_00()
{
    return DAT_0082DA04;
}

// ============================================================================
// [VERIFIED] VehicleFlappingJointProperties::vfunc_01 (0x0062BB90, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleFlappingJointProperties::vfunc_01 (0x0062BB90, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B200(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleFlappingJointProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleFlappingJointProperties* vfunc_01(int a1);
};

VehicleFlappingJointProperties* VehicleFlappingJointProperties::vfunc_01(int a1)
{
    sub_0062B200();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleFlappingJointProperties::vfunc_04 (0x0062BBB0, 179 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves a stored key and passes the referenced object's data or null to a member.
// ============================================================================
// bin: pc
// va: 0x0062BBB0
// what: Resolves a stored key and passes the referenced object's data or null to a member.
// how: read
// tool: gpt-6.1-sol
struct Field20 {
    int value;
    void sub_004CD930(int);
};

struct Field3C {
    int value;
    void sub_004BF5B0(int);
};

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007E9078[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" void __stdcall sub_004444D0(int);
extern "C" int __cdecl sub_004447B0(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Class_0062BBB0 {
  public:
    void sub_0062BBB0(int a1);
    char m_pad00[0x20];
    Field20 m_Field20; // +0x20
    char m_pad24[8];
    int m_Field2C; // +0x2C
    char m_pad30[0x4];
    int m_Field34;     // +0x34
    int m_Field38;     // +0x38
    Field3C m_Field3C; // +0x3C
};

void Class_0062BBB0::sub_0062BBB0(int a1) {
    int value, value2, value3;

    sub_004444D0(a1);
    value = 0;
    value2 = 0;
    value3 = m_Field38;
    if (m_Field38) {
        value3 = sub_004447B0(value3);
        int value4 = sub_007027CC(value3, 0, (int)DAT_007B8C70, (int)DAT_007E9078, 0);
        m_Field3C.sub_004BF5B0(value4);
        if (sub_00443A00(m_Field3C.value)) {
            value = sub_00443A00(m_Field3C.value);
            value += 32;
            value2 = sub_00443A00(m_Field3C.value);
            value2 += 60;
        }
    }
    m_Field2C = value2;
    m_Field20.value = value;
    if (sub_00443A00(m_Field34)) {
        m_Field20.sub_004CD930(sub_00443A00(m_Field34) + 52);
        return;
    }
    m_Field20.sub_004CD930(0);
}

// ============================================================================
// [VERIFIED] VehicleFlappingJointProperties::vfunc_29 (0x0062BC70, 62 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VehicleFlappingJointProperties::vfunc_27 (Proto 0x001D27B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleFlappingJointProperties::vfunc_29 (Proto 0x0062BC70, 62 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
{
    void sub_004CD930(int);
};

struct Field34
{
    void sub_004BF5B0(int);
};

extern "C" int __cdecl sub_00443A00(int);

class VehicleFlappingJointProperties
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
    virtual void vfunc_29(int a1);
    char m_pad04[0x1C];
    Field20 m_Field20; // +0x20
    char m_pad21[0x13];
    Field34 m_Field34; // +0x34
};

void VehicleFlappingJointProperties::vfunc_29(int a1)
{
    m_Field34.sub_004BF5B0(a1);
    if (sub_00443A00(*(int*)((char*)this + 0x34))) {
        m_Field20.sub_004CD930(sub_00443A00(*(int*)((char*)this + 0x34)) + 52);
    }
}

// ============================================================================
// [VERIFIED] VehicleFlappingJointProperties::vfunc_30 (0x0062BCB0, 25 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VehicleFlappingJointProperties::vfunc_28 (Proto 0x001D27F0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleFlappingJointProperties::vfunc_30 (Proto 0x0062BCB0, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
{
    void sub_004CD930(int);
};

struct Field34
{
    void sub_004BF5B0(int);
};

class VehicleFlappingJointProperties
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
    char m_pad04[0x1C];
    Field20 m_Field20; // +0x20
    char m_pad21[0x13];
    Field34 m_Field34; // +0x34
};

void VehicleFlappingJointProperties::vfunc_30()
{
    m_Field20.sub_004CD930(0);
    m_Field34.sub_004BF5B0(0);
}

