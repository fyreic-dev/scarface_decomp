// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GroundObject.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GroundObject::vfunc_00 (0x00642EE0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GroundObject::vfunc_00 (0x00642EE0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082FF24[];

class GroundObject
{
public:
    virtual void* vfunc_00();
};

void* GroundObject::vfunc_00()
{
    return DAT_0082FF24;
}

// ============================================================================
// [VERIFIED] GroundObject::vfunc_39 (0x00642EF0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// GroundObject::vfunc_39 (0x00642EF0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004434E0(void);

class GroundObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39();
};

void GroundObject::vfunc_39()
{
    sub_004434E0();
}

// ============================================================================
// [VERIFIED] GroundObject::vfunc_17 (0x00643040, 65 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GroundObject::vfunc_17 (0x00189420), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00643040
// what: Ground object: when its on/off state changes, records the new state and runs the matching switch-on or switch-off step.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct il2c_gm0 { int m(); };
typedef int (il2c_gm0::*il2c_gp0)();

struct C_00442d80 { void sub_00442D80(unsigned int); };
struct C_00673c00 { void sub_00673C00(); };
struct C_00642F00 { int sub_00642F00(); };
struct C_00642f60 { int sub_00642F60(); };

extern "C" void __fastcall sub_00643040(char* self, int edx_unused, int a4)
{
    int t1003;
    int t1004;
    int t1005;
    int t1008;
    int t1009;
    int t1013;
    int t1017;
    t1003 = (int)((int)(self));
    t1004 = (int)(*(int*)((char*)(t1003)));
    t1005 = (int)(((il2c_gm0*)((int)(self)))->*(*(il2c_gp0*)&(*(int*)((char*)(t1004) + 184))))();
    t1008 = (int)((int)(a4));
    if ((unsigned char)(t1005) != (unsigned char)(t1008)) {
        t1009 = (int)(t1003);
        ((C_00442d80*)(t1009))->sub_00442D80((unsigned int)(t1008));
        t1013 = (int)(*(int*)((char*)(t1003) + 176));
        ((C_00673c00*)(t1013))->sub_00673C00();
        t1017 = (int)(t1003);
        if ((unsigned char)(t1008) != (unsigned char)0) {
            ((C_00642F00*)(t1017))->sub_00642F00();
            return;
        }
        t1005 = (int)((C_00642f60*)(t1017))->sub_00642F60();
    }
    return;
}

// ============================================================================
// [VERIFIED] GroundObject::vfunc_01 (0x00643090, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GroundObject::vfunc_01 (0x00643090, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00642FC0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GroundObject
{
public:
    virtual void vfunc_00();
    virtual GroundObject* vfunc_01(int a1);
};

GroundObject* GroundObject::vfunc_01(int a1)
{
    sub_00642FC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GroundObject::vfunc_04 (0x006430B0, 389 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Derives flags from the loader name, creates a missing resource, runs optional setup checks, and updates linked state and position.
// ============================================================================
// bin: pc
// va: 0x006430B0
// what: Derives flags from the loader name, creates a missing resource, runs optional setup checks, and updates linked state and position.
// tool: gpt-6.1-sol
// how: read

struct Bits{unsigned char a:1,b:1,c:1,d:1,rest:4;};
struct Loader{const char*sub_00673C00();int sub_005DCB20();};
extern "C" int sub_004C04F0(const char*,const char*);
extern "C" void sub_00462340(void**);
extern "C" void*sub_004664A0(const char*,int,int);
extern "C" int sub_00424E50(const char*,int);
extern "C" int sub_00451910(const char*,int);
extern "C" char DAT_0073BDE0[],DAT_0073BDD8[],DAT_0076600C[];
extern "C" unsigned char DAT_0082FF20;
struct Self{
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
virtual void v29(void*);
 char p4[0xa5-4];unsigned char fa5;char pa6[2];void*fa8;int fac;Loader*loader;Bits flags;
 void sub_004430D0(int);
 void sub_00642F00();
 void sub_006430B0(int);
};
void Self::sub_006430B0(int arg){
 sub_004430D0(arg);
 const char*name=loader->sub_00673C00();
 if(sub_004C04F0(name,DAT_0073BDE0)){
  flags.a=1;flags.b=1;flags.c=0;flags.d=DAT_0082FF20;
 }else if(sub_004C04F0(name,DAT_0073BDD8)){
  flags.a=1;flags.b=1;flags.c=1;flags.d=DAT_0082FF20;
 }else if(sub_004C04F0(name,DAT_0076600C)){
  flags.a=1;flags.b=1;flags.c=1;flags.d=0;
 }else{
  flags.a=0;flags.b=0;flags.c=0;flags.d=0;
 }
 if(fa8){
  if(fa5&1){sub_00462340(&fa8);fa8=0;}
 }
 if(!fa8){
  void*p=sub_004664A0(name,loader->sub_005DCB20(),0);
  fa5|=2;fa8=p;
 }
 if(flags.a && flags.c){
  if(!sub_00424E50(name,loader->sub_005DCB20()))flags.a=0;
 }
 if(flags.b && flags.c){
  if(!sub_00451910(name,loader->sub_005DCB20()))flags.b=0;
 }
 flags.d=0;
 sub_00642F00();
 v29((char*)this+0x64);
}

