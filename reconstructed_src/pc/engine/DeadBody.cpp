// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/DeadBody.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] DeadBody::vfunc_00 (0x0057C610, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// DeadBody::vfunc_00 (0x0057C610, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00826DEC[];

class DeadBody
{
public:
    virtual void* vfunc_00();
};

void* DeadBody::vfunc_00()
{
    return DAT_00826DEC;
}

// ============================================================================
// [VERIFIED] DeadBody::vfunc_14 (0x0057C620, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0057C620.cpp --va 0x0057C620 --bin pc --match 'vfunc_14@DeadBody@@|vfunc_14@DeadBody@'
// bin: pc
// va: 0x0057C620
// unit: byte twin of xb 0x0016E0D0 (DeadBody::vfunc_14): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as ScriptCharacter::vfunc_14 (Proto 0x00150280), which was matched first;
// its addresses and names were swapped for this function's.
// DeadBody::vfunc_14 (Proto 0x0016E0D0, 26 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00748984[];
extern "C" void __cdecl sub_00492520(int, int, int);
extern "C" void __cdecl sub_00578160(void);

class DeadBody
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

void DeadBody::vfunc_14()
{
    sub_00578160();
    sub_00492520((int)this, 1, (int)DAT_00748984);
}

// ============================================================================
// [VERIFIED] DeadBody::vfunc_13 (0x0057C9C0, 170 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0057C9C0
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0057C9C0.cpp --va 0x0057C9C0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_13@DeadBody@@|vfunc_13@DeadBody@' --size 170

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_0057C9C0 (PC 0x0057C9C0, 170 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Unk_0057C9C0 {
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
    virtual void vfunc_29(int);
};

class Class_0057C9C0_2 {
  public:
    int sub_00444310(int, int);
};

class Class_0057C9C0_3 {
  public:
    int sub_004BF5D0(int);
};

extern "C" char DAT_0072FC64[];
extern "C" char DAT_00748DB8[];
extern "C" char DAT_00748DC4[];
extern "C" char DAT_00748DD0[];
extern "C" Class_0057C9C0_3 DAT_00825CF4;
extern "C" int DAT_00825CF8;
extern "C" bool __cdecl sub_004C05C0(int);
extern "C" void __stdcall sub_00572730(int);

class Class_0057C9C0 {
  public:
    void sub_0057C9C0();
    int sub_00442E30();
    void sub_00573170(int);
    void sub_00575770(int, int, int);
    void sub_00577040(int, int);
    void sub_005776B0(int);
    void sub_00577F20();
    char m_pad00[0xB0]; /* off 0x0 */
    int m_FieldB0;      // +0xB0
};

void Class_0057C9C0::sub_0057C9C0() {
    Class_0057C9C0_2 *ptr_0;
    const char *ptr;

    sub_00572730(0);
    sub_005776B0(0);
    sub_00577F20();
    sub_00577040(0, 0);
    ptr_0 = (Class_0057C9C0_2 *)sub_00442E30();
    ptr = (const char *)ptr_0->sub_00444310((int)DAT_00748DD0, 0);
    if (!ptr || !*ptr) {
        ptr = DAT_00748DC4;
    }
    if (sub_004C05C0(ptr_0->sub_00444310((int)DAT_00748DB8, 0))) {
        ((Unk_0057C9C0 *)DAT_00825CF4.sub_004BF5D0(DAT_00825CF8))->vfunc_29((int)this);
        m_FieldB0 = 3;
    }
    sub_00573170(1);
    sub_00575770((int)ptr, (int)DAT_0072FC64, -0x40800000);
}

