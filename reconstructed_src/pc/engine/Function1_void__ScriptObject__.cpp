// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Function1_void__ScriptObject__.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CScript::Function1<void, ScriptObject*>::vfunc_00 (0x0041FB10, 19 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041FB10
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041FB10.cpp --va 0x0041FB10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@?$Function1@XPAVScriptObject@@@CScript@@|vfunc_00@?$Function1@' --size 19

// Same machine code as CScript::Function1<void, ScriptObject*>::vfunc_00 (0x00011480), which was matched first;
// its addresses and names were swapped for this function's.
// CScript::Function1<void, ScriptObject*>::vfunc_00 (0x0041FB10, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_0041FB30(void);

namespace CScript {

class Function1_void__ScriptObject__ {
  public:
    virtual void vfunc_00(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

void Function1_void__ScriptObject__::vfunc_00(int arg0, int arg1) {
    void(__cdecl * ptr)(int) = (void(__cdecl *)(int))m_Field0C;
    ptr(sub_0041FB30());
}

} // namespace CScript

