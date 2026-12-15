// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CharacterObject.cpp (34 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 34 of 35 functions matched (97.14%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_42 (0x00571580, 59 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00571580
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00571580.cpp --va 0x00571580 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_42@CharacterObject@@|vfunc_42@CharacterObject@' --size 59

// Same machine code as CharacterObject::vfunc_42 (0x00163260), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what:
// origin-tool: the portal's starter code (no AI)

// CharacterObject::vfunc_42 (0x00571580, 59 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_00401E90(int);
};

extern "C" int DAT_00825A78;
extern "C" void __stdcall sub_00401DE0(int);

class CharacterObject {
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
    virtual void vfunc_42(int a1);
    char m_pad04[0x1A8];
    int m_Field1AC; // +0x1AC
};

void CharacterObject::vfunc_42(int a1) {
    if (m_Field1AC == 0) {
        return;
    }
    if (DAT_00825A78 != 0 && (int)this == DAT_00825A78 && (unsigned char)a1 == 0) {
        ((Object *)m_Field1AC)->sub_00401E90(0);
        return;
    }
    sub_00401DE0(a1);
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_56 (0x005715C0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CharacterObject::vfunc_56 (0x001632A0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterObject::vfunc_56 (0x005715C0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CharacterObject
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
};

void CharacterObject::vfunc_56()
{
    vfunc_55();
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_17 (0x005715D0, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets flag bit 1 of the byte at +0xA5.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005715D0.cpp --va 0x005715D0 --bin pc --match 'vfunc_17@CharacterObject@@|vfunc_17@CharacterObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005715D0
// what: Sets flag bit 1 of the byte at +0xA5.
// how: twin
// unit: same source as xb 0x001632B0 (CharacterObject::vfunc_17): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (generated from the shape 'set one flag bit', checked on decomp.me preset 266 by example) (the xb match), carried over by port_twins.py

class Class_005715D0
{
public:
    void sub_005715D0(bool value);
    char m_pad00[0xA5];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
};

void Class_005715D0::sub_005715D0(bool value)
{
    m_Flag1 = value;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_69 (0x005715F0, 36 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005715F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005715F0.cpp --va 0x005715F0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_69@CharacterObject@@|vfunc_69@CharacterObject@' --size 36

extern "C" int DAT_00825A78;
extern "C" int DAT_00822AF8;

struct Unk_005715F0_2 {
    char pad_000[0x3A0]; /* off 0x0 */
    bool unk3A0;         /* off 0x3A0 */
};

class CharacterObject {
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
    virtual int vfunc_69();
};

int CharacterObject::vfunc_69() {
    Unk_005715F0_2 *state;

    if (DAT_00825A78 != 0) {
        if ((int)this == DAT_00825A78) {
            state = (Unk_005715F0_2 *)DAT_00822AF8;
            if (!state->unk3A0) {
                return 0;
            }
        }
    }
    return 1;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_05 (0x00571810, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CharacterObject::vfunc_05 (0x001634F0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterObject::vfunc_05 (0x00571810, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_00442CA0(int);

class CharacterObject
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
    char m_pad04[0xA1];
    unsigned char m_FieldA5; // +0xA5
};

void CharacterObject::vfunc_05(int a1)
{
    sub_00442CA0(a1);
    m_FieldA5 &= 254;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_32 (0x00571830, 35 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CharacterObject::vfunc_32 (0x00163510), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterObject::vfunc_32 (0x00571830, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field1AC
{
    void sub_00402F80(int);
};

extern "C" void __stdcall sub_00442090(int);

class CharacterObject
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
    virtual void vfunc_32(int a1);
    char m_pad04[0x1A8];
    Field1AC* m_Field1AC; // +0x1AC
};

void CharacterObject::vfunc_32(int a1)
{
    sub_00442090(a1);
    if (m_Field1AC) {
        m_Field1AC->sub_00402F80(a1);
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_36 (0x00572C50, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: CharacterObject: true when alertStatus (+0xAC) is set and the count at +0x15C is above zero (through an inline that answers the opposite).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00572C50.cpp --va 0x00572C50 --bin pc --match 'vfunc_36@CharacterObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00572C50
// what: CharacterObject: true when alertStatus (+0xAC) is set and the count at +0x15C is above zero (through an inline that answers the opposite).
// how: twin
// unit: same source as xb 0x001646B0 (xb_001646B0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class CharacterObject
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
    virtual bool vfunc_36();
    // The inline answers "not alerted"; the virtual turns it round.
    bool IsCalm() { return !(m_alertStatus != 0 && m_Field15C > 0); }
    char m_pad04[0xA8];
    int m_alertStatus;    // +0xAC
    char m_padB0[0xAC];
    int m_Field15C;       // +0x15C
};

bool CharacterObject::vfunc_36()
{
    return !IsCalm();
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_48 (0x00572C80, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00572C80.cpp --va 0x00572C80 --bin pc --match 'vfunc_48@CharacterObject@@|vfunc_48@CharacterObject@'
// bin: pc
// va: 0x00572C80
// unit: byte twin of xb 0x001646E0 (CharacterObject::vfunc_48): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_48 (0x001646E0, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CharacterObject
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
    virtual float vfunc_48();
    char m_pad04[0x108];
    float m_Field10C; // +0x10C
};

float CharacterObject::vfunc_48()
{
    return m_Field10C;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_39 (0x00572EA0, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00572EA0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00572EA0.cpp --va 0x00572EA0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_39@CharacterObject@@|vfunc_39@CharacterObject@' --size 20

// unit: byte twin of xb 0x001648F0 (CharacterObject::vfunc_39): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00572EA0 {
    char pad_00[0xAC]; /* off 0x0 */
    int unkAC;         /* off 0xAC */
};

class CharacterObject {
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
    char m_pad04[0x1A8];
    int m_Field1AC; // +0x1AC
};

int CharacterObject::vfunc_39() {
    Unk_00572EA0 *ptr;

    ptr = (Unk_00572EA0 *)m_Field1AC;
    if (ptr) {
        return ptr->unkAC;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_40 (0x00572EC0, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00572EC0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00572EC0.cpp --va 0x00572EC0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_40@CharacterObject@@|vfunc_40@CharacterObject@' --size 20

// unit: byte twin of xb 0x00164910 (CharacterObject::vfunc_40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00572EC0 {
    char pad_00[0xBC]; /* off 0x0 */
    int unkBC;         /* off 0xBC */
};

class CharacterObject {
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
    char m_pad04[0x1A8];
    int m_Field1AC; // +0x1AC
};

int CharacterObject::vfunc_40() {
    Unk_00572EC0 *ptr;

    ptr = (Unk_00572EC0 *)m_Field1AC;
    if (ptr) {
        return ptr->unkBC;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_00 (0x00573CA0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterObject::vfunc_00 (0x00573CA0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00825FEC[];

class CharacterObject
{
public:
    virtual void* vfunc_00();
};

void* CharacterObject::vfunc_00()
{
    return DAT_00825FEC;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_44 (0x00573CB0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores one number in a character object.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00573CB0.cpp --va 0x00573CB0 --bin pc --match 'vfunc_44@CharacterObject@@|vfunc_44@CharacterObject@'
// bin: pc
// va: 0x00573CB0
// what: Stores one number in a character object.
// how: twin
// unit: same source as xb 0x00167CF0 (CharacterObject::vfunc_44): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (symcov hint: EARS::Framework::Projectile::SetFullSplashDamageRadius(float)) (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_44 (0x00167CF0)
// Class shape from reports/classes/xb/CharacterObject.h.

class CharacterObject
{
public:
    virtual void* vfunc_00();
    virtual CharacterObject* vfunc_01(int a1);
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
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
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual int vfunc_35(int a1);
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual int vfunc_39();
    virtual int vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44(float a1);
    virtual float vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual float vfunc_48();
    virtual void vfunc_49();
    virtual bool vfunc_50();
    virtual bool vfunc_51(bool a1);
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
    virtual void vfunc_64(int a1, int a2);
    virtual void vfunc_65();
    virtual void vfunc_66();
    virtual void vfunc_67();
    virtual void vfunc_68();
    virtual int vfunc_69();
    void sub_00166150(int);
    void sub_00166250();
    void sub_00168AA0();
    void sub_00169F00(int, int);
    char m_pad04[0x60];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    char m_pad70[0x35];
    unsigned char m_FieldA5; // +0xA5
    char m_padA6[0x66];
    float m_Field10C; // +0x10C
    char m_pad110[0x94];
    float m_Field1A4; // +0x1A4
    char m_pad1A8[0x4];
    int m_Field1AC; // +0x1AC
    int m_Field1B0; // +0x1B0
    char m_pad1B4[0x26D];
    bool m_Field421; // +0x421
};

// Sets the value at +0x1A4.
void CharacterObject::vfunc_44(float a1)
{
    m_Field1A4 = a1;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_45 (0x00573CC0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00573CC0.cpp --va 0x00573CC0 --bin pc --match 'vfunc_45@CharacterObject@@|vfunc_45@CharacterObject@'
// bin: pc
// va: 0x00573CC0
// unit: byte twin of xb 0x00167D10 (CharacterObject::vfunc_45): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_45 (0x00167D10, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CharacterObject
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
    virtual float vfunc_45();
    char m_pad04[0x1A0];
    float m_Field1A4; // +0x1A4
};

float CharacterObject::vfunc_45()
{
    return m_Field1A4;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_51 (0x00573CD0, 13 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00573CD0.cpp --va 0x00573CD0 --bin pc --match 'vfunc_51@CharacterObject@@|vfunc_51@CharacterObject@'
// bin: pc
// va: 0x00573CD0
// unit: byte twin of xb 0x00167D20 (CharacterObject::vfunc_51): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_51 (0x00167D20, 13 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CharacterObject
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
    virtual bool vfunc_51(bool a1);
    char m_pad04[0x41D];
    bool m_Field421; // +0x421
};

bool CharacterObject::vfunc_51(bool a1)
{
    m_Field421 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_50 (0x00573CE0, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00573CE0.cpp --va 0x00573CE0 --bin pc --match 'vfunc_50@CharacterObject@@|vfunc_50@CharacterObject@'
// bin: pc
// va: 0x00573CE0
// unit: byte twin of xb 0x00167D30 (CharacterObject::vfunc_50): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_50 (0x00167D30, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CharacterObject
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
    virtual bool vfunc_50();
    char m_pad04[0x41D];
    bool m_Field421; // +0x421
};

bool CharacterObject::vfunc_50()
{
    return m_Field421;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_10 (0x00573CF0, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00573CF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00573CF0.cpp --va 0x00573CF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_10@CharacterObject@@|vfunc_10@CharacterObject@' --size 20

// unit: byte twin of xb 0x001652C0 (CharacterObject::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_10 (0x001652C0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CharacterObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    char m_pad04[0x1A];
    unsigned char m_Field1E; // +0x1E
};

void CharacterObject::vfunc_10() {
    if (!(m_Field1E & 16)) {
        m_Field1E = (unsigned char)(m_Field1E | 16);
        vfunc_04(1);
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_11 (0x00573D10, 20 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00573D10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00573D10.cpp --va 0x00573D10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@CharacterObject@@|vfunc_11@CharacterObject@' --size 20

// unit: byte twin of xb 0x001652E0 (CharacterObject::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_11 (0x001652E0, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CharacterObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    virtual void vfunc_09();
    virtual void vfunc_10();
    virtual void vfunc_11();
    char m_pad04[0x1A];
    unsigned char m_Field1E; // +0x1E
};

void CharacterObject::vfunc_11() {
    unsigned char flags;

    flags = m_Field1E;
    if (flags & 16) {
        m_Field1E = (unsigned char)(flags & 239);
        vfunc_04(1);
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_55 (0x00573D30, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00573D30
// what: Whether a character stands over the ground object given: on its first volume's mesh when the
// what: character is asleep, otherwise when it is the engine object's current ground; also says "fully".
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

struct Class_00573D30_Volume;

struct Class_00573D30_Ground
{
    char m_Pad00[0x24];
    Class_00573D30_Volume** m_Volumes;  // +0x24
};

struct Class_00573D30_Mesh;

inline Class_00573D30_Mesh* AsMesh(Class_00573D30_Volume* volume) { return (Class_00573D30_Mesh*)volume; }

class Class_00573D30_Engine
{
public:
    bool sub_004053F0(Class_00573D30_Mesh* mesh);   // on this mesh
    Class_00573D30_Ground* sub_00402760();          // the current ground
};

class CharacterObject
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
    virtual bool IsAsleep();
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
    virtual bool vfunc_55(Class_00573D30_Ground* ground, bool* fully = 0);
    char m_Pad04[0x1A8];
    Class_00573D30_Engine* m_Engine;    // +0x1AC
};

bool CharacterObject::vfunc_55(Class_00573D30_Ground* ground, bool* fully)
{
    bool over = false;
    if (IsAsleep()) {
        Class_00573D30_Mesh* mesh = AsMesh(ground->m_Volumes[0]);
        over = m_Engine->sub_004053F0(mesh);
    } else {
        over = ground == m_Engine->sub_00402760();
    }
    if (over && fully) {
        *fully = true;
    }
    return over;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_53 (0x00573D80, 80 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: CharacterObject: when slot 54 differs from the argument, stores it in bit 2 of +0xA5 and tells the object in 0x491EF8 (0x224300) 1 or -1 by slot 54.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00573D80.cpp --va 0x00573D80 --bin pc --match 'vfunc_53@CharacterObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00573D80
// what: CharacterObject: when slot 54 differs from the argument, stores it in bit 2 of +0xA5 and tells the object in 0x491EF8 (0x224300) 1 or -1 by slot 54.
// how: twin
// unit: same source as xb 0x00165350 (xb_00165350): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_004E8AF0
{
public:
    void sub_004E8AF0(int a1, int a2);
};

extern "C" Class_004E8AF0* DAT_00822AF8;

class CharacterObject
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
    virtual void vfunc_53(bool value);
    virtual bool vfunc_54();
    char m_pad04[0xA1];
    unsigned char m_BitsA5 : 2;   // +0xA5
    bool m_FlagA5_2 : 1;
};

void CharacterObject::vfunc_53(bool value)
{
    if (vfunc_54() != value) {
        m_FlagA5_2 = value;
        Class_004E8AF0* target = DAT_00822AF8;
        target->sub_004E8AF0(0, vfunc_54() ? 1 : -1);
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_09 (0x00573ED0, 241 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00573ED0
// what: A character's update after physics: its engine object is updated, its weapon state processed and
// what: the character takes the engine's position and direction; then a script debug flag is registered once.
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
    Vector& operator=(const Vector& other) { x = other.x; y = other.y; z = other.z; return *this; }
};
}

// The frame's time record.
struct Class_Character_FrameTime
{
    float m_Field00;
    float m_Field04;
    float m_Milliseconds;   // +0x08
};

class Class_Character_Engine
{
public:
    void sub_004079E0(const Class_Character_FrameTime& frameTime, int a2 = 1, int a3 = 0);   // update before physics
    void sub_00408940(const Class_Character_FrameTime& frameTime);  // update after physics
    void* sub_004021A0();                                           // the pose
    void sub_00402060(int locomotion);
    void sub_004021D0(int weaponType);
    void sub_004020B0(const math::Vector* direction, int ring, float scale);
    void sub_00402230(const math::Vector* facing);
    void sub_00402250();
    void sub_00402260(bool gunUp);
    void sub_004022A0(bool look, const math::Vector* direction, float blendTime);
    const math::Vector& GetDirection() const { return m_Direction; }
    const math::Vector& GetPosition() const { return m_Position; }
    char m_Pad00[0x54];
    math::Vector m_Direction;   // +0x54
    char m_Pad60[0x30];
    math::Vector m_Position;    // +0x90
};

float __cdecl sub_005709D0();   // the slow blend time

class Class_Character_Context
{
public:
    virtual ~Class_Character_Context();
    void sub_0056FE80();        // execute
};

struct Class_Character_Part
{
    void sub_0057FE30();                                                    // gun-up state: process
    void sub_0057F8A0(const Class_Character_FrameTime& frameTime);          // crouch state: process
    void sub_0056EB20(const Class_Character_FrameTime& frameTime);          // swimming state: update
    void sub_0058B1E0();                                                    // speed controller: update
    int sub_0058B480(int ring);                                             // speed controller: filter a ring
    void sub_0056E350(const Class_Character_FrameTime& frameTime);          // idle animations: update
    void sub_00585FD0(const Class_Character_FrameTime& frameTime);          // vehicle riding: update
    void sub_0058E740();                                                    // weapon state: process
    bool sub_0058BE10();                                                    // weapon state: on a mounted gun
    void* sub_0058BA40();                                                   // weapon state: held weapon
};

class Class_Character_Weapon2
{
public:
    int sub_0060D710();     // weapon type
};

// What the character wants to do this frame (at +0x1B0).
struct Class_Character_Intention
{
    bool sub_00570A90();                                // looking
    void sub_00571380(class CharacterObject& character);   // update look direction
    int GetRing() const { return m_Ring; }
    float GetSpeedScale() const { return m_SpeedScale; }
    const math::Vector& GetMotion() const { return m_Motion; }
    const math::Vector& GetFacing() const { return m_Facing; }
    short m_Buttons[32];            // +0x00
    float m_RingSpeeds[4];          // +0x40
    math::Vector m_Motion;          // +0x50
    math::Vector m_Facing;          // +0x5C
    math::Vector m_Look;            // +0x68
    math::Vector m_Bullet;          // +0x74
    math::Vector m_BulletStart;     // +0x80
    char m_LookRequest[0x20];       // +0x8C
    float m_LookBlendTime;          // +0xAC
    int m_Ring;                     // +0xB0
    float m_SpeedScale;             // +0xB4
    signed char m_NavOverride;      // +0xB8
    bool m_HasFled : 1;             // +0xB9
    bool m_UseBulletStart : 1;
    bool m_GunUp : 1;
    bool m_Facing_ : 1;
};

class GameObject
{
public:
    void sub_00442160(const math::Vector& direction);   // set direction
    void SetPosition(const math::Vector& position) { m_Position = position; }
    char m_Pad00[0x64];
    math::Vector m_Position;    // +0x64
};

extern "C" class CharacterObject* DAT_00825A78;     // the main character

class CharacterObject : public GameObject
{
public:
    void sub_00576400(const Class_Character_FrameTime& frameTime);
    void sub_00574AB0(const Class_Character_FrameTime& frameTime);
    void sub_00574BA0();
    void vfunc_09(const Class_Character_FrameTime& frameTime);
    Class_Character_Intention* GetIntention() { return &m_Intention; }
    bool IsMainCharacter() const { return DAT_00825A78 && this == DAT_00825A78; }
    bool IsDead() const { return m_Alert == 0 || m_Health <= 0; }
    char m_Pad70[0x3C];
    int m_Alert;                            // +0xAC: 0 dead
    char m_PadB0[0x48];
    Class_Character_Context* m_Context;     // +0xF8
    char m_PadFC[0x60];
    int m_Health;                           // +0x15C
    char m_Pad160[0x4C];
    Class_Character_Engine* m_Engine;       // +0x1AC
    Class_Character_Intention m_Intention;  // +0x1B0
    char m_Pad26C[0x31];
    bool m_CutScene;                        // +0x29D: controlled by a cut-scene
    char m_Pad29E[2];
    Class_Character_Part m_Crouch;          // +0x2A0
    char m_Pad2A1[0xB];
    Class_Character_Part m_WeaponState;     // +0x2AC
    char m_Pad2AD[0x2F];
    Class_Character_Part m_Swimming;        // +0x2DC
    char m_Pad2DD[0xB];
    Class_Character_Part m_Riding;          // +0x2E8
    char m_Pad2E9[0x97];
    Class_Character_Part m_GunUp;           // +0x380
    char m_Pad381[7];
    Class_Character_Part m_Speed;           // +0x388
    char m_Pad389[7];
    Class_Character_Part m_Idle;            // +0x390
};

class Class_0043C710_and_0043C730
{
public:
    Class_0043C710_and_0043C730(int heap);
    ~Class_0043C710_and_0043C730();
    int m_Previous;
};

extern "C" const char* __cdecl sub_00491F50(const char* name);                    // the value set for a debug variable
extern "C" void __cdecl sub_00491A10(const char* name, int type, void* variable);  // register a debug variable
extern "C" void __cdecl sub_00491910(const char* name, const char* value);         // set a debug variable
extern "C" const char DAT_00747E84[];   // "gAIStopFallOnSeaLevel"
extern "C" bool DAT_007CF611;           // the flag (starts true)
extern "C" bool DAT_00825B74;           // registered yet

void CharacterObject::vfunc_09(const Class_Character_FrameTime& frameTime)
{
    Class_0043C710_and_0043C730 heap(10);
    if (m_Engine) {
        m_Engine->sub_00408940(frameTime);
        m_WeaponState.sub_0058E740();
        void* pose = m_Engine->sub_004021A0();
        const math::Vector& position = m_Engine->GetPosition();
        SetPosition(position);
        const math::Vector& direction = m_Engine->GetDirection();
        GameObject::sub_00442160(direction);
    }
    if (!DAT_00825B74) {
        DAT_00825B74 = true;
        const char* previous = sub_00491F50(DAT_00747E84);
        sub_00491A10(DAT_00747E84, 4, &DAT_007CF611);
        if (previous && *previous) {
            sub_00491910(DAT_00747E84, previous);
        }
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_29 (0x005741C0, 43 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005741C0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005741C0.cpp --va 0x005741C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@CharacterObject@@|vfunc_29@CharacterObject@' --size 43

// unit: byte twin of xb 0x00165770 (CharacterObject::vfunc_29): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_29 (0x00165770, 43 bytes)

struct Object {
    int sub_00402E60(int);
};

struct Unk_005741C0_2 {
    int unk00; /* off 0x0 */
    int unk04; /* off 0x4 */
    int unk08; /* off 0x8 */
};

class CharacterObject {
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
    char m_pad70[0x13C];
    int m_Field1AC; // +0x1AC
};

void CharacterObject::vfunc_29(int a1) {
    Unk_005741C0_2 *ptr = (Unk_005741C0_2 *)a1;

    m_Field64 = ptr->unk00;
    m_Field68 = ptr->unk04;
    m_Field6C = ptr->unk08;
    if (m_Field1AC) {
        ((Object *)m_Field1AC)->sub_00402E60(a1);
        return;
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_30 (0x005741F0, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005741F0.cpp --va 0x005741F0 --bin pc --match 'vfunc_30@CharacterObject@@|vfunc_30@CharacterObject@'
// bin: pc
// va: 0x005741F0
// unit: byte twin of xb 0x001657A0 (CharacterObject::vfunc_30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_30 (0x001657A0, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field1AC
{
    void sub_004049E0(int);
};

struct Field1B0
{
    void sub_00570890(int);
};

extern "C" void __stdcall sub_00442160(int);

class CharacterObject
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
    char m_pad04[0x50];
    int m_Field54; // +0x54
    char m_pad58[0x154];
    Field1AC* m_Field1AC; // +0x1AC
    Field1B0 m_Field1B0; // +0x1B0
};

void CharacterObject::vfunc_30(int a1)
{
    sub_00442160(a1);
    if (m_Field1AC) {
        m_Field1AC->sub_004049E0((int)(&m_Field54));
    }
    m_Field1B0.sub_00570890(a1);
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_35 (0x00575A60, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies the vector stored under a fixed id into the given output and returns that output.
// ============================================================================
// bin: pc
// va: 0x00575A60
// what: Copies the vector stored under a fixed id into the given output and returns that output.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00575A60.cpp --va 0x00575A60 --bin pc --match 'sub_00575A60'
// origin-what: Copies the three-number vector 0x162600 gives for the given id (by value) into the object it is given and returns that object.
// origin-how: twin
// unit: byte twin of xb 0x001669F0 (xb_001669F0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

struct Vector_00575A60
{
    float x;
    float y;
    float z;
};

extern "C" Vector_00575A60* __stdcall sub_00572480(int id);

// Returns the vector with the given id copied into the one given.
extern "C" Vector_00575A60* __stdcall sub_00575A60(Vector_00575A60* out)
{
    Vector_00575A60* in = sub_00572480(0xd);
    *out = *in;
    return out;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_37 (0x00575A90, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: CharacterObject: false for the object in 0x48A9D8 or when slot 54 says yes for it or for the object 0x166CE0 gives; otherwise true.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00575A90.cpp --va 0x00575A90 --bin pc --match 'vfunc_37@CharacterObject@'
// bin: pc
// va: 0x00575A90
// what: CharacterObject: false for the object in 0x48A9D8 or when slot 54 says yes for it or for the object 0x166CE0 gives; otherwise true.
// how: twin
// unit: byte twin of xb 0x001671D0 (xb_001671D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class CharacterObject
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
    virtual bool vfunc_37();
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
    virtual bool vfunc_54();
    CharacterObject* sub_005755D0();
};

extern "C" CharacterObject* DAT_00825A78;

bool CharacterObject::vfunc_37()
{
    if (DAT_00825A78 && this == DAT_00825A78) {
        return false;
    }
    if (vfunc_54()) {
        return false;
    }
    CharacterObject* other = sub_005755D0();
    if (other && other->vfunc_54()) {
        return false;
    }
    return true;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_38 (0x00575AD0, 141 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably applies a timed update: above a threshold it runs a follow-up, otherwise refreshes the linked resource.
// ============================================================================
// bin: pc
// va: 0x00575AD0
// what: Probably applies a timed update: above a threshold it runs a follow-up, otherwise refreshes the linked resource.
// how: read
// tool: claude-haiku
extern "C" float DAT_0072F994;
extern "C" void* __cdecl sub_00443A00(int);

class Res {
public:
    void sub_00444DE0();
};

class Sub {
public:
    virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4();
    virtual int v5(); virtual int v6(); virtual int v7(); virtual int v8(); virtual int v9();
    virtual int v10(); virtual int v11(); virtual int v12(); virtual int v13(); virtual int v14();
    virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19();
    virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23(); virtual int v24();
    virtual int v25(); virtual int v26(); virtual int v27(); virtual int v28(); virtual int v29();
    virtual int v30(); virtual int v31(); virtual int v32(); virtual int v33(); virtual int v34();
    virtual int v35(); virtual int v36(); virtual int v37(); virtual int v38(); virtual int v39();
    virtual int v40(); virtual int v41(); virtual int v42(); virtual int v43(); virtual int v44();
    virtual int v45(); virtual int v46(); virtual int v47(); virtual int v48(); virtual int v49();
    virtual int v50(); virtual int v51(); virtual int v52(); virtual int v53(); virtual int v54();
    virtual int v55(); virtual int v56(); virtual int v57(); virtual int v58(); virtual int v59();
    virtual int v60(); virtual int v61(); virtual int v62(); virtual int v63(); virtual int v64();
    virtual int v65(); virtual int v66(); virtual int v67(); virtual int v68(); virtual int v69();
    virtual int v70(); virtual int v71(); virtual int v72(); virtual int v73(); virtual int v74();
    virtual int v75(); virtual int v76(); virtual int v77();
    virtual bool v78();
    Res* sub_0060E630();
};

class Inner {
public:
    Sub* sub_0058BA40();
};

class Class_00575AD0 {
public:
    void sub_00575AD0(float arg0);
    virtual int v0(); virtual int v1(); virtual int v2(); virtual int v3(); virtual int v4();
    virtual int v5(); virtual int v6(); virtual int v7(); virtual int v8(); virtual int v9();
    virtual int v10(); virtual int v11(); virtual int v12(); virtual int v13(); virtual int v14();
    virtual int v15(); virtual int v16(); virtual int v17(); virtual int v18(); virtual int v19();
    virtual int v20(); virtual int v21(); virtual int v22(); virtual int v23(); virtual int v24();
    virtual int v25(); virtual int v26(); virtual int v27(); virtual int v28(); virtual int v29();
    virtual int v30(); virtual int v31(); virtual int v32(); virtual int v33(); virtual int v34();
    virtual int v35(); virtual int v36(); virtual int v37(); virtual int v38(); virtual int v39();
    virtual int v40(); virtual int v41(); virtual int v42(); virtual int v43(); virtual int v44();
    virtual int v45(); virtual int v46(); virtual int v47(); virtual int v48();
    virtual void v49(float arg0, int arg1, int arg2);
    virtual bool v50();
    char pad_04[0x2A8]; /* off 0x4 */
    Inner unk2AC;       /* off 0x2AC */
    char pad_2AD[0xCB]; /* off 0x2AD */
    int unk378;         /* off 0x378 */
};

void Class_00575AD0::sub_00575AD0(float arg0) {
    if (arg0 > DAT_0072F994) {
        if (v50()) return;
        v49(arg0, 1, 0);
        return;
    }
    Res* res = (Res*)sub_00443A00(unk378);
    if (!res) {
        Inner* ptr = &unk2AC;
        Sub* sub = ptr->sub_0058BA40();
        if (sub && sub->v78()) {
            res = sub->sub_0060E630();
        }
    }
    if (res) {
        res->sub_00444DE0();
    } else {
        ((Res*)this)->sub_00444DE0();
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_47 (0x00575B60, 86 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00575B60
// what: How long a character has not been seen: its vehicle's (or its mounted gun's vehicle's) time when it
// what: has one, otherwise the usual GameSimObject time.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

class GameSimObject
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
    virtual bool IsAsleep();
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
    virtual float vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49(float ms, bool forRemoval = false, bool onlyThisOne = true);
    virtual bool IsFadingForDelete();
    virtual void SetFadingForDelete(bool on);
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual bool IsMissionCritical();
    float sub_00442DC0();           // the base version of slot 47
    void sub_00442E70(float ms, bool forRemoval = false, bool onlyThisOne = true);   // the base version of slot 49
};

class Class_Character_Weapon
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
    virtual bool IsMounted();
};

class Class_Character_MountedGun : public Class_Character_Weapon
{
public:
    GameSimObject* sub_0060E630();  // its vehicle
};

class Class_Character_WeaponState
{
public:
    Class_Character_Weapon* sub_0058BA40() const;     // the held weapon
};

// A script object kept by its handle.
template <class T> struct Class_Character_Handle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class CharacterObject : public GameSimObject
{
public:
    float vfunc_47();
    void vfunc_49(float ms, bool forRemoval = false, bool onlyThisOne = true);
    GameSimObject* GetVehicle() const
    {
        GameSimObject* vehicle = m_Vehicle.Get();
        if (vehicle) {
            return vehicle;
        }
        Class_Character_Weapon* weapon = m_WeaponState.sub_0058BA40();
        if (weapon && weapon->IsMounted()) {
            Class_Character_MountedGun* gun = static_cast<Class_Character_MountedGun*>(weapon);
            if (gun) {
                return gun->sub_0060E630();
            }
        }
        return 0;
    }
    char m_Pad04[0x2A8];
    Class_Character_WeaponState m_WeaponState;          // +0x2AC
    char m_Pad2AD[0xCB];
    Class_Character_Handle<GameSimObject> m_Vehicle;    // +0x378: the vehicle ridden
};

float CharacterObject::vfunc_47()
{
    GameSimObject* vehicle = GetVehicle();
    if (vehicle) {
        return vehicle->vfunc_47();
    }
    return GameSimObject::sub_00442DC0();
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_59 (0x00575D70, 95 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00575D70
// what: The character's spawn usage bits (+0x98), together with those of the vehicle it rides, if any.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

class GameSimObject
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
    virtual unsigned char vfunc_59() const;
    char m_Pad04[0x94];
    unsigned char m_SpawnUsage;     // +0x98
};

class Class_Character_Weapon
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
    virtual bool IsMounted();
};

class Class_Character_MountedGun : public Class_Character_Weapon
{
public:
    GameSimObject* sub_0060E630();  // its vehicle
};

class Class_Character_WeaponState
{
public:
    Class_Character_Weapon* sub_0058BA40() const;     // the held weapon
};

template <class T> struct Class_Character_Handle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class CharacterObject : public GameSimObject
{
public:
    unsigned char vfunc_59() const;
    GameSimObject* GetVehicle() const
    {
        GameSimObject* vehicle = m_Vehicle.Get();
        if (vehicle) {
            return vehicle;
        }
        Class_Character_Weapon* weapon = m_WeaponState.sub_0058BA40();
        if (weapon && weapon->IsMounted()) {
            Class_Character_MountedGun* gun = static_cast<Class_Character_MountedGun*>(weapon);
            if (gun) {
                return gun->sub_0060E630();
            }
        }
        return 0;
    }
    char m_Pad9C[0x210];
    Class_Character_WeaponState m_WeaponState;          // +0x2AC
    char m_Pad2AD[0xCB];
    Class_Character_Handle<GameSimObject> m_Vehicle;    // +0x378: the vehicle ridden
};

unsigned char CharacterObject::vfunc_59() const
{
    GameSimObject* vehicle = GetVehicle();
    if (vehicle) {
        return m_SpawnUsage | vehicle->vfunc_59();
    }
    return m_SpawnUsage;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_49 (0x005762A0, 138 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005762A0
// what: Fades a character out over the time given, notes whether it is for removal and, unless only this one
// what: is asked for, fades out the vehicle it rides too when that is not already fading for removal.
// tool: Claude Opus 5.5
// Written from SPEC-021 (docs/cleanroom) and the game's own code.

extern "C" void* __cdecl sub_00443A00(unsigned int handle);     // LookUpHandle

class GameSimObject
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
    virtual bool IsAsleep();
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
    virtual float vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49(float ms, bool forRemoval = false, bool onlyThisOne = true);
    virtual bool IsFadingForDelete();
    virtual void SetFadingForDelete(bool on);
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual bool IsMissionCritical();
    float sub_00442DC0();           // the base version of slot 47
    void sub_00442E70(float ms, bool forRemoval = false, bool onlyThisOne = true);   // the base version of slot 49
};

class Class_Character_Weapon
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
    virtual bool IsMounted();
};

class Class_Character_MountedGun : public Class_Character_Weapon
{
public:
    GameSimObject* sub_0060E630();  // its vehicle
};

class Class_Character_WeaponState
{
public:
    Class_Character_Weapon* sub_0058BA40() const;     // the held weapon
};

// A script object kept by its handle.
template <class T> struct Class_Character_Handle
{
    T* Get() const { return (T*)sub_00443A00(m_Handle); }
    unsigned int m_Handle;
};

class CharacterObject : public GameSimObject
{
public:
    float vfunc_47();
    void vfunc_49(float ms, bool forRemoval = false, bool onlyThisOne = true);
    GameSimObject* GetVehicle() const
    {
        GameSimObject* vehicle = m_Vehicle.Get();
        if (vehicle) {
            return vehicle;
        }
        Class_Character_Weapon* weapon = m_WeaponState.sub_0058BA40();
        if (weapon && weapon->IsMounted()) {
            Class_Character_MountedGun* gun = static_cast<Class_Character_MountedGun*>(weapon);
            if (gun) {
                return gun->sub_0060E630();
            }
        }
        return 0;
    }
    char m_Pad04[0x2A8];
    Class_Character_WeaponState m_WeaponState;          // +0x2AC
    char m_Pad2AD[0xCB];
    Class_Character_Handle<GameSimObject> m_Vehicle;    // +0x378: the vehicle ridden
};

void CharacterObject::vfunc_49(float ms, bool forRemoval, bool onlyThisOne)
{
    GameSimObject::sub_00442E70(ms);
    SetFadingForDelete(forRemoval);
    if (!onlyThisOne) {
        GameSimObject* vehicle = GetVehicle();
        if (vehicle && !vehicle->IsFadingForDelete()) {
            vehicle->vfunc_49(ms, forRemoval);
        }
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_04 (0x005766C0, 331 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005766C0
// verify: --match '?sub_004430D0@CharacterObject@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// what: A character's apply changes: after the base's, when it is first set up and it is the main character,
// what: it gets its context object, becomes the main-character pointer, is streamed around, and takes its maximum health.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

unsigned int __cdecl sub_006DC230(const char* text, int a2 = 0);     // make a key from a text
void __cdecl sub_004B4FD0(unsigned int id);      // the streamer's "push object of interest"

class Class_0043C710_and_0043C730
{
public:
    Class_0043C710_and_0043C730(int heap);
    ~Class_0043C710_and_0043C730();
    int m_Field00;
};

class DataBroker
{
public:
    static DataBroker* __cdecl sub_00430570();          // the instance
    float sub_00430590(int key, int a2 = 0);            // get as float
};

class GameSimObject
{
public:
    virtual ~GameSimObject();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void sub_004430D0(bool onInit);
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
    virtual void SetSpawnUsage(int usage);
    unsigned int GetKey() const { return m_Key; }
    unsigned int GetId() const { return m_Id; }
    char m_Pad04[8];
    unsigned int m_Key;     // +0x0C: the name key
    unsigned int m_Id;      // +0x10
};

GameSimObject* __cdecl FindObject(const char* name, int a2 = 0);

class InventoryOwner : public GameSimObject
{
public:
};

class CharacterObject;

// The character's context object (0x68 bytes); its constructor takes the character.
class Class_0056FDF0
{
public:
    Class_0056FDF0(CharacterObject* character);
    char m_pad00[0x68];
};

extern "C" CharacterObject* DAT_00825A78;   // the main character

class CharacterObject : public InventoryOwner
{
public:
    virtual void sub_004430D0(bool onInit);
    void HealthChanged();
    static CharacterObject* LookUpMainCharacter() { return static_cast<CharacterObject*>(FindObject("MainCharacter")); }
    char m_Pad14[0xE4];
    Class_0056FDF0* m_Context;      // +0xF8
    char m_PadFC[0x60];
    int m_Health;                   // +0x15C
    int m_MaxHealth;                // +0x160
};

void CharacterObject::sub_004430D0(bool onInit)
{
    static const unsigned int mainCharacterKey = sub_006DC230("MainCharacter");
    Class_0043C710_and_0043C730 heap(10);
    GameSimObject::sub_004430D0(onInit);
    if (!onInit) {
        return;
    }
    if (mainCharacterKey == GetKey()) {
        if (m_Context == 0) {
            m_Context = new Class_0056FDF0(this);
        }
        if (!DAT_00825A78) {
            DAT_00825A78 = LookUpMainCharacter();
        }
        sub_004B4FD0(GetId());
        SetSpawnUsage(0x40);
        m_MaxHealth = static_cast<int>(DataBroker::sub_00430570()->sub_00430590(0x26));
        HealthChanged();
    }
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_01 (0x00577F00, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterObject::vfunc_01 (0x00577F00, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00576160(void);
extern "C" void __cdecl sub_0043CE70(int);

class CharacterObject
{
public:
    virtual void vfunc_00();
    virtual CharacterObject* vfunc_01(int a1);
};

CharacterObject* CharacterObject::vfunc_01(int a1)
{
    sub_00576160();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_13 (0x00577F20, 575 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00577F20
// verify: --match '?sub_00577F20@CharacterObject@@'
// what: A character's initialise: unless dead, a non-player character gets its AI behaviour, task group and
// what: attackers set (the player only an attackers set and a place in the character list); every character gets a weapon inventory set.
// tool: Claude Opus 5.5
// Written from SPEC-024 (docs/cleanroom) and the game's own code.

class Class_0043C710_and_0043C730
{
public:
    Class_0043C710_and_0043C730(int heap);
    ~Class_0043C710_and_0043C730();
    int m_Field00;
};

class ScriptObject
{
public:
    virtual ~ScriptObject();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    void sub_004453D0(const char* field, int index, const char* value);      // set a text field
    bool sub_004454A0(const char* field, int index, ScriptObject* object);   // set an object field
    unsigned int GetId() const { return m_Id; }
    char m_Pad04[0xC];
    unsigned int m_Id;      // +0x10
};

// A class's representation object: its slot 1 makes an object of the class.
class Class_ScriptClassRep
{
public:
    virtual void vfunc_00();
    virtual ScriptObject* vfunc_01();
};

class GameGroup : public ScriptObject
{
public:
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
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
    virtual void vfunc_29(ScriptObject* object);
    static Class_ScriptClassRep* GetClassRep() { return &DAT_0080EFC0; }
    static Class_ScriptClassRep DAT_0080EFC0;
};

class GameSet : public ScriptObject
{
public:
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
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
    virtual void vfunc_29(ScriptObject* object);
    static Class_ScriptClassRep* GetClassRep() { return &DAT_0080F09C; }
    static Class_ScriptClassRep DAT_0080F09C;
};

class CharacterObject;

class AIBehavior : public ScriptObject
{
public:
    void sub_004FA770(CharacterObject* character);      // set the owner character
    static Class_ScriptClassRep* GetClassRep() { return &DAT_00823BA4; }
    static Class_ScriptClassRep DAT_00823BA4;
    char m_Pad14[0x14];
    unsigned int m_CharacterId;     // +0x28
};

// Makes a script object of a class, names it and initialises it.
template <class T>
inline T* CreateScriptObject(void* parent, const char* name)
{
    T* object = static_cast<T*>(T::GetClassRep()->vfunc_01());
    object->sub_004453D0("name", 0, name);
    object->vfunc_07();
    return object;
}

// A script-object pointer kept as a static (two words).
struct Class_004BF5D0
{
    ScriptObject* sub_004BF5D0(int id);
    ScriptObject* Get() { return sub_004BF5D0(m_Id); }
    unsigned int m_Handle;
    int m_Id;
};

// A script-object pointer.
class Class_004BF5B0
{
public:
    void sub_004BF5B0(ScriptObject* object);
    Class_004BF5B0& operator=(ScriptObject* object) { sub_004BF5B0(object); return *this; }
    int m_Field00;
};

class CVManager
{
public:
    static CVManager* GetInstance() { return DAT_00822AF8; }
    static CVManager* DAT_00822AF8;
    char m_Pad00[0x40];
    GameSet* m_Characters;      // +0x40
};

extern "C" CharacterObject* DAT_00825A78;   // the main character

class CharacterObject : public ScriptObject
{
public:
    void sub_00577F20();
    void sub_00573FD0(unsigned int behaviourId);        // set the AI behaviour by id
    void sub_00577040(int alert, int a2 = 0);           // set the alert status
    void sub_00574020(ScriptObject* set)
    {
        if (!set) {
            m_Attackers = 0;
            return;
        }
        m_Attackers = dynamic_cast<GameSet*>(set);
    }
    bool IsMainCharacter() const { return DAT_00825A78 && this == DAT_00825A78; }
    int GetHealth() const { return m_Health; }
    static GameGroup* GetBehaviourGroup() { return static_cast<GameGroup*>(DAT_00825B24.Get()); }
    static GameGroup* GetInventoryGroup() { return static_cast<GameGroup*>(DAT_00825B2C.Get()); }
    static GameGroup* GetCleanupGroup() { return static_cast<GameGroup*>(DAT_00825B34.Get()); }
    static Class_004BF5D0 DAT_00825B24;
    static Class_004BF5D0 DAT_00825B2C;
    static Class_004BF5D0 DAT_00825B34;
    char m_Pad14[0x98];
    int m_Alert;                    // +0xAC: 0 dead
    char m_PadB0[0x28];
    unsigned int m_BehaviourId;     // +0xD8
    unsigned int m_TaskGroupId;     // +0xDC
    char m_PadE0[4];
    Class_004BF5B0 m_Attackers;     // +0xE4
    char m_PadE8[0x18];
    int m_DialogueCount;            // +0x100
    char m_Pad104[0x58];
    int m_Health;                   // +0x15C
    char m_Pad160[0x14C];
    unsigned int m_WeaponInventoryId;   // +0x2AC
    char m_Pad2B0[0x174];
    unsigned char m_Bit0 : 1;           // +0x424
    unsigned char m_CutSceneCharacter : 1;
};

void CharacterObject::sub_00577F20()
{
    AIBehavior* behaviour;
    GameSet* attackers;
    GameGroup* behaviourGroup;
    GameGroup* taskList;
    GameSet* weaponInventory;
    m_DialogueCount = 0;
    Class_0043C710_and_0043C730 heap(9);
    if (GetHealth() > 0) {
        if (!IsMainCharacter()) {
            if (!m_CutSceneCharacter) {
                behaviourGroup = GetBehaviourGroup();
                behaviour = CreateScriptObject<AIBehavior>(0, "AI behavior");
                m_BehaviourId = behaviour->GetId();
                sub_00573FD0(m_BehaviourId);
                behaviour->m_CharacterId = GetId();
                behaviour->sub_004FA770(this);
                behaviourGroup->vfunc_29(behaviour);
                taskList = CreateScriptObject<GameGroup>(0, "AI task group");
                m_TaskGroupId = taskList->GetId();
                behaviourGroup->vfunc_29(taskList);
                attackers = CreateScriptObject<GameSet>(0, "NPCAttackers");
                behaviourGroup->vfunc_29(attackers);
                sub_00574020(attackers);
                if (m_Alert == 0) {
                    sub_00577040(2);
                }
            }
        } else {
            attackers = CreateScriptObject<GameSet>(0, "NPCAttackers");
            GetCleanupGroup()->vfunc_29(attackers);
            sub_00574020(attackers);
            CVManager::GetInstance()->m_Characters->vfunc_29(this);
        }
    }
    weaponInventory = CreateScriptObject<GameSet>(0, "WeaponInventorySet");
    m_WeaponInventoryId = weaponInventory->GetId();
    weaponInventory->sub_004454A0("character", 0, this);
    GetInventoryGroup()->vfunc_29(weaponInventory);
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_67 (0x00579B50, 622 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Clears an actor's active state, updates its group and parent links, and replaces its delayed follow-up command.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00579B50.cpp --va 0x00579B50 --bin pc --match sub_00579B50@Actor
// bin: pc
// what: Clears an actor's active state, updates its group and parent links, and replaces its delayed follow-up command.
// va: 0x00579B50
// tool: gpt-6.1-sol
// how: read

struct Actor;
struct Key8{int words[2];Key8*sub_0043FEE0(const char*);};
struct Key4{int value;Key4*sub_004182B0(const char*);};
struct Counter{void sub_004305A0(int);};
struct Group{void sub_0053AF60(Actor*);};
struct Manager{void sub_00515230(Actor*);};
struct Container{Actor*sub_00637370(int);};
struct Inventory{Actor*sub_0058BA40();};
struct Actor{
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
virtual void v49();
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
virtual void v66();
virtual void v67();
virtual void v68();
virtual void v69();
virtual void v70();
virtual void detach();
virtual void v72();
virtual void v73();
virtual void v74();
virtual void v75();
virtual void v76();
virtual void v77();
virtual bool isSpecial();
 template<class T>T& field(int offset){return *(T*)((char*)this+offset);}
 void sub_00574640();void sub_00572560();void sub_00444DE0();void sub_00577040(int,bool);
 Actor*sub_0060E630();Container*sub_00636650();bool sub_004444E0(int);int sub_0060D710();
 int sub_00443F50(int,const char*,int,int,int,int,int,int);
 void sub_00579B50(int,int);
 __forceinline Actor* ParentCandidate();
};
extern "C" {
extern Actor*DAT_00825A78;
extern const char DAT_007481C0[],DAT_007B8CBC[],DAT_007B8C70[],DAT_00740B88[],DAT_0073B0B0[],DAT_00745920[],DAT_007481B4[],DAT_00748198[],DAT_0073A450[],DAT_007C8C44[],DAT_00748188[];
extern int (__cdecl *DAT_0072F244)(const char*,const char*);
void sub_00487ED0(const char*,int);
void*sub_00443A30(int,int);
Actor*sub_007027CC(void*,int,const char*,const char*,int);
bool sub_0063F050();
int sub_0049BE20(const char*);
void sub_004A45C0(Key8*,Key4*,int,int,int,int);
Counter*sub_00430570();
Actor*sub_00443A00(int);
Group* __stdcall sub_00537C90(unsigned);
void sub_004A2240(int);
Manager*sub_00514FC0();
void sub_00492520(Actor*,int,const char*);
void sub_00489820(int);
}
__forceinline Actor* Actor::ParentCandidate() {
 Actor*p=sub_00443A00(field<int>(0x378));
 if(p) return p;
 Actor*q=((Inventory*)((char*)this+0x2ac))->sub_0058BA40();
 if(!q || !q->isSpecial())return 0;
 return q->sub_0060E630();
}
void Actor::sub_00579B50(int source,int unused) {
 if(DAT_00825A78 && this==DAT_00825A78) {
  sub_00574640();
  sub_00487ED0(DAT_007481C0,1);
  void *base=sub_00443A30(source,0);
  Actor *other=sub_007027CC(base,0,DAT_007B8C70,DAT_007B8CBC,0);
  if(sub_0063F050() || (other && other->field<const char*>(8) && DAT_0072F244(DAT_00740B88,other->field<const char*>(8))==0)) {
   Key8 key;key.sub_0043FEE0(DAT_0073B0B0);
   Key4 name;
   sub_004A45C0(&key,name.sub_004182B0(DAT_007481B4),sub_0049BE20(DAT_00745920),0,0,1);
  }
  sub_00430570()->sub_004305A0(100);
 } else {
  Actor *r=sub_00443A00(field<int>(0xe8));
  if(r) {
   unsigned short group=r->field<unsigned short>(0x4d8);
   if(group!=0xffff) sub_00537C90(group)->sub_0053AF60(this);
   else sub_00572560();
  }
  if(field<unsigned char>(0x166)) sub_004A2240(field<Actor*>(0x1ac)->field<int>(0x174));
  else sub_00574640();
  sub_00487ED0(DAT_00748198,1);
  sub_00514FC0()->sub_00515230(this);
  r=sub_00443A00(field<int>(0x408));
  if(r)r->sub_00444DE0();
 }
 sub_00577040(0,false);
 Actor *r=ParentCandidate();
 if(r) {
  Actor *parent=r->sub_00636650()?r->sub_00636650()->sub_00637370(0):0;
  if(parent==this) {
   if(r->sub_004444E0(25))sub_00492520(r,1,DAT_0073A450);
   else r->detach();
  }
 }
 int delay=2000;
 void *base=sub_00443A30(unused,0);
 Actor *a=sub_007027CC(base,0,DAT_007B8C70,DAT_007C8C44,0);
 if(a&&a->sub_0060D710()==5)delay=5000;
 if(field<int>(0x18c))sub_00489820(field<int>(0x18c));
 field<int>(0x18c)=sub_00443F50(delay,DAT_00748188,0,0,0,0,0,0);
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_64 (0x0057ACA0, 73 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0057ACA0.cpp --va 0x0057ACA0 --bin pc --match 'vfunc_64@CharacterObject@@|vfunc_64@CharacterObject@'
// bin: pc
// va: 0x0057ACA0
// unit: byte twin of xb 0x0016C6C0 (CharacterObject::vfunc_64): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CharacterObject::vfunc_64 (0x0016C6C0, 73 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E1BB0(...);

class CharacterObject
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
    virtual void vfunc_64(int a1, int a2);
    void sub_00574AB0(int);
    void sub_00574BA0();
    void sub_00576EE0();
    void sub_00578650(int, int);
    char m_pad04[0x1AC];
    int m_Field1B0; // +0x1B0
};

void CharacterObject::vfunc_64(int a1, int a2)
{
    if (&m_Field1B0) {
        sub_005E1BB0(11);
        sub_00578650(a1, a2);
        sub_005E1BB0();
        sub_00574AB0(a1);
        sub_00574BA0();
    }
    sub_00576EE0();
}

// ============================================================================
// [VERIFIED] CharacterObject::vfunc_08 (0x0057BFC0, 291 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0057BFC0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0057BFC0.cpp --va 0x0057BFC0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@CharacterObject@@|vfunc_08@CharacterObject@' --size 291

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// CharacterObject::vfunc_08 (PC 0x0057BFC0, 291 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.
// Note: it has a C++ exception frame for 1 object(s) with destructors (reports/eh_frames_pc.json).

struct Object {
    int sub_0052C360();
    void sub_0052C390(int);
};

struct Unk_0057BFC0 {
    char pad_00[0xC]; /* off 0x0 */
    float unk0C;      /* off 0xC */
};

struct Unk_0057BFC0_2 {
    char pad_00[0x2C]; /* off 0x0 */
    int unk2C;         /* off 0x2C */
};

struct Unk_0057BFC0_3 {
    char pad_00[4];   /* off 0x0 */
    char unk04[0x2C]; /* off 0x4 */
    Object unk30;     /* off 0x30 */
    char pad_31[3];   /* off 0x31 */
    int unk34;        /* off 0x34 */
};

// ScopedHeap, written under the name that carries its destructor's address
class Class_0043C730 {
  public:
    Class_0043C730(int a1) {
        sub_0043C710(a1);
    }
    void sub_0043C710(int);
    ~Class_0043C730();
    char m_pad00[0x4];
};

extern "C" int DAT_0080AC04;
extern "C" int DAT_00825A78;
int __cdecl sub_00576DB0(void);

class CharacterObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int a1);
    void sub_00571F50(int);
    void sub_00576400(int);
    void sub_00577040(int, int);
    void sub_0057AB60(int);
    void sub_0057BBF0();
    char m_pad04[0xC];
    int m_Field10; // +0x10
    char m_pad14[0xF8];
    float m_Field10C; // +0x10C
    char m_pad110[0x1];
    unsigned char m_Field111; // +0x111
    char m_pad112[0x82];
    int m_Field194; // +0x194
    char m_pad198[0x21C];
    unsigned char m_Field3B4; // +0x3B4
    unsigned char m_Field3B5; // +0x3B5
    unsigned char m_Field3B6; // +0x3B6
    char m_pad3B7[0x1];
    int m_Field3B8; // +0x3B8
    int m_Field3BC; // +0x3BC
};

void CharacterObject::vfunc_08(int arg0) {
    int ptr, value, value2, value3, value4;

    if (m_Field111) {
        m_Field10C = ((Unk_0057BFC0 *)arg0)->unk0C + m_Field10C;
    }
    if (m_Field3B4 || m_Field3B5) {
        sub_0057BBF0();
    }
    value = ((Unk_0057BFC0_2 *)DAT_0080AC04)->unk2C;
    if (m_Field3B6 && value >= m_Field3BC) {
        sub_00577040(m_Field3B8, 0);
    }
    ptr = sub_00576DB0();
    value2 = ((Unk_0057BFC0_3 *)ptr)->unk34;
    if ((unsigned int)((Unk_0057BFC0_3 *)ptr)->unk34 > (unsigned int)0 && value2 == m_Field10) {
        value3 = ((Unk_0057BFC0_2 *)DAT_0080AC04)->unk2C;
        Object *ptr2 = &((Unk_0057BFC0_3 *)ptr)->unk30;
        if (value3 >= ptr2->sub_0052C360()) {
            sub_00571F50((int)((Unk_0057BFC0_3 *)ptr)->unk04);
            ptr2->sub_0052C390(0);
            ((Unk_0057BFC0_3 *)ptr)->unk34 = 0;
        }
    }
    Class_0043C730 local(10);
    ptr = 0;
    value4 = DAT_00825A78;
    if (DAT_00825A78 && (int)this == value4) {
        sub_0057AB60(arg0);
    } else {
        sub_00576400(arg0);
    }
    m_Field194 = ptr;
}

