// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/type_info.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] type_info::vfunc_00 (0x00702780, 75 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Destroys one object or an array of 12-byte objects, optionally freeing the memory, and returns the allocation pointer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00702780.cpp --va 0x00702780 --bin pc --match '??_EClass_00702E0C@@'
// bin: pc
// va: 0x00702780
// what: Destroys one object or an array of 12-byte objects, optionally freeing the memory, and returns the allocation pointer.
// tool: GPT-6.3 Astra
#pragma optimize("s", on)

class Class_00702E0C
{
public:
    virtual ~Class_00702E0C();
    void* m_Data;
    char m_Name[4];
    Class_00702E0C();
};

Class_00702E0C::Class_00702E0C()
{
    m_Data = 0;
    *(int*)m_Name = 0;
}

void force_new_array()
{
    Class_00702E0C* p = new Class_00702E0C[2];
    delete[] p;
}

