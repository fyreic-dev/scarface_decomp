// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/StatePropEngine.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 5 of 6 functions matched (83.33%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] StatePropEngine::vfunc_00 (0x004ACE40, 60 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Notifies a linked object, copies a timer value from another, and sets flag bits when it reaches the threshold.
// ============================================================================
// bin: pc
// va: 0x004ACE40
// what: Notifies a linked object, copies a timer value from another, and sets flag bits when it reaches the threshold.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004ACE40.cpp --va 0x004ACE40 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@StatePropEngine@@|vfunc_00@StatePropEngine@' --size 60

extern "C" float DAT_0072F994;

struct Unk_004ACE40;

struct Unk_004ACE40_2 {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(Unk_004ACE40 *arg0);
};

struct Unk_004ACE40_3 {
    char pad_00[0xcc]; /* off 0x0 */
    float unkCC;       /* off 0xcc */
};

struct Unk_004ACE40 {
    char pad_00[0xbc];     /* off 0x0 */
    Unk_004ACE40_3 *unkBC; /* off 0xbc */
    Unk_004ACE40_2 *unkC0; /* off 0xc0 */
    char pad_C4[0x7c];     /* off 0xc4 */
    float unk140;          /* off 0x140 */
    char pad_144[0xc];     /* off 0x144 */
    unsigned char unk150;  /* off 0x150 */
};

class Class_004ACE40 {
  public:
    void sub_004ACE40();
};

void Class_004ACE40::sub_004ACE40() {
    Unk_004ACE40 *ptr = (Unk_004ACE40 *)((char *)this - 0x10);
    Unk_004ACE40_2 *target = ptr->unkC0;
    if (target != 0) {
        target->vfunc_05(ptr);
    }
    float value = ptr->unkBC->unkCC;
    ptr->unk140 = value;
    if (value >= DAT_0072F994) {
        ptr->unk150 |= 0x14;
    }
}

// ============================================================================
// [VERIFIED] StatePropEngine::vfunc_00 (0x004AD5F0, 67 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004AD5F0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004AD5F0.cpp --va 0x004AD5F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@StatePropEngine@@|vfunc_00@StatePropEngine@' --size 67

extern "C" char DAT_0073B9D8[];
extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_00492520(int, int, int, int);
extern "C" int __cdecl sub_004C0CE0(int);

class Class_004AD5F0 {
  public:
    void sub_004AD5F0(int arg0);
    char m_pad00[0xA4]; /* off 0x0 */
    int m_FieldA4;      /* off 0xA4 */
};

void Class_004AD5F0::sub_004AD5F0(int arg0) {
    int result;

    if (sub_00443A00(m_FieldA4)) {
        result = sub_00443A00(m_FieldA4);
        sub_00492520(result, 2, (int)DAT_0073B9D8, sub_004C0CE0(arg0));
    }
}

// ============================================================================
// [VERIFIED] StatePropEngine::vfunc_00 (0x004AE210, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: StatePropEngine: calls a routine on the object 0x0C bytes before this interface (its owner).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004AE210.cpp --va 0x004AE210 --bin pc --match 'vfunc_00@StatePropEngine@@|vfunc_00@StatePropEngine@'
// bin: pc
// va: 0x004AE210
// what: StatePropEngine: calls a routine on the object 0x0C bytes before this interface (its owner).
// how: twin
// unit: byte twin of xb 0x000895D0 (StatePropEngine::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// StatePropEngine::vfunc_00 (0x000895D0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_004AD6C0();
};

class StatePropEngine
{
public:
    virtual void vfunc_00();
};

void StatePropEngine::vfunc_00()
{
    ((Object*)(int)this + -12)->sub_004AD6C0();
}

// ============================================================================
// [VERIFIED] StatePropEngine::vfunc_00 (0x004AE870, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs a base routine, then forwards this object and the argument to a handler object's method when one is attached.
// ============================================================================
// bin: pc
// va: 0x004AE870
// what: Runs a base routine, then forwards this object and the argument to a handler object's method when one is attached.
// tool: claude-haiku
class VObj_004AE870
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03(int a, int b);
};

class Class_004AE220
{
public:
    void sub_004AE220();
};

class Class_004AE870
{
public:
    void sub_004AE870(int a1);
    char m_pad00[0xbc];
    VObj_004AE870* m_Field0BC; // +0xbc
};

void Class_004AE870::sub_004AE870(int a1)
{
    int self = (int)this - 4;
    ((Class_004AE220*)self)->sub_004AE220();
    if (m_Field0BC) {
        m_Field0BC->v03(self, a1);
    }
}

// ============================================================================
// [VERIFIED] StatePropEngine::vfunc_00 (0x004AEDB0, 63 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Queries the current table value, updates and notifies a preceding object when the value changes and forwards it to an optional listener.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004AEDB0.cpp --va 0x004AEDB0 --bin pc --match sub_004AEDB0
// bin: pc
// what: Queries the current table value, updates and notifies a preceding object when the value changes and forwards it to an optional listener.
// va: 0x004AEDB0
// tool: gpt-6.1-sol
// how: read

class sub_004AEDB0_X100 {
public:
    int sub_004DCB50() throw(...);
};

class sub_004AEDB0_P {
public:
    void sub_004AE8A0() throw(...);
    char pad[0x14c]; int value;
    __forceinline void set(int a) { if(value != a) { value = a; sub_004AE8A0(); } }
};

class sub_004AEDB0_V {
public:
    virtual void f0() throw(...);
    virtual void f1() throw(...);
    virtual void f2() throw(...);
    virtual void f3() throw(...);
    virtual void f4(sub_004AEDB0_P* p) throw(...);
};

class sub_004AEDB0_Obj {
public:
    char pad0[0xb8];
    sub_004AEDB0_V* mb8;
    char pad1[0x100 - 0xbc];
    sub_004AEDB0_X100 m100;
    char pad2[0x144 - 0x104];
    int m144;
    void sub_004AEDB0() throw(...);
};

void sub_004AEDB0_Obj::sub_004AEDB0() throw(...) {
    int a = m100.sub_004DCB50();
    sub_004AEDB0_P* p = (sub_004AEDB0_P*)((char*)this - 8);
    p->set(a);
    if (mb8 != 0)
        mb8->f4(p);
}

