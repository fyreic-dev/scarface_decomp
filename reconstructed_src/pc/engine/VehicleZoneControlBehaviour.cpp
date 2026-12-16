// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleZoneControlBehaviour.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleZoneControlBehaviour::vfunc_00 (0x004DA3B0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VehicleZoneControlBehaviour::vfunc_00 (0x000B5B20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneControlBehaviour::vfunc_00 (0x004DA3B0, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004DDC30(int, int);
};

class VehicleZoneControlBehaviour
{
public:
    virtual void vfunc_00(int a1);
};

void VehicleZoneControlBehaviour::vfunc_00(int a1)
{
    ((Object*)(int)this + 16)->sub_004DDC30(a1, 0);
}

// ============================================================================
// [VERIFIED] VehicleZoneControlBehaviour::vfunc_00 (0x004DBF40, 367 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates linked object state and input-driven output, then triggers initial and timed callbacks when their conditions are met.
// ============================================================================
// bin: pc
// va: 0x004DBF40
// what: Updates linked object state and input-driven output, then triggers initial and timed callbacks when their conditions are met.
// tool: gpt-6.2-sol
// how: read

struct Time {unsigned bits;};
struct Flag {bool value;char pad[3];};
struct Timing {char pad[8];unsigned bits;};
struct Input {char pad[0x20];const int* value;};
struct Object {
    char pad[0x34]; Object* linked;
    void sub_004D0F80(int,Time);
    bool sub_004DA1A0();
    bool sub_004DA5A0();
    void sub_004DB210();
    void sub_004DB430(Flag);
    void sub_004DB4C0();
    void sub_004DBA60(Time);
    bool sub_004DCDB0();
    void sub_004DFC50(void*);
};
extern "C" float DAT_0072F994,DAT_00733388;
struct Class_004DBF40 {
    int pad0;
    Input* input;
    Object* output;
    Time previous;
    char pad10[0x20];
    Object* link;
    Object* update;
    Object* first;
    Object* last;
    char pad40[0x50];
    Timing* timing;
    unsigned char flags;
    void sub_004DBF40(float);
};
void Class_004DBF40::sub_004DBF40(float now) {
    if (!output || !input) {
        return;
    }
    Object *parent = reinterpret_cast<Object *>(reinterpret_cast<char *>(this) - 4);
    struct Locals {
        union {Time prev; float prevF;};
        union {Flag flag; float event; unsigned eventBits;};
    } local;
    *(volatile unsigned *)&local.prev.bits = previous.bits;
    if (parent->sub_004DA5A0()) {
        Object *link = parent->linked;
        if ((!link || !link->sub_004DCDB0()) && !(flags & 2)) {
            if (this->link) {
                parent->sub_004DB4C0();
            }
            parent->sub_004DB210();
        }
    }
    Time prev = local.prev;
    if (update) {
        Object *link = parent->linked;
        if ((!link || !link->sub_004DCDB0()) && !(flags & 2)) {
            Object *child = update;
            local.flag.value = child->sub_004DA1A0();
            child->sub_004DBA60(prev);
            parent->sub_004DB430(local.flag);
        }
    }
    const int *source = input->value;
    if (source) {
        int id = *source;
        if (id >= 0) {
            output->sub_004D0F80(id, prev);
        }
    }
    if (local.prevF <= DAT_0072F994) {
        unsigned char mask = 1;
        if (!(flags & mask) && first) {
            first->sub_004DFC50(&output->linked);
            flags |= mask;
        }
    }
    if (timing && last) {
        Object *link = parent->linked;
        if ((!link || !link->sub_004DCDB0()) && !(flags & 2)) {
            local.eventBits = timing->bits;
            if (local.event < DAT_00733388 || (now > local.event && local.prevF <= local.event)) {
                last->sub_004DFC50(&output->linked);
            }
        }
    }
}

// ============================================================================
// [VERIFIED] VehicleZoneControlBehaviour::vfunc_01 (0x004DC550, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneControlBehaviour::vfunc_01 (0x004DC550, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004DBD50(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleZoneControlBehaviour
{
public:
    virtual void vfunc_00();
    virtual VehicleZoneControlBehaviour* vfunc_01(int a1);
};

VehicleZoneControlBehaviour* VehicleZoneControlBehaviour::vfunc_01(int a1)
{
    sub_004DBD50();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

