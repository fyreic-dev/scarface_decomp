// bin: pc
// va: 0x0044F710
// PARKED at 177/186 bytes (/G7; 61 of 70 instructions in place), research swarm study "census, first half (T0)", 15
// December 2026, re-checked for this archive the same day. Class_0044F710: a distance test against a map cell, the
// float passed through `?:`.
// Left: register choice: the game keeps the map pointer in ESI and the cell in DX (`mov esi,[esp+0xc]`, `mov
// dx,[esp+0x10]`), ours EDX and SI; and two later argument pushes go through EAX in the game, ECX here.
// Exact difference (jumps whose targets only shift left out):
//   +0x24 game: mov esi,[esp+0xc]; mov eax,[esi+0x24]
//         ours: mov edx,[esp+0xc]; mov eax,[edx+0x24]
//   +0x2F game: mov dx,word ptr [esp+0x10]; cmp dx,word ptr [esi+0x28]
//         ours: mov si,word ptr [esp+0x10]; cmp si,word ptr [edx+0x28]
//   +0x3A game: movzx edx,dx
//         ours: movzx edx,si
//   (2 more place(s) like these)
// Tried, do not repeat: thiscall rewrite, ORDER B magnitude (rule R12), `f(c ? d : 0.0f)` (rule R13); an inline
// IsKind1, the cells in a local, an `int` cell; permuter 400 tries; self = this (this pass): no change.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

#include <math.h>
extern "C" float DAT_0072F994;
short __cdecl sub_00449720(float);

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector operator-(const Vector& o) const { return Vector(x - o.x, y - o.y, z - o.z); }
    float Magnitude() const { return (float)sqrt(y * y + (x * x + z * z)); }
};
}

struct Class_0044F710_Map
{
    char m_pad00[0x24];
    unsigned char* m_Cells; // +0x24
    unsigned short m_Count; // +0x28
};

class Class_0044F710
{
public:
    short sub_0044F710(Class_0044F710_Map* map, unsigned short cell, const math::Vector& p);
    math::Vector m_Pos;  // +0x00
    float m_Radius;      // +0x0C
    char m_pad10[0x8];
    bool m_Field18;      // +0x18
};

short Class_0044F710::sub_0044F710(Class_0044F710_Map* map, unsigned short cell, const math::Vector& p)
{
    if (p.y < DAT_0072F994)
        return -1;
    if (m_Field18 && map->m_Cells && cell < map->m_Count && (map->m_Cells[cell] & 0xF) == 1)
        return 0;
    float d = m_Radius - (m_Pos - p).Magnitude();
    return sub_00449720(DAT_0072F994 < d ? d : 0.0f);
}
