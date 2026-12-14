// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, om/String_.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::DynAttrT<om::String>::vfunc_00 (0x0049C620, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Probably runs a setup step and, when a flag bit is set, fires a stored callback and sends a small record.
// ============================================================================
// bin: pc
// va: 0x0049C620
// what: Probably runs a setup step and, when a flag bit is set, fires a stored callback and sends a small record.
// tool: claude-haiku
extern "C" char DAT_007C5A34[];
extern "C" int DAT_0072F1B4;
extern "C" void __cdecl sub_006EE890(int a, int b);

struct Dummy_9C670 { void sub_0049C670(); void sub_0072F1B4_target(); };
typedef void (Dummy_9C670::*PFN_1B4)();

class sub_0049C620_Obj {
public:
    sub_0049C620_Obj* sub_0049C620(int a1);
};

sub_0049C620_Obj* sub_0049C620_Obj::sub_0049C620(int a1)
{
    ((Dummy_9C670*)this)->sub_0049C670();
    if (a1 & 1) {
        PFN_1B4 fp = *(PFN_1B4*)&DAT_0072F1B4;
        (((Dummy_9C670*)DAT_007C5A34)->*fp)();
        int local[2];
        local[0] = 24;
        local[1] = 4;
        sub_006EE890((int)local, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::MetaAttrib<om::String>::vfunc_01 (0x004A7C00, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards a value to a routine with an offset added to the object's stored base value.
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004A7C00.cpp --va 0x004A7C00 --bin pc --size 26 --match 'vfunc_01@?$MetaAttrib@VString@om@@@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004A7C00
// what: Reads the attribute's value (om::String) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttrib<om::String>::vfunc_01 (PC 0x004A7C00, 26 bytes)
// The offset is read through an inline getter (a named local `int offset = m_Offset;` gives the same
// bytes): cl then loads it over `this` (mov ecx,[ecx+14h]) and adds the object from EAX. Read directly
// in the expression it is `mov eax,[ecx+14h]; add eax,[esp+8]`.

namespace container {
struct AllocatorNew {};
template <class T, class A> class ArrayDynamic;
}
namespace om {
class String;
}
extern "C" bool __cdecl sub_006ECC20(int stream, om::String* value);

namespace om {

template <class T> class MetaAttrib
{
public:
    virtual void vfunc_00();
    virtual bool vfunc_01(int stream, void* object);
    int GetOffset() const { return m_Offset; }
    char m_pad04[0x10];
    int m_Offset;   // +0x14: where the attribute sits in the object
};

template <class T> bool MetaAttrib<T>::vfunc_01(int stream, void* object)
{
    return sub_006ECC20(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttrib<om::String >;

}

// ============================================================================
// [VERIFIED] om::MetaAttrib<om::String>::vfunc_02 (0x004A7C20, 26 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as om::MetaAttrib<om::String>::vfunc_01 (PC 0x004A7C00), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x004A7C20
// what: Forwards a value to a routine with an offset added to the object's stored base value.
// tool: claude-haiku
extern "C" void __cdecl sub_006ECBD0(int a, int b);
class Class_004A7C20 { public: void sub_004A7C20(int a1, int a2); char m_pad00[0x14]; volatile int m_14; };
void Class_004A7C20::sub_004A7C20(int a1, int a2) { int base = m_14; sub_006ECBD0(a1, base + a2); }

// ============================================================================
// [VERIFIED] om::MetaAttrib<om::String>::vfunc_00 (0x004A7D60, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes the object and, when a flag bit is set, invokes a stored callback and sends a short setup record.
// ============================================================================
// bin: pc
// va: 0x004A7D60
// what: Initializes the object and, when a flag bit is set, invokes a stored callback and sends a short setup record.
// tool: claude-haiku
extern "C" char DAT_007C634C[];
extern "C" int DAT_0072F1B4;
extern "C" void __cdecl sub_006EE890(int a, int b);

struct Dummy_7960 { void sub_004A7960(); void sub_0072F1B4_target(); };
typedef void (Dummy_7960::*PFN_1B4)();

class sub_004A7D60_Obj {
public:
    sub_004A7D60_Obj* sub_004A7D60(int a1);
};

sub_004A7D60_Obj* sub_004A7D60_Obj::sub_004A7D60(int a1)
{
    ((Dummy_7960*)this)->sub_004A7960();
    if (a1 & 1) {
        PFN_1B4 fp = *(PFN_1B4*)&DAT_0072F1B4;
        (((Dummy_7960*)DAT_007C634C)->*fp)();
        int local[2];
        local[0] = 28;
        local[1] = 4;
        sub_006EE890((int)local, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<om::String>::vfunc_03 (0x004A7E90, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004A7E90.cpp --va 0x004A7E90 --bin pc --match 'vfunc_03@?$MetaAttribScalar@VString@om@@@om@@|vfunc_03@?$MetaAttribScalar@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004A7E90
// unit: same source as xb 0x00083940 (om::MetaAttribScalar<om::String>::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// om::MetaAttribScalar<om::String>::vfunc_03 (0x00083940, 19 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_006EB9D0(int);
};

namespace om { class String; }

namespace om { 
template <class T0> class MetaAttribScalar
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
    char m_pad04[0x10];
    int m_Field14; // +0x14
    char m_pad18[0x1C];
    int m_Field34; // +0x34
};
}

template <> void om::MetaAttribScalar<om::String>::vfunc_03(int a1)
{
    ((Object*)m_Field14 + a1)->sub_006EB9D0((int)(&m_Field34));
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<om::String>::vfunc_00 (0x004A7EB0, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes the object and, when a flag bit is set, fires a stored callback and sends a 64-byte setup record.
// ============================================================================
// bin: pc
// va: 0x004A7EB0
// what: Initializes the object and, when a flag bit is set, fires a stored callback and sends a 64-byte setup record.
// tool: claude-haiku
extern "C" char DAT_007C608C[];
extern "C" int DAT_0072F1B4;
extern "C" void __cdecl sub_006EE890(int a, int b);

struct Dummy_7F00 { void sub_004A7F00(); };
typedef void (Dummy_7F00::*PFN_1B4)();

class sub_004A7EB0_Obj {
public:
    sub_004A7EB0_Obj* sub_004A7EB0(int a1);
};

sub_004A7EB0_Obj* sub_004A7EB0_Obj::sub_004A7EB0(int a1)
{
    ((Dummy_7F00*)this)->sub_004A7F00();
    if (a1 & 1) {
        PFN_1B4 fp = *(PFN_1B4*)&DAT_0072F1B4;
        (((Dummy_7F00*)DAT_007C608C)->*fp)();
        int local[2];
        local[0] = 64;
        local[1] = 4;
        sub_006EE890((int)local, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::TRbTree<om::MetaTypeBase, 4>::Comp<om::MetaTypeBase, 4, om::String>::vfunc_00 (0x006EC860, 45 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes a stored value and the argument (reduced by 4, or 0 when the argument is 0) to a routine.
// ============================================================================
// bin: pc
// va: 0x006EC860
// what: Passes a stored value and the argument (reduced by 4, or 0 when the argument is 0) to a routine.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_006EC860.cpp --va 0x006EC860 --bin pc --match 'sub_006EC860'
// bin: pc
// va: 0x006EC860
// what: Passes the value at +0x08 and the argument minus 4 (0 when the argument is 0) to 0x2445D0.
// how: twin
// unit: byte twin of xb 0x002D2290 (xb_002D2290): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

extern "C" void __cdecl sub_006EC7D0(int a1, int a2);

class Class_006EC860
{
public:
    void sub_006EC860(int a1);
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

void Class_006EC860::sub_006EC860(int a1)
{
    int second;

    if (a1) {
        second = a1 + -4;
    } else {
        second = 0;
    }
    sub_006EC7D0(m_Field08, second);
}

// ============================================================================
// [VERIFIED] om::TRbTree<audio::SeqEventTypeBase, 4>::Comp<audio::SeqEventTypeBase, 4, om::String>::vfunc_00 (0x006F5950, 86 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Compares the name at the argument with the one at +0x08 and returns 0 when equal, otherwise -1 or 1 by their order.
// ============================================================================
// bin: pc
// va: 0x006F5950
// what: Compares the name at the argument with the one at +0x08 and returns 0 when equal, otherwise -1 or 1 by their order.
// tool: gpt-6.1-sol
// how: read

extern "C" int __cdecl strcmp(const char*,const char*);
// origin-what: Compares the name at the argument with the one at +0x08 and returns 0 when equal, otherwise -1 or 1 by their order.
// origin-how: twin
// unit: same source as xb 0x002D76A0 (sub_002D76A0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_006F5950 (0x002D76A0, 86 bytes)

struct Unk_006F5950 {
    int sub_006EB6D0();
};

class Class_006F5950 {
  public:
    int sub_006F5950(int arg0);
    char m_pad00[0x8]; /* off 0x0 */
    int m_Field08;     /* off 0x8 */
};

int Class_006F5950::sub_006F5950(int arg0) {
    int value;
    int ptr;
    int ptr2;
    char ch;

    if (arg0) {
        value = arg0 + -4;
    } else {
        value = 0;
    }
    ptr = m_Field08;
    ptr2 = ((Unk_006F5950 *)(value + 32))->sub_006EB6D0();
    value = ((Unk_006F5950 *)ptr)->sub_006EB6D0();
    return strcmp((const char*)value,(const char*)ptr2);
}

