// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, fe/HUDDebugInfo.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] HUDDebugInfo::vfunc_00 (0x005C2EB0, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// HUDDebugInfo::vfunc_00 (0x005C2EB0, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_00829008[];

class HUDDebugInfo
{
public:
    virtual void* vfunc_00();
};

void* HUDDebugInfo::vfunc_00()
{
    return DAT_00829008;
}

// ============================================================================
// [VERIFIED] HUDDebugInfo::vfunc_29 (0x005C2EC0, 93 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Loads five stored game values at startup and keeps them in fields.
// ============================================================================
// bin: pc
// va: 0x005C2EC0
// what: Loads five stored game values at startup and keeps them in fields.
// tool: x86-msvc71-r001 (fine-tuned local model)
// Same machine code as sub_00192550 (0x00192550), which was matched first;
// its addresses and names were swapped for this function's.
// sub_005C2EC0 (0x005C2EC0, 93 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_007533A8[];
extern "C" char DAT_007533B8[];
extern "C" char DAT_007533C8[];
extern "C" char DAT_007533D4[];
extern "C" char DAT_007533E0[];
extern "C" void __cdecl sub_005A3870(void);
extern "C" int __cdecl sub_00438F20(int);

class Class_005C2EC0
{
public:
    void sub_005C2EC0();
    char m_pad00[0x80];
    int m_Field80; // +0x80
    int m_Field84; // +0x84
    int m_Field88; // +0x88
    int m_Field8C; // +0x8C
    int m_Field90; // +0x90
};

void Class_005C2EC0::sub_005C2EC0()
{
    sub_005A3870();
    m_Field80 = sub_00438F20((int)DAT_007533E0);
    m_Field88 = sub_00438F20((int)DAT_007533D4);
    m_Field84 = sub_00438F20((int)DAT_007533C8);
    m_Field8C = sub_00438F20((int)DAT_007533B8);
    m_Field90 = sub_00438F20((int)DAT_007533A8);
}

// ============================================================================
// [VERIFIED] HUDDebugInfo::vfunc_04 (0x005C2F20, 72 B)
// By: RRutherrfordd (Founder) | Cleaned up by: Dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// bin: pc
// va: 0x005C2F20
// tool: claude-haiku
// how: read
// verify: python portal/verify.py reports/to_submit/pc_005C2F20.cpp --va 0x005C2F20 --bin pc --flags '/O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4' --match 'vfunc_04@HUDDebugInfo@@|vfunc_04@HUDDebugInfo@' --size 72

// origin-tool: the portal's starter code (no AI), picked by Claude Opus 5.5

// sub_005C2F20 (PC 0x005C2F20, 72 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field80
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
    virtual void vfunc_31();
    virtual void vfunc_32();
    virtual void vfunc_33();
    virtual void vfunc_34();
    virtual void vfunc_35();
    virtual void vfunc_36();
    virtual void vfunc_37();
    virtual void vfunc_38();
    virtual void vfunc_39(int, int, int);
};

extern "C" int DAT_0072F200;
extern "C" char DAT_007533F0[];
extern "C" int DAT_0080AB68;
extern "C" void __stdcall sub_005A38A0(int);

class Class_005C2F20
{
public:
    void sub_005C2F20(int a1);
    char m_pad00[0x80];
    Field80* m_Field80; // +0x80
};

void Class_005C2F20::sub_005C2F20(int a1)
{
    char buffer[32];

    sub_005A38A0(a1);
    ((void (__cdecl*)(int, int, int))DAT_0072F200)((int)(&buffer), (int)DAT_007533F0, DAT_0080AB68);
    m_Field80->vfunc_39((int)(&buffer), 0, 1);
}

// ============================================================================
// [VERIFIED] HUDDebugInfo::vfunc_54 (0x005C32E0, 82 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4
// What it does: Debug info HUD: when visible and enabled, measures the time since the last frame and refreshes its debug readouts.
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_005C32E0.cpp --va 0x005C32E0 --bin pc --match 'vfunc_54@HUDDebugInfo@@|vfunc_54@HUDDebugInfo@' --flags '/O2 /Ot /Oy /G7 /Gd /GR /EHsc /Zp4'
// bin: pc
// va: 0x005C32E0
// what: Debug info HUD: when visible and enabled, measures the time since the last frame and refreshes its debug readouts.
// how: twin
// unit: same source as xb 0x00192CE0 (HUDDebugInfo::vfunc_54): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: c2scope il2c_lift + tidy64 (programs, no AI); what line by claude-opus-5-5 (the xb match), carried over by port_twins.py

struct C_001929d0 { void sub_005C2F70(); };
struct C_00192a70 { void sub_005C3010(); };
struct C_00192ad0 { void sub_005C30F0(); };
struct C_00192b30 { void sub_005C31B0(); };
struct C_00192c60 { void sub_005C3050(unsigned int); };
extern "C" int __cdecl sub_006DC000(...);
extern "C" int __cdecl sub_005E1BB0(...);

extern "C" void __fastcall sub_005C32E0(char* value, int unused, int unused2)
{
    int value2;
    int value3;
    sub_005E1BB0((unsigned int)17);
    unsigned char flag = *(unsigned char*)((char*)(int)value + 0x60);
    if ((flag & 1) != 0) {
        if ((flag & 16) != 0) {
            value2 = (int)sub_006DC000();
            value3 = value2 - *(int*)((char*)(int)value + 0x64);
            *(int*)((char*)(int)value + 0x64) = value2;
            ((C_00192c60*)(int)value)->sub_005C3050((unsigned int)value3);
            ((C_001929d0*)(int)value)->sub_005C2F70();
            ((C_00192b30*)(int)value)->sub_005C31B0();
            ((C_00192ad0*)(int)value)->sub_005C30F0();
            ((C_00192a70*)(int)value)->sub_005C3010();
        }
    }
    sub_005E1BB0();
    return;
}

