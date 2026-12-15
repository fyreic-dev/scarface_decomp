// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PauseManager.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseManager::vfunc_02 (0x004F06E0, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseManager::vfunc_02 (0x0022C1E0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseManager::vfunc_02 (0x004F06E0, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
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
    virtual void vfunc_32(int);
};

extern "C" int __cdecl sub_005E14B0(void);

class PauseManager
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1, int a2, int a3);
};

void PauseManager::vfunc_02(int a1, int a2, int a3)
{
    if (sub_005E14B0()) {
        ((Object*)sub_005E14B0())->vfunc_32(a1);
    }
}

// ============================================================================
// [VERIFIED] PauseManager::vfunc_00 (0x004F0800, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PauseManager::vfunc_00 (0x004F0800, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F06C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class PauseManager
{
public:
    virtual PauseManager* vfunc_00(int a1);
};

PauseManager* PauseManager::vfunc_00(int a1)
{
    sub_004F06C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PauseManager::vfunc_01 (0x004F0840, 732 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a setup sequence that waits for readiness, creates two heaps, evaluates commands, and re-enables the selected object.
// ============================================================================
// bin: pc
// va: 0x004F0840
// what: Advances a setup sequence that waits for readiness, creates two heaps, evaluates commands, and re-enables the selected object.
// tool: gpt-6.1-sol
// how: read

struct Params {float v[7];void sub_00462000();};
struct Obj {
 virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual void vf33();
virtual void vf34();
 virtual void action(int,int,int);virtual void enable(int,int);
 char pad[0x54];unsigned flags;
 void sub_00431160();void sub_004F1C40(int);bool sub_004F1C80(int);unsigned sub_004F1C10();bool sub_005A55B0(); Obj*sub_004BF5D0(int);
};
namespace MemoryManager {int CreateGameHeap(const char*,unsigned,int,int);}
namespace Con {void evaluate(const char*,int,int,int,int);}
extern "C" {
 extern Obj*DAT_00822C18;extern Obj*DAT_00827508;extern Obj DAT_00822BE8;extern int DAT_00822BEC;extern bool DAT_00822BE4;
 extern char DAT_0073D524[],DAT_007393E4[],DAT_0073940C[],DAT_0073D514[],DAT_0073D504[],DAT_0073D4F4[],DAT_0073D4E8[],DAT_0073D4DC[];
 void sub_0049A910(int);void sub_005CC7E0(float,float,float,Params,int);Obj*__stdcall sub_00430570(int,int,int);
 bool sub_0043C9E0();void sub_00464E00(int,int);int sub_004F1C00();void sub_005E1BB0(int);void sub_0047F310(float);
 const char*sub_0043CCA0(int);void sub_00491BF0(int,const char*,...);
 char sub_004B4420();bool sub_0047F9C0(char);bool sub_00439AE0(const char*,const char*,const char*);
}
struct State {int v,heap1,heap2,state;int sub_004F0840(int,int);};
int State::sub_004F0840(int,int){
 if(state==0){
 sub_0049A910(3);
 Params p;p.sub_00462000();p.v[1]=-10;p.v[0]=-60;
 sub_005CC7E0(.5f,-1,1.5f,p,0);
 sub_00430570(207,1,0)->sub_00431160();
 DAT_00822C18->sub_004F1C40(4);++state;
 }
 if(state==1&&DAT_00822C18->sub_004F1C80(4)&&DAT_00827508->sub_005A55B0()&&!(DAT_00827508->flags&1))++state;
 if(state==2&&!sub_0043C9E0()){
 sub_00464E00(2,1);sub_00464E00(1,1);
 unsigned size=DAT_00822C18->sub_004F1C10();
 sub_005E1BB0(sub_004F1C00());size>>=1;
 heap1=MemoryManager::CreateGameHeap(DAT_0073D524,size,sub_004F1C00(),16);
 heap2=MemoryManager::CreateGameHeap(DAT_007393E4,size,sub_004F1C00(),16);
 sub_0047F310(33);
 Con::evaluate(DAT_0073940C,0,0,0,-1);++state;return 2;
 }
 if(state==3&&heap1!=-1&&heap2!=-1){
 sub_00491BF0(3,DAT_0073D514,sub_0043CCA0(heap1),sub_0043CCA0(heap2));++state;
 }
 if(state==4&&sub_0047F9C0((char)(sub_004B4420()-1))){
 sub_00491BF0(3,DAT_0073D504,sub_0043CCA0(heap1),sub_0043CCA0(heap2));++state;
 }
 if(state==5&&sub_0047F9C0((char)(sub_004B4420()-1))){
 if(!sub_00439AE0(DAT_0073D4E8,DAT_0073D4F4,DAT_0073D524))return 2;
 sub_00491BF0(3,DAT_0073D4DC,sub_0043CCA0(heap1),sub_0043CCA0(heap2));
 sub_00464E00(1,0);++state;
 }
 if(state==6&&sub_0047F9C0((char)(sub_004B4420()-1))&&DAT_00822BE8.sub_004BF5D0(DAT_00822BEC)){
 DAT_00822BE8.sub_004BF5D0(DAT_00822BEC)->action(1,0,0);
 DAT_00822BE8.sub_004BF5D0(DAT_00822BEC)->enable(1,1);
 state=0;DAT_00822BE4=false;return 1;
 }
 return 2;
}

// ============================================================================
// [VERIFIED] PauseManager::vfunc_03 (0x004F0B20, 398 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a cleanup sequence that disables the selected object, releases two heaps, waits for completion, and restores shared state.
// ============================================================================
// bin: pc
// va: 0x004F0B20
// what: Advances a cleanup sequence that disables the selected object, releases two heaps, waits for completion, and restores shared state.
// tool: claude-opus
// how: read

struct Obj { int f0; int f4; int f8; int fc; int f10; };

struct VObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void f35(int a, int b, int c);
    virtual void f36(int a, int b);
};

struct MgrT { int sub_004BF5D0(int a); };

struct Con { static int evaluate(const char*, int, int, int, int); };

extern "C" int DAT_00822bec;
extern "C" char DAT_00822be8;
extern "C" char DAT_00822be5;
extern "C" char* DAT_00827508;
extern "C" char* DAT_0080ac04;
extern "C" char DAT_0073d544;
extern "C" char DAT_0073d524;
extern "C" char DAT_0073d534;
extern "C" char DAT_007393e4;
extern "C" char DAT_007396a8;

extern "C" void sub_00464E00(int, int);
extern "C" int __stdcall sub_00430570(int, int, int);
extern "C" void __fastcall sub_00431160(void* self);
extern "C" int sub_0043CC30(void*);
extern "C" void sub_0043CEC0(int);
extern "C" int sub_004F1C00();
extern "C" void sub_005E1BB0(int);
extern "C" void sub_0047EE10(int);
extern "C" void sub_0047F310(float);
extern "C" void sub_0049A940(int);

extern "C" int __fastcall sub_004F0B20(Obj* self, int dummy, Obj* info, int a2)
{
    int m1 = -1;
    if (self->fc == 0) {
        sub_00464E00(1, 1);
        if (((MgrT*)&DAT_00822be8)->sub_004BF5D0(DAT_00822bec) != 0) {
            VObj* o = (VObj*)((MgrT*)&DAT_00822be8)->sub_004BF5D0(DAT_00822bec);
            o->f36(0, 1);
            o = (VObj*)((MgrT*)&DAT_00822be8)->sub_004BF5D0(DAT_00822bec);
            o->f35(0, 0, 0);
        }
        Con::evaluate((const char*)&DAT_0073d544, 0, 0, 0, m1);
        sub_0043CEC0(sub_0043CC30(&DAT_0073d524));
        sub_0043CEC0(sub_0043CC30(&DAT_007393e4));
        sub_005E1BB0(sub_004F1C00());
        self->f4 = m1;
        self->f8 = m1;
        sub_0047EE10(0xff);
        self->fc++;
    }
    if (self->fc == 1 && self->f4 == m1 && self->f8 == m1) {
        if (*(int*)(DAT_0080ac04 + 0x48) != 0x40) sub_0047F310(5.0f);
        self->fc++;
        self->f10 = 0;
    }
    if (self->fc == 2) {
        unsigned v = (unsigned)self->f10;
        unsigned lim = (unsigned)info->f4;
        if (v <= lim) {
            if (DAT_00827508[0x59] & 0x40) sub_00464E00(2, 0);
            sub_00431160((void*)sub_00430570(0xcf, 0, 0));
            Con::evaluate((const char*)&DAT_0073d534, 0, 0, 0, m1);
            self->fc = 0;
            Con::evaluate((const char*)&DAT_007396a8, 0, 0, 0, m1);
            DAT_00822be5 = 0;
            sub_0049A940(3);
            return 1;
        }
        self->f10 = (int)(v - lim);
    }
    return 2;
}

