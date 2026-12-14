// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/CharacterPose.cpp (6 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 6 of 7 functions matched (85.71%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::CharacterPose::vfunc_07 (0x006697B0, 123 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Rebuilds joint matrices from local matrices and parent indices, using an optional root transform, then clears the dirty flag.
// ============================================================================
// bin: pc
// va: 0x006697B0
// what: Rebuilds joint matrices from local matrices and parent indices, using an optional root transform, then clears the dirty flag.
// tool: gpt-6.1-sol
// how: read

class Node_006697B0
{
public:
    void sub_006614D0(void* a, void* b);
};

class Other_006697B0
{
public:
    char m_pad00[0x24];
    unsigned short* m_Field24;
};

struct Blk_006697B0
{
    unsigned int v[16];
};

class Class_006697B0
{
public:
    char m_pad00[0x8];
    void sub_006697B0(Other_006697B0* a1);
    Other_006697B0* m_Field08;
    int pad0c;
    char* m_Field10;
    char pad14[8];
    unsigned char m_Field1c;
    unsigned char m_Field1d;
    char m_pad1e[6];
    char* m_Field24;
};

void Class_006697B0::sub_006697B0(Other_006697B0* a1)
{
    if (a1) {
        ((Node_006697B0*)m_Field10)->sub_006614D0(m_Field24, a1);
    } else {
        if(!(m_Field1d&1))return;
        *(Blk_006697B0*)m_Field10 = *(Blk_006697B0*)m_Field24;
    }
    char* esi = m_Field10 + 0x40;
    char* edi = m_Field24 + 0x40;
    for (int ebx = 1; (unsigned)ebx < m_Field1c; ebx++) {
        ((Node_006697B0*)esi)->sub_006614D0(edi, m_Field10 + ((m_Field08->m_Field24[ebx]) << 6));
        esi += 0x40;
        edi += 0x40;
    }
    m_Field1d &= 0xfe;
}

// ============================================================================
// [VERIFIED] pure3d::CharacterPose::vfunc_04 (0x00669B40, 17 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::CharacterPose::vfunc_04 (Proto 0x0023D9B0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPose::vfunc_04 (Proto 0x00669B40, 17 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class CharacterPose
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1);
    char m_pad04[0x20];
    int m_Field24; // +0x24
};

int CharacterPose::vfunc_04(int a1)
{
    return (a1 << 6) + m_Field24 + 48;
}

}

// ============================================================================
// [VERIFIED] pure3d::CharacterPose::vfunc_09 (0x00669B60, 31 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sets or clears an enable flag, updating a related status byte to match.
// ============================================================================
// bin: pc
// va: 0x00669B60
// what: Sets or clears an enable flag, updating a related status byte to match.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00669B60.cpp --va 0x00669B60 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_09@CharacterPose@pure3d@@|vfunc_09@CharacterPose@pure3d@' --size 31

// unit: byte twin of xb 0x00273180 (sub_00273180): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// sub_00669B60 (0x00273180, 31 bytes)

class Class_00669B60 {
  public:
    void sub_00669B60(bool arg0);
    char pad_00[0x1D];   /* off 0x0 */
    unsigned char unk1D; /* off 0x1D */
    char pad_1E[0xE];    /* off 0x1E */
    unsigned char unk2C; /* off 0x2C */
};

void Class_00669B60::sub_00669B60(bool arg0) {
    unsigned char value;

    if (arg0) {
        value = unk2C;
        unk1D |= 1;
        unk2C = (unsigned char)((value & 254) | 6);
        return;
    }
    unk2C &= 254;
}

// ============================================================================
// [VERIFIED] pure3d::CharacterPose::vfunc_10 (0x00669B80, 9 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00669B80.cpp --va 0x00669B80 --bin pc --match 'vfunc_10@CharacterPose@pure3d@@|vfunc_10@CharacterPose@pure3d@'
// bin: pc
// va: 0x00669B80
// unit: byte twin of xb 0x00282440 (pure3d::CharacterPose::vfunc_10): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::CharacterPose::vfunc_10 (Proto 0x0023D9F0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPose::vfunc_10 (Proto 0x00282440, 9 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class CharacterPose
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
    char m_pad04[0x19];
    unsigned char m_Field1D; // +0x1D
    char m_pad1E[0xE];
    unsigned char m_Field2C; // +0x2C
};

void CharacterPose::vfunc_10()
{
    m_Field1D &= 254;
    m_Field2C &= 248;
}

}

// ============================================================================
// [VERIFIED] pure3d::CharacterPose::vfunc_06 (0x00669B90, 84 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Advances a change counter and runs pending updates before clearing the dirty bit.
// ============================================================================
// bin: pc
// va: 0x00669B90
// what: Advances a change counter and runs pending updates before clearing the dirty bit.
// how: read
// tool: gpt-6.1-sol
#define VV(n) virtual void v##n() {}
class Obj_00669B90 {
public:
    VV(0) VV(1) VV(2) VV(3) VV(4) VV(5) VV(6)
    virtual void f7(int x);
    void sub_00669B90(int x);
    void sub_00669760(int x);
    void sub_00669710(int x);
    void sub_00669830(int x);
    char pad0[8]; int m0c; char pad1[0x0d]; unsigned char m1d;
    char pad2[0x0a]; long m28; volatile unsigned char m2c;
};
void Obj_00669B90::sub_00669B90(int x) {
    unsigned char flags=m2c;
    if ((flags&5)!=0 || x!=0 || (m1d&1)!=0 || m28!=x) ++m0c;
    if (m1d&2) {
        sub_00669760(x);
        sub_00669710(x);
        f7(x);
        sub_00669830(x);
        m1d &= 0xfd;
    }
}

// ============================================================================
// [VERIFIED] pure3d::CharacterPose::vfunc_03 (0x00669D50, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionManager::CollisionManagerFlowClient::vfunc_00 (0x00016060), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::CharacterPose::vfunc_03 (0x00669D50, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_00669AC0(void);
extern "C" void __cdecl sub_0043CE70(int);

namespace pure3d {

class CharacterPose
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual CharacterPose* vfunc_03(int a1);
};

CharacterPose* CharacterPose::vfunc_03(int a1)
{
    sub_00669AC0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

}

