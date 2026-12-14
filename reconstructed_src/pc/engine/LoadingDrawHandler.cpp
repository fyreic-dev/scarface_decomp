// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LoadingDrawHandler.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FrontEndManager::LoadingDrawHandler::vfunc_00 (0x00438FB0, 27 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00438FB0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00438FB0.cpp --va 0x00438FB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@LoadingDrawHandler@FrontEndManager@@|vfunc_00@LoadingDrawHandler@FrontEndManager@' --size 27

// unit: same source as xb 0x00023F50 (FrontEndManager::LoadingDrawHandler::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FrontEndManager::LoadingDrawHandler::vfunc_00 (0x00023F50, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00678C50(int);
};

extern "C" bool DAT_007BDA08;
extern "C" int DAT_0080C2A0;

namespace FrontEndManager {

class LoadingDrawHandler {
  public:
    virtual void vfunc_00();
};

void LoadingDrawHandler::vfunc_00() {
    if (DAT_007BDA08) {
        if (DAT_0080C2A0) {
            ((Object *)DAT_0080C2A0)->sub_00678C50(1);
        }
    }
}

} // namespace FrontEndManager

