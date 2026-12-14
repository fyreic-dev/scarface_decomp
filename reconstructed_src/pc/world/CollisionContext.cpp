// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/CollisionContext.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ravenphysics::CollisionContext::vfunc_03 (0x006CCE90, 45 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006CCE90
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006CCE90.cpp --va 0x006CCE90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@CollisionContext@ravenphysics@@|vfunc_03@CollisionContext@ravenphysics@' --size 45

// Same machine code as fight::ScriptReader::vfunc_03 (Proto 0x001FB3F0), which was matched first;
// its addresses and names were swapped for this function's.
// ravenphysics::CollisionContext::vfunc_03 (Proto 0x006CCE90, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_006CCE90
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0073523C[];
extern "C" char DAT_007711DC[];
extern "C" void __cdecl sub_006E9810(int);

struct Unk_006CCE90_2
{
    char* vtable; /* off 0x00 */
};

namespace ravenphysics {

class CollisionContext
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual CollisionContext* vfunc_03(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

CollisionContext* CollisionContext::vfunc_03(int arg0)
{
    Unk_006CCE90_2* self = (Unk_006CCE90_2*)this;
    Unk_006CCE90* ptr;

    ptr = (Unk_006CCE90*)m_Field08;
    self->vtable = DAT_007711DC;
    ptr->vfunc_01();
    self->vtable = DAT_0073523C;
    if (arg0 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

