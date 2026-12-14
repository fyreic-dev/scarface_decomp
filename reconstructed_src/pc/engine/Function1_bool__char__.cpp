// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Function1_bool__char__.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CScript::Function1<bool, char*>::vfunc_00 (0x0043AB30, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0043AB30
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0043AB30.cpp --va 0x0043AB30 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@?$Function1@_NPAD@CScript@@|vfunc_00@?$Function1@' --size 25

// unit: byte twin of xb 0x000252E0 (CScript::Function1<bool, char*>::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CScript::Function1<bool, char*>::vfunc_00 (0x000252E0, 25 bytes)

extern "C" int __cdecl sub_0041FC20(void);

namespace CScript {

class Class_0043AB30 {
  public:
    virtual void vfunc_00(int arg0, int arg1);
    char pad_04[0x8]; /* off 0x4 */
    int field_0C;     /* off 0xC */
};

void Class_0043AB30::vfunc_00(int arg0, int arg1) {
    int value;

    value = field_0C;
    *(unsigned char *)arg1 = ((bool(__cdecl *)(int))value)(sub_0041FC20());
}

} // namespace CScript

