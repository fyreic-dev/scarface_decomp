// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/PropAttachToObjectBehaviour.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] PropAttachToObjectBehaviour::vfunc_00 (0x004B3F80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// PropAttachToObjectBehaviour::vfunc_00 (0x004B3F80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004B3F70(void);
extern "C" void __cdecl sub_0043CE70(int);

class PropAttachToObjectBehaviour
{
public:
    virtual PropAttachToObjectBehaviour* vfunc_00(int a1);
};

PropAttachToObjectBehaviour* PropAttachToObjectBehaviour::vfunc_00(int a1)
{
    sub_004B3F70();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] PropAttachToObjectBehaviour::vfunc_03 (0x004B3FA0, 31 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x004B3FA0
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_004B3FA0.cpp --va 0x004B3FA0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_03@PropAttachToObjectBehaviour@@|vfunc_03@PropAttachToObjectBehaviour@' --size 31

// unit: same source as xb 0x0008F8D0 (PropAttachToObjectBehaviour::vfunc_03): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// origin-tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// PropAttachToObjectBehaviour::vfunc_03 (0x0008F8D0, 32 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int __cdecl sub_00443A00(int);

class PropAttachToObjectBehaviour {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual int vfunc_03();
    int m_Field04; // +0x04
    int m_Field08; // +0x08
};

int PropAttachToObjectBehaviour::vfunc_03() {
    if (m_Field04 && sub_00443A00(m_Field08)) {
        return 1;
    }
    return 0;
}

// ============================================================================
// [VERIFIED] PropAttachToObjectBehaviour::vfunc_01 (0x004B4170, 5 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as SoundEntityLoader::vfunc_04 (0x00064FA0), which was matched first;
// its addresses and names were swapped for this function's.
// PropAttachToObjectBehaviour::vfunc_01 (0x004B4170, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004B3FC0(void);

class PropAttachToObjectBehaviour
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
};

void PropAttachToObjectBehaviour::vfunc_01()
{
    sub_004B3FC0();
}

// ============================================================================
// [VERIFIED] PropAttachToObjectBehaviour::vfunc_04 (0x004B4180, 8 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_04 (0x0002B700), which was matched first;
// its addresses and names were swapped for this function's.
// PropAttachToObjectBehaviour::vfunc_04 (0x004B4180, 8 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004B3FC0(void);

class PropAttachToObjectBehaviour
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04(int a1);
};

void PropAttachToObjectBehaviour::vfunc_04(int a1)
{
    sub_004B3FC0();
}

