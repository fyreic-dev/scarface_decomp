// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/DrugWarsHUDTurfMenuItem.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDTurfMenuItem::vfunc_05 (0x005B0FA0, 52 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up a value from the given record and passes it to the owned component.
// ============================================================================
// bin: pc
// va: 0x005B0FA0
// what: Looks up a value from the given record and passes it to the owned component.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B0FA0.cpp --va 0x005B0FA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@DrugWarsHUDTurfMenuItem@DrugWarsHUD@@|vfunc_05@DrugWarsHUDTurfMenuItem@DrugWarsHUD@' --size 52

struct Unk_005B0FA0 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
};

struct Field38 {
    virtual void vfunc_00();
    virtual void vfunc_01(float);
};

extern "C" char DAT_0074FDEC[];
extern "C" int __cdecl sub_00491A70(int, int);
extern "C" float __cdecl sub_004C0880(int);

class Class_005B0FA0 {
  public:
    void sub_005B0FA0(int arg0);
    char m_pad00[0x38]; /* off 0x0 */
    Field38 m_Field38;  /* off 0x38 */
};

void Class_005B0FA0::sub_005B0FA0(int arg0) {
    Unk_005B0FA0 *ptr = (Unk_005B0FA0 *)arg0;
    int unk08 = ptr->unk08;
    float value = sub_004C0880(sub_00491A70((int)DAT_0074FDEC, unk08));
    m_Field38.vfunc_01(value);
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDTurfMenuItem::vfunc_03 (0x005B0FE0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005B0FE0.cpp --va 0x005B0FE0 --bin pc --match 'vfunc_03@GenericMenuItem@@|vfunc_03@GenericMenuItem@'
// bin: pc
// va: 0x005B0FE0
// unit: byte twin of xb 0x001AE620 (GenericMenuItem::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as GenericMenuItem::vfunc_03 (Proto 0x00181F50), which was matched first;
// its addresses and names were swapped for this function's.
// GenericMenuItem::vfunc_03 (Proto 0x001AE620, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GenericMenuItem
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual bool vfunc_03(bool a1);
    char m_pad04[0x1];
    bool m_Field05; // +0x05
};

bool GenericMenuItem::vfunc_03(bool a1)
{
    m_Field05 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDTurfMenuItem::vfunc_00 (0x005B3320, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// DrugWarsHUD::DrugWarsHUDTurfMenuItem::vfunc_00 (0x005B3320, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005B3340(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace DrugWarsHUD {

class DrugWarsHUDTurfMenuItem
{
public:
    virtual DrugWarsHUDTurfMenuItem* vfunc_00(int a1);
};

DrugWarsHUDTurfMenuItem* DrugWarsHUDTurfMenuItem::vfunc_00(int a1)
{
    sub_005B3340();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDTurfMenuItem::vfunc_01 (0x005B3390, 185 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DrugWarsHUD::DrugWarsHUDTurfMenuItem::vfunc_02 (PC 0x005B3450), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x005B3390
// what: Initializes controls and sets display parameters from packed color components.
// how: read
// tool: gpt-6.1-sol
extern "C" int DAT_00753b38;
extern "C" int DAT_00753b34;
extern "C" int DAT_00753b3c;
struct Color{unsigned char r,g,b,a;};
extern "C" Color DAT_007d597c;
extern "C" unsigned char DAT_007d597e;
extern "C" unsigned int DAT_007d5988;
extern "C" unsigned char DAT_007d598a;
extern "C" unsigned int DAT_007d598c;
extern "C" unsigned char DAT_007d598e;

struct VT
{
    virtual void s00();
    virtual void s01();
    virtual void s02(int);
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10(int);
    virtual void s11(int, int, int);
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29(int);
    virtual void s30();
    virtual void s31(unsigned char, unsigned char, unsigned char);
    void sub_005DB220(int, int, int, int);
};

struct VTC
{
    virtual void s00();
    virtual void s01();
    virtual void s02(int);
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10(int);
    virtual void s11(int, int, int);
    void sub_005A2750(int,int,int);
    void sub_005A2720(int);
};

extern "C" void __cdecl sub_005A2750(int);
extern "C" void __cdecl sub_005A2720(int);

class Class_005B3390
{
public:
    void sub_005B3390();
    char m_pad00[0x30];
    VT* m_Field30;
    VT* m_Field34;
    VT* m_Field38;
};

void Class_005B3390::sub_005B3390()
{
    VT* c = (VT*)((char*)this + 0x0c);
    c->sub_005DB220(DAT_00753b38, DAT_00753b34, DAT_00753b3c, 0);
    c->s02(1);
    if (m_Field34) {
        m_Field34->s31(DAT_007d597e,DAT_007d597c.g,DAT_007d597c.r);
    }
    if (m_Field30) m_Field30->s29(0);
    unsigned int g = DAT_007d5988;
    VTC* d = (VTC*)((char*)this + 0x38);
    d->s11(DAT_007d598a, (g >> 8) & 0xff, g & 0xff);
    unsigned int h = DAT_007d598c;
    d->sub_005A2750(DAT_007d598e,(h>>8)&0xff,h&0xff);
    d->sub_005A2720(0);
    d->s10(0);
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::DrugWarsHUDTurfMenuItem::vfunc_02 (0x005B3450, 185 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes controls and sets display parameters from packed color components.
// ============================================================================
// bin: pc
// va: 0x005B3450
// what: Initializes controls and sets display parameters from packed color components.
// how: read
// tool: gpt-6.1-sol
extern "C" int DAT_00753b34;
extern "C" int DAT_00753b38;
extern "C" int DAT_00753b3c;
struct Color{unsigned char r,g,b,a;};
extern "C" Color DAT_007d597c;
extern "C" unsigned char DAT_007d597e;
extern "C" unsigned int DAT_007d59a0;
extern "C" unsigned char DAT_007d59a2;
extern "C" unsigned int DAT_007d59a4;
extern "C" unsigned char DAT_007d59a6;

struct VT
{
    virtual void s00();
    virtual void s01();
    virtual void s02(int);
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10(int);
    virtual void s11(int, int, int);
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29(int);
    virtual void s30();
    virtual void s31(unsigned char, unsigned char, unsigned char);
    void sub_005DB220(int, int, int, int);
};

struct VTC
{
    virtual void s00();
    virtual void s01();
    virtual void s02(int);
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10(int);
    virtual void s11(int, int, int);
    void sub_005A2750(int,int,int);
    void sub_005A2720(int);
};

extern "C" void __cdecl sub_005A2750(int);
extern "C" void __cdecl sub_005A2720(int);

class Class_005B3450
{
public:
    void sub_005B3450();
    char m_pad00[0x30];
    VT* m_Field30;
    VT* m_Field34;
    VT* m_Field38;
};

void Class_005B3450::sub_005B3450()
{
    VT* c = (VT*)((char*)this + 0x0c);
    c->sub_005DB220(DAT_00753b34, DAT_00753b38, DAT_00753b3c, 0);
    c->s02(1);
    if (m_Field34) {
        m_Field34->s31(DAT_007d597e,DAT_007d597c.g,DAT_007d597c.r);
    }
    if (m_Field30) m_Field30->s29(0);
    unsigned int g = DAT_007d59a0;
    VTC* d = (VTC*)((char*)this + 0x38);
    d->s11(DAT_007d59a2, (g >> 8) & 0xff, g & 0xff);
    unsigned int h = DAT_007d59a4;
    d->sub_005A2750(DAT_007d59a6,(h>>8)&0xff,h&0xff);
    d->sub_005A2720(0);
    d->s10(0);
}

