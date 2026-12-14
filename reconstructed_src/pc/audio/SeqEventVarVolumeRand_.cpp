// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventVarVolumeRand_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventVarVolumeRand>::vfunc_01 (0x006F9130, 55 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9130
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F9130.cpp --va 0x006F9130 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$SeqEventType@VSeqEventVarVolumeRand@audio@@@audio@@|vfunc_01@?$SeqEventType@' --size 55

// Same machine code as audio::SeqEventType<audio::SeqEventVarVolumeRand>::vfunc_01 (0x002DB4F0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventType<audio::SeqEventVarVolumeRand>::vfunc_01 (0x006F9130, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_006F5850();
};

struct Unk_006F9130 {
    int unk00;      /* off 0x0 */
    char pad_04[4]; /* off 0x4 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
};

extern "C" char DAT_007734BC[];
extern "C" char DAT_007F77F8[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {
class SeqEventVarVolumeRand;
}

namespace audio {
template <class T0> class SeqEventType {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
} // namespace audio

template <> int audio::SeqEventType<audio::SeqEventVarVolumeRand>::vfunc_01() {
    int result;
    Unk_006F9130 *obj;

    result = sub_006EE870((int)DAT_007F77F8);
    if (result) {
        obj = (Unk_006F9130 *)result;
        ((Object *)result)->sub_006F5850();
        obj->unk00 = (int)DAT_007734BC;
        obj->unk08 = 0x3F000000;
        obj->unk0C = 0x3F800000;
        return result;
    }
    return 0;
}

