// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, om/CaseSensitive64BitKey__.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::TRbTree<om::Entity, 4>::Comp<om::Entity, 4, om::Name<om::CaseSensitive64BitKey>>::vfunc_00 (0x006ED300, 72 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Compares the stored unsigned 64-bit value with a node key derived from the supplied pointer, returning minus one, zero or one.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006ED300.cpp --va 0x006ED300 --bin pc --match sub_006ED300@Obj
// bin: pc
// what: Compares the stored unsigned 64-bit value with a node key derived from the supplied pointer, returning minus one, zero or one.
// va: 0x006ED300
// tool: gpt-6.1-sol
// how: read

typedef unsigned __int64 U64;
__forceinline int compare(const U64&a,const U64&b){if(a<b)return -1;if(a>b)return 1;return 0;}
struct Node {char pad[0x18];U64 key;};
struct Obj {char pad[8];U64* value;int sub_006ED300(void*);};
int Obj::sub_006ED300(void* p) {
 Node*n=p?(Node*)((char*)p-4):0;
 return compare(*value,n->key);
}

