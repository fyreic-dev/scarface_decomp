// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Display_List.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 3 of 4 functions matched (75.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] renderer::Display_List::vfunc_07 (0x0045D360, 65 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0045D360
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0045D360.cpp --va 0x0045D360 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@Display_List@renderer@@|vfunc_07@Display_List@renderer@' --size 65

// unit: byte twin of xb 0x00042940 (sub_00042940): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_0045D360 (0x00042940, 65 bytes)

struct Unk_0045D360 {
    char pad_00[0x44]; /* off 0x0 */
    int field_44;      /* off 0x44 */
    int field_48;      /* off 0x48 */
};

class Class_0045D360 {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int, int, int);

    void sub_0045D360(int arg0, int arg1, int arg2);
};

void Class_0045D360::sub_0045D360(int arg0, int arg1, int arg2) {
    Unk_0045D360 *ptr = (Unk_0045D360 *)arg0;
    int count = (ptr->field_48 - ptr->field_44) >> 4;
    for (unsigned int i = 0; i < (unsigned int)count; i++) {
        vfunc_08(arg0, i, arg1, arg2);
    }
}

// ============================================================================
// [VERIFIED] renderer::Display_List::vfunc_09 (0x0045E680, 2697 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs one frame of the display list renderer: sets render states, submits the scene passes, and updates the smoothed frame time.
// ============================================================================
// bin: pc
// va: 0x0045E680
// what: Runs one frame of the display list renderer: sets render states, submits the scene passes, and updates the smoothed frame time.
// tool: GPT-6.3 Astra

// renderer::Display_List::vfunc_09 (PC 0x0045E680, 2697 bytes)

struct Tag { int m_Value; };

struct Object;
struct Context { bool m_Flag; char m_Pad[3]; float m_Matrix[16]; };

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(Tag a1);
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09(int a1, int a2, int a3);
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12(int a1);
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
    virtual void vfunc_62(int a1);
    virtual void vfunc_63();
    virtual void vfunc_64(int a1, int a2, int a3, int a4);
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual void vfunc_69();
    virtual void vfunc_70(int a1);
    virtual void vfunc_71();
    virtual void vfunc_72(int a1);
    virtual void vfunc_73();
    virtual void vfunc_74(int a1);
    virtual void vfunc_75();
    virtual void vfunc_76(int a1);
    virtual void vfunc_77();
    virtual void vfunc_78();
    virtual void vfunc_79();
    virtual void vfunc_80();
    virtual void vfunc_81();
    virtual void vfunc_82(int a1, int a2, int a3);
    virtual void vfunc_83();
    virtual void vfunc_84();
    virtual void vfunc_85();
    virtual void vfunc_86(bool a1);
    virtual bool vfunc_87();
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
    virtual Object* vfunc_100(int a1);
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
    virtual void vfunc_111(int a1);
};

struct State
{
    char m_Pad00[0x42];
    bool m_Field42;
    bool sub_0046A520();
    void sub_0046B930(int a1);
};

struct Global
{
    char m_Pad00[0x1c];
    State* m_State;
    char m_Pad20[4];
    Object* m_Object24;
    char m_Pad28[8];
    Object* m_Object30;
    Object* m_Object34;
    Object* m_Object38;
};

struct Gate
{
    bool sub_0055F0B0();
};

struct Sys
{
    char m_Pad00[0x3c];
    bool m_Field3C;
};

struct Holder50
{
    void sub_00683340();
};

struct Sub2D0
{
    char m_Pad00[0x50];
    Holder50* m_Field50;
};

struct Scene
{
    char m_Pad00[0x54];
    char* m_Field54;
    char m_Pad58[8];
    char* m_Field60;
    char m_Pad64[0x26c];
    Sub2D0* m_Field2D0;
};

extern "C" Object* DAT_00831684;
extern "C" Global* DAT_008111D0;
extern "C" Gate* DAT_008251A8;
extern "C" Sys* DAT_0083168C;
extern "C" char sub_00460A50[];

bool __cdecl sub_00461D40(void);
bool __cdecl sub_00461D60(void);
int __cdecl sub_004636F0(void);
Object* __cdecl sub_0067BA30(void);
unsigned __int64 __cdecl sub_006DC000(void);
void __cdecl sub_00686630(float a1);

static float DAT_007BF9FC = 33.3f;
static float DAT_007BF9F8 = 30.0f;
static bool DAT_007BFB54 = true;
static bool DAT_007BFB55 = true;
static float DAT_0081088C;

#define RENDER_SKIP_COND (DAT_008111D0->m_State->sub_0046A520() && (sub_00461D40() || (sub_00461D60() && DAT_008251A8->sub_0055F0B0())))

namespace renderer {

class Display_List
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

    char m_Pad04[0x2c];
    Scene* m_Field30;
    char m_Pad34[0x75];
    bool m_FieldA9;

