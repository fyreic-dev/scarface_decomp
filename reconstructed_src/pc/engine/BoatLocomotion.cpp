// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatLocomotion.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatLocomotion::vfunc_03 (0x004C7150, 65 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004C7150
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004C7150.cpp --va 0x004C7150 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@BoatLocomotion@@|vfunc_03@BoatLocomotion@' --size 65

// unit: same source as xb 0x000A1210 (BoatLocomotion::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as BoatLocomotion::vfunc_05 (Proto 0x00095560), which was matched first;
// its addresses and names were swapped for this function's.

struct Field08
{
    int sub_004C6B70();
    int sub_004C6C20();
};

struct Field0C
{
    void sub_004E0330(int, int, int);
};

extern "C" void __cdecl sub_005E1BB0(void);

class BoatLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    int m_Field04; // +0x04
    Field08* m_Field08; // +0x08
    Field0C m_Field0C; // +0x0C
};

void BoatLocomotion::vfunc_03()
{
    int value0;
    int value1;

    sub_005E1BB0();
    if (m_Field04 && m_Field08) {
        value0 = m_Field08->sub_004C6B70();
        value1 = m_Field08->sub_004C6C20();
        if (value0 && value1) {
            m_Field0C.sub_004E0330(value0, value1, m_Field04 + 0x34);
        }
    }
}

// ============================================================================
// [VERIFIED] BoatLocomotion::vfunc_05 (0x004C71A0, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004C71A0.cpp --va 0x004C71A0 --bin pc --match 'vfunc_05@BoatLocomotion@@|vfunc_05@BoatLocomotion@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x004C71A0
// unit: same source as xb 0x000A1260 (BoatLocomotion::vfunc_05): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// BoatLocomotion::vfunc_05 (0x000A1260, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class BoatLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(int a1);
    char m_pad04[0xC];
    bool m_Field10; // +0x10
};

bool BoatLocomotion::vfunc_05(int a1)
{
    m_Field10 = a1;
    return a1;
}

// ============================================================================
// [VERIFIED] BoatLocomotion::vfunc_00 (0x004C72A0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// BoatLocomotion::vfunc_00 (0x004C72A0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004C70F0(void);
extern "C" void __cdecl sub_0043CE70(int);

class BoatLocomotion
{
public:
    virtual BoatLocomotion* vfunc_00(int a1);
};

BoatLocomotion* BoatLocomotion::vfunc_00(int a1)
{
    sub_004C70F0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] BoatLocomotion::vfunc_02 (0x004C72C0, 78 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Calls a shared helper, then forwards two derived values and a flag to a sub-handler when both are present.
// ============================================================================
// bin: pc
// va: 0x004C72C0
// what: Calls a shared helper, then forwards two derived values and a flag to a sub-handler when both are present.
// how: read
// tool: x86-msvc71-q27-auto-r001 (fine-tuned local model)
struct Unk_004C72C0 {
    char pad_00[0x34];  /* off 0x00 */
    int unk34;          /* off 0x34 */
    char pad_38[0x4F5]; /* off 0x38 */
    bool unk52D;        /* off 0x52D */
};

struct Field0C {
    void sub_004E03D0(int, int, bool);
};

struct Field08 {
    int sub_004C6B70();
    int sub_004C6C20();
};

extern "C" void __stdcall sub_00438400(int);

class Class_004C72C0 {
  public:
    void sub_004C72C0(int arg0);
    char m_pad00[0x4];       /* off 0x00 */
    Unk_004C72C0 *m_Field04; /* off 0x04 */
    Field08 *m_Field08;      /* off 0x08 */
    Field0C m_Field0C;       /* off 0x0C */
};

void Class_004C72C0::sub_004C72C0(int arg0) {
    int value1;
    int value2;

    sub_00438400(arg0);
    if (m_Field04 && m_Field08) {
        value1 = m_Field08->sub_004C6B70();
        value2 = m_Field08->sub_004C6C20();
        if (value1 && value2) {
            m_Field0C.sub_004E03D0((int)&m_Field04->unk34, value2, m_Field04->unk52D);
        }
    }
}

// ============================================================================
// [VERIFIED] BoatLocomotion::vfunc_04 (0x004C7310, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004C7310
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004C7310.cpp --va 0x004C7310 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@BoatLocomotion@@|vfunc_04@BoatLocomotion@' --size 41

// Same machine code as BoatLocomotion::vfunc_04 (0x000A13A0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatLocomotion::vfunc_04 (0x004C7310, 41 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field08
{
    void sub_004C6B10();
};

struct Field0C
{
    int sub_004DD8F0(int);
};

extern "C" void __cdecl sub_005E1BB0(void);

class BoatLocomotion
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04();
    int m_Field04; // +0x04
    Field08* m_Field08; // +0x08
    Field0C m_Field0C; // +0x0C
};

