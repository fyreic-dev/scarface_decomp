// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ParticleEmitter.cpp (16 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 16 of 17 functions matched (94.12%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_22 (0x006866A0, 21 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls slot 11 of the object at +0x80 when there is one (a tail jump through its vtable).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006866A0.cpp --va 0x006866A0 --bin pc --match 'vfunc_22@ParticleEmitter@pure3d' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x006866A0
// what: Calls slot 11 of the object at +0x80 when there is one (a tail jump through its vtable).
// how: twin
// unit: same source as xb 0x0025D7D0 (xb_0025D7D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

namespace pure3d {

struct Object_006866A0
{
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
    virtual void vfunc_11();     // +0x2C
};

class ParticleEmitter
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
    char m_pad04[0x7C];
    Object_006866A0* m_Field80;  // +0x80
};

void ParticleEmitter::vfunc_22()
{
    if (m_Field80) {
        m_Field80->vfunc_11();
    }
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_23 (0x006866C0, 23 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards two values to a virtual method on a linked object, if it exists.
// ============================================================================
// bin: pc
// va: 0x006866C0
// what: Forwards two values to a virtual method on a linked object, if it exists.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_0021F9D0 (Proto 0x0021F9D0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_006866C0 (Proto 0x006866C0, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field80
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int, int);
};

class Class_006866C0
{
public:
    void sub_006866C0(int a1, int a2);
    char m_pad00[0x80];
    Field80* m_Field80; // +0x80
};

void Class_006866C0::sub_006866C0(int a1, int a2)
{
    if (m_Field80) {
        m_Field80->vfunc_09(a1, a2);
        return;
    }
}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_24 (0x006866E0, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a value from an inner object for the index, or a default when there is none.
// ============================================================================
// bin: pc
// va: 0x006866E0
// what: Returns a value from an inner object for the index, or a default when there is none.
// tool: claude-haiku
extern "C" const float DAT_0072f994;

#define VV(n) virtual void v##n() {}

struct Inner_006866E0
{
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6) VV(7) VV(8) VV(9)
    virtual float v10(int a) { return 0.0f; }
};

class Class_006866E0
{
public:
    float sub_006866E0(int a1);
    char m_pad00[0x80];
    Inner_006866E0* m_Field80;
};

float Class_006866E0::sub_006866E0(int a1)
{
    if (m_Field80)
        return m_Field80->v10(a1);
    return DAT_0072f994;
}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_26 (0x00686700, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00686700.cpp --va 0x00686700 --bin pc --match 'vfunc_26@ParticleEmitter@pure3d@@|vfunc_26@ParticleEmitter@pure3d@'
// bin: pc
// va: 0x00686700
// unit: byte twin of xb 0x0025D830 (pure3d::ParticleEmitter::vfunc_26): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ParticleEmitter::vfunc_25 (Proto 0x00257DF0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_26 (Proto 0x0025D830, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleEmitter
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
    virtual float vfunc_26();
    char m_pad04[0x94];
    float m_Field98; // +0x98
};

