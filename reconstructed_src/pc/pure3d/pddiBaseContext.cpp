// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/pddiBaseContext.cpp (20 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 20 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_04 (0x00658E10, 79 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances the context's frame counter, stores its float value, then runs the two virtual frame methods.
// ============================================================================
// bin: pc
// va: 0x00658E10
// what: Advances the context's frame counter, stores its float value, then runs the two virtual frame methods.
// tool: GPT-6.3 Astra

namespace pure3d {

class pddiBaseContext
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
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual void vfunc_126();
    virtual void vfunc_127();
    virtual float vfunc_128();
    char m_pad04[0x114];
    unsigned int m_Field118; // +0x118
    int m_Field11C; // +0x11C
    char m_pad120[0x40];
    float m_Field160; // +0x160
    float m_Field164; // +0x164
};

void pddiBaseContext::vfunc_04()
{
    m_Field11C = 1;
    m_Field118 += 1;
    m_Field160 = (float)m_Field118;
    m_Field164 = vfunc_128();
    vfunc_127();
}

}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_05 (0x00658E60, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00658E60
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00658E60.cpp --va 0x00658E60 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@pddiBaseContext@pure3d@@|vfunc_05@pddiBaseContext@pure3d@' --size 42

// unit: same source as xb 0x0029D500 (pure3d::pddiBaseContext::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// pure3d::pddiBaseContext::vfunc_05 (0x0029D500, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class pddiBaseContext {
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
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual void vfunc_101();
    virtual void vfunc_102();
    virtual void vfunc_103();
    virtual void vfunc_104();
    virtual void vfunc_105();
    virtual void vfunc_106();
    virtual void vfunc_107();
    virtual void vfunc_108();
    virtual void vfunc_109();
    virtual void vfunc_110();
    virtual void vfunc_111();
    virtual void vfunc_112();
    virtual void vfunc_113();
    virtual void vfunc_114();
    virtual void vfunc_115();
    virtual void vfunc_116();
    virtual void vfunc_117();
    virtual void vfunc_118();
    virtual void vfunc_119();
    virtual void vfunc_120();
    virtual void vfunc_121();
    virtual void vfunc_122();
    virtual void vfunc_123();
    virtual void vfunc_124();
    virtual void vfunc_125();
    virtual int vfunc_126();
    char m_pad04[0x118];
    int m_Field11C; // +0x11C
    char m_pad120[0xE4];
    bool m_Field204; // +0x204
};

