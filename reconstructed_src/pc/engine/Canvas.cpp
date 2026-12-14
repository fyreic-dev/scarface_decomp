// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Canvas.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::Canvas::vfunc_00 (0x00458640, 69 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00458640
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00458640.cpp --va 0x00458640 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@Canvas@renderer@@|vfunc_00@Canvas@renderer@' --size 69

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// renderer::Canvas::vfunc_00 (PC 0x00458640, 69 bytes)

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_007376E8[];
extern "C" void __cdecl sub_0043CE70(int);

namespace renderer {

class Canvas
{
public:
    virtual Canvas* vfunc_00(int a1);
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

Canvas* Canvas::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_007376E8;
    Release_01(*(Object**)&(m_Field08));
    Release_01(*(Object**)&(m_Field04));
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

