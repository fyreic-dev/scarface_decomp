// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WheeledVehicleArtTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheeledVehicleArtTemplate::vfunc_00 (0x0062F650, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledVehicleArtTemplate::vfunc_00 (0x0062F650, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DF2C[];

class WheeledVehicleArtTemplate
{
public:
    virtual void* vfunc_00();
};

void* WheeledVehicleArtTemplate::vfunc_00()
{
    return DAT_0082DF2C;
}

// ============================================================================
// [VERIFIED] WheeledVehicleArtTemplate::vfunc_04 (0x0062F6E0, 144 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: WheeledVehicleArtTemplate: after the base set-up, copies its shared value and its offset (each component plus one) into both wheel records and refreshes each.
// ============================================================================
// bin: pc
// va: 0x0062F6E0
// what: WheeledVehicleArtTemplate: after the base set-up, copies its shared value and its offset (each component plus one) into both wheel records and refreshes each.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0062F6E0.cpp --va 0x0062F6E0 --bin pc --match '?vfunc_04@WheeledVehicleArtTemplate@@'

// WheeledVehicleArtTemplate::vfunc_04 (PC 0x0062F6E0, 144 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Vec3 { float x, y, z; };

struct Wheel
{
    void sub_004AC050();
    int m_Field00; // +0x00
    int m_Field04; // +0x04
    char m_pad08[0xC];
    Vec3 m_Field14; // +0x14
    int m_Field20; // +0x20
};

class Class_0062A260
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_0062A260(int a1);  // this base's own vfunc_04
};

class WheeledVehicleArtTemplate : public Class_0062A260
{
public:
    virtual void vfunc_04(int a1);
    char m_pad04[0x30];
    int m_Field34; // +0x34
    char m_pad38[0x8];
    Vec3 m_Field40; // +0x40
    char m_pad4C[0x124];
    Wheel m_Field170; // +0x170
    Wheel m_Field194; // +0x194
};

void WheeledVehicleArtTemplate::vfunc_04(int a1)
{
    sub_0062A260(a1);
    m_Field170.m_Field04 = m_Field34;
    m_Field194.m_Field04 = m_Field34;
    m_Field170.m_Field14.x = m_Field40.x + 1.0f;
    m_Field170.m_Field14.y = m_Field40.y + 1.0f;
    m_Field170.m_Field14.z = m_Field40.z + 1.0f;
    m_Field170.sub_004AC050();
    m_Field194.m_Field14.x = m_Field40.x + 1.0f;
    m_Field194.m_Field14.y = m_Field40.y + 1.0f;
    m_Field194.m_Field14.z = m_Field40.z + 1.0f;
    m_Field194.sub_004AC050();
}

// ============================================================================
// [VERIFIED] WheeledVehicleArtTemplate::vfunc_01 (0x0062F7A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledVehicleArtTemplate::vfunc_01 (0x0062F7A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062F660(void);
extern "C" void __cdecl sub_0043CE70(int);

class WheeledVehicleArtTemplate
{
public:
    virtual void vfunc_00();
    virtual WheeledVehicleArtTemplate* vfunc_01(int a1);
};

WheeledVehicleArtTemplate* WheeledVehicleArtTemplate::vfunc_01(int a1)
{
    sub_0062F660();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

