// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageSerialize.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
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
// [VERIFIED] PauseMenuPageSerialize::vfunc_63 (0x005E5760, 155 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: PauseMenuPageSerialize: when not blocked and the current item is ready, on save screen 11 with a used slot and neither block bit set, starts the save and sends
// ============================================================================
// bin: pc
// va: 0x005E5760
// what: PauseMenuPageSerialize: when not blocked and the current item is ready, on save screen 11 with a used slot and neither block bit set, starts the save and sends request 4 for the item's slot.
// tool: Claude Opus 5.5 (matching swarm)
// verify: --match vfunc_63@PauseMenuPageSerialize@

// PauseMenuPageSerialize::vfunc_63 (PC 0x005E5760, 155 bytes)

struct Item
{
    bool sub_00401260();
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

struct Field68
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06();
    virtual Item* vfunc_07();
};

struct Class_00484EA0
{
    void sub_00485790(int, int);
};

struct Class_004F1010
{
    void sub_004F0D30();
    char m_pad00[0x10];
    int m_Field10; // +0x10
};

struct Class_005E14B0
{
    char m_pad00[0xA0];
    bool m_FieldA0; // +0xA0
};

struct Class_0080AC04
{
    char m_pad00[0x44];
    unsigned char m_Field44; // +0x44
    char m_pad45[0x3];
    unsigned char m_Field48; // +0x48
};

struct Slot
{
    bool IsUsed() const { return m_Field00 == 1; }
    int m_Field00;
    int m_Field04;
    int m_Field08;
};

extern "C" Class_0080AC04* DAT_0080AC04;
Class_00484EA0* __cdecl sub_00484EA0(void);
bool __cdecl sub_004F06B0(void);
Class_004F1010* __cdecl sub_004F1010(void);
Class_005E14B0* __cdecl sub_005E14B0(void);

class PauseMenuPageSerialize
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15();
    virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19();
    virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23();
    virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27();
    virtual void vfunc_28(); virtual void vfunc_29(); virtual void vfunc_30(); virtual void vfunc_31();
    virtual void vfunc_32(); virtual void vfunc_33(); virtual void vfunc_34(); virtual void vfunc_35();
    virtual void vfunc_36(); virtual void vfunc_37(); virtual void vfunc_38(); virtual void vfunc_39();
    virtual void vfunc_40(); virtual void vfunc_41(); virtual void vfunc_42(); virtual void vfunc_43();
    virtual void vfunc_44(); virtual void vfunc_45(); virtual void vfunc_46(); virtual void vfunc_47();
    virtual void vfunc_48(); virtual void vfunc_49(); virtual void vfunc_50(); virtual void vfunc_51();
    virtual void vfunc_52(); virtual void vfunc_53(); virtual void vfunc_54(); virtual void vfunc_55();
    virtual void vfunc_56(); virtual void vfunc_57(); virtual void vfunc_58(); virtual void vfunc_59();
    virtual void vfunc_60(); virtual void vfunc_61(); virtual void vfunc_62();
    virtual void vfunc_63();
    char m_pad04[0x64];
    Field68* m_Field68; // +0x68
    char m_pad6C[0x10];
    Slot* m_Field7C; // +0x7C
};

