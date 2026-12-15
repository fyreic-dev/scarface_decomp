// bin: pc
// va: 0x0051DCB0
// PARKED at 207/209 bytes (/G7; 70 of 72 instructions in place), research swarm study "exception frames (T3)", 15
// December 2026, re-checked for this archive the same day. Class_0051DCB0 (one exception object; calls 0x6DC230 with
// a name).
// Left: one register: the vtable load `mov eax,[ebx]; call [eax]` in the game, `mov edx,[ebx]; call [edx]` here.
// Exact difference (jumps whose targets only shift left out):
//   +0x4C game: mov eax,[ebx]
//         ours: mov edx,[ebx]
//   +0x50 game: call dword ptr [eax]
//         ours: call dword ptr [edx]
// Tried, do not repeat: named locals before it move it but also move the next two loads; permuter 150 tries; self =
// this (this pass): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T3)

// sub_0051DCB0 (PC 0x0051DCB0, 209 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Class_00573430;
struct Info_0051DCB0 { char m_Pad00[0x18]; int m_Field18; };
struct Class_00573430
{
    virtual Info_0051DCB0* vfunc_00();
    void sub_00573430(int);
    int m_Field04;
    int m_Field08;                                  // +0x08 a name
    int m_Field0C;                                  // +0x0C an id
};
struct Entry_0051DC50;

extern "C" char DAT_0074117C[];
int __cdecl sub_006DC230(const char* name, int a2);

class Class_0051DCB0
{
public:
    void sub_0051DCB0(Class_00573430* a1);
    void sub_0051CCA0(Class_00573430* a1, Entry_0051DC50* entry);
    Entry_0051DC50* sub_0051DC50(int id);
};

void Class_0051DCB0::sub_0051DCB0(Class_00573430* a1)
{
    Entry_0051DC50* entry = sub_0051DC50(a1->m_Field0C);
    if (!entry) {
        if (a1->m_Field08) {
            entry = sub_0051DC50(sub_006DC230((const char*)a1->m_Field08, 0));
            if (entry)
                goto found;
        }
        entry = sub_0051DC50(a1->vfunc_00()->m_Field18);
        if (!entry) {
            static int s_00823AA8 = sub_006DC230(DAT_0074117C, 0);
            entry = sub_0051DC50(s_00823AA8);
            if (!entry)
                return;
            goto use;
        }
    }
found:
    a1->sub_00573430(1);
use:
    sub_0051CCA0(a1, entry);
}
