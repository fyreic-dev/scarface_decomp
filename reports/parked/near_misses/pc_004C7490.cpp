// bin: pc
// va: 0x004C7490
// PARKED at 142/145 bytes (/G7; 48 of 48 instructions in place; 151 bytes built), research swarm study "floats (T7)",
// 15 December 2026, re-checked for this archive the same day. Combines two signed amounts (a float min/max by sign).
// Left: the exits: the game merges the three `return b` exits into one block and the `?:` miss of the min into the
// first `return a`; cl keeps two `return b` blocks (151 bytes for 145), so three `jp` targets differ.
// Exact difference (jumps whose targets only shift left out):
//   +0x91 game: (nothing)
//         ours: fld dword ptr [esp+0xc]; pop ecx; ret
//   (3 jump(s) whose targets only shift)
// Tried, do not repeat: 15 spellings: if/else chains, inline Min/Max, a result variable, `else return`.
// what: Combines two signed amounts: the first when the second is about zero, the larger when both are positive, the more negative when both are negative, else the second.
// tool: claude-opus-5-5 (swarm2 T7), by hand

union FloatBits_004C7490
{
    float f;
    unsigned int i;
};

inline float Abs(float x) { FloatBits_004C7490 u; u.f = x; u.i &= 0x7FFFFFFF; return u.f; }

float __cdecl sub_004C7490(float a1, float a2)
{
    if (Abs(a2) <= 0.00001f) return a1;
    if (a2 >= 0.0f && a1 >= 0.0f) return (a2 < a1) ? a1 : a2;
    if (a2 < 0.0f && a1 < 0.0f) return (a2 < a1) ? a2 : a1;
    return a2;
}
