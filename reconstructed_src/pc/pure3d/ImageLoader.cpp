// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ImageLoader.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ImageLoader::vfunc_06 (0x0068C930, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0068C930
// what: Loads an image from a chunk (0x0068C4D0 with the loader's +0x18); when that gives one, hands back
// what: the image and the value at its +8.
// tool: Claude Fable 5.2

// pure3d::ImageLoader::Load (PC 0x0068C930, 36 bytes)
namespace pure3d {

struct Class_0068C930_Image
{
    char m_pad00[0x8];
    int m_Field08;           // +0x08
};

class ImageLoader
{
public:
    void Load(Class_0068C930_Image** image, int* a2, void* chunk, int a4);
    Class_0068C930_Image* sub_0068C4D0(void* chunk, int a2);
    char m_pad00[0x18];
    int m_Field18;           // +0x18
};

void ImageLoader::Load(Class_0068C930_Image** image, int* a2, void* chunk, int a4)
{
    Class_0068C930_Image* loaded = sub_0068C4D0(chunk, m_Field18);
    if (loaded) {
        *image = loaded;
        *a2 = loaded->m_Field08;
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::ImageLoader::vfunc_03 (0x0068C9C0, 62 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0068C9C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068C9C0.cpp --va 0x0068C9C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@ImageLoader@pure3d@@|vfunc_03@ImageLoader@pure3d@' --size 62

// Same machine code as pure3d::ImageLoader::vfunc_03 (Proto 0x0021D400), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ImageLoader::vfunc_03 (Proto 0x0068C9C0, 62 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0068AE90();
};

extern "C" char DAT_0073523C[];
extern "C" char DAT_0076A804[];
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ImageLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ImageLoader* vfunc_03(int a1);
    char m_pad04[0x10];
    int m_Field14; // +0x14
};

ImageLoader* ImageLoader::vfunc_03(int a1)
{
    int value;

    value = m_Field14;
    *(int*)this = (int)DAT_0076A804;
    if (m_Field14) {
        ((Object*)value)->sub_0068AE90();
        sub_0043CE70(value);
    }
    *(int*)this = (int)DAT_0073523C;
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

