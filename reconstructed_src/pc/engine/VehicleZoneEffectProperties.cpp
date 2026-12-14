// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleZoneEffectProperties.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleZoneEffectProperties::vfunc_00 (0x0062B830, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneEffectProperties::vfunc_00 (0x0062B830, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DC14[];

class VehicleZoneEffectProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleZoneEffectProperties::vfunc_00()
{
    return DAT_0082DC14;
}

// ============================================================================
// [VERIFIED] VehicleZoneEffectProperties::vfunc_01 (0x0062C830, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleZoneEffectProperties::vfunc_01 (0x0062C830, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B820(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleZoneEffectProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleZoneEffectProperties* vfunc_01(int a1);
};

VehicleZoneEffectProperties* VehicleZoneEffectProperties::vfunc_01(int a1)
{
    sub_0062B820();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleZoneEffectProperties::vfunc_04 (0x0062C850, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0062C850
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0062C850.cpp --va 0x0062C850 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@VehicleZoneEffectProperties@@|vfunc_04@VehicleZoneEffectProperties@' --size 57

// unit: same source as xb 0x0020E5B0 (VehicleZoneEffectProperties::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_0062C850_2 {
    char pad_00[0x0C]; /* off 0x00 */
};

struct Object {
    void sub_0062C750(Unk_0062C850_2 *);
    char pad_00[0x10]; /* off 0x00 */
};

struct Unk_0062C850 {
    char pad_00[0x20];        /* off 0x00 */
    Unk_0062C850_2 unk20[30]; /* off 0x20 */
    Object unk188[30];        /* off 0x188 */
};

extern "C" void __stdcall sub_004444D0(int);

class VehicleZoneEffectProperties {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

void VehicleZoneEffectProperties::vfunc_04(int arg0) {
    Unk_0062C850 *self;
    Unk_0062C850_2 *ptr0;
    Object *ptr1;
    int count;

    self = (Unk_0062C850 *)this;
    sub_004444D0(arg0);
    ptr1 = self->unk188;
    ptr0 = self->unk20;
    for (count = 30; count != 0; count--) {
        ptr1->sub_0062C750(ptr0);
        ptr0++;
        ptr1++;
    }
}

