// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISActivateVehicleAction.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISActivateVehicleAction::vfunc_03 (0x00591100, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISActivateVehicleAction::vfunc_03 (0x00591100, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0058F990(void);
extern "C" void __cdecl sub_0043CE70(int);

class NISActivateVehicleAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISActivateVehicleAction* vfunc_03(int a1);
};

NISActivateVehicleAction* NISActivateVehicleAction::vfunc_03(int a1)
{
    sub_0058F990();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NISActivateVehicleAction::vfunc_07 (0x00591120, 231 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves a key with a fallback and passes the resulting object to a shared manager.
// ============================================================================
// bin: pc
// va: 0x00591120
// what: Resolves a key with a fallback and passes the resulting object to a shared manager.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00591120.cpp --va 0x00591120 --bin pc --match 'sub_00591120' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

struct V3 { float x,y,z; V3(float a,float b,float c):x(a),y(b),z(c){} };
struct Inner
{
    char pad0[0x14];
    int key;      // +0x14
    char pad1[4];
    int f1c;      // +0x1c
};

struct G80
{
    int sub_0043ED90(int);
    void sub_0043F170(int);
};

struct G822
{
    int sub_004EDDF0(int);
};

extern "C" int __cdecl sub_006DC230(int a, int b);
extern "C" int __cdecl sub_004447B0(int k);
extern "C" int DAT_00827318;
extern "C" int DAT_007d2754;
extern "C" G80* DAT_0080ecf4;
extern "C" G822* DAT_00822af8;

class Obj
{
public:
    char pad0[8];
    Inner* f8;   // +0x08
    bool sub_00591120(int unused);
    int sub_0058F9F0(int p1, int p2, const V3* p3, const V3* p4, int p5, int p6, int p7, int p8, int p9, int p10, int p11, int p12, int p13, int p14);
};

bool Obj::sub_00591120(int unused)
{
    int k;
    int r;
    int t;
    int r3;

    k = f8->key;
    if (k != DAT_00827318) {
        k = sub_006DC230(DAT_007d2754, k);
    }
    r = sub_004447B0(k);
    if (r) goto done;
    k = f8->key;
    if (k != DAT_00827318) {
        k = sub_006DC230(DAT_007d2754, k);
    }
    t = DAT_0080ecf4->sub_0043ED90(k);
    if (!t) {
        return false;
    }
    int flags=f8->f1c;
    V3 dir(1,0,0);
    V3 pos(0,0,0);
    r3 = sub_0058F9F0(0, t + 4, &pos, &dir, 0, 0, 0, 0, 0, 0, flags, 0, 0, 1);
    r3 = DAT_00822af8->sub_004EDDF0(r3);
    if (!r3) {
        return false;
    }
    r = r3;
done:
    DAT_0080ecf4->sub_0043F170(r);
    return false;
}

