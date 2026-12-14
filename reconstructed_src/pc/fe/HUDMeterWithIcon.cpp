// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDMeterWithIcon.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_00 (0x005C6240, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDMeterWithIcon::vfunc_00 (0x005C6240, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829194[];

class HUDMeterWithIcon
{
public:
    virtual void* vfunc_00();
};

void* HUDMeterWithIcon::vfunc_00()
{
    return DAT_00829194;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_59 (0x005C6250, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDMeterWithIcon::vfunc_59 (0x00198BB0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDMeterWithIcon::vfunc_59 (0x005C6250, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class HUDMeterWithIcon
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
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    char m_pad04[0x64];
    int m_Field68; // +0x68
};

void HUDMeterWithIcon::vfunc_59()
{
    m_Field68 = 0;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_29 (0x005C6260, 106 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: HUDMeterWithIcon: HUDCallout2's step (0x193150), slot 59 when MeterName is set, then finds LayerName / IconName into +0x70 / +0x78 and passes the flag.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6260.cpp --va 0x005C6260 --bin pc --match 'vfunc_29@HUDMeterWithIcon@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C6260
// what: HUDMeterWithIcon: HUDCallout2's step (0x193150), slot 59 when MeterName is set, then finds LayerName / IconName into +0x70 / +0x78 and passes the flag.
// how: twin
// unit: same source as xb 0x00198BC0 (xb_00198BC0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_00438F20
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
    virtual void vfunc_17(bool value);
};

extern "C" Class_00438F20* __cdecl sub_00438F20(const char* name);

class HUDMeterWithIcon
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
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    void sub_005A3870();   // the step of HUDCallout2
    char m_pad04[0x5C];
    unsigned char m_Bits60 : 4;   // +0x60
    bool m_Flag4 : 1;
    char m_pad61[0x0B];
    const char* m_MeterName;      // +0x6C
    Class_00438F20* m_Field70;    // +0x70
    const char* m_LayerName;      // +0x74
    Class_00438F20* m_Field78;    // +0x78
    const char* m_IconName;       // +0x7C
};

void HUDMeterWithIcon::vfunc_29()
{
    sub_005A3870();
    if (m_MeterName) {
        vfunc_59();
    }
    if (m_LayerName) {
        m_Field70 = sub_00438F20(m_LayerName);
        if (m_Field70) {
            m_Field70->vfunc_17(m_Flag4);
        }
    }
    if (m_IconName) {
        m_Field78 = sub_00438F20(m_IconName);
        if (m_Field78) {
            m_Field78->vfunc_17(m_Flag4);
        }
    }
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_54 (0x005C62D0, 63 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C62D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C62D0.cpp --va 0x005C62D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_54@HUDMeterWithIcon@@|vfunc_54@HUDMeterWithIcon@' --size 63

// Same machine code as HUDMeterWithIcon::vfunc_54 (0x00198C40), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: 
// origin-tool: the portal's starter code (no AI)

// HUDMeterWithIcon::vfunc_54 (0x005C62D0, 63 bytes)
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

class HUDMeterWithIcon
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

void HUDMeterWithIcon::vfunc_54(int arg0)
{
    if ((m_Field60 & 1) || m_Field28 != -1) {
        sub_005A3990(arg0);
        if (m_Field68->vfunc_07()) {
            m_Field68->vfunc_06(arg0);
            return;
        }
        m_Field60 &= 254;
    }
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_35 (0x005C6310, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks 0x1933E0 of the same object with its three arguments and returns its true/false answer.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6310.cpp --va 0x005C6310 --bin pc --match 'vfunc_35@HUDMeterWithIcon@'
// bin: pc
// va: 0x005C6310
// what: Asks 0x1933E0 of the same object with its three arguments and returns its true/false answer.
// how: twin
// unit: byte twin of xb 0x00198C80 (xb_00198C80): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class HUDMeterWithIcon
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
    virtual bool vfunc_35(int a1, int a2, int a3);
    bool sub_005A3AF0(int a1, int a2, int a3);
};

bool HUDMeterWithIcon::vfunc_35(int a1, int a2, int a3)
{
    if (sub_005A3AF0(a1, a2, a3)) {
        return true;
    }
    return false;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_44 (0x005C6330, 139 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Tries to activate the HUD element and, on failure, queries two fallback values and registers both stored identifiers before returning false.
// ============================================================================
// bin: pc
// va: 0x005C6330
// what: Tries to activate the HUD element and, on failure, queries two fallback values and registers both stored identifiers before returning false.
// tool: gpt-6.1-sol
// how: read

extern "C" void* __cdecl sub_00430570(void);

struct P2 { float sub_00430590(int a, int b); };
struct P3 { float sub_00430590(int a, int b, int c); };
struct P0 { void sub_00430920(int a, void* b, int c); };

struct HV {
  virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0; virtual void v04() = 0;
  virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0; virtual void v08() = 0; virtual void v09() = 0;
  virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
  virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
  virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
  virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
  virtual void v30() = 0; virtual void v31() = 0; virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0;
  virtual void v35() = 0; virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
  virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0; virtual void v44() = 0;
  virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0; virtual void v48() = 0; virtual void v49() = 0;
  virtual void v50() = 0; virtual void v51() = 0; virtual void v52() = 0; virtual void v53() = 0; virtual void v54() = 0;
  virtual void v55() = 0; virtual void v56() = 0; virtual void v57() = 0; virtual void v58() = 0; virtual void v59() = 0;
  virtual void v60(float f) = 0;
  virtual void v61(float f) = 0;
};

struct HUDElement2 : HV {
  bool ActivateElement(void* a);
  bool sub_005C6330(void* a);
};

bool HUDElement2::sub_005C6330(void* a) {
  if (ActivateElement(a)) return true;
  char* s = (char*)this;
  void* e = sub_00430570();
  ((HV*)this)->v61(((P2*)e)->sub_00430590(*(int*)(s + 0x84), 0));
  ((HV*)this)->v60(((P3*)e)->sub_00430590(*(int*)(s + 0x80), 0, 1));
  ((P0*)e)->sub_00430920(*(int*)(s + 0x80), s + 0x64, 0);
  ((P0*)e)->sub_00430920(*(int*)(s + 0x84), s + 0x64, 0);
  return false;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_45 (0x005C63C0, 83 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: HUDMeterWithIcon: unless the base step (0x193D50) says yes, registers its second base (+0x64) under DataValue and DataValueMax (0xEBA00); false.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C63C0.cpp --va 0x005C63C0 --bin pc --match 'vfunc_45@HUDMeterWithIcon@'
// bin: pc
// va: 0x005C63C0
// what: HUDMeterWithIcon: unless the base step (0x193D50) says yes, registers its second base (+0x64) under DataValue and DataValueMax (0xEBA00); false.
// how: twin
// unit: byte twin of xb 0x00198D30 (xb_00198D30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_004309D0
{
public:
    virtual void vfunc_00();
};

class Class_00430570
{
public:
    void sub_004309D0(int key, Class_004309D0* listener);
};

extern "C" Class_00430570* __cdecl sub_00430570();

class Class_005A44F0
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
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool vfunc_45(int a1);
    bool sub_005A44F0(int a1);
    char m_pad04[0x60];
};

class HUDMeterWithIcon : public Class_005A44F0, public Class_004309D0
{
public:
    virtual bool vfunc_45(int a1);
    char m_pad68[0x18];
    int m_DataValue;      // +0x80
    int m_DataValueMax;   // +0x84
};

bool HUDMeterWithIcon::vfunc_45(int a1)
{
    if (sub_005A44F0(a1)) {
        return true;
    }
    sub_00430570()->sub_004309D0(m_DataValue, this);
    sub_00430570()->sub_004309D0(m_DataValueMax, this);
    return false;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_37 (0x005C6420, 82 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: HUDMeterWithIcon: unless the base step (0x193DE0) says yes, passes argument 1 to slot 8 of +0x68, slot 17 of +0x70 and (IconName set) slot 17 of +0x78.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C6420.cpp --va 0x005C6420 --bin pc --match 'vfunc_37@HUDMeterWithIcon@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C6420
// what: HUDMeterWithIcon: unless the base step (0x193DE0) says yes, passes argument 1 to slot 8 of +0x68, slot 17 of +0x70 and (IconName set) slot 17 of +0x78.
// how: twin
// unit: same source as xb 0x00198D90 (xb_00198D90): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_00023EC0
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
    virtual void vfunc_08(int a1);
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14();
    virtual void vfunc_15();
    virtual void vfunc_16();
    virtual void vfunc_17(int a1);
};

class HUDMeterWithIcon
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
    virtual bool vfunc_37(int a1, int a2);
    bool sub_005A4580(int a1, int a2);   // the base class step
    char m_pad04[0x64];
    Class_00023EC0* m_Field68;   // +0x68
    const char* m_MeterName;     // +0x6C
    Class_00023EC0* m_Field70;   // +0x70
    const char* m_LayerName;     // +0x74
    Class_00023EC0* m_Field78;   // +0x78
    const char* m_IconName;      // +0x7C
};

bool HUDMeterWithIcon::vfunc_37(int a1, int a2)
{
    if (sub_005A4580(a1, a2)) {
        return true;
    }
    if (m_Field68) {
        m_Field68->vfunc_08(a1);
    }
    if (m_Field70) {
        m_Field70->vfunc_17(a1);
    }
    if (m_IconName) {
        m_Field78->vfunc_17(a1);
    }
    return false;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_00 (0x005C6480, 62 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Dispatches a value to one of two handlers on the linked object if it matches one of two stored codes, otherwise returns it unchanged.
// ============================================================================
// bin: pc
// va: 0x005C6480
// what: Dispatches a value to one of two handlers on the linked object if it matches one of two stored codes, otherwise returns it unchanged.
// tool: claude-haiku
struct Obj_005C6480
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual void d53();
    virtual void d54();
    virtual void d55();
    virtual void d56();
    virtual void d57();
    virtual void d58();
    virtual void d59();
    virtual int v60(int a, int b);
    virtual int v61(int a);
};

struct Arg_005C6480
{
    char m_pad00[0x8];
    int m_Field08;
};

class Class_005C6480
{
public:
    int sub_005C6480(int a1, Arg_005C6480* a2);
    char m_pad00[0x1C];
    int m_Field1C;
    int m_Field20;
};

int Class_005C6480::sub_005C6480(int a1, Arg_005C6480* a2)
{
    if (a1 == m_Field1C) {
        Obj_005C6480* o = (Obj_005C6480*)((char*)this - 0x64);
        return o->v60(a2->m_Field08, 0);
    }
    if (a1 == m_Field20) {
        Obj_005C6480* o = (Obj_005C6480*)((char*)this - 0x64);
        return o->v61(a2->m_Field08);
    }
    return a1;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_60 (0x005C64C0, 42 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sends a value to one of two handlers on the linked object based on the flag and sets a dirty bit.
// ============================================================================
// bin: pc
// va: 0x005C64C0
// what: Sends a value to one of two handlers on the linked object based on the flag and sets a dirty bit.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00197160 (0x00197160), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005C64C0 (0x005C64C0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
    virtual void vfunc_02(int);
};

class Class_005C64C0
{
public:
    void sub_005C64C0(int a1, bool a2);
    char m_pad00[0x60];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x7];
    Field68* m_Field68; // +0x68
};

void Class_005C64C0::sub_005C64C0(int a1, bool a2)
{
    if (a2) {
        m_Field68->vfunc_02(a1);
        m_Field60 |= 1;
        return;
    }
    m_Field68->vfunc_01(a1);
    m_Field60 |= 1;
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_61 (0x005C64F0, 74 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes zero for an input below the threshold or passes the input otherwise, then sets the local update bit.
// ============================================================================
// bin: pc
// va: 0x005C64F0
// what: Passes zero for an input below the threshold or passes the input otherwise, then sets the local update bit.
// tool: gpt-6.1-sol
// how: read

extern "C" void _ReadWriteBarrier();
extern "C" float DAT_0072F994;

class Obj68
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(float f);
};

class Class_005C64F0
{
public:
    void sub_005C64F0(volatile float a1);
 void set(volatile float v){int bits=*(volatile int*)&v;m_Field68->v04(*(float*)&bits);m_Field60|=1;}
    char m_pad00[0x60];
    unsigned char m_Field60;
    char m_pad61[0x7];
    Obj68* m_Field68;
};


void Class_005C64F0::sub_005C64F0(float a1) {
    if (a1 < DAT_0072F994) {
        _ReadWriteBarrier();
        *(int*)&a1 = 0;
        int bits = *(volatile int*)&a1;
        m_Field68->v04(*(float*)&bits);
        m_Field60 |= 1;
    } else {
        int bits = *(int*)&a1;
        *(volatile int*)&a1 = bits;
        m_Field68->v04(*(float*)&bits);
        m_Field60 |= 1;
    }
}

// ============================================================================
// [VERIFIED] HUDMeterWithIcon::vfunc_01 (0x005C7850, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDMeterWithIcon::vfunc_01 (0x005C7850, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C61E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDMeterWithIcon
{
public:
    virtual void vfunc_00();
    virtual HUDMeterWithIcon* vfunc_01(int a1);
};

HUDMeterWithIcon* HUDMeterWithIcon::vfunc_01(int a1)
{
    sub_005C61E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

