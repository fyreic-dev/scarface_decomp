// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, om/MetaAttribScalar_bool_.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<bool>::vfunc_01 (0x004A7D20, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004A7D20.cpp --va 0x004A7D20 --bin pc --size 26 --match 'vfunc_01@?$MetaAttribScalar@_N@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004A7D20
// what: Reads the attribute's value (bool) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttribScalar<bool>::vfunc_01 (PC 0x004A7D20, 26 bytes)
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
extern "C" bool __cdecl sub_006F3300(int stream, bool* value);

namespace om {

template <class T> class MetaAttribScalar
{
public:
    virtual void vfunc_00();
    virtual bool vfunc_01(int stream, void* object);
    int GetOffset() const { return m_Offset; }
    char m_pad04[0x10];
    int m_Offset;   // +0x14: where the attribute sits in the object
};

template <class T> bool MetaAttribScalar<T>::vfunc_01(int stream, void* object)
{
    return sub_006F3300(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttribScalar<bool >;

}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<bool>::vfunc_02 (0x004A7D40, 27 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the byte at a given offset in an object's buffer, along with a first argument, to a routine.
// ============================================================================
// bin: pc
// va: 0x004A7D40
// what: Passes the byte at a given offset in an object's buffer, along with a first argument, to a routine.
// tool: glm
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004A7D40.cpp --va 0x004A7D40 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@?$MetaAttribScalar@_N@om@@|vfunc_02@?$MetaAttribScalar@Vbool@@@om@|vfunc_02@?$MetaAttribScalar@Ubool@@@om@' --size 27

extern "C" void __cdecl sub_006F3330(int a, unsigned char b);

class Class_004A7D40 {
  public:
    void sub_004A7D40(int a1, int a2);
    char m_pad00[0x14];                /* off 0x0 */
    unsigned char *volatile m_Field14; /* off 0x14 */
};

void Class_004A7D40::sub_004A7D40(int a1, int a2) {
    unsigned char *ptr = m_Field14;
    sub_006F3330(a1, ptr[a2]);
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<bool>::vfunc_03 (0x004A81A0, 16 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004A81A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004A81A0.cpp --va 0x004A81A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@?$MetaAttribScalar@_N@om@@|vfunc_03@?$MetaAttribScalar@Vbool@@@om@|vfunc_03@?$MetaAttribScalar@Ubool@@@om@' --size 16

// unit: byte twin of xb 0x00083970 (om::MetaAttribScalar<bool>::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// om::MetaAttribScalar<bool>::vfunc_03 (0x00083970, 16 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace om {
template <class T0> class MetaAttribScalar {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1);
    char m_pad04[0x10];
    int m_Field14; // +0x14
    char m_pad18[0x6];
    bool m_Field1E; // +0x1E
};
} // namespace om

template <> void om::MetaAttribScalar<bool>::vfunc_03(int a1) {
    *(bool *)(a1 + m_Field14) = m_Field1E;
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<bool>::vfunc_00 (0x004A81B0, 68 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004A81B0
// what: The deleting destructor: runs the destructor (0x004A7960) and, when asked to (bit 0), frees the
// what: 0x20-byte object the way the type's own operator delete does.
// tool: Claude Fable 5.2

// sub_004A81B0 (PC 0x004A81B0, 68 bytes)
// The type information of what the object is, and type_info::name through the import table.
class Class_007C6110
{
};

extern "C" Class_007C6110 DAT_007C6110;
extern "C" void (Class_007C6110::*DAT_0072F1B4)();

// What the allocator is told about the block.
struct Request
{
    int m_Size;    // +0x00
    int m_Align;   // +0x04
};

extern "C" void __cdecl sub_006EE890(Request* request, void* object);

class Class_004A81B0
{
public:
    Class_004A81B0* sub_004A81B0(unsigned int a1);
    void sub_004A7960();
};

Class_004A81B0* Class_004A81B0::sub_004A81B0(unsigned int a1)
{
    sub_004A7960();
    if (a1 & 1) {
        (DAT_007C6110.*DAT_0072F1B4)();
        Request request;
        request.m_Size = 0x20;
        request.m_Align = 4;
        sub_006EE890(&request, this);
    }
    return this;
}

