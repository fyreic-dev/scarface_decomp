// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageOptions.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageOptions::vfunc_00 (0x005E41D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageOptions::vfunc_00 (0x005E41D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AB20[];

class PauseMenuPageOptions
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageOptions::vfunc_00()
{
    return DAT_0082AB20;
}

// ============================================================================
// [VERIFIED] PauseMenuPageOptions::vfunc_54 (0x005E41E0, 94 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Counts the wait after a resolution change and times it out after 15 seconds.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E41E0.cpp --va 0x005E41E0 --bin pc --match '?sub_005E41E0@'
// bin: pc
// va: 0x005E41E0
// what: Counts the wait after a resolution change and times it out after 15 seconds.
// how: clean room, written from docs/cleanroom/SPEC-048-pause-menu-pages-and-items.md section 7
// tool: claude-opus-5-5

namespace Con
{
    const char* __cdecl evaluate(const char* text, int a2, int a3, int a4, int a5);
}

struct Class_005E41E0_Time
{
    char m_pad00[0x18];
    float m_Step;                       // +0x18
};

class Class_005E1B50
{
public:
    void sub_005E1C10(Class_005E41E0_Time* time);
    char m_pad00[0x60];
    unsigned char m_Active : 1;         // +0x60 bit 0
};

class PauseMenuPageOptions : public Class_005E1B50
{
public:
    void sub_005E41E0(Class_005E41E0_Time* time);
    char m_pad61[0x7C - 0x61];
    bool m_ResolutionWaiting;           // +0x7C
    float m_Waited;                     // +0x80
};

