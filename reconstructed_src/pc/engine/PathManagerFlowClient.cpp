// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PathManagerFlowClient.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PathManager::PathManagerFlowClient::vfunc_00 (0x00452170, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// PathManager::PathManagerFlowClient::vfunc_00 (0x00452170, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00451EF0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace PathManager {

class PathManagerFlowClient
{
public:
    virtual PathManagerFlowClient* vfunc_00(int a1);
};

PathManagerFlowClient* PathManagerFlowClient::vfunc_00(int a1)
{
    sub_00451EF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] PathManager::PathManagerFlowClient::vfunc_02 (0x00453E10, 305 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates the first queued object, accumulates elapsed time, and removes its record and references when processing ends or times out.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00453E10.cpp --va 0x00453E10 --bin pc --match sub_00453E10
// bin: pc
// what: Updates the first queued object, accumulates elapsed time, and removes its record and references when processing ends or times out.
// va: 0x00453E10
// tool: floor-recovery
// how: read

void __cdecl sub_005E1BB0(int);void __cdecl sub_005E1BB0();
struct Class_0043C820{int v;void sub_0043C800(int);void sub_0043C820();Class_0043C820(int n){sub_0043C800(n);}~Class_0043C820(){sub_0043C820();}};
struct Vec{int x,y,z;};
struct Obj{virtual void f0();virtual void f1();virtual void f2();virtual void f3(Vec*,void*,short);bool sub_0044CBF0();bool query(int& amount){amount=250;return sub_0044CBF0();}void sub_0044D3F0(int);};
struct Rec{int id;Obj*obj;int value;Vec vec;short size,pad;int kind;int pad20;unsigned time;};
struct List{Rec* data;int heap;short count,cap,grow,other;void sub_0044F100(short);};
struct Mgr{virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5(int);};
struct State{void sub_004567E0();};
extern "C" State* __cdecl sub_00454250();
extern "C" List DAT_007bf5fc;
extern "C" void* DAT_0080fc44[];
extern "C" Mgr* DAT_0080fc58;
extern "C" int __cdecl sub_00453BB0(int,Vec*,short,Obj*,int,int,int*,bool);
extern "C" void __cdecl sub_0044F8E0(Obj*);
void __stdcall sub_00453E10(int a,int b,int c){
 sub_005E1BB0(9);
 if(sub_00454250())sub_00454250()->sub_004567E0();
 Class_0043C820 guard(11);
 if(DAT_007bf5fc.count>0){
 Rec* rec=DAT_007bf5fc.data;
 int amount;
 if(!rec->obj->query(amount))rec->obj->f3(&rec->vec,DAT_0080fc44[rec->kind],rec->size);
 int result=sub_00453BB0(rec->kind,&rec->vec,rec->size,rec->obj,rec->value,rec->id,&amount,rec->time!=0);
 rec->time+=amount;
 if(result==2){
 if(rec->time<2000)goto done;
 int id=rec->id;DAT_0080fc58->f5(id);
 }else if(result!=0)goto remove;
 rec->obj->sub_0044D3F0(0);
 remove:
 Obj* obj=rec->obj;
 DAT_007bf5fc.sub_0044F100(0);
 sub_0044F8E0(obj);
 }
 done:sub_005E1BB0();
}

