// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenuPageMain.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenuPageMain::vfunc_00 (0x005E3D30, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageMain::vfunc_00 (0x005E3D30, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082AA9C[];

class PauseMenuPageMain
{
public:
    virtual void* vfunc_00();
};

void* PauseMenuPageMain::vfunc_00()
{
    return DAT_0082AA9C;
}

// ============================================================================
// [VERIFIED] PauseMenuPageMain::vfunc_29 (0x005E3D40, 55 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs setup, then fills six consecutive slots with looked-up objects and returns six.
// ============================================================================
// bin: pc
// va: 0x005E3D40
// what: Runs setup, then fills six consecutive slots with looked-up objects and returns six.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
extern "C" char DAT_00758B60[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" int __cdecl sub_004C0D70(int, int);
extern "C" void __cdecl sub_005E1BC0(void);

class Class_005E3D40
{
public:
    int sub_005E3D40();
};

int Class_005E3D40::sub_005E3D40()
{
    sub_005E1BC0();
    int r = 0;
    int* p = (int*)((char*)this + 0x80);
    do {
        *p = sub_00438F20(sub_004C0D70((int)DAT_00758B60, r + 1));
        r = r + 1;
        p++;
    } while (r < 6);
    return r;
}

// ============================================================================
// [VERIFIED] PauseMenuPageMain::vfunc_35 (0x005E3D80, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Checks a condition, otherwise creates a helper object and starts or stops it depending on the flag.
// ============================================================================
// bin: pc
// va: 0x005E3D80
// what: Checks a condition, otherwise creates a helper object and starts or stops it depending on the flag.
// tool: claude-haiku
// sub_005E3D80 (107 bytes): thiscall, three stack args (ret 0xc); a2/a3 unused.
extern "C" int __stdcall sub_00430570(int, int, int);

struct Obj_005E3D80
{
    void sub_00430920();
    void sub_004309D0();
};

class Class_005E3D80
{
public:
    unsigned char sub_005E3D80(int a1, int a2, int a3);
    unsigned char sub_005D9EB0(int a1, int a2, int a3);
    char m_pad00[0x7c];
};

unsigned char Class_005E3D80::sub_005E3D80(int a1, int a2, int a3)
{
    if (sub_005D9EB0(a1, 0, 0)) {
        return 1;
    }
    if ((unsigned char)a1 != 0) {
        int p = (int)this ? (int)this + 0x7c : 0;
        Obj_005E3D80* o = (Obj_005E3D80*)((int (__stdcall*)(int, int, int))sub_00430570)(0xd1, p, 0);
        o->sub_00430920();
        return 0;
    }
    int p = (int)this ? (int)this + 0x7c : 0;
    Obj_005E3D80* o = (Obj_005E3D80*)((int (__stdcall*)(int, int))sub_00430570)(0xd1, p);
    o->sub_004309D0();
    return 0;
}

// ============================================================================
// [VERIFIED] PauseMenuPageMain::vfunc_44 (0x005E3DF0, 763 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Populates page labels with formatted statistics and a selected name, substituting fixed values when an override flag is enabled.
// ============================================================================
// bin: pc
// va: 0x005E3DF0
// what: Populates page labels with formatted statistics and a selected name, substituting fixed values when an override flag is enabled.
// tool: gpt-6.1-sol
// how: read

extern "C" {
extern char DAT_007546B8[],DAT_00758B7C[],DAT_007548F8[],DAT_007548DC[],DAT_007548C4[],DAT_007548AC[],DAT_00754894[],DAT_0075488C[],DAT_00754880[],DAT_007393E4[],DAT_0072FC64[],DAT_00758B78[],DAT_0075494C[],DAT_0074C928[];
const char* sub_004922D0(const char*,bool,const char*,int,int);
bool sub_004C05C0(const char*);
void* sub_00438F20(const char*);
const char* sub_004C0D70(const char*,...);
void sub_0043CC30(const char*);
const char* sub_00437A40(int,const char*,const char*);
__declspec(dllimport) int __cdecl atoi(const char*);
}
struct Stats{int sub_00430580(int,int);};
extern "C" Stats* sub_00430570();
struct Obj{virtual void s0();virtual void s1();virtual void s2();virtual void s3();virtual void s4();virtual void s5();virtual void s6();virtual void s7();virtual void s8();virtual void s9();virtual void s10();virtual void s11();virtual void s12();virtual void s13();virtual void s14();virtual void s15();virtual void s16();virtual void s17();virtual void s18();virtual void s19();virtual void s20();virtual void s21();virtual void s22();virtual void s23();virtual void s24();virtual void s25();virtual void s26();virtual void s27();virtual void s28();virtual void s29();virtual void s30();virtual void s31();virtual void s32();virtual void s33();virtual void s34();virtual void s35();virtual void s36();virtual void s37();virtual void s38(); virtual void text(const char*,int,int);};
struct Page{char pad[0x80];Obj*o80;Obj*o84;Obj*o88;Obj*o8c;Obj*o90;Obj*o94;bool sub_005E1C60(int);bool sub_005E3DF0(int);};
bool Page::sub_005E3DF0(int a){
 if(sub_005E1C60(a))return true;
 bool cheat=sub_004C05C0(sub_004922D0(DAT_007546B8,0,0,0,-1));
 Obj* ob=(Obj*)sub_00438F20(DAT_00758B7C);
 if(ob){
  int idx=atoi(sub_004922D0(DAT_007548F8,0,0,0,-1));
  const char* names[4]={DAT_007548DC,DAT_007548C4,DAT_007548AC,DAT_00754894};
  if(cheat)ob->text(DAT_0075488C,0,0);
  else ob->text(sub_004C0D70(DAT_00754880,names[idx]),0,0);
 }
 sub_0043CC30(DAT_007393E4);
 if(o80){
  int total=0;for(int i=0;i<3;i++)total+=sub_00430570()->sub_00430580(0x57,i);
  if(cheat)total=0x131aa06;
  o80->text(sub_00437A40(total,DAT_0072FC64,DAT_0072FC64),0,1);
 }
 if(o84){
  int total=sub_00430570()->sub_00430580(0x31,0);
  if(cheat)total=0x45;
  int extra=sub_00430570()->sub_00430580(0x30,0);
  o84->text(sub_00437A40(total,DAT_0072FC64,sub_004C0D70(DAT_00758B78,extra)),0,1);
 }
 if(o88){
  int total;
  if(cheat)total=100;else total=atoi(sub_004922D0(DAT_0075494C,0,0,0,-1));
  o88->text(sub_00437A40(total,DAT_0072FC64,DAT_0072FC64),0,1);
 }
 if(o8c){
  int total=sub_00430570()->sub_00430580(0x4c,0);if(cheat)total=1000000;
  o8c->text(sub_00437A40(total,DAT_0072FC64,DAT_0072FC64),0,1);
 }
 if(o90){
  int total=sub_00430570()->sub_00430580(0x12,0);if(cheat)total=2500000;
  o90->text(sub_00437A40(total,DAT_0072FC64,DAT_0072FC64),0,1);
 }
 if(o94){
  int total=sub_00430570()->sub_00430580(0xe,0);
  total+=sub_00430570()->sub_00430580(0xd,0);
  if(cheat)total=0x3ed521f;
  o94->text(sub_00437A40(total,DAT_0074C928,DAT_0072FC64),0,1);
 }
 return false;
}

// ============================================================================
// [VERIFIED] PauseMenuPageMain::vfunc_45 (0x005E40F0, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenuPageMain::vfunc_45 (0x001CC0E0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005E40F0
// what: DeactivateElement for PauseMenuPageMain; calls sub_005E1CE0 and returns whether its result is non-zero.
// tool: Gemini 4 Neon

class PauseMenuPageMain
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
    virtual unsigned char vfunc_45(int a1);
    unsigned char sub_005E1CE0(int a1);
};

