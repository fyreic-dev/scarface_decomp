// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/CaseInsensitive64BitKey__.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::TRbTree<SoundLoadClip, 12>::Comp<SoundLoadClip, 12, om::Name<om::CaseInsensitive64BitKey>>::vfunc_00 (0x004A71D0, 71 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Compares the stored unsigned 64-bit value with the value twelve bytes before the supplied pointer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004A71D0.cpp --va 0x004A71D0 --bin pc --match sub_004A71D0@Class_004A71D0
// bin: pc
// what: Compares the stored unsigned 64-bit value with the value twelve bytes before the supplied pointer.
// va: 0x004A71D0
// tool: gpt-6.1-sol
// how: read

class Class_004A71D0
{
public:
    int sub_004A71D0(void* a1);
    char m_pad00[8];
    unsigned long long* m_Field08;
};

__forceinline int compare64(const unsigned long long& p,const unsigned long long& o){if(p<o)return -1;if(p>o)return 1;return 0;}
int Class_004A71D0::sub_004A71D0(void* a1)
{
    unsigned long long* q = a1 ? (unsigned long long*)((char*)a1 - 0xc) : (unsigned long long*)0;
    return compare64(*m_Field08,*q);
}

