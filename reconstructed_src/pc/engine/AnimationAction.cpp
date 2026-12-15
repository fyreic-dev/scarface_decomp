// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AnimationAction.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 7 functions matched (57.14%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AnimationAction::vfunc_11 (0x00415230, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AnimationAction::vfunc_10 (Proto 0x000CF390), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationAction::vfunc_11 (Proto 0x00415230, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AnimationAction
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
    virtual bool vfunc_11();
    char m_pad04[0x24];
    bool m_Field28; // +0x28
};

bool AnimationAction::vfunc_11()
{
    return m_Field28;
}

// ============================================================================
// [VERIFIED] AnimationAction::vfunc_10 (0x00415340, 108 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Limits the supplied value, sends it to two linked objects, and stores the result.
// ============================================================================
// bin: pc
// va: 0x00415340
// what: Limits the supplied value, sends it to two linked objects, and stores the result.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_00763ffc;
extern "C" float DAT_0072f994;

class Obj {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual Obj* s12();
    virtual void s13();
    virtual void s14(int v);
};

class Foo {
public:
    void fn(float x);
};

struct Unk_00415340_1C {
    char pad_00[0xc];  /* off 0x0 */
    float unkC;        /* off 0xc */
};

struct Unk_00415340 {
    char pad_00[0x1c]; /* off 0x0 */
    void *field_1C;    /* off 0x1c */
    void *field_20;    /* off 0x20 */
    void *field_24;    /* off 0x24 */
    char pad_28[0x10]; /* off 0x28 */
    float unk38;       /* off 0x38 */
};

void Foo::fn(float x)
{
    Unk_00415340 *self = (Unk_00415340 *)this;
    Unk_00415340_1C *p = (Unk_00415340_1C *)self->field_1C;
    float v = p->unkC - DAT_00763ffc;
    if (x < DAT_0072f994)
        x = v;
    else if (x > v)
        x = v;
    else *(volatile int*)&x=*(int*)&x;
    Obj* a = (Obj *)self->field_24;
    Obj* r = a->s12();
    int xb = *(int*)&x;
    r->s14(xb);
    Obj* b = (Obj *)self->field_20;
    r = b->s12();
    r->s14(xb);
    self->unk38 = x;
}

// ============================================================================
// [VERIFIED] AnimationAction::vfunc_07 (0x004161E0, 548 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Resolves a resource and owner handle, validates linked state and prepares transforms and flags, returning false when a prerequisite fails.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004161E0.cpp --va 0x004161E0 --bin pc --match sub_004161E0@Obj
// bin: pc
// what: Resolves a resource and owner handle, validates linked state and prepares transforms and flags, returning false when a prerequisite fails.
// va: 0x004161E0
// tool: gpt-6.1-sol
// how: read

struct Quat {float x,y,z,w;Quat():x(0),y(0),z(0),w(1){} __forceinline bool isIdentity(){return x==0&&y==0&&z==0&&w==1;}};
namespace math {struct Matrix {float m[16];void sub_006608C0();void sub_00660960(const Quat&);void sub_006618C0();};}
struct Source {virtual void dummy0();
virtual void dummy1();
virtual void dummy2();
virtual void dummy3();
virtual void dummy4();
virtual void dummy5();
virtual void dummy6();
virtual void dummy7();
virtual void dummy8();
virtual void dummy9();
virtual void dummy10();
virtual void dummy11();
virtual void dummy12();
virtual void dummy13();
virtual void dummy14();
virtual void dummy15();
virtual void dummy16();
virtual void dummy17();
virtual void dummy18();
virtual void dummy19();
virtual void dummy20();
virtual void dummy21();
virtual void dummy22();
virtual void dummy23();
virtual void dummy24();
virtual void dummy25();
virtual void dummy26();
virtual int get6c();
int sub_004E6DA0();int sub_0041BCD0();float sub_00692850();};
struct Child {char pad[12];int c;int d;};
struct Model {char p0[12];Child*child;char p10[541];unsigned char flags22d,flags22e;
 void*sub_0040D400(int);
 int sub_0040B1D0();bool sub_0040B810();void sub_0040B1C0();void sub_0040AA50();void sub_0040B030(int);void sub_0040AA80();
 __forceinline int getD(){int r=0;if(child)r=child->d;return r;}
 __forceinline int getC(){int r=0;if(child)r=child->c;return r;}
};
struct Manager {char pad[80];void*ptr;};
extern "C" void*sub_00443A00(int);
extern "C" int DAT_007CF5B8;
extern "C" void sub_004147A0(void**,void*);
extern "C" float DAT_0072F994;
struct Obj {char p0[8];Source*source;int id;int p10;Manager*manager;Model*model;void*resource;int d,c;char p28[2];unsigned char flag;char p2b[33];math::Matrix matrix,copy;int state;
 bool sub_00415480();void sub_00415BB0(int);void sub_00415310(int,float,Quat&);bool sub_004161E0(int);
};
bool Obj::sub_004161E0(int) {
 if(!model || !sub_00443A00(id))return false;
 void*r=model->sub_0040D400(source->sub_004E6DA0());
 if(!r)return false;
 if(model->sub_0040B1D0()>=DAT_007CF5B8 && !model->sub_0040B810())model->sub_0040B1C0();
 if(state==3) {
 void*p=manager->ptr;
 if(sub_00443A00(id)==p)return false;
 if(model)model->sub_0040AA50();
 }
 if(state==2){flag=1;model->flags22d|=128;state=0;}
 sub_004147A0(&resource,r);
 d=model->getD();c=model->getC();
 if(!d && !c)return false;
 if(!sub_00415480())return false;
 sub_00415BB0(source->get6c());
 model->sub_0040B030(source->sub_0041BCD0());
 model->sub_0040AA50();
 if(!state)model->sub_0040AA80();
 if(source->sub_00692850()>DAT_0072F994) {
 matrix.sub_006608C0();
 Quat q;
 sub_00415310(0,source->sub_00692850(),q);
 if(!q.isIdentity())matrix.sub_00660960(q);
 matrix.sub_006618C0();
 copy=matrix;
 }
 model->flags22e &=~4;
 return true;
}

// ============================================================================
// [VERIFIED] AnimationAction::vfunc_03 (0x00416480, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AnimationAction::vfunc_03 (0x00416480, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00416150(void);
extern "C" void __cdecl sub_0043CE70(int);

class AnimationAction
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual AnimationAction* vfunc_03(int a1);
};

AnimationAction* AnimationAction::vfunc_03(int a1)
{
    sub_00416150();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

