// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BehaviourAnimPulse.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BehaviourAnimPulse::vfunc_00 (0x005DAFF0, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005DAFF0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005DAFF0.cpp --va 0x005DAFF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@BehaviourAnimPulse@@|vfunc_00@BehaviourAnimPulse@' --size 57

// unit: same source as xb 0x001C4870 (BehaviourAnimPulse::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// BehaviourAnimPulse::vfunc_00 (0x001C4870, 59 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class BehaviourAnimPulse {
  public:
    virtual bool vfunc_00(int a1);
    virtual bool vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
    virtual void vfunc_05();
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

bool BehaviourAnimPulse::vfunc_00(int arg0) {
    if (!m_Field04 && !m_Field08) {
        return false;
    }
    if (!vfunc_01()) {
        vfunc_04(arg0);
        vfunc_05();
    }
    return true;
}

// ============================================================================
// [VERIFIED] BehaviourAnimPulse::vfunc_01 (0x005DB030, 38 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns 1 if two stored values both match and the flag is set, otherwise 0.
// ============================================================================
// bin: pc
// va: 0x005DB030
// what: Returns 1 if two stored values both match and the flag is set, otherwise 0.
// tool: claude-haiku
class Class_005DB030 {
public:
    int sub_005DB030();
    char m_pad00[0x18];
    int m_Field18;
    char m_pad1C[0xC];
    float m_Field28;
    bool m_Field2C;
    char m_pad2D[0x3];
    int m_Field30;
    char m_pad34[0x4];
    float m_Field38;
};

int Class_005DB030::sub_005DB030() {
    if (m_Field2C) {
        if (m_Field30 == m_Field18) {
            if (m_Field38 == m_Field28) {
                return 1;
            }
        }
    }
    return 0;
}

// ============================================================================
// [VERIFIED] BehaviourAnimPulse::vfunc_02 (0x005DB060, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BehaviourAnimPulse::vfunc_02 (0x001C48E0), which was matched first;
// its addresses and names were swapped for this function's.
// BehaviourAnimPulse::vfunc_02 (0x005DB060, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class BehaviourAnimPulse
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual bool vfunc_02(bool a1);
    char m_pad04[0x28];
    bool m_Field2C; // +0x2C
};

bool BehaviourAnimPulse::vfunc_02(bool a1)
{
    m_Field2C = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] BehaviourAnimPulse::vfunc_03 (0x005DB070, 7 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005DB070
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005DB070.cpp --va 0x005DB070 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@BehaviourAnimPulse@@|vfunc_03@BehaviourAnimPulse@' --size 7

// Same machine code as BehaviourAnimPulse::vfunc_03 (0x001C48F0), which was matched first;
// its addresses and names were swapped for this function's.
// BehaviourAnimPulse::vfunc_03 (0x005DB070, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class BehaviourAnimPulse {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
    char m_pad04[0x14];
    int m_Field18; // +0x18
    char m_pad1C[0x14];
    int m_Field30; // +0x30
};

int BehaviourAnimPulse::vfunc_03() {
    int value;

    value = m_Field18;
    m_Field30 = m_Field18;
    return value;
}

// ============================================================================
// [VERIFIED] BehaviourAnimPulse::vfunc_04 (0x005DB080, 123 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances an integer value by a scaled signed event delta, clamps it to its bounds and reverses direction at either boundary.
// ============================================================================
// bin: pc
// va: 0x005DB080
// what: Advances an integer value by a scaled signed event delta, clamps it to its bounds and reverses direction at either boundary.
// tool: gpt-6.1-sol
// how: read

struct Ev_005DB080
{
    int a;
    int m4;
};

class Obj_005DB080
{
public:
    char m_pad00[0x0C];
    float m_0c;
    int m_10;
    int m_14;
    int m_18;
    char m_pad1c[0x2C - 0x1C];
    unsigned char m_2c;
    char m_pad2d[0x30 - 0x2D];
    int m_30;
    signed char m_34;
    void sub_005DB080(Ev_005DB080* p);
};

void Obj_005DB080::sub_005DB080(Ev_005DB080* p)
{
    if (m_2c != 0 && m_30 == m_18)
        return;
    int v = p->m4;
    signed char dl = m_34;
    int delta = (int)((unsigned int)v * m_0c * dl);
    m_30 += delta;
    if (m_30 > m_14)
    {
        m_30 = m_14;
        m_34 = (signed char)-dl;
    }
    else if (m_30 < m_10)
    {
        m_30 = m_10;
        m_34 = (signed char)-dl;
    }
}

// ============================================================================
// [VERIFIED] BehaviourAnimPulse::vfunc_05 (0x005DB100, 41 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sends this object's flag value to two linked objects if they exist.
// ============================================================================
// bin: pc
// va: 0x005DB100
// what: Sends this object's flag value to two linked objects if they exist.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001C4E00 (0x001C4E00), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005DB100 (0x005DB100, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_29(bool);
};

class Class_005DB100
{
public:
    void sub_005DB100();
    char m_pad00[0x4];
    int m_Field04; // +0x04
    int m_Field08; // +0x08
    char m_pad0C[0x24];
    bool m_Field30; // +0x30
};

void Class_005DB100::sub_005DB100()
{
    if (m_Field04) {
        ((Object*)m_Field04)->vfunc_29(m_Field30);
    }
    if (m_Field08) {
        ((Object*)m_Field08)->vfunc_29(m_Field30);
    }
}

