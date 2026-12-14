// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionTriggerDialogue.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionTriggerDialogue::vfunc_02 (0x0052C7E0, 136 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates a linked object with the local field and a copied global handle, saves that handle and conditionally runs a timer update.
// ============================================================================
// bin: pc
// va: 0x0052C7E0
// what: Updates a linked object with the local field and a copied global handle, saves that handle and conditionally runs a timer update.
// tool: gpt-6.1-sol
// how: read

struct Field34
{
    void sub_00571F50(int);
    void sub_0057C4B0(int, int);
    void sub_0057C500();
};

struct Field38
{
    char pad[2];
    void sub_0052C2B0(int);
};



struct Class_0052C290
{
    short v;
    ~Class_0052C290();
};

Class_0052C290 __cdecl sub_00529C40();
class Class_0052C7E0
{
public:
    void sub_0052C7E0();
    char m_pad00[0x8];
    int m_Field08;
    char m_pad0C[0x28];
    Field34* m_Field34;
    Field38 m_Field38;
    bool m_Field3A;
};

void Class_0052C7E0::sub_0052C7E0()
{
    m_Field34->sub_00571F50((int)(&m_Field08));
    Class_0052C290 local=sub_00529C40();
    m_Field34->sub_0057C4B0((int)(&local), 2000);
    m_Field38.sub_0052C2B0((int)(&local));
    if (m_Field3A) {
        m_Field34->sub_0057C500();
    }
}

// ============================================================================
// [VERIFIED] AIActionTriggerDialogue::vfunc_00 (0x0052CFA0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionTriggerDialogue::vfunc_00 (0x0052CFA0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052C770(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionTriggerDialogue
{
public:
    virtual AIActionTriggerDialogue* vfunc_00(int a1);
};

AIActionTriggerDialogue* AIActionTriggerDialogue::vfunc_00(int a1)
{
    sub_0052C770();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

