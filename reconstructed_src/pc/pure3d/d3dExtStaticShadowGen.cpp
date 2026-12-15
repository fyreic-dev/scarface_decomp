// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/d3dExtStaticShadowGen.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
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
// [VERIFIED] pure3d::d3dExtStaticShadowGen::vfunc_08 (0x0065D0F0, 1499 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Copies render surfaces and composites a screen-sized textured quad through several blend passes, then restores rendering state.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0065D0F0.cpp --va 0x0065D0F0 --bin pc --match sub_0065D0F0@Class_0065D0F0
// bin: pc
// what: Copies render surfaces and composites a screen-sized textured quad through several blend passes, then restores rendering state.
// va: 0x0065D0F0
// tool: gemini-4 (high effort)
// how: read

extern "C" int __cdecl sub_005E1BB0(int hr);
extern "C" float DAT_007F0A6C;
extern "C" int DAT_007F0ADC;
extern "C" int DAT_007F0AE0;

struct ID3DResource {
    virtual int __stdcall v00();
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual int __stdcall v0c();
    virtual int __stdcall v10();
    virtual int __stdcall v14();
    virtual int __stdcall v18();
    virtual int __stdcall v1c();
    virtual int __stdcall v20();
    virtual int __stdcall v24();
    virtual int __stdcall v28();
    virtual int __stdcall v2c();
    virtual int __stdcall v30();
    virtual int __stdcall v34();
    virtual int __stdcall v38();
    virtual int __stdcall v3c();
    virtual int __stdcall v40();
    virtual int __stdcall v44();
    virtual int __stdcall GetSurfaceLevel(int level, void** ppSurface);
};

struct ID3DDevice {
    virtual int __stdcall v00(); virtual int __stdcall v04(); virtual int __stdcall v08(); virtual int __stdcall v0c();
    virtual int __stdcall v10(); virtual int __stdcall v14(); virtual int __stdcall v18(); virtual int __stdcall v1c();
    virtual int __stdcall v20(); virtual int __stdcall v24(); virtual int __stdcall v28(); virtual int __stdcall v2c();
    virtual int __stdcall v30(); virtual int __stdcall v34(); virtual int __stdcall v38(); virtual int __stdcall v3c();
    virtual int __stdcall v40(); virtual int __stdcall v44(); virtual int __stdcall v48(); virtual int __stdcall v4c();
    virtual int __stdcall v50(); virtual int __stdcall v54(); virtual int __stdcall v58(); virtual int __stdcall v5c();
    virtual int __stdcall v60(); virtual int __stdcall v64(); virtual int __stdcall v68(); virtual int __stdcall v6c();
    virtual int __stdcall v70(); virtual int __stdcall v74(); virtual int __stdcall v78(); virtual int __stdcall v7c();
    virtual int __stdcall v80(); virtual int __stdcall v84();
    virtual int __stdcall StretchRect(void*, int, void*, int, int); // 0x88
    virtual int __stdcall v8c(); virtual int __stdcall v90();
    virtual int __stdcall SetRenderTarget(int, void*); // 0x94
    virtual int __stdcall v98(); virtual int __stdcall v9c();
    virtual int __stdcall va0(); virtual int __stdcall va4(); virtual int __stdcall va8(); virtual int __stdcall vac();
    virtual int __stdcall vb0(); virtual int __stdcall vb4(); virtual int __stdcall vb8(); virtual int __stdcall vbc();
    virtual int __stdcall vc0(); virtual int __stdcall vc4(); virtual int __stdcall vc8(); virtual int __stdcall vcc();
    virtual int __stdcall vd0(); virtual int __stdcall vd4(); virtual int __stdcall vd8(); virtual int __stdcall vdc();
    virtual int __stdcall ve0();
    virtual int __stdcall SetRenderState(int, int); // 0xe4
    virtual int __stdcall ve8(); virtual int __stdcall vec();
    virtual int __stdcall vf0(); virtual int __stdcall vf4(); virtual int __stdcall vf8(); virtual int __stdcall vfc();
    virtual int __stdcall v100();
    virtual int __stdcall SetTexture(int, void*); // 0x104
    virtual int __stdcall v108();
    virtual int __stdcall SetTextureStageState(int, int, int); // 0x10c
    virtual int __stdcall v110();
    virtual int __stdcall SetSamplerState(int, int, int); // 0x114
    virtual int __stdcall v118(); virtual int __stdcall v11c();
    virtual int __stdcall v120(); virtual int __stdcall v124(); virtual int __stdcall v128(); virtual int __stdcall v12c();
    virtual int __stdcall v130(); virtual int __stdcall v134(); virtual int __stdcall v138(); virtual int __stdcall v13c();
    virtual int __stdcall v140(); virtual int __stdcall v144(); virtual int __stdcall v148();
    virtual int __stdcall DrawPrimitiveUP(int, int, const void*, int); // 0x14c
    virtual int __stdcall v150(); virtual int __stdcall v154(); virtual int __stdcall v158(); virtual int __stdcall v15c();
    virtual int __stdcall v160();
    virtual int __stdcall SetFVF(int); // 0x164
    virtual int __stdcall v168(); virtual int __stdcall v16c();
    virtual int __stdcall SetVertexShader(int); // 0x170
    virtual int __stdcall v174(); virtual int __stdcall v178(); virtual int __stdcall v17c();
    virtual int __stdcall v180(); virtual int __stdcall v184(); virtual int __stdcall v188(); virtual int __stdcall v18c();
    virtual int __stdcall v190(); virtual int __stdcall v194(); virtual int __stdcall v198(); virtual int __stdcall v19c();
    virtual int __stdcall v1a0(); virtual int __stdcall v1a4(); virtual int __stdcall v1a8();
    virtual int __stdcall SetPixelShader(int); // 0x1ac
};

