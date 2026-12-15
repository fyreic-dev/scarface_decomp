// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventLogicRepeat.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventLogicRepeat::vfunc_01 (0x006FA8E0, 109 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FA8E0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FA8E0.cpp --va 0x006FA8E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqEventLogicRepeat@audio@@|vfunc_01@SeqEventLogicRepeat@audio@' --size 109

// origin-what:
// origin-tool: the portal's starter code (no AI)

// audio::SeqEventLogicRepeat::vfunc_01 (PC 0x006FA8E0, 109 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006F33F0(int, int);

namespace audio {

class SeqEventLogicRepeat {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
    bool sub_006F5760(int);
    bool sub_006F5AC0(int);
    char m_pad04[0xC];
    bool m_Field10; // +0x10
    bool m_Field11; // +0x11
};

int SeqEventLogicRepeat::vfunc_01(int arg0) {
    int value0;
    int value1;

    value0 = m_Field10;
    if (m_Field10 == 255) {
        value0 |= -1;
    }
    value1 = m_Field11;
    if (m_Field11 == 255) {
        value1 |= -1;
    }
    if (sub_006F5760(arg0)) {
        if (sub_006F5AC0(arg0)) {
            if (sub_006F33F0(arg0, value0)) {
                if (sub_006F33F0(arg0, value1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventLogicRepeat::vfunc_00 (0x006FA950, 153 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes the object's two byte fields through a series of checks and writes the resulting values back to the fields.
// ============================================================================
// bin: pc
// va: 0x006FA950
// what: Passes the object's two byte fields through a series of checks and writes the resulting values back to the fields.
// tool: GPT-6 Astra for fyreic

// audio::SeqEventLogicRepeat::vfunc_00 (PC 0x006FA950, 153 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    bool sub_006F5740(int);
    bool sub_006F5A60(int);
};

extern "C" bool __cdecl sub_006F33D0(int, int);

namespace audio {

class SeqEventLogicRepeat
{
public:
    virtual bool vfunc_00(int a1);
    char m_pad04[0xC];
    unsigned char m_Field10; // +0x10
    unsigned char m_Field11; // +0x11
};

bool SeqEventLogicRepeat::vfunc_00(int a1)
{
    int local_4, local_8, r_ecx;
    unsigned char t2;

    r_ecx = (int)this;
    r_ecx = (unsigned char)m_Field10;
    if (m_Field10 == 255) {
        r_ecx |= -1;
    }
    t2 = m_Field11;
    local_8 = r_ecx;
    r_ecx = (unsigned char)t2;
    if (m_Field11 == 255) {
        r_ecx |= -1;
    }
    local_4 = r_ecx;
    r_ecx = (int)this;
    {
        bool ok = ((Object*)r_ecx)->sub_006F5740(a1) && ((Object*)r_ecx)->sub_006F5A60(a1) && sub_006F33D0(a1, (int)(&local_8)) && sub_006F33D0(a1, (int)(&local_4));
        m_Field10 = (unsigned char)local_8;
        m_Field11 = (unsigned char)local_4;
        return ok;
    }
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventLogicRepeat::vfunc_04 (0x006FAAA0, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundManager::StatePropSoundPlayer::vfunc_00 (0x00082430), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventLogicRepeat::vfunc_04 (0x006FAAA0, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007F7CF8[];
extern "C" void __cdecl sub_006F5C50(void);
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventLogicRepeat
{
public:
    virtual SeqEventLogicRepeat* vfunc_04(int a1);
};

SeqEventLogicRepeat* SeqEventLogicRepeat::vfunc_04(int a1)
{
    sub_006F5C50();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7CF8, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventLogicRepeat::vfunc_03 (0x006FAAD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006FAAD0
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventLogicRepeat::vfunc_03 (0x006FAAD0, 6 bytes)
extern "C" int DAT_0085D54C;

namespace audio {

class SeqEventLogicRepeat
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventLogicRepeat::vfunc_03()
{
    return DAT_0085D54C;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventLogicRepeat::vfunc_02 (0x006FAC50, 58 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FAC50
// what: Makes this event's command: takes memory from the command pool at 0x007F7D00, builds a
// what: repeat command for this event there, and adds it (or nothing, when the pool is empty) to the list.
// tool: Claude Fable 5.2

// audio::SeqEventLogicRepeat::vfunc_02 (PC 0x006FAC50, 58 bytes)
extern "C" char DAT_007F7D00[];   // the pool these commands come from

void* __cdecl sub_006EE870(void* pool);

inline void* operator new(unsigned int size, void* pool)
{
    return sub_006EE870(pool);
}

namespace audio {

class SeqEventLogicRepeat;

class Class_006FAAE0
{
public:
    Class_006FAAE0(SeqEventLogicRepeat* event);
    int m_Field00;
};

class Class_00700740
{
public:
    void sub_00700740(Class_006FAAE0* command);
};

class SeqEventLogicRepeat
{
public:
    void vfunc_02(Class_00700740* a1);
};

void SeqEventLogicRepeat::vfunc_02(Class_00700740* a1)
{
    a1->sub_00700740(new (DAT_007F7D00) Class_006FAAE0(this));
}

}

