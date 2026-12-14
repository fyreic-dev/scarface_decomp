// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AIConditionFacingWithinTolerance.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIConditionFacingWithinTolerance::vfunc_04 (0x0052DC80, 121 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably runs a timed check on a sub-object and returns 1 if its lookup succeeds, otherwise 0.
// ============================================================================
// bin: pc
// va: 0x0052DC80
// what: Probably runs a timed check on a sub-object and returns 1 if its lookup succeeds, otherwise 0.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052DC80.cpp --va 0x0052DC80 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@AIConditionFacingWithinTolerance@@|vfunc_04@AIConditionFacingWithinTolerance@' --size 121

extern "C" {
    void __fastcall sub_004015D0(void* self);
    int* __cdecl sub_0050F070(int* out, int v);
    bool __cdecl sub_0050EE50(int* a, void* b, int c, int d);
}

struct Obj {
    bool sub_00660770(void* p, int h) throw(...);
    void sub_004014A0(int v) throw(...);
};

struct Unk_0052DC80_2 {
    char pad_00[0x64]; /* off 0x0 */
    int unk64;         /* off 0x64 */
};

struct Unk_0052DC80 {
    char pad_00[0x08];     /* off 0x0 */
    Unk_0052DC80_2* unk08; /* off 0x8 */
    int unk0C;             /* off 0xC */
    char pad_10[0x0C];     /* off 0x10 */
    int unk1C;             /* off 0x1C */
    int unk20;             /* off 0x20 */
};

extern "C" int __fastcall sub_0052DC80(Unk_0052DC80* self) {
    int loc[7];
    int* ptr = &self->unk0C;
    if (self->unk1C != 0 || *ptr != 0) {
        sub_004015D0(ptr);
    }
    ptr++;
    Obj* obj = (Obj*)&self->unk08->unk64;
    if (!obj->sub_00660770(ptr, 0x3727c5ac)) {
        ((Obj*)&loc[1])->sub_004014A0((int)self->unk08);
        int* p = sub_0050F070(&loc[0], self->unk20);
        if (!sub_0050EE50(&loc[1], ptr, *p, 0)) {
            return 0;
        }
    }
    return 1;
}

