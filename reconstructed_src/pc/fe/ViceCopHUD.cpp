// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ViceCopHUD.cpp (13 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 13 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_45 (0x005B1240, 125 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1240
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1240.cpp --va 0x005B1240 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@ViceCopHUD@@|vfunc_45@ViceCopHUD@' --size 125

// Same machine code as ViceCopHUD::vfunc_45 (0x001AE7A0), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_45 (0x005B1240, 125 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
    void sub_005AAB50(int);
    char pad_04[0x160]; /* off 0x4 */
    bool unk164;        /* off 0x164 */
};

extern "C" char DAT_0074FF9C[];
extern "C" int DAT_00827514;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class ViceCopHUD {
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
    virtual bool vfunc_45(int a1);
    char m_pad04[0x70];
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    char m_pad7C[0x4];
    int m_Field80; // +0x80
    int m_Field84; // +0x84
};

bool ViceCopHUD::vfunc_45(int a1) {
    int value, ptr;

    if (sub_005A44F0(a1)) {
        return true;
    }
    ((Object *)DAT_00827514)->sub_005AAB50(0);
    ((Object *)DAT_00827514)->unk164 = false;
    ptr = m_Field84;
    m_Field74 = 0;
    m_Field78 = 0;
    if (m_Field84) {
        ((Object *)ptr)->vfunc_00(1);
        m_Field84 = 0;
    }
    value = m_Field80;
    if (m_Field80 != 0) {
        ((Object *)value)->vfunc_00(1);
        m_Field80 = 0;
    }
    sub_004922D0((int)DAT_0074FF9C, 0, 0, 0, -1);
    return false;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_00 (0x005B1440, 28 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1440
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1440.cpp --va 0x005B1440 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@ViceCopHUD@@|vfunc_00@ViceCopHUD@' --size 28

// unit: same source as xb 0x001AE870 (ViceCopHUD::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int, int);
};

extern "C" char DAT_0074FDA4[];

struct Unk_005B1460 {
    char pad_00[0x18]; /* off 0x0 */
    void *unk18;       /* off 0x18 */
};

struct Unk_005B1460_2 {
    unsigned char unk00; /* off 0x0 */
    char pad_01[7];      /* off 0x1 */
};

class ViceCopHUD {
  public:
    virtual void vfunc_00();
};

void ViceCopHUD::vfunc_00() {
    Object *obj;

    if ((((Unk_005B1460_2 *)this)[-1].unk00 & 16) || ((Unk_005B1460 *)this)->unk18) {
        obj = (Object *)((Unk_005B1460 *)this)->unk18;
        obj->vfunc_02(0, (int)DAT_0074FDA4);
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_01 (0x005B1460, 28 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1460
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1460.cpp --va 0x005B1460 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@ViceCopHUD@@|vfunc_01@ViceCopHUD@' --size 28

// unit: same source as xb 0x001AE890 (ViceCopHUD::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int, int);
};

extern "C" char DAT_0074FDA4[];

struct Unk_005B1460 {
    char pad_00[0x18]; /* off 0x0 */
    void *unk18;       /* off 0x18 */
};

struct Unk_005B1460_2 {
    unsigned char unk00; /* off 0x0 */
    char pad_01[7];      /* off 0x1 */
};

class ViceCopHUD {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void ViceCopHUD::vfunc_01() {
    Object *obj;

    if ((((Unk_005B1460_2 *)this)[-1].unk00 & 16) || ((Unk_005B1460 *)this)->unk18) {
        obj = (Object *)((Unk_005B1460 *)this)->unk18;
        obj->vfunc_03(0, (int)DAT_0074FDA4);
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_44 (0x005B4AF0, 803 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates a two-item interface with paired value bindings, initializes its count display and action panel, and applies mode-specific controls.
// ============================================================================
// bin: pc
// va: 0x005B4AF0
// what: Creates a two-item interface with paired value bindings, initializes its count display and action panel, and applies mode-specific controls.
// tool: gpt-6-astra
// how: read

struct Widget;
struct Button;
struct Binding;
struct List {
 void sub_005C50B0(Button*);
 Widget* sub_0058E810(Widget*);
 void sub_005C5ED0();
};
struct Group {
 char pad[20];List list;char p15[0x27];bool flag;
 Group* sub_005C60A0(int);
 void sub_005C51E0(Binding*);
 void sub_005C5320();
};
struct Button {Button* sub_005B37C0(Widget*,Widget*,Widget*,const char*,Widget*,Widget*,Widget*);};
struct Binding {Binding* sub_005B16D0(void*,void*);};
struct Menu {Menu* sub_005C45F0();void sub_005C4670(int,bool,int);void sub_005C4700(int*);};
struct Token {void* sub_00430580();};
struct Widget {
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
virtual void v39(const char*,int,int);
void sub_005C4980();
};
extern "C" {
extern char* DAT_00827508;extern char* DAT_00827514;extern int DAT_007D4514;
int sub_0043CC30(int);
void* sub_0043CE20(int,int);
const char* sub_004C0D70(const char*,...);
Widget* sub_00438F20(const char*);
Token* __stdcall sub_00430570(int,int);
unsigned sub_00431600();
const char* sub_00437A40(unsigned,const char*,const char*);
void sub_00491A70(const char*,const char*);
extern const char DAT_00750D54[],DAT_00750D44[],DAT_00750D34[],DAT_00750D20[],DAT_00750D10[],DAT_00750CFC[],DAT_00750CE8[],DAT_00750CD8[],DAT_0072FC64[],DAT_0074C928[],DAT_0073BB10[],DAT_007352C0[],DAT_00750CB0[],DAT_00750C98[],DAT_00750C84[],DAT_00750C78[];
}
struct HUDElement2 {bool ActivateElement(int);};
struct Unk_005B4AF0 {
 char pad_00[0x68];   /* off 0x0 */
 int unk68;           /* off 0x68 */
 Widget* unk6C;       /* off 0x6C */
 char pad_70[4];      /* off 0x70 */
 unsigned unk74;      /* off 0x74 */
 unsigned unk78;      /* off 0x78 */
 bool unk7C;          /* off 0x7C */
 char pad_7D[3];      /* off 0x7D */
 Group* unk80;        /* off 0x80 */
 Menu* unk84;         /* off 0x84 */
 bool sub_005B4AF0(int);
};
bool Unk_005B4AF0::sub_005B4AF0(int arg0) {
 if(!unk7C)DAT_00827508[0x59]|=0x20;
 if(((HUDElement2*)this)->ActivateElement(arg0))return true;
 int pool=sub_0043CC30(DAT_007D4514);
 Group* p=(Group*)sub_0043CE20(0x44,pool);
 unk80=p?p->sub_005C60A0(pool):0;
 unk80->flag=false;
 List* list=&unk80->list;
 int index=1;
 for(int n=2;n;--n,++index) {
  if(list) {
   Button* b=(Button*)sub_0043CE20(0x50,pool);
   Button* result;
   if(b) result=b->sub_005B37C0(
    sub_00438F20(sub_004C0D70(DAT_00750CE8,index)),
    sub_00438F20(sub_004C0D70(DAT_00750CFC,index)),
    sub_00438F20(sub_004C0D70(DAT_00750D10,index)),
    sub_004C0D70(DAT_00750D20,index),
    sub_00438F20(sub_004C0D70(DAT_00750D34,index)),
    sub_00438F20(sub_004C0D70(DAT_00750D44,index)),
    sub_00438F20(sub_004C0D70(DAT_00750D54,index)));
   else result=0;
   list->sub_005C50B0(result);
  }
 }
 void* value20=sub_00430570(0x20,0)->sub_00430580();
 void* value22=sub_00430570(0x22,0)->sub_00430580();
 void* value21=sub_00430570(0x21,0)->sub_00430580();
 void* value23=sub_00430570(0x23,0)->sub_00430580();
 Binding* bind=(Binding*)sub_0043CE20(0x18,pool);
 unk80->sub_005C51E0(bind?bind->sub_005B16D0(value20,value21):0);
 bind=(Binding*)sub_0043CE20(0x18,pool);
 unk80->sub_005C51E0(bind?bind->sub_005B16D0(value22,value23):0);
 List* list2=&unk80->list;
 list2->sub_0058E810(sub_00438F20(DAT_00750CD8))->sub_005C4980();
 list->sub_005C5ED0();
 unk80->sub_005C5320();
 unsigned now=sub_00431600();
 unk74=now;unk78=now;
 if(unk6C)unk6C->v39(sub_00437A40(now,DAT_0074C928,DAT_0072FC64),0,1);
 unk80->sub_005C5320();
 sub_00491A70(DAT_00750CB0,unk7C?DAT_0073BB10:DAT_007352C0);
 Menu* menu=(Menu*)sub_0043CE20(0x4c,pool);
 unk84=menu?menu->sub_005C45F0():0;
 unk84->sub_005C4670(1,unk7C!=0,0);
 unk84->sub_005C4700(&unk68);
 Widget* widget0=sub_00438F20(DAT_00750C98);
 Widget* widget1=sub_00438F20(DAT_00750C84);
 if(unk7C){widget0->v17(0);widget1->v39(DAT_00750C78,0,0);}
 DAT_00827514[0x164]=1;
 return false;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_02 (0x005B4E20, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ViceCopHUD::vfunc_02 (0x001B2250), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_02 (0x005B4E20, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B3610(int);
};

class ViceCopHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

void ViceCopHUD::vfunc_02()
{
    ((Object*)(int)this + -104)->sub_005B3610(0);
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_03 (0x005B4E30, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005B4E30.cpp --va 0x005B4E30 --bin pc --match 'vfunc_03@ViceCopHUD@@|vfunc_03@ViceCopHUD@'
// bin: pc
// va: 0x005B4E30
// unit: byte twin of xb 0x001B2260 (ViceCopHUD::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ViceCopHUD::vfunc_03 (0x001B2260, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B3610(int);
};

class ViceCopHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
};

void ViceCopHUD::vfunc_03()
{
    ((Object*)(int)this + -104)->sub_005B3610(1);
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_00 (0x005D5360, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_00 (0x005D5360, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829DC8[];

class ViceCopHUD
{
public:
    virtual void* vfunc_00();
};

void* ViceCopHUD::vfunc_00()
{
    return DAT_00829DC8;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_29 (0x005D5370, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5370
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D5370.cpp --va 0x005D5370 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@ViceCopHUD@@|vfunc_29@ViceCopHUD@' --size 29

// Same machine code as ViceCopHUD::vfunc_29 (0x001C21F0), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_29 (0x005D5370, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005A3870(void);

class ViceCopHUD {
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
    virtual int vfunc_29();
    char m_pad04[0x68];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
};

int ViceCopHUD::vfunc_29() {
    int result;

    sub_005A3870();
    result = m_Field70;
    if (result) {
        result = sub_00438F20(result);
        m_Field6C = result;
    }
    return result;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_54 (0x005D5390, 69 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5390
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// ViceCopHUD::vfunc_54 (PC 0x005D5390, 69 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field80
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

struct Field84
{
    virtual void vfunc_00();
    virtual void vfunc_01(int, int);
};

extern "C" void __stdcall sub_005A3990(int);

class ViceCopHUD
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
    char m_pad61[0x1F];
    Field80* m_Field80; // +0x80
    Field84* m_Field84; // +0x84
};

void ViceCopHUD::vfunc_54(int a1)
{
    int r_edi;

    if (m_Field60 & 1) {
        r_edi = a1;
        sub_005A3990(a1);
        if (m_Field80) {
            m_Field80->vfunc_01(a1);
        }
        if (m_Field84) {
            m_Field84->vfunc_01(r_edi, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_35 (0x005D53E0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts or stops a resource helper on this entity depending on the flag, unless the base check already passes.
// ============================================================================
// bin: pc
// va: 0x005D53E0
// what: Starts or stops a resource helper on this entity depending on the flag, unless the base check already passes.
// tool: claude-haiku
extern "C" void* __stdcall sub_00430570(int a, void* b, int c);

struct Res_005D53E0 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj_005D53E0 {
  char m_pad00[0x64];
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005D53E0(int a1, int a2, int a3);
};

bool Obj_005D53E0::sub_005D53E0(int a1, int a2, int a3) {
  if (sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    void* p = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
    Res_005D53E0* r = (Res_005D53E0*)((void*(__stdcall*)(int, void*, int))sub_00430570)(0xc5, p, 0);
    r->sub_00430920();
    return false;
  }
  void* p2 = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
  Res_005D53E0* r2 = (Res_005D53E0*)((void*(__stdcall*)(int, void*))sub_00430570)(0xc5, p2);
  r2->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_36 (0x005D5450, 71 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5450
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D5450.cpp --va 0x005D5450 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_36@ViceCopHUD@@|vfunc_36@ViceCopHUD@' --size 71

// unit: same source as xb 0x001C22C0 (ViceCopHUD::vfunc_36): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ViceCopHUD::vfunc_36 (0x001C22C0, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_005A69F0(int);
};

extern "C" int DAT_00827508;
extern "C" bool __stdcall sub_005A42F0(int, int);

class ViceCopHUD {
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
    char m_pad04[0x78];
    bool m_Field7C; // +0x7C
};

bool ViceCopHUD::vfunc_36(int arg0, int arg1) {
    if (sub_005A42F0(arg0, arg1)) {
        return true;
    }
    if ((unsigned char)arg0) {
        if (!m_Field7C) {
            ((Object *)DAT_00827508)->sub_005A69F0(34);
        }
        return false;
    }
    m_Field7C = false;
    return false;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_00 (0x005D54A0, 59 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably, on message 197, sets a flag from the argument and notifies a related object.
// ============================================================================
// bin: pc
// va: 0x005D54A0
// what: Probably, on message 197, sets a flag from the argument and notifies a related object.
// tool: claude-haiku
class Vt {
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
    virtual void vfunc_36(int a1, int a2);
};

class Class_005D54A0 {
public:
    char m_pad00[0x18];
    bool m_Field18;

    void sub_005D54A0(int a1, int a2);
};

void Class_005D54A0::sub_005D54A0(int a1, int a2) {
    if (a1 == 0xC5) {
        if (a2) {
            m_Field18 = *(int*)(a2 + 8) > 0;
        }
        ((Vt*)((char*)this - 0x64))->vfunc_36(1, 1);
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_01 (0x005D5540, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_01 (0x005D5540, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D52D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class ViceCopHUD
{
public:
    virtual void vfunc_00();
    virtual ViceCopHUD* vfunc_01(int a1);
};

ViceCopHUD* ViceCopHUD::vfunc_01(int a1)
{
    sub_005D52D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

