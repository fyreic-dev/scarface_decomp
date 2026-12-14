// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventChannelSends.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventChannelSends::vfunc_03 (0x006F71F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006F71F0
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventChannelSends::vfunc_03 (0x006F71F0, 6 bytes)
extern "C" int DAT_0085D4FC;

namespace audio {

class SeqEventChannelSends
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventChannelSends::vfunc_03()
{
    return DAT_0085D4FC;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventChannelSends::vfunc_04 (0x006F7200, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::StatePropSoundPlayer::vfunc_00 (0x00082430), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventChannelSends::vfunc_04 (0x006F7200, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007F71F8[];
extern "C" void __cdecl sub_006F5730(void);
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventChannelSends
{
public:
    virtual SeqEventChannelSends* vfunc_04(int a1);
};

SeqEventChannelSends* SeqEventChannelSends::vfunc_04(int a1)
{
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F71F8, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventChannelSends::vfunc_00 (0x006F7230, 72 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7230
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7230.cpp --va 0x006F7230 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventChannelSends@audio@@|vfunc_00@SeqEventChannelSends@audio@' --size 72

// Same machine code as audio::SeqEventChannelSends::vfunc_00 (0x002D9630), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventChannelSends::vfunc_00 (0x006F7230, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ED500(int, int);
extern "C" bool __cdecl sub_006EC1E0(int, int);
extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventChannelSends {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x104];
    int m_Field108; // +0x108
};

int SeqEventChannelSends::vfunc_00(int a1) {
    if (sub_006F5740(a1)) {
        if (sub_006ED500(a1, (int)(&m_Field108))) {
            if (sub_006EC1E0(a1, (int)this + 8)) {
                return 1;
            }
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventChannelSends::vfunc_02 (0x006F7280, 67 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventChannelSendVolumes::vfunc_02 (0x002D8FA0), which was matched first;
// its addresses and names were swapped for this function's.
#include <stddef.h>

struct Object
{
    void sub_007007A0(int);
};

extern "C" char DAT_00773068[];
extern "C" char DAT_007F7200[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {

class SeqEventChannelSends;

struct Instance
{
    void* m_vtable;
    SeqEventChannelSends* m_parent;
    int m_unk8;
    int m_unkC;
    bool m_unk10;

    void* operator new(size_t)
    {
        return (void*)sub_006EE870((int)DAT_007F7200);
    }

    Instance(SeqEventChannelSends* parent)
    {
        m_unkC = 0;
        m_unk10 = false;
        m_parent = parent;
        m_vtable = DAT_00773068;
    }
};

class SeqEventChannelSends
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    virtual int vfunc_03();
    virtual SeqEventChannelSends* vfunc_04(int a1);
};

void SeqEventChannelSends::vfunc_02(int a1)
{
    ((Object*)a1)->sub_007007A0((int)new Instance(this));
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventChannelSends::vfunc_01 (0x006F73A0, 71 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads this channel-sends event from a stream: three reads in a row (0x2D6A20, 0x2CEFF0, 0x2D5D90 for +0x08); 1 when all work, else 0.
// ============================================================================
// bin: pc
// va: 0x006F73A0
// what: Reads this channel-sends event from a stream: three reads in a row (0x2D6A20, 0x2CEFF0, 0x2D5D90 for +0x08); 1 when all work, else 0.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F73A0.cpp --va 0x006F73A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match vfunc_01@SeqEventChannelSends@audio@ --size 71

// origin-what: Reads this channel-sends event from a stream: three reads in a row (0x2D6A20, 0x2CEFF0, 0x2D5D90 for +0x08); 1 when all work, else 0.
// origin-how: twin
// unit: byte twin of xb 0x002D97A0 (xb_002D97A0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" bool __cdecl sub_006ECBD0(int, int);
extern "C" int __cdecl sub_006EE9B0();
extern "C" bool __cdecl sub_006EC230(int, int *);

namespace audio {

class SeqEventChannelSends {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
    bool sub_006F5760(int a1); // the base class's read
    char m_pad04[0x4];
    int m_Field08; // +0x08
};

int SeqEventChannelSends::vfunc_01(int a1) {
    if (sub_006F5760(a1)) {
        if (sub_006ECBD0(a1, sub_006EE9B0())) {
            if (sub_006EC230(a1, &m_Field08)) {
                return 1;
            }
        }
    }
    return 0;
}

} // namespace audio

