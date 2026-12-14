// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_CarApplyWeeble.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_CarApplyWeeble::vfunc_01 (0x005436C0, 30 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005436C0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005436C0.cpp --va 0x005436C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_CarApplyWeeble@AICommandMods@@|vfunc_01@Mod_CarApplyWeeble@AICommandMods@' --size 30

// Same machine code as AICommandMods::Mod_CarApplyWeeble::vfunc_01 (0x00134EE0), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_CarApplyWeeble::vfunc_01 (0x005436C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005755D0();
    int sub_00636650();
};

struct Unk_005436C0 {
    char pad_00[0x600]; /* off 0x0 */
    bool field_600;     /* off 0x600 */
};

namespace AICommandMods {

class Mod_CarApplyWeeble {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1, int a2);
};

void Mod_CarApplyWeeble::vfunc_01(int a1, int a2) {
    int value;

    value = ((Object *)a2)->sub_005755D0();
    if (value) {
        Unk_005436C0 *ptr = (Unk_005436C0 *)((Object *)value)->sub_00636650();
        ptr->field_600 = true;
    }
}

} // namespace AICommandMods

// ============================================================================
// [VERIFIED] AICommandMods::Mod_CarApplyWeeble::vfunc_03 (0x005436E0, 30 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005436E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005436E0.cpp --va 0x005436E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@Mod_CarApplyWeeble@AICommandMods@@|vfunc_03@Mod_CarApplyWeeble@AICommandMods@' --size 30

// Same machine code as AICommandMods::Mod_CarApplyWeeble::vfunc_03 (0x00134F00), which was matched first;
// its addresses and names were swapped for this function's.
// AICommandMods::Mod_CarApplyWeeble::vfunc_03 (0x005436E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005755D0();
    int sub_00636650();
};

namespace AICommandMods {

class Mod_CarApplyWeeble {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, int a2);
};

void Mod_CarApplyWeeble::vfunc_03(int a1, int a2) {
    int value;

    value = ((Object *)a2)->sub_005755D0();
    if (value) {
        *(bool *)(((Object *)value)->sub_00636650() + 1536) = false;
    }
}

} // namespace AICommandMods