struct Obj21C {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual int GetHeight();
    virtual int GetWidth();

    ID3DDevice* f04_pad[3];
    ID3DDevice* dev;
};

struct Obj158 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c();
    virtual void v60(); virtual void v64();
    virtual void v68(int);
    virtual void v6c(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7c();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8c();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9c();
    virtual void va0(); virtual void va4(); virtual void va8(); virtual void vac();
    virtual void vb0(); virtual void vb4(); virtual void vb8(); virtual void vbc();
    virtual void vc0(); virtual void vc4(); virtual void vc8(); virtual void vcc();
    virtual void vd0(); virtual void vd4(); virtual void vd8(); virtual void vdc();
    virtual void ve0(); virtual void ve4(); virtual void ve8(); virtual void vec();
    virtual void vf0(); virtual void vf4(); virtual void vf8(); virtual void vfc();
    virtual void v100(int, int, int, int);
    virtual void v104();
    virtual void v108(int);
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual void v118(int);

    char pad04[0x218];
    Obj21C* f21c;
};

struct Vec4 {
    float x, y, z, w;
    Vec4() {}
    Vec4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

struct Vertex {
    Vec4 pos;
    float u, v;
};

struct Class_0065D0F0 {
    void sub_0065CA20();
    void sub_0065CCB0();
    void sub_0065D0F0();

