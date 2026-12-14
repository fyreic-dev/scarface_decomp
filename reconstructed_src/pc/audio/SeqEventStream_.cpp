// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventStream_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventStream>::vfunc_01 (0x006F9F10, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F9F10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F9F10.cpp --va 0x006F9F10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$SeqEventType@VSeqEventStream@audio@@@audio@@|vfunc_01@?$SeqEventType@' --size 49

// Same machine code as audio::SeqEventType<audio::SeqEventStream>::vfunc_01 (0x002DC2F0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventType<audio::SeqEventStream>::vfunc_01 (0x006F9F10, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_004A1B60();
    void sub_006F5850();
};

extern "C" char DAT_0077374C[];
extern "C" char DAT_007F7BB0[];
extern "C" int __cdecl sub_006EE870(int);

struct Unk_006F9F10 {
    int unk00;      /* off 0x0 */
    char pad_04[4]; /* off 0x4 */
    Object unk08;   /* off 0x8 */
};

namespace audio {
class SeqEventStream;
}

namespace audio {
template <class T0> class SeqEventType {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
} // namespace audio

template <> int audio::SeqEventType<audio::SeqEventStream>::vfunc_01() {
    int value;
    Unk_006F9F10 *obj;

    value = sub_006EE870((int)DAT_007F7BB0);
    if (value) {
        ((Object *)value)->sub_006F5850();
        obj = (Unk_006F9F10 *)value;
        obj->unk00 = (int)DAT_0077374C;
        obj->unk08.sub_004A1B60();
        return value;
    }
    return 0;
}

