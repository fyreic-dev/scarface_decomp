// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/PrimGroup.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::PrimGroup::vfunc_14 (0x006A46B0, 24 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards the given value, with a fixed tag, to an interface held by a sub-object.
// ============================================================================
// bin: pc
// va: 0x006A46B0
// what: Forwards the given value, with a fixed tag, to an interface held by a sub-object.
// tool: claude-haiku
class Inner_006A46B0
{
public:
    virtual void vf_00(); virtual void vf_01(); virtual void vf_02(); virtual void vf_03(); virtual void vf_04(); virtual void vf_05(); virtual void vf_06();
    virtual void vf_07(int c, int a);
};

class Mid_006A46B0
{
public:
    char m_pad00[0xc];
    Inner_006A46B0* m_Field0C;
};

class Class_006A46B0
{
public:
    void sub_006A46B0(int a1);
    char m_pad00[0x38];
    Mid_006A46B0* m_Field38;
};

void Class_006A46B0::sub_006A46B0(int a1)
{
    Mid_006A46B0* h = m_Field38;
    int a2 = a1;
    h->m_Field0C->vf_07(0x45444146, a2);
}

// ============================================================================
// [VERIFIED] pure3d::PrimGroup::vfunc_15 (0x006A46D0, 24 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Forwards the given value, with a different fixed tag, to an interface held by a sub-object.
// ============================================================================
// bin: pc
// va: 0x006A46D0
// what: Forwards the given value, with a different fixed tag, to an interface held by a sub-object.
// tool: claude-haiku
#define VV(n) virtual void v##n() {}

struct Obj_006A46D0
{
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6)
    virtual void v7(int a, int b) {}
};

struct Mid_006A46D0
{
    char pad[0x0C];
    Obj_006A46D0* m_Field0C;
};

class Class_006A46D0
{
public:
    void sub_006A46D0(int a1);
    char pad[0x38];
    Mid_006A46D0* m_Field38;
};

void Class_006A46D0::sub_006A46D0(int a1)
{
    Mid_006A46D0* h = m_Field38;
    int a2 = a1;
    h->m_Field0C->v7(0x544e5443, a2);
}

// ============================================================================
// [VERIFIED] pure3d::PrimGroup::vfunc_09 (0x006A46F0, 4 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::PrimGroup::vfunc_09 (Proto 0x0024F280), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::PrimGroup::vfunc_09 (Proto 0x006A46F0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class PrimGroup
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
    virtual int vfunc_09();
    char m_pad04[0x34];
    int m_Field38; // +0x38
};

int PrimGroup::vfunc_09()
{
    return m_Field38;
}

}

// ============================================================================
// [VERIFIED] pure3d::PrimGroup::vfunc_11 (0x006A4700, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns bit 1 of the flags byte at +0x16 of the object pointed to at +0x38, or false when the pointer is null.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A4700.cpp --va 0x006A4700 --bin pc --match 'vfunc_11@PrimGroup@pure3d'
// bin: pc
// va: 0x006A4700
// what: Returns bit 1 of the flags byte at +0x16 of the object pointed to at +0x38, or false when the pointer is null.
// how: twin
// unit: byte twin of xb 0x002929D0 (xb_002929D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

namespace pure3d {

struct Shader_006A4700
{
    char m_pad00[0x16];
    unsigned char m_Bit0 : 1;
    unsigned char m_Bit1 : 1;    // +0x16 bit 1
};

class PrimGroup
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
    virtual bool vfunc_11();
    char m_pad04[0x34];
    Shader_006A4700* m_Field38;  // +0x38
};

bool PrimGroup::vfunc_11()
{
    if (m_Field38)
        return m_Field38->m_Bit1;
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::PrimGroup::vfunc_12 (0x006A4720, 19 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns bit 2 of the flags byte at +0x16 of the object pointed to by +0x38, or false if null.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A4720.cpp --va 0x006A4720 --bin pc --match 'vfunc_12@PrimGroup@pure3d@@|vfunc_12@PrimGroup@pure3d@'
// bin: pc
// va: 0x006A4720
// what: Returns bit 2 of the flags byte at +0x16 of the object pointed to by +0x38, or false if null.
// how: twin
// unit: byte twin of xb 0x002929F0 (pure3d::PrimGroup::vfunc_12): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Gemini 4 Neon (the xb match), carried over by port_twins.py

struct Field38_006A4720
{
    char m_pad00[0x16];
    unsigned char m_Flag0 : 1;
    unsigned char m_Flag1 : 1;
    unsigned char m_Flag2 : 1;
};

namespace pure3d {

class PrimGroup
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
    virtual bool vfunc_12();
    char m_pad04[0x34];
    Field38_006A4720* m_Field38; // +0x38
};

bool PrimGroup::vfunc_12()
{
    if (m_Field38) {
        return m_Field38->m_Flag2;
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] pure3d::PrimGroup::vfunc_10 (0x006A4C60, 110 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores a new event, releases the previous one, and sets a result code from the event's type.
// ============================================================================
// bin: pc
// va: 0x006A4C60
// what: Stores a new event, releases the previous one, and sets a result code from the event's type.
// tool: claude-haiku
class Ev {
public:
    virtual void f0() throw(...);
    virtual void f1() throw(...);
    char pad[0x14 - 4];
    unsigned char t14;
    unsigned char t15;
};

class sub_006A4C60_Owner {
public:
    char a[0x0c];
    int c;
    char b[0x38 - 0x10];
    Ev* f38;
    void sub_006A4C60(Ev* p) throw(...);
};

void sub_006A4C60_Owner::sub_006A4C60(Ev* p) throw(...) {
    if (p) p->f0();
    Ev* old = f38;
    if (old) old->f1();
    f38 = p;
    if (p) {
        if (p->t15 == 5) {
            c = 0x1f;
            return;
        }
        unsigned char t = p->t14;
        if (t == 1 || t == 2 || t == 3 || t == 7 || t == 4 || t == 5 || t == 6) {
            c = 1;
            return;
        }
    }
    c = 0;
}

// ============================================================================
// [VERIFIED] pure3d::PrimGroup::vfunc_03 (0x006A5F80, 57 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A5F80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A5F80.cpp --va 0x006A5F80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@PrimGroup@pure3d@@|vfunc_03@PrimGroup@pure3d@' --size 57

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// pure3d::PrimGroup::vfunc_03 (PC 0x006A5F80, 57 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0076C07C[];
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class PrimGroup
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual PrimGroup* vfunc_03(int a1);
    void sub_00685FB0();
    char m_pad04[0x34];
    int m_Field38; // +0x38
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

PrimGroup* PrimGroup::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076C07C;
    Release_01(*(Object**)&(m_Field38));
    sub_00685FB0();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

