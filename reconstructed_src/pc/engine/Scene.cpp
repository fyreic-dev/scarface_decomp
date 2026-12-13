// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Scene.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 5 functions matched (60.00%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_02 (0x00468B20, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Finds a pointer in the array, releases it and clears its slot.
// ============================================================================
// bin: pc
// va: 0x00468B20
// what: Finds a pointer in the array, releases it and clears its slot.
// how: read
// tool: gpt-6.1-sol
// verify: python portal/verify.py reports/to_submit/pc_00468B20.cpp --va 0x00468B20 --bin pc --match 'sub_00468B20'
// unit: byte twin of xb 0x0004D770 (sub_0004D770): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00468B20 (0x0004D770, 94 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

struct Unk_00468B20_2 {
    int unk00; /* off 0x0 */
};

class Class_00468B20 {
  public:
    char m_pad00[0x4];
    void sub_00468B20(int a1);
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

void Class_00468B20::sub_00468B20(int a1) {
    int count, index, base, entry, value;

    index = (int)this;
    count = m_Field08;
    count -= m_Field04;
    index = 0;
    count >>= 2;
    if (0 >= count)
        goto L_5A;
    value = a1;
    base = *(volatile int *)&m_Field04;
    entry = base;
L_20:
    if (((Unk_00468B20_2 *)entry)->unk00 != value) {
        index++;
        entry += 4;
        if (index < count)
            goto L_20;
        return;
    }
    value = index * 4;
    index = ((Unk_00468B20_2 *)(base + value))->unk00;
    if (index) {
        ((Object *)index)->vfunc_01();
        ((Unk_00468B20_2 *)(base + value))->unk00 = 0;
    }
    index = m_Field04;
    ((Unk_00468B20_2 *)(value + index))->unk00 = 0;
L_5A:;
}

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_04 (0x00468C00, 79 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00468C00.cpp --va 0x00468C00 --bin pc --match 'vfunc_04@Scene@renderer@@|vfunc_04@Scene@renderer@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00468C00
// unit: same source as xb 0x0004D700 (renderer::Scene::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// renderer::Scene::vfunc_04 (0x0004D700, 79 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int);
};

namespace renderer {

class Scene
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    int m_Field04; // +0x04
    int m_Field08; // +0x08
    char m_pad0C[0x4];
    bool m_Field10; // +0x10
    char m_pad11[0x7];
    int m_Field18; // +0x18
};

void Scene::vfunc_04(int a1)
{
    int r_ebp, r_ebx, r_esi, t1;

    if (!m_Field10) goto L_4B;
    r_esi = m_Field08;
    r_esi -= m_Field04;
    r_esi >>= 2;
    r_ebp = 0;
    if (r_esi <= 0) goto L_49;
    r_ebx = a1;
L_22:
    t1 = *(int*)(m_Field04 + (r_ebp * 4));
    if (*(int*)(m_Field04 + (r_ebp * 4))) {
        if (!(*(unsigned char*)(t1 + 128) & 16)) goto L_43;
        if (!(m_Field18 & *(int*)(t1 + 84))) goto L_43;
        ((Object*)t1)->vfunc_09(r_ebx);
    }
L_43:
    r_ebp += 1;
    if (r_ebp < r_esi) goto L_22;
L_49:
L_4B:
    ;
}

}

// ============================================================================
// [VERIFIED] renderer::Scene::vfunc_00 (0x00468F70, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::Scene::vfunc_00 (0x00468F70, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00468DD0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace renderer {

class Scene
{
public:
    virtual Scene* vfunc_00(int a1);
};

Scene* Scene::vfunc_00(int a1)
{
    sub_00468DD0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

