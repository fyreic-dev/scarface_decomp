// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleZoneMeshProperties.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleZoneMeshProperties::vfunc_00 (0x0062B810, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneMeshProperties::vfunc_00 (0x0062B810, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DBE8[];

class VehicleZoneMeshProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleZoneMeshProperties::vfunc_00()
{
    return DAT_0082DBE8;
}

// ============================================================================
// [VERIFIED] VehicleZoneMeshProperties::vfunc_01 (0x0062C3C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneMeshProperties::vfunc_01 (0x0062C3C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B7B0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleZoneMeshProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleZoneMeshProperties* vfunc_01(int a1);
};

VehicleZoneMeshProperties* VehicleZoneMeshProperties::vfunc_01(int a1)
{
    sub_0062B7B0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleZoneMeshProperties::vfunc_04 (0x0062C3E0, 281 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves thirty named handles and assigns identifiers 1 through 4 to nested data for four selected entries.
// ============================================================================
// bin: pc
// va: 0x0062C3E0
// what: Resolves thirty named handles and assigns identifiers 1 through 4 to nested data for four selected entries.
// tool: claude-haiku
// how: read

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007E9208[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" void __stdcall sub_004444D0(int);
extern "C" int __cdecl sub_004447B0(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct Object {
    void sub_004BF5B0(int);
};

struct Unk_0062C3E0 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
};

struct Unk_0062C3E0_2 {
    char pad_00[0x3C]; /* off 0x0 */
    int unk3C;         /* off 0x3C */
};

struct Unk_0062C3E0_3 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

class Class_0062C3E0 {
  public:
    void sub_0062C3E0(int a1);
    char m_pad00[0x380];         /* off 0x0 */
    Unk_0062C3E0 m_Field380[30]; /* off 0x380 */
};

void Class_0062C3E0::sub_0062C3E0(int a1) {
    Unk_0062C3E0 *base;
    Unk_0062C3E0 *slot;
    int count;
    int r;

    sub_004444D0(a1);
    base = m_Field380;
    slot = base;
    count = 30;
    do {
        if (slot->unk00) {
            int obj = sub_004447B0(slot->unk00);
            ((Object *)&slot->unk04)->sub_004BF5B0(sub_007027CC(obj, 0, (int)DAT_007B8C70, (int)DAT_007E9208, 0));
        } else {
            ((Object *)&slot->unk04)->sub_004BF5B0(0);
        }
        slot += 1;
        count -= 1;
    } while (count);

    r = sub_00443A00(m_Field380[18].unk04);
    if (r) {
        r = sub_00443A00(m_Field380[18].unk04);
        r = ((Unk_0062C3E0_2 *)r)->unk3C;
        if (r)
            ((Unk_0062C3E0_3 *)r)->unk10 = 1;
    }
    r = sub_00443A00(m_Field380[19].unk04);
    if (r) {
        r = sub_00443A00(m_Field380[19].unk04);
        r = ((Unk_0062C3E0_2 *)r)->unk3C;
        if (r)
            ((Unk_0062C3E0_3 *)r)->unk10 = 2;
    }
    r = sub_00443A00(m_Field380[1].unk04);
    if (r) {
        r = sub_00443A00(m_Field380[1].unk04);
        r = ((Unk_0062C3E0_2 *)r)->unk3C;
        if (r)
            ((Unk_0062C3E0_3 *)r)->unk10 = 3;
    }
    r = sub_00443A00(base->unk04);
    if (r) {
        r = sub_00443A00(base->unk04);
        r = ((Unk_0062C3E0_2 *)r)->unk3C;
        if (r)
            ((Unk_0062C3E0_3 *)r)->unk10 = 4;
    }
}

