// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/PauseMenuPageControllerConfig.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::vfunc_00 (0x005E2610, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageControllerConfig::vfunc_00 (0x005E2610, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082ABFC[];

class PauseMenuPageControllerConfig
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageControllerConfig::vfunc_00()
{
    return DAT_0082ABFC;
}

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::vfunc_45 (0x005E2620, 45 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Leaving the controller set-up page: turns the controller-config key map off and hands on to the page.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E2620.cpp --va 0x005E2620 --bin pc --match '?sub_005E2620@PauseMenuPageControllerConfig@@'
// bin: pc
// va: 0x005E2620
// what: Leaving the controller set-up page: turns the controller-config key map off and hands on to the page.
// how: clean room, written from docs/cleanroom/SPEC-048-pause-menu-pages-and-items.md section 4
// tool: claude-opus-5-5

struct Con
{
    static void __cdecl evaluate(const char* text, int a2, int a3, int a4, int a5);
};

class PauseMenuPage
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
    virtual bool sub_005E2620(int element);
    bool DeactivateElement(int element);
};

class PauseMenuPageControllerConfig : public PauseMenuPage
{
public:
    virtual bool sub_005E2620(int element);
};

bool PauseMenuPageControllerConfig::sub_005E2620(int element)
{
    Con::evaluate("SetConfigControllerConfigActionMap( false );", 0, 0, 0, -1);
    return DeactivateElement(element) ? true : false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::vfunc_65 (0x005E2650, 64 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E2650
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005E2650 (PC 0x005E2650, 64 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int, int);
};

struct Object
{
    void sub_004310C0(int, int, int);
};

extern "C" char DAT_00757D64[];
extern "C" char DAT_00757EC8[];
extern "C" int __cdecl sub_00430570(void);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);

class Class_005E2650
{
public:
    void sub_005E2650();
    char m_pad00[0x68];
    Field68* m_Field68; // +0x68
};

void Class_005E2650::sub_005E2650()
{
    if (m_Field68) {
        m_Field68->vfunc_06(0, (int)DAT_00757D64);
    }
    sub_004922D0((int)DAT_00757EC8, 0, 0, 0, -1);
    ((Object*)sub_00430570())->sub_004310C0(208, 5, 0);
}

// ============================================================================
// [VERIFIED] PauseMenuPageControllerConfig::vfunc_44 (0x005E2860, 529 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs setup commands and activates a pause page with ten widget rows, a script-sized entry list, and selection controls.
// ============================================================================
// bin: pc
// va: 0x005E2860
// what: Runs setup commands and activates a pause page with ten widget rows, a script-sized entry list, and selection controls.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00758138[],DAT_00758118[],DAT_00758098[],DAT_00758088[];
extern "C" char DAT_007393E4[],DAT_007580F4[],DAT_007580D8[],DAT_007580BC[],DAT_007580A8[],DAT_00758078[],DAT_0075805C[],DAT_00758044[];
extern "C" void* __cdecl sub_0043CC30(const char*);
extern "C" void* __cdecl sub_0043CE20(unsigned,void*);
extern "C" const char* __cdecl sub_004C0D70(const char*,...);
extern "C" const char* __cdecl sub_00438F20(const char*);
extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
namespace Con { const char* __cdecl evaluate(const char*,bool,bool,bool,int); }
struct Item {
 Item* sub_005E26C0(const char*,const char*,const char*,const char*,const char*);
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
 bool sub_005E2860(int);
};
bool Page::sub_005E2860(int a) {
 Con::evaluate(DAT_00758138,0,0,0,-1);
 Con::evaluate(DAT_00758118,0,0,0,-1);
 if(PauseMenuPage::ActivateElement(a)) return true;
 void* heap=sub_0043CC30(DAT_007393E4);
 Menu* m=(Menu*)sub_0043CE20(68,heap);
 if(m) m=m->sub_005C60A0(heap); else m=0;
 menu=m;
 Items* items=&m->items;
 int count=atoi(Con::evaluate(DAT_007580F4,0,0,0,-1));
 int i=1,remaining=10;
 do {
 Item* row=(Item*)sub_0043CE20(68,heap);
 if(row) row=row->sub_005E26C0(sub_00438F20(sub_004C0D70(DAT_00758088,i)),sub_00438F20(sub_004C0D70(DAT_00758098,i)),sub_00438F20(sub_004C0D70(DAT_007580A8,i)),sub_00438F20(sub_004C0D70(DAT_007580BC,i)),sub_00438F20(sub_004C0D70(DAT_007580D8,i)));
 else row=0;
 items->sub_005C50B0(row);
 ++i;
 }while(--remaining);
 for(int j=0;j<count;++j) {
 Item* x=(Item*)sub_0043CE20(12,heap);
 if(x)x=x->sub_005E1ED0(j);else x=0;
 menu->sub_005C51E0(x);
 }
 items->sub_0058E810(sub_00438F20(DAT_00758078))->sub_005C4980();
 items->sub_005C5ED0();
 menu->sub_005C5320();
 Item* x=(Item*)sub_0043CE20(40,heap);
 if(x)x=x->sub_005C4710();else x=0;
 item=x;
 item->sub_005C4CE0(sub_00438F20(DAT_00758044),sub_00438F20(DAT_0075805C),menu->sub_005DBF70(10,0));
 return false;
}

