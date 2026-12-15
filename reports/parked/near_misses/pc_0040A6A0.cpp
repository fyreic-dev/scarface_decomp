// bin: pc
// va: 0x0040A6A0
// PARKED at 24/26 bytes (/G7; 8 of 10 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Class_0040A6A0: is +0x08's +0x50 the global at 0x825A78.
// Left: `mov edx,[ecx+8]; cmp [edx+0x50],eax` in the game (ECX kept), ours `mov ecx,[ecx+8]; cmp [ecx+0x50],eax`.
// Exact difference (jumps whose targets only shift left out):
//   +0x9 game: mov edx,[ecx+8]; cmp [edx+0x50],eax
//        ours: mov ecx,[ecx+8]; cmp [ecx+0x50],eax
// Tried, do not repeat: 6 spellings (an inline getter, locals, the test either way round), permuter 400 tries,
// autosteer (self = this): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

struct Class_0040A6A0_Obj { char pad[0x50]; int m_Field50; };
extern "C" int DAT_00825A78;

class Class_0040A6A0
{
public:
    int sub_0040A6A0();
    Class_0040A6A0_Obj* Get() { return m_Field08; }
    char m_pad00[0x8];
    Class_0040A6A0_Obj* m_Field08; // +0x08
};

int Class_0040A6A0::sub_0040A6A0()
{
    if (DAT_00825A78 && m_Field08->m_Field50 == DAT_00825A78) return 1; return 0;
}
