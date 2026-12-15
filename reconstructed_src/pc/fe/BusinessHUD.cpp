// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/BusinessHUD.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_45 (0x005B1DF0, 128 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1DF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1DF0.cpp --va 0x005B1DF0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@BusinessHUD@@|vfunc_45@BusinessHUD@' --size 128

// origin-tool: Claude Opus 5.5

// sub_005B1DF0 (PC 0x005B1DF0, 128 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
};

struct Unk_005B1DF0_Owner {
    void sub_005AAB50(int);
    char pad_00[0x164];   /* off 0x0 */
    unsigned char unk164; /* off 0x164 */
};

extern "C" char DAT_0075024C[];
extern "C" char DAT_00750274[];
extern "C" int DAT_00827514;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class Class_005B1DF0 {
  public:
    bool sub_005B1DF0(int a1);
    char m_pad00[0x6C];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    char m_pad74[0xC];
    int m_Field80; // +0x80
};

bool Class_005B1DF0::sub_005B1DF0(int a1) {
    int value;
    Object *ptr;

    if (sub_005A44F0(a1)) {
        return true;
    }
    value = 0;
    ((Unk_005B1DF0_Owner *)DAT_00827514)->sub_005AAB50(0);
    ptr = (Object *)m_Field6C;
    m_Field80 = 0;
    if (m_Field6C) {
        ((Object *)ptr)->vfunc_00(1);
        m_Field6C = 0;
    }
    ptr = (Object *)m_Field70;
    if (m_Field70 != value) {
        ((Object *)ptr)->vfunc_00(1);
        m_Field70 = value;
    }
    sub_004922D0((int)DAT_00750274, value, value, value, -1);
    ((Unk_005B1DF0_Owner *)DAT_00827514)->unk164 = (unsigned char)value;
    sub_004922D0((int)DAT_0075024C, value, value, value, -1);
    return false;
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_44 (0x005B5220, 749 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Builds three interface items and an optional extra item, installs their actions, applies the selected mode, and initializes the action panel.
// ============================================================================
// bin: pc
// va: 0x005B5220
// what: Builds three interface items and an optional extra item, installs their actions, applies the selected mode, and initializes the action panel.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B5220.cpp --va 0x005B5220 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'

struct UI {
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
virtual void v17(int);
 void sub_005C4980();
};
struct Item {
 char pad[0x4c]; int index;
 Item* sub_005B1F00(UI*,UI*,UI*);
 Item* sub_005B2030(UI*,UI*,const char*,const char*);
};
struct Action {
 Action* sub_005B22B0(int,int,bool);
 Action* sub_005B22E0(int,bool);
 void sub_005C4510(int);
};
struct List {
 void sub_005C50B0(Item*);
 UI* sub_0058E810(UI*);
 void sub_005C5ED0();
};
struct Gen {
 char p[0x14]; List list;
 Gen* sub_005C60A0(int);
 void sub_005C51E0(Action*);
 void sub_005C5320();
};
struct Flow {
 Flow* sub_005C45F0();
 void sub_005C4670(int,int,int);
 void sub_005C4700(void*);
};
struct Query { int sub_00430580(int,int); };
struct HUDElement2 { bool ActivateElement(int); };
struct Self:HUDElement2 {
 char p[0x6c]; Gen* gen; Flow* flow; int mode; unsigned char p78,flag79;short p7a;int query;
 bool sub_005B5220(int);
 void sub_005B4270(); void sub_005B4E40();
};
struct Game {char p[0x59];unsigned char flags;};
struct Screen{char p[0x164];unsigned char active;};
namespace Con { const char* __cdecl evaluate(const char*,int,int,int,int); }
bool __cdecl IsNonEmptyNonExcludedName(const char*);
extern "C" {
 extern Game* DAT_00827508;
 extern Screen* DAT_00827514;
 extern int DAT_007D4514;
 extern char DAT_0074FFFC[],DAT_00750F1C[],DAT_00750F0C[],DAT_00750EFC[],DAT_00750EEC[],DAT_00750EE0[],DAT_00750ED0[],DAT_00750EBC[],DAT_007502EC[],DAT_00750EAC[],DAT_00750E94[],DAT_00750E74[];
 int __cdecl sub_0043CC30(int);
 Query* __cdecl sub_00430570();
 void* __cdecl sub_0043CE20(int,int);
 const char* __cdecl sub_004C0D70(const char*,...);
 UI* __cdecl sub_00438F20(const char*);
}
bool Self::sub_005B5220(int arg){
 DAT_00827508->flags|=0x20;
 if(HUDElement2::ActivateElement(arg))return true;
 int pool=sub_0043CC30(DAT_007D4514);
 query=sub_00430570()->sub_00430580(0x95,0);
 Gen*g=(Gen*)sub_0043CE20(0x44,pool);
 if(g) g=g->sub_005C60A0(pool); else g=0;
 gen=g;
 List*list=&g->list;
 bool flag=IsNonEmptyNonExcludedName(Con::evaluate(DAT_0074FFFC,0,0,0,-1));
 mode=flag?6:0;
 for(int i=1,n=3;n;--n,++i){
   if(list){
     Item*r=(Item*)sub_0043CE20(0x3c,pool);
     if(r) r=r->sub_005B1F00(sub_00438F20(sub_004C0D70(DAT_00750EFC,i)),sub_00438F20(sub_004C0D70(DAT_00750F0C,i)),sub_00438F20(sub_004C0D70(DAT_00750F1C,i))); else r=0;
     list->sub_005C50B0(r);
   }
 }
 for(int j=0;j<3;++j){
   Action*a=(Action*)sub_0043CE20(0x14,pool);
   if(a)a=a->sub_005B22B0(1,j,flag);else a=0;
   gen->sub_005C51E0(a);
 }
 if(list && query==0){
   Item*r=(Item*)sub_0043CE20(0x50,pool);
   if(r)r=r->sub_005B2030(sub_00438F20(DAT_00750EBC),sub_00438F20(DAT_00750ED0),DAT_00750EE0,DAT_00750EEC);else r=0;
   if(query>0)r->index=query-1;
   list->sub_005C50B0(r);
   Action*a=(Action*)sub_0043CE20(0x28,pool);
   if(a)a=a->sub_005B22E0(r->index,flag);else a=0;
   if(query>0)a->sub_005C4510(0);
   gen->sub_005C51E0(a);
 }else{
   UI*p=sub_00438F20(DAT_007502EC);if(p)p->v17(0);
 }
 List*list2=&gen->list;
 list2->sub_0058E810(sub_00438F20(DAT_00750EAC))->sub_005C4980();
 list->sub_005C5ED0();
 gen->sub_005C5320();
 if(!flag)Con::evaluate(DAT_00750E94,0,0,0,-1);
 else {sub_005B4270();sub_005B4E40();}
 Con::evaluate(DAT_00750E74,0,0,0,-1);
 flag79=0;
 Flow*f=(Flow*)sub_0043CE20(0x4c,pool);
 if(f)f=f->sub_005C45F0();else f=0;
 flow=f;
 f->sub_005C4670(1,0,0);
 flow->sub_005C4700((char*)this+0x68);
 DAT_00827514->active=1;
 return false;
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_00 (0x005B5650, 48 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Notifies the owned object when a flag is set and the stored value is nonzero.
// ============================================================================
// bin: pc
// va: 0x005B5650
// what: Notifies the owned object when a flag is set and the stored value is nonzero.
// tool: claude-haiku
extern "C" char DAT_0074FDA4;

struct Obj
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int, int);
};

struct Outer
{
    char m_pad00[0x60];
    unsigned char m_Field60; // +0x60
    char m_pad61[0xB];
    Obj* m_Field6C; // +0x6C
    void sub_005B4270();
    void sub_005B4E40();
};

class Class_005B5650
{
public:
    void sub_005B5650();
    char m_pad00[0x4];
    int m_Field04; // +0x04
};

void Class_005B5650::sub_005B5650()
{
    Outer* s = (Outer*)((char*)this - 0x68);
    if (m_Field04 != 0) {
        if (s->m_Field60 & 0x10) {
            s->m_Field6C->vfunc_02(0, (int)&DAT_0074FDA4);
            s->sub_005B4270();
            s->sub_005B4E40();
        }
    }
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_01 (0x005B5680, 48 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Toggles this entry when its enabled bit is set, notifying its owner and refreshing two related states.
// ============================================================================
// bin: pc
// va: 0x005B5680
// what: Toggles this entry when its enabled bit is set, notifying its owner and refreshing two related states.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_005B5680.cpp --va 0x005B5680 --bin pc --match 'sub_005B5680' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// unit: same source as xb 0x001B3E30 (sub_001B3E30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_005B5680 (0x001B3E30, 48 bytes)

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int, int);
    void sub_005B4270();
    void sub_005B4E40();
};

struct Unk_005B5680 {
    char pad_00[0x60];   /* off 0x00 */
    unsigned char unk60; /* off 0x60 */
    char pad_61[0xB];    /* off 0x61 */
    Object *unk6C;       /* off 0x6C */
    void sub_005B4270();
    void sub_005B4E40();
};

extern "C" char DAT_0074FDA4[]; // "toggle"

class Class_005B5680 {
  public:
    void sub_005B5680();
    char m_pad00[0x4]; /* off 0x00 */
    int m_Field04;     /* off 0x04 */
};

void Class_005B5680::sub_005B5680() {
    Unk_005B5680 *ptr = (Unk_005B5680 *)((char *)this - 0x68);

    if (m_Field04 && (ptr->unk60 & 0x10)) {
        Object *obj = ptr->unk6C;
        obj->vfunc_03(0, (int)DAT_0074FDA4);
        ptr->sub_005B4270();
        ptr->sub_005B4E40();
    }
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_54 (0x005C2AE0, 57 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C2AE0
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// BusinessHUD::vfunc_54 (PC 0x005C2AE0, 57 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field6C
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

struct Field70
{
    virtual void vfunc_00();
    virtual void vfunc_01(int, int);
};

extern "C" void __stdcall sub_005A3990(int);

class BusinessHUD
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
    virtual void vfunc_54(int a1);
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0xB];
    Field6C* m_Field6C; // +0x6C
    Field70* m_Field70; // +0x70
};

void BusinessHUD::vfunc_54(int a1)
{
    int r_edi;

    if (m_Field60 & 1) {
        r_edi = a1;
        sub_005A3990(a1);
        if (m_Field6C) {
            m_Field6C->vfunc_01(a1);
        }
        if (m_Field70) {
            m_Field70->vfunc_01(r_edi, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_35 (0x005C2B20, 167 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C2B20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C2B20.cpp --va 0x005C2B20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@BusinessHUD@@|vfunc_35@BusinessHUD@' --size 167

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005C2B20 (PC 0x005C2B20, 167 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005C2B20 {
    void sub_00430920(int, int, int);
    void sub_004309D0(int, int);
};

extern "C" int __cdecl sub_00430570(void);
extern "C" int __stdcall sub_005A3AF0(int, int, int);

class Class_005C2B20 {
  public:
    bool sub_005C2B20(int arg0, int arg1, int arg2);
    char m_pad00[0x64]; /* off 0x0 */
    int m_Field64;      /* off 0x64 */
};

bool Class_005C2B20::sub_005C2B20(int arg0, int arg1, int arg2) {
    int value;

    value = sub_005A3AF0(arg0, 0, 0);
    if ((unsigned char)value) {
        return true;
    }
    if ((unsigned char)arg0) {
        if (this) {
            value = (int)(&m_Field64);
        } else {
            value = 0;
        }
        ((Unk_005C2B20 *)sub_00430570())->sub_00430920(200, value, 0);
        if (this) {
            value = (int)(&m_Field64);
        } else {
            value = 0;
        }
        ((Unk_005C2B20 *)sub_00430570())->sub_00430920(202, value, 0);
        return false;
    }
    if (this) {
        value = (int)(&m_Field64);
    } else {
        value = 0;
    }
    ((Unk_005C2B20 *)sub_00430570())->sub_004309D0(200, value);
    if (this) {
        value = (int)(&m_Field64);
    } else {
        value = 0;
    }
    ((Unk_005C2B20 *)sub_00430570())->sub_004309D0(202, value);
    return false;
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_00 (0x005C2BD0, 79 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Handles two game messages, setting a flag from a count value and passing the count to the linked object.
// ============================================================================
// bin: pc
// va: 0x005C2BD0
// what: Handles two game messages, setting a flag from a count value and passing the count to the linked object.
// tool: claude-haiku
struct Obj_005C2BD0
{
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void v36(int a, int b);
    void sub_005B55F0(int a);
};

struct Arg_005C2BD0
{
    char m_pad00[0x8];
    int m_Field08;
};

class Class_005C2BD0
{
public:
    void sub_005C2BD0(int a1, int a2);
    char m_pad00[0x15];
    bool m_Field15;
};

void Class_005C2BD0::sub_005C2BD0(int a1, int a2)
{
    if (a1 == 200) {
        m_Field15 = ((Arg_005C2BD0*)a2)->m_Field08 > 0;
        ((Obj_005C2BD0*)((char*)this - 0x64))->v36(1, 1);
        return;
    }
    if (a1 == 202) {
        ((Obj_005C2BD0*)((char*)this - 0x64))->sub_005B55F0(((Arg_005C2BD0*)a2)->m_Field08);
    }
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_51 (0x005C2C20, 32 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BusinessHUD::vfunc_51 (0x00190830), which was matched first;
// its addresses and names were swapped for this function's.
// BusinessHUD::vfunc_51 (0x005C2C20, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00753094[];
extern "C" void __cdecl sub_0049B6A0(int, int, int, int);
extern "C" int __cdecl sub_0049BE20(int);

class BusinessHUD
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
};

void BusinessHUD::vfunc_51()
{
    sub_0049B6A0(sub_0049BE20((int)DAT_00753094), 500, 0, 0);
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_00 (0x005C2E40, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BusinessHUD::vfunc_00 (0x005C2E40, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00828F2C[];

class BusinessHUD
{
public:
    virtual void* vfunc_00();
};

void* BusinessHUD::vfunc_00()
{
    return DAT_00828F2C;
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_36 (0x005C3590, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BusinessHUD::vfunc_36 (0x001907C0), which was matched first;
// its addresses and names were swapped for this function's.
// BusinessHUD::vfunc_36 (0x005C3590, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005A69F0(int);
};

extern "C" int DAT_00827508;
extern "C" bool __stdcall sub_005A42F0(int, int);

class BusinessHUD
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
    virtual bool vfunc_36(int a1, int a2);
};

bool BusinessHUD::vfunc_36(int a1, int a2)
{
    if (sub_005A42F0(a1, a2)) {
        return true;
    }
    if ((unsigned char)a1) {
        ((Object*)DAT_00827508)->sub_005A69F0(34);
    }
    return false;
}

// ============================================================================
// [VERIFIED] BusinessHUD::vfunc_50 (0x005D0480, 34 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BusinessHUD::vfunc_50 (0x00190800), which was matched first;
// its addresses and names were swapped for this function's.
// BusinessHUD::vfunc_50 (0x005D0480, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00753094[];
extern "C" int __cdecl sub_0049BE20(int);
extern "C" void __cdecl sub_0049BF00(int, int, int, int, int);

class BusinessHUD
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
};

void BusinessHUD::vfunc_50()
{
    sub_0049BF00(sub_0049BE20((int)DAT_00753094), 500, 0, 3, 0);
}

