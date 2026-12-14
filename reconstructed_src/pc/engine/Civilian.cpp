// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Civilian.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] Civilian::vfunc_00 (0x0057C5B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// Civilian::vfunc_00 (0x0057C5B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00826D94[];

class Civilian
{
public:
    virtual void* vfunc_00();
};

void* Civilian::vfunc_00()
{
    return DAT_00826D94;
}

// ============================================================================
// [VERIFIED] Civilian::vfunc_73 (0x0057C920, 149 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: When a prerequisite permits and a position query succeeds, creates and updates a request from the returned data and reports success.
// ============================================================================
// bin: pc
// va: 0x0057C920
// what: When a prerequisite permits and a position query succeeds, creates and updates a request from the returned data and reports success.
// tool: gpt-6.1-sol
// how: read

struct Vec3 {float x,y,z;};
struct S {int a;Vec3 v;int b;};
struct Ret {void sub_00507770();};
struct Obj {bool sub_00575F20(Vec3*,int*,Vec3*,int*);};
extern "C" Obj* __cdecl sub_005746F0();
struct Cls {
 char pad[0x64];Vec3 pos;
 bool sub_00573200();
 Ret* sub_00574010(int,S*,float,int,int,int,int);
 bool sub_0057C920();
};
bool Cls::sub_0057C920(){
 bool result=false;
 int a=0,b;
 Vec3 c;
 Obj*o=sub_005746F0();
 if(!sub_00573200() && o->sub_00575F20(&pos,&b,&c,&a)){
  S s;
  s.v=c;
  s.a=0;s.b=0;
  sub_00574010(b,&s,200.0f,a,0,0,0)->sub_00507770();
  result=true;
 }
 return result;
}

