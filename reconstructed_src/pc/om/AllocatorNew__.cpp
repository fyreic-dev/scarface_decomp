// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, om/AllocatorNew__.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 12 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] om::MetaAttrib<container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>>::vfunc_00 (0x004A7CD0, 68 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004A7CD0
// what: The deleting destructor: runs the destructor (0x004A7960) and, when asked to (bit 0), frees the
// what: 0x1c-byte object the way the type's own operator delete does.
// tool: Claude Fable 5.2

// sub_004A7CD0 (PC 0x004A7CD0, 68 bytes)
// The type information of what the object is, and type_info::name through the import table.
class Class_007C62A0
{
};

extern "C" Class_007C62A0 DAT_007C62A0;
extern "C" void (Class_007C62A0::*DAT_0072F1B4)();

// What the allocator is told about the block.
struct Request
{
    int m_Size;    // +0x00
    int m_Align;   // +0x04
};

extern "C" void __cdecl sub_006EE890(Request* request, void* object);

class Class_004A7CD0
{
public:
    Class_004A7CD0* sub_004A7CD0(unsigned int a1);
    void sub_004A7960();
};

Class_004A7CD0* Class_004A7CD0::sub_004A7CD0(unsigned int a1)
{
    sub_004A7960();
    if (a1 & 1) {
        (DAT_007C62A0.*DAT_0072F1B4)();
        Request request;
        request.m_Size = 0x1c;
        request.m_Align = 4;
        sub_006EE890(&request, this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::MetaAttrib<container::ArrayDynamic<om::String, container::AllocatorNew>>::vfunc_00 (0x004A7DB0, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes the object and, when a flag bit is set, invokes a stored callback and sends a short setup record.
// ============================================================================
// bin: pc
// va: 0x004A7DB0
// what: Initializes the object and, when a flag bit is set, invokes a stored callback and sends a short setup record.
// tool: claude-haiku
extern "C" char DAT_007C6200[];
extern "C" void __cdecl sub_004A7960(void);
extern "C" void __cdecl sub_006EE890(int, int);
extern "C" void (__fastcall *DAT_0072F1B4)(void*);

class Class_004A7DB0
{
public:
    Class_004A7DB0* sub_004A7DB0(unsigned char a1);
};

Class_004A7DB0* Class_004A7DB0::sub_004A7DB0(unsigned char a1)
{
    int loc[2];

    sub_004A7960();
    if (a1 & 1) {
        DAT_0072F1B4((void*)DAT_007C6200);
        loc[0] = 28;
        loc[1] = 4;
        sub_006EE890((int)loc, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::MetaAttrib<container::ArrayDynamic<om::String, container::AllocatorNew>>::vfunc_02 (0x004A8200, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards a value to a routine with an offset added to the object's stored base value.
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004A8200.cpp --va 0x004A8200 --bin pc --size 26 --match 'vfunc_02@?$MetaAttrib@V?$ArrayDynamic@VString@om@@UAllocatorNew@container@@@container@@@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004A8200
// what: Writes the attribute's value (container::ArrayDynamic<om::String, container::AllocatorNew>) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttrib<container::ArrayDynamic<om::String, container::AllocatorNew>>::vfunc_02 (PC 0x004A8200, 26 bytes)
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
extern "C" bool __cdecl sub_004A8220(int stream, container::ArrayDynamic<om::String, container::AllocatorNew>* value);

namespace om {

template <class T> class MetaAttrib
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual bool vfunc_02(int stream, void* object);
    int GetOffset() const { return m_Offset; }
    char m_pad04[0x10];
    int m_Offset;   // +0x14: where the attribute sits in the object
};

template <class T> bool MetaAttrib<T>::vfunc_02(int stream, void* object)
{
    return sub_004A8220(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttrib<container::ArrayDynamic<om::String, container::AllocatorNew> >;

}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew>>::vfunc_02 (0x004A8290, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004A8290.cpp --va 0x004A8290 --bin pc --size 26 --match 'vfunc_02@?$MetaAttribScalar@V?$ArrayDynamic@GUAllocatorNew@container@@@container@@@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004A8290
// what: Writes the attribute's value (container::ArrayDynamic<unsigned short, container::AllocatorNew>) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew>>::vfunc_02 (PC 0x004A8290, 26 bytes)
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
extern "C" bool __cdecl sub_004A82B0(int stream, container::ArrayDynamic<unsigned short, container::AllocatorNew>* value);

namespace om {

template <class T> class MetaAttribScalar
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual bool vfunc_02(int stream, void* object);
    int GetOffset() const { return m_Offset; }
    char m_pad04[0x10];
    int m_Offset;   // +0x14: where the attribute sits in the object
};

template <class T> bool MetaAttribScalar<T>::vfunc_02(int stream, void* object)
{
    return sub_004A82B0(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew> >;

}

// ============================================================================
// [VERIFIED] om::MetaAttrib<container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>>::vfunc_02 (0x004A83B0, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards a value to a routine with an offset added to the object's stored base value.
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004A83B0.cpp --va 0x004A83B0 --bin pc --size 26 --match 'vfunc_02@?$MetaAttrib@V?$ArrayDynamic@V?$ArrayDynamic@VString@om@@UAllocatorNew@container@@@container@@UAllocatorNew@2@@container@@@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004A83B0
// what: Writes the attribute's value (container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttrib<container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>>::vfunc_02 (PC 0x004A83B0, 26 bytes)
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
extern "C" bool __cdecl sub_004A83D0(int stream, container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>* value);

namespace om {

template <class T> class MetaAttrib
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual bool vfunc_02(int stream, void* object);
    int GetOffset() const { return m_Offset; }
    char m_pad04[0x10];
    int m_Offset;   // +0x14: where the attribute sits in the object
};

template <class T> bool MetaAttrib<T>::vfunc_02(int stream, void* object)
{
    return sub_004A83D0(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttrib<container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew> >;

}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew>>::vfunc_03 (0x004A84C0, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a method on an object found at an offset from this one, passing it the address of a field.
// ============================================================================
// bin: pc
// va: 0x004A84C0
// what: Calls a method on an object found at an offset from this one, passing it the address of a field.
// tool: claude-haiku
class Class_004A84E0
{
public:
    void sub_004A84E0(int p);
};

class Class_004A84C0
{
public:
    void sub_004A84C0(int a1);
    char m_pad00[0x14];
    int m_Field14;
    char m_pad18[0x24];
    int m_Field3C;
};

void Class_004A84C0::sub_004A84C0(int a1)
{
    Class_004A84E0* o = (Class_004A84E0*)(m_Field14 + a1);
    o->sub_004A84E0((int)(&m_Field3C));
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew>>::vfunc_00 (0x004A85E0, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes the object and, when a flag bit is set, invokes a stored callback and sends a short setup record.
// ============================================================================
// bin: pc
// va: 0x004A85E0
// what: Initializes the object and, when a flag bit is set, invokes a stored callback and sends a short setup record.
// tool: claude-haiku
extern "C" char DAT_007C61A0[];
extern "C" int DAT_0072F1B4;
extern "C" void __cdecl sub_006EE890(int a, int b);

struct Dummy_8630 { void sub_004A8630(); };
typedef void (Dummy_8630::*PFN_1B4)();

class sub_004A85E0_Obj {
public:
    sub_004A85E0_Obj* sub_004A85E0(int a1);
};

sub_004A85E0_Obj* sub_004A85E0_Obj::sub_004A85E0(int a1)
{
    ((Dummy_8630*)this)->sub_004A8630();
    if (a1 & 1) {
        PFN_1B4 fp = *(PFN_1B4*)&DAT_0072F1B4;
        (((Dummy_8630*)DAT_007C61A0)->*fp)();
        int local[2];
        local[0] = 76;
        local[1] = 4;
        sub_006EE890((int)local, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<container::ArrayDynamic<om::String, container::AllocatorNew>>::vfunc_03 (0x004A8710, 19 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes the address of a field to a method on an object found at an offset from this one.
// ============================================================================
// bin: pc
// va: 0x004A8710
// what: Passes the address of a field to a method on an object found at an offset from this one.
// tool: claude-haiku
class Target_004A8730
{
public:
    void sub_004A8730(int* p);
};

class Class_004A8710
{
public:
    void sub_004A8710(int a1);
    char m_pad00[0x14];
    int m_Field14;
    char m_pad18[0x24];
    int m_Field3C;
};

void Class_004A8710::sub_004A8710(int a1)
{
    ((Target_004A8730*)(m_Field14 + a1))->sub_004A8730(&m_Field3C);
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<container::ArrayDynamic<om::String, container::AllocatorNew>>::vfunc_00 (0x004A88B0, 68 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Initializes the object and, when a flag bit is set, fires a stored callback and sends a 76-byte setup record.
// ============================================================================
// bin: pc
// va: 0x004A88B0
// what: Initializes the object and, when a flag bit is set, fires a stored callback and sends a 76-byte setup record.
// tool: claude-haiku
extern "C" char DAT_007C6138[];
extern "C" void (__fastcall* DAT_0072F1B4)(void*);
extern "C" void __cdecl sub_006EE890(int, int);

struct sub_004A88B0_L {
    int a;
    int b;
};

class Class_004A88B0
{
public:
    void sub_004A8900() throw(...);
    Class_004A88B0* sub_004A88B0(int a1) throw(...);
};

Class_004A88B0* Class_004A88B0::sub_004A88B0(int a1) throw(...)
{
    sub_004A8900();
    if (a1 & 1) {
        DAT_0072F1B4((void*)DAT_007C6138);
        sub_004A88B0_L l;
        l.a = 0x4c;
        l.b = 4;
        sub_006EE890((int)&l, (int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] om::MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew>>::vfunc_01 (0x004A89D0, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards a value to a routine with an offset added to the object's stored base value.
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004A89D0.cpp --va 0x004A89D0 --bin pc --size 26 --match 'vfunc_01@?$MetaAttribScalar@V?$ArrayDynamic@GUAllocatorNew@container@@@container@@@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004A89D0
// what: Reads the attribute's value (container::ArrayDynamic<unsigned short, container::AllocatorNew>) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew>>::vfunc_01 (PC 0x004A89D0, 26 bytes)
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
extern "C" bool __cdecl sub_004A89F0(int stream, container::ArrayDynamic<unsigned short, container::AllocatorNew>* value);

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
    return sub_004A89F0(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttribScalar<container::ArrayDynamic<unsigned short, container::AllocatorNew> >;

}

// ============================================================================
// [VERIFIED] om::MetaAttrib<container::ArrayDynamic<om::String, container::AllocatorNew>>::vfunc_01 (0x004AB690, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004AB690.cpp --va 0x004AB690 --bin pc --size 26 --match 'vfunc_01@?$MetaAttrib@V?$ArrayDynamic@VString@om@@UAllocatorNew@container@@@container@@@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004AB690
// what: Reads the attribute's value (container::ArrayDynamic<om::String, container::AllocatorNew>) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttrib<container::ArrayDynamic<om::String, container::AllocatorNew>>::vfunc_01 (PC 0x004AB690, 26 bytes)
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
extern "C" bool __cdecl sub_004AB6B0(int stream, container::ArrayDynamic<om::String, container::AllocatorNew>* value);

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
    return sub_004AB6B0(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttrib<container::ArrayDynamic<om::String, container::AllocatorNew> >;

}

// ============================================================================
// [VERIFIED] om::MetaAttrib<container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>>::vfunc_01 (0x004AB8D0, 26 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_revise/pc_004AB8D0.cpp --va 0x004AB8D0 --bin pc --size 26 --match 'vfunc_01@?$MetaAttrib@V?$ArrayDynamic@V?$ArrayDynamic@VString@om@@UAllocatorNew@container@@@container@@UAllocatorNew@2@@container@@@om@@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004AB8D0
// what: Reads the attribute's value (container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>) at its offset in an object through the stream.
// tool: Claude Opus 5.5

// om::MetaAttrib<container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>>::vfunc_01 (PC 0x004AB8D0, 26 bytes)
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
extern "C" bool __cdecl sub_004AB8F0(int stream, container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew>* value);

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
    return sub_004AB8F0(stream, (T*)((char*)object + GetOffset()));
}

template class MetaAttrib<container::ArrayDynamic<container::ArrayDynamic<om::String, container::AllocatorNew>, container::AllocatorNew> >;

}

