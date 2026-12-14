// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/TextureBuilder.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 7 functions matched (57.14%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::TextureBuilder::vfunc_09 (0x0068A6F0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument in the field at +0x28 and returns it.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068A6F0.cpp --va 0x0068A6F0 --bin pc --match 'sub_0068A6F0'
// bin: pc
// va: 0x0068A6F0
// what: Stores its argument in the field at +0x28 and returns it.
// how: twin
// unit: byte twin of xb 0x000DCD10 (xb_000DCD10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class Class_0068A6F0
{
public:
    int sub_0068A6F0(int a1);
    char m_pad00[0x28];
    int m_Field28; // +0x28
};

int Class_0068A6F0::sub_0068A6F0(int a1)
{
    m_Field28 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] pure3d::TextureBuilder::vfunc_10 (0x0068ADC0, 22 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0068ADC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068ADC0.cpp --va 0x0068ADC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@TextureBuilder@pure3d@@|vfunc_10@TextureBuilder@pure3d@' --size 22

// unit: byte twin of xb 0x00262190 (pure3d::TextureBuilder::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::TextureBuilder::vfunc_10 (Proto 0x0021B7E0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::TextureBuilder::vfunc_10 (Proto 0x00262190, 22 bytes)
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
    virtual int vfunc_14(int);
};

namespace pure3d {

class TextureBuilder {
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
    virtual int vfunc_10();
    int m_Field04; // +0x04
    char m_pad08[0x14];
    int m_Field1C; // +0x1C
};

struct Unk_0068ADC0 {
    char pad_00[0xC]; /* off 0x0 */
    void *unk0C;      /* off 0xC */
};

int TextureBuilder::vfunc_10() {
    Unk_0068ADC0 *obj;
    int result;

    result = m_Field04;
    if (result) {
        obj = (Unk_0068ADC0 *)result;
        result = (int)obj->unk0C;
        result = ((Object *)result)->vfunc_14(m_Field1C);
    }
    return result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::TextureBuilder::vfunc_03 (0x0068ADE0, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Texture builder: when it has a target (+0x04), copies the given bytes straight into its buffer at +0x14.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0068ADE0.cpp --va 0x0068ADE0 --bin pc
// bin: pc
// va: 0x0068ADE0
// what: Texture builder: when it has a target (+0x04), copies the given bytes straight into its buffer at +0x14.
// unit: the 2003 engine's pure3d library; /G7 (the /G6 row gives other bytes)
// how: written from the PC disassembly; name and declaration from the 2003 Hit & Run reference pack (hnr-src-2003), checked here by the compiler
// tool: claude-opus-5-5

// hnr-src-2003: the 2003 engine declares this function as `virtual void __thiscall TextureBuilder::DirectCopy(unsigned char *, int)`.

#include <string.h>

namespace pure3d {
class TextureBuilder
{
public:
    virtual void DirectCopy(unsigned char* data, int size);
    int m_Field04;              // +0x04
    char m_pad08[0xC];
    unsigned char* m_Field14;   // +0x14
};

void TextureBuilder::DirectCopy(unsigned char* data, int size)
{
    if (m_Field04 != 0)
    {
        memcpy(m_Field14, data, size);
    }
}
}

// ============================================================================
// [VERIFIED] pure3d::TextureBuilder::vfunc_05 (0x0068AE10, 22 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0068AE10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068AE10.cpp --va 0x0068AE10 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@TextureBuilder@pure3d@@|vfunc_05@TextureBuilder@pure3d@' --size 22

// unit: same source as xb 0x002621E0 (pure3d::TextureBuilder::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

namespace pure3d {

struct Unk_0068AE10_2 {
    char pad_00[0x54]; /* off 0x0 */
    int unk54;         /* off 0x54 */
};

class TextureBuilder {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    int m_Field04; // +0x04
    char m_pad08[0x4];
    int m_Field0C; // +0x0C
    char m_pad10[0x4];
    int m_Field14; // +0x14
};

int TextureBuilder::vfunc_05() {
    if (m_Field04 && m_Field14) {
        Unk_0068AE10_2 *obj = (Unk_0068AE10_2 *)m_Field0C;
        return obj->unk54;
    }
    return 0;
}

} // namespace pure3d

