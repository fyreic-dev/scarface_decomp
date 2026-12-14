// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/WheelExplosionCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheelExplosionCollisionBroker::vfunc_00 (0x0042B030, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0042B030
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042B030.cpp --va 0x0042B030 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@WheelExplosionCollisionBroker@@|vfunc_00@WheelExplosionCollisionBroker@' --size 49

// unit: byte twin of xb 0x0001CDB0 (WheelExplosionCollisionBroker::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as WheelExplosionCollisionBroker::vfunc_00 (Proto 0x0001C250), which was matched first;
// its addresses and names were swapped for this function's.

// WheelExplosionCollisionBroker::vfunc_00 (Proto 0x0001CDB0, 49 bytes)

struct Object;

struct Unk_0042B030_a {
    char pad_00[0x14]; /* off 0x0 */
    Object *unk14;     /* off 0x14 */
};

struct Unk_0042B030_b {
    char pad_00[0x14]; /* off 0x0 */
    Object *unk14;     /* off 0x14 */
};

struct Object {
    Unk_0042B030_a *sub_00673C00();
    Unk_0042B030_b *sub_004979A0();
    void sub_004E3450(int);
};

class WheelExplosionCollisionBroker {
  public:
    virtual bool vfunc_00(int a1);
};

bool WheelExplosionCollisionBroker::vfunc_00(int a1) {
    Unk_0042B030_a *ptr;
    Object *value;
    Unk_0042B030_b *ptr2;
    Object *value2;

    ptr = ((Object *)a1)->sub_00673C00();
    value = ptr->unk14;
    if (value) {
        ptr2 = ((Object *)a1)->sub_004979A0();
        value2 = ptr2->unk14;
        if (value2) {
            value->sub_004E3450((int)value2);
        }
    }
    return false;
}

