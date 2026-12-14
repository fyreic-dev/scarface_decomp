// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/GenericWeaponHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 14 functions matched (50.00%). NOT COMPLETE YET.
// The 7 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_04 (0x005A34F0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericWeaponHUD::vfunc_04 (0x005A34F0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A38A0(void);

class GenericWeaponHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void GenericWeaponHUD::vfunc_04()
{
    sub_005A38A0();
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_00 (0x005A35E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericWeaponHUD::vfunc_00 (0x005A35E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827E7C[];

class GenericWeaponHUD
{
public:
    virtual void* vfunc_00();
};

void* GenericWeaponHUD::vfunc_00()
{
    return DAT_00827E7C;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_01 (0x005A3790, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GenericWeaponHUD::vfunc_01 (0x005A3790, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A35F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GenericWeaponHUD
{
public:
    virtual void vfunc_00();
    virtual GenericWeaponHUD* vfunc_01(int a1);
};

GenericWeaponHUD* GenericWeaponHUD::vfunc_01(int a1)
{
    sub_005A35F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_35 (0x005A3AF0, 191 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably sets or clears a state bit on the object, running enter or exit virtual hooks and returning a success flag.
// ============================================================================
// bin: pc
// va: 0x005A3AF0
// what: Probably sets or clears a state bit on the object, running enter or exit virtual hooks and returning a success flag.
// how: read
// tool: claude-haiku
class Obj_5A3AF0 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void vf36(int a, int b);
    virtual void d37();
    virtual bool vf38();
    virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42();
    virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46();
    virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50();
    virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54();
    virtual void d55(); virtual void d56();
    virtual void vf57();
    virtual void vf58();

    char pad04[0x1c];
    int m20;
    char pad24[4];
    int m28;
    char pad2c[0x34];
    unsigned char m60;

    bool SetState(bool on, bool arg2, int c);
};

bool Obj_5A3AF0::SetState(bool on, bool arg2, int c)
{
    if ((((m60 >> 2) & 1) != 0) == on) {
        if (on) {
            if (arg2) {
                vf36(1, c);
            }
        } else {
            vf58();
        }
        return true;
    }
    if (on) {
        m60 = m60 | 4;
        m28 = -1;
        m20 = -2;
        if (!vf38()) {
            vf57();
        }
        if (arg2) {
            vf36(1, c);
        }
        return false;
    }
    m28 = 0;
    vf36(0, 1);
    if (m20 == -2 || m20 == -1) {
        m60 = m60 & 0xfb;
        return false;
    }
    return true;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_59 (0x005BB260, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BB260.cpp --va 0x005BB260 --bin pc --match 'vfunc_59@GenericWeaponHUD@@|vfunc_59@GenericWeaponHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005BB260
// unit: same source as xb 0x001B8460 (GenericWeaponHUD::vfunc_59): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GenericWeaponHUD::vfunc_59 (0x001B8460, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074D020[];
extern "C" void __cdecl sub_004A44D0(int);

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
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    void sub_005B96A0();
    char m_pad04[0xF4];
    int m_FieldF8; // +0xF8
};

void GenericWeaponHUD::vfunc_59()
{
    if (m_FieldF8) {
        m_FieldF8 = 0;
        sub_004A44D0((int)DAT_0074D020);
        vfunc_62();
        sub_005B96A0();
        return;
    }
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_60 (0x005BB2A0, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BB2A0.cpp --va 0x005BB2A0 --bin pc --match 'vfunc_60@GenericWeaponHUD@@|vfunc_60@GenericWeaponHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005BB2A0
// unit: same source as xb 0x001B84A0 (GenericWeaponHUD::vfunc_60): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GenericWeaponHUD::vfunc_60 (0x001B84A0, 57 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074D020[];
extern "C" void __cdecl sub_004A44D0(int);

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
    virtual void vfunc_54();
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    void sub_005B96A0();
    char m_pad04[0xF4];
    int m_FieldF8; // +0xF8
};

void GenericWeaponHUD::vfunc_60()
{
    if (m_FieldF8 != 1) {
        m_FieldF8 = 1;
        sub_004A44D0((int)DAT_0074D020);
        vfunc_62();
        sub_005B96A0();
        return;
    }
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_62 (0x005BB420, 199 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates two objects with selected and unselected values and stored component triples, then updates an optional third object.
// ============================================================================
// bin: pc
// va: 0x005BB420
// what: Updates two objects with selected and unselected values and stored component triples, then updates an optional third object.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_0074c928;
extern "C" char DAT_0072fc64;
extern "C" int __cdecl sub_00437A40(int, void*, void*);

struct VO {
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31(char, char, char) = 0;
    virtual void v32(int) = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0;
    virtual void v39(int,int,int) = 0;
};

struct S {
    char p0[0x6c];
    VO* o1;
    VO* o2;
    char p1[0x7c - 0x74];
    VO* o4;
    char p2[0xb4 - 0x80];
    VO* arr[2];
    char p3[0xe4 - 0xbc];
    int e4;
    char p4[0xf8 - 0xe8];
    int f8;
    char p5[0x108 - 0xfc];
    char bb[7];

    void sub_005BB420();
};

void S::sub_005BB420() {
    if (f8 == 0) {
        o1->v32(0xff);
        o2->v32(0xe1);
    } else {
        o1->v32(0xe1);
        o2->v32(0xff);
    }
    arr[f8]->v31(bb[2], bb[1], bb[0]);
    arr[f8 == 0]->v31(bb[6], bb[5], bb[4]);
    if (o4 != 0) {
        o4->v39(sub_00437A40(e4, &DAT_0074c928, &DAT_0072fc64), 0, 1);
    }
}

