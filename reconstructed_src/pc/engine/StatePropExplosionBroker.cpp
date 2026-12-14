// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropExplosionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropExplosionBroker::vfunc_00 (0x0042A230, 123 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds a linked object and applies the supplied nonzero value when its current value is nonzero, then returns false.
// ============================================================================
// bin: pc
// va: 0x0042A230
// what: Finds a linked object and applies the supplied nonzero value when its current value is nonzero, then returns false.
// tool: x86-msvc71-q27-auto-r005
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042A230.cpp --va 0x0042A230 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_0042A230

// unit: same source as xb 0x0001B900 (sub_0001B900): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_0042A230_2 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
};

struct Unk_0042A230_3 {
    bool sub_00420210();
};

struct Unk_0042A230 {
    char pad_00[0xC8]; /* off 0x0 */
    int unkC8;         /* off 0xC8 */
    void sub_0060A4F0();
    void sub_0060A550(int);
};

struct Unk_0042A230_4 {
    int sub_00673C00();
    Unk_0042A230_2 *sub_004979A0();
};

extern "C" Unk_0042A230 *__cdecl sub_00609C40(int, int, int, int);

bool __stdcall sub_0042A230(int arg0) {
    char value;
    Unk_0042A230 *ptr;
    Unk_0042A230_2 *ptr2;
    int value2;
    int value3;

    value = 0;
    ptr = sub_00609C40(((Unk_0042A230_4 *)arg0)->sub_00673C00(), 1, (int)(&value), 130);
    if (ptr) {
        value3 = ptr->unkC8;
        ptr2 = ((Unk_0042A230_4 *)arg0)->sub_004979A0();
        value2 = ptr2->unk14;
        if (value3 && value2) {
            if (((Unk_0042A230_3 *)((Unk_0042A230_4 *)arg0)->sub_00673C00())->sub_00420210()) {
                ptr->sub_0060A4F0();
            }
            ptr->sub_0060A550(value2);
        }
    }
    return false;
}

