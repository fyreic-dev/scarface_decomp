// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Expression.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Expression::vfunc_03 (0x0068FF50, 59 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Releases this object's two buffers and cleanup state, and frees the object itself when asked.
// ============================================================================
// bin: pc
// va: 0x0068FF50
// what: Releases this object's two buffers and cleanup state, and frees the object itself when asked.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0068FF50.cpp --va 0x0068FF50 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@Expression@pure3d@@|vfunc_03@Expression@pure3d@' --size 59

extern "C" char DAT_0076AA40[];
extern "C" void __cdecl OperatorDelete(int p);
extern "C" void __cdecl sub_006E9810(int a);

class Class_0068FF50 {
  public:
    Class_0068FF50 *sub_0068FF50(int arg0);
    void sub_0043D6E0();
    int m_Field00;     /* off 0x00 */
    char m_pad04[0xC]; /* off 0x04 */
    int m_Field10;     /* off 0x10 */
    int m_Field14;     /* off 0x14 */
};

Class_0068FF50 *Class_0068FF50::sub_0068FF50(int arg0) {
    int ptr = m_Field10;
    m_Field00 = (int)DAT_0076AA40;
    OperatorDelete(ptr);
    OperatorDelete(m_Field14);
    sub_0043D6E0();
    if (arg0 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

