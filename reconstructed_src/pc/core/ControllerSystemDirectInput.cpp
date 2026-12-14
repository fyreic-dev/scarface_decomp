// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ControllerSystemDirectInput.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_11 (0x006DCCE0, 16 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument at +0x20 when the member at +0x20 is 0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006DCCE0.cpp --va 0x006DCCE0 --bin pc --match sub_006DCCE0
// bin: pc
// va: 0x006DCCE0
// what: Stores its argument at +0x20 when the member at +0x20 is 0.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_006DCCE0
{
public:
    char m_Pad00[0x20];
    int m_Field20;
    void sub_006DCCE0(int value);
};

void Class_006DCCE0::sub_006DCCE0(int value)
{
    if (m_Field20 == 0) {
        m_Field20 = value;
    }
}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_07 (0x006DCCF0, 77 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Sets a mode flag and value, then notifies each node in a linked list.
// ============================================================================
// bin: pc
// va: 0x006DCCF0
// what: Sets a mode flag and value, then notifies each node in a linked list.
// tool: claude-haiku
struct Node {
virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
virtual void d8(int a, int b); virtual void d9(); virtual void d10(); virtual void d11(); virtual void d12(); virtual void d13(); virtual void d14(); virtual void d15(); virtual void d16(); virtual void d17();
virtual void d18(int a, int b);
char p[0x280 - 4]; Node* f280;
};
struct Self {
virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3(); virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
virtual void d8(int a, int b);
char p4[0x10]; unsigned char b14; char p15[7]; int f1c; char p20[8]; Node* f28; char p2c[4]; int f30;
};

extern "C" void __fastcall sub_006DCCF0(Self* s, int unused, int flag) {
    int v;
    if (flag == 0) {
        s->b14 = 0;
        s->d8(0, 0);
        v = 0x10;
    } else {
        s->b14 = 1;
        v = flag;
    }
    s->f1c = v;
    Node* p = s->f28;
    int b = s->f30;
    while (p != 0) {
        p->d18(s->f1c, b);
        p = p->f280;
    }
}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_08 (0x006DCD40, 78 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DCD40
// what: Sets the controller clock: keeps the difference between the game's time (second argument less
// what: the first, plus the timer's own) and the system tick count, then gives every controller the
// what: tick count corrected by it.
// tool: Claude Fable 5.2

// core::ControllerSystemDirectInput::vfunc_08 (PC 0x006DCD40, 78 bytes)
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" int __cdecl sub_006DC040();

namespace core {

class ControllerDirectInput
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
    virtual void vfunc_20(int time);   // +0x50
    char m_pad04[0x27C];
    ControllerDirectInput* m_Next;   // +0x280
};

class ControllerSystemDirectInput
{
public:
    void vfunc_08(int a1, int a2);
    char m_pad00[0x18];
    int m_TimeOffset;                       // +0x18
    char m_pad1C[0xC];
    ControllerDirectInput* m_Controllers;   // +0x28
};

void ControllerSystemDirectInput::vfunc_08(int a1, int a2)
{
    m_TimeOffset = a2 - a1 - GetTickCount() + sub_006DC040();
    for (ControllerDirectInput* controller = m_Controllers; controller; controller = controller->m_Next) {
        controller->vfunc_20(GetTickCount() + m_TimeOffset);
    }
}

}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_10 (0x006DCD90, 28 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores a value, then calls a virtual handler if a flag is set.
// ============================================================================
// bin: pc
// va: 0x006DCD90
// what: Stores a value, then calls a virtual handler if a flag is set.
// tool: claude-haiku
class Class_006DCD90
{
public:
    virtual void vf_00(); virtual void vf_01(); virtual void vf_02(); virtual void vf_03(); virtual void vf_04(); virtual void vf_05(); virtual void vf_06();
    virtual void vf_07(int a);
    void sub_006DCD90(int a1);
    char m_pad04[0x10];
    unsigned char m_Field14;
    char m_pad15[0x7];
    int m_Field1C;
    char m_pad20[0x10];
    int m_Field30;
};

void Class_006DCD90::sub_006DCD90(int a1)
{
    m_Field30 = a1;
    if (m_Field14) {
        vf_07(m_Field1C);
    }
}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_13 (0x006DE550, 55 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably calls a virtual method on each node in a linked list, then calls a handler if a flag is zero.
// ============================================================================
// bin: pc
// va: 0x006DE550
// what: Probably calls a virtual method on each node in a linked list, then calls a handler if a flag is zero.
// tool: claude-haiku
struct Node {
  void** vt;
  char pad[0x280 - 4];
  Node* f280;
};
struct Obj {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9(int v);
  char pad[0x14 - 4];
  unsigned char f14;
  char pad2[0x28 - 0x15];
  Node* f28;
  void sub_006DE550();
};
extern "C" int __cdecl sub_006DC040(void);

void Obj::sub_006DE550() {
  Node* n = f28;
  while (n) {
    ((void (__fastcall*)(void*))n->vt[21])(n);
    n = n->f280;
  }
  if (f14 == 0) {
    v9(sub_006DC040());
  }
}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_12 (0x006DE590, 19 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the value at +0x20 and clears it if it equals the one passed in.
// ============================================================================
// bin: pc
// va: 0x006DE590
// what: Returns the value at +0x20 and clears it if it equals the one passed in.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DE590.cpp --va 0x006DE590 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_12@ControllerSystemDirectInput@core@@|vfunc_12@ControllerSystemDirectInput@core@' --size 19

// origin-what: Returns the value at +0x20 and clears it if it equals the one passed in.
// origin-tool: Claude Opus 5.5 (transplanted from proto:0x00205BB0, nearest by portal/tools/similar.py)
// core::ControllerSystemDirectInput::vfunc_12
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {
class ControllerSystemDirectInput {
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
    virtual int vfunc_12(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

int ControllerSystemDirectInput::vfunc_12(int a1) {
    int result;

    result = m_Field20;
    if (result == a1) {
        m_Field20 = 0;
    }
    return result;
}
} // namespace core

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_06 (0x006DE5B0, 103 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DE5B0
// what: The connected controller with exactly the given name; 0 without a name or when there is none by it.
// tool: Claude Fable 5.2

// core::ControllerSystemDirectInput::vfunc_06 (PC 0x006DE5B0, 103 bytes)
#include <string.h>

// The controller system keeps its controllers in a list from +0x28, linked through +0x280.
namespace core {

class ControllerDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual const char* vfunc_07();   // +0x1C: the controller's name
    char m_pad04[0x27C];
    ControllerDirectInput* m_Next;   // +0x280
};

class ControllerSystemDirectInput
{
public:
    ControllerDirectInput* vfunc_06(const char* name);
    char m_pad00[0x28];
    ControllerDirectInput* m_Controllers;   // +0x28
};

ControllerDirectInput* ControllerSystemDirectInput::vfunc_06(const char* name)
{
    if (name) {
        for (ControllerDirectInput* controller = m_Controllers; controller; controller = controller->m_Next) {
            if (strcmp(controller->vfunc_07(), name) == 0) {
                return controller;
            }
        }
    }
    return 0;
}

}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_09 (0x006DE620, 44 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DE620
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DE620.cpp --va 0x006DE620 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@ControllerSystemDirectInput@core@@|vfunc_09@ControllerSystemDirectInput@core@' --size 44

struct Unk_006DE620 {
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
    virtual void vfunc_19(int, int);
    char pad_04[0x27C]; /* off 0x4 */
    Unk_006DE620 *next; /* off 0x280 */
};

namespace core {

class ControllerSystemDirectInput {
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
    virtual void vfunc_09(int a1);
    char m_pad04[0x14];
    int m_Field18; // +0x18
    char m_pad1C[0xC];
    int m_Field28; // +0x28
};

void ControllerSystemDirectInput::vfunc_09(int arg0) {
    Unk_006DE620 *ptr = (Unk_006DE620 *)m_Field28;

    while (ptr) {
        ptr->vfunc_19(arg0, m_Field18);
        ptr = ptr->next;
    }
}

} // namespace core

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_05 (0x006DE650, 38 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns the node at the given index in a linked list, or null if there is none.
// ============================================================================
// bin: pc
// va: 0x006DE650
// what: Returns the node at the given index in a linked list, or null if there is none.
// tool: claude-haiku
struct Obj { void* sub_006DE650(int n); };

void* Obj::sub_006DE650(int n) {
    char* self = (char*)this;
    int i = 0;
    char* p = *(char**)(self + 0x28);
    while (p) {
        if (i == n) return p;
        p = *(char**)(p + 0x280);
        i++;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_00 (0x006DE680, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerSystemDirectInput::vfunc_00 (0x006DE680, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006DE690. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006DE690(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006DE690(); };

class ControllerSystemDirectInput : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    ControllerSystemDirectInput();
    virtual void sub_006DE690();          // the real function; the thunk jumps here
};

ControllerSystemDirectInput::ControllerSystemDirectInput() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] core::ControllerSystemDirectInput::vfunc_03 (0x006DE690, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerSystemDirectInput::vfunc_03 (0x006DE690, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006DE6C0(void);

namespace core {

class ControllerSystemDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ControllerSystemDirectInput* vfunc_03(int a1);
};

ControllerSystemDirectInput* ControllerSystemDirectInput::vfunc_03(int a1)
{
    sub_006DE6C0();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

