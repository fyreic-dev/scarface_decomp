// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MeleeWeaponStateProp.cpp (32 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 32 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_00 (0x00606AB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_00 (0x00606AB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082C650[];

class MeleeWeaponStateProp
{
public:
    virtual void* vfunc_00();
};

void* MeleeWeaponStateProp::vfunc_00()
{
    return DAT_0082C650;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_72 (0x00606AE0, 49 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00606AE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00606AE0.cpp --va 0x00606AE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_72@MeleeWeaponStateProp@@|vfunc_72@MeleeWeaponStateProp@' --size 49

// Same machine code as MeleeWeaponStateProp::vfunc_72 (0x001EC640), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_72 (0x00606AE0, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080AC04;

struct Unk_00606AE0 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

class MeleeWeaponStateProp {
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
    virtual bool vfunc_72(int a1);
    virtual void vfunc_73();
    virtual bool vfunc_74(int, int);
    char m_pad04[0x128];
    int m_Field12C; // +0x12C
};

bool MeleeWeaponStateProp::vfunc_72(int a1) {
    if (!vfunc_74(a1, 0)) {
        return false;
    }
    m_Field12C = ((Unk_00606AE0 *)DAT_0080AC04)->unk2C;
    return true;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_04 (0x00606B20, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_04 (0x00606B20, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0060B760(void);

class MeleeWeaponStateProp
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void MeleeWeaponStateProp::vfunc_04()
{
    sub_0060B760();
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_01 (0x00606B30, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_01 (0x00606B30, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00606AC0(void);
extern "C" void __cdecl sub_0043CE70(int);

class MeleeWeaponStateProp
{
public:
    virtual void vfunc_00();
    virtual MeleeWeaponStateProp* vfunc_01(int a1);
};

MeleeWeaponStateProp* MeleeWeaponStateProp::vfunc_01(int a1)
{
    sub_00606AC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_03 (0x006098A0, 34 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards the argument to a handler object when the stored id matches the given one and the handler exists.
// ============================================================================
// bin: pc
// va: 0x006098A0
// what: Forwards the argument to a handler object when the stored id matches the given one and the handler exists.
// tool: x86-msvc71-r001 (fine-tuned local model)
struct Field40 {
    virtual void vfunc_00(int);
};

class Class_006098A0 {
  public:
    void sub_006098A0(int arg0, int arg1);
    char m_pad00[0x20]; /* off 0x0 */
    int m_Field20;      /* off 0x20 */
    char m_pad24[0x1C]; /* off 0x24 */
    Field40 *m_Field40; /* off 0x40 */
};

void Class_006098A0::sub_006098A0(int arg0, int arg1) {
    if (m_Field20 == arg0 && arg0 && m_Field40) {
        m_Field40->vfunc_00(arg1);
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_06 (0x006098D0, 34 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeWeaponStateProp::vfunc_06 (0x001EED60), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x006098D0
// what: When the given value matches its stored one and is non-zero, calls a handler on the owning object.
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
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual int Unk_42();
};

extern "C" int __fastcall sub_006098D0(char* value, int unused, int value2)
{
    int result = value2;
    if (*(int*)((char*)(int)value + 0x20) == result) {
        if (result != 0) {
            result = ((VObject*)((int)value + -168))->Unk_42();
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_05 (0x00609900, 48 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs the base update, then passes one of the object's flag bits to a child object if it exists.
// ============================================================================
// bin: pc
// va: 0x00609900
// what: Runs the base update, then passes one of the object's flag bits to a child object if it exists.
// tool: claude-haiku
class Obj_C8
{
public:
    void sub_004AD5B0(bool a1);
};

class Class_00609900
{
public:
    void sub_00442CA0(int a1);
    void sub_00609900(int a1);
    char m_pad00[0xA5];
    unsigned char m_FieldA5; // +0xA5
    char m_padA6[0x22];
    int m_FieldC8; // +0xC8
};

void Class_00609900::sub_00609900(int a1)
{
    this->sub_00442CA0(a1);
    if (m_FieldC8) {
        ((Obj_C8*)m_FieldC8)->sub_004AD5B0((m_FieldA5 & 2) != 0);
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_17 (0x00609930, 46 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeWeaponStateProp::vfunc_17 (0x001EEDD0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00609930
// what: Runs the base step, then passes the flag (forced off when a certain flag bit is set) to its linked object.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00442d80 { int sub_00442D80(unsigned int); };
struct C_004AD5B0 { void sub_004AD5B0(unsigned int); };

extern "C" void __fastcall sub_00609930(char* value, int unused, int value2)
{
    ((C_00442d80*)(int)value)->sub_00442D80((unsigned int)value2);
    if ((*(unsigned char*)((char*)(int)value + 0x128) & 32) != 0) {
        *(unsigned char*)&value2 = 0;
    }
    int ptr = *(int*)((char*)(int)value + 0xc8);
    if (ptr != 0) {
        ((C_004AD5B0*)ptr)->sub_004AD5B0((unsigned int)value2);
        return;
    }
    return;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_02 (0x00609A30, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeWeaponStateProp::vfunc_02 (0x001EEF60), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_02 (0x00609A30, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class MeleeWeaponStateProp
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual int vfunc_02();
    char m_pad04[0x5C];
    int m_Field60; // +0x60
};

int MeleeWeaponStateProp::vfunc_02()
{
    return m_Field60;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_66 (0x00609A70, 60 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets state flags on the object and, if one was set, notifies a global manager that this object changed.
// ============================================================================
// bin: pc
// va: 0x00609A70
// what: Sets state flags on the object and, if one was set, notifies a global manager that this object changed.
// tool: claude-haiku
// sub_00609A70 (0x00609A70, 60 bytes)

extern "C" void* __cdecl sub_0042A180(void);

struct Obj_00609A70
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
    virtual void vfunc_29(void* arg);
};

class Class_00609A70
{
public:
    void sub_00609A70();
};

void Class_00609A70::sub_00609A70()
{
    unsigned char* self = (unsigned char*)this;
    self[0x128] |= 0x10;
    unsigned char t = self[0x128];
    self[0x129] &= 0xf7;
    if (t & 8)
    {
        char* p = (char*)sub_0042A180();
        Obj_00609A70* o = *(Obj_00609A70**)(p + 0x2d80);
        o->vfunc_29(this);
        self[0x128] &= 0xf7;
    }
    self[0x129] |= 2;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_67 (0x00609B90, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeWeaponStateProp::vfunc_67 (0x001EF0A0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00609B90
// what: Calls sub_004ACD40 on the member pointer at +0xC8 if non-null, otherwise returns false.
// tool: Gemini 4 Neon

struct FieldC8_00609B90
{
    bool sub_004ACD40();
};

class MeleeWeaponStateProp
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
    virtual bool vfunc_67();
    char m_pad04[0xC4];
    FieldC8_00609B90* m_FieldC8; // +0xC8
};

bool MeleeWeaponStateProp::vfunc_67()
{
    bool result = false;
    FieldC8_00609B90* p = m_FieldC8;
    if (p) {
        result = p->sub_004ACD40();
    }
    return result;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_68 (0x00609BB0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeWeaponStateProp::vfunc_67 (0x001EF0A0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x00609BB0
// what: Calls sub_004ACD50 on the member pointer at +0xC8 if non-null, otherwise returns false.
// tool: Gemini 4 Neon

struct FieldC8_00609BB0
{
    bool sub_004ACD50();
};

class MeleeWeaponStateProp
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
    virtual bool vfunc_68();
    char m_pad04[0xC4];
    FieldC8_00609BB0* m_FieldC8; // +0xC8
};

bool MeleeWeaponStateProp::vfunc_68()
{
    bool result = false;
    FieldC8_00609BB0* p = m_FieldC8;
    if (p) {
        result = p->sub_004ACD50();
    }
    return result;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_39 (0x00609BD0, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00609BD0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00609BD0.cpp --va 0x00609BD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_39@MeleeWeaponStateProp@@|vfunc_39@MeleeWeaponStateProp@' --size 20

// Same machine code as MeleeWeaponStateProp::vfunc_39 (0x001EF0E0), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_39 (0x00609BD0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00609BD0 {
    char pad_00[0xC8]; /* off 0x0 */
    int unkC8;         /* off 0xC8 */
};

class MeleeWeaponStateProp {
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
    virtual int vfunc_39();
    char m_pad04[0xC4];
    int m_FieldC8; // +0xC8
};

int MeleeWeaponStateProp::vfunc_39() {
    if (m_FieldC8) {
        return ((Unk_00609BD0 *)m_FieldC8)->unkC8;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_40 (0x00609BF0, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00609BF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00609BF0.cpp --va 0x00609BF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_40@MeleeWeaponStateProp@@|vfunc_40@MeleeWeaponStateProp@' --size 20

// Same machine code as MeleeWeaponStateProp::vfunc_40 (0x001EF100), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_40 (0x00609BF0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_00609BF0 {
    char pad_00[0xD0]; /* off 0x0 */
    int unkD0;         /* off 0xD0 */
};

class MeleeWeaponStateProp {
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
    char m_pad04[0xC4];
    int m_FieldC8; // +0xC8
};

int MeleeWeaponStateProp::vfunc_40() {
    int ptr;

    ptr = m_FieldC8;
    if (ptr) {
        return ((Unk_00609BF0 *)ptr)->unkD0;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_00 (0x0060A120, 92 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060A120.cpp --va 0x0060A120 --bin pc --match 'sub_0060A120'
// bin: pc
// va: 0x0060A120
// what: Whether a state prop has plug-in behaviours: its own dynamic ones, or either of the two behaviour
// what: templates its template names.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

// A script object kept by its handle.
struct Class_0060A120_Handle
{
    void* Get() const { return sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

struct StatePropTemplate
{
    char m_Pad00[0x13C];
    Class_0060A120_Handle m_Behaviours[2];  // +0x13C: behaviour templates
};

// StatePropObject seen from its StatePropEngineListener base (at +0xA8 of the object).
class Class_0060A120
{
public:
    bool sub_0060A120() const;
    StatePropTemplate* GetTemplate() const { return (StatePropTemplate*)sub_00443A00(m_Template); }
    void* m_Vtable;                 // +0x00 (object +0xA8)
    char m_Pad04[0x14];
    unsigned int m_Template;        // +0x18 (object +0xC0)
    char m_Pad1C[0x2C];
    void* m_DynamicBehaviours;      // +0x48 (object +0xF0)
};

bool Class_0060A120::sub_0060A120() const
{
    bool result = m_DynamicBehaviours != 0;
    if (!result && GetTemplate()) {
        for (int i = 0; i < 2; ++i) {
            void* behaviour = GetTemplate()->m_Behaviours[i].Get();
            if (behaviour) {
                result = true;
                break;
            }
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_01 (0x0060A180, 203 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060A180.cpp --va 0x0060A180 --bin pc --match 'sub_0060A180'
// bin: pc
// va: 0x0060A180
// what: Adds a state prop's plug-in behaviours to its engine object's collection: those of the two behaviour
// what: templates its template names, then its own dynamic ones; with the prop allocator's heap in use.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

namespace math { struct Vector { float x; float y; float z; }; }

// A script object kept by its handle.
template <class T> struct Class_StateProp_Handle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

struct StatePropBehaviourTemplate
{
    virtual void vfunc_00();
};

struct StatePropTemplate
{
    char m_Pad00[0x110];
    float m_LifeTime;                                               // +0x110: seconds
    char m_Pad114[0x28];
    Class_StateProp_Handle<StatePropBehaviourTemplate> m_Behaviours[2];   // +0x13C
    unsigned int m_Explosion;                                       // +0x144: script handle
    char m_Pad148[0x20];
    unsigned int m_ScriptContext;                                   // +0x168: script handle
};

// The prop's engine object.
class Class_StateProp_Engine
{
public:
    int sub_004AD0E0();     // current state
    float sub_004ACD80();   // current health
};

// One-call listeners the prop holds.
struct Class_StateProp_Listener0
{
    virtual void Call();
};

// ScopedHeap (makes the heap given the current one for its lifetime), named for its constructor and destructor.
class Class_0043C710_and_0043C730
{
public:
    Class_0043C710_and_0043C730(int heap);
    ~Class_0043C710_and_0043C730();
    int m_Previous;
};

class StatePropObject
{
public:
    static int sub_004ACCA0();      // the prop allocator's heap
};

struct Class_0060A180_Behaviour
{
    virtual void vfunc_00();
    char m_Pad04[0x70];
};

struct Class_0060A180_BehaviourTemplate
{
    virtual void vfunc_00();
};

class Class_0060A180_Provider
{
public:
    virtual ~Class_0060A180_Provider();
    virtual void AddBehaviours(Class_StateProp_Engine* engine, void* collection);
};

class Class_0060A180_Template
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void BuildBehaviours(StatePropObject* prop, void* collection);    // +0x74
};

struct Class_0060A180_PropTemplate
{
    char m_Pad00[0x13C];
    Class_StateProp_Handle<Class_0060A180_Template> m_Behaviours[2];     // +0x13C
};

// StatePropObject seen from its StatePropEngineListener base (at +0xA8 of the object).
class Class_0060A180
{
public:
    void sub_0060A180(Class_StateProp_Engine* engine, void* collection);
    StatePropObject* Whole() { return (StatePropObject*)((char*)this - 0xA8); }
    void* m_Vtable;                                     // +0x00 (object +0xA8)
    char m_Pad04[0x14];
    Class_StateProp_Handle<Class_0060A180_PropTemplate> m_Template;  // +0x18 (object +0xC0)
    char m_Pad1C[4];
    Class_StateProp_Engine* m_Engine;                   // +0x20 (object +0xC8)
    char m_Pad24[0x24];
    Class_0060A180_Provider* m_DynamicBehaviours;       // +0x48 (object +0xF0)
};

void Class_0060A180::sub_0060A180(Class_StateProp_Engine* engine, void* collection)
{
    if (m_Engine != engine || !engine) {
        return;
    }
    Class_0043C710_and_0043C730 heap(StatePropObject::sub_004ACCA0());
    if (m_Template.Get()) {
        for (int i = 0; i < 2; ++i) {
            Class_0060A180_Template* behaviour = m_Template.Get()->m_Behaviours[i].Get();
            if (behaviour) {
                behaviour->BuildBehaviours(Whole(), collection);
            }
        }
    }
    if (m_DynamicBehaviours) {
        m_DynamicBehaviours->AddBehaviours(engine, collection);
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_05 (0x0060A250, 284 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060A250.cpp --va 0x0060A250 --bin pc --match 'sub_0060A250'
// bin: pc
// va: 0x0060A250
// what: A state prop's health reached zero: if it was a mission target it is taken off and the scripts are
// what: told (OnTargetDestroyed), "OnZeroHealth" runs, its spawner hears it was killed, its script context
// what: drops it, and its template's explosion goes off where it stands.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

namespace math { struct Vector { float x; float y; float z; }; }

// A script object kept by its handle.
template <class T> struct Class_StateProp_Handle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

struct StatePropBehaviourTemplate
{
    virtual void vfunc_00();
};

struct StatePropTemplate
{
    char m_Pad00[0x110];
    float m_LifeTime;                                               // +0x110: seconds
    char m_Pad114[0x28];
    Class_StateProp_Handle<StatePropBehaviourTemplate> m_Behaviours[2];   // +0x13C
    unsigned int m_Explosion;                                       // +0x144: script handle
    char m_Pad148[0x20];
    unsigned int m_ScriptContext;                                   // +0x168: script handle
};

// The prop's engine object.
class Class_StateProp_Engine
{
public:
    int sub_004AD0E0();     // current state
    float sub_004ACD80();   // current health
};

// One-call listeners the prop holds.
struct Class_StateProp_Listener0
{
    virtual void Call();
};

extern "C" void __cdecl sub_00491A70(const char* format, ...);     // runs a formatted script line
void __cdecl sub_00492520(void* object, int a2, const char* name);

class Class_0060A250_Manager
{
public:
    void sub_004B2E80(int a1);
    int sub_004AEFB0();
};

Class_0060A250_Manager* __cdecl sub_0042A180();

namespace math { struct Matrix { float m[4][4]; }; }

class ExplosionTemplate
{
public:
    void Explode(const math::Matrix* where, int a2, float scale, unsigned int id, int a5, int a6);
};

class Class_0060A250_ScriptContext
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void RemoveObject(void* object);    // +0x78
};

struct Class_0060A250_Template
{
    char m_Pad00[0x144];
    Class_StateProp_Handle<ExplosionTemplate> m_Explosion;          // +0x144
    char m_Pad148[0x20];
    Class_StateProp_Handle<Class_0060A250_ScriptContext> m_ScriptContext;  // +0x168
};

class Class_0060A250_Spawner
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void Culled(void* object, int reason);  // +0xA0
    virtual void Killed(void* object, int reason);  // +0xA4
};

class Class_0060A250_Engine
{
public:
    char m_Pad00[0xD0];
    int m_FieldD0;      // +0xD0
};

class StatePropObject
{
public:
    void* m_Vtable;
    char m_Pad04[0xC];
    unsigned int m_Id;                  // +0x10
    char m_Pad14[0x20];
    math::Matrix m_Transform;           // +0x34
    char m_Pad74[0x1C];
    Class_0060A250_Spawner* m_Spawner;  // +0x90
};

// StatePropObject seen from its StatePropEngineListener base (at +0xA8 of the object).
class Class_0060A250
{
public:
    void sub_0060A250(Class_0060A250_Engine* engine);
    StatePropObject* Whole() { return (StatePropObject*)((char*)this - 0xA8); }
    void* m_Vtable;                                     // +0x00 (object +0xA8)
    char m_Pad04[0x14];
    Class_StateProp_Handle<Class_0060A250_Template> m_Template;    // +0x18 (object +0xC0)
    char m_Pad1C[4];
    Class_0060A250_Engine* m_Engine;                    // +0x20 (object +0xC8)
    char m_Pad24[0x5E];
    bool m_CarriedColliding : 1;    // +0x82 (object +0x12A)
    bool m_InTargetSet : 1;
    bool m_MarkedAsTarget : 1;
    bool m_NeverCull : 1;
    bool m_IsWeapon : 1;
    bool m_HasDynamicLight : 1;
    bool m_HasScriptContext : 1;
    bool m_RemovedInCutScenes : 1;
};

void Class_0060A250::sub_0060A250(Class_0060A250_Engine* engine)
{
    if (m_Engine != engine || !engine) {
        return;
    }
    if (m_MarkedAsTarget) {
        m_MarkedAsTarget = false;
        if (m_InTargetSet) {
            sub_0042A180()->sub_004B2E80(1);
        }
        sub_00491A70("OnTargetDestroyed( %i );", sub_0042A180()->sub_004AEFB0());
    }
    sub_00492520(Whole(), 1, "OnZeroHealth");
    if (Whole()->m_Spawner) {
        Whole()->m_Spawner->Killed(Whole(), 5);
    }
    Class_0060A250_Template* propTemplate = m_Template.Get();
    if (propTemplate) {
        if (m_HasScriptContext && propTemplate->m_ScriptContext.Get()) {
            propTemplate->m_ScriptContext.Get()->RemoveObject(Whole());
            m_HasScriptContext = false;
        }
        ExplosionTemplate* explosion = m_Template.Get()->m_Explosion.Get();
        if (explosion) {
            explosion->Explode(&Whole()->m_Transform, m_Engine->m_FieldD0, 1.0f, Whole()->m_Id, 0, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_08 (0x0060A5B0, 259 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060A5B0.cpp --va 0x0060A5B0 --bin pc --match 'sub_0060A5B0'
// bin: pc
// va: 0x0060A5B0
// what: A state prop's update before the physics step: updates its engine object, notes whether its rigid
// what: body is at rest and takes its transform; steps its fade (25 a frame, up to 145) and, when
// what: nothing moved, sleeps until needed (0x0060A450).
// tool: Claude Opus 5.5
// Written from SPEC-021 and SPEC-022 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

namespace math { struct Vector { float x; float y; float z; }; }

// A script object kept by its handle.
template <class T> struct Class_StateProp_Handle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

struct StatePropBehaviourTemplate
{
    virtual void vfunc_00();
};

struct StatePropTemplate
{
    char m_Pad00[0x110];
    float m_LifeTime;                                               // +0x110: seconds
    char m_Pad114[0x28];
    Class_StateProp_Handle<StatePropBehaviourTemplate> m_Behaviours[2];   // +0x13C
    unsigned int m_Explosion;                                       // +0x144: script handle
    char m_Pad148[0x20];
    unsigned int m_ScriptContext;                                   // +0x168: script handle
};

// The prop's engine object.
class Class_StateProp_Engine
{
public:
    int sub_004AD0E0();     // current state
    float sub_004ACD80();   // current health
};

// One-call listeners the prop holds.
struct Class_StateProp_Listener0
{
    virtual void Call();
};

namespace math { struct Matrix { float m[4][4]; }; }

static int DAT_007DDA14 = 25;        // fade step
static int DAT_007DDA18 = 145;       // most fade
static float DAT_007DDA1C = 255.0f;  // fade divisor

inline float IntToFloat(int value) { return (float)value; }

struct Class_0060A5B0_RigidBody
{
    bool AtRest() const { return (m_Flags & 1) != 0; }
    unsigned char m_Flags;
};

struct Class_0060A5B0_Collision
{
    char m_Pad00[0x2C];
    Class_0060A5B0_RigidBody* m_RigidBody;  // +0x2C
};

class Class_0060A5B0_Engine
{
public:
    void sub_004ADC40(const void* frameTime);
    Class_0060A5B0_Collision* sub_004ACDD0();
    const math::Matrix& GetTransform() const { return m_Transform; }
    char m_Pad00[0x54];
    math::Matrix m_Transform;   // +0x54
};

class GameObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51();
    virtual void SetFadeLevel(float level);     // +0xD0
    void sub_00442090(const math::Matrix& transform);   // set the transform
};

class StatePropObject : public GameObject
{
public:
    void sub_0060A5B0(const void* frameTime);
    void sub_0060A450();
    char m_Pad04[0xC4];
    Class_0060A5B0_Engine* m_Engine;    // +0xC8
    char m_PadCC[0xA];
    unsigned char m_AtRest : 1;         // +0xD6
    char m_PadD7[0x4D];
    unsigned int m_FadeState : 2;       // +0x124: 0 off, 1 fading in
    unsigned int m_FadeLevel : 8;
    unsigned int m_Tint : 4;
};

void StatePropObject::sub_0060A5B0(const void* frameTime)
{
    bool needsUpdate = false;
    if (m_Engine) {
        m_Engine->sub_004ADC40(frameTime);
        Class_0060A5B0_Collision* collision = m_Engine->sub_004ACDD0();
        if (collision && collision->m_RigidBody && !collision->m_RigidBody->AtRest()) {
            needsUpdate = true;
            m_AtRest = false;
        } else {
            m_AtRest = true;
        }
        GameObject::sub_00442090(m_Engine->GetTransform());
    }
    if (m_FadeState != 0) {
        int level = m_FadeLevel;
        level += m_FadeState == 1 ? -DAT_007DDA14 : DAT_007DDA14;
        level = level > DAT_007DDA18 ? DAT_007DDA18 : (level < 0 ? 0 : level);
        m_FadeLevel = level;
        float fade = IntToFloat(level) / DAT_007DDA1C;
        SetFadeLevel(fade);
        needsUpdate = true;
        if (level == 0) {
            m_FadeState = 0;
        } else {
            m_FadeState = 1;
        }
    }
    if (!needsUpdate) {
        sub_0060A450();
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_36 (0x0060A9B0, 79 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060A9B0.cpp --va 0x0060A9B0 --bin pc --match 'sub_0060A9B0'
// bin: pc
// va: 0x0060A9B0
// what: Whether a state prop still has health: its current health (from its engine object when it has one)
// what: is not within 0.00001 of zero.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

extern "C" const float DAT_0075DF4C;    // 0.00001

inline float Abs(float value)
{
    *(int*)&value &= 0x7FFFFFFF;
    return value;
}

inline bool NearZero(float a, float b) { return Abs(a - b) <= DAT_0075DF4C; }

class Class_0060A9B0_Engine
{
public:
    float sub_004ACD80();   // current health
};

class StatePropObject
{
public:
    bool sub_0060A9B0() const;
    float GetHealth() const { return m_Engine ? m_Engine->sub_004ACD80() : m_Health; }
    char m_Pad00[0xC8];
    Class_0060A9B0_Engine* m_Engine;    // +0xC8
    float m_Health;                     // +0xCC
};

bool StatePropObject::sub_0060A9B0() const
{
    return !NearZero(GetHealth(), 0.0f);
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_65 (0x0060AC80, 320 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060AC80.cpp --va 0x0060AC80 --bin pc --match 'sub_0060AC80'
// bin: pc
// va: 0x0060AC80
// what: A vehicle hit a state prop: hands the hit's velocity and normal to the prop's engine object, starts a
// what: pending destruction countdown (fading out when it is due within 1.5 seconds) and, when asked to use
// what: physics and the engine object is not physical yet, makes it so (0x0060A4F0).
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    void Clear() { x = y = z = 0.0f; }
};
}

class Class_0060AC80_Collision
{
public:
    void* sub_004979A0();               // the object it collided with
    math::Vector sub_00426C40();        // the hit normal
};

class Class_0060AC80_Engine
{
public:
    void sub_004AD280(void* collidable, math::Vector* velocity);
    void sub_004AE130(math::Vector* velocity, const math::Vector* normal, int a3, unsigned int id);
    bool sub_004ACDF0();
};

class Class_0060AC80_Set
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void Add(void* object);     // +0x74
};

class Class_0060AC80_Manager
{
public:
    Class_0060AC80_Set* GetPostSet() const { return m_PostSet; }
    char m_Pad00[0x2D80];
    Class_0060AC80_Set* m_PostSet;      // +0x2D80
};

Class_0060AC80_Manager* __cdecl sub_0042A180();

class GameObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void FadeOut(float milliseconds, int a2 = 0, bool a3 = true);   // +0xC4
    char m_Pad04[0xC];
    unsigned int m_Id;      // +0x10
};

class StatePropObject : public GameObject
{
public:
    void sub_0060AC80(GameObject* vehicle, Class_0060AC80_Collision& collision, bool usePhysics);
    void sub_0060A450();
    void sub_0060A4F0();
    void CollisionVelocity(Class_0060AC80_Collision& collision, math::Vector& velocity)
    {
        void* collidable = collision.sub_004979A0();
        velocity.Clear();
        if (m_Engine) {
            m_Engine->sub_004AD280(collidable, &velocity);
        }
    }
    void OnCollision(math::Vector* velocity, const math::Vector& normal, bool a3, unsigned int id)
    {
        if (m_Engine) {
            m_Engine->sub_004AE130(velocity, &normal, a3, id);
            sub_0060A450();
        }
    }
    void WakeUpPost()
    {
        if (m_SleepingPost) {
            sub_0042A180()->GetPostSet()->Add(this);
            m_SleepingPost = false;
        }
    }
    void KeepPostAwake()
    {
        WakeUpPost();
        m_PostKeptAwake = true;
    }
    char m_Pad14[0xB4];
    Class_0060AC80_Engine* m_Engine;    // +0xC8
    char m_PadCC[0x40];
    float m_TimeLeft;                   // +0x10C: ms until destruction
    char m_Pad110[0x18];
    bool m_ToBeCulled : 1;              // +0x128
    bool m_EngineCreated : 1;
    bool m_SleepingPre : 1;
    bool m_SleepingPost : 1;
    bool m_ToBeDeleted : 1;
    bool m_VisibilitySuppressed : 1;
    bool m_PhysicsOn : 1;
    bool m_CollisionSuppressed : 1;
    bool m_Instanced : 1;               // +0x129
    bool m_PostKeptAwake : 1;
};

void StatePropObject::sub_0060AC80(GameObject* vehicle, Class_0060AC80_Collision& collision, bool usePhysics)
{
    if (!vehicle) {
        return;
    }
    math::Vector velocity(0.0f, 0.0f, 0.0f);
    CollisionVelocity(collision, velocity);
    OnCollision(&velocity, collision.sub_00426C40(), false, vehicle->m_Id);
    if (m_TimeLeft < 0) {
        m_TimeLeft = -m_TimeLeft;
        KeepPostAwake();
        if (m_TimeLeft > 0 && m_TimeLeft <= 1500) {
            FadeOut(m_TimeLeft);
        }
    }
    if (usePhysics && m_Engine && m_Engine->sub_004ACDF0()) {
        sub_0060A4F0();
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_04 (0x0060B6E0, 124 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060B6E0.cpp --va 0x0060B6E0 --bin pc --match 'sub_0060B6E0'
// bin: pc
// va: 0x0060B6E0
// what: A state prop's engine object changed its damage state: starts the countdown to destruction when the
// what: prop has a state and a template and none is running, then tells its damage-state listener.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

namespace math { struct Vector { float x; float y; float z; }; }

// A script object kept by its handle.
template <class T> struct Class_StateProp_Handle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

struct StatePropBehaviourTemplate
{
    virtual void vfunc_00();
};

struct StatePropTemplate
{
    char m_Pad00[0x110];
    float m_LifeTime;                                               // +0x110: seconds
    char m_Pad114[0x28];
    Class_StateProp_Handle<StatePropBehaviourTemplate> m_Behaviours[2];   // +0x13C
    unsigned int m_Explosion;                                       // +0x144: script handle
    char m_Pad148[0x20];
    unsigned int m_ScriptContext;                                   // +0x168: script handle
};

// The prop's engine object.
class Class_StateProp_Engine
{
public:
    int sub_004AD0E0();     // current state
    float sub_004ACD80();   // current health
};

// One-call listeners the prop holds.
struct Class_StateProp_Listener0
{
    virtual void Call();
};

class StatePropObject
{
public:
    void sub_0060A370(float lifeTime);
    int GetState() const { return m_Engine ? m_Engine->sub_004AD0E0() : m_StateIndex; }
    char m_Pad00[0xC8];
    Class_StateProp_Engine* m_Engine;   // +0xC8
    char m_PadCC[8];
    short m_StateIndex;                 // +0xD4
};

// StatePropObject seen from its StatePropEngineListener base (at +0xA8 of the object).
class Class_0060B6E0
{
public:
    void sub_0060B6E0(Class_StateProp_Engine* engine);
    StatePropObject* Whole() { return (StatePropObject*)((char*)this - 0xA8); }
    void* m_Vtable;                                     // +0x00 (object +0xA8)
    char m_Pad04[0x14];
    Class_StateProp_Handle<StatePropTemplate> m_Template;  // +0x18 (object +0xC0)
    char m_Pad1C[4];
    Class_StateProp_Engine* m_Engine;                   // +0x20 (object +0xC8)
    char m_Pad24[0x20];
    Class_StateProp_Listener0* m_DamageStateListener;   // +0x44 (object +0xEC)
    char m_Pad48[0x1C];
    float m_TimeLeft;                                   // +0x64 (object +0x10C): ms until destruction
};

void Class_0060B6E0::sub_0060B6E0(Class_StateProp_Engine* engine)
{
    int state = Whole()->GetState();
    if (state >= 0 && m_Template.Get() && m_TimeLeft <= 0.0f) {
        Whole()->sub_0060A370(m_Template.Get()->m_LifeTime);
    }
    if (m_Engine != engine || !engine) {
        return;
    }
    if (m_DamageStateListener) {
        m_DamageStateListener->Call();
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_29 (0x0060BE60, 48 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0060BE60
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0060BE60.cpp --va 0x0060BE60 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@MeleeWeaponStateProp@@|vfunc_29@MeleeWeaponStateProp@' --size 48

// Same machine code as MeleeWeaponStateProp::vfunc_29 (0x001F13C0), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

struct Unk_0060BE60 {
    int unk00; /* off 0x00 */
    int unk04; /* off 0x04 */
    int unk08; /* off 0x08 */
};

struct Object {
    void sub_004ADEC0(int);
};

class MeleeWeaponStateProp {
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
    virtual void vfunc_29(int a1);
    char m_pad04[0x60];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    char m_pad70[0x58];
    int m_FieldC8; // +0xC8
};

void MeleeWeaponStateProp::vfunc_29(int arg0) {
    Unk_0060BE60 *ptr = (Unk_0060BE60 *)arg0;

    m_Field64 = ptr->unk00;
    m_Field68 = ptr->unk04;
    m_Field6C = ptr->unk08;
    if (m_FieldC8) {
        ((Object *)m_FieldC8)->sub_004ADEC0((int)this + 52);
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_30 (0x0060BE90, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeWeaponStateProp::vfunc_30 (0x001F13F0), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_30 (0x0060BE90, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct FieldC8
{
    void sub_004ADEC0(int);
};

extern "C" void __stdcall sub_00442160(int);

class MeleeWeaponStateProp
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
    virtual void vfunc_30(int a1);
    char m_pad04[0xC4];
    FieldC8* m_FieldC8; // +0xC8
};

void MeleeWeaponStateProp::vfunc_30(int a1)
{
    sub_00442160(a1);
    if (m_FieldC8) {
        m_FieldC8->sub_004ADEC0((int)this + 52);
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_09 (0x0060C4F0, 229 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060C4F0.cpp --va 0x0060C4F0 --bin pc --match 'sub_0060C4F0'
// bin: pc
// va: 0x0060C4F0
// what: A state prop's update after the physics step: counts down its time to destruction (starting to
// what: fade 1.5 seconds before, destroying it at zero), deletes it when asked to, updates a carried prop
// what: and goes to sleep until needed.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

// The frame's time record.
struct Class_0060C4F0_FrameTime
{
    float m_Field00;
    float m_Field04;
    float m_Milliseconds;   // +0x08
};

class Class_0060C4F0_Engine
{
public:
    void sub_004ADD30(const Class_0060C4F0_FrameTime& frameTime);
    void sub_004ACE30();
};

class ScriptObject
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void FadeOut(float milliseconds, int a2 = 0, bool a3 = true);   // +0xC4
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void Destroy();     // +0x108
    void Delete();
};

class StatePropObject : public ScriptObject
{
public:
    void sub_0060C4F0(const Class_0060C4F0_FrameTime& frameTime);
    void sub_0060BA30();
    void sub_0060A450();
    Class_0060C4F0_Engine* GetEngine() const { return m_Engine; }
    char m_Pad04[0xC4];
    Class_0060C4F0_Engine* m_Engine;    // +0xC8
    char m_PadCC[0x40];
    float m_TimeLeft;                   // +0x10C: ms until destruction
    char m_Pad110[0x18];
    bool m_ToBeCulled : 1;              // +0x128
    bool m_EngineCreated : 1;
    bool m_SleepingPre : 1;
    bool m_SleepingPost : 1;
    bool m_ToBeDeleted : 1;
    bool m_VisibilitySuppressed : 1;
    bool m_PhysicsOn : 1;
    bool m_CollisionSuppressed : 1;
    bool m_Instanced : 1;               // +0x129
    bool m_PostKeptAwake : 1;
    bool m_ResourceMissing : 1;
    bool m_WokenByRadius : 1;
    bool m_DeletedByParent : 1;
    bool m_StateCallbacks : 1;
    bool m_HighCullPriority : 1;
    bool m_CarriedByPlayer : 1;
};

void StatePropObject::sub_0060C4F0(const Class_0060C4F0_FrameTime& frameTime)
{
    if (m_Engine) {
        m_Engine->sub_004ADD30(frameTime);
    }
    if (m_TimeLeft > 0.0f) {
        Class_0060C4F0_Engine* engine = GetEngine();
        if (engine) {
            engine->sub_004ACE30();
        }
        m_TimeLeft -= frameTime.m_Milliseconds;
        if (m_TimeLeft + frameTime.m_Milliseconds > 1500.0f && m_TimeLeft <= 1500.0f) {
            FadeOut(m_TimeLeft);
        }
        if (m_TimeLeft <= 0.0f) {
            m_TimeLeft = 0.0f;
            Destroy();
        }
    }
    if (m_ToBeDeleted) {
        Delete();
        return;
    }
    if (m_CarriedByPlayer) {
        sub_0060BA30();
    }
    sub_0060A450();
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_64 (0x0060D610, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates the firearm sound player for a weapon's sound, at a position and velocity.
// ============================================================================
// bin: pc
// va: 0x0060D610
// what: Creates the firearm sound player for a weapon's sound, at a position and velocity.
// tool: Claude Opus 5.5
// Written from SPEC-026 (docs/cleanroom) and the game's own code.

#define _DLL
#include <string.h>

struct Vector { float x, y, z; };

// What the sound manager needs to make a positional sound player.
struct SoundPlayerDescription
{
    const Vector* m_Position;   // +0x00
    const Vector* m_Velocity;   // +0x04
    const char* m_SoundName;    // +0x08
};

struct FirearmSoundPlayer;
FirearmSoundPlayer* __cdecl sub_004A5110(const SoundPlayerDescription& description);

class WeaponStateProp
{
public:
    FirearmSoundPlayer* sub_0060D610(const char* soundName, const Vector* position, const Vector* velocity);
};

FirearmSoundPlayer* WeaponStateProp::sub_0060D610(const char* soundName, const Vector* position, const Vector* velocity)
{
    SoundPlayerDescription description;
    memset(&description, 0, sizeof(description));
    description.m_SoundName = soundName;
    description.m_Position = position;
    description.m_Velocity = velocity;
    return sub_004A5110(description);
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_77 (0x0060D7C0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060D7C0.cpp --va 0x0060D7C0 --bin pc --match 'vfunc_77@MeleeWeaponStateProp@@|vfunc_77@MeleeWeaponStateProp@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x0060D7C0
// unit: same source as xb 0x001F2B90 (MeleeWeaponStateProp::vfunc_77): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// MeleeWeaponStateProp::vfunc_77 (0x001F2B90, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class MeleeWeaponStateProp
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
    virtual int vfunc_77();
    virtual void vfunc_78();
    virtual bool vfunc_79();
};

int MeleeWeaponStateProp::vfunc_77()
{
    return !vfunc_79();
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_74 (0x0060D9C0, 304 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Whether a weapon may fire now: not disabled, automatic fire allowed, and enough time gone since the
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060D9C0.cpp --va 0x0060D9C0 --bin pc --match 'sub_0060D9C0@'
// bin: pc
// va: 0x0060D9C0
// what: Whether a weapon may fire now: not disabled, automatic fire allowed, and enough time gone since the
// what: last shot for its firing rate (faster for the player in rage mode).
// tool: Claude Opus 5.5
// Written from SPEC-026 (docs/cleanroom) and the game's own code.

void* __cdecl sub_00443A00(unsigned int handle);   // LookUpHandle
bool __cdecl sub_005865E0();                        // RageState: rage on

class RageState
{
public:
    float GetFireRateMultiplier() const { return m_FireRateMultiplier; }
    char m_Pad00[0x58];
    float m_FireRateMultiplier;         // +0x58
};

RageState* __cdecl sub_005868E0();                  // the rage state

class CharacterObject;
extern "C" CharacterObject* DAT_00825A78;   // the main character

inline bool IsMainCharacter(const CharacterObject* character)
{
    return DAT_00825A78 && character == DAT_00825A78;
}

class FlowManager
{
public:
    unsigned int GetGameTime() const { return m_GameTime; }
    char m_Pad00[0x2C];
    unsigned int m_GameTime;            // +0x2C milliseconds
};

extern "C" FlowManager* DAT_0080AC04;

inline unsigned int GetGameTime() { return DAT_0080AC04->GetGameTime(); }

struct WeaponTemplate
{
    char m_Pad00[0x28];
    unsigned int m_FiringRate;              // +0x28 "FiringRate"
    unsigned int m_FiringCadence;           // +0x2C "FiringCadence"
    unsigned int m_AlternateFiringRate;     // +0x30 "AlternateFiringRate"
    unsigned int m_AlternateFiringCadence;  // +0x34 "AlternateFiringCadence"
    bool m_AutomaticFire;                   // +0x38 "AutomaticFire"
    bool m_AutomaticAlternateFire;          // +0x39 "AutomaticAlternateFire"
    char m_Pad3A[0xE];
    int m_BurstSize;                        // +0x48 "BurstSize"
};

template <class T> struct ScriptHandle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

inline float IntToFloat(int value) { return (float)value; }
inline int FloatToInt(float value) { return (int)value; }

class WeaponStateProp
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
    virtual bool sub_0060D9C0(bool automatic, bool secondary);     // slot 74
    virtual bool HasAlternateClip();                                // slot 75

    char m_Pad04[0x128];
    unsigned int m_LastPrimaryShot;         // +0x12C
    unsigned int m_LastSecondaryShot;       // +0x130
    char m_Pad134[0xC];
    int m_BurstCount;                       // +0x140
    char m_Pad144[0xC];
    WeaponTemplate* m_Template;             // +0x150
    ScriptHandle<CharacterObject> m_Owner;  // +0x154
    char m_Pad158[4];
    bool m_Disabled;                        // +0x15C
};

bool WeaponStateProp::sub_0060D9C0(bool automatic, bool secondary)
{
    if (m_Disabled)
        return false;
    if (automatic) {
        if (!secondary) {
            if (!m_Template->m_AutomaticFire)
                return false;
        } else if (m_Template->m_BurstSize > 0) {
            if (m_BurstCount >= m_Template->m_BurstSize)
                return false;
        } else if (!m_Template->m_AutomaticAlternateFire) {
            return false;
        }
    }

    unsigned int now = GetGameTime();
    unsigned int elapsed;
    if (HasAlternateClip() && secondary)
        elapsed = now - m_LastSecondaryShot;
    else
        elapsed = now - m_LastPrimaryShot;

    unsigned int interval = 0;
    if (automatic) {
        if (secondary)
            interval = m_Template->m_AlternateFiringRate;
        else
            interval = m_Template->m_FiringRate;
    } else {
        if (secondary)
            interval = m_Template->m_AlternateFiringCadence;
        else
            interval = m_Template->m_FiringCadence;
    }

    float multiplier = 1.0f;
    if (IsMainCharacter(m_Owner.Get())) {
        RageState* rage = sub_005868E0();
        if (sub_005865E0())
            multiplier = rage->GetFireRateMultiplier();
    }
    float scaled = IntToFloat(interval);
    scaled /= multiplier;
    interval = FloatToInt(scaled);
    return elapsed >= interval;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_81 (0x0060DB70, 88 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Uses up one round of a weapon's clip (unless it has infinite ammo) and tells the player's weapon state
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060DB70.cpp --va 0x0060DB70 --bin pc --match 'sub_0060DB70@'
// bin: pc
// va: 0x0060DB70
// what: Uses up one round of a weapon's clip (unless it has infinite ammo) and tells the player's weapon state
// what: when the last bullet has been fired.
// tool: Claude Opus 5.5
// Written from SPEC-026 (docs/cleanroom) and the game's own code.

void* __cdecl sub_00443A00(unsigned int handle);   // LookUpHandle

struct CharacterWeaponState
{
    void sub_0058B6A0();                // the last bullet was fired
};

class CharacterObject
{
public:
    char m_Pad00[0x2AC];
    CharacterWeaponState m_WeaponState; // +0x2AC
    CharacterWeaponState* GetWeaponState() { return &m_WeaponState; }
};

extern "C" CharacterObject* DAT_00825A78;   // the main character

inline bool IsMainCharacter(const CharacterObject* character)
{
    return DAT_00825A78 && character == DAT_00825A78;
}

template <class T> struct ScriptHandle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class WeaponStateProp
{
public:
    bool sub_0060DAF0() const;          // has infinite ammunition
    void sub_0060DB70();
    char m_Pad00[0x138];
    int m_Clip;                                 // +0x138
    int m_Reserve;                              // +0x13C
    char m_Pad140[0x14];
    ScriptHandle<CharacterObject> m_Owner;      // +0x154
};

void WeaponStateProp::sub_0060DB70()
{
    if (sub_0060DAF0())
        return;
    --m_Clip;
    if (m_Clip == 0 && m_Reserve == 0) {
        if (IsMainCharacter(m_Owner.Get()))
            m_Owner.Get()->GetWeaponState()->sub_0058B6A0();
    }
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_70 (0x0060DC60, 53 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refills a weapon's clip to the size its weapon template gives (unless told to keep it) and empties the reserve.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060DC60.cpp --va 0x0060DC60 --bin pc --match 'sub_0060DC60@'
// bin: pc
// va: 0x0060DC60
// what: Refills a weapon's clip to the size its weapon template gives (unless told to keep it) and empties the reserve.
// tool: Claude Opus 5.5
// Written from SPEC-026 (docs/cleanroom) and the game's own code.

struct WeaponTemplate
{
    char m_Pad00[0x44];
    int m_ClipSize;                 // +0x44 "ClipSize"
};

class WeaponStateProp
{
public:
    void sub_0060DC60(bool keepClip);
    int GetClipSize() const { return m_Template ? m_Template->m_ClipSize : 0; }

    char m_Pad00[0x138];
    int m_Clip;                     // +0x138 rounds in the clip
    int m_Reserve;                  // +0x13C rounds in reserve
    char m_Pad140[0x10];
    WeaponTemplate* m_Template;     // +0x150
};

void WeaponStateProp::sub_0060DC60(bool keepClip)
{
    if (!keepClip)
        m_Clip = GetClipSize();
    m_Reserve = 0;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_32 (0x0060F1F0, 454 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Places a weapon by a transform, turned to sit in the hand (and twisted further for the player in rage
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060F1F0.cpp --va 0x0060F1F0 --bin pc --match 'sub_0060F1F0@'
// bin: pc
// va: 0x0060F1F0
// what: Places a weapon by a transform, turned to sit in the hand (and twisted further for the player in rage
// what: mode); an M240 also has its pose reset to rest.
// tool: Claude Opus 5.5
// Written from SPEC-026 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector& operator=(const Vector& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};
struct Matrix
{
    void sub_006608C0();                                            // 0x006608C0
    void sub_006616D0(const Vector& axis, float radians);       // FillRotation (about an axis)
    void sub_00660A30(float radians);                            // 0x00660A30
    void sub_006614D0(const Matrix& a, const Matrix& b);        // this = a x b
    Vector& Row(int i) { return *(Vector*)m[i]; }
    const Vector& Row(int i) const { return *(const Vector*)m[i]; }
    float m[4][4];
};
}

inline float DegreesToRadians(float degrees) { return degrees * 0.017453292f; }

void* __cdecl sub_00443A00(unsigned int handle);   // LookUpHandle
bool __cdecl sub_005865E0();                        // RageState: rage on
bool __cdecl sub_00586600();                        // RageState: rage intro
bool __cdecl sub_00586620();                        // RageState: rage outro

class CharacterObject;
extern "C" CharacterObject* DAT_00825A78;   // the main character

inline bool IsMainCharacter(const CharacterObject* character)
{
    return DAT_00825A78 && character == DAT_00825A78;
}

template <class T> struct ScriptHandle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

struct WeaponTemplate
{
    char m_Pad00[0x24];
    int m_WeaponType;                   // +0x24 (26: the M240)
};

class Pose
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
    virtual void ResetToRestPose();     // +0x2C
};

class CompositeDrawable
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
    virtual Pose* GetPose();            // +0x34
};

struct EngineStateProp
{
    char m_Pad00[0x98];
    CompositeDrawable* m_Drawable;      // +0x98
};

class StatePropEngine
{
public:
    EngineStateProp* sub_004ACD60();
};

class StatePropObject
{
public:
    void sub_0060BEC0(const math::Matrix& transform);   // set the transform
};

class WeaponStateProp : public StatePropObject
{
public:
    void sub_0060F1F0(const math::Matrix& transform);
    Pose* GetPose()
    {
        if (!m_Engine)
            return 0;
        EngineStateProp* prop = m_Engine->sub_004ACD60();
        if (!prop)
            return 0;
        CompositeDrawable* drawable = prop->m_Drawable;
        if (!drawable)
            return 0;
        return drawable->GetPose();
    }

    char m_Pad00[0xC8];
    StatePropEngine* m_Engine;              // +0xC8
    char m_PadCC[0x84];
    WeaponTemplate* m_Template;             // +0x150
    ScriptHandle<CharacterObject> m_Owner;  // +0x154
};

void WeaponStateProp::sub_0060F1F0(const math::Matrix& transform)
{
    math::Matrix m = transform;
    math::Matrix r;
    CharacterObject* owner = m_Owner.Get();
    if (owner && IsMainCharacter(owner) && sub_005865E0() && !sub_00586600() && !sub_00586620()) {
        math::Vector axis = transform.Row(0);
        math::Vector position = m.Row(3);
        r.sub_006608C0();
        static float rageTurn = 90.0f;
        r.sub_006616D0(axis, DegreesToRadians(rageTurn));
        m.sub_006614D0(m, r);
        math::Vector axis2 = transform.Row(2);
        r.sub_006608C0();
        static float rageTilt = -110.0f;
        r.sub_006616D0(axis2, DegreesToRadians(rageTilt));
        m.sub_006614D0(m, r);
        m.Row(3) = position;
    }
    r.sub_006608C0();
    r.sub_00660A30(DegreesToRadians(-90.0f));
    m.sub_006614D0(r, m);
    if (m_Template && m_Template->m_WeaponType == 26) {
        Pose* pose = GetPose();
        if (pose)
            pose->ResetToRestPose();
    }
    StatePropObject::sub_0060BEC0(m);
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_71 (0x0060FA90, 177 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Where a gun's muzzle is in the world; for an owner drawn at low detail, a point 1.5 above the owner's
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0060FA90.cpp --va 0x0060FA90 --bin pc --match 'sub_0060FA90@'
// bin: pc
// va: 0x0060FA90
// what: Where a gun's muzzle is in the world; for an owner drawn at low detail, a point 1.5 above the owner's
// what: position instead.
// tool: Claude Opus 5.5
// Written from SPEC-026 (docs/cleanroom) and the game's own code.

namespace math {
struct Vector
{
    float x;
    float y;
    float z;
    Vector() {}
    Vector(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vector& operator=(const Vector& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
    void sub_006606D0(const struct Matrix& m);   // transform by a matrix
};
struct Matrix
{
    float m[4][4];
};
}

void* __cdecl sub_00443A00(unsigned int handle);   // LookUpHandle

template <class T> struct ScriptHandle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class CharacterObject
{
public:
    const math::Vector& GetPosition() const { return m_Position; }
    bool IsMotionRootOnly() const { return (m_VisualDetail >> 6) & 1; }
    char m_Pad00[0x64];
    math::Vector m_Position;            // +0x64
    char m_Pad70[0x138];
    unsigned int m_VisualDetail;        // +0x1A8 level-of-detail flags
};

class WeaponStateProp
{
public:
    math::Vector sub_0060FA90() const;
    math::Vector sub_0060DDA0() const;  // the muzzle joint's position
    const math::Vector& GetPosition() const { return *(const math::Vector*)m_Transform.m[3]; }
    bool UseOwnerPosition(math::Vector& position) const
    {
        CharacterObject* owner = m_Owner.Get();
        if (owner && owner->IsMotionRootOnly()) {
            static const float kAboveOwner = 1.5f;
            position = owner->GetPosition();
            position.y += kAboveOwner;
            return true;
        }
        return false;
    }

    void* m_Vtable;
    char m_Pad04[0x30];
    math::Matrix m_Transform;               // +0x34 (its last row is the position, +0x64)
    char m_Pad74[0xE0];
    ScriptHandle<CharacterObject> m_Owner;  // +0x154
};

math::Vector WeaponStateProp::sub_0060FA90() const
{
    math::Vector position = GetPosition();
    if (!UseOwnerPosition(position)) {
        position = sub_0060DDA0();
        position.sub_006606D0(m_Transform);
    }
    return position;
}

// ============================================================================
// [VERIFIED] MeleeWeaponStateProp::vfunc_73 (0x0060FD20, 15 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as MeleeWeaponStateProp::vfunc_54 (Proto 0x001BAAC0), which was matched first;
// its addresses and names were swapped for this function's.
// MeleeWeaponStateProp::vfunc_73 (Proto 0x0060FD20, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_0060F950(int, int);

class MeleeWeaponStateProp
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
    virtual void vfunc_73(int a1);
};

void MeleeWeaponStateProp::vfunc_73(int a1)
{
    sub_0060F950(a1, 1);
}

