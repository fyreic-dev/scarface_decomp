// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Stamina.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] Stamina::vfunc_00 (0x0056E0A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// Stamina::vfunc_00 (0x0056E0A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00825F64[];

class Stamina
{
public:
    virtual void* vfunc_00();
};

void* Stamina::vfunc_00()
{
    return DAT_00825F64;
}

// ============================================================================
// [VERIFIED] Stamina::vfunc_08 (0x0056E630, 167 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Raises or lowers a stored float using elapsed time and a queried scale, then clamps it between zero and the stored maximum.
// ============================================================================
// bin: pc
// va: 0x0056E630
// what: Raises or lowers a stored float using elapsed time and a queried scale, then clamps it between zero and the stored maximum.
// tool: gpt-6.1-sol
// how: read

struct Obj_0056E630
{
    float sub_00430590();
    bool sub_00573140();
};

extern "C" float DAT_0072F994;
extern "C" Obj_0056E630* DAT_00825A78;
extern "C" Obj_0056E630* __stdcall sub_00430570(int, int);

struct Arg_0056E630
{
    char m_pad00[0xc];
    float m_Field0C;
};

class Class_0056E630
{
public:
    void sub_0056E630(Arg_0056E630* a1);
    char m_pad00[0x30];
    float m_Field30;
    float m_Field34;
    float m_Field38;
};

void Class_0056E630::sub_0056E630(Arg_0056E630* a1)
{
    Obj_0056E630* g = DAT_00825A78;
    if (!g)
        return;
    float value = sub_00430570(0x4d, 0)->sub_00430590();
    if (g->sub_00573140()) {
        m_Field30 = m_Field30 - (a1->m_Field0C / value);
    } else {
        m_Field30 = m_Field38 * a1->m_Field0C * value + m_Field30;
    }
    float f;
    if(m_Field30>=DAT_0072F994 && m_Field30<=m_Field34)f=m_Field30;
    else if(m_Field30>m_Field34)f=m_Field34;
    else f=DAT_0072F994;
    m_Field30=f;
}