int BoatLocomotion::vfunc_04()
{
    int result;

    sub_005E1BB0();
    if (m_Field08) {
        m_Field08->sub_004C6B10();
    }
    result = m_Field04;
    if (result) {
        result += 100;
        result = m_Field0C.sub_004DD8F0(result);
    }
    return result;
}

// ============================================================================
// [VERIFIED] BoatLocomotion::vfunc_01 (0x004C8DD0, 310 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Runs linked movement updates, applies conditional corrections, and completes the vehicle locomotion update.
// ============================================================================
// bin: pc
// va: 0x004C8DD0
// what: Runs linked movement updates, applies conditional corrections, and completes the vehicle locomotion update.
// tool: gpt-6.1-sol
// how: read

// sub_004C8DD0 first draft (thiscall, 1 arg, ret 4)
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Unk_004C8DD0_5 {
    void sub_006C82C0(Vec3 *);
};

struct Unk_004C8DD0_4 {
    char pad_00[0x24]; /* off 0x0 */
    int field_24;      /* off 0x24 */
};

struct Unk_004C8DD0_3 {
    void sub_004C9080(int, int, int, int, int, int);
};

struct Unk_004C8DD0_2 {
    char pad_00[0x2c];       /* off 0x0 */
    Unk_004C8DD0_3 field_2C; /* off 0x2c */
    Unk_004C8DD0_4 *sub_004C6B90();
};

struct Unk_004C8DD0 {
    char pad_00[0x28];        /* off 0x0 */
    Unk_004C8DD0_5 *field_28; /* off 0x28 */
    char pad_2C[4];           /* off 0x2c */
    char field_30;            /* off 0x30 */
    char pad_31[0x589];       /* off 0x31 */
    char field_5BA;           /* off 0x5ba */
    float *sub_004D0920();
};

extern "C" void __cdecl sub_004D7820(Unk_004C8DD0 *, int);
extern "C" float DAT_0073c4e0;

class Class_004C8DD0 {
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9(int);

    void sub_004C8DD0(int a);
    float sub_004C71B0();
    void sub_004C7940(Unk_004C8DD0_5 *, int);
    void sub_004C8640(int, Unk_004C8DD0_5 *);
    void sub_004C7AF0(Unk_004C8DD0_5 *);
    void sub_004C7340(Unk_004C8DD0_5 *, int);
    bool sub_004C73D0(int, Unk_004C8DD0_5 *);
    void sub_004C7530(Unk_004C8DD0_5 *);
    void sub_004C7E80(int, Unk_004C8DD0_5 *);
    void sub_004C8120(Unk_004C8DD0_5 *);
    void sub_004C78B0(Unk_004C8DD0_5 *, int);
    void sub_004D6A80(int);

    Unk_004C8DD0 *m_Field04;   /* off 0x4 */
    Unk_004C8DD0_2 *m_Field08; /* off 0x8 */
};

void Class_004C8DD0::sub_004C8DD0(int a) {
    if (!m_Field04 || !m_Field08)
        return;
    int original = a;
    this->vf9(original);
    Unk_004C8DD0_5 *ptr = m_Field04->field_28;
    if (ptr) {
        *(float *)&a = sub_004C71B0();
        int value = a;
        sub_004C7940(ptr, value);
        sub_004C8640(original, ptr);
        sub_004C7AF0(ptr);
        sub_004C7340(ptr, value);
        bool r = sub_004C73D0(original, ptr);
        *(bool *)&a = r;
        if (!r) {
            Unk_004C8DD0_3 *sub = &m_Field08->field_2C;
            sub->sub_004C9080(original, 0, 0, 0, 0, 0);
        }
        sub_004C7530(ptr);
        sub_004C7E80(original, ptr);
        sub_004C8120(ptr);
        if (m_Field04->field_5BA) {
            sub_004C78B0(ptr, a);
        }
        Unk_004C8DD0_4 *p = m_Field08->sub_004C6B90();
        if (p) {
            int q = p->field_24;
            if (q)
                sub_004D7820(m_Field04, q);
        }
        if (!m_Field04->field_30) {
            float g;
            if (m_Field04->sub_004D0920()) {
                g = *m_Field04->sub_004D0920();
            } else {
                g = DAT_0073c4e0;
            }
            Vec3 v;
            v.x = 0;
            v.y = g;
            v.z = 0;
            ptr->sub_006C82C0(&v);
        }
    }
    sub_004D6A80(original);
}

