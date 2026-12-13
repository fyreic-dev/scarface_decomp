// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ParticleEffectRenderable.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::ParticleEffectRenderable::vfunc_09 (0x00470C30, 117 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably checks a flag and a state, then updates a related object when the conditions match.
// ============================================================================
// bin: pc
// va: 0x00470C30
// what: Probably checks a flag and a state, then updates a related object when the conditions match.
// tool: claude-haiku
extern "C" float DAT_0072F994;

class Obj_00470C30 {
public:
    bool sub_0067C290(int a, int b);
    bool sub_0067C300(int a, int b);
    void sub_0067CBA0(int a, int b);
};

class Class_00470C30 {
public:
    char pad00[0x84];
    int m_84;
    int m_88;
    unsigned char m_8c;
    char pad8d[7];
    float m_94;
    Obj_00470C30* sub_0067BA30();
    void sub_00470C30(int a1);
};

void Class_00470C30::sub_00470C30(int a1) {
    Obj_00470C30* o = sub_0067BA30();
    if (m_8c) {
        if (o->sub_0067C290(m_84, m_88)) {
            if (m_94 == DAT_0072F994) {
                if (!o->sub_0067C300(m_84, m_88))
                    o->sub_0067CBA0(m_84, m_88);
            }
        }
    }
}

// ============================================================================
// [VERIFIED] renderer::ParticleEffectRenderable::vfunc_03 (0x00470EC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::ParticleEffectRenderable::vfunc_03 (0x00470EC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00470E40(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class ParticleEffectRenderable
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ParticleEffectRenderable* vfunc_03(int a1);
};

ParticleEffectRenderable* ParticleEffectRenderable::vfunc_03(int a1)
{
    sub_00470E40();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::ParticleEffectRenderable::vfunc_12 (0x00471250, 113 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores the new value and sends it to the manager with an optional scaled parameter.
// ============================================================================
// bin: pc
// va: 0x00471250
// what: Stores the new value and sends it to the manager with an optional scaled parameter.
// how: read
// tool: claude-haiku
struct M16_00471250 { int v[16]; };

class Sub_00471250
{
public:
    void sub_0067C110(int a, int b, M16_00471250* c);
    void sub_0067C340(int a, int b, int c, float d);
};

class Obj_00471250
{
public:
    Sub_00471250* sub_0067BA30();
    void sub_00470EE0();
    void sub_00471250(M16_00471250* a1);
    char m_pad00[0x14];
    M16_00471250 m_14;
    char m_pad54[0x30];
    int m_84;
    int m_88;
    char m_pad8c[0x4];
    float m_90;
    char m_pad94[0x8];
    float m_9c;
    unsigned char m_a0;
};

void Obj_00471250::sub_00471250(M16_00471250* a1)
{
    Sub_00471250* ebp = sub_0067BA30();
    m_14 = *a1;
    ebp->sub_0067C110(m_84, m_88, a1);
    if (m_a0) {
        sub_00470EE0();
        float p = m_9c * m_90;
        ebp->sub_0067C340(m_84, m_88, 9, p);
    }
}

