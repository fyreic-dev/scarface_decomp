// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/CharacterWorldCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterWorldCollisionBroker::vfunc_00 (0x004272E0, 380 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes triangle vertices and contact data to the owning character when the material differs from the excluded material.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004272E0.cpp --va 0x004272E0 --bin pc --match sub_004272E0@4
// bin: pc
// what: Passes triangle vertices and contact data to the owning character when the material differs from the excluded material.
// va: 0x004272E0
// tool: gpt-6.1-sol
// how: read

struct Vec{float x,y,z;};
struct Box{Vec lo,hi;};
struct Block{char p0[8];Vec*verts;int pC;char*faces;int p14;bool large;};
struct Mesh{char p0[0x1c];Block*block;unsigned char sub_006C7580(unsigned short);};
struct Triangle{Vec a,b,c;__forceinline Triangle(Mesh*ma,unsigned short ia,Mesh*mb,unsigned short ib,Mesh*mc,unsigned short ic){const Vec&vc=mc->block->verts[ic];const Vec&vb=mb->block->verts[ib];const Vec&va=ma->block->verts[ia];a=va;b=vb;c=vc;}};
struct Character{void sub_005718D0(void*,const Vec&,const Vec&,float,const Box&,unsigned char,const Triangle&,unsigned short);};
struct Node{char pad[0x14];Character*owner;};
struct Obj{
Node*sub_00673C00();unsigned short sub_00426F40();Mesh*sub_00426F20();unsigned char sub_00426FE0();Box sub_00427120();float sub_00426F00();Vec sub_00426F60();Vec sub_00426E50();void*sub_00426DF0();
};
extern "C" char DAT_0072F568[];
extern "C" int sub_00421D50(const char*);
extern "C" unsigned char __stdcall sub_004272E0(Obj*o){
Character*owner=o->sub_00673C00()->owner;
int material=sub_00421D50(DAT_0072F568);
unsigned current=o->sub_00426F20()->sub_006C7580(o->sub_00426F40());
if(owner && current!=material){
unsigned short id=o->sub_00426F40();Block*b=o->sub_00426F20()->block;unsigned short*face;
if(b->large)face=(unsigned short*)(b->faces+((unsigned short)id<<4));else face=(unsigned short*)(b->faces+(unsigned short)id*8);
Triangle tri(o->sub_00426F20(),face[0],o->sub_00426F20(),face[1],o->sub_00426F20(),face[2]);
owner->sub_005718D0(o->sub_00426DF0(),o->sub_00426E50(),o->sub_00426F60(),o->sub_00426F00(),o->sub_00427120(),o->sub_00426FE0(),tri,o->sub_00426F40());
}
return 0;
}

