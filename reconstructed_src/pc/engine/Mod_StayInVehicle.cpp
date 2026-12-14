// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_StayInVehicle.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_StayInVehicle::vfunc_01 (0x00543190, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AICommandMods::Mod_StayInVehicle::vfunc_01 (0x001349A0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_StayInVehicle::vfunc_01 (0x00543190, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace AICommandMods {

class Mod_StayInVehicle
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1, int a2);
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int Mod_StayInVehicle::vfunc_01(int a1, int a2)
{
    m_Field08 = *(int*)(a2 + 412);
    *(int*)(a2 + 412) = 4;
    return a2;
}

}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_StayInVehicle::vfunc_03 (0x005431B0, 16 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005431B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005431B0.cpp --va 0x005431B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@Mod_StayInVehicle@AICommandMods@@|vfunc_03@Mod_StayInVehicle@AICommandMods@' --size 16

// Same machine code as AICommandMods::Mod_StayInVehicle::vfunc_03 (0x001349C0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_StayInVehicle::vfunc_03 (0x005431B0, 16 bytes)

struct Unk_005431B0 {
    char pad_00[0x19C]; /* off 0x0 */
    int unk19C;         /* off 0x19C */
};

namespace AICommandMods {

class Mod_StayInVehicle {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1, int a2);
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int Mod_StayInVehicle::vfunc_03(int arg0, int arg1) {
    int result = m_Field08;
    Unk_005431B0 *ptr = (Unk_005431B0 *)arg1;

    ptr->unk19C = m_Field08;
    return result;
}

} // namespace AICommandMods

