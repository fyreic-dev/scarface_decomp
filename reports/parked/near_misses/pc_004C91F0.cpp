// bin: pc
// va: 0x004C91F0
// PARKED at 90/92 bytes (/G7; 28 of 30 instructions in place), research swarm study "floats (T7)", 15 December 2026,
// re-checked for this archive the same day. Class_004C91F0: fades a value between two marks, scaled by a1's +0x0C.
// Left: one register: at the join the game loads `p` into EAX (`mov eax,[esp+4]; fmul [eax+0xc]`), ours into ECX (ECX
// = this is dead there in both).
// Exact difference (jumps whose targets only shift left out):
//   +0x52 game: mov eax,[esp+4]; fmul dword ptr [eax+0xc]
//         ours: mov ecx,[esp+4]; fmul dword ptr [ecx+0xc]
// Tried, do not repeat: 12 spellings: a reference, `*=`, the `+=` split, an else-return, operand orders; self = this
// (this pass): no change.
// what: Fades a value by a position between two marks: zero below the first, a blend of two levels between them, the second level above; scaled by the object's +0x0C.
// tool: claude-opus-5-5 (swarm2 T7), by hand

struct Obj_004C91F0 { char m_pad00[0xC]; float m_Field0C; };

class Class_004C91F0
{
public:
    float sub_004C91F0(const Obj_004C91F0& a1, float a2);
    char m_pad00[0x1C];
    float m_Field1C; // +0x1C
    float m_Field20; // +0x20
    char m_pad24[0x4];
    float m_Field28; // +0x28
    float m_Field2C; // +0x2C
};

float Class_004C91F0::sub_004C91F0(const Obj_004C91F0& a1, float a2)
{
    float v = 0.0f;
    if (a2 >= m_Field1C) {
        if (a2 >= m_Field28) return m_Field2C * a1.m_Field0C;
        float t = (a2 - m_Field1C) / (m_Field28 - m_Field1C);
        v = (1.0f - t) * m_Field20 + t * m_Field2C;
    }
    return v * a1.m_Field0C;
}
