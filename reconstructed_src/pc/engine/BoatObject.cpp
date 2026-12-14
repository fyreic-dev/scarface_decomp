// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatObject.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatObject::vfunc_00 (0x00633CA0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatObject::vfunc_00 (0x00633CA0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082E3D0[];

class BoatObject
{
public:
    virtual void* vfunc_00();
};

void* BoatObject::vfunc_00()
{
    return DAT_0082E3D0;
}

// ============================================================================
// [VERIFIED] BoatObject::vfunc_01 (0x00633E00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// BoatObject::vfunc_01 (0x00633E00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00633CB0(void);
extern "C" void __cdecl sub_0043CE70(int);

class BoatObject
{
public:
    virtual void vfunc_00();
    virtual BoatObject* vfunc_01(int a1);
};

BoatObject* BoatObject::vfunc_01(int a1)
{
    sub_00633CB0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] BoatObject::vfunc_73 (0x00633E20, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BoatObject::vfunc_73 (0x00214E30), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00633E20
// what: Calls a method of the boat's physics object with a temporary 12-byte buffer.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual int Unk_04(int);
};

extern "C" int __cdecl sub_00636650(...);

extern "C" void __cdecl sub_00633E20(void)
{
    int v_l12[3];
    ((VObject*)(int)sub_00636650())->Unk_04((int)&v_l12);
    return;
}

// ============================================================================
// [VERIFIED] BoatObject::vfunc_58 (0x00633E40, 59 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00633E40
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00633E40.cpp --va 0x00633E40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_58@BoatObject@@|vfunc_58@BoatObject@' --size 59

// origin-what:
// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// BoatObject::vfunc_58 (PC 0x00633E40, 59 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    float sub_006365F0();
};

extern "C" float DAT_0072F994;
extern "C" float DAT_00746614;
extern "C" int __cdecl sub_00636650(void);

class BoatObject {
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
    virtual int vfunc_58();
    char m_pad04[0x64];
    float m_Field68; // +0x68
};

int BoatObject::vfunc_58() {
    int value;

    value = sub_00636650();
    if (value) {
        if (((Object *)value)->sub_006365F0() <= DAT_0072F994) {
            if (m_Field68 < DAT_00746614) {
                return 1;
            }
        }
        return 0;
    }
    return 1;
}

// ============================================================================
// [VERIFIED] BoatObject::vfunc_74 (0x00633F60, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00633F60
// tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// sub_00633F60 (PC 0x00633F60, 103 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

class Class_00633CC0
{
public:
    Class_00633CC0(int, int);
    char m_pad00[0x79C];
};

class Class_00633F60
{
public:
    void* sub_00633F60();
    char m_pad00[0xAC];
    int m_FieldAC; // +0xAC
};

void* Class_00633F60::sub_00633F60()
{
    return new Class_00633CC0((int)this, m_FieldAC);
}

