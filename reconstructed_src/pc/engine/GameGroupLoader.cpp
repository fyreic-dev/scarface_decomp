// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GameGroupLoader.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameGroupLoader::vfunc_06 (0x00441E60, 247 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads items into a temporary container, passes each item and its identifier to the output object, and frees the container.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00441E60.cpp --va 0x00441E60 --bin pc --match sub_00441E60
// bin: pc
// what: Loads items into a temporary container, passes each item and its identifier to the output object, and frees the container.
// va: 0x00441E60
// tool: floor-recovery
// how: read

extern "C" void __cdecl sub_006DC520(void*);
inline void __cdecl operator delete(void* p) { if (p) sub_006DC520(p); }
void* __cdecl sub_0043CE00(unsigned int);
__forceinline void* __cdecl operator new(unsigned int n) { return (void*)sub_0043CE00(n); }

extern "C" void __cdecl OperatorDelete(void*);
struct Class_0043C730{int value;void sub_0043C710(int);void sub_0043C730();Class_0043C730(int v){sub_0043C710(v);}~Class_0043C730(){sub_0043C730();}};
struct Item{int a,b,id;};
struct Container{
 Item**begin;Item**end;Item**cap;int other;
 Container(){begin=(Item**)operator new(128);if(begin){end=begin;cap=begin+32;}else{end=0;cap=0;}}
 ~Container(){end=begin;if(begin)OperatorDelete(begin);}
};
extern "C" int __cdecl sub_00445960(Container*);
extern "C" void __cdecl sub_00441D00(int,int,int,int);
struct Obj{void sub_006E9A10(int,Item*);};
void __stdcall sub_00441E60(int a,int b,int c,Obj*out){
 Container*values;
 {Class_0043C730 guard(1);values=new Container;}
 sub_00441D00(a,b,c,sub_00445960(values));
 for(Item**p=values->begin,*const*end=values->end;p!=end;++p)out->sub_006E9A10((*p)->id,*p);
 values->~Container();
 OperatorDelete(values);
}

