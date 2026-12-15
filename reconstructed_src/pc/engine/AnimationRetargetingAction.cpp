// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AnimationRetargetingAction.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AnimationRetargetingAction::vfunc_08 (0x00416B20, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00416B20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00416B20.cpp --va 0x00416B20 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@AnimationRetargetingAction@@|vfunc_08@AnimationRetargetingAction@' --size 41

// unit: same source as xb 0x000E2BA0 (AnimationRetargetingAction::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// AnimationRetargetingAction::vfunc_08 (0x000E2BA0, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field0C
{
    void sub_00402E60(int);
    int sub_004049E0(int);
};

class AnimationRetargetingAction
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
    char m_pad04[0x8];
    Field0C* m_Field0C; // +0x0C
    char m_pad10[0x2C];
    int m_Field3C; // +0x3C
    char m_pad40[0x20];
    int m_Field60; // +0x60
    char m_pad64[0x9];
    bool m_Field6D; // +0x6D
    char m_pad6E[0x1];
    bool m_Field6F; // +0x6F
};

void AnimationRetargetingAction::vfunc_08()
{
    int value;

    value = m_Field6D;
    if ((unsigned char)value) {
        value = (int)(&m_Field3C);
        m_Field0C->sub_00402E60((int)(&m_Field3C));
    }
    value = m_Field6F;
    if ((unsigned char)value) {
        value = m_Field0C->sub_004049E0((int)(&m_Field60));
    }
}

// ============================================================================
// [VERIFIED] AnimationRetargetingAction::vfunc_03 (0x00417510, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationRetargetingAction::vfunc_03 (0x00417510, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00416DD0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AnimationRetargetingAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual AnimationRetargetingAction* vfunc_03(int a1);
};

