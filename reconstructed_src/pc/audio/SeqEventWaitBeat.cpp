// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventWaitBeat.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventWaitBeat::vfunc_00 (0x006F7BC0, 65 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7BC0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7BC0.cpp --va 0x006F7BC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventWaitBeat@audio@@|vfunc_00@SeqEventWaitBeat@audio@' --size 65

// Same machine code as audio::SeqEventWaitBeat::vfunc_00 (0x002D9FE0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventWaitBeat::vfunc_00 (0x006F7BC0, 65 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08 {
    bool sub_00700D90(int);
};

extern "C" bool __cdecl sub_006ED500(int, int);
extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventWaitBeat {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
    char m_pad09[0x7];
    int m_Field10; // +0x10
};

int SeqEventWaitBeat::vfunc_00(int a1) {
    if (sub_006F5740(a1)) {
        if (sub_006ED500(a1, (int)(&m_Field10))) {
            if (m_Field08.sub_00700D90(a1)) {
                return 1;
            }
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventWaitBeat::vfunc_03 (0x006F7D80, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006F7D80
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventWaitBeat::vfunc_03 (0x006F7D80, 6 bytes)
extern "C" int DAT_0085D510;

namespace audio {

class SeqEventWaitBeat
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventWaitBeat::vfunc_03()
{
    return DAT_0085D510;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventWaitBeat::vfunc_04 (0x006F7D90, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_04 (0x002D8D90), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventWaitBeat::vfunc_04 (0x006F7D90, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_00700EE0();
};

extern "C" char DAT_007F7470[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventWaitBeat
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual SeqEventWaitBeat* vfunc_04(int a1);
    void sub_006F5730();
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
};

SeqEventWaitBeat* SeqEventWaitBeat::vfunc_04(int a1)
{
    m_Field08.sub_00700EE0();
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7470, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventWaitBeat::vfunc_01 (0x006F7DC0, 67 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads this wait-for-beat event from a stream: three reads in a row (0x2D6A20, 0x2CEFF0, 0x2E26B0 on +0x08); 1 when all work, else 0.
// ============================================================================
// bin: pc
// va: 0x006F7DC0
// what: Reads this wait-for-beat event from a stream: three reads in a row (0x2D6A20, 0x2CEFF0, 0x2E26B0 on +0x08); 1 when all work, else 0.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F7DC0.cpp --va 0x006F7DC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match vfunc_01@SeqEventWaitBeat@audio@ --size 67

// origin-what: Reads this wait-for-beat event from a stream: three reads in a row (0x2D6A20, 0x2CEFF0, 0x2E26B0 on +0x08); 1 when all work, else 0.
// origin-how: twin
// unit: byte twin of xb 0x002DA1E0 (xb_002DA1E0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

struct Field08 {
    bool sub_00700D20(int);
};

extern "C" bool __cdecl sub_006ECBD0(int, int);
extern "C" int __cdecl sub_006EE9B0();

namespace audio {

class SeqEventWaitBeat {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01(int a1);
    bool sub_006F5760(int a1); // the base class's read
    char m_pad04[0x4];
    Field08 m_Field08; // +0x08
};

int SeqEventWaitBeat::vfunc_01(int a1) {
    if (sub_006F5760(a1)) {
        if (sub_006ECBD0(a1, sub_006EE9B0())) {
            if (m_Field08.sub_00700D20(a1)) {
                return 1;
            }
        }
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventWaitBeat::vfunc_02 (0x006F7E10, 73 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F7E10
// what: Makes this event's command: takes memory from its command pool at 0x007F7478, sets the command up
// what: for this event there, and adds it (or nothing, when the pool is empty) to the list.
// tool: Claude Fable 5.2

// audio::SeqEventWaitBeat::vfunc_02 (PC 0x006F7E10, 73 bytes)
extern "C" char DAT_007F7478[];   // the pool these commands come from
extern "C" char DAT_00773234[];   // the command's virtual table

void* __cdecl sub_006EE870(void* pool);

inline void* operator new(unsigned int size, void* pool)
{
    return sub_006EE870(pool);
}

namespace audio {

class SeqEventWaitBeat;

struct Command
{
    Command(SeqEventWaitBeat* event)
    {
        m_Event = event;
        m_Field0C = 0;
        m_Field10 = false;
        m_Table = DAT_00773234;
        m_Field14 = 0;
        m_Field18 = 0;
    }
    void* m_Table;      // +0x00
    SeqEventWaitBeat* m_Event;   // +0x04
    int m_Field08;      // +0x08
    int m_Field0C;      // +0x0C
    bool m_Field10;     // +0x10
    int m_Field14;      // +0x14
    int m_Field18;      // +0x18
    int m_Field1C;      // +0x1C
    bool m_Field20;     // +0x20
};

class Class_007007A0
{
public:
    void sub_007007A0(Command* command);
};

class SeqEventWaitBeat
{
public:
    void vfunc_02(Class_007007A0* a1);

};

void SeqEventWaitBeat::vfunc_02(Class_007007A0* a1)
{
    a1->sub_007007A0(new (DAT_007F7478) Command(this));
}

}

