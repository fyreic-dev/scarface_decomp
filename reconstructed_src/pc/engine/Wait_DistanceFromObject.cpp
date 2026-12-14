// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Wait_DistanceFromObject.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandWaits::Wait_DistanceFromObject::vfunc_01 (0x00547870, 135 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resolves a target and tests whether its distance from the source exceeds the stored radius, optionally inverting the result.
// ============================================================================
// bin: pc
// va: 0x00547870
// what: Resolves a target and tests whether its distance from the source exceeds the stored radius, optionally inverting the result.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007B8C8C[];
extern "C" int __cdecl sub_00443A30(int, int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

struct S_00547870 {
    char pad00[0x64];
    float f64;
    float f68;
    float f6c;
};

class Class_00547870 {
public:
    bool sub_00547870(int a1, S_00547870* a2);
    char pad00[0xc];
    int m_0c;
    float m_10;
    unsigned char m_14;
};

bool Class_00547870::sub_00547870(int a1, S_00547870* a2) {
    bool r = false;
    int value = sub_00443A30(m_0c, 0);
    int ptr = sub_007027CC(value, 0, (int)DAT_007B8C70, (int)DAT_007B8C8C, 0);
    if (ptr != 0) {
        S_00547870* p = (S_00547870*)ptr;
        float dx = a2->f64 - p->f64;
        float dy = a2->f68 - p->f68;
        float dz = a2->f6c - p->f6c;
        r = (dx * dx + dy * dy + dz * dz) > m_10 * m_10;
        if (m_14 != 0) {
            r=!r;
        }
    }
    return r;
}

