// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventLogicRepeat_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventLogicRepeat>::vfunc_01 (0x006FAC10, 63 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates and initializes an object, clears two counters, sets two flags and returns it, or returns null when creation fails.
// ============================================================================
// bin: pc
// va: 0x006FAC10
// what: Creates and initializes an object, clears two counters, sets two flags and returns it, or returns null when creation fails.
// tool: gpt-6.1-sol
// how: read

extern "C" void _ReadWriteBarrier();
extern "C" char DAT_007f7cf8[];
extern "C" char DAT_00773834[];
extern "C" void *sub_006EE870(void *p);
extern "C" void __fastcall sub_006F5850(void *self);

struct Unk_006FAC10 {
    void *vtable;        /* off 0x0 */
    char pad_04[0x4];    /* off 0x4 */
    unsigned int unk08;  /* off 0x8 */
    unsigned int unk0C;  /* off 0xC */
    unsigned char unk10; /* off 0x10 */
    unsigned char unk11; /* off 0x11 */
};

extern "C" void *sub_006FAC10(void) {
    Unk_006FAC10 *obj = (Unk_006FAC10 *)sub_006EE870(DAT_007f7cf8);
    if (obj != 0) {
        sub_006F5850(obj);
        obj->unk08 = 0;
        obj->unk0C = 0;
        _ReadWriteBarrier();
        obj->unk10 = 1;
        obj->unk11 = 1;
        obj->vtable = (void *)DAT_00773834;
        return obj;
    }
    return 0;
}

