// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/PrimGroupLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PrimGroupLoader::vfunc_03 (0x006A6120, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Deleting destructor: releases the child action, runs the base destructor, frees the object when asked.
// ============================================================================
// bin: pc
// va: 0x006A6120
// what: Deleting destructor: releases the child action, runs the base destructor, frees the object when asked.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A6120.cpp --va 0x006A6120 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@BlendAction@@|vfunc_03@BlendAction@' --size 57

// origin-what: Deleting destructor: releases the child action, runs the base destructor, frees the object when asked.
// origin-how: twin
// unit: byte twin of xb 0x000E3ED0 (BlendAction::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Child
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0076C0C4[];
extern "C" void __cdecl sub_0043CE70(void* p);

class BlendAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual BlendAction* vfunc_03(unsigned int flags);
    void sub_0043D6E0();

    void* m_vtable_unused;
    Child* m_child; // +0x08
};

struct Unk_006A6120
{
    void* volatile vtable;    /* off 0x0 */
    char pad_04[0x4];         /* off 0x4 */
    Child* volatile field_08; /* off 0x8 */
};

// Deleting destructor: releases the child it owns, runs the base destructor, frees itself when asked.
// The volatile fields keep the vtable store ahead of the child read, as the compiler does in a real destructor.
BlendAction* BlendAction::vfunc_03(unsigned int flags)
{
    Unk_006A6120* self = (Unk_006A6120*)this;
    self->vtable = DAT_0076C0C4;
    Child* child = self->field_08;
    if (child) {
        child->vfunc_01();
        m_child = 0;
    }
    sub_0043D6E0();
    if (flags & 1) {
        sub_0043CE70(this);
    }
    return this;
}

