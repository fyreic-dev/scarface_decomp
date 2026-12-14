// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/VisibilityHUD.cpp (10 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 10 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_00 (0x005C2270, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// VisibilityHUD::vfunc_00 (0x005C2270, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_008287C4[];

class VisibilityHUD
{
public:
    virtual void* vfunc_00();
};

void* VisibilityHUD::vfunc_00()
{
    return DAT_008287C4;
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_29 (0x005C2280, 39 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Loads two values from game data into this object.
// ============================================================================
// bin: pc
// va: 0x005C2280
// what: Loads two values from game data into this object.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00192E60 (0x00192E60), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005C2280 (0x005C2280, 39 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_00752DF0;
extern "C" char DAT_00752E08[];
extern "C" void __cdecl sub_005A3870(void);
extern "C" int __cdecl sub_00438F20(int);

class Class_005C2280
{
public:
    void sub_005C2280();
    char m_pad00[0x64];
    int m_Field64; // +0x64
    int m_Field68; // +0x68
};

void Class_005C2280::sub_005C2280()
{
    sub_005A3870();
    m_Field64 = sub_00438F20((int)DAT_00752E08);
    m_Field68 = sub_00438F20((int)&DAT_00752DF0);
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_04 (0x005C22B0, 46 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C22B0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C22B0.cpp --va 0x005C22B0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@VisibilityHUD@@|vfunc_04@VisibilityHUD@' --size 46

// Same machine code as VisibilityHUD::vfunc_04 (0x001C2450), which was matched first;
// its addresses and names were swapped for this function's.
// VisibilityHUD::vfunc_04 (0x005C22B0, 46 bytes)

struct Object {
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
    virtual void vfunc_14(int);
};

struct Unk_005C22B0_2 {
    char pad_00[0x38]; /* off 0x00 */
    Object *unk38;     /* off 0x38 */
};

struct Unk_005C22B0 {
    char pad_00[0x2C];     /* off 0x00 */
    Unk_005C22B0_2 *unk2C; /* off 0x2C */
};

extern "C" void __stdcall sub_005A38A0(int);

class VisibilityHUD {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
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
    char m_pad04[0x64];
    int m_Field68; // +0x68
    int m_Field6C; // +0x6C
};

void VisibilityHUD::vfunc_04(int arg0) {
    Unk_005C22B0 *ptr;
    Object *obj;

    sub_005A38A0(arg0);
    vfunc_29();
    ptr = (Unk_005C22B0 *)m_Field68;
    obj = ptr->unk2C->unk38;
    m_Field6C = (int)obj;
    obj->vfunc_14(0);
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_30 (0x005C22E0, 40 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies a value from a source record, fetches a counter, and runs a follow-up step.
// ============================================================================
// bin: pc
// va: 0x005C22E0
// what: Copies a value from a source record, fetches a counter, and runs a follow-up step.
// tool: claude-haiku
extern "C" int __cdecl sub_0063F7B0(void);

class Class_005C22E0
{
public:
    void sub_005C22E0(int a1);
    void sub_005A3A80(int a1);
    char m_pad00[0x70];
    int m_Field70;
    unsigned short m_Field74;
};

void Class_005C22E0::sub_005C22E0(int a1)
{
    m_Field74 = *(unsigned short*)(*(int*)(a1 + 4) + 8);
    m_Field70 = sub_0063F7B0();
    sub_005A3A80(a1);
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_31 (0x005C2310, 55 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Creates a new record, copies this object's values into it, and keeps it as its reference.
// ============================================================================
// bin: pc
// va: 0x005C2310
// what: Creates a new record, copies this object's values into it, and keeps it as its reference.
// tool: claude-haiku
extern "C" int __cdecl sub_0043CE20(int a, int b);

struct Obj_005C2310
{
    int sub_005C2200();
};

class Class_005C2310
{
public:
    void sub_005C2310();
    void sub_005A40D0();
    char m_pad00[0x4C];
    int m_Field4C;
    char m_pad50[0x20];
    int m_Field70;
    unsigned short m_Field74;
};

void Class_005C2310::sub_005C2310()
{
    int r = sub_0043CE20(16, 7);
    if (r != 0) {
        r = ((Obj_005C2310*)r)->sub_005C2200();
    } else {
        r = 0;
    }
    *(unsigned short*)(r + 8) = m_Field74;
    *(int*)(r + 12) = m_Field70;
    m_Field4C = r;
    sub_005A40D0();
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_54 (0x005C2350, 17 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VisibilityHUD::vfunc_54 (0x001C2500), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C2350
// what: 
// tool: the portal's starter code (no AI)

// VisibilityHUD::vfunc_54 (0x005C2350, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field6C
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
};

class VisibilityHUD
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
    virtual void vfunc_45();
    virtual void vfunc_46();
    virtual void vfunc_47();
    virtual void vfunc_48();
    virtual void vfunc_49();
    virtual void vfunc_50();
    virtual void vfunc_51();
    virtual void vfunc_52();
    virtual void vfunc_53();
    virtual void vfunc_54(int a1);
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0xB];
    Field6C* m_Field6C; // +0x6C
};

void VisibilityHUD::vfunc_54(int a1)
{
    if (m_Field60 & 1) {
        m_Field6C->vfunc_09();
    }
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_37 (0x005C2370, 49 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as VisibilityHUD::vfunc_37 (0x001C2540), which was matched first;
// its addresses and names were swapped for this function's.
// VisibilityHUD::vfunc_37 (0x005C2370, 49 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" bool __stdcall sub_005A4580(int, int);

class VisibilityHUD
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
    virtual bool vfunc_37(int a1, int a2);
    void sub_005A3D90(int, int);
    char m_pad04[0x60];
    int m_Field64; // +0x64
};

bool VisibilityHUD::vfunc_37(int a1, int a2)
{
    if (sub_005A4580(a1, a2)) {
        return true;
    }
    sub_005A3D90(m_Field64, a1);
    return false;
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_44 (0x005C2670, 77 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C2670
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C2670.cpp --va 0x005C2670 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_44@VisibilityHUD@@|vfunc_44@VisibilityHUD@' --size 77

// unit: same source as xb 0x001C2710 (VisibilityHUD::vfunc_44): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// VisibilityHUD::vfunc_44 (0x001C2710, 75 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field6C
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
    virtual void vfunc_10();
    virtual void vfunc_11();
    virtual void vfunc_12();
    virtual void vfunc_13();
    virtual void vfunc_14(float);
};

extern "C" float DAT_0072FA30;
extern "C" bool __stdcall sub_005A3D20(int);

class VisibilityHUD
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
    char m_pad04[0x68];
    Field6C* m_Field6C; // +0x6C
    int m_Field70; // +0x70
    short m_Field74; // +0x74
};

bool VisibilityHUD::vfunc_44(int a1)
{
    int value;

    if (sub_005A3D20(a1)) {
        return true;
    }
    value = m_Field70;
    m_Field6C->vfunc_14(((float)m_Field70) / (((float)m_Field74) * DAT_0072FA30));
    m_Field70 = value;
    return false;
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_01 (0x005C3800, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// VisibilityHUD::vfunc_01 (0x005C3800, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D60C0(void);
extern "C" void __cdecl sub_0043CE70(int);

class VisibilityHUD
{
public:
    virtual void vfunc_00();
    virtual VisibilityHUD* vfunc_01(int a1);
};

VisibilityHUD* VisibilityHUD::vfunc_01(int a1)
{
    sub_005D60C0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] VisibilityHUD::vfunc_45 (0x005C4310, 18 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as PauseMenuPageMain::vfunc_45 (0x001CC0E0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: xb
// va: 0x005C4310
// what: DeactivateElement for VisibilityHUD; calls sub_005A44F0 and returns whether its result is non-zero.
// tool: Gemini 4 Neon

class VisibilityHUD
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
    virtual unsigned char vfunc_45(int a1);
    unsigned char sub_005A44F0(int a1);
};

unsigned char VisibilityHUD::vfunc_45(int a1)
{
    return sub_005A44F0(a1) != 0;
}

