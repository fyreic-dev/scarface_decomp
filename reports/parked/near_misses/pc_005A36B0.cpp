// bin: pc
// va: 0x005A36B0
// verify: --match '?vfunc_54@GenericWeaponHUD@@'
// PARKED at 210/210 bytes (/G7; 61 of 61 instructions in place), research swarm study "floats (T7)", 15 December
// 2026, re-checked for this archive the same day. GenericWeaponHUD::vfunc_54 (--match 'vfunc_54@GenericWeaponHUD').
// Left: nothing in the bytes: all 210 are the game's; the check refuses `or ecx,0x640000` (the colour byte 100 << 16)
// as a hard-coded address.
// Exact difference: none in the instructions; see Left.
// Tried, do not repeat: the colour byte set through an inline SetByte2(unsigned char) so the constant appears only
// after inlining (rule R17); a constant in place gives `mov byte ptr [m+2],100`.
// Next: a row in reports/numbers_not_addresses.json (Scarface.exe, va 0x005A36B0, value 0x00640000, the immediate of
// `or ecx`) from whoever reviews that file; then it matches as it is.
// what: The weapon HUD update: hands the frame to the current and the extra display, and once its timer passes 2000 resets it, sets its colour to (0, 0, 100) and tells its display to hide.
// tool: the portal starter code, rewritten by claude-opus-5-5 (swarm2 T7)

// GenericWeaponHUD::vfunc_54 (PC 0x005A36B0, 210 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field74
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
    virtual void vfunc_17(int);
};

struct FieldCC
{
    bool sub_005C4640(int);
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

struct Object2
{
    virtual void vfunc_00();
    virtual void vfunc_01(int, int);
};


class GenericWeaponHUD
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
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    void sub_005A3990(int);
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x13];
    Field74* m_Field74; // +0x74
    char m_pad78[0x54];
    FieldCC* m_FieldCC; // +0xCC
    char m_padD0[0x28];
    int m_FieldF8; // +0xF8
    char m_padFC[0x4];
    float m_Field100; // +0x100
    unsigned char m_Field104; // +0x104
    char m_pad105[0x3];
    struct Colour_005A36B0
    {
        union { unsigned int m_Value; unsigned char m_Bytes[4]; };
        void SetByte2(unsigned char v) { m_Value = (m_Value & 0xFF00FFFF) | ((unsigned int)v << 16); }
        void Reset() { SetByte2(100); m_Bytes[1] = 0; m_Bytes[0] = 0; }
    } m_Field108; // +0x108
};

void GenericWeaponHUD::vfunc_54(int a1)
{
    int r_edi;
    FieldCC* t5;

    if (!(m_Field60 & 1)) goto L_CE;
    r_edi = a1;
    if (*(int*)((int)this + (m_FieldF8 * 4) + 188)) {
        if (!m_FieldCC) goto L_4C;
        if (m_FieldCC->sub_005C4640(4)) goto L_4C;
        ((Object*)*(int*)((int)this + (m_FieldF8 * 4) + 188))->vfunc_01(a1);
    }
L_4C:
    sub_005A3990(r_edi);
    t5 = m_FieldCC;
    if ((int)m_FieldCC != 0) {
        ((Object2*)(int)t5)->vfunc_01(r_edi, 0);
    }
    if (m_Field104 != 0) {
        m_Field100 += *(float*)(r_edi + 8);
        if (m_Field100 >= 2000.0f) {
            m_Field100 = 0.0f;
            m_Field104 = 0;
            m_Field108.Reset();
            vfunc_62();
            m_Field74->vfunc_17(0);
        }
    }
L_CC:
L_CE:
    ;
}
