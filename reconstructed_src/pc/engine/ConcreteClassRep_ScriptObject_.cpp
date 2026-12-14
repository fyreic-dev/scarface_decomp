// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ConcreteClassRep_ScriptObject_.cpp (2 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 2 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] ConcreteClassRep<ScriptObject>::vfunc_01 (0x00447880, 42 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00447880
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00447880.cpp --va 0x00447880 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_01@?$ConcreteClassRep@VScriptObject@@@@|vfunc_01@?$ConcreteClassRep@VScriptObject@@@|vfunc_01@?$ConcreteClassRep@UScriptObject@@@' --size 42

// Same machine code as ConcreteClassRep<ScriptDeclaration>::vfunc_01 (0x0002DC60), which was matched first;
// its addresses and names were swapped for this function's.
// ConcreteClassRep<ScriptObject>::vfunc_01 (0x00447880, 42 bytes)

struct Object {
    int sub_00444D00(int, int);
};

extern "C" int __cdecl sub_0043CE20(int, int);

class ScriptObject;

template <class T0> class ConcreteClassRep {
  public:
    virtual void vfunc_00();
    virtual int vfunc_01();
    char m_pad04[0x24];
    char m_Field28; // +0x28
};

template <> int ConcreteClassRep<ScriptObject>::vfunc_01() {
    int ptr;

    ptr = sub_0043CE20(32, m_Field28);
    if (ptr) {
        return ((Object *)ptr)->sub_00444D00(0, m_Field28);
    }
    return 0;
}

// ============================================================================
// [VERIFIED] ConcreteClassRep<ScriptObject>::vfunc_02 (0x00447D10, 15 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_00447D10.cpp --va 0x00447D10 --bin pc --match 'vfunc_02@?$ConcreteClassRep@VScriptObject@@@@|vfunc_02@?$ConcreteClassRep@VScriptObject@@@|vfunc_02@?$ConcreteClassRep@UScriptObject@@@'
// bin: pc
// va: 0x00447D10
// unit: byte twin of xb 0x0002E4F0 (ConcreteClassRep<ScriptObject>::vfunc_02): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// ConcreteClassRep<ScriptObject>::vfunc_02 (0x0002E4F0, 15 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" int DAT_0080F404;
extern "C" void __cdecl sub_00447B10(void);

class ScriptObject;

template <class T0> class ConcreteClassRep
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
};

template <> void ConcreteClassRep<ScriptObject>::vfunc_02()
{
    DAT_0080F404 = 0;
    sub_00447B10();
}

