// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropSnapToWaterTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropSnapToWaterTemplate::vfunc_00 (0x0060CC90, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropSnapToWaterTemplate::vfunc_00 (0x0060CC90, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082C59C[];

class StatePropSnapToWaterTemplate
{
public:
    virtual void* vfunc_00();
};

void* StatePropSnapToWaterTemplate::vfunc_00()
{
    return DAT_0082C59C;
}

// ============================================================================
// [VERIFIED] StatePropSnapToWaterTemplate::vfunc_29 (0x0060CCB0, 140 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: StatePropSnapToWaterTemplate: for a source with a value, builds a snap-to-water record holding that value and this template's data and hands it to the sink.
// ============================================================================
// bin: pc
// va: 0x0060CCB0
// what: StatePropSnapToWaterTemplate: for a source with a value, builds a snap-to-water record holding that value and this template's data and hands it to the sink.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0060CCB0.cpp --va 0x0060CCB0 --bin pc --match '?vfunc_29@StatePropSnapToWaterTemplate@@'

// StatePropSnapToWaterTemplate::vfunc_29 (PC 0x0060CCB0, 140 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Sink
{
    void sub_004ACA40(void*);
};

struct Source
{
    char m_pad00[0xC8];
    int m_FieldC8; // +0xC8
};

class Class_004AC9F0
{
public:
    Class_004AC9F0();
    virtual ~Class_004AC9F0();
};

class Class_0075E320 : public Class_004AC9F0
{
public:
    Class_0075E320(int value, void* owner) : m_Field04(value), m_Field08(owner), m_Field0C(false) {}
    virtual ~Class_0075E320();
    int m_Field04; // +0x04
    void* m_Field08; // +0x08
    bool m_Field0C; // +0x0C
};

class StatePropSnapToWaterTemplate
{
public:
    virtual void vfunc_29(Source* a1, Sink* a2);
    char m_pad04[0x20];
    char m_Field24[4]; // +0x24
};

void StatePropSnapToWaterTemplate::vfunc_29(Source* a1, Sink* a2)
{
    if (a1) {
        int value = a1->m_FieldC8;
        if (value)
            a2->sub_004ACA40(new Class_0075E320(value, m_Field24));
    }
}

// ============================================================================
// [VERIFIED] StatePropSnapToWaterTemplate::vfunc_01 (0x0060CEF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropSnapToWaterTemplate::vfunc_01 (0x0060CEF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060CCA0(void);
extern "C" void __cdecl sub_0043CE70(int);

class StatePropSnapToWaterTemplate
{
public:
    virtual void vfunc_00();
    virtual StatePropSnapToWaterTemplate* vfunc_01(int a1);
};

StatePropSnapToWaterTemplate* StatePropSnapToWaterTemplate::vfunc_01(int a1)
{
    sub_0060CCA0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

