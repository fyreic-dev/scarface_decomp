// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SoundMixLoader.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SoundMixLoader::vfunc_03 (0x00481470, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// SoundMixLoader::vfunc_03 (0x00481470, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00480BD0(void);
extern "C" void __cdecl sub_006E9810(int);

class SoundMixLoader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SoundMixLoader* vfunc_03(int a1);
};

SoundMixLoader* SoundMixLoader::vfunc_03(int a1)
{
    sub_00480BD0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] SoundMixLoader::vfunc_04 (0x00481490, 370 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Outputs a cached instance and its ID, or loads a new instance and, on success, stores and outputs a wrapper with the loaded instance's ID.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00481490.cpp --va 0x00481490 --bin pc --match sub_00481490@Self
// bin: pc
// what: Outputs a cached instance and its ID, or loads a new instance and, on success, stores and outputs a wrapper with the loaded instance's ID.
// va: 0x00481490
// tool: floor-recovery
// how: read

extern "C" int sub_006EDCA0();
extern "C" void sub_0047C680();
extern "C" void sub_00480A00(void*,void*);
extern "C" void* sub_0049A7F0();
void* sub_006EDF90(unsigned);

void operator delete(void*);
struct Key{int w,x,y,z;Key(int W,int X,int Y,int Z):w(W),x(X),y(Y),z(Z){} };
struct Pair{int a,b;};
struct Class_006EDB60{char data[0x24];void sub_006EDEA0(int);void sub_006EDB60();Class_006EDB60(int a){sub_006EDEA0(a);}~Class_006EDB60(){sub_006EDB60();}};
struct Handle{int a,b;void sub_006EDCB0(Class_006EDB60*,bool);};
struct Context{Handle* handle;Key* key;void (*fn)();};
struct Inst {
virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4(Pair*);virtual void v5();virtual bool v6(Context*);
char pad[0x14];int f18;
};
struct Factory{virtual void v0();virtual Inst* v1(Pair*);};
extern "C" Factory* DAT_00811DA8;
extern "C" Inst* sub_00481190(Pair*);
struct Class_006EDFA0 : Inst { static __forceinline void* operator new(unsigned n) { return sub_006EDF90(n); } static void operator delete(void*); };
struct Class_006EE6F0 : public Class_006EDFA0 {char rest[0x30];Class_006EE6F0(void*,Inst*);};
struct Self{char pad[8];Inst* f8;void sub_00481490(Inst**,int*,int,int,int);};
void Self::sub_00481490(Inst**out1,int*out2,int a3,int a4,int a5){
Key k(sub_006EDCA0(),sub_006EDCA0(),sub_006EDCA0(),sub_006EDCA0());
Class_006EDB60 h(a3);
Handle handle;handle.sub_006EDCB0(&h,0);
Context ctx={&handle,&k,sub_0047C680};
Pair pair={0,0};
sub_00480A00(&ctx,&pair);
Inst* p=sub_00481190(&pair);
if(p){p->v0();*out1=p;*out2=p->f18;}
else{
Inst* p2=DAT_00811DA8->v1(&pair);p2->v0();p2->v4(&pair);
if(p2->v6(&ctx)){
*out2=p2->f18;
f8=new Class_006EE6F0(sub_0049A7F0(),p2);
f8->v0();*out1=f8;
}
p2->v1();
}
}

