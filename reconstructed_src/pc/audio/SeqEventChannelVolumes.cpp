// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventChannelVolumes.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventChannelVolumes::vfunc_03 (0x006F8930, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006F8930
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventChannelVolumes::vfunc_03 (0x006F8930, 6 bytes)
extern "C" int DAT_0085D524;

namespace audio {

class SeqEventChannelVolumes
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventChannelVolumes::vfunc_03()
{
    return DAT_0085D524;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventChannelVolumes::vfunc_04 (0x006F8940, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::StatePropSoundPlayer::vfunc_00 (0x00082430), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventChannelVolumes::vfunc_04 (0x006F8940, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007F7740[];
extern "C" void __cdecl sub_006F5730(void);
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventChannelVolumes
{
public:
    virtual SeqEventChannelVolumes* vfunc_04(int a1);
};

SeqEventChannelVolumes* SeqEventChannelVolumes::vfunc_04(int a1)
{
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7740, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventChannelVolumes::vfunc_02 (0x006F8970, 67 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventChannelSendVolumes::vfunc_02 (0x002D8FA0), which was matched first;
// its addresses and names were swapped for this function's.
#include <stddef.h>

struct Object
{
    void sub_007007A0(int);
};

extern "C" char DAT_00773414[];
extern "C" char DAT_007F7748[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {

class SeqEventChannelVolumes;

struct Instance
{
    void* m_vtable;
    SeqEventChannelVolumes* m_parent;
    int m_unk8;
    int m_unkC;
    bool m_unk10;

    void* operator new(size_t)
    {
        return (void*)sub_006EE870((int)DAT_007F7748);
    }

    Instance(SeqEventChannelVolumes* parent)
    {
        m_unkC = 0;
        m_unk10 = false;
        m_parent = parent;
        m_vtable = DAT_00773414;
    }
};

class SeqEventChannelVolumes
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    virtual int vfunc_03();
    virtual SeqEventChannelVolumes* vfunc_04(int a1);
};

void SeqEventChannelVolumes::vfunc_02(int a1)
{
    ((Object*)a1)->sub_007007A0((int)new Instance(this));
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventChannelVolumes::vfunc_01 (0x006F8E20, 88 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 only when the base step and three follow-up checks on the argument and its fields all pass, otherwise 0.
// ============================================================================
// bin: pc
// va: 0x006F8E20
// what: Returns 1 only when the base step and three follow-up checks on the argument and its fields all pass, otherwise 0.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" bool __cdecl sub_006F33F0(int, int);
extern "C" bool __cdecl sub_006ECBD0(int, int);
extern "C" int __cdecl sub_006EE9B0(void);
extern "C" bool __cdecl sub_006F8D20(int, int);

class Class_006F5760 {
  public:
    bool sub_006F5760(int);
};

class Class_006F8E20 {
  public:
    int sub_006F8E20(int a1);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    char m_pad0C[0xC];
    int m_Field18; // +0x18
};

int Class_006F8E20::sub_006F8E20(int a1) {
    if (((Class_006F5760 *)this)->sub_006F5760(a1)) {
        if (sub_006F33F0(a1, m_Field18)) {
            if (sub_006ECBD0(a1, sub_006EE9B0())) {
                if (sub_006F8D20(a1, (int)&m_Field08)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] audio::SeqEventChannelVolumes::vfunc_00 (0x006F8E80, 86 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F8E80
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F8E80.cpp --va 0x006F8E80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventChannelVolumes@audio@@|vfunc_00@SeqEventChannelVolumes@audio@' --size 86

// Same machine code as audio::SeqEventChannelVolumes::vfunc_00 (0x002DB240), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventChannelVolumes::vfunc_00 (0x006F8E80, 86 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ED500(int, int);
extern "C" bool __cdecl sub_006F33D0(int, int);
extern "C" bool __stdcall sub_006F5740(int); // audio::SeqEvent::vfunc_00
extern "C" bool __cdecl sub_006F8D60(int, int);

namespace audio {

class SeqEventChannelVolumes {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x14];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

int SeqEventChannelVolumes::vfunc_00(int arg0) {
    if (sub_006F5740(arg0) && sub_006F33D0(arg0, (int)(&m_Field18)) && sub_006ED500(arg0, (int)(&m_Field1C)) &&
        sub_006F8D60(arg0, (int)this + 8)) {
        return 1;
    }
    return 0;
}

} // namespace audio

