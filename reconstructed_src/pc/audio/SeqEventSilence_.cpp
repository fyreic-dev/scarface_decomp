// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventSilence_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventSilence>::vfunc_01 (0x006FA7B0, 55 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FA7B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FA7B0.cpp --va 0x006FA7B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$SeqEventType@VSeqEventSilence@audio@@@audio@@|vfunc_01@?$SeqEventType@' --size 55

// Same machine code as audio::SeqEventType<audio::SeqEventSilence>::vfunc_01 (0x002DCBC0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventType<audio::SeqEventSilence>::vfunc_01 (0x006FA7B0, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_006F5850();
};

struct Unk_006FA7B0 {
    int unk00;      /* off 0x0 */
    char pad_04[4]; /* off 0x4 */
    int unk08;      /* off 0x8 */
    int unk0C;      /* off 0xC */
};

extern "C" char DAT_007737B4[];
extern "C" char DAT_007F7C4C[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {
class SeqEventSilence;
}

namespace audio {
template <class T0> class SeqEventType {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
} // namespace audio

template <> int audio::SeqEventType<audio::SeqEventSilence>::vfunc_01() {
    int result;
    Unk_006FA7B0 *obj;

    result = sub_006EE870((int)DAT_007F7C4C);
    if (result) {
        obj = (Unk_006FA7B0 *)result;
        ((Object *)result)->sub_006F5850();
        obj->unk00 = (int)DAT_007737B4;
        obj->unk08 = 500;
        obj->unk0C = 1000;
        return result;
    }
    return 0;
}

