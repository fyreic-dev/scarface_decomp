// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatDamageProperties.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatDamageProperties::vfunc_04 (0x0061C6C0, 137 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes a reference by name and stores its data pointer or null.
// ============================================================================
// bin: pc
// va: 0x0061C6C0
// what: Refreshes a reference by name and stores its data pointer or null.
// how: read
// tool: claude-haiku
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007E02D0[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_00444540(int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct FieldD8
{
    int v;
    void sub_004BF5B0(int);
};

class Class_0061C6C0
{
public:
    void sub_0061C6C0(int a1);
    void sub_0062EB10(int);
    char pad00[0xD4];
    int m_d4;
    FieldD8 m_d8;
    int m_dc;
};

void Class_0061C6C0::sub_0061C6C0(int a1)
{
    sub_0062EB10(a1);
    char* p = (char*)m_dc;
    int result = 0;
    if (p != 0 && *p != 0) {
        int r = sub_00444540((int)p, 0);
        r = sub_007027CC(r, 0, (int)DAT_007B8C70, (int)DAT_007E02D0, 0);
        m_d8.sub_004BF5B0(r);
        if (sub_00443A00(m_d8.v) != 0) {
            result = sub_00443A00(m_d8.v) + 0x20;
        }
    }
    m_d4 = result;
}

// ============================================================================
// [VERIFIED] BoatDamageProperties::vfunc_00 (0x0061CA30, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatDamageProperties::vfunc_00 (0x0061CA30, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D5AC[];

class BoatDamageProperties
{
public:
    virtual void* vfunc_00();
};

void* BoatDamageProperties::vfunc_00()
{
    return DAT_0082D5AC;
}

// ============================================================================
// [VERIFIED] BoatDamageProperties::vfunc_01 (0x0061CA40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// BoatDamageProperties::vfunc_01 (0x0061CA40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0061CA60(void);
extern "C" void __cdecl sub_0043CE70(int);

class BoatDamageProperties
{
public:
    virtual void vfunc_00();
    virtual BoatDamageProperties* vfunc_01(int a1);
};

BoatDamageProperties* BoatDamageProperties::vfunc_01(int a1)
{
    sub_0061CA60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

