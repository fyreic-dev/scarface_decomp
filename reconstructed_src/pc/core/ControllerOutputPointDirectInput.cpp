// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, core/ControllerOutputPointDirectInput.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_04 (0x0050C210, 4 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0050C210.cpp --va 0x0050C210 --bin pc --match 'sub_0050C210'
// bin: pc
// va: 0x0050C210
// unit: byte twin of xb 0x001161D0 (sub_001161D0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as sub_000D2CC0 (Proto 0x000D2CC0), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0050C210 (Proto 0x001161D0, 4 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0050C210
{
public:
    void* sub_0050C210();
    char m_pad00[0x30];
    int m_Field30; // +0x30
};

void* Class_0050C210::sub_0050C210()
{
    return &m_Field30;
}

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_05 (0x006DCF50, 20 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns one of two fixed data addresses, chosen by a state field.
// ============================================================================
// bin: pc
// va: 0x006DCF50
// what: Returns one of two fixed data addresses, chosen by a state field.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006DCF50.cpp --va 0x006DCF50 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ControllerOutputPointDirectInput@core@@|vfunc_05@ControllerOutputPointDirectInput@core@' --size 20

// Same machine code as sub_002A0510 (Proto 0x002A0510), which was matched first;
// its addresses and names were swapped for this function's.
// sub_006DCF50 (Proto 0x006DCF50, 20 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00733A28[];
extern "C" char DAT_00771770[];

class Class_006DCF50 {
  public:
    int sub_006DCF50();
    char m_pad00[0x138];
    int m_Field138; // +0x138
};

int Class_006DCF50::sub_006DCF50() {
    int result;

    result = (int)DAT_00771770;
    if (m_Field138 != 1) {
        result = (int)DAT_00733A28;
    }
    return result;
}

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_06 (0x006DCF70, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the float member at +0x194.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006DCF70.cpp --va 0x006DCF70 --bin pc --match sub_006DCF70
// bin: pc
// va: 0x006DCF70
// what: Returns the float member at +0x194.
// unit: not known; a function this small reads the same under both PC rows
// tool: claude-fable-5-2

class Class_006DCF70
{
public:
    char m_Pad00[0x194];
    float m_Field194;
    float sub_006DCF70();
};

float Class_006DCF70::sub_006DCF70()
{
    return m_Field194;
}

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_07 (0x006DCF80, 73 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Clamps the given value to the 0-to-1 range and stores it.
// ============================================================================
// bin: pc
// va: 0x006DCF80
// what: Clamps the given value to the 0-to-1 range and stores it.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_002439F0 (0x002439F0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006DCF80
// what: 
// tool: the portal's starter code (no AI)

// sub_006DCF80 (PC 0x006DCF80, 73 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" float DAT_0072F994;
extern "C" float DAT_00763FFC;

class Class_006DCF80
{
public:
    void sub_006DCF80(float a1);
    char m_pad00[0x194];
    float m_Field194; // +0x194
};

void Class_006DCF80::sub_006DCF80(float a1)
{
    if (a1 < DAT_0072F994) {
        m_Field194 = 0.0f;
        return;
    }
    if (a1 > DAT_00763FFC) {
        m_Field194 = 1.0f;
        return;
    }
    m_Field194 = a1;
}

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_00 (0x006DCFD0, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_00 (0x00248810), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerOutputPointDirectInput::vfunc_00 (0x006DCFD0, 8 bytes)
// An adjustor thunk. Nobody wrote this function: the compiler adds it for a class with two base
// classes that both declare the same virtual function. Called through the second base's table, it
// moves `this` back 4 bytes to the start of the object and jumps to the real function at
// 0x006DD0B0. So it is matched by declaring the class that way, not by writing a body.
// The two bases and their names are guesses; the first base is the part of the object in front
// of the second base (4 bytes).

namespace core {
class ControllerSystemXBox_Base0 { public: virtual void sub_006DD0B0(); };
class ControllerSystemXBox_Base1 { public: virtual void sub_006DD0B0(); };

class ControllerOutputPointDirectInput : public ControllerSystemXBox_Base0, public ControllerSystemXBox_Base1
{
public:
    ControllerOutputPointDirectInput();
    virtual void sub_006DD0B0();          // the real function; the thunk jumps here
};

ControllerOutputPointDirectInput::ControllerOutputPointDirectInput() {}                  // building one is what makes the compiler write its tables and the thunk
}

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_08 (0x006DCFE0, 36 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls a virtual method on the given object, passing a fixed id and two pointers into this object.
// ============================================================================
// bin: pc
// va: 0x006DCFE0
// what: Calls a virtual method on the given object, passing a fixed id and two pointers into this object.
// tool: claude-haiku
extern "C" char DAT_007746AC[];

typedef void (__stdcall* FN18_006DCFE0)(void*, int, int, int, int);

class Class_006DCFE0
{
public:
    void sub_006DCFE0(int a1);
    char m_pad00[0x14C];
    int m_Field14C; // +0x14C
};

void Class_006DCFE0::sub_006DCFE0(int a1)
{
    FN18_006DCFE0 f = (FN18_006DCFE0)((void**)*(void***)a1)[18];
    f((void*)a1, (int)DAT_007746AC, (int)this + 0x154, (int)(&m_Field14C), 0);
}

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_09 (0x006DD010, 158 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006DD010
// what: Sends the rumble motor's strength to the device when it has changed: nearly zero stops the
// what: DirectInput effect; anything else sets the effect's magnitude (the value times 10000) and
// what: starts it. The value sent is remembered.
// tool: Claude Fable 5.2

// core::ControllerOutputPointDirectInput::vfunc_09 (PC 0x006DD010, 158 bytes)
// The part of IDirectInputEffect this uses.
struct IDirectInputEffect
{
    virtual long __stdcall vfunc_00();
    virtual long __stdcall vfunc_01();
    virtual long __stdcall vfunc_02();
    virtual long __stdcall vfunc_03();
    virtual long __stdcall vfunc_04();
    virtual long __stdcall vfunc_05();
    virtual long __stdcall SetParameters(void* effect, unsigned int flags);   // +0x18
    virtual long __stdcall vfunc_07();
    virtual long __stdcall Stop();                                           // +0x20
};

namespace core {

class ControllerOutputPointDirectInput
{
public:
    void vfunc_09();
    char m_pad00[0x14C];
    IDirectInputEffect* m_Effect;   // +0x14C
    int m_Magnitude;                // +0x150: what the effect's parameters point at
    char m_Parameters[0x40];        // +0x154: the effect's parameters (DIEFFECT)
    float m_Value;                  // +0x194
    float m_Sent;                   // +0x198
};

void ControllerOutputPointDirectInput::vfunc_09()
{
    if (m_Value != m_Sent) {
        if (m_Value < 0.00001f) {
            m_Effect->Stop();
        } else {
            m_Magnitude = (int)(m_Value * 10000.0f);
            m_Effect->SetParameters(m_Parameters, 0x20000100);
        }
        m_Sent = m_Value;
    }
}

}

// ============================================================================
// [VERIFIED] core::ControllerOutputPointDirectInput::vfunc_03 (0x006DD0B0, 36 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as core::ControllerSystemXBox::vfunc_03 (0x00248820), which was matched first;
// its addresses and names were swapped for this function's.
// core::ControllerOutputPointDirectInput::vfunc_03 (0x006DD0B0, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_007F5A70;
extern "C" void __cdecl sub_006DC430(int, int);
extern "C" void __cdecl sub_006DD0E0(void);

namespace core {

class ControllerOutputPointDirectInput
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual ControllerOutputPointDirectInput* vfunc_03(int a1);
};

ControllerOutputPointDirectInput* ControllerOutputPointDirectInput::vfunc_03(int a1)
{
    sub_006DD0E0();
    if (a1 & 1) {
        sub_006DC430(DAT_007F5A70, (int)this);
    }
    return this;
}

}

