// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleFlappingDoorBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleFlappingDoorBroker::vfunc_00 (0x0042B720, 122 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sends a three-value record from one linked object to another when their linked items differ.
// ============================================================================
// bin: pc
// va: 0x0042B720
// what: Sends a three-value record from one linked object to another when their linked items differ.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042B720.cpp --va 0x0042B720 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@VehicleFlappingDoorBroker@@|vfunc_00@VehicleFlappingDoorBroker@' --size 122

struct Unk_0042B720 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

struct Unk_0042B720_5 {
    char pad_00[0x4c]; /* off 0x0 */
    int unk4c;         /* off 0x4c */
    int unk50;         /* off 0x50 */
    int unk54;         /* off 0x54 */
};

class Unk_0042B720_4 {
  public:
    char pad_00[0x28];     /* off 0x0 */
    Unk_0042B720_5 *unk28; /* off 0x28 */
};

class Unk_0042B720_3 {
  public:
    Unk_0042B720_4 *sub_006E9820(); // GameMemorySegmentCollection::vfunc_02
    void sub_004DB030(Unk_0042B720 *arg0);
};

struct Unk_0042B720_2 {
    char pad_00[0x14];     /* off 0x0 */
    Unk_0042B720_3 *unk14; /* off 0x14 */
};

struct Unk_0042B720_6 {
    char pad_00[0x14];     /* off 0x0 */
    Unk_0042B720_4 *unk14; /* off 0x14 */
};

class Class_0042B720 {
  public:
    Unk_0042B720_2 *sub_00673C00();
    Unk_0042B720_6 *sub_004979A0();
};

extern "C" unsigned char __stdcall sub_0042B720(void *arg0) {
    Unk_0042B720_3 *ptr1 = ((Class_0042B720 *)arg0)->sub_00673C00()->unk14;
    Unk_0042B720_4 *ptr2 = ((Class_0042B720 *)arg0)->sub_004979A0()->unk14;
    if (ptr2 && ptr1) {
        if (ptr1->sub_006E9820() != ptr2) {
            Unk_0042B720_5 *ptr3 = ptr2->unk28;
            Unk_0042B720 value;
            value.unk00 = 0;
            value.unk04 = 0;
            value.unk08 = 0;
            if (ptr3) {
                value.unk00 = ptr3->unk4c;
                value.unk04 = ptr3->unk50;
                value.unk08 = ptr3->unk54;
            }
            ptr1->sub_004DB030(&value);
        }
    }
    return 0;
}

