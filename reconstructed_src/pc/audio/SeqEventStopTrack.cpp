// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventStopTrack.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventStopTrack::vfunc_01 (0x006F8140, 103 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F8140
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F8140.cpp --va 0x006F8140 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqEventStopTrack@audio@@|vfunc_01@SeqEventStopTrack@audio@' --size 103

// Same machine code as audio::SeqEventWaitBeat::vfunc_00 (0x002DA7C0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventWaitBeat::vfunc_00 (0x006F8140, 103 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECBD0(int, int);
extern "C" bool __cdecl sub_006F3330(int, bool);
extern "C" bool __cdecl sub_006F33F0(int, int);
extern "C" bool __stdcall sub_006F5760(int); // audio::SeqEvent::vfunc_01

namespace audio {

class SeqEventWaitBeat {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    char m_pad14[0x8];
    bool m_Field1C; // +0x1C
};

int SeqEventWaitBeat::vfunc_00(int arg0) {
    if (sub_006F5760(arg0) && sub_006F33F0(arg0, m_Field08) && sub_006F33F0(arg0, m_Field0C) &&
        sub_006ECBD0(arg0, (int)&m_Field10) && sub_006F3330(arg0, m_Field1C)) {
        return 1;
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventStopTrack::vfunc_00 (0x006F81B0, 103 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F81B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F81B0.cpp --va 0x006F81B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventStopTrack@audio@@|vfunc_00@SeqEventStopTrack@audio@' --size 103

// Same machine code as audio::SeqEventStopTrack::vfunc_00 (0x002DA590), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventStopTrack::vfunc_00 (0x006F81B0, 103 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECC20(int, int);
extern "C" bool __cdecl sub_006F3300(int, int);
extern "C" bool __cdecl sub_006F33D0(int, int);
extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventStopTrack {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

int SeqEventStopTrack::vfunc_00(int arg0) {
    if (sub_006F5740(arg0)) {
        if (sub_006F33D0(arg0, (int)(&m_Field08))) {
            if (sub_006F33D0(arg0, (int)(&m_Field0C))) {
                if (sub_006ECC20(arg0, (int)(&m_Field10))) {
                    if (sub_006F3300(arg0, (int)this + 28)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventStopTrack::vfunc_03 (0x006F8240, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006F8240
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventStopTrack::vfunc_03 (0x006F8240, 6 bytes)
extern "C" int DAT_0085D51C;

namespace audio {

class SeqEventStopTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventStopTrack::vfunc_03()
{
    return DAT_0085D51C;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventStopTrack::vfunc_04 (0x006F8280, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: audio::SeqEventStopTrack's deleting destructor: destroys the object, frees its memory when asked (flag bit 0), and returns it.
// ============================================================================
// Same machine code as audio::SeqEventStopTrack::vfunc_04 (0x002DA660), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventStopTrack::vfunc_04 (0x006F8280, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
    void sub_006EBBD0();
};

extern "C" char DAT_007F75B8[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventStopTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual SeqEventStopTrack* vfunc_04(int a1);
    void sub_006F5730();
    char m_pad04[0xC];
    Field10 m_Field10; // +0x10
};

SeqEventStopTrack* SeqEventStopTrack::vfunc_04(int a1)
{
    m_Field10.sub_006EBBD0();
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F75B8, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventStopTrack::vfunc_02 (0x006F82B0, 67 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventChannelSendVolumes::vfunc_02 (0x002D8FA0), which was matched first;
// its addresses and names were swapped for this function's.
#include <stddef.h>

struct Object
{
    void sub_007007A0(int);
};

extern "C" char DAT_00773348[];
extern "C" char DAT_007F75C0[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {

class SeqEventStopTrack;

struct Instance
{
    void* m_vtable;
    SeqEventStopTrack* m_parent;
    int m_unk8;
    int m_unkC;
    bool m_unk10;

    void* operator new(size_t)
    {
        return (void*)sub_006EE870((int)DAT_007F75C0);
    }

    Instance(SeqEventStopTrack* parent)
    {
        m_unkC = 0;
        m_unk10 = false;
        m_parent = parent;
        m_vtable = DAT_00773348;
    }
};

class SeqEventStopTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    virtual int vfunc_03();
    virtual SeqEventStopTrack* vfunc_04(int a1);
};

void SeqEventStopTrack::vfunc_02(int a1)
{
    ((Object*)a1)->sub_007007A0((int)new Instance(this));
}

}

