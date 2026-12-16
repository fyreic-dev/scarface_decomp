// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDNPCHealthMeter.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 8 of 9 functions matched (88.89%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_00 (0x005C72A0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDNPCHealthMeter::vfunc_00 (0x005C72A0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008292C8[];

class HUDNPCHealthMeter
{
public:
    virtual void* vfunc_00();
};

void* HUDNPCHealthMeter::vfunc_00()
{
    return DAT_008292C8;
}

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_59 (0x005C72B0, 249 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_005C72B0.cpp --bin pc --va 0x005C72B0 --size 249 --match 'vfunc_59@HUDNPCHealthMeter@@|vfunc_59@HUDNPCHealthMeter@' --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C72B0
// tool: claude-fable-5-2 (original) / OpenAI Codex GPT-6 (PC reference corrections)

// HUDNPCHealthMeter::vfunc_59 (PC 0x005C72B0, 249 bytes)
// The PC build does not inline the allocation: the meter object is created with a
// class operator new (OperatorNew) and a real constructor (0x005A24A0), which is
// what produces the exception frame around the constructor call.

extern "C" char DAT_0073A14C[];
extern "C" char DAT_007543CC[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl OperatorNew(int);       // 0x0043CE00, name given
extern "C" int __cdecl sub_004C0D70(int, int, int);

// The object sub_00438F20 returns for m_Field6C (named only for that: it is the
// result of the lookup). Only slots 34 and 36 are used here; each is handed two
// addresses inside this HUD object, so the parameters are plain pointers.
struct LookedUpObject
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
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34(void* out0, void* out1);   // vtable +0x88
    virtual void vfunc_35();
    virtual void vfunc_36(void* out0, void* out1);   // vtable +0x90
};

// The unwind path calls the game's OperatorDelete (0x0043CE70) directly.
struct Class_0043CE70
{
    static void operator delete(void* ptr);
};

// 44-byte object created here; its constructor is the function at 0x005A24A0.
struct Class_005A24A0 : public Class_0043CE70
{
    Class_005A24A0();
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
    virtual void vfunc_10(int);              // vtable +0x28
    virtual void vfunc_11(int, int, int);    // vtable +0x2C
    virtual void vfunc_12(int, int);         // vtable +0x30
    void sub_00703300(int);

    // Class-level allocation, so that `new MeterObject` goes through the game's allocator.
    static void* operator new(unsigned int size)
    {
        return (void*)OperatorNew((int)size);
    }

    char m_pad04[0x28];
};

typedef Class_005A24A0 MeterObject;

class HUDNPCHealthMeter
{
public:
    virtual void* vfunc_00();                        // signature as in the matched vfunc_00
    virtual HUDNPCHealthMeter* vfunc_01(int a1);     // signature as in the matched vfunc_01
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
    char m_pad04[0x64];
    MeterObject* m_Meter; // +0x68  named for what is stored: the MeterObject created in vfunc_59
    int m_Field6C; // +0x6C  key given to sub_00438F20 and first argument of the meter's slot 12
    char m_pad70[0x18];
    int m_Field88; // +0x88  argument of the meter's slot 10
    int m_Field8C; // +0x8C  first argument of the meter's slot 11
    int m_Field90; // +0x90  second argument of the meter's slot 11
    int m_Field94; // +0x94  third argument of the meter's slot 11
    char m_pad98[0x4];
    int m_Field9C; // +0x9C  middle argument of sub_004C0D70
    char m_padA0[0x18];
    // Four 2-byte slots, filled in by the looked-up object. Only their addresses are
    // taken here, so the 2-byte size comes from the spacing alone and the element
    // type is unknown.
    char m_FieldB8[2]; // +0xB8  first output of slot 34
    char m_FieldBA[2]; // +0xBA  second output of slot 34
    char m_FieldBC[2]; // +0xBC  first output of slot 36
    char m_FieldBE[2]; // +0xBE  second output of slot 36
};

void HUDNPCHealthMeter::vfunc_59()
{
    LookedUpObject* lookedUp;
    MeterObject* meter;

    // If the lookup finds an object, let it fill in the two pairs at +0xB8 and +0xBC.
    lookedUp = (LookedUpObject*)sub_00438F20(m_Field6C);
    if (lookedUp) {
        lookedUp->vfunc_34(m_FieldB8, m_FieldBA);
        lookedUp->vfunc_36(m_FieldBC, m_FieldBE);
    }

    // Create the meter object, configure it from this object's fields, and keep it.
    meter = new MeterObject;
    meter->vfunc_12(m_Field6C, sub_004C0D70((int)DAT_0073A14C, m_Field9C, (int)DAT_007543CC));
    meter->sub_00703300(1);
    meter->vfunc_11(m_Field8C, m_Field90, m_Field94);
    meter->vfunc_10(m_Field88);
    m_Meter = meter;
}

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_29 (0x005C73B0, 176 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Looks up three linked objects from game data and sends them start-up messages.
// ============================================================================
// bin: pc
// va: 0x005C73B0
// what: Looks up three linked objects from game data and sends them start-up messages.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C73B0.cpp --va 0x005C73B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@HUDNPCHealthMeter@@|vfunc_29@HUDNPCHealthMeter@' --size 176

extern "C" char DAT_0073A14C[];
extern "C" char DAT_007543F0[];
extern "C" char DAT_007543E8[];
extern "C" char DAT_007543E0[];
extern "C" char DAT_0072FC64[];
extern "C" char *__cdecl sub_004C0D70(char *arg0, char *arg1, char *arg2);
extern "C" void *__cdecl sub_00438F20(char *arg0);

struct Unk_005C73B0_2 {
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
    virtual void vfunc_17(int arg0);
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
    virtual void vfunc_39(int arg0, int arg1, int arg2);
};

struct Unk_005C73B0 {
    char pad_00[0x9C];     /* off 0x0 */
    char *unk9C;           /* off 0x9C */
    char pad_A0[0xC];      /* off 0xA0 */
    void *unkAC;           /* off 0xAC */
    Unk_005C73B0_2 *unkB0; /* off 0xB0 */
    Unk_005C73B0_2 *unkB4; /* off 0xB4 */

    void sub_005C6260();
    void sub_005C73B0();
};

void Unk_005C73B0::sub_005C73B0() {
    sub_005C6260();
    if (unk9C != 0) {
        unkAC = sub_00438F20(sub_004C0D70(DAT_0073A14C, unk9C, DAT_007543F0));
        unkB0 = (Unk_005C73B0_2 *)sub_00438F20(sub_004C0D70(DAT_0073A14C, unk9C, DAT_007543E8));
        unkB4 = (Unk_005C73B0_2 *)sub_00438F20(sub_004C0D70(DAT_0073A14C, unk9C, DAT_007543E0));
    }
    if (unkB0 != 0) {
        unkB0->vfunc_17(0);
    }
    if (unkB4 != 0) {
        unkB4->vfunc_39((int)DAT_0072FC64, 0, 0);
        unkB4->vfunc_17(0);
    }
}

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_52 (0x005C7460, 54 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C7460.cpp --va 0x005C7460 --bin pc --match 'vfunc_52@HUDNPCHealthMeter@@|vfunc_52@HUDNPCHealthMeter@'
// bin: pc
// va: 0x005C7460
// unit: same source as xb 0x00199C60 (HUDNPCHealthMeter::vfunc_52): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

// Same machine code as HUDNPCHealthMeter::vfunc_42 (0x00199CA0), which was matched first;
// its addresses and names were swapped for this function's.

extern "C" float DAT_0072F994;
extern "C" int __stdcall sub_00430570(unsigned int, unsigned int);
struct C_000eb6a0 { double sub_00430590(); };
struct C_001934b0 { int sub_005A3BB0(); };

extern "C" bool __fastcall sub_005C7460(char* value, int unused)
{
    if ((unsigned char)(int)((C_001934b0*)(int)value)->sub_005A3BB0() != 0) {
        if (!(DAT_0072F994 > (float)(double)((C_000eb6a0*)(int)sub_00430570(*(int*)((char*)(int)value + 0x84), 0))->sub_00430590())) {
            return (bool)true;
        }
    }
    return (bool)false;
}

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_42 (0x005C74A0, 54 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HUDNPCHealthMeter::vfunc_52 (PC 0x005C7460), which was matched first;
// its addresses and names were swapped for this function's.
// verify: python portal/verify.py reports/to_submit/pc_005C74A0.cpp --va 0x005C74A0 --bin pc --match 'vfunc_42@HUDNPCHealthMeter@@|vfunc_42@HUDNPCHealthMeter@'
// bin: pc
// va: 0x005C74A0
// unit: same source as xb 0x00199C60 (HUDNPCHealthMeter::vfunc_42): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

// Same machine code as HUDNPCHealthMeter::vfunc_42 (0x00199CA0), which was matched first;
// its addresses and names were swapped for this function's.

extern "C" float DAT_0072F994;
extern "C" int __stdcall sub_00430570(unsigned int, unsigned int);
struct C_000eb6a0 { double sub_00430590(); };
struct C_001934b0 { int sub_005A41E0(); };

extern "C" bool __fastcall sub_005C74A0(char* value, int unused)
{
    if ((unsigned char)(int)((C_001934b0*)(int)value)->sub_005A41E0() != 0) {
        if (!(DAT_0072F994 > (float)(double)((C_000eb6a0*)(int)sub_00430570(*(int*)((char*)(int)value + 0x84), 0))->sub_00430590())) {
            return (bool)true;
        }
    }
    return (bool)false;
}

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_01 (0x005C83C0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HUDNPCHealthMeter::vfunc_01 (0x005C83C0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C7280(void);
extern "C" void __cdecl sub_0043CE70(int);

class HUDNPCHealthMeter
{
public:
    virtual void vfunc_00();
    virtual HUDNPCHealthMeter* vfunc_01(int a1);
};

HUDNPCHealthMeter* HUDNPCHealthMeter::vfunc_01(int a1)
{
    sub_005C7280();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_30 (0x005C8680, 163 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets two sub-objects, fills them from the record's counts, copies two flag bits, then runs setup.
// ============================================================================
// bin: pc
// va: 0x005C8680
// what: Resets two sub-objects, fills them from the record's counts, copies two flag bits, then runs setup.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C8680.cpp --va 0x005C8680 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@HUDNPCHealthMeter@@|vfunc_30@HUDNPCHealthMeter@' --size 163

// sub_005C8680 (0x005C8680, 163 bytes)
// Polished: typed structs in place of raw offset casts; neutral locals.

struct FieldC4 {
    void sub_004BF5B0(int);
};

extern "C" int __cdecl sub_00443A00(int);

/* Argument object: the pointer at +4 leads to the info block. */
struct Unk_005C8680 {
    char pad_00[0x4];             /* off 0x0 */
    struct Unk_005C8680_2 *unk04; /* off 0x4 */
};

/* Info block read through the argument. */
struct Unk_005C8680_2 {
    char pad_00[0x8];    /* off 0x0 */
    int unk08;           /* off 0x8 */
    int unk0C;           /* off 0xC */
    int unk10;           /* off 0x10 */
    int unk14;           /* off 0x14 */
    unsigned char unk18; /* off 0x18 */
};

class Class_005C8680 {
  public:
    void sub_005C8680(int a1);
    void sub_005A3A80(int);
    void sub_005C7600(int, int, int, bool);
    char m_pad00[0xC0];
    unsigned char m_FieldC0; // +0xC0
    unsigned char m_FieldC1; // +0xC1
    char m_padC2[0x2];
    FieldC4 m_FieldC4; // +0xC4
    char m_padC5[0x3];
    FieldC4 m_FieldC8; // +0xC8
};

void Class_005C8680::sub_005C8680(int a1) {
    Unk_005C8680 *arg = (Unk_005C8680 *)a1;
    Unk_005C8680_2 *info = arg->unk04;
    FieldC4 *field_c4;
    FieldC4 *field_c8;
    unsigned char flag;
    int value10;
    int value14;

    flag = info->unk18 & 1;
    sub_005C7600(0, info->unk08, info->unk0C, flag);
    field_c4 = &m_FieldC4;
    field_c4->sub_004BF5B0(0);
    field_c8 = &m_FieldC8;
    field_c8->sub_004BF5B0(0);
    value10 = info->unk10;
    if ((unsigned int)value10 > (unsigned int)0) {
        field_c4->sub_004BF5B0(sub_00443A00(value10));
    }
    value14 = info->unk14;
    if ((unsigned int)value14 > (unsigned int)0) {
        field_c8->sub_004BF5B0(sub_00443A00(value14));
    }
    m_FieldC0 = (unsigned char)(((unsigned char)(info->unk18 >> 1)) & 1);
    m_FieldC1 = (unsigned char)(((unsigned char)(info->unk18 >> 2)) & 1);
    sub_005A3A80(a1);
}

// ============================================================================
// [VERIFIED] HUDNPCHealthMeter::vfunc_31 (0x005C8730, 199 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Allocates a result object, copies parameters and flags, resolves two optional identifiers and invokes the follow-up operation.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C8730.cpp --va 0x005C8730 --bin pc --match sub_005C8730@Self
// bin: pc
// what: Allocates a result object, copies parameters and flags, resolves two optional identifiers and invokes the follow-up operation.
// va: 0x005C8730
// tool: gpt-6.1-sol
// how: read

extern "C" void* __cdecl sub_0043CE20(unsigned,int);
inline void*operator new(unsigned n,int h){return sub_0043CE20(n,h);}
struct Class_005C7240 {char pad[8];int a,b,c,d;unsigned char flagA:1,flagB:1,flagC:1,unused:5;char tail[3];Class_005C7240();};
struct Obj {char pad[0x10];int field;};
extern "C" Obj* __cdecl sub_00443A00(int);
struct Self {char pad0[0x4c];Class_005C7240*result;char pad50[0x50];int a,b;bool flagA;char padA9[0x17];bool flagB,flagC;char padC2[2];int c,d;void sub_005A40D0();void sub_005C8730();};
void Self::sub_005C8730(){
 Class_005C7240*out=new(7)Class_005C7240;
 out->a=a;out->b=b;
 out->flagA=flagA;out->flagB=flagB;out->flagC=flagC;
 if(sub_00443A00(c))out->c=sub_00443A00(c)->field;
 if(sub_00443A00(d))out->d=sub_00443A00(d)->field;
 result=out;sub_005A40D0();
}

