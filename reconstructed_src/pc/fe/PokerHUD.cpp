// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PokerHUD.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PokerHUD::vfunc_00 (0x005BDEF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PokerHUD::vfunc_00 (0x005BDEF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082860C[];

class PokerHUD
{
public:
    virtual void* vfunc_00();
};

void* PokerHUD::vfunc_00()
{
    return DAT_0082860C;
}

// ============================================================================
// [VERIFIED] PokerHUD::vfunc_30 (0x005BE450, 124 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Steps a small cycling counter that plays a sound and updates the display on each change.
// ============================================================================
// bin: pc
// va: 0x005BE450
// what: Steps a small cycling counter that plays a sound and updates the display on each change.
// tool: claude-haiku
extern "C" char DAT_0074c92c[];
extern "C" void __cdecl sub_004A4500(int a);

struct Self {
    char pad00[0xf4];
    int mf4;
    int mf8;
    int mfc;
    int m100;
    int m104;
    void sub_005BE0B0(int a);
    void sub_005BE020();
};

extern "C" void __fastcall sub_005BE450(Self* self, int unused)
{
    switch (self->mf4) {
    case 0: {
        int a = self->mfc;
        int b = self->m100;
        if (a > b) {
            self->mfc = a - b;
            sub_004A4500((int)DAT_0074c92c);
        }
        self->sub_005BE020();
        return;
    }
    case 1: {
        int t = self->m104;
        if (t > 0) {
            t = t - 1;
            self->m104 = t;
        } else {
            self->m104 = 4;
        }
        self->sub_005BE0B0(self->m104);
        sub_004A4500((int)DAT_0074c92c);
        return;
    }
    default:
        return;
    }
}

// ============================================================================
// [VERIFIED] PokerHUD::vfunc_31 (0x005BE4D0, 167 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: In one mode adds to a capped counter and plays a cue, in the other cycles to the next step and plays a cue.
// ============================================================================
// bin: pc
// va: 0x005BE4D0
// what: In one mode adds to a capped counter and plays a cue, in the other cycles to the next step and plays a cue.
// how: read
// tool: claude-haiku
extern "C" char DAT_0074C92C[];
extern "C" char DAT_0074C934[];
extern "C" void __cdecl sub_004A4500(char*);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);

namespace Con {
    int __cdecl evaluate(char*, int, int, int, int);
}

class Class_005BE4D0 {
public:
    void sub_005BE4D0();
    void sub_005BE0B0(int);
    void sub_005BE020();
    char m_pad00[0xf4];
    int m_F4;
    int m_F8;
    int m_FC;
    int m_100;
    int m_104;
};

void Class_005BE4D0::sub_005BE4D0() {
    switch (m_F4) {
    case 0: {
        int lim = 0x1388;
        int r2 = Con::evaluate(DAT_0074C934, 0, 0, 0, -1);
        if (IsNonEmptyNonExcludedName(r2)) {
            lim = 0xc350;
        }
        int a = m_100;
        int c = m_FC;
        if (c <= m_F8 - a) {
            lim -= a;
            if (c <= lim) {
                m_FC = c + a;
                sub_004A4500(DAT_0074C92C);
            }
        }
        sub_005BE020();
        break;
    }
    case 1: {
        int r = (m_104 + 1) % 5;
        m_104 = r;
        sub_005BE0B0(r);
        sub_004A4500(DAT_0074C92C);
        break;
    }
    }
}

// ============================================================================
// [VERIFIED] PokerHUD::vfunc_29 (0x005BECC0, 782 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes interface controls, hides and positions elements, clears slot flags and values, sets a duration, and resets the display state.
// ============================================================================
// bin: pc
// va: 0x005BECC0
// what: Initializes interface controls, hides and positions elements, clears slot flags and values, sets a duration, and resets the display state.
// tool: gpt-6.2-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005BECC0.cpp --va 0x005BECC0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

