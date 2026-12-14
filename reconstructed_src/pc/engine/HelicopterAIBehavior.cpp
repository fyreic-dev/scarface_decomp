// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/HelicopterAIBehavior.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HelicopterAIBehavior::vfunc_36 (0x00555D00, 37 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00555D00
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00555D00.cpp --va 0x00555D00 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_36@HelicopterAIBehavior@@|vfunc_36@HelicopterAIBehavior@' --size 37

// unit: same source as xb 0x001477D0 (HelicopterAIBehavior::vfunc_36): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// HelicopterAIBehavior::vfunc_36 (0x001477D0, 41 bytes)

struct Unk_00555D00_2 {
    char pad_00[0x578]; /* off 0x0 */
    int unk578;         /* off 0x578 */
    char pad_57C[0x3E]; /* off 0x57C */
    bool unk5BA;        /* off 0x5BA */
};

class HelicopterAIBehavior {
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
    virtual int vfunc_36();
    char m_pad04[0x34];
    int m_Field38; // +0x38
};

int HelicopterAIBehavior::vfunc_36() {
    int result;

    result = 2;
    if (m_Field38) {
        result = 4;
        if (((Unk_00555D00_2 *)m_Field38)->unk578 != 4) {
            result = !((Unk_00555D00_2 *)m_Field38)->unk5BA;
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] HelicopterAIBehavior::vfunc_00 (0x00555DC0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HelicopterAIBehavior::vfunc_00 (0x00555DC0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824FB0[];

class HelicopterAIBehavior
{
public:
    virtual void* vfunc_00();
};

void* HelicopterAIBehavior::vfunc_00()
{
    return DAT_00824FB0;
}

// ============================================================================
// [VERIFIED] HelicopterAIBehavior::vfunc_01 (0x00555DD0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// HelicopterAIBehavior::vfunc_01 (0x00555DD0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00555DF0(void);
extern "C" void __cdecl sub_0043CE70(int);

class HelicopterAIBehavior
{
public:
    virtual void vfunc_00();
    virtual HelicopterAIBehavior* vfunc_01(int a1);
};

HelicopterAIBehavior* HelicopterAIBehavior::vfunc_01(int a1)
{
    sub_00555DF0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] HelicopterAIBehavior::vfunc_37 (0x005569E0, 65 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Links this object to its counterpart, reads its values, derives two offset fields, and triggers the linked update.
// ============================================================================
// bin: pc
// va: 0x005569E0
// what: Links this object to its counterpart, reads its values, derives two offset fields, and triggers the linked update.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005569E0.cpp --va 0x005569E0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_37@HelicopterAIBehavior@@|vfunc_37@HelicopterAIBehavior@' --size 65

extern "C" int __cdecl sub_00443A00(int);

struct Obj_005569E0 {
    int sub_00636650();
    int sub_00636740();
    void sub_004D15F0();
};

class Class_005569E0 {
  public:
    void sub_005569E0();
    char m_pad00[0x20];
    int m_Field20;
    char m_pad24[0x10];
    int m_Field34;
    int m_Field38;
    int m_Field3C;
    int m_Field40;
    int m_Field44;
};

void Class_005569E0::sub_005569E0() {
    m_Field34 = sub_00443A00(m_Field20);
    m_Field3C = ((Obj_005569E0 *)m_Field34)->sub_00636650();
    int value = ((Obj_005569E0 *)m_Field34)->sub_00636740();
    m_Field40 = m_Field3C + 1632;
    m_Field44 = m_Field40 + 8;
    m_Field38 = value;
    ((Obj_005569E0 *)value)->sub_004D15F0();
}

// ============================================================================
// [VERIFIED] HelicopterAIBehavior::vfunc_30 (0x00557CB0, 43 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as HelicopterAIBehavior::vfunc_28 (Proto 0x0012CE50), which was matched first;
// its addresses and names were swapped for this function's.
// bin: proto
// va: 0x00557CB0
// what: Calls one of two helicopter behaviour routines depending on whether the behaviour is in state 4 or 2; always returns true.
// how: lifted from the prototype Xbox machine code by c2scope's il2c_lift (cl 13.10.3052) and made readable by its tidy64; calls and globals renamed to sub_/DAT_; checked by the compiler
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5

struct C_00556a30 { int sub_00556A30(unsigned int); };
struct C_005578e0 { int sub_005578E0(unsigned int); };

extern "C" bool __fastcall sub_00557CB0(char* value, int unused, int value2)
{
    switch ((unsigned int)*(int*)((char*)(int)value + 0x30)) {
      case 4:
        ((C_00556a30*)(int)value)->sub_00556A30((unsigned int)value2);
        return (bool)true;
      case 2:
        ((C_005578e0*)(int)value)->sub_005578E0((unsigned int)value2);
    }
    return (bool)true;
}

