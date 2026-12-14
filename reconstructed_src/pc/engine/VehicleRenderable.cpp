// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleRenderable.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::VehicleRenderable::vfunc_10 (0x00478B90, 27 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00478B90
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00478B90.cpp --va 0x00478B90 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@VehicleRenderable@renderer@@|vfunc_10@VehicleRenderable@renderer@' --size 27

// unit: same source as xb 0x0005D830 (renderer::VehicleRenderable::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

extern "C" bool DAT_007C0D33;

namespace renderer {

struct Unk_00478B90 {
    void(__cdecl **vtable)(void); // +0x00
};

class VehicleRenderable {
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
    virtual void vfunc_10();
    int sub_004740F0();
};

void VehicleRenderable::vfunc_10() {
    ((Unk_00478B90 *)this)->vtable[14]();
    if (DAT_007C0D33) {
        sub_004740F0();
    }
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::VehicleRenderable::vfunc_03 (0x00479780, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::VehicleRenderable::vfunc_03 (0x00479780, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004790C0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class VehicleRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual VehicleRenderable* vfunc_03(int a1);
};

VehicleRenderable* VehicleRenderable::vfunc_03(int a1)
{
    sub_004790C0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::VehicleRenderable::vfunc_09 (0x00479CC0, 44 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00479CC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00479CC0.cpp --va 0x00479CC0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@VehicleRenderable@renderer@@|vfunc_09@VehicleRenderable@renderer@' --size 44

// unit: same source as xb 0x0005EC70 (renderer::VehicleRenderable::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::VehicleRenderable::vfunc_09 (0x0005EC70, 44 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldB8
{
    void sub_00479B90();
};

extern "C" bool DAT_007C0D33;
extern "C" void __stdcall sub_00438400(int);

namespace renderer {

class VehicleRenderable
{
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
    int sub_00473CC0();
    char m_pad04[0xB4];
    FieldB8* m_FieldB8; // +0xB8
};

void VehicleRenderable::vfunc_09(int a1)
{
    sub_00438400(a1);
    if (DAT_007C0D33) {
        m_FieldB8->sub_00479B90();
        sub_00473CC0();
    }
}

}

