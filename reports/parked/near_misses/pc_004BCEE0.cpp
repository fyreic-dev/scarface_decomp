// bin: pc
// va: 0x004BCEE0
// PARKED at 200/200 bytes (/G7; 54 of 54 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Builds a temporary Class_006EBBD0 and copies it into a
// local (three exception states).
// Left: nothing in the bytes: all 200 are the game's; the check stops at one address it cannot tie, the unwind entry
// of the temporary (the game's funclet calls 0x00427200, ours 0x006EBBD0).
// Exact difference: none in the instructions; see Left.
// Tried, do not repeat: the temporary passed through `inline const T& Ref(const T& x)` so cl does not elide the copy
// (rule R20); `T local(T(a1, 1))`, `T local = T(a1, 1)` and a cast are elided (168 bytes); a derived class with an
// inline destructor broke the bytes (208); permuter 400 tries.
// Next: the temporary as a class whose destructor is 0x00427200 and whose copy constructor is 0x006EB9B0 (two
// classes, one for each address).
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

// sub_004BCEE0 (PC 0x004BCEE0, 200 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 3 object(s) with destructors (reports/eh_frames_pc.json).

struct Object
{
    void sub_004A1500(int);
};

class Class_006EBBD0
{
public:
    Class_006EBBD0(int a1, int a2) { sub_006EB7A0(a1, a2); }
    Class_006EBBD0(const Class_006EBBD0& o) { sub_006EB9B0((int)&o); }
    void sub_006EB7A0(int, int);
    void sub_006EB9B0(int);
    ~Class_006EBBD0();
    int sub_006EB6D0();
    void sub_006EB9D0(int);
    char m_pad00[0xC];
};

extern "C" unsigned char DAT_0081D844;
void __cdecl sub_004BC4D0(int, int, int, int, int, int, int);
int __cdecl sub_006F2AF0(int);

inline const Class_006EBBD0& Ref(const Class_006EBBD0& x) { return x; }

void __cdecl sub_004BCEE0(int a1, int a2, int a3, int a4)
{
    int local_2C[2];

    if (DAT_0081D844) {
        Class_006EBBD0 local_24(Ref(Class_006EBBD0(a1, 1)));
        local_24.sub_006EB9D0(sub_006F2AF0((int)(&local_24)));
        ((Object*)((int)(&local_2C[0])))->sub_004A1500(local_24.sub_006EB6D0());
        sub_004BC4D0(1, local_2C[0], local_2C[1], a2, a3, a4, 0);
    }
}
