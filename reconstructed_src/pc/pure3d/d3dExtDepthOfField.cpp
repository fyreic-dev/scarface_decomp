// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtDepthOfField.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtDepthOfField::vfunc_02 (0x0065DCC0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its one-byte argument in the member at +0x26.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065DCC0.cpp --va 0x0065DCC0 --bin pc --match sub_0065DCC0
// bin: pc
// va: 0x0065DCC0
// what: Stores its one-byte argument in the member at +0x26.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0065DCC0
{
public:
    char m_Pad00[0x26];
    bool m_Field26;
    void sub_0065DCC0(bool value);
};

void Class_0065DCC0::sub_0065DCC0(bool value)
{
    m_Field26 = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtDepthOfField::vfunc_04 (0x0065DCD0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::MultiController::vfunc_23 (Proto 0x000D5910), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtDepthOfField::vfunc_04 (Proto 0x0065DCD0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class d3dExtDepthOfField
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual float vfunc_04();
    char m_pad04[0x28];
    float m_Field2C; // +0x2C
};

float d3dExtDepthOfField::vfunc_04()
{
    return m_Field2C;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtDepthOfField::vfunc_05 (0x0065DCE0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the float member at +0x30.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065DCE0.cpp --va 0x0065DCE0 --bin pc --match sub_0065DCE0
// bin: pc
// va: 0x0065DCE0
// what: Returns the float member at +0x30.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0065DCE0
{
public:
    char m_Pad00[0x30];
    float m_Field30;
    float sub_0065DCE0();
};

float Class_0065DCE0::sub_0065DCE0()
{
    return m_Field30;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtDepthOfField::vfunc_00 (0x0065DCF0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtDepthOfField::vfunc_00 (0x0065DCF0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0065DC30(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class d3dExtDepthOfField
{
public:
    virtual d3dExtDepthOfField* vfunc_00(int a1);
};

d3dExtDepthOfField* d3dExtDepthOfField::vfunc_00(int a1)
{
    sub_0065DC30();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::d3dExtDepthOfField::vfunc_03 (0x0065DD10, 71 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Doubles the input and clamps it to a fixed range, storing the result (0 below the range, 2 above it).
// ============================================================================
// bin: pc
// va: 0x0065DD10
// what: Doubles the input and clamps it to a fixed range, storing the result (0 below the range, 2 above it).
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065DD10.cpp --va 0x0065DD10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@d3dExtDepthOfField@pure3d@@|vfunc_03@d3dExtDepthOfField@pure3d@' --size 71

extern "C" float DAT_0072F994;
extern "C" float DAT_00764008;

class Class_0065DD10 {
  public:
    void sub_0065DD10(float arg0);
    char m_pad00[0x28]; /* off 0x0 */
    float m_Field28;    /* off 0x28 */
};

void Class_0065DD10::sub_0065DD10(float arg0) {
    float value = arg0 + arg0;
    if (value >= DAT_0072F994) {
        if (value <= DAT_00764008) {
            m_Field28 = value;
            return;
        }
    }
    if (value > DAT_00764008) {
        m_Field28 = 2.0f;
        return;
    }
    m_Field28 = 0.0f;
}

