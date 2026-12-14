// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/TextureLoader.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::TextureLoader::vfunc_03 (0x0069C550, 75 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069C550
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069C550.cpp --va 0x0069C550 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@TextureLoader@pure3d@@|vfunc_03@TextureLoader@pure3d@' --size 75

// Same machine code as pure3d::TextureLoader::vfunc_03 (Proto 0x00231E40), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::TextureLoader::vfunc_03 (Proto 0x0069C550, 75 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00(int);
    void sub_0068AE90();
};

extern "C" char DAT_0073523C[];
extern "C" char DAT_0076B33C[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class TextureLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual TextureLoader* vfunc_03(int a1);
    char m_pad04[0x10];
    int m_Field14; // +0x14
    int m_Field18; // +0x18
};

TextureLoader* TextureLoader::vfunc_03(int a1)
{
    int ptr, value;

    ptr = m_Field14;
    *(int*)this = (int)DAT_0076B33C;
    if (m_Field14) {
        ((Object*)ptr)->sub_0068AE90();
        sub_0043CE70(ptr);
    }
    value = m_Field18;
    if (m_Field18) {
        ((Object*)value)->vfunc_00(1);
    }
    *(int*)this = (int)DAT_0073523C;
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::TextureLoader::vfunc_06 (0x0069C5A0, 32 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069C5A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069C5A0.cpp --va 0x0069C5A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_06@TextureLoader@pure3d@@|vfunc_06@TextureLoader@pure3d@' --size 32

// Same machine code as pure3d::TextureLoader::vfunc_06 (Proto 0x00231E90), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// pure3d::TextureLoader::vfunc_06 (Proto 0x0069C5A0, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __stdcall sub_0069C2A0(int);

struct Unk_0069C5A0 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
};

struct Unk_0069C5A0_2 {
    int unk00; /* off 0x0 */
};

struct Unk_0069C5A0_3 {
    int unk00; /* off 0x0 */
};

namespace pure3d {

class TextureLoader {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int a1, int a2, int a3, int a4);
};

void TextureLoader::vfunc_06(int arg0, int arg1, int arg2, int arg3) {
    Unk_0069C5A0 *result;
    Unk_0069C5A0_2 *out0;
    Unk_0069C5A0_3 *out1;

    result = (Unk_0069C5A0 *)sub_0069C2A0(arg2);
    if (result) {
        out0 = (Unk_0069C5A0_2 *)arg0;
        out1 = (Unk_0069C5A0_3 *)arg1;
        out0->unk00 = (int)result;
        out1->unk00 = result->unk08;
    }
}

} // namespace pure3d

