// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_FleeFromExplodingCar.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_FleeFromExplodingCar::vfunc_37 (0x0050F7B0, 62 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies a block of values from a linked sub-object and runs a setup routine.
// ============================================================================
// bin: pc
// va: 0x0050F7B0
// what: Copies a block of values from a linked sub-object and runs a setup routine.
// tool: claude-haiku
struct V {
    int a0;
    int a4;
    int a8;
};

struct Sub54 {
    V* sub_0041D3B0(void);
};

struct Self {
    char pad00[0x54];
    char pad54[0x64 + 4];
    volatile int m_bc;
    volatile int m_c0;
    volatile int m_c4;
    volatile int m_c8;
    volatile int m_cc;
    void sub_0050EFB0(int a);
    void sub_0050F7B0(void);
};

void Self::sub_0050F7B0(void) {
    V* v = ((Sub54*)((char*)this + 0x54))->sub_0041D3B0();
    m_bc = 0;
    m_c0 = v->a0;
    m_c4 = v->a4;
    m_c8 = v->a8;
    m_cc = 0;
    sub_0050EFB0(1);
}

// ============================================================================
// [VERIFIED] AITask_FleeFromExplodingCar::vfunc_41 (0x0050F7F0, 227 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes a target point and conditionally sends a request with distance limits.
// ============================================================================
// bin: pc
// va: 0x0050F7F0
// what: Refreshes a target point and conditionally sends a request with distance limits.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_0050F7F0.cpp --va 0x0050F7F0 --bin pc --match sub_0050F7F0@S
extern "C" void _ReadWriteBarrier();
struct Vec {float x,y,z; Vec(float a,float b,float c):x(a),y(b),z(c){} Vec operator-(const Vec& b)const{return Vec(x-b.x,y-b.y,z-b.z);} float norm2()const{float s=y*y;_ReadWriteBarrier();s+=x*x;_ReadWriteBarrier();s+=z*z;return s;}};
struct Pos {int id;Vec v;void sub_004015D0();};
struct Pair {int x,y;};
struct Request {Pair pair;char pad[13];char enabled;char rest[22];void sub_004FA510();};
struct Limits {float a,b,c;char flag;};
struct Actor {char pad[0x64];Vec pos;void sub_004FB120(Pos*,Request*,Limits*);};
extern "C" float DAT_0073CD80;
extern "C" Actor* __cdecl sub_00443A00(int);
extern "C" Pair* __cdecl sub_005709A0(Pair*,int,float);
struct S {
 char pad[0x20];int id,other;char pad2[0xbc-0x28];Pos ref;int active;char pad3[9];char flag;
 void sub_0050F7F0();
};
void S::sub_0050F7F0() {
 if(!flag)return;
 Pos* p=&ref;
 if(active || p->id)p->sub_004015D0();
 if((sub_00443A00(id)->pos-p->v).norm2()<DAT_0073CD80) {
  Request req;req.sub_004FA510();
  Pair tmp;req.pair=*sub_005709A0(&tmp,2,1.0f);
  req.enabled=1;
  Limits limits;
  limits.a=15;limits.b=15;limits.c=100;limits.flag=0;
  sub_00443A00(other)->sub_004FB120(p,&req,&limits);
 }
}

// ============================================================================
// [VERIFIED] AITask_FleeFromExplodingCar::vfunc_39 (0x0050F8E0, 41 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_FleeFromExplodingCar::vfunc_36 (Proto 0x000F07A0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeFromExplodingCar::vfunc_39 (Proto 0x0050F8E0, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldB8
{
    void sub_004BF5B0(int);
};

class AITask_FleeFromExplodingCar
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
    void sub_0050EFB0(int);
    char m_pad04[0xB4];
    FieldB8 m_FieldB8; // +0xB8
    char m_padB9[0x1F];
    bool m_FieldD8; // +0xD8
    bool m_FieldD9; // +0xD9
};

void AITask_FleeFromExplodingCar::vfunc_39()
{
    m_FieldD9 = false;
    m_FieldD8 = false;
    m_FieldB8.sub_004BF5B0(0);
    sub_0050EFB0(0);
}

// ============================================================================
// [VERIFIED] AITask_FleeFromExplodingCar::vfunc_00 (0x00510000, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeFromExplodingCar::vfunc_00 (0x00510000, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824558[];

class AITask_FleeFromExplodingCar
{
public:
    virtual void* vfunc_00();
};

void* AITask_FleeFromExplodingCar::vfunc_00()
{
    return DAT_00824558;
}

// ============================================================================
// [VERIFIED] AITask_FleeFromExplodingCar::vfunc_01 (0x00510010, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeFromExplodingCar::vfunc_01 (0x00510010, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00510030(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_FleeFromExplodingCar
{
public:
    virtual void vfunc_00();
    virtual AITask_FleeFromExplodingCar* vfunc_01(int a1);
};

AITask_FleeFromExplodingCar* AITask_FleeFromExplodingCar::vfunc_01(int a1)
{
    sub_00510030();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

