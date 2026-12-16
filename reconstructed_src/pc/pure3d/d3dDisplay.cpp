// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dDisplay.cpp (28 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 28 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_08 (0x00652DC0, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dContext::vfunc_92 (Proto 0x002624A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dDisplay::vfunc_08 (Proto 0x00652DC0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dDisplay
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
    virtual int vfunc_08();
    char m_pad04[0x1C0];
    int m_Field1C4; // +0x1C4
};

int d3dDisplay::vfunc_08()
{
    return m_Field1C4;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_13 (0x00652DD0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the 4-byte member at +0x1E8.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652DD0.cpp --va 0x00652DD0 --bin pc --match sub_00652DD0
// bin: pc
// va: 0x00652DD0
// what: Returns the 4-byte member at +0x1E8.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652DD0
{
public:
    char m_Pad00[0x1E8];
    int m_Field1E8;
    int sub_00652DD0();
};

int Class_00652DD0::sub_00652DD0()
{
    return m_Field1E8;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_14 (0x00652DE0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the 4-byte member at +0x1EC.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652DE0.cpp --va 0x00652DE0 --bin pc --match sub_00652DE0
// bin: pc
// va: 0x00652DE0
// what: Returns the 4-byte member at +0x1EC.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652DE0
{
public:
    char m_Pad00[0x1EC];
    int m_Field1EC;
    int sub_00652DE0();
};

int Class_00652DE0::sub_00652DE0()
{
    return m_Field1EC;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_35 (0x00652DF0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument in the 4-byte member at +0x1E8.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652DF0.cpp --va 0x00652DF0 --bin pc --match sub_00652DF0
// bin: pc
// va: 0x00652DF0
// what: Stores its argument in the 4-byte member at +0x1E8.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652DF0
{
public:
    char m_Pad00[0x1E8];
    int m_Field1E8;
    void sub_00652DF0(int value);
};

void Class_00652DF0::sub_00652DF0(int value)
{
    m_Field1E8 = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_36 (0x00652E00, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument in the 4-byte member at +0x1EC.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652E00.cpp --va 0x00652E00 --bin pc --match sub_00652E00
// bin: pc
// va: 0x00652E00
// what: Stores its argument in the 4-byte member at +0x1EC.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652E00
{
public:
    char m_Pad00[0x1EC];
    int m_Field1EC;
    void sub_00652E00(int value);
};

void Class_00652E00::sub_00652E00(int value)
{
    m_Field1EC = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_15 (0x00652E10, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the 4-byte member at +0x1F0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652E10.cpp --va 0x00652E10 --bin pc --match sub_00652E10
// bin: pc
// va: 0x00652E10
// what: Returns the 4-byte member at +0x1F0.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652E10
{
public:
    char m_Pad00[0x1F0];
    int m_Field1F0;
    int sub_00652E10();
};

int Class_00652E10::sub_00652E10()
{
    return m_Field1F0;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_16 (0x00652E20, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the 4-byte member at +0x1E4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652E20.cpp --va 0x00652E20 --bin pc --match sub_00652E20
// bin: pc
// va: 0x00652E20
// what: Returns the 4-byte member at +0x1E4.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652E20
{
public:
    char m_Pad00[0x1E4];
    int m_Field1E4;
    int sub_00652E20();
};

int Class_00652E20::sub_00652E20()
{
    return m_Field1E4;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_17 (0x00652E30, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the 4-byte member at +0x1DC.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652E30.cpp --va 0x00652E30 --bin pc --match sub_00652E30
// bin: pc
// va: 0x00652E30
// what: Returns the 4-byte member at +0x1DC.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652E30
{
public:
    char m_Pad00[0x1DC];
    int m_Field1DC;
    int sub_00652E30();
};

int Class_00652E30::sub_00652E30()
{
    return m_Field1DC;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_18 (0x00652E40, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::XboxDrive::vfunc_08 (Proto 0x00282820), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dDisplay::vfunc_18 (Proto 0x00652E40, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dDisplay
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
    virtual int vfunc_18();
    char m_pad04[0x1DC];
    int m_Field1E0; // +0x1E0
};

int d3dDisplay::vfunc_18()
{
    return m_Field1E0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_05 (0x00652F50, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument in the 4-byte member at +0x1C8.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00652F50.cpp --va 0x00652F50 --bin pc --match sub_00652F50
// bin: pc
// va: 0x00652F50
// what: Stores its argument in the 4-byte member at +0x1C8.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00652F50
{
public:
    char m_Pad00[0x1C8];
    int m_Field1C8;
    void sub_00652F50(int value);
};

void Class_00652F50::sub_00652F50(int value)
{
    m_Field1C8 = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_29 (0x00652F60, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the stored value, or zero if it is negative.
// ============================================================================
// bin: pc
// va: 0x00652F60
// what: Returns the stored value, or zero if it is negative.
// tool: claude-haiku
class Class_00652F60
{
public:
    int sub_00652F60();
    char m_pad00[0x1b8];
    int m_Field1B8; // +0x1b8
};

int Class_00652F60::sub_00652F60()
{
    int v = m_Field1B8;
    int m = (v < 0);
    return v & (m - 1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_09 (0x00652F80, 118 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Compares four new values with stored ones, marks a dirty flag on change, stores them, and returns a check result.
// ============================================================================
// bin: pc
// va: 0x00652F80
// what: Compares four new values with stored ones, marks a dirty flag on change, stores them, and returns a check result.
// tool: claude-haiku
class Self {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual bool v10(void* p);

    char m_pad04[0x1A4 - 4];
    int m_1A4;
    int m_1A8;
    int m_1AC;
    char m_pad1B0[0x1B8 - 0x1B0];
    int m_1B8;
    char m_pad1BC[0x1E8 - 0x1BC];
    int m_1E8;
    int m_1EC;
    int m_1F0;
    char m_pad1F4[0x1F6 - 0x1F4];
    unsigned char m_1F6;

    bool sub_00652F80(int a, int b, int c, int d);
};

bool Self::sub_00652F80(int a, int b, int c, int d) {
    if (a == m_1EC) {
        if (b == m_1E8 && c == m_1F0 && d == m_1B8) {
            return true;
        }
    }
    if (!(a == m_1EC && b == m_1E8)) {
        m_1F6 = 1;
    }
    m_1A4 = a;
    m_1A8 = b;
    m_1AC = c;
    m_1B8 = d;
    return this->v10(&m_1A4);
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_11 (0x00653000, 97 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Compares three new values with stored ones, marks a change flag on change, stores them, and returns a check result.
// ============================================================================
// bin: pc
// va: 0x00653000
// what: Compares three new values with stored ones, marks a change flag on change, stores them, and returns a check result.
// tool: claude-haiku
class Unk_00653000 {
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
    virtual bool vfunc_10(int *arg0);

    char pad_04[0x1a0];   /* off 0x4 */
    int unk1A4;           /* off 0x1a4 */
    int unk1A8;           /* off 0x1a8 */
    int unk1AC;           /* off 0x1ac */
    char pad_1b0[0x38];   /* off 0x1b0 */
    int unk1E8;           /* off 0x1e8 */
    int unk1EC;           /* off 0x1ec */
    int unk1F0;           /* off 0x1f0 */
    char pad_1f4[0x2];    /* off 0x1f4 */
    unsigned char unk1F6; /* off 0x1f6 */
};

extern "C" bool __fastcall sub_00653000(void *self, int unused, int arg0, int arg1, int arg2) {
    Unk_00653000 *obj = (Unk_00653000 *)self;
    if (arg0 == obj->unk1EC) {
        if (arg1 == obj->unk1E8 && arg2 == obj->unk1F0) {
            return true;
        }
    }
    if (arg0 != obj->unk1EC || arg1 != obj->unk1E8) {
        obj->unk1F6 = 1;
    }
    obj->unk1A4 = arg0;
    obj->unk1A8 = arg1;
    obj->unk1AC = arg2;
    return obj->vfunc_10(&obj->unk1A4);
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_34 (0x00653070, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores the given value, then passes a related field to a virtual method.
// ============================================================================
// bin: pc
// va: 0x00653070
// what: Stores the given value, then passes a related field to a virtual method.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_0027E600 (Proto 0x0027E600), which was matched first;
// its addresses and names were swapped for this function's.
// sub_00653070 (Proto 0x00653070, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_00653070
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
    virtual void vfunc_10(int);
    void sub_00653070(int a1);
    char m_pad04[0x1A0];
    int m_Field1A4; // +0x1A4
    char m_pad1A8[0x13];
    int m_Field1BC; // +0x1BC
};

void Class_00653070::sub_00653070(int a1)
{
    m_Field1BC = a1;
    a1 = (int)(&m_Field1A4);
    vfunc_10(a1);
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_12 (0x00653090, 196 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Picks one of three preset size sets by mode, then passes the settings to a virtual check; mode zero returns false.
// ============================================================================
// bin: pc
// va: 0x00653090
// what: Picks one of three preset size sets by mode, then passes the settings to a virtual check; mode zero returns false.
// tool: claude-haiku
class Base_00653090 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual bool vt10(void* p);
};

class Class_00653090 : public Base_00653090 {
public:
    char pad0[0x1a0];
    int m_1a4;
    int m_1a8;
    int m_1ac;
    int m_1b0;
    char pad1[4];
    int m_1b8;
    int m_1bc;
    unsigned char m_1c0;
    unsigned char m_1c1;
    unsigned char m_1c2;
    char pad2[0x6d];
    int m_230;
    bool sub_00653090();
};

bool Class_00653090::sub_00653090()
{
    switch (m_230) {
    case 0:
        return false;
    case 1:
        m_1ac = 0x10;
        m_1a4 = 0x280;
        m_1a8 = 0x1e0;
        m_1b8 = 0;
        break;
    case 2:
        m_1a4 = 0x320;
        m_1a8 = 0x258;
        m_1b8 = 0;
        m_1ac = 0x20;
        break;
    case 3:
        m_1a4 = 0x400;
        m_1a8 = 0x300;
        m_1b8 = 0x10;
        m_1ac = 0x20;
        break;
    }
    m_1bc = 0;
    m_1c0 = 0;
    m_1c2 = 0;
    m_1b0 = 3;
    m_1c1 = 1;
    return ((Base_00653090*)this)->vt10(&m_1a4);
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_22 (0x006532E0, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::d3dDisplay::vfunc_16 (Proto 0x0025E060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dDisplay::vfunc_22 (Proto 0x006532E0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dDisplay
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
    virtual int vfunc_22(int a1, int a2, int a3);
};

int d3dDisplay::vfunc_22(int a1, int a2, int a3)
{
    return 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_19 (0x006532F0, 10 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls a virtual refresh routine on the object it holds.
// ============================================================================
// bin: pc
// va: 0x006532F0
// what: Calls a virtual refresh routine on the object it holds.
// tool: claude-haiku
typedef void (__stdcall *VF4)(void*);

class Class_006532F0
{
public:
    void sub_006532F0();
    char m_pad00[0x10];
    void* m_Field10; // +0x10
};

void Class_006532F0::sub_006532F0()
{
    void* obj = m_Field10;
    void** vt = *(void***)obj;
    ((VF4)vt[4])(obj);
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_06 (0x00653300, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the 4-byte member at +0x1C8.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00653300.cpp --va 0x00653300 --bin pc --match sub_00653300
// bin: pc
// va: 0x00653300
// what: Returns the 4-byte member at +0x1C8.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00653300
{
public:
    char m_Pad00[0x1C8];
    int m_Field1C8;
    int sub_00653300();
};

int Class_00653300::sub_00653300()
{
    return m_Field1C8;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_30 (0x006534D0, 78 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006534D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006534D0.cpp --va 0x006534D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@d3dDisplay@pure3d@@|vfunc_30@d3dDisplay@pure3d@' --size 78

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dDisplay::vfunc_30 (PC 0x006534D0, 78 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C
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
    virtual int __stdcall vfunc_11(int, int, int, int, int, int);
};

namespace pure3d {

class d3dDisplay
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
    virtual int vfunc_30();
    char m_pad04[0x8];
    Field0C* m_Field0C; // +0x0C
    char m_pad10[0x170];
    int m_Field180; // +0x180
    char m_pad184[0x54];
    int m_Field1D8; // +0x1D8
    char m_pad1DC[0x8];
    int m_Field1E4; // +0x1E4
};

int d3dDisplay::vfunc_30()
{
    int count;
    int value;

    count = 16;
    value = (unsigned char)(m_Field1E4 == 1);
    do {
        if (!m_Field0C->vfunc_11(m_Field1D8, 1, m_Field180, value, count, 0)) {
            break;
        }
        count -= 1;
    } while (count > 0);
    return count;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_23 (0x00653520, 7 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// pure3d::d3dDisplay::vfunc_23 (0x00653520, 7 bytes, the PC game)
// what: Returns the address of the member object embedded at +0x20C.
//       Only the address is taken (lea eax,[ecx+0x20c] / ret); nothing is read or written.

namespace pure3d {

// The object embedded in d3dDisplay at +0x20C.
// Nothing here shows what it is or how big it is, so the type keeps its stand-in name.
// Its contents are never touched by this function, so they are plain padding and not a named field.
// The 4-byte size is carried over from the verified version, not measured.
struct d3dDisplayField20C
{
    char m_pad00[4];
};

class d3dDisplay
{
public:
    // Slots 0..22 only exist to put vfunc_23 at vtable slot 23.
    // Their real signatures are not visible from this function.
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();   // matched elsewhere at 0x00654300 as the "if (flags & 1) delete" shape; name kept the same as there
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
    virtual d3dDisplayField20C* vfunc_23();

    char m_pad04[0x1E4];
    int m_Field1E8;                // +0x1E8, written by vfunc_35 (plain setter, meaning not shown)
    int m_Field1EC;                // +0x1EC, written by vfunc_36 (plain setter, meaning not shown)
    char m_pad1F0[0x1C];
    d3dDisplayField20C m_Field20C; // +0x20C, the object whose address this function hands out
};

// Accessor: returns a pointer to the object embedded at +0x20C.
d3dDisplayField20C* d3dDisplay::vfunc_23()
{
    return &m_Field20C;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_24 (0x00653530, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the float member at +0x210.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00653530.cpp --va 0x00653530 --bin pc --match sub_00653530
// bin: pc
// va: 0x00653530
// what: Returns the float member at +0x210.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00653530
{
public:
    char m_Pad00[0x210];
    float m_Field210;
    float sub_00653530();
};

float Class_00653530::sub_00653530()
{
    return m_Field210;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_25 (0x00653540, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the float at +0x21C divided by the float at +0x220.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00653540.cpp --va 0x00653540 --bin pc --match sub_00653540
// bin: pc
// va: 0x00653540
// what: Returns the float at +0x21C divided by the float at +0x220.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00653540
{
public:
    char m_Pad00[0x21C];
    float m_Field21C;
    float m_Field220;
    float sub_00653540();
};

float Class_00653540::sub_00653540()
{
    return m_Field21C / m_Field220;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_26 (0x00653550, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the float at +0x214 divided by the float at +0x218.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00653550.cpp --va 0x00653550 --bin pc --match sub_00653550
// bin: pc
// va: 0x00653550
// what: Returns the float at +0x214 divided by the float at +0x218.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00653550
{
public:
    char m_Pad00[0x214];
    float m_Field214;
    float m_Field218;
    float sub_00653550();
};

float Class_00653550::sub_00653550()
{
    return m_Field214 / m_Field218;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_31 (0x00653FF0, 138 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00653FF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00653FF0.cpp --va 0x00653FF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@d3dDisplay@pure3d@@|vfunc_31@d3dDisplay@pure3d@' --size 138

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_00653FF0 (PC 0x00653FF0, 138 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int __stdcall vfunc_06(int, int);
    virtual void __stdcall vfunc_07(int, int, int, int);
    virtual void __stdcall vfunc_08(int, int);
};

class Class_00653FF0
{
public:
    int sub_00653FF0(int a1, int a2);
    char m_pad00[0xC];
    Field0C* m_Field0C; // +0x0C
};

int Class_00653FF0::sub_00653FF0(int a1, int a2)
{
    int entry[4];
    int result;
    int count;
    int index;

    m_Field0C->vfunc_08(0, (int)entry);
    result = 0;
    count = m_Field0C->vfunc_06(0, 22);
    index = 0;
    while ((unsigned int)index < (unsigned int)count) {
        m_Field0C->vfunc_07(0, 22, index, (int)entry);
        if (entry[0] == a1 && entry[1] == a2 && entry[3] == 22) {
            if (result == 0) {
                result = entry[2];
            } else if ((unsigned int)result < 60 && (unsigned int)entry[2] > (unsigned int)result) {
                result = entry[2];
            }
        }
        index++;
    }
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_07 (0x00654080, 93 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00654080
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// pure3d::d3dDisplay::vfunc_07 (PC 0x00654080, 93 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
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
    virtual void __stdcall vfunc_17(int, int, int, int);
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
    virtual void vfunc_42();
    virtual void __stdcall vfunc_43(int, int, int, int, int, int);
};

namespace pure3d {

class d3dDisplay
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
    char m_pad04[0xC];
    Field10* m_Field10; // +0x10
};

void d3dDisplay::vfunc_07()
{
    if (m_Field10) {
        m_Field10->vfunc_43(0, 0, 3, 0, 0, 0);
        m_Field10->vfunc_17(0, 0, 0, 0);
        m_Field10->vfunc_43(0, 0, 3, 0, 0, 0);
        m_Field10->vfunc_17(0, 0, 0, 0);
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_03 (0x00654300, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dDisplay::vfunc_03 (0x00654300, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00652D30(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dDisplay
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual d3dDisplay* vfunc_03(int a1);
};

d3dDisplay* d3dDisplay::vfunc_03(int a1)
{
    sub_00652D30();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_04 (0x00654320, 677 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Dispatches window events for focus, display changes, resize and painting.
// ============================================================================
// bin: pc
// va: 0x00654320
// what: Dispatches window events for focus, display changes, resize and painting.
// how: PC jump and case tables, observed imports and offsets. Virtual slot from the retail PC portal.
// tool: OpenAI Codex GPT-6 and portal starter

struct Rect { int left, top, right, bottom; };
struct Paint { int words[16]; };
extern "C" {
__declspec(dllimport) int __stdcall SendMessageA(int, unsigned, int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, Rect*);
__declspec(dllimport) int __stdcall GetUpdateRect(int, Rect*, int);
__declspec(dllimport) int __stdcall BeginPaint(int, Paint*);
__declspec(dllimport) int __stdcall EndPaint(int, Paint*);
}

namespace pure3d {
class d3dDisplay {
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int window, unsigned message, unsigned value, unsigned packed);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11(int width, int height, int depth);
    void sub_00652E90(bool);
    char reserved[0x1bc - 4];
    int active;
    char unused[15];
    bool busy;
    char gap[20];
    int mode;
    int height, width;
    int depth;
    bool changed, blocked;
};

int d3dDisplay::vfunc_04(int window, unsigned message, unsigned value, unsigned packed)
{
    switch (message) {
    case 28:
        if (!mode) sub_00652E90(value == 1);
        break;
    case 6:
        if (!mode) sub_00652E90(value != 0);
        break;
    case 126:
        if (!blocked) {
            changed = true;
            if (!mode) {
                depth = value;
                width = (unsigned short)packed;
                height = packed >> 16;
            }
        }
        break;
    case 5:
        if (active) {
            sub_00652E90(packed != 0);
            if (packed && !busy) {
                SendMessageA(window, 0x69a, 0, 0);
                Rect area;
                GetClientRect(window, &area);
                vfunc_11(area.right, area.bottom, depth);
                SendMessageA(window, 0x69a, 1, 0);
            }
        }
        break;
    case 15: {
        Rect update;
        if (GetUpdateRect(window, &update, 0)) {
            Paint paint;
            BeginPaint(window, &paint);
            EndPaint(window, &paint);
        }
        break;
    }
    case 257:
        break;
    default: return 1;
    }
    return 1;
}
}

// ============================================================================
// [VERIFIED] pure3d::d3dDisplay::vfunc_10 (0x006545D0, 1335 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Applies display settings, selects compatible formats and creates or resets the rendering device.
// ============================================================================
// bin: pc
// va: 0x006545D0
// what: Applies display settings, selects compatible formats and creates or resets the rendering device.
// how: Retail PC control flow, API calls and memory layout from the portal packet.
// tool: OpenAI Codex GPT-6 and portal starter

// pure3d::d3dDisplay::vfunc_10 (PC 0x006545D0, 1335 bytes)

#include <string.h>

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
    virtual void __stdcall vfunc_08(int, int);
    virtual void vfunc_09();
    virtual int __stdcall vfunc_10(int, int, int, int, int, int);
    virtual int __stdcall vfunc_11(int, int, int, int, int, int);
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual int __stdcall vfunc_16(int);
    virtual void __stdcall vfunc_17(int, int, int, int);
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
    virtual void vfunc_42();
    virtual void __stdcall vfunc_43(int, int, int, int, int, int);
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void __stdcall vfunc_57(int, int);
};

struct Object2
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
    virtual int __stdcall vfunc_16(int, int, int, int, int, int);
};

extern "C" int DAT_0072F250;
extern "C" int DAT_0072F27C;
extern "C" int DAT_0072F28C;
extern "C" int DAT_0072F290;
extern "C" int DAT_0072F294;
extern "C" int DAT_0072F2B8;
extern "C" int DAT_007EC558[2][4];
extern "C" int DAT_007EC578[4][7];
extern "C" unsigned short* __cdecl sub_0043CE00(int);
extern "C" void __cdecl sub_005E1BB0(int);
extern "C" int __cdecl sub_00652C90(void);
extern "C" void __cdecl sub_00654CE0(void);
extern "C" void __cdecl sub_00654B20(void);
extern "C" void __cdecl sub_006557D0(Object*);

namespace pure3d {

class d3dDisplay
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
    virtual int vfunc_10(const int* settings);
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
    virtual int vfunc_31(int, int);
    char m_pad04[0x8];
    Object *m_Field0C; // +0x0C
    Object *m_Field10; // +0x10
    int m_Field14; // +0x14
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
    int m_Field20; // +0x20
    int m_Field24; // +0x24
    char m_pad28[0x4];
    int m_Field2C; // +0x2C
    int m_Field30; // +0x30
    int m_Field34; // +0x34
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    char m_pad40[0x4];
    int m_Field44; // +0x44
    int m_Field48; // +0x48
    char m_pad4C[0x130];
    unsigned short *m_Field17C; // +0x17C
    int m_Field180; // +0x180
    int m_Field184; // +0x184
    char m_pad188[0x1C];
    int m_Field1A4; // +0x1A4
    char m_pad1A8[0x10];
    int m_Field1B8; // +0x1B8
    char m_pad1BC[0xC];
    int m_Field1C8; // +0x1C8
    bool m_Field1CC; // +0x1CC
    bool m_Field1CD; // +0x1CD
    char m_pad1CE[0x1];
    bool m_Field1CF; // +0x1CF
    char m_pad1D0[0x8];
    int m_Field1D8; // +0x1D8
    int m_Field1DC; // +0x1DC
    unsigned m_Field1E0; // +0x1E0
    int m_Field1E4; // +0x1E4
    int m_Field1E8; // +0x1E8
    int m_Field1EC; // +0x1EC
    int m_Field1F0; // +0x1F0
    char m_pad1F4[0x1];
    bool m_Field1F5; // +0x1F5
    unsigned char m_Field1F6; // +0x1F6
    char m_pad1F7[0x1];
    int m_Field1F8; // +0x1F8
    char m_pad1FC[0xC];
    unsigned char m_Field208; // +0x208
    unsigned char m_Field209; // +0x209
    char m_pad20A[0x2];
    unsigned short m_Field20C; // +0x20C
    char m_pad20E[0x2];
    float m_Field210; // +0x210
    float m_Field214; // +0x214
    float m_Field218; // +0x218
    float m_Field21C; // +0x21C
    float m_Field220; // +0x220
    int m_Field224; // +0x224
    int m_Field228; // +0x228
};

int d3dDisplay::vfunc_10(const int* settings)
{
    // Access through self preserves VC7.1 register order in the gamma loop.
    d3dDisplay *self = this;
    memcpy(&self->m_Field1A4, settings, 32);
    int width = settings[0];
    int height = settings[1];
    int bits = settings[2];
    int options = settings[3];
    int samples = settings[5];
    int mode = settings[6];
    self->m_Field208 = ((const unsigned char*)settings)[28];
    self->m_Field209 = ((const unsigned char*)settings)[29];

    int rate = self->vfunc_31(width, height);
    if (!rate) {
        width = 640;
        height = 480;
        rate = self->vfunc_31(width, height);
    }
    self->m_Field1CF = true;
    self->m_Field1DC = 1;
    self->m_Field1E0 = options;
    self->m_Field1F0 = bits;
    if (self->m_Field224) {
        self->m_Field224 = self->m_Field1EC;
        self->m_Field228 = self->m_Field1E8;
    }

    int rect[4];
    switch (mode) {
    case 1:
        self->m_Field208 = 0;
        if (!self->m_Field1E4) {
            ((void (__stdcall*)(int, int, int))DAT_0072F28C)(self->m_Field1C8, -16, self->m_Field1F8);
            self->m_Field1F6 = 1;
            self->m_Field1EC = width;
            self->m_Field1E8 = height;
        } else {
            ((void (__stdcall*)(int, int*))DAT_0072F2B8)(self->m_Field1C8, rect);
            self->m_Field1EC = rect[2];
            self->m_Field1E8 = rect[3];
        }
        break;
    case 0:
        self->m_Field1EC = width;
        self->m_Field1E8 = height;
        if (self->m_Field1E4 == 1)
            self->m_Field1F8 = ((int (__stdcall*)(int, int))DAT_0072F290)(self->m_Field1C8, -16);
        ((void (__stdcall*)(int, int, int))DAT_0072F28C)(self->m_Field1C8, -16, self->m_Field1F8 & 0xff30ffff);
        break;
    }

    self->m_Field1E4 = mode;
    if (mode == 1) {
        self->m_Field0C->vfunc_08(self->m_Field1D8, (int)rect);
        self->m_Field180 = rect[3];
        self->m_Field1F0 = sub_00652C90();
    } else {
        int *colors = DAT_007EC558[self->m_Field1F0 == 32];
        self->m_Field180 = 0;
        for (int i = 0; i < 4; ++i) {
            if (!self->m_Field0C->vfunc_10(self->m_Field1D8, 1, colors[i], 1, 1, colors[i])) {
                self->m_Field180 = colors[i];
                break;
            }
        }
        // VC7.1 keeps the format index calculation but removes the unused bit counts.
        switch (self->m_Field180) {
        case 21: bits = 32; break;
        case 22: bits = 32; break;
        case 23: bits = 16; break;
        case 24: bits = 16; break;
        case 25: bits = 16; break;
        case 26: bits = 16; break;
        }
    }

    int *depths = DAT_007EC578[((self->m_Field1E0 >> 1) & 2) | (self->m_Field1F0 == 32)];
    self->m_Field184 = 0;
    for (int j = 0; j < 7; ++j) {
        if (!self->m_Field0C->vfunc_10(self->m_Field1D8, 1, self->m_Field180, 2, 1, depths[j])) {
            self->m_Field184 = depths[j];
            break;
        }
    }

    bool windowed = self->m_Field1E4 == 1;
    for (; samples > 0; --samples) {
        if (!self->m_Field0C->vfunc_11(self->m_Field1D8, 1, self->m_Field180, windowed, samples, 0)) break;
    }
    self->m_Field1B8 = samples;
    if (!self->m_Field224) {
        self->m_Field224 = self->m_Field1EC;
        self->m_Field228 = self->m_Field1E8;
    }

    // Fill the 56-byte presentation parameters.
    memset(&self->m_Field14, 0, 56);
    self->m_Field34 = mode == 1;
    self->m_Field44 = mode == 1 ? 0 : rate;
    self->m_Field20 = 0;
    self->m_Field24 = samples;
    self->m_Field2C = 1;
    self->m_Field38 = 1;
    self->m_Field30 = self->m_Field1C8;
    self->m_Field3C = self->m_Field184;
    self->m_Field14 = self->m_Field1EC;
    self->m_Field18 = self->m_Field1E8;
    self->m_Field1C = 21;
    self->m_Field48 = 1;

    if (self->m_Field10) {
        self->m_Field1F5 = true;
        sub_00654B20();
        int result = self->m_Field10->vfunc_16((int)&self->m_Field14);
        sub_005E1BB0(result);
        if (!result) sub_00654CE0();
        self->m_Field1F5 = false;
        self->m_Field1CC = true;
        self->m_Field1CD = true;
        self->m_Field1F6 = 0;
    } else {
        sub_005E1BB0(((Object2*)self->m_Field0C)->vfunc_16(
            0, 1, self->m_Field1C8, 68, (int)&self->m_Field14, (int)&self->m_Field10));
        sub_006557D0(self->m_Field10);
        if (self->m_Field10) {
            self->m_Field10->vfunc_43(0, 0, 3, 0, 0, 0);
            self->m_Field10->vfunc_17(0, 0, 0, 0);
            self->m_Field10->vfunc_43(0, 0, 3, 0, 0, 0);
            self->m_Field10->vfunc_17(0, 0, 0, 0);
        }
    }

    if (self->m_Field1F6) {
        rect[0] = 0;
        rect[1] = 0;
        rect[2] = self->m_Field1EC;
        rect[3] = self->m_Field1E8;
        int style = ((int (__stdcall*)(int, int))DAT_0072F290)(self->m_Field1C8, -16);
        ((void (__stdcall*)(int*, int, int))DAT_0072F27C)(rect, style, 0);
        ((void (__stdcall*)(int, int, int, int, int, int, int))DAT_0072F294)(
            self->m_Field1C8, -2, 0, 0, rect[2] - rect[0], rect[3] - rect[1], 2);
        ((void (__stdcall*)(int, int))DAT_0072F250)(self->m_Field1C8, 1);
    }

    // Initialize the three 256-entry gamma channels only once.
    if (!self->m_Field17C) {
        self->m_Field17C = sub_0043CE00(1536);
        for (int n = 0; n < 256; ++n) {
            self->m_Field17C[n] = n * 256;
            self->m_Field17C[256 + n] = n * 256;
            self->m_Field17C[512 + n] = n * 256;
        }
    }

    ++self->m_Field20C;
    self->m_Field1CF = false;
    self->m_Field1F6 = 0;
    self->m_Field210 = 1.0f;
    self->m_Field214 = 1.0f;
    self->m_Field218 = (float)self->m_Field1E8 / self->m_Field1EC;
    self->m_Field21C = 1.0f;
    self->m_Field220 = (float)self->m_Field1E8 / self->m_Field1EC;
    if ((unsigned)samples > 0)
        self->m_Field10->vfunc_57(161, 1);
    return self->m_Field10 != 0;
}
}

