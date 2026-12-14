// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericTriggerVolumeBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericTriggerVolumeBroker::vfunc_00 (0x0042AF10, 52 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0042AF10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042AF10.cpp --va 0x0042AF10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@GenericTriggerVolumeBroker@@|vfunc_00@GenericTriggerVolumeBroker@' --size 52

struct Object {
    void sub_004BE6D0(int);
    int sub_00673C00();
    int sub_004979A0();
};

struct Unk_0042AF10 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
};

struct Unk_0042AF10_2 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
};

struct Unk_0042AF10_3 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

class GenericTriggerVolumeBroker {
  public:
    virtual bool vfunc_00(int a1);
};

bool GenericTriggerVolumeBroker::vfunc_00(int a1) {
    Unk_0042AF10 *ptr1;
    Unk_0042AF10_2 *ptr2;
    Unk_0042AF10_3 *ptr3;
    int value;

    ptr1 = (Unk_0042AF10 *)((Object *)a1)->sub_00673C00();
    value = ptr1->unk14;
    ptr2 = (Unk_0042AF10_2 *)((Object *)a1)->sub_004979A0();
    ptr3 = (Unk_0042AF10_3 *)ptr2->unk14;
    if (value) {
        if (ptr3) {
            ((Object *)value)->sub_004BE6D0(ptr3->unk10);
        }
    }
    return 0;
}

