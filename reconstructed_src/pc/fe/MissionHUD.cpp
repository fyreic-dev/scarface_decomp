// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/MissionHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MissionHUD::vfunc_00 (0x005AFFC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MissionHUD::vfunc_00 (0x005AFFC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00828504[];

class MissionHUD
{
public:
    virtual void* vfunc_00();
};

void* MissionHUD::vfunc_00()
{
    return DAT_00828504;
}

// ============================================================================
// [VERIFIED] MissionHUD::vfunc_29 (0x005B0000, 78 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B0000
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005B0000 (PC 0x005B0000, 78 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074FCA8[];
extern "C" char DAT_0074FCBC[];
extern "C" char DAT_0074FCCC[];
extern "C" char DAT_0074FCDC[];
extern "C" char DAT_0074FCEC[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005A3870(void);

class Class_005B0000
{
public:
    void sub_005B0000();
    char m_pad00[0x64];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
};

void Class_005B0000::sub_005B0000()
{
    sub_005A3870();
    m_Field64 = sub_00438F20((int)DAT_0074FCEC);
    m_Field68 = sub_00438F20((int)DAT_0074FCDC);
    m_Field6C = sub_00438F20((int)DAT_0074FCCC);
    m_Field70 = sub_00438F20((int)DAT_0074FCBC);
    m_Field74 = sub_00438F20((int)DAT_0074FCA8);
}

// ============================================================================
// [VERIFIED] MissionHUD::vfunc_04 (0x005B0050, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MissionHUD::vfunc_04 (0x001AD6C0), which was matched first;
// its addresses and names were swapped for this function's.
// MissionHUD::vfunc_04 (0x005B0050, 57 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field6C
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
    virtual void vfunc_17(int);
};

struct Field70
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
    virtual void vfunc_17(int);
};

struct Field74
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
    virtual void vfunc_17(int);
};

extern "C" void __stdcall sub_005A38A0(int);

class MissionHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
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
    char m_pad04[0x68];
    Field6C* m_Field6C; // +0x6C
    Field70* m_Field70; // +0x70
    Field74* m_Field74; // +0x74
};

void MissionHUD::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
    m_Field6C->vfunc_17(0);
    m_Field70->vfunc_17(0);
    a1 = 0;
    m_Field74->vfunc_17(a1);
}

// ============================================================================
// [VERIFIED] MissionHUD::vfunc_54 (0x005B0090, 808 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a timed interface sequence that resolves labels, fades widgets in, waits, fades them out, and evaluates completion commands.
// ============================================================================
// bin: pc
// va: 0x005B0090
// what: Advances a timed interface sequence that resolves labels, fades widgets in, waits, fades them out, and evaluates completion commands.
// tool: gpt-6.1-sol
// how: read

namespace Con{const char* __cdecl evaluate(const char*,int,int,int,int);}
extern "C" bool IsNonEmptyNonExcludedName(const char*);
extern "C" char DAT_0074FD1C[],DAT_007FCBC8[],DAT_0073E07C[],DAT_007352C0[],DAT_0074FCFC[];
extern "C" unsigned char DAT_00827BF4;
extern "C" float DAT_0073EAE0,DAT_0073837C,DAT_00763FFC;
extern "C" char* sub_00676350(const char*,char*,unsigned);
extern "C" bool sub_00677C70(char*,int,int);
extern "C" int sub_00437550(float);
extern "C" const char* sub_004C0D70(const char*,const char*);
#define V(n) virtual void v##n();
struct Widget{V(0)V(1)V(2)V(3)V(4)V(5)V(6)V(7)V(8)V(9)V(10)V(11)V(12)V(13)V(14)V(15)V(16)
 virtual void v17(int);
 V(18)V(19)V(20)V(21)V(22)V(23)V(24)V(25)V(26)V(27)V(28)V(29)V(30)V(31)
 virtual void v32(int);V(33)V(34)V(35)V(36)
 virtual void v37(bool*);V(38)
 virtual void v39(const char*,int,int);V(40)V(41)
 virtual const char*v42();
};
struct Time{int a,b;float dt;};
struct Update{virtual void update(Time*);};
struct Self{
 char p0[0x50];float timer;char p1[0x60-0x54];unsigned flags;
 Widget*a,*b,*c,*d,*e;int state;float clock;Update* update;int delay,outDur,inDur;
 void sub_005B0090(Time*);
};
void Self::sub_005B0090(Time*t){
 if(!(flags&1))return;
 timer+=t->dt;
 clock+=t->dt;
 if((clock>=DAT_0073EAE0) && !DAT_00827BF4)clock=0;
 if(update)update->update(t);
 if(state==3){state=2;timer=0;a->v32(255);return;}
 if(state==2){
  bool first,second=false;d->v37(&first);e->v37(&second);
  if(!first||!second){
   if(!IsNonEmptyNonExcludedName(Con::evaluate(DAT_0074FD1C,0,0,0,-1)))return;
   sub_00676350(d->v42(),DAT_007FCBC8,512);
   if(sub_00677C70(DAT_007FCBC8,91,93)){d->v39(DAT_007FCBC8,0,0);d->v17(1);}
   sub_00676350(e->v42(),DAT_007FCBC8,512);
   if(sub_00677C70(DAT_007FCBC8,91,93)){e->v39(DAT_007FCBC8,0,0);e->v17(1);}
  }
  state=1;return;
 }
 if(state==1){
  float duration=(float)inDur;
  if(duration<=timer){state=0;timer=0;b->v32(255);c->v32(255);return;}
  Widget*w=b;
  int v=sub_00437550(((double)timer/duration)*DAT_0073837C);
  w->v32(v);c->v32(v);return;
 }
 if(state==0){
  if(delay>0){
   if(!((float)delay<=timer))return;
   state=4;
  }
  timer=0;return;
 }
 if(state==4){
  Con::evaluate(DAT_0073E07C,0,0,0,-1);
  float duration=(float)outDur;
  if(duration<=timer){
   state=5;timer=0;b->v32(0);a->v32(0);c->v32(0);
   Con::evaluate(sub_004C0D70(DAT_0074FCFC,DAT_007352C0),0,0,0,-1);
   return;
  }
  float ratio=timer/duration;
  if(DAT_00827BF4){Widget*w=c;w->v32(sub_00437550((DAT_00763FFC-ratio)*DAT_0073837C));}
  Widget*w=b;int v=sub_00437550((DAT_00763FFC-ratio)*DAT_0073837C);w->v32(v);a->v32(v);
 }
}

