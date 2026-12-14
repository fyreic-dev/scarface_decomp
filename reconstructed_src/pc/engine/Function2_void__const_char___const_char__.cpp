// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Function2_void__const_char___const_char__.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CScript::Function2<void, const char*, const char*>::vfunc_00 (0x0041FC00, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0041FC00
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0041FC00.cpp --va 0x0041FC00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@?$Function2@XPBDPBD@CScript@@|vfunc_00@?$Function2@' --size 29

// Same machine code as CScript::Function2<void, const char*, const char*>::vfunc_00 (0x00011500), which was matched first;
// its addresses and names were swapped for this function's.
// CScript::Function2<void, const char*, const char*>::vfunc_00 (0x0041FC00, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_0041FC20(void);

namespace CScript {

class Function2_void__const_char___const_char__ {
  public:
    virtual void vfunc_00(int a1, int a2);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};

void Function2_void__const_char___const_char__::vfunc_00(int a1, int a2) {
    int ptr, value;

    ptr = m_Field0C;
    value = sub_0041FC20();
    ((void(__cdecl *)(int, int))ptr)(value, sub_0041FC20());
}

} // namespace CScript

