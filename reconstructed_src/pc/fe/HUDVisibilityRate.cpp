// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDVisibilityRate.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDVisibilityRate::vfunc_00 (0x005C6AB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDVisibilityRate::vfunc_00 (0x005C6AB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829218[];

class HUDVisibilityRate
{
public:
    virtual void* vfunc_00();
};

void* HUDVisibilityRate::vfunc_00()
{
    return DAT_00829218;
}

// ============================================================================
// [VERIFIED] HUDVisibilityRate::vfunc_59 (0x005C6AC0, 140 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: HUDVisibilityRate: creates its display element, passes it three of its settings through the element's setters, and keeps it.
// ============================================================================
// bin: pc
// va: 0x005C6AC0
// what: HUDVisibilityRate: creates its display element, passes it three of its settings through the element's setters, and keeps it.
// tool: Claude Opus 5.5 (matching swarm)
// verify: python portal/verify.py reports/to_submit/pc_005C6AC0.cpp --va 0x005C6AC0 --bin pc --match '?vfunc_59@HUDVisibilityRate@@'

// HUDVisibilityRate::vfunc_59 (PC 0x005C6AC0, 140 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Class_005A2390
{
    Class_005A2390();
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int);
    virtual void vfunc_10(int);
    virtual void vfunc_11(int, int, int);
    char m_pad04[0x20];
};

class HUDVisibilityRate
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19();
    virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23();
    virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31();
    virtual void vfunc_32(); virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35();
    virtual void vfunc_36(); virtual void vfunc_37(); virtual void vfunc_38(); virtual void vfunc_39();
    virtual void vfunc_40(); virtual void vfunc_41(); virtual void vfunc_42(); virtual void vfunc_43();
    virtual void vfunc_44(); virtual void vfunc_45(); virtual void vfunc_46(); virtual void vfunc_47();
    virtual void vfunc_48(); virtual void vfunc_49(); virtual void vfunc_50(); virtual void vfunc_51();
    virtual void vfunc_52(); virtual void vfunc_53(); virtual void vfunc_54(); virtual void vfunc_55();
    virtual void vfunc_56(); virtual void vfunc_57(); virtual void vfunc_58();
    virtual void vfunc_59();
    char m_pad04[0x64];
    Class_005A2390* m_Field68; // +0x68
    int m_Field6C; // +0x6C
    char m_pad70[0x18];
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
    int m_Field90; // +0x90
    int m_Field94; // +0x94
};

void HUDVisibilityRate::vfunc_59()
{
    Class_005A2390* item = new Class_005A2390;
    item->vfunc_09(m_Field6C);
    item->vfunc_10(m_Field88);
    item->vfunc_11(m_Field8C, m_Field90, m_Field94);
    m_Field68 = item;
}

// ============================================================================
// [VERIFIED] HUDVisibilityRate::vfunc_54 (0x005C6B50, 81 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Updates the visibility meter: refreshes its shown state, and while it is active or has a target, advances it and passes the time on to its gauge, switching itse
// ============================================================================
// bin: pc
// va: 0x005C6B50
// what: Updates the visibility meter: refreshes its shown state, and while it is active or has a target, advances it and passes the time on to its gauge, switching itself off once the gauge is finished.
// tool: Claude Opus 5.5 (matching swarm)

// HUDVisibilityRate::vfunc_54 (PC 0x005C6B50, 81 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int);
    virtual bool vfunc_07();
};

bool __cdecl sub_0063F6C0(void);

class HUDVisibilityRate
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
    virtual void vfunc_37(bool, bool);
    virtual void vfunc_38();
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54(int a1);
    void sub_005A3990(int);
    char m_pad04[0x24];
    int m_Field28; // +0x28
    char m_pad2C[0x34];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x7];
    Field68* m_Field68; // +0x68
};

void HUDVisibilityRate::vfunc_54(int a1)
{
    vfunc_37(sub_0063F6C0(), false);
    if (!(m_Field60 & 1)) {
        if (m_Field28 == -1) goto L_4C;
    }
    sub_005A3990(a1);
    if (m_Field68->vfunc_07()) {
        m_Field68->vfunc_06(a1);
        return;
    }
    m_Field60 &= 254;
L_4C:
    ;
}

// ============================================================================
// [VERIFIED] HUDVisibilityRate::vfunc_01 (0x005C81E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDVisibilityRate::vfunc_01 (0x005C81E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C6A90(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDVisibilityRate
{
public:
    virtual void vfunc_00();
    virtual HUDVisibilityRate* vfunc_01(int a1);
};

HUDVisibilityRate* HUDVisibilityRate::vfunc_01(int a1)
{
    sub_005C6A90();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

