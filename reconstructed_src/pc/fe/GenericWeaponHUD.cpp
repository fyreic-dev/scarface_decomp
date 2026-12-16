// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/GenericWeaponHUD.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 14 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_29 (0x005A3390, 340 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes the HUD page, resolves eight named and twelve indexed widgets, then resolves and hides five numbered widgets.
// ============================================================================
// bin: pc
// va: 0x005A3390
// what: Refreshes the HUD page, resolves eight named and twelve indexed widgets, then resolves and hides five numbered widgets.
// tool: claude-haiku
// how: read

extern "C" int __cdecl sub_00438F20(...);
extern "C" int __cdecl sub_004C0D70(...);
extern "C" char DAT_0074DB4C[];
extern "C" char DAT_0074DB64[];
extern "C" char DAT_0074DB74[];
extern "C" char DAT_0074DB84[];
extern "C" char DAT_0074DB98[];
extern "C" char DAT_0074DBAC[];
extern "C" char DAT_0074DBBC[];
extern "C" char DAT_0074DBD0[];
extern "C" char DAT_0074DBDC[];
extern "C" char DAT_0074DBE4[];
extern "C" char DAT_0074DBEC[];
extern "C" char DAT_0074DBFC[];
extern "C" char DAT_0074DC08[];
extern "C" char DAT_0074DC14[];
extern "C" char DAT_0074DC28[];

struct Iface_005A3390
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17(int a);
};

class Class_005A3390
{
public:
    void sub_005A3390();
    void sub_005A3870();
    char m_pad00[0x6C];
    int m_Field6C;
    int m_Field70;
    int m_Field74;
    int m_Field78;
    int m_Field7C;
    int m_Field80;
    int m_Field84;
    int m_Field88;
    int m_Field8C[17];
    int m_FieldD0[5];
};

