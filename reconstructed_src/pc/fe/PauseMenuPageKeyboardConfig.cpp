// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageKeyboardConfig.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageKeyboardConfig::vfunc_00 (0x005E3950, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageKeyboardConfig::vfunc_00 (0x005E3950, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AC54[];

class PauseMenuPageKeyboardConfig
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageKeyboardConfig::vfunc_00()
{
    return DAT_0082AC54;
}

// ============================================================================
// [VERIFIED] PauseMenuPageKeyboardConfig::vfunc_65 (0x005E3960, 43 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E3960
// tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_005E3960 (PC 0x005E3960, 43 bytes)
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

extern "C" char DAT_00758800[];
extern "C" int __cdecl sub_00430570(void);

class Class_005E3960
{
public:
    void sub_005E3960();
    char m_pad00[0x68];
    Field68* m_Field68; // +0x68
};

void Class_005E3960::sub_005E3960()
{
    if (m_Field68) {
        m_Field68->vfunc_06(0, (int)DAT_00758800);
    }
    ((Object*)sub_00430570())->sub_004310C0(208, 5, 0);
}

// ============================================================================
// [VERIFIED] PauseMenuPageKeyboardConfig::vfunc_44 (0x005E3B20, 492 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds a ten-row pause-menu list with data entries and a counter linked to its selection.
// ============================================================================
// bin: pc
// va: 0x005E3B20
// what: Builds a ten-row pause-menu list with data entries and a counter linked to its selection.
// tool: gpt-6.1-sol
// how: read

extern "C" {
 void* sub_0043CC30(const char*);
 void* sub_0043CE20(unsigned,void*);
 const char* sub_004C0D70(const char*,...);
 const char* sub_00438F20(const char*);
 __declspec(dllimport) int __cdecl atoi(const char*);
 extern char DAT_007393E4[],DAT_00758A10[],DAT_007580D8[],DAT_007580BC[],DAT_007580A8[],DAT_00758098[],DAT_00758088[],DAT_00758078[],DAT_0075805C[],DAT_00758044[];
}
namespace Con{const char* evaluate(const char*,int,int,int,int);}
struct Gen;
struct Entry {void sub_005C4980();};
struct List {
 void sub_005C50B0(Gen*);
 Entry* sub_0058E810(const char*);
 void sub_005C5ED0();
};
struct Gen {
 char pad[0x14];List list;
 Gen* sub_005C60A0(void*);
 Gen* sub_005E3990(const char*,const char*,const char*,const char*,const char*);
 Gen* sub_005E1ED0(int);
 Gen* sub_005C4710();
 void sub_005C51E0(Gen*);
 void sub_005C5320();
 Gen* sub_005DBF70(int,int);
 void sub_005C4CE0(const char*,const char*,Gen*);
};
struct PauseMenuPage {
 char pad[0x68];Gen*f68;Gen*f6c;
 bool ActivateElement(int);
 bool sub_005E3B20(int);
};
bool PauseMenuPage::sub_005E3B20(int a){
 if(ActivateElement(a))return true;
 void*pool=sub_0043CC30(DAT_007393E4);
 Gen*p=(Gen*)sub_0043CE20(0x44,pool);
 Gen*r;
 if(p)r=p->sub_005C60A0(pool);else r=0;
 f68=r;
 List* list=&r->list;
 int count=atoi(Con::evaluate(DAT_00758A10,0,0,0,-1));
 for(int i=1,n=10;n;--n,++i){
 Gen*p=(Gen*)sub_0043CE20(0x44,pool);
 Gen*r;
 if(p)r=p->sub_005E3990(
 sub_00438F20(sub_004C0D70(DAT_00758088,i)),
 sub_00438F20(sub_004C0D70(DAT_00758098,i)),
 sub_00438F20(sub_004C0D70(DAT_007580A8,i)),
 sub_00438F20(sub_004C0D70(DAT_007580BC,i)),
 sub_00438F20(sub_004C0D70(DAT_007580D8,i)));
 else r=0;
 list->sub_005C50B0(r);
 }
 for(int i=0;i<count;++i){
 Gen*p=(Gen*)sub_0043CE20(0xc,pool);
 Gen*r;
 if(p)r=p->sub_005E1ED0(i);else r=0;
 f68->sub_005C51E0(r);
 }
 list->sub_0058E810(sub_00438F20(DAT_00758078))->sub_005C4980();
 list->sub_005C5ED0();
 f68->sub_005C5320();
 Gen*q=(Gen*)sub_0043CE20(0x28,pool);
 Gen*other;
 if(q)other=q->sub_005C4710();else other=0;
 f6c=other;
 f6c->sub_005C4CE0(sub_00438F20(DAT_00758044),sub_00438F20(DAT_0075805C),f68->sub_005DBF70(10,0));
 return false;
}