    void sub_00459810(Context* a1);
    void sub_00459910(int a1, int a2);
    void sub_00459A00(Context* a1);
    void sub_00459BE0(Context* a1);
    void sub_00459C80();
    void sub_00459F70();
    void sub_0045A010(Context* a1);
    void sub_0045A4C0(Context* a1);
    void sub_0045A620();
    void sub_0045A680(Context* a1);
    void sub_0045A770(Context* a1);
    void sub_0045A7F0(Context* a1);
    void sub_0045A890(Context* a1);
    void sub_0045A910(Context* a1);
    void sub_0045A9B0(Context* a1);
    void sub_0045AA50(Context* a1);
    void sub_0045AB20(Context* a1);
    void sub_0045AC10();
    void sub_0045AC90();
    void sub_0045B0C0();
    void sub_0045B240(Context* a1);
    void sub_0045B590();
    void sub_0045B870();
    void sub_0045BCE0(Context* a1);
    void sub_0045BF30(Context* a1);
    void sub_0045C280(Context* a1);
    void sub_0045C3C0();
    void sub_0045C590();
    void sub_0045C800(Context* a1);
    void sub_0045CAF0();
    void sub_0045CCD0();
    void sub_0045CE00();
    void sub_0045CFB0();
    void sub_0045D140(Context* a1);
    void sub_0045D1F0();
    void sub_0045DA30();
    void sub_0045DB80(Context* a1);
    void sub_0045DCF0(Context* a1);
    void sub_0045DEB0(Context* a1);
    void sub_0045E030(Context* a1);
    void sub_0045E240(Context* a1);
};

