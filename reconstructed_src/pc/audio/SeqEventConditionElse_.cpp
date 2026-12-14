// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventConditionElse_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventConditionElse>::vfunc_01 (0x006F77F0, 58 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F77F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F77F0.cpp --va 0x006F77F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$SeqEventType@VSeqEventConditionElse@audio@@@audio@@|vfunc_01@?$SeqEventType@' --size 58

// Same machine code as audio::SeqEventType<audio::SeqEventConditionElse>::vfunc_01 (0x002D9BF0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventType<audio::SeqEventConditionElse>::vfunc_01 (0x006F77F0, 58 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_006F5850();
};

struct Unk_006F77F0 {
    void *unk00;      /* off 0x0 */
    char pad_04[0x4]; /* off 0x4 */
    int unk08;        /* off 0x8 */
    int unk0C;        /* off 0xC */
    int unk10;        /* off 0x10 */
    int unk14;        /* off 0x14 */
};

extern "C" char DAT_0077316C[];
extern "C" char DAT_007F7334[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {
class SeqEventConditionElse;
}

namespace audio {
template <class T0> class SeqEventType {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
} // namespace audio

template <> int audio::SeqEventType<audio::SeqEventConditionElse>::vfunc_01() {
    Unk_006F77F0 *obj;

    obj = (Unk_006F77F0 *)sub_006EE870((int)DAT_007F7334);
    if (obj) {
        ((Object *)obj)->sub_006F5850();
        obj->unk08 = 0;
        obj->unk0C = 0;
        obj->unk10 = 0;
        obj->unk14 = 0;
        obj->unk00 = DAT_0077316C;
        return (int)obj;
    }
    return 0;
}

