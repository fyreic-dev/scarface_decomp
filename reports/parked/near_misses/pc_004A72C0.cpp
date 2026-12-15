// bin: pc
// va: 0x004A72C0
// verify: --match '??1Class_004A72C0@@'
// PARKED at 111/113 bytes (/G7; 31 of 33 instructions in place), research swarm study "destructors and constructors
// (T4)", 15 December 2026, re-checked for this archive the same day. SoundLoadSequence's destructor.
// Left: one scratch register: `lea eax,[esi+0xc]; push eax` in the game, `lea edx` here.
// Exact difference (jumps whose targets only shift left out):
//   +0x3F game: lea eax,[esi+0xc]; push eax
//         ours: lea edx,[esi+0xc]; push edx
// Tried, do not repeat: (T4) a local / no local, an inline helper taking the manager, Node* or void* parameters, an
// `int` return: 9 builds, permuter 60; (T3) permuter 120; (T6) return types int/bool/char/void*, an inline Remove(a,
// b), references, two helpers (9 builds); no code-neutral stepper for the scratch register is known.
// what:
// tool: Claude Opus 5.5 (research swarm, T4)

// sub_004A72C0 (PC 0x004A72C0, 113 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Field28
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

struct Object
{
    void sub_006F2A40(int);
    void sub_006F2C40(int);
};

extern "C" int DAT_0081CDAC;

class Class_0043D6E0
{
public:
    virtual ~Class_0043D6E0() {}
};

class Class_004A72C0 : public Class_0043D6E0
{
public:
    ~Class_004A72C0();
    int m_Field04; // +0x04
    char m_pad08[0x4];
    int m_Field0C; // +0x0C
    char m_pad10[0x18];
    Field28* m_Field28; // +0x28
};

Class_004A72C0::~Class_004A72C0()
{
    int t1;

    t1 = DAT_0081CDAC;
    ((Object*)(DAT_0081CDAC + 12))->sub_006F2C40((int)(&m_Field04));
    ((Object*)(t1 + 20))->sub_006F2A40((int)(&m_Field0C));
    m_Field28->vfunc_01();
    m_Field28 = 0;
}
