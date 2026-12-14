// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/LookTutorialHUD.cpp (7 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 7 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LookTutorialHUD::vfunc_00 (0x005B6280, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// LookTutorialHUD::vfunc_00 (0x005B6280, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082913C[];

class LookTutorialHUD
{
public:
    virtual void* vfunc_00();
};

void* LookTutorialHUD::vfunc_00()
{
    return DAT_0082913C;
}

// ============================================================================
// [VERIFIED] LookTutorialHUD::vfunc_30 (0x005B6290, 80 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B6290
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B6290.cpp --va 0x005B6290 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@LookTutorialHUD@@|vfunc_30@LookTutorialHUD@' --size 80

// unit: same source as xb 0x001B2FD0 (LookTutorialHUD::vfunc_30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// LookTutorialHUD::vfunc_30 (0x001B2FD0, 72 bytes)

struct Unk_005B6290_2 {
    char pad_00[0x8]; // +0x00
    bool field_08;    // +0x08
    bool field_09;    // +0x09
    bool field_0A;    // +0x0A
    bool field_0B;    // +0x0B
    bool field_0C;    // +0x0C
    bool field_0D;    // +0x0D
    bool field_0E;    // +0x0E
    bool field_0F;    // +0x0F
    int field_10;     // +0x10
};

struct Unk_005B6290 {
    char pad_00[0x4];         // +0x00
    Unk_005B6290_2 *field_04; // +0x04
};

extern "C" void __stdcall sub_005A3A80(int);

class LookTutorialHUD {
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
    char m_pad04[0x64];
    int m_Field68; // +0x68
    char m_pad6C[0xC];
    bool m_Field78; // +0x78
    bool m_Field79; // +0x79
    bool m_Field7A; // +0x7A
    bool m_Field7B; // +0x7B
    bool m_Field7C; // +0x7C
    bool m_Field7D; // +0x7D
    bool m_Field7E; // +0x7E
    bool m_Field7F; // +0x7F
};

void LookTutorialHUD::vfunc_30(int arg0) {
    Unk_005B6290 *ptr = (Unk_005B6290 *)arg0;
    Unk_005B6290_2 *value = ptr->field_04;

    m_Field79 = value->field_09;
    m_Field78 = value->field_08;
    m_Field7B = value->field_0B;
    m_Field7A = value->field_0A;
    m_Field7D = value->field_0D;
    m_Field7C = value->field_0C;
    m_Field7F = value->field_0F;
    m_Field7E = value->field_0E;
    m_Field68 = value->field_10;
    sub_005A3A80(arg0);
}

// ============================================================================
// [VERIFIED] LookTutorialHUD::vfunc_01 (0x005B75F0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LookTutorialHUD::vfunc_01 (0x005B75F0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005B6270(void);
extern "C" void __cdecl sub_0043CE70(int);

class LookTutorialHUD
{
public:
    virtual void vfunc_00();
    virtual LookTutorialHUD* vfunc_01(int a1);
};

LookTutorialHUD* LookTutorialHUD::vfunc_01(int a1)
{
    sub_005B6270();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] LookTutorialHUD::vfunc_31 (0x005B7610, 103 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B7610
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B7610.cpp --va 0x005B7610 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_31@LookTutorialHUD@@|vfunc_31@LookTutorialHUD@' --size 103

// unit: same source as xb 0x001B48B0 (LookTutorialHUD::vfunc_31): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Unk_005B7610 {
    char pad_00[0x8]; /* off 0x0 */
    bool unk08;       /* off 0x8 */
    bool unk09;       /* off 0x9 */
    bool unk0A;       /* off 0xA */
    bool unk0B;       /* off 0xB */
    bool unk0C;       /* off 0xC */
    bool unk0D;       /* off 0xD */
    bool unk0E;       /* off 0xE */
    bool unk0F;       /* off 0xF */
    int unk10;        /* off 0x10 */
    Unk_005B7610 *sub_005B74D0();
};

extern "C" void *__cdecl sub_0043CE20(int, int);

class LookTutorialHUD {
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
    void sub_005A40D0();
    char m_pad04[0x48];
    int m_Field4C; // +0x4C
    char m_pad50[0x18];
    int m_Field68; // +0x68
    char m_pad6C[0xC];
    bool m_Field78; // +0x78
    bool m_Field79; // +0x79
    bool m_Field7A; // +0x7A
    bool m_Field7B; // +0x7B
    bool m_Field7C; // +0x7C
    bool m_Field7D; // +0x7D
    bool m_Field7E; // +0x7E
    bool m_Field7F; // +0x7F
};

void LookTutorialHUD::vfunc_31() {
    Unk_005B7610 *ptr = (Unk_005B7610 *)sub_0043CE20(20, 7);
    if (ptr) {
        ptr = ptr->sub_005B74D0();
    } else {
        ptr = 0;
    }
    ptr->unk09 = m_Field79;
    ptr->unk08 = m_Field78;
    ptr->unk0B = m_Field7B;
    ptr->unk0A = m_Field7A;
    ptr->unk0D = m_Field7D;
    ptr->unk0C = m_Field7C;
    ptr->unk0F = m_Field7F;
    ptr->unk0E = m_Field7E;
    ptr->unk10 = m_Field68;
    m_Field4C = (int)ptr;
    sub_005A40D0();
}

// ============================================================================
// [VERIFIED] LookTutorialHUD::vfunc_45 (0x005B7680, 36 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LookTutorialHUD::vfunc_39 (Proto 0x001866B0), which was matched first;
// its addresses and names were swapped for this function's.
// LookTutorialHUD::vfunc_45 (Proto 0x005B7680, 36 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __stdcall sub_005A44F0(int);

class LookTutorialHUD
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
    virtual void vfunc_43();
    virtual void vfunc_44();
    virtual bool vfunc_45(int a1);
    void sub_005B62E0();
};

