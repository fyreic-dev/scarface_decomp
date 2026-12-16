// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/FightBettingHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FightBettingHUD::vfunc_00 (0x0059FE00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FightBettingHUD::vfunc_00 (0x0059FE00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827D74[];

class FightBettingHUD
{
public:
    virtual void* vfunc_00();
};

void* FightBettingHUD::vfunc_00()
{
    return DAT_00827D74;
}

// ============================================================================
// [VERIFIED] FightBettingHUD::vfunc_29 (0x0059FE10, 479 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds named HUD elements, enables one, configures a meter limit, and creates and links a supporting object.
// ============================================================================
// bin: pc
// va: 0x0059FE10
// what: Finds named HUD elements, enables one, configures a meter limit, and creates and links a supporting object.
// tool: gpt-6-astra
// how: read

extern "C" char DAT_0074d384[];
extern "C" char DAT_0074d36c[];
extern "C" char DAT_0074d350[];
extern "C" char DAT_0074d334[];
extern "C" char DAT_0074d318[];
extern "C" char DAT_0074d2fc[];
extern "C" char DAT_0074d2e0[];
extern "C" char DAT_0074d2d0[];
extern "C" char DAT_0074d2c0[];
extern "C" char DAT_0074d2ac[];
extern "C" char DAT_0074d298[];
extern "C" char DAT_0074d280[];
extern "C" char DAT_0074d268[];
extern "C" char DAT_0074d254[];
extern "C" char DAT_0074d23c[];
extern "C" char DAT_0074d228[];
extern "C" char DAT_0074d208[];
extern "C" char DAT_0074c934[];
extern "C" char DAT_0073ddfc[];

struct UI {virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4();virtual void f5();virtual void f6();virtual void f7();virtual void f8();virtual void f9();virtual void f10();virtual void f11();virtual void f12();virtual void f13();virtual void f14();virtual void f15();virtual void f16();virtual void f17(int);};
struct Meter {virtual void f0();virtual void f1();virtual void f2();virtual void f3();virtual void f4(float);};
struct Object {Object*sub_005C45F0();void sub_005C4670(int,int,int);void sub_005C4700(void*);};
extern "C" {UI*sub_00438F20(const char*);const char*sub_004C0D70(const char*,int);bool IsNonEmptyNonExcludedName(const char*);int sub_0043CC30(const char*);void*sub_0043CE20(unsigned,int);}
namespace Con{const char*evaluate(const char*,int,int,int,int);}
struct Self {char pad[0x28];int f28;Meter meter;char pad30[0x128];Object*object;UI* p15c;UI*p160,*p164,*p168,*p16c,*p170;UI*first[2];UI*second[2];UI*p184,*p188,*p18c,*p190,*p194,*p198,*p19c,*p1a0;void sub_005AF720();void sub_0059FE10();};
void Self::sub_0059FE10(){
 sub_005AF720();
p160=sub_00438F20(DAT_0074d384);
p164=sub_00438F20(DAT_0074d36c);
p168=sub_00438F20(DAT_0074d350);
p16c=sub_00438F20(DAT_0074d334);
p170=sub_00438F20(DAT_0074d318);
p194=sub_00438F20(DAT_0074d2fc);
p198=sub_00438F20(DAT_0074d2e0);
p184=sub_00438F20(DAT_0074d2d0);
p188=sub_00438F20(DAT_0074d2c0);
p18c=sub_00438F20(DAT_0074d2ac);
p190=sub_00438F20(DAT_0074d298);
p19c=sub_00438F20(DAT_0074d280);
p1a0=sub_00438F20(DAT_0074d268);
 for(int i=0;i<2;++i){first[i]=sub_00438F20(sub_004C0D70(DAT_0074d254,i+1));second[i]=sub_00438F20(sub_004C0D70(DAT_0074d23c,i+1));}
 p15c=sub_00438F20(DAT_0074d228);p15c->f17(1);
 Con::evaluate(DAT_0074d208,0,0,0,-1);
 int n=25000;if(IsNonEmptyNonExcludedName(Con::evaluate(DAT_0074c934,0,0,0,-1)))n=250000;
 meter.f4((float)n);
 Object*p=(Object*)sub_0043CE20(0x4c,sub_0043CC30(DAT_0073ddfc));
 if(p)p=p->sub_005C45F0();else p=0;
 object=p;p->sub_005C4670(1,1,0);object->sub_005C4700(&f28);
}

// ============================================================================
// [VERIFIED] FightBettingHUD::vfunc_01 (0x005A0610, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FightBettingHUD::vfunc_01 (0x005A0610, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0059FCF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class FightBettingHUD
{
public:
    virtual void vfunc_00();
    virtual FightBettingHUD* vfunc_01(int a1);
};

