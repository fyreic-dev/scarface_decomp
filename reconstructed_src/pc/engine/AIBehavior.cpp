// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AIBehavior.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIBehavior::vfunc_00 (0x004FEE90, 304 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds an entry by handle, updates it and releases the handle unless it is the current one.
// ============================================================================
// bin: pc
// va: 0x004FEE90
// what: Finds an entry by handle, updates it and releases the handle unless it is the current one.
// how: read
// tool: gpt-6.1-sol
struct Object {
 char pad[0xAC]; int active;
 bool sub_004FA820(Object*);
 void sub_004FA880(Object*);
 bool sub_004F9B00(void*,Object*);
 void sub_004FE9E0(void*,Object*,bool,int,void*,int,int);
 bool sub_00572880();
};
struct Entry { int id, handle; signed int flags:2; signed int rest:30; char pad[0x3c]; int value; };
extern "C" {
extern int* DAT_0080AC04;
void sub_00426060(int);
int sub_00426200(int,int*,void*);
Object* sub_00443A00(int);
}
class Class_004FEE90 {
public:
 char pad0[0x68]; Entry** items; int other; short count; char pad72[0x146]; int handle;
 void sub_004FEE90(int);
};
void Class_004FEE90::sub_004FEE90(int a1) {
 if(a1==handle) return;
 int n=count;
 int i=0;
 for(;i<n;i++) {
  Entry* e=items[(short)i];
  if(e->handle==a1) {
   Object* o=sub_00443A00(e->id);
   if(o) {
    bool fresh=false;
    if(!o->active) {
     fresh=true;
     if(((Object*)((char*)this-32))->sub_004FA820(o)) return;
    }
    int value;
    int result=sub_00426200(a1,&value,&e->value);
    bool flag;
    if(result==1) {
     if(o->sub_00572880())
      flag=((Object*)((char*)this-32))->sub_004F9B00(&e->value,o);
     else flag=false;
    } else flag=result!=2;
    if(flag && fresh)
     ((Object*)((char*)this-32))->sub_004FA880(o);
    else
     ((Object*)((char*)this-32))->sub_004FE9E0(e,o,flag,DAT_0080AC04[11],(char*)o+100,e->flags,1);
   }
   e->handle=-1;
   sub_00426060(a1);
  }
 }
}

// ============================================================================
// [VERIFIED] AIBehavior::vfunc_00 (0x00508920, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AIBehavior::vfunc_00 (0x00508920, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00823BA4[];

class AIBehavior
{
public:
    virtual void* vfunc_00();
};

void* AIBehavior::vfunc_00()
{
    return DAT_00823BA4;
}

// ============================================================================
// [VERIFIED] AIBehavior::vfunc_01 (0x00509830, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIBehavior::vfunc_01 (0x00509830, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00508740(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIBehavior
{
public:
    virtual void vfunc_00();
    virtual AIBehavior* vfunc_01(int a1);
};

AIBehavior* AIBehavior::vfunc_01(int a1)
{
    sub_00508740();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

