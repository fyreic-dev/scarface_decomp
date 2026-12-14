// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionPlayAnimAbstract.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionPlayAnimAbstract::vfunc_09 (0x0052C870, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0052C870.cpp --va 0x0052C870 --bin pc --match 'vfunc_09@AIActionPlayAnimAbstract@@|vfunc_09@AIActionPlayAnimAbstract@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0052C870
// unit: same source as xb 0x00120B70 (AIActionPlayAnimAbstract::vfunc_09): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AIActionPlayAnimAbstract::vfunc_09 (Proto 0x001055D0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionPlayAnimAbstract::vfunc_09 (Proto 0x00120B70, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    int sub_00572250();
};

class AIActionPlayAnimAbstract
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual bool vfunc_09();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

bool AIActionPlayAnimAbstract::vfunc_09()
{
    return m_Field08->sub_00572250() >= m_Field0C;
}

// ============================================================================
// [VERIFIED] AIActionPlayAnimAbstract::vfunc_10 (0x0052C890, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: AI play-animation action: says whether the animation being played is the one it asked for.
// ============================================================================
// bin: pc
// va: 0x0052C890
// what: AI play-animation action: says whether the animation being played is the one it asked for.
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// AIActionPlayAnimAbstract::vfunc_10 (PC 0x0052C890, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    int sub_00572250();
};

class AIActionPlayAnimAbstract
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual bool vfunc_10();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    int m_Field0C; // +0x0C
};

bool AIActionPlayAnimAbstract::vfunc_10()
{
    return m_Field08->sub_00572250() == m_Field0C;
}

// ============================================================================
// [VERIFIED] AIActionPlayAnimAbstract::vfunc_07 (0x0052C8B0, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0052C8B0.cpp --va 0x0052C8B0 --bin pc --match 'vfunc_07@AIActionPlayAnimAbstract@@|vfunc_07@AIActionPlayAnimAbstract@'
// bin: pc
// va: 0x0052C8B0
// unit: byte twin of xb 0x00120BB0 (AIActionPlayAnimAbstract::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AIActionPlayAnimAbstract::vfunc_04 (Proto 0x00105610), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionPlayAnimAbstract::vfunc_07 (Proto 0x00120BB0, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_00574990(int);
};

class AIActionPlayAnimAbstract
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
};

void AIActionPlayAnimAbstract::vfunc_07()
{
    m_Field08->sub_00574990(0);
}

// ============================================================================
// [VERIFIED] AIActionPlayAnimAbstract::vfunc_05 (0x0052CC20, 39 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0052CC20
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0052CC20.cpp --va 0x0052CC20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@AIActionPlayAnimAbstract@@|vfunc_05@AIActionPlayAnimAbstract@' --size 39

struct Field08
{
    int sub_00572250();
};

extern "C" int DAT_007CF5B8;
extern "C" bool __cdecl sub_00401260(void);

class AIActionPlayAnimAbstract
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
};

int AIActionPlayAnimAbstract::vfunc_05()
{
    if (sub_00401260() && m_Field08->sub_00572250() == DAT_007CF5B8) {
        return 1;
    }
    return 0;
}

