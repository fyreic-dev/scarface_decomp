// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/ParamEnumConstList_DirectionalGetHitCondition_.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: 4 of 5 functions matched (80.00%). NOT COMPLETE YET.
// The 1 still to do are listed in their place in Original_Binary_Order_PC_1002.cpp as "// [TODO] address name (size)"
// lines, so you can see what is missing and where; matched ones are the C++ itself.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06 (0x0041C250, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06 (Proto 0x000CB8F0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06 (Proto 0x0041C250, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class DirectionalGetHitCondition;

namespace fight { 
template <class T0> class ParamEnumConstList
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05();
    virtual int vfunc_06(int a1);
    char m_pad04[0x8];
    int m_Field0C; // +0x0C
};
}

template <> int fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_06(int a1)
{
    return m_Field0C;
}

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_07 (0x0041F190, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls the member function stored at +0x10 on the object it is given, with its second argument; false when none is stored.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041F190.cpp --va 0x0041F190 --bin pc --match 'vfunc_07@?$ParamEnumConstList@VDirectionalGetHitCondition@@@fight@'
// bin: pc
// va: 0x0041F190
// what: Calls the member function stored at +0x10 on the object it is given, with its second argument; false when none is stored.
// how: twin
// unit: byte twin of xb 0x00186840 (xb_00186840): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class DirectionalGetHitCondition
{
};

namespace fight {

template <class T> class ParamEnumConstList
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04(); virtual void vfunc_05(); virtual void vfunc_06();
    virtual bool vfunc_07(T* object, int value);
    char m_pad04[0x0C];
    bool (T::*m_Field10)(int value);  // +0x10
};

template <class T> bool ParamEnumConstList<T>::vfunc_07(T* object, int value)
{
    if (!m_Field10) {
        return false;
    }
    return (object->*m_Field10)(value);
}

template class ParamEnumConstList<DirectionalGetHitCondition>;

}

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_05 (0x00593600, 30 B)
// By: NoahBPeterson | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x00593600
// tool: gemini-4 (high effort)
// how: read
// verify: python portal/verify.py reports/to_submit/pc_00593600.cpp --va 0x00593600 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_05@?$ParamEnumConstList@VDirectionalGetHitCondition@@@fight@@|vfunc_05@?$ParamEnumConstList@VDirectionalGetHitCondition@@@fight@|vfunc_05@?$ParamEnumConstList@UDirectionalGetHitCondition@@@fight@' --size 30

extern "C" char DAT_0072FC64[];

class DirectionalGetHitCondition;

namespace fight {
template <class T0> class ParamEnumConstList {
  public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual int vfunc_05(int a1, int a2);
    char m_pad04[0x4];
    int m_Field08; // +0x08
    int m_Field0C; // +0x0C
};
} // namespace fight

template <> int fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_05(int arg0, int index) {
    if (index >= 0 && index < m_Field0C) {
        return ((int *)m_Field08)[index];
    }
    return (int)DAT_0072FC64;
}

// ============================================================================
// [VERIFIED] fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01 (0x006E3DD0, 6 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: fight::ParamEnumConstList<DirectionalGetHitCondition>: Always returns 5.
// ============================================================================
// Same machine code as fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01 (Proto 0x000CB900), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01 (Proto 0x006E3DD0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class DirectionalGetHitCondition;

namespace fight { 
template <class T0> class ParamEnumConstList
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
}

template <> int fight::ParamEnumConstList<DirectionalGetHitCondition>::vfunc_01()
{
    return 5;
}

