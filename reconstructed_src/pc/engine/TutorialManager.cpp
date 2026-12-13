// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TutorialManager.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TutorialManager::vfunc_00 (0x004F7800, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TutorialManager::vfunc_00 (0x004F7800, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004F7220(void);
extern "C" void __cdecl sub_0043CE70(int);

class TutorialManager
{
public:
    virtual TutorialManager* vfunc_00(int a1);
};

TutorialManager* TutorialManager::vfunc_00(int a1)
{
    sub_004F7220();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TutorialManager::vfunc_00 (0x004F7910, 61 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles a specific event once in state six and marks it processed.
// ============================================================================
// bin: pc
// va: 0x004F7910
// what: Handles a specific event once in state six and marks it processed.
// how: read
// tool: claude-haiku
extern "C" void __cdecl sub_0042CAF0(int v);

class Class_004F7910 {
  public:
    void sub_004F7910(int arg0, int *arg1);
    char m_pad00[0x0c];      /* off 0x0 */
    volatile int m_Field0C;  /* off 0xC */
    char m_pad10[0x18];      /* off 0x10 */
    unsigned char m_Field28; /* off 0x28 */
};

void Class_004F7910::sub_004F7910(int arg0, int *arg1) {
    if (arg0 != 0xe2)
        return;
    if (arg1[2] != 1)
        return;
    int value = m_Field0C;
    if (value != 0) {
        if (value != 6)
            return;
    }
    if (m_Field28 == 1)
        return;
    if (m_Field0C == 0)
        return;
    m_Field28 = 1;
    sub_0042CAF0(-1);
}

