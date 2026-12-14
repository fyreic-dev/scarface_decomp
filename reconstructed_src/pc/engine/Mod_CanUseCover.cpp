// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/Mod_CanUseCover.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] AICommandMods::Mod_CanUseCover::vfunc_01 (0x00542B50, 41 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Probably looks up an object by ID, stores a flag on it, and returns the result of its check.
// ============================================================================
// bin: pc
// va: 0x00542B50
// what: Probably looks up an object by ID, stores a flag on it, and returns the result of its check.
// tool: gpt-6.1-sol
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00542B50.cpp --va 0x00542B50 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@Mod_CanUseCover@AICommandMods@@|vfunc_01@Mod_CanUseCover@AICommandMods@' --size 41

extern "C" int __fastcall sub_00574010(int a);
extern "C" bool __fastcall sub_004F9D20(int a);

class Obj2 {
  public:
    bool sub_004F9D10(bool a);
};

class Foo {
  public:
    bool fn(int a1, int a2);
    char m_pad00[0x8];
    bool m_Field08;
    bool m_Field09;
};

bool Foo::fn(int a1, int a2) {
    int value = sub_00574010(a2);
    m_Field09 = sub_004F9D20(value);
    return ((Obj2 *)value)->sub_004F9D10(m_Field08);
}

// ============================================================================
// [VERIFIED] AICommandMods::Mod_CanUseCover::vfunc_03 (0x00542B80, 27 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Gets an object from its second argument (0x1655C0) and hands the flag at +0x09 to that object's 0xF0FB0.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00542B80.cpp --va 0x00542B80 --bin pc --match 'vfunc_03@Mod_CanUseCover@AICommandMods@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x00542B80
// what: Gets an object from its second argument (0x1655C0) and hands the flag at +0x09 to that object's 0xF0FB0.
// how: twin
// unit: same source as xb 0x00134530 (xb_00134530): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class Class_004F9D10
{
public:
    void sub_004F9D10(bool value);
};

class Class_00574010
{
public:
    Class_004F9D10* sub_00574010();
};

namespace AICommandMods {

class Mod_CanUseCover
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03(int a1, Class_00574010* a2);
    int m_Field04;               // +0x04
    char m_Field08;              // +0x08
    bool m_Field09;              // +0x09
};

void Mod_CanUseCover::vfunc_03(int a1, Class_00574010* a2)
{
    Class_004F9D10* target = a2->sub_00574010();
    target->sub_004F9D10(m_Field09);
}

}

