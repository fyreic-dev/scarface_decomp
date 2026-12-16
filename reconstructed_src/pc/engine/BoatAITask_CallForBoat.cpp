// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatAITask_CallForBoat.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatAITask_CallForBoat::vfunc_32 (0x0054B150, 8 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BoatAITask_Enemy::vfunc_30 (Proto 0x00121710), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAITask_CallForBoat::vfunc_32 (Proto 0x0054B150, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class BoatAITask_CallForBoat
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
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

void BoatAITask_CallForBoat::vfunc_32()
{
    m_Field20 = 1;
}

// ============================================================================
// [VERIFIED] BoatAITask_CallForBoat::vfunc_00 (0x0054B1A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAITask_CallForBoat::vfunc_00 (0x0054B1A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824E50[];

class BoatAITask_CallForBoat
{
public:
    virtual void* vfunc_00();
};

void* BoatAITask_CallForBoat::vfunc_00()
{
    return DAT_00824E50;
}

// ============================================================================
// [VERIFIED] BoatAITask_CallForBoat::vfunc_31 (0x0054B1B0, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0054B1B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0054B1B0.cpp --va 0x0054B1B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@BoatAITask_CallForBoat@@|vfunc_31@BoatAITask_CallForBoat@' --size 31

// Same machine code as BoatAITask_CallForBoat::vfunc_31 (0x0013C050), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAITask_CallForBoat::vfunc_31 (0x0054B1B0, 31 bytes)

struct Unk_0054B1B0 {
    char pad_00[0x74]; /* off 0x0 */
    bool unk74;        /* off 0x74 */
};

extern "C" Unk_0054B1B0 *__cdecl sub_00443A00(int);

class BoatAITask_CallForBoat {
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
    void sub_0054B140();
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
};

void BoatAITask_CallForBoat::vfunc_31() {
    Unk_0054B1B0 *ptr = sub_00443A00(m_Field2C);

    if (ptr) {
        ptr->unk74 = false;
    }
    sub_0054B140();
}

// ============================================================================
// [VERIFIED] BoatAITask_CallForBoat::vfunc_33 (0x0054B1D0, 358 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: While enabled, sets a horizontal destination and direction at speed 35 when beyond a target radius, or sets speed to zero.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0054B1D0.cpp --va 0x0054B1D0 --bin pc --match sub_0054B1D0@Self
// bin: pc
// what: While enabled, sets a horizontal destination and direction at speed 35 when beyond a target radius, or sets speed to zero.
// va: 0x0054B1D0
// tool: claude-haiku
// how: read

struct Vec2{float x,z;Vec2(){}Vec2(const float& a,const float& b):x(a),z(b){}};
struct Vec3{float x,y,z;Vec3(){}Vec3(float a,float b,float c):x(a),y(b),z(c){}Vec3 operator-(const Vec3& v)const{return Vec3(x-v.x,y-v.y,z-v.z);}float sub_006605D0();};
struct Range{float* sub_004D0B10();};
struct State{char pad[0x20];int target;char pad24[4];float speed;char p2c[0x30];Vec2 point,dir;char p6c[8];bool set;};
struct Obj{char pad[0x64];Vec3 pos;bool sub_00572E30();Range* sub_00636740();};
extern "C" {Obj* __cdecl sub_00443A00(int);extern unsigned char DAT_007CE06D;extern Obj* DAT_00825A78;extern float DAT_007CE010;}
struct Self{char pad[0x2c];int handle;int p30;Vec2 point,dir;void sub_00438400(int);void sub_0054B1D0(int);};
void Self::sub_0054B1D0(int arg){
 State* state=(State*)sub_00443A00(handle);
 bool moved=false;
 if(DAT_007CE06D){
  if(DAT_00825A78->sub_00572E30()){
   Obj* target=sub_00443A00(state->target);
   Vec3 d=DAT_00825A78->pos-target->pos;
   float len=d.sub_006605D0();
   dir=Vec2(d.x,d.z);
   float radius=DAT_007CE010+*sub_00443A00(state->target)->sub_00636740()->sub_004D0B10();
   if(len>radius){
    register Vec3 p=DAT_00825A78->pos;
    Vec2 scaled(d.x*radius,d.z*radius);
    point=Vec2(p.x-scaled.x,p.z-scaled.z);
    state->point=point;state->dir=dir;state->set=true;state->speed=35.0f;
    moved=true;
   }
  }
  if(!moved) state->speed=0.0f;
 }
 sub_00438400(arg);
}

// ============================================================================
// [VERIFIED] BoatAITask_CallForBoat::vfunc_30 (0x0054BAD0, 77 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Activates the linked object, copies this entry's four settings into it, sets its flag, and sets a fixed value.
// ============================================================================
// bin: pc
// va: 0x0054BAD0
// what: Activates the linked object, copies this entry's four settings into it, sets its flag, and sets a fixed value.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0054BAD0.cpp --va 0x0054BAD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@BoatAITask_CallForBoat@@|vfunc_30@BoatAITask_CallForBoat@' --size 77

struct Object {
    void sub_00548970(int);
    char m_pad00[0x28];
    float m_Field28; // +0x28
    char m_pad2C[0x30];
    int m_Field5C; // +0x5C
    int m_Field60; // +0x60
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    char m_pad6C[0x8];
    bool m_Field74; // +0x74
};

extern "C" Object *__cdecl sub_00443A00(int);

class Class_0054BAD0 {
  public:
    void sub_0054BAD0();
    void sub_005E1BB0();
    void sub_0054B340();
    char m_pad00[0x2C];
    int m_Field2C; // +0x2C
    char m_pad30[0x4];
    int m_Field34; // +0x34
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    int m_Field40; // +0x40
};

void Class_0054BAD0::sub_0054BAD0() {
    sub_005E1BB0();
    Object *ptr = sub_00443A00(m_Field2C);
    sub_0054B340();
    ptr->sub_00548970(1);
    ptr->m_Field5C = m_Field34;
    ptr->m_Field60 = m_Field38;
    ptr->m_Field64 = m_Field3C;
    ptr->m_Field68 = m_Field40;
    ptr->m_Field74 = true;
    ptr->m_Field28 = 35.0f;
}

