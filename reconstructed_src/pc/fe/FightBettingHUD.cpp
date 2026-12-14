// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/FightBettingHUD.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 8 functions matched (62.50%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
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

