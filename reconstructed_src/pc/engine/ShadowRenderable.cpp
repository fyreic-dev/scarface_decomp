// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ShadowRenderable.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::ShadowRenderable::vfunc_09 (0x00474CD0, 26 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00474CD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00474CD0.cpp --va 0x00474CD0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@ShadowRenderable@renderer@@|vfunc_09@ShadowRenderable@renderer@' --size 26

// unit: same source as xb 0x000595B0 (renderer::ShadowRenderable::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::ShadowRenderable::vfunc_09 (0x000595B0, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_007C0B46;
extern "C" int __cdecl sub_00473CC0(void);

namespace renderer {

class ShadowRenderable {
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
    virtual void vfunc_09(int a1);
    char m_pad04[0x80];
    bool m_Field84; // +0x84
};

void ShadowRenderable::vfunc_09(int a1) {
    if (!m_Field84 || DAT_007C0B46) {
        sub_00473CC0();
    }
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::ShadowRenderable::vfunc_03 (0x00474EA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::ShadowRenderable::vfunc_03 (0x00474EA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00474D70(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class ShadowRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ShadowRenderable* vfunc_03(int a1);
};

ShadowRenderable* ShadowRenderable::vfunc_03(int a1)
{
    sub_00474D70();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