FightBettingHUD* FightBettingHUD::vfunc_01(int a1)
{
    sub_0059FCF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] FightBettingHUD::vfunc_00 (0x005A0630, 282 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: If the state is one, resets it to zero and applies fixed colors and coordinates to the referenced objects.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A0630.cpp --va 0x005A0630 --bin pc --match sub_005A0630@X
// bin: pc
// what: If the state is one, resets it to zero and applies fixed colors and coordinates to the referenced objects.
// va: 0x005A0630
// tool: claude-haiku
// how: read

struct Color { unsigned char b, g, r, a; };
extern "C" Color DAT_007D3ED4, DAT_007D3EDC;
struct V {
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
virtual void v29();
virtual void v30();
virtual void v31(unsigned char,unsigned char,unsigned char);
virtual void v32();
virtual void v33(int,int);
void sub_00438600(int,int);
void SetColor(Color c) { v31(c.r, c.g, c.b); }
};
struct X {char pad[0x140];V*a140,*a144,*a148;char gap[16];V*a15c,*a160,*a164,*a168,*a16c,*a170,*a174,*a178;char gap2[16];int state;void sub_005A0630();};
void X::sub_005A0630(){
 if(state==1){
  state=0;
  a174->SetColor(DAT_007D3ED4);
  a178->SetColor(DAT_007D3EDC);
  a140->v31(255,255,255);
  a144->v31(192,192,192);
  a16c->v33(43,241);
  a170->v33(50,240);
  a148->v33(135,345);
  a15c->sub_00438600(251,300);
  a160->sub_00438600(99,300);
  a164->sub_00438600(251,130);
  a168->sub_00438600(99,130);
 }
}

// ============================================================================
// [VERIFIED] FightBettingHUD::vfunc_02 (0x005A0870, 43 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably lowers the current slot's value by a set amount when it is large enough, then notifies the owner.
// ============================================================================
// bin: pc
// va: 0x005A0870
// what: Probably lowers the current slot's value by a set amount when it is large enough, then notifies the owner.
// tool: claude-haiku
struct Tgt_005A0870 {
    void sub_005A00D0();
};

class Class_005A0870 {
public:
    void sub_005A0870();
    char pad0[0x18c];
    int m18c;
    int m190;
    char pad1[0x1e0 - 0x194];
    int m1e0[16];
};

void Class_005A0870::sub_005A0870() {
    if (m1e0[m18c] > m190) {
        m1e0[m18c] -= m190;
    }
    ((Tgt_005A0870*)((char*)this - 0x28))->sub_005A00D0();
}

// ============================================================================
// [VERIFIED] FightBettingHUD::vfunc_03 (0x005A08A0, 140 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Adds to the selected counter within a command-selected cap and stored limit, clears the other counter, and refreshes the display.
// ============================================================================
// bin: pc
// va: 0x005A08A0
// what: Adds to the selected counter within a command-selected cap and stored limit, clears the other counter, and refreshes the display.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_0074C934[];
extern "C" int __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __cdecl sub_004C05C0(int);

class Class_005A00D0 {
  public:
    void sub_005A00D0();
};

class Class_005A08A0 {
  public:
    void sub_005A08A0();
    char m_pad00[0x188];
    int m_Field188; // +0x188
    int m_Field18C; // +0x18C
    int m_Field190; // +0x190
    char m_pad194[0x4C];
    int m_Field1E0[32]; // +0x1E0
};

void Class_005A08A0::sub_005A08A0() {
    int value;
    int result;
    int value2;

    value = 25000;
    result = sub_004922D0((int)DAT_0074C934, 0, 0, 0, -1);
    if (sub_004C05C0(result)) {
        value = 250000;
    }
    result = m_Field190;
    value2 = m_Field18C;
    value2 = m_Field1E0[value2];
    value -= result;
    if (value2 <= value) {
        if (value2 < m_Field188) {
            m_Field1E0[m_Field18C] += result;
        }
    }
    result = (m_Field18C + 1) % 2;
    m_Field1E0[result] = 0;
    ((Class_005A00D0 *)((char *)this - 0x28))->sub_005A00D0();
}

// ============================================================================
// [VERIFIED] FightBettingHUD::vfunc_30 (0x005A1310, 222 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Propagates a value to seven controls and updates optional linked components.
// ============================================================================
// bin: pc
// va: 0x005A1310
// what: Propagates a value to seven controls and updates optional linked components.
// how: read
// tool: gpt-6.1-sol
struct Check{bool sub_005688B0();};
struct Iface{
 virtual void v0();virtual void v1(void*,int);virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6(void*);virtual void v7();virtual void v8();virtual void v9(void*);
 Check* sub_00655AA0();void sub_005609C0(int,int,int,int);
};
extern "C" Iface* DAT_008251A8;
struct Obj{
 char p[0x2c];Iface a;char p30[0x20];Iface b;char p54[0x28];Iface c;char p80[0x28];Iface d;char pac[0x28];Iface e;char pd8[0x28];Iface f;char p104[0x28];Iface g;char p130[0x28];Iface* q;char p15c[0x48];unsigned char flag1,flag2;
 void sub_005A0C90(void*);void sub_005A0050();void sub_005A1310(void*);
};
void Obj::sub_005A1310(void*x){
 a.v6(x);b.v6(x);c.v6(x);d.v6(x);e.v6(x);f.v6(x);g.v6(x);
 if(flag1){
  sub_005A0C90(x);Iface* p=DAT_008251A8;
  if(p)p->v9(x);
  if(flag2&&p&&p->sub_00655AA0()->sub_005688B0()){
   p->sub_005609C0(0,0,0,0);sub_005A0050();
  }
 }
 if(q)q->v1(x,0);
}

