// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/CharacterTemplate.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] CharacterTemplate::vfunc_00 (0x006153C0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterTemplate::vfunc_00 (0x006153C0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082CE1C[];

class CharacterTemplate
{
public:
    virtual void* vfunc_00();
};

void* CharacterTemplate::vfunc_00()
{
    return DAT_0082CE1C;
}

// ============================================================================
// [VERIFIED] CharacterTemplate::vfunc_04 (0x006153D0, 43 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006153D0
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006153D0.cpp --va 0x006153D0 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@CharacterTemplate@@|vfunc_04@CharacterTemplate@' --size 43

// Same machine code as CharacterTemplate::vfunc_04 (0x001FAE80), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterTemplate::vfunc_04 (0x006153D0, 43 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_004444D0(int);
extern "C" int __cdecl sub_006683B0(int);

class CharacterTemplate {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1);
    char m_pad04[0x54];
    int m_Field58; // +0x58
    int m_Field5C; // +0x5C
};

int CharacterTemplate::vfunc_04(int a1) {
    int result;

    sub_004444D0(a1);
    result = m_Field58;
    m_Field5C = 0;
    if (result) {
        result = sub_006683B0(result);
        m_Field5C = result;
    }
    return result;
}

// ============================================================================
// [VERIFIED] CharacterTemplate::vfunc_11 (0x00615400, 18 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00615400
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00615400.cpp --va 0x00615400 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_11@CharacterTemplate@@|vfunc_11@CharacterTemplate@' --size 18

// Same machine code as CharacterTemplate::vfunc_11 (0x001FAEB0), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterTemplate::vfunc_11 (0x00615400, 18 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00423330(int);

class CharacterTemplate {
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
    char m_pad04[0x7C];
    int m_Field80; // +0x80
};

void CharacterTemplate::vfunc_11() {
    if (m_Field80) {
        sub_00423330(m_Field80);
    }
}

// ============================================================================
// [VERIFIED] CharacterTemplate::vfunc_01 (0x00615650, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// CharacterTemplate::vfunc_01 (0x00615650, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00615360(void);
extern "C" void __cdecl sub_0043CE70(int);

class CharacterTemplate
{
public:
    virtual void vfunc_00();
    virtual CharacterTemplate* vfunc_01(int a1);
};

CharacterTemplate* CharacterTemplate::vfunc_01(int a1)
{
    sub_00615360();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

