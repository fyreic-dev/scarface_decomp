// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtStaticShadowGen.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::d3dExtStaticShadowGen::vfunc_11 (0x0065CA00, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the 4-byte member at +0xC4.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065CA00.cpp --va 0x0065CA00 --bin pc --match sub_0065CA00
// bin: pc
// va: 0x0065CA00
// what: Returns the 4-byte member at +0xC4.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0065CA00
{
public:
    char m_Pad00[0xC4];
    int m_FieldC4;
    int sub_0065CA00();
};

int Class_0065CA00::sub_0065CA00()
{
    return m_FieldC4;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtStaticShadowGen::vfunc_12 (0x0065CA10, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument in the 4-byte member at +0xC8.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065CA10.cpp --va 0x0065CA10 --bin pc --match sub_0065CA10
// bin: pc
// va: 0x0065CA10
// what: Stores its argument in the 4-byte member at +0xC8.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0065CA10
{
public:
    char m_Pad00[0xC8];
    int m_FieldC8;
    void sub_0065CA10(int value);
};

void Class_0065CA10::sub_0065CA10(int value)
{
    m_FieldC8 = value;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtStaticShadowGen::vfunc_07 (0x0065CF60, 111 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably configures a graphics device through several calls using stored values.
// ============================================================================
// bin: pc
// va: 0x0065CF60
// what: Probably configures a graphics device through several calls using stored values.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065CF60.cpp --va 0x0065CF60 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@d3dExtStaticShadowGen@pure3d@@|vfunc_07@d3dExtStaticShadowGen@pure3d@' --size 111

class Class_0065CF60_Vt2 {
  public:
    virtual void __stdcall vfunc_00();
    virtual void __stdcall vfunc_01();
    virtual void __stdcall vfunc_02();
    virtual void __stdcall vfunc_03();
    virtual void __stdcall vfunc_04();
    virtual void __stdcall vfunc_05();
    virtual void __stdcall vfunc_06();
    virtual void __stdcall vfunc_07();
    virtual void __stdcall vfunc_08();
    virtual void __stdcall vfunc_09();
    virtual void __stdcall vfunc_10();
    virtual void __stdcall vfunc_11();
    virtual void __stdcall vfunc_12();
    virtual void __stdcall vfunc_13();
    virtual void __stdcall vfunc_14();
    virtual void __stdcall vfunc_15();
    virtual void __stdcall vfunc_16();
    virtual void __stdcall vfunc_17();
    virtual void __stdcall vfunc_18();
    virtual void __stdcall vfunc_19();
    virtual void __stdcall vfunc_20();
    virtual void __stdcall vfunc_21();
    virtual void __stdcall vfunc_22();
    virtual void __stdcall vfunc_23();
    virtual void __stdcall vfunc_24();
    virtual void __stdcall vfunc_25();
    virtual void __stdcall vfunc_26();
    virtual void __stdcall vfunc_27();
    virtual void __stdcall vfunc_28();
    virtual void __stdcall vfunc_29();
    virtual void __stdcall vfunc_30();
    virtual void __stdcall vfunc_31();
    virtual void __stdcall vfunc_32();
    virtual void __stdcall vfunc_33();
    virtual void __stdcall vfunc_34();
    virtual void __stdcall vfunc_35();
    virtual void __stdcall vfunc_36();
    virtual void __stdcall vfunc_37(int arg0, int arg1);
    virtual void __stdcall vfunc_38(int arg0, void *arg1);
    virtual void __stdcall vfunc_39();
    virtual void __stdcall vfunc_40();
    virtual void __stdcall vfunc_41();
    virtual void __stdcall vfunc_42();
    virtual void __stdcall vfunc_43(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5);
};

struct Unk_0065CF60_2 {
    char pad_00[0x10];         /* off 0x0 */
    Class_0065CF60_Vt2 *unk10; /* off 0x10 */
};

class Class_0065CF60_Vt {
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
    virtual void vfunc_64(int arg0, int arg1, int arg2, int arg3);
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70(int arg0);

    char pad_04[0x218];     /* off 0x4 */
    Unk_0065CF60_2 *unk21C; /* off 0x21c */
};

class Unk_0065CF60 {
  public:
    char pad_00[0x28];         /* off 0x0 */
    int unk28;                 /* off 0x28 */
    int unk2C;                 /* off 0x2c */
    char pad_30[0x128];        /* off 0x30 */
    Class_0065CF60_Vt *unk158; /* off 0x158 */

    void sub_0065CF60();
};

void Unk_0065CF60::sub_0065CF60() {
    Class_0065CF60_Vt2 *ptr = unk158->unk21C->unk10;
    ptr->vfunc_38(0, &unk2C);
    ptr->vfunc_37(0, unk28);
    unk158->vfunc_70(0);
    unk158->vfunc_64(0, 0, 0, 1);
    ptr->vfunc_43(0, 0, 1, 0, 0, 0);
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtStaticShadowGen::vfunc_09 (0x0065CFD0, 223 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065CFD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065CFD0.cpp --va 0x0065CFD0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@d3dExtStaticShadowGen@pure3d@@|vfunc_09@d3dExtStaticShadowGen@pure3d@' --size 223

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0065CFD0 (PC 0x0065CFD0, 223 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0065CFD0_21C {
    char pad_00[0x10]; /* off 0x0 */
    void *field_10;    /* off 0x10 */
};

struct Unk_0065CFD0_158 {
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
    virtual void vfunc_64(int, int, int, int);
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70(int);
    virtual void vfunc_71();
    virtual void vfunc_72(int);
    virtual void vfunc_73();
    virtual void vfunc_74(int);
    virtual void vfunc_75();
    virtual void vfunc_76();
    virtual void vfunc_77();
    virtual void vfunc_78(int);
    virtual void vfunc_79();
    virtual void vfunc_80(int);
    char pad_04[0x218]; /* off 0x4 */
    void *field_21C;    /* off 0x21C */
};

struct Object {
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
    virtual void __stdcall vfunc_43(int, int, int, int, int, int);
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
    virtual void vfunc_68(int);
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
    virtual int __stdcall vfunc_106(int, int);
};

extern "C" char DAT_007F09F8[];

class Class_0065CFD0 {
  public:
    int sub_0065CFD0();
    char m_pad00[0xB8];           /* off 0x0 */
    int m_FieldB8;                // +0xB8
    char m_padBC[0x20];           /* off 0xBC */
    int m_FieldDC;                // +0xDC
    char m_padE0[0x78];           /* off 0xE0 */
    Unk_0065CFD0_158 *m_Field158; // +0x158
};

int Class_0065CFD0::sub_0065CFD0() {
    int result;
    Object *ptr;

    ptr = (Object *)((Unk_0065CFD0_21C *)m_Field158->field_21C)->field_10;
    result = m_Field158->vfunc_63();
    m_FieldDC = result;
    ((Object *)m_Field158)->vfunc_68(5);
    m_Field158->vfunc_70(0);
    m_Field158->vfunc_72(1);
    m_Field158->vfunc_74(1);
    m_Field158->vfunc_80(-1);
    m_Field158->vfunc_78(-1);
    m_Field158->vfunc_64(0, 0, 0, 0);
    ptr->vfunc_43(0, 0, 4, -1, 0x3F800000, 0);
    result = (int)(&m_FieldB8);
    if (!m_FieldB8) {
        result = ((Object *)((Unk_0065CFD0_21C *)m_Field158->field_21C)->field_10)
                     ->vfunc_106((int)DAT_007F09F8, (int)(&m_FieldB8));
    }
    return result;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtStaticShadowGen::vfunc_00 (0x0065D0B0, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0065D0B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0065D0B0.cpp --va 0x0065D0B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@d3dExtStaticShadowGen@pure3d@@|vfunc_00@d3dExtStaticShadowGen@pure3d@' --size 57

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0065D0B0 (PC 0x0065D0B0, 57 bytes)

struct Field10
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void __stdcall vfunc_02();
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_007676AC[];
extern "C" char DAT_007687E4[];
extern "C" void __cdecl sub_0043CE70(int);

class Class_0065D0B0
{
public:
    Class_0065D0B0* sub_0065D0B0(int a1);
    int m_Field00; // +0x00
    char m_pad04[0xC];
    Field10* m_Field10; // +0x10
    char m_pad14[0xB0];
    int m_FieldC4; // +0xC4
};

Class_0065D0B0* Class_0065D0B0::sub_0065D0B0(int a1)
{
    int value;

    value = m_FieldC4;
    m_Field00 = (int)DAT_007687E4;
    ((Object*)value)->vfunc_01();
    m_Field10->vfunc_02();
    m_Field00 = (int)DAT_007676AC;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] pure3d::d3dExtStaticShadowGen::vfunc_10 (0x0065DAC0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as renderer::InstanceRenderable::vfunc_10 (0x00054F90), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::d3dExtStaticShadowGen::vfunc_10 (0x0065DAC0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0065D6D0(void);

namespace pure3d {

class d3dExtStaticShadowGen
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
};

void d3dExtStaticShadowGen::vfunc_10()
{
    sub_0065D6D0();
}

}

