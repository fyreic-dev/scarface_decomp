// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/PauseMenuPageController.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageController::vfunc_00 (0x005E2160, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageController::vfunc_00 (0x005E2160, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082ABD0[];

class PauseMenuPageController
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageController::vfunc_00()
{
    return DAT_0082ABD0;
}

// ============================================================================
// [VERIFIED] PauseMenuPageController::vfunc_63 (0x005E2170, 28 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E2170
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005E2170.cpp --va 0x005E2170 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_63@PauseMenuPageController@@|vfunc_63@PauseMenuPageController@' --size 28

// Same machine code as PauseMenuPageController::vfunc_63 (0x001CAC20), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageController::vfunc_63 (0x005E2170, 28 bytes)

struct Unk_005E2170 {
    char pad_00[0x28]; /* off 0x00 */
    int unk28;         /* off 0x28 */
    char pad_2C[0x0C]; /* off 0x2C */
    int unk38;         /* off 0x38 */
};

extern "C" char DAT_00757AE0[];
extern "C" int __cdecl sub_00491A70(int, int);

class PauseMenuPageController {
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
    virtual int vfunc_63();
    char m_pad04[0x64];
    int m_Field68; // +0x68
};

int PauseMenuPageController::vfunc_63() {
    int result;
    Unk_005E2170 *ptr;

    result = m_Field68;
    if (result) {
        ptr = (Unk_005E2170 *)result;
        result = sub_00491A70((int)DAT_00757AE0, ptr->unk38 + ptr->unk28);
    }
    return result;
}

// ============================================================================
// [VERIFIED] PauseMenuPageController::vfunc_61 (0x005E2190, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Gets a stored entry from a linked object, prints its value through a message, and triggers a follow-up.
// ============================================================================
// bin: pc
// va: 0x005E2190
// what: Gets a stored entry from a linked object, prints its value through a message, and triggers a follow-up.
// tool: claude-haiku
extern "C" char DAT_00757AFC[];
extern "C" void __cdecl sub_00491A70(int a, int b);

struct Foo {
    char pad00[8];
    int m_08;
};

struct Field68 {
    virtual void v00(void);
    virtual void v01(void);
    virtual void v02(void);
    virtual void v03(void);
    virtual void v04(void);
    virtual void v05(void);
    virtual void v06(void);
    virtual Foo* v07(void);
    void sub_005C5320(void);
};

struct Self {
    char pad00[0x68];
    Field68* m_68;
    void sub_005E2190(void);
};

