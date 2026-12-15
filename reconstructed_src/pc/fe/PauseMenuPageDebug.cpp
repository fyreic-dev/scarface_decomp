// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageDebug.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageDebug::vfunc_00 (0x005E2F00, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageDebug::vfunc_00 (0x005E2F00, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082ACAC[];

class PauseMenuPageDebug
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageDebug::vfunc_00()
{
    return DAT_0082ACAC;
}

// ============================================================================
// [VERIFIED] PauseMenuPageDebug::vfunc_63 (0x005E2F10, 51 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably sends a text message to a linked object and forwards a string from its reply to a message.
// ============================================================================
// bin: pc
// va: 0x005E2F10
// what: Probably sends a text message to a linked object and forwards a string from its reply to a message.
// tool: claude-haiku
extern "C" char DAT_007582D8[];
extern "C" char DAT_00758408[];
extern "C" void __cdecl sub_00491A70(void* a, int b);

struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(int a, const char* b) throw(...);
    virtual char* v7() throw(...);
};

struct Host {
    char pad[0x68];
    Iface* o;
    void sub_005E2F10() throw(...);
};

void Host::sub_005E2F10() throw(...)
{
    if (o) {
        o->v6(0, DAT_007582D8);
        char* p = o->v7();
        sub_00491A70(DAT_00758408, *(int*)(p + 8));
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageDebug::vfunc_61 (0x005E2F50, 60 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E2F50
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// PauseMenuPageDebug::vfunc_61 (PC 0x005E2F50, 60 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int, int);
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
    void sub_005C5320();
};

extern "C" char DAT_007582D0[];
extern "C" char DAT_00758420[];
extern "C" void __cdecl sub_00491A70(int, int);

class PauseMenuPageDebug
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
    char m_pad04[0x64];
    Field68* m_Field68; // +0x68
};

void PauseMenuPageDebug::vfunc_61()
{
    int t2;

    if (m_Field68) {
        m_Field68->vfunc_04(0, (int)DAT_007582D0);
        t2 = m_Field68->vfunc_07();
        sub_00491A70((int)DAT_00758420, *(int*)(t2 + 8));
        m_Field68->sub_005C5320();
        return;
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageDebug::vfunc_62 (0x005E2F90, 60 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E2F90
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// PauseMenuPageDebug::vfunc_62 (PC 0x005E2F90, 60 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field68
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int, int);
    virtual void vfunc_06();
    virtual int vfunc_07();
    void sub_005C5320();
};

extern "C" char DAT_007582D0[];
extern "C" char DAT_00758444[];
extern "C" void __cdecl sub_00491A70(int, int);

class PauseMenuPageDebug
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
    char m_pad04[0x64];
    Field68* m_Field68; // +0x68
};

void PauseMenuPageDebug::vfunc_62()
{
    int t2;

    if (m_Field68) {
        m_Field68->vfunc_05(0, (int)DAT_007582D0);
        t2 = m_Field68->vfunc_07();
        sub_00491A70((int)DAT_00758444, *(int*)(t2 + 8));
        m_Field68->sub_005C5320();
        return;
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageDebug::vfunc_44 (0x005E3080, 444 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds an eight-row pause-menu list with data entries and a counter linked to its selection.
// ============================================================================
// bin: pc
// va: 0x005E3080
// what: Builds an eight-row pause-menu list with data entries and a counter linked to its selection.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007393E4[],DAT_00758570[],DAT_00758558[],DAT_00758540[],DAT_00758528[],DAT_00758510[],DAT_007584F4[],DAT_007584DC[];
extern "C" void* __cdecl sub_0043CC30(const char*);
extern "C" void* __cdecl sub_0043CE20(unsigned,void*);
extern "C" const char* __cdecl sub_004C0D70(const char*,...);
extern "C" const char* __cdecl sub_00438F20(const char*);
extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
namespace Con { const char* __cdecl evaluate(const char*,bool,bool,bool,int); }
struct Class_005E2FD0 {
 Class_005E2FD0* Constructor(const char*,const char*,const char*);
 Class_005E2FD0* sub_005E1ED0(int);
 Class_005E2FD0* sub_005C4710();
 void sub_005C4980();
 void sub_005C4CE0(const char*,const char*,Class_005E2FD0*);
};
typedef Class_005E2FD0 Item;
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
 bool sub_005E3080(int);
};
bool Page::sub_005E3080(int a) {
 if(PauseMenuPage::ActivateElement(a)) return true;
 void* heap=sub_0043CC30(DAT_007393E4);
 Menu* m=(Menu*)sub_0043CE20(68,heap);
 if(m) m=m->sub_005C60A0(heap); else m=0;
 menu=m;
 Items* items=&m->items;
 int count=atoi(Con::evaluate(DAT_00758570,0,0,0,-1));
 int i=1,remaining=8;
 do {
 Item* row=(Item*)sub_0043CE20(68,heap);
 if(row) row=row->Constructor(sub_00438F20(sub_004C0D70(DAT_00758528,i)),sub_00438F20(sub_004C0D70(DAT_00758540,i)),sub_00438F20(sub_004C0D70(DAT_00758558,i)));
 else row=0;
 items->sub_005C50B0(row);
 ++i;
 }while(--remaining);
 for(int j=0;j<count;++j) {
 Item* x=(Item*)sub_0043CE20(12,heap);
 if(x)x=x->sub_005E1ED0(j);else x=0;
 menu->sub_005C51E0(x);
 }
 items->sub_0058E810(sub_00438F20(DAT_00758510))->sub_005C4980();
 items->sub_005C5ED0();
 menu->sub_005C5320();
 Item* x=(Item*)sub_0043CE20(40,heap);
 if(x)x=x->sub_005C4710();else x=0;
 item=x;
 item->sub_005C4CE0(sub_00438F20(DAT_007584DC),sub_00438F20(DAT_007584F4),menu->sub_005DBF70(8,0));
 return false;
}

