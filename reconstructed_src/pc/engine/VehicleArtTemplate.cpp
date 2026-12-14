// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleArtTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleArtTemplate::vfunc_00 (0x00629F80, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleArtTemplate::vfunc_00 (0x00629F80, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D6E0[];

class VehicleArtTemplate
{
public:
    virtual void* vfunc_00();
};

void* VehicleArtTemplate::vfunc_00()
{
    return DAT_0082D6E0;
}

// ============================================================================
// [VERIFIED] VehicleArtTemplate::vfunc_01 (0x0062A240, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleArtTemplate::vfunc_01 (0x0062A240, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00629F10(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleArtTemplate
{
public:
    virtual void vfunc_00();
    virtual VehicleArtTemplate* vfunc_01(int a1);
};

VehicleArtTemplate* VehicleArtTemplate::vfunc_01(int a1)
{
    sub_00629F10();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VehicleArtTemplate::vfunc_04 (0x0062A260, 522 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves three named transform sources and six additional handles, copies the initial pose, and refreshes active linked objects.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0062A260.cpp --va 0x0062A260 --bin pc --match sub_0062A260@Obj
// bin: pc
// what: Resolves three named transform sources and six additional handles, copies the initial pose, and refreshes active linked objects.
// va: 0x0062A260
// tool: gpt-6.1-sol
// how: read

struct Mat {char data[64];void sub_004CDB40(const Mat&);void sub_004CC540(const Mat&);};
struct Entity {char pad[0x20];Mat matrix;};
extern "C" Entity* __cdecl sub_00443A00(unsigned);
extern "C" void* __cdecl sub_00444540(const char*,int);
extern "C" void* __cdecl sub_007027CC(void*,int,const void*,const void*,int);
extern "C" char DAT_007B8C70[],DAT_007E8DE8[],DAT_007E8E10[],DAT_007E8E40[],DAT_007E8E68[];
struct Handle {
 unsigned id;void sub_004BF5B0(void*);
 operator bool() const {return sub_00443A00(id)!=0;}
 Entity* get()const{return sub_00443A00(id);}
};
__forceinline void* resolve(const char* name,const void* type) {void* p=sub_00444540(name,0);return sub_007027CC(p,0,DAT_007B8C70,type,0);}
struct Obj {
 char pad[0x22];bool active;char pad2[5];Mat*first,*second,*third;Mat pose;char pad3[0x70];
 Handle handles[5];Handle tail;
 const char*firstName,*secondName;Handle firstHandle,secondHandle;const char*thirdName;Handle thirdHandle;const char*names[5];const char*tailName;
 void sub_004444D0(void*);
 void sub_0062A0A0();void sub_00629F90();
 void sub_0062A260(void*);
};
void Obj::sub_0062A260(void*arg){
 sub_004444D0(arg);
 Mat* a=0;Mat* b=0;
 if(firstName && *firstName) {
  void*p=resolve(firstName,DAT_007E8DE8);firstHandle.sub_004BF5B0(p);
  if(firstHandle) {a=&firstHandle.get()->matrix;pose.sub_004CC540(*a);}
 }
 first=a;
 if(secondName && *secondName) {
  void*p=resolve(secondName,DAT_007E8DE8);secondHandle.sub_004BF5B0(p);
  if(secondHandle)b=&secondHandle.get()->matrix;
 }
 second=b;
 if(active){sub_0062A0A0();sub_00629F90();}
 Mat* c=0;
 if(thirdName && *thirdName) {
  void* p=resolve(thirdName,DAT_007E8E10);
  if(p) {
   thirdHandle.sub_004BF5B0(p);
   if(active){Entity* entity=thirdHandle.get();entity->matrix.sub_004CDB40(pose);}
   c=&thirdHandle.get()->matrix;
  }
 }
 third=c;
 Handle* slot=handles;
 int n=5;
 do{
  const char*name=*(const char**)((char*)slot+0x30);
  slot->sub_004BF5B0(0);
  if(name && *name){slot->sub_004BF5B0(resolve(name,DAT_007E8E40));slot->get();}
  ++slot;
 }while(--n);
 Handle*last=&tail;
 const char*name=tailName;
 last->sub_004BF5B0(0);
 if(name && *name){last->sub_004BF5B0(resolve(name,DAT_007E8E68));last->get();}
}

