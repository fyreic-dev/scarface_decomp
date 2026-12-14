// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/VehicleVehicleCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleVehicleCollisionBroker::vfunc_00 (0x0042B340, 286 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Notifies linked objects, reports their identifiers in an order chosen by a flag, and runs the final handler.
// ============================================================================
// bin: pc
// va: 0x0042B340
// what: Notifies linked objects, reports their identifiers in an order chosen by a flag, and runs the final handler.
// tool: claude-opus
// how: read

struct Object
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(Object*, Object*);
    char pad[0xc];
    int m10;
    Object* m14;
    bool sub_004019A0();
    Object* sub_004979A0();
    Object* sub_004D1690();
    Object* sub_00636650();
    Object* sub_00637370(int);
    Object* sub_00673C00();
};

extern "C" char DAT_00733188[];
extern "C" char DAT_007B8C8C[];
extern "C" char DAT_007B8CBC[];
extern "C" void __cdecl sub_00491BF0(int, const char*, int, int);
extern "C" int __cdecl sub_004C0CE0(int);
extern "C" Object* __cdecl sub_007027CC(Object*, int, void*, void*, int);

class Class_0042B340
{
public:
    void sub_0042B340(Object* a1);
    void sub_0042B200(Object*, int, int);
};

void Class_0042B340::sub_0042B340(Object* a1)
{
    Object* t = a1->sub_00673C00();
    Object* p = 0;
    if (t->m14) p = t->m14->sub_004D1690();
    t = a1->sub_004979A0();
    Object* q = 0;
    if (t->m14) q = t->m14->sub_004D1690();
    if (p && q) {
        Object* r = p->sub_00636650();
        if (r) r->vfunc_12(a1, q);
        p = p->sub_00636650();
        q = q->sub_00636650();
        if (p && q) {
            p = sub_007027CC(p->sub_00637370(0), 0, DAT_007B8C8C, DAT_007B8CBC, 0);
            q = sub_007027CC(q->sub_00637370(0), 0, DAT_007B8C8C, DAT_007B8CBC, 0);
            if (p && q) {
                if (!q->sub_004019A0()) {
                    int b = q->m10, a = p->m10;
                    sub_00491BF0(3, DAT_00733188, sub_004C0CE0(a), sub_004C0CE0(b));
                } else {
                    int b = q->m10, a = p->m10;
                    sub_00491BF0(3, DAT_00733188, sub_004C0CE0(b), sub_004C0CE0(a));
                }
            }
        }
    }
    sub_0042B200(a1, 0, 1);
}

