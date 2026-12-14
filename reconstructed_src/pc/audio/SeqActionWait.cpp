// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqActionWait.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqActionWait::vfunc_02 (0x006F78E0, 21 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionWait::vfunc_02 (Proto 0x002A3D90), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWait::vfunc_02 (Proto 0x006F78E0, 21 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

namespace audio {

class SeqActionWait
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1, int a2);
};

void SeqActionWait::vfunc_02(int a1, int a2)
{
    a2 = a1;
    a1 = 1;
    sub_006F57A0(a1, a2);
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionWait::vfunc_01 (0x006F7900, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionWait::vfunc_01 (Proto 0x002A3DB0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWait::vfunc_01 (Proto 0x006F7900, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

namespace audio {

class SeqActionWait
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01(int a1);
};

void SeqActionWait::vfunc_01(int a1)
{
    sub_006F57A0(3, a1);
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionWait::vfunc_03 (0x006F7910, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionWait::vfunc_03 (Proto 0x002A3DC0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWait::vfunc_03 (Proto 0x006F7910, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

namespace audio {

class SeqActionWait
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
};

void SeqActionWait::vfunc_03(int a1)
{
    sub_006F57A0(4, a1);
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionWait::vfunc_04 (0x006F7920, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqActionWait::vfunc_04 (Proto 0x002A3DD0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWait::vfunc_04 (Proto 0x006F7920, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_006F57A0(int, int);

namespace audio {

class SeqActionWait
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

void SeqActionWait::vfunc_04(int a1)
{
    sub_006F57A0(5, a1);
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionWait::vfunc_00 (0x006F7970, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::SoundPlayerHandle::vfunc_00 (0x00077F00), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqActionWait::vfunc_00 (0x006F7970, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00772F80[];
extern "C" char DAT_007F73D4[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqActionWait
{
public:
    virtual SeqActionWait* vfunc_00(int a1);
};

SeqActionWait* SeqActionWait::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_00772F80;
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F73D4, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqActionWait::vfunc_05 (0x006F79A0, 232 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles a play-track event by selecting a mode from its event code, with one case conditional on a text comparison.
// ============================================================================
// bin: pc
// va: 0x006F79A0
// what: Handles a play-track event by selecting a mode from its event code, with one case conditional on a text comparison.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00773184[];
extern "C" void __cdecl sub_006FFB20(int, int, int);

namespace audio {

struct Obj {
    int pad0;
    int pad1;
    int pad2;
    void sub_006EB6A0();
    void sub_006EB7A0(int, int);
    bool sub_006EBA00(void*);
    void sub_006EBBD0();
};

class SeqEventPlayTrack {
public:
    virtual void vfunc_00(int a1);
    void sub_006F57A0(int, int);
    int m_04;
    int pad08;
    int m_0c;
};

void SeqEventPlayTrack::vfunc_00(int a1) {
    switch ((unsigned)(m_0c - 1)) {
    case 0:
        sub_006F57A0(2, a1);
        return;
    case 1:
        return;
    case 2: {
        Obj o1;
        o1.sub_006EB6A0();
        sub_006FFB20(*(int*)(*(int*)(*(int*)(a1 + 0x14) + 0x24) + 0x34) + 0x50, (int)&o1, m_04 + 8);
        Obj o2;
        o2.sub_006EB7A0((int)DAT_00773184, 0);
        bool b = o2.sub_006EBA00(&o1);
        o2.sub_006EBBD0();
        if (b) sub_006F57A0(0, a1);
        o1.sub_006EBBD0();
        return;
    }
    case 3:
        sub_006F57A0(2, a1);
        return;
    case 4:
        sub_006F57A0(0, a1);
        return;
    }
}

}

