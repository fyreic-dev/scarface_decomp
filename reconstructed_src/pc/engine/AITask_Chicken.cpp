// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_Chicken.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_Chicken::vfunc_40 (0x0050E560, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_Chicken::vfunc_40 (0x00027300), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_Chicken::vfunc_40 (0x0050E560, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_Chicken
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
    virtual int vfunc_40();
};

int AITask_Chicken::vfunc_40()
{
    return 100;
}

// ============================================================================
// [VERIFIED] AITask_Chicken::vfunc_37 (0x0050E5D0, 73 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores one of two looked-up objects, choosing based on whether it matches a reference object.
// ============================================================================
// bin: pc
// va: 0x0050E5D0
// what: Stores one of two looked-up objects, choosing based on whether it matches a reference object.
// tool: claude-haiku
extern "C" void* __cdecl sub_00444540(int a, int b);
extern "C" char DAT_0073F40C[];
extern "C" char DAT_0073F400[];

struct Obj10
{
    char m_pad00[0x10];
    int m_Field10;
};

struct Finder
{
    Obj10* sub_0050D6B0();
};

class Class_0050E5D0
{
public:
    void sub_0050E5D0();
    char m_pad00[0x5c];
    void* m_Field5C;
};

void Class_0050E5D0::sub_0050E5D0()
{
    Obj10* esi = (Obj10*)sub_00444540((int)DAT_0073F40C, 0);
    Obj10* ebx = (Obj10*)sub_00444540((int)DAT_0073F400, 0);
    if (esi && ebx) {
        Obj10* c = ((Finder*)this)->sub_0050D6B0();
        if (c->m_Field10 == esi->m_Field10) {
            m_Field5C = ebx;
        } else {
            m_Field5C = esi;
        }
    }
}

// ============================================================================
// [VERIFIED] AITask_Chicken::vfunc_41 (0x0050EB20, 464 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances an actor state, randomly chooses among three actions when eligible, or submits a position chosen within a fixed box.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0050EB20.cpp --va 0x0050EB20 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_0050EB20@Obj
// bin: pc
// what: Advances an actor state, randomly chooses among three actions when eligible, or submits a position chosen within a fixed box.
// va: 0x0050EB20
// tool: gpt-6.1-sol
// how: read

struct Vec {
 float x,y,z;
 Vec() {}
 Vec& operator=(const Vec& v){x=v.x;y=v.y;z=v.z;return *this;}
 Vec(float a,float b,float c):x(a),y(b),z(c){}
 Vec operator-(const Vec& v) const { return Vec(x-v.x,y-v.y,z-v.z); }
};
extern "C" double __cdecl sqrt(double);
struct Actor { char pad[0x64]; Vec pos; int sub_00572250(); };
struct Link { bool sub_00572C30(); };
struct Random { int sub_004012D0(int,int); };
extern "C" Random* DAT_00831660;
extern "C" int DAT_007CF5B8;
extern "C" float DAT_0073EB58;
struct Obj {
 char pad[0x4c]; int state; Vec pos; Link* link;
 Actor* sub_0050D6B0();
 Vec sub_0050E980(Vec,Vec);
 void sub_0050E570(Vec,float);
 void sub_0050E620();
 void sub_0050E7D0();
 void sub_0050EA00();
 void sub_0050EB20();
};
void Obj::sub_0050EB20() {
 if(state==4 && sub_0050D6B0()->sub_00572250()>=DAT_007CF5B8) {
   if(link && !link->sub_00572C30()) {
     switch(DAT_00831660->sub_004012D0(1,10)) {
     case 1: case 2: state=3; break;
     case 3: case 4: case 5: case 6: state=2; break;
     case 7: case 8: case 9: case 10: state=1; break;
     }
   } else state=0;
 } else {
  switch(state) {
  case 0: {
   Vec d=sub_0050D6B0()->pos-pos;
   if((float)sqrt(d.x*d.x+d.y*d.y+d.z*d.z)<DAT_0073EB58)
      pos=sub_0050E980(Vec(-3777.739990234375f,7.130000114440918f,-8159.1201171875f),Vec(-3775.320068359375f,7.130000114440918f,-8150.85986328125f));
   sub_0050E570(pos,1.0f); break;
  }
  case 1: sub_0050E620(); break;
  case 2: sub_0050E7D0(); break;
  case 3: sub_0050EA00(); break;
  }
 }
}

// ============================================================================
// [VERIFIED] AITask_Chicken::vfunc_00 (0x0050ED30, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_Chicken::vfunc_00 (0x0050ED30, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824634[];

class AITask_Chicken
{
public:
    virtual void* vfunc_00();
};

void* AITask_Chicken::vfunc_00()
{
    return DAT_00824634;
}

// ============================================================================
// [VERIFIED] AITask_Chicken::vfunc_01 (0x0050ED40, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_Chicken::vfunc_01 (0x0050ED40, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0050ED60(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_Chicken
{
public:
    virtual void vfunc_00();
    virtual AITask_Chicken* vfunc_01(int a1);
};

AITask_Chicken* AITask_Chicken::vfunc_01(int a1)
{
    sub_0050ED60();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

