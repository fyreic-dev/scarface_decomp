// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SpawnTriggerObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SpawnTriggerObject::vfunc_00 (0x006048F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// SpawnTriggerObject::vfunc_00 (0x006048F0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BFF4[];

class SpawnTriggerObject
{
public:
    virtual void* vfunc_00();
};

void* SpawnTriggerObject::vfunc_00()
{
    return DAT_0082BFF4;
}

// ============================================================================
// [VERIFIED] SpawnTriggerObject::vfunc_04 (0x006049B0, 363 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, reads up to 20 vector properties and an optional scale, clears those properties, and stores a newly allocated result object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006049B0.cpp --va 0x006049B0 --bin pc --match sub_006049B0@Self
// bin: pc
// what: When enabled, reads up to 20 vector properties and an optional scale, clears those properties, and stores a newly allocated result object.
// va: 0x006049B0
// tool: floor-recovery
// how: read

extern "C" char DAT_0075CFE0[],DAT_0075CFE8[];
extern "C" __declspec(dllimport) int __cdecl sprintf(char*,const char*,...);
extern "C" unsigned __cdecl strlen(const char*);
struct Vec{float x,y,z;};
extern "C" Vec sub_004C11A0(const char*);
extern "C" float sub_004C0880(const char*);
extern "C" void* sub_004BD190(unsigned);
extern "C" void sub_004BD1B0(void*);
struct Class_004BD1B0 { static void* operator new(unsigned n){return sub_004BD190(n);} static void operator delete(void*); };
struct Class_004BD820 : public Class_004BD1B0 {
 char data[40];
 Class_004BD820(int,Vec*,float,int);
 
 
};
struct Self {
 char pad[32];Class_004BD820* result;
 void sub_004444D0(int);
 const char* sub_00444310(const char*,int);
 void sub_004453D0(const char*,int,int);
 void sub_006049B0(int);
};
void Self::sub_006049B0(int a) {
 /* @region R0000 */
 Self* self=this;
 Self* volatile saved=self;
 self->sub_004444D0(a);
 if(!(unsigned char)a)return;
 char name[256];
 Vec pts[20];
 int n=0;
 bool go=true;
 float scale=0;
 Vec* out=pts;
 volatile unsigned slot;
 do {
  if(n>=20)break;
  sprintf(name,DAT_0075CFE8,n);
  const char* s=self->sub_00444310(name,0);
  /* @endregion */
  /* @region R007F */
  if(s){
   unsigned len=strlen(s);
   slot=len;
   if(len){
    Vec* dest=out;
    ++n;
    ++out;
    *dest=sub_004C11A0(s);
    self=saved;
   }else go=false;
  }else go=false;
  self->sub_004453D0(name,0,0);
 }while(go);
 /* @endregion */
 /* @region R00C1 */
 const char* s=self->sub_00444310(DAT_0075CFE0,0);
 if(s && *s)scale=sub_004C0880(s);
 self->sub_004453D0(DAT_0075CFE0,0,0);
 /* @endregion */
 /* @region R0105 */
 self->result=new Class_004BD820(n,pts,scale,0);
 /* @endregion */
}

// ============================================================================
// [VERIFIED] SpawnTriggerObject::vfunc_01 (0x00604B20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SpawnTriggerObject::vfunc_01 (0x00604B20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00604940(void);
extern "C" void __cdecl sub_0043CE70(int);

class SpawnTriggerObject
{
public:
    virtual void vfunc_00();
    virtual SpawnTriggerObject* vfunc_01(int a1);
};

SpawnTriggerObject* SpawnTriggerObject::vfunc_01(int a1)
{
    sub_00604940();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

