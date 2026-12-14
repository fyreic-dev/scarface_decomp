// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_VehicleShootingAggression.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_VehicleShootingAggression::vfunc_01 (0x00543580, 22 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00543580
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00543580.cpp --va 0x00543580 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_VehicleShootingAggression@AICommandMods@@|vfunc_01@Mod_VehicleShootingAggression@AICommandMods@' --size 22

// Same machine code as AICommandMods::Mod_VehicleShootingAggression::vfunc_01 (Proto 0x001198B0), which was matched first;
// its addresses and names were swapped for this function's.

struct Object {
    int sub_00574010();
};

struct Unk_00543580 {
    char pad_00[0x4C]; /* off 0x0 */
    int unk4C;         /* off 0x4C */
};

namespace AICommandMods {

class Mod_VehicleShootingAggression {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1, int a2);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int Mod_VehicleShootingAggression::vfunc_01(int a1, int a2) {
    Unk_00543580 *obj;
    int value;

    obj = (Unk_00543580 *)((Object *)a2)->sub_00574010();
    value = obj->unk4C;
    m_Field10 = obj->unk4C;
    return value;
}

} // namespace AICommandMods

// ============================================================================
// [VERIFIED] AICommandMods::Mod_VehicleShootingAggression::vfunc_03 (0x00543610, 22 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommandMods::Mod_VehicleShootingAggression::vfunc_03 (Proto 0x001198D0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_VehicleShootingAggression::vfunc_03 (Proto 0x00543610, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_00574010();
};

namespace AICommandMods {

class Mod_VehicleShootingAggression
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, int a2);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

void Mod_VehicleShootingAggression::vfunc_03(int a1, int a2)
{
    *(int*)(((Object*)a2)->sub_00574010() + 76) = m_Field10;
}

}

