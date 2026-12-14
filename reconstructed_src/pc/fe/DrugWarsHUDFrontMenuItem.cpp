// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/DrugWarsHUDFrontMenuItem.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_05 (0x005B1140, 132 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably looks up two values from a request and forwards them to two linked objects, setting one's state from the result.
// ============================================================================
// bin: pc
// va: 0x005B1140
// what: Probably looks up two values from a request and forwards them to two linked objects, setting one's state from the result.
// tool: claude-haiku
extern "C" char DAT_0074FF78;
extern "C" char DAT_0074FF5C;
extern "C" char DAT_0073BB10;
extern "C" int __cdecl sub_00491A70(...);
extern "C" int (__cdecl* DAT_0072F1F0)(int);

struct VI {
    virtual void v00() {} virtual void v01() {} virtual void v02() {} virtual void v03() {}
    virtual void v04() {} virtual void v05() {} virtual void v06() {} virtual void v07() {}
    virtual void v08() {} virtual void v09() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {}
    virtual void v17(int a) {}
    virtual void v18() {} virtual void v19() {} virtual void v20() {} virtual void v21() {}
    virtual void v22() {} virtual void v23() {} virtual void v24() {} virtual void v25() {}
    virtual void v26() {} virtual void v27() {} virtual void v28() {} virtual void v29() {}
    virtual void v30() {} virtual void v31() {} virtual void v32() {} virtual void v33() {}
    virtual void v34() {} virtual void v35() {} virtual void v36() {} virtual void v37() {}
    virtual void v38() {}
    virtual void v39(int a, int b, int c) {}
    void sub_00438190(int a);
};

struct Req { char p0[8]; int f8; int fc; };

struct Ctx {
    char pad[0x34];
    VI* m34;
    VI* m38;
    void sub_005B1140(Req* a1);
};

void Ctx::sub_005B1140(Req* a1) {
    int edi = a1->f8;
    int ebx = a1->fc;
    if (m34) {
        int r = sub_00491A70((int)&DAT_0074FF78, edi, ebx, (int)&DAT_0073BB10);
        m34->v39(r, 0, 0);
    }
    if (m38) {
        int r = sub_00491A70((int)&DAT_0074FF5C, edi, ebx);
        edi = DAT_0072F1F0(r);
        if (edi < 0) {
            m38->v17(0);
            return;
        }
        m38->v17(1);
        m38->sub_00438190(edi);
    }
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_03 (0x005B11D0, 55 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B11D0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B11D0.cpp --va 0x005B11D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@DrugWarsHUDFrontMenuItem@DrugWarsHUD@@|vfunc_03@DrugWarsHUDFrontMenuItem@DrugWarsHUD@' --size 55

// Same machine code as DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_03 (0x001B7D40), which was matched first;
// its addresses and names were swapped for this function's.
// DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_03 (0x005B11D0, 55 bytes)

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

namespace DrugWarsHUD {

class DrugWarsHUDFrontMenuItem {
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
    int m_Field38; // +0x38
};

void DrugWarsHUDFrontMenuItem::vfunc_03(int arg0) {
    Object *ptr;

    ptr = (Object *)m_Field34;
    if (ptr) {
        ptr->vfunc_17(arg0);
    }
    ptr = (Object *)m_Field30;
    if (ptr) {
        ptr->vfunc_17(arg0);
    }
    ptr = (Object *)m_Field38;
    if (ptr) {
        ptr->vfunc_17(arg0);
    }
    m_Field05 = (unsigned char)arg0;
}

} // namespace DrugWarsHUD

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_00 (0x005B3510, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_00 (0x005B3510, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005B10B0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace DrugWarsHUD {

class DrugWarsHUDFrontMenuItem
{
public:
    virtual DrugWarsHUDFrontMenuItem* vfunc_00(int a1);
};

DrugWarsHUDFrontMenuItem* DrugWarsHUDFrontMenuItem::vfunc_00(int a1)
{
    sub_005B10B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_01 (0x005B3530, 97 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Highlights the drug wars front menu item with a fade.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005B3530.cpp --va 0x005B3530 --bin pc --match '?sub_005B3530@'
// bin: pc
// va: 0x005B3530
// what: Highlights the drug wars front menu item with a fade.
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

namespace DrugWarsHUD
{
    class DrugWarsHUDFrontMenuItem
    {
    public:
        void sub_005B3530();
        char m_pad00[0x0C];
        MenuFader m_Fader;          // +0x0C
        char m_pad10[0x30 - 0x10];
        MenuText* m_Field30;        // +0x30
        MenuText* m_Field34;        // +0x34
    };
}

void DrugWarsHUD::DrugWarsHUDFrontMenuItem::sub_005B3530()
{
    MenuFader* fader = &m_Fader;
    fader->sub_005DB220(DAT_00753B38, DAT_00753B34, DAT_00753B3C, 0);
    fader->vfunc_02(1);
    if (m_Field34)
        m_Field34->vfunc_31(DAT_007D597C.m_Field02, DAT_007D597C.m_Field01, DAT_007D597C.m_Field00);
    if (m_Field30)
        m_Field30->vfunc_29(0);
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDFrontMenuItem::vfunc_02 (0x005B35A0, 97 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Un-highlights the drug wars front menu item with a fade.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005B35A0.cpp --va 0x005B35A0 --bin pc --match '?sub_005B35A0@'
// bin: pc
// va: 0x005B35A0
// what: Un-highlights the drug wars front menu item with a fade.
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

namespace DrugWarsHUD
{
    class DrugWarsHUDFrontMenuItem
    {
    public:
        void sub_005B35A0();
        char m_pad00[0x0C];
        MenuFader m_Fader;          // +0x0C
        char m_pad10[0x30 - 0x10];
        MenuText* m_Field30;        // +0x30
        MenuText* m_Field34;        // +0x34
    };
}

void DrugWarsHUD::DrugWarsHUDFrontMenuItem::sub_005B35A0()
{
    MenuFader* fader = &m_Fader;
    fader->sub_005DB220(DAT_00753B34, DAT_00753B38, DAT_00753B3C, 0);
    fader->vfunc_02(1);
    if (m_Field34)
        m_Field34->vfunc_31(DAT_007D597C.m_Field02, DAT_007D597C.m_Field01, DAT_007D597C.m_Field00);
    if (m_Field30)
        m_Field30->vfunc_29(0);
}

