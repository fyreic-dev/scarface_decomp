// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GenericBarMeter.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_12 (0x005A24E0, 146 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Looks up two associated objects and passes them the stored coordinate pairs, returning true when the first one resolves.
// ============================================================================
// bin: pc
// va: 0x005A24E0
// what: Looks up two associated objects and passes them the stored coordinate pairs, returning true when the first one resolves.
// how: read
// tool: claude-haiku
extern "C" void* __cdecl sub_00438F20(int a1);

struct VA
{
    virtual void d00() = 0; virtual void d01() = 0; virtual void d02() = 0; virtual void d03() = 0;
    virtual void d04() = 0; virtual void d05() = 0; virtual void d06() = 0; virtual void d07() = 0;
    virtual void d08() = 0; virtual void d09() = 0; virtual void d10() = 0; virtual void d11() = 0;
    virtual void d12() = 0; virtual void d13() = 0; virtual void d14() = 0; virtual void d15() = 0;
    virtual void d16() = 0; virtual void d17() = 0; virtual void d18() = 0; virtual void d19() = 0;
    virtual void d20() = 0; virtual void d21() = 0; virtual void d22() = 0; virtual void d23() = 0;
    virtual void d24() = 0; virtual void d25() = 0; virtual void d26() = 0; virtual void d27() = 0;
    virtual void d28() = 0; virtual void d29() = 0; virtual void d30() = 0; virtual void d31() = 0;
    virtual void d32() = 0; virtual void d33() = 0;
    virtual void slot34(void* a, void* b) = 0;
    virtual void d35() = 0;
    virtual void slot36(void* a, void* b) = 0;
};

struct VB
{
    virtual void d00() = 0; virtual void d01() = 0; virtual void d02() = 0; virtual void d03() = 0;
    virtual void d04() = 0; virtual void d05() = 0; virtual void d06() = 0; virtual void d07() = 0;
    virtual void d08() = 0; virtual void d09() = 0; virtual void d10() = 0; virtual void d11() = 0;
    virtual void d12() = 0; virtual void d13() = 0; virtual void d14() = 0; virtual void d15() = 0;
    virtual void d16() = 0; virtual void d17() = 0; virtual void d18() = 0; virtual void d19() = 0;
    virtual void d20() = 0; virtual void d21() = 0; virtual void d22() = 0; virtual void d23() = 0;
    virtual void d24() = 0; virtual void d25() = 0; virtual void d26() = 0; virtual void d27() = 0;
    virtual void d28() = 0; virtual void d29() = 0; virtual void d30() = 0; virtual void d31() = 0;
    virtual void d32() = 0;
    virtual void slot33(unsigned short a, unsigned short b) = 0;
    virtual void d34() = 0;
    virtual void slot35(unsigned short a, unsigned short b) = 0;
};

class Class_005A24E0
{
public:
    bool sub_005A24E0(int a1, int a2);
    char m_pad00[0x10];
    void* m_Field10;
    void* m_Field14;
    unsigned short m_Field18;
    unsigned short m_Field1A;
    unsigned short m_Field1C;
    unsigned short m_Field1E;
};

bool Class_005A24E0::sub_005A24E0(int a1, int a2)
{
    if (a1 != 0) {
        m_Field10 = sub_00438F20(a1);
        if (m_Field10 != 0) {
            ((VA*)m_Field10)->slot34(&m_Field1C, &m_Field1E);
            ((VA*)m_Field10)->slot36(&m_Field18, &m_Field1A);
        }
    }
    if (a2 != 0) {
        m_Field14 = sub_00438F20(a2);
        if (m_Field14 != 0 && m_Field10 != 0) {
            ((VB*)m_Field14)->slot33(m_Field1C, m_Field1E);
            ((VB*)m_Field14)->slot35(m_Field18, m_Field1A);
        }
    }
    if (m_Field10 != 0) return true;
    return false;
}

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_08 (0x005A2580, 43 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Notifies two linked objects with the given value.
// ============================================================================
// bin: pc
// va: 0x005A2580
// what: Notifies two linked objects with the given value.
// tool: claude-haiku
class VT_005A2580
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(int a);
};

class Class_005A2580
{
public:
    void sub_005A2580(int a1);
    char m_pad00[0x10];
    VT_005A2580* m_Field10;
    VT_005A2580* m_Field14;
};

void Class_005A2580::sub_005A2580(int a1)
{
    if (m_Field10) {
        m_Field10->v17(a1);
    }
    if (m_Field14) {
        m_Field14->v17(a1);
    }
}

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_10 (0x005A26C0, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the float alpha, as a whole number, to both parts that are set.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A26C0.cpp --va 0x005A26C0 --bin pc --match '?sub_005A26C0@'
// bin: pc
// va: 0x005A26C0
// what: Passes the float alpha, as a whole number, to both parts that are set.
// how: clean room, written from docs/cleanroom/SPEC-050-hud-menu-items-meters-and-small-hud-members.md section 4
// tool: claude-opus-5-5

class HUDElementPart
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
    virtual void vfunc_29(unsigned char alpha);
};

class Class_005A26C0
{
public:
    void sub_005A26C0(float alpha);
    char m_pad00[0x10];
    HUDElementPart* m_Field10;      // +0x10
    HUDElementPart* m_Field14;      // +0x14
};

