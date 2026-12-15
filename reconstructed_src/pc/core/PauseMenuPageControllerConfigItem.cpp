// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/PauseMenuPageControllerConfigItem.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::PauseMenuPageControllerConfigItem::vfunc_05 (0x005E26F0, 355 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates an entry's flag and linked controls' text, position, and visibility using named configuration values and a formatted numeric value.
// ============================================================================
// bin: pc
// va: 0x005E26F0
// what: Updates an entry's flag and linked controls' text, position, and visibility using named configuration values and a formatted numeric value.
// tool: gpt-6-astra
// how: read

extern "C" {
const char* __cdecl sub_00491A70(const char* a, const char* b);
bool __cdecl IsNonEmptyNonExcludedName(const char* s);
extern char DAT_00758018[];
extern char DAT_00757FF0[];
extern char DAT_00757FCC[];
extern char DAT_00757F9C[];
extern char DAT_00757F78[];
extern char DAT_00757F54[];
extern char DAT_0072FC64[];
extern char DAT_00757F28[];
const char* __cdecl sub_004C0D70(const char* fmt, int v);
}
extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
struct Flag{bool value;};

struct VT {
    virtual void d0() {} virtual void d1() {} virtual void d2() {} virtual void d3() {}
    virtual void d4() {} virtual void d5() {} virtual void d6() {} virtual void d7() {}
    virtual void d8() {} virtual void d9() {} virtual void d10() {} virtual void d11() {}
    virtual void d12() {} virtual void d13() {} virtual void d14() {} virtual void d15() {}
    virtual void d16() {}
    virtual void v17(bool a);
    virtual void d18() {} virtual void d19() {} virtual void d20() {} virtual void d21() {}
    virtual void d22() {} virtual void d23() {} virtual void d24() {} virtual void d25() {}
    virtual void d26() {} virtual void d27() {} virtual void d28() {} virtual void d29() {}
    virtual void d30() {} virtual void d31() {} virtual void d32() {}
    virtual void v33(int a, int b);
    virtual void v34(int* a, int* b);
    virtual void d35() {} virtual void d36() {} virtual void d37() {} virtual void d38() {}
    virtual void v39(void* a, int b, int c);
};

struct Ent {
    char pad[8];
    const char* name;
    void sub_005C4510(Flag v);
};

struct Self {
    char pad[0x34];
    void* f34;
    void* f38;
    void* f3c;
    void* f40;
    void sub_005E26F0(Ent* e);
};

void Self::sub_005E26F0(Ent* e)
{
    const char* name = e->name;
    Flag n1 = {IsNonEmptyNonExcludedName(sub_00491A70(DAT_00758018, name))};
    e->sub_005C4510(n1);
    bool n2 = IsNonEmptyNonExcludedName(sub_00491A70(DAT_00757FF0, name));
    const char* s3 = sub_00491A70(DAT_00757FCC, name);
    VT* A = (VT*)f34;
    if (A) {
        int y = 0, x = 0;
        ((VT*)f34)->v34((int*)&y, &x);
        ((VT*)f34)->v33(n2 ? 0xe6 : 0xd2, x);
        ((VT*)f34)->v39((void*)s3, 0, 0);
    }
    int r = atoi(sub_00491A70(DAT_00757F9C, name));
    VT* B = (VT*)f38;
    if (B) {
        ((VT*)f38)->v17(true);
        if (n1.value) {
            const char* p;
            if (r > -1 && r <= 200) p = sub_004C0D70(DAT_00757F78,r);
            else p = DAT_00757F54;
            ((VT*)f38)->v39((void*)p, 0, 0);
        } else {
            ((VT*)f38)->v39((void*)DAT_0072FC64, 0, 0);
        }
    }
    bool n3=IsNonEmptyNonExcludedName(sub_00491A70(DAT_00757F28, name));
    VT* C = (VT*)f3c;
    VT* D = (VT*)f40;
    if (f3c) ((VT*)f3c)->v17(n3);
    if (f40) ((VT*)f40)->v17(n3);
}

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::PauseMenuPageControllerConfigItem::vfunc_01 (0x005E2A80, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Highlights the controller-config item: the highlight colour, then alpha 150.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E2A80.cpp --va 0x005E2A80 --bin pc --match '?sub_005E2A80@'
// bin: pc
// va: 0x005E2A80
// what: Highlights the controller-config item: the highlight colour, then alpha 150.
// how: clean room, written from docs/cleanroom/SPEC-048-pause-menu-pages-and-items.md
// tool: claude-opus-5-5

struct Colour3
{
    unsigned char m_Field00;
    unsigned char m_Field01;
    unsigned char m_Field02;
    unsigned char m_Field03;
};
extern Colour3 DAT_007D597C;

class PauseMenuText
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

namespace PauseMenuPageControllerConfig
{
    class PauseMenuPageControllerConfigItem
    {
    public:
        void sub_005E2A80();
        char m_pad00[0x30];
        PauseMenuText* m_Field30;       // +0x30
        PauseMenuText* m_Field34;       // +0x34
    };
}

void PauseMenuPageControllerConfig::PauseMenuPageControllerConfigItem::sub_005E2A80()
{
    if (m_Field34)
        m_Field34->vfunc_31(DAT_007D597C.m_Field02, DAT_007D597C.m_Field01, DAT_007D597C.m_Field00);
    if (m_Field30)
        m_Field30->vfunc_29(150);
}

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::PauseMenuPageControllerConfigItem::vfunc_02 (0x005E2AC0, 54 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Un-highlights the controller-config item: the plain colour, then alpha 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E2AC0.cpp --va 0x005E2AC0 --bin pc --match '?sub_005E2AC0@'
// bin: pc
// va: 0x005E2AC0
// what: Un-highlights the controller-config item: the plain colour, then alpha 0.
// how: clean room, written from docs/cleanroom/SPEC-048-pause-menu-pages-and-items.md
// tool: claude-opus-5-5

struct Colour3
{
    unsigned char m_Field00;
    unsigned char m_Field01;
    unsigned char m_Field02;
    unsigned char m_Field03;
};
extern Colour3 DAT_007D5990;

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
namespace PauseMenuPageControllerConfig
{
    class PauseMenuPageControllerConfigItem
    {
    public:
        void sub_005E2AC0();
        char m_pad00[0x30];
        MenuText* m_Field30;        // +0x30
        MenuText* m_Field34;        // +0x34
    };
}

void PauseMenuPageControllerConfig::PauseMenuPageControllerConfigItem::sub_005E2AC0()
{
    if (m_Field34)
        m_Field34->vfunc_31(DAT_007D5990.m_Field02, DAT_007D5990.m_Field01, DAT_007D5990.m_Field00);
    if (m_Field30)
        m_Field30->vfunc_29(0);
}

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::PauseMenuPageControllerConfigItem::vfunc_03 (0x005E3AE0, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E3AE0
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// PauseMenuPageControllerConfig::PauseMenuPageControllerConfigItem::vfunc_03 (PC 0x005E3AE0, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field3C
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

struct Field40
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

extern "C" void __stdcall sub_005E1EA0(int);

namespace PauseMenuPageControllerConfig {

class PauseMenuPageControllerConfigItem
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
    char m_pad04[0x38];
    Field3C* m_Field3C; // +0x3C
    Field40* m_Field40; // +0x40
};

void PauseMenuPageControllerConfigItem::vfunc_03(int a1)
{
    sub_005E1EA0(a1);
    if (m_Field3C) {
        m_Field3C->vfunc_17(a1);
    }
    if (m_Field40) {
        m_Field40->vfunc_17(a1);
    }
}

}

