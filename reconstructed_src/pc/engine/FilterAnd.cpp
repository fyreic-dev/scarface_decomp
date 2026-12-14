// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FilterAnd.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FilterAnd::vfunc_00 (0x0051F410, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0051F410
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0051F410.cpp --va 0x0051F410 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@FilterAnd@@|vfunc_00@FilterAnd@' --size 49

// unit: byte twin of xb 0x001161F0 (FilterAnd::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FilterAnd::vfunc_00 (0x001161F0, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field04
{
    virtual bool vfunc_00(int);
};

struct Field08
{
    virtual bool vfunc_00(int);
};

class FilterAnd
{
public:
    virtual int vfunc_00(int a1);
    Field04* m_Field04; // +0x04
    Field08* m_Field08; // +0x08
};

int FilterAnd::vfunc_00(int a1)
{
    if (m_Field04->vfunc_00(a1)) {
        if (m_Field08->vfunc_00(a1)) {
            return 1;
        }
    }
    return 0;
}

