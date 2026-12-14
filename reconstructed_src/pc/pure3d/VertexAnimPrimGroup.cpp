// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/VertexAnimPrimGroup.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 4 functions matched (50.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::VertexAnimPrimGroup::vfunc_05 (0x006A5630, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A5630
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A5630.cpp --va 0x006A5630 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@VertexAnimPrimGroup@pure3d@@|vfunc_05@VertexAnimPrimGroup@pure3d@' --size 31

// Same machine code as pure3d::CompositeDrawable::vfunc_05 (0x002776D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::VertexAnimPrimGroup::vfunc_05 (0x006A5630, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_006A5470(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class VertexAnimPrimGroup {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int VertexAnimPrimGroup::vfunc_05() {
    int result;

    result = sub_006E97D0(84);
    if (result) {
        return ((Object *)result)->sub_006A5470((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::VertexAnimPrimGroup::vfunc_03 (0x006A6100, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::VertexAnimPrimGroup::vfunc_03 (0x006A6100, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006A55D0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class VertexAnimPrimGroup
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual VertexAnimPrimGroup* vfunc_03(int a1);
};

VertexAnimPrimGroup* VertexAnimPrimGroup::vfunc_03(int a1)
{
    sub_006A55D0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

