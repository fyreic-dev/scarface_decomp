// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Text.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::frontend::Text::vfunc_07 (0x00673A00, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00673A00.cpp --va 0x00673A00 --bin pc --match 'vfunc_07@Text@frontend@pure3d@@|vfunc_07@Text@frontend@pure3d@'
// bin: pc
// va: 0x00673A00
// unit: byte twin of xb 0x00249120 (pure3d::frontend::Text::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::frontend::Text::vfunc_07 (Proto 0x00206410), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::frontend::Text::vfunc_07 (Proto 0x00249120, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d { namespace frontend {

class Text
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
};

void Text::vfunc_07(int a1)
{
    vfunc_14();
}

} }

// ============================================================================
// [VERIFIED] pure3d::frontend::Text::vfunc_15 (0x00673C10, 24 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets a status bit when a flag is on and a stored value exceeds another.
// ============================================================================
// bin: pc
// va: 0x00673C10
// what: Sets a status bit when a flag is on and a stored value exceeds another.
// tool: claude-haiku
class Class_00673C10
{
public:
    void sub_00673C10();
    char m_pad00[0x38];
    int m_38;
    int m_3c;
    char m_pad40[0x8];
    int m_48;
    char m_pad4c[0x7];
    unsigned char m_53;
};

void Class_00673C10::sub_00673C10()
{
    if (m_48 != 0) {
        int d = m_3c - m_38;
        if ((d & ~3) > 0) {
            m_53 |= 4;
        }
    }
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Text::vfunc_14 (0x00674200, 338 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Computes horizontal and vertical alignment offsets from content dimensions, optional scaling, and stored alignment flags.
// ============================================================================
// bin: pc
// va: 0x00674200
// what: Computes horizontal and vertical alignment offsets from content dimensions, optional scaling, and stored alignment flags.
// tool: gpt-6.1-sol
// how: read

struct Other { float sub_00678CD0(); };
struct Obj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual float v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual float v13(int);
};
extern "C" char DAT_008316A8[];
extern "C" Other* sub_00678E30();

class Class_00674200 {
public:
    char p0[0x2c];
    unsigned char m_2c;
    char p1[0x38 - 0x2d];
    int m_38;
    int m_3c;
    char p2[0x48 - 0x40];
    Obj* m_48;
    char p3[0x53 - 0x4c];
    unsigned char m_53;
    void sub_00673D60();
    void sub_006735F0(void* a, void* b);
    void sub_006736C0(int a, int b);
    void sub_00674200();
};

void Class_00674200::sub_00674200() {
    int bx = 0;
    unsigned di = 0;
    if (m_48 != 0 && ((m_3c - m_38) & ~3) > 0) {
        sub_00673D60();
        float f = 1.0f;
        short c;
        short d;
        if (m_53 & 4) {
            float tmp20 = sub_00678E30()->sub_00678CD0();
            short a;
            short b;
            sub_006735F0(&a, &b);
            float fb = (float)b;
            float r = m_48->v9();
            f = fb / (r / tmp20);
        }
        sub_006735F0(&c, &d);
        int ix = m_48->v13((int)DAT_008316A8) * f;
        int iy = m_48->v9() * f;
        unsigned m = m_2c;
        switch(m&7){case 1:bx=c-ix;break;case 4:bx=(c-ix)>>1;break;}
        switch((m>>3)&7){case 2:di=d-iy;break;case 4:di=(d-iy)>>1;break;}
        sub_006736C0(bx,di);
    }
}

// ============================================================================
// [VERIFIED] pure3d::frontend::Text::vfunc_03 (0x00674660, 30 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::frontend::Text::vfunc_03 (Proto 0x00206FC0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::frontend::Text::vfunc_03 (Proto 0x00674660, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_00674450(void);

namespace pure3d { namespace frontend {

class Text
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Text* vfunc_03(int a1);
};

Text* Text::vfunc_03(int a1)
{
    sub_00674450();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

} }

