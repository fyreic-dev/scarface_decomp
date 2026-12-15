// bin: pc
// va: 0x005694C0
// PARKED at 83/92 bytes (/G7; 29 of 38 instructions in place), research swarm study "switches and loops (T8)", 15
// December 2026, re-checked for this archive the same day. NISCamera::Extend (a jump table).
// Left: the game keeps `this` in EBP and never touches EBX (`push ebp; mov ebp,ecx`), ours EBX: the sign of a value
// that sat in BL and was removed after allocation.
// Exact difference (jumps whose targets only shift left out):
//   +0x0 game: push ebp; mov ebp,ecx; mov eax,[ebp+0xac]
//        ours: push ebx; mov ebx,ecx; mov eax,[ebx+0xac]
//   +0x17 game: pop ebp
//         ours: pop ebx
//   +0x1A game: lea eax,[ebp+0x164]
//         ours: lea eax,[ebx+0x164]
//   (4 more place(s) like these)
// Tried, do not repeat: (T8) a `bool result` local gives EBP for `this` but keeps BL (5/92); a flag tested after the
// join (21/92); three 1-bit bit-field clears for `&= 0x73`, a pointer to the member, an inline Inner() holding the
// switch (not expanded), an inline Ext() holding the copy (kept out of line); (T1) doctor, permuter 300 tries;
// autosteer.
// what:
// tool: Claude Opus 5.5 (research swarm, T8)

// sub_005694C0 (PC 0x005694C0, 92 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

#include <string.h>

struct Field164
{
    void sub_005690D0();
};

class Class_005694C0
{
public:
    bool sub_005694C0();
    char m_pad00[0xAC];
    int m_FieldAC; // +0xAC
    char m_padB0[0x4];
    unsigned char m_FieldB4; // +0xB4
    char m_padB5[0x3];
    bool m_FieldB8; // +0xB8
    char m_padB9[0x13];
    int m_FieldCC; // +0xCC
    char m_padD0[0x94];
    Field164 m_Field164; // +0x164
};

bool Class_005694C0::sub_005694C0()
{
    switch (m_FieldAC) {
    case 0:
    case 3:
        return false;
    case 2:
        memcpy(&m_FieldCC, &m_Field164, 152);
        m_Field164.sub_005690D0();
        m_FieldB4 &= 115;
    case 1:
        m_FieldB8 = true;
    }
    return true;
}
