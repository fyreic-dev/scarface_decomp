// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Animation360Action.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 9 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_01 (0x00414E10, 20 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Counts down a field and calls another virtual function when it runs out.
// ============================================================================
// bin: pc
// va: 0x00414E10
// what: Counts down a field and calls another virtual function when it runs out.
// tool: GPT-6 Astra for fyreic

// Animation360Action::vfunc_01 (PC 0x00414E10, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Animation360Action
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int);
    int m_Field04; // +0x04
};

void Animation360Action::vfunc_01()
{
    m_Field04 += -1;
    if (m_Field04 < 1) {
        vfunc_03(1);
    }
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_07 (0x00414E30, 307 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets a state flag and links two objects to a retained lookup result, returning false if either required linked object is missing.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00414E30.cpp --va 0x00414E30 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match sub_00414E30@Self
// bin: pc
// what: Sets a state flag and links two objects to a retained lookup result, returning false if either required linked object is missing.
// va: 0x00414E30
// tool: gpt-6.1-sol
// how: read

struct VT {
virtual void s0();
virtual void s1();
virtual void s2();
virtual void s3();
virtual void s4();
virtual void s5();
virtual void s6();
virtual void s7();
virtual void s8(int,int);
virtual void s9();
virtual void s10(int);
virtual void s11();
virtual VT* s12();
virtual void s13();
virtual void s14();
virtual void s15();
virtual void s16();
virtual void s17();
virtual void s18();
virtual void s19();
virtual void s20();
virtual void s21();
virtual void s22();
virtual void s23();
virtual void s24();
virtual void s25();
virtual void s26();
virtual void s27();
virtual void s28();
virtual void s29();
virtual void s30();
virtual void s31();
virtual void s32();
virtual void s33();
virtual void s34();
virtual void s35();
virtual void s36();
virtual void s37();
virtual void s38();
virtual void s39();
virtual void s40();
virtual void s41();
virtual void s42();
virtual void s43();
virtual void s44();
virtual float s45();
};
struct Ref {VT* ptr; void set(VT* p){p->s0();if(ptr)ptr->s1();ptr=p;}};
struct X { int sub_004E6DA0(); };
struct Y { bool sub_004019A0(); };
struct D { char p0[0xc]; VT* n0c; VT* n10; };
struct C {
 char p0[0xc];
 D* d0c;
 VT* sub_0040D400(int);
 void sub_0040AA50();
 float sub_0040A9F0();float sub_0040A720();
};
extern "C" {
 float __cdecl sub_0040A9F0();
 float __cdecl sub_0040A720();
 VT* __cdecl sub_00443A00(int);
 extern float DAT_0072F994;
}
struct Self {
 virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
 virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
 char p4[4];
 virtual void s12(int);
 unsigned long p8;
 VT* pc;
 C* p10;
 int pad14;
 Ref p18;
 VT* p1c;
 VT* p20;
 unsigned p24;
 bool sub_00414E30(int);
};
bool Self::sub_00414E30(int arg) {
 p24 = 1;
 if (p10) {
 int a = ((X*)p8)->sub_004E6DA0();
 register VT* edi = p10->sub_0040D400(a);
 if (edi) {
 p18.set(edi);
 VT* aa=0;
 if(p10->d0c)aa=p10->d0c->n10;
 p1c=aa;
 VT* bb=0;
 if(p10->d0c)bb=p10->d0c->n0c;
 p20=bb;
 if (p1c && p20) {
 if (p10->sub_0040A9F0() < DAT_0072F994) sub_0040A720();
 VT* t = p20->s12();
 if(t)t->s10(0);
 t=p1c->s12();
 if(t)t->s10(0);
 VT* r = sub_00443A00((int)pc);
 if (r) {
  Y* y = (Y*)sub_00443A00((int)pc);
  if (!y->sub_004019A0()) {
   VT* w = sub_00443A00((int)pc);
   w->s45();
  }
 }
 p1c->s8((int)p18.ptr, 0);
 p20->s8((int)p18.ptr, 0);
 s12(0);
 p10->sub_0040AA50();
 } else return false;
 }
 }
 return true;
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_12 (0x00414F70, 169 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Steps the 360 animation: works out the playing speed (half, or the character's own rate on the last count), scales it by the clip's rate and hands it to both an
// ============================================================================
// bin: pc
// va: 0x00414F70
// what: Steps the 360 animation: works out the playing speed (half, or the character's own rate on the last count), scales it by the clip's rate and hands it to both animation layers.
// tool: claude-opus-5-5 (swarm2 T7), by hand
// verify: --match vfunc_12@Animation360Action

struct Layer_00414F70
{
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual Layer_00414F70* vfunc_12(); virtual void vfunc_13();
    virtual void vfunc_14(float a1);
};

class Character_00414F70
{
public:
    bool sub_005729B0();
    float sub_00572F50();
    void sub_00573DD0(int a1);
    char m_pad00[0x1A8];
    unsigned int m_Field1A8_0 : 5; // +0x1A8
    unsigned int m_Field1A8_5 : 1; // +0x1A8 bit 5
};

struct Clip_00414F70 { char m_pad00[0xC]; float m_Field0C; };

extern "C" Character_00414F70* DAT_00825A78;
extern "C" Character_00414F70* __cdecl sub_00443A00(int a1);

class Animation360Action
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07();
    virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11();
    virtual bool vfunc_12(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    char m_pad10[0x8];
    Clip_00414F70* m_Field18; // +0x18
    Layer_00414F70* m_Field1C; // +0x1C
    Layer_00414F70* m_Field20; // +0x20
    int m_Field24; // +0x24
};

bool Animation360Action::vfunc_12(int a1)
{
    Character_00414F70* c = sub_00443A00(m_Field0C);
    Layer_00414F70* a = m_Field1C->vfunc_12();
    Layer_00414F70* b = m_Field20->vfunc_12();
    float speed = 0.5f;
    if (m_Field24 < 0) {
        if (0 == c->m_Field1A8_5) speed = c->sub_00572F50();
    } else {
        if (m_Field24 == 0) {
            Character_00414F70* g = DAT_00825A78;
            if (g && c == g) c->sub_00573DD0(16);
            else if (!c->sub_005729B0()) c->sub_00573DD0(21);
        }
        m_Field24--;
    }
    speed *= m_Field18->m_Field0C;
    a->vfunc_14(speed);
    b->vfunc_14(speed);
    return true;
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_08 (0x00415020, 81 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00415020
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00415020.cpp --va 0x00415020 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@Animation360Action@@|vfunc_08@Animation360Action@' --size 81

// unit: byte twin of xb 0x000E1050 (Animation360Action::vfunc_08): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Field10
{
    void sub_0040AA60();
    void sub_0040AAE0(int);
};

struct Object
{
    void sub_00576330(int);
};

extern "C" int DAT_00825A78;
extern "C" int __cdecl sub_00443A00(int);

class Animation360Action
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
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    Field10* m_Field10; // +0x10
};

void Animation360Action::vfunc_08()
{
    int value;

    m_Field10->sub_0040AA60();
    m_Field10->sub_0040AAE0(0);
    value = sub_00443A00(m_Field0C);
    if (DAT_00825A78 && value == DAT_00825A78) {
        ((Object*)value)->sub_00576330(16);
        return;
    }
    ((Object*)sub_00443A00(m_Field0C))->sub_00576330(21);
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_03 (0x00415130, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Action::vfunc_03 (0x00415130, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00414DA0(void);
extern "C" void __cdecl sub_0043CE70(int);

class Animation360Action
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Animation360Action* vfunc_03(int a1);
};

Animation360Action* Animation360Action::vfunc_03(int a1)
{
    sub_00414DA0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_09 (0x00434980, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Dispatches to one of two virtual checks based on the first argument, returning false for other values.
// ============================================================================
// bin: pc
// va: 0x00434980
// what: Dispatches to one of two virtual checks based on the first argument, returning false for other values.
// tool: claude-haiku
// sub_00434980 (0x00434980, 45 bytes)

struct Class_00434980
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
    virtual bool vfunc_12(int a);
    virtual bool vfunc_13(int a);
    bool sub_00434980(int a1, int a2);
};

bool Class_00434980::sub_00434980(int a1, int a2)
{
    switch (a1)
    {
    case 0:
        return vfunc_12(a2);
    case 1:
        return vfunc_13(a2);
    }
    return false;
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_10 (0x00438400, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: CollisionBehaviourTypeGroup: Does nothing (an empty function, e.g. a base-class default).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00438400.cpp --va 0x00438400 --bin pc --match 'vfunc_05@CollisionBehaviourTypeGroup@@|vfunc_05@CollisionBehaviourTypeGroup@'
// bin: pc
// va: 0x00438400
// what: CollisionBehaviourTypeGroup: Does nothing (an empty function, e.g. a base-class default).
// how: twin
// unit: byte twin of xb 0x00022710 (CollisionBehaviourTypeGroup::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// CollisionBehaviourTypeGroup::vfunc_05 (0x00022710, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class CollisionBehaviourTypeGroup
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
};

void CollisionBehaviourTypeGroup::vfunc_05(int a1)
{
}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_05 (0x005A4810, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Memory allocator: always answers true (the default for this yes/no query).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A4810.cpp --va 0x005A4810 --bin pc --match 'vfunc_13@IMemoryAllocator@core@@|vfunc_13@IMemoryAllocator@core@'
// bin: pc
// va: 0x005A4810
// what: Memory allocator: always answers true (the default for this yes/no query).
// how: twin
// unit: byte twin of xb 0x0006F990 (core::IMemoryAllocator::vfunc_13): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// core::IMemoryAllocator::vfunc_13 (0x0006F990, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class IMemoryAllocator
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
    virtual bool vfunc_13();
};

bool IMemoryAllocator::vfunc_13()
{
    return true;
}

}

// ============================================================================
// [VERIFIED] Animation360Action::vfunc_14 (0x00652580, 3 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_27 (0x001284A0), which was matched first;
// its addresses and names were swapped for this function's.
// Animation360Action::vfunc_14 (0x00652580, 3 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Animation360Action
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
    virtual int vfunc_14();
};

int Animation360Action::vfunc_14()
{
    return 0;
}

