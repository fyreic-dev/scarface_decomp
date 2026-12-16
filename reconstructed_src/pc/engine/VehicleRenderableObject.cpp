// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleRenderableObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleRenderableObject::vfunc_00 (0x005EDF70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleRenderableObject::vfunc_00 (0x005EDF70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B358[];

class VehicleRenderableObject
{
public:
    virtual void* vfunc_00();
};

void* VehicleRenderableObject::vfunc_00()
{
    return DAT_0082B358;
}

// ============================================================================
// [VERIFIED] VehicleRenderableObject::vfunc_01 (0x005EE050, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleRenderableObject::vfunc_01 (0x005EE050, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005EDF60(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleRenderableObject
{
public:
    virtual void vfunc_00();
    virtual VehicleRenderableObject* vfunc_01(int a1);
};

VehicleRenderableObject* VehicleRenderableObject::vfunc_01(int a1)
{
    sub_005EDF60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleRenderableObject::vfunc_04 (0x005EE070, 396 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates base object state, conditionally releases and recreates named resources, and forwards stored data and settings to them.
// ============================================================================
// bin: pc
// va: 0x005EE070
// what: Updates base object state, conditionally releases and recreates named resources, and forwards stored data and settings to them.
// tool: gpt-6.1-sol
// how: read

struct Buf {
    unsigned char raw[0x70];
    void sub_00465050();
};

struct Obj {
    void sub_005EE070(void* a);
    void sub_004430D0(void* a);
};

extern "C" void sub_00462340(void* p);
extern "C" void* sub_0042BF10(void* a);
extern "C" void* sub_00465E60(void* a, void* b, int c);
extern "C" void* sub_00467590(void* a, void* b, int c, int d);
extern "C" void sub_00462370(void* a, void* b);
extern "C" void sub_00462AA0(void* a, void* b);

void Obj::sub_005EE070(void* a) {
    unsigned char* self = (unsigned char*)this;
    this->sub_004430D0(a);
    register void** p8 = (void**)(self + 0xa8);
    if (*p8 != 0 && (self[0xa5] & 1)) {
        sub_00462340(p8);
        *p8 = 0;
    }
    register void** pb0 = (void**)(self + 0xb0);
    if (*pb0 != 0 && (self[0xa5] & 1)) {
        sub_00462340(pb0);
        *pb0 = 0;
    }
    if (*(void**)(self + 0xb4) && *(void**)(self + 0xbc) && *(char*)*(void**)(self + 0xb4) && *(char*)*(void**)(self + 0xbc) && *p8 == 0) {
        void* res = sub_00465E60(*(void**)(self + 0xb4), sub_0042BF10(*(void**)(self + 0xbc)), 0);
        self[0xa5] |= 2;
        *p8 = res;
    }
    if (*(void**)(self + 0xb8) && *(void**)(self + 0xbc) && *(char*)*(void**)(self + 0xb8) && *(char*)*(void**)(self + 0xbc) && *pb0 == 0) {
        *pb0 = sub_00467590(*(void**)(self + 0xb8), sub_0042BF10(*(void**)(self + 0xbc)), 0, 1);
    }
    {
        void* t = *pb0;
        if (t != 0) {
            sub_00462370(t, self + 0x34);
        }
    }
    if (*p8 != 0) {
        register Buf buf;
        buf.sub_00465050();
        register unsigned char* b = buf.raw;
        *(void**)(b + 0x3c) = *(void**)(self + 0xcc);
        *(void**)(b + 0x24) = *(void**)(self + 0xc0);
        *(void**)(b + 0x28) = *(void**)(self + 0xc4);
        *(void**)(b + 0x30) = *(void**)(self + 0xc8);
        *(void**)(b + 0x40) = *(void**)(self + 0xd0);
        *(void**)(b + 0x44) = *(void**)(self + 0xd4);
        *(void**)(b + 0x48) = *(void**)(self + 0xd8);
        *(void**)(b + 0x50) = *(void**)(self + 0xdc);
        *(void**)(b + 0x60) = *(void**)(self + 0xe0);
        *(void**)(b + 0x8) = *(void**)(self + 0xe4);
        sub_00462AA0(*p8, b);
    }
}

