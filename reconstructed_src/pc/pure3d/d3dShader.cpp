// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dShader.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 10 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_24 (0x004918C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::TargaHandler::vfunc_07 (0x0004A760), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dShader::vfunc_24 (0x004918C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0072FC64[];

namespace pure3d {

class d3dShader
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
    virtual void* vfunc_24();
};

void* d3dShader::vfunc_24()
{
    return DAT_0072FC64;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_03 (0x006525A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dShader::vfunc_03 (0x006525A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006527F0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dShader
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual d3dShader* vfunc_03(int a1);
};

d3dShader* d3dShader::vfunc_03(int a1)
{
    sub_006527F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_05 (0x00652820, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up a callback by key and stamps the object with the new generation on success.
// ============================================================================
// bin: pc
// va: 0x00652820
// what: Looks up a callback by key and stamps the object with the new generation on success.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match sub_00652820
struct Rec;
#define P(n) virtual void d##n();
struct Obj {P(0)P(1)P(2)P(3)P(4)P(5)P(6)P(7)P(8)P(9)P(10)P(11)P(12)P(13)P(14)P(15) virtual Rec*v16();int pad[2];unsigned stamp;bool sub_00652820(int,int);};
struct Rec{int key,pad;void(Obj::*fn)(int);int offset;int pad2[2];};
extern "C" unsigned DAT_00830A58;
bool Obj::sub_00652820(int key,int arg){
 Rec*r=v16();
 if(!r)return false;
 for(;r->key;++r){
  if(r->key==key)goto found;
 }
 return false;
found:
 (((Obj*)((char*)this+r->offset))->*r->fn)(arg);
 unsigned n=++DAT_00830A58;
 if(n==~0u){n=0;DAT_00830A58=0;}
 stamp=n;
 ++DAT_00830A58;
 return true;
}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_06 (0x00652880, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Dispatches a keyed handler and records a shared change counter.
// ============================================================================
// bin: pc
// va: 0x00652880
// what: Dispatches a keyed handler and records a shared change counter.
// how: read
// tool: gpt-6-luna
class Sub_00652880 { public: void fn(int); };
typedef void (Sub_00652880::*FnT_00652880)(int);
struct Ent_00652880 { int key; int m4; FnT_00652880 fn; int off; char pad[8]; };
extern "C" int DAT_00830a58;
class Obj_00652880 {
public:
 bool sub_00652880(int,int);
 virtual void v0(){} virtual void v1(){} virtual void v2(){} virtual void v3(){} virtual void v4(){} virtual void v5(){} virtual void v6(){} virtual void v7(){}
 virtual void v8(){} virtual void v9(){} virtual void v10(){} virtual void v11(){} virtual void v12(){} virtual void v13(){} virtual void v14(){} virtual void v15(){}
 virtual void v16(){} virtual Ent_00652880* v17();
 int m4,m8,mc;
};
bool Obj_00652880::sub_00652880(int key,int arg2) {
 Ent_00652880* e=v17();
 if(!e || !e->key) return false;
 Ent_00652880* found=0;
 do { if(e->key==key) { found=e; break; } ++e; } while(e->key);
 if(!found) return false;
 Sub_00652880* sub=(Sub_00652880*)((char*)this+found->off);
 (sub->*(found->fn))(arg2);
 if(++DAT_00830a58==-1) DAT_00830a58=0;
 mc=DAT_00830a58;
 ++DAT_00830a58;
 return true;
}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_07 (0x006528E0, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds a key in the handler list and advances the generation after calling it.
// ============================================================================
// bin: pc
// va: 0x006528E0
// what: Finds a key in the handler list and advances the generation after calling it.
// how: read
// tool: gpt-6.1-sol
class Dummy {};

struct Rec {
    int key;
    int pad4;
    void (Dummy::*fn8)(int);
    int off_c;
    char pad10[8];
};

struct Self {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual Rec* f18();
    char pad04[8];
    int m0c;
    bool sub_006528E0(int a1, int a2);
};

extern "C" int DAT_00830A58;

bool Self::sub_006528E0(int a1, int a2)
{
    Rec* r=f18();
    if(r) {
      int k=r->key;
      if(k)do {if(k==a1)goto found;k=(++r)->key;}while(k);
    }
    return false;
found:
    Dummy* o = (Dummy*)((char*)this + r->off_c);
    (o->*(r->fn8))(a2);
    int g = ++DAT_00830A58;
    if (g == -1) {
        g = 0;
        DAT_00830A58 = 0;
    }
    m0c = g;
    DAT_00830A58 = DAT_00830A58 + 1;
    return true;
}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_08 (0x00652940, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Invokes the matching table callback and updates the object's change stamp.
// ============================================================================
// bin: pc
// va: 0x00652940
// what: Invokes the matching table callback and updates the object's change stamp.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py x --match sub_00652940
struct Rec;
#define P(n) virtual void d##n();
struct Obj {P(0)P(1)P(2)P(3)P(4)P(5)P(6)P(7)P(8)P(9)P(10)P(11)P(12)P(13)P(14)P(15) P(16)P(17)P(18)virtual Rec*v19();int pad[2];unsigned stamp;bool sub_00652940(int,int);};
struct Rec{int key,pad;void(Obj::*fn)(int);int offset;int pad2[2];};
extern "C" unsigned DAT_00830A58;
bool Obj::sub_00652940(int key,int arg){
 Rec*r=v19();
 if(!r)return false;
 for(;r->key;++r){
  if(r->key==key)goto found;
 }
 return false;
found:
 (((Obj*)((char*)this+r->offset))->*r->fn)(arg);
 unsigned n=++DAT_00830A58;
 if(n==~0u){n=0;DAT_00830A58=0;}
 stamp=n;
 ++DAT_00830A58;
 return true;
}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_09 (0x006529A0, 96 B)
// By: xRostro | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006529A0.cpp --va 0x006529A0 --bin pc --match sub_006529A0 --flags "/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4"
// bin: pc
// va: 0x006529A0
// tool: Claude Opus 5.5
// pure3d::pddiBaseShader::SetVector: the same code as sub_00652940, with the table from the
// next virtual function (+0x50).
struct Rec;
#define P(n) virtual void d##n();
struct Obj {P(0)P(1)P(2)P(3)P(4)P(5)P(6)P(7)P(8)P(9)P(10)P(11)P(12)P(13)P(14)P(15) P(16)P(17)P(18)P(19)virtual Rec*v20();int pad[2];unsigned stamp;bool sub_006529A0(int,int);};
struct Rec{int key,pad;void(Obj::*fn)(int);int offset;int pad2[2];};
extern "C" unsigned DAT_00830A58;
bool Obj::sub_006529A0(int key,int arg){
 Rec*r=v20();
 if(!r)return false;
 for(;r->key;++r){
  if(r->key==key)goto found;
 }
 return false;
found:
 (((Obj*)((char*)this+r->offset))->*r->fn)(arg);
 unsigned n=++DAT_00830A58;
 if(n==~0u){n=0;DAT_00830A58=0;}
 stamp=n;
 ++DAT_00830A58;
 return true;
}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_10 (0x00652A00, 96 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls the handler for a matching key and advances the shared counter while skipping minus one.
// ============================================================================
// bin: pc
// va: 0x00652A00
// what: Calls the handler for a matching key and advances the shared counter while skipping minus one.
// how: read
// tool: gpt-6-luna
class Sub_00652A00 { public: void fn(int a); };
typedef void (Sub_00652A00::*FnT_00652A00)(int);
struct Ent_00652A00 { int key; int m4; FnT_00652A00 fn; int off; char pad[8]; };
extern "C" int DAT_00830a58;
class Obj_00652A00 {
public:
    bool sub_00652A00(int key, int arg2);
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {} virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {} virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {} virtual void v20() {}
    virtual Ent_00652A00* v21();
    int m4; int m8; int mc;
};
bool Obj_00652A00::sub_00652A00(int key, int arg2) {
    Ent_00652A00* e = v21();
    if (e == 0 || e->key == 0) return false;
    Ent_00652A00* found = 0;
    do { if (e->key == key) { found = e; break; } e++; } while (e->key != 0);
    if (found == 0) return false;
    Sub_00652A00* sub = (Sub_00652A00*)((char*)this + found->off);
    (sub->*(found->fn))(arg2);
    int v = *(volatile int*)&DAT_00830a58 + 1;
    DAT_00830a58 = v;
    if (v == -1) { v = 0; DAT_00830a58 = v; }
    mc = v;
    ++DAT_00830a58;
    return true;
}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_12 (0x00652B60, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably switches a shared current-object slot to this object when its value differs, otherwise re-applies its state.
// ============================================================================
// bin: pc
// va: 0x00652B60
// what: Probably switches a shared current-object slot to this object when its value differs, otherwise re-applies its state.
// tool: claude-haiku
extern "C" char DAT_007ec540[];
extern "C" char DAT_00830a5c[];

#define D10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();

class Obj652B60
{
public:
    D10(a)
    virtual void a10();
    virtual int m11();
    virtual void a12();
    virtual void m13();
    virtual void m14();
    virtual void m15(int a1);
    char m_pad04[8];
    int m_Field0C; // +0x0C
    void sub_00652B60(int a1);
};

void Obj652B60::sub_00652B60(int a1)
{
    if (m_Field0C != *(int*)DAT_007ec540) {
        Obj652B60* g = *(Obj652B60**)DAT_00830a5c;
        if (g) {
            g->m14();
        }
        *(int*)DAT_007ec540 = m_Field0C;
        m13();
        m15(a1);
        *(Obj652B60**)DAT_00830a5c = this;
        return;
    }
    if (m11() != 1) {
        m15(a1);
    }
}

// ============================================================================
// [VERIFIED] pure3d::d3dShader::vfunc_22 (0x00707360, 38 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies five values from a fixed offset inside this object into the output.
// ============================================================================
// bin: pc
// va: 0x00707360
// what: Copies five values from a fixed offset inside this object into the output.
// tool: claude-haiku
struct Blk5 {
    unsigned int v[5];
};

struct Obj {
    void sub_00707360(Blk5* out);
};

void Obj::sub_00707360(Blk5* out) {
    *out = *(Blk5*)((char*)this + 0x50);
}

