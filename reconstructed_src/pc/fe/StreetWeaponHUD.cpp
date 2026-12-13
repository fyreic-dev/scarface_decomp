// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/StreetWeaponHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StreetWeaponHUD::vfunc_44 (0x005BB630, 145 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates a weapon HUD element, or else refreshes the weapon slots and resets the weapon display state.
// ============================================================================
// bin: pc
// va: 0x005BB630
// what: Activates a weapon HUD element, or else refreshes the weapon slots and resets the weapon display state.
// tool: claude-haiku
extern "C" char DAT_00751EEC[];
extern "C" char DAT_00751ED4[];
extern "C" int (__cdecl* DAT_0072F1F0)(int);
extern "C" int __cdecl sub_00491A70(int a) throw(...);

class Any_5BB630 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(int a) throw(...);
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(int a, int b, int c) throw(...);
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62() throw(...);
    void sub_00438190(int a) throw(...);
};

class GenericWeaponHUD {
public:
    char pad00[0x78];
    Any_5BB630* m_Field78;
    char pad7c[0xac - 0x7c];
    Any_5BB630* m_Fieldac;
    Any_5BB630* m_Fieldb0;
    char padb4[0xd0 - 0xb4];
    Any_5BB630* m_Fieldd0[1];
    bool ActivateElement(int a) throw(...);
    bool sub_005BB630(int a1);
};

bool GenericWeaponHUD::sub_005BB630(int a1) {
    if (this->ActivateElement(a1))
        return true;
    int r = DAT_0072F1F0(sub_00491A70((int)DAT_00751EEC));
    if (r > 0) {
        Any_5BB630** esi = m_Fieldd0;
        int ebx = r;
        do {
            (*esi)->v17(1);
            esi++;
            ebx--;
        } while (ebx != 0);
    }
    m_Field78->v39((int)DAT_00751ED4, 0, 0);
    m_Fieldac->sub_00438190(2);
    m_Fieldb0->sub_00438190(0);
    ((Any_5BB630*)this)->v62();
    return false;
}

// ============================================================================
// [VERIFIED] StreetWeaponHUD::vfunc_62 (0x005BBA50, 218 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes the selected list and adjusts labels and visibility when it has entries.
// ============================================================================
// bin: pc
// va: 0x005BBA50
// what: Refreshes the selected list and adjusts labels and visibility when it has entries.
// how: read
// tool: claude-haiku
extern "C" char DAT_00751F80[];
extern "C" char DAT_00751F70[];

class Obj40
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
    virtual void v17(int a);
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
    virtual void v33(int a, int b);
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39(char* s, int a, int b);
};

class Elem_5BBA50
{
public:
    int sub_005DBF70();
};

class Self_5BBA50
{
public:
    char m_pad00[0x80];
    Obj40* m_80;
    Obj40* m_84;
    Obj40* m_88;
    char m_pad8c[0x30];
    Elem_5BBA50* m_bc[1];
    char m_pad0c0[0xc];
    char* m_cc;
    char m_pad0d0[0x28];
    int m_f8;

    void sub_005BB420();
    void sub_005BBA50();
};

void Self_5BBA50::sub_005BBA50()
{
    this->sub_005BB420();
    Elem_5BBA50* e = m_bc[m_f8];
    if (e->sub_005DBF70() > 0) {
        if (m_f8 == 0) {
            m_80->v39(DAT_00751F80, 0, 0);
            m_80->v33(0x78, 0xe7);
            m_80->v17(1);
            m_84->v17(0);
            m_88->v17(0);
            m_cc[0x3e] = 0;
        } else {
            m_80->v39(DAT_00751F70, 0, 0);
            m_80->v33(0x78, 0x3d);
            m_80->v17(1);
            m_84->v17(1);
            m_88->v17(0);
            m_cc[0x3e] = 1;
        }
    }
}

