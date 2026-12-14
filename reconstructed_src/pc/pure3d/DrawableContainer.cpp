// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/DrawableContainer.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::DrawableContainer::vfunc_08 (0x006833C0, 111 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes both arguments to every nonnull object across the nested lists.
// ============================================================================
// bin: pc
// va: 0x006833C0
// what: Passes both arguments to every nonnull object across the nested lists.
// tool: gpt-6.1-sol
// how: read

class VB6833 {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08(int a, int b);
};

struct Ent6833 {
    int m_00;
    VB6833** m_04;
    VB6833** m_08;
};

class Obj6833C0 {
public:
    char m_pad00[0x44];
    Ent6833* m_44;
    Ent6833* m_48;
    void sub_006833C0(int a1, int a2);
};

void Obj6833C0::sub_006833C0(int a1, int a2) {
    int cnt=((int)m_48-(int)m_44)>>4;
    if(cnt!=0){
    int off=0;
    for(;cnt!=0;cnt--) {
        Ent6833* e = (Ent6833*)((char*)m_44 + off);
        int m = ((int)e->m_08 - (int)e->m_04) >> 2;
        for (unsigned int i = 0; i < (unsigned int)m; i++) {
            VB6833* o = (VB6833*)e->m_04[i];
            if (o) o->v08(a1, a2);
        }
        off += 0x10;
    }
    }
}

// ============================================================================
// [VERIFIED] pure3d::DrawableContainer::vfunc_03 (0x00683D80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::DrawableContainer::vfunc_03 (0x00683D80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00683D30(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class DrawableContainer
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual DrawableContainer* vfunc_03(int a1);
};

DrawableContainer* DrawableContainer::vfunc_03(int a1)
{
    sub_00683D30();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

