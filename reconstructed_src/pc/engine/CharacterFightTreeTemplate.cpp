// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CharacterFightTreeTemplate.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterFightTreeTemplate::vfunc_00 (0x00615840, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterFightTreeTemplate::vfunc_00 (0x00615840, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082CE74[];

class CharacterFightTreeTemplate
{
public:
    virtual void* vfunc_00();
};

void* CharacterFightTreeTemplate::vfunc_00()
{
    return DAT_0082CE74;
}

// ============================================================================
// [VERIFIED] CharacterFightTreeTemplate::vfunc_11 (0x00615870, 14 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CharacterFightTreeTemplate::vfunc_11 (0x001FB1F0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterFightTreeTemplate::vfunc_11 (0x00615870, 14 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004353E0(void);

class CharacterFightTreeTemplate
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
    char m_pad04[0x1E];
    bool m_Field22; // +0x22
};

void CharacterFightTreeTemplate::vfunc_11()
{
    sub_004353E0();
    m_Field22 = false;
}

// ============================================================================
// [VERIFIED] CharacterFightTreeTemplate::vfunc_01 (0x00615AC0, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterFightTreeTemplate::vfunc_01 (0x00615AC0, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00615850(void);
extern "C" void __cdecl sub_0043CE70(int);

class CharacterFightTreeTemplate
{
public:
    virtual void vfunc_00();
    virtual CharacterFightTreeTemplate* vfunc_01(int a1);
};

CharacterFightTreeTemplate* CharacterFightTreeTemplate::vfunc_01(int a1)
{
    sub_00615850();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] CharacterFightTreeTemplate::vfunc_10 (0x00615BC0, 104 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Resolves configured names and marks the object initialized.
// ============================================================================
// bin: pc
// va: 0x00615BC0
// what: Resolves configured names and marks the object initialized.
// how: read
// tool: claude-haiku
extern "C" void sub_00435380(void);
extern "C" void *sub_0047E690(void *p);
extern "C" void *sub_004357E0(void *a, void *b);
extern "C" void sub_00434DA0(void *a);
extern "C" void _ReadWriteBarrier(void);

struct Unk_00615BC0 {
    char pad_00[0x22];   /* off 0x0 */
    unsigned char unk22; /* off 0x22 */
    char pad_23[0x1];    /* off 0x23 */
    void *unk24;         /* off 0x24 */
    void *unk28;         /* off 0x28 */
    void *unk2c;         /* off 0x2C */
};

struct Unk_00615BC0_2 {
    char unk00; /* off 0x0 */
};

class Obj {
  public:
    void sub_00615BC0();
};

void Obj::sub_00615BC0() {
    Unk_00615BC0 *self = (Unk_00615BC0 *)this;
    if (self->unk24 != 0 && ((Unk_00615BC0_2 *)self->unk24)->unk00 != 0) {
        sub_00435380();
        void *ptr = sub_0047E690(self->unk24);
        _ReadWriteBarrier();
        if (self->unk28 != 0 && ((Unk_00615BC0_2 *)self->unk28)->unk00 != 0) {
            sub_00434DA0(sub_004357E0(self->unk28, ptr));
        }
        if (self->unk2c != 0 && ((Unk_00615BC0_2 *)self->unk2c)->unk00 != 0) {
            sub_00434DA0(sub_004357E0(self->unk2c, ptr));
        }
    }
    self->unk22 = 1;
}