void PauseMenuPageSerialize::vfunc_63()
{
    if (sub_004F06B0())
        return;
    if (sub_005E14B0()->m_FieldA0)
        return;
    if (!m_Field68)
        return;
    Item* item = m_Field68->vfunc_07();
    Class_00484EA0* manager = sub_00484EA0();
    bool ok = sub_004F1010()->m_Field10 == 11 ? (m_Field7C[item->m_Field08].m_Field00 == 1) : false;
    ok = ok && !(DAT_0080AC04->m_Field48 & 0x40) && !(DAT_0080AC04->m_Field44 & 0x40);
    if (item->sub_00401260() && ok) {
        sub_004F1010()->sub_004F0D30();
        manager->sub_00485790(4, item->m_Field08);
    }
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

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_44 (0x005E5990, 503 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates a four-row save-related pause menu, records manager state, opens a system dialog, and resets its operation flags.
// ============================================================================
// bin: pc
// va: 0x005E5990
// what: Creates a four-row save-related pause menu, records manager state, opens a system dialog, and resets its operation flags.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007393e4[];
extern "C" char DAT_0075955c[];
extern "C" char DAT_007595e8[];
extern "C" char DAT_007595d4[];
extern "C" char DAT_007595c4[];
extern "C" char DAT_007595b0[];
extern "C" char DAT_007595a4[];
extern "C" char DAT_00759590[];
extern "C" char DAT_0073940c[];
extern "C" unsigned char DAT_00822c14;

struct Mgr4F { void sub_004F0D30(); };
struct Node;
struct List {
 void sub_005C50B0(Node*);
 Node* sub_0058E810(void*);
 void sub_005C5ED0();
};
struct Node {
 char pad[20]; List list;
 Node* sub_005C60A0(void*);
 Node* sub_005E5960(void*,void*,void*);
 Node* sub_005E1ED0(int);
 void sub_005C51E0(Node*);
 void sub_005C4980();
 void sub_005C5320();
};
struct Manager {
 char pad[128]; bool state;
 int sub_00485100();
 bool sub_004850B0();
};
struct SystemDialogBox {
 void OpenSystemDialog(int,const char*,int,int,int,int,int,int);
 void sub_005D9E90(float);
};
extern "C" Mgr4F* sub_004F1010();
extern "C" void* sub_0043CC30(const char*);
extern "C" Node* sub_0043CE20(unsigned,void*);
extern "C" const char* sub_004C0D70(const char*,...);
extern "C" void* sub_00438F20(const char*);
extern "C" Manager* sub_00484EA0();
extern "C" SystemDialogBox* sub_005D9BA0();
struct Con { static int evaluate(const char*,int,int,int,int); };
struct V {
#define F(n) virtual void f##n();
 F(0) F(1) F(2) F(3) F(4) F(5) F(6) F(7) F(8) F(9)
 F(10) F(11) F(12) F(13) F(14) F(15) F(16) F(17) F(18) F(19)
 F(20) F(21) F(22) F(23) F(24) F(25) F(26) F(27) F(28) F(29)
 F(30) F(31) F(32) F(33) F(34) F(35) F(36) F(37) F(38)
 virtual void f39(const char*,int,int);
};
struct PauseMenuPage {
 char pad[0x68];
 Node* m68;
 char pad6c[16];
 int m7c,m80;
 bool m84;
 char pad85[2];
 bool m87,m88;
 char pad89;
 bool m8a;
 char pad8b;
 int m8c;
 bool ActivateElement(int);
 bool sub_005E5990(int);
};
bool PauseMenuPage::sub_005E5990(int a) {
 if(ActivateElement(a)) return true;
 sub_004F1010()->sub_004F0D30();
 void* heap=sub_0043CC30(DAT_007393e4);
 Node* n=sub_0043CE20(0x44,heap);
 m68=n ? n->sub_005C60A0(heap) : 0;
 List* l=&m68->list;
 for(int i=1;i-1<4;i++) {
  n=sub_0043CE20(0x44,heap);
  Node* q=n ? n->sub_005E5960(
    sub_00438F20(sub_004C0D70(DAT_007595d4,i)),
    sub_00438F20(sub_004C0D70(DAT_007595e8,i)),
    sub_00438F20(sub_004C0D70(DAT_0075955c,i))) : 0;
  l->sub_005C50B0(q);
  n=sub_0043CE20(12,heap);
  m68->sub_005C51E0(n ? n->sub_005E1ED0(i-1) : 0);
 }
 l->sub_0058E810(sub_00438F20(DAT_007595c4))->sub_005C4980();
 l->sub_005C5ED0();
 m68->sub_005C5320();
 ((V*)sub_00438F20(DAT_007595b0))->f39(DAT_007595a4,0,0);
 m7c=sub_00484EA0()->sub_00485100();
 m8a=sub_00484EA0()->sub_004850B0();
 sub_00484EA0()->state=false;
 sub_005D9BA0()->OpenSystemDialog(0,DAT_00759590,1,0,0,0,0,0);
 sub_005D9BA0()->sub_005D9E90(500.0f);
 if(DAT_00822c14) Con::evaluate(DAT_0073940c,0,0,0,-1);
 m80=0; m87=true; m88=true; m84=false; m8c=-1;
 return false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageSerialize::vfunc_54 (0x005E5D10, 554 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates a save-related menu, waits for manager and dialog operations, refreshes rows on a timer, and advances pending actions.
// ============================================================================
// bin: pc
// va: 0x005E5D10
// what: Updates a save-related menu, waits for manager and dialog operations, refreshes rows on a timer, and advances pending actions.
// tool: gpt-6.1-sol
// how: read

struct Tick {float a,b,dt;};
struct Item {int a,b,id;bool sub_00401260();};
struct Selector {void sub_005C50E0(int,int);};
struct UI {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual Item* v7(); char pad[0x10];Selector sel;};
struct Row {int state,a,b; bool sub_00484D50();};
struct Manager {char p0[0x3c];int busy;char p1[0x75-0x40];bool flag;void sub_00486400(int);void sub_00485790(int,int);};
struct Global {char pad[0x60];unsigned char flags;int sub_005DACC0(int);};
extern "C" Global* DAT_0082A2A8;
extern "C" float DAT_0072F9B4;
extern "C" Manager* __cdecl sub_00484EA0();
struct Self {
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
 char pad0[0x60-4];unsigned char flags;char pad1[7];UI* ui;char pad2[0x7c-0x6c];Row* rows;float timer;
 bool f84,f85,f86,f87,f88,f89;char pad3[6];int mode;
 void sub_005E1C10(Tick*);
 bool sub_005E5850();
 void sub_005E5B90();
 void sub_005E5930();
 void sub_005E5D10(Tick*);
};
void Self::sub_005E5D10(Tick* tick) {
 if(!(flags&1)) return;
 sub_005E1C10(tick);
 if(sub_005E5850()) return;
 if(DAT_0082A2A8->flags&8){f85=true;return;}
 Manager* mgr=sub_00484EA0();
 if(f87) {
  if(!mgr->busy) {
   sub_005E5B90();
   if(!f84) {
    for(int i=0;i<4;++i) if(rows[i].state==1) {ui->sel.sub_005C50E0(i,0);break;}
   }
   f87=false;
  }
 } else {
  if(!mgr->busy) {
   int state=DAT_0082A2A8->sub_005DACC0(0);
   bool special=state==2 || state==8;
   if(f88) {
    f88=false;sub_005E5B90();
    if(f84) {
     if(!special) f89=true;
     if(!state) sub_005E5930();
    }
   } else if(f89) {
    v65(); f89=false;return;
   } else if(state!=2 && state!=8) {
    if(f84 && state!=16 && state!=4) sub_005E5930();
    if(state && !mgr->flag && rows->sub_00484D50()){f89=true;return;}
    DAT_0082A2A8->sub_005DACC0(1);
   }
   if((timer>DAT_0072F9B4 || special) && !f89) {
    timer=0; f88=true;
    sub_00484EA0()->sub_00486400(0);
    DAT_0082A2A8->sub_005DACC0(1);
   }
   timer=tick->dt+timer;
  }
 }
 if(mode==1 && f86) {
  Item* item=ui->v7();
  if(item->sub_00401260()) sub_00484EA0()->sub_00485790(2,item->id);
  mode=3;
 }
}

