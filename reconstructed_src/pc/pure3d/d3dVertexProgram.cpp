// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dVertexProgram.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dVertexProgram::vfunc_00 (0x00656BB0, 10 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores the first argument into a vertex program object and returns it.
// ============================================================================
// bin: pc
// va: 0x00656BB0
// what: Stores the first argument into a vertex program object and returns it.
// tool: GPT-6 Astra for fyreic

// pure3d::d3dVertexProgram::vfunc_00 (PC 0x00656BB0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dVertexProgram
{
public:
    virtual int vfunc_00(int a1, int a2);
    char m_pad04[0x14];
    int m_Field18; // +0x18
};

int d3dVertexProgram::vfunc_00(int a1, int a2)
{
    m_Field18 = a1;
    return a1;
}

}

