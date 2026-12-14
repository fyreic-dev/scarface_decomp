// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ParamFloatConstRange_SpeedCondition_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ParamFloatConstRange<SpeedCondition>::vfunc_01 (0x00532090, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::ParamFloatConstRange<TimedFightTrack>::vfunc_01 (Proto 0x00205320), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamFloatConstRange<SpeedCondition>::vfunc_01 (Proto 0x00532090, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class SpeedCondition;

namespace fight { 
template <class T0> class ParamFloatConstRange
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
}

template <> int fight::ParamFloatConstRange<SpeedCondition>::vfunc_01()
{
    return 2;
}

// ============================================================================
// [VERIFIED] fight::ParamFloatConstRange<SpeedCondition>::vfunc_04 (0x00643800, 72 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00643800
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00643800.cpp --va 0x00643800 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@?$ParamFloatConstRange@VSpeedCondition@@@fight@@|vfunc_04@?$ParamFloatConstRange@VSpeedCondition@@@fight@|vfunc_04@?$ParamFloatConstRange@USpeedCondition@@@fight@' --size 72

// Same machine code as fight::ParamFloatConstRange<TimedFightTrack>::vfunc_04 (Proto 0x001FC410), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamFloatConstRange<SpeedCondition>::vfunc_04 (Proto 0x00643800, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00643800 {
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
    virtual void vfunc_10(int, int, int);
    void sub_00646620();
    char pad_04[0xC]; /* off 0x4 */
    bool unk10;       /* off 0x10 */
};

class SpeedCondition;

namespace fight {
template <class T0> class ParamFloatConstRange {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1, int a2);
    virtual void vfunc_05(int, int);
    int m_Field04; // +0x04
};
} // namespace fight

template <> void fight::ParamFloatConstRange<SpeedCondition>::vfunc_04(int arg0, int arg1) {
    int value;

    value = 0;
    ((Unk_00643800 *)arg1)->vfunc_10(m_Field04, (int)(&value), 0);
    if (!((Unk_00643800 *)arg1)->unk10) {
        vfunc_05(arg0, value);
    }
    ((Unk_00643800 *)arg1)->sub_00646620();
}

