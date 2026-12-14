// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/CaseSensitive64BitKey__.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::TRbTree<SoundLoadSequence, 12>::Comp<SoundLoadSequence, 12, om::Name<om::CaseSensitive64BitKey>>::vfunc_00 (0x004A6D80, 77 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Compares the stored unsigned 64-bit value with a nested object's value, returning minus one, zero or one.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004A6D80.cpp --va 0x004A6D80 --bin pc --match sub_004A6D80@Obj
// bin: pc
// what: Compares the stored unsigned 64-bit value with a nested object's value, returning minus one, zero or one.
// va: 0x004A6D80
// tool: gpt-6.1-sol
// how: read

typedef unsigned long long U64;
__forceinline int compare64(const U64&p,const U64&o){if(p<o)return-1;if(p>o)return 1;return 0;}
struct Obj{char pad[8];U64*value;int sub_004A6D80(void*);};
int Obj::sub_004A6D80(void*arg){
 char*base=arg?(char*)arg-12:0;
 char*p=*(char**)(base+0x28);
 return compare64(*value,*(U64*)(p+0x18));
}

