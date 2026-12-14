// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_UseVehicleExtentsForAccuracy.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_UseVehicleExtentsForAccuracy::vfunc_01 (0x00543360, 34 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00543360
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00543360.cpp --va 0x00543360 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_UseVehicleExtentsForAccuracy@AICommandMods@@|vfunc_01@Mod_UseVehicleExtentsForAccuracy@AICommandMods@' --size 34

// Same machine code as AICommandMods::Mod_UseVehicleExtentsForAccuracy::vfunc_01 (0x00134B80), which was matched first;
// its addresses and names were swapped for this function's.

struct Object {
    int sub_00574010();
};

struct Unk_00543360 {
    char pad_00[0x567]; /* off 0x0 */
    bool unk567;        /* off 0x567 */
};

namespace AICommandMods {

class Mod_UseVehicleExtentsForAccuracy {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, int a2);
    char m_pad04[0x4];
    bool m_Field08; // +0x08
    bool m_Field09; // +0x09
};

void Mod_UseVehicleExtentsForAccuracy::vfunc_01(int a1, int a2) {
    Unk_00543360 *obj;
    bool value;

    obj = (Unk_00543360 *)((Object *)a2)->sub_00574010();
    value = m_Field08;
    m_Field09 = obj->unk567;
    obj->unk567 = value;
}

} // namespace AICommandMods

// ============================================================================
// [VERIFIED] AICommandMods::Mod_UseVehicleExtentsForAccuracy::vfunc_03 (0x00543390, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommandMods::Mod_UseVehicleExtentsForAccuracy::vfunc_03 (0x00134BB0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_UseVehicleExtentsForAccuracy::vfunc_03 (0x00543390, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00574010();
};

namespace AICommandMods {

class Mod_UseVehicleExtentsForAccuracy
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, int a2);
    char m_pad04[0x5];
    bool m_Field09; // +0x09
};

void Mod_UseVehicleExtentsForAccuracy::vfunc_03(int a1, int a2)
{
    *(bool*)(((Object*)a2)->sub_00574010() + 1383) = m_Field09;
}

}

