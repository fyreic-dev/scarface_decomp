// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/BusinessDetailHUD.cpp (8 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 8 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_45 (0x005B2340, 148 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Deactivates this HUD element after clearing related flags and running cleanup commands; returns true if already handled.
// ============================================================================
// bin: pc
// va: 0x005B2340
// what: Deactivates this HUD element after clearing related flags and running cleanup commands; returns true if already handled.
// how: read
// tool: claude-haiku
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int v);
extern "C" char DAT_00750334[];
extern "C" char DAT_0074FFC4[];
extern "C" char DAT_0075030C[];
extern "C" char DAT_00827508[];
extern "C" char DAT_00827514[];

struct Con { static int evaluate(int, int, int, int, int); };
class Mgr { public: void sub_005AAB50(int v); };

class HUDElement2 {
public:
    bool DeactivateElement(int a);
    bool sub_005B2340(int a1);
};

bool HUDElement2::sub_005B2340(int a1)
{
    bool bl = IsNonEmptyNonExcludedName(Con::evaluate((int)DAT_00750334, 0, 0, 0, -1));
    if (!bl) {
        *(unsigned char*)(*(char**)DAT_00827508 + 0x59) &= 0xdf;
    }
    if (this->DeactivateElement(a1)) {
        return true;
    }
    ((Mgr*)*(int*)DAT_00827514)->sub_005AAB50(0);
    if (!bl) {
        Con::evaluate((int)DAT_0074FFC4, 0, 0, 0, -1);
    }
    Con::evaluate((int)DAT_0075030C, 0, 0, 0, -1);
    *(unsigned char*)(*(char**)DAT_00827514 + 0x164) = 0;
    return false;
}

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_44 (0x005B4490, 111 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably returns true if a check passes; otherwise resets state, triggers a manager call, and returns false.
// ============================================================================
// bin: pc
// va: 0x005B4490
// what: Probably returns true if a check passes; otherwise resets state, triggers a manager call, and returns false.
// how: read
// tool: x86-msvc71-q27-auto-r002 (fine-tuned local model)
extern "C" char DAT_00750B78[];
extern "C" int DAT_00827508;
extern "C" int DAT_00827514;
extern "C" void __cdecl sub_004922D0(int, int, int, int, int);

struct Obj_005B4490
{
    char m_pad00[0x59];
    unsigned char m_Field59;
    char m_pad5A[0x69 - 0x5A];
    unsigned char m_Field69;
    bool sub_005A3D20(int);
    void sub_005B25F0();
    void sub_005B2560();
};

struct Mgr_005B4490
{
    char m_pad00[0x164];
    unsigned char m_Field164;
    int sub_00430570(int, int, int);
};

struct Tgt_005B4490
{
    void sub_004310C0();
};

extern "C" bool __fastcall sub_005B4490(Obj_005B4490* self, int unused, int a1)
{
    *(unsigned char*)(DAT_00827508 + 0x59) |= 0x20;
    if (self->sub_005A3D20(a1)) {
        return true;
    }
    self->sub_005B25F0();
    self->sub_005B2560();
    sub_004922D0((int)DAT_00750B78, 0, 0, 0, -1);
    self->m_Field69 = 0;
    Mgr_005B4490* m = (Mgr_005B4490*)DAT_00827514;
    m->m_Field164 = 1;
    Tgt_005B4490* t = (Tgt_005B4490*)m->sub_00430570(0x9a, 0, 0);
    t->sub_004310C0();
    return false;
}

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_00 (0x005C2C80, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BusinessDetailHUD::vfunc_00 (0x005C2C80, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00828FB0[];

class BusinessDetailHUD
{
public:
    virtual void* vfunc_00();
};

void* BusinessDetailHUD::vfunc_00()
{
    return DAT_00828FB0;
}

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_32 (0x005C2C90, 71 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C2C90
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C2C90.cpp --va 0x005C2C90 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_32@BusinessDetailHUD@@|vfunc_32@BusinessDetailHUD@' --size 71

// unit: same source as xb 0x001908A0 (BusinessDetailHUD::vfunc_32): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// BusinessDetailHUD::vfunc_32 (0x001908A0, 72 bytes)

struct Object {
    int sub_005DACC0(int);
};

extern "C" int DAT_0082A2A8;
extern "C" void __stdcall sub_005A3910(int);

class BusinessDetailHUD {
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
    virtual void vfunc_32(int a1);
    void sub_005B2470();
    char m_pad04[0x5C];
    unsigned char m_Field60; // +0x60
    char m_pad61[0x9];
    bool m_Field6A; // +0x6A
};

void BusinessDetailHUD::vfunc_32(int arg0) {
    int value;

    if (m_Field60 & 1) {
        sub_005A3910(arg0);
        if (m_Field6A) {
            value = ((Object *)DAT_0082A2A8)->sub_005DACC0(0);
            if (value == 2) {
                sub_005B2470();
                m_Field6A = false;
            } else if (value == 4) {
                m_Field6A = false;
            }
        }
    }
}

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_35 (0x005C2CE0, 107 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C2CE0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C2CE0.cpp --va 0x005C2CE0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_35@BusinessDetailHUD@@|vfunc_35@BusinessDetailHUD@' --size 107

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005C2CE0 (PC 0x005C2CE0, 107 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_005C2CE0 {
    void sub_00430920(int, int, int);
    void sub_004309D0(int, int);
};

extern "C" int __cdecl sub_00430570(void);
extern "C" int __stdcall sub_005A3AF0(int, int, int);

class Class_005C2CE0 {
  public:
    bool sub_005C2CE0(int arg0, int arg1, int arg2);
    char m_pad00[0x64]; /* off 0x0 */
    int m_Field64;      /* off 0x64 */
};

bool Class_005C2CE0::sub_005C2CE0(int arg0, int arg1, int arg2) {
    int value;

    value = sub_005A3AF0(arg0, 0, 0);
    if ((unsigned char)value) {
        return true;
    }
    if ((unsigned char)arg0) {
        if (this) {
            value = (int)(&m_Field64);
        } else {
            value = 0;
        }
        ((Unk_005C2CE0 *)sub_00430570())->sub_00430920(201, value, 0);
        return false;
    }
    if (this) {
        value = (int)(&m_Field64);
    } else {
        value = 0;
    }
    ((Unk_005C2CE0 *)sub_00430570())->sub_004309D0(201, value);
    return false;
}

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_00 (0x005C2D50, 55 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: On message 201, records whether a count is positive and notifies the owning object.
// ============================================================================
// bin: pc
// va: 0x005C2D50
// what: On message 201, records whether a count is positive and notifies the owning object.
// tool: claude-haiku
struct Target_005C2D50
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
    virtual void vfunc_36(int, int);
};

class Class_005C2D50
{
public:
    void sub_005C2D50(int a1, int a2);
    char m_pad00[0x5];
    bool m_Field05; // +0x05
};

void Class_005C2D50::sub_005C2D50(int a1, int a2)
{
    if (a1 == 201) {
        m_Field05 = *(int*)(a2 + 8) > 0;
        ((Target_005C2D50*)((char*)this - 100))->vfunc_36(1, 1);
    }
}

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_36 (0x005C2D90, 80 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Returns true when the base handler consumes the input; otherwise posts a message if the named entry is set.
// ============================================================================
// bin: pc
// va: 0x005C2D90
// what: Returns true when the base handler consumes the input; otherwise posts a message if the named entry is set.
// how: read
// tool: claude-haiku
struct Con
{
    static int evaluate(int, int, int, int, int);
};

extern "C" char DAT_00750334[];
extern "C" int DAT_00827508;
extern "C" bool __stdcall sub_005A42F0(int, int);
extern "C" bool __cdecl IsNonEmptyNonExcludedName(int);

class Class_005A69F0 { public: bool sub_005A69F0(int); };

extern "C" bool __stdcall sub_005C2D90(int a1, int a2)
{
    if (sub_005A42F0(a1, a2)) {
        return true;
    }
    if ((char)a1) {
        if (IsNonEmptyNonExcludedName(Con::evaluate((int)DAT_00750334, 0, 0, 0, -1))) {
            ((Class_005A69F0*)DAT_00827508)->sub_005A69F0(34);
        }
    }
    return false;
}

// ============================================================================
// [VERIFIED] BusinessDetailHUD::vfunc_29 (0x005E1BC0, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// BusinessDetailHUD::vfunc_29 (0x005E1BC0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005A3870(void);

class BusinessDetailHUD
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
};

void BusinessDetailHUD::vfunc_29()
{
    sub_005A3870();
}

