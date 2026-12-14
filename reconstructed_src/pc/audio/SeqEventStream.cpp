// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventStream.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventStream::vfunc_01 (0x006F9C10, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9C10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F9C10.cpp --va 0x006F9C10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqEventStream@audio@@|vfunc_01@SeqEventStream@audio@' --size 48

// audio::SeqEventStream::vfunc_01 (0x006F9C10, 48 bytes)

struct Field08 {
    bool sub_00559000(int);
};

extern "C" bool __stdcall sub_006F5760(int);

namespace audio {

class SeqEventStream {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
};

int SeqEventStream::vfunc_01(int a1) {
    if (sub_006F5760(a1) && m_Field08.sub_00559000(a1)) {
        return 1;
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventStream::vfunc_00 (0x006F9C40, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9C40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F9C40.cpp --va 0x006F9C40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventStream@audio@@|vfunc_00@SeqEventStream@audio@' --size 48

// audio::SeqEventStream::vfunc_00 (0x006F9C40, 48 bytes)

struct Field08 {
    bool sub_006EC4F0(int);
};

extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventStream {
  public:
    virtual void vfunc_00();
    virtual int vfunc_00(int a1);
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
};

int SeqEventStream::vfunc_00(int a1) {
    if (sub_006F5740(a1) && m_Field08.sub_006EC4F0(a1)) {
        return 1;
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventStream::vfunc_03 (0x006F9E20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006F9E20
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventStream::vfunc_03 (0x006F9E20, 6 bytes)
extern "C" int DAT_0085D544;

namespace audio {

class SeqEventStream
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventStream::vfunc_03()
{
    return DAT_0085D544;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventStream::vfunc_04 (0x006F9E30, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::StatePropSoundPlayer::vfunc_00 (0x00082430), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventStream::vfunc_04 (0x006F9E30, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007F7BB0[];
extern "C" void __cdecl sub_006F5730(void);
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventStream
{
public:
    virtual SeqEventStream* vfunc_04(int a1);
};

SeqEventStream* SeqEventStream::vfunc_04(int a1)
{
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7BB0, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventStream::vfunc_02 (0x006F9FD0, 96 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9FD0
// what: Makes this event's command: takes memory from its command pool at 0x007F7BB8, sets the command up
// what: for this event there, and adds it (or nothing, when the pool is empty) to the list.
// tool: Claude Fable 5.2

// audio::SeqEventStream::vfunc_02 (PC 0x006F9FD0, 96 bytes)
extern "C" char DAT_007F7BB8[];   // the pool these commands come from
extern "C" char DAT_00773768[];   // the command's virtual table

void* __cdecl sub_006EE870(void* pool);

inline void* operator new(unsigned int size, void* pool)
{
    return sub_006EE870(pool);
}

namespace audio {

class SeqEventStream;

struct Command
{
    Command(SeqEventStream* event);
    void* m_Table;      // +0x00
    SeqEventStream* m_Event;   // +0x04
    int m_Field08;      // +0x08
    int m_Field0C;      // +0x0C
    bool m_Field10;     // +0x10
    int m_Field14;      // +0x14
    int m_Field18;      // +0x18
    int m_Field1C;      // +0x1C
    int m_Field20;      // +0x20
    struct Part { void sub_006F1340(); int m_Field00; } m_Field24;   // +0x24
};

class Class_007007A0
{
public:
    void sub_007007A0(Command* command);
};

class SeqEventStream
{
public:
    void vfunc_02(Class_007007A0* a1);

};

inline Command::Command(SeqEventStream* event)
{
    m_Event = event;
    m_Field0C = 0;
    m_Field10 = true;
    m_Table = DAT_00773768;
    m_Field14 = -1;
    m_Field18 = -1;
    m_Field1C = 0;
    m_Field20 = 0;
    m_Field24.sub_006F1340();
}

void SeqEventStream::vfunc_02(Class_007007A0* a1)
{
    a1->sub_007007A0(new (DAT_007F7BB8) Command(this));
}

}

