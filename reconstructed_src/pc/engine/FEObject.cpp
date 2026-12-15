// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FEObject.cpp (13 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 13 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FEObject::vfunc_00 (0x004378B0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FEObject::vfunc_00 (0x004378B0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080C2D4[];

class FEObject
{
public:
    virtual void* vfunc_00();
};

void* FEObject::vfunc_00()
{
    return DAT_0080C2D4;
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_35 (0x004378D0, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes its two 16-bit arguments on, widened, to 0x248A70 of the object at +0x20.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004378D0.cpp --va 0x004378D0 --bin pc --match 'vfunc_35@FEObject@'
// bin: pc
// va: 0x004378D0
// what: Passes its two 16-bit arguments on, widened, to 0x248A70 of the object at +0x20.
// how: twin
// unit: byte twin of xb 0x00022A40 (xb_00022A40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_006736A0
{
public:
    void sub_006736A0(int a1, int a2);
};

class FEObject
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
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35(short a1, short a2);
    char m_pad04[0x1C];
    Class_006736A0* m_Field20;   // +0x20
};

void FEObject::vfunc_35(short a1, short a2)
{
    m_Field20->sub_006736A0(a1, a2);
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_36 (0x004378F0, 50 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004378F0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004378F0.cpp --va 0x004378F0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_36@FEObject@@|vfunc_36@FEObject@' --size 50

// Same machine code as FEObject::vfunc_36 (0x00022A60), which was matched first;
// its addresses and names were swapped for this function's.
// FEObject::vfunc_36 (0x004378F0, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
{
    void sub_006735F0(int, int);
};

class FEObject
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
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36(int a1, int a2);
    char m_pad04[0x1C];
    Field20* m_Field20; // +0x20
};

struct Unk_004378F0
{
    unsigned short unk00; /* off 0x0 */
};

struct Unk_004378F0_2
{
    unsigned short unk00; /* off 0x0 */
};

void FEObject::vfunc_36(int arg0, int arg1)
{
    int value0, value1;
    Unk_004378F0* out0 = (Unk_004378F0*)arg0;
    Unk_004378F0_2* out1 = (Unk_004378F0_2*)arg1;

    m_Field20->sub_006735F0((int)(&value0), (int)(&value1));
    out0->unk00 = (unsigned short)value0;
    out1->unk00 = (unsigned short)value1;
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_33 (0x00437930, 83 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Stores a new pair of 16-bit values when they differ from the current ones and notifies the component if flagged.
// ============================================================================
// bin: pc
// va: 0x00437930
// what: Stores a new pair of 16-bit values when they differ from the current ones and notifies the component if flagged.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00437930.cpp --va 0x00437930 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_33@FEObject@@|vfunc_33@FEObject@' --size 83

struct Field20
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
    void sub_00673720(int, int);
    void sub_00673740(int*, int*);
};

class Class_00437930
{
public:
    void sub_00437930(short arg0, short arg1);
    char m_pad00[0x20]; // +0x00
    Field20* m_Field20; // +0x20
    bool m_Field24;     // +0x24
};

void Class_00437930::sub_00437930(short arg0, short arg1)
{
    int value0, value1;

    m_Field20->sub_00673740(&value0, &value1);
    if (value0 != arg0 || value1 != arg1)
    {
        m_Field20->sub_00673720(arg0, arg1);
        if (m_Field24)
        {
            m_Field20->vfunc_08();
        }
    }
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_34 (0x00437990, 50 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00437990
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00437990.cpp --va 0x00437990 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_34@FEObject@@|vfunc_34@FEObject@' --size 50

// Same machine code as FEObject::vfunc_36 (0x00022A60), which was matched first;
// its addresses and names were swapped for this function's.
// FEObject::vfunc_34 (0x00437990, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
{
    void sub_00673740(int, int);
};

class FEObject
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
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34(int a1, int a2);
    char m_pad04[0x1C];
    Field20* m_Field20; // +0x20
};

struct Unk_00437990
{
    unsigned short unk00; /* off 0x0 */
};

struct Unk_00437990_2
{
    unsigned short unk00; /* off 0x0 */
};

void FEObject::vfunc_34(int arg0, int arg1)
{
    int value0, value1;
    Unk_00437990* out0 = (Unk_00437990*)arg0;
    Unk_00437990_2* out1 = (Unk_00437990_2*)arg1;

    m_Field20->sub_00673740((int)(&value0), (int)(&value1));
    out0->unk00 = (unsigned short)value0;
    out1->unk00 = (unsigned short)value1;
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_17 (0x004379D0, 52 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: FEObject: when the flag (bit 6 at +0x2C of the object at +0x20) differs from the argument, sets it and, if +0x24 is set, calls its slot 8.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004379D0.cpp --va 0x004379D0 --bin pc --match 'vfunc_17@FEObject@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004379D0
// what: FEObject: when the flag (bit 6 at +0x2C of the object at +0x20) differs from the argument, sets it and, if +0x24 is set, calls its slot 8.
// how: twin
// unit: same source as xb 0x00022B40 (xb_00022B40): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class Class_00248A70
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
    bool GetFlag6() { return m_Flag6; }
    void SetFlag6(bool value) { m_Flag6 = value; }
    char m_pad04[0x28];
    unsigned char m_Bits0 : 6;   // +0x2C
    bool m_Flag6 : 1;
};

class FEObject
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
    virtual void vfunc_17(bool value);
    char m_pad04[0x1C];
    Class_00248A70* m_Field20;   // +0x20
    bool m_Field24;              // +0x24
};

void FEObject::vfunc_17(bool value)
{
    if (m_Field20->GetFlag6() != value) {
        m_Field20->SetFlag6(value);
        if (m_Field24) {
            m_Field20->vfunc_08();
        }
    }
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_37 (0x00437A10, 21 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00437A10
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00437A10.cpp --va 0x00437A10 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@FEObject@@|vfunc_37@FEObject@' --size 21

// unit: byte twin of xb 0x00022B80 (FEObject::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

struct Unk_00437A10 {
    char pad_00[0x2C];   /* off 0x0 */
    unsigned char unk2C; /* off 0x2C */
};

class FEObject {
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
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual int vfunc_37(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

int FEObject::vfunc_37(int arg0) {
    Unk_00437A10 *ptr = (Unk_00437A10 *)m_Field20;
    unsigned char *out = (unsigned char *)arg0;

    *out = (ptr->unk2C >> 6) & 1;
    return (int)ptr;
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_38 (0x00437A30, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00437A30.cpp --va 0x00437A30 --bin pc --match 'vfunc_38@FEObject@@|vfunc_38@FEObject@'
// bin: pc
// va: 0x00437A30
// unit: byte twin of xb 0x00022BA0 (FEObject::vfunc_38): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEObject::vfunc_38 (0x00022BA0, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();
};

class FEObject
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
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    char m_pad04[0x1C];
    Field20* m_Field20; // +0x20
};

void FEObject::vfunc_38()
{
    m_Field20->vfunc_08();
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_30 (0x00437F30, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00437F30.cpp --va 0x00437F30 --bin pc --match 'vfunc_30@FEObject@@|vfunc_30@FEObject@'
// bin: pc
// va: 0x00437F30
// unit: byte twin of xb 0x00022A20 (FEObject::vfunc_30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEObject::vfunc_30 (0x00022A20, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field20
{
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
    virtual bool vfunc_10();
};

class FEObject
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
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30(int a1);
    char m_pad04[0x1C];
    Field20* m_Field20; // +0x20
};

void FEObject::vfunc_30(int a1)
{
    *(unsigned char*)a1 = m_Field20->vfunc_10();
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_29 (0x00438320, 63 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets the drawable's alpha byte and the top byte of its colour when the value changes, then refreshes it if the object is flagged to.
// ============================================================================
// bin: pc
// va: 0x00438320
// what: Sets the drawable's alpha byte and the top byte of its colour when the value changes, then refreshes it if the object is flagged to.
// tool: Claude Opus 5.5 (compiler study cs3, alias)
// verify: --match 'vfunc_29@FEObject@@'
// The colour is changed through a reference to the member (&f->m_Field14): cl 13.10 does not tell a pointer made from a
// member's address apart from the other members of the same object, so the alpha store at +0x10 stays above the load of +0x14.

struct Unk_00438320
{
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual void vfunc_08();                  // +0x20 refresh
    virtual void vfunc_09();
    virtual unsigned int vfunc_10();          // +0x28 the alpha
    char m_pad04[0xC];
    unsigned char m_Field10;                  // +0x10 alpha
    unsigned int m_Field14;                   // +0x14 colour, alpha in the top byte
};

inline void SetTopByte(unsigned int& colour, unsigned int value)
{
    colour = (colour & 0xFFFFFF) | (value << 24);
}

class FEObject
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
    virtual void vfunc_21();
    virtual void vfunc_22();
    virtual void vfunc_23();
    virtual void vfunc_24();
    virtual void vfunc_25();
    virtual void vfunc_26();
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29(unsigned char alpha);
    char m_pad04[0x1C];
    Unk_00438320* m_Field20;                  // +0x20
    bool m_Field24;                           // +0x24 refresh on change
};

void FEObject::vfunc_29(unsigned char alpha)
{
    unsigned int a = alpha;
    if (m_Field20->vfunc_10() != a) {
        Unk_00438320* drawable = m_Field20;
        drawable->m_Field10 = (unsigned char)a;
        SetTopByte(drawable->m_Field14, a);
        if (m_Field24)
            m_Field20->vfunc_08();
    }
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_31 (0x00438360, 65 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Packs three byte values into one signed value and updates the component when it differs, notifying if flagged.
// ============================================================================
// bin: pc
// va: 0x00438360
// what: Packs three byte values into one signed value and updates the component when it differs, notifying if flagged.
// how: read
// tool: claude-haiku
// sub_00438360 (0x00438360, 65 bytes)

class Unk_00438360 {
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
    void sub_006735E0(int arg0);
    char m_pad04[0x10]; /* off 0x04 */
    int m_Field14;      /* off 0x14 */
};

class Class_00438360 {
  public:
    void sub_00438360(unsigned char arg0, unsigned char arg1, unsigned char arg2);
    char m_pad00[0x20];      /* off 0x00 */
    Unk_00438360 *m_Field20; /* off 0x20 */
    bool m_Field24;          /* off 0x24 */
};

void Class_00438360::sub_00438360(unsigned char arg0, unsigned char arg1, unsigned char arg2) {
    int value = ((((arg0 | -256) << 8) | arg1) << 8) | arg2;
    if (m_Field20->m_Field14 != value) {
        m_Field20->sub_006735E0(value);
        if (m_Field24) {
            m_Field20->vfunc_08();
        }
    }
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_32 (0x004383B0, 37 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004383B0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004383B0.cpp --va 0x004383B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@FEObject@@|vfunc_32@FEObject@' --size 37

// unit: byte twin of xb 0x00023450 (FEObject::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

class FEObject {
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
    virtual void vfunc_27();
    virtual void vfunc_28();
    virtual void vfunc_29();
    virtual void vfunc_30();
    virtual void vfunc_31();
    virtual int vfunc_32(int a1, int a2, int a3);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
};

struct Unk_004383B0 {
    char pad_00[0x14]; /* off 0x0 */
    int unk14;         /* off 0x14 */
};

struct Unk_004383B0_2 {
    unsigned char unk00; /* off 0x0 */
};

struct Unk_004383B0_3 {
    unsigned char unk00; /* off 0x0 */
};

struct Unk_004383B0_4 {
    unsigned char unk00; /* off 0x0 */
};

int FEObject::vfunc_32(int arg0, int arg1, int arg2) {
    int result;

    result = ((Unk_004383B0 *)m_Field20)->unk14;
    ((Unk_004383B0_2 *)arg0)->unk00 = (unsigned char)(((unsigned int)((Unk_004383B0 *)m_Field20)->unk14) >> 16);
    ((Unk_004383B0_3 *)arg1)->unk00 = (unsigned char)(((unsigned int)result) >> 8);
    ((Unk_004383B0_4 *)arg2)->unk00 = (unsigned char)result;
    return result;
}

// ============================================================================
// [VERIFIED] FEObject::vfunc_01 (0x004383E0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// FEObject::vfunc_01 (0x004383E0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004378C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class FEObject
{
public:
    virtual void vfunc_00();
    virtual FEObject* vfunc_01(int a1);
};

FEObject* FEObject::vfunc_01(int a1)
{
    sub_004378C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

