// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GameSimObject.cpp (19 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 19 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_05 (0x00442CA0, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates the linked object's flag and clears the pending bit.
// ============================================================================
// bin: pc
// va: 0x00442CA0
// what: Updates the linked object's flag and clears the pending bit.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" void __stdcall sub_00438400(int a);
extern "C" void __cdecl sub_00462170(int a, unsigned char b);

class Obj_00442CA0
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual int v39();
    void sub_00442CA0(int a);
    char m_pad04[0xA1];
    unsigned char m_A5;
};

void Obj_00442CA0::sub_00442CA0(int a)
{
    sub_00438400(a);
    if (v39()) {
        sub_00462170(v39(), (unsigned char)((m_A5 >> 1) & 1));
    }
    m_A5 &= 0xfe;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_42 (0x00442D20, 43 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards the given value to the attached target object's handler when one is present.
// ============================================================================
// bin: pc
// va: 0x00442D20
// what: Forwards the given value to the attached target object's handler when one is present.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00442D20.cpp --va 0x00442D20 --bin pc --match 'sub_00442D20'
// unit: byte twin of xb 0x0002A1C0 (sub_0002A1C0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00442D20 (0x0002A1C0, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00420760(int, int);

class Class_00442D20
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
    virtual int vfunc_40();
    void sub_00442D20(int a1);
};

void Class_00442D20::sub_00442D20(int a1)
{
    if (vfunc_40()) {
        sub_00420760(vfunc_40(), a1);
    }
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_43 (0x00442D50, 40 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442D50.cpp --va 0x00442D50 --bin pc --match 'vfunc_43@GameSimObject@@|vfunc_43@GameSimObject@'
// bin: pc
// va: 0x00442D50
// unit: byte twin of xb 0x0002A0A0 (GameSimObject::vfunc_43): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GameSimObject::vfunc_43 (0x0002A0A0, 40 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __cdecl sub_004207F0(int);

class GameSimObject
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
    virtual int vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual bool vfunc_43();
};

bool GameSimObject::vfunc_43()
{
    if (vfunc_40()) {
        return sub_004207F0(vfunc_40());
    }
    return false;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_17 (0x00442D80, 63 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores an enable bit from the input and forwards the input to the object returned by a virtual query when present.
// ============================================================================
// bin: pc
// va: 0x00442D80
// what: Stores an enable bit from the input and forwards the input to the object returned by a virtual query when present.
// tool: gpt-6.1-sol
// how: read

// sub_00442D80 (0x00442D80, 63 bytes)

extern "C" int __cdecl sub_00462170(int a1,int a2);

class Class_00442D80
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
    virtual void vfunc_36(); virtual void vfunc_37(); virtual void vfunc_38();
    virtual int vfunc_39();
    void sub_00442D80(int a1);
    char m_pad04[0xA1];
    struct {unsigned char spare:1, enabled:1, rest:6;} m_FieldA5; // +0xA5
};

void Class_00442D80::sub_00442D80(int a1)
{
    m_FieldA5.enabled = a1;
    if (vfunc_39()) {
        sub_00462170(vfunc_39(),a1);
    }
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_47 (0x00442DC0, 29 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks its own slot 39 for an object and returns what 0x486E0 makes of it; the largest float when there is none.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442DC0.cpp --va 0x00442DC0 --bin pc --match 'vfunc_47@GameSimObject@'
// bin: pc
// va: 0x00442DC0
// what: Asks its own slot 39 for an object and returns what 0x486E0 makes of it; the largest float when there is none.
// how: twin
// unit: byte twin of xb 0x0002A120 (xb_0002A120): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

extern "C" float __cdecl sub_004623A0(int object);

class GameSimObject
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
    virtual int vfunc_39();      // +0x9C
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual float vfunc_47();
};

float GameSimObject::vfunc_47()
{
    int object = vfunc_39();
    if (object) {
        return sub_004623A0(object);
    }
    return 3.402823466e+38f;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_49 (0x00442E70, 43 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes the first argument to the attached target when the object has one.
// ============================================================================
// bin: pc
// va: 0x00442E70
// what: Passes the first argument to the attached target when the object has one.
// how: read
// tool: model not recorded
// verify: python portal/verify.py reports/to_submit/pc_00442E70.cpp --va 0x00442E70 --bin pc --match 'sub_00442E70'
// unit: byte twin of xb 0x0002A1C0 (sub_0002A1C0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00442E70 (0x0002A1C0, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_004622C0(int, int);

class Class_00442E70 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_05();
    virtual void vfunc_04();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_09();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_13();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_15();
    virtual void vfunc_14();
    virtual void vfunc_16();
    virtual void vfunc_17();
    virtual void vfunc_18();
    virtual void vfunc_19();
    virtual void vfunc_20();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_21();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_27();
    virtual void vfunc_26();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_32();
    virtual void vfunc_31();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual int vfunc_40();
    virtual void vfunc_39();
    void sub_00442E70(int a1, int a2, int a3);
};

void Class_00442E70::sub_00442E70(int a1, int a2, int a3) {
    if (vfunc_40()) {
        sub_004622C0(vfunc_40(), a1);
    }
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_52 (0x00442EA0, 43 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes the given value to the attached target when the object has one.
// ============================================================================
// bin: pc
// va: 0x00442EA0
// what: Passes the given value to the attached target when the object has one.
// how: read
// tool: model not recorded
// verify: python portal/verify.py reports/to_submit/pc_00442EA0.cpp --va 0x00442EA0 --bin pc --match 'sub_00442EA0'
// unit: byte twin of xb 0x0002A280 (sub_0002A280): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00442EA0 (0x0002A280, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00462290(int, int);

class Class_00442EA0 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_08();
    virtual void vfunc_07();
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
    virtual int vfunc_40();
    virtual void vfunc_39();
    void sub_00442EA0(int a1);
};

void Class_00442EA0::sub_00442EA0(int a1) {
    if (vfunc_40()) {
        sub_00462290(vfunc_40(), a1);
    }
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_62 (0x00442ED0, 35 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00442ED0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00442ED0.cpp --va 0x00442ED0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_62@GameSimObject@@|vfunc_62@GameSimObject@' --size 35

// unit: same source as xb 0x0002A210 (GameSimObject::vfunc_62): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// GameSimObject::vfunc_62 (0x0002A210, 52 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameSimObject {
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
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62(bool a1, bool a2);
    char m_pad04[0xA0];
    unsigned char m_FieldA4; // +0xA4
};

void GameSimObject::vfunc_62(bool arg0, bool arg1) {
    if (arg0) {
        m_FieldA4 = (unsigned char)(m_FieldA4 | arg1);
        return;
    }
    m_FieldA4 = (unsigned char)(m_FieldA4 & ((unsigned char)(~arg1)));
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_00 (0x00442FC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GameSimObject::vfunc_00 (0x00442FC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080F254[];

class GameSimObject
{
public:
    virtual void* vfunc_00();
};

void* GameSimObject::vfunc_00()
{
    return DAT_0080F254;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_46 (0x00442FD0, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads flag bit 1 of the byte at +0xA5.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442FD0.cpp --va 0x00442FD0 --bin pc --match 'vfunc_46@GameSimObject@@|vfunc_46@GameSimObject@'
// bin: pc
// va: 0x00442FD0
// what: Reads flag bit 1 of the byte at +0xA5.
// how: twin
// unit: byte twin of xb 0x0002A330 (GameSimObject::vfunc_46): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'read one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_00442FD0
{
public:
    bool sub_00442FD0();
    char m_pad00[0xA5];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
};

bool Class_00442FD0::sub_00442FD0()
{
    return m_Flag1;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_53 (0x00442FE0, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets flag bit 2 of the byte at +0xA5.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00442FE0.cpp --va 0x00442FE0 --bin pc --match 'vfunc_53@GameSimObject@@|vfunc_53@GameSimObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00442FE0
// what: Sets flag bit 2 of the byte at +0xA5.
// how: twin
// unit: same source as xb 0x0002A340 (GameSimObject::vfunc_53): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'set one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_00442FE0
{
public:
    void sub_00442FE0(bool value);
    char m_pad00[0xA5];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
};

void Class_00442FE0::sub_00442FE0(bool value)
{
    m_Flag2 = value;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_54 (0x00443000, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Reads flag bit 2 of the byte at +0xA5.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00443000.cpp --va 0x00443000 --bin pc --match 'vfunc_54@GameSimObject@@|vfunc_54@GameSimObject@'
// bin: pc
// va: 0x00443000
// what: Reads flag bit 2 of the byte at +0xA5.
// how: twin
// unit: byte twin of xb 0x0002A360 (GameSimObject::vfunc_54): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'read one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_00443000
{
public:
    bool sub_00443000();
    char m_pad00[0xA5];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
};

bool Class_00443000::sub_00443000()
{
    return m_Flag2;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_59 (0x00443010, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00443010.cpp --va 0x00443010 --bin pc --match 'vfunc_59@GameSimObject@@|vfunc_59@GameSimObject@'
// bin: pc
// va: 0x00443010
// unit: byte twin of xb 0x0002A370 (GameSimObject::vfunc_59): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// GameSimObject::vfunc_59 (0x0002A370, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameSimObject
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
    virtual bool vfunc_59();
    char m_pad04[0x94];
    bool m_Field98; // +0x98
};

bool GameSimObject::vfunc_59()
{
    return m_Field98;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_61 (0x00443020, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00443020.cpp --va 0x00443020 --bin pc --match 'vfunc_61@GameSimObject@@|vfunc_61@GameSimObject@'
// bin: pc
// va: 0x00443020
// unit: byte twin of xb 0x0002A380 (GameSimObject::vfunc_61): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// GameSimObject::vfunc_61 (0x0002A380, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameSimObject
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
    virtual void vfunc_60();
    virtual bool vfunc_61(bool a1);
    char m_pad04[0x94];
    bool m_Field98; // +0x98
};

bool GameSimObject::vfunc_61(bool a1)
{
    m_Field98 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_63 (0x00443030, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00443030.cpp --va 0x00443030 --bin pc --match 'vfunc_63@GameSimObject@@|vfunc_63@GameSimObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00443030
// unit: same source as xb 0x0002A390 (GameSimObject::vfunc_63): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GameSimObject::vfunc_63 (0x0002A390, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameSimObject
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
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    virtual int vfunc_63();
    char m_pad04[0xA0];
    bool m_FieldA4; // +0xA4
};

int GameSimObject::vfunc_63()
{
    return m_FieldA4 != 0;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_04 (0x004430D0, 275 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets a mode, selects default or nonzero override vectors and a scalar, then forwards them through three virtual updates.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004430D0.cpp --va 0x004430D0 --bin pc --match sub_004430D0@Obj
// bin: pc
// what: Sets a mode, selects default or nonzero override vectors and a scalar, then forwards them through three virtual updates.
// va: 0x004430D0
// tool: gpt-6.1-sol
// how: read

struct Vec3 {
 float x,y,z;
 Vec3() {}
 Vec3(float a,float b,float c):x(a),y(b),z(c) {}
 bool sub_00660770(const Vec3&,float);
};
struct Obj {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(const Vec3&); virtual void v30(const Vec3&); virtual void v31(float);
 char pad4[44];float f30; char pad34[32];Vec3 a54; char pad60[4];Vec3 a64; char pad70[4];Vec3 a74,a80;float f8c;
 void sub_004444D0(bool);
 void sub_004430D0(bool);
};
void Obj::sub_004430D0(bool flag) {
 sub_004444D0(flag);
 Vec3 a=a64;
 Vec3 b=a54;
 float f=f30;
 if(flag) {
  if(!a74.sub_00660770(Vec3(0,0,0),0.00001f)) a=a74;
  if(!a80.sub_00660770(Vec3(0,0,0),0.00001f)) b=a80;
  f=-f8c;
 }
 v29(a);
 v30(b);
 v31(f);
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_01 (0x00443210, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GameSimObject::vfunc_01 (0x00443210, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00443040(void);
extern "C" void __cdecl sub_0043CE70(int);

class GameSimObject
{
public:
    virtual void vfunc_00();
    virtual GameSimObject* vfunc_01(int a1);
};

GameSimObject* GameSimObject::vfunc_01(int a1)
{
    sub_00443040();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_57 (0x00559000, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameSimObject::vfunc_44 (Proto 0x0024E650), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00559000
// what: 
// tool: the portal's starter code (no AI)

// GameSimObject::vfunc_57 (Proto 0x00559000, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameSimObject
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
    virtual bool vfunc_57(int a1);
};

bool GameSimObject::vfunc_57(int a1)
{
    return false;
}

// ============================================================================
// [VERIFIED] GameSimObject::vfunc_55 (0x0068CA10, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as GameSimObject::vfunc_55 (0x0004A770), which was matched first;
// its addresses and names were swapped for this function's.
// GameSimObject::vfunc_55 (0x0068CA10, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class GameSimObject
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
    virtual bool vfunc_55(int a1, int a2);
};

bool GameSimObject::vfunc_55(int a1, int a2)
{
    return 0;
}

