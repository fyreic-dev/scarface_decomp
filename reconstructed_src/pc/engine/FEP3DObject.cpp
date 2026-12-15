// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FEP3DObject.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FEP3DObject::vfunc_04 (0x00437F50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00437F50.cpp --va 0x00437F50 --bin pc --match 'vfunc_04@FEP3DObject@@|vfunc_04@FEP3DObject@'
// bin: pc
// va: 0x00437F50
// unit: byte twin of xb 0x00023080 (FEP3DObject::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

class FEP3DObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(unsigned char mode);
    void sub_004444D0(int a1);
};

// Calls the same method with 0 once, and a second time unless the mode is 1.
void FEP3DObject::vfunc_04(unsigned char mode)
{
    sub_004444D0(0);
    if (mode != 1)
        sub_004444D0(0);
}

// ============================================================================
// [VERIFIED] FEP3DObject::vfunc_40 (0x00437F70, 49 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores two 16-bit coordinates and forwards them to the linked object if present.
// ============================================================================
// bin: pc
// va: 0x00437F70
// what: Stores two 16-bit coordinates and forwards them to the linked object if present.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00437F70.cpp --va 0x00437F70 --bin pc --match 'sub_00437F70' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x00023820 (sub_00023820): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00437F70 (0x00023820, 48 bytes)

struct Object {
    int sub_006736A0(int, int);
};

class Class_00437F70 {
  public:
    int sub_00437F70(int arg0, int arg1);
    char m_pad00[0x2C];       /* off 0x0 */
    int m_Field2C;            // +0x2C
    char m_pad30[0x4];        /* off 0x30 */
    unsigned short m_Field34; // +0x34
    unsigned short m_Field36; // +0x36
};

int Class_00437F70::sub_00437F70(int arg0, int arg1) {
    int value2;

    value2 = (int)this;
    if (m_Field2C) {
        int aa = *(volatile int *)&arg0;
        int bb = *(volatile int *)&arg1;
        m_Field36 = bb;
        m_Field34 = (unsigned short)aa;
        value2 = arg1;
        arg1 = (short)bb;
        arg0 = ((short)aa);
        return ((Object *)m_Field2C)->sub_006736A0(arg0, arg1);
    }
    return value2;
}

// ============================================================================
// [VERIFIED] FEP3DObject::vfunc_00 (0x004380C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FEP3DObject::vfunc_00 (0x004380C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080C460[];

class FEP3DObject
{
public:
    virtual void* vfunc_00();
};

void* FEP3DObject::vfunc_00()
{
    return DAT_0080C460;
}

// ============================================================================
// [VERIFIED] FEP3DObject::vfunc_01 (0x00438410, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FEP3DObject::vfunc_01 (0x00438410, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00438040(void);
extern "C" void __cdecl sub_0043CE70(int);

class FEP3DObject
{
public:
    virtual void vfunc_00();
    virtual FEP3DObject* vfunc_01(int a1);
};

FEP3DObject* FEP3DObject::vfunc_01(int a1)
{
    sub_00438040();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] FEP3DObject::vfunc_29 (0x004386C0, 120 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Turns the alpha byte into a fade value for its 3D part, keeps it, then sets the drawable's alpha as the base front-end object does.
// ============================================================================
// bin: pc
// va: 0x004386C0
// what: Turns the alpha byte into a fade value for its 3D part, keeps it, then sets the drawable's alpha as the base front-end object does.
// tool: Claude Opus 5.5 (compiler study cs3, alias)
// verify: --match 'vfunc_29@FEP3DObject@@'
// The base FEObject::vfunc_29 (0x00438320) is inline here; its colour is changed through a reference to the member, which
// keeps the alpha store at +0x10 above the load of +0x14 (cl 13.10 does not separate a member's address from its object).

struct Unk_00438320
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();                  // +0x20 refresh
    virtual void vfunc_09();
    virtual unsigned int vfunc_10();          // +0x28 the alpha
    char m_pad04[0xC];
    unsigned char m_Field10;                  // +0x10 alpha
    unsigned int m_Field14;                   // +0x14 colour, alpha in the top byte
};

inline void SetTopByte(unsigned int& colour, unsigned int value)
{
    colour = (colour & 0xFFFFFF) | (value << 24);
}

struct Unk_004386C0
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(float value);       // +0x1C
    virtual void vfunc_08(float value);       // +0x20
};

extern "C" float DAT_007359B0;
extern "C" float DAT_00763FFC;

class FEObject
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
    virtual void vfunc_29(unsigned char alpha);
    char m_pad04[0x1C];
    Unk_00438320* m_Field20;                  // +0x20
    bool m_Field24;                           // +0x24 refresh on change
};

inline void FEObject::vfunc_29(unsigned char alpha)
{
    unsigned int a = alpha;
    if (m_Field20->vfunc_10() != a) {
        Unk_00438320* drawable = m_Field20;
        drawable->m_Field10 = (unsigned char)a;
        SetTopByte(drawable->m_Field14, a);
        if (m_Field24)
            m_Field20->vfunc_08();
    }
}

class FEP3DObject : public FEObject
{
public:
    virtual void vfunc_29(unsigned char alpha);
    float m_Field28;                          // +0x28
    char m_pad2C[0x4];
    Unk_004386C0* m_Field30;                  // +0x30
};

void FEP3DObject::vfunc_29(unsigned char alpha)
{
    if (m_Field30) {
        float value = DAT_00763FFC - alpha * DAT_007359B0;
        m_Field30->vfunc_08(value);
        m_Field30->vfunc_07(value);
        m_Field28 = value;
        FEObject::vfunc_29(alpha);
    }
}

