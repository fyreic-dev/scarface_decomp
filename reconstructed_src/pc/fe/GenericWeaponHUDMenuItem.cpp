// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/GenericWeaponHUDMenuItem.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_05 (0x005B9AB0, 424 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates item labels, numeric text, three indicators, and extra-widget visibility according to the supplied record's type and flags.
// ============================================================================
// bin: pc
// va: 0x005B9AB0
// what: Updates item labels, numeric text, three indicators, and extra-widget visibility according to the supplied record's type and flags.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_0072FC64[];
extern "C" char DAT_00735658[];
extern "C" char DAT_0074C928[];
extern "C" char DAT_00751A48[];
extern "C" int __cdecl sub_00437A40(int, int, int);
extern "C" int __cdecl sub_004C0D70(int, int);

class V12_005B9AB0 {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void v17(int);
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38();
    virtual void v39(int, int, int);
    void sub_00438190(int);
};

struct Cmd_005B9AB0 {
    char pad0[8];
    int m8;
    int mC;
    int m10;
    int m14;
    int m18;
    int m1C;
    int m20;
    int m24;
    int m28;
    unsigned char m2C;
};

class Class_005B9AB0 {
public:
    void sub_005B9AB0(int a1);
    char pad0[0x38];
    V12_005B9AB0* m38;
    V12_005B9AB0* m3C;
    V12_005B9AB0* m40;
    V12_005B9AB0* m44;
    V12_005B9AB0* m48[3];
    V12_005B9AB0* m54;
};

void Class_005B9AB0::sub_005B9AB0(int a1) {
    Cmd_005B9AB0* c = (Cmd_005B9AB0*)a1;
    m40->sub_00438190(c->mC);
    V12_005B9AB0** p = m48;
    int n = 3;
    do {
        (*p)->v17(0);
        p++;
        n--;
    } while (n);
    int i = 0;
    if (c->m28+1 > 0) {
        p = m48;
        do {
            (*p)->v17(1);
            i++;
            p++;
        } while (i < c->m28+1);
    }
    m54->v17(0);
    if (c->m8 == 0 || c->m8 == 3) {
        if (c->m20 == -1) {
            m38->v39((int)DAT_0072FC64, 0, 0);
            m44->v17(0);
        } else {
            m38->v39(sub_004C0D70((int)DAT_00735658, c->m14), 0, 1);
            m44->v17(1);
            m44->sub_00438190(c->m18);
        }
    }
    if (c->m8 == 0) {
        m3C->v17(0);
    }
    if (c->m8 == 3) {
        if (c->m24 > 1) {
            m3C->v39(sub_00437A40(c->m24, (int)DAT_00751A48, (int)DAT_0072FC64), 0, 1);
            m3C->v17(1);
        } else {
            m3C->v17(0);
        }
    }
    if (c->m8 == 1 || c->m8 == 2) {
        m44->v17(0);
        m3C->v17(0);
        m38->v39(sub_00437A40(c->m10, (int)DAT_0074C928, (int)DAT_0072FC64), 0, 1);
        if (c->m2C) {
            V12_005B9AB0* q = m54;
            q->v17(1);
            p = m48;
            n = 3;
            do {
                (*p)->v17(0);
                p++;
                n--;
            } while (n);
        }
    }
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_01 (0x005B9C60, 58 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the linked component's three display values and then resets the secondary one.
// ============================================================================
// bin: pc
// va: 0x005B9C60
// what: Sets the linked component's three display values and then resets the secondary one.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001B2F80 (0x001B2F80), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005B9C60 (0x005B9C60, 58 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field34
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
    virtual void vfunc_29(int);
    virtual void vfunc_30();
    virtual void vfunc_31(int, int, int);
};

struct Field5C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int);
};

class Class_005B9C60
{
public:
    void sub_005B9C60();
    char m_pad00[0x34];
    Field34* m_Field34; // +0x34
    char m_pad38[0x24];
    Field5C m_Field5C; // +0x5C
};

