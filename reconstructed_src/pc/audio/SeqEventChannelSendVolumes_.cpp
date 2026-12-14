// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, audio/SeqEventChannelSendVolumes_.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] audio::SeqEventType<audio::SeqEventChannelSendVolumes>::vfunc_01 (0x006F6FE0, 27 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006F6FE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006F6FE0.cpp --va 0x006F6FE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$SeqEventType@VSeqEventChannelSendVolumes@audio@@@audio@@|vfunc_01@?$SeqEventType@' --size 27

// Same machine code as audio::SeqEventType<audio::SeqEventChannelSendVolumes>::vfunc_01 (0x002D93F0), which was matched first;
// its addresses and names were swapped for this function's.
// audio::SeqEventType<audio::SeqEventChannelSendVolumes>::vfunc_01 (0x006F6FE0, 27 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_006F6E60();
};

extern "C" char DAT_007F713C[];
extern "C" int __cdecl sub_006EE870(int);

namespace audio {
class SeqEventChannelSendVolumes;
}

namespace audio {
template <class T0> class SeqEventType {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
} // namespace audio

template <> int audio::SeqEventType<audio::SeqEventChannelSendVolumes>::vfunc_01() {
    int value;

    value = sub_006EE870((int)DAT_007F713C);
    if (value) {
        return ((Object *)value)->sub_006F6E60();
    }
    return 0;
}

