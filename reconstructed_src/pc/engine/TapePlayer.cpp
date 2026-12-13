// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/TapePlayer.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] TapePlayer::vfunc_00 (0x005F1670, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// TapePlayer::vfunc_00 (0x005F1670, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082B800[];

class TapePlayer
{
public:
    virtual void* vfunc_00();
};

void* TapePlayer::vfunc_00()
{
    return DAT_0082B800;
}

// ============================================================================
// [VERIFIED] TapePlayer::vfunc_01 (0x005F1900, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// TapePlayer::vfunc_01 (0x005F1900, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005F1680(void);
extern "C" void __cdecl sub_0043CE70(int);

class TapePlayer
{
public:
    virtual void vfunc_00();
    virtual TapePlayer* vfunc_01(int a1);
};

TapePlayer* TapePlayer::vfunc_01(int a1)
{
    sub_005F1680();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] TapePlayer::vfunc_08 (0x005F19A0, 134 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Processes pending entries and updates a shared completion flag.
// ============================================================================
// bin: pc
// va: 0x005F19A0
// what: Processes pending entries and updates a shared completion flag.
// how: read
// tool: claude-haiku
extern "C" bool DAT_0082B9C4;
extern "C" bool __cdecl sub_0049ACB0(void);
extern "C" void __cdecl sub_0049B780(int, unsigned char);

struct Unk_005F19A0 {
    char pad_00[0x21];   /* off 0x0 */
    unsigned char unk21; /* off 0x21 */
    char pad_22[6];      /* off 0x22 */
    int unk28;           /* off 0x28 */
};

class Class_005F19A0 {
  public:
    void sub_005F19A0(int arg0);
    int sub_005F1920(int);
    char m_pad00[0x30];      /* off 0x0 */
    volatile int m_Field30;  /* off 0x30 */
    int m_Field34;           /* off 0x34 */
    char m_pad38[4];         /* off 0x38 */
    char m_pad3C;            /* off 0x3c */
    bool m_Field3D;          /* off 0x3d */
    bool m_Field3E;          /* off 0x3e */
    unsigned char m_Field3F; /* off 0x3f */
    bool m_Field40;          /* off 0x40 */
};

void Class_005F19A0::sub_005F19A0(int arg0) {
    if (m_Field3E) {
        Unk_005F19A0 *p;
        DAT_0082B9C4 = false;
        if (sub_0049ACB0())
            return;
        do {
            p = (Unk_005F19A0 *)m_Field34;
            if (p != 0) {
                m_Field34 = 0;
            } else {
                p = (Unk_005F19A0 *)sub_005F1920(m_Field30);
            }
            m_Field30 = (int)p;
            if (p == 0)
                break;
            if (m_Field3D)
                break;
        } while (p->unk21 == 0);
        Unk_005F19A0 *q = (Unk_005F19A0 *)m_Field30;
        if (q == 0)
            return;
        sub_0049B780(q->unk28, m_Field3F);
        m_Field3F = 0;
        return;
    }
    if (m_Field40) {
        m_Field40 = false;
        DAT_0082B9C4 = true;
        return;
    }
    DAT_0082B9C4 = false;
}

