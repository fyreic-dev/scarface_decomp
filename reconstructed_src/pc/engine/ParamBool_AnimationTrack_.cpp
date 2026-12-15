// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ParamBool_AnimationTrack_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ParamBool<AnimationTrack>::vfunc_04 (0x00643D10, 116 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Reads a scalar parameter and, when no read error is flagged, forwards whether its magnitude exceeds the tolerance, then handles errors.
// ============================================================================
// bin: pc
// va: 0x00643D10
// what: Reads a scalar parameter and, when no read error is flagged, forwards whether its magnitude exceeds the tolerance, then handles errors.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_0076615C;

namespace choreo {
    class ScriptReader {
    public:
        virtual void vfunc_00();
        virtual void vfunc_01();
        virtual void vfunc_02();
        virtual void vfunc_03();
        virtual void vfunc_04();
        virtual void vfunc_05();
        virtual void vfunc_06();
        virtual void vfunc_07();
        virtual void vfunc_08();
        virtual void vfunc_09();
        virtual void vfunc_10(int a, float* b, int c);
        char pad[0x0c];
        char b10;
        void sub_00646620();
    };
}

class T {
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a, bool b);
    int f4;
    void sub_00643D10(int a1, choreo::ScriptReader* a2);
};

void T::sub_00643D10(int a1, choreo::ScriptReader* a2) {
    float local = 0.0f;
    a2->vfunc_10(f4, &local, 0);
    if (!a2->b10) {
        float v = local;
        *(int*)&v &= 0x7fffffff;
        int le = (v <= DAT_0076615C) ? 1 : 0;
        vfunc_05(a1, (unsigned char)le == 0);
    }
    a2->sub_00646620();
}

