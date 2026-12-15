// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MountedWeaponStateProp.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_32 (0x0060D8B0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// MountedWeaponStateProp::vfunc_32 (0x0060D8B0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060BEC0(void);

class MountedWeaponStateProp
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
};

void MountedWeaponStateProp::vfunc_32()
{
    sub_0060BEC0();
}

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_00 (0x0060E230, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MountedWeaponStateProp::vfunc_00 (0x0060E230, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082C808[];

class MountedWeaponStateProp
{
public:
    virtual void* vfunc_00();
};

void* MountedWeaponStateProp::vfunc_00()
{
    return DAT_0082C808;
}

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_04 (0x0060E240, 130 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base setup, creates a helper object on first use, and creates a secondary helper if one is linked.
// ============================================================================
// bin: pc
// va: 0x0060E240
// what: Runs the base setup, creates a helper object on first use, and creates a secondary helper if one is linked.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0060E240.cpp --va 0x0060E240 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@MountedWeaponStateProp@@|vfunc_04@MountedWeaponStateProp@' --size 130

struct Unk_0060E240_2 {
  char pad_00[0xF8]; /* off 0x0 */
  void* unkF8;       /* off 0xf8 */
};

struct Unk_0060E240 {
  char pad_00[0xBC];      /* off 0x0 */
  void* unkBC;            /* off 0xbc */
  char pad_C0[0x90];      /* off 0xc0 */
  Unk_0060E240_2* unk150; /* off 0x150 */
  char pad_154[0x30];     /* off 0x154 */
  void* unk184;           /* off 0x184 */
};

class Base_60E240 {
public:
  void sub_0060DE40(int a1);
  void sub_0061AAF0(void* p);
};

extern "C" void* sub_00444540(void* a, int b);
extern "C" void* sub_007027CC(void* a, int b, char* c, char* d, int e);
extern "C" char DAT_007B8C70[];
extern "C" char DAT_007D04C4[];
extern "C" char DAT_007DCE70[];

class Self_60E240 {
public:
  void sub_0060E240(int a1);
};

void Self_60E240::sub_0060E240(int arg0) {
  Unk_0060E240* self = (Unk_0060E240*)this;
  ((Base_60E240*)this)->sub_0060DE40(arg0);
  if (self->unk150 == 0) {
    void* ptr = self->unkBC;
    void* temp = sub_00444540(ptr, 0);
    Unk_0060E240_2* obj = (Unk_0060E240_2*)sub_007027CC(temp, 0, DAT_007B8C70, DAT_007D04C4, 0);
    self->unk150 = obj;
    ((Base_60E240*)obj)->sub_0061AAF0(this);
  }
  Unk_0060E240_2* subObj = self->unk150;
  void* value = subObj->unkF8;
  if (value) {
    void* temp2 = sub_00444540(value, 0);
    void* result = sub_007027CC(temp2, 0, DAT_007B8C70, DAT_007DCE70, 0);
    self->unk184 = result;
  }
}

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_69 (0x0060E650, 91 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Notifies a routine with the owner's value, then forwards a nonzero result from a linked object to another routine.
// ============================================================================
// bin: pc
// va: 0x0060E650
// what: Notifies a routine with the owner's value, then forwards a nonzero result from a linked object to another routine.
// tool: claude-haiku
#define VV(n) virtual void v##n() {}

extern "C" void sub_004627C0(int a);
extern "C" int sub_00443A00(int a);
extern "C" void sub_00462EF0(int a, int b);

struct Ob_0060E650 {
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6) VV(7) VV(8) VV(9)
    VV(10) VV(11) VV(12) VV(13) VV(14) VV(15) VV(16) VV(17) VV(18) VV(19)
    VV(20) VV(21) VV(22) VV(23) VV(24) VV(25) VV(26) VV(27) VV(28) VV(29)
    VV(30) VV(31) VV(32) VV(33) VV(34) VV(35) VV(36) VV(37) VV(38)
    virtual int v39() { return 0; }
};

struct A_0060E650 {
    char pad0[0xc8];
    int mc8;
};

class Owner_0060E650 {
public:
    void sub_0060E650();
    char pad0[0xc8];
    A_0060E650* m0c8;
    char pad1[0x164 - 0xcc];
    int m164;
};

void Owner_0060E650::sub_0060E650() {
    A_0060E650* a = m0c8;
    if (a != 0) {
        int b = a->mc8;
        if (b != 0) {
            sub_004627C0(b);
            if (sub_00443A00(m164) != 0) {
                Ob_0060E650* o = (Ob_0060E650*)sub_00443A00(m164);
                int r = o->v39();
                if (r != 0) {
                    sub_00462EF0(r, b);
                }
            }
        }
    }
}

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_01 (0x0060F4D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MountedWeaponStateProp::vfunc_01 (0x0060F4D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060E190(void);
extern "C" void __cdecl sub_0043CE70(int);

class MountedWeaponStateProp
{
public:
    virtual void vfunc_00();
    virtual MountedWeaponStateProp* vfunc_01(int a1);
};

MountedWeaponStateProp* MountedWeaponStateProp::vfunc_01(int a1)
{
    sub_0060E190();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_08 (0x0060F4F0, 161 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Extracts and clamps an angle from a transform matrix, scales it to a parameter range and stores it on the resolved target.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060F4F0.cpp --va 0x0060F4F0 --bin pc --match sub_0060F4F0@Class_0060F4F0
// bin: pc
// what: Extracts and clamps an angle from a transform matrix, scales it to a parameter range and stores it on the resolved target.
// va: 0x0060F4F0
// tool: gpt-6.1-sol
// how: read

extern "C" double __cdecl asin(double);
extern "C" float DAT_007DDC20;
extern "C" volatile float DAT_007644EC;
__forceinline float clamp(float v,const float&low,const float&high){if(v>=low && v<=high)return v;return v>high?high:low;}
struct Unk_00443A00{void sub_00572F60(float);};
extern "C" Unk_00443A00* sub_00443A00(int);
struct Mat{float m[16];};
struct Class_0060F4F0{
 char pad_00[0x154]; /* off 0x0 */
 int unk154; /* off 0x154 */
 void sub_0060E560(Mat*);
 void sub_0060F4F0(float);
};
void Class_0060F4F0::sub_0060F4F0(float arg0){
 Mat mat;
 sub_0060E560(&mat);
 float angle=asin(mat.m[9]);
 float low=-DAT_007DDC20;
 angle=clamp(angle,low,DAT_007DDC20);
 float value=(angle/DAT_007DDC20)*DAT_007644EC+DAT_007644EC;
 if(sub_00443A00(unk154)){
  Unk_00443A00*obj=sub_00443A00(unk154);
  obj->sub_00572F60(value);
 }
}

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_71 (0x0060F710, 212 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Returns the stored position or one adjusted using a linked object and transforms.
// ============================================================================
// bin: pc
// va: 0x0060F710
// what: Returns the stored position or one adjusted using a linked object and transforms.
// how: read
// tool: gpt-6.1-sol
extern "C" float DAT_0073EB58;
namespace math { struct Matrix { float m[16]; void sub_006608C0(); }; }
struct Vec3 { float x,y,z; void sub_006606D0(math::Matrix*); };
struct Unk_00443A00 {
 char pad_00[0x64];       /* off 0x0 */
 Vec3 unk64;              /* off 0x64 */
 char pad_70[0x138];      /* off 0x70 */
 unsigned int unk1A8;    /* off 0x1A8 */
};
extern "C" Unk_00443A00* __cdecl sub_00443A00(int);
struct Class_0060F710 {
 char pad_00[0x34];      /* off 0x0 */
 char unk34[0x30];       /* off 0x34 */
 Vec3 unk64;             /* off 0x64 */
 char pad_70[0xE4];      /* off 0x70 */
 int unk154;              /* off 0x154 */
 Vec3 sub_0060DDA0();
 void sub_0060E560(math::Matrix*);
 Vec3 sub_0060F710();
};
Vec3 Class_0060F710::sub_0060F710() {
 Vec3 r=unk64;
 Unk_00443A00* x=sub_00443A00(unk154);
 if(x && ((unsigned char)(x->unk1A8>>6)&1)) {
  r.x=x->unk64.x;
  r.y=x->unk64.y;
  r.z=x->unk64.z;
  r.y=*(volatile float*)&r.y+DAT_0073EB58;
 } else {
  r=sub_0060DDA0();
  math::Matrix m;
  m.sub_006608C0();
  sub_0060E560(&m);
  r.sub_006606D0(&m);
  r.sub_006606D0((math::Matrix*)unk34);
 }
 return r;
}

// ============================================================================
// [VERIFIED] MountedWeaponStateProp::vfunc_72 (0x00610460, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When it has a link, passes its owner and that link to a helper; otherwise runs its default handler with the given value.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00610460.cpp --va 0x00610460 --bin pc --match 'vfunc_72@MountedWeaponStateProp@@|vfunc_72@MountedWeaponStateProp@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00610460
// what: When it has a link, passes its owner and that link to a helper; otherwise runs its default handler with the given value.
// how: twin
// unit: same source as xb 0x001F5C10 (MountedWeaponStateProp::vfunc_72): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

extern "C" int __cdecl sub_00443A00(...);
struct C_001f4f90 { int sub_0060F950(unsigned int, unsigned int); };
extern "C" int __cdecl sub_0060FD30(...);

extern "C" void __fastcall sub_00610460(char* value, int unused, int value2)
{
    int value3;
    int value4;
    int value5;
    if (*(int*)((char*)(int)value + 0x184) != 0) {
        value3 = *(int*)((char*)(int)value + 0x154);
        value4 = (int)sub_00443A00((unsigned int)value3);
        value5 = *(int*)((char*)(int)value + 0x184);
        sub_0060FD30((unsigned int)value4, (unsigned int)(int)value, (unsigned int)value5);
        return;
    }
    ((C_001f4f90*)(int)value)->sub_0060F950((unsigned int)value2, (unsigned int)0);
    return;
}