void Class_005A3390::sub_005A3390()
{
    sub_005A3870();
    m_Field6C = (int)sub_00438F20((int)DAT_0074DC28);
    m_Field70 = (int)sub_00438F20((int)DAT_0074DC14);
    m_Field74 = (int)sub_00438F20((int)DAT_0074DC08);
    m_Field78 = (int)sub_00438F20((int)DAT_0074DBFC);
    m_Field7C = (int)sub_00438F20((int)DAT_0074DBEC);
    m_Field80 = (int)sub_00438F20((int)DAT_0074DBE4);
    m_Field84 = (int)sub_00438F20((int)DAT_0074DBDC);
    m_Field88 = (int)sub_00438F20((int)DAT_0074DBD0);
    int i = 0;
    int* p = m_Field8C;
    do {
        p[2] = (int)sub_00438F20((int)sub_004C0D70((int)DAT_0074DBBC, i));
        p[0] = (int)sub_00438F20((int)sub_004C0D70((int)DAT_0074DBAC, i));
        p[4] = (int)sub_00438F20((int)sub_004C0D70((int)DAT_0074DB98, i));
        p[6] = (int)sub_00438F20((int)sub_004C0D70((int)DAT_0074DB84, i));
        p[10] = (int)sub_00438F20((int)sub_004C0D70((int)DAT_0074DB74, i));
        p[8] = (int)sub_00438F20((int)sub_004C0D70((int)DAT_0074DB64, i));
        i++;
        p++;
    } while (i < 2);
    int j = 0;
    int* q = m_FieldD0;
    do {
        int r = (int)sub_00438F20((int)sub_004C0D70((int)DAT_0074DB4C, j + 1));
        *q = r;
        ((Iface_005A3390*)r)->v17(0);
        q++;
        j++;
    } while (j < 5);
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_04 (0x005A34F0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericWeaponHUD::vfunc_04 (0x005A34F0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A38A0(void);

class GenericWeaponHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
};

void GenericWeaponHUD::vfunc_04()
{
    sub_005A38A0();
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_00 (0x005A35E0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GenericWeaponHUD::vfunc_00 (0x005A35E0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00827E7C[];

class GenericWeaponHUD
{
public:
    virtual void* vfunc_00();
};

void* GenericWeaponHUD::vfunc_00()
{
    return DAT_00827E7C;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_54 (0x005A36B0, 210 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates both HUD displays and resets the timer, sets the color and hides the display when the timer passes 2000.
// ============================================================================
// bin: pc
// va: 0x005A36B0
// verify: --match '?vfunc_54@GenericWeaponHUD@@'
// what: Updates both HUD displays and resets the timer, sets the color and hides the display when the timer passes 2000.
// tool: the portal starter code, rewritten by claude-opus-5-5 (swarm2 T7)

// GenericWeaponHUD::vfunc_54 (PC 0x005A36B0, 210 bytes)
// Swarm2 T7, PR #439. The packed color value was reviewed in PR #436.
// Names and types are provisional.

struct Field74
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

struct FieldCC
{
    bool sub_005C4640(int);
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


class GenericWeaponHUD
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
    virtual void vfunc_55();
    virtual void vfunc_56();
    virtual void vfunc_57();
    virtual void vfunc_58();
    virtual void vfunc_59();
    virtual void vfunc_60();
    virtual void vfunc_61();
    virtual void vfunc_62();
    void sub_005A3990(int);
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x13];
    Field74* m_Field74; // +0x74
    char m_pad78[0x54];
    FieldCC* m_FieldCC; // +0xCC
    char m_padD0[0x28];
    int m_FieldF8; // +0xF8
    char m_padFC[0x4];
    float m_Field100; // +0x100
    unsigned char m_Field104; // +0x104
    char m_pad105[0x3];
    struct Colour_005A36B0
    {
        union { unsigned int m_Value; unsigned char m_Bytes[4]; };
        void SetByte2(unsigned char v) { m_Value = (m_Value & 0xFF00FFFF) | ((unsigned int)v << 16); }
        void Reset() { SetByte2(100); m_Bytes[1] = 0; m_Bytes[0] = 0; }
    } m_Field108; // +0x108
};

void GenericWeaponHUD::vfunc_54(int a1)
{
    int r_edi;
    FieldCC* t5;

    if (!(m_Field60 & 1)) goto L_CE;
    r_edi = a1;
    if (*(int*)((int)this + (m_FieldF8 * 4) + 188)) {
        if (!m_FieldCC) goto L_4C;
        if (m_FieldCC->sub_005C4640(4)) goto L_4C;
        ((Object*)*(int*)((int)this + (m_FieldF8 * 4) + 188))->vfunc_01(a1);
    }
L_4C:
    sub_005A3990(r_edi);
    t5 = m_FieldCC;
    if ((int)m_FieldCC != 0) {
        ((Object2*)(int)t5)->vfunc_01(r_edi, 0);
    }
    if (m_Field104 != 0) {
        m_Field100 += *(float*)(r_edi + 8);
        if (m_Field100 >= 2000.0f) {
            m_Field100 = 0.0f;
            m_Field104 = 0;
            m_Field108.Reset();
            vfunc_62();
            m_Field74->vfunc_17(0);
        }
    }
L_CC:
L_CE:
    ;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_01 (0x005A3790, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GenericWeaponHUD::vfunc_01 (0x005A3790, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A35F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GenericWeaponHUD
{
public:
    virtual void vfunc_00();
    virtual GenericWeaponHUD* vfunc_01(int a1);
};

GenericWeaponHUD* GenericWeaponHUD::vfunc_01(int a1)
{
    sub_005A35F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_35 (0x005A3AF0, 191 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably sets or clears a state bit on the object, running enter or exit virtual hooks and returning a success flag.
// ============================================================================
// bin: pc
// va: 0x005A3AF0
// what: Probably sets or clears a state bit on the object, running enter or exit virtual hooks and returning a success flag.
// how: read
// tool: claude-haiku
class Obj_5A3AF0 {
public:
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8(); virtual void d9(); virtual void d10(); virtual void d11();
    virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15();
    virtual void d16(); virtual void d17(); virtual void d18(); virtual void d19();
    virtual void d20(); virtual void d21(); virtual void d22(); virtual void d23();
    virtual void d24(); virtual void d25(); virtual void d26(); virtual void d27();
    virtual void d28(); virtual void d29(); virtual void d30(); virtual void d31();
    virtual void d32(); virtual void d33(); virtual void d34(); virtual void d35();
    virtual void vf36(int a, int b);
    virtual void d37();
    virtual bool vf38();
    virtual void d39(); virtual void d40(); virtual void d41(); virtual void d42();
    virtual void d43(); virtual void d44(); virtual void d45(); virtual void d46();
    virtual void d47(); virtual void d48(); virtual void d49(); virtual void d50();
    virtual void d51(); virtual void d52(); virtual void d53(); virtual void d54();
    virtual void d55(); virtual void d56();
    virtual void vf57();
    virtual void vf58();

    char pad04[0x1c];
    int m20;
    char pad24[4];
    int m28;
    char pad2c[0x34];
    unsigned char m60;

    bool SetState(bool on, bool arg2, int c);
};

bool Obj_5A3AF0::SetState(bool on, bool arg2, int c)
{
    if ((((m60 >> 2) & 1) != 0) == on) {
        if (on) {
            if (arg2) {
                vf36(1, c);
            }
        } else {
            vf58();
        }
        return true;
    }
    if (on) {
        m60 = m60 | 4;
        m28 = -1;
        m20 = -2;
        if (!vf38()) {
            vf57();
        }
        if (arg2) {
            vf36(1, c);
        }
        return false;
    }
    m28 = 0;
    vf36(0, 1);
    if (m20 == -2 || m20 == -1) {
        m60 = m60 & 0xfb;
        return false;
    }
    return true;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_44 (0x005BAA00, 703 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Activates a HUD element, builds two groups of five menu entries and related controls, applies display settings, and refreshes the menu.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BAA00.cpp --va 0x005BAA00 --bin pc --match sub_005BAA00@Obj
// bin: pc
// what: Activates a HUD element, builds two groups of five menu entries and related controls, applies display settings, and refreshes the menu.
// va: 0x005BAA00
// tool: gpt-6-astra
// how: read

extern "C" {void*sub_0043CE20(unsigned,int);int sub_00431600();int sub_0043CC30(const char*);const char*sub_004C0D70(const char*,...);void*sub_00438F20(const char*);extern const char DAT_0073DBBC[],DAT_00751D60[],DAT_0072F918[],DAT_00751D4C[],DAT_00751D38[],DAT_00751D24[],DAT_00751D10[],DAT_00751CF8[],DAT_00751CE0[],DAT_00751CC8[],DAT_00751CB0[],DAT_00751C98[],DAT_00751C84[],DAT_00751C70[];}
namespace Con{void evaluate(const char*,int,int,int,int);}
inline void*operator new(unsigned n,int pool){return sub_0043CE20(n,pool);}
struct Class_005B9980{char pad[0x9c];Class_005B9980(int,void*,void*,void*,void*,void*,void*,void*,void*,void*,int);};
struct List{char pad[0x28];void sub_005C50B0(Class_005B9980*);void sub_005C5ED0();};
struct Class_005C60A0{char pad[0x14];List list;bool enabled;char gap[7];Class_005C60A0(int);void sub_005C5320();void*sub_005DBF70(int,int);};
struct Class_005C4710{char pad[0x28];Class_005C4710();void sub_005C4CE0(void*,void*,void*);};
struct Class_005C45F0{char pad[0x3e];bool active;char gap[0xd];Class_005C45F0();void sub_005C4670(int,int,int);void sub_005C4700(void*);};
struct Widget{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void enable(bool);};
struct HUDElement2{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual void v57();virtual void v58();virtual void v59();virtual void v60();virtual void group(int);char pad[0x5c];unsigned char flags;char gap[3];int color[4];Widget*widget;char pad78[0x44];bool ActivateElement(int);};
struct Obj:HUDElement2{Class_005C60A0*buttons[2];Class_005C4710*components[2];Class_005C45F0*special;char gapd0[0x14];int time;bool sub_005BAA00(int);void sub_005B96A0();};
bool Obj::sub_005BAA00(int a){
 if(HUDElement2::ActivateElement(a))return true;
 Con::evaluate(DAT_0073DBBC,0,0,0,-1);Con::evaluate(DAT_00751D60,0,0,0,-1);
 time=sub_00431600();int pool=sub_0043CC30(DAT_0072F918);
 for(int i=0;i<2;++i){
 buttons[i]=new(pool) Class_005C60A0(pool);buttons[i]->enabled=false;List*list=&buttons[i]->list;
 for(int j=1;j-1<5;++j){
 list->sub_005C50B0(new(pool) Class_005B9980(0,
 sub_00438F20(sub_004C0D70(DAT_00751C98,i,j)),
 sub_00438F20(sub_004C0D70(DAT_00751CB0,i,j)),
 sub_00438F20(sub_004C0D70(DAT_00751CC8,i,j)),
 sub_00438F20(sub_004C0D70(DAT_00751CE0,i,j)),
 sub_00438F20(sub_004C0D70(DAT_00751CF8,i,j)),
 sub_00438F20(sub_004C0D70(DAT_00751D10,i,j-1)),
 sub_00438F20(sub_004C0D70(DAT_00751D24,i,j-1)),
 sub_00438F20(sub_004C0D70(DAT_00751D38,i,j-1)),
 sub_00438F20(sub_004C0D70(DAT_00751D4C,i,j)),j-1));
 }
 group(i);list->sub_005C5ED0();buttons[i]->sub_005C5320();
 components[i]=new(pool) Class_005C4710();
 components[i]->sub_005C4CE0(sub_00438F20(sub_004C0D70(DAT_00751C70,i)),sub_00438F20(sub_004C0D70(DAT_00751C84,i)),buttons[i]->sub_005DBF70(5,1));
 }
 flags|=1;widget->enable(false);
 special=new(pool) Class_005C45F0();special->sub_005C4670(1,0,1);special->active=false;special->sub_005C4700(color);sub_005B96A0();return false;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_45 (0x005BACC0, 293 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Deactivates the HUD element, plays a state-selected sound or request, and destroys its menu objects and item storage.
// ============================================================================
// bin: pc
// va: 0x005BACC0
// what: Deactivates the HUD element, plays a state-selected sound or request, and destroys its menu objects and item storage.
// tool: gpt-6.1-sol
// how: read

struct Key64 { unsigned __int64 v; Key64* sub_0043FEE0(const char*); };
struct Key32 { int v; Key32* sub_004182B0(const char*); };
struct Obj { virtual void destroy(int)=0; };
struct Item { void sub_005E1BB0(); };
extern "C" {
extern const char DAT_00751DAC[],DAT_00751DA4[],DAT_00751D98[],DAT_00751D7C[],DAT_00745920[];
int sub_0049BE20(const char*);
bool sub_004A45C0(Key64*,Key32*,int,int,int,int);
void FrontendPlaySound(const char*);
void OperatorDelete(void*);
}
struct HUDElement2 { bool DeactivateElement(int); };
struct Self:HUDElement2 {
char pad[0x68]; int state; char pad2[0x50]; Obj* objects[2]; Item* items[2]; Obj* last; char pad3[0x2c]; bool flag;
bool sub_005BACC0(int);
};
bool Self::sub_005BACC0(int a) {
if (HUDElement2::DeactivateElement(a)) return true;
if(state==1) {
if(flag) {Key64 k;Key32 j;k.sub_0043FEE0(DAT_00751DAC);sub_004A45C0(&k,j.sub_004182B0(DAT_00751DA4),sub_0049BE20(DAT_00745920),0,0,1);}
else {Key64 k;Key32 j;k.sub_0043FEE0(DAT_00751DAC);sub_004A45C0(&k,j.sub_004182B0(DAT_00751D98),sub_0049BE20(DAT_00745920),0,0,1);}
} else if(state==2) FrontendPlaySound(DAT_00751D7C);
if(last) {last->destroy(1);last=0;}
Item** p=items; int n=2;
do {
Obj*& o=((Obj**)p)[-2];
if(o){o->destroy(1);o=0;}
Item* item=*p;
if(item){item->sub_005E1BB0();OperatorDelete(item);*p=0;}
++p;
}while(--n);
return false;
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_61 (0x005BADF0, 1124 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: GenericWeaponHUD: rebuilds one panel's weapon list from the weapon-menu script (image, prices, ammo, clip,
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BADF0.cpp --va 0x005BADF0 --bin pc --match '?vfunc_61@GenericWeaponHUD@'
// bin: pc
// va: 0x005BADF0
// what: GenericWeaponHUD: rebuilds one panel's weapon list from the weapon-menu script (image, prices, ammo, clip,
// what: count, upgrade level per row), adding the next upgrade as an extra entry on the top panel.
// tool: Claude Opus 5.5 (matching swarm)
// Written from SPEC-094 section 5 (docs/cleanroom) and the game's own code.

extern "C" __declspec(dllimport) int __cdecl atoi(const char* text);
extern "C" void* __cdecl AllocateInHeap(unsigned int size, int heap);
inline void* operator new(unsigned int size, int heap) { return AllocateInHeap(size, heap); }

int __cdecl sub_0043CC30(const char* name);             // the allocator for a name
const char* __cdecl sub_00491A70(const char* format, ...);  // script call with a format
bool __cdecl IsNonEmptyNonExcludedName(const char* text);

class Class_005C4DB0
{
public:
    void sub_005C4DB0(int count);
};

class GenericMenuClient;

class Class_005C51E0
{
public:
    void sub_005C51E0(void* entry);     // add an entry
    void sub_005C54F0();                // destroy all entries
    void sub_005C5320();                // refresh
    int sub_005DBF70();                 // number of entries
};

// GenericWeaponHUD::TonyPanelMenuItemData (the player's entry), named for its constructor.
class Class_005B9D70
{
public:
    Class_005B9D70(int weapon, int price, int ammo, int ammoKind, int ammoPrice, int clip, int count, int upgrade, bool next);
    char m_Pad00[0x30];
};
// GenericWeaponHUD::StreetPanelMenuItemData, named for its constructor.
class Class_005B9DD0
{
public:
    Class_005B9DD0(int weapon, int price, int ammo, int ammoKind, int ammoPrice, int clip, int count, int upgrade, bool next);
    char m_Pad00[0x30];
};
// GenericWeaponHUD::SatPhonePanelMenuItemData, named for its constructor.
class Class_005B9E30
{
public:
    Class_005B9E30(int weapon, int price, int ammo, int ammoKind, int ammoPrice, int clip, int count, int upgrade, bool next);
    char m_Pad00[0x30];
};
// GenericWeaponHUD::LockerPanelMenuItemData, named for its constructor.
class Class_005B9E90
{
public:
    Class_005B9E90(int weapon, int price, int ammo, int ammoKind, int ammoPrice, int clip, int count, int upgrade, bool next);
    char m_Pad00[0x30];
};

class GenericWeaponHUD
{
public:
    void vfunc_61(int panel);

    char m_Pad00[0x68];
    int m_ScreenKind;                       // +0x68
    char m_Pad6C[0xBC - 0x6C];
    Class_005C51E0* m_Lists[2];             // +0xBC
    Class_005C4DB0* m_ScrollBars[2];        // +0xC4
    char m_PadCC[0xF0 - 0xCC];
    int m_EntryCount[2];                    // +0xF0
};

void GenericWeaponHUD::vfunc_61(int panel)
{
    int allocator = sub_0043CC30("Front-end Modal");
    if (m_Lists[panel] == 0)
        return;
    m_Lists[panel]->sub_005C54F0();
    m_EntryCount[panel] = atoi(sub_00491A70("WM_GetWeaponCount(%i);", panel));
    for (int row = 0; row < m_EntryCount[panel]; row++) {
        int weapon = atoi(sub_00491A70("WM_GetInventoryData( %i, %i, %s );", panel, row, "\"image\""));
        int price = atoi(sub_00491A70("WM_GetInventoryData( %i, %i, %s );", panel, row, "\"price\""));
        int ammo = atoi(sub_00491A70("WM_GetInventoryData( %i, %i, %s );", panel, row, "\"ammo\""));
        int ammoKind = atoi(sub_00491A70("WM_GetAmmoType(%i);", weapon));
        int ammoRow = atoi(sub_00491A70("WM_GetAmmoIndexofWeapon(%i, %i);", panel, weapon));
        int ammoPrice = atoi(sub_00491A70("WM_GetWeaponData( %i, %i, %s );", panel, ammoRow, "\"price\""));
        int clip = atoi(sub_00491A70("WM_GetInventoryData( %i, %i, %s );", panel, row, "\"clipsize\""));
        int count = atoi(sub_00491A70("WM_GetInventoryData( %i, %i, %s );", panel, row, "\"count\""));
        int upgrade = atoi(sub_00491A70("WM_GetInventoryData( %i, %i, %s );", panel, row, "\"upgLevel\""));
        if (m_ScreenKind == 0) {
            if (panel == 0)
                m_Lists[panel]->sub_005C51E0(new (allocator) Class_005B9DD0(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade, false));
            else
                m_Lists[panel]->sub_005C51E0(new (allocator) Class_005B9D70(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade, false));
        } else if (m_ScreenKind == 1) {
            if (panel == 0)
                m_Lists[panel]->sub_005C51E0(new (allocator) Class_005B9E30(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade, false));
            else
                m_Lists[panel]->sub_005C51E0(new (allocator) Class_005B9E90(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade, false));
        } else if (m_ScreenKind == 2) {
            if (panel == 0)
                m_Lists[panel]->sub_005C51E0(new (allocator) Class_005B9E90(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade, false));
            else
                m_Lists[panel]->sub_005C51E0(new (allocator) Class_005B9D70(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade, false));
        }
        if ((m_ScreenKind == 0 || m_ScreenKind == 1) && panel == 0) {
            if (IsNonEmptyNonExcludedName(sub_00491A70("WM_IsNextUpgradeAvailable(%i, %i);", panel, weapon))) {
                price = atoi(sub_00491A70("WM_GetNextUpgradePrice(%i, %i);", panel, weapon));
                if (m_ScreenKind == 0)
                    m_Lists[0]->sub_005C51E0(new (allocator) Class_005B9DD0(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade + 1, true));
                else if (m_ScreenKind == 1)
                    m_Lists[0]->sub_005C51E0(new (allocator) Class_005B9E30(weapon, price, ammo, ammoKind, ammoPrice, clip, count, upgrade + 1, true));
            }
        }
    }
    if (m_ScrollBars[panel])
        m_ScrollBars[panel]->sub_005C4DB0(m_Lists[panel]->sub_005DBF70());
    m_Lists[panel]->sub_005C5320();
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_59 (0x005BB260, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BB260.cpp --va 0x005BB260 --bin pc --match 'vfunc_59@GenericWeaponHUD@@|vfunc_59@GenericWeaponHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005BB260
// unit: same source as xb 0x001B8460 (GenericWeaponHUD::vfunc_59): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GenericWeaponHUD::vfunc_59 (0x001B8460, 56 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074D020[];
extern "C" void __cdecl sub_004A44D0(int);

class GenericWeaponHUD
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
    void sub_005B96A0();
    char m_pad04[0xF4];
    int m_FieldF8; // +0xF8
};

void GenericWeaponHUD::vfunc_59()
{
    if (m_FieldF8) {
        m_FieldF8 = 0;
        sub_004A44D0((int)DAT_0074D020);
        vfunc_62();
        sub_005B96A0();
        return;
    }
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_60 (0x005BB2A0, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BB2A0.cpp --va 0x005BB2A0 --bin pc --match 'vfunc_60@GenericWeaponHUD@@|vfunc_60@GenericWeaponHUD@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005BB2A0
// unit: same source as xb 0x001B84A0 (GenericWeaponHUD::vfunc_60): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// GenericWeaponHUD::vfunc_60 (0x001B84A0, 57 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074D020[];
extern "C" void __cdecl sub_004A44D0(int);

class GenericWeaponHUD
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
    void sub_005B96A0();
    char m_pad04[0xF4];
    int m_FieldF8; // +0xF8
};

void GenericWeaponHUD::vfunc_60()
{
    if (m_FieldF8 != 1) {
        m_FieldF8 = 1;
        sub_004A44D0((int)DAT_0074D020);
        vfunc_62();
        sub_005B96A0();
        return;
    }
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_02 (0x005BB2E0, 145 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Moves the selected nonempty list backward when possible, updates the linked range display, and refreshes the owner.
// ============================================================================
// bin: pc
// va: 0x005BB2E0
// what: Moves the selected nonempty list backward when possible, updates the linked range display, and refreshes the owner.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00751908[];

struct Unk_005BB2E0 {
    virtual void v00();
    virtual void v01();
    virtual void v02(int a, void *b);
    char pad_04[0x10]; /* off 0x4 */
    int unk14;         /* off 0x14 */
    char pad_18[0x10]; /* off 0x18 */
    int unk28;         /* off 0x28 */
    char pad_2c[0x0c]; /* off 0x2c */
    int unk38;         /* off 0x38 */
    int sub_005DBF70();
    void sub_005C4D90(int a);
};

struct Unk_005BB2E0_3 {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void v48();
    virtual void v47();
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
    virtual void v62();
    void sub_005B96A0();
};

class Class_005BB2E0 {
  public:
    void sub_005BB2E0();
    char pad_00[0x58];      /* off 0x0 */
    Unk_005BB2E0 *unk58[2]; /* off 0x58 */
    Unk_005BB2E0 *unk60[2]; /* off 0x60 */
    char pad_68[0x2c];      /* off 0x68 */
    volatile int unk94;     /* off 0x94 */
};

void Class_005BB2E0::sub_005BB2E0() {
    int i = unk94;
    Unk_005BB2E0 *a = unk58[i];
    Unk_005BB2E0 *b = unk60[i];
    if (a == 0)
        return;
    if (b == 0)
        return;
    if (!a->sub_005DBF70())
        return;
    i = unk94;
    a = unk58[i];
    if (a->unk38 + a->unk28 <= 0)
        return;
    unk58[unk94]->v02(0, DAT_00751908);
    i = unk94;
    a = unk58[i];
    b = unk60[i];
    b->unk14 = a->unk38;
    i = unk94;
    a = unk58[i];
    b = unk60[i];
    b->sub_005C4D90(a->unk38 + a->unk28);
    Unk_005BB2E0_3 *base = (Unk_005BB2E0_3 *)((char *)this - 0x64);
    base->v62();
    base->sub_005B96A0();
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_03 (0x005BB380, 145 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Moves the selected list forward when below its last entry, updates the linked range display, and refreshes the owner.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005BB380.cpp --va 0x005BB380 --bin pc --match sub_005BB380@Class_005BB380
// bin: pc
// what: Moves the selected list forward when below its last entry, updates the linked range display, and refreshes the owner.
// va: 0x005BB380
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_00751908[];
extern "C" int __fastcall sub_005DBF70(void* self);
extern "C" void __fastcall sub_005B96A0(void* self);

struct SlotV_005BB380 {
    virtual void v1();
    virtual void v0();
    virtual void v2();
    virtual void v3(int a, char* b);
};

struct Slot_005BB380 : SlotV_005BB380 {
    char pad[0x28 - 4];
    int f28;
    int sub_005DBF70();
    __forceinline int end(){return f38+f28;}
    char pad2[0x38 - 0x2c];
    int f38;
};

struct Dst_005BB380 {
    char pad[0x14];
    int f14;
    void sub_005C4D90(int a);
};

struct Outer_005BB380 {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual void v57();virtual void v58();virtual void v59();virtual void v60();virtual void v61();virtual void v62();void sub_005B96A0();};

class Class_005BB380 {
public:
    char pad0[0x58];
    void* volatile arr[4];                   // +0x58 (arr[idx] and arr[idx+2] are the two tables)
    char pad1[0x94 - 0x68];
    int m94;                        // +0x94
    void sub_005BB380();
};

void Class_005BB380::sub_005BB380()
{
    int idx=m94;
    if(!arr[idx])return;
    if(!arr[idx+2])return;
    {
      Slot_005BB380*s=(Slot_005BB380*)arr[idx];
      int saved=s->f28;
      int r=s->sub_005DBF70();
      r-=1;
      if(s->f38+saved>=r)return;
    }
    ((Slot_005BB380*)arr[m94])->v3(0,DAT_00751908);
    ((Dst_005BB380*)arr[m94+2])->f14=((Slot_005BB380*)arr[m94])->f38;
    ((Dst_005BB380*)arr[m94+2])->sub_005C4D90(((Slot_005BB380*)arr[m94])->end());
    Outer_005BB380*o=(Outer_005BB380*)((char*)this-0x64);
    o->v62();
    o->sub_005B96A0();
}

// ============================================================================
// [VERIFIED] GenericWeaponHUD::vfunc_62 (0x005BB420, 199 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates two objects with selected and unselected values and stored component triples, then updates an optional third object.
// ============================================================================
// bin: pc
// va: 0x005BB420
// what: Updates two objects with selected and unselected values and stored component triples, then updates an optional third object.
// tool: gpt-6.1-sol
// how: read

extern "C" char DAT_0074c928;
extern "C" char DAT_0072fc64;
extern "C" int __cdecl sub_00437A40(int, void*, void*);

struct VO {
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0;
    virtual void v15() = 0; virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0; virtual void v28() = 0; virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31(char, char, char) = 0;
    virtual void v32(int) = 0;
    virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0; virtual void v36() = 0;
    virtual void v37() = 0; virtual void v38() = 0;
    virtual void v39(int,int,int) = 0;
};

struct S {
    char p0[0x6c];
    VO* o1;
    VO* o2;
    char p1[0x7c - 0x74];
    VO* o4;
    char p2[0xb4 - 0x80];
    VO* arr[2];
    char p3[0xe4 - 0xbc];
    int e4;
    char p4[0xf8 - 0xe8];
    int f8;
    char p5[0x108 - 0xfc];
    char bb[7];

    void sub_005BB420();
};

void S::sub_005BB420() {
    if (f8 == 0) {
        o1->v32(0xff);
        o2->v32(0xe1);
    } else {
        o1->v32(0xe1);
        o2->v32(0xff);
    }
    arr[f8]->v31(bb[2], bb[1], bb[0]);
    arr[f8 == 0]->v31(bb[6], bb[5], bb[4]);
    if (o4 != 0) {
        o4->v39(sub_00437A40(e4, &DAT_0074c928, &DAT_0072fc64), 0, 1);
    }
}

