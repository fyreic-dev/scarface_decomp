// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/DrugWarsHUD.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 10 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_45 (0x005B09A0, 234 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: DrugWarsHUD::DeactivateElement: unless the HUDElement2 base handles it, closes the teleport HUD part, hides and deletes its child objects, clears its four value
// ============================================================================
// bin: pc
// va: 0x005B09A0
// what: DrugWarsHUD::DeactivateElement: unless the HUDElement2 base handles it, closes the teleport HUD part, hides and deletes its child objects, clears its four values, turns its action map off and clears a flag of the global teleport HUD.
// tool: Claude Opus 5.5 (compiler study cs3: the kept bool)

class Deletable
{
public:
    virtual ~Deletable();
};

class Class_0043BDD0
{
public:
    ~Class_0043BDD0() { sub_0043BDD0(); }
    void sub_0043BDD0();
};

struct Panel
{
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
    virtual void vfunc_17(int);
};

struct TeleportHUD
{
    void sub_005AAB50(int);
    char m_pad00[0x164];
    bool m_Field164;
};
extern "C" TeleportHUD* DAT_00827514;

namespace Con {
const char* __cdecl evaluate(const char* text, int a2, int a3, int a4, int a5);
}

class HUDElement2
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
    virtual bool DeactivateElement(int a1);
};

class DrugWarsHUD : public HUDElement2
{
public:
    virtual bool DeactivateElement(int a1);
    char m_pad04[0x58];
    Class_0043BDD0* m_Field5C; // +0x5C
    char m_pad60[0xC];
    Deletable* m_Field6C; // +0x6C
    Deletable* m_Field70; // +0x70
    int m_Field74; // +0x74
    Deletable* m_Field78; // +0x78
    char m_pad7C[0x1C];
    Deletable* m_Field98[2]; // +0x98
    char m_padA0[0x8];
    Panel* m_FieldA8; // +0xA8
    int m_FieldAC[4]; // +0xAC
};

