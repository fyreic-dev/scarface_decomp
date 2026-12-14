// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/VehiclePickupCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehiclePickupCollisionBroker::vfunc_01 (0x0042A210, 21 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0042A210
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042A210.cpp --va 0x0042A210 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@VehiclePickupCollisionBroker@@|vfunc_01@VehiclePickupCollisionBroker@' --size 21

// unit: byte twin of xb 0x0001C010 (VehiclePickupCollisionBroker::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Object {
    int sub_004D1690();
};

class VehiclePickupCollisionBroker {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
};

struct Unk_0042A210 {
    char pad_00[0x14]; /* off 0x0 */
    void *unk14;       /* off 0x14 */
};

int VehiclePickupCollisionBroker::vfunc_01(int arg0) {
    Unk_0042A210 *ptr;
    int result;

    ptr = (Unk_0042A210 *)arg0;
    result = 0;
    if (ptr->unk14) {
        result = ((Object *)ptr->unk14)->sub_004D1690();
    }
    return result;
}