void Class_005B9C60::sub_005B9C60()
{
    if (m_Field34) {
        m_Field34->vfunc_31(150, 150, 150);
        m_Field34->vfunc_29(128);
    }
    m_Field5C.vfunc_02(0);
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_02 (0x005B9CA0, 58 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets this object's view by clearing its linked component and setting a fixed level of 150.
// ============================================================================
// bin: pc
// va: 0x005B9CA0
// what: Resets this object's view by clearing its linked component and setting a fixed level of 150.
// how: read
// tool: claude-haiku
class Field34_005B9CA0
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
    virtual void vfunc_29(int a);
    virtual void vfunc_30();
    virtual void vfunc_31(int a, int b, int c);
};

class Object_005B9CA0
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a);
    virtual void vfunc_03();
};

class Class_005B9CA0
{
public:
    void sub_005B9CA0();
    char m_pad00[0x34];
    Field34_005B9CA0* m_Field34;
    char m_pad38[0x24];
    Object_005B9CA0 m_Field5C;
};

void Class_005B9CA0::sub_005B9CA0()
{
    if (m_Field34) {
        m_Field34->vfunc_31(0, 0, 0);
        m_Field34->vfunc_29(150);
    }
    m_Field5C.vfunc_03();
    m_Field5C.vfunc_02(1);
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_04 (0x005B9CE0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_04 (0x001B7070), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005B9CE0
// what: Calls virtual method slot 0 on the embedded member object at +0x5C.
// tool: Gemini 4 Neon

struct Field5C
{
    virtual void vfunc_00();
    void Call00() { vfunc_00(); }
};

namespace GenericWeaponHUD {

class GenericWeaponHUDMenuItem
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    char m_pad04[0x58];
    Field5C m_Field5C; // +0x5C
};

void GenericWeaponHUDMenuItem::vfunc_04()
{
    m_Field5C.Call00();
}

}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_03 (0x005B9CF0, 127 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B9CF0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B9CF0.cpp --va 0x005B9CF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@GenericWeaponHUDMenuItem@GenericWeaponHUD@@|vfunc_03@GenericWeaponHUDMenuItem@GenericWeaponHUD@' --size 127

// unit: same source as xb 0x001B7080 (GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GenericWeaponHUD::GenericWeaponHUDMenuItem::vfunc_03 (0x001B7080, 125 bytes)

struct Object {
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
    virtual void vfunc_17(int);
};

namespace GenericWeaponHUD {

class GenericWeaponHUDMenuItem {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
    char m_pad04[0x1];
    unsigned char m_Field05; // +0x05
    char m_pad06[0x2E];
    int m_Field34; // +0x34
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    int m_Field40; // +0x40
    int m_Field44; // +0x44
    int m_Field48; // +0x48
    char m_pad4C[0x8];
    int m_Field54; // +0x54
};

void GenericWeaponHUDMenuItem::vfunc_03(int arg0) {
    Object **ptr;
    int count;

    if (m_Field34) {
        ((Object *)m_Field34)->vfunc_17(arg0);
    }
    if (m_Field38) {
        ((Object *)m_Field38)->vfunc_17(arg0);
    }
    if (m_Field3C && !(unsigned char)arg0) {
        ((Object *)m_Field3C)->vfunc_17(0);
    }
    if (m_Field40) {
        ((Object *)m_Field40)->vfunc_17(arg0);
    }
    if (m_Field44) {
        ((Object *)m_Field44)->vfunc_17(arg0);
    }
    ptr = (Object **)&m_Field48;
    count = 3;
    do {
        (*ptr)->vfunc_17(arg0);
        ptr++;
        count--;
    } while (count);
    if (m_Field54) {
        ((Object *)m_Field54)->vfunc_17(arg0);
    }
    m_Field05 = (unsigned char)arg0;
}

} // namespace GenericWeaponHUD

