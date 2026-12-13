// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/PauseMenu.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_29 (0x005E14C0, 54 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Runs setup, then fills eight slots with looked-up objects from consecutive table entries.
// ============================================================================
// bin: pc
// va: 0x005E14C0
// what: Runs setup, then fills eight slots with looked-up objects from consecutive table entries.
// how: read
// tool: claude-haiku
extern "C" char DAT_00757650[];
extern "C" void * __cdecl sub_004C0D70(int fmt, int n);
extern "C" int __cdecl sub_00438F20(void *p);

class Class_005E14C0
{
public:
    void sub_005E14C0(void);
    void sub_005A3870(void);
    char m_pad00[0x7C];
    int m_Field7C[8];
};

void Class_005E14C0::sub_005E14C0(void)
{
    int i;

    sub_005A3870();
    i = 0;
    do {
        m_Field7C[i] = sub_00438F20(sub_004C0D70((int)DAT_00757650, i + 1));
        i++;
    } while (i < 8);
}

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_35 (0x005E1500, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Checks whether an element is active, otherwise starts or stops a helper object depending on the flag.
// ============================================================================
// bin: pc
// va: 0x005E1500
// what: Checks whether an element is active, otherwise starts or stops a helper object depending on the flag.
// tool: claude-haiku
extern "C" void* __stdcall sub_00430570(int a, int b, int c) throw(...);
class Base_005A3AF0 { public: bool sub_005A3AF0(int a, int b, int c); };
class Base_00430920 { public: void sub_00430920(); };
class Base_004309D0 { public: void sub_004309D0(); };

class Obj_005E1500 {
public:
    bool sub_005E1500(int a1, int a2, int a3);
};

bool Obj_005E1500::sub_005E1500(int a1, int a2, int a3) {
    if (((Base_005A3AF0*)this)->sub_005A3AF0(a1, 0, 0))
        return true;
    if ((unsigned char)a1 != 0) {
        int p = this != 0 ? (int)((char*)this + 0x64) : 0;
        void* o = sub_00430570(0xd0, p, 0);
        ((Base_00430920*)o)->sub_00430920();
        return false;
    }
    int p = this != 0 ? (int)((char*)this + 0x64) : 0;
    void* (__stdcall *f2)(int, int) = (void* (__stdcall*)(int, int))sub_00430570;
    void* o = f2(0xd0, p);
    ((Base_004309D0*)o)->sub_004309D0();
    return false;
}

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_32 (0x005E15C0, 81 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005E15C0.cpp --va 0x005E15C0 --bin pc --match 'vfunc_32@PauseMenu@@|vfunc_32@PauseMenu@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005E15C0
// unit: same source as xb 0x001CA160 (PauseMenu::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// PauseMenu::vfunc_32 (0x001CA160, 79 bytes)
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
    virtual void vfunc_32(int);
};

class PauseMenu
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
    virtual void vfunc_32(int a1);
    void sub_005A3910(int);
    char m_pad04[0x24];
    int m_Field28; // +0x28
    char m_pad2C[0x34];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x7];
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
};

