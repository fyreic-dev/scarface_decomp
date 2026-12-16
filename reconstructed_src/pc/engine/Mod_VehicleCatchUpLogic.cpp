// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_VehicleCatchUpLogic.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_VehicleCatchUpLogic::vfunc_02 (0x00543DC0, 246 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets an available output to a distance-interpolated value scaled by a global factor capped at one, and always returns true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00543DC0.cpp --va 0x00543DC0 --bin pc --match sub_00543DC0@Obj
// bin: pc
// what: Sets an available output to a distance-interpolated value scaled by a global factor capped at one, and always returns true.
// va: 0x00543DC0
// tool: claude-haiku
// how: read

extern "C" double __cdecl sqrt(double);
extern "C" float DAT_007c8be0;
struct Vec {float x,y,z;double Distance(const Vec&b)const{float dx=x-b.x,dy=y-b.y,dz=z-b.z;return sqrt(dz*dz+dy*dy+dx*dx);}};
struct Out {char pad[0x28];float result;};
struct Actor {char pad[0x64];Vec pos;char pad70[0x5c];Out*out;};
struct Input {Actor*sub_005755D0();};
extern "C" Actor* DAT_00825a78;
struct Obj {char pad[8];float a,b,lo,hi;bool sub_00543DC0(int,Input*);};
bool Obj::sub_00543DC0(int unused,Input*input){
 Actor*p=input->sub_005755D0();
 if(p){
  Out*out=p->out;
  if(out){
   Vec v=DAT_00825a78->pos;
   double d=v.Distance(p->pos);float L=d;
   float f;
   if((float)d>hi)f=a;
   else if(L<lo)f=b;
   else f=(1.0f-(L-lo)/(hi-lo))*(b-a)+a;
   out->result=(DAT_007c8be0<1.0f?DAT_007c8be0:1.0f)*f;
  }
 }
 return true;
}

