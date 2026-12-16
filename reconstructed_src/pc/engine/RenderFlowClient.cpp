// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/RenderFlowClient.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::RenderFlowClient::vfunc_00 (0x00464C80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::RenderFlowClient::vfunc_00 (0x00464C80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00461A90(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace renderer {

class RenderFlowClient
{
public:
    virtual RenderFlowClient* vfunc_00(int a1);
};

RenderFlowClient* RenderFlowClient::vfunc_00(int a1)
{
    sub_00461A90();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::RenderFlowClient::vfunc_02 (0x00465590, 678 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, advances the clock, runs component and queued updates, and optionally captures device pixels and restores three flags.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00465590.cpp --va 0x00465590 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_00465590@Owner
// bin: pc
// what: When enabled, advances the clock, runs component and queued updates, and optionally captures device pixels and restores three flags.
// va: 0x00465590
// tool: floor-recovery
// how: read

extern "C" {
extern volatile unsigned char DAT_007BFCA0;
extern unsigned char DAT_008111C0, DAT_008111C1, DAT_008111C2, DAT_008111C3;
extern unsigned DAT_007BFCA4, DAT_008111E8;
extern int DAT_008111C8, DAT_008111C4;
extern char DAT_007378BC[], DAT_008110C0[];
void* OperatorNew_Lib(unsigned) throw(...);
void sub_00458710();
void sub_00464AC0();
void sub_0060C410();
void sub_00458740(int);
}
void sub_005E1BB0(int);
void sub_005E1BB0();
struct Class_0043C730 {
 int value;
 Class_0043C730(int x){sub_0043C710(x);}
 ~Class_0043C730(){sub_0043C730();}
 void sub_0043C710(int);
 void sub_0043C730();
};
struct Arg {int a,b,c,d,e,f,g,h,i,j; void sub_00437770(int,float);};
struct Flag {char p[16]; bool active; void set(bool x){active=x;}};
struct Manager {void* v; Flag** flags; Flag* get(int i){return flags[i];} void sub_00467810(Arg*); void sub_004689A0(Arg*);};
struct R {void sub_004B23B0();};
extern "C" R* sub_0042A180();
struct V {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(int);
};
extern "C" V* sub_0067BA30();
struct Device {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
 virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
 virtual int width(); virtual int height();
 virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
 virtual void read(void*,int);
};

struct Class_006E9810 {
 void* vt; char pad[20];
 void sub_0068B580();
 Class_006E9810(){sub_0068B580();vt=DAT_007378BC;}
 void sub_0068A1E0(void*,char*);
 void* operator new(unsigned n){return OperatorNew_Lib(n);}
 void operator delete(void*);
};
namespace _nm_opdel_2 { struct Class_006E9810 { static void* operator new(unsigned n){return OperatorNew_Lib(n);} static void operator delete(void*); }; }
struct Class_0068BF40 : public _nm_opdel_2::Class_006E9810 {
 virtual void v0();virtual void release();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void init(int,int);
 char pad[28];void* data;char end[4];
 Class_0068BF40();
 
 
};
struct Release {virtual void v0();virtual void release();};
struct Big {virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void f11();virtual void f12();virtual void f13();virtual void f14();virtual void f15();virtual void f16();virtual void f17();virtual void f18();virtual void f19();virtual void f20();virtual void f21();virtual void f22();virtual void f23();virtual void f24();virtual void f25();virtual void f26();virtual void f27();virtual void f28();virtual void f29();virtual void f30();virtual void f31();virtual void f32();virtual void f33();virtual void f34();virtual void f35();virtual void f36();virtual void f37();virtual void f38();virtual void f39();virtual void f40();virtual void f41();virtual void f42();virtual void f43();virtual void f44();virtual void f45();virtual void f46();virtual void f47();virtual void f48();virtual void f49();virtual void f50();virtual void f51();virtual void f52();virtual void f53();virtual void f54();virtual void f55();virtual void f56();virtual void f57();virtual void f58();virtual void f59();virtual void f60();virtual void f61();virtual void f62();virtual void f63();virtual void f64();virtual void f65();virtual void f66();virtual void f67();virtual void f68();virtual void f69();virtual void f70();virtual void f71();virtual void f72();virtual void f73();virtual void f74();virtual void f75();virtual void f76();virtual void f77();virtual void f78();virtual void f79();virtual void f80();virtual void f81();virtual void f82();virtual void f83();virtual void f84();virtual void f85();virtual void f86();virtual void f87();virtual void f88();virtual void f89();virtual void f90();virtual void f91();virtual void f92();virtual void f93();virtual void f94();virtual void f95();virtual void f96();virtual void f97();virtual void f98();virtual void f99();virtual void f100();virtual void f101();virtual void f102();};
extern "C" Manager* DAT_008111D0;
extern "C" Device* DAT_00831680;
extern "C" Big* DAT_00831684;
struct Owner {void sub_00465590(Arg*,int,int);};
void Owner::sub_00465590(Arg* arg, int mode, int unused) {
 if(!DAT_007BFCA0)return;
 sub_005E1BB0(0);
 Class_0043C730 guard(DAT_008111C8);
 if(mode!=128)sub_0067BA30()->v8(arg->c);
 DAT_008111E8 += arg->b*DAT_007BFCA4;
 if(DAT_008111E8>86400000)DAT_008111E8=0;
 if(DAT_008111C3){
 if(!DAT_008111C0)DAT_008111D0->get(1)->set(false);
 if(!DAT_008111C2)DAT_008111D0->get(2)->set(false);
 if(!DAT_008111C1)DAT_008111D0->get(3)->set(false);
 }
 if(mode!=128)DAT_008111D0->sub_00467810(arg);
 else {Arg temp;temp.sub_00437770(0,1.0f);DAT_008111D0->sub_00467810(&temp);}
 sub_005E1BB0(1);
 sub_00458710();sub_005E1BB0();sub_00464AC0();
 sub_0042A180()->sub_004B23B0();sub_0060C410();
 DAT_008111D0->sub_004689A0(arg);sub_00458740(0);
 if(DAT_008111C3){
 DAT_00831684->f102();
 Class_0043C730 inner(DAT_008111C4);
 Class_006E9810* small=new Class_006E9810;
 Class_0068BF40* image=new Class_0068BF40;
 image->init(DAT_00831680->height(),DAT_00831680->width());
 void* data=image->data;
 DAT_00831680->read(data,DAT_00831680->height()*DAT_00831680->width()*4);
 small->sub_0068A1E0(image,DAT_008110C0);
 image->release();((Release*)small)->release();
 DAT_008111C3=false;
 DAT_008111D0->get(1)->set(true);
 DAT_008111D0->get(2)->set(true);
 DAT_008111D0->get(3)->set(true);
 }
 sub_005E1BB0();
}

