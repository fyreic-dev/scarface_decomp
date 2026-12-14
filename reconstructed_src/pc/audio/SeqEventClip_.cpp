// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventClip_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventClip>::vfunc_01 (0x006FBBE0, 53 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006FBBE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006FBBE0.cpp --va 0x006FBBE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$SeqEventType@VSeqEventClip@audio@@@audio@@|vfunc_01@?$SeqEventType@' --size 53

// audio::SeqEventType<audio::SeqEventClip>::vfunc_01 (0x006FBBE0, 53 bytes)
// Same machine code as audio::SeqEventType<audio::SeqEventClip>::vfunc_01 (0x002DE200).

struct Object {
    void sub_004A1B60();
    void sub_006F5850();
};

struct Unk_006FBBE0 {
    int unk00;      /* off 0x0 */
    char pad_04[8]; /* off 0x4 */
    bool unk0C;     /* off 0xC */
    char pad_0D[3]; /* off 0xD */
    char pad_10[4]; /* off 0x10 */
};

extern "C" char DAT_0077393C[];
extern "C" char DAT_007F7EAC[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {
class SeqEventClip;
}

namespace audio {
template <class T0> class SeqEventType {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
} // namespace audio

template <> int audio::SeqEventType<audio::SeqEventClip>::vfunc_01() {
    Unk_006FBBE0 *obj;

    obj = (Unk_006FBBE0 *)sub_006EE870((int)DAT_007F7EAC);
    if (obj) {
        ((Object *)obj)->sub_006F5850();
        obj->unk00 = (int)DAT_0077393C;
        obj->unk0C = false;
        ((Object *)&obj->pad_10)->sub_004A1B60();
        return (int)obj;
    }
    return 0;
}

