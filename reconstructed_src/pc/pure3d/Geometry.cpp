// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/Geometry.cpp (11 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 11 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_21 (0x0069C5C0, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::Geometry::vfunc_21 (0x0027FE30), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::Geometry::vfunc_21 (0x0069C5C0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class Geometry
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
    virtual float vfunc_21();
    char m_pad04[0x54];
    float m_Field58; // +0x58
};

float Geometry::vfunc_21()
{
    return m_Field58;
}

}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_22 (0x0069C5D0, 10 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Stores its argument in the 4-byte member at +0x58.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0069C5D0.cpp --va 0x0069C5D0 --bin pc --match sub_0069C5D0
// bin: pc
// va: 0x0069C5D0
// what: Stores its argument in the 4-byte member at +0x58.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_0069C5D0
{
public:
    char m_Pad00[0x58];
    int m_Field58;
    void sub_0069C5D0(int value);
};

void Class_0069C5D0::sub_0069C5D0(int value)
{
    m_Field58 = value;
}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_08 (0x0069C5E0, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Passes two values to the attached object's virtual callback when present, then always forwards them to a local operation.
// ============================================================================
// bin: pc
// va: 0x0069C5E0
// what: Passes two values to the attached object's virtual callback when present, then always forwards them to a local operation.
// tool: gpt-6.1-sol
// how: read

struct Field64
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int);
};

struct Pair {int a1,a2;};
class Class_0069C5E0
{
public:
    void sub_0069C5E0(Pair args);
    void sub_006833C0(int, int);
    char m_pad00[0x64];
    Field64* m_Field64; // +0x64
};

void Class_0069C5E0::sub_0069C5E0(Pair args)
{
    if (m_Field64) {
        m_Field64->vfunc_08(args.a1, args.a2);
    }
    sub_006833C0(args.a1, args.a2);
}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_10 (0x0069C610, 42 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Notifies an attached sub-object to act, then runs the base routine with the given values.
// ============================================================================
// bin: pc
// va: 0x0069C610
// what: Notifies an attached sub-object to act, then runs the base routine with the given values.
// tool: claude-haiku
struct Field64
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08(int, int);
};

class Class_0069C610
{
public:
    void sub_0069C610(int a1, int a2);
    void sub_006834C0(int a1, int a2);
    char m_pad00[0x64];
    Field64* m_Field64; // +0x64
};