void Class_005A26C0::sub_005A26C0(float alpha)
{
    if (m_Field10)
        m_Field10->vfunc_29((unsigned char)alpha);
    if (m_Field14)
        m_Field14->vfunc_29((unsigned char)alpha);
}

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_11 (0x005A2700, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards three arguments to virtual method slot 31 on the member pointer at +0x10 if non-null.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A2700.cpp --va 0x005A2700 --bin pc --match 'vfunc_11@GenericBarMeter@@|vfunc_11@GenericBarMeter@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005A2700
// what: Forwards three arguments to virtual method slot 31 on the member pointer at +0x10 if non-null.
// how: twin
// unit: same source as xb 0x0018F090 (GenericBarMeter::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Gemini 4 Neon (the xb match), carried over by port_twins.py

struct Field10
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
    virtual void vfunc_31(int a1, int a2, int a3);
};

class GenericBarMeter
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
    virtual void vfunc_11(int a1, int a2, int a3);
    char m_pad04[0xC];
    Field10* m_Field10; // +0x10
};

void GenericBarMeter::vfunc_11(int a1, int a2, int a3)
{
    if (m_Field10) {
        m_Field10->vfunc_31(a1, a2, a3);
    }
}

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_01 (0x005A2A70, 92 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably clamps the requested value to its allowed range and updates a smoothed offset from the previous value.
// ============================================================================
// bin: pc
// va: 0x005A2A70
// what: Probably clamps the requested value to its allowed range and updates a smoothed offset from the previous value.
// how: read
// tool: gemini-4 (high effort)
extern "C" float DAT_0072F994;
extern "C" float DAT_007D3F4C;

class Class_005A2A70
{
public:
    void sub_005A2A70(float a1);
    char m_pad00[0x4];
    float m_Field04; // +0x04
    float m_Field08; // +0x08
    char m_pad0C[0x14];
    float m_Field20; // +0x20
    float m_Field24; // +0x24
    bool m_Field28; // +0x28
};

void Class_005A2A70::sub_005A2A70(float a1)
{
    if (!(a1 >= DAT_0072F994 && a1 <= m_Field08))
    {
        a1 = (a1 > m_Field08) ? m_Field08 : DAT_0072F994;
    }
    if (m_Field28)
    {
        float f = m_Field24;
        m_Field24 = 0.0f;
        m_Field04 += (f / DAT_007D3F4C) * m_Field20;
    }
    m_Field28 = true;
    m_Field20 = a1 - m_Field04;
}

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_06 (0x005A2AD0, 119 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Advances a timed interpolation by an input step and reports the current value, resetting at each cycle end.
// ============================================================================
// bin: pc
// va: 0x005A2AD0
// what: Advances a timed interpolation by an input step and reports the current value, resetting at each cycle end.
// tool: claude-haiku
extern "C" float DAT_007D3F4C;
extern "C" float DAT_0072F994;

struct Arg_005A2AD0 {
    char pad00[8];
    float m_8;
};

class Class_005A2AD0 {
public:
    char pad00[4];
    float m_4;
    char pad08[0x18];
    float m_20;
    float m_24;
    unsigned char m_28;
    void sub_005A25B0(float v);
    void sub_005A2AD0(Arg_005A2AD0* p);
};

void Class_005A2AD0::sub_005A2AD0(Arg_005A2AD0* p) {
    m_24 = m_24 + p->m_8;
    if (m_24 >= DAT_007D3F4C) {
        float a = m_4;
        m_24 = 0;
        a = a + m_20;
        m_20 = 0;
        m_4 = a;
    }
    if (m_20 == DAT_0072F994) {
        sub_005A25B0(m_4);
        m_28 = 0;
    } else {
        sub_005A25B0(m_24 / DAT_007D3F4C * m_20 + m_4);
    }
}

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_02 (0x005A2B50, 95 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears the meter's flag at +0x20, clamps the new value to the range [0, max], hands it to the meter's setter and redraws the bar from the stored value.
// ============================================================================
// bin: pc
// verify: python portal/verify.py reports/to_submit/pc_005A2B50.cpp --va 0x005A2B50 --bin pc --match vfunc_02@GenericBarMeter
// va: 0x005A2B50
// what: Clears the meter's flag at +0x20, clamps the new value to the range [0, max], hands it to the meter's setter and redraws the bar from the stored value.
// tool: Claude Opus 5.5
// how: read

// 'this' stays in edx across the call to 0x005A27E0 because that member's body (matched, copied from its
// registry entry) is in this file above the caller: cl 13.10 then knows the callee leaves edx alone.
// No /GL needed (compiler study cs3, 14 December 2026).
static float DAT_0072F994;    // file-local: the game's instruction order needs it

class GenericBarMeter
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(float value);
    void sub_005A25B0(float);
    void sub_005A27E0(float);
    float m_Field04; // +0x04
    float m_Field08; // +0x08
    char m_pad0C[0x14];
    int m_Field20; // +0x20
};

__forceinline float clamp(float v, const float& hi)
{
    return (v >= DAT_0072F994 && v <= hi) ? v : (v > hi ? hi : DAT_0072F994);
}

void GenericBarMeter::sub_005A27E0(float v)
{
    if (*(int*)&m_Field08 == 0x3f800000)
        m_Field04 = clamp(v, m_Field08);
    else
        m_Field04 = (float)(int)clamp(v, m_Field08);
}

void GenericBarMeter::vfunc_02(float value)
{
    m_Field20 = 0;
    float r = (value >= DAT_0072F994 && value <= m_Field08) ? value : (value > m_Field08 ? m_Field08 : 0.0f);
    sub_005A27E0(r);
    sub_005A25B0(m_Field04);
}

// ============================================================================
// [VERIFIED] GenericBarMeter::vfunc_00 (0x005A2BB0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GenericBarMeter::vfunc_00 (0x005A2BB0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A2A10(void);
extern "C" void __cdecl sub_0043CE70(int);

class GenericBarMeter
{
public:
    virtual GenericBarMeter* vfunc_00(int a1);
};

GenericBarMeter* GenericBarMeter::vfunc_00(int a1)
{
    sub_005A2A10();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

