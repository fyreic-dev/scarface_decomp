// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/ObjectVehicleCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ObjectVehicleCollisionBroker::vfunc_00 (0x0042B2F0, 69 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Collision handler: gets the hit object's data, follows it to an owning object, calls that object's 13th virtual with the hit, then runs the broker's own step.
// ============================================================================
// bin: pc
// va: 0x0042B2F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0042B2F0.cpp --va 0x0042B2F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@ObjectVehicleCollisionBroker@@|vfunc_00@ObjectVehicleCollisionBroker@' --size 69

// origin-what: Collision handler: gets the hit object's data, follows it to an owning object, calls that object's 13th virtual with the hit, then runs the broker's own step.
// origin-how: twin
// unit: byte twin of xb 0x0001D080 (ObjectVehicleCollisionBroker::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ObjectVehicleCollisionBroker::vfunc_00 (0x0001D080, 69 bytes)

struct Unk_0042B2F0 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
};

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12(int, int);
    int sub_004D1690();
    int sub_004979A0();
    int sub_00636650();
};

class ObjectVehicleCollisionBroker {
  public:
    virtual void vfunc_00(int a1);
    void sub_0042B200(int, int, int);
};

void ObjectVehicleCollisionBroker::vfunc_00(int a1) {
    Unk_0042B2F0 *ptr;
    int value;
    int result;

    ptr = (Unk_0042B2F0 *)((Object *)a1)->sub_004979A0();
    if (ptr->unk14) {
        value = ((Object *)ptr->unk14)->sub_004D1690();
        if (value) {
            result = ((Object *)value)->sub_00636650();
            if (result) {
                ((Object *)result)->vfunc_12(a1, 0);
            }
        }
    }
    sub_0042B200(a1, 1, 0);
}