    char pad00[0x20];
    ID3DResource* f20;
    char pad24[4];
    ID3DResource* f28;
    ID3DResource* f2c;
    char pad30[0x128];
    Obj158* f158;
};

void Class_0065D0F0::sub_0065D0F0() {
    ID3DDevice* dev = f158->f21c->dev;
    sub_0065CA20();
    Vertex verts[4];
    void* pSurf = 0;
    if (f20) {
        f20->GetSurfaceLevel(0, &pSurf);
        sub_005E1BB0(dev->StretchRect(f2c, 0, pSurf, 0, 2));
        ((ID3DResource*)pSurf)->Release();

        verts[0].pos = Vec4(-0.5f, -0.5f, 1.0f, 1.0f);
        verts[1].pos = Vec4((float)f158->f21c->GetWidth() - 0.5f, -0.5f, 1.0f, 1.0f);
        verts[2].pos = Vec4(-0.5f, (float)f158->f21c->GetHeight() - 0.5f, 1.0f, 1.0f);
        Obj21C* p21c = f158->f21c;
        verts[3].pos = Vec4((float)p21c->GetWidth() - 0.5f, (float)p21c->GetHeight() - 0.5f, 1.0f, 1.0f);

        verts[0].u = 0.0f; verts[0].v = 0.0f;
        verts[1].u = 1.0f; verts[1].v = 0.0f;
        verts[2].u = 0.0f; verts[2].v = 1.0f;
        verts[3].u = 1.0f; verts[3].v = 1.0f;

        dev->SetRenderState(0x16, 1);
        dev->SetRenderState(7, 0);
        dev->SetRenderState(0xf, 0);
        dev->SetRenderState(0x1b, 1);
        dev->SetRenderState(0xab, 1);
        dev->SetRenderState(0x13, 1);
        dev->SetRenderState(0x14, 5);
        dev->SetTexture(0, f20);
        dev->SetTextureStageState(0, 1, 2);
        dev->SetTextureStageState(0, 2, 2);
        dev->SetTextureStageState(0, 4, 2);
        dev->SetTextureStageState(0, 5, 2);
        dev->SetSamplerState(0, 1, 3);
        dev->SetSamplerState(0, 2, 3);
        dev->SetTextureStageState(0, 0xb, 0);
        dev->SetTextureStageState(1, 1, 1);
        dev->SetTextureStageState(1, 4, 1);
        dev->SetSamplerState(0, 6, DAT_007F0AE0);
        dev->SetSamplerState(0, 5, DAT_007F0ADC);
        dev->SetTexture(1, 0);
        dev->SetTexture(2, 0);
        dev->SetTexture(3, 0);
        dev->SetVertexShader(0);
        dev->SetFVF(0x104);
        dev->SetPixelShader(0);
        f158->v68(2);
        dev->DrawPrimitiveUP(5, 2, verts, 0x18);
        f158->v100(1, 1, 1, 0);
        dev->SetRenderTarget(0, f2c);
        f2c->Release();

        f20->GetSurfaceLevel(0, &pSurf);
        sub_005E1BB0(dev->StretchRect(f28, 0, pSurf, 0, 2));
        ((ID3DResource*)pSurf)->Release();

        unsigned int tfactor = (unsigned int)(int)(DAT_007F0A6C * 255.0f) << 24;
        dev->SetRenderState(0xab, 1);
        dev->SetRenderState(0x13, 1);
        dev->SetRenderState(0x14, 6);
        dev->SetRenderState(0xf, 1);
        dev->SetRenderState(0x19, 5);
        dev->SetRenderState(0x18, 0);
        dev->SetRenderState(0x3c, tfactor);
        dev->SetTextureStageState(0, 4, 4);
        dev->SetTextureStageState(0, 5, 2);
        dev->SetTextureStageState(0, 6, 3);
        dev->SetSamplerState(0, 6, 2);
        dev->SetSamplerState(0, 5, 2);
        dev->SetTexture(0, f20);
        dev->DrawPrimitiveUP(5, 2, verts, 0x18);
        f158->v100(0, 0, 0, 1);
        dev->SetRenderState(0xab, 3);
        dev->SetRenderState(0x13, 2);
        dev->SetRenderState(0x14, 2);
        dev->SetTextureStageState(0, 4, 2);
        dev->SetTextureStageState(0, 5, 2);
        dev->DrawPrimitiveUP(5, 2, verts, 0x18);
        sub_0065CCB0();
        dev->SetTexture(0, 0);
        f158->v100(1, 1, 1, 1);
        f158->v68(0);
        f158->v108(1);
        f158->v118(1);
    }
}

extern "C" void __fastcall sub_0065D0F0(Class_0065D0F0* self) {
    self->sub_0065D0F0();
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

