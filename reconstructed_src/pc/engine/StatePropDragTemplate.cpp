// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropDragTemplate.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropDragTemplate::vfunc_00 (0x0060CB80, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropDragTemplate::vfunc_00 (0x0060CB80, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082C570[];

class StatePropDragTemplate
{
public:
    virtual void* vfunc_00();
};

void* StatePropDragTemplate::vfunc_00()
{
    return DAT_0082C570;
}

// ============================================================================
// [VERIFIED] StatePropDragTemplate::vfunc_29 (0x0060CBA0, 132 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: StatePropDragTemplate: for a given source, builds a drag record holding the source's value and this template's data and hands it to the sink.
// ============================================================================
// bin: pc
// va: 0x0060CBA0
// what: StatePropDragTemplate: for a given source, builds a drag record holding the source's value and this template's data and hands it to the sink.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_0060CBA0.cpp --va 0x0060CBA0 --bin pc --match '?vfunc_29@StatePropDragTemplate@@'

// StatePropDragTemplate::vfunc_29 (PC 0x0060CBA0, 132 bytes)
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

class Class_0075E20C : public Class_004AC9F0
{
public:
    Class_0075E20C(int value, void* owner) : m_Field04(value), m_Field08(owner) {}
    virtual ~Class_0075E20C();
    int m_Field04; // +0x04
    void* m_Field08; // +0x08
};

class StatePropDragTemplate
{
public:
    virtual void vfunc_29(Source* a1, Sink* a2);
    char m_pad04[0x20];
    char m_Field24[4]; // +0x24
};

void StatePropDragTemplate::vfunc_29(Source* a1, Sink* a2)
{
    if (a1)
        a2->sub_004ACA40(new Class_0075E20C(a1->m_FieldC8, m_Field24));
}

// ============================================================================
// [VERIFIED] StatePropDragTemplate::vfunc_01 (0x0060CED0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StatePropDragTemplate::vfunc_01 (0x0060CED0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060CB90(void);
extern "C" void __cdecl sub_0043CE70(int);

class StatePropDragTemplate
{
public:
    virtual void vfunc_00();
    virtual StatePropDragTemplate* vfunc_01(int a1);
};

StatePropDragTemplate* StatePropDragTemplate::vfunc_01(int a1)
{
    sub_0060CB90();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

