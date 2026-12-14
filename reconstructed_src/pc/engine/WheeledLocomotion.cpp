// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/WheeledLocomotion.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 7 of 9 functions matched (77.78%). NOT COMPLETE YET.
// The 2 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] WheeledLocomotion::vfunc_04 (0x004C34B0, 87 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets this object by cleaning up its sub-objects and each element in its list, then clearing its state.
// ============================================================================
// bin: pc
// va: 0x004C34B0
// what: Resets this object by cleaning up its sub-objects and each element in its list, then clearing its state.
// tool: claude-haiku
struct Self0
{
    void sub_005E1BB0();
};

struct AObj
{
    void sub_004D0B60(int a);
};

struct BObj
{
    void sub_004E5CC0();
};

struct Elem
{
    void sub_004E3360();
};

class Class_004C34B0
{
public:
    void sub_004C34B0();
    char m_pad00[4];
    AObj* m_Field04;
    BObj* m_Field08;
    int m_Field0C;
    char* m_Field10;
    float m_Field14;
    unsigned char m_Field18;
};

void Class_004C34B0::sub_004C34B0()
{
    ((Self0*)this)->sub_005E1BB0();
    if (m_Field04) {
        m_Field04->sub_004D0B60(0);
    }
    if (m_Field08) {
        m_Field08->sub_004E5CC0();
    }
    for (int i = 0; i < m_Field0C; i++) {
        ((Elem*)(m_Field10 + i * 0x224))->sub_004E3360();
    }
    m_Field18 = 0;
    m_Field14 = -1.0f;
}

// ============================================================================
// [VERIFIED] WheeledLocomotion::vfunc_02 (0x004C3510, 76 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004C3510
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004C3510.cpp --va 0x004C3510 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_02@WheeledLocomotion@@|vfunc_02@WheeledLocomotion@' --size 76

// unit: same source as xb 0x0009CC20 (WheeledLocomotion::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// WheeledLocomotion::vfunc_02 (0x0009CC20, 85 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    int sub_004E5DD0();
};

struct Object
{
    void sub_004E1D00(int, int);
};

struct Unk_004C3510
{
    char pad_00[0x224]; /* off 0x00 */
};

extern "C" void __stdcall sub_00438400(int);

class WheeledLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int a1);
    char m_pad04[0x4];
    Field08* m_Field08; // +0x08
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

void WheeledLocomotion::vfunc_02(int a1)
{
    int value;

    sub_00438400(a1);
    value = m_Field08->sub_004E5DD0();
    if (value) {
        for (int i = 0; i < m_Field0C; i++) {
            ((Object*)&((Unk_004C3510*)m_Field10)[i])->sub_004E1D00(a1, value);
        }
    }
}

// ============================================================================
// [VERIFIED] WheeledLocomotion::vfunc_05 (0x004C3720, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as WheeledLocomotion::vfunc_05 (0x0009CE20), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledLocomotion::vfunc_05 (0x004C3720, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class WheeledLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a1);
    char m_pad04[0x15];
    bool m_Field19; // +0x19
};

void WheeledLocomotion::vfunc_05(int a1)
{
    m_Field19 = a1 == 1;
    a1 == 1;
}

// ============================================================================
// [VERIFIED] WheeledLocomotion::vfunc_06 (0x004C3730, 51 B)
// By: RRutherrfordd (Founder) | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// WheeledLocomotion::vfunc_06 (PC 0x004C3730, 51 bytes)
// Walks the per-wheel array and hands the same argument to every entry.
// What the argument means is not visible here, so a1 and sub_004E10E0 keep
// their stand-in names.

// One entry of the array WheeledLocomotion walks. Named Wheel only because the
// owning class is WheeledLocomotion and it holds a counted array of identical
// 0x224-byte entries that all get the same calls (here and in vfunc_02).
// The struct is deliberately left unsized (sizeof == 1), so pointer arithmetic
// on Wheel* is in bytes and the stride is written out explicitly below.
struct Wheel
{
    void sub_004E10E0(int);
};

class WheeledLocomotion
{
public:
    // Slot 0: the matched body (0x004C4060) runs the destructor and then frees
    // `this` if (flags & 1), which is the scalar deleting destructor shape.
    virtual void ScalarDeletingDestructor();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06(int a1);
    char m_pad04[0x8];
    int m_WheelCount;   // +0x0C  loop bound for the array at +0x10 (here and in vfunc_02)
    Wheel* m_Wheels;    // +0x10  base of the array, entries 0x224 bytes apart
};

void WheeledLocomotion::vfunc_06(int a1)
{
    int arg, byteOffset, wheelIndex;

    wheelIndex = 0;
    if (m_WheelCount > 0) {
        arg = a1;
        byteOffset = 0;
        do {
            (m_Wheels + byteOffset)->sub_004E10E0(arg);
            wheelIndex += 1;
            byteOffset += 548;   // 0x224: size of one array entry
        } while (wheelIndex < m_WheelCount);
    }
}

// ============================================================================
// [VERIFIED] WheeledLocomotion::vfunc_07 (0x004C3840, 51 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004C3840
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004C3840.cpp --va 0x004C3840 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_07@WheeledLocomotion@@|vfunc_07@WheeledLocomotion@' --size 51

// Same machine code as WheeledLocomotion::vfunc_06 (PC 0x004C3730), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledLocomotion::vfunc_07 (PC 0x004C3840, 51 bytes)

struct Object {
    void sub_004E38B0(int);
};

class WheeledLocomotion {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
    int m_Field10; // +0x10
};

void WheeledLocomotion::vfunc_07(int arg0) {
    int i = 0;

    if (m_Field0C > i) {
        int offset = 0;
        do {
            ((Object *)m_Field10 + offset)->sub_004E38B0(arg0);
            i++;
            offset += 548;
        } while (i < m_Field0C);
    }
}

// ============================================================================
// [VERIFIED] WheeledLocomotion::vfunc_08 (0x004C3880, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs a per-element update on every entry in this object's list.
// ============================================================================
// bin: pc
// va: 0x004C3880
// what: Runs a per-element update on every entry in this object's list.
// tool: claude-haiku
extern "C" void __fastcall sub_004E39D0(void* p);

extern "C" void __fastcall sub_004C3880(char* self)
{
    int i = 0;
    if (*(int*)(self + 0xc) > 0) {
        int b = 0;
        do {
            sub_004E39D0(*(char**)(self + 0x10) + b);
            i++;
            b += 0x224;
        } while (i < *(int*)(self + 0xc));
    }
}

// ============================================================================
// [VERIFIED] WheeledLocomotion::vfunc_00 (0x004C4060, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// WheeledLocomotion::vfunc_00 (0x004C4060, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004C39A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class WheeledLocomotion
{
public:
    virtual WheeledLocomotion* vfunc_00(int a1);
};

WheeledLocomotion* WheeledLocomotion::vfunc_00(int a1)
{
    sub_004C39A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

