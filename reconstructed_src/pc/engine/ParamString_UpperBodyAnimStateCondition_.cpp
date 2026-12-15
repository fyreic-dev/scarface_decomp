// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/ParamString_UpperBodyAnimStateCondition_.cpp (5 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 5 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] fight::ParamString<UpperBodyAnimStateCondition>::vfunc_00 (0x0041EA80, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as om::EntityType<GlobalVehicleSound>::vfunc_00 (0x000653D0), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamString<UpperBodyAnimStateCondition>::vfunc_00 (0x0041EA80, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_0043CE70(int);
extern "C" void __cdecl sub_00599430(void);

class UpperBodyAnimStateCondition;

namespace fight { 
template <class T0> class ParamString
{
public:
    virtual ParamString<UpperBodyAnimStateCondition>* vfunc_00(int a1);
};
}

template <> fight::ParamString<UpperBodyAnimStateCondition>* fight::ParamString<UpperBodyAnimStateCondition>::vfunc_00(int a1)
{
    sub_00599430();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

// ============================================================================
// [VERIFIED] fight::ParamString<UpperBodyAnimStateCondition>::vfunc_05 (0x0041F170, 26 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Calls the member function stored at +0x08 on the object it is given, with its second argument; false when none is stored.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_0041F170.cpp --va 0x0041F170 --bin pc --match 'vfunc_05@?$ParamFloatConstRange@VTimedFightTrack@@@fight@'
// bin: pc
// va: 0x0041F170
// what: Calls the member function stored at +0x08 on the object it is given, with its second argument; false when none is stored.
// how: twin
// unit: byte twin of xb 0x00186860 (xb_00186860): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Fable 5.2 (from the bytes, by its verified twin) (the xb match), carried over by port_twins.py

class TimedFightTrack
{
};

namespace fight {

template <class T> class ParamFloatConstRange
{
public:
    virtual void vfunc_00(); virtual void vfunc_01(); virtual void vfunc_02(); virtual void vfunc_03();
    virtual void vfunc_04();
    virtual bool vfunc_05(T* object, int value);
    int m_Field04;                    // +0x04
    bool (T::*m_Field08)(int value);  // +0x08
};

template <class T> bool ParamFloatConstRange<T>::vfunc_05(T* object, int value)
{
    if (!m_Field08) {
        return false;
    }
    return (object->*m_Field08)(value);
}

template class ParamFloatConstRange<TimedFightTrack>;

}

// ============================================================================
// [VERIFIED] fight::ParamString<UpperBodyAnimStateCondition>::vfunc_02 (0x004E8AE0, 5 B)
// By: NoahBPeterson | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::ParamFloatConstRange<TimedFightTrack>::vfunc_02 (Proto 0x001A6230), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamString<UpperBodyAnimStateCondition>::vfunc_02 (Proto 0x004E8AE0, 5 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class UpperBodyAnimStateCondition;

namespace fight { 
template <class T0> class ParamString
{
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual bool vfunc_02(int a1, int a2);
};
}

template <> bool fight::ParamString<UpperBodyAnimStateCondition>::vfunc_02(int a1, int a2)
{
    return true;
}

// ============================================================================
// [VERIFIED] fight::ParamString<UpperBodyAnimStateCondition>::vfunc_04 (0x00643870, 103 B)
// By: dnb4ever | Cleaned up by: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4 | Names from the withdrawn 2003 Hit & Run reference pack replaced by address names on 2026-12-15 (docs/CLEAN_ROOM.md).
// What it does: Fills a zeroed 1024-byte buffer from a script reader, passes it to a virtual handler if no error, then reports it.
// ============================================================================
// bin: pc
// va: 0x00643870
// what: Fills a zeroed 1024-byte buffer from a script reader, passes it to a virtual handler if no error, then reports it.
// how: read
// tool: glm
// sub_00643870 v1.00 - thiscall method: 0x400 aligned zeroed buffer, two vcalls, sub_00646620
namespace choreo {
    class ScriptReader {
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
        virtual void vfunc_11(int a, char* b, int c, int d);
        char pad[0x0c];
        char b10;          // 0x10
        void sub_00646620();
    };
}

class T {
public:
    virtual void vfunc_00();
    virtual void vfunc_01();
    virtual void vfunc_02();
    virtual void vfunc_03();
    virtual void vfunc_04();
    virtual void vfunc_05(int a, char* b);
    int f4;               // 0x04
    void sub_00643870(int a1, choreo::ScriptReader* a2);
};

void T::sub_00643870(int a1, choreo::ScriptReader* a2) {
    __declspec(align(8)) char buf[0x400] = { 0 };
    a2->vfunc_11(f4, buf, 0x400, 0);
    if (!a2->b10) {
        vfunc_05(a1, buf);
    }
    a2->sub_00646620();
}

// ============================================================================
// [VERIFIED] fight::ParamString<UpperBodyAnimStateCondition>::vfunc_01 (0x006E3C20, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as fight::ParamString<TimedCharacterFightTrack>::vfunc_01 (0x00022A00), which was matched first;
// its addresses and names were swapped for this function's.
// fight::ParamString<UpperBodyAnimStateCondition>::vfunc_01 (0x006E3C20, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

class UpperBodyAnimStateCondition;

namespace fight { 
template <class T0> class ParamString
{
public:
    virtual void vfunc_00();
    virtual int vfunc_01();
};
}

template <> int fight::ParamString<UpperBodyAnimStateCondition>::vfunc_01()
{
    return 3;
}

