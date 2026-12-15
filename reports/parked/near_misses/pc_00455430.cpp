// bin: pc
// va: 0x00455430
// verify: --match '??0RoadGraph@@'
// PARKED at 197/235 bytes (/G7; 64 of 65 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. RoadGraph's constructor (class from class_map_pc.json).
// Left: the vtable store: `mov [esi],0x73756C` at +0x25 in the game, at +0x54 here (after the member set-up), where
// the check cannot tie it, so the listing below shows a raw value; 64 of 65 instructions are the game's.
// Exact difference (jumps whose targets only shift left out):
//   +0x25 game: mov dword ptr [esi],0x73756c
//         ours: (nothing)
//   +0x54 game: (nothing)
//         ours: mov dword ptr [esi],0x18245c89
// Tried, do not repeat: the permuter's best (326 tries, 153 -> 197; this file); autosteer on the starter (14
// variants); the real class name (this pass): bytes the same.
// Next: the members set up before the vtable store as member structs with their own inline constructors, or a base
// class (COMPILER_NOTES rules on vtable stores in constructors).
// what:
// tool: Claude Opus 5.5 (research swarm, T0), through the permuter

// sub_00455430 (PC 0x00455430, 235 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field30
{
    void sub_004BF590(int);
};

extern "C" char sub_00454260[];
extern "C" char sub_0050C7C0[];
void __stdcall sub_0070284D(int, int, int, int, int);

class __declspec(novtable) Class_0043D6E0
{
public:
    Class_0043D6E0(unsigned short b1, unsigned short b2, int b3, int b4, bool b5, int b6, int b7, int b8, int b9) { sub_006683F0(); m_Field0C = b1; m_Field0E = b2; m_Field10 = b3; m_Field14 = b4; m_Field18 = b5; m_Field1C = b6; m_Field20 = b7; m_Field24 = b8; m_Field28 = b9; }
    void sub_006683F0();
    ~Class_0043D6E0();
    virtual void vfunc_00();
    char m_pad04[0x8];
    unsigned short m_Field0C; // +0x0C
    unsigned short m_Field0E; // +0x0E
    int m_Field10; // +0x10
    int m_Field14; // +0x14
    bool m_Field18; // +0x18
    char m_pad19[0x3];
    int m_Field1C; // +0x1C
    int m_Field20; // +0x20
    int m_Field24; // +0x24
    int m_Field28; // +0x28
};

class RoadGraph : public Class_0043D6E0
{
public:
    __forceinline void PermHelper1()
    {
        m_Field74 = 0;
        m_Field78 = 0;
        m_Field7C = 0;
        m_Field80 = 0;
        int& ref1 = m_Field84;
        sub_0070284D((int)(&ref1), 16, 24, (int)sub_00454260, (int)sub_0050C7C0);
    }
    RoadGraph();
    bool m_Field2C; // +0x2C
    char m_pad2D[0x3];
    Field30 m_Field30; // +0x30
    char m_pad31[0x3];
    int m_Field34; // +0x34
    int m_Field38; // +0x38
    int m_Field3C; // +0x3C
    int m_Field40; // +0x40
    int m_Field44; // +0x44
    int m_Field48; // +0x48
    int m_Field4C; // +0x4C
    int m_Field50; // +0x50
    int m_Field54; // +0x54
    int m_Field58; // +0x58
    int m_Field5C; // +0x5C
    int m_Field60; // +0x60
    int m_Field64; // +0x64
    char m_pad68[0x4];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    long m_Field78; // +0x78
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    char m_pad88[0x1EC];
    bool m_Field274; // +0x274
    bool m_Field275; // +0x275
    bool m_Field276; // +0x276
    bool m_Field277; // +0x277
};

RoadGraph::RoadGraph()
    : Class_0043D6E0(0, 0, 0, 0, 0, 0x41C80000, 0, 0, 0)
{
    int local_C;

    m_Field2C = false;
    m_Field30.sub_004BF590(0);
    m_Field3C = 1;
    m_Field40 = 1;
    m_Field34 = 0;
    m_Field38 = 0;
    for (int i2 = 0; i2 < 3; i2++) (&m_Field44)[i2] = 0;
    m_Field50 = 0x41700000;
    m_Field54 = 0x40A00000;
    m_Field64 = 0; m_Field6C = 0;
    m_Field70 = 0;
    PermHelper1();
    m_Field275 = false;
    m_Field276 = false;
    m_Field277 = false;
    m_Field274 = true;
    for (int i1 = 0; i1 < 3; i1++) (&m_Field58)[i1] = 0;
}
