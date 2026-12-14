// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CDecalDrawable.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::DecalPrimitive::CDecalDrawable::vfunc_00 (0x0046DD70, 50 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears the object's pointers, releasing its held object, and frees the object when the flag bit is set.
// ============================================================================
// bin: pc
// va: 0x0046DD70
// what: Clears the object's pointers, releasing its held object, and frees the object when the flag bit is set.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0046DD70.cpp --va 0x0046DD70 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@CDecalDrawable@DecalPrimitive@renderer@@|vfunc_00@CDecalDrawable@DecalPrimitive@renderer@' --size 50

extern "C" char DAT_00737C78[];
extern "C" void __cdecl OperatorDelete(void *arg0);

class Unk_0046DD70 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_0046DD70 {
  public:
    void *volatile vtable;        /* off 0x0 */
    Unk_0046DD70 *volatile unk04; /* off 0x4 */
    Class_0046DD70 *sub_0046DD70(int arg0);
};

Class_0046DD70 *Class_0046DD70::sub_0046DD70(int arg0) {
    this->vtable = DAT_00737C78;
    Unk_0046DD70 *ptr = this->unk04;
    if (ptr != 0) {
        ptr->vfunc_01();
        this->unk04 = 0;
    }
    if (arg0 & 1) {
        OperatorDelete(this);
    }
    return this;
}

