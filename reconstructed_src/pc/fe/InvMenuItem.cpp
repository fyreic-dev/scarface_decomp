// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/InvMenuItem.cpp (1 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 1 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] InvSelectionHUD::InvMenuItem::vfunc_05 (0x005D08E0, 42 B)
// By: dnb4ever | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Sends a brightness value derived from a check on the linked object to its display handler.
// ============================================================================
// bin: pc
// va: 0x005D08E0
// what: Sends a brightness value derived from a check on the linked object to its display handler.
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005D08E0.cpp --va 0x005D08E0 --bin pc --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@InvMenuItem@InvSelectionHUD@@|vfunc_05@InvMenuItem@InvSelectionHUD@' --size 42

struct Field34_005D08E0
{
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
    virtual void vfunc_31(int, int, int);
};

class Obj_00401260 { public: bool sub_00401260(); };

class Class_005D08E0
{
public:
    void sub_005D08E0(int a1);
    char m_pad00[0x34];
    Field34_005D08E0* m_Field34;
};

void Class_005D08E0::sub_005D08E0(int a1)
{
    if (m_Field34) {
        bool b = ((Obj_00401260*)a1)->sub_00401260();
        int value = b ? 255 : 0;
        m_Field34->vfunc_31(value, value, value);
    }
}

