// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleContainer.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 8 functions matched (87.50%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::VehicleContainer::vfunc_25 (0x00478B20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::VehicleContainer::vfunc_25 (0x0005D7C0), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::VehicleContainer::vfunc_25 (0x00478B20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace renderer {

class VehicleContainer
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
    virtual int vfunc_25();
};

int VehicleContainer::vfunc_25()
{
    return 0x2000000;
}

}

// ============================================================================
// [VERIFIED] renderer::VehicleContainer::vfunc_17 (0x00478FB0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00478FB0.cpp --va 0x00478FB0 --bin pc --match 'vfunc_17@VehicleContainer@renderer@@|vfunc_17@VehicleContainer@renderer@'
// bin: pc
// va: 0x00478FB0
// unit: byte twin of xb 0x0005DB80 (renderer::VehicleContainer::vfunc_17): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::VehicleContainer::vfunc_17 (0x0005DB80, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace renderer {

class VehicleContainer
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
    virtual bool vfunc_17(bool a1);
    char m_pad04[0xC8];
    bool m_FieldCC; // +0xCC
};

bool VehicleContainer::vfunc_17(bool a1)
{
    m_FieldCC = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] renderer::VehicleContainer::vfunc_19 (0x00478FC0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00478FC0.cpp --va 0x00478FC0 --bin pc --match 'vfunc_19@VehicleContainer@renderer@@|vfunc_19@VehicleContainer@renderer@'
// bin: pc
// va: 0x00478FC0
// unit: byte twin of xb 0x0005DBB0 (renderer::VehicleContainer::vfunc_19): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::VehicleContainer::vfunc_19 (0x0005DBB0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace renderer {

class VehicleContainer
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
    virtual bool vfunc_19();
    char m_pad04[0xC8];
    bool m_FieldCC; // +0xCC
};

bool VehicleContainer::vfunc_19()
{
    return m_FieldCC;
}

}

// ============================================================================
// [VERIFIED] renderer::VehicleContainer::vfunc_20 (0x00478FD0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00478FD0.cpp --va 0x00478FD0 --bin pc --match 'vfunc_20@VehicleContainer@renderer@@|vfunc_20@VehicleContainer@renderer@'
// bin: pc
// va: 0x00478FD0
// unit: byte twin of xb 0x0005DBC0 (renderer::VehicleContainer::vfunc_20): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// renderer::VehicleContainer::vfunc_20 (0x0005DBC0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace renderer {

class VehicleContainer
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
    virtual float vfunc_20();
    char m_pad04[0xCC];
    float m_FieldD0; // +0xD0
};

float VehicleContainer::vfunc_20()
{
    return m_FieldD0;
}

}

// ============================================================================
// [VERIFIED] renderer::VehicleContainer::vfunc_10 (0x00478FE0, 215 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets the target's position from a transformed offset and a reference point before forwarding the request.
// ============================================================================
// bin: pc
// va: 0x00478FE0
// what: Sets the target's position from a transformed offset and a reference point before forwarding the request.
// how: read
// tool: claude-haiku
struct Inner { char pad[0x10]; int m_10; };

struct Vec3 { float x, y, z; };

struct Obj {
    int sub_0067E7E0();
    int sub_004979D0();
    void sub_006606D0(int);
    void sub_00438400(int);
};

extern "C" int DAT_0083168C;

class Class_00478FE0 {
public:
    void sub_00478FE0(int a1, int a2);
    void sub_006834C0(int a1, int a2);
    char m_pad00[0xC0];
    Inner* m_c0;
};

void Class_00478FE0::sub_00478FE0(int a1, int a2)
{
    if (a1 && ((Obj*)a1)->sub_004979D0()) {
        Vec3 L;
        L.x = 0.0f;
        L.y = 0.0f;
        L.z = 0.0f;
        Obj* o = *(Obj**)(DAT_0083168C + 4);
        Vec3 P = *(Vec3*)((char*)o->sub_0067E7E0() + 0x30);
        ((Obj*)&L)->sub_006606D0(m_c0->m_10);
        L.x = P.x + L.x;
        L.y = P.y + L.y;
        L.z = P.z + L.z;
        Vec3* dst = (Vec3*)((char*)((Obj*)a1)->sub_004979D0() + 0x3c);
        *dst = L;
        ((Obj*)((Obj*)a1)->sub_004979D0())->sub_00438400((int)this);
    }
    this->sub_006834C0(a1, a2);
}

// ============================================================================
// [VERIFIED] renderer::VehicleContainer::vfunc_03 (0x00479580, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::VehicleContainer::vfunc_03 (0x00479580, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00478F30(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class VehicleContainer
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual VehicleContainer* vfunc_03(int a1);
};

VehicleContainer* VehicleContainer::vfunc_03(int a1)
{
    sub_00478F30();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] renderer::VehicleContainer::vfunc_18 (0x0066CC30, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0066CC30.cpp --va 0x0066CC30 --bin pc --match 'sub_0066CC30'
// bin: pc
// va: 0x0066CC30
// unit: byte twin of xb 0x0010AA90 (sub_0010AA90): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as sub_00242010 (Proto 0x00242010), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0066CC30 (Proto 0x0010AA90, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0066CC30
{
public:
    int sub_0066CC30(int a1);
    char m_pad00[0xD0];
    int m_FieldD0; // +0xD0
};

int Class_0066CC30::sub_0066CC30(int a1)
{
    m_FieldD0 = a1;
    return a1;
}

