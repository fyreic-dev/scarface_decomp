// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CVManager.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CVManager::vfunc_03 (0x004E8710, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears the value at +0x398 unless the top bit of its second argument (one byte) is set; returns 1.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004E8710.cpp --va 0x004E8710 --bin pc --match 'vfunc_03@CVManager@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004E8710
// what: Clears the value at +0x398 unless the top bit of its second argument (one byte) is set; returns 1.
// how: twin
// unit: same source as xb 0x00223F80 (xb_00223F80): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class CVManager
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03(int a1, char a2);
    char m_pad04[0x394];
    int m_Field398;              // +0x398
};

int CVManager::vfunc_03(int a1, char a2)
{
    if (!(a2 & 0x80)) {
        m_Field398 = 0;
    }
    return 1;
}

// ============================================================================
// [VERIFIED] CVManager::vfunc_01 (0x004EA290, 202 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Starts a lookup and waits for the required state before completing and resetting.
// ============================================================================
// bin: pc
// va: 0x004EA290
// what: Starts a lookup and waits for the required state before completing and resetting.
// how: read
// tool: gpt-6-luna
extern "C" {
 extern char DAT_0073cd40[];
 extern char DAT_0073cd2c[];
 extern char DAT_007b8c70[];
 extern char DAT_007c7ab0[];
 struct Glob { char pad[0x4c]; unsigned char b4c; };
 extern Glob* DAT_0080ac04;
 void* __cdecl sub_00444540(char* s,int z);
 void* __cdecl sub_007027CC(void* a,int b,char* c,char* d,int e);
 void* __stdcall sub_004E8A90(int z);
}
struct B { char pad[0x20]; int f20; void sub_004B6920(void* x); };
struct A { B* first; };
struct Self {
 char pad0[0x18]; A* f18; char pad1[0x2c-0x1c]; void* f2c;
 char pad2[0x398-0x30]; int f398;
 void sub_004EA090(char* s,int one); void sub_004E8B10();
 int sub_004EA290(int unused,unsigned char flags);
};
int Self::sub_004EA290(int unused,unsigned char flags) {
 if(flags&0x80) return 1;
 if(!(DAT_0080ac04->b4c&8)) return 1;
 if(f398==0) {
  void* r=sub_00444540(DAT_0073cd40,0);
  f2c=sub_007027CC(r,0,DAT_007b8c70,DAT_007c7ab0,0);
  if(f18==0) sub_004EA090(DAT_0073cd2c,1);
  if((f18->first->f20&0x7ffff)==1) {
   void* x=sub_004E8A90(0);
   f18->first->sub_004B6920(x);
  }
  f398=f398+1;
 }
 if(f398==1) {
  if((f18->first->f20&0x7ffff)==0x40) {
   sub_004E8B10(); f398=0; return 1;
  }
 }
 return 2;
}

// ============================================================================
// [VERIFIED] CVManager::vfunc_00 (0x004ED370, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CVManager::vfunc_00 (0x004ED370, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004ECB20(void);
extern "C" void __cdecl sub_0043CE70(int);

class CVManager
{
public:
    virtual CVManager* vfunc_00(int a1);
};

CVManager* CVManager::vfunc_00(int a1)
{
    sub_004ECB20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CVManager::vfunc_01 (0x004EDD30, 181 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates and registers a typed object on the initialization event, or unregisters and destroys it on the shutdown event.
// ============================================================================
// bin: pc
// va: 0x004EDD30
// what: Creates and registers a typed object on the initialization event, or unregisters and destroys it on the shutdown event.
// tool: gpt-6.1-sol
// how: read

struct Candidate { char p[12]; int handle; };
struct Provider {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual Candidate* v4(const char**,int);
};
struct Obj {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
 char p[0x1c]; unsigned short type;
 void sub_00444DE0();
};
struct Desc { int id; char p[24]; unsigned short type; };
struct Context { Desc* desc; Obj* obj; };
extern "C" Provider* sub_0047E700(unsigned short);
extern "C" int sub_006DC230(int,int);
extern "C" Obj* sub_00443A00(int);
extern "C" void sub_005EA9B0(unsigned short);
extern "C" void sub_005E9880(unsigned short);
extern "C" char DAT_0073CD28;
extern "C" void __stdcall sub_004EDD30(int event,Context* ctx) {
 if(event==3) {
 unsigned id=ctx->desc->id;
 Candidate* result=0;
 Provider* p=sub_0047E700(ctx->desc->type);
 if(p) {int h=sub_006DC230(id,0); const char* tag=&DAT_0073CD28;result=p->v4(&tag,h);}
 ctx->obj=sub_00443A00(result->handle);
 ctx->obj->type=ctx->desc->type;
 ctx->obj->v10();
 sub_005EA9B0(ctx->desc->type);
 } else if(event==9) {
 ctx->obj->v11();
 sub_005E9880(ctx->desc->type);
 ctx->obj->sub_00444DE0();
 ctx->obj=0;
 }
}

