// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_Shoot.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 2 of 3 functions matched (66.67%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_Shoot::vfunc_01 (0x00543100, 50 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Records a field from the argument object when a flag is set and asks it to switch to state 4 if the value is below 4.
// ============================================================================
// bin: pc
// va: 0x00543100
// what: Records a field from the argument object when a flag is set and asks it to switch to state 4 if the value is below 4.
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00543100.cpp --va 0x00543100 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_Shoot@AICommandMods@@|vfunc_01@Mod_Shoot@AICommandMods@' --size 50

class Unk_00543100 {
  public:
    void sub_00577040(int, int);
    char pad_00[0xAC]; /* off 0x0 */
    int unkAC;         /* off 0xAC */
};

class Class_00543100 {
  public:
    void sub_00543100(int arg0, int arg1);
    char m_pad00[0x8]; // +0x00
    int m_Field08;     // +0x08
    bool m_Field0C;    // +0x0C
};

void Class_00543100::sub_00543100(int arg0, int arg1) {
    if (m_Field0C) {
        Unk_00543100 *ptr = (Unk_00543100 *)arg1;
        int value = ptr->unkAC;
        m_Field08 = value;
        if (value < 4) {
            ptr->sub_00577040(4, 0);
        }
    }
}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_Shoot::vfunc_03 (0x00543140, 44 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Forwards a stored value to an external routine when the argument's state is 4, otherwise returns this object.
// ============================================================================
// bin: pc
// va: 0x00543140
// what: Forwards a stored value to an external routine when the argument's state is 4, otherwise returns this object.
// tool: claude-haiku
extern "C" int __stdcall sub_00577040(int, int);

class Class_00543140
{
public:
    int sub_00543140(int a1, int a2);
    char m_pad00[0x8];
    int m_Field08; // +0x08
    unsigned char m_Field0C; // +0x0C
};

int Class_00543140::sub_00543140(int a1, int a2)
{
    if (m_Field0C) {
        if (*(int*)(a2 + 0xac) == 4) {
            a1 = m_Field08;
            a2 = 0;
            return sub_00577040(a1, a2);
        }
    }
    return (int)this;
}