void Class_0069C610::sub_0069C610(int a1, int a2)
{
    if (m_Field64) {
        m_Field64->vfunc_08(0, 1);
    }
    sub_006834C0(a1, a2);
}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_27 (0x0069C640, 19 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069C640
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069C640.cpp --va 0x0069C640 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_27@Geometry@pure3d@@|vfunc_27@Geometry@pure3d@' --size 19

// unit: same source as xb 0x0027FEB0 (pure3d::Geometry::vfunc_27): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// pure3d::Geometry::vfunc_27 (0x0027FEB0, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00683600(void);

namespace pure3d {

class Geometry {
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
    virtual int vfunc_27();
    char m_pad04[0x60];
    int m_Field64; // +0x64
};

int Geometry::vfunc_27() {
    int result;

    result = sub_00683600();
    if (m_Field64) {
        result += 1;
    }
    return result;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_28 (0x0069C660, 28 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Does nothing if the attached object already holds the given value, otherwise updates it.
// ============================================================================
// bin: pc
// va: 0x0069C660
// what: Does nothing if the attached object already holds the given value, otherwise updates it.
// tool: claude-haiku
struct Obj_0069C660
{
    char m_pad00[0x8];
    int m_Field08; // +0x08
};

class Class_0069C660
{
public:
    void sub_0069C660(int a1);
    void sub_00683630(int a1);
    char m_pad00[0x64];
    Obj_0069C660* m_Field64; // +0x64
};

void Class_0069C660::sub_0069C660(int a1)
{
    Obj_0069C660* p = m_Field64;
    if (p && p->m_Field08 == a1) {
        return;
    }
    sub_00683630(a1);
}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_29 (0x0069C680, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069C680
// tool: Claude Opus 5.5
namespace pure3d {
class Geometry
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03(); virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06(); virtual void vfunc_07(); virtual void vfunc_08(); virtual void vfunc_09(); virtual void vfunc_10(); virtual void vfunc_11(); virtual void vfunc_12(); virtual void vfunc_13(); virtual void vfunc_14(); virtual void vfunc_15(); virtual void vfunc_16(); virtual void vfunc_17(); virtual void vfunc_18(); virtual void vfunc_19(); virtual void vfunc_20(); virtual void vfunc_21(); virtual void vfunc_22(); virtual void vfunc_23(); virtual void vfunc_24(); virtual void vfunc_25(); virtual void vfunc_26(); virtual void vfunc_27(); virtual void vfunc_28();
    virtual int vfunc_29(int a1);
    int sub_00683690(int);
    char m_pad04[0x60];
    int m_Field64; // +0x64
};
int Geometry::vfunc_29(int a1)
{
    if (m_Field64) {
        if (!a1)
            return m_Field64;
        a1 -= 1;
    }
    return sub_00683690(a1);
}
}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_11 (0x0069C6A0, 25 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a closing hook on the attached object, then runs the base class routine.
// ============================================================================
// bin: pc
// va: 0x0069C6A0
// what: Calls a closing hook on the attached object, then runs the base class routine.
// tool: claude-haiku
#define VV(n) virtual void v##n() {}

struct Field64_0069C6A0 {
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6) VV(7) VV(8) VV(9)
    VV(10) VV(11) VV(12) VV(13) VV(14) VV(15) VV(16) VV(17) VV(18) VV(19)
    VV(20) VV(21) VV(22) VV(23) VV(24)
    virtual void f25();
};

struct Base_0069C6A0 {
    void sub_00683590();
};

class Obj_0069C6A0 {
public:
    void sub_0069C6A0();
    char pad0[0x64];
    Field64_0069C6A0* m64;
};

void Obj_0069C6A0::sub_0069C6A0() {
    if (m64 != 0) {
        m64->f25();
    }
    ((Base_0069C6A0*)this)->sub_00683590();
}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_09 (0x0069C6C0, 88 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true only if every element in the list passes its check and the optional attached object agrees.
// ============================================================================
// bin: pc
// va: 0x0069C6C0
// what: Returns true only if every element in the list passes its check and the optional attached object agrees.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069C6C0.cpp --va 0x0069C6C0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@Geometry@pure3d@@|vfunc_09@Geometry@pure3d@' --size 88

class Unk_0069C6C0 {
  public:
    bool sub_00683300();
    char pad_00[0x10]; /* off 0x0 */
};

class Unk_0069C6C0_2 {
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
    virtual bool vfunc_24();
};

class Class_0069C6C0 {
  public:
    bool sub_0069C6C0();
    char pad_00[0x44];   /* off 0x0 */
    Unk_0069C6C0 *unk44; /* off 0x44 */
    Unk_0069C6C0 *unk48; /* off 0x48 */
    char pad_4C[0x18];   /* off 0x4c */
    void *unk64;         /* off 0x64 */
};

bool Class_0069C6C0::sub_0069C6C0() {
    int count = unk48 - unk44;
    for (unsigned int i = 0; i < (unsigned int)count; i++) {
        Unk_0069C6C0 *ptr = &unk44[i];
        if (!ptr->sub_00683300()) {
            return false;
        }
    }
    if (unk64 != 0) {
        return ((Unk_0069C6C0_2 *)unk64)->vfunc_24();
    }
    return true;
}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_03 (0x0069CC80, 95 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069CC80
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069CC80.cpp --va 0x0069CC80 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@Geometry@pure3d@@|vfunc_03@Geometry@pure3d@' --size 95

// origin-tool: the portal's starter code (no AI), picked by Claude Fable 5.2

// pure3d::Geometry::vfunc_03 (PC 0x0069CC80, 95 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    virtual void vfunc_00();
    virtual void vfunc_01();
};

extern "C" char DAT_0076B37C[];
extern "C" void __cdecl sub_006E9810(int);

namespace pure3d {

class Geometry
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual Geometry* vfunc_03(int a1);
    void sub_00683D30();
    char m_pad04[0x58];
    int m_Field5C; // +0x5C
    int m_Field60; // +0x60
    int m_Field64; // +0x64
};

template <class T> inline void Release_01(T*& p)
{
    if (p) {
        p->vfunc_01();
        p = 0;
    }
}

Geometry* Geometry::vfunc_03(int a1)
{
    *(int*)this = (int)DAT_0076B37C;
    Release_01(*(Object**)&(m_Field5C));
    Release_01(*(Object**)&(m_Field60));
    Release_01(*(Object**)&(m_Field64));
    sub_00683D30();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] pure3d::Geometry::vfunc_05 (0x0069CD90, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0069CD90
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0069CD90.cpp --va 0x0069CD90 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@Geometry@pure3d@@|vfunc_05@Geometry@pure3d@' --size 31

// unit: byte twin of xb 0x002805A0 (pure3d::Geometry::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// pure3d::Geometry::vfunc_05 (0x002805A0, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_0069CCE0(int);
};

extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class Geometry {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int Geometry::vfunc_05() {
    int value;

    value = sub_006E97D0(104);
    if (value) {
        return ((Object *)value)->sub_0069CCE0((int)this);
    }
    return 0;
}

} // namespace pure3d

