// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ScriptCharacter.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 6 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ScriptCharacter::vfunc_00 (0x0057C670, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// ScriptCharacter::vfunc_00 (0x0057C670, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00826E18[];

class ScriptCharacter
{
public:
    virtual void* vfunc_00();
};

void* ScriptCharacter::vfunc_00()
{
    return DAT_00826E18;
}

// ============================================================================
// [VERIFIED] ScriptCharacter::vfunc_13 (0x0057C680, 22 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0057C680.cpp --va 0x0057C680 --bin pc --match 'vfunc_13@ScriptCharacter@@|vfunc_13@ScriptCharacter@'
// bin: pc
// va: 0x0057C680
// unit: byte twin of xb 0x0016E130 (ScriptCharacter::vfunc_13): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ScriptCharacter::vfunc_13 (0x0016E130, 22 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_0051DCB0(int);
};

extern "C" int DAT_00823A20;
extern "C" void __cdecl sub_00577F20(void);

class ScriptCharacter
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
};

void ScriptCharacter::vfunc_13()
{
    sub_00577F20();
    ((Object*)DAT_00823A20)->sub_0051DCB0((int)this);
}

// ============================================================================
// [VERIFIED] ScriptCharacter::vfunc_14 (0x0057CA70, 50 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0057CA70.cpp --va 0x0057CA70 --bin pc --match 'vfunc_14@ScriptCharacter@@|vfunc_14@ScriptCharacter@'
// bin: pc
// va: 0x0057CA70
// unit: byte twin of xb 0x0016E4F0 (ScriptCharacter::vfunc_14): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ScriptCharacter::vfunc_14 (0x0016E4F0, 50 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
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
    virtual void vfunc_30(int);
    int sub_004BF5D0(int);
};

extern "C" char DAT_00748984[];
extern "C" Object DAT_00825CF4;
extern "C" int DAT_00825CF8;
extern "C" void __cdecl sub_00492520(int, int, int);
extern "C" void __cdecl sub_00578160(void);

class ScriptCharacter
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
};

void ScriptCharacter::vfunc_14()
{
    sub_00578160();
    sub_00492520((int)this, 1, (int)DAT_00748984);
    ((Object*)DAT_00825CF4.sub_004BF5D0(DAT_00825CF8))->vfunc_30((int)this);
}

// ============================================================================
// [VERIFIED] ScriptCharacter::vfunc_65 (0x0057CAB0, 92 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0057CAB0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0057CAB0.cpp --va 0x0057CAB0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_65@ScriptCharacter@@|vfunc_65@ScriptCharacter@' --size 92

// origin-tool: the portal's starter code (no AI), from the starter fixes in #286

// sub_0057CAB0 (PC 0x0057CAB0, 92 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    int sub_005DEE50(int);
};

struct Unk_0057CAB0 {
    char pad_00[0xC];     /* off 0x0 */
    int unkC;             /* off 0xC */
    int unk10;            /* off 0x10 */
    char pad_14[0x41C];   /* off 0x14 */
    unsigned char unk430; /* off 0x430 */
};

extern "C" char DAT_00748DE4[];
extern "C" char DAT_00748E04[];
extern "C" int DAT_0082A408;
extern "C" int __cdecl sub_00491BF0(int, int, int);
extern "C" int __cdecl sub_004C0CE0(int);
extern "C" void __cdecl sub_005E1BB0(void);

class Class_0057CAB0 {
  public:
    int sub_0057CAB0();
};

int Class_0057CAB0::sub_0057CAB0() {
    Unk_0057CAB0 *self = (Unk_0057CAB0 *)this;
    int result;
    int arg;

    sub_005E1BB0();
    result = self->unkC;
    if (result && self->unk430) {
        result = ((Object *)DAT_0082A408)->sub_005DEE50(result);
        if ((unsigned char)result) {
            arg = self->unk10;
            result = sub_004C0CE0(arg);
            sub_00491BF0(2, (int)DAT_00748E04, result);
        }
        arg = self->unk10;
        result = sub_004C0CE0(arg);
        result = sub_00491BF0(2, (int)DAT_00748DE4, result);
    }
    return result;
}

// ============================================================================
// [VERIFIED] ScriptCharacter::vfunc_66 (0x0057CB10, 94 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably updates a timer and, when a flag and counter are set, writes a log message for the entry.
// ============================================================================
// bin: pc
// va: 0x0057CB10
// what: Probably updates a timer and, when a flag and counter are set, writes a log message for the entry.
// tool: claude-haiku
extern "C" void* __cdecl sub_004C0CE0(int x);
extern "C" void __cdecl sub_00491BF0(int level, char* fmt, void* a);
extern "C" char DAT_00748E38[];
extern "C" char DAT_00748E1C[];

struct Obj {
    bool sub_005DEE50(int a);
};

extern "C" Obj* DAT_0082A408;

struct Self {
    char p00[0xc];
    int m0c;
    int m10;
    char p14[0x430 - 0x14];
    unsigned char m430;
    void sub_005E1BB0();
};

extern "C" void __fastcall sub_0057CB10(Self* self, int unused)
{
    self->sub_005E1BB0();
    int edi = self->m0c;
    if (edi != 0 && self->m430 != 0) {
        void* r = sub_004C0CE0(self->m10);
        sub_00491BF0(2, DAT_00748E38, r);
        if (DAT_0082A408->sub_005DEE50(edi)) {
            int v = self->m10;
            void* r2 = sub_004C0CE0(v);
            sub_00491BF0(2, DAT_00748E1C, r2);
        }
    }
}

// ============================================================================
// [VERIFIED] ScriptCharacter::vfunc_67 (0x0057CB70, 104 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Updates the actor and sends script callbacks with its ID.
// ============================================================================
// bin: pc
// va: 0x0057CB70
// what: Updates the actor and sends script callbacks with its ID.
// how: read
// tool: claude-haiku
extern "C" char DAT_00748E58[];
extern "C" char DAT_00748E6C[];
extern "C" bool DAT_0082A40C;
extern "C" void __cdecl sub_00491BF0(int, int, int);
extern "C" int __cdecl sub_004C0CE0(int);

struct Node_0057CB70 {
    char pad0[0x38];
    short w38;
};

class Self_0057CB70 {
public:
    void sub_0057CB70(int a1, int a2);
    Node_0057CB70* sub_00575F10();
    void sub_00579B50(int, int);
    void sub_0057AAA0();
    char m_pad00[0x10];
    int m_Field10;
};

void Self_0057CB70::sub_0057CB70(int a1, int a2)
{
    sub_00579B50(a1, a2);
    if (sub_00575F10()->w38 > 0) {
        sub_0057AAA0();
    }
    if (DAT_0082A40C) {
        int u = m_Field10;
        sub_00491BF0(2, (int)DAT_00748E6C, sub_004C0CE0(u));
    }
    int t = m_Field10;
    sub_00491BF0(2, (int)DAT_00748E58, sub_004C0CE0(t));
}

