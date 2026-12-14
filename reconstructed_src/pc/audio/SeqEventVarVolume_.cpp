// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventVarVolume_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventVarVolume>::vfunc_01 (0x006F9330, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9330
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F9330.cpp --va 0x006F9330 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$SeqEventType@VSeqEventVarVolume@audio@@@audio@@|vfunc_01@?$SeqEventType@' --size 48

// Same machine code as audio::SeqEventType<audio::SeqEventVarVolume>::vfunc_01 (0x002DB6F0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventType<audio::SeqEventVarVolume>::vfunc_01 (0x006F9330, 48 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_006F5850();
};

struct Unk_006F9330 {
    char *vtable;     /* off 0x0 */
    char pad_04[0x4]; /* off 0x4 */
    int unk08;        /* off 0x8 */
};

extern "C" char DAT_00773530[];
extern "C" char DAT_007F789C[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {
class SeqEventVarVolume;
}

namespace audio {
template <class T0> class SeqEventType {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
} // namespace audio

template <> int audio::SeqEventType<audio::SeqEventVarVolume>::vfunc_01() {
    int result;

    result = sub_006EE870((int)DAT_007F789C);
    if (result) {
        Unk_006F9330 *ptr = (Unk_006F9330 *)result;
        ((Object *)ptr)->sub_006F5850();
        ptr->vtable = DAT_00773530;
        ptr->unk08 = 0x3F800000;
        return result;
    }
    return 0;
}

