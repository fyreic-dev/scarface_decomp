// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventLogicOr.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventLogicOr::vfunc_01 (0x006FAC90, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FAC90
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FAC90.cpp --va 0x006FAC90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqEventLogicOr@audio@@|vfunc_01@SeqEventLogicOr@audio@' --size 64

// Same machine code as audio::SeqEventLogicOr::vfunc_01 (0x002DD0A0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventLogicOr::vfunc_01 (0x006FAC90, 64 bytes)

extern "C" bool __cdecl sub_006F33F0(int, int);
extern "C" bool __stdcall sub_006F5760(int); // audio::SeqEvent::vfunc_01

namespace audio {

class SeqEventLogicOr {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
    bool sub_006F5AC0(int);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int SeqEventLogicOr::vfunc_01(int arg0) {
    if (sub_006F5760(arg0) && sub_006F33F0(arg0, m_Field10) && sub_006F5AC0(arg0)) {
        return 1;
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventLogicOr::vfunc_00 (0x006FACD0, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FACD0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FACD0.cpp --va 0x006FACD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventLogicOr@audio@@|vfunc_00@SeqEventLogicOr@audio@' --size 64

// Same machine code as audio::SeqEventLogicOr::vfunc_00 (0x002DD0E0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventLogicOr::vfunc_00 (0x006FACD0, 64 bytes)

extern "C" bool __cdecl sub_006F33D0(int, int);
extern "C" bool __stdcall sub_006F5740(int); // audio::SeqEvent::vfunc_00

namespace audio {

class SeqEventLogicOr {
  public:
    virtual int vfunc_00(int a1);
    bool sub_006F5A60(int);
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

int SeqEventLogicOr::vfunc_00(int arg0) {
    if (sub_006F5740(arg0) && sub_006F33D0(arg0, (int)(&m_Field10)) && sub_006F5A60(arg0)) {
        return 1;
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventLogicOr::vfunc_03 (0x006FADC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006FADC0
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventLogicOr::vfunc_03 (0x006FADC0, 6 bytes)
extern "C" int DAT_0085D554;

namespace audio {

class SeqEventLogicOr
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventLogicOr::vfunc_03()
{
    return DAT_0085D554;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventLogicOr::vfunc_04 (0x006FADD0, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::StatePropSoundPlayer::vfunc_00 (0x00082430), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventLogicOr::vfunc_04 (0x006FADD0, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007F7D94[];
extern "C" void __cdecl sub_006F5C50(void);
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventLogicOr
{
public:
    virtual SeqEventLogicOr* vfunc_04(int a1);
};

SeqEventLogicOr* SeqEventLogicOr::vfunc_04(int a1)
{
    sub_006F5C50();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7D94, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventLogicOr::vfunc_02 (0x006FAE00, 59 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FAE00
// what: Makes this event's command: takes memory from its command pool at 0x007F7D9C, sets the command up
// what: for this event there, and adds it (or nothing, when the pool is empty) to the list.
// tool: Claude Fable 5.2

// audio::SeqEventLogicOr::vfunc_02 (PC 0x006FAE00, 59 bytes)
extern "C" char DAT_007F7D9C[];   // the pool these commands come from
extern "C" char DAT_00773874[];   // the command's virtual table

void* __cdecl sub_006EE870(void* pool);

inline void* operator new(unsigned int size, void* pool)
{
    return sub_006EE870(pool);
}

namespace audio {

class SeqEventLogicOr;

struct Command
{
    Command(SeqEventLogicOr* event)
    {
        m_Table = DAT_00773874;
        m_Event = event;
    }
    void* m_Table;      // +0x00
    int m_Field04;      // +0x04
    SeqEventLogicOr* m_Event;   // +0x08
};

class Class_00700740
{
public:
    void sub_00700740(Command* command);
};

class SeqEventLogicOr
{
public:
    void vfunc_02(Class_00700740* a1);

};

void SeqEventLogicOr::vfunc_02(Class_00700740* a1)
{
    a1->sub_00700740(new (DAT_007F7D9C) Command(this));
}

}

