// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/QuaternionChannel.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::QuaternionChannel::vfunc_03 (0x0066FC70, 60 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Reads one entry from two tables: a short converted to a float and a four-value record copied out.
// ============================================================================
// bin: pc
// va: 0x0066FC70
// what: Reads one entry from two tables: a short converted to a float and a four-value record copied out.
// tool: claude-haiku
struct Ent { int a; int b; int c; int d; };

struct T {
    char p0[0x14];
    short* f14;
    Ent* f18;
    void sub_0066FC70(int idx, float* f, Ent* out) throw(...);
};

void T::sub_0066FC70(int idx, float* f, Ent* out) throw(...)
{
    short v = f14[idx];
    *f = (float)v;
    Ent* e = f18 + idx;
    *out = *e;
}

// ============================================================================
// [VERIFIED] pure3d::QuaternionChannel::vfunc_04 (0x00671ED0, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00671ED0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00671ED0.cpp --va 0x00671ED0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@QuaternionChannel@pure3d@@|vfunc_04@QuaternionChannel@pure3d@' --size 42

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_00671ED0 (PC 0x00671ED0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_006626E0(int);
};

class Class_00671ED0 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int, int, int);
    void sub_00671ED0(int arg0, int arg1, int arg2);
};

void Class_00671ED0::sub_00671ED0(int arg0, int arg1, int arg2) {
    char scratch[16];

    vfunc_03(arg0, arg1, (int)(&scratch));
    ((Object *)(int)(&scratch))->sub_006626E0(arg2);
}

// ============================================================================
// [VERIFIED] pure3d::QuaternionChannel::vfunc_06 (0x00672230, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::QuaternionChannel::vfunc_06 (Proto 0x00246830), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00672230
// what: Reads the rotation at the given time from the channel and turns it into a matrix.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05(int, int);
};

struct C_006626e0 { int sub_006626E0(unsigned int); };

extern "C" void __fastcall sub_00672230(char* value, int unused, int value2, int value3)
{
    int v_l16[4];
    ((VObject*)(int)value)->Unk_05(value2, (int)&v_l16);
    ((C_006626e0*)(int)&v_l16)->sub_006626E0((unsigned int)value3);
    return;
}

// ============================================================================
// [VERIFIED] pure3d::QuaternionChannel::vfunc_00 (0x00672900, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::QuaternionChannel::vfunc_00 (0x00672900, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00670DE0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class QuaternionChannel
{
public:
    virtual QuaternionChannel* vfunc_00(int a1);
};

QuaternionChannel* QuaternionChannel::vfunc_00(int a1)
{
    sub_00670DE0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