void Self::sub_005E2190(void) {
    if (m_68) {
        Foo* f = m_68->v07();
        sub_00491A70((int)DAT_00757AFC, f->m_08);
        m_68->sub_005C5320();
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageController::vfunc_62 (0x005E21C0, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenuPageController::vfunc_61 (PC 0x005E2190), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x005E21C0
// what: Gets a stored entry from a linked object, prints its value through a message, and triggers a follow-up.
// tool: claude-haiku
extern "C" char DAT_00757B24[];
extern "C" void __cdecl sub_00491A70(int a, int b);

struct Foo {
    char pad00[8];
    int m_08;
};

struct Field68 {
    virtual void v00(void);
    virtual void v01(void);
    virtual void v02(void);
    virtual void v03(void);
    virtual void v04(void);
    virtual void v05(void);
    virtual void v06(void);
    virtual Foo* v07(void);
    void sub_005C5320(void);
};

struct Self {
    char pad00[0x68];
    Field68* m_68;
    void sub_005E21C0(void);
};

void Self::sub_005E21C0(void) {
    if (m_68) {
        Foo* f = m_68->v07();
        sub_00491A70((int)DAT_00757B24, f->m_08);
        m_68->sub_005C5320();
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageController::vfunc_01 (0x005E2360, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageController::vfunc_01 (0x005E2360, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E6130(void);
extern "C" void __cdecl sub_0043CE70(int);

class PauseMenuPageController
{
public:
    virtual void vfunc_00();
    virtual PauseMenuPageController* vfunc_01(int a1);
};

PauseMenuPageController* PauseMenuPageController::vfunc_01(int a1)
{
    sub_005E6130();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PauseMenuPageController::vfunc_44 (0x005E2380, 508 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates a pause page, builds eight widget rows and a script-sized entry list, configures selection controls, and returns false.
// ============================================================================
// bin: pc
// va: 0x005E2380
// what: Activates a pause page, builds eight widget rows and a script-sized entry list, configures selection controls, and returns false.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00757D48[],DAT_00757CE4[],DAT_00757D08[],DAT_007393E4[],DAT_00757D2C[],DAT_00757CC8[],DAT_00757CB0[],DAT_00757C98[],DAT_00757C80[],DAT_00757C60[],DAT_00757C40[];
extern "C" void* __cdecl sub_0043CC30(const char*);
extern "C" void* __cdecl sub_0043CE20(unsigned,void*);
extern "C" const char* __cdecl sub_004C0D70(const char*,...);
extern "C" const char* __cdecl sub_00438F20(const char*);
extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
namespace Con { const char* __cdecl evaluate(const char*,bool,bool,bool,int); }
struct Item {
 Item* sub_005E21F0(const char*,const char*,const char*,const char*,const char*);
 Item* sub_005E1ED0(int);
 Item* sub_005C4710();
 void sub_005C4980();
 void sub_005C4CE0(const char*,const char*,Item*);
};
struct Items {
 void sub_005C50B0(Item*);
 Item* sub_0058E810(const char*);
 void sub_005C5ED0();
};
struct Menu {
 char pad[20]; Items items;
 Menu* sub_005C60A0(void*);
 void sub_005C51E0(Item*);
 void sub_005C5320();
 Item* sub_005DBF70(int,int);
};
struct PauseMenuPage { bool ActivateElement(int); };
struct Page:PauseMenuPage {
 char pad[104];Menu* menu;Item* item;
 bool sub_005E2380(int);
};
bool Page::sub_005E2380(int a) {
 if(PauseMenuPage::ActivateElement(a)) return true;
 void* heap=sub_0043CC30(DAT_007393E4);
 Menu* m=(Menu*)sub_0043CE20(68,heap);
 if(m) m=m->sub_005C60A0(heap); else m=0;
 menu=m;
 Items* items=&m->items;
 Con::evaluate(DAT_00757D48,0,0,0,-1);
 int count=atoi(Con::evaluate(DAT_00757D2C,0,0,0,-1));
 int i=1,remaining=8;
 do {
 Item* row=(Item*)sub_0043CE20(72,heap);
 if(row) row=row->sub_005E21F0(sub_00438F20(sub_004C0D70(DAT_00757C98,i)),sub_00438F20(sub_004C0D70(DAT_00757CB0,i)),sub_00438F20(sub_004C0D70(DAT_00757CC8,i)),sub_00438F20(sub_004C0D70(DAT_00757CE4,i)),sub_00438F20(sub_004C0D70(DAT_00757D08,i)));
 else row=0;
 items->sub_005C50B0(row);
 ++i;
 }while(--remaining);
 for(int j=0;j<count;++j) {
 Item* x=(Item*)sub_0043CE20(12,heap);
 if(x)x=x->sub_005E1ED0(j);else x=0;
 menu->sub_005C51E0(x);
 }
 items->sub_0058E810(sub_00438F20(DAT_00757C80))->sub_005C4980();
 items->sub_005C5ED0();
 menu->sub_005C5320();
 Item* x=(Item*)sub_0043CE20(40,heap);
 if(x)x=x->sub_005C4710();else x=0;
 item=x;
 item->sub_005C4CE0(sub_00438F20(DAT_00757C40),sub_00438F20(DAT_00757C60),menu->sub_005DBF70(8,0));
 return false;
}

