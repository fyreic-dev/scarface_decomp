// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/VehicleExplosionCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleExplosionCollisionBroker::vfunc_00 (0x0042B6C0, 87 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0042B6C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042B6C0.cpp --va 0x0042B6C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@VehicleExplosionCollisionBroker@@|vfunc_00@VehicleExplosionCollisionBroker@' --size 87

// unit: byte twin of xb 0x0001D460 (VehicleExplosionCollisionBroker::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// VehicleExplosionCollisionBroker::vfunc_00 (0x0001D460, 87 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00426BF0(int);
    int sub_004D1690();
    int sub_00673C00();
    int sub_004979A0();
    int sub_00636650();
    void sub_00639040(int, int);
};

struct Unk_0042B6C0 {
    char pad_00[0x14]; /* off 0x0 */
    void *unk14;       /* off 0x14 */
};

struct Unk_0042B6C0_2 {
    char pad_00[0x14]; /* off 0x0 */
    void *unk14;       /* off 0x14 */
};

struct Unk_0042B6C0_3 {
    char pad_00[0x64]; /* off 0x0 */
    int unk64;         /* off 0x64 */
};

class VehicleExplosionCollisionBroker {
  public:
    virtual bool vfunc_00(int a1);
};

bool VehicleExplosionCollisionBroker::vfunc_00(int a1) {
    Unk_0042B6C0 *ptr1 = (Unk_0042B6C0 *)((Object *)a1)->sub_00673C00();
    int value = 0;
    if (ptr1->unk14) {
        value = ((Object *)ptr1->unk14)->sub_004D1690();
    }
    Unk_0042B6C0_2 *ptr3 = (Unk_0042B6C0_2 *)((Object *)a1)->sub_004979A0();
    Unk_0042B6C0_3 *ptr5 = (Unk_0042B6C0_3 *)ptr3->unk14;
    int value4 = ptr5->unk64;
    if (value) {
        value = ((Object *)value)->sub_00636650();
        if (value) {
            ((Object *)value)->sub_00639040((int)ptr5, ((Object *)a1)->sub_00426BF0(value4));
        }
    }
    return false;
}

