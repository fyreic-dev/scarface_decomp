// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/VectorChannel.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::VectorChannel::vfunc_02 (0x0066F6D0, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::VectorChannel::vfunc_02 (Proto 0x002438B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::VectorChannel::vfunc_02 (Proto 0x0066F6D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class VectorChannel
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
};

int VectorChannel::vfunc_02()
{
    return 0x54434556;
}

}

// ============================================================================
// [VERIFIED] pure3d::VectorChannel::vfunc_05 (0x0066F6E0, 230 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Computes the difference between two sampled positions with an additional displacement.
// ============================================================================
// bin: pc
// va: 0x0066F6E0
// what: Computes the difference between two sampled positions with an additional displacement.
// how: read
// tool: gpt-6.1-sol
struct Vec3 { float x, y, z; };

struct Curve {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void eval(float t, Vec3* out);
    int pad04[3];
    int count;
    short* keys;
    void f(float a, float b, Vec3* out);
};

void Curve::f(float a, float b, Vec3* out) {
    Vec3 pa, pb;
    eval(a, &pa);
    eval(b, &pb);
    if (a <= b) {
        out->x = pb.x - pa.x;
        out->y = pb.y - pa.y;
        out->z = pb.z - pa.z;
    } else {
        Vec3 q0, q1;
        eval(0.0f, &q0);
        eval((float)keys[count - 1], &q1);
        Vec3 d;d.x=pb.x-q0.x;d.y=pb.y-q0.y;d.z=pb.z-q0.z;
        out->x=(q1.x-pa.x)+d.x;
        out->y=(q1.y-pa.y)+d.y;
        out->z=(q1.z-pa.z)+d.z;
    }
}

// ============================================================================
// [VERIFIED] pure3d::VectorChannel::vfunc_00 (0x00672860, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::VectorChannel::vfunc_00 (0x00672860, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00670990(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class VectorChannel
{
public:
    virtual VectorChannel* vfunc_00(int a1);
};

VectorChannel* VectorChannel::vfunc_00(int a1)
{
    sub_00670990();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

