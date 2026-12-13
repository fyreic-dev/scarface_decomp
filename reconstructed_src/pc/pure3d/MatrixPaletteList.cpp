// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/MatrixPaletteList.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::MatrixPaletteList::vfunc_03 (0x006A6160, 53 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Frees the owned buffer, and the object itself when the flag bit is set, then returns the object.
// ============================================================================
// bin: pc
// va: 0x006A6160
// what: Frees the owned buffer, and the object itself when the flag bit is set, then returns the object.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_0076C29C[];
extern "C" char DAT_0073523C[];
extern "C" void __cdecl OperatorDelete(void* p);

class Class_006A6160
{
public:
    Class_006A6160* sub_006A6160(unsigned char a1);
    volatile unsigned m_Field00;
    char m_pad04[0x4];
    void* volatile m_Field08;
};

Class_006A6160* Class_006A6160::sub_006A6160(unsigned char a1)
{
    m_Field00 = (unsigned)DAT_0076C29C;
    void* p = m_Field08;
    if (p) {
        OperatorDelete(p);
    }
    m_Field00 = (unsigned)DAT_0073523C;
    if (a1 & 1) {
        OperatorDelete(this);
    }
    return this;
}

