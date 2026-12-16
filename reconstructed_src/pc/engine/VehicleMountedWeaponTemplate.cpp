// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleMountedWeaponTemplate.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleMountedWeaponTemplate::vfunc_00 (0x0062B490, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleMountedWeaponTemplate::vfunc_00 (0x0062B490, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082DA88[];

class VehicleMountedWeaponTemplate
{
public:
    virtual void* vfunc_00();
};

void* VehicleMountedWeaponTemplate::vfunc_00()
{
    return DAT_0082DA88;
}

// ============================================================================
// [VERIFIED] VehicleMountedWeaponTemplate::vfunc_32 (0x0062B4B0, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0062B4B0
// what: Makes one object: 0x188 bytes from the type's own allocator, built from the two arguments; 0 when
// what: there is no memory.
// tool: Claude Fable 5.2

// VehicleMountedWeaponTemplate::vfunc_32 (PC 0x0062B4B0, 103 bytes)
class Class_0060F410
{
public:
    Class_0060F410(int a1, int a2);
    char m_pad00[0x188];
};

class VehicleMountedWeaponTemplate
{
public:
    Class_0060F410* vfunc_32(int a1, int a2);
};

Class_0060F410* VehicleMountedWeaponTemplate::vfunc_32(int a1, int a2)
{
    return new Class_0060F410(a1, a2);
}

// ============================================================================
// [VERIFIED] VehicleMountedWeaponTemplate::vfunc_01 (0x0062BDE0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleMountedWeaponTemplate::vfunc_01 (0x0062BDE0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0062B4A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleMountedWeaponTemplate
{
public:
    virtual void vfunc_00();
    virtual VehicleMountedWeaponTemplate* vfunc_01(int a1);
};

VehicleMountedWeaponTemplate* VehicleMountedWeaponTemplate::vfunc_01(int a1)
{
    sub_0062B4A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleMountedWeaponTemplate::vfunc_31 (0x0062BE00, 359 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Caches a named skeleton matrix when available, then attaches and configures a named resource and registers its reference with the actor.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0062BE00.cpp --va 0x0062BE00 --bin pc --match sub_0062BE00@Self
// bin: pc
// what: Caches a named skeleton matrix when available, then attaches and configures a named resource and registers its reference with the actor.
// va: 0x0062BE00
// tool: floor-recovery
// how: read

extern "C" void __cdecl sub_006DC520(void*);
inline void __cdecl operator delete(void* p) { if (p) sub_006DC520(p); }
void* __cdecl sub_0043CE00(unsigned int);
__forceinline void* __cdecl operator new(unsigned int n) { return (void*)sub_0043CE00(n); }
struct Matrix{float m[16];};
struct Pose{void sub_004CCF10(int,Matrix*);};
struct Skeleton{int sub_004D1850(const char*,int);Pose*sub_004D0900();};
struct Resource{void sub_0060D8C0(int);void sub_0060E640(int);void sub_0060E2D0(int);};
struct Ref{int value;void sub_004BF5B0(int);};
struct Class_004DB640{
 int f0;Ref first;void*ptr;int fc;Ref second;
 Class_004DB640();
};


struct Actor{
 char pad[0x48];Skeleton skel;
 int sub_00636F10(int);
 void sub_00636F40(int,Resource*);
 int sub_004D1690();
 void sub_00636590(Class_004DB640*);
};
struct Lookup{
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void v17();
virtual void v18();
virtual void v19();
virtual void v20();
virtual void v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual void v27();
virtual void v28();
virtual Resource* v29();
};
extern "C" Matrix DAT_007F1BF0;
extern "C" Lookup*sub_00444540(const char*,int);
struct Self{
 char pad[0x24];const char*key,*name;int value;int data[2];unsigned char dirty;char p39[3];Matrix matrix;
 void sub_0062BE00(Actor*);
};
void Self::sub_0062BE00(Actor*actor){
 if(!actor)return;
 Skeleton*s=&actor->skel;
 if(!s)return;
 Matrix m=DAT_007F1BF0;
 if(key){
  int i=s->sub_004D1850(key,1);
  if(i>=0){
   Pose*p=s->sub_004D0900();
   if(p){p->sub_004CCF10(i,&m);dirty=1;matrix=m;}
  }
 }
 if(name&&*name){
  Lookup*l=sub_00444540(name,0);
  if(l){
   Resource*r=l->v29();
   if(r){
    Actor*owner=*(Actor*volatile*)&actor;
    if(!owner->sub_00636F10(0))owner->sub_00636F40(0,r);
    else owner->sub_00636F40(1,r);
    r->sub_0060D8C0(1);
    r->sub_0060E640(owner->sub_004D1690());
    r->sub_0060E2D0(value);
    Class_004DB640*n=new Class_004DB640;
    Ref*ref=&n->first;
    ref->sub_004BF5B0((int)r);
    *(void**)((char*)ref+4)=data;
    owner=*(Actor*volatile*)&actor;
    ((Ref*)((char*)ref+12))->sub_004BF5B0(owner->sub_004D1690());
    owner->sub_00636590(n);
   }
  }
 }
}

