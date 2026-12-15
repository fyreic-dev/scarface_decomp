// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionChannelSends.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionChannelSends::vfunc_00 (0x006F7160, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionChannelSends::vfunc_00 (0x006F7160, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F7200[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionChannelSends
{
public:
    virtual SeqActionChannelSends* vfunc_00(int a1);
};

SeqActionChannelSends* SeqActionChannelSends::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7200, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionChannelSends::vfunc_06 (0x006F72D0, 43 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes its field at +4 plus 264 to sub_006F1070 on the object linked from its argument, stores its field at +4 plus 8 at offset 80 of the result, and returns th
// ============================================================================
// bin: pc
// va: 0x006F72D0
// what: Passes its field at +4 plus 264 to sub_006F1070 on the object linked from its argument, stores its field at +4 plus 8 at offset 80 of the result, and returns that result.
// tool: GPT-6 Astra for fyreic

// audio::SeqActionChannelSends::vfunc_06 (PC 0x006F72D0, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    int sub_006F1070(int);
};

namespace audio {

class SeqActionChannelSends
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06(int a1);
    int m_Field04; // +0x04
};

int SeqActionChannelSends::vfunc_06(int a1)
{
    int t0;
    Object* t1;
    int t2;

    t0 = m_Field04 + 264;
    t1 = (Object*)*(int*)(*(int*)(*(int*)(a1 + 20) + 36) + 52);
    t2 = t1->sub_006F1070(t0);
    *(int*)(t2 + 80) = m_Field04 + 8;
    return t2;
}

}

