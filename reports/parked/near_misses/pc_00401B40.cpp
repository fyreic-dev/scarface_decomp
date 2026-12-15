// bin: pc
// va: 0x00401B40
// PARKED at 49/60 bytes (/G7; 23 of 24 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Class_00401B40: calls 0x462370 with the member at +0xB4,
// else +0xAC, and +0x60.
// Left: `push edi` placed in the entry block in the game (the early exit runs through `pop edi`); ours pushes it
// after the test (shrink-wrapped).
// Exact difference (jumps whose targets only shift left out):
//   +0xB game: push edi
//        ours: (nothing)
//   +0x18 game: (nothing)
//         ours: push edi
//   (2 jump(s) whose targets only shift)
// Tried, do not repeat: 5 spellings of the `m_B4 ? m_B4 : m_AC` test, permuter 400 tries; autosteer (self = this): no
// change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

extern "C" int __cdecl sub_00462370(int, int);

class Class_00401B40
{
public:
    void sub_00401B40();
    char m_Pad00[0x60];
    char m_Field60[0x4C]; // +0x60
    int m_FieldAC; // +0xAC
    int m_FieldB0; // +0xB0
    int m_FieldB4; // +0xB4
};

void Class_00401B40::sub_00401B40()
{
    int p = m_FieldB4;
    if (!p)
        p = m_FieldAC;
    if (p) {
        sub_00462370(p, (int)m_Field60);
        int q = m_FieldB0;
        if (q)
            sub_00462370(q, (int)m_Field60);
    }
}
