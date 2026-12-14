// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/InstanceRenderable.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::InstanceRenderable::vfunc_03 (0x0046F9C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::InstanceRenderable::vfunc_03 (0x0046F9C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0046F250(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class InstanceRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual InstanceRenderable* vfunc_03(int a1);
};

InstanceRenderable* InstanceRenderable::vfunc_03(int a1)
{
    sub_0046F250();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::InstanceRenderable::vfunc_09 (0x0046FC40, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0046FC40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0046FC40.cpp --va 0x0046FC40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@InstanceRenderable@renderer@@|vfunc_09@InstanceRenderable@renderer@' --size 25

// unit: byte twin of xb 0x00054730 (renderer::InstanceRenderable::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

extern "C" int __stdcall sub_00473FC0(int);

namespace renderer {

class InstanceRenderable {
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

// The object returned by sub_00473FC0; its +0x44 dword is read.
struct Unk_0046FC40 {
    char pad_00[0x44]; /* off 0x0 */
    int unk44;         /* off 0x44 */
};

// The argument; its +0x8 dword is read.
struct Unk_0046FC40_2 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
};

// The object at +0x44; its first dword is read.
struct Unk_0046FC40_3 {
    int unk00; /* off 0x0 */
};

// The object whose +0x54 dword is written.
struct Unk_0046FC40_4 {
    char pad_00[0x54]; /* off 0x0 */
    int unk54;         /* off 0x54 */
};

void InstanceRenderable::vfunc_09(int a1) {
    int obj;
    int ptr;
    int value;

    obj = sub_00473FC0(0);
    value = ((Unk_0046FC40_2 *)a1)->unk08;
    ptr = ((Unk_0046FC40 *)obj)->unk44;
    ptr = ((Unk_0046FC40_3 *)ptr)->unk00;
    ((Unk_0046FC40_4 *)ptr)->unk54 = value;
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::InstanceRenderable::vfunc_10 (0x00470810, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::InstanceRenderable::vfunc_10 (0x00054F90), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::InstanceRenderable::vfunc_10 (0x00470810, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004740F0(void);

namespace renderer {

class InstanceRenderable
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
    virtual void vfunc_09();
    virtual void vfunc_10();
};

void InstanceRenderable::vfunc_10()
{
    sub_004740F0();
}

}

