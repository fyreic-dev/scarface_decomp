// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/AITask_IdleChatInitiate.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 14 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_00 (0x00527BC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_00 (0x00527BC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824164[];

class AITask_IdleChatInitiate
{
public:
    virtual void* vfunc_00();
};

void* AITask_IdleChatInitiate::vfunc_00()
{
    return DAT_00824164;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_57 (0x00527BD0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_57 (0x00527BD0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005330A0(void);

class AITask_IdleChatInitiate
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
};

void AITask_IdleChatInitiate::vfunc_57()
{
    sub_005330A0();
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_01 (0x00527C80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_01 (0x00527C80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00527BE0(void);
extern "C" void __cdecl sub_0043CE70(int);

class AITask_IdleChatInitiate
{
public:
    virtual void vfunc_00();
    virtual AITask_IdleChatInitiate* vfunc_01(int a1);
};

AITask_IdleChatInitiate* AITask_IdleChatInitiate::vfunc_01(int a1)
{
    sub_00527BE0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_49 (0x00532F60, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Adds 1 to the global at 0x00824A48.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00532F60.cpp --va 0x00532F60 --bin pc --match sub_00532F60
// bin: pc
// va: 0x00532F60
// what: Adds 1 to the global at 0x00824A48.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

extern int DAT_00824A48;

void __cdecl sub_00532F60()
{
    DAT_00824A48 += 1;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_44 (0x00532F70, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatInitiate::vfunc_44 (0x00126090), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_44 (0x00532F70, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_IdleChatInitiate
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
    virtual void vfunc_52(int);
};

void AITask_IdleChatInitiate::vfunc_44()
{
    vfunc_52(0);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_55 (0x00532F80, 30 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns one of two constant values depending on whether a probe check passes.
// ============================================================================
// bin: pc
// va: 0x00532F80
// what: Returns one of two constant values depending on whether a probe check passes.
// tool: claude-haiku
extern "C" float DAT_00764004;
extern "C" float DAT_0074660c;
extern "C" void* __cdecl sub_0050D6B0(void);

class Obj_00532F80
{
public:
    unsigned char sub_00532F80_check();
};

class Probe_00532F80
{
public:
    unsigned char sub_00573200();
};

extern "C" float __cdecl sub_00532F80(void)
{
    Probe_00532F80* p = (Probe_00532F80*)sub_0050D6B0();
    if (p->sub_00573200()) {
        return DAT_00764004;
    }
    return DAT_0074660c;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_60 (0x00532FA0, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatInitiate::vfunc_57 (Proto 0x0010A6A0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_60 (Proto 0x00532FA0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_IdleChatInitiate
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
    virtual int vfunc_60();
};

int AITask_IdleChatInitiate::vfunc_60()
{
    return 24;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_61 (0x00532FB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_61 (0x00532FB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00743054[];

class AITask_IdleChatInitiate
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
    virtual void* vfunc_61();
};

void* AITask_IdleChatInitiate::vfunc_61()
{
    return DAT_00743054;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_47 (0x00533030, 101 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4 | 9 external relocation(s) unchecked
// What it does: Returns the id 0x4920B0 gives for "gAITW_IdleConvInitiate" (and 0), made on the first call and kept in a static.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00533030.cpp --va 0x00533030 --bin pc --size 101 --match 'vfunc_47@AITask_IdleChatInitiate@@|vfunc_47@AITask_IdleChatInitiate@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00533030
// what: Returns the id 0x4920B0 gives for "gAITW_IdleConvInitiate" (and 0), made on the first call and kept in a static.
// unit: PC build of xb 0x001260F0 (AITask_IdleChatInitiate::vfunc_47): the same function-local static, with the exception frame the PC build adds (portal/scripts/families/pc_static_id.py)
// tool: claude-fable-5-2

// Same machine code as AITask_BasicInVehicle::vfunc_40 (0x0010CDB0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_47 (0x001260F0, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.


class AITask_IdleChatInitiate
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
    virtual int vfunc_47();
};

// C++ linkage: it may throw, so the PC build guards the first call with an exception frame.
int __cdecl sub_004920B0(const char* name, int a2);

int AITask_IdleChatInitiate::vfunc_47()
{
    static int id = sub_004920B0("gAITW_IdleConvInitiate", 0);
    return id;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_59 (0x00533590, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00533590
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00533590.cpp --va 0x00533590 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_59@AITask_IdleChatInitiate@@|vfunc_59@AITask_IdleChatInitiate@' --size 29

// Same machine code as AITask_IdleChatInitiate::vfunc_59 (0x00126650), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_59 (0x00533590, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __stdcall sub_005333D0(int);

class AITask_IdleChatInitiate {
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
    void sub_005334A0(int);
    char m_pad04[0x54];
    int m_Field58; // +0x58
};

void AITask_IdleChatInitiate::vfunc_59() {
    int value;

    value = m_Field58;
    value = sub_005333D0(value);
    if (value == 2) {
        value = 0;
    }
    sub_005334A0(value);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_62 (0x005335B0, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as AITask_IdleChatInitiate::vfunc_59 (Proto 0x0010AB00), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_62 (Proto 0x005335B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class AITask_IdleChatInitiate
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
    virtual int vfunc_62();
};

int AITask_IdleChatInitiate::vfunc_62()
{
    return 1500;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_48 (0x00533B50, 328 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns a composite built from a virtual name and parameters, two other action results, the handle's cached position, and value 15000.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00533B50.cpp --va 0x00533B50 --bin pc --match sub_00533B50@Self
// bin: pc
// what: Returns a composite built from a virtual name and parameters, two other action results, the handle's cached position, and value 15000.
// va: 0x00533B50
// tool: floor-recovery
// how: read

struct Class_006EBBD0 {
 char data[12];
 void sub_006EB7A0(const char*,int);void sub_006EBBD0();void sub_006EB9D0(const Class_006EBBD0&);
 Class_006EBBD0(const char* s,int n){sub_006EB7A0(s,n);}~Class_006EBBD0(){sub_006EBBD0();}
};
struct Class_0041A5A0 {
 Class_006EBBD0 a;int count;Class_006EBBD0 b;int f1c,f20,f24,f28;
 Class_0041A5A0();
};
struct Vec{float x,y,z;};
struct Manager;
struct Pos{int handle;Vec pos;int callback;void sub_004015D0();Pos(int h){handle=h;callback=0;sub_004015D0();} int apply(Manager*,int) const;};
struct Manager {
 int sub_0052B120(int,const Class_0041A5A0*,int,int,int);
 int sub_00529BE0(int);int sub_005296A0(int,int,int);int sub_00529590(int,int);
 int sub_00529F10(const Vec*,float);int sub_00529FB0(int,int);
};
extern "C" float __stdcall sub_005709E0(int);
inline int Pos::apply(Manager* m,int r)const { int p=m->sub_00529F10(&pos,sub_005709E0(r));return m->sub_00529FB0(15000,p);}
struct Self {
virtual void f0();
virtual void f1();
virtual void f2();
virtual void f3();
virtual void f4();
virtual void f5();
virtual void f6();
virtual void f7();
virtual void f8();
virtual void f9();
virtual void f10();
virtual void f11();
virtual void f12();
virtual void f13();
virtual void f14();
virtual void f15();
virtual void f16();
virtual void f17();
virtual void f18();
virtual void f19();
virtual void f20();
virtual void f21();
virtual void f22();
virtual void f23();
virtual void f24();
virtual void f25();
virtual void f26();
virtual void f27();
virtual void f28();
virtual void f29();
virtual void f30();
virtual void f31();
virtual void f32();
virtual void f33();
virtual void f34();
virtual void f35();
virtual void f36();
virtual void f37();
virtual void f38();
virtual void f39();
virtual void f40();
virtual void f41();
virtual void f42();
virtual void f43();
virtual void f44();
virtual void f45();
virtual void f46();
virtual void f47();
virtual void f48();
virtual void f49();
virtual void f50();
virtual void f51();
virtual void f52();
virtual void f53();
virtual void f54();
virtual void f55();
virtual void f56();
virtual void f57();
virtual void f58();
virtual const char* name();
virtual int a();
virtual int b();
virtual int c();
 char pad4[84];int handle;
 int sub_00533730(Manager*,int);int sub_00533B50(Manager*);
};
int Self::sub_00533B50(Manager* m){
 int h=handle;
 Class_0041A5A0 info;
 info.a.sub_006EB9D0(Class_006EBBD0(name(),1));
 info.count=0;info.f28=1;
 int x=m->sub_0052B120(h,&info,a(),b(),0);
 int y=m->sub_00529BE0(c());
 int r=m->sub_00529590(x,m->sub_005296A0(y,sub_00533730(m,h),2));
 return Pos(h).apply(m,r);
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_45 (0x00533E10, 104 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears +0x58; unless the global at 0x00824A48 is set or the setting at +0xAC is over 2, compares a global limit with a number read as text and, when it is high
// ============================================================================
// bin: pc
// va: 0x00533E10
// what: Clears +0x58; unless the global at 0x00824A48 is set or the setting at +0xAC is over 2, compares a global limit with a number read as text and, when it is high enough, stores what 0x00533960 finds at +0x58 and says whether it found something.
// tool: Claude Opus 5.5 (compiler study: the zero register)

extern "C" __declspec(dllimport) int __cdecl atoi(const char*);

struct ObjAC
{
    char m_pad00[0xAC];
    int m_FieldAC;   // +0xAC
};

struct Object
{
    const char* sub_00444310(const char* key, int a2);
};

struct Global_0080AC04
{
    char m_pad00[0x2C];
    int m_Field2C;   // +0x2C
};

extern "C" int DAT_00824A48;
extern "C" Global_0080AC04* DAT_0080AC04;

class Class_00533E10
{
public:
    virtual void vfunc_00();  virtual void vfunc_01();  virtual void vfunc_02();  virtual void vfunc_03();
    virtual void vfunc_04();  virtual void vfunc_05();  virtual void vfunc_06();  virtual void vfunc_07();
    virtual void vfunc_08();  virtual void vfunc_09();  virtual void vfunc_10();  virtual void vfunc_11();
    virtual void vfunc_12();  virtual void vfunc_13();  virtual void vfunc_14();  virtual void vfunc_15();
    virtual void vfunc_16();  virtual void vfunc_17();  virtual void vfunc_18();  virtual void vfunc_19();
    virtual void vfunc_20();  virtual void vfunc_21();  virtual void vfunc_22();  virtual void vfunc_23();
    virtual void vfunc_24();  virtual void vfunc_25();  virtual void vfunc_26();  virtual void vfunc_27();
    virtual void vfunc_28();  virtual void vfunc_29();  virtual void vfunc_30();  virtual void vfunc_31();
    virtual void vfunc_32();  virtual void vfunc_33();  virtual void vfunc_34();  virtual void vfunc_35();
    virtual void vfunc_36();  virtual void vfunc_37();  virtual void vfunc_38();  virtual void vfunc_39();
    virtual void vfunc_40();  virtual void vfunc_41();  virtual void vfunc_42();  virtual void vfunc_43();
    virtual void vfunc_44();  virtual void vfunc_45();  virtual void vfunc_46();  virtual void vfunc_47();
    virtual void vfunc_48();  virtual void vfunc_49();  virtual void vfunc_50();  virtual void vfunc_51();
    virtual void vfunc_52();  virtual void vfunc_53();  virtual void vfunc_54();  virtual void vfunc_55();
    virtual void vfunc_56();
    virtual const char* vfunc_57();
    bool sub_00533E10();
    ObjAC* sub_0050D6B0();
    Object* sub_0050D6C0();
    int sub_00533960();
    char m_pad04[0x54];
    int m_Field58;   // +0x58
};

// One result, false until the last step says otherwise: the local is the register that holds 0 (EBX) for the
// global's test, the clear of +0x58, the pushed 0 and the final compare. Both branches clear +0x58 first; the
// compiler hoists the two identical stores above the jump.
bool Class_00533E10::sub_00533E10()
{
    bool result = false;
    if (DAT_00824A48 == 0) {
        m_Field58 = 0;
        if (sub_0050D6B0()->m_FieldAC <= 2) {
            int limit = DAT_0080AC04->m_Field2C;
            if (limit >= atoi(sub_0050D6C0()->sub_00444310(vfunc_57(), 0))) {
                m_Field58 = sub_00533960();
                result = m_Field58 != 0;
            }
        }
    } else {
        m_Field58 = 0;
    }
    return result;
}

// ============================================================================
// [VERIFIED] AITask_IdleChatInitiate::vfunc_56 (0x00533E80, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// AITask_IdleChatInitiate::vfunc_56 (0x00533E80, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00533CA0(void);

class AITask_IdleChatInitiate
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
};

void AITask_IdleChatInitiate::vfunc_56()
{
    sub_00533CA0();
}

