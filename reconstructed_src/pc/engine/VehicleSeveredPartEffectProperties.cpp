// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleSeveredPartEffectProperties.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleSeveredPartEffectProperties::vfunc_00 (0x0062D5F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSeveredPartEffectProperties::vfunc_00 (0x0062D5F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DE7C[];

class VehicleSeveredPartEffectProperties
{
public:
    virtual void* vfunc_00();
};

void* VehicleSeveredPartEffectProperties::vfunc_00()
{
    return DAT_0082DE7C;
}

// ============================================================================
// [VERIFIED] VehicleSeveredPartEffectProperties::vfunc_01 (0x0062DA60, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSeveredPartEffectProperties::vfunc_01 (0x0062DA60, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062D5E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleSeveredPartEffectProperties
{
public:
    virtual void vfunc_00();
    virtual VehicleSeveredPartEffectProperties* vfunc_01(int a1);
};

VehicleSeveredPartEffectProperties* VehicleSeveredPartEffectProperties::vfunc_01(int a1)
{
    sub_0062D5E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleSeveredPartEffectProperties::vfunc_04 (0x0062F4B0, 78 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0062F4B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0062F4B0.cpp --va 0x0062F4B0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@VehicleSeveredPartEffectProperties@@|vfunc_04@VehicleSeveredPartEffectProperties@' --size 78

// unit: same source as xb 0x00210E40 (VehicleSeveredPartEffectProperties::vfunc_04): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Object {
    void sub_004CCDD0();
};

extern "C" char DAT_00762F08[];
extern "C" void __stdcall sub_004444D0(int);
extern "C" void __cdecl sub_0062E260(int, int *, int *, const char *);

class VehicleSeveredPartEffectProperties {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

struct Unk_0062F4B0_2 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
};

struct Unk_0062F4B0 {
    char pad_00[0x20];       /* off 0x0 */
    int unk20[3];            /* off 0x20 */
    char pad_2C[0x08];       /* off 0x2c */
    Unk_0062F4B0_2 unk34[3]; /* off 0x34 */
};

void VehicleSeveredPartEffectProperties::vfunc_04(int arg0) {
    Unk_0062F4B0 *self = (Unk_0062F4B0 *)this;
    sub_004444D0(arg0);
    int *base = self->unk20;
    int *ptr0 = base;
    Unk_0062F4B0_2 *ptr1 = self->unk34;
    int count = 3;
    do {
        sub_0062E260(ptr1->unk00, &ptr1->unk04, ptr0, DAT_00762F08);
        ptr0++;
        ptr1++;
        count--;
    } while (count);
    ((Object *)base)->sub_004CCDD0();
}

