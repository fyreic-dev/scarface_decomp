// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FEProjectObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FEProjectObject::vfunc_00 (0x00438C50, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FEProjectObject::vfunc_00 (0x00438C50, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080C32C[];

class FEProjectObject
{
public:
    virtual void* vfunc_00();
};

void* FEProjectObject::vfunc_00()
{
    return DAT_0080C32C;
}

// ============================================================================
// [VERIFIED] FEProjectObject::vfunc_01 (0x00438C60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FEProjectObject::vfunc_01 (0x00438C60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00438C80(void);
extern "C" void __cdecl sub_0043CE70(int);

class FEProjectObject
{
public:
    virtual void vfunc_00();
    virtual FEProjectObject* vfunc_01(int a1);
};

FEProjectObject* FEProjectObject::vfunc_01(int a1)
{
    sub_00438C80();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] FEProjectObject::vfunc_17 (0x004427E0, 113 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the supplied value to every collection member that can be cast to either of two supported types.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004427E0.cpp --va 0x004427E0 --bin pc --match sub_004427E0@Class_004427E0
// bin: pc
// what: Passes the supplied value to every collection member that can be cast to either of two supported types.
// va: 0x004427E0
// tool: claude-opus
// how: read

extern "C" int __cdecl sub_007027CC(int a1, int a2, int a3, int a4, int a5);
extern "C" char DAT_007B8C70;
extern "C" char DAT_007BBEC4;
extern "C" char DAT_007B8DD4;

#define V(n) virtual void s##n();
struct Obj44
{
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16)
    virtual void vfunc_17(int a1);
};

class Class_004427E0
{
public:
    void sub_004427E0(int a1);
    int get(short i){return m_Field30[i];}
    char m_pad00[0x30];
    int* m_Field30; // +0x30
    char m_pad34[0x4];
    short m_Field38; // +0x38
};

void Class_004427E0::sub_004427E0(int a1)
{
    int n = (int)m_Field38;
    for (int i = 0; i < n; i++) {
        Obj44* r = (Obj44*)sub_007027CC(get((short)i), 0, (int)&DAT_007B8C70, (int)&DAT_007BBEC4, 0);
        if (r) {
            r->vfunc_17(a1);
        } else {
            Obj44* q = (Obj44*)sub_007027CC(get((short)i), 0, (int)&DAT_007B8C70, (int)&DAT_007B8DD4, 0);
            if (q)
                q->vfunc_17(a1);
        }
    }
}