unsigned char PauseMenuPageMain::vfunc_45(int a1)
{
    return sub_005E1CE0(a1) != 0;
}

// ============================================================================
// [VERIFIED] PauseMenuPageMain::vfunc_01 (0x005E4170, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenuPageMain::vfunc_01 (0x005E4170, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E3D10(void);
extern "C" void __cdecl sub_0043CE70(int);

class PauseMenuPageMain
{
public:
    virtual void vfunc_00();
    virtual PauseMenuPageMain* vfunc_01(int a1);
};

PauseMenuPageMain* PauseMenuPageMain::vfunc_01(int a1)
{
    sub_005E3D10();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PauseMenuPageMain::vfunc_00 (0x005E4710, 91 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenuPageMain::vfunc_00 (0x001CC100), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005E4710
// what: On event 209, turns the main pause page on when the event names it, or off when it is active and another page is named.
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
struct VObject2 {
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

extern "C" void __fastcall sub_005E4710(char* value, int unused, int value2, int obj)
{
    int ptr;
    if (value2 == 209) {
        ptr = obj;
        if (ptr != 0) {
            ptr = *(int*)((char*)ptr + 8);
            if (ptr == *(int*)((char*)(int)value - 8)) {
                obj = 1;
                value2 = 1;
                ((VObject*)((int)value + -124))->Unk_24(value2, obj);
                return;
            }
        }
        if ((*(unsigned char*)((char*)(int)value - 0x1c) & 8) != 0) {
            obj = 1;
            value2 = 0;
            ((VObject2*)((int)value + -124))->Unk_24(value2, obj);
            return;
        }
    }
    return;
}

