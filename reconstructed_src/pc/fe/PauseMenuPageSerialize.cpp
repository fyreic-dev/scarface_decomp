// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageSerialize.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 9 functions matched (66.67%). NOT COMPLETE YET.
// The 3 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_00 (0x005E5640, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageSerialize::vfunc_00 (0x005E5640, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AB78[];

class PauseMenuPageSerialize
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageSerialize::vfunc_00()
{
    return DAT_0082AB78;
}

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_45 (0x005E5650, 92 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E5650
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005E5650 (PC 0x005E5650, 92 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00485130();
    void sub_005DA7F0(int);
    void sub_005DACC0(int);
};

extern "C" int __cdecl sub_00484EA0(void);
extern "C" int __cdecl sub_005D9BA0(void);
extern "C" bool __stdcall sub_005E1CE0(int);

class Class_005E5650
{
public:
    bool sub_005E5650(int a1);
    char m_pad00[0x80];
    int m_Field80; // +0x80
    bool m_Field84; // +0x84
    char m_pad85[0x7];
    int m_Field8C; // +0x8C
};

bool Class_005E5650::sub_005E5650(int a1)
{
    if (sub_005E1CE0(a1)) {
        return true;
    }
    ((Object*)sub_00484EA0())->sub_00485130();
    m_Field84 = false;
    m_Field80 = 0;
    m_Field8C = -1;
    ((Object*)sub_005D9BA0())->sub_005DA7F0(0);
    ((Object*)sub_005D9BA0())->sub_005DACC0(1);
    return false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_59 (0x005E56B0, 54 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E56B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E56B0.cpp --va 0x005E56B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_59@PauseMenuPageSerialize@@|vfunc_59@PauseMenuPageSerialize@' --size 54

struct Unk_005E56B0 {
    char pad_00[0x60]; /* off 0x0 */
    int unk60;         /* off 0x60 */
};

struct Unk_005E56B0_2 {
    int sub_00485040(int);
};

extern "C" int DAT_0082A2A8;
extern "C" int __cdecl sub_00484EA0(void);

class PauseMenuPageSerialize {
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
    void sub_005E1D80();
};

void PauseMenuPageSerialize::vfunc_59() {
    Unk_005E56B0 *ptr = (Unk_005E56B0 *)DAT_0082A2A8;
    Unk_005E56B0_2 *obj = (Unk_005E56B0_2 *)sub_00484EA0();
    if (obj && (unsigned char)obj->sub_00485040(0)) {
        return;
    }
    if (ptr && (ptr->unk60 & 8)) {
        return;
    }
    sub_005E1D80();
}

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_60 (0x005E56F0, 54 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E56F0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E56F0.cpp --va 0x005E56F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_60@PauseMenuPageSerialize@@|vfunc_60@PauseMenuPageSerialize@' --size 54

struct Unk_005E56F0 {
    char pad_00[0x60]; /* off 0x0 */
    int unk60;         /* off 0x60 */
};

struct Unk_005E56F0_2 {
    int sub_00485040(int);
};

extern "C" int DAT_0082A2A8;
extern "C" int __cdecl sub_00484EA0(void);

class PauseMenuPageSerialize {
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
    void sub_005E1DD0();
};

void PauseMenuPageSerialize::vfunc_60() {
    Unk_005E56F0 *ptr = (Unk_005E56F0 *)DAT_0082A2A8;
    Unk_005E56F0_2 *obj = (Unk_005E56F0_2 *)sub_00484EA0();
    if (obj && (unsigned char)obj->sub_00485040(0)) {
        return;
    }
    if (ptr && (ptr->unk60 & 8)) {
        return;
    }
    sub_005E1DD0();
}

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_65 (0x005E5730, 35 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E5730
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E5730.cpp --va 0x005E5730 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_65@PauseMenuPageSerialize@@|vfunc_65@PauseMenuPageSerialize@' --size 35

// Same machine code as PauseMenuPageSerialize::vfunc_65 (0x001CD590), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageSerialize::vfunc_65 (0x005E5730, 35 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00485040(int);
};

extern "C" int __cdecl sub_00484EA0(void);

class PauseMenuPageSerialize {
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
    void sub_005E1E20();
};

void PauseMenuPageSerialize::vfunc_65() {
    int result;

    result = sub_00484EA0();
    if (result) {
        result = ((Object *)result)->sub_00485040(0);
        if ((unsigned char)result) {
            return;
        }
    }
    sub_005E1E20();
}

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_64 (0x005E5800, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Asks to confirm deleting the chosen save.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E5800.cpp --va 0x005E5800 --bin pc --match '?sub_005E5800@'
// bin: pc
// va: 0x005E5800
// what: Asks to confirm deleting the chosen save.
// how: clean room, written from docs/cleanroom/SPEC-048-pause-menu-pages-and-items.md section 10
// tool: claude-opus-5-5

class SystemDialogBox
{
public:
    void sub_005DAAE0(int a1, const char* text, int a3, int a4, int a5, int a6, int a7, int a8);  // OpenSystemDialog
};
SystemDialogBox* __cdecl sub_005D9BA0();

class Class_00401260
{
public:
    bool sub_00401260();
    char m_pad00[8];
    int m_Field08;      // +0x08
};

class Class_005E5800_Menu
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual Class_00401260* vfunc_07();
};

class PauseMenuPageSerialize
{
public:
    void sub_005E5800();
    char m_pad00[0x68];
    Class_005E5800_Menu* m_Menu;        // +0x68
    char m_pad6C[0x8C - 0x6C];
    int m_DeleteSlot;                   // +0x8C
};

void PauseMenuPageSerialize::sub_005E5800()
{
    if (!m_Menu)
        return;
    Class_00401260* item = m_Menu->vfunc_07();
    if (!item->sub_00401260())
        return;
    m_DeleteSlot = item->m_Field08;
    sub_005D9BA0()->sub_005DAAE0(0, "[SGM_DELETECONFIRM]", 1, 6, 0, 0, 0, 0);
}

