// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/LoadObject.cpp (3 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 3 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] LoadObject::vfunc_00 (0x005DC700, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// LoadObject::vfunc_00 (0x005DC700, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0082A2D4[];

class LoadObject
{
public:
    virtual void* vfunc_00();
};

void* LoadObject::vfunc_00()
{
    return DAT_0082A2D4;
}

// ============================================================================
// [VERIFIED] LoadObject::vfunc_04 (0x005DC720, 38 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005DC720
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005DC720.cpp --va 0x005DC720 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@LoadObject@@|vfunc_04@LoadObject@' --size 38

// Same machine code as LoadObject::vfunc_05 (Proto 0x00190340), which was matched first;
// its addresses and names were swapped for this function's.
// LoadObject::vfunc_04 (Proto 0x005DC720, 38 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __stdcall sub_004444D0(int);
extern "C" int __cdecl sub_00444540(int, int);

class LoadObject {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual int vfunc_04(int a1);
    char m_pad04[0x1C];
    int m_Field20; // +0x20
    int m_Field24; // +0x24
};

int LoadObject::vfunc_04(int a1) {
    int result;

    sub_004444D0(a1);
    result = m_Field20;
    if (result) {
        result = sub_00444540(result, 0);
        m_Field24 = result;
    }
    return result;
}

// ============================================================================
// [VERIFIED] LoadObject::vfunc_01 (0x005DC750, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// LoadObject::vfunc_01 (0x005DC750, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_005DC710(void);
extern "C" void __cdecl sub_0043CE70(int);

class LoadObject
{
public:
    virtual void vfunc_00();
    virtual LoadObject* vfunc_01(int a1);
};

LoadObject* LoadObject::vfunc_01(int a1)
{
    sub_005DC710();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

