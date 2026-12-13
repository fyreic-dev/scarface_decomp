// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ParamIntConstRange_NISFadeTrack_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ParamIntConstRange<NISFadeTrack>::vfunc_04 (0x00643790, 79 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads a float and applies its integer value at the supplied index if no error occurred.
// ============================================================================
// bin: pc
// va: 0x00643790
// what: Reads a float and applies its integer value at the supplied index if no error occurred.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match sub_00643790
namespace choreo{struct ScriptReader{
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10(int,float*,int);
char pad[12];bool error;void HandleError();
};}
struct O{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5(int,int);int f4;void sub_00643790(int,choreo::ScriptReader*);};
void O::sub_00643790(int index,choreo::ScriptReader* reader){
float f=0;reader->v10(f4,&f,0);if(!reader->error)v5(index,(int)f);reader->HandleError();
}

