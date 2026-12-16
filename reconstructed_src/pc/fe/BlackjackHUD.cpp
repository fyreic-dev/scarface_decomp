// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/BlackjackHUD.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BlackjackHUD::vfunc_00 (0x0059CBC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BlackjackHUD::vfunc_00 (0x0059CBC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827C14[];

class BlackjackHUD
{
public:
    virtual void* vfunc_00();
};

void* BlackjackHUD::vfunc_00()
{
    return DAT_00827C14;
}

// ============================================================================
// [VERIFIED] BlackjackHUD::vfunc_04 (0x0059CC90, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// BlackjackHUD::vfunc_04 (0x0059CC90, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C90B0(void);

class BlackjackHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void BlackjackHUD::vfunc_04()
{
    sub_005C90B0();
}

// ============================================================================
// [VERIFIED] BlackjackHUD::vfunc_02 (0x0059CCA0, 116 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reduces a counter when eligible and updates its text and numeric display.
// ============================================================================
// bin: pc
// va: 0x0059CCA0
// what: Reduces a counter when eligible and updates its text and numeric display.
// how: read
// tool: gpt-6-luna
extern "C" char DAT_0074C928[];
extern "C" char DAT_0074C92C[];
extern "C" char DAT_0072FC64[];
extern "C" void __cdecl sub_004A4500(int);
extern "C" int __cdecl sub_00437A40(int, int, int);

struct Obj24 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(int,int,int);
};
struct Obj28 { virtual void v0(); virtual void v1(float); };
struct Class_0059CCA0 {
    char pad00[0x24]; Obj24* m24; Obj28 m28; char pad2c[0x5c];
    int m88; char pad8c[0x8]; int m94; int m98;
    void sub_0059CCA0();
};
void Class_0059CCA0::sub_0059CCA0() {
    if (m88 == 0) {
        if (m94 > m98) {
            m94 -= m98;
            sub_004A4500((int)DAT_0074C92C);
        }
        m24->v39(sub_00437A40(m94, (int)DAT_0074C928, (int)DAT_0072FC64), 0, 1);
        m28.v1((float)m94);
    }
}

// ============================================================================
// [VERIFIED] BlackjackHUD::vfunc_03 (0x0059CD20, 175 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When idle, raises a value within its stored maximum and a command-selected cap, then updates its formatted text and numeric display.
// ============================================================================
// bin: pc
// va: 0x0059CD20
// what: When idle, raises a value within its stored maximum and a command-selected cap, then updates its formatted text and numeric display.
// tool: gpt-6.1-sol
// how: read

namespace Con { int __cdecl evaluate(char*, int, int, int, int); }
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);
extern "C" char DAT_0074C934[];
extern "C" char DAT_0074C92C[];
extern "C" char DAT_0074C928[];
extern "C" char DAT_0072FC64[];
extern "C" void __cdecl sub_004A4500(int);
extern "C" int __cdecl sub_00437A40(int, int, int);

struct VObj {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual int v39(int, int, int);
};
struct VObj2 {
    virtual void v0();
    virtual void v1(float);
};

class Class_0059CD20
{
public:
    void sub_0059CD20();
    char pad00[0x24];
    VObj* m24;
    char pad28[0x60];
    int m88;
    char pad8c[4];
    int m90;
    int m94;
    int m98;
};

void Class_0059CD20::sub_0059CD20()
{
    if (m88 == 0) {
        int lim = 5000;
        if (IsNonEmptyNonExcludedName(Con::evaluate(DAT_0074C934, 0, 0, 0, -1))) {
            lim = 50000;
        }
        int a = m98;
        if (m94 <= m90 - a) {
            if (m94 <= lim - a) {
                m94 += a;
                sub_004A4500((int)DAT_0074C92C);
            }
        }
        m24->v39(sub_00437A40(m94, (int)DAT_0074C928, (int)DAT_0072FC64), 0, 1);
        VObj2* o28 = (VObj2*)((char*)this + 0x28);
        o28->v1((float)m94);
    }
}

// ============================================================================
// [VERIFIED] BlackjackHUD::vfunc_01 (0x0059CEA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// BlackjackHUD::vfunc_01 (0x0059CEA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0059CBD0(void);
extern "C" void __cdecl sub_0043CE70(int);

class BlackjackHUD
{
public:
    virtual void vfunc_00();
    virtual BlackjackHUD* vfunc_01(int a1);
};

