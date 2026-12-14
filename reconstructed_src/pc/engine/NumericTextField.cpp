// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/NumericTextField.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] NumericTextField::vfunc_07 (0x005A6BC0, 48 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005A6BC0.cpp --va 0x005A6BC0 --bin pc --match 'vfunc_07@NumericTextField@@|vfunc_07@NumericTextField@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005A6BC0
// unit: same source as xb 0x0019D3E0 (NumericTextField::vfunc_07): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as NumericTextField::vfunc_06 (Proto 0x00173380), which was matched first;
// its addresses and names were swapped for this function's.
// NumericTextField::vfunc_07 (Proto 0x0019D3E0, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00438F20(int);

class NumericTextField
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual bool vfunc_07(int a1, int a2, int a3);
    int m_Field04; // +0x04
    char m_pad08[0x10];
    int m_Field18; // +0x18
    int m_Field1C; // +0x1C
};

bool NumericTextField::vfunc_07(int a1, int a2, int a3)
{
    if (a1) {
        m_Field04 = sub_00438F20(a1);
    }
    m_Field18 = a2;
    m_Field1C = a3;
    return m_Field04;
}

// ============================================================================
// [VERIFIED] NumericTextField::vfunc_00 (0x005A6D40, 31 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundSequenceLoader::vfunc_03 (0x00065190), which was matched first;
// its addresses and names were swapped for this function's.
// NumericTextField::vfunc_00 (0x005A6D40, 31 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0074E7EC[];
extern "C" void __cdecl sub_0043CE70(int);

class NumericTextField
{
public:
    virtual NumericTextField* vfunc_00(int a1);
};

NumericTextField* NumericTextField::vfunc_00(int a1)
{
    *(int*)this = (int)DAT_0074E7EC;
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] NumericTextField::vfunc_04 (0x005A6D60, 63 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A6D60
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A6D60.cpp --va 0x005A6D60 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@NumericTextField@@|vfunc_04@NumericTextField@' --size 63

// Same machine code as NumericTextField::vfunc_04 (0x0019D550), which was matched first;
// its addresses and names were swapped for this function's.
// origin-what: Sets the numeric text field's value, clears its flag and passes the converted value to its display object when it has one.
// origin-how: lifted from the Xbox machine code by c2scope's il2c_lift (cl 13.10.3052); calls and globals renamed to sub_/DAT_; checked by the compiler
// origin-tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct il2c_gm0 {
    int m(unsigned int, unsigned int, unsigned int);
};
typedef int (il2c_gm0::*il2c_gp0)(unsigned int, unsigned int, unsigned int);

extern "C" int __cdecl sub_00437A40(...);

struct Unk_005A6D60_Disp {
    void **vtable; /* off 0x0 */
};

struct Unk_005A6D60 {
    char pad_00[0x4];    /* off 0x0 */
    void *unk04;         /* off 0x4 */
    int unk08;           /* off 0x8 */
    char pad_0C[0x4];    /* off 0xC */
    int unk10;           /* off 0x10 */
    unsigned char unk14; /* off 0x14 */
    char pad_15[0x3];    /* off 0x15 */
    int unk18;           /* off 0x18 */
    int unk1C;           /* off 0x1C */
};

extern "C" int __fastcall sub_005A6D60(Unk_005A6D60 *self, int edx_unused, int value) {
    int result;
    void *display;
    int field18;
    void **vtable;

    display = self->unk04;
    result = value;
    self->unk10 = result;
    self->unk08 = result;
    self->unk14 = 0;
    if (display != 0) {
        field18 = self->unk18;
        vtable = ((Unk_005A6D60_Disp *)display)->vtable;
        result =
            (((il2c_gm0 *)self->unk04)->*(*(il2c_gp0 *)&vtable[39]))(sub_00437A40(result, field18, self->unk1C), 0, 1);
    }
    return result;
}

// ============================================================================
// [VERIFIED] NumericTextField::vfunc_03 (0x005A7240, 142 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005A7240
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005A7240.cpp --va 0x005A7240 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@NumericTextField@@|vfunc_03@NumericTextField@' --size 142

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005A7240 (PC 0x005A7240, 142 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005A7240 {
    bool unk00; /* off 0x0 */
};

extern "C" int __cdecl sub_004C0CE0(int);

class Class_005A7240 {
  public:
    int sub_005A7240(int arg0);
    int sub_005A6DA0();
    int sub_005A6E10();
    char m_pad00[0x8];       /* off 0x00 */
    int m_Field08;           // +0x08
    int m_Field0C;           // +0x0C
    int m_Field10;           // +0x10
    unsigned char m_Field14; // +0x14
    char m_pad15[0x47];      /* off 0x15 */
    int m_Field5C;           // +0x5C
};

int Class_005A7240::sub_005A7240(int arg0) {
    int result, value_1, value, value_3;
    Unk_005A7240 *ptr;
    Unk_005A7240 *ptr_2;
    bool value_4, value_5;

    result = arg0;
    if (m_Field14) {
        value_3 = arg0 - m_Field10;
        m_Field10 = arg0;
        m_Field0C += value_3;
    } else {
        m_Field10 = result;
        result -= m_Field08;
        m_Field0C = result;
    }
    if (m_Field0C) {
        result = sub_005A6DA0();
        value = result;
        ptr = (Unk_005A7240 *)sub_004C0CE0(value);
        ptr_2 = ptr;
        ++ptr_2;
        do {
            value_4 = ptr->unk00;
            ++ptr;
        } while (value_4);
        result = ptr - ptr_2;
        value_1 = result;
        if (value < 0) {
            value_1 -= 1;
        }
        value = m_Field10;
        ptr = (Unk_005A7240 *)sub_004C0CE0(value);
        ptr_2 = ptr;
        ++ptr_2;
        do {
            value_5 = ptr->unk00;
            ++ptr;
        } while (value_5);
        result = ptr - ptr_2;
        if (value < 0) {
            result -= 1;
        }
        if (result < value_1) {
            result = value_1;
        }
        m_Field5C = result;
        result = sub_005A6E10();
        m_Field14 = (unsigned char)result;
    }
    return result;
}

