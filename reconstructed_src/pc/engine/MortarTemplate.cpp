// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/MortarTemplate.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] MortarTemplate::vfunc_00 (0x006166D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// MortarTemplate::vfunc_00 (0x006166D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082D02C[];

class MortarTemplate
{
public:
    virtual void* vfunc_00();
};

void* MortarTemplate::vfunc_00()
{
    return DAT_0082D02C;
}

// ============================================================================
// [VERIFIED] MortarTemplate::vfunc_01 (0x006166F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// MortarTemplate::vfunc_01 (0x006166F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006166E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class MortarTemplate
{
public:
    virtual void vfunc_00();
    virtual MortarTemplate* vfunc_01(int a1);
};

MortarTemplate* MortarTemplate::vfunc_01(int a1)
{
    sub_006166E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] MortarTemplate::vfunc_04 (0x00630A40, 25 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as RandomWaterObjectTemplate::vfunc_04 (0x00200C00), which was matched first;
// its addresses and names were swapped for this function's.
// MortarTemplate::vfunc_04 (0x00630A40, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field24
{
    void sub_004AC230();
};

extern "C" void __stdcall sub_004444D0(int);

class MortarTemplate
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
    char m_pad04[0x20];
    Field24 m_Field24; // +0x24
};

void MortarTemplate::vfunc_04(int a1)
{
    sub_004444D0(a1);
    m_Field24.sub_004AC230();
}

// ============================================================================
// [VERIFIED] MortarTemplate::vfunc_11 (0x00630AE0, 131 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00630AE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00630AE0.cpp --va 0x00630AE0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@MortarTemplate@@|vfunc_11@MortarTemplate@' --size 131

// unit: same source as xb 0x002120F0 (MortarTemplate::vfunc_11): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// MortarTemplate::vfunc_11 (0x002120F0, 131 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field24 {
    void sub_004AC2D0();
};

struct Object {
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
};

extern "C" int __cdecl sub_00443A00(int);

class MortarTemplate {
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
    char m_pad04[0x1E];
    bool m_Field22; // +0x22
    char m_pad23[0x1];
    Field24 m_Field24; // +0x24
    char m_pad25[0xB];
    int m_Field30; // +0x30
    int m_Field34; // +0x34
    char m_pad38[0x20];
    int m_Field58; // +0x58
    char m_pad5C[0xD0];
    int m_Field12C; // +0x12C
    char m_pad130[0x8];
    int m_Field138; // +0x138
    int m_Field13C; // +0x13C
    char m_pad140[0x8];
    int m_Field148; // +0x148
    char m_pad14C[0x4];
    int m_Field150; // +0x150
    char m_pad154[0xC];
    int m_Field160; // +0x160
};

void MortarTemplate::vfunc_11() {
    int i;

    for (i = 0; i < 2; i++) {
        if (sub_00443A00((&m_Field13C)[i])) {
            if (*(bool *)(sub_00443A00((&m_Field13C)[i]) + 34)) {
                ((Object *)sub_00443A00((&m_Field13C)[i]))->vfunc_11();
            }
        }
    }
    m_Field24.sub_004AC2D0();
    m_Field150 = 0;
    m_Field138 = 0;
    m_Field148 = 0;
    m_Field160 = 0;
    m_Field12C = 0;
    m_Field30 = 0;
    m_Field34 = 0;
    m_Field58 = 0;
    m_Field22 = false;
}

// ============================================================================
// [VERIFIED] MortarTemplate::vfunc_10 (0x00630EA0, 273 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Initializes linked state, resolves an optional named resource variant, and marks a special camera case from its name and entry count.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00630EA0.cpp --va 0x00630EA0 --bin pc --match sub_00630EA0@Cls
// bin: pc
// what: Initializes linked state, resolves an optional named resource variant, and marks a special camera case from its name and entry count.
// va: 0x00630EA0
// tool: gemini-4 (high effort)
// how: read

extern "C" char DAT_00759F88[];
struct Token{const char*ptr;Token(){ptr=DAT_00759F88;}};
struct IObj{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual int v4(const Token&,int);virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();};
struct Sub24{void sub_004AC990(unsigned short);};struct P48{char p0[0x14];int a14,a18;};
extern "C" int __cdecl sub_00443A00(int);
extern "C" int __cdecl sub_0047E700(unsigned short);
extern "C" int __cdecl sub_006DC190(char*,int);
extern "C" char DAT_00763670[],DAT_00759F88[];
extern "C" int DAT_0082e168[];
extern "C" int __cdecl strcmp(const char*,const char*);
#define FLD(T, off) (*(T*)((char*)this+(off)))
class Cls{public:char p[0x160];int found;char p164[12];union{unsigned flags;struct{unsigned unused:12;unsigned kind:3;unsigned other:17;}bits;};void sub_00630EA0();};
void Cls::sub_00630EA0(){
register unsigned long s;int i,r,t;int*ep;char*name;long k;
unsigned short ax=FLD(unsigned short,0x20);FLD(unsigned char,0x22)=1;
((Sub24*)((char*)this+0x24))->sub_004AC990(ax);
ep=(int*)((char*)this+0x13c);
for(k=2;k!=0;--k){if(sub_00443A00(*ep)){IObj*o=(IObj*)sub_00443A00(*ep);if(!((unsigned char*)o)[0x22]){IObj*o2=(IObj*)sub_00443A00(*ep);o2->v10();}}++ep;}
found=0;if(FLD(unsigned char,0x173)&8){register IObj*obj=(IObj*)sub_0047E700(FLD(unsigned short,0x20));if(obj){for(i=0;i<2;i++){t=sub_006DC190(DAT_00763670,DAT_0082e168[i]);r=obj->v4(Token(),t);if(r){found=r;bits.kind=i;break;}}}}
{P48*q=(P48*)FLD(int,0x48);if(q&&!FLD(unsigned char,0x6c)){int c=(q->a18-q->a14)&~3;if(c<=4){register char*e=FLD(char*,0x5c);if(e){if(strcmp(e,"StatePropCamera")==0)FLD(unsigned char,0x173)|=0x10;}}}}
}

