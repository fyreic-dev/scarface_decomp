// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/VehicleSelectionHUDMenuItem.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_05 (0x005B1D80, 54 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1D80
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1D80.cpp --va 0x005B1D80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@VehicleSelectionHUDMenuItem@VehicleSelectionHUD@@|vfunc_05@VehicleSelectionHUDMenuItem@VehicleSelectionHUD@' --size 54

// unit: same source as xb 0x001AF040 (VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_05): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_05 (0x001AF040, 55 bytes)

struct Unk_005B1D80
{
    char pad_00[8]; // +0x00
    int unk08;      // +0x08
    int unk0C;      // +0x0C
};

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
    virtual int vfunc_39(int, int, int);
};

extern "C" char DAT_00750214[];
extern "C" int __cdecl sub_00491A70(int, int, int);

namespace VehicleSelectionHUD {

class VehicleSelectionHUDMenuItem
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05(int a1);
    char m_pad04[0x30];
    Field34* m_Field34; // +0x34
};

int VehicleSelectionHUDMenuItem::vfunc_05(int arg0)
{
    Unk_005B1D80* ptr = (Unk_005B1D80*)arg0;
    int result = ptr->unk08;
    int value = ptr->unk0C;
    if (m_Field34) {
        result = sub_00491A70((int)DAT_00750214, value, result);
        result = m_Field34->vfunc_39(result, 0, 0);
    }
    return result;
}

}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_00 (0x005B3FB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_00 (0x005B3FB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005B1D10(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace VehicleSelectionHUD {

class VehicleSelectionHUDMenuItem
{
public:
    virtual VehicleSelectionHUDMenuItem* vfunc_00(int a1);
};

VehicleSelectionHUDMenuItem* VehicleSelectionHUDMenuItem::vfunc_00(int a1)
{
    sub_005B1D10();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_01 (0x005B3FD0, 79 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sends three color channels to a linked object, then notifies a sub-object with a fixed value.
// ============================================================================
// bin: pc
// va: 0x005B3FD0
// what: Sends three color channels to a linked object, then notifies a sub-object with a fixed value.
// tool: claude-haiku
extern "C" int DAT_007d597c;
extern "C" int DAT_00753b3c;
extern "C" int DAT_00753b34;
extern "C" int DAT_00753b38;

class Obj_005B3FD0 {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31(unsigned char a, unsigned char b, unsigned char c) {}
};

class SubX_005B3FD0 {
public:
    void sub_005DB220(int a, int b, int c, int d);
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2(int a) {}
};

class Class_005B3FD0 {
public:
    void sub_005B3FD0();
    char pad0[0x34];
    Obj_005B3FD0* m34;
};

void Class_005B3FD0::sub_005B3FD0() {
    if (m34 != 0) {
        unsigned char* g = (unsigned char*)&DAT_007d597c;
        m34->v31(g[2], g[1], g[0]);
    }
    int a = DAT_00753b3c;
    int b = DAT_00753b34;
    int c = DAT_00753b38;
    SubX_005B3FD0* x = (SubX_005B3FD0*)((char*)this + 0xc);
    x->sub_005DB220(c, b, a, 0);
    x->v2(1);
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_02 (0x005B4020, 122 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Un-highlights the vehicle selection menu item.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005B4020.cpp --va 0x005B4020 --bin pc --match '?sub_005B4020@'
// bin: pc
// va: 0x005B4020
// what: Un-highlights the vehicle selection menu item.
// how: clean room, written from docs/cleanroom/SPEC-050-hud-menu-items-meters-and-small-hud-members.md
// tool: claude-opus-5-5

struct Colour3
{
    unsigned char m_Field00;
    unsigned char m_Field01;
    unsigned char m_Field02;
    unsigned char m_Field03;
};
extern Colour3 DAT_007D597C;
extern Colour3 DAT_007D5998;

class MenuText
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
    virtual void vfunc_30();
    virtual void vfunc_31(unsigned char a, unsigned char b, unsigned char c);
};
extern float DAT_00753B34;     // 200.0
extern float DAT_00753B38;     // 75.0
extern float DAT_00753B3C;     // 300.0

class MenuFader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    void sub_005DB220(float a1, float a2, float a3, int a4);
};

namespace VehicleSelectionHUD
{
    class VehicleSelectionHUDMenuItem
    {
    public:
        void sub_005B4020();
        char m_pad00[0x0C];
        MenuFader m_Fader;          // +0x0C
        char m_pad10[0x30 - 0x10];
        MenuText* m_Field30;        // +0x30
        MenuText* m_Field34;        // +0x34
    };
}

void VehicleSelectionHUD::VehicleSelectionHUDMenuItem::sub_005B4020()
{
    if (m_Field34)
        m_Field34->vfunc_31(DAT_007D597C.m_Field02, DAT_007D597C.m_Field01, DAT_007D597C.m_Field00);
    MenuFader* fader = &m_Fader;
    fader->sub_005DB220(DAT_00753B34, DAT_00753B38, DAT_00753B3C, 0);
    fader->vfunc_02(1);
    if (m_Field30) {
        m_Field30->vfunc_31(DAT_007D5998.m_Field02, DAT_007D5998.m_Field01, DAT_007D5998.m_Field00);
        m_Field30->vfunc_29(0);
    }
}

// ============================================================================
// [VERIFIED] VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_03 (0x005B68A0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B68A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B68A0.cpp --va 0x005B68A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@VehicleSelectionHUDMenuItem@VehicleSelectionHUD@@|vfunc_03@VehicleSelectionHUDMenuItem@VehicleSelectionHUD@' --size 42

// Same machine code as VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_03 (0x001AF080), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSelectionHUD::VehicleSelectionHUDMenuItem::vfunc_03 (0x005B68A0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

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

namespace VehicleSelectionHUD {

class VehicleSelectionHUDMenuItem {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
    char m_pad04[0x1];
    unsigned char m_Field05; // +0x05
    char m_pad06[0x2A];
    int m_Field30; // +0x30
    int m_Field34; // +0x34
};

void VehicleSelectionHUDMenuItem::vfunc_03(int a1) {
    int ptr_34;
    int ptr_30;

    ptr_34 = m_Field34;
    if (m_Field34) {
        ((Object *)ptr_34)->vfunc_17(a1);
    }
    ptr_30 = m_Field30;
    if (m_Field30) {
        ((Object *)ptr_30)->vfunc_17(a1);
    }
    m_Field05 = (unsigned char)a1;
}

} // namespace VehicleSelectionHUD