bool LookTutorialHUD::vfunc_45(int a1)
{
    if (sub_005A44F0(a1)) {
        return true;
    }
    sub_005B62E0();
    return false;
}

// ============================================================================
// [VERIFIED] LookTutorialHUD::vfunc_54 (0x005B89C0, 309 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Checks pending state before sending a packet to a shared manager or clearing the request.
// ============================================================================
// bin: pc
// va: 0x005B89C0
// what: Checks pending state before sending a packet to a shared manager or clearing the request.
// how: read
// tool: gpt-6.1-sol
extern "C" char DAT_00751650[];
struct Unk_005B89C0_vec {
    float unk00; /* off 0x0 */
    float unk04; /* off 0x4 */
    float unk08; /* off 0x8 */
};
struct Unk_005B89C0_pkt {
    float unk00;            /* off 0x0 */
    float unk04;            /* off 0x4 */
    Unk_005B89C0_vec unk08; /* off 0x8 */
    Unk_005B89C0_vec unk14; /* off 0x14 */
    int unk20;              /* off 0x20 */
    void sub_0043E920();
};
extern "C" int __cdecl sub_004F1010(void);
extern "C" int DAT_0080AC04;
extern "C" int DAT_0080ECF4;
extern "C" Unk_005B89C0_vec DAT_00831664;
extern "C" float DAT_007D48A4;

/* view of the global object at DAT_0080AC04: the two ints at 0x44 and 0x48 */
struct Unk_005B89C0_g {
    char pad_00[0x44]; /* off 0x0 */
    int unk44;         /* off 0x44 */
    int unk48;         /* off 0x48 */
};
/* view of the object pointed to by m_64: its flag byte at 0x60 */
struct Unk_005B89C0_ob {
    char pad_00[0x60];   /* off 0x0 */
    unsigned char unk60; /* off 0x60 */
};
/* view of the int argument: the float at 0x18 */
struct Unk_005B89C0_arg {
    char pad_00[0x18]; /* off 0x0 */
    float unk18;       /* off 0x18 */
};

struct Unk_004F16E0 {
    bool sub_004F16E0();
};
struct Unk_0043E950 {
    void sub_0043E950(const char *arg0, Unk_005B89C0_pkt *arg1);
};

class Class_005B89C0 {
  public:
    void sub_005B89C0(int arg0);
    void sub_005B76B0();
    bool sub_005B7890();
    char m_pad00[0x60];      /* off 0x0 */
    unsigned char m_Field60; /* off 0x60 */
    char m_pad61[3];         /* off 0x61 */
    int m_Field64;           /* off 0x64 */
    int m_Field68;           /* off 0x68 */
    char m_pad6c[8];         /* off 0x6c */
    float m_Field74;         /* off 0x74 */
    char m_pad78[0x10];      /* off 0x78 */
    unsigned char m_Field88; /* off 0x88 */
};

void Class_005B89C0::sub_005B89C0(int arg0) {
    Unk_005B89C0_pkt packet;
    float value0;
    int value;
    Unk_005B89C0_ob *ob;
    Unk_005B89C0_g *obj;

    if (m_Field88)
        return;
    obj = (Unk_005B89C0_g *)DAT_0080AC04;
    if (!(obj->unk48 == 0x40 && obj->unk44 == 0x40)) {
        if (m_Field68 != 0)
            return;
    }
    if (!(m_Field60 & 8))
        return;
    if (m_Field68 == -2) {
        sub_005B76B0();
        return;
    }
    if (m_Field68 == 0) {
        value = sub_004F1010();
        if (!((Unk_004F16E0 *)value)->sub_004F16E0())
            return;
        sub_005B76B0();
        return;
    }
    if (!sub_005B7890()) {
        ob = (Unk_005B89C0_ob *)m_Field64;
        if (!ob || !(ob->unk60 & 8)) {
            value0 = ((Unk_005B89C0_arg *)arg0)->unk18 + m_Field74;
            m_Field74 = value0;
            if (!(value0 >= DAT_007D48A4))
                return;
            m_Field74 = 0;
            m_Field88 = 1;
            packet.sub_0043E920();
            float vx = DAT_00831664.unk00, vy = DAT_00831664.unk04, vz = DAT_00831664.unk08;
            packet.unk08.unk00 = vx;
            packet.unk00 = 0;
            packet.unk04 = 0;
            packet.unk08.unk04 = vy;
            packet.unk08.unk08 = vz;
            packet.unk14.unk00 = 0;
            packet.unk14.unk04 = 0;
            packet.unk14.unk08 = 1.0f;
            packet.unk20 = 0xbb;
            ((Unk_0043E950 *)DAT_0080ECF4)->sub_0043E950(DAT_00751650, &packet);
            return;
        }
    }
    m_Field74 = 0;
    return;
}

// ============================================================================
// [VERIFIED] LookTutorialHUD::vfunc_44 (0x005B92B0, 55 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as LookTutorialHUD::vfunc_44 (0x001B6630), which was matched first;
// its addresses and names were swapped for this function's.
// LookTutorialHUD::vfunc_44 (0x005B92B0, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007517B4[];
extern "C" int __cdecl sub_00438F20(int);
extern "C" bool __stdcall sub_005A3D20(int);

class LookTutorialHUD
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
    virtual void vfunc_43();
    virtual bool vfunc_44(int a1);
    void sub_005B8B00();
    char m_pad04[0x88];
    int m_Field8C; // +0x8C
};

bool LookTutorialHUD::vfunc_44(int a1)
{
    if (sub_005A3D20(a1)) {
        return true;
    }
    m_Field8C = sub_00438F20((int)DAT_007517B4);
    sub_005B8B00();
    return false;
}