float ParticleEmitter::vfunc_26()
{
    return m_Field98;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_28 (0x00686710, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ParticleEmitter::vfunc_27 (Proto 0x002584D0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00686710
// what: Copies the particle emitter's 4x4 transform matrix into the given output.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

#include <string.h>

extern "C" int __fastcall sub_00686710(char* value, int unused, int obj)
{
    memcpy((void*)obj, (void*)((int)value + 56), (unsigned int)64);
    return obj;
}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_30 (0x00686730, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ParticleEmitter::vfunc_29 (Proto 0x00257E00), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_30 (Proto 0x00686730, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleEmitter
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual int vfunc_30();
    char m_pad04[0x74];
    int m_Field78; // +0x78
};

int ParticleEmitter::vfunc_30()
{
    return m_Field78;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_34 (0x00686740, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00686740.cpp --va 0x00686740 --bin pc --match 'vfunc_34@ParticleEmitter@pure3d@@|vfunc_34@ParticleEmitter@pure3d@'
// bin: pc
// va: 0x00686740
// unit: byte twin of xb 0x0025D880 (pure3d::ParticleEmitter::vfunc_34): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ParticleEmitter::vfunc_33 (Proto 0x00257E20), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_34 (Proto 0x0025D880, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleEmitter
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual int vfunc_34();
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

int ParticleEmitter::vfunc_34()
{
    return m_Field80;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_36 (0x00686750, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00686750.cpp --va 0x00686750 --bin pc --match 'vfunc_36@ParticleEmitter@pure3d@@|vfunc_36@ParticleEmitter@pure3d@'
// bin: pc
// va: 0x00686750
// unit: byte twin of xb 0x0025D890 (pure3d::ParticleEmitter::vfunc_36): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ParticleEmitter::vfunc_35 (Proto 0x00257E30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_36 (Proto 0x0025D890, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleEmitter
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual int vfunc_36();
    char m_pad04[0x80];
    int m_Field84; // +0x84
};

int ParticleEmitter::vfunc_36()
{
    return m_Field84;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_38 (0x00686760, 7 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ParticleEmitter::vfunc_37 (Proto 0x001AF420), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_38 (Proto 0x00686760, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleEmitter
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual int vfunc_38();
    char m_pad04[0x84];
    int m_Field88; // +0x88
};

int ParticleEmitter::vfunc_38()
{
    return m_Field88;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_29 (0x00687170, 38 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00687170
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00687170.cpp --va 0x00687170 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@ParticleEmitter@pure3d@@|vfunc_29@ParticleEmitter@pure3d@' --size 38

// Same machine code as pure3d::ParticleEmitter::vfunc_28 (Proto 0x002588B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_29 (Proto 0x00687170, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class ParticleEmitter {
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29(int a1);
    char m_pad04[0x74];
    int m_Field78; // +0x78
};

void ParticleEmitter::vfunc_29(int arg0) {
    int value;

    if (arg0) {
        ((Object *)arg0)->vfunc_00();
    }
    value = m_Field78;
    if (m_Field78) {
        ((Object *)value)->vfunc_01();
    }
    m_Field78 = arg0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_31 (0x006871A0, 43 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Swaps a held object pointer for a new one, taking a reference on the new one and releasing the old.
// ============================================================================
// bin: pc
// va: 0x006871A0
// what: Swaps a held object pointer for a new one, taking a reference on the new one and releasing the old.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006871A0.cpp --va 0x006871A0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@ParticleEmitter@pure3d@@|vfunc_31@ParticleEmitter@pure3d@' --size 43

// unit: byte twin of xb 0x00264650 (sub_00264650): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_006871A0 {
  public:
    void sub_006871A0(int arg0);
    char m_pad00[0x7C]; /* off 0x0 */
    int m_Field7C;      /* off 0x7C */
};

void Class_006871A0::sub_006871A0(int arg0) {
    int value;

    if (arg0 != m_Field7C) {
        if (arg0) {
            ((Object *)arg0)->vfunc_00();
        }
        value = m_Field7C;
        if (m_Field7C) {
            ((Object *)value)->vfunc_01();
        }
        m_Field7C = arg0;
    }
}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_35 (0x006871D0, 52 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Swaps a second held object pointer for a new one, releasing the old and taking a reference on the new.
// ============================================================================
// bin: pc
// va: 0x006871D0
// what: Swaps a second held object pointer for a new one, releasing the old and taking a reference on the new.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006871D0.cpp --va 0x006871D0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@ParticleEmitter@pure3d@@|vfunc_35@ParticleEmitter@pure3d@' --size 52

// sub_006871D0 (Proto 0x006871D0, 52 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_006871D0 {
  public:
    void sub_006871D0(int arg0);
    char m_pad00[0x84]; /* off 0x0 */
    int m_Field84;      /* off 0x84 */
};

void Class_006871D0::sub_006871D0(int arg0) {
    int value;

    if (arg0 != m_Field84) {
        if (arg0) {
            ((Object *)arg0)->vfunc_00();
        }
        value = m_Field84;
        if (m_Field84) {
            ((Object *)value)->vfunc_01();
        }
        m_Field84 = arg0;
    }
}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_37 (0x00687210, 52 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Swaps a third held object pointer for a new one, releasing the old and taking a reference on the new.
// ============================================================================
// bin: pc
// va: 0x00687210
// what: Swaps a third held object pointer for a new one, releasing the old and taking a reference on the new.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00687210.cpp --va 0x00687210 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@ParticleEmitter@pure3d@@|vfunc_37@ParticleEmitter@pure3d@' --size 52

// unit: byte twin of xb 0x00260F70 (sub_00260F70): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

class Class_00687210 {
  public:
    void sub_00687210(int arg0);
    char m_pad00[0x88]; /* off 0x0 */
    int m_Field88;      /* off 0x88 */
};

void Class_00687210::sub_00687210(int arg0) {
    int value;

    if (arg0 != m_Field88) {
        if (arg0) {
            ((Object *)arg0)->vfunc_00();
        }
        value = m_Field88;
        if (m_Field88) {
            ((Object *)value)->vfunc_01();
        }
        m_Field88 = arg0;
    }
}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_03 (0x006885C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_03 (0x006885C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00686F80(void);
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class ParticleEmitter
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ParticleEmitter* vfunc_03(int a1);
};

ParticleEmitter* ParticleEmitter::vfunc_03(int a1)
{
    sub_00686F80();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_32 (0x00696740, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::BillboardQuadGroup::vfunc_09 (Proto 0x00257E10), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_32 (Proto 0x00696740, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ParticleEmitter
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual int vfunc_32();
    char m_pad04[0x78];
    int m_Field7C; // +0x7C
};

int ParticleEmitter::vfunc_32()
{
    return m_Field7C;
}

}

// ============================================================================
// [VERIFIED] pure3d::ParticleEmitter::vfunc_33 (0x00709480, 44 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00709480
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00709480.cpp --va 0x00709480 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_33@ParticleEmitter@pure3d@@|vfunc_33@ParticleEmitter@pure3d@' --size 44

// Same machine code as pure3d::ParticleEmitter::vfunc_32 (Proto 0x00286310), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ParticleEmitter::vfunc_33 (Proto 0x00709480, 44 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
};

namespace pure3d {

class ParticleEmitter {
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
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33(int a1);
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

void ParticleEmitter::vfunc_33(int a1) {
    int ptr;

    if (a1) {
        ((Object *)a1)->vfunc_00();
    }
    ptr = m_Field80;
    if (m_Field80) {
        ((Object *)ptr)->vfunc_01();
    }
    m_Field80 = a1;
}

} // namespace pure3d