// ============================================================================
// [VERIFIED] StreetWeaponHUD::vfunc_63 (0x005BD950, 96 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as StreetWeaponHUD::vfunc_63 (0x001BAB30), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005BD950
// what: Runs the street weapon HUD action for the chosen menu option, returning the option itself for options without an action.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual int Unk_3B();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual int Unk_3C();
};

struct C_005b9f00 { int sub_005B9F00(); };
struct C_005b9fb0 { int sub_005B9FB0(); };
struct C_005bb6d0 { int sub_005BB6D0(); };

extern "C" int __fastcall sub_005BD950(char* value, int unused, int value2)
{
    int result = value2;
    switch ((unsigned int)result) {
      case 2:
      case 3:
      case 7:
        return result;
      case 0:
        return ((VObject*)(int)value)->Unk_3B();
      case 1:
        return ((VObject2*)(int)value)->Unk_3C();
      case 4:
        return (int)((C_005bb6d0*)(int)value)->sub_005BB6D0();
      case 5:
        return (int)((C_005b9f00*)(int)value)->sub_005B9F00();
      case 6:
        result = (int)((C_005b9fb0*)(int)value)->sub_005B9FB0();
      default:
        return result;
    }
}

// ============================================================================
// [VERIFIED] StreetWeaponHUD::vfunc_00 (0x005C1AB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// StreetWeaponHUD::vfunc_00 (0x005C1AB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827EA8[];

class StreetWeaponHUD
{
public:
    virtual void* vfunc_00();
};

void* StreetWeaponHUD::vfunc_00()
{
    return DAT_00827EA8;
}

// ============================================================================
// [VERIFIED] StreetWeaponHUD::vfunc_35 (0x005C1AC0, 113 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a fixed-type helper object and starts or stops it depending on the flag.
// ============================================================================
// bin: pc
// va: 0x005C1AC0
// what: Creates a fixed-type helper object and starts or stops it depending on the flag.
// tool: claude-haiku
extern "C" void sub_00430570();

struct P {
    void sub_00430920();
    void sub_004309D0();
};

class Class_005C1AC0
{
public:
    bool sub_005C1AC0(int a1, int a2, int a3);
    bool sub_005A3AF0(int a, int b, int c);
};

bool Class_005C1AC0::sub_005C1AC0(int a1, int a2, int a3)
{
    if (sub_005A3AF0(a1, 0, 0)) return true;
    if ((unsigned char)a1) {
        char* p = this ? (char*)this + 0x110 : 0;
        void* o = ((void* (__stdcall*)(int, int, int))sub_00430570)(0xda, (int)p, 0);
        ((P*)o)->sub_00430920();
        return false;
    }
    char* p = this ? (char*)this + 0x110 : 0;
    void* o = ((void* (__stdcall*)(int, int))sub_00430570)(0xda, (int)p);
    ((P*)o)->sub_004309D0();
    return false;
}

// ============================================================================
// [VERIFIED] StreetWeaponHUD::vfunc_00 (0x005C1B40, 47 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as StreetWeaponHUD::vfunc_00 (0x001C0720), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C1B40
// what: On event 218, tells the street weapon HUD to update.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24(int, int);
};

extern "C" void __fastcall sub_005C1B40(char* value, int unused, int value2, int value3)
{
    if (value2 == 218) {
        value3 = 1;
        value2 = 1;
        ((VObject*)((int)value + -272))->Unk_24(value2, value3);
        return;
    }
    return;
}

// ============================================================================
// [VERIFIED] StreetWeaponHUD::vfunc_01 (0x005C1BC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// StreetWeaponHUD::vfunc_01 (0x005C1BC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C1A90(void);
extern "C" void __cdecl sub_0043CE70(int);

class StreetWeaponHUD
{
public:
    virtual void vfunc_00();
    virtual StreetWeaponHUD* vfunc_01(int a1);
};

StreetWeaponHUD* StreetWeaponHUD::vfunc_01(int a1)
{
    sub_005C1A90();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

