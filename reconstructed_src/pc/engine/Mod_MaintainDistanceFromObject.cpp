// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_MaintainDistanceFromObject.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_MaintainDistanceFromObject::vfunc_06 (0x005439F0, 491 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves a target and requests movement away or toward it when horizontal distance falls outside configured limits, returning true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005439F0.cpp --va 0x005439F0 --bin pc --match sub_005439F0@Task
// bin: pc
// what: Resolves a target and requests movement away or toward it when horizontal distance falls outside configured limits, returning true.
// va: 0x005439F0
// tool: gpt-6.1-sol
// how: read

extern "C" {
extern const float DAT_007644EC,DAT_00764008,DAT_00746614;
extern char DAT_007B8C70[],DAT_007B8C8C[];
void* __cdecl sub_00443A30(int,int);
void* __cdecl sub_007027CC(void*,int,const void*,const void*,int);
}
struct Vec {float x,y,z;};
struct Pair {int a; float b; Pair* sub_00570980(bool,bool,float); Pair(){} Pair(bool a,bool b,float c){sub_00570980(a,b,c);}};
struct Config {
Pair pair; float f8; int c,d; bool b14,b15,b16,b17,b18; char pad[3]; int p1c,p20,p24;bool b28,b29,b2a,b2b;
void sub_004FA510();
Config(){sub_004FA510();}
};
struct Pos {int a; Vec v;int b;};
struct Param {float r,m,s;bool b;};
struct Entity;
struct Control {Entity* sub_004FB7D0();void sub_004FB120(Pos*,Config*,Param*);void sub_00501A30(Vec*,Config*);};
struct Entity {char pad[0x64];Vec pos;Control* sub_00574010();};
struct Task {int a,b,id;float lo,hi;bool sub_005439F0(int,Entity*,int);};
bool Task::sub_005439F0(int unused,Entity* from,int unused2) {
Control* control=from->sub_00574010();
Entity* target;
if(id==-1) target=control->sub_004FB7D0();
else {void* p=sub_00443A30(id,0);target=(Entity*)sub_007027CC(p,0,DAT_007B8C70,DAT_007B8C8C,0);}
if(target){
Vec& tp=target->pos;
float x=tp.x-from->pos.x;
float z=tp.z-from->pos.z;
float dist=z*z+x*x;
if(dist<lo*lo){
float mid=(hi+lo)*DAT_007644EC;
double boundD=lo;boundD+=DAT_00764008;float bound=(float)boundD;
float radius=bound<mid?bound:mid;
Config cfg;
cfg.pair=Pair(true,false,1.0f);
Param param;param.m=radius<DAT_00746614?(double)radius:(double)DAT_00746614;param.r=radius;param.s=100.0f;param.b=false;
Pos pos;pos.a=0;pos.v=target->pos;pos.b=0;
control->sub_004FB120(&pos,&cfg,&param);
}else if(dist>hi*hi){
double midD=lo;midD+=hi;float mid=(float)(midD*DAT_007644EC);
double boundD=hi;boundD-=DAT_00764008;float bound=(float)boundD;
float radius=bound<mid?mid:bound;
Config cfg;cfg.f8=radius;
cfg.pair=Pair(true,false,1.0f);
control->sub_00501A30(&target->pos,&cfg);
}}
return true;
}

