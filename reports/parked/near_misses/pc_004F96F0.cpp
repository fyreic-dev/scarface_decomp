// bin: pc
// va: 0x004F96F0
// verify: --match '??0DriversSmartCollection@@'
// PARKED at 78/94 bytes (/G7; 28 of 29 instructions in place), research swarm study "census, second half (T1)", 15
// December 2026, re-checked for this archive the same day. DriversSmartCollection's constructor (class from
// class_map_pc.json).
// Left: the vtable store: `mov [esi],0x73EA64` right after the base constructor in the game (+0x29), at the end here
// (+0x3D); the vtable is tied under the real class name only.
// Exact difference (jumps whose targets only shift left out):
//   +0x29 game: mov dword ptr [esi],0x73ea64
//         ours: (nothing)
//   +0x3D game: (nothing)
//         ours: mov dword ptr [esi],0
// Tried, do not repeat: permuter 300 tries; doctor; the real class name (this pass): bytes the same.
// Next: the stores after the base call as a member struct with its own inline constructor (COMPILER_NOTES rules on
// stores that a vtable store does not cross).
// what:
// tool: Claude Opus 5.5 (research swarm, T1)

// sub_004F96F0 (PC 0x004F96F0, 94 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field1C
{
    void sub_004F95E0(int);
};

extern "C" char DAT_0073EA58[];

class __declspec(novtable) Class_004F9690
{
public:
    Class_004F9690(int a1) { sub_004F95E0(a1); }
    void sub_004F95E0(int);
    ~Class_004F9690();
    virtual void vfunc_00();
};

class DriversSmartCollection : public Class_004F9690
{
public:
    DriversSmartCollection(int a1);
    char m_pad04[0x18];
    Field1C m_Field1C; // +0x1C
};

DriversSmartCollection::DriversSmartCollection(int a1)
    : Class_004F9690(a1)
{
    m_Field1C.sub_004F95E0(a1);
    *(int*)((char*)this + 0x1C) = (int)DAT_0073EA58;
}
