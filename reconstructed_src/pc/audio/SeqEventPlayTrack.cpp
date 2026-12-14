// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventPlayTrack.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventPlayTrack::vfunc_01 (0x006F84F0, 103 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 only if a series of five checks on the given value all pass.
// ============================================================================
// bin: pc
// va: 0x006F84F0
// what: Returns 1 only if a series of five checks on the given value all pass.
// tool: claude-haiku
extern "C" bool __cdecl sub_006F33F0(int a, int b);
extern "C" bool __cdecl sub_006F3330(int a, unsigned char b);
extern "C" bool __cdecl sub_006ECBD0(int a, int b);

struct C0 {
    bool sub_006F5760(int a);
};

class Class_006F84F0
{
public:
    int sub_006F84F0(int a1);
    int m_Field00;
    int m_Field04;
    int m_Field08;
    int m_Field0C;
    unsigned char m_Field10;
};

int Class_006F84F0::sub_006F84F0(int a1)
{
    if (((C0*)this)->sub_006F5760(a1)) {
        if (sub_006F33F0(a1, m_Field08)) {
            if (sub_006F33F0(a1, m_Field0C)) {
                if (sub_006F3330(a1, m_Field10)) {
                    if (sub_006ECBD0(a1, (int)&m_Field00 + 0x14)) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] audio::SeqEventPlayTrack::vfunc_00 (0x006F8560, 103 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F8560
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F8560.cpp --va 0x006F8560 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventPlayTrack@audio@@|vfunc_00@SeqEventPlayTrack@audio@' --size 103

// Same machine code as audio::SeqEventPlayTrack::vfunc_00 (0x002DA930), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventPlayTrack::vfunc_00 (0x006F8560, 103 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECC20(int, int);
extern "C" bool __cdecl sub_006F3300(int, int);
extern "C" bool __cdecl sub_006F33D0(int, int);
extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventPlayTrack {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

int SeqEventPlayTrack::vfunc_00(int arg0) {
    if (sub_006F5740(arg0)) {
        if (sub_006F33D0(arg0, (int)(&m_Field08))) {
            if (sub_006F33D0(arg0, (int)(&m_Field0C))) {
                if (sub_006F3300(arg0, (int)(&m_Field10))) {
                    if (sub_006ECC20(arg0, (int)this + 20)) {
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
// [VERIFIED] audio::SeqEventPlayTrack::vfunc_03 (0x006F8650, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006F8650
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventPlayTrack::vfunc_03 (0x006F8650, 6 bytes)
extern "C" int DAT_0085D520;

namespace audio {

class SeqEventPlayTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventPlayTrack::vfunc_03()
{
    return DAT_0085D520;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventPlayTrack::vfunc_04 (0x006F8660, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: audio::SeqEventPlayTrack's deleting destructor: destroys the object, frees its memory when asked (flag bit 0), and returns it.
// ============================================================================
// Same machine code as audio::SeqEventPlayTrack::vfunc_04 (0x002DAA30), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventPlayTrack::vfunc_04 (0x006F8660, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field14
{
    void sub_006EBBD0();
};

extern "C" char DAT_007F765C[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventPlayTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual SeqEventPlayTrack* vfunc_04(int a1);
    void sub_006F5730();
    char m_pad04[0x10];
    Field14 m_Field14; // +0x14
};

SeqEventPlayTrack* SeqEventPlayTrack::vfunc_04(int a1)
{
    m_Field14.sub_006EBBD0();
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F765C, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventPlayTrack::vfunc_02 (0x006F8690, 67 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventChannelSendVolumes::vfunc_02 (0x002D8FA0), which was matched first;
// its addresses and names were swapped for this function's.
#include <stddef.h>

struct Object
{
    void sub_007007A0(int);
};

extern "C" char DAT_007733A4[];
extern "C" char DAT_007F7664[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {

class SeqEventPlayTrack;

struct Instance
{
    void* m_vtable;
    SeqEventPlayTrack* m_parent;
    int m_unk8;
    int m_unkC;
    bool m_unk10;

    void* operator new(size_t)
    {
        return (void*)sub_006EE870((int)DAT_007F7664);
    }

    Instance(SeqEventPlayTrack* parent)
    {
        m_unkC = 0;
        m_unk10 = false;
        m_parent = parent;
        m_vtable = DAT_007733A4;
    }
};

class SeqEventPlayTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    virtual int vfunc_03();
    virtual SeqEventPlayTrack* vfunc_04(int a1);
};

void SeqEventPlayTrack::vfunc_02(int a1)
{
    ((Object*)a1)->sub_007007A0((int)new Instance(this));
}

}

