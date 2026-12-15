// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TimeSlicer.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TimeSlicer::vfunc_02 (0x004C1440, 98 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances four linked-object timers and calls each object when its timer exceeds its period, retaining the excess time.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004C1440.cpp --va 0x004C1440 --bin pc --match sub_004C1440@Class_004C1440
// bin: pc
// what: Advances four linked-object timers and calls each object when its timer exceeds its period, retaining the excess time.
// va: 0x004C1440
// tool: gpt-6.1-sol
// how: read

extern "C" void __cdecl sub_005E1BB0(int a);

class Base_004C1440 {
public:
    virtual void v0(void* p);
};

struct Ent_004C1440 {
    Base_004C1440* obj;
    float max;
    float cur;
};

struct Arg_004C1440 {
    char pad[0xc];
    float f;
};

union Arg{Arg_004C1440*p;volatile float f;};
class Class_004C1440 {
public:
    char pad0[4];
    Ent_004C1440 ents[4];
    __forceinline void tick(Arg a1) {
    Arg_004C1440* data=a1.p;
    for (int i=0;i<4;i++) {
      Ent_004C1440* e=&ents[i];
      if(e->obj) {float t=data->f+e->cur; a1.f=t;e->cur=t;
        if(a1.f>e->max) {e->cur=a1.f-e->max;e->obj->v0(this);}
      }
    }
    }
    void sub_004C1440(Arg a1, int a2, int a3);
};

void Class_004C1440::sub_004C1440(Arg a1, int a2, int a3)
{
    sub_005E1BB0(0xb);
    tick(a1);
    ((void(__cdecl*)(void))sub_005E1BB0)();
}

// ============================================================================
// [VERIFIED] TimeSlicer::vfunc_00 (0x004C14F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TimeSlicer::vfunc_00 (0x004C14F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004C1420(void);
extern "C" void __cdecl sub_0043CE70(int);

class TimeSlicer
{
public:
    virtual TimeSlicer* vfunc_00(int a1);
};

TimeSlicer* TimeSlicer::vfunc_00(int a1)
{
    sub_004C1420();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

