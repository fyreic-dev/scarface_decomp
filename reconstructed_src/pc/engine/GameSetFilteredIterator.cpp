// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GameSetFilteredIterator.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameSetFilteredIterator::vfunc_00 (0x00512EC0, 34 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00512EC0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00512EC0.cpp --va 0x00512EC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@GameSetFilteredIterator@@|vfunc_00@GameSetFilteredIterator@' --size 34

// Same machine code as GameSetFilteredIterator::vfunc_00 (Proto 0x000F3250), which was matched first;
// its addresses and names were swapped for this function's.
// GameSetFilteredIterator::vfunc_00 (Proto 0x00512EC0, 34 bytes)

struct Field04
{
    virtual int vfunc_00();
};

struct Field08
{
    virtual bool vfunc_00(int);
};

class GameSetFilteredIterator
{
public:
    virtual int vfunc_00();
    Field04* m_Field04; // +0x04
    Field08* m_Field08; // +0x08
};

int GameSetFilteredIterator::vfunc_00()
{
    int result;

    do {
        result = m_Field04->vfunc_00();
    } while (result && !m_Field08->vfunc_00(result));
    return result;
}

