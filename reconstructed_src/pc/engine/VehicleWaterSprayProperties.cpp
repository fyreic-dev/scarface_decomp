// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleWaterSprayProperties.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleWaterSprayProperties::vfunc_00 (0x0062D5B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleWaterSprayProperties::vfunc_00 (0x0062D5B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DE24[];

class VehicleWaterSprayProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleWaterSprayProperties::vfunc_00()
{
    return DAT_0082DE24;
}

// ============================================================================
// [VERIFIED] VehicleWaterSprayProperties::vfunc_01 (0x0062DA20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleWaterSprayProperties::vfunc_01 (0x0062DA20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062D5A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleWaterSprayProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleWaterSprayProperties* vfunc_01(int a1);
};

VehicleWaterSprayProperties* VehicleWaterSprayProperties::vfunc_01(int a1)
{
    sub_0062D5A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleWaterSprayProperties::vfunc_04 (0x0062F280, 240 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads the water-spray settings: after the base step (0x004444D0), resolves the effect templates through 0x0062E260 (prop spray, two idle prop, speed spray, turn
// ============================================================================
// bin: pc
// va: 0x0062F280
// what: Loads the water-spray settings: after the base step (0x004444D0), resolves the effect templates through 0x0062E260 (prop spray, two idle prop, speed spray, turn spray, water impact, proximity; named by the game's own texts), then runs 0x004CDFB0 on the block at +0x20.
// how: the portal's starter code as it is (the reading that looks up the matched functions it calls), found by
//      scanning the queue on 2026-12-12.
// tool: starter_synth.py, scan run by claude-fable-5-2

struct Object
{
    void sub_004CDFB0();
};

extern "C" char DAT_00762E1C[];
extern "C" char DAT_00762E38[];
extern "C" char DAT_00762E58[];
extern "C" char DAT_00762E74[];
extern "C" char DAT_00762E90[];
extern "C" char DAT_00762EAC[];
extern "C" void __cdecl sub_0062E260(int, int, int, int);

class VehicleWaterSprayProperties
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    void sub_004444D0(int);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    char m_pad24[0x20];
    int m_Field44; // +0x44
    char m_pad48[0xB4];
    int m_FieldFC; // +0xFC
    char m_pad100[0x2C];
    int m_Field12C; // +0x12C
    char m_pad130[0x3C];
    int m_Field16C; // +0x16C
    int m_Field170; // +0x170
    char m_pad174[0xC];
    int m_Field180; // +0x180
    int m_Field184; // +0x184
    int m_Field188; // +0x188
    char m_pad18C[0xC];
    int m_Field198; // +0x198
    int m_Field19C; // +0x19C
    int m_Field1A0; // +0x1A0
    int m_Field1A4; // +0x1A4
    int m_Field1A8; // +0x1A8
    int m_Field1AC; // +0x1AC
    int m_Field1B0; // +0x1B0
    int m_Field1B4; // +0x1B4
};

void VehicleWaterSprayProperties::vfunc_04(int a1)
{
    int r_ebp, r_ebx, r_edi;

    sub_004444D0(a1);
    a1 = (int)(&m_Field20);
    sub_0062E260(m_Field180, (int)(&m_Field184), (int)(&m_Field20), (int)DAT_00762EAC);
    r_edi = (int)(&m_Field188);
    r_ebx = (int)(&m_Field44);
    r_ebp = 2;
    do {
        sub_0062E260(*(int*)r_edi, r_edi + 8, r_ebx, (int)DAT_00762E90);
        r_edi += 4;
        r_ebx += 92;
        r_ebp -= 1;
    } while (r_ebp);
    sub_0062E260(m_Field198, (int)(&m_Field19C), (int)(&m_FieldFC), (int)DAT_00762E74);
    sub_0062E260(m_Field1A0, (int)(&m_Field1A4), (int)(&m_Field12C), (int)DAT_00762E58);
    sub_0062E260(m_Field1A8, (int)(&m_Field1AC), (int)(&m_Field16C), (int)DAT_00762E38);
    sub_0062E260(m_Field1B0, (int)(&m_Field1B4), (int)(&m_Field170), (int)DAT_00762E1C);
    ((Object*)a1)->sub_004CDFB0();
}

