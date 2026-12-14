// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Partition.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Skeleton::Partition::vfunc_00 (0x00668680, 47 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00668680
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00668680.cpp --va 0x00668680 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@Partition@Skeleton@pure3d@@|vfunc_00@Partition@Skeleton@pure3d@' --size 47

// Same machine code as pure3d::Skeleton::Partition::vfunc_00 (Proto 0x0022A330), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Skeleton::Partition::vfunc_00 (Proto 0x00668680, 47 bytes)

extern "C" char DAT_00768C10[];
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d { namespace Skeleton {

class Partition
{
public:
    virtual Partition* vfunc_00(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

Partition* Partition::vfunc_00(int a1)
{
    int value;

    value = m_Field08;
    *(int*)this = (int)DAT_00768C10;
    if (m_Field08) {
        sub_0043CE70(value);
    }
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

} }

