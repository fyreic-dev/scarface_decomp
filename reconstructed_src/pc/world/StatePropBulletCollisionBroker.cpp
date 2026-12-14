// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/StatePropBulletCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropBulletCollisionBroker::vfunc_00 (0x0042A5B0, 65 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Queries an object's fields and position and forwards the resulting values to another operation.
// ============================================================================
// bin: pc
// va: 0x0042A5B0
// what: Queries an object's fields and position and forwards the resulting values to another operation.
// tool: gpt-6.1-sol
// how: read

extern "C" int __cdecl sub_0042A310(int,int,int,int);
struct Obj{
 int sub_004979A0();
 int sub_00426C40(int*);
 int sub_00426BA0();
 int sub_00673C00();
};
extern "C" void __stdcall sub_0042A5B0(Obj*obj){
 int temp[3];int value=*(int*)(obj->sub_004979A0()+0x14);
 sub_0042A310(obj->sub_00673C00(),value,obj->sub_00426BA0(),obj->sub_00426C40(temp));
}

