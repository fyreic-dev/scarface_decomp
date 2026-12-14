// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Image32.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 7 functions matched (71.43%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Image32::vfunc_08 (0x0068BF80, 56 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the image's size (its virtual function 7) and copies width times height four-byte pixels into it (+0x20).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068BF80.cpp --va 0x0068BF80 --bin pc --match '?SetImage@'
// bin: pc
// va: 0x0068BF80
// what: Sets the image's size (its virtual function 7) and copies width times height four-byte pixels into it (+0x20).
// tool: claude-fable-5-2

// pure3d::Image32::vfunc_08 (PC 0x0068BF80, 56 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void SetImage(int, int, unsigned char*)`). Member names are stand-ins read from this function's own instructions.

#include <string.h>

namespace pure3d {

class Image32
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

void Image32::SetImage(int width, int height, unsigned char* pixels)
{
    vfunc_07(width, height);
    memcpy(m_Field20, pixels, width * height * 4);
}

}

// ============================================================================
// [VERIFIED] pure3d::Image32::vfunc_07 (0x0068BFC0, 53 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Replaces the stored buffer with a new one sized for the given width and height, freeing the old one.
// ============================================================================
// bin: pc
// va: 0x0068BFC0
// what: Replaces the stored buffer with a new one sized for the given width and height, freeing the old one.
// tool: claude-haiku
void OperatorDelete(void* p);
void* OperatorNew(int n);

class Cls_0068BFC0 {
public:
  char pad00[0x0c];
  int m_0c;
  int m_10;
  char pad14[0x0c];
  void* m_20;
  void sub_0068BFC0(int a1, int a2);
};

void Cls_0068BFC0::sub_0068BFC0(int a1, int a2) {
  void* old = m_20;
  m_0c = a1;
  m_10 = a2;
  OperatorDelete(old);
  m_20 = OperatorNew(m_10 * m_0c * 4);
}

// ============================================================================
// [VERIFIED] pure3d::Image32::vfunc_11 (0x0068C0E0, 21 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads one 32-bit value from a grid table at the given column and row.
// ============================================================================
// bin: pc
// va: 0x0068C0E0
// what: Reads one 32-bit value from a grid table at the given column and row.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_0021F770 (Proto 0x0021F770), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0068C0E0 (Proto 0x0068C0E0, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0068C0E0
{
public:
    int sub_0068C0E0(int a1, int a2);
    char m_pad00[0xC];
    int m_Field0C; // +0x0C
    char m_pad10[0x10];
    int m_Field20; // +0x20
};

int Class_0068C0E0::sub_0068C0E0(int a1, int a2)
{
    return *(int*)(m_Field20 + ((m_Field0C * a2) + a1) * 4);
}

// ============================================================================
// [VERIFIED] pure3d::Image32::vfunc_12 (0x0068C100, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Writes one 32-bit value into a grid table at the given column and row.
// ============================================================================
// bin: pc
// va: 0x0068C100
// what: Writes one 32-bit value into a grid table at the given column and row.
// tool: claude-haiku
class Class_0068C100
{
public:
    void sub_0068C100(int a1, int a2, int a3);
    char m_pad00[0xc];
    int m_Field0C; // +0x0c
    char m_pad10[0x10];
    int* m_Field20; // +0x20 (approximate type)
};

void Class_0068C100::sub_0068C100(int a1, int a2, int a3)
{
    m_Field20[m_Field0C * a2 + a1] = a3;
}

// ============================================================================
// [VERIFIED] pure3d::Image32::vfunc_13 (0x0068C120, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears the colour, depth and/or stencil buffers chosen by the mask, using the stored clear values.
// ============================================================================
// bin: pc
// va: 0x0068C120
// what: Clears the colour, depth and/or stencil buffers chosen by the mask, using the stored clear values.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068C120.cpp --va 0x0068C120 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match '?Clear@' --size 46

// origin-what: Clears the colour, depth and/or stencil buffers chosen by the mask, using the stored clear values.
// origin-tool: the portal's starter code, named by claude-fable-5-2

// pure3d::Image32::Clear (PC 0x0068C120, 46 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void Clear(unsigned int)`). The argument and member types below are stand-ins read from
// this function's own instructions, not that declaration's.

namespace pure3d {

class Image32 {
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
    virtual int Clear(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    char m_pad14[0xC];
    int m_Field20; // +0x20
};

int Image32::Clear(int arg0) {
    int *ptr = (int *)m_Field20;
    int i;

    for (i = 0; i < m_Field10 * m_Field0C; i++) {
        *ptr++ = arg0;
    }
    return (int)ptr;
}

} // namespace pure3d