void PauseMenuPageOptions::sub_005E41E0(Class_005E41E0_Time* time)
{
    if (!m_Active)
        return;
    Class_005E1B50::sub_005E1C10(time);
    if (m_ResolutionWaiting) {
        m_Waited = time->m_Step + m_Waited;
        if (m_Waited >= 15000.0f) {
            Con::evaluate("PauseOptionResolutionTimeout();", 0, 0, 0, -1);
            m_Waited = 0.0f;
            m_ResolutionWaiting = false;
        }
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageOptions::vfunc_63 (0x005E4240, 42 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably passes a looked-up entry value to a message and plays a related sound.
// ============================================================================
// bin: pc
// va: 0x005E4240
// what: Probably passes a looked-up entry value to a message and plays a related sound.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_005E4240.cpp --va 0x005E4240 --bin pc --match 'sub_005E4240'
// bin: pc
// va: 0x005E4240
// unit: byte twin of xb 0x001CC600 (sub_001CC600): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_005E4240 (0x001CC600, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual int vfunc_07();
};

extern "C" char DAT_0074C92C[];
extern "C" char DAT_00758CE8[];
extern "C" void __cdecl sub_00491A70(int, int);
extern "C" void __cdecl sub_004A4500(int);

class Class_005E4240
{
public:
    void sub_005E4240();
    char m_pad00[0x68];
    int m_Field68; // +0x68
};

void Class_005E4240::sub_005E4240()
{
    if (m_Field68) {
        sub_00491A70((int)DAT_00758CE8, *(int*)(((Object*)m_Field68)->vfunc_07() + 8));
        sub_004A4500((int)DAT_0074C92C);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageOptions::vfunc_61 (0x005E4270, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E4270
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// PauseMenuPageOptions::vfunc_61 (PC 0x005E4270, 72 bytes)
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

extern "C" char DAT_0074C92C[];
extern "C" char DAT_00758B90[];
extern "C" char DAT_00758D10[];
extern "C" void __cdecl sub_00491A70(int, int);
extern "C" void __cdecl sub_004A4500(int);

class PauseMenuPageOptions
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

void PauseMenuPageOptions::vfunc_61()
{
    if (m_Field68) {
        m_Field68->vfunc_04(0, (int)DAT_00758B90);
        sub_00491A70((int)DAT_00758D10, *(int*)(m_Field68->vfunc_07() + 8));
        m_Field68->sub_005C5320();
        sub_004A4500((int)DAT_0074C92C);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageOptions::vfunc_62 (0x005E42C0, 72 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005E42C0
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// PauseMenuPageOptions::vfunc_62 (PC 0x005E42C0, 72 bytes)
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

extern "C" char DAT_0074C92C[];
extern "C" char DAT_00758B90[];
extern "C" char DAT_00758D34[];
extern "C" void __cdecl sub_00491A70(int, int);
extern "C" void __cdecl sub_004A4500(int);

class PauseMenuPageOptions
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

void PauseMenuPageOptions::vfunc_62()
{
    if (m_Field68) {
        m_Field68->vfunc_05(0, (int)DAT_00758B90);
        sub_00491A70((int)DAT_00758D34, *(int*)(m_Field68->vfunc_07() + 8));
        m_Field68->sub_005C5320();
        sub_004A4500((int)DAT_0074C92C);
    }
}

// ============================================================================
// [VERIFIED] PauseMenuPageOptions::vfunc_44 (0x005E44C0, 508 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes shared settings and builds a ten-row pause-menu list with data entries and a linked selection counter.
// ============================================================================
// bin: pc
// va: 0x005E44C0
// what: Initializes shared settings and builds a ten-row pause-menu list with data entries and a linked selection counter.
// tool: gpt-6.1-sol
// how: read

extern "C" {
 void* sub_0043CC30(const char*);
 void* sub_0043CE20(unsigned,void*);
 const char* sub_004C0D70(const char*,...);
 const char* sub_00438F20(const char*);
 __declspec(dllimport) int __cdecl atoi(const char*);
 extern char DAT_007393E4[],DAT_00758F50[],DAT_00758F38[],DAT_00758F18[],DAT_00758EF8[],DAT_00758EDC[],DAT_00758EC0[],DAT_00758EA8[],DAT_00758E94[],DAT_00758E74[],DAT_00758E58[];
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
 Gen* sub_005E4330(const char*,const char*,const char*,const char*,const char*);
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
 bool sub_005E44C0(int);
};
bool PauseMenuPage::sub_005E44C0(int a){
 if(ActivateElement(a))return true;
 void*pool=sub_0043CC30(DAT_007393E4);
 Gen*p=(Gen*)sub_0043CE20(0x44,pool);
 Gen*r;
 if(p)r=p->sub_005C60A0(pool);else r=0;
 f68=r;
 List* list=&r->list;
 Con::evaluate(DAT_00758F50,0,0,0,-1);
 int count=atoi(Con::evaluate(DAT_00758F38,0,0,0,-1));
 for(int i=1,n=10;n;--n,++i){
 Gen*p=(Gen*)sub_0043CE20(0x44,pool);
 Gen*r;
 if(p)r=p->sub_005E4330(
 sub_00438F20(sub_004C0D70(DAT_00758EA8,i)),
 sub_00438F20(sub_004C0D70(DAT_00758EC0,i)),
 sub_00438F20(sub_004C0D70(DAT_00758EDC,i)),
 sub_00438F20(sub_004C0D70(DAT_00758EF8,i)),
 sub_00438F20(sub_004C0D70(DAT_00758F18,i)));
 else r=0;
 list->sub_005C50B0(r);
 }
 for(int i=0;i<count;++i){
 Gen*p=(Gen*)sub_0043CE20(0xc,pool);
 Gen*r;
 if(p)r=p->sub_005E1ED0(i);else r=0;
 f68->sub_005C51E0(r);
 }
 list->sub_0058E810(sub_00438F20(DAT_00758E94))->sub_005C4980();
 list->sub_005C5ED0();
 f68->sub_005C5320();
 Gen*q=(Gen*)sub_0043CE20(0x28,pool);
 Gen*other;
 if(q)other=q->sub_005C4710();else other=0;
 f6c=other;
 f6c->sub_005C4CE0(sub_00438F20(DAT_00758E58),sub_00438F20(DAT_00758E74),f68->sub_005DBF70(10,0));
 return false;
}

