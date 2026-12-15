// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/RoomTriggerObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] RoomTriggerObject::vfunc_00 (0x006311E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// RoomTriggerObject::vfunc_00 (0x006311E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082E19C[];

class RoomTriggerObject
{
public:
    virtual void* vfunc_00();
};

void* RoomTriggerObject::vfunc_00()
{
    return DAT_0082E19C;
}

// ============================================================================
// [VERIFIED] RoomTriggerObject::vfunc_01 (0x00631300, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// RoomTriggerObject::vfunc_01 (0x00631300, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006311F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class RoomTriggerObject
{
public:
    virtual void vfunc_00();
    virtual RoomTriggerObject* vfunc_01(int a1);
};

RoomTriggerObject* RoomTriggerObject::vfunc_01(int a1)
{
    sub_006311F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] RoomTriggerObject::vfunc_04 (0x00631350, 380 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Rebuilds a callback resource from up to twenty vector properties and an optional scalar, then clears the consumed properties.
// ============================================================================
// bin: pc
// va: 0x00631350
// what: Rebuilds a callback resource from up to twenty vector properties and an optional scalar, then clears the consumed properties.
// tool: gpt-6-astra
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00631350.cpp --va 0x00631350 --bin pc --match '?sub_00631350@Self@@QAEX_N@Z'

struct Trip { int a, b, c; };
struct Self {
    char pad[0x20];
    void* f20;
    void sub_00631350(bool flag);
    void sub_004444D0(bool);
    char* sub_00444310(const char*, int);
    void sub_004453D0(const char*, int, int);
};

extern "C" __declspec(dllimport) int __cdecl sprintf(char*, const char*, ...);
extern "C" const char DAT_0075cfe8[];
extern "C" const char DAT_0075cfe0[];
extern "C" const char DAT_007637a8[];
extern "C" void __cdecl sub_004BDBA0(void*);
extern "C" Trip* __cdecl sub_004C11A0(Trip*, const char*);
extern "C" double __cdecl sub_004C0880(const char*);
extern "C" void* __cdecl sub_004BDB10(int, Trip*, float, void (*)());
extern "C" unsigned __cdecl strlen(const char*);
extern "C" void sub_00631320();

struct Ctx { char a, b, c; volatile bool cont; float extra; unsigned spare; };

void Self::sub_00631350(bool flag) {
    sub_004444D0(flag);
    if (!flag) return;
    if (f20) {
        sub_004BDBA0(f20);
        f20 = 0;
    }
    Ctx ctx;
    int count = 0;
    ctx.cont = true;
    ctx.extra = count;
    Trip tmp;
    char buf[256];
    Trip arr[20];
    do {
        if(count>=20)break;
        sprintf(buf, DAT_0075cfe8, count);
        char* s = sub_00444310(buf, 0);
        if(s && (ctx.spare=strlen(s))) {
            Trip* dst = &arr[count++];
            Trip* r = sub_004C11A0(&tmp, s);
            *dst = *r;
        } else {
            ctx.cont = false;
        }
        sub_004453D0(buf, 0, 0);
    }while(ctx.cont);
    char* s2 = sub_00444310(DAT_0075cfe0, 0);
    if (s2) {
        if((ctx.spare=strlen(s2)))ctx.extra=(float)sub_004C0880(s2);
    }
    sub_004453D0(DAT_0075cfe0, 0, 0);
    if (count > 0) {
        f20 = sub_004BDB10(count, arr, ctx.extra, sub_00631320);
    }
    if (f20) {
        *(Self**)f20 = this;
    }
    char* s3 = sub_00444310(DAT_007637a8, 0);
    if (s3) {
        sub_004453D0(DAT_007637a8, 0, 0);
    }
}

