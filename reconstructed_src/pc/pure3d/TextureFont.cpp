// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/TextureFont.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 13 functions matched (61.54%). NOT COMPLETE YET.
// The 5 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_24 (0x00447FE0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00447FE0.cpp --va 0x00447FE0 --bin pc --match 'vfunc_04@ControllerInputPointXBox@core@@|vfunc_04@ControllerInputPointXBox@core@'
// bin: pc
// va: 0x00447FE0
// unit: byte twin of xb 0x0002E690 (core::ControllerInputPointXBox::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// core::ControllerInputPointXBox::vfunc_04 (0x0002E690, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class ControllerInputPointXBox
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    char m_pad04[0x20];
    int m_Field24; // +0x24
};

int ControllerInputPointXBox::vfunc_04()
{
    return m_Field24;
}

}

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_12 (0x00699C90, 65 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Computes the height of multiline text including spacing after each newline.
// ============================================================================
// bin: pc
// va: 0x00699C90
// what: Computes the height of multiline text including spacing after each newline.
// how: read
// tool: claude-haiku
extern "C" float DAT_0072F994;

class Class_00699C90
{
public:
    float sub_00699C90(const unsigned short *p);
    char m_pad00[0x14];
    float m_Field14;
    char m_pad18[0x4];
    float m_Field1C;
};

float Class_00699C90::sub_00699C90(const unsigned short *p)
{
    if (p == 0) {
        return DAT_0072F994;
    }
    float sum = m_Field14;
    float t = m_Field1C + m_Field14;
    const unsigned short *q = p;
    unsigned short c = *q;
    while (c != 0) {
        if (c == 10) {
            sum = sum + t;
        }
        q++;
        c = *q;
    }
    return sum;
}

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_13 (0x00699CE0, 127 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the highest score among the lines of a text string, or a default value when the string is null.
// ============================================================================
// bin: pc
// va: 0x00699CE0
// what: Returns the highest score among the lines of a text string, or a default value when the string is null.
// tool: claude-haiku
extern "C" float DAT_0072F994;

class sub_00699CE0_Obj {
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual float v26(const unsigned short* p);
    float sub_00699CE0(const unsigned short* s);
};

float sub_00699CE0_Obj::sub_00699CE0(const unsigned short* s)
{
    if (s == 0) {
        return DAT_0072F994;
    }
    float best = 0.0f;
    int esi = 0;
    if (s[0] != 0) {
        do {
            float r = v26(&s[esi]);
            if (r > best) {
                best = r;
            }
            while (s[esi] != 0 && s[esi] != 0x0a) {
                esi++;
            }
            if (s[esi] == 0x0a) {
                esi++;
            }
        } while (s[esi] != 0);
    }
    return best;
}

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_14 (0x00699D60, 80 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00699D60
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_00699D60 (PC 0x00699D60, 80 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int, int);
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
    virtual int vfunc_32(int, int, int, int, int);
};

extern "C" int DAT_00831684;
extern "C" char sub_00584554[];

class Class_00699D60
{
public:
    int sub_00699D60(int a1);
    char m_pad00[0x24];
    int m_Field24; // +0x24
    char m_pad28[0x4];
    int m_Field2C; // +0x2C
};

int Class_00699D60::sub_00699D60(int a1)
{
    int r_eax, r_ecx;

    r_ecx = (int)this;
    r_eax = m_Field2C;
    r_ecx = a1;
    r_eax = *(int*)(r_eax + (r_ecx * 4));
    r_ecx = m_Field24;
    *(int*)(r_ecx + 16) = r_eax;
    if (r_eax) {
        r_eax = *(int*)(r_eax + 12);
    } else {
        r_eax = 0;
    }
    r_ecx = *(int*)(r_ecx + 12);
    ((Object*)r_ecx)->vfunc_05((int)sub_00584554, r_eax);
    r_eax = m_Field24;
    r_eax = *(int*)(r_eax + 12);
    r_ecx = DAT_00831684;
    r_eax = ((Object*)r_ecx)->vfunc_32(r_eax, 0, 8225, 0, 0);
    return r_eax;
}

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_17 (0x0069A550, 14 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TextureFont::vfunc_17 (Proto 0x0022FE20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::TextureFont::vfunc_17 (Proto 0x0069A550, 14 bytes)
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
};

extern "C" int DAT_00831684;

namespace pure3d {

class TextureFont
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
};

void TextureFont::vfunc_17()
{
    ((Object*)DAT_00831684)->vfunc_33();
}

}

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_21 (0x0069A670, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TextureFont::vfunc_21 (Proto 0x0022FF40), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0069A670
// what: 
// tool: the portal's starter code (no AI)

// pure3d::TextureFont::vfunc_21 (Proto 0x0069A670, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072F994;

namespace pure3d {

class TextureFont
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
    virtual void vfunc_21(float a1);
    char m_pad04[0x18];
    float m_Field1C; // +0x1C
};

void TextureFont::vfunc_21(float a1)
{
    if (a1 > DAT_0072F994) {
        m_Field1C = a1;
        return;
    }
    *(int*)((char*)this + 0x1C) = 0;
}

}

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_25 (0x0069A890, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069A890.cpp --va 0x0069A890 --bin pc --match 'sub_0069A890'
// bin: pc
// va: 0x0069A890
// unit: byte twin of xb 0x0004C6F0 (sub_0004C6F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0069A890 (0x0004C6F0, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_0069A890
{
public:
    void sub_0069A890(int a1);
    char m_pad00[0x24];
    int m_Field24; // +0x24
};

void Class_0069A890::sub_0069A890(int a1)
{
    int t2;

    if (a1) {
        ((Object*)a1)->vfunc_00();
    }
    t2 = m_Field24;
    if (m_Field24) {
        ((Object*)t2)->vfunc_01();
    }
    m_Field24 = a1;
}

// ============================================================================
// [VERIFIED] pure3d::TextureFont::vfunc_03 (0x0069AA00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::TextureFont::vfunc_03 (0x0069AA00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0069A930(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class TextureFont
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual TextureFont* vfunc_03(int a1);
};

TextureFont* TextureFont::vfunc_03(int a1)
{
    sub_0069A930();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