bool DrugWarsHUD::DeactivateElement(int a1)
{
    if (HUDElement2::DeactivateElement(a1)) {
        return true;
    }
    DAT_00827514->sub_005AAB50(0);
    if (m_FieldA8) {
        m_FieldA8->vfunc_17(0);
    }
    if (m_Field5C) {
        delete m_Field5C;
        m_Field5C = 0;
    }
    if (m_Field78) {
        delete m_Field78;
        m_Field78 = 0;
    }
    if (m_Field6C) {
        delete m_Field6C;
        m_Field6C = 0;
    }
    if (m_Field70) {
        delete m_Field70;
        m_Field70 = 0;
    }
    for (int i = 0; i < 2; i++) {
        if (m_Field98[i]) {
            delete m_Field98[i];
            m_Field98[i] = 0;
        }
    }
    for (int j = 0; j < 4; j++) {
        m_FieldAC[j] = 0;
    }
    m_Field74 = 0;
    Con::evaluate("DrugWarsHUD_SetActionMap( false );", 0, 0, 0, -1);
    DAT_00827514->m_Field164 = false;
    return false;
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_44 (0x005B4500, 702 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Creates a four-item interface group, two buttons, and an action panel, initializes the controls, and updates shared interface flags.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005B4500.cpp --va 0x005B4500 --bin pc --match sub_005B4500@Obj
// bin: pc
// what: Creates a four-item interface group, two buttons, and an action panel, initializes the controls, and updates shared interface flags.
// va: 0x005B4500
// tool: gpt-6.1-sol
// how: read

extern "C" {
void* sub_0043CC30(const char*);
void* sub_0043CE20(unsigned,void*);
const char* sub_004C0D70(const char*,...);
const char* sub_00438F20(const char*);
extern const char* DAT_007D4514;
extern const char* DAT_007D4504;
extern char DAT_0072FC64[],DAT_00750C3C[],DAT_00750C28[],DAT_00750C14[],DAT_00750C04[],DAT_00750BF0[],DAT_00750BD8[],DAT_00750BC0[],DAT_00750BA0[];
extern char*DAT_00827508;extern char*DAT_00827514;
}
namespace Con{const char*evaluate(const char*,int,int,int,int);}
struct Window{Window*sub_0043BC60(const char*,const char*,int,int,int,int,int);};
struct Gen;
struct Entry{void sub_005C4980();};
struct List{
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6(int);
 void sub_005C50B0(Gen*);Entry*sub_0058E810(const char*);void sub_005C5ED0();
};
struct Gen{
 char pad[20];List list;
 Gen*sub_005C60A0(void*);
 Gen*sub_005B0EA0(const char*,const char*,const char*,const char*,const char*);
 Gen*sub_005B1210(int,int);
 void sub_005C51E0(Gen*);void sub_005C5320();void select(){list.v6(0);}
};
struct Button {
 virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4(float);virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11(int,int,int);virtual void v12(const char*,const char*);virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17(bool);
 Button*sub_005A24A0();void sub_005A2750(int,int,int);
};
struct Panel {Panel*sub_005C45F0();void sub_005C4670(int,int,int);void sub_005C4700(void*);};
struct HUDElement2 {char pad[0x5c];bool ActivateElement(int);};
struct Obj:HUDElement2{
 Window*f5c;char p60[8];int f68;Gen*f6c;char p70[8];Panel*f78;char p7c[28];Button*buttons[2];char pa0[8];Button*fa8;
 void sub_005B2A30();void sub_005B0AF0();bool sub_005B4500(int);
};
bool Obj::sub_005B4500(int a){
 DAT_00827508[0x59]|=0x20;
 if(ActivateElement(a))return true;
 void*pool=sub_0043CC30(DAT_007D4514);
 Window*w=(Window*)sub_0043CE20(0x270,pool);
 if(w)w=w->sub_0043BC60(DAT_0072FC64,DAT_007D4504,6,0,0,1,0);else w=0;
 f5c=w;
 Gen*p=(Gen*)sub_0043CE20(0x44,pool);
 Gen*r;if(p)r=p->sub_005C60A0(pool);else r=0;
 f6c=r;List*list=&r->list;
 for(int i=1;i-1<4;++i){
  if(list){
   Gen*p=(Gen*)sub_0043CE20(0x68,pool);Gen*r;
   if(p)r=p->sub_005B0EA0(sub_00438F20(sub_004C0D70(DAT_00750C28,i)),sub_00438F20(sub_004C0D70(DAT_00750C04,i)),sub_004C0D70(DAT_00750C14,i),sub_004C0D70(DAT_00750C28,i),sub_00438F20(sub_004C0D70(DAT_00750C3C,i)));else r=0;
   list->sub_005C50B0(r);
  }
  Gen*q=(Gen*)sub_0043CE20(0x10,pool);Gen*v;
  if(q)v=q->sub_005B1210(i-1,-1);else v=0;
  f6c->sub_005C51E0(v);
 }
 List*list2=&f6c->list;
 list2->sub_0058E810(sub_00438F20(DAT_00750BF0))->sub_005C4980();
 list->sub_005C5ED0();f6c->sub_005C5320();f6c->select();
 int i=1;
 Button**entry=buttons;
 for(int n=2;n;--n,++entry,++i){
  Button*&slot=*entry;
  Button*q=(Button*)sub_0043CE20(0x2c,pool);Button*v;
  if(q)v=q->sub_005A24A0();else v=0;
  slot=v;
  slot->v12(sub_004C0D70(DAT_00750BC0,i),sub_004C0D70(DAT_00750BD8,i));
  slot->v11(50,0,0);slot->sub_005A2750(20,20,20);
 }
 buttons[0]->v4(1.5f);buttons[0]->v4(1.4f);
 sub_005B2A30();sub_005B0AF0();
 if(fa8)fa8->v17(true);
 Con::evaluate(DAT_00750BA0,0,0,0,-1);
 Panel*q=(Panel*)sub_0043CE20(0x4c,pool);Panel*v;
 if(q)v=q->sub_005C45F0();else v=0;
 f78=v;v->sub_005C4670(1,0,0);f78->sub_005C4700(&f68);
 DAT_00827514[0x164]=1;return false;
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_00 (0x005B51D0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DrugWarsHUD::vfunc_00 (0x001B2610), which was matched first;
// its addresses and names were swapped for this function's.
// DrugWarsHUD::vfunc_00 (0x005B51D0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B47C0();
};

class DrugWarsHUD
{
public:
    virtual void vfunc_00();
};

void DrugWarsHUD::vfunc_00()
{
    ((Object*)(int)this + -104)->sub_005B47C0();
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_01 (0x005B51E0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DrugWarsHUD::vfunc_00 (0x001B2610), which was matched first;
// its addresses and names were swapped for this function's.
// DrugWarsHUD::vfunc_01 (0x005B51E0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B4830();
};

class DrugWarsHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void DrugWarsHUD::vfunc_01()
{
    ((Object*)(int)this + -104)->sub_005B4830();
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_00 (0x005C33D0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// DrugWarsHUD::vfunc_00 (0x005C33D0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829034[];

class DrugWarsHUD
{
public:
    virtual void* vfunc_00();
};

void* DrugWarsHUD::vfunc_00()
{
    return DAT_00829034;
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_29 (0x005C33E0, 183 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably runs a setup step, then stores lookups of named resources into eight fields and a four-entry array.
// ============================================================================
// bin: pc
// va: 0x005C33E0
// what: Probably runs a setup step, then stores lookups of named resources into eight fields and a four-entry array.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_00753580[];
extern "C" char DAT_00753594[];
extern "C" char DAT_007535A4[];
extern "C" char DAT_007535BC[];
extern "C" char DAT_007535D0[];
extern "C" char DAT_007535E8[];
extern "C" char DAT_00753604[];
extern "C" char DAT_00753620[];
extern "C" char DAT_00753638[];
extern "C" int __cdecl sub_00438F20(char* s);
extern "C" int __cdecl sub_004C0D70(char* s, int n);

class Class_005C33E0
{
public:
    void sub_005C33E0();
    void sub_005A3870();
    char m_pad00[0x7C];
    int m_Field7C;
    int m_Field80;
    int m_Field84;
    int m_Field88;
    int m_Field8C;
    int m_Field90;
    int m_Field94;
    char m_pad98[0x10];
    int m_FieldA8;
    int m_FieldAC[4];
};

void Class_005C33E0::sub_005C33E0()
{
    sub_005A3870();
    m_Field7C = sub_00438F20(DAT_00753638);
    m_Field80 = sub_00438F20(DAT_00753620);
    m_Field84 = sub_00438F20(DAT_00753604);
    m_Field88 = sub_00438F20(DAT_007535E8);
    m_Field8C = sub_00438F20(DAT_007535D0);
    m_Field90 = sub_00438F20(DAT_007535BC);
    m_Field94 = sub_00438F20(DAT_007535A4);
    m_FieldA8 = sub_00438F20(DAT_00753594);
    for (int i = 0; i < 4; i++) {
        m_FieldAC[i] = sub_00438F20((char*)sub_004C0D70(DAT_00753580, i + 1));
    }
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_54 (0x005C34A0, 127 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C34A0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C34A0.cpp --va 0x005C34A0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_54@DrugWarsHUD@@|vfunc_54@DrugWarsHUD@' --size 127

// unit: same source as xb 0x00192E70 (DrugWarsHUD::vfunc_54): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Field5C
{
    bool sub_0043AED0();
    void sub_0043B7C0(int);
};

struct Field98
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int);
};

struct Field9C
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int);
};

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

struct Object2
{
    virtual void vfunc_00();
    virtual void vfunc_01(int, int);
};

extern "C" void __stdcall sub_005A3990(int);

class DrugWarsHUD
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
    char m_pad04[0x58];
    Field5C* m_Field5C; // +0x5C
    unsigned char m_Field60; // +0x60
    char m_pad61[0xF];
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    char m_pad7C[0x1C];
    Field98* m_Field98; // +0x98
    Field9C* m_Field9C; // +0x9C
    char m_padA0[0x1C];
    bool m_FieldBC; // +0xBC
};

void DrugWarsHUD::vfunc_54(int arg0)
{
    sub_005A3990(arg0);
    if (m_Field60 & 1) {
        if (m_Field74) {
            ((Object*)m_Field74)->vfunc_01(arg0);
        }
        if (m_Field78) {
            ((Object2*)m_Field78)->vfunc_01(arg0, 0);
        }
        if (m_Field74 == m_Field70) {
            m_Field98->vfunc_06(arg0);
            m_Field9C->vfunc_06(arg0);
        }
        if (m_FieldBC) {
            if (m_Field5C) {
                if (!m_Field5C->sub_0043AED0()) {
                    return;
                }
                m_Field5C->sub_0043B7C0(0);
            }
            m_FieldBC = false;
        }
    }
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_35 (0x005C3520, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts or stops a helper object for this entity based on the flag, returning early if the base check passes.
// ============================================================================
// bin: pc
// va: 0x005C3520
// what: Starts or stops a helper object for this entity based on the flag, returning early if the base check passes.
// tool: claude-haiku
extern "C" void* __stdcall sub_00430570(int, int, int);

struct Obj430
{
    void sub_00430920();
    void sub_004309D0();
};

class Class_005C3520
{
public:
    bool sub_005C3520(int a1, int a2, int a3);
    bool sub_005A3AF0(int a1, int a2, int a3);
};

bool Class_005C3520::sub_005C3520(int a1, int a2, int a3)
{
    if (sub_005A3AF0(a1, 0, 0)) {
        return true;
    }
    if ((char)a1) {
        void* p = this ? (char*)this + 0x64 : 0;
        void* r = sub_00430570(0xcd, (int)p, 0);
        ((Obj430*)r)->sub_00430920();
        return false;
    }
    void* p = this ? (char*)this + 0x64 : 0;
    void* r = ((void* (__stdcall*)(int, int))sub_00430570)(0xcd, (int)p);
    ((Obj430*)r)->sub_004309D0();
    return false;
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_00 (0x005C35D0, 41 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as DrugWarsHUD::vfunc_00 (0x00192F60), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C35D0
// what: Drug wars HUD: shows itself on message 205.
// how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24(int, int);
};

extern "C" void __fastcall sub_005C35D0(char* value, int unused, int value2, int value3)
{
    if (value2 == 205) {
        value3 = 1;
        value2 = 1;
        ((VObject*)((int)value + -100))->Unk_24(value2, value3);
        return;
    }
    return;
}

// ============================================================================
// [VERIFIED] DrugWarsHUD::vfunc_01 (0x005C36B0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// DrugWarsHUD::vfunc_01 (0x005C36B0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005C3340(void);
extern "C" void __cdecl sub_0043CE70(int);

class DrugWarsHUD
{
public:
    virtual void vfunc_00();
    virtual DrugWarsHUD* vfunc_01(int a1);
};

DrugWarsHUD* DrugWarsHUD::vfunc_01(int a1)
{
    sub_005C3340();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

