// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/StatePropSoundPlayer.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] SoundManager::StatePropSoundPlayer::vfunc_01 (0x004A6260, 88 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: While enabled, clears its playing flag when the prop's state is not 3 or 4 or its controller is idle, and when not playing asks the controller to start the soun
// ============================================================================
// bin: pc
// va: 0x004A6260
// what: While enabled, clears its playing flag when the prop's state is not 3 or 4 or its controller is idle, and when not playing asks the controller to start the sound again, keeping whether it did.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_004A6260.cpp --va 0x004A6260 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@StatePropSoundPlayer@SoundManager@'

extern "C" int DAT_0081CD98;

struct State_004A6260
{
    char m_pad00[0x24];
    int m_Field24; // +0x24
    int m_Field28; // +0x28
};

struct Controller_004A6260
{
    char m_pad00[0x4C];
    State_004A6260* m_Field4C;  // +0x4C
    char m_pad50[0x24];
    unsigned int m_Field74 : 4; // +0x74
    bool sub_004A5D70(int*, int);
};

namespace SoundManager {

class StatePropSoundPlayer
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
    char m_pad04[0xC];
    Controller_004A6260* m_Field10; // +0x10
    char m_pad14[0x8];
    bool m_Field1C; // +0x1C
    bool m_Field1D; // +0x1D
};

void StatePropSoundPlayer::vfunc_01(int a1)
{
    if (!m_Field1C)
        return;
    Controller_004A6260* c = m_Field10;
    if (!c)
        return;
    State_004A6260* s = c->m_Field4C;
    if (!s || (s->m_Field24 != 3 && s->m_Field24 != 4))
        m_Field1D = false;
    if (0 == c->m_Field74)
        m_Field1D = false;
    if (m_Field1D)
        return;
    s = c->m_Field4C;
    if (!s || !s->m_Field28)
        return;
    m_Field1D = c->sub_004A5D70(&DAT_0081CD98, 1);
}

}

// ============================================================================
// [VERIFIED] SoundManager::StatePropSoundPlayer::vfunc_00 (0x004A64A0, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::StatePropSoundPlayer::vfunc_00 (0x00082430), which was matched first;
// its addresses and names were swapped for this function's.
// SoundManager::StatePropSoundPlayer::vfunc_00 (0x004A64A0, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007C5E74[];
extern "C" void __cdecl sub_004A6310(void);
extern "C" void __cdecl sub_006EE890(int, int);

namespace SoundManager {

class StatePropSoundPlayer
{
public:
    virtual StatePropSoundPlayer* vfunc_00(int a1);
};

StatePropSoundPlayer* StatePropSoundPlayer::vfunc_00(int a1)
{
    sub_004A6310();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007C5E74, (int)this);
    }
    return this;
}

}

