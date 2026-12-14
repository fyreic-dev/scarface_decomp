// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/VehicleSpawnObject.cpp (9 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 9 of 10 functions matched (90.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_39 (0x00604C80, 43 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns the stored value plus a fixed bonus when it exceeds a threshold, otherwise returns a fixed default.
// ============================================================================
// bin: pc
// va: 0x00604C80
// what: Returns the stored value plus a fixed bonus when it exceeds a threshold, otherwise returns a fixed default.
// tool: claude-haiku
extern "C" float DAT_0072F994;
extern "C" float DAT_0073ECB4;
extern "C" float DAT_00746618;

struct Self {
    char pad00[0xE0];
    float volatile m0E0;
};

extern "C" float __fastcall sub_00604C80(Self* self, int unused, int a1, int a2)
{
    if (self->m0E0 > DAT_0072F994) {
        return self->m0E0 + DAT_00746618;
    }
    return DAT_0073ECB4;
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_53 (0x00604CB0, 24 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00604CB0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00604CB0.cpp --va 0x00604CB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_53@VehicleSpawnObject@@|vfunc_53@VehicleSpawnObject@' --size 24

// unit: same source as xb 0x001EA920 (VehicleSpawnObject::vfunc_53): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// VehicleSpawnObject::vfunc_53 (0x001EA920, 23 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082C038;

class VehicleSpawnObject {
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
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual int vfunc_53(int a1, int a2);
};

int VehicleSpawnObject::vfunc_53(int arg0, int arg1) {
    if (arg1 >= 1 && arg1 <= 4) {
        DAT_0082C038 -= 1;
    }
    return arg1;
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_13 (0x00604D00, 93 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00604D00
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00604D00.cpp --va 0x00604D00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@VehicleSpawnObject@@|vfunc_13@VehicleSpawnObject@' --size 93

// unit: same source as xb 0x001EA970 (VehicleSpawnObject::vfunc_13): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// VehicleSpawnObject::vfunc_13 (0x001EA970, 91 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007BF710[];
extern "C" int __cdecl sub_004447B0(int);
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class VehicleSpawnObject {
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
    char m_pad04[0x1F4];
    int m_Field1F8; // +0x1F8
    int m_Field1FC; // +0x1FC
};

void VehicleSpawnObject::vfunc_13() {
    int count = (m_Field1FC - m_Field1F8) >> 2;
    int i;

    for (i = 0; i < count; i++) {
        int *ptr = (int *)m_Field1F8 + i;
        if (*ptr) {
            *ptr = sub_007027CC(sub_004447B0(*ptr), 0, (int)DAT_007B8C70, (int)DAT_007BF710, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_52 (0x00604FF0, 103 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Accepts a positive counter or disabled distance limit, otherwise checks that the object lies strictly within range of a global point.
// ============================================================================
// bin: pc
// va: 0x00604FF0
// what: Accepts a positive counter or disabled distance limit, otherwise checks that the object lies strictly within range of a global point.
// tool: gpt-6.1-sol
// how: read

extern "C" float DAT_0072F994;
extern "C" int DAT_00825A78;

struct Unk_00604FF0 {
    char pad_00[0x64]; /* off 0x0 */
    float unk64;       /* off 0x64 */
    float unk68;       /* off 0x68 */
    float unk6C;       /* off 0x6C */
};

class Class_00604FF0 {
  public:
    int sub_00604FF0();
    char m_pad00[0x64]; /* off 0x0 */
    float m_Field64;    /* off 0x64 */
    float m_Field68;    /* off 0x68 */
    float m_Field6C;    /* off 0x6C */
    char m_pad70[0x6C]; /* off 0x70 */
    float m_FieldDC;    /* off 0xDC */
    char m_padE0[0x14]; /* off 0xE0 */
    int m_FieldF4;      /* off 0xF4 */
};

int Class_00604FF0::sub_00604FF0() {
    if (m_FieldF4 > 0) {
        return 1;
    }
    if (!(m_FieldDC < DAT_0072F994)) {
        Unk_00604FF0 *ptr = (Unk_00604FF0 *)DAT_00825A78;
        float dx = ptr->unk64 - m_Field64;
        float dy = ptr->unk68 - m_Field68;
        float dz = ptr->unk6C - m_Field6C;
        float dist_sq = dx * dx + dy * dy + dz * dz;
        if (!(dist_sq < m_FieldDC * m_FieldDC)) {
            return 0;
        }
    }
    return 1;
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_51 (0x00605060, 85 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the counter is below its limit, unless the current object's category bits block it.
// ============================================================================
// bin: pc
// va: 0x00605060
// what: Returns true when the counter is below its limit, unless the current object's category bits block it.
// how: read
// tool: gemini-4 (high effort)
struct Obj
{
    char m_pad00[0x1F];
    unsigned char m_Field1F;
};

extern "C" bool DAT_007DCD80;
extern "C" bool DAT_007DCD81;
extern "C" int DAT_0082C038;
extern "C" int DAT_007DCD7C;

class Class_00605060
{
public:
    bool sub_00605060();
    char m_pad00[0xAC];
    Obj** m_FieldAC; // +0xAC
};

bool Class_00605060::sub_00605060()
{
    if (!DAT_007DCD80 && *m_FieldAC && ((*m_FieldAC)->m_Field1F & 0xf0) == 0x40) {
        return false;
    }
    if (!DAT_007DCD81 && *m_FieldAC && ((*m_FieldAC)->m_Field1F & 0xf0) == 0x20) {
        return false;
    }
    return DAT_0082C038 < DAT_007DCD7C;
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_56 (0x006050C0, 42 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Bumps a global counter and computes the item count of the list, storing -1 in two fields when any items exist.
// ============================================================================
// bin: pc
// va: 0x006050C0
// what: Bumps a global counter and computes the item count of the list, storing -1 in two fields when any items exist.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006050C0.cpp --va 0x006050C0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_56@VehicleSpawnObject@@|vfunc_56@VehicleSpawnObject@' --size 42

// Same machine code as sub_001E9F80 (0x001E9F80), which was matched first;
// its addresses and names were swapped for this function's.
// sub_006050C0 (0x006050C0, 42 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0082C038;

class Class_006050C0 {
  public:
    int sub_006050C0(int a1);
    char m_pad00[0x1F8];
    int m_Field1F8; // +0x1F8
    int m_Field1FC; // +0x1FC
    char m_pad200[0x8];
    int m_Field208; // +0x208
    char m_pad20C[0x4];
    int m_Field210; // +0x210
};

int Class_006050C0::sub_006050C0(int a1) {
    int value;

    DAT_0082C038 += 1;
    value = m_Field1FC;
    value -= m_Field1F8;
    value >>= 2;
    if (value) {
        value |= -1;
        m_Field208 = value;
        m_Field210 = value;
    }
    return value;
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_00 (0x00605280, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSpawnObject::vfunc_00 (0x00605280, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082BFC8[];

class VehicleSpawnObject
{
public:
    virtual void* vfunc_00();
};

void* VehicleSpawnObject::vfunc_00()
{
    return DAT_0082BFC8;
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_43 (0x00605290, 7 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VehicleSpawnObject::vfunc_43 (0x001EAEA0), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSpawnObject::vfunc_43 (0x00605290, 7 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class VehicleSpawnObject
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
    virtual void vfunc_39();
    virtual void vfunc_40();
    virtual void vfunc_41();
    virtual void vfunc_42();
    virtual bool vfunc_43();
    char m_pad04[0x1F0];
    bool m_Field1F4; // +0x1F4
};

bool VehicleSpawnObject::vfunc_43()
{
    return m_Field1F4;
}

// ============================================================================
// [VERIFIED] VehicleSpawnObject::vfunc_01 (0x00605310, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VehicleSpawnObject::vfunc_01 (0x00605310, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_006052A0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VehicleSpawnObject
{
public:
    virtual void vfunc_00();
    virtual VehicleSpawnObject* vfunc_01(int a1);
};

VehicleSpawnObject* VehicleSpawnObject::vfunc_01(int a1)
{
    sub_006052A0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