extern "C" {
extern char DAT_0075240C[];
extern char DAT_0074CAF8[];
extern char DAT_007523FC[];
extern char DAT_007523F0[];
extern char DAT_0073DDFC[];
extern char DAT_0072FC64[];
extern char DAT_0074C928[];
extern char DAT_007523E0[];
extern char DAT_007523D0[];
extern char DAT_007523BC[];
extern char DAT_007523A8[];
extern char DAT_00752394[];
extern char DAT_00752288[];
extern char DAT_00752388[];
extern char DAT_00752378[];
extern char DAT_0075236C[];
extern char DAT_00752360[];
extern char DAT_00752350[];
extern char DAT_00752348[];
extern char DAT_0074CAA4[];
extern char DAT_0074C934[];
extern char DAT_00752330[];
struct UI;
UI* sub_00438F20(const char*);
char* sub_004C0D70(const char*,...);
int sub_0043CC30(const char*);
void* sub_0043CE20(unsigned,int);
bool IsNonEmptyNonExcludedName(const char*);
void sub_0049CD30(int,const void*,int,int);
}
namespace Con {const char* evaluate(const char*,int,int,int,int);}
struct UI {
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void set(int);
virtual void v5();
virtual void v6();
virtual void name(const char*,const char*,const char*);
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual void v15();
virtual void v16();
virtual void show(int);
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
virtual void v31();
virtual void v32();
virtual void pos(short,short);
 UI* sub_005A6CE0();
};
struct FloatUI {
 virtual void a0();virtual void a1();virtual void a2();virtual void a3();virtual void value(float);
};
struct Key {int x,y;Key* sub_0043FEE0(const char*);};
struct Owner {
 char p00[0x28];
 UI *root,*panel,*other,*item,*small[9],*labels[5],*title,*text,*button;
 FloatUI scalar;
 char p80[0x20];UI *extraA,*extraB,*icons[5],*states[5],*controlA,*controlB;
 char pd8[9];char used[5],extra[5],peb;
 int id;char pf0[8];int valueA,valueB;char p100[0x24];int values[5];
 void sub_005AF720();
 void sub_005BE6D0(int);
 void sub_005BECC0();
};
#define F(o,T) (*(T*)((char*)this+(o)))
void Owner::sub_005BECC0(){
 sub_005AF720();
 root=sub_00438F20(DAT_0075240C);
 root->show(1);
 panel=sub_00438F20(DAT_0074CAF8);
 other=sub_00438F20(DAT_007523FC);
 item=sub_00438F20(DAT_007523F0);
 int heap=sub_0043CC30(DAT_0073DDFC);
 void* mem=sub_0043CE20(0x60,heap);
 controlA=mem?((UI*)mem)->sub_005A6CE0():0;
 controlA->name(DAT_007523E0,DAT_0074C928,DAT_0072FC64);
 controlA->set(valueA);
 mem=sub_0043CE20(0x60,heap);
 controlB=mem?((UI*)mem)->sub_005A6CE0():0;
 controlB->name(DAT_007523D0,DAT_0074C928,DAT_0072FC64);
 controlB->set(valueB);
 int smallIndex=0;
 UI** dest=small;
 for(;smallIndex<9;++smallIndex){*dest=sub_00438F20(sub_004C0D70(DAT_007523BC,smallIndex));++dest;}
 extraA=sub_00438F20(DAT_007523A8);
 extraB=sub_00438F20(DAT_00752394);
 int row=0;
 dest=icons;
 for(;row<4;++row){
  for(int j=0;j<13;++j){
   *dest=sub_00438F20(sub_004C0D70(DAT_00752288,row,j+1));
   (*dest)->show(0);
  }
 }
 for(int i=1;i-1<5;++i){
  *dest=sub_00438F20(sub_004C0D70(DAT_00752388,i));
  (*dest)->pos(95*i-57,95);
  (*dest)->show(0);
  dest[5]=sub_00438F20(sub_004C0D70(DAT_00752378,i));
  dest[-19]=sub_00438F20(sub_004C0D70(DAT_0075236C,i));
  ++dest;
  used[i-1]=0;
 }
 struct Cursor {char* flags; int index; UI** label;};
 Cursor cursor = {extra,1,labels};
 for(int remaining=5;remaining;--remaining){
  cursor.label[24]=sub_00438F20(sub_004C0D70(DAT_00752378,cursor.index));
  *cursor.label=sub_00438F20(sub_004C0D70(DAT_0075236C,cursor.index));
  cursor.flags[-5]=0;
  *cursor.flags=0;
  *(int*)((char*)cursor.label+0xc8)=0;
  ++cursor.label;
  ++cursor.index;
  ++cursor.flags;
 }
 title=sub_00438F20(DAT_00752360);
 text=sub_00438F20(DAT_00752350);
 button=sub_00438F20(DAT_00752348);
 {Key key;key.sub_0043FEE0(DAT_0074CAA4);sub_0049CD30(id,&key,0,0);}
 int duration=5000;
 if(IsNonEmptyNonExcludedName(Con::evaluate(DAT_0074C934,0,0,0,-1)))duration=50000;
 scalar.value((float)duration);
 Con::evaluate(DAT_00752330,0,0,0,-1);
 sub_005BE6D0(0);
}

// ============================================================================
// [VERIFIED] PokerHUD::vfunc_01 (0x005BF3E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PokerHUD::vfunc_01 (0x005BF3E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005BEC20(void);
extern "C" void __cdecl sub_0043CE70(int);

class PokerHUD
{
public:
    virtual void vfunc_00();
    virtual PokerHUD* vfunc_01(int a1);
};

PokerHUD* PokerHUD::vfunc_01(int a1)
{
    sub_005BEC20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

