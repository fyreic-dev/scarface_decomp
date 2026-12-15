// bin: pc
// va: 0x004028F0
// PARKED at 82/115 bytes (/G7; 40 of 42 instructions in place; 117 bytes built), research swarm study "census, first
// half (T0)", 15 December 2026, re-checked for this archive the same day. A free function on three math::Vector
// arguments writing a fourth (cross products and a safe normalise).
// Left: the x87 order of one product: the game `fxch st(1); fmul [esp]`, ours `fld [esp]; fmul st(2)` and a later
// `fstp st(0)` (117 bytes for 115).
// Exact difference (jumps whose targets only shift left out):
//   +0x4A game: fxch st(1); fmul dword ptr [esp]
//         ours: fld dword ptr [esp]; fmul st(2)
//   +0x54 game: (nothing)
//         ours: fstp st(0)
// Tried, do not repeat: the vectors as math::Vector with by-value operators (rule R1), Cross returning by value and
// CrossProduct in place; one hand round, no permuter run.
// what:
// tool: Claude Opus 5.5 (research swarm, T0)

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector operator-(const Vector& o) const { return Vector(x - o.x, y - o.y, z - o.z); }
    Vector Cross(const Vector& o) const { return Vector(y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x); }
    void CrossProduct(const Vector& o)
    {
        float cx = y * o.z - z * o.y;
        float cy = z * o.x - x * o.z;
        float cz = x * o.y - y * o.x;
        x = cx;
        y = cy;
        z = cz;
    }
    float NormalizeSafe();
};
}
inline void CrossOut(math::Vector* r, const math::Vector& u, const math::Vector& v)
{
    r->x = u.y * v.z - u.z * v.y;
    r->y = u.z * v.x - u.x * v.z;
    r->z = u.x * v.y - u.y * v.x;
}

void __cdecl sub_004028F0(const math::Vector& a, const math::Vector& b, const math::Vector& c, math::Vector* out)
{
    CrossOut(out, a - b, a - c);
    out->NormalizeSafe();
}
