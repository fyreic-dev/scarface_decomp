// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SkidmarkPrimitive.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::SkidmarkPrimitive::vfunc_08 (0x00476090, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00476090
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00476090.cpp --va 0x00476090 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@SkidmarkPrimitive@renderer@@|vfunc_08@SkidmarkPrimitive@renderer@' --size 57

// unit: same source as xb 0x0005A8E0 (renderer::SkidmarkPrimitive::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// renderer::SkidmarkPrimitive::vfunc_08 (0x0005A8E0, 57 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
    int sub_006024A0();
};

extern "C" char DAT_008113F8[];
extern "C" bool DAT_008114E8;
extern "C" int __cdecl sub_0055F0D0(void);

namespace renderer {

class SkidmarkPrimitive {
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
};

void SkidmarkPrimitive::vfunc_08() {
    int value;
    int index;

    if (DAT_008114E8) {
        value = ((Object *)sub_0055F0D0())->sub_006024A0();
        index = 0;
        do {
            ((Object *)*(int *)(((int)DAT_008113F8) + index))->vfunc_00(value);
            index += 4;
        } while ((unsigned int)index < (unsigned int)192);
    }
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::SkidmarkPrimitive::vfunc_03 (0x00476320, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::SkidmarkPrimitive::vfunc_03 (0x00476320, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00475F60(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class SkidmarkPrimitive
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SkidmarkPrimitive* vfunc_03(int a1);
};

SkidmarkPrimitive* SkidmarkPrimitive::vfunc_03(int a1)
{
    sub_00475F60();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

