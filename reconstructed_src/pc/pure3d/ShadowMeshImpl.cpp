// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ShadowMeshImpl.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShadowMeshImpl::vfunc_05 (0x006808C0, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006808C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006808C0.cpp --va 0x006808C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ShadowMeshImpl@pure3d@@|vfunc_05@ShadowMeshImpl@pure3d@' --size 34

// unit: byte twin of xb 0x00257D30 (pure3d::ShadowMeshImpl::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ShadowMeshImpl::vfunc_05 (Proto 0x00213FC0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMeshImpl::vfunc_05 (Proto 0x00257D30, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00680770(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ShadowMeshImpl {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ShadowMeshImpl::vfunc_05() {
    int value;

    value = sub_006E97D0(140);
    if (value) {
        return ((Object *)value)->sub_00680770((int)this);
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShadowMeshImpl::vfunc_03 (0x00681650, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowMeshImpl::vfunc_03 (0x00681650, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00680860(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ShadowMeshImpl
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ShadowMeshImpl* vfunc_03(int a1);
};

ShadowMeshImpl* ShadowMeshImpl::vfunc_03(int a1)
{
    sub_00680860();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