void Display_List::vfunc_09()
{
    if (Object* p = DAT_00831684->vfunc_100(0x400002))
        p->vfunc_03();

    bool b = DAT_00831684->vfunc_87();
    DAT_00831684->vfunc_100(0x10b);
    DAT_00831684->vfunc_62(1);
    Context local;
    local.m_Flag = false;
    DAT_00831684->vfunc_64(1, 1, 1, 0);
    DAT_00831684->vfunc_86(0);
    sub_00459A00(&local);
    DAT_00831684->vfunc_86(b);
    sub_0045D140(&local);
    DAT_00831684->vfunc_64(1, 1, 1, 1);

    if (!RENDER_SKIP_COND) {
        DAT_00831684->vfunc_64(1, 1, 1, 0);
        sub_0045CCD0();
        sub_0045A680(&local);
        sub_00459910(0x34, 0);
        DAT_00831684->vfunc_64(0, 0, 0, 1);
        DAT_00831684->vfunc_111(1);
        Tag mode = { 0x1000000 };
        DAT_00831684->vfunc_06(mode);
        DAT_00831684->vfunc_12(1);
        DAT_00831684->vfunc_111(0);
        DAT_00831684->vfunc_64(1, 1, 1, 0);
        DAT_00831684->vfunc_64(1, 1, 1, 1);
        sub_00459910(0x35, 0);
    }

    sub_0045C800(&local);
    sub_0045A620();
    DAT_00831684->vfunc_100(0x103)->vfunc_18();
    DAT_00831684->vfunc_72(1);
    DAT_00831684->vfunc_82(0, 0, 0);
    DAT_00831684->vfunc_74(6);
    DAT_00831684->vfunc_64(1, 1, 1, 0);
    DAT_00831684->vfunc_76(1);
    DAT_00831684->vfunc_86(0);
    sub_0045DCF0(&local);
    DAT_00831684->vfunc_86(1);
    DAT_00831684->vfunc_72(0);
    DAT_00831684->vfunc_64(1, 1, 1, 1);
    sub_0045DEB0(&local);
    sub_0045AC10();

    if (!RENDER_SKIP_COND) {
        DAT_00831684->vfunc_64(1, 1, 1, 0);
        DAT_00831684->vfunc_70(0);
        sub_0045B590();
        DAT_00831684->vfunc_70(1);
        sub_0045CFB0();
        DAT_00831684->vfunc_64(1, 1, 1, 1);
        sub_0045BCE0(&local);
    }

    if (DAT_007BFB55) {
        struct ListPair { char* m_First; char* m_Second; };
        ListPair lists;
        lists.m_First = m_Field30->m_Field54;
        lists.m_Second = m_Field30->m_Field60;
        if (lists.m_First || lists.m_Second) {
            Object* p = DAT_00831684->vfunc_100(0x108);
            p->vfunc_07();
            sub_0045CAF0();
            p->vfunc_08();
        }
    }

    if (!RENDER_SKIP_COND) {
        DAT_008111D0->m_State->sub_0046B930(1);
        sub_00459910(0x31, 0);
        sub_0045AA50(&local);
        sub_0045A890(&local);
        sub_0045A770(&local);
    }

    if (sub_004636F0() >= 0) {
        sub_00459BE0(&local);
        DAT_008111D0->m_State->sub_0046B930(1);
        if (m_Field30->m_Field2D0)
            m_Field30->m_Field2D0->m_Field50->sub_00683340();
    }

    DAT_00831684->vfunc_64(1, 1, 1, 0);
    sub_0045D1F0();
    sub_0045E030(&local);
    DAT_00831684->vfunc_70(0);
    sub_0045B870();
    DAT_00831684->vfunc_70(1);
    DAT_00831684->vfunc_64(1, 1, 1, 1);
    {
        State* state = DAT_008111D0->m_State;
        if (state->m_Field42) {
            DAT_00831684->vfunc_64(1, 1, 1, 0);
            DAT_00831684->vfunc_70(0);
            sub_0045DB80(&local);
            DAT_00831684->vfunc_70(1);
            DAT_00831684->vfunc_64(1, 1, 1, 1);
        }
    }
    sub_0045A4C0(&local);
    DAT_00831684->vfunc_64(1, 1, 1, 0);
    sub_0045E240(&local);
    sub_0045AC90();
    DAT_00831684->vfunc_64(1, 1, 1, 1);
    sub_0045C280(&local);
    sub_0045BF30(&local);
    {
        State* state = DAT_008111D0->m_State;
        if (state->m_Field42) {
            DAT_00831684->vfunc_64(1, 1, 1, 0);
            DAT_00831684->vfunc_70(0);
            sub_0045DA30();
            DAT_00831684->vfunc_70(1);
            DAT_00831684->vfunc_64(1, 1, 1, 1);
        }
    }

    if (!RENDER_SKIP_COND) {
        sub_00459910(0x36, 1);
    }

    DAT_008111D0->m_State->sub_0046B930(1);
    sub_00459910(0x33, 1);
    DAT_00831684->vfunc_64(1, 1, 1, 0);
    DAT_008111D0->m_Object34->vfunc_11();
    sub_0067BA30()->vfunc_09((int)this, 0, (int)sub_00460A50);
    DAT_00831684->vfunc_64(1, 1, 1, 1);

    if (!RENDER_SKIP_COND) {
        sub_0045AB20(&local);
        sub_0045A7F0(&local);
    }

    sub_0045A910(&local);
    sub_0045A010(&local);
    sub_0045B240(&local);

    if (DAT_008111D0->m_Object24 && DAT_008111D0->m_State->sub_0046A520())
        DAT_008111D0->m_Object24->vfunc_11();

    if (RENDER_SKIP_COND) {
        sub_0045CCD0();
        sub_0045A680(&local);
        DAT_00831684->vfunc_64(1, 1, 1, 0);
        DAT_00831684->vfunc_70(0);
        sub_0045B590();
        DAT_00831684->vfunc_64(1, 1, 1, 1);
        DAT_00831684->vfunc_70(1);
        sub_00459910(0x34, 0);
        sub_00459910(0x35, 0);
        sub_0045BCE0(&local);
        sub_0045AA50(&local);
        sub_0045A890(&local);
        sub_0045A770(&local);
        sub_0045CFB0();
        DAT_008111D0->m_State->sub_0046B930(1);
        sub_00459910(0x31, 0);
        sub_00459910(0x36, 1);
        sub_0045AB20(&local);
        sub_0045A7F0(&local);
    }

    sub_0045CE00();
    m_FieldA9 = true;
    sub_0045C3C0();
    DAT_00831684->vfunc_70(0);
    sub_0045C590();
    DAT_00831684->vfunc_70(1);
    DAT_008111D0->m_Object30->vfunc_11();
    sub_00459C80();
    sub_0045A9B0(&local);
    sub_00459F70();
    DAT_00831684->vfunc_70(0);
    DAT_008111D0->m_Object38->vfunc_11();
    DAT_00831684->vfunc_70(1);
    sub_00459910(0x37, 1);
    sub_00459910(0x38, 1);
    DAT_00831684->vfunc_86(0);
    if (DAT_0083168C->m_Field3C)
        sub_00459810(&local);
    DAT_00831684->vfunc_86(b);
    if (m_FieldA9) {
        Object* p = DAT_00831684->vfunc_100(0x103);
        p->vfunc_14();
        p->vfunc_17();
        p->vfunc_04();
    }
    sub_0045B0C0();

    static unsigned __int64 s_LastTime = sub_006DC000() - 33333;
    unsigned __int64 now = sub_006DC000();
    float elapsed = (float)(now - s_LastTime) * 0.001f;
    s_LastTime = now;
    DAT_007BF9FC = DAT_007BF9FC * 0.9f + elapsed * 0.1f;
    DAT_0081088C = 1.0f - 33.3f / (DAT_007BF9FC < 33.3f ? 33.3f : DAT_007BF9FC);
    DAT_007BF9F8 = (1.0f - DAT_0081088C) * 30.0f;
    if (!DAT_007BFB54)
        DAT_0081088C = 0.0f;
    sub_00686630(1.0f - DAT_0081088C * 0.5f);
}

}

// ============================================================================
// [VERIFIED] renderer::Display_List::vfunc_03 (0x0045F370, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// renderer::Display_List::vfunc_03 (0x0045F370, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0045D9A0(void);
extern "C" void __cdecl sub_006E9810(int);

namespace renderer {

class Display_List
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Display_List* vfunc_03(int a1);
};

Display_List* Display_List::vfunc_03(int a1)
{
    sub_0045D9A0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

