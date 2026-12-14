// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/BoatAITask_Enemy.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] BoatAITask_Enemy::vfunc_34 (0x0054BB20, 29 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resets this object's fields to their starting values.
// ============================================================================
// bin: pc
// va: 0x0054BB20
// what: Resets this object's fields to their starting values.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_0013C860 (0x0013C860), which was matched first;
// its addresses and names were swapped for this function's.
// sub_0054BB20 (0x0054BB20, 29 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class Class_0054BB20
{
public:
    void sub_0054BB20();
    char m_pad00[0x44];
    int m_Field44; // +0x44
    char m_pad48[0xC];
    int m_Field54; // +0x54
    int m_Field58; // +0x58
    int m_Field5C; // +0x5C
};

void Class_0054BB20::sub_0054BB20()
{
    m_Field54 = -1;
    m_Field58 = 0x4479C000;
    m_Field5C = 1;
    m_Field44 = 0;
}

// ============================================================================
// [VERIFIED] BoatAITask_Enemy::vfunc_00 (0x0054BBD0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAITask_Enemy::vfunc_00 (0x0054BBD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00824E24[];

class BoatAITask_Enemy
{
public:
    virtual void* vfunc_00();
};

void* BoatAITask_Enemy::vfunc_00()
{
    return DAT_00824E24;
}

// ============================================================================
// [VERIFIED] BoatAITask_Enemy::vfunc_31 (0x0054BC00, 60 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Copies a value from a linked object into this entry when both links are valid, then sets the state to seven.
// ============================================================================
// bin: pc
// va: 0x0054BC00
// what: Copies a value from a linked object into this entry when both links are valid, then sets the state to seven.
// how: read
// tool: claude-haiku
// sub_0054BC00 (0x0054BC00, 60 bytes)

extern "C" int __cdecl sub_00443A00(int);

struct Unk_0054BC00 {
    char pad_00[0x140]; /* off 0x0 */
    int field_140;      /* off 0x140 */
};

class Class_0054BC00 {
  public:
    void sub_0054BC00();
    void sub_0054B140();
    char m_pad00[0x2C]; /* off 0x00 */
    int m_Field2C;      /* off 0x2C */
    char m_pad30[0x8];  /* off 0x30 */
    int m_Field38;      /* off 0x38 */
    char m_pad3C[0x4];  /* off 0x3C */
    int m_Field40;      /* off 0x40 */
    char m_pad44[0x4];  /* off 0x44 */
    int m_Field48;      /* off 0x48 */
};

void Class_0054BC00::sub_0054BC00() {
    Unk_0054BC00 *ptr = (Unk_0054BC00 *)sub_00443A00(m_Field2C);
    int value = sub_00443A00(m_Field38);
    if (value && ptr) {
        m_Field40 = ptr->field_140;
    }
    m_Field48 = 7;
    sub_0054B140();
}

// ============================================================================
// [VERIFIED] BoatAITask_Enemy::vfunc_30 (0x0054BE60, 41 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0054BE60
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0054BE60.cpp --va 0x0054BE60 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_30@BoatAITask_Enemy@@|vfunc_30@BoatAITask_Enemy@' --size 41

// BoatAITask_Enemy::vfunc_30 (0x0054BE60, 41 bytes)

extern "C" int __cdecl sub_00443A00(int);
extern "C" void __cdecl sub_005E1BB0(void);

struct Unk_0054BE60 {
    char pad_00[0x24]; /* off 0x0 */
    int unk24;         /* off 0x24 */
    char pad_28[0x24]; /* off 0x28 */
    int unk4C;         /* off 0x4C */
};

class BoatAITask_Enemy {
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
    void sub_0054BC40();
    char m_pad04[0x28];
    int m_Field2C; // +0x2C
    int m_Field30; // +0x30
};

void BoatAITask_Enemy::vfunc_30() {
    Unk_0054BE60 *ptr;

    sub_005E1BB0();
    ptr = (Unk_0054BE60 *)sub_00443A00(m_Field2C);
    ptr->unk24 = m_Field30;
    ptr->unk4C = 2;
    sub_0054BC40();
}

// ============================================================================
// [VERIFIED] BoatAITask_Enemy::vfunc_33 (0x0054BE90, 24 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as BoatAITask_Enemy::vfunc_33 (0x0013CE40), which was matched first;
// its addresses and names were swapped for this function's.
// BoatAITask_Enemy::vfunc_33 (0x0054BE90, 24 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_00438400(int);

class BoatAITask_Enemy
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
    virtual void vfunc_33(int a1);
    void sub_0054BC40();
};

void BoatAITask_Enemy::vfunc_33(int a1)
{
    sub_00438400(a1);
    sub_0054BC40();
}

