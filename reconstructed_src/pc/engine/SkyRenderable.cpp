// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/SkyRenderable.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::SkyRenderable::vfunc_10 (0x00477450, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably runs a fixed routine if a global flag is set, otherwise calls one of the object's virtual methods.
// ============================================================================
// bin: pc
// va: 0x00477450
// what: Probably runs a fixed routine if a global flag is set, otherwise calls one of the object's virtual methods.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00477450.cpp --va 0x00477450 --bin pc --match 'sub_00477450'
// bin: pc
// va: 0x00477450
// unit: byte twin of xb 0x0005B990 (sub_0005B990): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00477450 (0x0005B990, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool DAT_007C0C60;
extern "C" void __cdecl sub_004740F0(void);

class Class_00477450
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
    void sub_00477450();
};

void Class_00477450::sub_00477450()
{
    if (DAT_007C0C60) {
        sub_004740F0();
        return;
    }
    vfunc_14();
}

// ============================================================================
// [VERIFIED] renderer::SkyRenderable::vfunc_03 (0x004774E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::SkyRenderable::vfunc_03 (0x004774E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00477470(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class SkyRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual SkyRenderable* vfunc_03(int a1);
};

SkyRenderable* SkyRenderable::vfunc_03(int a1)
{
    sub_00477470();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::SkyRenderable::vfunc_09 (0x00477500, 344 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates inactivity counters and periodically rescales and refreshes linked tracks, resetting the delay during blocked states.
// ============================================================================
// bin: pc
// va: 0x00477500
// what: Updates inactivity counters and periodically rescales and refreshes linked tracks, resetting the delay during blocked states.
// tool: gpt-6.1-sol
// how: read

struct Track {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(int a, int b);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual float v13();
    virtual void v14(float f);
    char pad[9];
    unsigned char flag;
};

struct Obj1 { char p0[0x24]; Track** beg; Track** end; };
struct Obj2 { char p0[0x48]; Obj1* b; };
struct Arg { int pad; unsigned int n; };

struct Ctl {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14();
    char p0[0x84 - 4];
    Obj2* o;
    char p1[0x8c - 0x88];
    unsigned int counter;
    unsigned int timer;
    int last;
    void sub_00477500(Arg* a);
};

struct Timer { char p[0x34]; int time; };
struct S2 { char p[0x90]; unsigned char b; };
struct S3 { char p[0x70]; int v; };

extern "C" {
extern unsigned char DAT_007C0C60;
extern Timer* DAT_0080AC04;
extern S2* DAT_008234F4;
extern S3* DAT_00828900;
extern int DAT_008114EC;
extern float DAT_007310A0;
extern float DAT_00737B00;
}

void Ctl::sub_00477500(Arg* a)
{
    if (!DAT_007C0C60) return;
    int now = DAT_0080AC04->time;
    if ((unsigned int)(now - last) > 10) timer = 1000;
    last = now;
    int i=0;
    if (DAT_008234F4->b == 0 && (DAT_00828900 == 0 || DAT_00828900->v != 2)) {
        unsigned int t = timer;
        if (t > a->n) {
            timer = t - a->n;
            counter = 0;
        } else {
            counter++;
            timer = 0;
        }
    } else {
        timer = 1000;
        counter = 0;
    }
    if (counter % 15u) return;
    float f = (float)(unsigned int)DAT_008114EC * DAT_00737B00;
    Obj1* b = o->b;
    int n = (unsigned short)(b->end - b->beg);
    if (n > 0) {
        for (; i < n; i++) {
            Track* tr = b->beg[(unsigned char)i];
            float value=tr->v13();
            tr->v14((float)(int)(unsigned)value*f);
            tr->flag = 1;
            tr->v8(0, 1);
            tr->flag = 0;
        }
    }
    s14();
}

