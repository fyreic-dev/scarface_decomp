// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ViceCopHUD.cpp (12 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 12 of 13 functions matched (92.31%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_45 (0x005B1240, 125 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1240
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1240.cpp --va 0x005B1240 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_45@ViceCopHUD@@|vfunc_45@ViceCopHUD@' --size 125

// Same machine code as ViceCopHUD::vfunc_45 (0x001AE7A0), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_45 (0x005B1240, 125 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    virtual void vfunc_00(int);
    void sub_005AAB50(int);
    char pad_04[0x160]; /* off 0x4 */
    bool unk164;        /* off 0x164 */
};

extern "C" char DAT_0074FF9C[];
extern "C" int DAT_00827514;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);
extern "C" bool __stdcall sub_005A44F0(int);

class ViceCopHUD {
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
    char m_pad04[0x70];
    int m_Field74; // +0x74
    int m_Field78; // +0x78
    char m_pad7C[0x4];
    int m_Field80; // +0x80
    int m_Field84; // +0x84
};

bool ViceCopHUD::vfunc_45(int a1) {
    int value, ptr;

    if (sub_005A44F0(a1)) {
        return true;
    }
    ((Object *)DAT_00827514)->sub_005AAB50(0);
    ((Object *)DAT_00827514)->unk164 = false;
    ptr = m_Field84;
    m_Field74 = 0;
    m_Field78 = 0;
    if (m_Field84) {
        ((Object *)ptr)->vfunc_00(1);
        m_Field84 = 0;
    }
    value = m_Field80;
    if (m_Field80 != 0) {
        ((Object *)value)->vfunc_00(1);
        m_Field80 = 0;
    }
    sub_004922D0((int)DAT_0074FF9C, 0, 0, 0, -1);
    return false;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_00 (0x005B1440, 28 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1440
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1440.cpp --va 0x005B1440 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_00@ViceCopHUD@@|vfunc_00@ViceCopHUD@' --size 28

// unit: same source as xb 0x001AE870 (ViceCopHUD::vfunc_00): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02(int, int);
};

extern "C" char DAT_0074FDA4[];

struct Unk_005B1460 {
    char pad_00[0x18]; /* off 0x0 */
    void *unk18;       /* off 0x18 */
};

struct Unk_005B1460_2 {
    unsigned char unk00; /* off 0x0 */
    char pad_01[7];      /* off 0x1 */
};

class ViceCopHUD {
  public:
    virtual void vfunc_00();
};

void ViceCopHUD::vfunc_00() {
    Object *obj;

    if ((((Unk_005B1460_2 *)this)[-1].unk00 & 16) || ((Unk_005B1460 *)this)->unk18) {
        obj = (Object *)((Unk_005B1460 *)this)->unk18;
        obj->vfunc_02(0, (int)DAT_0074FDA4);
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_01 (0x005B1460, 28 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005B1460
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005B1460.cpp --va 0x005B1460 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@ViceCopHUD@@|vfunc_01@ViceCopHUD@' --size 28

// unit: same source as xb 0x001AE890 (ViceCopHUD::vfunc_01): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

struct Object {
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int, int);
};

extern "C" char DAT_0074FDA4[];

struct Unk_005B1460 {
    char pad_00[0x18]; /* off 0x0 */
    void *unk18;       /* off 0x18 */
};

struct Unk_005B1460_2 {
    unsigned char unk00; /* off 0x0 */
    char pad_01[7];      /* off 0x1 */
};

class ViceCopHUD {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void ViceCopHUD::vfunc_01() {
    Object *obj;

    if ((((Unk_005B1460_2 *)this)[-1].unk00 & 16) || ((Unk_005B1460 *)this)->unk18) {
        obj = (Object *)((Unk_005B1460 *)this)->unk18;
        obj->vfunc_03(0, (int)DAT_0074FDA4);
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_02 (0x005B4E20, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as ViceCopHUD::vfunc_02 (0x001B2250), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_02 (0x005B4E20, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B3610(int);
};

class ViceCopHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

void ViceCopHUD::vfunc_02()
{
    ((Object*)(int)this + -104)->sub_005B3610(0);
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_03 (0x005B4E30, 11 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005B4E30.cpp --va 0x005B4E30 --bin pc --match 'vfunc_03@ViceCopHUD@@|vfunc_03@ViceCopHUD@'
// bin: pc
// va: 0x005B4E30
// unit: byte twin of xb 0x001B2260 (ViceCopHUD::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ViceCopHUD::vfunc_03 (0x001B2260, 11 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_005B3610(int);
};

class ViceCopHUD
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
};

void ViceCopHUD::vfunc_03()
{
    ((Object*)(int)this + -104)->sub_005B3610(1);
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_00 (0x005D5360, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_00 (0x005D5360, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829DC8[];

class ViceCopHUD
{
public:
    virtual void* vfunc_00();
};

void* ViceCopHUD::vfunc_00()
{
    return DAT_00829DC8;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_29 (0x005D5370, 29 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5370
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D5370.cpp --va 0x005D5370 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_29@ViceCopHUD@@|vfunc_29@ViceCopHUD@' --size 29

// Same machine code as ViceCopHUD::vfunc_29 (0x001C21F0), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_29 (0x005D5370, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00438F20(int);
extern "C" void __cdecl sub_005A3870(void);

class ViceCopHUD {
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
    virtual int vfunc_29();
    char m_pad04[0x68];
    int m_Field6C; // +0x6C
    int m_Field70; // +0x70
};

int ViceCopHUD::vfunc_29() {
    int result;

    sub_005A3870();
    result = m_Field70;
    if (result) {
        result = sub_00438F20(result);
        m_Field6C = result;
    }
    return result;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_54 (0x005D5390, 69 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5390
// what: 
// tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// ViceCopHUD::vfunc_54 (PC 0x005D5390, 69 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field80
{
    virtual void vfunc_00();
    virtual void vfunc_01(int);
};

struct Field84
{
    virtual void vfunc_00();
    virtual void vfunc_01(int, int);
};

extern "C" void __stdcall sub_005A3990(int);

class ViceCopHUD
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
    char m_pad61[0x1F];
    Field80* m_Field80; // +0x80
    Field84* m_Field84; // +0x84
};

void ViceCopHUD::vfunc_54(int a1)
{
    int r_edi;

    if (m_Field60 & 1) {
        r_edi = a1;
        sub_005A3990(a1);
        if (m_Field80) {
            m_Field80->vfunc_01(a1);
        }
        if (m_Field84) {
            m_Field84->vfunc_01(r_edi, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_35 (0x005D53E0, 107 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Starts or stops a resource helper on this entity depending on the flag, unless the base check already passes.
// ============================================================================
// bin: pc
// va: 0x005D53E0
// what: Starts or stops a resource helper on this entity depending on the flag, unless the base check already passes.
// tool: claude-haiku
extern "C" void* __stdcall sub_00430570(int a, void* b, int c);

struct Res_005D53E0 {
  void sub_00430920();
  void sub_004309D0();
};

struct Obj_005D53E0 {
  char m_pad00[0x64];
  bool sub_005A3AF0(int a, int b, int c);
  bool sub_005D53E0(int a1, int a2, int a3);
};

bool Obj_005D53E0::sub_005D53E0(int a1, int a2, int a3) {
  if (sub_005A3AF0(a1, 0, 0)) {
    return true;
  }
  if ((unsigned char)a1 != 0) {
    void* p = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
    Res_005D53E0* r = (Res_005D53E0*)((void*(__stdcall*)(int, void*, int))sub_00430570)(0xc5, p, 0);
    r->sub_00430920();
    return false;
  }
  void* p2 = this != 0 ? (void*)((char*)this + 0x64) : (void*)0;
  Res_005D53E0* r2 = (Res_005D53E0*)((void*(__stdcall*)(int, void*))sub_00430570)(0xc5, p2);
  r2->sub_004309D0();
  return false;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_36 (0x005D5450, 71 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005D5450
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D5450.cpp --va 0x005D5450 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_36@ViceCopHUD@@|vfunc_36@ViceCopHUD@' --size 71

// unit: same source as xb 0x001C22C0 (ViceCopHUD::vfunc_36): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ViceCopHUD::vfunc_36 (0x001C22C0, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_005A69F0(int);
};

extern "C" int DAT_00827508;
extern "C" bool __stdcall sub_005A42F0(int, int);

class ViceCopHUD {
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
    virtual bool vfunc_36(int a1, int a2);
    char m_pad04[0x78];
    bool m_Field7C; // +0x7C
};

bool ViceCopHUD::vfunc_36(int arg0, int arg1) {
    if (sub_005A42F0(arg0, arg1)) {
        return true;
    }
    if ((unsigned char)arg0) {
        if (!m_Field7C) {
            ((Object *)DAT_00827508)->sub_005A69F0(34);
        }
        return false;
    }
    m_Field7C = false;
    return false;
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_00 (0x005D54A0, 59 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably, on message 197, sets a flag from the argument and notifies a related object.
// ============================================================================
// bin: pc
// va: 0x005D54A0
// what: Probably, on message 197, sets a flag from the argument and notifies a related object.
// tool: claude-haiku
class Vt {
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
};

class Class_005D54A0 {
public:
    char m_pad00[0x18];
    bool m_Field18;

    void sub_005D54A0(int a1, int a2);
};

void Class_005D54A0::sub_005D54A0(int a1, int a2) {
    if (a1 == 0xC5) {
        if (a2) {
            m_Field18 = *(int*)(a2 + 8) > 0;
        }
        ((Vt*)((char*)this - 0x64))->vfunc_36(1, 1);
    }
}

// ============================================================================
// [VERIFIED] ViceCopHUD::vfunc_01 (0x005D5540, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// ViceCopHUD::vfunc_01 (0x005D5540, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005D52D0(void);
extern "C" void __cdecl sub_0043CE70(int);

class ViceCopHUD
{
public:
    virtual void vfunc_00();
    virtual ViceCopHUD* vfunc_01(int a1);
};

ViceCopHUD* ViceCopHUD::vfunc_01(int a1)
{
    sub_005D52D0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

