// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PimpYourMansionHUD.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_45 (0x005B8040, 166 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B8040
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B8040.cpp --va 0x005B8040 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@PimpYourMansionHUD@@|vfunc_45@PimpYourMansionHUD@' --size 166

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005B8040 (PC 0x005B8040, 166 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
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
    virtual void vfunc_62(int, int);
    void sub_005E1BB0();
};

extern "C" char DAT_007515B4[];
extern "C" char DAT_007515DC[];
extern "C" int DAT_00825A78;
extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class Class_005B8040 {
  public:
    bool sub_005B8040(int a1);
    char m_pad00[0x60];
    unsigned char m_Field60; // +0x60
    char m_pad61[0xB];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
};

bool Class_005B8040::sub_005B8040(int a1) {
    int ptr, ptr2, ptr3, value;

    if (sub_005A44F0(a1)) {
        return true;
    }
    ptr = m_Field6C;
    if (m_Field6C) {
        ((Object *)ptr)->vfunc_00(1);
        m_Field6C = 0;
    }
    ptr2 = m_Field74;
    if (m_Field74) {
        ((Object *)ptr2)->vfunc_00(1);
        m_Field74 = 0;
    }
    ptr3 = m_Field70;
    if (m_Field70) {
        ((Object *)ptr3)->sub_005E1BB0();
        sub_0043CE70(ptr3);
        m_Field70 = 0;
    }
    m_Field60 &= 254;
    sub_004922D0((int)DAT_007515DC, 0, 0, 0, -1);
    sub_004922D0((int)DAT_007515B4, 0, 0, 0, -1);
    value = DAT_00825A78;
    if (DAT_00825A78) {
        ((Object *)value)->vfunc_62(0, 1);
    }
    return false;
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_44 (0x005B92F0, 545 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates the HUD screen, runs setup commands, builds ten menu rows and supporting controls, populates entries, and returns false.
// ============================================================================
// bin: pc
// va: 0x005B92F0
// what: Activates the HUD screen, runs setup commands, builds ten menu rows and supporting controls, populates entries, and returns false.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00751850[],DAT_0073DBBC[],DAT_00751844[],DAT_00751820[],DAT_0075180C[],DAT_007517F8[],DAT_007517E4[],DAT_007517D4[],DAT_007517C4[],DAT_0074E81C[];
extern "C" const char* DAT_007D479C;
extern "C" void* __cdecl sub_0043CC30(const char*);
extern "C" void* __cdecl sub_0043CE20(unsigned,void*);
extern "C" const char* __cdecl sub_004C0D70(const char*,...);
extern "C" const char* __cdecl sub_00438F20(const char*);
extern "C" int __cdecl sub_00431600();
extern "C" void __cdecl sub_004A4500(const char*);
namespace Con {const char* __cdecl evaluate(const char*,bool,bool,bool,int);}
struct Input{virtual void v0();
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
virtual void set(int,int);};
extern "C" Input* DAT_00825A78;
struct Timer{void sub_004366C0(int,const char*);};
extern "C" Timer* DAT_0080AC04;
struct Item{
 Item* sub_005B6730(const char*,const char*,int,int);
 Item* sub_005C4710();void sub_005C4980();void sub_005C4CE0(const char*,const char*,Item*);
};
struct Items{void sub_005C50B0(Item*);Item* sub_0058E810(const char*);void sub_005C5ED0();};
struct Menu{char pad[20];Items items;Menu* sub_005C60A0(void*);void sub_005C5320();Item* sub_005DBF70(int,int);};
struct Control{Control* sub_005C45F0();void sub_005C4670(int,int,int);void sub_005C4700(int*);};
struct HUDElement2{bool ActivateElement(int);};
struct Obj:HUDElement2{
 char pad[96];unsigned char flags;char pad61[7];int field68;Menu* menu;Item*item;Control* control;char pad78[16];int value88,time8c;
 void sub_005B7EC0(int);void sub_005B8EA0();void sub_005B65D0();bool sub_005B92F0(int);
};
bool Obj::sub_005B92F0(int a){
 if(HUDElement2::ActivateElement(a))return true;
 if(DAT_00825A78)DAT_00825A78->set(1,1);
 Con::evaluate(DAT_00751850,0,0,0,-1);
 Con::evaluate(DAT_0073DBBC,0,0,0,-1);
 Con::evaluate(DAT_00751844,0,0,0,-1);
 DAT_0080AC04->sub_004366C0(0,DAT_00751820);
 void* heap=sub_0043CC30(DAT_007D479C);
 Menu* m=(Menu*)sub_0043CE20(68,heap);
 if(m)m=m->sub_005C60A0(heap);else m=0;
 menu=m;
 Items* items=&m->items;
 for(int i=0;i<10;++i){
 Item* row=(Item*)sub_0043CE20(64,heap);
 if(row)row=row->sub_005B6730(sub_00438F20(sub_004C0D70(DAT_007517F8,i+1)),sub_00438F20(sub_004C0D70(DAT_0075180C,i+1)),0,i);else row=0;
 items->sub_005C50B0(row);
 }
 items->sub_0058E810(sub_00438F20(DAT_007517E4))->sub_005C4980();
 time8c=sub_00431600();
 sub_005B7EC0(-1);
 items->sub_005C5ED0();menu->sub_005C5320();
 Item* x=(Item*)sub_0043CE20(40,heap);
 if(x)x=x->sub_005C4710();else x=0;item=x;
 item->sub_005C4CE0(sub_00438F20(DAT_007517C4),sub_00438F20(DAT_007517D4),menu->sub_005DBF70(10,0));
 sub_004A4500(DAT_0074E81C);
 sub_005B8EA0();sub_005B65D0();flags|=1;value88=0;
 Control* c=(Control*)sub_0043CE20(76,heap);
 if(c)c=c->sub_005C45F0();else c=0;control=c;
 control->sub_005C4670(1,0,0);
 control->sub_005C4700(&field68);
 return false;
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_00 (0x005B9520, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ViceCopHUD::vfunc_02 (0x001B2250), which was matched first;
// its addresses and names were swapped for this function's.
// PimpYourMansionHUD::vfunc_00 (0x005B9520, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B8CA0(int);
};

class PimpYourMansionHUD
{
public:
    virtual void vfunc_00();
};

void PimpYourMansionHUD::vfunc_00()
{
    ((Object*)(int)this + -104)->sub_005B8CA0(0);
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_01 (0x005B9530, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ViceCopHUD::vfunc_02 (0x001B2250), which was matched first;
// its addresses and names were swapped for this function's.
// PimpYourMansionHUD::vfunc_01 (0x005B9530, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B8D20(int);
};

class PimpYourMansionHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void PimpYourMansionHUD::vfunc_01()
{
    ((Object*)(int)this + -104)->sub_005B8D20(0);
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_46 (0x005BDA90, 66 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a new entry from a template with the current flag byte set, registers it, and returns its id.
// ============================================================================
// bin: pc
// va: 0x005BDA90
// what: Creates a new entry from a template with the current flag byte set, registers it, and returns its id.
// how: read
// tool: gemini-4 (high effort)
struct S34
{
    char a[28];
    unsigned char b;
    char c[5];
};

extern "C" S34 DAT_00752080;
extern "C" unsigned char DAT_007F5A6C;

class Class_005BDA90
{
public:
    int sub_005BDA90();
    int sub_005A4400();
    void sub_005A3C40(int, S34*);
};

int Class_005BDA90::sub_005BDA90()
{
    int id = sub_005A4400();
    S34 s = DAT_00752080;
    s.b = DAT_007F5A6C;
    sub_005A3C40(id, &s);
    return id;
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_29 (0x005BDAE0, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes two stored values by looking them up in game data at startup.
// ============================================================================
// bin: pc
// va: 0x005BDAE0
// what: Initializes two stored values by looking them up in game data at startup.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_001B7030 (0x001B7030), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005BDAE0 (0x005BDAE0, 45 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007520A4[];
extern "C" char DAT_007520B0[];
extern "C" void __cdecl sub_005A3870(void);
extern "C" int __cdecl sub_00438F20(int);

class Class_005BDAE0
{
public:
    void sub_005BDAE0();
    char m_pad00[0x80];
    int m_Field80; // +0x80
    int m_Field84; // +0x84
};

void Class_005BDAE0::sub_005BDAE0()
{
    sub_005A3870();
    m_Field80 = sub_00438F20((int)DAT_007520B0);
    m_Field84 = sub_00438F20((int)DAT_007520A4);
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_35 (0x005BDB10, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates and starts a resource object for this entity, choosing one of two setup paths by the flag.
// ============================================================================
// bin: pc
// va: 0x005BDB10
// what: Creates and starts a resource object for this entity, choosing one of two setup paths by the flag.
// tool: claude-haiku
extern "C" void* __stdcall sub_00430570(int a, void* b, int c);

struct Res_005BDB10 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj_005BDB10 {
  char m_pad00[0x64];
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005BDB10(int a1, int a2, int a3);
};

bool Obj_005BDB10::sub_005BDB10(int a1, int a2, int a3) {
  if (sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    void* p = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
    Res_005BDB10* r = (Res_005BDB10*)((void*(__stdcall*)(int, void*, int))sub_00430570)(0xd4, p, 0);
    r->sub_00430920();
    return false;
  }
  void* p2 = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
  Res_005BDB10* r2 = (Res_005BDB10*)((void*(__stdcall*)(int, void*))sub_00430570)(0xd4, p2);
  r2->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_54 (0x005BDBA0, 87 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: When the enabled bit is set, refreshes linked objects and adds a per-frame increment to a value until it reaches a cap.
// ============================================================================
// bin: pc
// va: 0x005BDBA0
// what: When the enabled bit is set, refreshes linked objects and adds a per-frame increment to a value until it reaches a cap.
// tool: claude-haiku
struct VA1 { virtual void v0(); virtual void v1(void* a); };
struct VA2 { virtual void v0(); virtual void v1(void* a, int b); };
struct Me { void sub_005A3990(void* a); };

struct Unk_005BDBA0
{
    char pad_00[0x60];   /* off 0x0 */
    unsigned char unk60; /* off 0x60 */
    char pad_61[0xB];    /* off 0x61 */
    void* unk6C;         /* off 0x6C */
    char pad_70[0x4];    /* off 0x70 */
    void* unk74;         /* off 0x74 */
    char pad_78[0x10];   /* off 0x78 */
    float unk88;         /* off 0x88 */
};

struct Unk_005BDBA0_2
{
    char pad_00[0x8];    /* off 0x0 */
    float unk08;         /* off 0x8 */
};

extern "C" float DAT_0074DD5C;

extern "C" void __fastcall sub_005BDBA0(Unk_005BDBA0* self, int unused, void* arg)
{
    if (self->unk60 & 1) {
        ((Me*)self)->sub_005A3990(arg);
        void* a = self->unk6C;
        if (a != 0) {
            ((VA1*)a)->v1(arg);
        }
        void* b = self->unk74;
        if (b != 0) {
            ((VA2*)b)->v1(arg, 0);
        }
        if (self->unk88 <= DAT_0074DD5C) {
            self->unk88 = ((Unk_005BDBA0_2*)arg)->unk08 + self->unk88;
        }
    }
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_00 (0x005BDC00, 37 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PimpYourMansionHUD::vfunc_00 (0x001BADF0), which was matched first;
// its addresses and names were swapped for this function's.
// PimpYourMansionHUD::vfunc_00 (0x005BDC00, 37 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005A42F0(int, int);
};

class PimpYourMansionHUD
{
public:
    virtual void vfunc_00(int a1, int a2);
};

void PimpYourMansionHUD::vfunc_00(int a1, int a2)
{
    if (a1 == 212) {
        a2 = 1;
        a1 = 1;
        ((Object*)(int)this + -100)->sub_005A42F0(a1, a2);
        return;
    }
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_00 (0x005BDCD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PimpYourMansionHUD::vfunc_00 (0x005BDCD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008285B4[];

class PimpYourMansionHUD
{
public:
    virtual void* vfunc_00();
};

void* PimpYourMansionHUD::vfunc_00()
{
    return DAT_008285B4;
}

// ============================================================================
// [VERIFIED] PimpYourMansionHUD::vfunc_01 (0x005BDD80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PimpYourMansionHUD::vfunc_01 (0x005BDD80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005BDCE0(void);
extern "C" void __cdecl sub_0043CE70(int);

class PimpYourMansionHUD
{
public:
    virtual void vfunc_00();
    virtual PimpYourMansionHUD* vfunc_01(int a1);
};

PimpYourMansionHUD* PimpYourMansionHUD::vfunc_01(int a1)
{
    sub_005BDCE0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

