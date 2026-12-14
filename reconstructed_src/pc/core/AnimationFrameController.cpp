// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/AnimationFrameController.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::AnimationFrameController::vfunc_22 (0x00669DD0, 328 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Computes remaining playback span from mode, loop count, range, and current value, returning a sentinel for unbounded playback.
// ============================================================================
// bin: pc
// va: 0x00669DD0
// what: Computes remaining playback span from mode, loop count, range, and current value, returning a sentinel for unbounded playback.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_00768D7C,DAT_0072F994;
struct Related{char pad[0x14];unsigned char flag;};
struct Self {virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
virtual void v10();
virtual void v11();
virtual void v12();
virtual void v13();
virtual void v14();
virtual float v15();
virtual void v16();
virtual void v17(float*,float*);
virtual void v18();
virtual unsigned v19();
virtual void v20();
virtual unsigned v21();
virtual void v22();
virtual void v23();
virtual void v24();
virtual void v25();
virtual void v26();
virtual Related* v27();
 float sub_00669DD0();
};
float Self::sub_00669DD0() {
    float value2, value3;
    v17(&value2, &value3);
    float value4 = value3 - value2;
    unsigned count = v21();
    float value = v15();
    Related* ptr;

    switch (v19()) {
    case 4:
        if (count) return (float)count * value4 * 2 - (value - value2);
        return DAT_00768D7C;
    case 5:
        if (count) return (float)count * value4 * 2 - (value3 - value);
        return DAT_00768D7C;
    case 2:
        if (count) return (float)count * value4 - (value - value2);
        return DAT_00768D7C;
    case 3:
        if (count) return (float)count * value4 - (value3 - value);
        return DAT_00768D7C;
    case 0:
        ptr = v27();
        if (!ptr) return DAT_0072F994;
        if (ptr->flag == 1) {
            return DAT_00768D7C;
        }
        return value4;
    default:
        return DAT_0072F994;
    }
    return DAT_00768D7C;
}

// ============================================================================
// [VERIFIED] pure3d::AnimationFrameController::vfunc_25 (0x00669F20, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00669F20.cpp --va 0x00669F20 --bin pc --match 'vfunc_25@AnimationFrameController@pure3d@@|vfunc_25@AnimationFrameController@pure3d@'
// bin: pc
// va: 0x00669F20
// unit: byte twin of xb 0x00273340 (pure3d::AnimationFrameController::vfunc_25): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::AnimationFrameController::vfunc_25 (Proto 0x002250D0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::AnimationFrameController::vfunc_25 (Proto 0x00273340, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class AnimationFrameController
{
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    char m_pad04[0xC];
    int m_Field10; // +0x10
};

void AnimationFrameController::vfunc_25()
{
    m_Field10 = 0x3F800000;
}

}