void PauseMenu::vfunc_32(int a1)
{
    int r_ebp, r_ebx, r_esi, t2;

    if (!(m_Field60 & 1)) {
        if (m_Field28 == -1) goto L_4B;
    }
    r_ebp = a1;
    sub_005A3910(a1);
    r_esi = m_Field6C;
    r_esi -= m_Field68;
    r_esi >>= 2;
    r_ebx = 0;
    if (r_esi > 0) {
        do {
            t2 = *(int*)(m_Field68 + (r_ebx * 4));
            if (*(int*)(m_Field68 + (r_ebx * 4))) {
                ((Object*)t2)->vfunc_32(r_ebp);
            }
            r_ebx += 1;
        } while (r_ebx < r_esi);
    }
L_4B:
    ;
}

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_44 (0x005E1620, 309 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a widget and updates the HUD meter during element activation.
// ============================================================================
// bin: pc
// va: 0x005E1620
// what: Creates a widget and updates the HUD meter during element activation.
// how: read
// tool: gpt-6.1-sol
struct Widget { virtual void f0(); virtual void f1(); virtual void f2(float); virtual void f3(); virtual void f4(float); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(int,int,int); virtual void f12(const char*,const char*); Widget* sub_005A24A0(); void sub_005A2750(int,int,int); };
struct HUDElement2 { bool ActivateElement(int); };
struct Self : HUDElement2 { char pad[0x9c]; Widget* w; void sub_005E1570(); };
struct Manager { int sub_00430580(int,int); void sub_004310C0(int,int,int); };
struct Other { void sub_005D7530(int); };
namespace Con { void __cdecl evaluate(const char*,int,int,int,int); }
extern "C" {
extern char DAT_007393E4[],DAT_007576B4[],DAT_007576A0[],DAT_00757680[],DAT_00757660[];
extern Other* DAT_00829E88;
int __cdecl sub_0043CC30(const char*);
Widget* __cdecl sub_0043CE20(int,int);
Manager* __cdecl sub_00430570();
int __cdecl sub_00431790(int);
int __cdecl sub_00431810();
void __cdecl sub_00491A70(const char*);
bool __fastcall sub_005E1620(Self* s,int,int arg) {
if(s->ActivateElement(arg)) return true;
Widget* w=sub_0043CE20(0x2c,sub_0043CC30(DAT_007393E4));
if(w) w=w->sub_005A24A0(); else w=0;
s->w=w;
w->f12(DAT_007576A0,DAT_007576B4);
int n=sub_00430570()->sub_00430580(0x56,0);
int a=sub_00431790(n+1);
int v=sub_00430570()->sub_00430580(0x5a,n);
int b=sub_00431810()-v;
s->w->f11(0x96,0,0);
s->w->sub_005A2750(0x32,0,0);
s->w->f4((float)a);
s->w->f2((float)b);
Con::evaluate(DAT_00757680,0,0,0,-1);
sub_00430570()->sub_004310C0(0xd0,-1,0);
s->sub_005E1570();
if(DAT_00829E88) DAT_00829E88->sub_005D7530(1);
sub_00491A70(DAT_00757660);
return false;
}
}

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_00 (0x005E17B0, 95 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenu::vfunc_00 (0x001CA360), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005E17B0
// what: On event 208, switches the pause menu from its current page to the page named in the event.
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
    virtual int Unk_24(int, int);
};

struct C_005e1760 { int sub_005E1760(unsigned int); };

extern "C" void __fastcall sub_005E17B0(char* value, int unused, int value2, int obj)
{
    int value3;
    int ptr;
    int ptr2;
    int ptr3;
    int value4;
    int ptr4;
    if (value2 == 208) {
        value3 = *(int*)((char*)(int)value + 0x14);
        ptr = (int)value + -100;
        ptr2 = (int)((C_005e1760*)ptr)->sub_005E1760((unsigned int)value3);
        if (ptr2 != 0) {
            ((VObject*)ptr2)->Unk_24(0, 1);
        }
        ptr3 = obj;
        if (ptr3 != 0) {
            value4 = *(int*)((char*)ptr3 + 8);
            ptr4 = ptr;
            *(int*)((char*)(int)value + 0x14) = value4;
            ptr3 = (int)((C_005e1760*)ptr4)->sub_005E1760((unsigned int)value4);
            if (ptr3 != 0) {
                ptr3 = ((VObject2*)ptr3)->Unk_24(1, 1);
            }
            *(unsigned char*)((char*)(int)value + 0x3c) = 0;
        }
    }
    return;
}

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_45 (0x005E1810, 140 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Deactivates the HUD element, clears a pending object, and fires a console event.
// ============================================================================
// bin: pc
// va: 0x005E1810
// what: Deactivates the HUD element, clears a pending object, and fires a console event.
// tool: claude-haiku
extern "C" char* DAT_00829E88;
extern "C" char DAT_007576E8[];
extern "C" char DAT_007576C8[];
extern "C" void* __stdcall sub_005E1760(int a);
extern "C" void __cdecl sub_00491A70(int a);

struct HUDElement2 {
    bool DeactivateElement(int a);
};

struct V_005E1810 {
    virtual void v0(int a);
    virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4();
    virtual void d5(); virtual void d6(); virtual void d7(); virtual void d8();
    virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12();
    virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16();
    virtual void d17(); virtual void d18(); virtual void d19(); virtual void d20();
    virtual void d21(); virtual void d22(); virtual void d23(); virtual void d24();
    virtual void d25(); virtual void d26(); virtual void d27(); virtual void d28();
    virtual void d29(); virtual void d30(); virtual void d31(); virtual void d32();
    virtual void d33(); virtual void d34(); virtual void d35();
    virtual void v36(int a, int b);
};

struct D_005D7530 {
    void sub_005D7530(int a);
};

struct Con {
    static void evaluate(int a, int b, int c, int d, int e);
};

struct Class_005E1810 : HUDElement2 {
    void* sub_005E1760(int a);
    bool sub_005E1810(int a1);
};

bool Class_005E1810::sub_005E1810(int a1)
{
    if (this->DeactivateElement(a1)) {
        return true;
    }
    int edi = *(int*)((char*)this + 0x78);
    if (this->sub_005E1760(edi) != 0) {
        V_005E1810* o = (V_005E1810*)::sub_005E1760(edi);
        o->v36(0, 1);
    }
    V_005E1810* c = *(V_005E1810**)((char*)this + 0x9c);
    if (c != 0) {
        c->v0(1);
        *(int*)((char*)this + 0x9c) = 0;
    }
    if (DAT_00829E88 != 0) {
        ((D_005D7530*)DAT_00829E88)->sub_005D7530(0);
    }
    sub_00491A70((int)DAT_007576E8);
    Con::evaluate((int)DAT_007576C8, 0, 0, 0, -1);
    return false;
}

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_00 (0x005E1A10, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenu::vfunc_00 (0x005E1A10, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082A968[];

class PauseMenu
{
public:
    virtual void* vfunc_00();
};

void* PauseMenu::vfunc_00()
{
    return DAT_0082A968;
}

// ============================================================================
// [VERIFIED] PauseMenu::vfunc_01 (0x005E1B30, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PauseMenu::vfunc_01 (0x005E1B30, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005E1A20(void);
extern "C" void __cdecl sub_0043CE70(int);

class PauseMenu
{
public:
    virtual void vfunc_00();
    virtual PauseMenu* vfunc_01(int a1);
};

PauseMenu* PauseMenu::vfunc_01(int a1)
{
    sub_005E1A20();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

