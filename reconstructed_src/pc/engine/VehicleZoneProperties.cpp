// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleZoneProperties.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleZoneProperties::vfunc_00 (0x0062B750, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneProperties::vfunc_00 (0x0062B750, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DB64[];

class VehicleZoneProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleZoneProperties::vfunc_00()
{
    return DAT_0082DB64;
}

// ============================================================================
// [VERIFIED] VehicleZoneProperties::vfunc_01 (0x0062C270, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneProperties::vfunc_01 (0x0062C270, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B6F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleZoneProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleZoneProperties* vfunc_01(int a1);
};

VehicleZoneProperties* VehicleZoneProperties::vfunc_01(int a1)
{
    sub_0062B6F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleZoneProperties::vfunc_04 (0x0062CE10, 231 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes references and binds embedded data from the resolved objects.
// ============================================================================
// bin: pc
// va: 0x0062CE10
// what: Refreshes references and binds embedded data from the resolved objects.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_007E91DC[];
extern "C" char DAT_007E90A8[];
extern "C" char DAT_007B8C70[];
extern "C" void* __cdecl sub_00443A00(void* p);
extern "C" void* __cdecl sub_004447B0(void* p);
extern "C" void* __cdecl sub_007027CC(void* a, int b, char* c, char* d, int e);

class Obj50 {
public:
    void* m_00;
    void sub_004BF5B0(void* p);
};

class Obj44 {
public:
    void sub_004CD840(void* p);
};

struct Unk_0062CE10_2 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
};

class Class_0062CE10 {
public:
    void sub_0062CE10(int a1);
    void sub_004444D0(int a1);
    char m_pad00[0x34];
    unsigned char m_34;
    char m_pad35[3];
    void* m_38;
    void* m_3c;
    char m_pad40[4];
    Obj44 m_44;
    char m_pad45[7];
    void* m_4c;
    Obj50 m_50;
    void* m_54;
    Obj50 m_58;
    void* m_5c;
};

void Class_0062CE10::sub_0062CE10(int a1) {
    this->sub_004444D0(a1);
    unsigned char value = 0;
    if (m_4c != 0) {
        void* ptr = sub_004447B0(m_4c);
        void* result = sub_007027CC(ptr, 0, DAT_007B8C70, DAT_007E91DC, 0);
        m_50.sub_004BF5B0(result);
        if (sub_00443A00(m_50.m_00) != 0) {
            Unk_0062CE10_2* v = (Unk_0062CE10_2*)((char*)sub_00443A00(m_50.m_00) + 0x20);
            m_38 = v;
            value = (v->unk14 != 0);
        }
    }
    m_34 = value;
    if (m_54 != 0) {
        void* ptr2 = sub_004447B0(m_54);
        void* result2 = sub_007027CC(ptr2, 0, DAT_007B8C70, DAT_007E90A8, 0);
        m_58.sub_004BF5B0(result2);
        if (sub_00443A00(m_58.m_00) != 0) {
            m_3c = (char*)sub_00443A00(m_58.m_00) + 0x20;
        }
    }
    if (sub_00443A00(m_5c) != 0) {
        m_44.sub_004CD840((char*)sub_00443A00(m_5c) + 0x34);
    }
}

// ============================================================================
// [VERIFIED] VehicleZoneProperties::vfunc_29 (0x0062CF00, 69 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VehicleZoneProperties::vfunc_29 (0x0020E960), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneProperties::vfunc_29 (0x0062CF00, 69 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field44
{
    void sub_004CD840(int);
};

struct Field5C
{
    void sub_004BF5B0(int);
};

extern "C" int __cdecl sub_00443A00(int);

class VehicleZoneProperties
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
    void sub_0062C290();
    char m_pad04[0x40];
    Field44 m_Field44; // +0x44
    char m_pad45[0x17];
    Field5C m_Field5C; // +0x5C
};

void VehicleZoneProperties::vfunc_29(int a1)
{
    m_Field5C.sub_004BF5B0(a1);
    if (sub_00443A00(*(int*)((char*)this + 0x5C))) {
        m_Field44.sub_004CD840(sub_00443A00(*(int*)((char*)this + 0x5C)) + 52);
        sub_0062C290();
    }
}

// ============================================================================
// [VERIFIED] VehicleZoneProperties::vfunc_30 (0x0062CF50, 58 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VehicleZoneProperties::vfunc_30 (0x0020E9B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneProperties::vfunc_30 (0x0062CF50, 58 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field24
{
    void sub_004AC1D0();
};

struct Field5C
{
    void sub_004BF5B0(int);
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
};

extern "C" int __cdecl sub_00443A00(int);

class VehicleZoneProperties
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
    char m_pad04[0x20];
    Field24 m_Field24; // +0x24
    char m_pad25[0x33];
    int m_Field58; // +0x58
    Field5C m_Field5C; // +0x5C
};

void VehicleZoneProperties::vfunc_30()
{
    if (sub_00443A00(m_Field58)) {
        ((Object*)sub_00443A00(m_Field58))->vfunc_30();
    }
    m_Field24.sub_004AC1D0();
    m_Field5C.sub_004BF5B0(0);
}

