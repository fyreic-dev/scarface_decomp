// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventCondition.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventCondition::vfunc_01 (0x006F7410, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7410
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7410.cpp --va 0x006F7410 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@SeqEventCondition@audio@@|vfunc_01@SeqEventCondition@audio@' --size 64

// Same machine code as audio::SeqEventCondition::vfunc_01 (0x002D9810), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventCondition::vfunc_01 (0x006F7410, 64 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECBD0(int, int);
extern "C" bool __stdcall sub_006F5760(int);

namespace audio {

class SeqEventCondition {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
    bool sub_006F5AC0(int);
};

int SeqEventCondition::vfunc_01(int a1) {
    if (sub_006F5760(a1)) {
        if (sub_006F5AC0(a1)) {
            if (sub_006ECBD0(a1, (int)this + 16)) {
                return 1;
            }
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventCondition::vfunc_00 (0x006F7480, 64 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7480
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7480.cpp --va 0x006F7480 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventCondition@audio@@|vfunc_00@SeqEventCondition@audio@' --size 64

// Same machine code as audio::SeqEventCondition::vfunc_01 (0x002D9810), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventCondition::vfunc_00 (0x006F7480, 64 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_006ECC20(int, int);
extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventCondition {
  public:
    virtual void vfunc_00();
    virtual int vfunc_00(int a1);
    bool sub_006F5A60(int);
};

int SeqEventCondition::vfunc_00(int a1) {
    if (sub_006F5740(a1)) {
        if (sub_006F5A60(a1)) {
            if (sub_006ECC20(a1, (int)this + 16)) {
                return 1;
            }
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventCondition::vfunc_03 (0x006F74F0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006F74F0
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventCondition::vfunc_03 (0x006F74F0, 6 bytes)
extern "C" int DAT_0085D500;

namespace audio {

class SeqEventCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventCondition::vfunc_03()
{
    return DAT_0085D500;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventCondition::vfunc_04 (0x006F7500, 72 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7500
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7500.cpp --va 0x006F7500 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@SeqEventCondition@audio@@|vfunc_04@SeqEventCondition@audio@' --size 72

// Same machine code as audio::SeqEventCondition::vfunc_04 (0x002D9900), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventCondition::vfunc_04 (0x006F7500, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field10
{
    void sub_006EBBD0();
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
};

extern "C" char DAT_007730EC[];
extern "C" char DAT_007F732C[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual SeqEventCondition* vfunc_04(int a1);
    void sub_006F5C50();
    char m_pad04[0xC];
    Field10 m_Field10; // +0x10
    char m_pad11[0xB];
    int m_Field1C; // +0x1C
};

SeqEventCondition* SeqEventCondition::vfunc_04(int a1)
{
    int value;

    value = m_Field1C;
    *(int*)this = (int)DAT_007730EC;
    if (m_Field1C) {
        ((Object*)value)->vfunc_04(1);
        m_Field1C = 0;
    }
    m_Field10.sub_006EBBD0();
    sub_006F5C50();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F732C, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventCondition::vfunc_02 (0x006F76C0, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F76C0
// what: Makes this event's command: takes memory from its command pool at 0x007F733C, sets the command up
// what: for this event there, and adds it (or nothing, when the pool is empty) to the list.
// tool: Claude Fable 5.2

// audio::SeqEventCondition::vfunc_02 (PC 0x006F76C0, 72 bytes)
extern "C" char DAT_007F733C[];   // the pool these commands come from
extern "C" char DAT_00773120[];   // the command's virtual table

void* __cdecl sub_006EE870(void* pool);

inline void* operator new(unsigned int size, void* pool)
{
    return sub_006EE870(pool);
}

namespace audio {

class SeqEventCondition;

struct Command
{
    Command(SeqEventCondition* event);
    void* m_Table;      // +0x00
    int m_Field04;      // +0x04
    SeqEventCondition* m_Event;   // +0x08
    int m_Field0C;      // +0x0C
    int m_Field10;      // +0x10
};

class Class_00700740
{
public:
    void sub_00700740(Command* command);
};

class SeqEventCondition
{
public:
    void vfunc_02(Class_00700740* a1);
    char m_pad00[0x1C];
    int m_Field1C;   // +0x1C
};

inline Command::Command(SeqEventCondition* event)
{
    m_Field0C = event->m_Field1C;
    m_Table = DAT_00773120;
    m_Event = event;
    m_Field10 = -1;
}

void SeqEventCondition::vfunc_02(Class_00700740* a1)
{
    a1->sub_00700740(new (DAT_007F733C) Command(this));
}

}

