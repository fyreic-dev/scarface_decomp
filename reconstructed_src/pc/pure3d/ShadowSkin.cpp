// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, pure3d/ShadowSkin.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] pure3d::ShadowSkin::vfunc_05 (0x006A4430, 55 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x006A4430
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_006A4430.cpp --va 0x006A4430 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@ShadowSkin@pure3d@@|vfunc_05@ShadowSkin@pure3d@' --size 55

// Same machine code as pure3d::ShadowMesh::vfunc_05 (0x00292630), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowSkin::vfunc_05 (0x006A4430, 55 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object {
    void sub_00683BA0(int);
};

struct Unk_006A4430 {
    int unk00;         /* off 0x0 */
    char pad_04[0x4C]; /* off 0x4 */
    bool unk50;        /* off 0x50 */
    char pad_51[0x3];  /* off 0x51 */
    int unk54;         /* off 0x54 */
    char pad_58[0x4];  /* off 0x58 */
};

extern "C" char DAT_0076BFAC[];
extern "C" int __cdecl sub_006E97D0(int);

namespace pure3d {

class ShadowSkin {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05();
};

int ShadowSkin::vfunc_05() {
    int result;

    result = sub_006E97D0(88);
    if (result) {
        ((Object *)result)->sub_00683BA0((int)this);
        ((Unk_006A4430 *)result)->unk50 = false;
        ((Unk_006A4430 *)result)->unk54 = 0;
        ((Unk_006A4430 *)result)->unk00 = (int)DAT_0076BFAC;
        return result;
    }
    return 0;
}

} // namespace pure3d

// ============================================================================
// [VERIFIED] pure3d::ShadowSkin::vfunc_35 (0x006A44A0, 10 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Passes its argument to the object reached through this skin's stored pointer.
// ============================================================================
// bin: pc
// va: 0x006A44A0
// what: Passes its argument to the object reached through this skin's stored pointer.
// tool: GPT-6 Astra for fyreic

// pure3d::ShadowSkin::vfunc_35 (PC 0x006A44A0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00682050(int a1);
};

namespace pure3d {

class ShadowSkin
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
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35(int a1);
    char m_pad04[0x40];
    Object** m_Field44; // +0x44
};

void ShadowSkin::vfunc_35(int a1)
{
    (*m_Field44)->sub_00682050(a1);
}

}

// ============================================================================
// [VERIFIED] pure3d::ShadowSkin::vfunc_12 (0x006A44D0, 10 B)
// By: fyreic | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as pure3d::ShadowSkin::vfunc_35 (PC 0x006A44A0), which was matched first;
// its addresses and names were swapped for this function's.
// bin: pc
// va: 0x006A44D0
// what: Passes its argument to the object reached through this skin's stored pointer.
// tool: GPT-6 Astra for fyreic

// pure3d::ShadowSkin::vfunc_12 (PC 0x006A44D0, 10 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Object
{
    void sub_00680F00(int a1);
};

namespace pure3d {

class ShadowSkin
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
    virtual void vfunc_12(int a1);
    char m_pad04[0x40];
    Object** m_Field44; // +0x44
};

void ShadowSkin::vfunc_12(int a1)
{
    (*m_Field44)->sub_00680F00(a1);
}

}

// ============================================================================
// [VERIFIED] pure3d::ShadowSkin::vfunc_36 (0x006A44E0, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A44E0.cpp --va 0x006A44E0 --bin pc --match 'vfunc_36@ShadowSkin@pure3d@@|vfunc_36@ShadowSkin@pure3d@'
// bin: pc
// va: 0x006A44E0
// unit: byte twin of xb 0x002927C0 (pure3d::ShadowSkin::vfunc_36): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ShadowSkin::vfunc_34 (Proto 0x0024F090), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowSkin::vfunc_36 (Proto 0x002927C0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ShadowSkin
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
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual int vfunc_36();
    char m_pad04[0x40];
    int m_Field44; // +0x44
};

int ShadowSkin::vfunc_36()
{
    return *(int*)(*(int*)m_Field44 + 152);
}

}

// ============================================================================
// [VERIFIED] pure3d::ShadowSkin::vfunc_37 (0x006A44F0, 12 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_006A44F0.cpp --va 0x006A44F0 --bin pc --match 'vfunc_37@ShadowSkin@pure3d@@|vfunc_37@ShadowSkin@pure3d@'
// bin: pc
// va: 0x006A44F0
// unit: byte twin of xb 0x002927D0 (pure3d::ShadowSkin::vfunc_37): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: the portal's starter code (no AI) (the xb match), carried over by port_twins.py

// Same machine code as pure3d::ShadowSkin::vfunc_35 (Proto 0x0024F0A0), which was matched first;
// its addresses and names were swapped for this function's.
// pure3d::ShadowSkin::vfunc_37 (Proto 0x002927D0, 12 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

namespace pure3d {

class ShadowSkin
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
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual int vfunc_37();
    char m_pad04[0x40];
    int m_Field44; // +0x44
};

int ShadowSkin::vfunc_37()
{
    return *(int*)(*(int*)m_Field44 + 140);
}

}

