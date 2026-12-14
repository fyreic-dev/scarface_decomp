// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PlayerHeadTracking.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PlayerHeadTracking::vfunc_08 (0x0056EEF0, 131 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0056EEF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0056EEF0.cpp --va 0x0056EEF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@PlayerHeadTracking@@|vfunc_08@PlayerHeadTracking@' --size 131

// Same machine code as PlayerHeadTracking::vfunc_08 (0x00160B40), which was matched first;
// its addresses and names were swapped for this function's.
// PlayerHeadTracking::vfunc_08 (0x0056EEF0, 131 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    char pad_00[0x1B0]; /* off 0x0 */
    int unk1B0;         /* off 0x1B0 */
    bool sub_0056B9F0();
    void sub_005709F0();
    bool sub_00571620();
    int sub_005755D0();
};

extern "C" int DAT_00825A78;
extern "C" int __cdecl sub_0056C6E0(void);

class PlayerHeadTracking {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int a1);
    bool sub_0056E4F0(int);
    bool sub_0056E590(int);
    bool sub_0056E9A0(int);
    char m_pad04[0x2C];
    int m_Field30; // +0x30
    int m_Field34; // +0x34
};

void PlayerHeadTracking::vfunc_08(int a1) {
    int obj;
    int ptr;
    bool proceed;

    obj = DAT_00825A78;
    if (!obj) {
        return;
    }
    if (!((Object *)obj)->sub_00571620()) {
        m_Field30 = 0;
        m_Field34 = 0;
        return;
    }
    ptr = (int)&((Object *)obj)->unk1B0;
    if (!((Object *)obj)->sub_005755D0()) {
        proceed = false;
        if (sub_0056C6E0()) {
            if (((Object *)sub_0056C6E0())->sub_0056B9F0()) {
                proceed = true;
            }
        }
        if (!proceed) {
            if (sub_0056E4F0(ptr)) {
                return;
            }
            if (sub_0056E9A0(ptr)) {
                return;
            }
            if (sub_0056E590(ptr)) {
                return;
            }
        }
    }
    ((Object *)ptr)->sub_005709F0();
}

