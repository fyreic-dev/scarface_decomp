// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/DefaultParticleGeneratorHandler.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DefaultParticleGeneratorHandler::vfunc_04 (0x00691180, 28 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true if the given ID is one of three specific values in a small range.
// ============================================================================
// bin: pc
// va: 0x00691180
// what: Returns true if the given ID is one of three specific values in a small range.
// tool: claude-haiku
extern "C" unsigned char __stdcall sub_00691180(unsigned int a1)
{
    if (a1 >= 0x15b00u && a1 <= 0x15b02u) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] pure3d::DefaultParticleGeneratorHandler::vfunc_05 (0x00692020, 100 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Dispatches an object and argument to one of three handlers according to the object's type, returning zero for other types.
// ============================================================================
// bin: pc
// va: 0x00692020
// what: Dispatches an object and argument to one of three handlers according to the object's type, returning zero for other types.
// tool: gpt-6.1-sol
// how: read

struct Object{int sub_006EB350();};
struct C{
 int sub_00691930(Object*,int);
 int sub_00691B10(Object*,int);
 int sub_00691D30(Object*,int);
 int sub_00692020(Object*,int);
};
int C::sub_00692020(Object*a,int b){
 int result=0;
 switch(a->sub_006EB350()){
 case 0x15b00:result=sub_00691930(a,b);break;
 case 0x15b01:result=sub_00691B10(a,b);break;
 case 0x15b02:result=sub_00691D30(a,b);break;
 }
 return result;
}

