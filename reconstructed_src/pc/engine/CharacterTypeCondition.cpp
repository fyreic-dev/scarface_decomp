// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CharacterTypeCondition.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterTypeCondition::vfunc_08 (0x0040F8A0, 25 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x0040F8A0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_0040F8A0.cpp --va 0x0040F8A0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_08@CharacterTypeCondition@@|vfunc_08@CharacterTypeCondition@' --size 25

// CharacterTypeCondition::vfunc_08 (0x0040F8A0, 25 bytes)

extern "C" int DAT_007B9120[];

class CharacterTypeCondition {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual void vfunc_06();
    virtual void vfunc_07();
    virtual int vfunc_08(int a1);
};

int CharacterTypeCondition::vfunc_08(int a1) {
    int result;

    result = 0;
    if (a1 >= 0) {
        if ((unsigned int)a1 < (unsigned int)1) {
            result = DAT_007B9120[a1];
        }
    }
    return result;
}

// ============================================================================
// [VERIFIED] CharacterTypeCondition::vfunc_03 (0x00410530, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterTypeCondition::vfunc_03 (0x00410530, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0040F840(void);
extern "C" void __cdecl sub_006E9810(int);

class CharacterTypeCondition
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual CharacterTypeCondition* vfunc_03(int a1);
};

CharacterTypeCondition* CharacterTypeCondition::vfunc_03(int a1)
{
    sub_0040F840();
    if (a1 & 1) {
        sub_006E9810((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CharacterTypeCondition::vfunc_15 (0x00410550, 35 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Returns whether this object's field matches a value reached through a chain of linked objects.
// ============================================================================
// bin: pc
// va: 0x00410550
// what: Returns whether this object's field matches a value reached through a chain of linked objects.
// tool: x86-msvc71-r001 (fine-tuned local model)
// verify: python portal/verify.py reports/to_submit/pc_00410550.cpp --va 0x00410550 --bin pc --match 'sub_00410550'
// bin: pc
// va: 0x00410550
// unit: byte twin of xb 0x000EBA50 (sub_000EBA50): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00410550 (0x000EBA50, 35 bytes)

struct Unk_00410550 {
    char pad_00[0x10]; /* off 0x0 */
    int unk10;         /* off 0x10 */
};

struct Unk_00410550_2 {
    char pad_00[0xC]; /* off 0x0 */
    void *unk0C;      /* off 0xC */
};

struct Unk_00410550_3 {
    char pad_00[0x50]; /* off 0x0 */
    void *unk50;       /* off 0x50 */
};

struct Unk_00410550_4 {
    char pad_00[0xB8]; /* off 0x0 */
    int unkB8;         /* off 0xB8 */
};

class Class_00410550 {
  public:
    bool sub_00410550(int a1, int a2);
};

bool Class_00410550::sub_00410550(int a1, int a2) {
    Unk_00410550 *self;
    void *other;
    Unk_00410550_4 *ptr;
    bool result;

    self = (Unk_00410550 *)this;
    result = false;
    if (a1 != 0) {
        other = ((Unk_00410550_2 *)a1)->unk0C;
        if (other != 0) {
            ptr = (Unk_00410550_4 *)((Unk_00410550_3 *)other)->unk50;
            result = self->unk10 == ptr->unkB8;
        }
    }
    return result;
}

