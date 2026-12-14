// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ShadowSkinLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 1 of 2 functions matched (50.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShadowSkinLoader::vfunc_07 (0x00680510, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00680510
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00680510.cpp --va 0x00680510 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@ShadowSkinLoader@pure3d@@|vfunc_07@ShadowSkinLoader@pure3d@' --size 24

// Same machine code as pure3d::ShadowMeshLoader::vfunc_07 (0x002578E0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowSkinLoader::vfunc_07 (0x00680510, 24 bytes)

struct Object {
    int sub_006A43E0();
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ShadowSkinLoader {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
};

int ShadowSkinLoader::vfunc_07() {
    int value;

    value = sub_006E97D0(88);
    if (value) {
        return ((Object *)value)->sub_006A43E0();
    }
    return 0;
}

} // namespace pure3d

