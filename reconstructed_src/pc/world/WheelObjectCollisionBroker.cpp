// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, world/WheelObjectCollisionBroker.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheelObjectCollisionBroker::vfunc_00 (0x0042B100, 246 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries a linked manager using position and reversed direction, stores the negated result on success, and returns false.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0042B100.cpp --va 0x0042B100 --bin pc --match sub_0042B100@4
// bin: pc
// what: Queries a linked manager using position and reversed direction, stores the negated result on success, and returns false.
// va: 0x0042B100
// tool: gpt-6.1-sol
// how: read

struct Vec {float x,y,z;Vec(){} Vec(float a,float b,float c):x(a),y(b),z(c){} Vec operator-()const{return Vec(-x,-y,-z);} };
struct Manager {bool sub_004E2020(const Vec&,const Vec&,float*,unsigned,int,int,int,int);void sub_004E35F0(int);};
struct Record {char pad[0x14];Manager* manager;};
struct Config {char pad[0xc0];int handle;};
struct Record2 {char pad[0x14];Config* conf;};
struct Obj {Record* sub_004979A0();const Vec& sub_00426BF0();Vec sub_00426C40();float sub_00426F00();void sub_00426F10(float);Record2* sub_00673C00();};
extern "C" int sub_00421DA0(int);
extern "C" char* sub_00443A00(int);
extern "C" bool __stdcall sub_0042B100(Obj* object){
 Obj* ob=*(Obj* volatile*)&object;
 Manager* mgr=ob->sub_004979A0()->manager;
 if(mgr){
  Vec pos=ob->sub_00426BF0();
  Vec dir=-ob->sub_00426C40();
  float hit=-ob->sub_00426F00();
  int arg=sub_00421DA0(0);
  if(mgr->sub_004E2020(pos,dir,&hit,65535,0,0,0,arg))ob->sub_00426F10(-hit);
  Config* c=ob->sub_00673C00()->conf;
  if(c && sub_00443A00(c->handle) && (sub_00443A00(c->handle)[0x171]&0x80))mgr->sub_004E35F0(0);
 }
 return false;
}

