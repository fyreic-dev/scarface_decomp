// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventCrossFade.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventCrossFade::vfunc_00 (0x006FB040, 192 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FB040
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FB040.cpp --va 0x006FB040 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@SeqEventCrossFade@audio@@|vfunc_00@SeqEventCrossFade@audio@' --size 192

// Same machine code as audio::SeqEventCrossFade::vfunc_00 (0x002DD430), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventCrossFade::vfunc_00 (0x006FB040, 192 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field2C {
    bool sub_00700D90(int);
};

extern "C" bool __cdecl sub_006ECC20(int, int);
extern "C" bool __cdecl sub_006ED500(int, int);
extern "C" bool __cdecl sub_006F3300(int, int);
extern "C" bool __cdecl sub_006F33D0(int, int);
extern "C" bool __stdcall sub_006F5740(int);

namespace audio {

class SeqEventCrossFade {
  public:
    virtual int vfunc_00(int a1);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
    char m_pad20[0x8];
    int m_Field28;     // +0x28
    Field2C m_Field2C; // +0x2C
};

int SeqEventCrossFade::vfunc_00(int a1) {
    if (sub_006F5740(a1) && sub_006F33D0(a1, (int)&m_Field08) && sub_006F33D0(a1, (int)&m_Field0C) &&
        sub_006F33D0(a1, (int)&m_Field10) && sub_006F33D0(a1, (int)&m_Field14) && sub_006F3300(a1, (int)&m_Field18) &&
        sub_006F3300(a1, (int)(((char *)this) + 0x19)) && sub_006ECC20(a1, (int)&m_Field1C) &&
        sub_006ED500(a1, (int)&m_Field28) && m_Field2C.sub_00700D90(a1)) {
        return 1;
    }
    return 0;
}

} // namespace audio

// ============================================================================
// [VERIFIED] audio::SeqEventCrossFade::vfunc_03 (0x006FB240, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as audio::SeqEventNestTrack::vfunc_03 (PC 0x006F6960), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006FB240
// what: Returns a value kept in the game's data.
// tool: Claude Fable 5.2 (look-alike of pc 0x006DF7F0, names and addresses swapped)
// audio::SeqEventCrossFade::vfunc_03 (0x006FB240, 6 bytes)
extern "C" int DAT_0085D558;

namespace audio {

class SeqEventCrossFade
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
};

int SeqEventCrossFade::vfunc_03()
{
    return DAT_0085D558;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventCrossFade::vfunc_04 (0x006FB250, 53 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: audio::SeqEventCrossFade's deleting destructor: destroys the object, frees its memory when asked (flag bit 0), and returns it.
// ============================================================================
// Same machine code as audio::SeqEventCrossFade::vfunc_04 (0x002DD640), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventCrossFade::vfunc_04 (0x006FB250, 53 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field1C
{
    void sub_006EBBD0();
};

struct Field2C
{
    void sub_00700EE0();
};

extern "C" char DAT_007F7E38[];
extern "C" void __cdecl sub_006EE890(int, int);

namespace audio {

class SeqEventCrossFade
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual SeqEventCrossFade* vfunc_04(int a1);
    void sub_006F5730();
    char m_pad04[0x18];
    Field1C m_Field1C; // +0x1C
    char m_pad1D[0xF];
    Field2C m_Field2C; // +0x2C
};

SeqEventCrossFade* SeqEventCrossFade::vfunc_04(int a1)
{
    m_Field2C.sub_00700EE0();
    m_Field1C.sub_006EBBD0();
    sub_006F5730();
    if (a1 & 1) {
        sub_006EE890((int)DAT_007F7E38, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventCrossFade::vfunc_01 (0x006FB290, 194 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Loads a particle effect template and reports failure if any required read fails.
// ============================================================================
// bin: pc
// va: 0x006FB290
// what: Loads a particle effect template and reports failure if any required read fails.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FB290.cpp --va 0x006FB290 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@ParticleEffectTemplate@pure3d@@|vfunc_04@ParticleEffectTemplate@pure3d@' --size 194

// unit: same source as proto 0x002D0A90 (pure3d::ParticleEffectTemplate::vfunc_04): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the proto match), carried over by port_twins.py

// pure3d::ParticleEffectTemplate::vfunc_04 (Proto 0x002D0A90, 194 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field2C
{
    bool sub_00700D20(void*);
};

extern "C" bool __cdecl sub_006ECBD0(void*, int);
extern "C" bool __cdecl sub_006F3330(void*, bool);
extern "C" bool __cdecl sub_006F33F0(void*, int);

extern "C" int __cdecl sub_006EE9B0(void);

namespace pure3d {

class ParticleEffectTemplate
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(void* a1);
    bool sub_006F5760(void*);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    bool m_Field18; // +0x18
    bool m_Field19; // +0x19
    char m_pad1A[0x2];
    int m_Field1C; // +0x1C
    char m_pad20[0xC];
    Field2C m_Field2C; // +0x2C
};

int ParticleEffectTemplate::vfunc_04(void* a1)
{
    if (sub_006F5760(a1)) {
        if (!sub_006F33F0(a1, m_Field08)) return 0;
        if (!sub_006F33F0(a1, m_Field0C)) return 0;
        if (!sub_006F33F0(a1, m_Field10)) return 0;
        if (!sub_006F33F0(a1, m_Field14)) return 0;
        if (!sub_006F3330(a1, m_Field18)) return 0;
        if (!sub_006F3330(a1, m_Field19)) return 0;
        if (!sub_006ECBD0(a1, (int)(&m_Field1C))) return 0;
        if (!sub_006ECBD0(a1, sub_006EE9B0())) return 0;
        if (m_Field2C.sub_00700D20(a1)) {
            return 1;
        }
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] audio::SeqEventCrossFade::vfunc_02 (0x006FB360, 76 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FB360
// what: Makes this event's command: takes memory from its command pool at 0x007F7E40, sets the command up
// what: for this event there, and adds it (or nothing, when the pool is empty) to the list.
// tool: Claude Fable 5.2

// audio::SeqEventCrossFade::vfunc_02 (PC 0x006FB360, 76 bytes)
extern "C" char DAT_007F7E40[];   // the pool these commands come from
extern "C" char DAT_007738C8[];   // the command's virtual table

void* __cdecl sub_006EE870(void* pool);

inline void* operator new(unsigned int size, void* pool)
{
    return sub_006EE870(pool);
}

namespace audio {

class SeqEventCrossFade;

struct Command
{
    Command(SeqEventCrossFade* event)
    {
        m_Event = event;
        m_Field0C = 0;
        m_Field10 = false;
        m_Table = DAT_007738C8;
        m_Field14 = 0;
        m_Field18 = 0;
        m_Field1C = 0;
    }
    void* m_Table;      // +0x00
    SeqEventCrossFade* m_Event;   // +0x04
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

class SeqEventCrossFade
{
public:
    void vfunc_02(Class_007007A0* a1);

};

void SeqEventCrossFade::vfunc_02(Class_007007A0* a1)
{
    a1->sub_007007A0(new (DAT_007F7E40) Command(this));
}

}

