// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/PickupCollisionBroker.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PickupCollisionBroker::vfunc_01 (0x0042A200, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0042A200.cpp --va 0x0042A200 --bin pc --match 'vfunc_01@PickupCollisionBroker@@|vfunc_01@PickupCollisionBroker@'
// bin: pc
// va: 0x0042A200
// unit: byte twin of xb 0x0001C000 (PickupCollisionBroker::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// PickupCollisionBroker::vfunc_01 (0x0001C000, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class PickupCollisionBroker
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
};

int PickupCollisionBroker::vfunc_01(int a1)
{
    return *(int*)(a1 + 20);
}

// ============================================================================
// [VERIFIED] PickupCollisionBroker::vfunc_00 (0x0042AE00, 265 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes an item to a linked object and conditionally sends a message containing its identifier and a calculated value.
// ============================================================================
// bin: pc
// va: 0x0042AE00
// what: Passes an item to a linked object and conditionally sends a message containing its identifier and a calculated value.
// tool: claude-opus
// how: read

struct Arg {
    int sub_00673C00();
    int sub_004979A0();
};
struct Item;
struct Bar {
    bool sub_004AD5A0(Item*);
    float sub_004ACD80();
};
struct Item { char pad[0x10]; int f10; };
struct Info { char pad[0xc0]; float fc0; };
struct Foo {
    virtual void v0();
    virtual Item* v1(int);
    char pad[0xbc];
    int fc0;
    char pad2[4];
    Bar* bar;
    void sub_0060A520(Item*);
    int sub_00609D60();
    float sub_006099C0();
    bool sub_0042AE00(Arg* arg);
};

extern "C" Foo* __cdecl sub_00609C40(int, int, bool*, int);
extern "C" Info* __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_004C0CE0(int);
extern "C" int __cdecl sub_004C1230(float);
extern "C" void __cdecl sub_00492520(Foo*, int, char*, int, int);
extern "C" float DAT_0073CB48;
extern "C" float DAT_0072FA30;
extern "C" char DAT_00732D34[];

bool Foo::sub_0042AE00(Arg* arg)
{
    Item* item = v1(arg->sub_00673C00());
    bool flag = false;
    Foo* s = sub_00609C40(arg->sub_004979A0(), 1, &flag, 1);
    Bar* bp = 0;
    if (s)
        bp = s->bar;
    if (item && s) {
        Info* info = sub_00443A00(s->fc0);
        if (info) {
            bool b = bp->sub_004AD5A0(item);
            s->sub_0060A520(item);
            if (!b) {
                float f;
                if (s->sub_00609D60() >= 0) {
                    f = (float)s->sub_00609D60();
                } else if (bp->sub_004ACD80() > DAT_0073CB48) {
                    f = s->sub_006099C0() * info->fc0 * DAT_0072FA30;
                }
                int id = item->f10;
                sub_00492520(s, 3, DAT_00732D34, sub_004C1230(f), sub_004C0CE0(id));
            }
        }
    }
    return false;
}

