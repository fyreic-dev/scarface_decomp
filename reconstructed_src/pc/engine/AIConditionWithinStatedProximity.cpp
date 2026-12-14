// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AIConditionWithinStatedProximity.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AIConditionWithinStatedProximity::vfunc_04 (0x0052DD90, 109 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Says whether the two tracked positions are within the stated distance of each other (compares squared distances).
// ============================================================================
// bin: pc
// va: 0x0052DD90
// what: Says whether the two tracked positions are within the stated distance of each other (compares squared distances).
// tool: Claude Opus 5.5 (matching swarm)
// verify: --match ?vfunc_04@AIConditionWithinStatedProximity@@

struct Vector
{
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector operator-(const Vector& o) const { return Vector(x - o.x, y - o.y, z - o.z); }
    float LengthSquared() const { return x * x + y * y + z * z; }
    float x, y, z;
};

// A position that follows an object: refreshed from it on demand.
class Class_004016E0
{
public:
    const Vector* GetPosition()
    {
        if (m_Field10 || m_Field00)
            sub_004015D0();
        return &m_Field04;
    }
    void sub_004015D0();
    int m_Field00;
    Vector m_Field04;
    int m_Field10;
};

class AIConditionWithinStatedProximity
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    int m_Field04;
    Class_004016E0 m_Field08;
    Class_004016E0 m_Field1C;
    float m_Field30;
};

int AIConditionWithinStatedProximity::vfunc_04()
{
    const Vector* to = m_Field1C.GetPosition();
    const Vector* from = m_Field08.GetPosition();
    if ((*from - *to).LengthSquared() <= m_Field30)
        return 1;
    return 0;
}

