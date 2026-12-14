// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ExoticsHUDMenuItem.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ExoticsHUD2::ExoticsHUDMenuItem::vfunc_05 (0x0059E9E0, 162 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Formats and assigns text and selected coordinates to an available target, then passes the normalized input flag to a second target.
// ============================================================================
// bin: pc
// va: 0x0059E9E0
// what: Formats and assigns text and selected coordinates to an available target, then passes the normalized input flag to a second target.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_0074CF4C[];
extern "C" int __cdecl sub_00491A70(int, int, int);
extern "C" void __cdecl sub_00438190(int, int);

struct Obj34 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(int,int);
    virtual void v34(int, int);
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(int,int,int);
};

struct Obj3C {
    void sub_00438190(int);
};

struct Req {
    char pad0[8];
    int a;
    int b;
    unsigned char flag;
};

struct Self {
    char pad0[0x34];
    Obj34* p34;
    char pad38[4];
    Obj3C* p3c;
    void sub_0059E9E0(Req* r);
};

void Self::sub_0059E9E0(Req* r) {
    int a = r->a;
    int b = r->b;
    unsigned char flag = r->flag;
    int local2;
    int local1;
    if (p34 != 0) {
        int t = sub_00491A70((int)DAT_0074CF4C, a, b);
        p34->v39(t, 0, 0);
        local1 = 0;
        local2 = 0;
        p34->v34((int)&local1, (int)&local2);
        int d = (b <= -1) ? 1 : 0;
        d = d - 1;
        d = d & 0xf;
        d = d + 0x55;
        p34->v33(d, local2);
    }
    if (p3c) {
        long z = 0;
        p3c->sub_00438190(flag != 0);
    }
}

// ============================================================================
// [VERIFIED] ExoticsHUD2::ExoticsHUDMenuItem::vfunc_01 (0x0059EA90, 67 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes this object's view position from global values and sends a fixed value to its attached object.
// ============================================================================
// bin: pc
// va: 0x0059EA90
// what: Refreshes this object's view position from global values and sends a fixed value to its attached object.
// how: read
// tool: gemini-4 (high effort)
struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int);
    void sub_005DB220(float, float, int, int);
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
    virtual void vfunc_29(int);
};

extern "C" float DAT_00753B34;
extern "C" float DAT_00753B38;
extern "C" int DAT_00753B3C;

class Class_0059EA90
{
public:
    void sub_0059EA90();
    char m_pad00[0xC];
    Field0C m_Field0C; // +0x0C
    char m_pad10[0x2C];
    Object* m_Field3C; // +0x3C
};

void Class_0059EA90::sub_0059EA90()
{
    m_Field0C.sub_005DB220(DAT_00753B38, DAT_00753B34, DAT_00753B3C, 0);
    m_Field0C.vfunc_02(1);
    if (m_Field3C) {
        m_Field3C->vfunc_29(200);
    }
}

// ============================================================================
// [VERIFIED] ExoticsHUD2::ExoticsHUDMenuItem::vfunc_03 (0x0059EAE0, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0059EAE0.cpp --va 0x0059EAE0 --bin pc --match 'vfunc_03@ExoticsHUDMenuItem@ExoticsHUD2@@|vfunc_03@ExoticsHUDMenuItem@ExoticsHUD2@'
// bin: pc
// va: 0x0059EAE0
// unit: byte twin of xb 0x0018B740 (ExoticsHUD2::ExoticsHUDMenuItem::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ExoticsHUD2::ExoticsHUDMenuItem::vfunc_03 (0x0018B740, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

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
    virtual void vfunc_17(int);
};

namespace ExoticsHUD2 {

class ExoticsHUDMenuItem
{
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
    char m_pad38[0x4];
    int m_Field3C; // +0x3C
};

void ExoticsHUDMenuItem::vfunc_03(int a1)
{
    int t1, t3, t5;

    t1 = m_Field34;
    if (m_Field34) {
        ((Object*)t1)->vfunc_17(a1);
    }
    t3 = m_Field30;
    if (m_Field30) {
        ((Object*)t3)->vfunc_17(a1);
    }
    t5 = m_Field3C;
    if (m_Field3C) {
        ((Object*)t5)->vfunc_17(a1);
    }
    m_Field05 = (unsigned char)a1;
}

}

// ============================================================================
// [VERIFIED] ExoticsHUD2::ExoticsHUDMenuItem::vfunc_02 (0x0059F190, 107 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Un-highlights the exotics menu item.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0059F190.cpp --va 0x0059F190 --bin pc --match '?sub_0059F190@'
// bin: pc
// va: 0x0059F190
// what: Un-highlights the exotics menu item.
// how: clean room, written from docs/cleanroom/SPEC-050-hud-menu-items-meters-and-small-hud-members.md
// tool: claude-opus-5-5

struct Colour3
{
    unsigned char m_Field00;
    unsigned char m_Field01;
    unsigned char m_Field02;
    unsigned char m_Field03;
};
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

namespace ExoticsHUD2
{
    class ExoticsHUDMenuItem
    {
    public:
        void sub_0059F190();
        char m_pad00[0x0C];
        MenuFader m_Fader;          // +0x0C
        char m_pad10[0x30 - 0x10];
        MenuText* m_Field30;        // +0x30
        MenuText* m_Field34;        // +0x34
        char m_pad38[4];
        MenuText* m_Field3C;        // +0x3C
    };
}

void ExoticsHUD2::ExoticsHUDMenuItem::sub_0059F190()
{
    MenuFader* fader = &m_Fader;
    fader->sub_005DB220(DAT_00753B34, DAT_00753B38, DAT_00753B3C, 0);
    fader->vfunc_02(1);
    if (m_Field30) {
        m_Field30->vfunc_31(DAT_007D5998.m_Field02, DAT_007D5998.m_Field01, DAT_007D5998.m_Field00);
        m_Field30->vfunc_29(0);
    }
    if (m_Field3C)
        m_Field3C->vfunc_29(0);
}

// ============================================================================
// [VERIFIED] ExoticsHUD2::ExoticsHUDMenuItem::vfunc_00 (0x0059F740, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// ExoticsHUD2::ExoticsHUDMenuItem::vfunc_00 (0x0059F740, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0059F120(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace ExoticsHUD2 {

class ExoticsHUDMenuItem
{
public:
    virtual ExoticsHUDMenuItem* vfunc_00(int a1);
};

ExoticsHUDMenuItem* ExoticsHUDMenuItem::vfunc_00(int a1)
{
    sub_0059F120();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] ExoticsHUD2::ExoticsHUDMenuItem::vfunc_04 (0x005C4550, 9 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ExoticsHUD2::ExoticsHUDMenuItem::vfunc_04 (0x00197060), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C4550
// what: Calls virtual method slot 1 on the embedded member object at +0x0C.
// tool: Gemini 4 Neon

struct Field0C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    void Call01() { vfunc_01(); }
};

namespace ExoticsHUD2 {

class ExoticsHUDMenuItem
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    char m_pad04[0x8];
    Field0C m_Field0C; // +0x0C
};

void ExoticsHUDMenuItem::vfunc_04()
{
    m_Field0C.Call01();
}

}

