// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/TextureBuilder.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 7 functions matched (71.43%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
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
// [VERIFIED] pure3d::TextureBuilder::vfunc_02 (0x0068AC40, 375 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, converts one row of palette indices to 4-, 8-, 16-, or 32-bit output, then advances the destination and row count.
// ============================================================================
// bin: pc
// va: 0x0068AC40
// what: When enabled, converts one row of palette indices to 4-, 8-, 16-, or 32-bit output, then advances the destination and row count.
// tool: floor-recovery
// how: read

extern "C" void* memcpy(void* d, const void* s, unsigned int n);

struct _pddiLockInfo {
    int width;
    int u04;
    int bpp;
    int u0c;
    int u10;
    int u14;
    int f18;
    int f1c;
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    int f34;
    unsigned int sub_0068A4D0(unsigned int c);
};

struct CopyCtx {
    int u0;
    int enable;
    unsigned int* palette;
    _pddiLockInfo* info;
    int stride;
    unsigned char* dst;
    int rows;
    void sub_0068AC40(unsigned char* src);
};

void CopyCtx::sub_0068AC40(unsigned char* src) {
    if (enable == 0) return;
    if (info->bpp == 0x10) {
        unsigned short* d = (unsigned short*)dst;
        for (int x = 0; x < info->width; x++) {
            unsigned int p = palette[*src];
            unsigned int v = ((p & 0xff) >> info->f30) << info->f20;
            v |= ((p & 0xff0000) >> info->f28) << info->f18;
            v |= ((p & 0xff000000) >> info->f34) << info->f24;
            v |= ((p & 0xff00) >> info->f2c) << info->f1c;
            *d++ = (unsigned short)v;
            src++;
        }
    } else if (info->bpp == 0x20) {
        unsigned int* d = (unsigned int*)dst;
        for (int x = 0; x < info->width; x++) {
            *d++ = info->sub_0068A4D0(palette[*src++]);
        }
    } else if (info->bpp == 8) {
        memcpy(dst, src, info->width);
    } else if (info->bpp == 4) {
        unsigned char* d = dst;
        for (int x = 0; x < info->width; x += 2) {
            *d++ = (unsigned char)((src[1] << 4) | (src[0] & 0xf));
            src += 2;
        }
    }
    dst += stride;
    rows++;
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
// What it does: Copies the given bytes into the builder's buffer when it has one.
// ============================================================================
// bin: pc
// va: 0x0068ADE0
// tool: claude-opus-5-5
// what: Copies the given bytes into the builder's buffer when it has one.

#include <string.h>

namespace pure3d {
class TextureBuilder
{
public:
    void sub_0068ADE0(const void* src, unsigned int size);
    char m_Pad00[0x4];
    int m_Field04;      // +0x04
    char m_Pad08[0xC];
    void* m_Field14;    // +0x14
};

void TextureBuilder::sub_0068ADE0(const void* src, unsigned int size)
{
    if (m_Field04)
        memcpy(m_Field14, src, size);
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

