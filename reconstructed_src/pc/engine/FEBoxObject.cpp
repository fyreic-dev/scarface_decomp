// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/FEBoxObject.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] FEBoxObject::vfunc_00 (0x00437CE0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// FEBoxObject::vfunc_00 (0x00437CE0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080C408[];

class FEBoxObject
{
public:
    virtual void* vfunc_00();
};

void* FEBoxObject::vfunc_00()
{
    return DAT_0080C408;
}

// ============================================================================
// [VERIFIED] FEBoxObject::vfunc_34 (0x00437DF0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00437DF0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00437DF0.cpp --va 0x00437DF0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_34@FEBoxObject@@|vfunc_34@FEBoxObject@' --size 25

// unit: same source as xb 0x00022F40 (FEBoxObject::vfunc_34): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEBoxObject::vfunc_34 (0x00022F40, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FEBoxObject {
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
    char m_pad04[0x2C];
    unsigned short m_Field30; // +0x30
    unsigned short m_Field32; // +0x32
};

void FEBoxObject::vfunc_34(int a1, int a2) {
    *(unsigned short *)a1 = m_Field30;
    *(unsigned short *)a2 = m_Field32;
}

// ============================================================================
// [VERIFIED] FEBoxObject::vfunc_36 (0x00437E10, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00437E10
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00437E10.cpp --va 0x00437E10 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_36@FEBoxObject@@|vfunc_36@FEBoxObject@' --size 25

// unit: same source as xb 0x00022F60 (FEBoxObject::vfunc_36): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// FEBoxObject::vfunc_36 (0x00022F60, 25 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class FEBoxObject {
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
    char m_pad04[0x28];
    unsigned short m_Field2C; // +0x2C
    unsigned short m_Field2E; // +0x2E
};

struct Unk_00437E10 {
    unsigned short unk00; /* off 0x0 */
};

struct Unk_00437E10_2 {
    unsigned short unk00; /* off 0x0 */
};

void FEBoxObject::vfunc_36(int arg0, int arg1) {
    ((Unk_00437E10 *)arg0)->unk00 = m_Field2C;
    ((Unk_00437E10_2 *)arg1)->unk00 = m_Field2E;
}

// ============================================================================
// [VERIFIED] FEBoxObject::vfunc_33 (0x004385D0, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: FEBoxObject: when either 16-bit argument differs from x / y, stores both and calls 0x22F80.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004385D0.cpp --va 0x004385D0 --bin pc --match 'vfunc_33@FEBoxObject@'
// bin: pc
// va: 0x004385D0
// what: FEBoxObject: when either 16-bit argument differs from x / y, stores both and calls 0x22F80.
// how: twin
// unit: byte twin of xb 0x00023620 (xb_00023620): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class FEBoxObject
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
    virtual void vfunc_33(short a1, short a2);
    virtual void vfunc_34();
    virtual void vfunc_35(short a1, short a2);
    void sub_00437E30();
    char m_pad04[0x28];
    short m_width;    // +0x2C
    short m_height;   // +0x2E
    short m_x;        // +0x30
    short m_y;        // +0x32
};

void FEBoxObject::vfunc_33(short a1, short a2)
{
    if (m_x != a1 || m_y != a2) {
        m_x = a1;
        m_y = a2;
        sub_00437E30();
    }
}

// ============================================================================
// [VERIFIED] FEBoxObject::vfunc_35 (0x00438650, 38 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: FEBoxObject: when either 16-bit argument differs from width / height, stores both and calls 0x22F80.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00438650.cpp --va 0x00438650 --bin pc --match 'vfunc_35@FEBoxObject@'
// bin: pc
// va: 0x00438650
// what: FEBoxObject: when either 16-bit argument differs from width / height, stores both and calls 0x22F80.
// how: twin
// unit: byte twin of xb 0x000236A0 (xb_000236A0): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes) (the xb match), carried over by port_twins.py

class FEBoxObject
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
    virtual void vfunc_33(short a1, short a2);
    virtual void vfunc_34();
    virtual void vfunc_35(short a1, short a2);
    void sub_00437E30();
    char m_pad04[0x28];
    short m_width;    // +0x2C
    short m_height;   // +0x2E
    short m_x;        // +0x30
    short m_y;        // +0x32
};

void FEBoxObject::vfunc_35(short a1, short a2)
{
    if (m_width != a1 || m_height != a2) {
        m_width = a1;
        m_height = a2;
        sub_00437E30();
    }
}

// ============================================================================
// [VERIFIED] FEBoxObject::vfunc_04 (0x00438680, 57 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Resets the current value and conditionally refreshes the menu shape and invokes the linked object's callback.
// ============================================================================
// bin: pc
// va: 0x00438680
// what: Resets the current value and conditionally refreshes the menu shape and invokes the linked object's callback.
// tool: gpt-6.1-sol
// how: read

struct Iface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8() throw(...);
};

struct Host {
    void sub_004444D0(int);
    char p0[0x20];
    Iface* f20;
    unsigned char f24;
    char p1[3];
    int f28;
    void sub_00437E30() throw(...);
    void sub_00438680(unsigned char flag) throw(...);
};

void Host::sub_00438680(unsigned char flag) throw(...)
{
    if (f28 != 0) {
        sub_004444D0(0);
        if (flag != 1) {
            sub_00437E30();
            if (f24 != 0) {
                f20->v8();
            }
        }
        return;
    }
    sub_004444D0(0);
}