AnimationRetargetingAction* AnimationRetargetingAction::vfunc_03(int a1)
{
    sub_00416DD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AnimationRetargetingAction::vfunc_07 (0x004179D0, 213 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably checks whether a target is reachable and records success after testing its position.
// ============================================================================
// bin: pc
// va: 0x004179D0
// what: Probably checks whether a target is reachable and records success after testing its position.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004179D0.cpp --va 0x004179D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@AnimationRetargetingAction@@|vfunc_07@AnimationRetargetingAction@' --size 213

struct Vec3{int x,y,z;};
extern "C" float DAT_0072F994;

struct IFace_004179D0
{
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
    virtual void v14();
    virtual void v12();
    virtual void v13();
    virtual void v16();
    virtual void v15();
    virtual void v19();
    virtual void v18();
    virtual void v20();
    virtual void v17();
    virtual void v21();
    virtual void v22();
    virtual float v23();
    virtual void v24(int a);
    virtual float v25();
    virtual void v26(float a);
    virtual bool v27();
};

struct Obj_004152B0 { float sub_004152B0(); };
struct Obj_0041C180 { float sub_0041C180(); };
struct Obj_0065EF30 { bool sub_0065EF30(); };

class Class_004179D0
{
public:
    bool sub_004179D0(int a1);
    bool sub_00416E30();
    bool sub_00417920(Vec3* v);
    char m_pad00[0xC];
    int m_0c;
    unsigned long m_10;
    
    char m_pad14[8];
    long m_1c;
    char m_pad20[0x50];
    unsigned char m_70;
};

struct Unk_004179D0_2
{
    char pad_00[0x90]; /* off 0x0 */
    Vec3 unk90;        /* off 0x90 */
};

bool Class_004179D0::sub_004179D0(int a1)
{

    float f, k;

    f = ((IFace_004179D0*)m_10)->v23();
    if (f < DAT_0072F994) ((IFace_004179D0*)m_10)->v24(0);
    f = ((IFace_004179D0*)m_10)->v25();
    if (f < DAT_0072F994) {
        ((IFace_004179D0*)m_10)->v26(((Obj_004152B0*)m_1c)->sub_004152B0());
    }
    IFace_004179D0*obj=(IFace_004179D0*)m_10;
    k=((Obj_0041C180*)m_1c)->sub_0041C180();
    if (obj->v23() > k) return true;
    if (!sub_00416E30()) return false;
    Unk_004179D0_2* ptr = (Unk_004179D0_2*)m_0c;
    Vec3 v = ptr->unk90;
    if (!sub_00417920(&v)) return false;
    if (((Obj_0065EF30*)m_10)->sub_0065EF30()) return false;
    m_70 = 1;
    return true;
}

// ============================================================================
// [VERIFIED] AnimationRetargetingAction::vfunc_12 (0x00417AB0, 551 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances the controller's position and rotation over the active interval, returning false if the position check fails.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00417AB0.cpp --va 0x00417AB0 --bin pc --match sub_00417AB0@Self
// bin: pc
// what: Advances the controller's position and rotation over the active interval, returning false if the position check fails.
// va: 0x00417AB0
// tool: gpt-6.1-sol
// how: read

struct Vec {
 float x,y,z;
 Vec(){} Vec(float a,float b,float c):x(a),y(b),z(c){}
 Vec operator*(const volatile float& f) const {return Vec(f*x,f*y,f*z);}
 Vec operator+(const Vec& b) const {return Vec(x+b.x,y+b.y,z+b.z);}
};
struct Mat {float m[16];void sub_006616D0(const Vec&,float);static void __stdcall sub_006614D0(const Mat&,const Mat&);};
extern "C" {extern Mat DAT_007F1BF0;extern float DAT_0072F994;}
struct Actor { 
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual float begin();virtual void v24();virtual float end();
 int sub_0041EF40();int sub_0055EFB0();bool sub_0041C0F0();
};
struct Controller {char p[0x40];Vec pos;Mat mat;float sub_0041C180();float sub_004151A0(); Mat getMat() const {return mat;}};
struct Owner {char p[0x90];Vec pos;};
struct Self {
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7(void*);
 char p4[8];Owner*owner;Actor*actor;int flag;int p18;Controller*controller;float rate;Vec velocity;char p30[0x24];Vec axis;char p60[12];bool move;bool p6d;bool rotate;bool p6f;bool done;
 bool sub_00417920(Vec*);
 bool sub_00417AB0(void*);
};
bool Self::sub_00417AB0(void* arg) {
 Actor* a=actor;
 float first=controller->sub_0041C180();
 if(a->begin()<=first&&!done) v7(arg);
 float end=controller->sub_0041C180();
 float begin=controller->sub_004151A0();
 float lo=actor->begin()>begin?actor->begin():begin;
 float delta=(actor->end()<end?actor->end():end)-lo;
 int kind=actor->sub_0041EF40();
 int mode=actor->sub_0055EFB0();
 if((flag||mode==2||mode==3||kind==5||kind==6)&&delta>DAT_0072F994) {
  Vec pos=owner->pos;
  if(actor->sub_0041C0F0()&&!sub_00417920(&pos)) return false;
  if(move) {
   double x=delta*velocity.x;
   double y=delta*velocity.y;
   Vec offset; offset.z=delta*velocity.z;
   if(kind!=6) { Vec base=controller->pos; x=base.x+x; y=base.y+y; offset.z=base.z+offset.z; }
   Vec& out=controller->pos; out.x=x; out.y=y; out.z=offset.z;
  }
  if(rotate) {
   Mat mat=DAT_007F1BF0;
   if(mode!=3) mat=controller->getMat();
   Mat rot=DAT_007F1BF0;
   rot.sub_006616D0(axis,delta*rate);
   mat.sub_006614D0(mat,rot);
   controller->mat=mat;
  }
 }
 return true;
}

// ============================================================================
// [VERIFIED] AnimationRetargetingAction::vfunc_15 (0x0067DD30, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0067DD30.cpp --va 0x0067DD30 --bin pc --match 'vfunc_15@AnimationRetargetingAction@@|vfunc_15@AnimationRetargetingAction@'
// bin: pc
// va: 0x0067DD30
// unit: byte twin of xb 0x000E2BD0 (AnimationRetargetingAction::vfunc_15): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as ExitConditionAction::vfunc_14 (Proto 0x00210F80), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationRetargetingAction::vfunc_15 (Proto 0x000E2BD0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AnimationRetargetingAction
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
    virtual int vfunc_15(int a1);
    char m_pad04[0x18];
    int m_Field1C; // +0x1C
};

int AnimationRetargetingAction::vfunc_15(int a1)
{
    m_Field1C = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] AnimationRetargetingAction::vfunc_14 (0x006E7EA0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// AnimationRetargetingAction::vfunc_14 (PC 0x006E7EA0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AnimationRetargetingAction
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
    virtual int vfunc_14();
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int AnimationRetargetingAction::vfunc_14()
{
    return m_Field10;
}

