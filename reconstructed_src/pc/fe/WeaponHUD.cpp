// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/WeaponHUD.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_00 (0x005D5580, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponHUD::vfunc_00 (0x005D5580, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829E20[];

class WeaponHUD
{
public:
    virtual void* vfunc_00();
};

void* WeaponHUD::vfunc_00()
{
    return DAT_00829E20;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_29 (0x005D5590, 166 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably looks up named resources and stores the results in seven fields and a three-entry array of slots.
// ============================================================================
// bin: pc
// va: 0x005D5590
// what: Probably looks up named resources and stores the results in seven fields and a three-entry array of slots.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl sub_004C0D70(int, int);
extern "C" char DAT_007562F8[];
extern "C" char DAT_00756308[];
extern "C" char DAT_00756318[];
extern "C" char DAT_00756328[];
extern "C" char DAT_00756338[];
extern "C" char DAT_00756348[];
extern "C" char DAT_00756358[];
extern "C" char DAT_00756360[];

class Class_005D5590
{
public:
    void sub_005D5590();
    void sub_005A3870();
    char m_pad00[0x68];
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    int m_Field7C; // +0x7C
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
};

void Class_005D5590::sub_005D5590()
{
    sub_005A3870();
    m_Field68 = sub_00438F20((int)DAT_00756360);
    m_Field6C = sub_00438F20((int)DAT_00756358);
    m_Field70 = sub_00438F20((int)DAT_00756348);
    m_Field80 = sub_00438F20((int)DAT_00756338);
    m_Field88 = sub_00438F20((int)DAT_00756328);
    m_Field84 = sub_00438F20((int)DAT_00756318);
    m_Field8C = sub_00438F20((int)DAT_00756308);
    int i = 0;
    int* p = &m_Field74;
    do {
        *p = sub_00438F20(sub_004C0D70((int)DAT_007562F8, i + 1));
        i = i + 1;
        p++;
    } while (i < 3);
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_04 (0x005D5640, 54 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WeaponHUD::vfunc_04 (0x001C2AD0), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponHUD::vfunc_04 (0x005D5640, 54 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field84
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

struct Field8C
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

extern "C" void __stdcall sub_005A38A0(int);

class WeaponHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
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
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x23];
    Field84* m_Field84; // +0x84
    char m_pad88[0x4];
    Field8C* m_Field8C; // +0x8C
};

void WeaponHUD::vfunc_04(int a1)
{
    sub_005A38A0(a1);
    vfunc_29();
    m_Field8C->vfunc_17(0);
    m_Field84->vfunc_17(0);
    m_Field60 |= 1;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_45 (0x005D5680, 188 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Tries to deactivate a HUD element; if that fails, sends an inner field pointer for six message ids and returns false.
// ============================================================================
// bin: pc
// va: 0x005D5680
// what: Tries to deactivate a HUD element; if that fails, sends an inner field pointer for six message ids and returns false.
// how: read
// tool: claude-haiku
struct HUDElement2
{
    bool DeactivateElement(int);
};

struct Obj
{
    void sub_004309D0(int, int);
};

extern "C" void* __cdecl sub_00430570(void);

class Class_005D5680
{
public:
    char m_pad00[0x64];
    bool sub_005D5680(int a1);
};

bool Class_005D5680::sub_005D5680(int a1)
{
    if (((HUDElement2*)this)->DeactivateElement(a1)) {
        return true;
    }
    Obj* o = (Obj*)sub_00430570();
    o->sub_004309D0(0x7c, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x7d, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x7e, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x7f, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0x80, this ? (int)(m_pad00 + 0x64) : 0);
    o->sub_004309D0(0xd9, this ? (int)(m_pad00 + 0x64) : 0);
    return false;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_01 (0x005D5960, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WeaponHUD::vfunc_01 (0x005D5960, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D5560(void);
extern "C" void __cdecl sub_0043CE70(int);

class WeaponHUD
{
public:
    virtual void vfunc_00();
    virtual WeaponHUD* vfunc_01(int a1);
};

WeaponHUD* WeaponHUD::vfunc_01(int a1)
{
    sub_005D5560();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_54 (0x005D5980, 545 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Refreshes dirty HUD item icons, counts, and visibility by type, advances a temporary fade, and clears the dirty flag when finished.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005D5980.cpp --va 0x005D5980 --bin pc --match sub_005D5980@Obj
// bin: pc
// what: Refreshes dirty HUD item icons, counts, and visibility by type, advances a temporary fade, and clears the dirty flag when finished.
// va: 0x005D5980
// tool: gpt-6.1-sol
// how: read

struct UI {virtual void v0();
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
virtual void show(bool);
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
virtual void alpha(int);
virtual void v33();
virtual void v34();
virtual void v35();
virtual void v36();
virtual void v37();
virtual void v38();
virtual void text(const char*,int,int);};
struct Array {void**begin;void**end;int size()const{return end-begin;}};
struct Model {char pad[0x34];Array values;Array& get(){return values;}};
struct Label:UI {char pad[0x24];Model* model;int count(){return model->get().size();}void sub_00438190(int);};
struct Manager {bool sub_005729B0();};
extern "C" {extern Manager* DAT_00825A78;extern char DAT_00756370[];extern const float DAT_0072F9B4;const char* __cdecl sub_004C0D70(const char*,int,int);}
struct Event {char pad[8];float delta;};
struct Obj {char pad[0x44];void* object;char pad1[0x18];unsigned char flags;char pad2[7];Label* label;UI* numbers;UI* numberLabel;UI* icons[3];UI* image;UI* iconLabel;UI* panel;UI* flash;float time;unsigned char fading;char pad3[3];int type;int numA;int numB;unsigned iconCount;void sub_005D5980(Event*);__declspec(noinline) int sub_005D5770(int);};
__declspec(noinline) int Obj::sub_005D5770(int value){
switch((unsigned)(value-1)){case 0:case 3:return 0;case 1:case 2:return 1;case 4:return 2;case 6:return 3;case 5:return 4;case 7:return 5;case 16:return 6;case 17:case 18:return 7;case 8:return 8;case 9:return 9;case 10:case 11:return 10;case 12:case 13:return 11;case 21:case 22:return 12;case 14:case 15:return 13;case 19:return 14;case 20:return 15;case 23:case 24:case 25:return 16;}return -1;}
void Obj::sub_005D5980(Event* ev){
if(flags&1){
if(object && label){
if(type>0){
int index=sub_005D5770(type);
if(index<=label->count()){image->show(true);label->sub_00438190(index);}else image->show(false);
}else {image->show(false);panel->show(false);iconLabel->show(false);}
if(type>5){
Manager* manager=DAT_00825A78;
if(numA!=999 && numB!=999 && (!manager || !manager->sub_005729B0())){
numberLabel->show(true);numbers->show(true);numbers->text(sub_004C0D70(DAT_00756370,numA,numB),0,1);
}else{numbers->show(false);numberLabel->show(false);}
panel->show(true);iconLabel->show(false);
if(type==14||type==12){
for(int i=0;i<3;++i){if((unsigned)i<iconCount)icons[i]->show(true);else icons[i]->show(false);}
iconLabel->show(true);
}
}else {panel->show(false);iconLabel->show(false);}
if(fading){
time+=ev->delta;
if(time<DAT_0072F9B4){flash->show(true);image->alpha(100);}
else {flash->show(false);image->alpha(255);fading=0;}
if(fading)return;
}
flags&=~1;
}else flags&=~1;
}
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_00 (0x005D5BB0, 274 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Routes six event codes to type or count setters, marks changed values dirty, and starts a timed flash for event 0xD9.
// ============================================================================
// bin: pc
// va: 0x005D5BB0
// what: Routes six event codes to type or count setters, marks changed values dirty, and starts a timed flash for event 0xD9.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D5BB0.cpp --va 0x005D5BB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_005D5BB0

struct Unk_005D5BB0 {
    void sub_005D5740(int);
    void sub_005D5880(int);
    void sub_005D58B0(int);
    char pad_00[0x60];   /* off 0x00 */
    unsigned char unk60; /* off 0x60 */
    char pad_61[3];      /* off 0x61 */
};

struct Unk_005D5BB0_2 {
    char pad_00[8]; /* off 0x00 */
    int unk08;      /* off 0x08 */
};

class Class_005D5BB0 {
  public:
    void sub_005D5BB0(int arg0, int arg1);
    char pad_00[0x2C];   /* off 0x00 */
    int unk2C;           /* off 0x2C */
    unsigned char unk30; /* off 0x30 */
    char pad_31[0x0F];   /* off 0x31 */
    int unk40;           /* off 0x40 */
    int unk44;           /* off 0x44 */
};

void Class_005D5BB0::sub_005D5BB0(int arg0, int arg1) {
    Unk_005D5BB0 *ptr_end = (Unk_005D5BB0 *)this;
    Unk_005D5BB0_2 *ptr = (Unk_005D5BB0_2 *)arg1;
    int value;
    switch (arg0) {
    case 0x7c:
        ptr_end[-1].sub_005D5740(ptr->unk08);
        return;
    case 0x7d:
        ptr_end[-1].sub_005D5880(ptr->unk08);
        return;
    case 0x7e:
        ptr_end[-1].sub_005D58B0(ptr->unk08);
        return;
    case 0x7f:
        value = ptr->unk08;
        if (value != unk40) {
            unk40 = value;
            ptr_end[-1].unk60 |= 1;
        }
        return;
    case 0x80:
        value = ptr->unk08;
        if (value != unk44) {
            unk44 = value;
            ptr_end[-1].unk60 |= 1;
        }
        return;
    case 0xd9:
        ptr_end[-1].unk60 |= 1;
        unk30 = 1;
        unk2C = 0;
        return;
    }
}

// ============================================================================
// [VERIFIED] WeaponHUD::vfunc_44 (0x005D5CD0, 300 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5CD0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D5CD0.cpp --va 0x005D5CD0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@WeaponHUD@@|vfunc_44@WeaponHUD@' --size 300

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005D5CD0 (PC 0x005D5CD0, 300 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_00430580(int, int);
    void sub_00430920(int, int, int);
};

extern "C" int __cdecl sub_00430570(void);
extern "C" int __stdcall sub_005A3D20(int);

class Class_005D5CD0 {
  public:
    bool sub_005D5CD0(int arg0);
    char pad_00[0x60];   /* off 0x0 */
    unsigned char unk60; /* off 0x60 */
    char pad_61[3];      /* off 0x61 */
    int unk64;           /* off 0x64 */
    char pad_68[0x28];   /* off 0x68 */
    int unk90;           /* off 0x90 */
    char pad_94[4];      /* off 0x94 */
    int unk98;           /* off 0x98 */
    int unk9C;           /* off 0x9C */
    int unkA0;           /* off 0xA0 */
    int unkA4;           /* off 0xA4 */
    int unkA8;           /* off 0xA8 */
};

bool Class_005D5CD0::sub_005D5CD0(int arg0) {
    int value, ptr2, ptr;
    unsigned char flags;

    value = arg0;
    value = sub_005A3D20(arg0);
    if ((unsigned char)value) {
        return true;
    }
    value = sub_00430570();
    ptr = value;
    value = ((Object *)ptr)->sub_00430580(124, 0);
    flags = 1;
    if (value != unk98) {
        unk60 |= 1;
        unk98 = value;
        unk90 = 0x447A0000;
    }
    value = ((Object *)ptr)->sub_00430580(125, 0);
    if ((unsigned int)value > (unsigned int)999) {
        value = 999;
    }
    if (value != unk9C) {
        unk60 |= (unsigned char)flags;
        unk9C = value;
    }
    value = ((Object *)ptr)->sub_00430580(126, 0);
    if ((unsigned int)value > (unsigned int)999) {
        value = 999;
    }
    if (value != unkA0) {
        unk60 |= (unsigned char)flags;
        unkA0 = value;
    }
    value = ((Object *)ptr)->sub_00430580(127, 0);
    if (value != unkA4) {
        unk60 |= (unsigned char)flags;
        unkA4 = value;
    }
    value = ((Object *)ptr)->sub_00430580(128, 0);
    if (value != unkA8) {
        unk60 |= (unsigned char)flags;
        unkA8 = value;
    }
    ptr2 = (int)&unk64;
    ((Object *)ptr)->sub_00430920(124, ptr2, 0);
    ((Object *)ptr)->sub_00430920(125, ptr2, 0);
    ((Object *)ptr)->sub_00430920(126, ptr2, 0);
    ((Object *)ptr)->sub_00430920(127, ptr2, 0);
    ((Object *)ptr)->sub_00430920(128, ptr2, 0);
    ((Object *)ptr)->sub_00430920(217, ptr2, 0);
    return false;
}

