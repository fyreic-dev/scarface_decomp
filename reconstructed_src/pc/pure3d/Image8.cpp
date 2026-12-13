// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Image8.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 12 of 13 functions matched (92.31%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_15 (0x0068BCE0, 13 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Image8::vfunc_15 (Proto 0x0021C6E0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Image8::vfunc_15 (Proto 0x0068BCE0, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Image8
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
    virtual int vfunc_15(int a1);
    char m_pad04[0x424];
    int m_Field428; // +0x428
};

int Image8::vfunc_15(int a1)
{
    m_Field428 = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_16 (0x0068BCF0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068BCF0.cpp --va 0x0068BCF0 --bin pc --match 'vfunc_16@Image8@pure3d@@|vfunc_16@Image8@pure3d@'
// bin: pc
// va: 0x0068BCF0
// unit: byte twin of xb 0x00263040 (pure3d::Image8::vfunc_16): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::Image8::vfunc_16 (Proto 0x0021C6F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Image8::vfunc_16 (Proto 0x00263040, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Image8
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
    virtual int vfunc_16();
    char m_pad04[0x424];
    int m_Field428; // +0x428
};

int Image8::vfunc_16()
{
    return m_Field428;
}

}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_12 (0x0068BD00, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes one byte into a grid buffer at the given column and row.
// ============================================================================
// bin: pc
// va: 0x0068BD00
// what: Writes one byte into a grid buffer at the given column and row.
// tool: claude-haiku
class Class_0068BD00
{
public:
    void sub_0068BD00(int a1, int a2, unsigned char a3);
    char m_pad00[0x0c];
    int m_0c;
    char m_pad10[0x10];
    int m_20;
};

void Class_0068BD00::sub_0068BD00(int a1, int a2, unsigned char a3)
{
    char* p = (char*)(m_20 + m_0c * a2 + a1);
    *p = a3;
}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_22 (0x0068BD20, 22 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads one byte from a grid buffer at the given column and row.
// ============================================================================
// bin: pc
// va: 0x0068BD20
// what: Reads one byte from a grid buffer at the given column and row.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_0021A850 (Proto 0x0021A850), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0068BD20 (Proto 0x0068BD20, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0068BD20
{
public:
    int sub_0068BD20(int a1, int a2);
    char m_pad00[0xC];
    int m_Field0C; // +0x0C
    char m_pad10[0x10];
    int m_Field20; // +0x20
};

int Class_0068BD20::sub_0068BD20(int a1, int a2)
{
    return *(unsigned char*)((m_Field0C * a2) + m_Field20 + a1);
}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_08 (0x0068BD40, 52 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets the image's size (its virtual function 7) and copies width times height bytes of pixels into it (+0x20).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068BD40.cpp --va 0x0068BD40 --bin pc --match '?SetImage@'
// bin: pc
// va: 0x0068BD40
// what: Sets the image's size (its virtual function 7) and copies width times height bytes of pixels into it (+0x20).
// tool: claude-fable-5-2

// pure3d::Image8::vfunc_08 (PC 0x0068BD40, 52 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void SetImage(int, int, unsigned char*)`). Member names are stand-ins read from this function's own instructions.

#include <string.h>

namespace pure3d {

class Image8
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int, int);
    virtual void SetImage(int width, int height, unsigned char* pixels);
    char m_pad04[0x1C];
    unsigned char* m_Field20; // +0x20  the pixels
};

void Image8::SetImage(int width, int height, unsigned char* pixels)
{
    vfunc_07(width, height);
    memcpy(m_Field20, pixels, width * height);
}

}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_07 (0x0068BD80, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Image8::vfunc_07 (Proto 0x0021C780), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x0068BD80
// what: Sets an 8-bit image's width and height and replaces its pixel buffer with a new one of one byte per pixel.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

extern "C" int __cdecl sub_0043CE00(...);
extern "C" void __cdecl sub_0043CE70(...);

extern "C" void __fastcall sub_0068BD80(char* value, int unused, int value2, int value3)
{
    int value4 = *(int*)((char*)(int)value + 0x20);
    *(int*)((char*)(int)value + 0xc) = value2;
    *(int*)((char*)(int)value + 0x10) = value3;
    sub_0043CE70((unsigned int)value4);
    *(int*)((char*)(int)value + 0x20) = (int)sub_0043CE00((unsigned int)(*(int*)((char*)(int)value + 0x10) * *(int*)((char*)(int)value + 0xc)));
    return;
}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_09 (0x0068BDC0, 191 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resizes a two-dimensional buffer and preserves the overlapping rectangle.
// ============================================================================
// bin: pc
// va: 0x0068BDC0
// what: Resizes a two-dimensional buffer and preserves the overlapping rectangle.
// how: read
// tool: gpt-6.1-sol
extern "C" void* __cdecl OperatorNew(unsigned int n);
extern "C" void __cdecl OperatorDelete(void* p);
extern "C" void* memset(void* d, int c, unsigned int n);
extern "C" void* memcpy(void* d, const void* s, unsigned int n);

struct Grid {
    char p0[0xc];
    int w;
    int h;
    char p1[0xc];
    char* data;
};

extern "C" void __fastcall sub_0068BDC0(Grid* self, void* dummy, int a1, int a2) {
    int v14 = self->w;
    if (v14 >= a1) v14 = a1;
    int v10 = self->h;
    if (v10 >= a2) v10 = a2;
    char* nd = (char*)OperatorNew(a1 * a2);
    memset(nd, 0, a1 * a2);
    char* old = self->data;
    if (old) {
        char* src = old;
        char* dst = nd;
        for (int count=v10; count>0; --count) {
                memcpy(dst, src, v14);
                dst += a1;
                src += self->w;
            }
        self->w = a1;
        self->h = a2;
        OperatorDelete(self->data);
    }
    self->data = nd;
}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_11 (0x0068BE80, 26 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Image8::vfunc_11 (Proto 0x0021C890), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Image8::vfunc_11 (Proto 0x0068BE80, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Image8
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
    virtual int vfunc_11(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x10];
    int m_Field20; // +0x20
};

int Image8::vfunc_11(int a1, int a2)
{
    return *(int*)((int)this + (*(unsigned char*)((m_Field0C * a2) + m_Field20 + a1) * 4) + 40);
}

}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_18 (0x0068BEB0, 44 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies the given number of colours into the image's 256-colour palette (+0x28), clearing the palette first unless all 256 are given.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068BEB0.cpp --va 0x0068BEB0 --bin pc --match '?SetPalette@'
// bin: pc
// va: 0x0068BEB0
// what: Copies the given number of colours into the image's 256-colour palette (+0x28), clearing the palette first unless all 256 are given.
// tool: claude-fable-5-2

// pure3d::Image8::vfunc_18 (PC 0x0068BEB0, 44 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void SetPalette(unsigned int*, int)`). Member names are stand-ins read from this function's own instructions.
// Note: esi is not known here (left as 0).

#include <string.h>

namespace pure3d {

class Image8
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
    virtual void SetPalette(unsigned int* colours, int count);
    char m_pad04[0x24];
    unsigned int m_Field28[256]; // +0x28  the palette
};

void Image8::SetPalette(unsigned int* colours, int count)
{
    if (count != 256) {
        memset(m_Field28, 0, sizeof(m_Field28));
    }
    memcpy(m_Field28, colours, count * 4);
}

}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_17 (0x0068BEE0, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Image8::vfunc_17 (Proto 0x0021C8F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Image8::vfunc_17 (Proto 0x0068BEE0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Image8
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
    virtual int vfunc_17(int a1, int a2);
};

int Image8::vfunc_17(int a1, int a2)
{
    *(int*)((int)this + (a1 * 4) + 40) = a2;
    return a2;
}

}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_19 (0x0068BEF0, 11 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Image8::vfunc_19 (Proto 0x0021C900), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Image8::vfunc_19 (Proto 0x0068BEF0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Image8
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
    virtual int vfunc_19(int a1);
};

int Image8::vfunc_19(int a1)
{
    return *(int*)((int)this + (a1 * 4) + 40);
}

}

// ============================================================================
// [VERIFIED] pure3d::Image8::vfunc_13 (0x0068BF00, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Fills the image's pixels (+0x20, width +0x0C times height +0x10 bytes) with one palette index.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068BF00.cpp --va 0x0068BF00 --bin pc --match '?Clear@'
// bin: pc
// va: 0x0068BF00
// what: Fills the image's pixels (+0x20, width +0x0C times height +0x10 bytes) with one palette index.
// tool: claude-fable-5-2

// pure3d::Image8::vfunc_13 (PC 0x0068BF00, 49 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void Clear(unsigned int)`). Member names are stand-ins read from this function's own instructions.
// Note: ebx is not known here (left as 0).

#include <string.h>

namespace pure3d {

class Image8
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
    virtual void Clear(unsigned int colour);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    char m_pad14[0xC];
    unsigned char* m_Field20; // +0x20  the pixels
};

void Image8::Clear(unsigned int colour)
{
    memset(m_Field20, colour, m_Field10 * m_Field0C);
}

}

