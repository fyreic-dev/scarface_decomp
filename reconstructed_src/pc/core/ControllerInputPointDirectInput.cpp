// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ControllerInputPointDirectInput.cpp (14 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 14 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_11 (0x006DD1C0, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: DirectInput input point: stores the range (minimum at +0x24, maximum at +0x28).
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006DD1C0.cpp --va 0x006DD1C0 --bin pc
// bin: pc
// va: 0x006DD1C0
// what: DirectInput input point: stores the range (minimum at +0x24, maximum at +0x28).
// unit: the 2003 engine's radcore library; same text under both PC rows
// how: written from the PC disassembly; name and declaration from the 2003 Hit & Run reference pack (hnr-src-2003), checked here by the compiler
// tool: claude-opus-5-5

// hnr-src-2003: the 2003 engine declares this function as `virtual void __thiscall radControllerInputPointDirectInput::SetRange(float, float)`.

namespace core {
class ControllerInputPointDirectInput
{
public:
    virtual void SetRange(float minimum, float maximum);
    virtual void iInitialize(unsigned int index, unsigned int type);
    float sub_006DD2D0(int a1, unsigned int a2);
    char m_pad04[0xC];
    unsigned int m_Field10; // +0x10
    float m_Field14;        // +0x14
    char m_pad18[0xC];
    float m_Field24;        // +0x24
    float m_Field28;        // +0x28
};

void ControllerInputPointDirectInput::SetRange(float minimum, float maximum)
{
    m_Field24 = minimum;
    m_Field28 = maximum;
}
}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_12 (0x006DD1E0, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Writes the input point's range (+0x24 and +0x28) to the two pointers given, each only when it is not null.
// ============================================================================
// bin: pc
// va: 0x006DD1E0
// what: Writes the input point's range (+0x24 and +0x28) to the two pointers given, each only when it is not null.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DD1E0.cpp --va 0x006DD1E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match '?GetRange@' --size 29

// origin-what: Writes the input point's range (+0x24 and +0x28) to the two pointers given, each only when it is not null.
// origin-tool: the portal's starter code, named by claude-fable-5-2

// core::ControllerInputPointDirectInput::GetRange (PC 0x006DD1E0, 29 bytes)
// The function's name is hnr-src-2003: the 2003 engine's name for the same code in the same slot of the
// twin class (declared there as `void GetRange(float*, float*)`). The argument and member types below are stand-ins read from
// this function's own instructions, not that declaration's.

namespace core {

class ControllerInputPointDirectInput {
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
    virtual int GetRange(int a1, int a2);
};

struct Unk_006DD1E0 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
    int unk28;         /* off 0x28 */
};

struct Unk_006DD1E0_2 {
    int unk00; /* off 0x0 */
};

int ControllerInputPointDirectInput::GetRange(int a1, int a2) {
    Unk_006DD1E0 *self = (Unk_006DD1E0 *)this;

    if (a1) {
        ((Unk_006DD1E0_2 *)a1)->unk00 = self->unk24;
    }
    if (a2) {
        ((Unk_006DD1E0_2 *)a2)->unk00 = self->unk28;
    }
    return a2;
}

} // namespace core

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_06 (0x006DD200, 64 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: DirectInput input point: stores the tolerance at +0x20, clamped to 0..1.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006DD200.cpp --va 0x006DD200 --bin pc
// bin: pc
// va: 0x006DD200
// what: DirectInput input point: stores the tolerance at +0x20, clamped to 0..1.
// unit: the 2003 engine's radcore library; same text under both PC rows
// how: written from the PC disassembly; name and declaration from the 2003 Hit & Run reference pack (hnr-src-2003), checked here by the compiler
// tool: claude-opus-5-5

// hnr-src-2003: the 2003 engine declares this function as `virtual void __thiscall radControllerInputPointDirectInput::SetTolerance(float)`.

namespace core {
class ControllerInputPointDirectInput
{
public:
    virtual void SetTolerance(float tolerance);
    char m_pad04[0x1C];
    float m_Field20; // +0x20
};

void ControllerInputPointDirectInput::SetTolerance(float tolerance)
{
    if (tolerance < 0.0f)
    {
        m_Field20 = 0.0f;
    }
    else if (tolerance > 1.0f)
    {
        m_Field20 = 1.0f;
    }
    else
    {
        m_Field20 = tolerance;
    }
}
}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_15 (0x006DD240, 140 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DD240
// what: Takes one raw reading for this input point (when the reading is for it): works out the new value,
// what: and if it changed (or the point is a button, kind 1) stores it with the time and tells the
// what: listener the value scaled into the point's range. True when the reading was this point's.
// tool: Claude Fable 5.2

// core::ControllerInputPointDirectInput::ApplyInput (PC 0x006DD240, 140 bytes)
namespace core {

class Class_006DD240
{
public:
    virtual void vfunc_00(int a1, float value);
};

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    bool ApplyInput(int id, int raw, int time);
    float CalculateNewValue(float old, int raw);
    char m_pad04[0xC];
    int m_Id;          // +0x10
    float m_Value;     // +0x14
    int m_Field18;     // +0x18
    int m_Time;        // +0x1C
    int m_Field20;     // +0x20
    float m_Low;       // +0x24
    float m_High;      // +0x28
    char m_pad2C[0x18];
    unsigned char m_Kind;   // +0x44
    char m_pad45[0x127];
    Class_006DD240* m_Listener;   // +0x16C
    int m_Field170;    // +0x170
};

bool ControllerInputPointDirectInput::ApplyInput(int id, int raw, int time)
{
    if (id == m_Id) {
        float value = CalculateNewValue(m_Value, raw);
        if (m_Kind == 1 || value != m_Value) {
            m_Value = value;
            m_Field18 = 0;
            m_Time = time;
            if (m_Listener) {
                vfunc_00();
                m_Listener->vfunc_00(m_Field170, (m_High - m_Low) * m_Value + m_Low);
                vfunc_01();
            }
        }
        return true;
    }
    return false;
}

}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_16 (0x006DD390, 73 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Updates the object's time delta from the new value, resetting the accumulated state when the mode requires it.
// ============================================================================
// bin: pc
// va: 0x006DD390
// what: Updates the object's time delta from the new value, resetting the accumulated state when the mode requires it.
// how: read
// tool: gemini-4 (high effort)
extern "C" float DAT_0072F994;

class Class_006DD390
{
public:
    void sub_006DD390(int a1);
    char m_pad00[0x14];
    float m_Field14; // +0x14
    int m_Field18;   // +0x18
    int m_Field1C;   // +0x1C
    char m_pad20[0x24];
    unsigned char m_Field44; // +0x44
};

void Class_006DD390::sub_006DD390(int a1)
{
    if (m_Field44 == 1)
    {
        if (m_Field1C != a1)
        {
            if (m_Field14 == DAT_0072F994)
            {
                m_Field18 = a1 - m_Field1C;
            }
            else
            {
                m_Field14 = 0.0f;
                m_Field18 = 0;
                m_Field1C = a1;
            }
        }
    }
    else
    {
        m_Field18 = a1 - m_Field1C;
    }
}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_17 (0x006DD3E0, 17 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerInputPointXBox::vfunc_14 (Proto 0x002053C0), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerInputPointDirectInput::vfunc_17 (Proto 0x006DD3E0, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class ControllerInputPointDirectInput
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
    virtual int vfunc_17(int a1);
    char m_pad04[0x14];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

int ControllerInputPointDirectInput::vfunc_17(int a1)
{
    m_Field18 = 0;
    m_Field1C = a1;
    return a1;
}

}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_08 (0x006DD400, 32 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Records a value and its id only when no entry is currently set.
// ============================================================================
// bin: pc
// va: 0x006DD400
// what: Records a value and its id only when no entry is currently set.
// tool: claude-haiku
class Class_006DD400
{
public:
    void sub_006DD400(int a1, int a2);
    char m_pad00[0x16C];
    int m_Field16C;
    int m_Field170;
};

void Class_006DD400::sub_006DD400(int a1, int a2)
{
    if (m_Field16C == 0)
    {
        m_Field170 = a2;
        m_Field16C = a1;
    }
}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_09 (0x006DD420, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clears the stored entry if its id matches the given value.
// ============================================================================
// bin: pc
// va: 0x006DD420
// what: Clears the stored entry if its id matches the given value.
// tool: claude-haiku
class Class_006DD420
{
public:
    void sub_006DD420(int a1);
    char m_pad00[0x16c];
    int m_16c;
    int m_170;
};

void Class_006DD420::sub_006DD420(int a1)
{
    if (m_16c == a1) {
        m_16c = 0;
        m_170 = 0;
    }
}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_10 (0x006DD440, 28 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Writes the stored value at +0x18 out when asked, and returns the blend of +0x24 towards +0x28 by the factor at +0x14.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006DD440.cpp --va 0x006DD440 --bin pc --match 'vfunc_10@ControllerInputPointDirectInput'
// bin: pc
// va: 0x006DD440
// what: Writes the stored value at +0x18 out when asked, and returns the blend of +0x24 towards +0x28 by the factor at +0x14.
// unit: same class as its Xbox twin xb 0x00248190; the same text under both PC rows
// how: the verified source of its Xbox twin with the addresses renamed to the PC ones and the member offsets / virtual slots moved to the PC layout
// tool: claude-opus-5-5

// Same machine code as core::ControllerInputPointDirectInput::vfunc_10 (Proto 0x00205540), which was matched first;
// its addresses and names were swapped for this function's.

// core::ControllerInputPointDirectInput::vfunc_10 (Proto 0x00248190, 28 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace core {

class ControllerInputPointDirectInput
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
    virtual float vfunc_10(int a1);
    char m_pad04[0x10];
    float m_Field14; // +0x14
    int m_Field18; // +0x18
    char m_pad1C[0x8];
    float m_Field24; // +0x24
    float m_Field28; // +0x28
};

float ControllerInputPointDirectInput::vfunc_10(int a1)
{
    if (a1) {
        *(int*)a1 = m_Field18;
    }
    return ((m_Field28 - m_Field24) * m_Field14) + m_Field24;
}

}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_05 (0x006DD470, 366 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DD470
// what: The name of this input point's type, from which DirectInput object it reads: an axis by its
// what: letter (with another name when the axis is relative, kind 1), a slider, a button or key, a hat.
// tool: Claude Fable 5.2

// core::ControllerInputPointDirectInput::GetType (PC 0x006DD470, 366 bytes)
#include <string.h>

// DirectInput's object GUIDs ({A36D02E0..F2-C9F3-11CF-BFC7-444553540000} and the ones beside them).
struct Guid
{
    unsigned char m_Bytes[16];
};

extern "C" Guid DAT_0077475C;   // X axis
extern "C" Guid DAT_0077474C;   // Y axis
extern "C" Guid DAT_0077473C;   // Z axis
extern "C" Guid DAT_0077472C;   // X rotation
extern "C" Guid DAT_0077471C;   // Y rotation
extern "C" Guid DAT_0077470C;   // Z rotation
extern "C" Guid DAT_007746FC;   // slider
extern "C" Guid DAT_007746EC;   // button
extern "C" Guid DAT_007746DC;   // key
extern "C" Guid DAT_007746CC;   // hat

namespace core {

class ControllerInputPointDirectInput
{
public:
    const char* GetType();
    char m_pad00[0x30];
    Guid m_Guid;            // +0x30: which DirectInput object this point reads
    char m_pad40[0x4];
    unsigned char m_Kind;   // +0x44
};

const char* ControllerInputPointDirectInput::GetType()
{
    bool relative = m_Kind == 1;
    if (memcmp(&m_Guid, &DAT_0077475C, sizeof(Guid)) == 0) {
        return relative ? "RelXAxis" : "XAxis";
    }
    if (memcmp(&m_Guid, &DAT_0077474C, sizeof(Guid)) == 0) {
        return relative ? "RelYAxis" : "YAxis";
    }
    if (memcmp(&m_Guid, &DAT_0077473C, sizeof(Guid)) == 0) {
        return relative ? "RelZAxis" : "ZAxis";
    }
    if (memcmp(&m_Guid, &DAT_0077472C, sizeof(Guid)) == 0) {
        return relative ? "RelRxAxis" : "RxAxis";
    }
    if (memcmp(&m_Guid, &DAT_0077471C, sizeof(Guid)) == 0) {
        return relative ? "RelRyAxis" : "RyAxis";
    }
    if (memcmp(&m_Guid, &DAT_0077470C, sizeof(Guid)) == 0) {
        return relative ? "RelRzAxis" : "RzAxis";
    }
    if (memcmp(&m_Guid, &DAT_007746FC, sizeof(Guid)) == 0) {
        return relative ? "RelSlider" : "Slider";
    }
    if (memcmp(&m_Guid, &DAT_007746EC, sizeof(Guid)) == 0 || memcmp(&m_Guid, &DAT_007746DC, sizeof(Guid)) == 0) {
        return "Button";
    }
    if (memcmp(&m_Guid, &DAT_007746CC, sizeof(Guid)) == 0) {
        return "POV";
    }
    return "Unknown";
}

}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_14 (0x006DD5E0, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: DirectInput input point set-up: keeps the first value at +0x10 and stores what helper 0x006DD2D0 returns for (0, second value) at +0x14.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006DD5E0.cpp --va 0x006DD5E0 --bin pc
// bin: pc
// va: 0x006DD5E0
// what: DirectInput input point set-up: keeps the first value at +0x10 and stores what helper 0x006DD2D0 returns for (0, second value) at +0x14.
// unit: the 2003 engine's radcore library
// how: written from the PC disassembly; name and declaration from the 2003 Hit & Run reference pack (hnr-src-2003), checked here by the compiler
// tool: claude-opus-5-5

// hnr-src-2003: the 2003 engine declares this function as `virtual void __thiscall radControllerInputPointDirectInput::iInitialize(unsigned int, unsigned int)`.

namespace core {
class ControllerInputPointDirectInput
{
public:
    virtual void SetRange(float minimum, float maximum);
    virtual void iInitialize(unsigned int index, unsigned int type);
    float sub_006DD2D0(int a1, unsigned int a2);
    char m_pad04[0xC];
    unsigned int m_Field10; // +0x10
    float m_Field14;        // +0x14
    char m_pad18[0xC];
    float m_Field24;        // +0x24
    float m_Field28;        // +0x28
};

void ControllerInputPointDirectInput::iInitialize(unsigned int index, unsigned int type)
{
    m_Field10 = index;
    m_Field14 = sub_006DD2D0(0, type);
}
}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_00 (0x006DD600, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerInputPointDirectInput::vfunc_00 (0x006DD600, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006DD610. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006DD610(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006DD610(); };

class ControllerInputPointDirectInput : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    ControllerInputPointDirectInput();
    virtual void sub_006DD610();          // the real function; the thunk jumps here
};

ControllerInputPointDirectInput::ControllerInputPointDirectInput() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_03 (0x006DD610, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerInputPointDirectInput::vfunc_03 (0x006DD610, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006DD640(void);

namespace core {

class ControllerInputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ControllerInputPointDirectInput* vfunc_03(int a1);
};

ControllerInputPointDirectInput* ControllerInputPointDirectInput::vfunc_03(int a1)
{
    sub_006DD640();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

// ============================================================================
// [VERIFIED] core::ControllerInputPointDirectInput::vfunc_01 (0x006DDC60, 23 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DDC60
// what: Lets go of one reference to a DirectInput input point, through its reference-counted base at +4:
// what: when the count reaches zero the object is deleted (the count is set to 1500 first, so a
// what: reference taken and dropped during the destructor does not delete it twice).
// tool: Claude Fable 5.2

// The reference-counted base.
class Class_006DDC60_Counted
{
public:
    virtual ~Class_006DDC60_Counted();
    void Release()
    {
        if (--m_Count == 0) {
            m_Count = 1500;
            delete this;
        }
    }
    int m_Field04;
    int m_Count;        // +0x08
};

class Class_006DDC60_First
{
public:
    virtual void vfunc_00() = 0;
    virtual void vfunc_01() = 0;
};

namespace core {

class ControllerInputPointDirectInput : public Class_006DDC60_First, public Class_006DDC60_Counted
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void ControllerInputPointDirectInput::vfunc_01()
{
    Release();
}

}

