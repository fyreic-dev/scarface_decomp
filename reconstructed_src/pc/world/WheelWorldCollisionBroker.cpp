// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/WheelWorldCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheelWorldCollisionBroker::vfunc_00 (0x004E36B0, 185 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Queries vectors and parameters, asks the linked node to adjust a negated angle and stores it back on success, always returning false.
// ============================================================================
// bin: pc
// va: 0x004E36B0
// what: Queries vectors and parameters, asks the linked node to adjust a negated angle and stores it back on success, always returning false.
// tool: gpt-6.1-sol
// how: read

struct Vec{float x,y,z;};
struct Node{bool sub_004E2020(const Vec*,Vec*,float*,unsigned short,int,int,unsigned char,int);};
struct Info{char pad[0x14];Node*n;};
struct Obj{
 Info*sub_00673C00();const Vec*sub_00426DF0();void sub_00426F60(Vec*);
 float sub_00426F00();unsigned char sub_00426FE0();
 int sub_00426F20();int sub_00426F50();unsigned short sub_00426F40();void sub_00426F10(float);
};
extern "C" int sub_00421DA0(int);
extern "C" bool __stdcall sub_004E36B0(Obj*self){
 Node*n=self->sub_00673C00()->n;
 if(n){
  Vec v=*self->sub_00426DF0();
  Vec out;self->sub_00426F60(&out);
  float angle=-self->sub_00426F00();
  unsigned char c=self->sub_00426FE0();
  if(n->sub_004E2020(&v,&out,&angle,self->sub_00426F40(),self->sub_00426F50(),self->sub_00426F20(),c,sub_00421DA0(c)))
   self->sub_00426F10(-angle);
 }
 return false;
}

