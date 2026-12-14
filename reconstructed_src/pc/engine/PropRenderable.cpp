// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PropRenderable.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::PropRenderable::vfunc_09 (0x00471460, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00471460
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00471460.cpp --va 0x00471460 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@PropRenderable@renderer@@|vfunc_09@PropRenderable@renderer@' --size 31

// unit: byte twin of xb 0x00055D10 (renderer::PropRenderable::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int);
};

struct Unk_00471460 {
    char pad_00[0x08]; /* off 0x0 */
    int unk08;         /* off 0x8 */
};

extern "C" int __stdcall sub_00473FC0(int);

namespace renderer {

class PropRenderable {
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
};

void PropRenderable::vfunc_09(int a1) {
    Object *obj = (Object *)sub_00473FC0(0);
    if (obj) {
        obj->vfunc_08(((Unk_00471460 *)a1)->unk08, 0);
    }
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::PropRenderable::vfunc_03 (0x00471620, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::PropRenderable::vfunc_03 (0x00471620, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00471480(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class PropRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual PropRenderable* vfunc_03(int a1);
};

PropRenderable* PropRenderable::vfunc_03(int a1)
{
    sub_00471480();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