BlackjackHUD* BlackjackHUD::vfunc_01(int a1)
{
    sub_0059CBD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] BlackjackHUD::vfunc_29 (0x0059D5E0, 770 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes page widgets, visibility, text objects, counters, timing, and an attached controller, then selects the initial state.
// ============================================================================
// bin: pc
// va: 0x0059D5E0
// what: Initializes page widgets, visibility, text objects, counters, timing, and an attached controller, then selects the initial state.
// tool: gpt-6.1-sol
// how: read

struct Widget{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void set(void*);virtual void v5();virtual void v6();virtual void text(const char*,const char*,const char*);virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void visible(int);virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void pos(int,int); Widget*sub_005A6CE0();Widget*sub_005C45F0();void sub_005C4670(int,int,int);void sub_005C4700(void*);};
struct Mode{int pad;int type;};
struct Root{unsigned __int64 value;Root*sub_0043FEE0(const char*);};
struct Scale{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void value(float);};
extern "C" {Widget*sub_00438F20(const char*);int sub_0043CC30(const char*);void*sub_0043CE20(unsigned,int);const char*sub_004C0D70(const char*,...);Mode*sub_0067B9F0();void sub_0049CD30(int,Root*,int,int);const char*sub_004922D0(const char*,bool,const char*,int,int);bool sub_004C05C0(const char*);
extern char DAT_0074CB54[],DAT_0074CB4C[],DAT_0074CB3C[],DAT_0074CB2C[],DAT_0074CB20[],DAT_0074CB14[],DAT_0074CB08[],DAT_0074CAF8[],DAT_0073DDFC[],DAT_0072FC64[],DAT_0074C928[],DAT_0074CAE8[],DAT_0074CAD8[],DAT_0074C954[],DAT_0074CACC[],DAT_0074CAC0[],DAT_0074CAB4[],DAT_0074CAA4[],DAT_0074C934[],DAT_0074CA88[];
}
struct Page {char pad[0xfc];void sub_005AF720();void sub_0059CFD0(int);void sub_0059D5E0();};
#define F(T,o) (*(T*)((char*)this+o))
void Page::sub_0059D5E0(){
 sub_005AF720();
 F(Widget*,0x34)=sub_00438F20(DAT_0074CB54);F(Widget*,0x34)->visible(1);
 F(Widget*,0xa4)=sub_00438F20(DAT_0074CB4C);
 int mode=sub_0067B9F0()->type;
 if(mode==0xaacd||mode==0xaccd)F(Widget*,0xa4)->visible(1);else F(Widget*,0xa4)->visible(0);
 F(Widget*,0x38)=sub_00438F20(DAT_0074CB3C);
 F(Widget*,0x3c)=sub_00438F20(DAT_0074CB2C);
 F(Widget*,0x40)=sub_00438F20(DAT_0074CB20);
 F(Widget*,0x44)=sub_00438F20(DAT_0074CB14);
 F(Widget*,0x4c)=sub_00438F20(DAT_0074CB08);
 F(Widget*,0x30)=sub_00438F20(DAT_0074CAF8);
 int heap=sub_0043CC30(DAT_0073DDFC);
 Widget*mem=(Widget*)sub_0043CE20(0x60,heap);
 F(Widget*,0xa8)=mem?mem->sub_005A6CE0():0;
 F(Widget*,0xa8)->text(DAT_0074CAE8,DAT_0074C928,DAT_0072FC64);
 F(Widget*,0xa8)->set(F(void*,0xb8));
 mem=(Widget*)sub_0043CE20(0x60,heap);
 F(Widget*,0xac)=mem?mem->sub_005A6CE0():0;
 F(Widget*,0xac)->text(DAT_0074CAD8,DAT_0074C928,DAT_0072FC64);
 for(int i=0;i<4;i++){for(int j=0;j<13;j++){F(Widget*,0x78)=sub_00438F20(sub_004C0D70(DAT_0074C954,i,j+1));F(Widget*,0x78)->visible(0);}}
 for(int k=0;k<5;k++){
  F(Widget*,0x78+k*4)=sub_00438F20(sub_004C0D70(DAT_0074CACC,k+1));
  F(Widget*,0x78+k*4)->visible(0);F(int,0xc8+k*4)=0;F(char,0xf0+k)=0;
  F(Widget*,0x8c+k*4)=sub_00438F20(sub_004C0D70(DAT_0074CAC0,k+1));
  F(Widget*,0x8c+k*4)->visible(0);F(int,0xdc+k*4)=0;F(char,0xf5+k)=0;
 }
 F(Widget*,0xa0)=sub_00438F20(DAT_0074CAB4);F(Widget*,0xa0)->pos(0x78,0xf5);F(Widget*,0xa0)->visible(0);
 {Root key;key.sub_0043FEE0(DAT_0074CAA4);
 sub_0049CD30(F(int,0x2c),&key,0,0);}
 int time=5000;if(sub_004C05C0(sub_004922D0(DAT_0074C934,0,0,0,-1)))time=50000;
 F(Scale,0x50).value((float)time);
 sub_004922D0(DAT_0074CA88,0,0,0,-1);
 mem=(Widget*)sub_0043CE20(0x4c,heap);
 F(Widget*,0x74)=mem?mem->sub_005C45F0():0;
 F(Widget*,0x74)->sub_005C4670(1,1,0);
 F(Widget*,0x74)->sub_005C4700((char*)this+0x28);
 sub_0059CFD0(0);
}

