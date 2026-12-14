// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/DirectionalLight.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DirectionalLight::vfunc_03 (0x00689340, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LOSManager::LOSManagerFlowClient::vfunc_00 (0x000179C0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::DirectionalLight::vfunc_03 (0x00689340, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0076A1CC[];
extern "C" void __cdecl sub_006E9810(int);
extern "C" void __cdecl sub_00688BC0(void);

namespace pure3d {

class DirectionalLight
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DirectionalLight* vfunc_03(int a1);
};

DirectionalLight* DirectionalLight::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076A1CC;
    sub_00688BC0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::DirectionalLight::vfunc_11 (0x006893A0, 174 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: When enabled, builds a parameter block from stored fields and fixed defaults and submits it with the input to the global renderer.
// ============================================================================
// bin: pc
// va: 0x006893A0
// what: When enabled, builds a parameter block from stored fields and fixed defaults and submits it with the input to the global renderer.
// tool: model not recorded
// how: read

// sub_006893A0 — thiscall(void* a1): builds 0x40 struct, virtual slot 45 on global
extern "C" void *DAT_00831684;

struct LocalS {
    char b0; // +0x00
    char pad0[3];
    float f4;  // +0x04
    int f8;    // +0x08
    float fc;  // +0x0c
    float f10; // +0x10
    float f14; // +0x14
    int f18;   // +0x18
    int f1c;   // +0x1c
    int f20;   // +0x20
    float f24; // +0x24
    float f28; // +0x28
    float f2c; // +0x2c
    float f30; // +0x30
    float f34; // +0x34
    float f38; // +0x38
    float f3c; // +0x3c
};

class CG {
  public:
    virtual void dv0();
    virtual void dv1();
    virtual void dv2();
    virtual void dv3();
    virtual void dv4();
    virtual void dv5();
    virtual void dv7();
    virtual void dv6();
    virtual void dv8();
    virtual void dv9();
    virtual void dv10();
    virtual void dv11();
    virtual void dv12();
    virtual void dv13();
    virtual void dv14();
    virtual void dv15();
    virtual void dv16();
    virtual void dv17();
    virtual void dv18();
    virtual void dv19();
    virtual void dv20();
    virtual void dv21();
    virtual void dv22();
    virtual void dv23();
    virtual void dv24();
    virtual void dv25();
    virtual void dv26();
    virtual void dv28();
    virtual void dv27();
    virtual void dv29();
    virtual void dv30();
    virtual void dv31();
    virtual void dv32();
    virtual void dv33();
    virtual void dv34();
    virtual void dv35();
    virtual void dv36();
    virtual void dv38();
    virtual void dv37();
    virtual void dv39();
    virtual void dv40();
    virtual void dv41();
    virtual void dv42();
    virtual void dv43();
    virtual void dv44();
    virtual void slot45(void *a, LocalS *b, void *c);
};

class CHost {
  public:
    char pad0[0xc];
    char fc_flag; // +0x0c
    char cd;      // +0x0d
    char pad1[2];
    int f10; // +0x10
    char pad2[0x10];
    int f24v; // +0x24
    char pad3[0x2c];
    int a54; // +0x54
    int a58; // +0x58
    int a5c; // +0x5c

    void sub_006893A0(void *a1);
};

void CHost::sub_006893A0(void *a1) {
    if (fc_flag == 0)
        return;
    LocalS s;
    char b = *(volatile char *)&cd;
    int x = *(volatile int *)&a54;
    s.b0 = b;
    s.f8 = f10;
    s.f1c = a58;
    s.f18 = x;
    int z = a5c;
    int id = f24v;
    CG *manager = (CG *)DAT_00831684;
    s.fc = 0.0f;
    s.f10 = 0.0f;
    s.f14 = 0.0f;
    s.f24 = 1.0f;
    s.f28 = 0.0f;
    s.f2c = 0.0f;
    s.f30 = 0.0f;
    s.f34 = 0.0f;
    s.f38 = 0.0f;
    s.f3c = 10000000.0f;
    s.f4 = 0.0f;
    s.f20 = z;
    manager->slot45((void *)id, &s, a1);
}

