// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_UseCoverObject.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_UseCoverObject::vfunc_05 (0x00543310, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00543310
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00543310.cpp --va 0x00543310 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@Mod_UseCoverObject@AICommandMods@@|vfunc_05@Mod_UseCoverObject@AICommandMods@' --size 46

// Same machine code as AICommandMods::Mod_UseCoverObject::vfunc_05 (0x00134B30), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_UseCoverObject::vfunc_05 (0x00543310, 46 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004F9D40(int, int);
    int sub_00574010();
};

extern "C" int __cdecl sub_00443A00(int);

namespace AICommandMods {

class Mod_UseCoverObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1, int a2, int a3);
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

void Mod_UseCoverObject::vfunc_05(int arg0, int arg1, int arg2) {
    int value, result;

    value = ((Object *)arg1)->sub_00574010();
    result = sub_00443A00(m_Field08);
    if (result) {
        ((Object *)value)->sub_004F9D40(result, 1);
    }
}

} // namespace AICommandMods

