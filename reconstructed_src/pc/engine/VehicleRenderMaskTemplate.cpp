// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleRenderMaskTemplate.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleRenderMaskTemplate::vfunc_00 (0x0062B290, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleRenderMaskTemplate::vfunc_00 (0x0062B290, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DA30[];

class VehicleRenderMaskTemplate
{
public:
    virtual void* vfunc_00();
};

void* VehicleRenderMaskTemplate::vfunc_00()
{
    return DAT_0082DA30;
}

// ============================================================================
// [VERIFIED] VehicleRenderMaskTemplate::vfunc_31 (0x0062B2B0, 121 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: When given an object, constructs a new helper object from part of this one and passes it to that object.
// ============================================================================
// bin: pc
// va: 0x0062B2B0
// what: When given an object, constructs a new helper object from part of this one and passes it to that object.
// tool: GPT-6 Astra for fyreic

class Class_004DBBF0
{
public:
    Class_004DBBF0(int, int);
    char m_pad00[16];
};

struct Object
{
    int sub_004D1690();
    void sub_00636590(Class_004DBBF0*);
};

class VehicleRenderMaskTemplate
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
    virtual void vfunc_31(int a1);
};

void VehicleRenderMaskTemplate::vfunc_31(int a1)
{
    if (a1)
    {
        ((Object*)a1)->sub_00636590(new Class_004DBBF0((int)this + 36, ((Object*)a1)->sub_004D1690()));
    }
}

// ============================================================================
// [VERIFIED] VehicleRenderMaskTemplate::vfunc_01 (0x0062BCD0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleRenderMaskTemplate::vfunc_01 (0x0062BCD0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B2A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleRenderMaskTemplate
{
public:
    virtual void vfunc_00();
    virtual VehicleRenderMaskTemplate* vfunc_01(int a1);
};

VehicleRenderMaskTemplate* VehicleRenderMaskTemplate::vfunc_01(int a1)
{
    sub_0062B2A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleRenderMaskTemplate::vfunc_11 (0x0062BCF0, 20 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0062BCF0.cpp --va 0x0062BCF0 --bin pc --match 'vfunc_11@VehicleRenderMaskTemplate@@|vfunc_11@VehicleRenderMaskTemplate@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0062BCF0
// unit: same source as xb 0x0020DAF0 (VehicleRenderMaskTemplate::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// VehicleRenderMaskTemplate::vfunc_11 (0x0020DAF0, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class VehicleRenderMaskTemplate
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
    char m_pad04[0x1E];
    bool m_Field22; // +0x22
    char m_pad23[0x1];
    unsigned short m_Field24; // +0x24
    char m_pad26[0x2];
    int m_Field28; // +0x28
};

void VehicleRenderMaskTemplate::vfunc_11()
{
    if (m_Field22) {
        m_Field22 = false;
        m_Field24 = 65535;
        m_Field28 = 0;
    }
}

// ============================================================================
// [VERIFIED] VehicleRenderMaskTemplate::vfunc_04 (0x0062CBF0, 56 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0062CBF0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0062CBF0.cpp --va 0x0062CBF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@VehicleRenderMaskTemplate@@|vfunc_04@VehicleRenderMaskTemplate@' --size 56

// unit: same source as xb 0x0020E6F0 (VehicleRenderMaskTemplate::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// VehicleRenderMaskTemplate::vfunc_04 (0x0020E6F0, 57 bytes)

extern "C" void __stdcall sub_004444D0(int);

class VehicleRenderMaskTemplate {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    char m_pad04[0x1C];
    unsigned short m_Field20; // +0x20
    bool m_Field22;           // +0x22
    char m_pad23[0x1];
    unsigned short m_Field24; // +0x24
    char m_pad26[0x2];
    int m_Field28; // +0x28
    char m_pad2C[0x4];
    int m_Field30; // +0x30
};

void VehicleRenderMaskTemplate::vfunc_04(int arg0) {
    sub_004444D0(0);
    if (m_Field22) {
        unsigned char *ptr = (unsigned char *)m_Field30;
        m_Field24 = 0xFFFF;
        m_Field28 = 0;
        if (ptr && *ptr) {
            m_Field24 = m_Field20;
            m_Field28 = (int)ptr;
        }
    }
}

// ============================================================================
// [VERIFIED] VehicleRenderMaskTemplate::vfunc_10 (0x0062CC30, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0062CC30
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0062CC30.cpp --va 0x0062CC30 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@VehicleRenderMaskTemplate@@|vfunc_10@VehicleRenderMaskTemplate@' --size 34

// unit: same source as xb 0x0020E730 (VehicleRenderMaskTemplate::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// VehicleRenderMaskTemplate::vfunc_10 (0x0020E730, 35 bytes)

class VehicleRenderMaskTemplate {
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
    char m_pad04[0x1C];
    unsigned short m_Field20; // +0x20
    bool m_Field22;           // +0x22
    char m_pad23[0x1];
    unsigned short m_Field24; // +0x24
    char m_pad26[0x2];
    int m_Field28; // +0x28
    char m_pad2C[0x4];
    int m_Field30; // +0x30
};

void VehicleRenderMaskTemplate::vfunc_10() {
    if (!m_Field22) {
        unsigned char *ptr = (unsigned char *)m_Field30;
        m_Field22 = true;
        if (ptr && *ptr) {
            m_Field24 = m_Field20;
            m_Field28 = (int)ptr;
        }
    }
}

