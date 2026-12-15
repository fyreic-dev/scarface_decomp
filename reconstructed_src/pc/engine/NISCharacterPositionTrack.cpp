// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NISCharacterPositionTrack.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NISCharacterPositionTrack::vfunc_08 (0x00598F60, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SpeedCondition::vfunc_08 (0x000DD280), which was matched first;
// its addresses and names were swapped for this function's.
// NISCharacterPositionTrack::vfunc_08 (0x00598F60, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00827430;

class NISCharacterPositionTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
};

int NISCharacterPositionTrack::vfunc_08(int a1)
{
    return *(int*)(DAT_00827430 + (a1 * 4));
}

// ============================================================================
// [VERIFIED] NISCharacterPositionTrack::vfunc_20 (0x00599030, 111 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Rotates a negative-Z direction by the stored angle in radians, applies an orientation transform using the saved position and returns zero.
// ============================================================================
// bin: pc
// va: 0x00599030
// what: Rotates a negative-Z direction by the stored angle in radians, applies an orientation transform using the saved position and returns zero.
// tool: gpt-6.1-sol
// how: read

struct Vec { float x, y, z; };

namespace choreo {
    void __cdecl sub_004BEC90(float angle, Vec* v);
}

extern "C" void __cdecl sub_00590270(void* a, void* b, void* c, int d);
extern "C" float DAT_0072F3C8;

struct Self {
    char pad00[0x18];
    Vec m18;
    float m24;
    int m28;
    int sub_00599030(int unused);
};

int Self::sub_00599030(int unused)
{
    Vec tmp = m18;
    float angle = m24 * 0.017453292f;
    Vec dir = { 0.0f, 0.0f, -1.0f };
    choreo::sub_004BEC90(angle, &dir);
    sub_00590270((char*)this + 0x14, &tmp, &dir, m28);
    return 0;
}

// ============================================================================
// [VERIFIED] NISCharacterPositionTrack::vfunc_03 (0x00599800, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// NISCharacterPositionTrack::vfunc_03 (0x00599800, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00598FD0(void);
extern "C" void __cdecl sub_006E9810(int);

class NISCharacterPositionTrack
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual NISCharacterPositionTrack* vfunc_03(int a1);
};

NISCharacterPositionTrack* NISCharacterPositionTrack::vfunc_03(int a1)
{
    sub_00598FD0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

