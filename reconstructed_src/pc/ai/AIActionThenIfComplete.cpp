// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, ai/AIActionThenIfComplete.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIActionThenIfComplete::vfunc_05 (0x0052B330, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AIActionThenIfComplete::vfunc_05 (0x0011F6F0), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionThenIfComplete::vfunc_05 (0x0052B330, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AIActionThenIfComplete
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    char m_pad04[0xC];
    unsigned char m_Field10; // +0x10
};

void AIActionThenIfComplete::vfunc_05()
{
    m_Field10 &= 254;
}

// ============================================================================
// [VERIFIED] AIActionThenIfComplete::vfunc_01 (0x0052BAC0, 63 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries a first handler for a status, latching a done flag when it reports two, then returns the second handler's value.
// ============================================================================
// bin: pc
// va: 0x0052BAC0
// what: Queries a first handler for a status, latching a done flag when it reports two, then returns the second handler's value.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
struct Field08 {
    virtual void vfunc_00();
    virtual int vfunc_01();
    void sub_00529510();
};

struct Field0C {
    virtual void vfunc_00();
    virtual int vfunc_01();
};

class Class_0052BAC0 {
  public:
    int sub_0052BAC0();
    char m_pad00[0x8];
    Field08 *m_Field08; // +0x08
    Field0C *m_Field0C; // +0x0C
    unsigned char m_Field10; // +0x10
};

int Class_0052BAC0::sub_0052BAC0() {
    int result = 1;

    if (!(m_Field10 & 1)) {
        result = m_Field08->vfunc_01();
        if (result == 2) {
            m_Field10 |= 1;
            m_Field08->sub_00529510();
        }
    }
    if (m_Field10 & 1) {
        return m_Field0C->vfunc_01();
    }
    return result;
}

// ============================================================================
// [VERIFIED] AIActionThenIfComplete::vfunc_03 (0x0052BB00, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably returns a state code for this object, advancing it through a handshake and reporting the final status.
// ============================================================================
// bin: pc
// va: 0x0052BB00
// what: Probably returns a state code for this object, advancing it through a handshake and reporting the final status.
// how: read
// tool: claude-haiku
class Vt_0052BB00
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};

extern "C" void __fastcall sub_00529510(int);
extern "C" int __fastcall sub_00529520(int);

class Class_0052BB00
{
public:
    int sub_0052BB00();
    char m_pad00[0x8];
    int m_Field08;
    Vt_0052BB00* m_Field0C;
    unsigned char m_Field10;
};

int Class_0052BB00::sub_0052BB00()
{
    int r = 1;
    if (!(m_Field10 & 1)) {
        r = sub_00529520(m_Field08);
        if (r == 2) {
            m_Field10 |= 1;
            sub_00529510(m_Field08);
            r = m_Field0C->vfunc_01();
        }
    }
    if ((m_Field10 & 1) && r == 1) {
        return sub_00529520((int)m_Field0C);
    }
    return r;
}

// ============================================================================
// [VERIFIED] AIActionThenIfComplete::vfunc_00 (0x0052BCC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AIActionThenIfComplete::vfunc_00 (0x0052BCC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0052B340(void);
extern "C" void __cdecl sub_0043CE70(int);

class AIActionThenIfComplete
{
public:
    virtual AIActionThenIfComplete* vfunc_00(int a1);
};

AIActionThenIfComplete* AIActionThenIfComplete::vfunc_00(int a1)
{
    sub_0052B340();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