void pddiBaseContext::vfunc_05() {
    if (m_Field204) {
        vfunc_125();
        vfunc_126();
    }
    m_Field11C = 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_43 (0x00659410, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0x3E4 of the object the member at +0x154 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659410.cpp --va 0x00659410 --bin pc --match sub_00659410
// bin: pc
// va: 0x00659410
// what: Stores its argument at +0x3E4 of the object the member at +0x154 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659410_Target
{
public:
    char m_Pad00[0x3E4];
    int m_Field3E4;
};

class Class_00659410
{
public:
    char m_Pad00[0x154];
    Class_00659410_Target* m_Field154;
    void sub_00659410(int value);
};

void Class_00659410::sub_00659410(int value)
{
    m_Field154->m_Field3E4 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_62 (0x00659B00, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0x4 of the object the member at +0x150 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659B00.cpp --va 0x00659B00 --bin pc --match sub_00659B00
// bin: pc
// va: 0x00659B00
// what: Stores its argument at +0x4 of the object the member at +0x150 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659B00_Target
{
public:
    char m_Pad00[0x4];
    int m_Field04;
};

class Class_00659B00
{
public:
    char m_Pad00[0x150];
    Class_00659B00_Target* m_Field150;
    void sub_00659B00(int value);
};

void Class_00659B00::sub_00659B00(int value)
{
    m_Field150->m_Field04 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_64 (0x00659B20, 55 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores four flags into a nested settings block and returns that block's address.
// ============================================================================
// bin: pc
// va: 0x00659B20
// what: Stores four flags into a nested settings block and returns that block's address.
// tool: x86-msvc71-r001 (fine-tuned local model)
struct Unk_00659B20 {
    char pad_00[0x18]; /* off 0x0 */
    bool unk18;        /* off 0x18 */
    bool unk19;        /* off 0x19 */
    bool unk1A;        /* off 0x1A */
    bool unk1B;        /* off 0x1B */
};

class Class_00659B20 {
  public:
    int sub_00659B20(bool arg0, bool arg1, bool arg2, bool arg3);
    char m_pad00[0x150];      /* off 0x0 */
    Unk_00659B20 *m_Field150; /* off 0x150 */
};

int Class_00659B20::sub_00659B20(bool arg0, bool arg1, bool arg2, bool arg3) {
    Unk_00659B20 *ptr;

    m_Field150->unk18 = arg0;
    m_Field150->unk19 = arg1;
    m_Field150->unk1A = arg2;
    ptr = m_Field150;
    m_Field150->unk1B = arg3;
    return (int)ptr;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_66 (0x00659BB0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its one-byte argument at +0x8 of the object the member at +0x150 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659BB0.cpp --va 0x00659BB0 --bin pc --match sub_00659BB0
// bin: pc
// va: 0x00659BB0
// what: Stores its one-byte argument at +0x8 of the object the member at +0x150 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659BB0_Target
{
public:
    char m_Pad00[0x8];
    bool m_Field08;
};

class Class_00659BB0
{
public:
    char m_Pad00[0x150];
    Class_00659BB0_Target* m_Field150;
    void sub_00659BB0(bool value);
};

void Class_00659BB0::sub_00659BB0(bool value)
{
    m_Field150->m_Field08 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_68 (0x00659BD0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0xC of the object the member at +0x150 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659BD0.cpp --va 0x00659BD0 --bin pc --match sub_00659BD0
// bin: pc
// va: 0x00659BD0
// what: Stores its argument at +0xC of the object the member at +0x150 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659BD0_Target
{
public:
    char m_Pad00[0xC];
    int m_Field0C;
};

class Class_00659BD0
{
public:
    char m_Pad00[0x150];
    Class_00659BD0_Target* m_Field150;
    void sub_00659BD0(int value);
};

void Class_00659BD0::sub_00659BD0(int value)
{
    m_Field150->m_Field0C = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_70 (0x00659BF0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its one-byte argument at +0x10 of the object the member at +0x150 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659BF0.cpp --va 0x00659BF0 --bin pc --match sub_00659BF0
// bin: pc
// va: 0x00659BF0
// what: Stores its one-byte argument at +0x10 of the object the member at +0x150 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659BF0_Target
{
public:
    char m_Pad00[0x10];
    bool m_Field10;
};

class Class_00659BF0
{
public:
    char m_Pad00[0x150];
    Class_00659BF0_Target* m_Field150;
    void sub_00659BF0(bool value);
};

void Class_00659BF0::sub_00659BF0(bool value)
{
    m_Field150->m_Field10 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_72 (0x00659C10, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its one-byte argument at +0x4 of the object the member at +0x15C points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659C10.cpp --va 0x00659C10 --bin pc --match sub_00659C10
// bin: pc
// va: 0x00659C10
// what: Stores its one-byte argument at +0x4 of the object the member at +0x15C points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659C10_Target
{
public:
    char m_Pad00[0x4];
    bool m_Field04;
};

class Class_00659C10
{
public:
    char m_Pad00[0x15C];
    Class_00659C10_Target* m_Field15C;
    void sub_00659C10(bool value);
};

void Class_00659C10::sub_00659C10(bool value)
{
    m_Field15C->m_Field04 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_74 (0x00659C30, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0x8 of the object the member at +0x15C points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659C30.cpp --va 0x00659C30 --bin pc --match sub_00659C30
// bin: pc
// va: 0x00659C30
// what: Stores its argument at +0x8 of the object the member at +0x15C points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659C30_Target
{
public:
    char m_Pad00[0x8];
    int m_Field08;
};

class Class_00659C30
{
public:
    char m_Pad00[0x15C];
    Class_00659C30_Target* m_Field15C;
    void sub_00659C30(int value);
};

void Class_00659C30::sub_00659C30(int value)
{
    m_Field15C->m_Field08 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_76 (0x00659C50, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0xC of the object the member at +0x15C points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659C50.cpp --va 0x00659C50 --bin pc --match sub_00659C50
// bin: pc
// va: 0x00659C50
// what: Stores its argument at +0xC of the object the member at +0x15C points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659C50_Target
{
public:
    char m_Pad00[0xC];
    int m_Field0C;
};

class Class_00659C50
{
public:
    char m_Pad00[0x15C];
    Class_00659C50_Target* m_Field15C;
    void sub_00659C50(int value);
};

void Class_00659C50::sub_00659C50(int value)
{
    m_Field15C->m_Field0C = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_78 (0x00659C70, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0x10 of the object the member at +0x15C points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659C70.cpp --va 0x00659C70 --bin pc --match sub_00659C70
// bin: pc
// va: 0x00659C70
// what: Stores its argument at +0x10 of the object the member at +0x15C points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659C70_Target
{
public:
    char m_Pad00[0x10];
    int m_Field10;
};

class Class_00659C70
{
public:
    char m_Pad00[0x15C];
    Class_00659C70_Target* m_Field15C;
    void sub_00659C70(int value);
};

void Class_00659C70::sub_00659C70(int value)
{
    m_Field15C->m_Field10 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_80 (0x00659C90, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0x14 of the object the member at +0x15C points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659C90.cpp --va 0x00659C90 --bin pc --match sub_00659C90
// bin: pc
// va: 0x00659C90
// what: Stores its argument at +0x14 of the object the member at +0x15C points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659C90_Target
{
public:
    char m_Pad00[0x14];
    int m_Field14;
};

class Class_00659C90
{
public:
    char m_Pad00[0x15C];
    Class_00659C90_Target* m_Field15C;
    void sub_00659C90(int value);
};

void Class_00659C90::sub_00659C90(int value)
{
    m_Field15C->m_Field14 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_82 (0x00659CB0, 42 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its three arguments at offsets 24, 28 and 32 from the pointer in its field at +348 and returns that pointer.
// ============================================================================
// bin: pc
// va: 0x00659CB0
// what: Stores its three arguments at offsets 24, 28 and 32 from the pointer in its field at +348 and returns that pointer.
// tool: GPT-6 Astra for fyreic

// pure3d::pddiBaseContext::vfunc_82 (PC 0x00659CB0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class pddiBaseContext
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
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual int vfunc_82(int a1, int a2, int a3);
    char m_pad04[0x158];
    int m_Field15C; // +0x15C
};

int pddiBaseContext::vfunc_82(int a1, int a2, int a3)
{
    int t1;

    *(int*)(m_Field15C + 24) = a1;
    *(int*)(m_Field15C + 28) = a2;
    t1 = m_Field15C;
    *(int*)(m_Field15C + 32) = a3;
    return t1;
}

}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_84 (0x00659D10, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0x14 of the object the member at +0x150 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659D10.cpp --va 0x00659D10 --bin pc --match sub_00659D10
// bin: pc
// va: 0x00659D10
// what: Stores its argument at +0x14 of the object the member at +0x150 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659D10_Target
{
public:
    char m_Pad00[0x14];
    int m_Field14;
};

class Class_00659D10
{
public:
    char m_Pad00[0x150];
    Class_00659D10_Target* m_Field150;
    void sub_00659D10(int value);
};

void Class_00659D10::sub_00659D10(int value)
{
    m_Field150->m_Field14 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_86 (0x00659D30, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its one-byte argument at +0x4 of the object the member at +0x158 points to.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00659D30.cpp --va 0x00659D30 --bin pc --match sub_00659D30
// bin: pc
// va: 0x00659D30
// what: Stores its one-byte argument at +0x4 of the object the member at +0x158 points to.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_00659D30_Target
{
public:
    char m_Pad00[0x4];
    bool m_Field04;
};

class Class_00659D30
{
public:
    char m_Pad00[0x158];
    Class_00659D30_Target* m_Field158;
    void sub_00659D30(bool value);
};

void Class_00659D30::sub_00659D30(bool value)
{
    m_Field158->m_Field04 = value;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_88 (0x00659D50, 42 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Writes three values into a nested block and returns the block's address.
// ============================================================================
// bin: pc
// va: 0x00659D50
// what: Writes three values into a nested block and returns the block's address.
// tool: x86-msvc71-r001 (fine-tuned local model)
// sub_00659D50 (Proto 0x00659D50, 42 bytes)

struct Unk_00659D50 {
    char pad_00[0x8]; /* off 0x0 */
    int unk08;        /* off 0x8 */
    int unk0C;        /* off 0xC */
    int unk10;        /* off 0x10 */
};

class Class_00659D50 {
  public:
    int sub_00659D50(int arg0, int arg1, int arg2);
    char pad_00[0x158]; /* off 0x0 */
    int unk158;         /* off 0x158 */
};

int Class_00659D50::sub_00659D50(int arg0, int arg1, int arg2) {
    int result;

    ((Unk_00659D50 *)unk158)->unk0C = arg1;
    ((Unk_00659D50 *)unk158)->unk10 = arg2;
    result = unk158;
    ((Unk_00659D50 *)unk158)->unk08 = arg0;
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_100 (0x00659EA0, 24 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the value at DAT_007F04FC unless the argument is 256, in which case it returns 0.
// ============================================================================
// bin: pc
// va: 0x00659EA0
// what: Returns the value at DAT_007F04FC unless the argument is 256, in which case it returns 0.
// tool: GPT-6 Astra for fyreic

// pure3d::pddiBaseContext::vfunc_100 (PC 0x00659EA0, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007F04FC[];

namespace pure3d {

class pddiBaseContext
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
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual int vfunc_100(int a1);
};

int pddiBaseContext::vfunc_100(int a1)
{
    return ((a1 != 256) - 1) & (int)DAT_007F04FC;
}

}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_101 (0x00659EC0, 14 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the given value is 256.
// ============================================================================
// bin: pc
// va: 0x00659EC0
// what: Returns true when the given value is 256.
// tool: GPT-6 Astra for fyreic

// pure3d::pddiBaseContext::vfunc_101 (PC 0x00659EC0, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class pddiBaseContext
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
    virtual void vfunc_63();
    virtual void vfunc_64();
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70();
    virtual void vfunc_71();
    virtual void vfunc_72();
    virtual void vfunc_73();
    virtual void vfunc_74();
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82();
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86();
    virtual void vfunc_87();
    virtual void vfunc_88();
    virtual void vfunc_89();
    virtual void vfunc_90();
    virtual void vfunc_91();
    virtual void vfunc_92();
    virtual void vfunc_93();
    virtual void vfunc_94();
    virtual void vfunc_95();
    virtual void vfunc_96();
    virtual void vfunc_97();
    virtual void vfunc_98();
    virtual void vfunc_99();
    virtual void vfunc_100();
    virtual bool vfunc_101(int a1);
};

bool pddiBaseContext::vfunc_101(int a1)
{
    if (a1 == 256) return true;
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::pddiBaseContext::vfunc_03 (0x0065A410, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::pddiBaseContext::vfunc_03 (0x0065A410, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00659F20(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class pddiBaseContext
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual pddiBaseContext* vfunc_03(int a1);
};

pddiBaseContext* pddiBaseContext::vfunc_03(int a1)
{
    sub_00659F20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