// ============================================================================
// [VERIFIED] MissionHUD::vfunc_44 (0x005B0560, 175 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B0560
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B0560.cpp --va 0x005B0560 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@MissionHUD@@|vfunc_44@MissionHUD@' --size 175

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005B0560 (PC 0x005B0560, 175 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field64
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

struct Field68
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

struct Field6C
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

struct Object
{
    void sub_005D7DB0(int);
};

extern "C" char DAT_0073E07C[];
extern "C" char DAT_0074FD68[];
extern "C" int DAT_00829E88;
extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A3D20(int);

class Class_005B0560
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
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    bool sub_005B0560(int a1);
    void sub_005A3DD0(int, int, int);
    char m_pad04[0x4C];
    int m_Field50; // +0x50
    char m_pad54[0x10];
    Field64* m_Field64; // +0x64
    Field68* m_Field68; // +0x68
    Field6C* m_Field6C; // +0x6C
    char m_pad70[0x8];
    int m_Field78; // +0x78
    int m_Field7C; // +0x7C
};

bool Class_005B0560::sub_005B0560(int a1)
{
    int value;

    if (sub_005A3D20(a1)) {
        return true;
    }
    if (m_Field78 == 5) {
        m_Field78 = 3;
        sub_004922D0((int)DAT_0073E07C, 0, 0, 0, -1);
    }
    value = sub_00438F20((int)DAT_0074FD68);
    if (value) {
        sub_005A3DD0(value, 1, 1);
    }
    if (DAT_00829E88) {
        ((Object*)DAT_00829E88)->sub_005D7DB0(-1);
    }
    vfunc_50();
    m_Field64->vfunc_32(255);
    m_Field68->vfunc_32(0);
    m_Field6C->vfunc_32(0);
    m_Field50 = 0;
    m_Field7C = 0x447A0000;
    return false;
}

// ============================================================================
// [VERIFIED] MissionHUD::vfunc_45 (0x005B0610, 135 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B0610
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B0610.cpp --va 0x005B0610 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@MissionHUD@@|vfunc_45@MissionHUD@' --size 135

// Same machine code as MissionHUD::vfunc_45 (0x001AD960), which was matched first;
// its addresses and names were swapped for this function's.
// MissionHUD::vfunc_45 (0x005B0610, 135 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field6C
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
    virtual void vfunc_17(int);
};

struct Field74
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
    virtual void vfunc_17(int);
};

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
    virtual void vfunc_17(int);
    void sub_005D7530(int);
};

extern "C" char DAT_0073DBBC[];
extern "C" int DAT_00829E88;
extern "C" unsigned char DAT_00827BF4;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class MissionHUD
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
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool vfunc_45(int a1);
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    char m_pad04[0x68];
    Field6C* m_Field6C; // +0x6C
    int m_Field70; // +0x70
    Field74* m_Field74; // +0x74
    int m_Field78; // +0x78
    char m_pad7C[0x8];
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
};

bool MissionHUD::vfunc_45(int a1)
{
    int value;
    int ptr;

    if (sub_005A44F0(a1)) {
        return true;
    }
    value = 0;
    sub_004922D0((int)DAT_0073DBBC, 0, 0, 0, -1);
    if (DAT_00829E88) {
        ((Object*)DAT_00829E88)->sub_005D7530(0);
    }
    vfunc_51();
    ptr = m_Field70;
    m_Field78 = 5;
    ((Object*)ptr)->vfunc_17(value);
    m_Field74->vfunc_17(value);
    m_Field6C->vfunc_17(value);
    m_Field84 = value;
    m_Field88 = value;
    m_Field8C = value;
    DAT_00827BF4 = (unsigned char)value;
    return false;
}

// ============================================================================
// [VERIFIED] MissionHUD::vfunc_01 (0x005B07B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MissionHUD::vfunc_01 (0x005B07B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005AFFD0(void);
extern "C" void __cdecl sub_0043CE70(int);

class MissionHUD
{
public:
    virtual void vfunc_00();
    virtual MissionHUD* vfunc_01(int a1);
};

MissionHUD* MissionHUD::vfunc_01(int a1)
{
    sub_005AFFD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

