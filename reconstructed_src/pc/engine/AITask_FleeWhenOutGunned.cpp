// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_FleeWhenOutGunned.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_39 (0x0050F560, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0050F560.cpp --va 0x0050F560 --bin pc --match 'vfunc_39@AITask_FleeWhenOutGunned@@|vfunc_39@AITask_FleeWhenOutGunned@'
// bin: pc
// va: 0x0050F560
// unit: byte twin of xb 0x00106DD0 (AITask_FleeWhenOutGunned::vfunc_39): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as AITask_FleeWhenOutGunned::vfunc_36 (Proto 0x000F0430), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeWhenOutGunned::vfunc_39 (Proto 0x00106DD0, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0050EFB0(int);

class AITask_FleeWhenOutGunned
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
    virtual void vfunc_38();
    virtual void vfunc_39();
    char m_pad04[0x13D];
    bool m_Field141; // +0x141
};

void AITask_FleeWhenOutGunned::vfunc_39()
{
    sub_0050EFB0(0);
    m_Field141 = false;
}

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_37 (0x0050FD10, 109 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0050FD10
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0050FD10.cpp --va 0x0050FD10 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@AITask_FleeWhenOutGunned@@|vfunc_37@AITask_FleeWhenOutGunned@' --size 109

// unit: same source as xb 0x001074B0 (AITask_FleeWhenOutGunned::vfunc_37): its verified C++ with the addresses renamed; the PC row gives other bytes than the Xbox one (portal/scripts/families/pc_port_at.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Object {
    bool sub_004444E0(int);
    void sub_00501300();
    void sub_00577040(int, int);
};

extern "C" char DAT_0073A370[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_00492520(int, int, int);
extern "C" void __stdcall sub_0050EFB0(int);

class AITask_FleeWhenOutGunned {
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
    int sub_0050D6C0();
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    char m_pad24[0x11D];
    bool m_Field141; // +0x141
    bool m_Field142; // +0x142
};

void AITask_FleeWhenOutGunned::vfunc_37() {
    Object *ptr;

    sub_0050EFB0(1);
    ptr = (Object *)sub_00443A00(m_Field20);
    if (!m_Field141 && ptr->sub_004444E0(34)) {
        sub_00492520((int)this, 1, (int)DAT_0073A370);
    }
    m_Field141 = true;
    ptr->sub_00577040(6, 0);
    if (m_Field142) {
        ((Object *)sub_0050D6C0())->sub_00501300();
    }
}

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_00 (0x0050FEF0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeWhenOutGunned::vfunc_00 (0x0050FEF0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008245B0[];

class AITask_FleeWhenOutGunned
{
public:
    virtual void* vfunc_00();
};

void* AITask_FleeWhenOutGunned::vfunc_00()
{
    return DAT_008245B0;
}

// ============================================================================
// [VERIFIED] AITask_FleeWhenOutGunned::vfunc_01 (0x005100D0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_FleeWhenOutGunned::vfunc_01 (0x005100D0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005100F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_FleeWhenOutGunned
{
public:
    virtual void vfunc_00();
    virtual AITask_FleeWhenOutGunned* vfunc_01(int a1);
};

AITask_FleeWhenOutGunned* AITask_FleeWhenOutGunned::vfunc_01(int a1)
{
    sub_005100F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

