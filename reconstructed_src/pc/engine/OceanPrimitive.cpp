// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/OceanPrimitive.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::OceanPrimitive::vfunc_08 (0x004707A0, 13 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004707A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004707A0.cpp --va 0x004707A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@OceanPrimitive@renderer@@|vfunc_08@OceanPrimitive@renderer@' --size 13

// unit: byte twin of xb 0x000551E0 (renderer::OceanPrimitive::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::OceanPrimitive::vfunc_08 (0x000551E0, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_00689AA0();
};

namespace renderer {

class OceanPrimitive {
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
    char m_pad04[0x34];
    int m_Field38; // +0x38
};

void OceanPrimitive::vfunc_08() {
    int value;

    value = m_Field38;
    if (m_Field38) {
        ((Object *)value)->sub_00689AA0();
        return;
    }
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::OceanPrimitive::vfunc_07 (0x004707B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the constant 0x20000.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004707B0.cpp --va 0x004707B0 --bin pc --match sub_004707B0
// bin: pc
// va: 0x004707B0
// what: Returns the constant 0x20000.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

int __cdecl sub_004707B0()
{
    return 0x20000;
}

// ============================================================================
// [VERIFIED] renderer::OceanPrimitive::vfunc_13 (0x004707C0, 32 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up an object and, if found, hands it a field address and sets a timer value.
// ============================================================================
// bin: pc
// va: 0x004707C0
// what: Looks up an object and, if found, hands it a field address and sets a timer value.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004707C0.cpp --va 0x004707C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@OceanPrimitive@renderer@@|vfunc_13@OceanPrimitive@renderer@' --size 32

// unit: byte twin of xb 0x00054E80 (sub_00054E80): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_004707C0 (0x00054E80, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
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
    virtual void vfunc_24(int);
};

extern "C" int __cdecl sub_00461AC0(void);

class Class_004707C0 {
  public:
    void sub_004707C0();
    char m_pad00[0x28]; /* off 0x0 */
    int m_Field28;      /* off 0x28 */
    char m_pad2C[0x8];  /* off 0x2C */
    int m_Field34;      /* off 0x34 */
};

void Class_004707C0::sub_004707C0() {
    int value;

    value = sub_00461AC0();
    if (value) {
        ((Object *)value)->vfunc_24((int)(&m_Field28));
        m_Field34 = 0x47C35000;
    }
}

// ============================================================================
// [VERIFIED] renderer::OceanPrimitive::vfunc_03 (0x00470A20, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::OceanPrimitive::vfunc_03 (0x00470A20, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00470900(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class OceanPrimitive
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual OceanPrimitive* vfunc_03(int a1);
};

OceanPrimitive* OceanPrimitive::vfunc_03(int a1)
{
    sub_00470900();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

