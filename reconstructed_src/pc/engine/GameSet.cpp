// ============================================================================
// SCARFACE: THE WORLD IS YOURS — Retail PC Scarface.exe v1.00.2, engine/GameSet.cpp (4 verified)
// GENERATED from reports/verified_registry.json by portal/tools/registry_outputs.py. Do not edit.
// PROGRESS: COMPLETE. All 4 functions are matched.
// Every [VERIFIED] block compiled byte-for-byte with Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 13.10.3052 for 80x86.
// Blocks marked 'excerpt' are cut from the named source file and are built from that file;
// every other block compiles on its own. The file as a whole is not one translation unit.
// ============================================================================

// ============================================================================
// [VERIFIED] GameSet::vfunc_00 (0x00442400, 6 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as CollisionBehaviourTypeGroup::vfunc_00 (0x000123B0), which was matched first;
// its addresses and names were swapped for this function's.
// GameSet::vfunc_00 (0x00442400, 6 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" char DAT_0080F09C[];

class GameSet
{
public:
    virtual void* vfunc_00();
};

void* GameSet::vfunc_00()
{
    return DAT_0080F09C;
}

// ============================================================================
// [VERIFIED] GameSet::vfunc_30 (0x004424A0, 34 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// verify: python portal/verify.py reports/to_submit/pc_004424A0.cpp --va 0x004424A0 --bin pc --match 'vfunc_30@GameSet@@|vfunc_30@GameSet@'
// bin: pc
// va: 0x004424A0
// unit: byte twin of xb 0x000298B0 (GameSet::vfunc_30): its verified C++ with the addresses renamed (portal/scripts/port_twins.py)
// tool: Claude Opus 5.5 (the xb match), carried over by port_twins.py

// GameSet::vfunc_30 (0x000298B0, 34 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

struct Field30
{
    void sub_004C03E0(int);
};

struct Object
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
    virtual void vfunc_24(int);
};

class GameSet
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
    virtual void vfunc_30(int a1);
    char m_pad04[0x2C];
    Field30 m_Field30; // +0x30
};

void GameSet::vfunc_30(int a1)
{
    if (a1) {
        ((Object*)a1)->vfunc_24((int)this);
        m_Field30.sub_004C03E0(a1);
    }
}

// ============================================================================
// [VERIFIED] GameSet::vfunc_29 (0x00442770, 105 B)
// By: dnb4ever | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// What it does: Checks an object's compatibility, adds it to the member collection, and notifies it of this owner.
// ============================================================================
// bin: pc
// va: 0x00442770
// what: Checks an object's compatibility, adds it to the member collection, and notifies it of this owner.
// tool: x86-msvc71-q27-auto-r005
// how: read

extern "C" char DAT_007B8C70[];
extern "C" char DAT_007BBEC4[];
extern "C" int __cdecl sub_007027CC(int, int, int, int, int);

class Mgr_00442770 {
public:
    int sub_00442580(int a);
};

class Sub_00442770 {
public:
    bool sub_004C04D0(int a);
};

class Obj_00442770 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23(int a);
    virtual void v24();
    virtual bool v25(int a);
};

class Class_00442770 {
public:
    bool sub_00442770(int a1);
    char m_pad00[0x10];
    int m_Field10;
    char m_pad14[0x1c];
    Sub_00442770 m_Field30;
};

bool Class_00442770::sub_00442770(int a1)
{
    if (a1 == 0) return false;
    if ((int)a1 == (int)this) return false;
    Obj_00442770* o = (Obj_00442770*)a1;
    if (o->v25((int)this)) return false;
    int r = sub_007027CC((int)o, 0, (int)DAT_007B8C70, (int)DAT_007BBEC4, 0);
    if (r != 0) {
        Mgr_00442770* m = (Mgr_00442770*)r;
        if (m->sub_00442580(m_Field10)) return false;
    }
    if (!m_Field30.sub_004C04D0((int)o)) return false;
    o->v23((int)this);
    return true;
}

// ============================================================================
// [VERIFIED] GameSet::vfunc_01 (0x00442940, 30 B)
// By: RRutherrfordd (Founder) | Flags: /O2 /Ot /Oy /G6 /Gd /GR /EHsc /Zp4
// ============================================================================
// Same machine code as Collidable::vfunc_03 (0x00011F20), which was matched first;
// its addresses and names were swapped for this function's.
// GameSet::vfunc_01 (0x00442940, 30 bytes)
// Starter code written from the disassembly. Names and types are guesses; rename and
// retype them as you work it out. Calls and globals already use their real addresses.

extern "C" void __cdecl sub_004426E0(void);
extern "C" void __cdecl sub_0043CE70(int);

class GameSet
{
public:
    virtual void vfunc_00();
    virtual GameSet* vfunc_01(int a1);
};

GameSet* GameSet::vfunc_01(int a1)
{
    sub_004426E0();
    if (a1 & 1) {
        sub_0043CE70((int)this);
    }
    return this;
}

