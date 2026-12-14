// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageStats.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageStats::vfunc_00 (0x005E5F70, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageStats::vfunc_00 (0x005E5F70, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AAC8[];

class PauseMenuPageStats
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageStats::vfunc_00()
{
    return DAT_0082AAC8;
}

// ============================================================================
// [VERIFIED] PauseMenuPageStats::vfunc_44 (0x005E6140, 444 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates a pause page, creates ten three-widget rows and a script-sized entry list, and configures its selection controls.
// ============================================================================
// bin: pc
// va: 0x005E6140
// what: Activates a pause page, creates ten three-widget rows and a script-sized entry list, and configures its selection controls.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_007393E4[],DAT_007598EC[],DAT_007598D4[],DAT_007598C0[],DAT_007598AC[],DAT_00759898[],DAT_0075987C[],DAT_00759864[];
extern "C" void* __cdecl sub_0043CC30(const char*);
extern "C" void* __cdecl sub_0043CE20(unsigned,void*);
extern "C" const char* __cdecl sub_004C0D70(const char*,...);
extern "C" const char* __cdecl sub_00438F20(const char*);
extern "C" __declspec(dllimport) int __cdecl atoi(const char*);
namespace Con { const char* __cdecl evaluate(const char*,bool,bool,bool,int); }
struct Item {
 Item* sub_005E5F80(const char*,const char*,const char*);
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
 bool sub_005E6140(int);
};
bool Page::sub_005E6140(int a) {
 if(PauseMenuPage::ActivateElement(a)) return true;
 void* heap=sub_0043CC30(DAT_007393E4);
 Menu* m=(Menu*)sub_0043CE20(68,heap);
 if(m) m=m->sub_005C60A0(heap); else m=0;
 menu=m;
 Items* items=&m->items;
 int count=atoi(Con::evaluate(DAT_007598EC,0,0,0,-1));
 int i=1,remaining=10;
 do {
 Item* row=(Item*)sub_0043CE20(68,heap);
 if(row) row=row->sub_005E5F80(sub_00438F20(sub_004C0D70(DAT_007598AC,i)),sub_00438F20(sub_004C0D70(DAT_007598C0,i)),sub_00438F20(sub_004C0D70(DAT_007598D4,i)));
 else row=0;
 items->sub_005C50B0(row);
 ++i;
 }while(--remaining);
 for(int j=0;j<count;++j) {
 Item* x=(Item*)sub_0043CE20(12,heap);
 if(x)x=x->sub_005E1ED0(j);else x=0;
 menu->sub_005C51E0(x);
 }
 items->sub_0058E810(sub_00438F20(DAT_00759898))->sub_005C4980();
 items->sub_005C5ED0();
 menu->sub_005C5320();
 Item* x=(Item*)sub_0043CE20(40,heap);
 if(x)x=x->sub_005C4710();else x=0;
 item=x;
 item->sub_005C4CE0(sub_00438F20(DAT_00759864),sub_00438F20(DAT_0075987C),menu->sub_005DBF70(10,0));
 return false;
}

