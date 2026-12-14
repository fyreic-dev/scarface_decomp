// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehiclePrimitive.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::VehiclePrimitive::vfunc_09 (0x00478B00, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::VehiclePrimitive::vfunc_09 (0x0005D7B0), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::VehiclePrimitive::vfunc_09 (0x00478B00, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace renderer {

class VehiclePrimitive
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
    virtual int vfunc_09();
    char m_pad04[0x58];
    int m_Field5C; // +0x5C
};

int VehiclePrimitive::vfunc_09()
{
    return m_Field5C;
}

}

// ============================================================================
// [VERIFIED] renderer::VehiclePrimitive::vfunc_14 (0x00478EE0, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00478EE0
// what: Sets the fade ('FADE') of the vehicle's shader: the one at +0x0C of the object at +0x5C.
// tool: Claude Fable 5.2

// renderer::VehiclePrimitive::vfunc_14 (PC 0x00478EE0, 24 bytes)
namespace renderer {

struct Class_00478EE0_Shader
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(unsigned int key, int value);
};

struct Class_00478EE0_Material
{
    char m_pad00[0xC];
    Class_00478EE0_Shader* m_Shader;   // +0x0C
    void SetFade(int fade) { m_Shader->vfunc_07(0x45444146, fade); }
};

class VehiclePrimitive
{
public:
    void vfunc_14(int fade);
    char m_pad00[0x5C];
    Class_00478EE0_Material* m_Field5C;   // +0x5C
};

void VehiclePrimitive::vfunc_14(int fade)
{
    m_Field5C->SetFade(fade);
}

}

// ============================================================================
// [VERIFIED] renderer::VehiclePrimitive::vfunc_10 (0x00478F00, 38 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00478F00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00478F00.cpp --va 0x00478F00 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@VehiclePrimitive@renderer@@|vfunc_10@VehiclePrimitive@renderer@' --size 38

// unit: byte twin of xb 0x0005DB50 (renderer::VehiclePrimitive::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::VehiclePrimitive::vfunc_10 (0x0005DB50, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace renderer {

class VehiclePrimitive {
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
    virtual void vfunc_10(int a1);
    char m_pad04[0x58];
    int m_Field5C; // +0x5C
};

void VehiclePrimitive::vfunc_10(int a1) {
    int value;

    if (a1) {
        ((Object *)a1)->vfunc_00();
    }
    value = m_Field5C;
    if (m_Field5C) {
        ((Object *)value)->vfunc_01();
    }
    m_Field5C = a1;
}

} // namespace renderer

// ============================================================================
// [VERIFIED] renderer::VehiclePrimitive::vfunc_03 (0x00479560, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::VehiclePrimitive::vfunc_03 (0x00479560, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00478C50(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class VehiclePrimitive
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual VehiclePrimitive* vfunc_03(int a1);
};

VehiclePrimitive* VehiclePrimitive::vfunc_03(int a1)
{
    sub_00478C50();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

